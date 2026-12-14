#include <windows.h>
#include <math.h>
#include <string.h>
#include <ddraw.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"
#include "game_objects.h"

/* 0x4652e0 */
uint32_t Screen_ContinueFromOutcome(void)
{
    int substate = ((struct Game *)(g_game))->GetSubstate();
    if (substate == 4) {
        Mission_ContinueFromOutcome();
    }
    return 1;
}

/* 0x465300 */
uint32_t Mission_Retry(void)
{
    Audio_FreeTestAndStreamSounds();
    struct Game *game = g_game;
    int32_t network_role = game->network_role;
    if (network_role == 0) {
        Progress_GetScenario();
        int32_t *mission_entry = (int *)(Progress_GetMission());
        *mission_entry = 5;
        int32_t player_index = (int32_t)Player_GetSelectedIndex();
        uint16_t mission_id = game->mission_id;
        uint16_t campaign_id = game->campaign_id;
        Progress_SavePlayer(player_index, campaign_id, mission_id, 1);
    }
    ((struct ObjUntyped *)(-1))->Screen_ChangeState();
    game->mission_selected = 1;
    struct CMainFrame *main_wnd = g_mainFrame;
    ((struct CMainFrame *)(main_wnd))->Game_PreparePlay();
    return 1;
}

/* 0x465370 */
uint32_t Mission_SaveAndExit(void)
{
    Audio_FreeTestAndStreamSounds();
    struct Game * game;
    game = g_game;
    game->boot_camp_active = 0;
    int32_t network_role;
    int32_t player_index;
    network_role = game->network_role;
    if (network_role != 0) {
        goto	L_skip_0;
    }
    Progress_GetScenario();
    int32_t * mission_entry;
    mission_entry = (int32_t *)Progress_GetMission();
    *mission_entry = 5;
    player_index = (int32_t)Player_GetSelectedIndex();
    uint16_t mission_id;
    mission_id = game->mission_id;
    uint16_t campaign_id;
    campaign_id = game->campaign_id;
    Progress_SavePlayer(player_index, campaign_id, mission_id, 1);
L_skip_0:
    if (game->state_context == 0) {
        if (network_role == 0) {
            ((struct ObjUntyped *)(-1))->Screen_ChangeState();
            ((struct Game *)(game))->SetState(GAME_TITLE_SCREEN_STATE);
            ((struct ObjUntyped *)(4))->Screen_ChangeState();
            return 1;
        }
        if (network_role == 1) {
            ((struct Game *)(game))->SetState(GAME_TITLE_SCREEN_STATE);
            NetPacketQueue_Nop4();
            NetPacketQueue_Nop3();
            ((struct ObjUntyped *)(5))->Screen_ChangeState();
            return 1;
        }
        if (network_role != 2) {
            return 1;
        }
        ((struct Game *)(game))->SetState(GAME_TITLE_SCREEN_STATE);
        NetPacketQueue_Nop4();
        NetPacketQueue_Nop3();
        ((struct ObjUntyped *)(6))->Screen_ChangeState();
        return 1;
    }
    ((struct ObjUntyped *)(1))->Screen_ChangeState();
    ((struct Game *)(game))->SetSubstate(NULL_SUB_STATE);
    ((struct Game *)(game))->SetState(GAME_TITLE_SCREEN_STATE);
    return 1;
}

