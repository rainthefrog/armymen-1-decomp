#include <windows.h>
#include <math.h>
#include <string.h>
#include <ddraw.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"
#include "game_objects.h"

#include "hybrid/128_screen_2.h"

/* 0x4652e0 */
uint32_t fn_4652e0(void)
{
    AM_TRACE(0x4652e0);
    int result = ((struct Game *)(g_game))->GameState_GetSubState();
    if (result == 4) {
        Game_SetStateOrAdvanceMapEntry_465750();
    }
    return 1;
}

/* 0x465300 */
uint32_t Game_SaveAsfAndCallMainFrame_465300(void)
{
    AM_TRACE(0x465300);
    Audio_ReleaseAllEntries();
    struct Game *game = g_game;
    int32_t field_0x068 = game->net_role;
    if (field_0x068 == 0) {
        List4fe4c0_GetCurrentSubRecord();
        int32_t *result_ptr = (int *)(List4fe4c0_GetCurrentEntryPtr());
        *result_ptr = 5;
        g_6a6488_Get();
        uint16_t field_0x074 = game->key;
        uint16_t field_0x06c = game->record_id;
        SaveAsf(1, (uint32_t)field_0x074, (uint32_t)field_0x06c, 0);
    }
    ((struct ObjUntyped *)(-1))->Obj6a5944_CallStateHandler();
    game->mission_selected = 1;
    struct CMainFrame *main_wnd = g_main_wnd;
    ((struct CMainFrame *)(main_wnd))->CMainFrame_4094b0();
    return 1;
}

/* 0x465370 */
uint32_t Game_SaveAsfThenSelectNextScreen(void)
{
    AM_TRACE(0x465370);
    Audio_ReleaseAllEntries();
    struct Game * game;
    game = g_game;
    game->boot_camp_active = 0;
    int32_t field_0x068;
    field_0x068 = game->net_role;
    if (field_0x068 != 0) {
        goto	L_skip_0;
    }
    List4fe4c0_GetCurrentSubRecord();
    int32_t * ptr;
    ptr = (int32_t *)List4fe4c0_GetCurrentEntryPtr();
    *ptr = 5;
    g_6a6488_Get();
    uint16_t field_0x074;
    field_0x074 = game->key;
    uint16_t field_0x06c;
    field_0x06c = game->record_id;
    SaveAsf(1, (uint32_t)field_0x074, (uint32_t)field_0x06c, 0);
L_skip_0:
    if (game->field_0x020 == 0) {
        if (field_0x068 == 0) {
            ((struct ObjUntyped *)(-1))->Obj6a5944_CallStateHandler();
            ((struct Game *)(game))->Game_SetState(3);
            ((struct ObjUntyped *)(4))->Obj6a5944_CallStateHandler();
            return 1;
        }
        if (field_0x068 == 1) {
            ((struct Game *)(game))->Game_SetState(3);
            Nop_434880();
            Nop_434870();
            ((struct ObjUntyped *)(5))->Obj6a5944_CallStateHandler();
            return 1;
        }
        if (field_0x068 != 2) {
            return 1;
        }
        ((struct Game *)(game))->Game_SetState(3);
        Nop_434880();
        Nop_434870();
        ((struct ObjUntyped *)(6))->Obj6a5944_CallStateHandler();
        return 1;
    }
    ((struct ObjUntyped *)(1))->Obj6a5944_CallStateHandler();
    ((struct Game *)(game))->GameState_SetSubState(0);
    ((struct Game *)(game))->Game_SetState(3);
    return 1;
}

