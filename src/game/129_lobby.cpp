#include <windows.h>
#include <math.h>
#include <ddraw.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

#include "hybrid/129_lobby.h"

/* 0x4662c0 */
AM_THISCALL uint32_t Lobby_Initialize(struct Obj6a5944 **self)
{
    AM_TRACE(0x4662c0);
    Table4d8108_StopAndReleaseEntriesByCategory();
    imp_GetFocus();
    CMainFrame_GetWindowHandle((int32_t)g_main_wnd);
    Cursor_SetVisible(0);
    DriveManager_ChdirDotThenPath((int32_t)s_4abbd0);
    g_6a5b70 = 0;
    for (int32_t i = 0; i < 4; i++)
        g_obj_4b4188->field_0x2bc_by_army[i] = 0;

    struct Obj6a5944 *screen = Obj6a5944_Create((uint32_t)a_4d325c, g_4d3258);
    *self = screen;
    screen->state_index = 5;
    Obj6a5944_CreateChildrenFromDescriptor(screen, (const struct Rec462e70 *)a_4d3258);

    struct Obj6a5050 *item = (struct Obj6a5050 *)screen->children[13]->children[0];
    int16_t index = (int16_t)G4b4188_CallGetArray218Entry_418bb0(0);
    uint32_t value = 0xf;
    if (index != -1)
        value = ((const uint32_t *)a_4d3780)[index];
    for (int32_t state = 0; state < 5; state++)
        Slot6a5458_SetArray14Entry_45e950(item, state, value);

    struct Obj45cc50 *list = screen->children[19];
    struct Box16 pos = { 0 };
    for (int32_t i = 0; i < list->count; i++) {
        Obj6a5050_TranslatePositionFields((struct Obj6a5050 *)list->children[i], &pos);
        pos.y = (int16_t)(pos.y + 20);
    }

    memset(a_6a5704, 0, 0x87 * sizeof(uint32_t));
    for (int32_t i = 0; i < 6; i++)
        ((char **)a_6a570c)[i] = (char *)a_6a571c + i * 0x81;
    g_textLineCount = 0;
    GameWnd_fn_4088e0((int32_t)g_main_wnd, a_4c5ff0);
    CMainFrame_4089d0((struct GameWnd *)g_main_wnd, (uint32_t)Screen_OnVk_45c1e0);
    screen->needs_redraw = 1;

    for (int32_t i = 1; i < 4; i++) {
        int32_t id = g_obj_4b4188->player_id_by_army[i];
        if (id == -1)
            Table4b4188_RemoveEntryAndShiftDown(id);
    }
    if ((uint32_t)g_obj_4b4188->slot_count < 4) {
        Obj4b4188_QueryIntoGrowableBuffer(g_obj_4b4188);
        struct DirectPlaySessionDesc *desc = g_obj_4b4188->field_0x290_desc;
        if (desc != NULL) {
            desc->field_0x004 &= 0xffffffde;
            Net_SetSessionDesc(g_obj_4b4188, (uint32_t)desc, 0);
        }
    }
    Lobby_RefreshOnFocus();
    Obj4b4188_StoreSlotAndSendPacket_425630(0);
    uint32_t timer_id = (uint32_t)imp_SetTimer(g_main_wnd->hwnd, 7, 1000, NULL);
    g_main_wnd->timer_id = (int32_t)timer_id;
    return 0;
}

/* 0x4664d0 */
AM_THISCALL uint32_t MainFrame_KillTimerResetState_4664d0(uint32_t arg_1)
{
    AM_TRACE(0x4664d0);
    if (g_main_wnd->timer_id != 0) {
        imp_KillTimer(g_main_wnd->hwnd, g_main_wnd->timer_id);
        g_main_wnd->timer_id = 0;
    }
    Obj462740_ReleaseHeldAndSetSubState0((void *)arg_1);
    GameWnd_fn_4088e0((int32_t)g_main_wnd, a_4c5ee8);
    CMainFrame_4089d0(g_main_wnd, 0);
    Audio_OpenAndDispatchPendingFlags();
    return 1;
}

/* 0x466530 */
uint32_t Lobby_RefreshOnFocus(void)
{
    AM_TRACE(0x466530);
    if (g_lobby != 0) {
        uint32_t r = Obj6a5944_GetStateIndex();
        if (r == 5) {
            struct GameWnd *wnd = g_main_wnd;
            HWND h = (HWND)GameWnd_GetWindowHandle(wnd);
            HWND focus = imp_GetFocus();
            if (focus == h) {
                Lobby_UpdateSlotObjectStates(g_lobby);
                Lobby_UpdateSelectedBitmaps(g_lobby);
                Lobby_UpdateFourItemTextsFromObj4b4188_467200(g_lobby);
                Lobby_ScanRuleFiles(g_lobby);
            }
        }
    }
    return 0;
}