/* 0x465470 */
uint32_t AM_FASTCALL Outcome_BuildBitmapFilename(int32_t mission_won, int32_t single_player)
{
    char filename_buffer[0x60 + 4 * sizeof(uint32_t)];
    char *bitmap_filename = filename_buffer + 0x20;
    const char *fallback_basename = (const char *)g_objectArchiveDirectory;
    const char *bitmap_basename = fallback_basename;
    const char *outcome_suffix;

    if (mission_won != 0) {
        outcome_suffix = g_winBitmapSuffix;
    } else if (Sarge_GetHealthPercent() != 0) {
        outcome_suffix = g_loseBitmapSuffix;
    } else {
        outcome_suffix = g_dieBitmapSuffix;
    }

    if (single_player == 0) {
        lib_sprintf(filename_buffer, g_multiplayerBasenameFormat, fallback_basename);
        bitmap_basename = filename_buffer;
    } else if (g_game->running_from_cdrom == 0 || mission_won != 0) {
        int32_t mission_number = g_entryIndex + 1;
        lib_sprintf(filename_buffer, g_frameNameFormat, (const char *)g_stringSlotEnd, mission_number);
        bitmap_basename = filename_buffer;
    }

    size_t basename_size = strlen(bitmap_basename) + 1;
    for (size_t i = 0; i < basename_size; ++i) {
        bitmap_filename[i] = bitmap_basename[i];
    }
    memcpy(bitmap_filename + strlen(bitmap_filename), outcome_suffix, strlen(outcome_suffix) + 1);
    memcpy(bitmap_filename + strlen(bitmap_filename), g_bitmapExtension, strlen(g_bitmapExtension) + 1);

    if (((struct ObjUntyped *)(bitmap_filename))->File_Exists() == 0) {
        memcpy(bitmap_filename, fallback_basename, strlen(fallback_basename) + 1);
        memcpy(bitmap_filename + strlen(bitmap_filename), outcome_suffix, strlen(outcome_suffix) + 1);
        memcpy(bitmap_filename + strlen(bitmap_filename), g_bitmapExtension, strlen(g_bitmapExtension) + 1);
    }

    size_t filename_size = strlen(bitmap_filename) + 1;
    memcpy(g_outcomeBitmapFilename, bitmap_filename, filename_size);
    return (uint32_t)filename_size;
}

/* 0x465630 */
uint32_t ObjUntyped::Screen_CreateOutcome(void)
{
    void * screen_slot = (void *)this;

    struct Game *g = g_game;
    const struct ScreenDescriptor *descriptor = (const struct ScreenDescriptor *)g_outcomeDescriptor;
    struct Screen *out;
    uint32_t player_index;
    uint32_t copy_size;
    uint32_t copy_index;

    if (g->network_role == 0) {
        Progress_GetScenario();
        ((struct ObjUntyped *)((void *)(intptr_t)Progress_GetMission()))->Progress_SetMissionStateThreeAndSave();
        player_index = Player_GetSelectedIndex();
        if (g->state_context != 0) {
            copy_size = 1;
            while (g_playerName[copy_size - 1] != '\0') {
                copy_size++;
            }
            for (copy_index = 0; copy_index < copy_size; copy_index++) {
                g_playerNames[player_index][copy_index] = g_playerName[copy_index];
            }
            Stats_UpdatePlayer(-1, 2, 0);
            Stats_SaveMission((int32_t)player_index, (uint16_t)g->mission_id);
        } else if (g->running_from_cdrom == 0) {
            descriptor = (const struct ScreenDescriptor *)g_alternateOutcomeDescriptor;
        }
    }

    ((struct ObjUntyped *)(g_briefingDirectory))->DriveManager_ChdirDotThenPath();
    Outcome_BuildBitmapFilename(g->state_context, (int32_t)(g->network_role == 0));

    out = Screen_Create((uint32_t)(uintptr_t)descriptor->position, descriptor->flags);
    *(struct Screen **)screen_slot = out;
    out->state_index = 0x10;
    Screen_ApplyDescriptor(out, descriptor);
    out->needs_redraw = 1;
    g_outcomeTextPending = 1;
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();

    return 0;
}

/* 0x465740 */
uint32_t ObjUntyped::Screen_DismissOutcome(void)
{
    uint32_t screen_slot = (uint32_t)this;
    ((struct ObjUntyped *)((void *)screen_slot))->Screen_ReleaseAndClear();
    return 1;
}

