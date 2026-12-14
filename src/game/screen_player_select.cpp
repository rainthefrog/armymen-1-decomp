#include <windows.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"

/* 0x463a20 */
uint32_t ObjUntyped::Screen_CreatePlayerSelect(void)
{
    struct Screen ** screen_slot = (struct Screen **)this;

    ((struct ObjUntyped *)((int32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();

    struct Screen *screen = Screen_Create((uint32_t)g_playerSelectPosition, g_playerSelectDescriptor);
    Screen_ApplyDescriptor(screen, (const struct ScreenDescriptor *)&g_playerSelectDescriptor);

    for (int32_t i = 0; i < 4; i++) {
        Stats_UpdatePlayer(i, 1, 0);
    }

    struct Widget *ctrl = screen->groups[0];
    for (int32_t i = 0; i < 4; i++) {
        Control_SetText(ctrl->children[i], g_playerNames[i]);
    }

    screen->needs_redraw = 1;
    *screen_slot = screen;

    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();

    return 0;
}

/* 0x463aa0 */
uint32_t AM_FASTCALL Player_CancelNameEntry(int32_t control_address, uint32_t unused_edx)
{
    struct Control *obj = (struct Control *)(uintptr_t)control_address;
    struct Control *entry = obj->linked_control;

    if (entry != NULL) {
        if ((entry->flags & 0x80000000u) != 0) {
            ((struct ObjUntyped *)((uint32_t)(uintptr_t)&entry->text))->Player_DeleteStatsFiles();

            uint32_t copy_size = 0;
            while (g_defaultPlayerName[copy_size] != '\0')
                copy_size++;
            copy_size++;
            for (uint32_t i = 0; i < copy_size; i++)
                entry->text[i] = g_defaultPlayerName[i];

            copy_size = 0;
            while (entry->text[copy_size] != '\0')
                copy_size++;
            copy_size++;
            for (uint32_t i = 0; i < copy_size; i++)
                g_playerName[i] = entry->text[i];

            copy_size = 0;
            while (g_playerName[copy_size] != '\0')
                copy_size++;
            copy_size++;
            char *player_name_slot = g_playerNames[entry->selection_key];
            for (uint32_t i = 0; i < copy_size; i++)
                player_name_slot[i] = g_playerName[i];

            Stats_UpdatePlayer(entry->selection_key, 1, 1);
        }

        Control_SetState(entry, 0);
        obj->linked_control = NULL;
        Screen_Invalidate();
    }

    Control_SetState(obj, 0);
    return 0;
}

/* 0x463b90 */
uint32_t ObjUntyped::Player_CommitName(void)
{
    int32_t control_address = (int32_t)this;
    struct Control *obj = (struct Control *)(uintptr_t)control_address;

    if (obj->linked_control == NULL) {
        Control_SetState(obj, 0);
        return 1;
    }

    uint32_t player_index = Player_GetSelectedIndex();

    uint32_t copy_size = 0;
    while (g_playerName[copy_size] != '\0') {
        copy_size++;
    }
    copy_size++;

    char *player_name_slot = g_playerNames[player_index];
    for (uint32_t i = 0; i < copy_size; i++) {
        player_name_slot[i] = g_playerName[i];
    }

    Stats_UpdatePlayer(obj->selection_key, 1, 1);
    Control_SetState(obj, 0);
    ((struct ObjUntyped *)(2))->Screen_ChangeState();
    return 1;
}
