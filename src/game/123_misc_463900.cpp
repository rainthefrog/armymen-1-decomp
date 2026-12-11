#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/123_misc_463900.h"

/* 0x463900 */
AM_THISCALL uint32_t Screen_CreateFromDesc4d1158_StampTime(void *self)
{
    AM_TRACE(0x463900);
    struct Obj6a5944 *obj;

    g_game->boot_camp_active = 0;
    DriveManager_ChdirDotThenPath((int32_t)s_4abbd0);
    obj = Obj6a5944_Create((uint32_t)a_4d115c, g_4d1158);
    Obj6a5944_CreateChildrenFromDescriptor(obj,
        (const struct Rec462e70 *)a_4d1158);
    obj->needs_redraw = 1;
    *(struct Obj6a5944 **)self = obj;
    g_6a5b68 = imp_GetTickCount();
    Audio_StartOrStopFixedSound(0);
    SetSubState_420610(1);
    return 0;
}

/* 0x463970 */
uint32_t OnTimeout5000_463970(void)
{
    AM_TRACE(0x463970);
    if (g_6a5b68 != 0) {
        uint32_t diff = g_game->last_tick_ms - g_6a5b68;
        if (diff > 0x1388) {
            g_6a5b68 = 0;
            if (g_obj_4b4188->connected != 0) {
                GameState_SetSubState(g_game, 0);
                if (g_obj_4b4188->is_host != 0) {
                    g_game->net_role = 1;
                    Obj6a5944_CallStateHandler(5);
                    return 0;
                }
                g_game->net_role = 2;
                Obj6a5944_CallStateHandler(6);
                return 0;
            }
            Obj6a5944_CallStateHandler(1);
        }
    }
    return 0;
}

/* 0x463a00 */
AM_THISCALL uint32_t ClearFlag6a5b68ReleaseHeldAndSetSubState0Return0_463a00(uint32_t arg_1)
{
    AM_TRACE(0x463a00);
    if (g_6a5b68 != 0) {
        g_6a5b68 = 0;
    }
    Obj462740_ReleaseHeldAndSetSubState0((void *)arg_1);
    return 0;
}
