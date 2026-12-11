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

#include "hybrid/122_btn.h"

/* 0x462f70 */
AM_THISCALL uint32_t UI_ReportMissingFile(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x462f70);
    struct CString local_str;
    uint32_t local_flags;
    uint32_t prev_fs;

    prev_fs = __readfsdword(0);
    __writefsdword(0, &prev_fs - 4);

    local_flags = 0;
    CString_Construct(&local_str);
    local_flags = 1;
    Table4d8108_MuteActiveCategories();

    CString_AssignSz(&local_str, s_4d3a30);
    lib_CString_operator_const_CString(&local_str);
    CString_AssignSz(&local_str, s_4d3a1c);

    UI_RunModalDialog_409780(lib_CString_operator_LPCSTR((char *)(&local_str)), 0);

    Obj6a5050_SetState((struct Obj6a5050 *)(&local_str), arg_1);
    Obj6a5944_SetFlagsOnAllGroupsAndItems();
    Audio_OpenAndDispatchPendingFlags();

    local_flags = 0;
    CString_Destruct(&local_str);
    local_flags = 0xffffffff;
    CString_Destruct(&local_str);

    __writefsdword(0, prev_fs);

    return arg_2;
}

/* 0x463030 */
AM_THISCALL uint32_t Audio_MuteFindCdromOpen_463030(struct Obj6a5050 *self)
{
    AM_TRACE(0x463030);
    (void)self;

    Table4d8108_MuteActiveCategories();
    DriveManager_FindCdromByVolumeLabel(&g_drive_manager, NULL);
    Audio_OpenAndDispatchPendingFlags();
    return 1;
}

/* 0x4630a0 */
AM_THISCALL uint32_t BootCamp_Load_4630a0(struct Obj6a5050 *self)
{
    AM_TRACE(0x4630a0);
    char name[0x40];

    if (Audio_MuteFindCdromOpen_463030(self) == 0)
        return 1;

    Audio_StartOrStopFixedSound(1);
    DriveManager_ChdirDotThenPath((int32_t)(uintptr_t)s_4abdc0);
    Ai_LoadResource(s_4d3a40);

    g_game->net_role = 0;
    g_leafEntryIndex = 0;
    g_subRecordIndex = 0;
    g_currentEntryIndex = 0;
    struct AiDefaultRecord *record = g_4fe4c0_table[0];
    g_6a5a90 = (uint32_t)(uintptr_t)record;
    g_game->record_id = record->record_id;
    record = (struct AiDefaultRecord *)(uintptr_t)g_6a5a90;
    struct AiDefaultSubRecord *sub = &record->sub_entries[g_subRecordIndex];
    g_game->sub_record_id = sub->key;
    struct AiDefaultLeafRecord *leaf = &sub->leaf_entries[g_leafEntryIndex];
    g_game->key = leaf->key;
    g_game->mission_selected = 1;
    g_game->boot_camp_active = 1;

    strcpy(name, leaf->mission_string);
    strcpy(name + strlen(name), s_4d3a38);
    CString_AssignSz(&g_game->map_name, name);

    DriveManager_ChdirDotThenPath((int32_t)(uintptr_t)s_4b03f0);
    if (File_Exists(g_game->map_name.data)) {
        Obj6a5944_CallStateHandler(-1);
        DDraw_ColorFillPrimary();
        CMainFrame_4094b0(g_main_wnd);
    } else {
        CString copy;
        lib_CString_CString_const_CString(&copy, &g_game->map_name);
        UI_ReportMissingFile((uint32_t)(uintptr_t)self, (uint32_t)(uintptr_t)copy.data);
    }

    return 1;
}

/* 0x463250 */
AM_THISCALL uint32_t Obj_SetBit800CallStateHandlerAfterAudio463030_463250(void * arg_1)
{
    AM_TRACE(0x463250);
    uint32_t result = Audio_MuteFindCdromOpen_463030((uint32_t)arg_1);
    if (result != 0) {
        uint32_t val = *(uint32_t *)arg_1;
        val |= 0x800;
        *(uint32_t *)arg_1 = val;
        Obj6a5944_CallStateHandler(3);
        g_game->net_role = 0;
    }
    return 1;
}

