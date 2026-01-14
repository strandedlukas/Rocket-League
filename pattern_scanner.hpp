#pragma once
#include "memory.hpp"
#include <vector>
#include <string>
#include <cstdint>

class PatternScanner {
public:
    PatternScanner(Memory* memory);
    
    uintptr_t ScanPattern(const std::string& pattern, const std::string& mask, uintptr_t startAddr, size_t scanSize);
    uintptr_t ScanModule(const char* moduleName, const std::string& pattern, const std::string& mask);
    std::vector<uintptr_t> ScanPatternAll(const std::string& pattern, const std::string& mask, uintptr_t startAddr, size_t scanSize);
    
    // Helper to convert IDA-style pattern to pattern + mask
    static void ParseIDAPattern(const std::string& idaPattern, std::string& pattern, std::string& mask);
    
private:
    Memory* mem;
    bool CompareBytes(const unsigned char* data, const unsigned char* pattern, const char* mask);
};
