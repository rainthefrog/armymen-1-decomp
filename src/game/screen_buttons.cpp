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

/* 0x462f70 */
uint32_t ObjUntyped::Screen_ReportMissingFile(uint32_t filename_string)
{
    uint32_t control = (uint32_t)this;
    CString *filename = (CString *)&filename_string;
    CString error_message;

    ((struct ObjUntyped *)(&error_message))->CString_Construct();
    Audio_MuteActiveCategories();

    ((struct ObjUntyped *)(&error_message))->CString_AssignSz(g_errorPrefix);
    ((struct ObjUntyped *)(&error_message))->CString_AppendSz(filename->data);
    ((struct ObjUntyped *)(&error_message))->CString_AppendSz(g_missingFileSuffix);

    UI_RunModalDialog((uint32_t)(uintptr_t)error_message.data, 0);

    Control_SetState((struct Control *)(uintptr_t)control, 0);
    Screen_Invalidate();
    Audio_OpenAndRestoreCategories();

    ((struct ObjUntyped *)(&error_message))->CString_Destruct();
    ((struct ObjUntyped *)(filename))->CString_Destruct();
    return filename_string;
}

/* 0x463030 */
uint32_t Control::Audio_MuteFindCdromOpen(void)
{
    struct Control * self = this;
    (void)self;

    Audio_MuteActiveCategories();
    ((struct DriveManager *)(&g_driveManager))->FindCdrom(NULL);
    Audio_OpenAndRestoreCategories();
    return 1;
}

/* 0x4630a0 */
uint32_t Control::BootCamp_StartMission(void)
{
    struct Control * control = this;
    char name[0x40];

    if (((struct Control *)(control))->Audio_MuteFindCdromOpen() == 0)
        return 1;

    ((struct ObjUntyped *)(1))->Audio_ToggleFixedSound();
    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_campaignsDirectory))->DriveManager_ChdirDotThenPath();
    ((struct ObjUntyped *)(g_bootCampCampaignFilename))->Keywords_LoadInput();

    g_game->network_role = 0;
    g_entryIndex = 0;
    g_subrecordIndex = 0;
    g_campaignIndex = 0;
    struct AiDefaultRecord *record = g_campaignRecords[0];
    g_selectedCampaign = (uint32_t)(uintptr_t)record;
    g_game->campaign_id = record->campaign_id;
    record = (struct AiDefaultRecord *)(uintptr_t)g_selectedCampaign;
    struct AiDefaultSubRecord *sub = &record->scenarios[g_subrecordIndex];
    g_game->scenario_id = sub->scenario_id;
    struct AiDefaultLeafRecord *leaf = &sub->missions[g_entryIndex];
    g_game->mission_id = leaf->mission_id;
    g_game->mission_selected = 1;
    g_game->boot_camp_active = 1;

    strcpy(name, leaf->map_basename);
    strcpy(name + strlen(name), g_mapExtension);
    ((struct ObjUntyped *)(&g_game->map_filename))->CString_AssignSz(name);

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_mapsDirectory))->DriveManager_ChdirDotThenPath();
    if (((struct ObjUntyped *)(g_game->map_filename.data))->File_Exists()) {
        ((struct ObjUntyped *)(-1))->Screen_ChangeState();
        Surface_ClearPrimary();
        ((struct CMainFrame *)(g_mainFrame))->Game_PreparePlay();
    } else {
        CString filename_copy;
        ((struct ObjUntyped *)(&filename_copy))->lib_CString_CString_const_CString(&g_game->map_filename);
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)control))->Screen_ReportMissingFile((uint32_t)(uintptr_t)filename_copy.data);
    }

    return 1;
}

/* 0x463250 */
uint32_t ObjUntyped::Screen_OpenPlayerSetup(void)
{
    void * control = (void *)this;
    uint32_t drive_status = ((struct Control *)((uint32_t)control))->Audio_MuteFindCdromOpen();
    if (drive_status != 0) {
        uint32_t control_flags = *(uint32_t *)control;
        control_flags |= 0x800;
        *(uint32_t *)control = control_flags;
        ((struct ObjUntyped *)(3))->Screen_ChangeState();
        g_game->network_role = 0;
    }
    return 1;
}

