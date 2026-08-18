#include "../include/IPlugin.h"
#include "Common/XInputHook.hpp"

class AC3RPS3ControlsPlugin : public IPlugin
{
public:
    virtual const char* GetPluginName() override {
        return "AC3R PS3 Control Scheme";
    }

    virtual uint32_t GetPluginVersion() override {
        return MAKE_PLUGIN_API_VERSION(1, 0);
    }

    virtual void OnPluginInit(const PluginLoaderInterface& loader_interface) override {
        PS3Controls::InstallXInputHooks();
        if (loader_interface.LogToConsole) {
            loader_interface.LogToConsole("[AC Definitive] AC3R PS3 Controls Plugin Initialized Successfully.");
        }
    }

    virtual void OnGuiRender() override {}
    virtual void OnUpdate() override {}
};

static AC3RPS3ControlsPlugin g_PluginInstance;

extern "C" __declspec(dllexport) IPlugin* PluginEntry() {
    return &g_PluginInstance;
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    if (fdwReason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hinstDLL);
        // Automatically install hooks on DLL attach for Ultimate ASI Loader compatibility
        PS3Controls::InstallXInputHooks();
    }
    return TRUE;
}