/* 0x463280 */
uint32_t Multi_RunDialogThenEnterHostOrRemoteScreen(void)
{
    AM_TRACE(0x463280);
    int32_t result;

    g_lobby->modal_dialog_active = 1;
    DDraw_FlipToGDISurface();
    Audio_Close();

    if (GetObj4b4188Field2a8_426ef0() == 0) {
        result = CMainFrame_4095d0((uint32_t)(uintptr_t)g_main_wnd);
    } else if (Net_HasDirectPlayInterface() != 0) {
        result = 0x3f9;
    } else {
        result = Dialog44f710_RunModalLoop();
    }

    Audio_Open((uint32_t)(uintptr_t)g_main_wnd->hwnd);
    g_lobby->modal_dialog_active = 0;
    MainFrame_ClearGameFlagsAndRestoreSurfaces(g_main_wnd);

    if (result != 0x3f9) {
        Obj6a5944_CallStateHandler(0);
        return 1;
    }

    if (g_obj_4b4188->is_host != 0) {
        g_game->net_role = 1;
        Obj6a5944_CallStateHandler(5);
    } else {
        g_game->net_role = 2;
        Obj6a5944_CallStateHandler(6);
    }
    return 1;
}

/* 0x463370 */
uint32_t Btn_Options_463370(void)
{
    AM_TRACE(0x463370);
    Obj6a5944_CallStateHandler(7);
    return 1;
}

/* 0x463380 */
uint32_t Game_HandleEscapeKey(void)
{
    AM_TRACE(0x463380);
    if (GameState_GetSubState(g_game) == 2 && g_4b8a88 == 2U) {
        return ObjSlots_MoveG6968b8ToFirstFreeSlotAndSelectSlot0_43f670();
    }
    if (Obj6a5944_IsStateInSet() != 0U) {
        Game_ClearFlags(g_game, 8U);
        if (g_game->net_role != 0) {
            Net_SendPacket1_4254c0(0U, 8U);
        }
        return Game_InstallKeyHandlersAndResetInputDelay(0);
    }
    Obj6a5944_CallStateHandler(11);
    GameWnd_fn_4088e0(g_4d80fc, a_4c5ee8);
    CMainFrame_4089d0(g_main_wnd, (uint32_t)(uintptr_t)Cheat_ProcessKey);
    CMainFrame_4088a0(g_main_wnd);
    Cheat_ClearBuffer();
    DDraw_BltBackToPrimary();
    Game_SetFlags(g_game, 8U);
    if (g_game->net_role != 0) {
        Net_SendPacket1_4254c0(1U, 8U);
    }
    ReleaseLoopedAudio_418aa0();
    return SetSubState_420610(1);
}

/* 0x463450 */
uint32_t MainWnd_PostClose_463450(void)
{
    AM_TRACE(0x463450);
    Audio_ReleaseAllEntries();
    Obj6a5944_CallStateHandler(-1);
    GameWnd_fn_4088e0(g_main_wnd, 0);
    CMainFrame_4089d0(g_main_wnd, 0);
    CMainFrame_4088c0(g_main_wnd);
    DDraw_ClearBuffers();
    imp_PostMessageA(g_main_wnd->hwnd, 0x10, 0, 0);
    return 1;
}

/* 0x4634b0 */
AM_THISCALL uint32_t Btn_Back_4634b0(struct Game *self)
{
    AM_TRACE(0x4634b0);

    Audio_ReleaseGlobalIdEntries();

    if (Game_GetState(g_game) == 5) {
        DDraw_BltBackToPrimary();
    }

    Obj6a5944_CallStateHandler(self->sub_state);
    Audio_StartOrStopSwitch_4688a0(self->sub_state);

    return 1;
}

struct Obj4634f0 {
    uint8_t pad_0x00[0x38];
    int32_t field_0x38;
};
AM_FIELD_AT(struct Obj4634f0, field_0x38, 0x38);

/* 0x4634f0 */
AM_THISCALL uint32_t Btn_BackReloadKeyConfig_4634f0(const struct Obj4634f0 *this_ptr)
{
    AM_TRACE(0x4634f0);
    if (Obj6a5944_GetStateIndex() == 0x13u) {
        Input_LoadKeyConfig(2);
    }
    if (Game_GetState(g_game) == 5) {
        DDraw_BltBackToPrimary();
    }
    int32_t state = this_ptr->field_0x38;
    Obj6a5944_CallStateHandler(state);
    Audio_StartOrStopSwitch_4688a0(state);
    return 1u;
}

/* 0x463540 */
AM_THISCALL uint32_t Input_LoadKeyConfigThenCallStateHandler_463540(struct Trooper *self)
{
  AM_TRACE(0x463540);
  Input_LoadKeyConfig(3);
  if (Game_GetState(g_game) == 5) {
    DDraw_BltBackToPrimary();
  }
  int32_t state = self->field_0x038;
  Obj6a5944_CallStateHandler(state);
  Audio_StartOrStopSwitch_4688a0(state);
  return 1;
}