/* 0x466590 */
AM_THISCALL uint32_t ScreenState6_Construct_StartTimer(void *context)
{
    AM_TRACE(0x466590);

    Table4d8108_StopAndReleaseEntriesByCategory();
    imp_GetFocus();
    CMainFrame_GetWindowHandle((int32_t)g_main_wnd);
    DriveManager_ChdirDotThenPath((int32_t)s_4abbd0);

    struct Obj6a5944 *screen = Obj6a5944_Create((uint32_t)a_4d33dc, g_4d33d8);
    *(struct Obj6a5944 **)context = screen;
    screen->state_index = 6;
    Obj6a5944_CreateChildrenFromDescriptor(screen, (const struct Rec462e70 *)&g_4d33d8);

    struct Obj6a5050 *item = (struct Obj6a5050 *)(screen->children[13]->children[0]);
    int16_t index = (int16_t)G4b4188_CallGetArray218Entry_418bb0(0);
    uint32_t value = index == -1 ? 15 : ((const uint32_t *)a_4d3780)[index];
    Slot6a5458_SetArray14Entry_45e950(item, 0, value);
    Slot6a5458_SetArray14Entry_45e950(item, 1, value);
    Slot6a5458_SetArray14Entry_45e950(item, 2, value);
    Slot6a5458_SetArray14Entry_45e950(item, 4, value);
    Slot6a5458_SetArray14Entry_45e950(item, 3, value);

    memset(a_6a5704, 0, 0x87 * sizeof(uint32_t));
    for (int32_t i = 0; i < 6; i++)
        ((char **)a_6a570c)[i] = (char *)a_6a571c + i * 0x81;
    g_textLineCount = 0;

    GameWnd_fn_4088e0((int32_t)g_main_wnd, a_4c5ff0);
    CMainFrame_4089d0((struct GameWnd *)g_main_wnd, (uint32_t)Screen_OnVk_45c1e0);
    screen->needs_redraw = 1;

    for (int32_t i = 1; i < 4; i++) {
        int32_t id = g_obj_4b4188->player_id_by_army[i];
        if (id == -1)
            Table4b4188_RemoveEntryAndShiftDown(id);
    }

    Obj4b4188_StoreSlotAndSendPacket_425630(0);
    uint32_t focus_status = Lobby_CheckFocusUpdate();
    if (focus_status != 0)
        Net_ReportRemoteMapErrorForCode((int32_t)focus_status);
    SetSubState_420610(1);

    uint32_t timer_id = imp_SetTimer(g_main_wnd->hwnd, 7, 1000, NULL);
    g_main_wnd->timer_id = (int32_t)timer_id;
    return 0;
}

/* 0x466720 */
AM_THISCALL uint32_t MainFrame_KillTimerResetState_466720(uint32_t arg_1)
{
    AM_TRACE(0x466720);
    struct CMainFrame *mw = g_main_wnd;

    if (mw->timer_id != 0) {
        imp_KillTimer(mw->hwnd, mw->timer_id);
        mw->timer_id = 0;
    }

    Obj462740_ReleaseHeldAndSetSubState0((void *)arg_1);
    GameWnd_fn_4088e0((int32_t)mw, a_4c5ee8);
    CMainFrame_4089d0(mw, 0);
    Audio_OpenAndDispatchPendingFlags();

    return 1;
}

/* 0x466780 */
uint32_t Lobby_CheckFocusUpdate(void)
{
    AM_TRACE(0x466780);
    uint32_t eax;
    eax = (uint32_t)g_lobby;
    uint32_t esi;

    if (eax == 0) {
        goto	skip;
    }

    eax = Obj6a5944_GetStateIndex();
    if (eax != 6) {
        goto	skip;
    }

    esi = (uint32_t)GameWnd_GetWindowHandle(g_main_wnd);
    if (imp_GetFocus() != (HWND)esi) {
        goto	skip;
    }

    Lobby_UpdateSlotObjectStates(g_lobby);
    Lobby_UpdateSelectedBitmaps(g_lobby);
    Lobby_UpdateFourItemTextsFromObj4b4188_467200(g_lobby);
    return Lobby_RevalidateMapAndLoadImage_467840(g_lobby);

skip:
    return 0;
}

/* 0x4667e0 */
AM_THISCALL uint32_t Obj6a5050_SetAndSend_4667e0(struct Obj6a5050 *self)
{
    AM_TRACE(0x4667e0);

    int32_t idx = self->field_0x038;
    int32_t cur = (int16_t)Obj4b4188_GetArray218Entry_418bb0(0);

    if (idx == cur) {
        Obj_FindNonLocalPlayerSlot_427050((uint32_t)g_obj_4b4188->field_0x240);
    } else {
        Obj4b4188_SetSlots_426fe0(g_obj_4b4188, (uint32_t)g_obj_4b4188->field_0x240, idx);
    }

    for (int32_t i = 1; i <= 4; i++) {
        if (i != idx) {
            struct Obj45cc50 *group = g_lobby->children[i];
            if (group != NULL) {
                struct Obj6a5050 *item = (struct Obj6a5050 *)group->children[0];
                if (item != NULL && Obj_GetField4_45e640(item) != 2) {
                    Obj6a5050_SetState(item, 0);
                }
            }
        }
    }

    self->needs_redraw = 1;
    self->flags |= 0x800u;

    g_507ac0_SetAndSendPacketIfNet_425ec0((uint32_t)idx);

    if (g_obj_4b4188->is_host != 0) {
        Lobby_RefreshOnFocus();
        Net_SnapshotPlayerInfoAndSend(0);
    }

    return 1;
}

/* 0x4668b0 */
AM_FASTCALL uint32_t Obj6a5050_ChdirToCampaignsAndSetState_4668b0(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x4668b0);
    struct Obj6a5050 *obj = (struct Obj6a5050 *)(uintptr_t)arg_1;
    (void)arg_2;

    if (g_6a5b70 == 0 || NetConnection_NoFlaggedSlot_427780(g_obj_4b4188) == 0) {
        Obj6a5050_SetState(obj, 0);
        Audio_StartOrCreateEntryById(0x3f0, 0x4001);
        g_6a5b70 = 0;
        return 1;
    }

    if (g_obj_4b4188->connected != 0 && g_6a5b74 == 0) {
        DDraw_FlipToGDISurface();
        uint32_t cd_open = Audio_MuteFindCdromOpen_463030(obj);
        MainFrame_ClearGameFlagsAndRestoreSurfaces(g_main_wnd);
        if (cd_open == 0) {
            return 1;
        }
        g_6a5b74 = 1;
    }

    imp_PostMessageA(g_main_wnd->hwnd, 0x466, 0, 0);
    Net_UpdateSessionDescAndSendTrackedPacket();
    Obj6a5050_SetState(obj, 0);
    g_game->in_play_enter = 0;
    DriveManager_ChdirDotThenPath((int32_t)(uintptr_t)s_4abdc0);
    Ai_LoadResource(s_4abdb0);
    CMainFrame_4094b0(g_main_wnd);
    g_6a5b70 = 0;
    return 1;
}