/* 0x465470 */
uint32_t AM_FASTCALL Outcome_BuildBitmapName(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x465470);
    char frame[0x60 + 4 * sizeof(uint32_t)];
    char *name = frame + 0x20;
    const char *fallback = (const char *)g_obj_4e2f59;
    const char *base = fallback;
    const char *suffix;

    if (arg_1 != 0) {
        suffix = a_4d3a78;
    } else if (Army0_GetCurPercentOfMax_448ee0() != 0) {
        suffix = s_4d3a6c;
    } else {
        suffix = a_4d3a74;
    }

    if (arg_2 == 0) {
        lib_sprintf(frame, s_4d3a64, fallback);
        base = frame;
    } else if (g_game->running_from_cdrom == 0 || arg_1 != 0) {
        int32_t index = g_leafEntryIndex + 1;
        lib_sprintf(frame, s_4bcd24, (const char *)a_4e2f38, index);
        base = frame;
    }

    size_t base_size = strlen(base) + 1;
    for (size_t i = 0; i < base_size; ++i) {
        name[i] = base[i];
    }
    memcpy(name + strlen(name), suffix, strlen(suffix) + 1);
    memcpy(name + strlen(name), s_4d3a5c, strlen(s_4d3a5c) + 1);

    if (((struct ObjUntyped *)(name))->File_Exists() == 0) {
        memcpy(name, fallback, strlen(fallback) + 1);
        memcpy(name + strlen(name), suffix, strlen(suffix) + 1);
        memcpy(name + strlen(name), s_4d3a5c, strlen(s_4d3a5c) + 1);
    }

    size_t name_size = strlen(name) + 1;
    memcpy(a_4c68b8, name, name_size);
    return (uint32_t)name_size;
}

/* 0x465630 */
uint32_t ObjUntyped::ScreenStats_Construct(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x465630);

    struct Game *g = g_game;
    const struct Rec462e70 *desc = (const struct Rec462e70 *)a_4d2f58;
    struct Obj6a5944 *out;
    uint32_t v1;
    uint32_t n;
    uint32_t i;

    if (g->net_role == 0) {
        List4fe4c0_GetCurrentSubRecord();
        ((struct ObjUntyped *)((void *)(intptr_t)List4fe4c0_GetCurrentEntryPtr()))->Game_SetStateThreeAndSaveAsf_418d90();
        v1 = g_6a6488_Get();
        if (g->field_0x020 != 0) {
            n = 1;
            while (g_playerName[n - 1] != '\0') {
                n++;
            }
            for (i = 0; i < n; i++) {
                g_playerNames[v1][i] = g_playerName[i];
            }
            UpdatePlayerStats(-1, 2, 0);
            SavePlayerStats((int32_t)v1, (uint16_t)g->key);
        } else if (g->running_from_cdrom == 0) {
            desc = (const struct Rec462e70 *)a_4d30d8;
        }
    }

    ((struct ObjUntyped *)(s_4bcc60))->DriveManager_ChdirDotThenPath();
    Outcome_BuildBitmapName(g->field_0x020, (int32_t)(g->net_role == 0));

    out = Obj6a5944_Create((uint32_t)(uintptr_t)desc->field_0x004, desc->field_0x000);
    *(struct Obj6a5944 **)arg_1 = out;
    out->state_index = 0x10;
    Obj6a5944_CreateChildrenFromDescriptor(out, desc);
    out->needs_redraw = 1;
    g_505d04 = 1;
    ((struct ObjUntyped *)(1))->SetSubState_420610();

    return 0;
}

/* 0x465740 */
uint32_t ObjUntyped::ReleaseHeldAndSetSubState0Return1_465740(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x465740);
    ((struct ObjUntyped *)((void *)arg_1))->Obj462740_ReleaseHeldAndSetSubState0();
    return 1;
}

/* 0x465750 */
uint32_t Game_SetStateOrAdvanceMapEntry_465750(void)
{
    AM_TRACE(0x465750);
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    Audio_ReleaseAllEntries();
    ((struct Game *)(g_game))->GameState_SetSubState(0);
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)g_main_wnd->hwnd))->Audio_Open();
    if (g_game->net_role == 1) {
        ((struct Game *)(g_game))->Game_SetState(3);
        Nop_434880();
        Nop_434870();
        ((struct ObjUntyped *)(6))->Obj6a5944_CallStateHandler();
        return 0;
    }
    if (g_game->net_role != 2) {
        List4fe4c0_GetCurrentSubRecord();
        List4fe4c0_GetCurrentEntryPtr();
        ((struct ObjUntyped *)(List4fe4c0_GetCurrentEntryPtr()))->Game_SetStateThreeAndSaveAsf_418d90();
        if (g_game->field_0x020 == 0) {
            g_6a6488_Get();
            SaveAsf(g_game->key, 1, g_game->record_id, 0);
            ((struct Game *)(g_game))->Game_SetState(-1);
            ((struct Game *)(g_game))->GameState_SetSubState(3);
            ((struct Game *)(g_game))->Game_SetState(4);
            g_4fe464 = 0;
            return 0;
        }
        Game_AdvanceToNextMapEntry_466180();
        g_4fe464 = 0;
        return 0;
    }
    ((struct Game *)(g_game))->Game_SetState(3);
    Nop_434880();
    Nop_434870();
    ((struct ObjUntyped *)(5))->Obj6a5944_CallStateHandler();
    return 0;
}

