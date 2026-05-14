#pragma once
#include <windows.h>
#include <tlhelp32.h>

extern DWORD processID;
extern HANDLE hProcess;

bool AttachToProcess(const char* windowName);
uintptr_t GetModuleBaseAddress(const char* moduleName); // Новая функция

template <typename T>
T ReadMem(uintptr_t address) {
    T buffer;
    ReadProcessMemory(hProcess, (LPCVOID)address, &buffer, sizeof(T), NULL);
    return buffer;
}