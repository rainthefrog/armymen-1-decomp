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
uint32_t ObjUntyped::UI_ReportMissingFile(uint32_t arg_2)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x462f70);
    struct CString local_str;
    uint32_t local_flags;
    uint32_t prev_fs;

    prev_fs = __readfsdword(0);
    __writefsdword(0, &prev_fs - 4);

    local_flags = 0;
    ((struct ObjUntyped *)(&local_str))->CString_Construct();
    local_flags = 1;
    Table4d8108_MuteActiveCategories();

    ((struct ObjUntyped *)(&local_str))->CString_AssignSz(s_4d3a30);
    lib_CString_operator_const_CString(&local_str);
    ((struct ObjUntyped *)(&local_str))->CString_AssignSz(s_4d3a1c);

    UI_RunModalDialog_409780(lib_CString_operator_LPCSTR((char *)(&local_str)), 0);

    Obj6a5050_SetState((struct Obj6a5050 *)(&local_str), arg_1);
    Obj6a5944_SetFlagsOnAllGroupsAndItems();
    Audio_OpenAndDispatchPendingFlags();

    local_flags = 0;
    ((struct ObjUntyped *)(&local_str))->CString_Destruct();
    local_flags = 0xffffffff;
    ((struct ObjUntyped *)(&local_str))->CString_Destruct();

    __writefsdword(0, prev_fs);

    return arg_2;
}

/* 0x463030 */
uint32_t Obj6a5050::Audio_MuteFindCdromOpen_463030(void)
{
    struct Obj6a5050 * self = this;
    AM_TRACE(0x463030);
    (void)self;

    Table4d8108_MuteActiveCategories();
    ((struct DriveManager *)(&g_drive_manager))->DriveManager_FindCdromByVolumeLabel(NULL);
    Audio_OpenAndDispatchPendingFlags();
    return 1;
}

/* 0x4630a0 */
uint32_t Obj6a5050::BootCamp_Load_4630a0(void)
{
    struct Obj6a5050 * self = this;
    AM_TRACE(0x4630a0);
    char name[0x40];

    if (((struct Obj6a5050 *)(self))->Audio_MuteFindCdromOpen_463030() == 0)
        return 1;

    ((struct ObjUntyped *)(1))->Audio_StartOrStopFixedSound();
    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4abdc0))->DriveManager_ChdirDotThenPath();
    ((struct ObjUntyped *)(s_4d3a40))->Ai_LoadResource();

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
    ((struct ObjUntyped *)(&g_game->map_name))->CString_AssignSz(name);

    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b03f0))->DriveManager_ChdirDotThenPath();
    if (((struct ObjUntyped *)(g_game->map_name.data))->File_Exists()) {
        ((struct ObjUntyped *)(-1))->Obj6a5944_CallStateHandler();
        DDraw_ColorFillPrimary();
        ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4094b0();
    } else {
        CString copy;
        ((struct ObjUntyped *)(&copy))->lib_CString_CString_const_CString(&g_game->map_name);
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->UI_ReportMissingFile((uint32_t)(uintptr_t)copy.data);
    }

    return 1;
}

