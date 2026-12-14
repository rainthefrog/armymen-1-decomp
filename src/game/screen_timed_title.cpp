#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x463900 */
uint32_t ObjUntyped::Screen_CreateTimedTitle(void)
{
    void * screen_slot = (void *)this;
    struct Screen *obj;

    g_game->boot_camp_active = 0;
    ((struct ObjUntyped *)((int32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    obj = Screen_Create((uint32_t)g_timedTitlePosition, g_timedTitleScreenFlags);
    Screen_ApplyDescriptor(obj,
        (const struct ScreenDescriptor *)g_timedTitleDescriptor);
    obj->needs_redraw = 1;
    *(struct Screen **)screen_slot = obj;
    g_screenStartTick = imp_GetTickCount();
    ((struct ObjUntyped *)(0))->Audio_ToggleFixedSound();
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
    return 0;
}

/* 0x463970 */
uint32_t Screen_CheckTitleTimeout(void)
{
    if (g_screenStartTick != 0) {
        uint32_t elapsed_ms = g_game->last_tick_ms - g_screenStartTick;
        if (elapsed_ms > 0x1388) {
            g_screenStartTick = 0;
            if (g_netConnection->lobby_connected != 0) {
                ((struct Game *)(g_game))->SetSubstate(NULL_SUB_STATE);
                if (g_netConnection->is_host != 0) {
                    g_game->network_role = 1;
                    ((struct ObjUntyped *)(5))->Screen_ChangeState();
                    return 0;
                }
                g_game->network_role = 2;
                ((struct ObjUntyped *)(6))->Screen_ChangeState();
                return 0;
            }
            ((struct ObjUntyped *)(1))->Screen_ChangeState();
        }
    }
    return 0;
}

/* 0x463a00 */
uint32_t ObjUntyped::Screen_ReleaseTimedTitle(void)
{
    uint32_t screen_slot = (uint32_t)this;
    if (g_screenStartTick != 0) {
        g_screenStartTick = 0;
    }
    ((struct ObjUntyped *)((void *)screen_slot))->Screen_ReleaseAndClear();
    return 0;
}
