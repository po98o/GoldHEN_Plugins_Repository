#include "plugin_common.h"
#include "Common.h"
#include <Patcher.h>
#include "../../gamepad_helper/include/pad.h"

attr_public const char *g_pluginName = "mksr";
attr_public const char *g_pluginDesc = "mksr mod";
attr_public const char *g_pluginAuth = "Raidougie";
attr_public u32 g_pluginVersion = 0x00000120;

HOOK_INIT(scePadReadState);

static Patcher *extPatcher;
static int wasPressed = 0;

int32_t scePadReadState_hook(int32_t handle, ScePadData *pData) {
    int ret = scePadReadStateExt(handle, pData);
    if (ret == 0) {
        u32 combo = SCE_PAD_BUTTON_R1 | SCE_PAD_BUTTON_SQUARE;
        int pressed = (pData->buttons & combo) == combo;
        if (pressed && !wasPressed) {
            NotifyStatic(TEX_ICON_SYSTEM, "mksr: menu");
        }
        wasPressed = pressed;
    }
    return ret;
}

s32 attr_public plugin_load(s32 argc, const char* argv[]) {
    char module[256];
    snprintf(module, 256, "/%s/common/lib/%s", sceKernelGetFsSandboxRandomWord(), "libScePad.sprx");
    int h = 0;
    sys_dynlib_load_prx(module, &h);

    extPatcher = (Patcher*)malloc(sizeof(Patcher));
    Patcher_Construct(extPatcher);
    uint8_t xor_edx_edx[5] = {0x31, 0xD2, 0x90, 0x90, 0x90};
    Patcher_Install_Patch(extPatcher, (uint64_t)scePadReadStateExt, xor_edx_edx, sizeof(xor_edx_edx));

    HOOK32(scePadReadState);
    NotifyStatic(TEX_ICON_SYSTEM, "mksr by Raidougie");
    return 0;
}

s32 attr_public plugin_unload(s32 argc, const char* argv[]) {
    UNHOOK(scePadReadState);
    Patcher_Destroy(extPatcher);
    free(extPatcher);
    return 0;
}

s32 attr_module_hidden module_start(s64 argc, const void *args) {
    return 0;
}

s32 attr_module_hidden module_stop(s64 argc, const void *args) {
    return 0;
}
