#pragma once
#include <Windows.h>
#include <TlHelp32.h>
#include "ntdll.hpp"

namespace memory {
    inline HANDLE handle = nullptr;
    inline DWORD pid = 0;

    inline fnNtOpenProcess NtOpenProcess = nullptr;
    inline fnNtReadVirtualMemory NtReadVirtualMemory = nullptr;
    inline fnNtWriteVirtualMemory NtWriteVirtualMemory = nullptr;

    inline void resolve() {
        auto ntdll = GetModuleHandleA("ntdll.dll");
        NtOpenProcess = reinterpret_cast<fnNtOpenProcess>(GetProcAddress(ntdll, "NtOpenProcess"));
        NtReadVirtualMemory = reinterpret_cast<fnNtReadVirtualMemory>(GetProcAddress(ntdll, "NtReadVirtualMemory"));
        NtWriteVirtualMemory = reinterpret_cast<fnNtWriteVirtualMemory>(GetProcAddress(ntdll, "NtWriteVirtualMemory"));
    }

    bool Attach(const std::wstring& procName) {
        resolve();

        PROCESSENTRY32 entry = { sizeof(PROCESSENTRY32) };
        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snapshot == INVALID_HANDLE_VALUE) return false;

        while (Process32Next(snapshot, &entry)) {
            if (procName == entry.szExeFile) {
                pid = entry.th32ProcessID;

                OBJECT_ATTRIBUTES oa = { sizeof(OBJECT_ATTRIBUTES) };
                CLIENT_ID cid = { reinterpret_cast<PVOID>(pid), nullptr };
                NtOpenProcess(&handle, PROCESS_ALL_ACCESS, &oa, &cid);

                CloseHandle(snapshot);
                return handle != nullptr;
            }
        }

        CloseHandle(snapshot);
        return false;
    }

    template<typename T>
    T Read(uintptr_t addr) {
        T buffer{};
        NtReadVirtualMemory(handle, reinterpret_cast<PVOID>(addr), &buffer, sizeof(T), nullptr);
        return buffer;
    }

    template<typename T>
    void Write(uintptr_t addr, T value) {
        NtWriteVirtualMemory(handle, reinterpret_cast<PVOID>(addr), &value, sizeof(T), nullptr);
    }

    std::string ReadString(uintptr_t addr) {
        auto len = Read<size_t>(addr + 0x10); // String length
        auto capacity = Read<size_t>(addr + 0x18); // String capacity
        if (!len || len > 0xFFFF || len > capacity) return {};

        // SSO/Heap support
        auto src = capacity <= 15 ? addr : Read<uintptr_t>(addr); // String data
        if (!src) return {};

        std::string out(len, '\0');
        NtReadVirtualMemory(handle, reinterpret_cast<PVOID>(src), out.data(), len, nullptr);
        return out;
    }

    uintptr_t GetModuleBase(const std::wstring& modName) {
        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, pid);
        MODULEENTRY32 modEntry = { sizeof(MODULEENTRY32) };
        uintptr_t base = 0;

        if (snapshot == INVALID_HANDLE_VALUE) return 0;

        while (Module32Next(snapshot, &modEntry)) {
            if (modName == modEntry.szModule) {
                base = reinterpret_cast<uintptr_t>(modEntry.modBaseAddr);
                break;
            }
        }

        CloseHandle(snapshot);
        return base;
    }
}