/* 0x465750 */
uint32_t Mission_ContinueFromOutcome(void)
{
    ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
    Audio_FreeTestAndStreamSounds();
    ((struct Game *)(g_game))->SetSubstate(NULL_SUB_STATE);
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)g_mainFrame->hwnd))->Audio_Open();
    if (g_game->network_role == 1) {
        ((struct Game *)(g_game))->SetState(GAME_TITLE_SCREEN_STATE);
        NetPacketQueue_Nop4();
        NetPacketQueue_Nop3();
        ((struct ObjUntyped *)(6))->Screen_ChangeState();
        return 0;
    }
    if (g_game->network_role != 2) {
        Progress_GetScenario();
        ((struct ObjUntyped *)((void *)(intptr_t)Progress_GetMission()))->Progress_SetMissionStateThreeAndSave();
        if (g_game->state_context == 0) {
            int32_t player_index = (int32_t)Player_GetSelectedIndex();
            Progress_SavePlayer(player_index, (uint16_t)g_game->campaign_id, (uint16_t)g_game->mission_id, 1);
            ((struct Game *)(g_game))->SetState(-1);
            ((struct Game *)(g_game))->SetSubstate(PLAY_OPTIONS_SUB_STATE);
            ((struct Game *)(g_game))->SetState(GAME_INIT_PLAY_STATE);
            g_mouseFireDown = 0;
            return 0;
        }
        Mission_Advance();
        g_mouseFireDown = 0;
        return 0;
    }
    ((struct Game *)(g_game))->SetState(GAME_TITLE_SCREEN_STATE);
    NetPacketQueue_Nop4();
    NetPacketQueue_Nop3();
    ((struct ObjUntyped *)(5))->Screen_ChangeState();
    return 0;
}

/* 0x465840 */
uint32_t CMainFrame_PostCloseAndResetControl(void)
{
    HWND window_handle = g_mainFrame->hwnd;
    PostMessageA(window_handle, WM_CLOSE, 0, 0);
    Control_SetState(NULL, 0);
    return 1;
}

/* 0x465870 */
uint32_t Screen_OpenOutcome(void)
{
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(g_outcomeInputHandlers);
    ((struct ObjUntyped *)((int32_t)g_mainFrame))->CMainFrame_SetKeyCallback((uint32_t)Screen_AcceptStatsOnReturn);
    ((struct CMainFrame *)((int32_t)g_mainFrame))->CMainFrame_ShowGdiSurface();
    ((struct ObjUntyped *)(0x10))->Screen_ChangeState();
    return (uint32_t)((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
}

/* 0x4658b0 */
uint32_t Screen_ReleaseAndRestorePlayInput(void)
{

    struct Screen *screen = g_screen;
    if (screen != NULL) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)screen))->Screen_DestroyChildrenAndFree();
        g_screen = NULL;
    }

    Surface_BlitBackToPrimary();
    Campaign_FreeFileNames();

    void *table = (((struct Game *)(g_game))->GetSubstate() == 2)
        ? (void *)g_alternatePlayInputHandlers : (void *)g_playInputHandlers;
    ((struct ObjUntyped *)((int32_t)g_mainFrame))->CMainFrame_InstallInputHandlers(table);
    ((struct ObjUntyped *)((struct GameWnd *)g_mainFrame))->CMainFrame_SetKeyCallback(0);
    ((struct ObjUntyped *)((struct GameWnd *)g_mainFrame))->CMainFrame_ResumePresentation();
    return ((struct ObjUntyped *)((uint32_t)(uintptr_t)g_mainFrame->hwnd))->Audio_Open();
}

/* 0x465920 */
uint32_t Screen_OpenPauseMenu(void)
{
    Surface_BlitBackToPrimary();
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_InstallInputHandlers(g_restoredHandlers);
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_SetKeyCallback((unsigned int)(Screen_HandleKeyPress));
    ((struct CMainFrame *)(g_mainFrame))->CMainFrame_ShowGdiSurface();
    ((struct ObjUntyped *)(0xb))->Screen_ChangeState();
    return (uint32_t)((struct ObjUntyped *)(0x1))->Cursor_SetSoftwareMode();
}

/* 0x465970 */
uint32_t Screen_FreeActive(void)
{
    if (g_screen != 0) {
        ((struct ObjUntyped *)(g_screen))->Screen_DestroyChildrenAndFree();
        g_screen = 0;
    }
    return 0;
}

