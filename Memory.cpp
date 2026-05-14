#include "Memory.h"

DWORD processID = 0;
HANDLE hProcess = NULL;

bool AttachToProcess(const char* windowName) {
    HWND hwnd = FindWindowA(NULL, windowName);
    if (!hwnd) return false;
    GetWindowThreadProcessId(hwnd, &processID);
    hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processID);
    return (hProcess != NULL);
}

// Функция для получения адреса jvm.dll или самого .exe
uintptr_t GetModuleBaseAddress(const char* moduleName) {
    uintptr_t dwModuleBaseAddress = 0;
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, processID);
    if (hSnapshot != INVALID_HANDLE_VALUE) {
        MODULEENTRY32 moduleEntry;
        moduleEntry.dwSize = sizeof(MODULEENTRY32);
        if (Module32First(hSnapshot, &moduleEntry)) {
            do {
                if (strcmp(moduleEntry.szModule, moduleName) == 0) {
                    dwModuleBaseAddress = (uintptr_t)moduleEntry.modBaseAddr;
                    break;
                }
            } while (Module32Next(hSnapshot, &moduleEntry));
        }
        CloseHandle(hSnapshot);
    }
    return dwModuleBaseAddress;
}