/* 0x463280 */
uint32_t Lobby_OpenFromMultiplayerDialog(void)
{
    int32_t dialog_result;

    g_screen->dialog_active = 1;
    Display_EnterGdi();
    Audio_Close();

    if (Net_IsLocalPlayerCreated() == 0) {
        dialog_result = ((struct ObjUntyped *)((uint32_t)(uintptr_t)g_mainFrame))->Dialog_RunConnectionLoop();
    } else if (Net_HasGlobalDirectPlay() != 0) {
        dialog_result = 0x3f9;
    } else {
        dialog_result = Dialog_RunLobbySetupLoop();
    }

    ((struct ObjUntyped *)((uint32_t)(uintptr_t)g_mainFrame->hwnd))->Audio_Open();
    g_screen->dialog_active = 0;
    ((struct CMainFrame *)(g_mainFrame))->Display_LeaveGdi();

    if (dialog_result != 0x3f9) {
        ((struct ObjUntyped *)(0))->Screen_ChangeState();
        return 1;
    }

    if (g_netConnection->is_host != 0) {
        g_game->network_role = 1;
        ((struct ObjUntyped *)(5))->Screen_ChangeState();
    } else {
        g_game->network_role = 2;
        ((struct ObjUntyped *)(6))->Screen_ChangeState();
    }
    return 1;
}

/* 0x463370 */
uint32_t Screen_OpenOptions(void)
{
    ((struct ObjUntyped *)(7))->Screen_ChangeState();
    return 1;
}

/* 0x463380 */
uint32_t Game_HandleEscapeKey(void)
{
    if (((struct Game *)(g_game))->GetSubstate() == 2 && g_sargeControlMode == 2U) {
        return Deployment_ClearPendingUnit();
    }
    if (Screen_UsesScreenInput() != 0U) {
        ((struct Game *)(g_game))->ClearFlags(8U);
        if (g_game->network_role != 0) {
            Net_BroadcastGameFlags(0U, 8U);
        }
        return ((struct ScreenTransition *)(0))->Game_ResumePlayInput();
    }
    ((struct ObjUntyped *)(11))->Screen_ChangeState();
    ((struct ObjUntyped *)(g_mainWindowAddress))->CMainFrame_InstallInputHandlers(g_restoredHandlers);
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_SetKeyCallback((uint32_t)(uintptr_t)Cheat_ProcessKey);
    ((struct CMainFrame *)(g_mainFrame))->CMainFrame_ShowGdiSurface();
    Cheat_ClearBuffer();
    Surface_BlitBackToPrimary();
    ((struct Game *)(g_game))->SetFlags(8U);
    if (g_game->network_role != 0) {
        Net_BroadcastGameFlags(1U, 8U);
    }
    Sarge_ReleaseVehicleAudio();
    return ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
}

/* 0x463450 */
uint32_t CMainFrame_PostClose(void)
{
    Audio_FreeTestAndStreamSounds();
    ((struct ObjUntyped *)(-1))->Screen_ChangeState();
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(0);
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_SetKeyCallback(0);
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_ResumePresentation();
    Display_ClearSurfaces();
    imp_PostMessageA(g_mainFrame->hwnd, WM_CLOSE, 0, 0);
    return 1;
}

/* 0x4634b0 */
uint32_t Game::Screen_ReturnToSubstate(void)
{
    struct Game * game = this;

    Audio_FreeTestSounds();

    if (((struct Game *)(g_game))->GetState() == 5) {
        Surface_BlitBackToPrimary();
    }

    ((struct ObjUntyped *)(game->substate))->Screen_ChangeState();
    ((struct ObjUntyped *)(game->substate))->Audio_StartOrStopSwitch();

    return 1;
}

struct ScreenReturnContext {
    uint8_t pad_0x00[0x38];
    int32_t substate;
};
AM_FIELD_AT(struct ScreenReturnContext, substate, 0x38);

/* 0x4634f0 */
uint32_t ObjUntyped::Screen_ReturnWithKeyboardReload(void)
{
    const struct ScreenReturnContext * transition = (const struct ScreenReturnContext *)this;
    if (Screen_GetStateIndex() == 0x13u) {
        ((struct ObjUntyped *)(2))->Input_LoadBindingConfig();
    }
    if (((struct Game *)(g_game))->GetState() == 5) {
        Surface_BlitBackToPrimary();
    }
    int32_t state_index = transition->substate;
    ((struct ObjUntyped *)(state_index))->Screen_ChangeState();
    ((struct ObjUntyped *)(state_index))->Audio_StartOrStopSwitch();
    return 1u;
}

/* 0x463540 */
uint32_t Trooper::Screen_ReturnWithJoystickReload(void)
{
    struct Trooper * transition = this;
  ((struct ObjUntyped *)(3))->Input_LoadBindingConfig();
  if (((struct Game *)(g_game))->GetState() == 5) {
    Surface_BlitBackToPrimary();
  }
  int32_t state_index = transition->input_handler_word;
  ((struct ObjUntyped *)(state_index))->Screen_ChangeState();
  ((struct ObjUntyped *)(state_index))->Audio_StartOrStopSwitch();
  return 1;
}

