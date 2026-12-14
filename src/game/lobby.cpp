#include <windows.h>
#include <math.h>
#include <ddraw.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

/* 0x4662c0 */
uint32_t ObjUntyped::Lobby_InitHostScreen(void)
{
    struct Screen ** screen_out = (struct Screen **)this;
    Audio_StopAndFreeAll();
    imp_GetFocus();
    ((struct ObjUntyped *)((int32_t)g_mainFrame))->CMainFrame_GetWindowHandle();
    ((struct ObjUntyped *)(0))->Cursor_SetSystemVisibility();
    ((struct ObjUntyped *)((int32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    g_campaignStartAllowed = 0;
    for (int32_t i = 0; i < 4; i++)
        g_netConnection->rule_ack_flags[i] = 0;

    struct Screen *screen = Screen_Create((uint32_t)g_hostLobbyScreenSpec, g_hostLobbyScreenFlags);
    *screen_out = screen;
    screen->state_index = 5;
    Screen_ApplyDescriptor(screen, (const struct ScreenDescriptor *)g_hostLobbyDescriptor);

    struct Control *item = (struct Control *)screen->groups[13]->children[0];
    int16_t selection_index = (int16_t)((struct ObjUntyped *)(0))->Army_GetSlotMapping();
    uint32_t selection_entry = 0xf;
    if (selection_index != -1)
        selection_entry = ((const uint32_t *)g_armySlotColors)[selection_index];
    for (int32_t state = 0; state < 5; state++)
        Control_SetStateColor(item, state, selection_entry);

    struct Widget *list = screen->groups[19];
    struct Bounds pos = { 0 };
    for (int32_t i = 0; i < list->child_count; i++) {
        Control_Translate((struct Control *)list->children[i], &pos);
        pos.y = (int16_t)(pos.y + 20);
    }

    memset(g_unused_6a5704Address, 0, 0x87 * sizeof(uint32_t));
    for (int32_t i = 0; i < 6; i++)
        ((char **)g_chatLines)[i] = (char *)g_chatLineBuffers + i * 0x81;
    g_chatLineCount = 0;
    ((struct ObjUntyped *)((int32_t)g_mainFrame))->CMainFrame_InstallInputHandlers(g_lobbyHandlerTable);
    ((struct ObjUntyped *)((struct GameWnd *)g_mainFrame))->CMainFrame_SetKeyCallback((uint32_t)Screen_FilterVirtualKey);
    screen->needs_redraw = 1;

    for (int32_t i = 1; i < 4; i++) {
        int32_t player_id = g_netConnection->player_ids[i];
        if (player_id == -1)
            Net_RemoveAndCompactSlot(player_id);
    }
    if ((uint32_t)g_netConnection->slot_count < 4) {
        ((struct NetConnection *)(g_netConnection))->Net_RefreshSessionDescriptor();
        struct DirectPlaySessionDescriptor *desc = g_netConnection->session_descriptor;
        if (desc != NULL) {
            desc->session_flags &= 0xffffffde;
            ((struct NetConnection *)(g_netConnection))->Net_SetSessionDescriptor((uint32_t)desc, 0);
        }
    }
    Lobby_RefreshFocusedHostScreen();
    ((struct ObjUntyped *)(0))->Net_BroadcastReadyState();
    uint32_t timer_id = (uint32_t)imp_SetTimer(g_mainFrame->hwnd, 7, 1000, NULL);
    g_mainFrame->timer_id = (int32_t)timer_id;
    return 0;
}

/* 0x4664d0 */
uint32_t ObjUntyped::Lobby_LeaveHostScreen(void)
{
    uint32_t screen = (uint32_t)this;
    if (g_mainFrame->timer_id != 0) {
        imp_KillTimer(g_mainFrame->hwnd, g_mainFrame->timer_id);
        g_mainFrame->timer_id = 0;
    }
    ((struct ObjUntyped *)((void *)screen))->Screen_ReleaseAndClear();
    ((struct ObjUntyped *)((int32_t)g_mainFrame))->CMainFrame_InstallInputHandlers(g_restoredHandlers);
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_SetKeyCallback(0);
    Audio_OpenAndRestoreCategories();
    return 1;
}

/* 0x466530 */
uint32_t Lobby_RefreshFocusedHostScreen(void)
{
    if (g_screen != 0) {
        uint32_t state_index = Screen_GetStateIndex();
        if (state_index == 5) {
            struct GameWnd *wnd = g_mainFrame;
            HWND window_handle = (HWND)((struct ObjUntyped *)(wnd))->CMainFrame_GetWindowHandle();
            HWND focused_window = imp_GetFocus();
            if (focused_window == window_handle) {
                ((struct Screen *)(g_screen))->Lobby_UpdateArmyControlStates();
                ((struct Screen *)(g_screen))->Lobby_UpdateArmyBitmaps();
                ((struct Screen *)(g_screen))->Lobby_UpdatePlayerLabels();
                ((struct Screen *)(g_screen))->Lobby_ScanRuleFiles();
            }
        }
    }
    return 0;
}

/* 0x466590 */
uint32_t ObjUntyped::Lobby_InitClientScreen(void)
{
    void * screen_out = (void *)this;

    Audio_StopAndFreeAll();
    imp_GetFocus();
    ((struct ObjUntyped *)((int32_t)g_mainFrame))->CMainFrame_GetWindowHandle();
    ((struct ObjUntyped *)((int32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();

    struct Screen *screen = Screen_Create((uint32_t)g_clientLobbyScreenSpec, g_clientLobbyDescriptor);
    *(struct Screen **)screen_out = screen;
    screen->state_index = 6;
    Screen_ApplyDescriptor(screen, (const struct ScreenDescriptor *)&g_clientLobbyDescriptor);

    struct Control *item = (struct Control *)(screen->groups[13]->children[0]);
    int16_t selection_index = (int16_t)((struct ObjUntyped *)(0))->Army_GetSlotMapping();
    uint32_t selection_entry = selection_index == -1 ? 15 : ((const uint32_t *)g_armySlotColors)[selection_index];
    Control_SetStateColor(item, 0, selection_entry);
    Control_SetStateColor(item, 1, selection_entry);
    Control_SetStateColor(item, 2, selection_entry);
    Control_SetStateColor(item, 4, selection_entry);
    Control_SetStateColor(item, 3, selection_entry);

    memset(g_unused_6a5704Address, 0, 0x87 * sizeof(uint32_t));
    for (int32_t i = 0; i < 6; i++)
        ((char **)g_chatLines)[i] = (char *)g_chatLineBuffers + i * 0x81;
    g_chatLineCount = 0;

    ((struct ObjUntyped *)((int32_t)g_mainFrame))->CMainFrame_InstallInputHandlers(g_lobbyHandlerTable);
    ((struct ObjUntyped *)((struct GameWnd *)g_mainFrame))->CMainFrame_SetKeyCallback((uint32_t)Screen_FilterVirtualKey);
    screen->needs_redraw = 1;

    for (int32_t i = 1; i < 4; i++) {
        int32_t player_id = g_netConnection->player_ids[i];
        if (player_id == -1)
            Net_RemoveAndCompactSlot(player_id);
    }

    ((struct ObjUntyped *)(0))->Net_BroadcastReadyState();
    uint32_t map_status = Lobby_RefreshFocusedClientScreen();
    if (map_status != 0)
        ((struct ObjUntyped *)((int32_t)map_status))->Net_ReportMapValidationError();
    ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();

    uint32_t timer_id = imp_SetTimer(g_mainFrame->hwnd, 7, 1000, NULL);
    g_mainFrame->timer_id = (int32_t)timer_id;
    return 0;
}

/* 0x466720 */
uint32_t ObjUntyped::Lobby_LeaveClientScreen(void)
{
    uint32_t screen = (uint32_t)this;
    struct CMainFrame *mw = g_mainFrame;

    if (mw->timer_id != 0) {
        imp_KillTimer(mw->hwnd, mw->timer_id);
        mw->timer_id = 0;
    }

    ((struct ObjUntyped *)((void *)screen))->Screen_ReleaseAndClear();
    ((struct ObjUntyped *)((int32_t)mw))->CMainFrame_InstallInputHandlers(g_restoredHandlers);
    ((struct ObjUntyped *)(mw))->CMainFrame_SetKeyCallback(0);
    Audio_OpenAndRestoreCategories();

    return 1;
}

/* 0x466780 */
uint32_t Lobby_RefreshFocusedClientScreen(void)
{
    uint32_t eax;
    eax = (uint32_t)g_screen;
    uint32_t window_handle;

    if (eax == 0) {
        goto	skip;
    }

    eax = Screen_GetStateIndex();
    if (eax != 6) {
        goto	skip;
    }

    window_handle = (uint32_t)((struct ObjUntyped *)(g_mainFrame))->CMainFrame_GetWindowHandle();
    if (imp_GetFocus() != (HWND)window_handle) {
        goto	skip;
    }

    ((struct Screen *)(g_screen))->Lobby_UpdateArmyControlStates();
    ((struct Screen *)(g_screen))->Lobby_UpdateArmyBitmaps();
    ((struct Screen *)(g_screen))->Lobby_UpdatePlayerLabels();
    return ((struct Screen *)(g_screen))->Lobby_RefreshMapPreview();

skip:
    return 0;
}

/* 0x4667e0 */
uint32_t Control::Lobby_SelectArmy(void)
{
    struct Control * army_control = this;

    int32_t selection_index = army_control->selection_key;
    int32_t current_selection = (int16_t)((struct ObjUntyped *)(0))->Army_GetSlotMapping();

    if (selection_index == current_selection) {
        Net_GetRemotePlayerSlot((uint32_t)g_netConnection->local_slot_player_id);
    } else {
        ((struct NetConnection *)(g_netConnection))->Net_SwapSlotArmies((uint32_t)g_netConnection->local_slot_player_id, selection_index);
    }

    for (int32_t i = 1; i <= 4; i++) {
        if (i != selection_index) {
            struct Widget *group = g_screen->groups[i];
            if (group != NULL) {
                struct Control *item = (struct Control *)group->children[0];
                if (item != NULL && ((struct Control *)(item))->GetState() != 2) {
                    Control_SetState(item, 0);
                }
            }
        }
    }

    army_control->needs_redraw = 1;
    army_control->flags |= 0x800u;

    ((struct ObjUntyped *)((uint32_t)selection_index))->Net_RequestArmySlot();

    if (g_netConnection->is_host != 0) {
        Lobby_RefreshFocusedHostScreen();
        ((struct ObjUntyped *)(0))->Net_BroadcastPlayerRoster();
    }

    return 1;
}

/* 0x4668b0 */
uint32_t AM_FASTCALL Lobby_StartCampaign(uint32_t start_control, uint32_t unused_edx)
{
    struct Control *obj = (struct Control *)(uintptr_t)start_control;
    (void)unused_edx;

    if (g_campaignStartAllowed == 0 || ((struct NetConnection *)(g_netConnection))->Net_AreAllPlayersUnready() == 0) {
        Control_SetState(obj, 0);
        Audio_PlaySound(0x3f0, 0x4001);
        g_campaignStartAllowed = 0;
        return 1;
    }

    if (g_netConnection->lobby_connected != 0 && g_campaignCdChecked == 0) {
        Display_EnterGdi();
        uint32_t cd_check_result = ((struct Control *)(obj))->Audio_MuteFindCdromOpen();
        ((struct CMainFrame *)(g_mainFrame))->Display_LeaveGdi();
        if (cd_check_result == 0) {
            return 1;
        }
        g_campaignCdChecked = 1;
    }

    imp_PostMessageA(g_mainFrame->hwnd, 0x466, 0, 0);
    Net_BroadcastSessionStart();
    Control_SetState(obj, 0);
    g_game->entering_play = 0;
    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_campaignsDirectory))->DriveManager_ChdirDotThenPath();
    ((struct ObjUntyped *)(g_campaignFilename))->Keywords_LoadInput();
    ((struct CMainFrame *)(g_mainFrame))->Game_PreparePlay();
    g_campaignStartAllowed = 0;
    return 1;
}

/* 0x4669b0 */
uint32_t ObjUntyped::Lobby_Disconnect(void)
{
    uint32_t unused_ecx = (uint32_t)this;
    (void)unused_ecx;

    struct NetConnection *connection = g_netConnection;
    int32_t was_connected = connection->lobby_connected;

    ((struct NetConnection *)(connection))->Net_ResetConnection();
    ((struct ObjUntyped *)(1))->Screen_ChangeState();
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)g_mainFrame->hwnd))->Audio_Open();
    g_game->network_role = 0;

    if (was_connected != 0) {
        return CMainFrame_PostClose();
    }
    return 1;
}

/* 0x466a00 */
uint32_t Control::Lobby_SelectRule(void)
{
    struct Control * rule_control = this;
    struct MapPreview record;
    char rule_basename[0x40];

    if (rule_control->linked_control == rule_control)
        return 0;
    if (rule_control->linked_control != NULL)
        Control_SetState(rule_control->linked_control, 0);
    if (rule_control->flags == 0x800)
        return 0;

    memset(&record, 0, sizeof(record));
    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_mapsDirectory))->DriveManager_ChdirDotThenPath();
    strcpy(rule_basename, rule_control->text);
    if (rule_basename[0] == '\0')
        return 0xffffffff;

    ((struct ObjUntyped *)(&g_game->rule_filename))->CString_AssignSz(rule_basename);
    ((struct ObjUntyped *)(&g_game->rule_filename))->CString_AppendSz(g_ruleExtension);
    g_ruleParseStatus = ((struct ObjUntyped *)(g_game->rule_filename.data))->Lobby_ParseRuleFile();
    if (g_ruleParseStatus == 0) {
        g_screen->groups[16]->needs_redraw = 1;
        String_CopyBeforeFirstDot(record.bitmap_name, g_game->map_filename.data);
        if (((struct ObjUntyped *)(g_game->map_filename.data))->File_Exists()) {
            g_game->map_header_checksum = ((struct ObjUntyped *)(g_game->map_filename.data))->Map_ReadFormChecksum();
        } else {
            strcpy(record.bitmap_name, (const char *)(uintptr_t)g_defaultPreviewBasename);
            ((struct ObjUntyped *)(&g_game->map_filename))->CString_AssignSz((const char *)g_mapFilenameFallback);
        }
    } else {
        strcpy(record.bitmap_name, (const char *)(uintptr_t)g_defaultPreviewBasename);
    }

    g_ruleSelectionResetWord = 0;
    g_netConnection->local_rule_ack = 1;
    memcpy(record.bitmap_name + strlen(record.bitmap_name), g_previewBitmapSuffix, strlen(g_previewBitmapSuffix) + 1);
    if (Widget_LoadNamedImage((uint32_t)(uintptr_t)g_screen->groups[0], (int32_t)(uintptr_t)&record))
        g_campaignStartAllowed = 0;

    g_mapValidationStatus = ((struct MapPreview *)(&record))->Lobby_ValidateMap();
    if (g_mapValidationStatus == 0)
        ((struct ObjUntyped *)(1))->Lobby_ReloadRuleIfChanged();
    else
        ((struct ObjUntyped *)(g_mapValidationStatus))->Net_ReportMapValidationError();

    rule_control->linked_control = rule_control;
    struct Widget *list = g_screen->groups[19];
    for (int32_t i = 0; i < list->child_count; i++) {
        struct Control *other = (struct Control *)list->children[i];
        if (other != rule_control) {
            other->linked_control = NULL;
            Control_SetState(other, 0);
        }
    }

    rule_control->flags |= 0x800;
    ((struct Screen *)(g_screen))->Lobby_ScanRuleFiles();
    ((struct ObjUntyped *)(1))->Net_BroadcastPlayerRoster();
    return 1;
}