/* 0x465840 */
uint32_t Obj6a5050_PostWmCloseAndResetState(void)
{
    AM_TRACE(0x465840);
    HWND hwnd = g_main_wnd->hwnd;
    PostMessageA(hwnd, 0x10, 0, 0);
    Obj6a5050_SetState(NULL, 0);
    return 1;
}

/* 0x465870 */
uint32_t GameState_EnterStatSubState(void)
{
    AM_TRACE(0x465870);
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(a_4c60a0);
    ((struct ObjUntyped *)((int32_t)g_main_wnd))->CMainFrame_4089d0((uint32_t)ScreenStats_KeyCallback_45c390);
    ((struct CMainFrame *)((int32_t)g_main_wnd))->CMainFrame_4088a0();
    ((struct ObjUntyped *)(0x10))->Obj6a5944_CallStateHandler();
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    return 0;
}

/* 0x4658b0 */
uint32_t GameState_ResetScreenAndInstallHandlerTableBySubState(void)
{
    AM_TRACE(0x4658b0);

    struct Obj6a5944 *screen = g_lobby;
    if (screen != NULL) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)screen))->Obj462740_ReleaseEntriesAndFree();
        g_lobby = NULL;
    }

    DDraw_BltBackToPrimary();
    Arr6a4f60_FreeAll_45da90();

    void *table = (((struct Game *)(g_game))->GameState_GetSubState() == 2)
        ? (void *)g_data_4d00b8 : (void *)g_data_4d0090;
    ((struct CMainFrame *)((int32_t)g_main_wnd))->CMainFrame_fn_4088e0(table);
    ((struct ObjUntyped *)((struct GameWnd *)g_main_wnd))->CMainFrame_4089d0(0);
    ((struct ObjUntyped *)((struct GameWnd *)g_main_wnd))->CMainFrame_4088c0();
    return ((struct ObjUntyped *)((uint32_t)(uintptr_t)g_main_wnd->hwnd))->Audio_Open();
}

/* 0x465920 */
uint32_t ScreenPlayOptions_Enter(void)
{
    AM_TRACE(0x465920);
    DDraw_BltBackToPrimary();
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(a_4c5ee8);
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4089d0((unsigned int)(HandlerTable4c5ee8_KeyCallback_45be40));
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4088a0();
    ((struct ObjUntyped *)(0xb))->Obj6a5944_CallStateHandler();
    ((struct ObjUntyped *)(0x1))->SetSubState_420610();
    return 0;
}

/* 0x465970 */
uint32_t G6a5944_ReleaseAndClear(void)
{
    AM_TRACE(0x465970);
    if (g_lobby != 0) {
        ((struct ObjUntyped *)(g_lobby))->Obj462740_ReleaseEntriesAndFree();
        g_lobby = 0;
    }
    return 0;
}

/* 0x465990 */
uint32_t ObjUntyped::Screen_CreateInputBindingRows_Variant0(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x465990);
    uint32_t eax;
    uint32_t esi;
    void *edi;

    ((struct ObjUntyped *)((int32_t)s_4abbd0))->DriveManager_ChdirDotThenPath();
    eax = ((struct Game *)(g_game))->Game_GetState();
    if (eax == 5) {
        DDraw_BltBackToPrimary();
        edi = a_4d2958;
    } else {
        edi = a_4d1ed8;
    }
    esi = (unsigned int)(Obj6a5944_Create((uint32_t)edi + 4, *(uint16_t *)edi));
    Obj6a5944_CreateChildrenFromDescriptor((struct Obj6a5944 *)(esi), (const struct Rec462e70 *)((int32_t)edi));
    Input_SetAllBindingRowTexts((struct Obj6a5944 *)(esi), 0, 1);
    ((struct NetConnection *)esi)->field_0x010 = 1;
    *(uint32_t *)arg_1 = esi;
    ((struct ObjUntyped *)(1))->SetSubState_420610();
    return 0;
}

