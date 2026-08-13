#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <xinput.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>

#include "../AC-Definitive-Repo/CommonLib/PluginAPI/include/IPlugin.h"

// Global control state
static bool g_EnablePS3Controls = true;
static HMODULE g_hPluginModule = NULL;

// XInput structures and typedefs
typedef DWORD (WINAPI *FnXInputGetState)(DWORD dwUserIndex, XINPUT_STATE* pState);

typedef struct _XINPUT_STATE_EX {
    DWORD dwPacketNumber;
    XINPUT_GAMEPAD Gamepad;
    DWORD dwGuideButton;
} XINPUT_STATE_EX, *PXINPUT_STATE_EX;

typedef DWORD (WINAPI *FnXInputGetStateEx)(DWORD dwUserIndex, XINPUT_STATE_EX* pStateEx);

// Swapping logic for XInput (Restores PS3 controls: RB -> High Profile/Sprint, LB -> Target Lock)
void SwapGamepadState(XINPUT_GAMEPAD* pGamepad) {
    if (!pGamepad || !g_EnablePS3Controls) return;

    WORD origButtons = pGamepad->wButtons;
    BYTE origLT = pGamepad->bLeftTrigger;
    BYTE origRT = pGamepad->bRightTrigger;

    bool physRB = (origButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER) != 0;
    bool physLB = (origButtons & XINPUT_GAMEPAD_LEFT_SHOULDER) != 0;
    bool physRT = (origRT > XINPUT_GAMEPAD_TRIGGER_THRESHOLD);
    bool physLT = (origLT > XINPUT_GAMEPAD_TRIGGER_THRESHOLD);

    // Clear RB, LB, RT, LT
    pGamepad->wButtons &= ~(XINPUT_GAMEPAD_RIGHT_SHOULDER | XINPUT_GAMEPAD_LEFT_SHOULDER);
    pGamepad->bRightTrigger = 0;
    pGamepad->bLeftTrigger = 0;

    // Physical RB -> Virtual RT (High Profile / Parkour / Hookblade Sprint)
    if (physRB) pGamepad->bRightTrigger = 255;

    // Physical RT -> Virtual RB (Secondary Weapon / Bomb Throw)
    if (physRT) pGamepad->wButtons |= XINPUT_GAMEPAD_RIGHT_SHOULDER;

    // Physical LB -> Virtual LT (Target Lock)
    if (physLB) pGamepad->bLeftTrigger = 255;

    // Physical LT -> Virtual LB (Camera Reset / Eagle Sense)
    if (physLT) pGamepad->wButtons |= XINPUT_GAMEPAD_LEFT_SHOULDER;
}

// Global trampoline buffers for XInput
static BYTE g_TrampolineGetState[32];
static BYTE g_TrampolineGetStateEx[32];

DWORD WINAPI HookedXInputGetState(DWORD dwUserIndex, XINPUT_STATE* pState) {
    FnXInputGetState fnReal = (FnXInputGetState)(void*)g_TrampolineGetState;
    DWORD result = fnReal(dwUserIndex, pState);
    if (result == ERROR_SUCCESS && pState) {
        SwapGamepadState(&pState->Gamepad);
    }
    return result;
}

DWORD WINAPI HookedXInputGetStateEx(DWORD dwUserIndex, XINPUT_STATE_EX* pStateEx) {
    FnXInputGetStateEx fnReal = (FnXInputGetStateEx)(void*)g_TrampolineGetStateEx;
    DWORD result = fnReal(dwUserIndex, pStateEx);
    if (result == ERROR_SUCCESS && pStateEx) {
        SwapGamepadState(&pStateEx->Gamepad);
    }
    return result;
}

bool CreateTrampolineHook(void* pTarget, void* pHook, BYTE* pTrampolineBuf) {
    if (!pTarget || !pHook || !pTrampolineBuf) return false;

    DWORD dwOldProtect;
    if (!VirtualProtect(pTarget, 5, PAGE_EXECUTE_READWRITE, &dwOldProtect)) return false;
    if (!VirtualProtect(pTrampolineBuf, 32, PAGE_EXECUTE_READWRITE, &dwOldProtect)) return false;

    // Copy first 5 bytes of original function to trampoline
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

void InstallXInputHooks() {
    HMODULE hXInput = GetModuleHandleA("xinput1_3.dll");
    if (!hXInput) hXInput = LoadLibraryA("xinput1_3.dll");
    if (!hXInput) hXInput = LoadLibraryA("xinput1_4.dll");
    if (!hXInput) hXInput = LoadLibraryA("xinput9_1_0.dll");

    if (hXInput) {
        void* pGetState = (void*)GetProcAddress(hXInput, "XInputGetState");
        void* pGetStateEx = (void*)GetProcAddress(hXInput, (LPCSTR)100);

        if (pGetState) CreateTrampolineHook(pGetState, (void*)HookedXInputGetState, g_TrampolineGetState);
        if (pGetStateEx) CreateTrampolineHook(pGetStateEx, (void*)HookedXInputGetStateEx, g_TrampolineGetStateEx);
    }
}

// Implement AC Definitive IPlugin class for AC Revelations
class ACRPS3ControlsPlugin : public IPlugin
{
public:
    virtual const char* GetPluginName() override {
        return "ACR PS3 Control Scheme";
    }

    virtual uint32_t GetPluginVersion() override {
        return MAKE_PLUGIN_API_VERSION(1, 0);
    }

    virtual void OnPluginInit(const PluginLoaderInterface& loader_interface) override {
        InstallXInputHooks();
        if (loader_interface.LogToConsole) {
            loader_interface.LogToConsole("[AC Definitive] ACR PS3 Controls Plugin Initialized Successfully.");
        }
    }

    virtual void OnGuiRender() override {
        // Rendered automatically within AC Definitive menu
    }

    virtual void OnUpdate() override {
        // Runs every frame
    }
};

static ACRPS3ControlsPlugin g_PluginInstance;

extern "C" __declspec(dllexport) IPlugin* PluginEntry() {
    return &g_PluginInstance;
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    if (fdwReason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hinstDLL);
        g_hPluginModule = hinstDLL;
    }
    return TRUE;
}