/* 0x4669b0 */
AM_THISCALL uint32_t ResetNetConnectionOpenAudioAndClearGameField0x68_4669b0(uint32_t arg_1)
{
    AM_TRACE(0x4669b0);
    (void)arg_1;

    struct NetConnection *connection = g_obj_4b4188;
    int32_t field_0x2a0 = connection->connected;

    Net_ResetConnection_426f00(connection);
    Obj6a5944_CallStateHandler(1);
    Audio_Open((uint32_t)(uintptr_t)g_main_wnd->hwnd);
    g_game->net_role = 0;

    if (field_0x2a0 != 0) {
        return MainWnd_PostClose_463450();
    }
    return 1;
}

/* 0x466a00 */
AM_THISCALL uint32_t Lobby_LoadRuleFile(struct Obj6a5050 *self)
{
    AM_TRACE(0x466a00);
    struct Obj4678c0 record;
    char name[0x40];

    if (self->field_0x334 == self)
        return 0;
    if (self->field_0x334 != NULL)
        Obj6a5050_SetState(self->field_0x334, 0);
    if (self->flags == 0x800)
        return 0;

    memset(&record, 0, sizeof(record));
    DriveManager_ChdirDotThenPath((int32_t)(uintptr_t)s_4b03f0);
    strcpy(name, self->field_0x044);
    if (name[0] == '\0')
        return 0xffffffff;

    CString_AssignSz(&g_game->string_5c, name);
    CString_AppendSz(&g_game->string_5c, s_4ab1b0);
    g_6a5b78 = Lobby_ParseRuleFile(g_game->string_5c.data);
    if (g_6a5b78 == 0) {
        g_lobby->children[16]->needs_redraw = 1;
        String_CopyTruncateAtFirstDot(record.map_name, g_game->map_name.data);
        if (File_Exists(g_game->map_name.data)) {
            g_game->map_header_checksum = Map_ReadFormHeader(g_game->map_name.data);
        } else {
            strcpy(record.map_name, (const char *)(uintptr_t)g_4d36fc);
            CString_AssignSz(&g_game->map_name, (const char *)a_4fe728);
        }
    } else {
        strcpy(record.map_name, (const char *)(uintptr_t)g_4d36fc);
    }

    g_6a5b7c = 0;
    g_obj_4b4188->field_0x2bc = 1;
    memcpy(record.map_name + strlen(record.map_name), s_4d3a8c, strlen(s_4d3a8c) + 1);
    if (Obj_LoadImageIfNameSet_45d030((uint32_t)(uintptr_t)g_lobby->children[0], (int32_t)(uintptr_t)&record))
        g_6a5b70 = 0;

    g_6a5b80 = Lobby_ValidateMap(&record);
    if (g_6a5b80 == 0)
        Lobby_UpdateRule(1);
    else
        Net_ReportRemoteMapErrorForCode(g_6a5b80);

    self->field_0x334 = self;
    struct Obj45cc50 *list = g_lobby->children[19];
    for (int32_t i = 0; i < list->count; i++) {
        struct Obj6a5050 *other = (struct Obj6a5050 *)list->children[i];
        if (other != self) {
            other->field_0x334 = NULL;
            Obj6a5050_SetState(other, 0);
        }
    }

    self->flags |= 0x800;
    Lobby_ScanRuleFiles(g_lobby);
    Net_SnapshotPlayerInfoAndSend(1);
    return 1;
}

/* 0x466c90 */
AM_THISCALL uint32_t RulList_SetEntryTextsAndMarkCurrent(struct Obj6a5050 *self)
{
    AM_TRACE(0x466c90);
    if (g_ruleListScrollIndex != 0) {
        int32_t idx = (int32_t)(g_ruleListScrollIndex - 1);
        struct Obj45cc50 *panel = g_lobby->children[19];
        char **names = (char **)a_6a5a98;
        int32_t i;
        g_ruleListScrollIndex = (uint32_t)idx;
        for (i = 0; i < panel->count; i++, idx++) {
            if (idx >= (int32_t)g_ruleFileNameCount) {
                break;
            }
            struct Obj6a5050 *item = (struct Obj6a5050 *)panel->children[i];
            char path[0x40];
            item->field_0x334 = NULL;
            SetText_45e6f0(item, names[idx]);
            strcpy(path, names[idx]);
            memcpy(path + strlen(path), s_4ab1b0, strlen(s_4ab1b0) + 1);
            if (strcmp(path, g_game->string_5c.data) == 0) {
                item->field_0x004 = 2;
                item->flags |= 0x800;
            } else {
                item->field_0x004 = 0;
                item->flags &= ~0x800u;
            }
            item->needs_redraw = 1;
        }
        Obj_SetField3cOfChildrenAndField9c_45df70((int32_t)(uintptr_t)panel);
    } else {
        Audio_StartOrCreateEntryById(0x3f0, 0x4001);
    }
    Obj6a5050_SetState(self, 0);
    self->needs_redraw = 1;
    Obj_SetField3cOfChildrenAndField9c_45df70((int32_t)(uintptr_t)g_lobby->children[20]);
    return 0;
}