/* 0x466c90 */
uint32_t Control::Lobby_ScrollRulesUp(void)
{
    struct Control * scroll_control = this;
    if (g_ruleScrollIndex != 0) {
        int32_t rule_index = (int32_t)(g_ruleScrollIndex - 1);
        struct Widget *panel = g_screen->groups[19];
        char **rule_names = (char **)g_ruleNames;
        int32_t child_index;
        g_ruleScrollIndex = (uint32_t)rule_index;
        for (child_index = 0; child_index < panel->child_count; child_index++, rule_index++) {
            if (rule_index >= (int32_t)g_ruleNameCount) {
                break;
            }
            struct Control *item = (struct Control *)panel->children[child_index];
            char path[0x40];
            item->linked_control = NULL;
            Control_SetText(item, rule_names[rule_index]);
            strcpy(path, rule_names[rule_index]);
            memcpy(path + strlen(path), g_ruleExtension, strlen(g_ruleExtension) + 1);
            if (strcmp(path, g_game->rule_filename.data) == 0) {
                item->state = 2;
                item->flags |= 0x800;
            } else {
                item->state = 0;
                item->flags &= ~0x800u;
            }
            item->needs_redraw = 1;
        }
        ((struct Widget *)((int32_t)(uintptr_t)panel))->RequestRedraw();
    } else {
        Audio_PlaySound(0x3f0, 0x4001);
    }
    Control_SetState(scroll_control, 0);
    scroll_control->needs_redraw = 1;
    ((struct Widget *)((int32_t)(uintptr_t)g_screen->groups[20]))->RequestRedraw();
    return 0;
}

