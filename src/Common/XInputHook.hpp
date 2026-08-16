#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <xinput.h>
#include <stdio.h>

namespace PS3Controls {

// XInput structures and typedefs
typedef DWORD (WINAPI *FnXInputGetState)(DWORD dwUserIndex, XINPUT_STATE* pState);

typedef struct _XINPUT_STATE_EX {
    DWORD dwPacketNumber;
    XINPUT_GAMEPAD Gamepad;
    DWORD dwGuideButton;
} XINPUT_STATE_EX, *PXINPUT_STATE_EX;

typedef DWORD (WINAPI *FnXInputGetStateEx)(DWORD dwUserIndex, XINPUT_STATE_EX* pStateEx);

// Trampoline buffers
static BYTE g_TrampolineGetState[32] = {0};
static BYTE g_TrampolineGetStateEx[32] = {0};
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

    // Remap: Physical R1 (RB) -> Virtual RT (Sprint / Parkour / High Profile)
    if (physRB) pGamepad->bRightTrigger = 255;

    // Remap: Physical R2 (RT) -> Virtual RB (Secondary Weapon / Bomb Throw)
    if (physRT) pGamepad->wButtons |= XINPUT_GAMEPAD_RIGHT_SHOULDER;

    // Remap: Physical L1 (LB) -> Virtual LT (Target Lock)
    if (physLB) pGamepad->bLeftTrigger = 255;

    // Remap: Physical L2 (LT) -> Virtual LB (Camera Reset / Center Camera)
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

inline void InstallXInputHooks() {
    if (g_HooksInstalled) return;

    HMODULE hXInput = GetModuleHandleA("xinput1_3.dll");
    if (!hXInput) hXInput = LoadLibraryA("xinput1_3.dll");
    if (!hXInput) hXInput = LoadLibraryA("xinput1_4.dll");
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