/* 0x465990 */
uint32_t ObjUntyped::Screen_CreateFirstKeyboardConfig(void)
{
    void * screen_slot = (void *)this;
    uint32_t game_state;
    uint32_t screen;
    void *descriptor;

    ((struct ObjUntyped *)((int32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    game_state = ((struct Game *)(g_game))->GetState();
    if (game_state == 5) {
        Surface_BlitBackToPrimary();
        descriptor = g_playFirstKeyboardDescriptor;
    } else {
        descriptor = g_firstKeyboardDescriptor;
    }
    screen = (unsigned int)(Screen_Create((uint32_t)descriptor + 4, *(uint16_t *)descriptor));
    Screen_ApplyDescriptor((struct Screen *)(screen), (const struct ScreenDescriptor *)((int32_t)descriptor));
    Input_RefreshKeyboardBindingRows((struct Screen *)(screen), 0, 1);
    ((struct NetConnection *)screen)->linked_record = 1;
    *(uint32_t *)screen_slot = screen;
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
    return 0;
}

/* 0x465a00 */
uint32_t ObjUntyped::Screen_CreateSecondKeyboardConfig(void)
{
    void * screen_slot = (void *)this;

    void *output_slot = screen_slot;
    void *descriptor;
    struct Screen *esi;

    ((struct ObjUntyped *)((int32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    if (((struct Game *)(g_game))->GetState() == 5) {
        Surface_BlitBackToPrimary();
        descriptor = g_playSecondKeyboardDescriptor;
    } else {
        descriptor = g_secondKeyboardDescriptor;
    }

    uint16_t screen_flags = *(uint16_t *)descriptor;
    esi = Screen_Create((uint32_t)(((char *)descriptor) + 4), screen_flags);
    Screen_ApplyDescriptor(esi, (const struct ScreenDescriptor *)((int32_t)descriptor));
    Input_RefreshKeyboardBindingRows(esi, 1, 1);
    ((struct NetConnection *)esi)->linked_record = 1;
    *(void **)output_slot = esi;
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();

    return 0;
}

/* 0x465a70 */
uint32_t ObjUntyped::Screen_CreateCustomKeyboardConfig(void)
{
    void * screen_slot = (void *)this;
    const struct ScreenDescriptor *descriptor;
    struct Screen *obj;

    ((struct ObjUntyped *)((int32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    if (((struct Game *)(g_game))->GetState() == 5) {
        Surface_BlitBackToPrimary();
        descriptor = (const struct ScreenDescriptor *)g_playCustomKeyboardDescriptor;
    } else {
        descriptor = (const struct ScreenDescriptor *)g_customKeyboardDescriptor;
    }
    obj = Screen_Create((uint32_t)&descriptor->position, descriptor->flags);
    Screen_ApplyDescriptor(obj, descriptor);
    Input_RefreshKeyboardBindingRows(obj, 2, 1);
    obj->needs_redraw = 1;
    *(struct Screen **)screen_slot = obj;
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
    return 0;
}

/* 0x465ae0 */
uint32_t AM_FASTCALL Input_RefreshKeyboardBindingRows(struct Screen *screen, uint32_t binding_preset, int32_t translate_rows)
{
    enum {
        FIRST_BINDING_GROUP = 3,
        SECOND_BINDING_GROUP = 35,
        BINDING_LINE_SPACING = 14,
    };

    int32_t group_index = 0;
    for (int32_t i = 0; g_sargeBindingRecords[i].handler != 0; ++i) {
        struct Widget *group = screen->groups[FIRST_BINDING_GROUP + group_index];
        if (group == NULL)
            continue;
        Input_SetPrimaryBindingRowText((intptr_t)group, binding_preset, i);
        if (translate_rows != 0) {
            POINTS row_offset = {0, (int16_t)(group_index * BINDING_LINE_SPACING)};
            Widget_Translate((intptr_t)group, &row_offset, 1);
        }
        ++group_index;
    }

    group_index = 0;
    for (int32_t i = 0; g_gameplayBindingRecords[i].handler != 0; ++i) {
        struct Widget *group = screen->groups[SECOND_BINDING_GROUP + group_index];
        if (group == NULL)
            continue;
        Input_SetSecondaryBindingRowText((intptr_t)group, binding_preset, i);
        if (translate_rows != 0) {
            POINTS row_offset = {0, (int16_t)(group_index * BINDING_LINE_SPACING)};
            Widget_Translate((intptr_t)group, &row_offset, 1);
        }
        ++group_index;
    }
    return 0;
}

/* 0x465be0 */
uint32_t AM_FASTCALL Input_RefreshJoystickBindingRows(struct Screen *screen, uint32_t binding_preset, int32_t translate_rows)
{
    struct BindingConfigRecord *row;
    struct Widget **slot;
    uint16_t row_offset[2];
    int32_t binding_index;
    int32_t populated_count;
    int32_t binding_group;

    row = (struct BindingConfigRecord *)g_joystickBindingRows;
    if (row->handler == 0) {
        return 0;
    }

    row_offset[0] = 0;
    row_offset[1] = 0;
    binding_index = 0;
    populated_count = 0;
    slot = &screen->groups[3];

    do {
        binding_group = (int32_t)(uintptr_t)*slot;
        if (binding_group != 0) {
            row_offset[1] = (uint16_t)(populated_count * 7 * 2);
            Input_SetPrimaryBindingRowText(binding_group, (int32_t)binding_preset, binding_index);
            if (translate_rows != 0) {
                Widget_Translate(binding_group, row_offset, 1);
            }
            slot++;
            populated_count++;
        }
        binding_index++;
        row++;
    } while (row->handler != 0);

    return 0;
}

/* 0x465c70 */
uint32_t AM_FASTCALL Input_SetPrimaryBindingRowText(int32_t group_address, int32_t preset_argument, int32_t binding_index)
{
    struct Widget *row = (struct Widget *)(intptr_t)group_address;
    uint32_t binding_preset = (uint32_t)preset_argument;
    struct Control *key_text = (struct Control *)row->children[1];
    struct Control *extra_text = (struct Control *)row->children[0];
    const struct BindingConfigRecord *binding_record;
    uint8_t extra_key_code = 0;
    uint8_t key_code;
    const char *binding_name;

    switch (binding_preset) {
    case 0:
        binding_record = &g_sargeBindingRecords[binding_index];
        extra_key_code = binding_record->key_codes[1];
        key_code = binding_record->key_codes[2];
        break;
    case 1:
        binding_record = &g_sargeBindingRecords[binding_index];
        extra_key_code = binding_record->key_codes[1];
        key_code = binding_record->key_codes[3];
        break;
    case 2:
        binding_record = &g_sargeBindingRecords[binding_index];
        extra_key_code = binding_record->key_codes[1];
        key_code = binding_record->key_codes[0];
        break;
    case 3:
        binding_record = &g_joystickBindingRecords[binding_index];
        key_code = binding_record->key_codes[0];
        break;
    default:
        return (uint32_t)(uintptr_t)key_text;
    }

    if (binding_record->label[0] != 0)
        Widget_SetText(row, (char *)binding_record->label);

    if (binding_preset == 3)
        binding_name = (const char *)(uintptr_t)((struct ObjUntyped *)(key_code))->Joystick_GetInputLabel();
    else
        binding_name = (const char *)(uintptr_t)((struct ObjUntyped *)(key_code))->Input_GetKeyName();

    if (binding_name != 0) {
        Control_SetSelectionKey(key_text, (uint32_t)binding_index);
        Control_SetText(key_text, (char *)binding_name);
    }

    if (extra_key_code != 0 && binding_preset != 3) {
        char *extra_key_name = ((char **)g_keyNames)[extra_key_code];
        if (extra_key_name != 0)
            Control_SetText(extra_text, extra_key_name);
        Control_ClearFlagsOrReset(extra_text, 1);
        extra_text->needs_redraw = 1;
    }

    Widget_ClearFlags(row, 0x8000000);
    row->needs_redraw = 1;
    Control_ClearFlagsOrReset(key_text, 1);
    key_text->needs_redraw = 1;
    return 0;
}

/* 0x465e00 */
uint32_t AM_FASTCALL Input_SetSecondaryBindingRowText(int32_t group_address, uint32_t binding_preset, int32_t binding_index)
{
    struct Widget *row = (struct Widget *)(uintptr_t)group_address;
    struct Control *slot1 = (struct Control *)row->children[1];
    struct Control *slot0 = (struct Control *)row->children[0];
    const struct BindingConfigRecord *binding_record;
    uint8_t key_code;
    uint8_t extra_key_code;
    uint32_t key_argument_prefix = (uint32_t)(uintptr_t)slot0;
    uint32_t key_name;

    if (binding_preset > 3) {
        return 0;
    }

    binding_record = &g_gameplayBindingRecords[binding_index];
    switch (binding_preset) {
    case 0:
        key_code = binding_record->key_codes[2];
        extra_key_code = binding_record->key_codes[1];
        break;
    case 1:
        extra_key_code = binding_record->key_codes[1];
        key_code = binding_record->key_codes[3];
        break;
    case 2:
        key_code = binding_record->key_codes[0];
        extra_key_code = binding_record->key_codes[1];
        break;
    default:
        return 0;
    }

    if (binding_record->label != NULL && binding_record->label[0] != '\0') {
        Widget_SetText(row, (char *)binding_record->label);
        key_argument_prefix = (uint32_t)group_address;
    }

    key_name = ((struct ObjUntyped *)((key_argument_prefix & ~0xffu) | key_code))->Input_GetKeyName();
    if (key_name != 0) {
        Control_SetSelectionKey(slot1, (uint32_t)binding_index | 0x80000000u);
        Control_SetText(slot1, (char *)(uintptr_t)key_name);
    }

    if (extra_key_code != 0) {
        char *extra_key_name = ((char **)g_keyNames)[extra_key_code];
        if (extra_key_name != NULL) {
            Control_SetText(slot0, extra_key_name);
        }
        Control_ClearFlagsOrReset(slot0, 1);
        slot0->needs_redraw = 1;
    }

    Widget_ClearFlags(row, 0x8000000u);
    row->needs_redraw = 1;
    Control_ClearFlagsOrReset(slot1, 1);
    slot1->needs_redraw = 1;
    return 0;
}

/* 0x465f30 */
char * ObjUntyped::Input_FindPrimaryActionLabel(void)
{
    char key_code = (char)this;
    uint32_t index_or_label = 0;
    uint32_t binding_index = (uint32_t)(uint8_t)key_code;
    uint32_t matched = 0;
    uint32_t binding_offset;

    do {
        binding_offset = binding_index & 0xff;
        binding_offset = binding_offset + binding_offset * 2;
        binding_offset = binding_offset << 3;
        if (((void **)g_sargeBindingRows)[binding_offset / sizeof(void *)] == NULL) {
            break;
        }
        if (((char *)g_primaryKeyboardCodes)[binding_offset] == key_code) {
            matched = 1;
        } else {
            index_or_label++;
            binding_index = (uint32_t)(uint8_t)index_or_label;
        }
    } while (matched == 0);

    if (matched != 0) {
        index_or_label = binding_index & 0xff;
        index_or_label = index_or_label + index_or_label * 2;
        index_or_label = index_or_label * 8 + (uint32_t)g_primaryBindingRows;
        return (char *)index_or_label;
    }

    return (char *)0x0;
}

/* 0x465f90 */
char * ObjUntyped::Input_FindSecondaryActionLabel(void)
{
    char key_code = (char)this;

    uint32_t binding_counter = 0;
    uint32_t matched = 0;

    const struct BindingConfigRecord *bindings = g_gameplayBindingRecords;
    const uint8_t *binding_codes = (const uint8_t *)g_secondaryKeyboardCodes;
    const char *action_labels = g_secondaryBindingRows;

    for (;;) {
        uint32_t binding_index = binding_counter & 0xFF;

        if (bindings[binding_index].handler == 0) {
            break;
        }

        if (binding_codes[binding_index * 24] == (uint8_t)key_code) {
            matched = 1;
            break;
        }

        binding_counter++;
    }

    if (matched != 0) {
        uint32_t binding_index = binding_counter & 0xFF;
        return (char *)(action_labels + binding_index * 24);
    }

    return NULL;
}

/* 0x465ff0 */
uint32_t ObjUntyped::Screen_CreateJoystickConfig(void)
{
    void * screen_slot = (void *)this;
    struct Screen *created_screen;
    uint32_t state_or_enabled;
    uint16_t screen_flags;
    void *descriptor;
    void *screen;

    ((struct ObjUntyped *)(g_screensDirectory))->DriveManager_ChdirDotThenPath();
    state_or_enabled = ((struct Game *)(g_game))->GetState();
    if (state_or_enabled == 5) {
        Surface_BlitBackToPrimary();
        descriptor = g_playJoystickDescriptor;
    } else {
        descriptor = g_joystickDescriptor;
    }
    state_or_enabled = g_joystickEnabled;
    g_joystickToggleLabel = (uint32_t)g_disableJoystickLabel;
    if (state_or_enabled == 0) {
        g_joystickToggleLabel = (uint32_t)g_enableJoystickLabel;
    }
    screen_flags = *(uint16_t *)descriptor;
    created_screen = Screen_Create((uint32_t)(((char *)descriptor) + 4), screen_flags);
    screen = created_screen;
    Screen_ApplyDescriptor((struct Screen *)(screen), (const struct ScreenDescriptor *)((int32_t)descriptor));
    Input_RefreshJoystickBindingRows((struct Screen *)((int32_t)screen), 3, 1);
    ((struct Screen *)screen)->needs_redraw = 1;
    *(void **)screen_slot = screen;
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
    return 0;
}

/* 0x466080 */
uint32_t AM_FASTCALL Group_SetIntegerText(struct Widget *group, uint32_t integer)
{
    char formatted_text[8];

    lib_sprintf(formatted_text, (const char *)g_integerTextFormat, integer);
    Widget_SetFontIndex(group, 0);
    Widget_SetBackgroundColorIndex(group, 0);
    Widget_SetTextColorIndex(group, 0xf);
    return Widget_SetText(group, &formatted_text[4]);
}

/* 0x4660d0 */
uint32_t ObjUntyped::Player_DeleteStatsFiles(void)
{
    uint32_t player_name = (uint32_t)this;
    char stats_file_pattern[32];
    WIN32_FIND_DATAA file_match;
    HANDLE search_handle;
    int has_match;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_saveDirectory))->DriveManager_ChdirDotThenPath();
    lib_sprintf(stats_file_pattern, g_playerStatsFilePattern, (const char *)(uintptr_t)player_name);
    search_handle = imp_FindFirstFileA(stats_file_pattern, &file_match);
    has_match = (search_handle != INVALID_HANDLE_VALUE);
    if (has_match) {
        do {
            imp_DeleteFileA(file_match.cFileName);
        } while (imp_FindNextFileA(search_handle, &file_match) != 0);
        imp_FindClose(search_handle);
    }
    return ((struct ObjUntyped *)((void *)(uintptr_t)player_name))->Player_ClearName();
}

/* 0x466160 */
void * ObjUntyped::Screen_GetStateName(void)
{
    int32_t state_index = (int32_t)this;
    void *state_name = (void *)g_nullScreenStateName;
    if (state_index != -1) {
        state_name = ((void * *)g_screenStateNames)[state_index];
    }
    return state_name;
}

/* 0x466180 */
uint32_t Mission_Advance(void)
{
    char name[32];
    struct AiDefaultLeafRecord *leaf;

    if (List4fe4c0_AdvanceToNextEntry() != 0) {
        Audio_OpenAndRestoreCategories();
        g_game->mission_selected = 0;
        ((struct ObjUntyped *)(1))->Audio_SetProgressSoundStopped();
        if (g_game->network_role == 0) {
            ((struct Game *)(g_game))->SetSubstate(PLAY_SUB_STATE);
            g_game->input_delay = 2;
            g_game->on_input_delay_done = Overlay_ShowDefaultBriefing;
        } else {
            ((struct Game *)(g_game))->SetSubstate(PLAY_SETUP_SUB_STATE);
        }
        if (((struct Game *)(g_game))->GetState() != 5)
            ((struct Game *)(g_game))->SetState(GAME_PLAY_STATE);
        return 1;
    }
    ((struct ObjUntyped *)(-1))->Screen_ChangeState();
    if (List4fe4c0_AdvanceToNextEntryAndSaveAsf() == 0)
        List4fe4c0_AdvanceToNextRecord();
    ((struct ObjUntyped *)(-1))->Screen_ChangeState();
    g_game->mission_selected = 1;
    leaf = (struct AiDefaultLeafRecord *)(uintptr_t)Progress_GetMission();
    strcpy(name, leaf->map_basename);
    strcpy(name + strlen(name), g_mapExtension);
    ((struct ObjUntyped *)(&g_game->map_filename))->CString_AssignSz(name);
    ((struct CMainFrame *)(g_mainFrame))->Game_PreparePlay();
    return 1;
}
