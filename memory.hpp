#pragma once
#include <windows.h>
#include <tlhelp32.h>
#include <vector>
#include <cstdint>

class Memory {
public:
    Memory();
    ~Memory();
    
    bool AttachProcess(const char* processName);
    bool ReadMemory(uintptr_t address, void* buffer, size_t size);
    
    // Template must be in header file
    template<typename T> 
    T Read(uintptr_t address) {
        T value{};
        ReadMemory(address, &value, sizeof(T));
        return value;
    }
    
    // Undetection: Add random delays
    void SetReadDelay(int minMs, int maxMs);
    uintptr_t GetModuleBase(const char* moduleName);
    bool IsProcessRunning();
    
    HANDLE processHandle;
    DWORD processId;
    
private:
    DWORD GetProcessId(const char* processName);
};