/* 0x463580 */
AM_THISCALL uint32_t Game_InstallKeyHandlersAndResetInputDelay(struct Obj463580This *arg_1)
{
    AM_TRACE(0x463580);
    SetSubState_420610(0);
    DDraw_BltBackToPrimary();
    Game_ClearFlags(g_game, 8);
    if (g_game->net_role != 0)
        Net_SendPacket1_4254c0(0, 8);
    if (arg_1 != NULL)
        Obj6a5944_CallStateHandler(arg_1->state_index);
    if (GameState_GetSubState(g_game) == 2)
        CMainFrame_fn_4088e0(g_main_wnd, g_data_4d00b8);
    else
        CMainFrame_fn_4088e0(g_main_wnd, g_data_4d0090);
    CMainFrame_4089d0(g_main_wnd, 0);
    CMainFrame_4088c0(g_main_wnd);
    Audio_StartOrStopSoundOfTable4fe4c0Entry(0);
    g_game->input_delay = (int32_t)(imp_GetTickCount() + 0x64);
    g_4fe464 = 0;
    return 1;
}

/* 0x463630 */
uint32_t ControlsDeviceScreen_ApplyConfigAndReturnToOptions(void)
{
    AM_TRACE(0x463630);
    SetSubState_420610(0);
    DDraw_BltBackToPrimary();
    uint32_t eax;
    eax = Obj6a5944_GetStateIndex();
    eax -= 0x11;
    if (eax == 0) {
        eax = 0;
        goto	L_463666;
    }
    eax--;
    if (eax == 0) {
        eax = 1;
        goto	L_463666;
    }
    eax--;
    if (eax != 0) {
        eax = 1;
        goto	L_463694;
    }
    eax = 2;
L_463651:
    Input_WriteKeyConfig(eax);
    eax = 2;
L_463666:
    Input_SetControlConfig((char *)eax);
    Rows4d0be4_CopyByteFromMatchingRows();
    eax = Game_GetState(g_game);
    if (eax != 5) {
        eax = 7;
        goto	L_463685;
    }
    eax = 0xb;
L_463685:
    Obj6a5944_CallStateHandler(eax);
    if (eax == 0xb) {
        Audio_OpenAndDispatchPendingFlags();
    }
    eax = 1;
L_463694:
    return eax;
}

/* 0x4636b0 */
AM_THISCALL uint32_t Btn_TypicalConfig_4636b0(uint32_t arg_1)
{
    AM_TRACE(0x4636b0);
    uint32_t ecx = 0;
    Input_SelectBindingByteAndRefreshRows(ecx);
    Obj6a5944_SetFlagsOnAllGroupsAndItems();
    uint32_t edx = 0;
    Obj6a5050_SetState((struct Obj6a5050 *)(arg_1), edx);
    return 1;
}

/* 0x4636d0 */
AM_THISCALL uint32_t RefreshInputRowsSetFlagsSetState_4636d0(uint32_t arg_1)
{
    AM_TRACE(0x4636d0);
    Input_SelectBindingByteAndRefreshRows(1);
    Obj6a5944_SetFlagsOnAllGroupsAndItems();
    Obj6a5050_SetState((struct Obj6a5050 *)(arg_1), 0);
    return 1;
}

/* 0x463700 */
AM_THISCALL uint32_t Btn_ResetToDefaults_463700(uint32_t arg_1)
{
    AM_TRACE(0x463700);
    uint32_t esi = arg_1;
    uint32_t eax;

    Input_SelectBindingByteAndRefreshRows(3);

    Obj6a5944_SetFlagsOnAllGroupsAndItems();

    eax = Obj6a5050_SetState((struct Obj6a5050 *)esi, 0);

    return 1;
}

/* 0x463730 */
AM_THISCALL uint32_t Input_ToggleJoystickOn(struct Obj6a5050 *this)
{
    AM_TRACE(0x463730);

    g_joystickOn ^= 1;

    Input_SaveJoystickOn();

    const char *src;
    if (g_joystickOn == 0) {
        src = s_4bd490;
    } else {
        src = s_4bd4a8;
    }

    const char *p = src;
    while (*p) {
        p++;
    }
    uint32_t len_plus_1 = (uint32_t)(p - src) + 1;

    char *dest = &this->field_0x044[0];
    const char *src_ptr = src;

    uint32_t dwords = len_plus_1 >> 2;
    while (dwords--) {
        *(uint32_t *)dest = *(uint32_t *)src_ptr;
        dest += 4;
        src_ptr += 4;
    }

    uint32_t bytes = len_plus_1 & 3;
    while (bytes--) {
        *dest++ = *src_ptr++;
    }

    Obj6a5944_SetFlagsOnAllGroupsAndItems();

    Obj6a5050_SetState(this, 0);

    return 1;
}

