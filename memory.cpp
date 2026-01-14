#include "memory.hpp"
#include <iostream>
#include <random>
#include <thread>
#include <chrono>
#include <cstring>

static int g_minDelay = 0;
static int g_maxDelay = 0;

Memory::Memory() : processHandle(nullptr), processId(0) {}

Memory::~Memory() {
    if (processHandle) {
        CloseHandle(processHandle);
    }
}

DWORD Memory::GetProcessId(const char* processName) {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return 0;
    
    PROCESSENTRY32A entry;
    entry.dwSize = sizeof(PROCESSENTRY32A);
    
    if (Process32FirstA(snapshot, &entry)) {
        do {
            if (_stricmp(entry.szExeFile, processName) == 0) {
                CloseHandle(snapshot);
                return entry.th32ProcessID;
            }
        } while (Process32NextA(snapshot, &entry));
    }
    
    CloseHandle(snapshot);
    return 0;
}

bool Memory::AttachProcess(const char* processName) {
    processId = GetProcessId(processName);
    if (!processId) return false;
    
    processHandle = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processId);
    return processHandle != nullptr;
}

bool Memory::ReadMemory(uintptr_t address, void* buffer, size_t size) {
    if (!processHandle || !address) return false;
    
    // Add random delay for undetection
    if (g_maxDelay > 0) {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(g_minDelay, g_maxDelay);
        int delay = dis(gen);
        if (delay > 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(delay));
        }
    }
    
    SIZE_T bytesRead = 0;
    return ReadProcessMemory(processHandle, (LPCVOID)address, buffer, size, &bytesRead) && bytesRead == size;
}

void Memory::SetReadDelay(int minMs, int maxMs) {
    g_minDelay = minMs;
    g_maxDelay = maxMs;
}

uintptr_t Memory::GetModuleBase(const char* moduleName) {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, processId);
    if (snapshot == INVALID_HANDLE_VALUE) return 0;
    
    MODULEENTRY32A entry;
    entry.dwSize = sizeof(MODULEENTRY32A);
    
    uintptr_t baseAddr = 0;
    if (Module32FirstA(snapshot, &entry)) {
        do {
            if (_stricmp(entry.szModule, moduleName) == 0) {
                baseAddr = (uintptr_t)entry.modBaseAddr;
                break;
            }
        } while (Module32NextA(snapshot, &entry));
    }
    
    CloseHandle(snapshot);
    return baseAddr;
}

bool Memory::IsProcessRunning() {
    if (!processHandle) return false;
    DWORD exitCode;
    GetExitCodeProcess(processHandle, &exitCode);
    return exitCode == STILL_ACTIVE;
}
