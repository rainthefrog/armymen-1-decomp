#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

#include "hybrid/130_state_2.h"

/* 0x468360 */
uint32_t Obj6a5050::Obj6a5944List_SetStateZeroExcept_468360(void)
{
    struct Obj6a5050 * keep = this;
    AM_TRACE(0x468360);
    struct Obj45cc50 *group = g_lobby->children[0];
    int32_t count = group->count;
    uint32_t result = 0;
    if (count > 0) {
        void **p = group->children;
        do {
            struct Obj6a5050 *obj = (struct Obj6a5050 *)*p;
            if (obj != NULL && obj != keep) {
                result = Obj6a5050_SetState(obj, 0);
            }
            p++;
            count--;
        } while (count != 0);
    }
    return result;
}

/* 0x4683a0 */
uint32_t Obj6a5050::Obj6a5944List_SetStateZeroExcept_4683a0(void)
{
    struct Obj6a5050 * arg_1 = this;
    AM_TRACE(0x4683a0);
    struct Obj45cc50 *group = g_lobby->children[0];
    uint32_t result = (uint32_t)(uintptr_t)group;
    int32_t count = group->count;

    if (count > 0) {
        for (int32_t i = 0; i < count; i++) {
            struct Obj6a5050 *entry = (struct Obj6a5050 *)(group->children[i]);
            if (entry != NULL && entry != arg_1)
                result = Obj6a5050_SetState(entry, 0);
        }
    }
    return result;
}

/* 0x4683e0 */
uint32_t Stamp6a5b68_ExpireAfter5000(void)
{
    AM_TRACE(0x4683e0);

    uint32_t stamp = g_6a5b68;
    if (stamp != 0) {
        uint32_t elapsed = g_game->last_tick_ms - stamp;
        if (elapsed > 0x1388) {
            g_6a5b68 = 0;
            g_6a5b6c = 1;
        }
    }

    return stamp;
}

/* 0x468420 */
uint32_t Global6a5944_GetDwordAtA4PlusE8_468420(void)
{
    AM_TRACE(0x468420);
    struct Obj6a5944 *ctx = g_lobby;
    struct Obj45cc50 *group = ctx->children[13];
    return (uint32_t)(uintptr_t)group->children[0];
}

/* 0x468440 */
uint32_t Obj6a5050_Init_468440(void)
{
    AM_TRACE(0x468440);
    uint32_t esi = Global6a5944_GetDwordAtA4PlusE8_468420();
    uint32_t edi = esi + 0x44;
    uint32_t ecx = 0x10;
    uint32_t eax = 0;
    do {
        *(uint32_t *)edi = eax;
        edi += 4;
        ecx--;
    } while (ecx != 0);
    ((struct ObjUntyped *)(esi))->Obj6a5050_BeginNameEntryAppendCursor();
    ((struct Game *)esi)->music_enabled = 3;
    ((struct Game *)esi)->sfx_enabled = 1;
    g_6a5050 = (struct Obj6a5050 *)esi;
    if (g_activePlayerEntry != 0) {
        if (g_activePlayerEntry != (struct Obj6a5050 *)esi) {
            Obj6a5050_SetState(g_activePlayerEntry, 0);
        }
        g_activePlayerEntry = 0;
    }
    Audio_StartOrCreateEntryById(0x419, 0x4001);
    Obj_DispatchEventToHandlerSlot((struct Obj6a5050 *)esi, 3);
    return 0;
}

/* 0x4684b0 */
uint32_t Screens_LoadImageOrTitleLegal(void)
{
    char *path;

    AM_TRACE(0x4684b0);
    DDraw_ClearBuffers();
    ((struct ObjUntyped *)((int32_t)s_4abbd0))->DriveManager_ChdirDotThenPath();

    if (g_game->net_role == 0) {
        struct AiDefaultRecord *rec = g_4fe4c0_table[g_currentEntryIndex];
        path = (char *)s_4abbc0;
        if (rec != NULL) {
            path = rec->text_buffer;
        }
        if (path == NULL) {
            path = (char *)s_4abbc0;
        }
    } else {
        if (g_6a5920 != 0) {
            path = (char *)&g_6a5920;
        } else {
            path = (char *)s_4abbc0;
        }
    }

    return Image6a4df0_LoadAndBlt_45c3f0(path, 1);
}

/* 0x468510 */
uint32_t Obj6a5944_IsStateInSet(void)
{
    AM_TRACE(0x468510);
    uint32_t esi = 0;
    uint32_t eax = Obj6a5944_GetStateIndex();
    eax = eax + 0xfffffff9;
    if (eax <= 0xd) {
        switch (eax + 7) {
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
                esi = 1;
                break;
            default:
                break;
        }
    }
    return esi;
}