/* 0x463250 */
uint32_t ObjUntyped::Obj_SetBit800CallStateHandlerAfterAudio463030_463250(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x463250);
    uint32_t result = ((struct Obj6a5050 *)((uint32_t)arg_1))->Audio_MuteFindCdromOpen_463030();
    if (result != 0) {
        uint32_t val = *(uint32_t *)arg_1;
        val |= 0x800;
        *(uint32_t *)arg_1 = val;
        ((struct ObjUntyped *)(3))->Obj6a5944_CallStateHandler();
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
        result = ((struct ObjUntyped *)((uint32_t)(uintptr_t)g_main_wnd))->CMainFrame_4095d0();
    } else if (Net_HasDirectPlayInterface() != 0) {
        result = 0x3f9;
    } else {
        result = Dialog44f710_RunModalLoop();
    }

    ((struct ObjUntyped *)((uint32_t)(uintptr_t)g_main_wnd->hwnd))->Audio_Open();
    g_lobby->modal_dialog_active = 0;
    ((struct CMainFrame *)(g_main_wnd))->MainFrame_ClearGameFlagsAndRestoreSurfaces();

    if (result != 0x3f9) {
        ((struct ObjUntyped *)(0))->Obj6a5944_CallStateHandler();
        return 1;
    }

    if (g_obj_4b4188->is_host != 0) {
        g_game->net_role = 1;
        ((struct ObjUntyped *)(5))->Obj6a5944_CallStateHandler();
    } else {
        g_game->net_role = 2;
        ((struct ObjUntyped *)(6))->Obj6a5944_CallStateHandler();
    }
    return 1;
}

/* 0x463370 */
uint32_t Btn_Options_463370(void)
{
    AM_TRACE(0x463370);
    ((struct ObjUntyped *)(7))->Obj6a5944_CallStateHandler();
    return 1;
}

/* 0x463380 */
uint32_t Game_HandleEscapeKey(void)
{
    AM_TRACE(0x463380);
    if (((struct Game *)(g_game))->GameState_GetSubState() == 2 && g_4b8a88 == 2U) {
        return ObjSlots_MoveG6968b8ToFirstFreeSlotAndSelectSlot0_43f670();
    }
    if (Obj6a5944_IsStateInSet() != 0U) {
        ((struct Game *)(g_game))->Game_ClearFlags(8U);
        if (g_game->net_role != 0) {
            Net_SendPacket1_4254c0(0U, 8U);
        }
        return ((struct Obj463580This *)(0))->Game_InstallKeyHandlersAndResetInputDelay();
    }
    ((struct ObjUntyped *)(11))->Obj6a5944_CallStateHandler();
    ((struct CMainFrame *)(g_4d80fc))->CMainFrame_fn_4088e0(a_4c5ee8);
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4089d0((uint32_t)(uintptr_t)Cheat_ProcessKey);
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4088a0();
    Cheat_ClearBuffer();
    DDraw_BltBackToPrimary();
    ((struct Game *)(g_game))->Game_SetFlags(8U);
    if (g_game->net_role != 0) {
        Net_SendPacket1_4254c0(1U, 8U);
    }
    ReleaseLoopedAudio_418aa0();
    return ((struct ObjUntyped *)(1))->SetSubState_420610();
}

/* 0x463450 */
uint32_t MainWnd_PostClose_463450(void)
{
    AM_TRACE(0x463450);
    Audio_ReleaseAllEntries();
    ((struct ObjUntyped *)(-1))->Obj6a5944_CallStateHandler();
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(0);
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4089d0(0);
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4088c0();
    DDraw_ClearBuffers();
    imp_PostMessageA(g_main_wnd->hwnd, 0x10, 0, 0);
    return 1;
}

/* 0x4634b0 */
uint32_t Game::Btn_Back_4634b0(void)
{
    struct Game * self = this;
    AM_TRACE(0x4634b0);

    Audio_ReleaseGlobalIdEntries();

    if (((struct Game *)(g_game))->Game_GetState() == 5) {
        DDraw_BltBackToPrimary();
    }

    ((struct ObjUntyped *)(self->sub_state))->Obj6a5944_CallStateHandler();
    ((struct ObjUntyped *)(self->sub_state))->Audio_StartOrStopSwitch_4688a0();

    return 1;
}

struct Obj4634f0 {
    uint8_t pad_0x00[0x38];
    int32_t field_0x38;
};
AM_FIELD_AT(struct Obj4634f0, field_0x38, 0x38);