/* 0x463580 */
uint32_t ScreenTransition::Game_ResumePlayInput(void)
{
    struct ScreenTransition * transition = this;
    ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
    Surface_BlitBackToPrimary();
    ((struct Game *)(g_game))->ClearFlags(8);
    if (g_game->network_role != 0)
        Net_BroadcastGameFlags(0, 8);
    if (transition != NULL)
        ((struct ObjUntyped *)(transition->state_index))->Screen_ChangeState();
    if (((struct Game *)(g_game))->GetSubstate() == 2)
        ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(g_alternatePlayInputHandlers);
    else
        ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(g_playInputHandlers);
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_SetKeyCallback(0);
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_ResumePresentation();
    ((struct ObjUntyped *)(0))->Audio_SetProgressSoundStopped();
    g_game->input_delay = (int32_t)(imp_GetTickCount() + 0x64);
    g_mouseFireDown = 0;
    return 1;
}

/* 0x463630 */
uint32_t Input_ApplyControlConfig(void)
{
    ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
    Surface_BlitBackToPrimary();
    uint32_t config_or_state;
    config_or_state = Screen_GetStateIndex();
    config_or_state -= 0x11;
    if (config_or_state == 0) {
        config_or_state = 0;
        goto	install_keyboard_config;
    }
    config_or_state--;
    if (config_or_state == 0) {
        config_or_state = 1;
        goto	install_keyboard_config;
    }
    config_or_state--;
    if (config_or_state != 0) {
        config_or_state = 1;
        goto	done;
    }
    config_or_state = 2;
write_binding_config:
    ((struct ObjUntyped *)(config_or_state))->Input_WriteBindingConfig();
    config_or_state = 2;
install_keyboard_config:
    ((struct ObjUntyped *)((char *)config_or_state))->Input_InstallKeyboardConfig();
    Keyboard_SyncBindingKeys();
    config_or_state = ((struct Game *)(g_game))->GetState();
    if (config_or_state != 5) {
        config_or_state = 7;
        goto	change_state;
    }
    config_or_state = 0xb;
change_state:
    ((struct ObjUntyped *)(config_or_state))->Screen_ChangeState();
    if (config_or_state == 0xb) {
        Audio_OpenAndRestoreCategories();
    }
    config_or_state = 1;
done:
    return config_or_state;
}

/* 0x4636b0 */
uint32_t ObjUntyped::Input_SelectFirstBindingPreset(void)
{
    uint32_t control = (uint32_t)this;
    uint32_t preset_index = 0;
    ((struct ObjUntyped *)(preset_index))->Input_ApplyBindingPreset();
    Screen_Invalidate();
    uint32_t control_state = 0;
    Control_SetState((struct Control *)(control), control_state);
    return 1;
}

/* 0x4636d0 */
uint32_t ObjUntyped::Input_SelectSecondBindingPreset(void)
{
    uint32_t control = (uint32_t)this;
    ((struct ObjUntyped *)(1))->Input_ApplyBindingPreset();
    Screen_Invalidate();
    Control_SetState((struct Control *)(control), 0);
    return 1;
}

/* 0x463700 */
uint32_t ObjUntyped::Input_SelectDefaultBindings(void)
{
    uint32_t control = (uint32_t)this;
    uint32_t control_address = control;
    uint32_t state_status;

    ((struct ObjUntyped *)(3))->Input_ApplyBindingPreset();

    Screen_Invalidate();

    state_status = Control_SetState((struct Control *)control_address, 0);

    return 1;
}

/* 0x463730 */
uint32_t Control::Input_ToggleJoystick(void)
{
    struct Control * control = this;

    g_joystickEnabled ^= 1;

    Joystick_SaveEnabled();

    const char *toggle_label;
    if (g_joystickEnabled == 0) {
        toggle_label = g_enableJoystickLabel;
    } else {
        toggle_label = g_disableJoystickLabel;
    }

    const char *label_end = toggle_label;
    while (*label_end) {
        label_end++;
    }
    uint32_t copy_size = (uint32_t)(label_end - toggle_label) + 1;

    char *text_cursor = &control->text[0];
    const char *label_cursor = toggle_label;

    uint32_t word_count = copy_size >> 2;
    while (word_count--) {
        *(uint32_t *)text_cursor = *(uint32_t *)label_cursor;
        text_cursor += 4;
        label_cursor += 4;
    }

    uint32_t byte_count = copy_size & 3;
    while (byte_count--) {
        *text_cursor++ = *label_cursor++;
    }

    Screen_Invalidate();

    Control_SetState(control, 0);

    return 1;
}

