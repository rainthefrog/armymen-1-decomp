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

/* 0x412580 */
uint32_t ObjUntyped::Audio_SetMusicStartAudible(void)
{
    uint32_t audible = (uint32_t)this;
    g_musicStartAudible = audible;
    return 0;
}

/* 0x412590 */
uint32_t Audio_GetMusicStartAudible(void)
{
    return g_musicStartAudible;
}

/* 0x4125a0 */
uint32_t Audio_ToggleMusicStartAudible(void)
{
    g_musicStartAudible ^= 1;
    return 0;
}
