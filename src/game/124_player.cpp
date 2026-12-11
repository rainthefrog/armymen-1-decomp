#include <windows.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"

#include "hybrid/124_player.h"

/* 0x463a20 */
uint32_t ObjUntyped::Obj6a5944_CreateWithPlayerStats_463a20(void)
{
    struct Obj6a5944 ** out_screen = (struct Obj6a5944 **)this;
    AM_TRACE(0x463a20);

    ((struct ObjUntyped *)((int32_t)s_4abbd0))->DriveManager_ChdirDotThenPath();

    struct Obj6a5944 *screen = Obj6a5944_Create((uint32_t)a_4d18dc, g_4d18d8);
    Obj6a5944_CreateChildrenFromDescriptor(screen, (const struct Rec462e70 *)&g_4d18d8);

    for (int32_t i = 0; i < 4; i++) {
        UpdatePlayerStats(i, 1, 0);
    }

    struct Obj45cc50 *ctrl = screen->children[0];
    for (int32_t i = 0; i < 4; i++) {
        SetText_45e6f0(ctrl->children[i], g_playerNames[i]);
    }

    screen->needs_redraw = 1;
    *out_screen = screen;

    ((struct ObjUntyped *)(1))->SetSubState_420610();

    return 0;
}

/* 0x463aa0 */
uint32_t AM_FASTCALL Obj6a5050_CancelNameEntry(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x463aa0);
    struct Obj6a5050 *obj = (struct Obj6a5050 *)(uintptr_t)arg_1;
    struct Obj6a5050 *entry = obj->field_0x334;

    if (entry != NULL) {
        if ((entry->flags & 0x80000000u) != 0) {
            ((struct ObjUntyped *)((uint32_t)(uintptr_t)&entry->field_0x044))->Stats_DeleteAsfFiles();

            uint32_t count = 0;
            while (s_4bd368[count] != '\0')
                count++;
            count++;
            for (uint32_t i = 0; i < count; i++)
                entry->field_0x044[i] = s_4bd368[i];

            count = 0;
            while (entry->field_0x044[count] != '\0')
                count++;
            count++;
            for (uint32_t i = 0; i < count; i++)
                g_playerName[i] = entry->field_0x044[i];

            count = 0;
            while (g_playerName[count] != '\0')
                count++;
            count++;
            char *row = g_playerNames[entry->field_0x038];
            for (uint32_t i = 0; i < count; i++)
                row[i] = g_playerName[i];

            UpdatePlayerStats(entry->field_0x038, 1, 1);
        }

        Obj6a5050_SetState(entry, 0);
        obj->field_0x334 = NULL;
        Obj6a5944_SetFlagsOnAllGroupsAndItems();
    }

    Obj6a5050_SetState(obj, 0);
    return 0;
}

/* 0x463b90 */
uint32_t ObjUntyped::Player_StoreNameRowAndUpdateStats(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x463b90);
    struct Obj6a5050 *obj = (struct Obj6a5050 *)(uintptr_t)arg_1;

    if (obj->field_0x334 == NULL) {
        Obj6a5050_SetState(obj, 0);
        return 1;
    }

    uint32_t row = g_6a6488_Get();

    uint32_t count = 0;
    while (g_playerName[count] != '\0') {
        count++;
    }
    count++;

    char *dst = g_playerNames[row];
    for (uint32_t i = 0; i < count; i++) {
        dst[i] = g_playerName[i];
    }

    UpdatePlayerStats(obj->field_0x038, 1, 1);
    Obj6a5050_SetState(obj, 0);
    ((struct ObjUntyped *)(2))->Obj6a5944_CallStateHandler();
    return 1;
}
