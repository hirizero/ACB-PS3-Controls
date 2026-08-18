#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <xinput.h>
#include <stdio.h>
#include <cstdint>

namespace PS3Controls {

// XInput structures and typedefs
typedef DWORD (WINAPI *FnXInputGetState)(DWORD dwUserIndex, XINPUT_STATE* pState);

typedef struct _XINPUT_STATE_EX {
    DWORD dwPacketNumber;
    XINPUT_GAMEPAD Gamepad;
    DWORD dwGuideButton;
} XINPUT_STATE_EX, *PXINPUT_STATE_EX;

typedef DWORD (WINAPI *FnXInputGetStateEx)(DWORD dwUserIndex, XINPUT_STATE_EX* pStateEx);

// Trampoline buffers (64 bytes aligned for x86 & x64)
alignas(16) static BYTE g_TrampolineGetState[64] = {0};
alignas(16) static BYTE g_TrampolineGetStateEx[64] = {0};
static bool g_HooksInstalled = false;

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
    FnXInputGetState fnReal = (FnXInputGetState)(void*)g_TrampolineGetState;
    DWORD result = fnReal(dwUserIndex, pState);
    if (result == ERROR_SUCCESS && pState) {
        SwapGamepadState(&pState->Gamepad);
    }
    return result;
}

inline DWORD WINAPI HookedXInputGetStateEx(DWORD dwUserIndex, XINPUT_STATE_EX* pStateEx) {
    FnXInputGetStateEx fnReal = (FnXInputGetStateEx)(void*)g_TrampolineGetStateEx;
    DWORD result = fnReal(dwUserIndex, pStateEx);
    if (result == ERROR_SUCCESS && pStateEx) {
        SwapGamepadState(&pStateEx->Gamepad);
    }
    return result;
}

#ifdef _WIN64
// 64-bit absolute jump hook helper (14 bytes: FF 25 00 00 00 00 [64-bit address])
inline void WriteAbsoluteJmp64(void* pSrc, void* pDest) {
    BYTE code[14];
    code[0] = 0xFF;
    code[1] = 0x25;
    *(DWORD*)&code[2] = 0x00000000;
    *(uintptr_t*)&code[6] = (uintptr_t)pDest;

    DWORD oldProtect;
    VirtualProtect(pSrc, 14, PAGE_EXECUTE_READWRITE, &oldProtect);
    memcpy(pSrc, code, 14);
    VirtualProtect(pSrc, 14, oldProtect, &oldProtect);
}

inline bool CreateTrampolineHook(void* pTarget, void* pHook, BYTE* pTrampolineBuf) {
    if (!pTarget || !pHook || !pTrampolineBuf) return false;

    // Standard x64 prologues for xinput1_3 / xinput1_4 are >= 16 bytes
    const size_t stolenLen = 16;

    DWORD oldProtect;
    if (!VirtualProtect(pTrampolineBuf, 64, PAGE_EXECUTE_READWRITE, &oldProtect)) return false;

    // Copy stolen bytes
    memcpy(pTrampolineBuf, pTarget, stolenLen);

    // Append jump back to original function + stolenLen
    WriteAbsoluteJmp64(pTrampolineBuf + stolenLen, (BYTE*)pTarget + stolenLen);

    // Overwrite target function with jump to hook
    WriteAbsoluteJmp64(pTarget, pHook);

    return true;
}
#else
// 32-bit x86 relative jump hook helper (5 bytes: E9 [rel32])
inline bool CreateTrampolineHook(void* pTarget, void* pHook, BYTE* pTrampolineBuf) {
    if (!pTarget || !pHook || !pTrampolineBuf) return false;

    DWORD dwOldProtect;
    if (!VirtualProtect(pTarget, 5, PAGE_EXECUTE_READWRITE, &dwOldProtect)) return false;
    if (!VirtualProtect(pTrampolineBuf, 32, PAGE_EXECUTE_READWRITE, &dwOldProtect)) return false;

    // Copy first 5 bytes of original function to trampoline buffer
    memcpy(pTrampolineBuf, pTarget, 5);

    // Append JMP back to original function + 5
    pTrampolineBuf[5] = 0xE9; // JMP rel32
    DWORD relBack = ((DWORD)pTarget + 5) - ((DWORD)pTrampolineBuf + 5 + 5);
    *(DWORD*)(pTrampolineBuf + 6) = relBack;

    // Write JMP from original function to our hook
    BYTE* pSrc = (BYTE*)pTarget;
    pSrc[0] = 0xE9; // JMP rel32
    DWORD relHook = (DWORD)pHook - ((DWORD)pTarget + 5);
    *(DWORD*)(pSrc + 1) = relHook;

    VirtualProtect(pTarget, 5, dwOldProtect, &dwOldProtect);
    return true;
}
#endif

inline void InstallXInputHooks() {
    if (g_HooksInstalled) return;

    HMODULE hXInput = GetModuleHandleA("xinput1_4.dll");
    if (!hXInput) hXInput = GetModuleHandleA("xinput1_3.dll");
    if (!hXInput) hXInput = GetModuleHandleA("xinput9_1_0.dll");
    if (!hXInput) hXInput = LoadLibraryA("xinput1_4.dll");
    if (!hXInput) hXInput = LoadLibraryA("xinput1_3.dll");
    if (!hXInput) hXInput = LoadLibraryA("xinput9_1_0.dll");

    if (hXInput) {
        void* pGetState = (void*)GetProcAddress(hXInput, "XInputGetState");
        void* pGetStateEx = (void*)GetProcAddress(hXInput, (LPCSTR)100);

        if (pGetState) CreateTrampolineHook(pGetState, (void*)HookedXInputGetState, g_TrampolineGetState);
        if (pGetStateEx) CreateTrampolineHook(pGetStateEx, (void*)HookedXInputGetStateEx, g_TrampolineGetStateEx);

        g_HooksInstalled = true;
    }
}

} // namespace PS3Controls