/* 0x466e50 */
AM_THISCALL uint32_t Obj6a5944_SetEntryStatesByRulNameMatch(struct Obj6a5050 *self)
{
    AM_TRACE(0x466e50);

    if ((int32_t)(g_ruleListScrollIndex + 4) <= (int32_t)g_ruleFileNameCount) {
        int32_t idx = (int32_t)(g_ruleListScrollIndex + 1);
        g_ruleListScrollIndex = (uint32_t)idx;

        struct Obj45cc50 *panel = g_lobby->children[19];
        char **names = (char **)a_6a5a98;
        int32_t i;

        for (i = 0; i < panel->count; i++, idx++) {
            if (idx >= (int32_t)g_ruleFileNameCount) {
                break;
            }
            struct Obj6a5050 *item = (struct Obj6a5050 *)panel->children[i];
            char path[0x40];

            item->field_0x334 = NULL;
            SetText_45e6f0(item, names[idx]);
            strcpy(path, names[idx]);
            memcpy(path + strlen(path), s_4ab1b0, strlen(s_4ab1b0) + 1);
            if (strcmp(path, g_game->string_5c.data) == 0) {
                item->field_0x004 = 2;
                item->flags |= 0x800;
            } else {
                item->field_0x004 = 0;
                item->flags &= ~0x800u;
            }
            item->needs_redraw = 1;
        }
        Obj_SetField3cOfChildrenAndField9c_45df70((int32_t)(uintptr_t)panel);
    } else {
        Audio_StartOrCreateEntryById(0x3f0, 0x4001);
    }

    Obj6a5050_SetState(self, 0);
    self->needs_redraw = 1;
    Obj_SetField3cOfChildrenAndField9c_45df70((int32_t)(uintptr_t)g_lobby->children[20]);
    return 0;
}

/* 0x467010 */
uint32_t ReturnConst_0_467010(void)
{
    AM_TRACE(0x467010);
    return 0;
}

/* 0x467020 */
uint32_t ReturnConst_0_467020(void)
{
    AM_TRACE(0x467020);
    return 0;
}

/* 0x467030 */
AM_THISCALL uint32_t Lobby_UpdateSlotObjectStates(struct Obj6a5944 *context)
{
    AM_TRACE(0x467030);
    uint32_t result;

    for (int32_t group_index = 0; group_index < 4; ++group_index) {
        struct Obj45cc50 *group = context->children[group_index + 1];
        struct Obj6a5050 *object = (struct Obj6a5050 *)(group->children[0]);
        int32_t army_index;

        for (army_index = 0; army_index < 4; ++army_index) {
            int32_t entry = g_obj_4b4188->player_id_by_army[army_index];
            if (entry == 0 || entry == -1)
                continue;

            if ((int16_t)Obj4b4188_GetArray218Entry_418bb0(army_index) == group_index && army_index != 0) {
                result = Obj6a5050_SetState(object, 0);
                break;
            }

            if ((int16_t)Obj4b4188_GetArray218Entry_418bb0(army_index) == group_index && army_index == 0) {
                result = Obj_GetField4_45e640((int32_t)(intptr_t)object);
                break;
            }
        }

        if (army_index == 4)
            result = Obj6a5050_SetState(object, 0);

        object->needs_redraw = 1;
    }

    return result;
}

/* 0x4670e0 */
AM_THISCALL uint32_t Lobby_UpdateSelectedBitmaps(struct Obj6a5944 *context)
{
    AM_TRACE(0x4670e0);
    int32_t group_index;

    DriveManager_ChdirDotThenPath((uint32_t)s_4abbd0);
    for (group_index = 0; group_index < 4; ++group_index) {
        struct Obj45cc50 *group = context->children[group_index + 5];
        struct Obj6a5050 *object = (struct Obj6a5050 *)group->children[0];
        int16_t bitmap_index;
        uint32_t bitmap;

        if (g_obj_4b4188->player_id_by_army[group_index] == 0 ||
            g_obj_4b4188->player_id_by_army[group_index] == -1) {
            bitmap = g_4d37a0;
        } else {
            bitmap_index = (int16_t)Obj4b4188_GetArray218Entry_418bb0((uint32_t)group_index);
            if (bitmap_index == -1)
                bitmap = g_4d37a0;
            else
                bitmap = ((uint32_t *)a_4d3790)[bitmap_index];
        }

        SetImageFromStringOrResource_45e970((uint32_t)object, 0, bitmap);
        object->needs_redraw = 1;
    }

    return 0;
}

/* 0x467160 */
AM_FASTCALL int32_t Gfx_TruncateStringToFitWidth(char *text, struct Obj45cc50 *box)
{
    AM_TRACE(0x467160);

    size_t len = 0;
    while (text[len] != '\0') {
        len++;
    }

    int32_t width = Gfx_TextWidth(text, (int32_t)box->font_index);
    if (width != 0 && box->box_width != 0 && len != 0) {
        while (width > (int32_t)box->box_width) {
            len--;
            text[len] = '\0';
            width = Gfx_TextWidth(text, (int32_t)box->font_index);
            if (len == 0) {
                break;
            }
        }
    }

    return width;
}

/* 0x4671c0 */
uint32_t Lobby_UpdateItemTexts_4671c0(void)
{
    AM_TRACE(0x4671c0);
    HWND hWnd = (HWND)GameWnd_GetWindowHandle((int32_t)g_main_wnd);
    HWND hFocusedWnd = imp_GetFocus();
    if (hFocusedWnd == hWnd) {
        int state = Obj6a5944_GetStateIndex();
        if (state != 5) {
            state = Obj6a5944_GetStateIndex();
            if (state != 6) {
                return 0;
            }
        }
        if (*(uint32_t *)a_6a5944 != 0) {
            Lobby_UpdateFourItemTextsFromObj4b4188_467200(*(uint32_t *)a_6a5944);
        }
    }
    return 0;
}

