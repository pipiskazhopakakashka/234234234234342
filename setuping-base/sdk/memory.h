#pragma once
#include <windows.h>
#include <tlhelp32.h>
#include <iostream>
#include <string>
#include <vector>

struct module_t {
    uintptr_t b = 0;
    uintptr_t s = 0;
};

struct section_t {
    uintptr_t b = 0;
    uintptr_t s = 0;
};

class memory666 {
public:
    DWORD pid = 0;
    HANDLE h = NULL;

    memory666(const char* name) {
        PROCESSENTRY32 entry;
        entry.dwSize = sizeof(PROCESSENTRY32);
        HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);
        if (Process32First(snap, &entry)) {
            do {
                if (!strcmp(entry.szExeFile, name)) {
                    pid = entry.th32ProcessID;
                    h = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
                    break;
                }
            } while (Process32Next(snap, &entry));
        }
        if (snap) CloseHandle(snap);
    }

    ~memory666() {
        if (h) CloseHandle(h);
    }

    module_t get_mod(const char* name) {
        MODULEENTRY32 entry;
        entry.dwSize = sizeof(MODULEENTRY32);
        HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
        module_t info;
        if (Module32First(snap, &entry)) {
            do {
                if (!strcmp(entry.szModule, name)) {
                    info.b = (uintptr_t)entry.modBaseAddr;
                    info.s = (uintptr_t)entry.modBaseSize;
                    break;
                }
            } while (Module32Next(snap, &entry));
        }
        if (snap) CloseHandle(snap);
        return info;
    }

    section_t get_text(module_t mod) {
        section_t sec;
        if (!mod.b || !mod.s) return sec;

        IMAGE_DOS_HEADER dos{};
        if (!read_buf(mod.b, &dos, sizeof(dos))) return sec;
        if (dos.e_magic != 0x5A4D) return sec;

        IMAGE_NT_HEADERS nt{};
        if (!read_buf(mod.b + dos.e_lfanew, &nt, sizeof(nt))) return sec;
        if (nt.Signature != 0x00004550) return sec;

        uintptr_t sect_base = mod.b + dos.e_lfanew + sizeof(DWORD) + sizeof(IMAGE_FILE_HEADER) + nt.FileHeader.SizeOfOptionalHeader;
        IMAGE_SECTION_HEADER sh{};
        for (WORD i = 0; i < nt.FileHeader.NumberOfSections; ++i) {
            if (!read_buf(sect_base + i * sizeof(IMAGE_SECTION_HEADER), &sh, sizeof(sh))) break;
            char name[9] = {};
            memcpy(name, sh.Name, 8);
            if (strcmp(name, ".text") == 0) {
                sec.b = mod.b + sh.VirtualAddress;
                sec.s = sh.Misc.VirtualSize;
                break;
            }
        }
        return sec;
    }

    template <typename T>
    T read(uintptr_t addr) {
        T buf;
        ReadProcessMemory(h, (LPCVOID)addr, &buf, sizeof(T), NULL);
        return buf;
    }

    template <typename T>
    void write(uintptr_t addr, T val) {
        WriteProcessMemory(h, (LPVOID)addr, &val, sizeof(T), NULL);
    }

    bool read_buf(uintptr_t addr, void* buf, size_t sz) {
        return ReadProcessMemory(h, (LPCVOID)addr, buf, sz, NULL);
    }
};