/* 0x4634f0 */
uint32_t ObjUntyped::Btn_BackReloadKeyConfig_4634f0(void)
{
    const struct Obj4634f0 * this_ptr = (const struct Obj4634f0 *)this;
    AM_TRACE(0x4634f0);
    if (Obj6a5944_GetStateIndex() == 0x13u) {
        ((struct ObjUntyped *)(2))->Input_LoadKeyConfig();
    }
    if (((struct Game *)(g_game))->Game_GetState() == 5) {
        DDraw_BltBackToPrimary();
    }
    int32_t state = this_ptr->field_0x38;
    ((struct ObjUntyped *)(state))->Obj6a5944_CallStateHandler();
    ((struct ObjUntyped *)(state))->Audio_StartOrStopSwitch_4688a0();
    return 1u;
}

/* 0x463540 */
uint32_t Trooper::Input_LoadKeyConfigThenCallStateHandler_463540(void)
{
    struct Trooper * self = this;
  AM_TRACE(0x463540);
  ((struct ObjUntyped *)(3))->Input_LoadKeyConfig();
  if (((struct Game *)(g_game))->Game_GetState() == 5) {
    DDraw_BltBackToPrimary();
  }
  int32_t state = self->field_0x038;
  ((struct ObjUntyped *)(state))->Obj6a5944_CallStateHandler();
  ((struct ObjUntyped *)(state))->Audio_StartOrStopSwitch_4688a0();
  return 1;
}

/* 0x463580 */
uint32_t Obj463580This::Game_InstallKeyHandlersAndResetInputDelay(void)
{
    struct Obj463580This * arg_1 = this;
    AM_TRACE(0x463580);
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    DDraw_BltBackToPrimary();
    ((struct Game *)(g_game))->Game_ClearFlags(8);
    if (g_game->net_role != 0)
        Net_SendPacket1_4254c0(0, 8);
    if (arg_1 != NULL)
        ((struct ObjUntyped *)(arg_1->state_index))->Obj6a5944_CallStateHandler();
    if (((struct Game *)(g_game))->GameState_GetSubState() == 2)
        ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(g_data_4d00b8);
    else
        ((struct CMainFrame *)(g_main_wnd))->CMainFrame_fn_4088e0(g_data_4d0090);
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4089d0(0);
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4088c0();
    ((struct ObjUntyped *)(0))->Audio_StartOrStopSoundOfTable4fe4c0Entry();
    g_game->input_delay = (int32_t)(imp_GetTickCount() + 0x64);
    g_4fe464 = 0;
    return 1;
}

/* 0x463630 */
uint32_t ControlsDeviceScreen_ApplyConfigAndReturnToOptions(void)
{
    AM_TRACE(0x463630);
    ((struct ObjUntyped *)(0))->SetSubState_420610();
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
    ((struct ObjUntyped *)(eax))->Input_WriteKeyConfig();
    eax = 2;
L_463666:
    ((struct ObjUntyped *)((char *)eax))->Input_SetControlConfig();
    Rows4d0be4_CopyByteFromMatchingRows();
    eax = ((struct Game *)(g_game))->Game_GetState();
    if (eax != 5) {
        eax = 7;
        goto	L_463685;
    }
    eax = 0xb;
L_463685:
    ((struct ObjUntyped *)(eax))->Obj6a5944_CallStateHandler();
    if (eax == 0xb) {
        Audio_OpenAndDispatchPendingFlags();
    }
    eax = 1;
L_463694:
    return eax;
}

/* 0x4636b0 */
uint32_t ObjUntyped::Btn_TypicalConfig_4636b0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4636b0);
    uint32_t ecx = 0;
    ((struct ObjUntyped *)(ecx))->Input_SelectBindingByteAndRefreshRows();
    Obj6a5944_SetFlagsOnAllGroupsAndItems();
    uint32_t edx = 0;
    Obj6a5050_SetState((struct Obj6a5050 *)(arg_1), edx);
    return 1;
}