/* 0x466e50 */
uint32_t Control::Lobby_ScrollRulesDown(void)
{
    struct Control * scroll_control = this;

    if ((int32_t)(g_ruleScrollIndex + 4) <= (int32_t)g_ruleNameCount) {
        int32_t rule_index = (int32_t)(g_ruleScrollIndex + 1);
        g_ruleScrollIndex = (uint32_t)rule_index;

        struct Widget *panel = g_screen->groups[19];
        char **rule_names = (char **)g_ruleNames;
        int32_t child_index;

        for (child_index = 0; child_index < panel->child_count; child_index++, rule_index++) {
            if (rule_index >= (int32_t)g_ruleNameCount) {
                break;
            }
            struct Control *item = (struct Control *)panel->children[child_index];
            char path[0x40];

            item->linked_control = NULL;
            Control_SetText(item, rule_names[rule_index]);
            strcpy(path, rule_names[rule_index]);
            memcpy(path + strlen(path), g_ruleExtension, strlen(g_ruleExtension) + 1);
            if (strcmp(path, g_game->rule_filename.data) == 0) {
                item->state = 2;
                item->flags |= 0x800;
            } else {
                item->state = 0;
                item->flags &= ~0x800u;
            }
            item->needs_redraw = 1;
        }
        ((struct Widget *)((int32_t)(uintptr_t)panel))->RequestRedraw();
    } else {
        Audio_PlaySound(0x3f0, 0x4001);
    }

    Control_SetState(scroll_control, 0);
    scroll_control->needs_redraw = 1;
    ((struct Widget *)((int32_t)(uintptr_t)g_screen->groups[20]))->RequestRedraw();
    return 0;
}

