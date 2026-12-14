#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

/* 0x468360 */
uint32_t Control::Screen_ResetOtherEntries(void)
{
    struct Control * retained_entry = this;
    struct Widget *group = g_screen->groups[0];
    int32_t children_left = group->child_count;
    uint32_t state_result = 0;
    if (children_left > 0) {
        void **child_cursor = group->children;
        do {
            struct Control *obj = (struct Control *)*child_cursor;
            if (obj != NULL && obj != retained_entry) {
                state_result = Control_SetState(obj, 0);
            }
            child_cursor++;
            children_left--;
        } while (children_left != 0);
    }
    return state_result;
}

/* 0x4683a0 */
uint32_t Control::Screen_ResetOtherEntriesAndReturnGroup(void)
{
    struct Control * retained_entry = this;
    struct Widget *group = g_screen->groups[0];
    uint32_t state_result = (uint32_t)(uintptr_t)group;
    int32_t count = group->child_count;

    if (count > 0) {
        for (int32_t i = 0; i < count; i++) {
            struct Control *entry = (struct Control *)(group->children[i]);
            if (entry != NULL && entry != retained_entry)
                state_result = Control_SetState(entry, 0);
        }
    }
    return state_result;
}

/* 0x4683e0 */
uint32_t Screen_ExpireStartTick(void)
{

    uint32_t start_tick = g_screenStartTick;
    if (start_tick != 0) {
        uint32_t elapsed_ms = g_game->last_tick_ms - start_tick;
        if (elapsed_ms > 0x1388) {
            g_screenStartTick = 0;
            g_screenTimedOut = 1;
        }
    }

    return start_tick;
}

/* 0x468420 */
uint32_t Screen_GetNameEntry(void)
{
    struct Screen *ctx = g_screen;
    struct Widget *group = ctx->groups[13];
    return (uint32_t)(uintptr_t)group->children[0];
}

/* 0x468440 */
uint32_t Screen_BeginNameEntry(void)
{
    uint32_t name_entry = Screen_GetNameEntry();
    uint32_t clear_cursor = name_entry + 0x44;
    uint32_t words_left = 0x10;
    uint32_t zero_word = 0;
    do {
        *(uint32_t *)clear_cursor = zero_word;
        clear_cursor += 4;
        words_left--;
    } while (words_left != 0);
    ((struct ObjUntyped *)(name_entry))->Chat_BeginTextEntry();
    ((struct Game *)name_entry)->music_enabled = 3;
    ((struct Game *)name_entry)->sfx_enabled = 1;
    g_activeControl = (struct Control *)name_entry;
    if (g_hoveredControl != 0) {
        if (g_hoveredControl != (struct Control *)name_entry) {
            Control_SetState(g_hoveredControl, 0);
        }
        g_hoveredControl = 0;
    }
    Audio_PlaySound(0x419, 0x4001);
    return (uint32_t)Control_DispatchEvent((struct Control *)name_entry, 3);
}

/* 0x4684b0 */
uint32_t Screen_LoadLoadingImage(void)
{
    char *path;

    Display_ClearSurfaces();
    ((struct ObjUntyped *)((int32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();

    if (g_game->network_role == 0) {
        struct AiDefaultRecord *rec = g_campaignRecords[g_campaignIndex];
        path = (char *)g_legalTitlePath;
        if (rec != NULL) {
            path = rec->loading_image_path;
        }
        if (path == NULL) {
            path = (char *)g_legalTitlePath;
        }
    } else {
        if (g_ruleFourthLine != 0) {
            path = (char *)&g_ruleFourthLine;
        } else {
            path = (char *)g_legalTitlePath;
        }
    }

    return Screen_LoadAndBlitImage(path, 1);
}

/* 0x468510 */
uint32_t Screen_UsesScreenInput(void)
{
    uint32_t uses_screen_input = 0;
    uint32_t state_offset = Screen_GetStateIndex();
    state_offset = state_offset + 0xfffffff9;
    if (state_offset <= 0xd) {
        switch (state_offset + 7) {
            case 7:
            case 8:
            case 9:
            case 0xb:
            case 0xc:
            case 0xd:
            case 0x10:
            case 0x11:
            case 0x12:
            case 0x13:
            case 0x14:
                uses_screen_input = 1;
                break;
            default:
                break;
        }
    }
    return uses_screen_input;
}
