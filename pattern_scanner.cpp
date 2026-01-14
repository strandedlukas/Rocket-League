#include "pattern_scanner.hpp"
#include "memory.hpp"
#include <sstream>
#include <iomanip>
#include <windows.h>
#include <cstring>

PatternScanner::PatternScanner(Memory* memory) : mem(memory) {
}

bool PatternScanner::CompareBytes(const unsigned char* data, const unsigned char* pattern, const char* mask) {
    for (; *mask; ++mask, ++data, ++pattern) {
        if (*mask == 'x' && *data != *pattern) {
            return false;
        }
    }
    return *mask == 0;
}

uintptr_t PatternScanner::ScanPattern(const std::string& pattern, const std::string& mask, uintptr_t startAddr, size_t scanSize) {
    if (!mem || !mem->processHandle) return 0;
    
    std::vector<unsigned char> buffer(scanSize);
    SIZE_T bytesRead = 0;
    
    if (!ReadProcessMemory(mem->processHandle, (LPCVOID)startAddr, buffer.data(), scanSize, &bytesRead)) {
        return 0;
    }
    
    const unsigned char* patternBytes = (const unsigned char*)pattern.c_str();
    const char* maskStr = mask.c_str();
    
    for (size_t i = 0; i <= bytesRead - pattern.length(); ++i) {
        if (CompareBytes(&buffer[i], patternBytes, maskStr)) {
            return startAddr + i;
        }
    }
    
    return 0;
}

uintptr_t PatternScanner::ScanModule(const char* moduleName, const std::string& pattern, const std::string& mask) {
    uintptr_t moduleBase = mem->GetModuleBase(moduleName);
    if (!moduleBase) return 0;
    
    // Get module size (simplified - would need to read PE headers)
    // For now, scan reasonable size (like 50MB)
    size_t moduleSize = 50 * 1024 * 1024;
    
    return ScanPattern(pattern, mask, moduleBase, moduleSize);
}

std::vector<uintptr_t> PatternScanner::ScanPatternAll(const std::string& pattern, const std::string& mask, uintptr_t startAddr, size_t scanSize) {
    std::vector<uintptr_t> results;
    
    if (!mem || !mem->processHandle) return results;
    
    std::vector<unsigned char> buffer(scanSize);
    SIZE_T bytesRead = 0;
    
    if (!ReadProcessMemory(mem->processHandle, (LPCVOID)startAddr, buffer.data(), scanSize, &bytesRead)) {
        return results;
    }
    
    const unsigned char* patternBytes = (const unsigned char*)pattern.c_str();
    const char* maskStr = mask.c_str();
    
    for (size_t i = 0; i <= bytesRead - pattern.length(); ++i) {
        if (CompareBytes(&buffer[i], patternBytes, maskStr)) {
            results.push_back(startAddr + i);
        }
    }
    
    return results;
}

void PatternScanner::ParseIDAPattern(const std::string& idaPattern, std::string& pattern, std::string& mask) {
    pattern.clear();
    mask.clear();
    
    std::istringstream iss(idaPattern);
    std::string byteStr;
    
    while (iss >> byteStr) {
        if (byteStr == "?" || byteStr == "??") {
            pattern += '\x00';
            mask += '?';
        } else {
            // Parse hex byte (e.g., "48" or "4A")
            unsigned int byteVal = 0;
            std::istringstream byteStream(byteStr);
            byteStream >> std::hex >> byteVal;
            pattern += static_cast<char>(byteVal);
            mask += 'x';
        }
    }
}