/* 0x4636d0 */
uint32_t ObjUntyped::RefreshInputRowsSetFlagsSetState_4636d0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4636d0);
    ((struct ObjUntyped *)(1))->Input_SelectBindingByteAndRefreshRows();
    Obj6a5944_SetFlagsOnAllGroupsAndItems();
    Obj6a5050_SetState((struct Obj6a5050 *)(arg_1), 0);
    return 1;
}

/* 0x463700 */
uint32_t ObjUntyped::Btn_ResetToDefaults_463700(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x463700);
    uint32_t esi = arg_1;
    uint32_t eax;

    ((struct ObjUntyped *)(3))->Input_SelectBindingByteAndRefreshRows();

    Obj6a5944_SetFlagsOnAllGroupsAndItems();

    eax = Obj6a5050_SetState((struct Obj6a5050 *)esi, 0);

    return 1;
}

/* 0x463730 */
uint32_t Obj6a5050::Input_ToggleJoystickOn(void)
{
    struct Obj6a5050 * self_ = this;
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

    char *dest = &self_->field_0x044[0];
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

    Obj6a5050_SetState(self_, 0);

    return 1;
}

/* 0x4637a0 */
uint32_t Btn_Cancel_4637a0(void)
{
    AM_TRACE(0x4637a0);
    if (((struct Game *)(g_game))->Game_GetState() == 5) {
        Audio_OpenAndDispatchPendingFlags();
        ((struct ObjUntyped *)(-1))->Obj6a5944_CallStateHandler();
        return 1;
    }
    ((struct ObjUntyped *)(0))->Obj6a5944_CallStateHandler();
    ((struct Game *)(g_game))->GameState_SetSubState(0);
    ((struct Game *)(g_game))->Game_SetState(3);
    return 1;
}

/* 0x4637f0 */
uint32_t Input_SaveAndReloadKeyConfig(void)
{
    AM_TRACE(0x4637f0);
    ((struct ObjUntyped *)(0x3))->Input_WriteKeyConfig();
    ((struct ObjUntyped *)(0x3))->Input_LoadKeyConfig();
    int state = ((struct Game *)(g_game))->Game_GetState();
    if (state == 0x5) {
        ((struct ObjUntyped *)(0xb))->Obj6a5944_CallStateHandler();
        Audio_OpenAndDispatchPendingFlags();
        return 0x1;
    }
    ((struct ObjUntyped *)(0x7))->Obj6a5944_CallStateHandler();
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
    (((struct ObjUntyped *)(ctx))->*am_pmf_at((const void *)(callback), (uint32_t (ObjUntyped::**)(void))0))();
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
        (((struct ObjUntyped *)(ctx))->*am_pmf_at((const void *)(callback), (uint32_t (ObjUntyped::**)(void))0))();
    }
}

typedef AM_THISCALL uint32_t (*Callback463890)(struct Obj6a5944 **);

struct Rec4d3568 {
    Callback463890 field_0x00;
    uint8_t unknown_0x04[0x10];
};
AM_FIELD_AT(struct Rec4d3568, field_0x00, 0x0);
AM_STATIC_ASSERT(sizeof(struct Rec4d3568) == 0x14, "Rec4d3568 stride");

/* 0x463890 */
uint32_t ObjUntyped::Obj6a5944_TailCallTableHandlerIfSet(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x463890);
    {
        const struct Rec4d3568 *table = (const struct Rec4d3568 *)a_4d3568;
        Callback463890 callback = table[arg_1].field_0x00;
        if (callback != NULL) {
            return (((struct ObjUntyped *)(&g_lobby))->*am_pmf_at((const void *)(callback), (uint32_t (ObjUntyped::**)(void))0))();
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
        ((struct Obj45cc50 *)((int32_t)edi[0]))->Obj_SetField3cOfChildrenAndField9c_45df70();
        esi++;
    } while (esi < count);
skip_loop:
    ebx->needs_redraw = 1;
    return 0;
}