/* 0x465a00 */
uint32_t ObjUntyped::Screen_CreateInputBindingRows_Variant1(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x465a00);

    void *ebx = arg_1;
    void *edi;
    struct Obj6a5944 *esi;

    ((struct ObjUntyped *)((int32_t)s_4abbd0))->DriveManager_ChdirDotThenPath();
    if (((struct Game *)(g_game))->Game_GetState() == 5) {
        DDraw_BltBackToPrimary();
        edi = a_4d2ad8;
    } else {
        edi = a_4d2058;
    }

    uint16_t dx = *(uint16_t *)edi;
    esi = Obj6a5944_Create((uint32_t)(((char *)edi) + 4), dx);
    Obj6a5944_CreateChildrenFromDescriptor(esi, (const struct Rec462e70 *)((int32_t)edi));
    Input_SetAllBindingRowTexts(esi, 1, 1);
    ((struct NetConnection *)esi)->field_0x010 = 1;
    *(void **)ebx = esi;
    ((struct ObjUntyped *)(1))->SetSubState_420610();

    return 0;
}

/* 0x465a70 */
uint32_t ObjUntyped::Screen_CreateInputBindingRows_Variant2(void)
{
    void * slot = (void *)this;
    AM_TRACE(0x465a70);
    const struct Rec462e70 *desc;
    struct Obj6a5944 *obj;

    ((struct ObjUntyped *)((int32_t)s_4abbd0))->DriveManager_ChdirDotThenPath();
    if (((struct Game *)(g_game))->Game_GetState() == 5) {
        DDraw_BltBackToPrimary();
        desc = (const struct Rec462e70 *)a_4d2c58;
    } else {
        desc = (const struct Rec462e70 *)a_4d21d8;
    }
    obj = Obj6a5944_Create((uint32_t)&desc->field_0x004, desc->field_0x000);
    Obj6a5944_CreateChildrenFromDescriptor(obj, desc);
    Input_SetAllBindingRowTexts(obj, 2, 1);
    obj->needs_redraw = 1;
    *(struct Obj6a5944 **)slot = obj;
    ((struct ObjUntyped *)(1))->SetSubState_420610();
    return 0;
}

/* 0x465ae0 */
uint32_t AM_FASTCALL Input_SetAllBindingRowTexts(struct Obj6a5944 *context, uint32_t mode, int32_t move)
{
    AM_TRACE(0x465ae0);
    enum {
        FIRST_BINDING_GROUP = 3,
        SECOND_BINDING_GROUP = 35,
        BINDING_LINE_SPACING = 14,
    };

    int32_t group_index = 0;
    for (int32_t i = 0; g_4d0710_bindings[i].code != 0; ++i) {
        struct Obj45cc50 *group = context->children[FIRST_BINDING_GROUP + group_index];
        if (group == NULL)
            continue;
        Input_SetBindingRowText((intptr_t)group, mode, i);
        if (move != 0) {
            POINTS offset = {0, (int16_t)(group_index * BINDING_LINE_SPACING)};
            TranslatePositionFields_45ded0((intptr_t)group, &offset, 1);
        }
        ++group_index;
    }

    group_index = 0;
    for (int32_t i = 0; g_4d0380_bindings[i].code != 0; ++i) {
        struct Obj45cc50 *group = context->children[SECOND_BINDING_GROUP + group_index];
        if (group == NULL)
            continue;
        KeyBinding_SetRowText_465e00((intptr_t)group, mode, i);
        if (move != 0) {
            POINTS offset = {0, (int16_t)(group_index * BINDING_LINE_SPACING)};
            TranslatePositionFields_45ded0((intptr_t)group, &offset, 1);
        }
        ++group_index;
    }
    return 0;
}