/* 0x467010 */
uint32_t Lobby_ReturnZero1(void)
{
    return 0;
}

/* 0x467020 */
uint32_t Lobby_ReturnZero2(void)
{
    return 0;
}

/* 0x467030 */
uint32_t Screen::Lobby_UpdateArmyControlStates(void)
{
    struct Screen * screen = this;
    uint32_t control_state;

    for (int32_t group_index = 0; group_index < 4; ++group_index) {
        struct Widget *group = screen->groups[group_index + 1];
        struct Control *object = (struct Control *)(group->children[0]);
        int32_t slot_index;

        for (slot_index = 0; slot_index < 4; ++slot_index) {
            int32_t player_id = g_netConnection->player_ids[slot_index];
            if (player_id == 0 || player_id == -1)
                continue;

            if ((int16_t)((struct ObjUntyped *)(slot_index))->Army_GetSlotMapping() == group_index && slot_index != 0) {
                control_state = Control_SetState(object, 0);
                break;
            }

            if ((int16_t)((struct ObjUntyped *)(slot_index))->Army_GetSlotMapping() == group_index && slot_index == 0) {
                control_state = ((struct Control *)((int32_t)(intptr_t)object))->GetState();
                break;
            }
        }

        if (slot_index == 4)
            control_state = Control_SetState(object, 0);

        object->needs_redraw = 1;
    }

    return control_state;
}

