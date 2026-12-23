#include "plugin_common.h"
#include "Common.h"
#include <orbis/_types/pad.h>

attr_public const char *g_pluginName = "mksr";
attr_public const char *g_pluginDesc = "mksr mod";
attr_public const char *g_pluginAuth = "Raidougie";
attr_public u32 g_pluginVersion = 0x00000110;

s32 (*padReadState)(s32 handle, OrbisPadData *data);

HOOK_INIT(padReadState);

static int wasPressed = 0;

s32 padReadState_hook(s32 handle, OrbisPadData *data) {
    s32 ret = HOOK_CONTINUE(padReadState, s32(*)(s32, OrbisPadData *), handle, data);
    if (ret == 0 && data) {
        u32 combo = ORBIS_PAD_BUTTON_R1 | ORBIS_PAD_BUTTON_SQUARE;
        int pressed = (data->buttons & combo) == combo;
        if (pressed && !wasPressed) {
            NotifyStatic(TEX_ICON_SYSTEM, "mksr: menu");
        }
        wasPressed = pressed;
    }
    return ret;
}

s32 attr_public plugin_load(s32 argc, const char* argv[]) {
    NotifyStatic(TEX_ICON_SYSTEM, "mksr by Raidougie");
    s32 h = 0;
    sys_dynlib_load_prx("libScePad.sprx", &h);
    sys_dynlib_dlsym(h, "scePadReadState", &padReadState);
    HOOK32(padReadState);
    return 0;
}

s32 attr_public plugin_unload(s32 argc, const char* argv[]) {
    UNHOOK(padReadState);
    return 0;
}

s32 attr_module_hidden module_start(s64 argc, const void *args) {
    return 0;
}

s32 attr_module_hidden module_stop(s64 argc, const void *args) {
    return 0;
}