/* 0x465be0 */
uint32_t AM_FASTCALL Input_SetAllBindingRowTexts_465be0(struct Obj6a5944 *arg_1, uint32_t arg_2, int32_t arg_3)
{
    struct InputBindingRecord *row;
    struct Obj45cc50 **slot;
    uint16_t cell[2];
    int32_t row_index;
    int32_t nonzero_count;
    int32_t entry;

    AM_TRACE(0x465be0);

    row = (struct InputBindingRecord *)a_4d0a40;
    if (row->code == 0) {
        return 0;
    }

    cell[0] = 0;
    cell[1] = 0;
    row_index = 0;
    nonzero_count = 0;
    slot = &arg_1->children[3];

    do {
        entry = (int32_t)(uintptr_t)*slot;
        if (entry != 0) {
            cell[1] = (uint16_t)(nonzero_count * 7 * 2);
            Input_SetBindingRowText(entry, (int32_t)arg_2, row_index);
            if (arg_3 != 0) {
                TranslatePositionFields_45ded0(entry, cell, 1);
            }
            slot++;
            nonzero_count++;
        }
        row_index++;
        row++;
    } while (row->code != 0);

    return 0;
}

/* 0x465c70 */
uint32_t AM_FASTCALL Input_SetBindingRowText(int32_t arg_1, int32_t arg_2, int32_t arg_3)
{
    AM_TRACE(0x465c70);
    struct Obj45cc50 *row = (struct Obj45cc50 *)(intptr_t)arg_1;
    uint32_t mode = (uint32_t)arg_2;
    struct Obj6a5050 *key_text = (struct Obj6a5050 *)row->children[1];
    struct Obj6a5050 *extra_text = (struct Obj6a5050 *)row->children[0];
    const struct InputBindingRecord *record;
    uint8_t extra_key = 0;
    uint8_t key;
    const char *name;

    switch (mode) {
    case 0:
        record = &g_4d0710_bindings[arg_3];
        extra_key = record->key_codes[1];
        key = record->key_codes[2];
        break;
    case 1:
        record = &g_4d0710_bindings[arg_3];
        extra_key = record->key_codes[1];
        key = record->key_codes[3];
        break;
    case 2:
        record = &g_4d0710_bindings[arg_3];
        extra_key = record->key_codes[1];
        key = record->key_codes[0];
        break;
    case 3:
        record = &g_4d0a40_bindings[arg_3];
        key = record->key_codes[0];
        break;
    default:
        return (uint32_t)(uintptr_t)key_text;
    }

    if (record->label[0] != 0)
        SetTextFromStringOrResource(row, (char *)record->label);

    if (mode == 3)
        name = (const char *)(uintptr_t)((struct ObjUntyped *)(key))->Input_JoystickButtonName();
    else
        name = (const char *)(uintptr_t)((struct ObjUntyped *)(key))->Input_KeyName();

    if (name != 0) {
        Obj6a5050_SetField038_45eac0(key_text, (uint32_t)arg_3);
        SetText_45e6f0(key_text, (char *)name);
    }

    if (extra_key != 0 && mode != 3) {
        char *extra_name = ((char **)a_4cf940)[extra_key];
        if (extra_name != 0)
            SetText_45e6f0(extra_text, extra_name);
        Flags_ClearMaskBitsOrZero(extra_text, 1);
        extra_text->needs_redraw = 1;
    }

    ClearBits_45cdd0(row, 0x8000000);
    row->needs_redraw = 1;
    Flags_ClearMaskBitsOrZero(key_text, 1);
    key_text->needs_redraw = 1;
    return 0;
}