/* 0x4670e0 */
uint32_t Screen::Lobby_UpdateArmyBitmaps(void)
{
    struct Screen * screen = this;
    int32_t slot_index;

    ((struct ObjUntyped *)((uint32_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
    for (slot_index = 0; slot_index < 4; ++slot_index) {
        struct Widget *group = screen->groups[slot_index + 5];
        struct Control *object = (struct Control *)group->children[0];
        int16_t selection_index;
        uint32_t bitmap_name;

        if (g_netConnection->player_ids[slot_index] == 0 ||
            g_netConnection->player_ids[slot_index] == -1) {
            bitmap_name = g_noSelectionBitmap;
        } else {
            selection_index = (int16_t)((struct ObjUntyped *)((uint32_t)slot_index))->Army_GetSlotMapping();
            if (selection_index == -1)
                bitmap_name = g_noSelectionBitmap;
            else
                bitmap_name = ((uint32_t *)g_armySelectionBitmaps)[selection_index];
        }

        Control_SetStateImage((uint32_t)object, 0, bitmap_name);
        object->needs_redraw = 1;
    }

    return 0;
}

/* 0x467160 */
int32_t AM_FASTCALL Graphics_FitTextToBox(char *text, struct Widget *widget)
{

    size_t text_length = 0;
    while (text[text_length] != '\0') {
        text_length++;
    }

    int32_t text_width = Text_GetPrimaryWidth(text, (int32_t)widget->font_index);
    if (text_width != 0 && widget->box_width != 0 && text_length != 0) {
        while (text_width > (int32_t)widget->box_width) {
            text_length--;
            text[text_length] = '\0';
            text_width = Text_GetPrimaryWidth(text, (int32_t)widget->font_index);
            if (text_length == 0) {
                break;
            }
        }
    }

    return text_width;
}

/* 0x4671c0 */
uint32_t Lobby_RefreshFocusedPlayerLabels(void)
{
    HWND window_handle = (HWND)((struct ObjUntyped *)((int32_t)g_mainFrame))->CMainFrame_GetWindowHandle();
    HWND focused_window = imp_GetFocus();
    if (focused_window == window_handle) {
        int state_index = Screen_GetStateIndex();
        if (state_index != 5) {
            state_index = Screen_GetStateIndex();
            if (state_index != 6) {
                return 0;
            }
        }
        if (*(uint32_t *)g_screenAddress != 0) {
            ((struct Screen *)(*(uint32_t *)g_screenAddress))->Lobby_UpdatePlayerLabels();
        }
    }
    return 0;
}

/* 0x467200 */
uint32_t Screen::Lobby_UpdatePlayerLabels(void)
{
    struct Screen * screen = this;

    for (int32_t slot = 0; slot < 4; ++slot) {
        struct ArmyItem *item = (struct ArmyItem *)(uintptr_t)
            screen->groups[slot + 9];
        int32_t player_id;

        if (item == NULL)
            continue;

        player_id = g_netConnection->player_ids[slot];
        if (player_id != 0 && player_id != -1) {
            char player_name[0x40];

            lib_crt_strncpy(player_name, g_netConnection->player_names[slot],
                0x40);
            Graphics_FitTextToBox(player_name, (struct Widget *)((int32_t)(intptr_t)item));
            Widget_SetTextColorIndex((struct Widget *)item, ((struct ObjUntyped *)(player_id))->Net_GetPlayerStatus());
            Widget_SetText((struct Widget *)(item), player_name);
        } else {
            int32_t text_flag_address = ((struct ObjUntyped *)((int32_t)(intptr_t)item))->Widget_GetText();

            if (*(uint8_t *)(uintptr_t)text_flag_address == 0)
                continue;
            *(uint8_t *)(uintptr_t)text_flag_address = 0;
        }

        item->at_order_cell = 1;
    }

    return 0;
}

/* 0x4672a0 */
uint32_t ObjUntyped::Net_GetPlayerStatus(void)
{
    int32_t player_id = (int32_t)this;

    uint32_t sample_average = (uint32_t)((struct ObjUntyped *)((uint32_t)player_id))->Net_GetPlayerRoundTrip();
    if (player_id == g_netConnection->local_player_id) {
        return 10;
    }

    uint32_t player_status = 10;
    if (sample_average > 0x4e2U) {
        player_status = 9;
    } else if (sample_average > 0x3e8U) {
        player_status = 1;
    } else if (sample_average > 0x2eeU) {
        player_status = 11;
    }

    const struct NetPlayerRecord *record =
        (const struct NetPlayerRecord *)(uintptr_t)((struct ObjUntyped *)(player_id))->Net_FindPlayerRecord();
    if (record != NULL) {
        uint32_t current_tick = imp_GetTickCount();
        if (current_tick - record->in_order_tick > 0x4e2U) {
            player_status = 20;
        }
    }

    uint32_t player_slot = Net_LookupRemotePlayerSlot((uint32_t)player_id);
    if (g_netConnection->player_ready[player_slot] != 0U) {
        return 19;
    }
    return player_status;
}

static char *copy_string(char *dst, const char *src)
{
    while ((*dst = *src) != '\0') {
        ++dst;
        ++src;
    }
    return dst;
}

static int rule_name_matches(char *path, const char *name)
{
    copy_string(copy_string(path, name), g_ruleExtension);
    const char *current = g_game->rule_filename.data;
    for (;;) {
        if (path[0] != current[0]) {
            return 0;
        }
        if (path[0] == '\0') {
            return 1;
        }
        if (path[1] != current[1]) {
            return 0;
        }
        if (path[1] == '\0') {
            return 1;
        }
        path += 2;
        current += 2;
    }
}

/* 0x467330 */
uint32_t Screen::Lobby_ScanRuleFiles(void)
{
    struct Screen * screen = this;
    char **rule_names = (char ** )(g_ruleNames);
    union {
        char search_pattern[0x8c + sizeof(WIN32_FIND_DATAA)];
        struct {
            char path_prefix[0x8c];
            WIN32_FIND_DATAA data;
        } search;
        struct {
            char prefix[0x40];
            struct MapPreview result;
        } validation;
    } scratch;
    WIN32_FIND_DATAA *file_match = &scratch.search.data;
    int found_current_rule = 0;
    int32_t list_index;

    Lobby_FreeRuleNames();
    copy_string(scratch.search_pattern, g_ruleFilePattern);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_mapsDirectory))->DriveManager_ChdirDotThenPath();
    HANDLE search_handle = imp_FindFirstFileA(scratch.search_pattern, file_match);
    if (search_handle != INVALID_HANDLE_VALUE) {
        while ((int32_t)g_ruleNameCount < 0x30) {
            const char *filename_end = file_match->cFileName;
            while (*filename_end != '\0') {
                ++filename_end;
            }
            int32_t basename_length = (int32_t)(filename_end - file_match->cFileName) - 4;
            if (basename_length != 0) {
                uint32_t allocation_size = (uint32_t)basename_length + 1u;
                char *rule_basename = (char *)lib_malloc(allocation_size);
                if (rule_basename == NULL) {
                    return 0;
                }
                memset(rule_basename, 0, (size_t)basename_length);
                lib_crt_strncpy(rule_basename, file_match->cFileName, (uint32_t)basename_length);
                rule_basename[basename_length] = 0;
                rule_names[g_ruleNameCount] = rule_basename;
                g_ruleNameCount = g_ruleNameCount + 1;
            }
            if (!imp_FindNextFileA(search_handle, file_match)) {
                break;
            }
        }
    }
    imp_FindClose(search_handle);

    struct Widget *panel = screen->groups[19];
    if ((int32_t)g_ruleNameCount > 0) {
        for (list_index = 0; list_index < (int32_t)g_ruleNameCount; list_index++) {
            if (rule_name_matches(scratch.search_pattern, rule_names[list_index])) {
                int32_t scroll_index = (int32_t)g_ruleScrollIndex;
                if (list_index < scroll_index) {
                    g_ruleScrollIndex = (uint32_t)list_index;
                    scroll_index = list_index;
                }
                if (g_firstRuleScan != 0) {
                    g_ruleScrollIndex = (uint32_t)list_index;
                    scroll_index = list_index;
                }
                if (list_index >= (int32_t)((uint32_t)scroll_index + (uint32_t)panel->child_count)) {
                    g_ruleScrollIndex = (uint32_t)list_index;
                    scroll_index = list_index;
                }
                int32_t max_scroll_index = (int32_t)(g_ruleNameCount - (uint32_t)panel->child_count);
                if (scroll_index > max_scroll_index) {
                    g_ruleScrollIndex = (uint32_t)max_scroll_index;
                }
                break;
            }
        }
    }

    panel->needs_redraw = 1;
    int32_t rule_index = (int32_t)g_ruleScrollIndex;
    for (list_index = 0; list_index < panel->child_count; list_index++, rule_index++) {
        if (rule_index >= (int32_t)g_ruleNameCount) {
            break;
        }
        struct RuleListItem *item = (struct RuleListItem *)panel->children[list_index];
        if (item != NULL) {
            Control_SetText(item, rule_names[rule_index]);
            if (rule_name_matches(scratch.search_pattern, rule_names[rule_index])) {
                item->state = 2;
                if (g_firstRuleScan == 0) {
                    item->flags |= 0x800;
                }
                found_current_rule = 1;
            } else {
                item->state = 0;
                item->flags &= ~0x800u;
            }
            item->unused_03c = 1;
        }
    }
    if (!found_current_rule) {
        ((struct RuleListItem *)panel->children[0])->state = 2;
    }

    g_netConnection->local_rule_ack = 1;
    int32_t map_status = ((struct MapPreview *)(&scratch.validation.result))->Lobby_ValidateMap();
    struct Widget *first = screen->groups[0];
    uint32_t refresh_result = Widget_LoadNamedImage((uint32_t)(uintptr_t)first, (int32_t)(uintptr_t)&scratch.validation.result);
    first->needs_redraw = 1;
    if (map_status == 0) {
        refresh_result = ((struct ObjUntyped *)(0))->Lobby_ReloadRuleIfChanged();
    }
    g_firstRuleScan = 0;
    return refresh_result;
}

/* 0x467720 */
uint32_t AM_FASTCALL Net_ReportRemoteMapError(int32_t error_code, uint32_t rule_filename)
{
    char chat_line[0x7f];
    char error_text[0x40];
    const char *format_argument = (const char *)(uintptr_t)rule_filename;
    const char *name_separator = (const char *)g_chatNameSeparator;
    uint32_t selection_index;
    size_t text_length;
    const char *error_format;

    ((struct ObjUntyped *)((uint32_t)error_code))->Net_SendRuleResponse();

    selection_index = ((struct NetConnection *)(g_netConnection))->Net_ReadSlotArmy(0);
    chat_line[0] = (char)(uint8_t)(selection_index + 1);
    text_length = strlen((const char *)(g_netConnection->local_army_name));
    memcpy(chat_line + 1, g_netConnection->local_army_name, text_length + 1);
    text_length = strlen(name_separator);
    memcpy(chat_line + 1 + strlen(chat_line + 1), name_separator, text_length + 1);

    if (error_code == 1)
        error_format = g_damagedMapFormat;
    else if (error_code == 2)
        error_format = g_missingMapFormat;
    else if (error_code == 3)
        error_format = g_damagedScriptFormat;
    else
        error_format = (const char *)(uintptr_t)0;

    lib_sprintf(error_text, error_format, format_argument);

    text_length = strlen(error_text);
    memcpy(chat_line + 1, error_text, text_length + 1);
    ((struct ObjUntyped *)(chat_line))->Lobby_AppendChatLine();
    return ((struct ObjUntyped *)(chat_line))->Net_BroadcastChatText();
}

/* 0x467830 */
uint32_t Net_SendMapValidationSuccess(void)
{
    return ((struct ObjUntyped *)(0))->Net_SendRuleResponse();
}

/* 0x467840 */
int32_t Screen::Lobby_RefreshMapPreview(void)
{
    struct Screen * screen = this;
    struct MapPreview result;
    struct Widget *ctrl;
    int32_t map_status;

    if (g_netConnection->host_player_token == 0) {
        return 0;
    }

    ((struct ObjUntyped *)(0))->Lobby_ReloadRuleIfChanged();
    map_status = ((struct MapPreview *)(&result))->Lobby_ValidateMap();
    if (map_status != 0) {
        ((struct ObjUntyped *)(map_status))->Net_ReportMapValidationError();
    }

    ctrl = screen->groups[0];
    Widget_LoadNamedImage((uint32_t)ctrl, (int32_t)&result);
    ctrl->needs_redraw = 1;
    screen->groups[16]->needs_redraw = 1;

    if (map_status == 0) {
        ((struct ObjUntyped *)(0))->Lobby_ReloadRuleIfChanged();
    }

    return map_status;
}

/* 0x4678c0 */
int32_t MapPreview::Lobby_ValidateMap(void)
{
    struct MapPreview * preview_out = this;
    memset(preview_out, 0, sizeof(*preview_out));
    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_mapsDirectory))->DriveManager_ChdirDotThenPath();

    struct Game *game = g_game;
    char *map_name = game->map_filename.data;
    int32_t map_status = 0;
    if (*map_name == '\0') {
        map_status = 5;
    } else if (!((struct ObjUntyped *)(map_name))->File_Exists()) {
        map_status = 2;
    } else {
        uint32_t header_checksum = ((struct ObjUntyped *)((uintptr_t)g_game->map_filename.data))->Map_ReadFormChecksum();
        game = g_game;
        if (header_checksum != (uint32_t)game->map_header_checksum) {
            map_status = 1;
        } else if (!g_netConnection->is_host &&
                   game->expected_rule_checksum != game->rule_checksum) {
            map_status = 3;
        }
    }

    if (map_status == 0) {
        char map_basename[128];
        map_name = game->map_filename.data;
        size_t filename_length = strlen(map_name);
        memcpy(map_basename, map_name, filename_length + 1);
        if (map_basename[0] == '\0')
            return 0;

        if (filename_length >= 4)
            map_basename[filename_length - 4] = '\0';

        strcpy(preview_out->bitmap_name, map_basename);
        strcpy(preview_out->bitmap_name + strlen(preview_out->bitmap_name), g_previewBitmapSuffix);
        Net_SendMapValidationSuccess();
    } else if (map_status != 3) {
        strcpy(preview_out->bitmap_name, g_defaultPreviewBitmap);
    }

    return map_status;
}