/* 0x467200 */
AM_THISCALL uint32_t Lobby_UpdateFourItemTextsFromObj4b4188_467200(struct Obj6a5944 *context)
{
    AM_TRACE(0x467200);

    for (int32_t slot = 0; slot < 4; ++slot) {
        struct ArmyItem *item = (struct ArmyItem *)(uintptr_t)
            context->children[slot + 9];
        int32_t entry;

        if (item == NULL)
            continue;

        entry = g_obj_4b4188->player_id_by_army[slot];
        if (entry != 0 && entry != -1) {
            char loc_40[0x40];

            fn_4718a0(loc_40, g_obj_4b4188->army_name_buffers[slot],
                0x40);
            Gfx_TruncateStringToFitWidth(loc_40, (struct Obj45cc50 *)((int32_t)(intptr_t)item));
            Obj45cc50_SetField0xb8_AndReturn0_45cfe0((struct Obj45cc50 *)item, Net_GetPlayerStatus_4672a0(entry));
            SetTextFromStringOrResource((struct Obj45cc50 *)(item), loc_40);
        } else {
            int32_t flag = AddrOfField0xC0_45cf50((int32_t)(intptr_t)item);

            if (*(uint8_t *)(uintptr_t)flag == 0)
                continue;
            *(uint8_t *)(uintptr_t)flag = 0;
        }

        item->field_0x09c_value = 1;
    }

    return 0;
}