/* 0x465e00 */
uint32_t AM_FASTCALL KeyBinding_SetRowText_465e00(int32_t arg_1, uint32_t arg_2, int32_t arg_3)
{
    AM_TRACE(0x465e00);
    struct Obj45cc50 *row = (struct Obj45cc50 *)(uintptr_t)arg_1;
    struct Obj6a5050 *slot1 = (struct Obj6a5050 *)row->children[1];
    struct Obj6a5050 *slot0 = (struct Obj6a5050 *)row->children[0];
    const struct InputBindingRecord *rec;
    uint8_t key;
    uint8_t extra_key;
    uint32_t key_arg_hi = (uint32_t)(uintptr_t)slot0;
    uint32_t key_name;

    if (arg_2 > 3) {
        return 0;
    }

    rec = &g_4d0380_bindings[arg_3];
    switch (arg_2) {
    case 0:
        key = rec->key_codes[2];
        extra_key = rec->key_codes[1];
        break;
    case 1:
        extra_key = rec->key_codes[1];
        key = rec->key_codes[3];
        break;
    case 2:
        key = rec->key_codes[0];
        extra_key = rec->key_codes[1];
        break;
    default:
        return 0;
    }

    if (rec->label != NULL && rec->label[0] != '\0') {
        SetTextFromStringOrResource(row, (char *)rec->label);
        key_arg_hi = (uint32_t)arg_1;
    }

    key_name = ((struct ObjUntyped *)((key_arg_hi & ~0xffu) | key))->Input_KeyName();
    if (key_name != 0) {
        Obj6a5050_SetField038_45eac0(slot1, (uint32_t)arg_3 | 0x80000000u);
        SetText_45e6f0(slot1, (char *)(uintptr_t)key_name);
    }

    if (extra_key != 0) {
        char *extra_name = ((char **)a_4cf940)[extra_key];
        if (extra_name != NULL) {
            SetText_45e6f0(slot0, extra_name);
        }
        Flags_ClearMaskBitsOrZero(slot0, 1);
        slot0->needs_redraw = 1;
    }

    ClearBits_45cdd0(row, 0x8000000u);
    row->needs_redraw = 1;
    Flags_ClearMaskBitsOrZero(slot1, 1);
    slot1->needs_redraw = 1;
    return 0;
}

/* 0x465f30 */
char * ObjUntyped::KeyBinding_FindNameByScanCode(void)
{
    char arg_1 = (char)this;
    AM_TRACE(0x465f30);
    uint32_t eax = 0;
    uint32_t esi = (uint32_t)(uint8_t)arg_1;
    uint32_t edi = 0;
    uint32_t edx;

    do {
        edx = esi & 0xff;
        edx = edx + edx * 2;
        edx = edx << 3;
        if (((void **)a_4d0710)[edx / sizeof(void *)] == NULL) {
            break;
        }
        if (((char *)a_4d0724)[edx] == arg_1) {
            edi = 1;
        } else {
            eax++;
            esi = (uint32_t)(uint8_t)eax;
        }
    } while (edi == 0);

    if (edi != 0) {
        eax = esi & 0xff;
        eax = eax + eax * 2;
        eax = eax * 8 + (uint32_t)s_4d0714;
        return (char *)eax;
    }

    return (char *)0x0;
}

/* 0x465f90 */
char * ObjUntyped::ActionTable4d0380_GetNameByCodeByte(void)
{
    char arg_1 = (char)this;
    AM_TRACE(0x465f90);

    uint32_t idx = 0;
    uint32_t edi = 0;

    const struct InputBindingRecord *table = g_4d0380_bindings;
    const uint8_t *field14 = (const uint8_t *)a_4d0394;
    const char *labels = s_4d0384;

    for (;;) {
        uint32_t i = idx & 0xFF;

        if (table[i].code == 0) {
            break;
        }

        if (field14[i * 24] == (uint8_t)arg_1) {
            edi = 1;
            break;
        }

        idx++;
    }

    if (edi != 0) {
        uint32_t i = idx & 0xFF;
        return (char *)(labels + i * 24);
    }

    return NULL;
}

/* 0x465ff0 */
uint32_t ObjUntyped::Screen_CreateJoystickToggle(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x465ff0);
    struct Obj6a5944 *eax_4626f0;
    uint32_t eax;
    uint16_t dx;
    void *edi;
    void *esi;

    ((struct ObjUntyped *)(s_4abbd0))->DriveManager_ChdirDotThenPath();
    eax = ((struct Game *)(g_game))->Game_GetState();
    if (eax == 5) {
        DDraw_BltBackToPrimary();
        edi = a_4d2dd8;
    } else {
        edi = a_4d2358;
    }
    eax = g_joystickOn;
    g_4cc0c8 = (uint32_t)s_4bd4a8;
    if (eax == 0) {
        g_4cc0c8 = (uint32_t)s_4bd490;
    }
    dx = *(uint16_t *)edi;
    eax_4626f0 = Obj6a5944_Create((uint32_t)(((char *)edi) + 4), dx);
    esi = eax_4626f0;
    Obj6a5944_CreateChildrenFromDescriptor((struct Obj6a5944 *)(esi), (const struct Rec462e70 *)((int32_t)edi));
    Input_SetAllBindingRowTexts_465be0((struct Obj6a5944 *)((int32_t)esi), 3, 1);
    ((struct Obj6a5944 *)esi)->needs_redraw = 1;
    *(void **)arg_1 = esi;
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    return 0;
}