/* 0x4637a0 */
uint32_t Btn_Cancel_4637a0(void)
{
    AM_TRACE(0x4637a0);
    if (Game_GetState(g_game) == 5) {
        Audio_OpenAndDispatchPendingFlags();
        Obj6a5944_CallStateHandler(-1);
        return 1;
    }
    Obj6a5944_CallStateHandler(0);
    GameState_SetSubState(g_game, 0);
    Game_SetState(g_game, 3);
    return 1;
}

/* 0x4637f0 */
uint32_t Input_SaveAndReloadKeyConfig(void)
{
    AM_TRACE(0x4637f0);
    Input_WriteKeyConfig(0x3);
    Input_LoadKeyConfig(0x3);
    int state = Game_GetState(g_game);
    if (state == 0x5) {
        Obj6a5944_CallStateHandler(0xb);
        Audio_OpenAndDispatchPendingFlags();
        return 0x1;
    }
    Obj6a5944_CallStateHandler(0x7);
    return 0x1;
}

typedef uint32_t (AM_FASTCALL *Callback463840)(struct Obj6a5944 *);

struct Rec4d3560 {
  Callback463840 field_0x00;
  uint8_t unknown_0x04[0x10];
};

AM_FIELD_AT(struct Rec4d3560, field_0x00, 0x0);
AM_STATIC_ASSERT(sizeof(struct Rec4d3560) == 0x14, "Rec4d3560 stride");

/* 0x463840 */
uint32_t Obj6a5944_CallCallbackThenFn4206a0(void)
{
  struct Obj6a5944 *ctx;
  Callback463840 callback;

  AM_TRACE(0x463840);
  ctx = g_lobby;
  if (ctx == NULL) {
    return 0;
  }
  callback = AM_AT(const struct Rec4d3560,
          (uint32_t)(uintptr_t)a_4d3560 + (uint32_t)ctx->state_index * 0x14u)
         .field_0x00;
  if (callback != NULL) {
    callback(ctx);
  }
  return Gfx_RefreshSavedRectThenBlt();
}

typedef void (AM_FASTCALL *Callback463870)(struct Obj6a5944 *);

struct Rec4d3564 {
    Callback463870 field_0x00;
    uint8_t unknown_0x04[0x10];
};

AM_FIELD_AT(struct Rec4d3564, field_0x00, 0x0);
AM_STATIC_ASSERT(sizeof(struct Rec4d3564) == 0x14, "Rec4d3564 stride");

/* 0x463870 */
void Obj6a5944_CallCallback_463870(void)
{
    struct Obj6a5944 *ctx;
    Callback463870 callback;

    AM_TRACE(0x463870);

    ctx = g_lobby;
    if (ctx == NULL) {
        return;
    }

    callback = AM_AT(const struct Rec4d3564,
                     (uint32_t)(uintptr_t)a_4d3564 + (uint32_t)ctx->state_index * 0x14u)
                   .field_0x00;
    if (callback != NULL) {
        callback(ctx);
    }
}

typedef uint32_t (AM_THISCALL *Callback463890)(struct Obj6a5944 **);

struct Rec4d3568 {
    Callback463890 field_0x00;
    uint8_t unknown_0x04[0x10];
};
AM_FIELD_AT(struct Rec4d3568, field_0x00, 0x0);
AM_STATIC_ASSERT(sizeof(struct Rec4d3568) == 0x14, "Rec4d3568 stride");

/* 0x463890 */
AM_THISCALL uint32_t Obj6a5944_TailCallTableHandlerIfSet(int32_t arg_1)
{
    AM_TRACE(0x463890);
    {
        const struct Rec4d3568 *table = (const struct Rec4d3568 *)a_4d3568;
        Callback463890 callback = table[arg_1].field_0x00;
        if (callback != NULL) {
            return callback(&g_lobby);
        }
    }
    return 0;
}

/* 0x4638b0 */
uint32_t ScreenTable4d355c_Entry15_Empty_4638b0(void)
{
    AM_TRACE(0x4638b0);
    return 0;
}

/* 0x4638c0 */
uint32_t Obj6a5944_SetFlagsOnAllGroupsAndItems(void)
{
    AM_TRACE(0x4638c0);
    struct Obj6a5944 * ebx;
    ebx = g_lobby;
    if (ebx == NULL) {
        return 0;
    }
    int32_t count;
    count = ebx->count;
    if (count <= 0) {
        goto	skip_loop;
    }
    struct Obj45cc50 ** edi;
    edi = (struct Obj45cc50 **)&ebx->children;
    int32_t esi;
    esi = 0;
    do {
        Obj_SetField3cOfChildrenAndField9c_45df70((int32_t)edi[0]);
        esi++;
    } while (esi < count);
skip_loop:
    ebx->needs_redraw = 1;
    return 0;
}