/* 0x467a70 */
uint32_t ObjUntyped::Net_ReportMapValidationError(void)
{
    int32_t map_status = (int32_t)this;
    switch (map_status) {
    case 1:
        Net_ReportRemoteMapError(1, (uint32_t)(uintptr_t)g_game->rule_filename.data);
        break;
    case 2:
        Net_ReportRemoteMapError(2, (uint32_t)(uintptr_t)g_game->rule_filename.data);
        break;
    case 3:
        Net_ReportRemoteMapError(3, (uint32_t)(uintptr_t)g_game->rule_filename.data);
        break;
    default:
        break;
    }
    return (uint32_t)map_status;
}

/* 0x467ad0 */
uint32_t Screen::Lobby_DrawChatLines(void)
{
    struct Screen * screen = this;
    RECT chat_box;
    int16_t text_extent[4];
    char text_buffer[0x84];

    Screen_GetActiveControl();

    struct Widget *group = screen->groups[14];
    if (group == NULL)
        return 0;
    const struct Bounds *widget_bounds = ((struct Widget *)(group))->GetBox();
    if (widget_bounds == NULL)
        return 0;

    chat_box.left = group->origin_x + group->placement_x + widget_bounds->x;
    chat_box.top = widget_bounds->y + group->origin_y + group->placement_y;
    chat_box.right = widget_bounds->width + chat_box.left;
    chat_box.bottom = widget_bounds->height + chat_box.top;
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)&chat_box))->Cursor_RestoreOverlappingBackground();
    Surface_FillPrimaryRect(&chat_box, 0);

    text_buffer[0] = 'M';
    text_buffer[1] = '\0';
    if (Text_MeasureOnPrimary(text_buffer, text_extent, 0) != 0) {
        text_extent[2] = 10;
        text_extent[3] = 14;
    }

    uint32_t line_color = 0;
    for (int32_t i = 0; i < (int32_t)g_chatLineCount; ++i) {
        char *chat_line = ((char **)g_chatLines)[i];
        if (*chat_line == '\0')
            continue;
        if ((int8_t)*chat_line > 0 && (int8_t)*chat_line < 0x20) {
            line_color = ((const uint32_t *)g_chatLineColors)[(int8_t)*chat_line];
            ++chat_line;
        }
        memcpy(text_buffer, chat_line, 0x80);
        text_buffer[0x80] = '\0';
        int32_t wrapped_line_count = Graphics_DrawTextWrapped(&chat_box, chat_line, 0x80, line_color, 0);
        chat_box.top += text_extent[3] * wrapped_line_count;
    }
    return 0;
}