/* 0x466080 */
uint32_t AM_FASTCALL SetTextInt_466080(struct Obj45cc50 *arg_1, uint32_t arg_2)
{
    char buf[8];

    AM_TRACE(0x466080);
    lib_sprintf(buf, (const char *)a_4d3a7c, arg_2);
    SetThisB0ToEdxReturnZero_45cfa0(arg_1, 0);
    Obj45cc50_SetField0xb4_AndReturn0_45cfc0(arg_1, 0);
    Obj45cc50_SetField0xb8_AndReturn0_45cfe0(arg_1, 0xf);
    return SetTextFromStringOrResource(arg_1, &buf[4]);
}

/* 0x4660d0 */
uint32_t ObjUntyped::Stats_DeleteAsfFiles(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4660d0);
    char pattern[32];
    WIN32_FIND_DATAA find_data;
    HANDLE hFind;
    int found;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b2d88))->DriveManager_ChdirDotThenPath();
    lib_sprintf(pattern, s_4d3a80, (const char *)(uintptr_t)arg_1);
    hFind = imp_FindFirstFileA(pattern, &find_data);
    found = (hFind != INVALID_HANDLE_VALUE);
    if (found) {
        do {
            imp_DeleteFileA(find_data.cFileName);
        } while (imp_FindNextFileA(hFind, &find_data) != 0);
        imp_FindClose(hFind);
    }
    return ((struct ObjUntyped *)((void *)(uintptr_t)arg_1))->Table6a63e8_ClearEntryMatchingString();
}

/* 0x466160 */
void * ObjUntyped::ScreenState_Name(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x466160);
    void *result = (void *)g_4d3700;
    if (arg_1 != -1) {
        result = ((void * *)a_4d3708)[arg_1];
    }
    return result;
}

/* 0x466180 */
uint32_t Game_AdvanceToNextMapEntry_466180(void)
{
    char name[32];
    struct AiDefaultLeafRecord *leaf;

    AM_TRACE(0x466180);
    if (List4fe4c0_AdvanceToNextEntry() != 0) {
        Audio_OpenAndDispatchPendingFlags();
        g_game->mission_selected = 0;
        ((struct ObjUntyped *)(1))->Audio_StartOrStopSoundOfTable4fe4c0Entry();
        if (g_game->net_role == 0) {
            ((struct Game *)(g_game))->GameState_SetSubState(1);
            g_game->input_delay = 2;
            g_game->on_input_delay_done = Game_SetFlagsAndSendPacket_441ef0;
        } else {
            ((struct Game *)(g_game))->GameState_SetSubState(2);
        }
        if (((struct Game *)(g_game))->Game_GetState() != 5)
            ((struct Game *)(g_game))->Game_SetState(5);
        return 1;
    }
    ((struct ObjUntyped *)(-1))->Obj6a5944_CallStateHandler();
    if (List4fe4c0_AdvanceToNextEntryAndSaveAsf() == 0)
        List4fe4c0_AdvanceToNextRecord();
    ((struct ObjUntyped *)(-1))->Obj6a5944_CallStateHandler();
    g_game->mission_selected = 1;
    leaf = (struct AiDefaultLeafRecord *)(uintptr_t)List4fe4c0_GetCurrentEntryPtr();
    strcpy(name, leaf->mission_string);
    strcpy(name + strlen(name), s_4d3a38);
    ((struct ObjUntyped *)(&g_game->map_name))->CString_AssignSz(name);
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4094b0();
    return 1;
}
