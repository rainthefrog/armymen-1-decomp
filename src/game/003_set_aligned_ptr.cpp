#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x4037d0 */
uint32_t SetAlignedPtr_4037d0(void)
{
    return g_4e221c_SetAlignedPtr_4037e0();
}

/* 0x4037e0 */
uint32_t g_4e221c_SetAlignedPtr_4037e0(void)
{
    g_defaultRemapTable = (uint32_t)((uintptr_t)a_4e2893 & ~3);
    return 0;
}

/* 0x4037f0 */
uint32_t SetAlignedPtr_4037f0(void)
{
    return g_4e2da8_SetAlignedPtr_403800();
}

/* 0x403800 */
uint32_t g_4e2da8_SetAlignedPtr_403800(void)
{
    g_paletteRemapTable = (uint32_t)a_4e2233 & 0xFFFFFFFC;
    return 0;
}

/* 0x403810 */
uint32_t Set_g_4e2218_403810(void)
{
    return g_4e2218_SetAlignedPtr_403820();
}

/* 0x403820 */
uint32_t g_4e2218_SetAlignedPtr_403820(void)
{
    g_4e2218 = (uint32_t)a_4e233b & 0xFFFFFFFC;
    return 0;
}