/* 0x467c10 */
uint32_t ObjUntyped::Lobby_ReloadRuleIfChanged(void)
{
    int32_t force_reload = (int32_t)this;
    uint32_t reload_result;
    int32_t filename_length = 0;
    int32_t basename_length;
    const char *rule = g_game->rule_filename.data;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_mapsDirectory))->DriveManager_ChdirDotThenPath();
    while (rule[filename_length] != '\0')
        ++filename_length;
    basename_length = filename_length - 4;
    reload_result = (uint32_t)(uintptr_t)g_game;
    if (basename_length <= 0)
        return reload_result;

    if (force_reload == 0 &&
        crt_strncmp((const char *)g_ruleBasename, rule, (size_t)basename_length) == 0)
        return 0;

    lib_crt_strncpy((char *)g_ruleBasename, (char *)rule, (uint32_t)basename_length);
    ((char *)g_ruleBasename)[basename_length] = '\0';
    reload_result = ((struct ObjUntyped *)((char *)rule))->Lobby_ParseRuleFile();
    if (reload_result != 0)
        g_ruleDescriptionStart = 0;
    return reload_result;
}

/* 0x467c90 */
uint32_t Screen::Lobby_DrawRuleText(void)
{
    struct Screen * screen = this;
    struct {
        RECT text_box;
        char text_buffer[0x104];
    } local;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_mapsDirectory))->DriveManager_ChdirDotThenPath();

    for (int i = 0; i < 2; ++i) {
        const char *rule_text = i == 0 ? g_ruleBasename : g_ruleDescriptionStartAddress;
        int32_t text_length = 0;

        if (i == 0) {
            while (rule_text[text_length] != '\0')
                ++text_length;
            if (text_length == 0)
                continue;
        }

        struct Widget *group = screen->groups[15 + i];
        const struct Bounds *bounds =
            (const struct Bounds *)(uintptr_t)((struct Widget *)(group))->GetBox();
        if (bounds == NULL)
            return 0;

        local.text_box.left = group->origin_x + group->placement_x + bounds->x + 4;
        local.text_box.top = group->origin_y + group->placement_y + bounds->y;
        local.text_box.right = local.text_box.left + bounds->width - 4;
        local.text_box.bottom = local.text_box.top + bounds->height;
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)&local.text_box))->Cursor_RestoreOverlappingBackground();
        Surface_FillPrimaryRect(&local.text_box, 0);

        if (i == 1) {
            while (rule_text[text_length] != '\0')
                ++text_length;
            if (text_length == 0)
                return 0;
            if (text_length > 0xff)
                text_length = 0xff;
        }

        for (int32_t j = 0; j < text_length; ++j)
            local.text_buffer[j] = rule_text[j];
        local.text_buffer[text_length] = '\0';

        uint32_t wrapped_line_count = (uint32_t)Graphics_DrawTextWrapped(&local.text_box, local.text_buffer, text_length, 0xffffff, 0);
        if (i == 1)
            return wrapped_line_count;
    }
    return 0;
}

/* 0x467e40 */
uint32_t ObjUntyped::Lobby_ConsumeTextRedrawFlags(void)
{
    int32_t screen = (int32_t)this;
    uint32_t needs_redraw = 0;
    int32_t *description_widget = *(int32_t **)(screen + 0xb0);
    int32_t *description_redraw_ptr = description_widget + 0x9c / 4;
    int32_t description_redraw = *description_redraw_ptr;
    *description_redraw_ptr = 0;
    if (description_redraw != 0) {
        needs_redraw = 1;
    }
    int32_t *chat_widget = *(int32_t **)(screen + 0xa8);
    int32_t *chat_redraw_ptr = chat_widget + 0x9c / 4;
    int32_t chat_redraw = *chat_redraw_ptr;
    *chat_redraw_ptr = 0;
    if (chat_redraw != 0) {
        needs_redraw = 1;
    }
    return needs_redraw;
}

/* 0x467e90 */
uint32_t ObjUntyped::Lobby_DrawText(void)
{
    uint32_t screen = (uint32_t)this;
    uint32_t text_screen = screen;
    uint32_t chat_draw_result = ((struct Screen *)(text_screen))->Lobby_DrawChatLines();
    uint32_t rule_draw_result = ((struct Screen *)(text_screen))->Lobby_DrawRuleText();
    return rule_draw_result;
}