/* 0x4637a0 */
uint32_t Screen_Cancel(void)
{
    if (((struct Game *)(g_game))->GetState() == 5) {
        Audio_OpenAndRestoreCategories();
        ((struct ObjUntyped *)(-1))->Screen_ChangeState();
        return 1;
    }
    ((struct ObjUntyped *)(0))->Screen_ChangeState();
    ((struct Game *)(g_game))->SetSubstate(NULL_SUB_STATE);
    ((struct Game *)(g_game))->SetState(GAME_TITLE_SCREEN_STATE);
    return 1;
}

/* 0x4637f0 */
uint32_t Input_SaveAndReloadJoystickConfig(void)
{
    ((struct ObjUntyped *)(0x3))->Input_WriteBindingConfig();
    ((struct ObjUntyped *)(0x3))->Input_LoadBindingConfig();
    int game_state = ((struct Game *)(g_game))->GetState();
    if (game_state == 0x5) {
        ((struct ObjUntyped *)(0xb))->Screen_ChangeState();
        Audio_OpenAndRestoreCategories();
        return 0x1;
    }
    ((struct ObjUntyped *)(0x7))->Screen_ChangeState();
    return 0x1;
}

typedef uint32_t (AM_FASTCALL *Callback463840)(struct Screen *);

struct Record4d3560 {
  Callback463840 redraw_handler;
  uint8_t unknown_0x04[0x10];
};

AM_FIELD_AT(struct Record4d3560, redraw_handler, 0x0);
AM_STATIC_ASSERT(sizeof(struct Record4d3560) == 0x14, "ScreenRedrawHandlerRecord stride");

/* 0x463840 */
uint32_t Screen_RedrawAndRefresh(void)
{
  struct Screen *ctx;
  Callback463840 redraw_handler;

  ctx = g_screen;
  if (ctx == NULL) {
    return 0;
  }
  redraw_handler = AM_AT(const struct Record4d3560,
          (uint32_t)(uintptr_t)g_screenRedrawHandlers + (uint32_t)ctx->state_index * 0x14u)
         .redraw_handler;
  if (redraw_handler != NULL) {
    redraw_handler(ctx);
  }
  return Cursor_DrawSoftwareImage();
}

typedef void (AM_FASTCALL *Callback463870)(struct Screen *);

struct Record4d3564 {
    Callback463870 update_handler;
    uint8_t unknown_0x04[0x10];
};

AM_FIELD_AT(struct Record4d3564, update_handler, 0x0);
AM_STATIC_ASSERT(sizeof(struct Record4d3564) == 0x14, "ScreenUpdateHandlerRecord stride");

/* 0x463870 */
void Screen_CallUpdateHandler(void)
{
    struct Screen *ctx;
    Callback463870 update_handler;

    ctx = g_screen;
    if (ctx == NULL) {
        return;
    }

    update_handler = AM_AT(const struct Record4d3564,
                     (uint32_t)(uintptr_t)g_screenUpdateHandlers + (uint32_t)ctx->state_index * 0x14u)
                   .update_handler;
    if (update_handler != NULL) {
        update_handler(ctx);
    }
}

typedef uint32_t (*Callback463890)(struct Screen **);

struct Record4d3568 {
    Callback463890 exit_handler;
    uint8_t unknown_0x04[0x10];
};
AM_FIELD_AT(struct Record4d3568, exit_handler, 0x0);
AM_STATIC_ASSERT(sizeof(struct Record4d3568) == 0x14, "ScreenExitHandlerRecord stride");

/* 0x463890 */
uint32_t ObjUntyped::Screen_CallExitHandler(void)
{
    int32_t state_index = (int32_t)this;
    {
        const struct Record4d3568 *exit_handlers = (const struct Record4d3568 *)g_screenExitHandlers;
        Callback463890 exit_handler = exit_handlers[state_index].exit_handler;
        if (exit_handler != NULL) {
            return (((struct ObjUntyped *)(&g_screen))->*am_pmf_at((const void *)(exit_handler), (uint32_t (ObjUntyped::**)(void))0))();
        }
    }
    return 0;
}

/* 0x4638b0 */
uint32_t Screen_IgnoreStateCallback(void)
{
    return 0;
}

/* 0x4638c0 */
uint32_t Screen_Invalidate(void)
{
    struct Screen * ebx;
    ebx = g_screen;
    if (ebx == NULL) {
        return 0;
    }
    int32_t count;
    count = ebx->child_count;
    if (count <= 0) {
        goto	skip_loop;
    }
    struct Widget ** edi;
    edi = (struct Widget **)&ebx->groups;
    int32_t child_index;
    child_index = 0;
    do {
        ((struct Widget *)((int32_t)edi[0]))->RequestRedraw();
        child_index++;
        edi++;
        count = ebx->child_count;
    } while (child_index < count);
skip_loop:
    ebx->needs_redraw = 1;
    return 0;
}