/* 0x4672a0 */
AM_THISCALL uint32_t Net_GetPlayerStatus_4672a0(int32_t player_id)
{
    AM_TRACE(0x4672a0);

    uint32_t average = (uint32_t)Net_AverageEntry674268Samples((uint32_t)player_id);
    if (player_id == g_obj_4b4188->created_player_id) {
        return 10;
    }

    uint32_t status = 10;
    if (average > 0x4e2U) {
        status = 9;
    } else if (average > 0x3e8U) {
        status = 1;
    } else if (average > 0x2eeU) {
        status = 11;
    }

    const struct NetPlayerRecord *record =
        (const struct NetPlayerRecord *)(uintptr_t)Net_FindEntryInTable674268ByFirstDword(player_id);
    if (record != NULL) {
        uint32_t tick = imp_GetTickCount();
        if (tick - record->last_in_order_arrival_ms > 0x4e2U) {
            status = 20;
        }
    }

    uint32_t slot = Obj4b4188_FindNonLocalPlayerSlot_Forward_4270d0((uint32_t)player_id);
    if (g_obj_4b4188->army_ready_state[slot] != 0U) {
        return 19;
    }
    return status;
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
    copy_string(copy_string(path, name), s_4ab1b0);
    const char *current = g_game->string_5c.data;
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
AM_THISCALL uint32_t Lobby_ScanRuleFiles(struct Obj6a5944 *self)
{
    AM_TRACE(0x467330);
    char **names = (char ** )(a_6a5a98);
    union {
        char path[0x8c + sizeof(WIN32_FIND_DATAA)];
        struct {
            char path_prefix[0x8c];
            WIN32_FIND_DATAA data;
        } search;
        struct {
            char prefix[0x40];
            struct Obj4678c0 result;
        } validation;
    } scratch;
    WIN32_FIND_DATAA *find_data = &scratch.search.data;
    int found_flag = 0;
    int32_t i;

    PtrArray6a5a98_FreeAll();
    copy_string(scratch.path, s_4d3a94);
    DriveManager_ChdirDotThenPath((int32_t)(uintptr_t)s_4b03f0);
    HANDLE h = imp_FindFirstFileA(scratch.path, find_data);
    if (h != INVALID_HANDLE_VALUE) {
        while ((int32_t)g_ruleFileNameCount < 0x30) {
            const char *end = find_data->cFileName;
            while (*end != '\0') {
                ++end;
            }
            int32_t n = (int32_t)(end - find_data->cFileName) - 4;
            if (n != 0) {
                uint32_t size = (uint32_t)n + 1u;
                char *copy = (char *)lib_malloc(size);
                if (copy == NULL) {
                    return 0;
                }
                memset(copy, 0, (size_t)n);
                fn_4718a0(copy, find_data->cFileName, (uint32_t)n);
                copy[n] = 0;
                names[g_ruleFileNameCount] = copy;
                g_ruleFileNameCount = g_ruleFileNameCount + 1;
            }
            if (!imp_FindNextFileA(h, find_data)) {
                break;
            }
        }
    }
    imp_FindClose(h);

    struct Obj45cc50 *panel = self->children[19];
    if ((int32_t)g_ruleFileNameCount > 0) {
        for (i = 0; i < (int32_t)g_ruleFileNameCount; i++) {
            if (rule_name_matches(scratch.path, names[i])) {
                int32_t cur = (int32_t)g_ruleListScrollIndex;
                if (i < cur) {
                    g_ruleListScrollIndex = (uint32_t)i;
                    cur = i;
                }
                if (g_4d37a4 != 0) {
                    g_ruleListScrollIndex = (uint32_t)i;
                    cur = i;
                }
                if (i >= (int32_t)((uint32_t)cur + (uint32_t)panel->count)) {
                    g_ruleListScrollIndex = (uint32_t)i;
                    cur = i;
                }
                int32_t limit = (int32_t)(g_ruleFileNameCount - (uint32_t)panel->count);
                if (cur > limit) {
                    g_ruleListScrollIndex = (uint32_t)limit;
                }
                break;
            }
        }
    }

    panel->needs_redraw = 1;
    int32_t idx = (int32_t)g_ruleListScrollIndex;
    for (i = 0; i < panel->count; i++, idx++) {
        if (idx >= (int32_t)g_ruleFileNameCount) {
            break;
        }
        struct ObjRuleItem *item = (struct ObjRuleItem *)panel->children[i];
        if (item != NULL) {
            SetText_45e6f0(item, names[idx]);
            if (rule_name_matches(scratch.path, names[idx])) {
                item->selected = 2;
                if (g_4d37a4 == 0) {
                    item->flags_matched_0x800 |= 0x800;
                }
                found_flag = 1;
            } else {
                item->selected = 0;
                item->flags_matched_0x800 &= ~0x800u;
            }
            item->field_0x03c = 1;
        }
    }
    if (!found_flag) {
        ((struct ObjRuleItem *)panel->children[0])->selected = 2;
    }

    g_obj_4b4188->field_0x2bc = 1;
    int32_t status = Lobby_ValidateMap(&scratch.validation.result);
    struct Obj45cc50 *first = self->children[0];
    uint32_t ret = Obj_LoadImageIfNameSet_45d030((uint32_t)(uintptr_t)first, (int32_t)(uintptr_t)&scratch.validation.result);
    first->needs_redraw = 1;
    if (status == 0) {
        ret = Lobby_UpdateRule(0);
    }
    g_4d37a4 = 0;
    return ret;
}

/* 0x467720 */
AM_FASTCALL uint32_t Net_ReportRemoteMapError(int32_t error_code, uint32_t map_name)
{
    AM_TRACE(0x467720);
    char tagged_message[0x7f];
    char formatted_message[0x40];
    const char *name = (const char *)(uintptr_t)map_name;
    const char *suffix = (const char *)a_4cff8c;
    uint32_t entry;
    size_t length;
    const char *format;

    Packet506b68_SendWithCode((uint32_t)error_code);

    entry = Obj4b4188_GetArray218Entry_426f60(g_obj_4b4188, 0);
    tagged_message[0] = (char)(uint8_t)(entry + 1);
    length = strlen((const char *)(g_obj_4b4188->field_0x250));
    memcpy(tagged_message + 1, g_obj_4b4188->field_0x250, length + 1);
    length = strlen(suffix);
    memcpy(tagged_message + 1 + strlen(tagged_message + 1), suffix, length + 1);

    if (error_code == 1)
        format = s_4d3a9c;
    else if (error_code == 2)
        format = s_4d3ab8;
    else if (error_code == 3)
        format = s_4d3ad4;
    else
        format = (const char *)(uintptr_t)0;

    lib_sprintf(formatted_message, format, name);

    length = strlen(formatted_message);
    memcpy(tagged_message + 1, formatted_message, length + 1);
    StrQueue6a570c_AppendLine(tagged_message);
    return Net_SendStringPacket(tagged_message);
}

/* 0x467830 */
uint32_t Packet506b68_SendWithCode0_467830(void)
{
    AM_TRACE(0x467830);
    return Packet506b68_SendWithCode(0);
}

/* 0x467840 */
AM_THISCALL int32_t Lobby_RevalidateMapAndLoadImage_467840(struct Obj6a5944 *this_obj)
{
    AM_TRACE(0x467840);
    struct Obj4678c0 result;
    struct Obj45cc50 *ctrl;
    int32_t res;

    if (g_obj_4b4188->host_player_created == 0) {
        return 0;
    }

    Lobby_UpdateRule(0);
    res = Lobby_ValidateMap(&result);
    if (res != 0) {
        Net_ReportRemoteMapErrorForCode(res);
    }

    ctrl = this_obj->children[0];
    Obj_LoadImageIfNameSet_45d030((uint32_t)ctrl, (int32_t)&result);
    ctrl->needs_redraw = 1;
    this_obj->children[16]->needs_redraw = 1;

    if (res == 0) {
        Lobby_UpdateRule(0);
    }

    return res;
}

/* 0x4678c0 */
AM_THISCALL int32_t Lobby_ValidateMap(struct Obj4678c0 *result)
{
    AM_TRACE(0x4678c0);
    memset(result, 0, sizeof(*result));
    DriveManager_ChdirDotThenPath((int32_t)(uintptr_t)s_4b03f0);

    struct Game *game = g_game;
    char *map_name = game->map_name.data;
    int32_t status = 0;
    if (*map_name == '\0') {
        status = 5;
    } else if (!File_Exists(map_name)) {
        status = 2;
    } else {
        uint32_t checksum = Map_ReadFormHeader((uintptr_t)g_game->map_name.data);
        game = g_game;
        if (checksum != (uint32_t)game->map_header_checksum) {
            status = 1;
        } else if (!g_obj_4b4188->is_host &&
                   game->expected_rule_file_checksum != game->rule_file_checksum) {
            status = 3;
        }
    }

    if (status == 0) {
        char name[128];
        map_name = game->map_name.data;
        size_t length = strlen(map_name);
        memcpy(name, map_name, length + 1);
        if (name[0] == '\0')
            return 0;

        if (length >= 4)
            name[length - 4] = '\0';

        strcpy(result->map_name, name);
        strcpy(result->map_name + strlen(result->map_name), s_4d3a8c);
        Packet506b68_SendWithCode0_467830();
    } else if (status != 3) {
        strcpy(result->map_name, s_4d37a8);
    }

    return status;
}

/* 0x467a70 */
AM_THISCALL uint32_t Net_ReportRemoteMapErrorForCode(int32_t selector)
{
    AM_TRACE(0x467a70);
    switch (selector) {
    case 1:
        Net_ReportRemoteMapError(1, (uint32_t)(uintptr_t)g_game->string_5c.data);
        break;
    case 2:
        Net_ReportRemoteMapError(2, (uint32_t)(uintptr_t)g_game->string_5c.data);
        break;
    case 3:
        Net_ReportRemoteMapError(3, (uint32_t)(uintptr_t)g_game->string_5c.data);
        break;
    default:
        break;
    }
    return (uint32_t)selector;
}

/* 0x467ad0 */
AM_THISCALL uint32_t TextLines6a570c_DrawInChildRect(struct Obj6a5944 *arg_1)
{
    AM_TRACE(0x467ad0);
    RECT box;
    int16_t extent[4];
    char text[0x84];

    G6a5050_Get_460270();

    struct Obj45cc50 *group = arg_1->children[14];
    if (group == NULL)
        return 0;
    const struct Box16 *bounds = Obj45cc50_GetBox_45d0a0(group);
    if (bounds == NULL)
        return 0;

    box.left = group->origin_x + group->placement_x + bounds->x;
    box.top = bounds->y + group->origin_y + group->placement_y;
    box.right = bounds->width + box.left;
    box.bottom = bounds->height + box.top;
    Gfx_BltSavedRectIfOverlapping((uint32_t)(uintptr_t)&box);
    DDraw_BltColorFill(&box, 0);

    text[0] = 'M';
    text[1] = '\0';
    if (Gfx_MeasureText(text, extent, 0) != 0) {
        extent[2] = 10;
        extent[3] = 14;
    }

    uint32_t color = 0;
    for (int32_t i = 0; i < (int32_t)g_textLineCount; ++i) {
        char *line = ((char **)a_6a570c)[i];
        if (*line == '\0')
            continue;
        if ((int8_t)*line > 0 && (int8_t)*line < 0x20) {
            color = ((const uint32_t *)a_4d376c)[(int8_t)*line];
            ++line;
        }
        memcpy(text, line, 0x80);
        text[0x80] = '\0';
        int32_t count = Gfx_DrawTextWrapped(&box, line, 0x80, color, 0);
        box.top += extent[3] * count;
    }
    return 0;
}

/* 0x467c10 */
AM_THISCALL uint32_t Lobby_UpdateRule(int32_t arg_1)
{
    AM_TRACE(0x467c10);
    uint32_t result;
    int32_t length = 0;
    int32_t buf_size;
    const char *rule = g_game->string_5c.data;

    DriveManager_ChdirDotThenPath((int32_t)(uintptr_t)s_4b03f0);
    while (rule[length] != '\0')
        ++length;
    buf_size = length - 4;
    result = (uint32_t)(uintptr_t)g_game;
    if (buf_size <= 0)
        return result;

    if (arg_1 == 0 &&
        crt_strncmp((const char *)a_6a5a50, rule, (size_t)buf_size) == 0)
        return 0;

    fn_4718a0((char *)a_6a5a50, (char *)rule, (uint32_t)buf_size);
    ((char *)a_6a5a50)[buf_size] = '\0';
    result = Lobby_ParseRuleFile((char *)rule);
    if (result != 0)
        g_6a5948 = 0;
    return result;
}

/* 0x467c90 */
AM_THISCALL uint32_t DrawTextBoxes6a5a50_6a5948_467c90(struct Obj6a5944 *arg_1)
{
    AM_TRACE(0x467c90);
    struct {
        RECT rect;
        char text[0x104];
    } local;

    DriveManager_ChdirDotThenPath((int32_t)(uintptr_t)s_4b03f0);

    for (int i = 0; i < 2; ++i) {
        const char *source = i == 0 ? a_6a5a50 : a_6a5948;
        int32_t length = 0;

        if (i == 0) {
            while (source[length] != '\0')
                ++length;
            if (length == 0)
                continue;
        }

        struct Obj45cc50 *group = arg_1->children[15 + i];
        const struct Box16 *bounds =
            (const struct Box16 *)(uintptr_t)Obj45cc50_GetBox_45d0a0(group);
        if (bounds == NULL)
            return 0;

        local.rect.left = group->origin_x + group->placement_x + bounds->x + 4;
        local.rect.top = group->origin_y + group->placement_y + bounds->y;
        local.rect.right = local.rect.left + bounds->width - 4;
        local.rect.bottom = local.rect.top + bounds->height;
        Gfx_BltSavedRectIfOverlapping((uint32_t)(uintptr_t)&local.rect);
        DDraw_BltColorFill(&local.rect, 0);

        if (i == 1) {
            while (source[length] != '\0')
                ++length;
            if (length == 0)
                return 0;
            if (length > 0xff)
                length = 0xff;
        }

        for (int32_t j = 0; j < length; ++j)
            local.text[j] = source[j];
        local.text[length] = '\0';

        uint32_t result = (uint32_t)Gfx_DrawTextWrapped(&local.rect, local.text, length, 0xffffff, 0);
        if (i == 1)
            return result;
    }
    return 0;
}

/* 0x467e40 */
AM_THISCALL uint32_t ClearAndTestField9cPair_467e40(int32_t arg_1)
{
    AM_TRACE(0x467e40);
    uint32_t result = 0;
    int32_t *field_b0 = *(int32_t **)(arg_1 + 0xb0);
    int32_t *field_9c_b0 = field_b0 + 0x9c / 4;
    int32_t val1 = *field_9c_b0;
    *field_9c_b0 = 0;
    if (val1 != 0) {
        result = 1;
    }
    int32_t *field_a8 = *(int32_t **)(arg_1 + 0xa8);
    int32_t *field_9c_a8 = field_a8 + 0x9c / 4;
    int32_t val2 = *field_9c_a8;
    *field_9c_a8 = 0;
    if (val2 != 0) {
        result = 1;
    }
    return result;
}

/* 0x467e90 */
AM_THISCALL uint32_t Obj_DrawTextLinesThenTextBoxes(uint32_t arg_1)
{
    AM_TRACE(0x467e90);
    uint32_t esi = arg_1;
    uint32_t eax = TextLines6a570c_DrawInChildRect(esi);
    uint32_t result = DrawTextBoxes6a5a50_6a5948_467c90(esi);
    return result;
}

/* 0x467eb0 */
uint32_t PtrArray6a5a98_FreeAll(void)
{
    AM_TRACE(0x467eb0);
    uint32_t count;
    count = g_ruleFileNameCount;
    uint32_t i;
    i = 0;
    void ** ptr;
    ptr = (void **)a_6a5a98;

    if ((int32_t)count <= 0) {
        goto	skip_loop;
    }

    do {
        if (*ptr != 0) {
            lib_free(*ptr);
            *ptr = 0;
        }
        i++;
        ptr++;
    } while ((int32_t)i < (int32_t)count);

skip_loop:
    g_ruleFileNameCount = 0;
    return 0;
}

/* 0x467f00 */
AM_THISCALL uint32_t StrQueue6a570c_AppendLine(char *a1)
{
    AM_TRACE(0x467f00);
    uint32_t eax = 0;

    if (!g_lobby) {
        return 0;
    }

    uint32_t len = 0;
    while (a1[1 + len]) {
        len++;
    }
    uint32_t ebx = len;
    if (ebx > 0x7f) {
        ebx = 0x7f;
    }

    if ((int32_t)g_textLineCount < 4) {
        g_textLineCount++;
    } else {
        char **slot = (char **)a_6a570c;
        for (int i = 0; i < 3; i++) {
            char *src = slot[i + 1];
            uint32_t n = 0;
            while (src[n]) {
                n++;
            }
            n += 1;
            memcpy(slot[i], src, n);
            eax = n;
        }
    }

    char *dest = ((char **)&g_textLineCount)[g_textLineCount];
    if (!dest) {
        return eax;
    }

    memset(dest, 0, 0x80);
    dest[0x80] = 0;

    char first = a1[0];
    if (first > 0 && first < 0x20) {
        dest[0] = first;
        fn_4718a0(dest + 1, a1 + 1, ebx);
        dest[ebx + 1] = 0;
    } else {
        fn_4718a0(dest, a1, ebx + 1);
        dest[ebx + 1] = 0;
    }

    g_6a5704 = 1;
    g_lobby->children[14]->needs_redraw = 1;
    return 1;
}

/* 0x467ff0 */
AM_FASTCALL int32_t Gfx_DrawTextWrapped(RECT *bounds, char *text, int32_t limit,
                             uint32_t color, int32_t font)
{
    AM_TRACE(0x467ff0);

    if (bounds == NULL || text == NULL)
        return 0;

    uint32_t buffer_size = (uint32_t)limit + 16;
    char *buffer = (char *)(uintptr_t)lib_malloc(buffer_size);
    if (buffer == NULL)
        return 0;

    int16_t x = (int16_t)bounds->left;
    int16_t y = (int16_t)bounds->top;
    int32_t width = (int32_t)((uint32_t)bounds->right - (uint32_t)bounds->left);
    int32_t lines = 0;
    int16_t extent[4];
    SetTextColours_413e00(color, 0);

    for (;;) {
        int32_t pos = 0;
        int8_t last_space = -1;

        for (;;) {
            buffer[pos] = *text;
            buffer[pos + 1] = '\0';
            char ch = *text;

            if (ch == '\0' || ch == '\n' || ch == ' ') {
                if (ch == '\0')
                    buffer[pos] = '\0';
                extent[0] = extent[1] = 0;
                if (Gfx_MeasureText(buffer, extent, font) != 0)
                    return 0;

                if (ch == '\0') {
                    int split = extent[2] > width;
                    if (split)
                        buffer[last_space] = '\0';
                    else
                        buffer[pos + 1] = '\0';

                    Gfx_DrawText(g_primarySurface, g_4e2dd8 + x, g_4e2ddc + y,
                                 buffer, font, NULL);
                    ++lines;

                    if (split) {
                        y = (int16_t)(y + extent[3] + 2);
                        Gfx_DrawText(g_primarySurface, g_4e2dd8 + x, g_4e2ddc + y,
                                     buffer + last_space + 1, font, NULL);
                        ++lines;
                    }
                    lib_free(buffer);
                    return lines;
                }

                if (extent[2] > width) {
                    if (last_space >= 0) {
                        text += last_space - pos;
                        buffer[last_space] = '\0';
                    }
                    break;
                }

                buffer[pos] = ' ';
                last_space = (int8_t)pos;
            } else if (pos >= limit) {
                if (last_space != -1) {
                    buffer[last_space] = '\0';
                    text += last_space - pos;
                    buffer[last_space + 1] = *text;
                    buffer[last_space + 2] = '\0';
                } else {
                    while (pos != 0) {
                        if (--pos == 0)
                            break;
                        --text;
                        buffer[pos] = '\0';
                        if (Gfx_MeasureText(buffer, extent, font) != 0)
                            return 0;
                        if (extent[2] < width && (uint8_t)pos != 0)
                            break;
                    }
                }

                if (Gfx_MeasureText(buffer, extent, 5) != 0)
                    return 0;
                break;
            }

            ++pos;
            ++text;
            buffer[pos] = '\0';
        }

        Gfx_DrawText(g_primarySurface, g_4e2dd8 + x, g_4e2ddc + y,
                     buffer, font, NULL);
        y = (int16_t)(y + extent[3] + 2);
        ++lines;
    }
}