/* 0x467eb0 */
uint32_t Lobby_FreeRuleNames(void)
{
    uint32_t rule_name_count;
    rule_name_count = g_ruleNameCount;
    uint32_t rule_index;
    rule_index = 0;
    void ** rule_name_slot;
    rule_name_slot = (void **)g_ruleNames;

    if ((int32_t)rule_name_count <= 0) {
        goto	skip_loop;
    }

    do {
        if (*rule_name_slot != 0) {
            lib_free(*rule_name_slot);
            *rule_name_slot = 0;
        }
        rule_index++;
        rule_name_slot++;
    } while ((int32_t)rule_index < (int32_t)rule_name_count);

skip_loop:
    g_ruleNameCount = 0;
    return 0;
}

/* 0x467f00 */
uint32_t ObjUntyped::Lobby_AppendChatLine(void)
{
    char * chat_line = (char *)this;
    uint32_t shift_copy_size = 0;

    if (!g_screen) {
        return 0;
    }

    uint32_t message_length = 0;
    while (chat_line[1 + message_length]) {
        message_length++;
    }
    uint32_t copy_length = message_length;
    if (copy_length > 0x7f) {
        copy_length = 0x7f;
    }

    if ((int32_t)g_chatLineCount < 4) {
        g_chatLineCount++;
    } else {
        char **chat_lines = (char **)g_chatLines;
        for (int i = 0; i < 3; i++) {
            char *source_line = chat_lines[i + 1];
            uint32_t line_copy_size = 0;
            while (source_line[line_copy_size]) {
                line_copy_size++;
            }
            line_copy_size += 1;
            memcpy(chat_lines[i], source_line, line_copy_size);
            shift_copy_size = line_copy_size;
        }
    }

    char *destination_line = ((char **)&g_chatLineCount)[g_chatLineCount];
    if (!destination_line) {
        return shift_copy_size;
    }

    memset(destination_line, 0, 0x80);
    destination_line[0x80] = 0;

    char line_prefix = chat_line[0];
    if (line_prefix > 0 && line_prefix < 0x20) {
        destination_line[0] = line_prefix;
        lib_crt_strncpy(destination_line + 1, chat_line + 1, copy_length);
        destination_line[copy_length + 1] = 0;
    } else {
        lib_crt_strncpy(destination_line, chat_line, copy_length + 1);
        destination_line[copy_length + 1] = 0;
    }

    g_chatLineAppended = 1;
    g_screen->groups[14]->needs_redraw = 1;
    return 1;
}

/* 0x467ff0 */
int32_t AM_FASTCALL Graphics_DrawTextWrapped(struct tagRECT *text_box, char *text_cursor, int32_t line_limit, uint32_t text_color, int32_t font_index)
{

    if (text_box == NULL || text_cursor == NULL)
        return 0;

    uint32_t line_buffer_size = (uint32_t)line_limit + 16;
    char *line_buffer = (char *)(uintptr_t)lib_malloc(line_buffer_size);
    if (line_buffer == NULL)
        return 0;

    int16_t draw_x = (int16_t)text_box->left;
    int16_t draw_y = (int16_t)text_box->top;
    int32_t box_width = (int32_t)((uint32_t)text_box->right - (uint32_t)text_box->left);
    int32_t line_count = 0;
    int16_t text_extent[4];
    Text_SetColors(text_color, 0);

    for (;;) {
        int32_t line_position = 0;
        int8_t space_position = -1;

        for (;;) {
            line_buffer[line_position] = *text_cursor;
            line_buffer[line_position + 1] = '\0';
            char character = *text_cursor;

            if (character == '\0' || character == '\n' || character == ' ') {
                if (character == '\0')
                    line_buffer[line_position] = '\0';
                text_extent[0] = text_extent[1] = 0;
                if (Text_MeasureOnPrimary(line_buffer, text_extent, font_index) != 0)
                    return 0;

                if (character == '\0') {
                    int needs_wrap = text_extent[2] > box_width;
                    if (needs_wrap)
                        line_buffer[space_position] = '\0';
                    else
                        line_buffer[line_position + 1] = '\0';

                    Text_DrawOnSurface(g_primarySurface, g_primaryOriginX + draw_x, g_primaryOriginY + draw_y,
                                 line_buffer, font_index, NULL);
                    ++line_count;

                    if (needs_wrap) {
                        draw_y = (int16_t)(draw_y + text_extent[3] + 2);
                        Text_DrawOnSurface(g_primarySurface, g_primaryOriginX + draw_x, g_primaryOriginY + draw_y,
                                     line_buffer + space_position + 1, font_index, NULL);
                        ++line_count;
                    }
                    lib_free(line_buffer);
                    return line_count;
                }

                if (text_extent[2] > box_width) {
                    if (space_position >= 0) {
                        text_cursor += space_position - line_position;
                        line_buffer[space_position] = '\0';
                    }
                    break;
                }

                line_buffer[line_position] = ' ';
                space_position = (int8_t)line_position;
            } else if (line_position >= line_limit) {
                if (space_position != -1) {
                    line_buffer[space_position] = '\0';
                    text_cursor += space_position - line_position;
                    line_buffer[space_position + 1] = *text_cursor;
                    line_buffer[space_position + 2] = '\0';
                } else {
                    while (line_position != 0) {
                        if (--line_position == 0)
                            break;
                        --text_cursor;
                        line_buffer[line_position] = '\0';
                        if (Text_MeasureOnPrimary(line_buffer, text_extent, font_index) != 0)
                            return 0;
                        if (text_extent[2] < box_width && (uint8_t)line_position != 0)
                            break;
                    }
                }

                if (Text_MeasureOnPrimary(line_buffer, text_extent, 5) != 0)
                    return 0;
                break;
            }

            ++line_position;
            ++text_cursor;
            line_buffer[line_position] = '\0';
        }

        Text_DrawOnSurface(g_primarySurface, g_primaryOriginX + draw_x, g_primaryOriginY + draw_y,
                     line_buffer, font_index, NULL);
        draw_y = (int16_t)(draw_y + text_extent[3] + 2);
        ++line_count;
    }
}
