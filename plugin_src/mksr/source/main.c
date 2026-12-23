#include <stdio.h>
#include <stddef.h>
#include <stdint.h>

#include "plugin_common.h"

attr_public const char *g_pluginName = "mksr";
attr_public const char *g_pluginDesc = "mksr mod";
attr_public const char *g_pluginAuth = "Raidougie";
attr_public uint32_t g_pluginVersion = 0x00000100; // 1.00

int32_t attr_public plugin_load(int32_t argc, const char* argv[]) {
    NotifyStatic(TEX_ICON_SYSTEM, "mksr by Raidougie");
    return 0;
}

int32_t attr_public plugin_unload(int32_t argc, const char* argv[]) {
    return 0;
}

s32 attr_module_hidden module_start(s64 argc, const void *args) {
    return 0;
}

s32 attr_module_hidden module_stop(s64 argc, const void *args) {
    return 0;
}
