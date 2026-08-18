#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <xinput.h>
#include <stdio.h>
#include <cstdint>
#include <atomic>

namespace PS3Controls {

inline void Log(const char* format, ...) {
    char buffer[512];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    FILE* f = nullptr;
    fopen_s(&f, "AC3R_PS3Controls.log", "a");
    if (f) {
        fprintf(f, "%s\n", buffer);
        fclose(f);
    }
    OutputDebugStringA(buffer);
}

// XInput structures and typedefs
typedef DWORD (WINAPI *FnXInputGetState)(DWORD dwUserIndex, XINPUT_STATE* pState);

typedef struct _XINPUT_STATE_EX {
    DWORD dwPacketNumber;
    XINPUT_GAMEPAD Gamepad;
    DWORD dwGuideButton;
} XINPUT_STATE_EX, *PXINPUT_STATE_EX;

typedef DWORD (WINAPI *FnXInputGetStateEx)(DWORD dwUserIndex, XINPUT_STATE_EX* pStateEx);

// Pointers for original functions (IAT or Trampoline)
static FnXInputGetState g_pfnOrigXInputGetState = nullptr;
static FnXInputGetStateEx g_pfnOrigXInputGetStateEx = nullptr;
static std::atomic<bool> g_HooksInstalled{false};

// Swapping logic for XInput: Restores classic PlayStation 3 shoulder button layout
inline void SwapGamepadState(XINPUT_GAMEPAD* pGamepad) {
    if (!pGamepad) return;

    WORD origButtons = pGamepad->wButtons;
    BYTE origLT = pGamepad->bLeftTrigger;
    BYTE origRT = pGamepad->bRightTrigger;

    bool physRB = (origButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER) != 0;
    bool physLB = (origButtons & XINPUT_GAMEPAD_LEFT_SHOULDER) != 0;
    bool physRT = (origRT > XINPUT_GAMEPAD_TRIGGER_THRESHOLD);
    bool physLT = (origLT > XINPUT_GAMEPAD_TRIGGER_THRESHOLD);

    // Clear shoulder inputs
    pGamepad->wButtons &= ~(XINPUT_GAMEPAD_RIGHT_SHOULDER | XINPUT_GAMEPAD_LEFT_SHOULDER);
    pGamepad->bRightTrigger = 0;
    pGamepad->bLeftTrigger = 0;

    // Remap: Physical R1 (RB) -> Virtual RT (Sprint / Free Run / Parkour / High Profile)
    if (physRB) pGamepad->bRightTrigger = 255;

    // Remap: Physical R2 (RT) -> Virtual RB (Secondary Weapon / Tool Action / Bomb Throw)
    if (physRT) pGamepad->wButtons |= XINPUT_GAMEPAD_RIGHT_SHOULDER;

    // Remap: Physical L1 (LB) -> Virtual LT (Target Lock / Manual Aim)
    if (physLB) pGamepad->bLeftTrigger = 255;

    // Remap: Physical L2 (LT) -> Virtual LB (Camera Reset / Center Camera / Weapon Wheel)
    if (physLT) pGamepad->wButtons |= XINPUT_GAMEPAD_LEFT_SHOULDER;
}

inline DWORD WINAPI HookedXInputGetState(DWORD dwUserIndex, XINPUT_STATE* pState) {
    DWORD result = g_pfnOrigXInputGetState ? g_pfnOrigXInputGetState(dwUserIndex, pState) : ERROR_DEVICE_NOT_CONNECTED;
    if (result == ERROR_SUCCESS && pState) {
        SwapGamepadState(&pState->Gamepad);
    }
    return result;
}

inline DWORD WINAPI HookedXInputGetStateEx(DWORD dwUserIndex, XINPUT_STATE_EX* pStateEx) {
    DWORD result = g_pfnOrigXInputGetStateEx ? g_pfnOrigXInputGetStateEx(dwUserIndex, pStateEx) : ERROR_DEVICE_NOT_CONNECTED;
    if (result == ERROR_SUCCESS && pStateEx) {
        SwapGamepadState(&pStateEx->Gamepad);
    }
    return result;
}

#ifdef _WIN64
// Non-invasive IAT Hooking for 64-bit executables (ACIII.exe, ACLiberation.exe)
inline bool HookModuleIAT(HMODULE hModule, const char* targetDllName, const char* funcName, WORD ordinal, void* pNewFunc, void** ppOldFunc) {
    if (!hModule || !targetDllName || !pNewFunc) return false;

    BYTE* pBase = (BYTE*)hModule;
    PIMAGE_DOS_HEADER pDos = (PIMAGE_DOS_HEADER)pBase;
    if (pDos->e_magic != IMAGE_DOS_SIGNATURE) return false;

    PIMAGE_NT_HEADERS pNt = (PIMAGE_NT_HEADERS)(pBase + pDos->e_lfanew);
    if (pNt->Signature != IMAGE_NT_SIGNATURE) return false;

    IMAGE_DATA_DIRECTORY importDir = pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (importDir.Size == 0 || importDir.VirtualAddress == 0) return false;

    PIMAGE_IMPORT_DESCRIPTOR pImport = (PIMAGE_IMPORT_DESCRIPTOR)(pBase + importDir.VirtualAddress);

    for (; pImport->Name; ++pImport) {
        const char* dllName = (const char*)(pBase + pImport->Name);
        if (_stricmp(dllName, targetDllName) == 0) {
            PIMAGE_THUNK_DATA pOriginalFirstThunk = (PIMAGE_THUNK_DATA)(pBase + pImport->OriginalFirstThunk);
            PIMAGE_THUNK_DATA pFirstThunk = (PIMAGE_THUNK_DATA)(pBase + pImport->FirstThunk);

            for (; pOriginalFirstThunk->u1.AddressOfData; ++pOriginalFirstThunk, ++pFirstThunk) {
                bool match = false;
                if (IMAGE_SNAP_BY_ORDINAL(pOriginalFirstThunk->u1.Ordinal)) {
                    if (ordinal != 0 && IMAGE_ORDINAL(pOriginalFirstThunk->u1.Ordinal) == ordinal) {
                        match = true;
                    }
                } else if (funcName) {
                    PIMAGE_IMPORT_BY_NAME pImportByName = (PIMAGE_IMPORT_BY_NAME)(pBase + pOriginalFirstThunk->u1.AddressOfData);
                    if (strcmp((char*)pImportByName->Name, funcName) == 0) {
                        match = true;
                    }
                }

                if (match) {
                    DWORD oldProtect;
                    if (VirtualProtect(&pFirstThunk->u1.Function, sizeof(uintptr_t), PAGE_EXECUTE_READWRITE, &oldProtect)) {
                        if (ppOldFunc && *ppOldFunc == nullptr) {
                            *ppOldFunc = (void*)pFirstThunk->u1.Function;
                        }
                        pFirstThunk->u1.Function = (uintptr_t)pNewFunc;
                        VirtualProtect(&pFirstThunk->u1.Function, sizeof(uintptr_t), oldProtect, &oldProtect);
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
#else
// 32-bit x86 relative jump trampoline hook (for ACB and ACR)
alignas(16) static BYTE g_TrampolineGetState[32] = {0};
alignas(16) static BYTE g_TrampolineGetStateEx[32] = {0};

inline bool CreateTrampolineHook32(void* pTarget, void* pHook, BYTE* pTrampolineBuf) {
    if (!pTarget || !pHook || !pTrampolineBuf) return false;

    DWORD dwOldProtect;
    if (!VirtualProtect(pTarget, 5, PAGE_EXECUTE_READWRITE, &dwOldProtect)) return false;
    if (!VirtualProtect(pTrampolineBuf, 32, PAGE_EXECUTE_READWRITE, &dwOldProtect)) return false;

    memcpy(pTrampolineBuf, pTarget, 5);
    pTrampolineBuf[5] = 0xE9; // JMP rel32
    DWORD relBack = ((DWORD)pTarget + 5) - ((DWORD)pTrampolineBuf + 5 + 5);
    *(DWORD*)(pTrampolineBuf + 6) = relBack;

    BYTE* pSrc = (BYTE*)pTarget;
    pSrc[0] = 0xE9;
    DWORD relHook = (DWORD)pHook - ((DWORD)pTarget + 5);
    *(DWORD*)(pSrc + 1) = relHook;

    VirtualProtect(pTarget, 5, dwOldProtect, &dwOldProtect);
    return true;
}
#endif

inline void InstallXInputHooks() {
    bool expected = false;
    if (!g_HooksInstalled.compare_exchange_strong(expected, true)) {
        return;
    }

    Log("[AC3R PS3Controls] Initializing input hooks...");

#ifdef _WIN64
    HMODULE hMainExe = GetModuleHandle(NULL);
    Log("[AC3R PS3Controls] Main executable module base: %p", (void*)hMainExe);

    // 1. Hook ACIII.exe's IAT for XINPUT1_3.dll (Ordinal 2 = XInputGetState)
    bool hookedState = HookModuleIAT(hMainExe, "XINPUT1_3.dll", "XInputGetState", 2, (void*)HookedXInputGetState, (void**)&g_pfnOrigXInputGetState);
    if (!hookedState) {
        hookedState = HookModuleIAT(hMainExe, "xinput1_3.dll", "XInputGetState", 2, (void*)HookedXInputGetState, (void**)&g_pfnOrigXInputGetState);
    }
    Log("[AC3R PS3Controls] IAT Hook XInputGetState: %s (Original: %p)", hookedState ? "SUCCESS" : "NOT FOUND", (void*)g_pfnOrigXInputGetState);

    // 2. Hook ACIII.exe's IAT for Ordinal 100 (XInputGetStateEx) if present
    bool hookedStateEx = HookModuleIAT(hMainExe, "XINPUT1_3.dll", "XInputGetStateEx", 100, (void*)HookedXInputGetStateEx, (void**)&g_pfnOrigXInputGetStateEx);
    if (!hookedStateEx) {
        hookedStateEx = HookModuleIAT(hMainExe, "xinput1_3.dll", "XInputGetStateEx", 100, (void*)HookedXInputGetStateEx, (void**)&g_pfnOrigXInputGetStateEx);
    }
    Log("[AC3R PS3Controls] IAT Hook XInputGetStateEx: %s (Original: %p)", hookedStateEx ? "SUCCESS" : "NOT FOUND", (void*)g_pfnOrigXInputGetStateEx);

    // Fallback: If not found in IAT, locate directly in loaded xinput1_3 module
    if (!g_pfnOrigXInputGetState) {
        HMODULE hXInput = GetModuleHandleA("xinput1_3.dll");
        if (hXInput) {
            g_pfnOrigXInputGetState = (FnXInputGetState)GetProcAddress(hXInput, "XInputGetState");
            if (!g_pfnOrigXInputGetState) g_pfnOrigXInputGetState = (FnXInputGetState)GetProcAddress(hXInput, (LPCSTR)2);
            g_pfnOrigXInputGetStateEx = (FnXInputGetStateEx)GetProcAddress(hXInput, (LPCSTR)100);
        }
    }

    Log("[AC3R PS3Controls] 64-bit initialization completed successfully.");
#else
    HMODULE hXInput = GetModuleHandleA("xinput1_3.dll");
    if (!hXInput) hXInput = GetModuleHandleA("xinput1_4.dll");
    if (!hXInput) hXInput = GetModuleHandleA("xinput9_1_0.dll");
    if (!hXInput) hXInput = LoadLibraryA("xinput1_3.dll");
    if (!hXInput) hXInput = LoadLibraryA("xinput1_4.dll");
    if (!hXInput) hXInput = LoadLibraryA("xinput9_1_0.dll");

    if (hXInput) {
        void* pGetState = (void*)GetProcAddress(hXInput, "XInputGetState");
        void* pGetStateEx = (void*)GetProcAddress(hXInput, (LPCSTR)100);

        g_pfnOrigXInputGetState = (FnXInputGetState)(void*)g_TrampolineGetState;
        g_pfnOrigXInputGetStateEx = (FnXInputGetStateEx)(void*)g_TrampolineGetStateEx;

        if (pGetState) CreateTrampolineHook32(pGetState, (void*)HookedXInputGetState, g_TrampolineGetState);
        if (pGetStateEx) CreateTrampolineHook32(pGetStateEx, (void*)HookedXInputGetStateEx, g_TrampolineGetStateEx);
    }
#endif
}

} // namespace PS3Controls
