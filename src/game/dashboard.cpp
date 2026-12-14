#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"
#include "army.h"

/* 0x441ad0 */
uint32_t ObjUntyped::Army_SelectUnitFromRow(int32_t row_table)
{
    int32_t row_index = (int32_t)this;
    int *unit_pointer;
    int32_t object_id;

    unit_pointer = *(int **)(*(int **)(row_table + row_index * 4) - 4);
    if (unit_pointer != NULL) {
        object_id = *unit_pointer;
        if (OBJID_TYPE(object_id) == OBJ_TYPE_UNIT) {
            if (OBJID_ARMY_PLUS1(object_id) == 1) {
                ((struct ObjUntyped *)(object_id))->Army_SetSelectedUnit();
            }
        }
    }
    return 0;
}

/* 0x441b10 */
uint32_t ObjUntyped::Army_SetSelectedUnit(void)
{
    int32_t selected_unit = (int32_t)this;
    if (selected_unit == 0) {
        Army_ClearSelectedUnit();
    }
    g_selectedItem = selected_unit;
    return 0;
}

/* 0x441b30 */
uint32_t Army_ClearSelectedUnit(void)
{
    g_selectedItem = 0;
    return 0;
}

/* 0x441b40 */
uint32_t Army_SelectNextEligibleUnit(void)
{
    uint32_t unit_selection = g_selectedItem;
    uint32_t next_unit = ((struct ObjUntyped *)(unit_selection))->Army_FindNextSelectableItem();
    if (next_unit == 0) {
        return 0;
    }
    unit_selection = next_unit;
    return ((struct ObjUntyped *)(unit_selection))->Army_SetSelectedUnit();
}

/* 0x441b60 */
uint32_t Army_SelectWeaponSlot0(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    Sarge_SelectWeapon((struct Sarge *)((int32_t)obj), 0);
    return Range_ResetSweep();
}

/* 0x441b80 */
uint32_t Army_SelectWeaponSlot1(void)
{
    struct Sarge *sarge = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (sarge->vehicle == 0) {
        Sarge_SelectWeapon(sarge, 1);
        return (uint32_t)Range_ResetSweep();
    }
    return (uint32_t)sarge;
}

/* 0x441bb0 */
uint32_t Army_SelectWeaponSlot2(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();

    if (obj->vehicle != NULL)
        return (uint32_t)(uintptr_t)obj;

    Sarge_SelectWeapon(obj, 2);
    return Range_ResetSweep();
}

/* 0x441be0 */
uint32_t ObjUntyped::Deployment_ExchangeUnitWithSlot(void)
{
    int32_t slot_index = (int32_t)this;
    if (g_sargeControlMode == 0x2) {
        uint32_t slot_unit = ((uint32_t *)g_armyItemSlotsAddress)[slot_index];
        uint32_t pending_unit = g_pendingUnit;
        ((uint32_t *)g_armyItemSlotsAddress)[slot_index] = pending_unit;
        g_pendingUnit = slot_unit;
        if (slot_unit == 0) {
            ((struct ObjUntyped *)(1))->PlayerControl_ToggleScroll();
        }
    } else {
        g_pendingUnit = ((uint32_t *)g_armyItemSlotsAddress)[slot_index];
        if (g_pendingUnit != 0) {
            ((uint32_t *)g_armyItemSlotsAddress)[slot_index] = 0;
            Deployment_SelectCursorImage();
        }
    }
    return 0;
}

/* 0x441c40 */
uint32_t Deployment_ExchangeSlot0(void)
{
    return ((struct ObjUntyped *)(0))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441c50 */
uint32_t Deployment_ExchangeSlot1(void)
{
    return ((struct ObjUntyped *)(1))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441c60 */
uint32_t Deployment_ExchangeSlot2(void)
{
    return ((struct ObjUntyped *)(2))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441c70 */
uint32_t Deployment_ExchangeSlot3(void)
{
    return ((struct ObjUntyped *)(3))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441c80 */
uint32_t Deployment_ExchangeSlot4(void)
{
    return ((struct ObjUntyped *)(4))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441c90 */
uint32_t Deployment_ExchangeSlot5(void)
{
    return ((struct ObjUntyped *)(5))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441ca0 */
uint32_t Deployment_ExchangeSlot6(void)
{
    return ((struct ObjUntyped *)(6))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441cb0 */
uint32_t Deployment_ExchangeSlot7(void)
{
    return ((struct ObjUntyped *)(7))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441cc0 */
uint32_t Deployment_ExchangeSlot8(void)
{
    return (uint32_t)((struct ObjUntyped *)(8))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441cd0 */
uint32_t Deployment_ExchangeSlot9(void)
{
    return ((struct ObjUntyped *)(9))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441ce0 */
uint32_t Deployment_ExchangeSlot10(void)
{
    return (uint32_t)((struct ObjUntyped *)(0xa))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441cf0 */
uint32_t Deployment_ExchangeSlot11(void)
{
    return (uint32_t)((struct ObjUntyped *)(0xb))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441d00 */
uint32_t Deployment_ExchangeSlot12(void)
{
    return ((struct ObjUntyped *)(0xc))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441d10 */
uint32_t Deployment_ExchangeSlot13(void)
{
    return (uint32_t)((struct ObjUntyped *)(0xd))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441d20 */
uint32_t Deployment_ExchangeSlot14(void)
{
    return ((struct ObjUntyped *)(0xe))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441d30 */
uint32_t Deployment_ExchangeSlot15(void)
{
    return ((struct ObjUntyped *)(0xf))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441d40 */
uint32_t Deployment_ExchangeSlot16(void)
{
    return ((struct ObjUntyped *)(0x10))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441d50 */
uint32_t Deployment_ExchangeSlot17(void)
{
    return ((struct ObjUntyped *)(0x11))->Deployment_ExchangeUnitWithSlot();
}

/* 0x441d60 */
uint32_t Dashboard_NopActivateCallback(void)
{
    return 0;
}

/* 0x441d70 */
uint32_t ObjUntyped::EntryBits_SetOrClearBit1(void)
{
    int32_t enable = (int32_t)this;
    if (enable == 1) {
        g_entryBits = g_entryBits | 2;
    } else {
        g_entryBits = g_entryBits & 0xfd;
    }
    return 0;
}

/* 0x441d90 */
uint32_t ObjUntyped::EntryBits_SetOrClearBit2(void)
{
    int32_t enable = (int32_t)this;
    if (enable == 1) {
        g_entryBits |= 4;
    } else {
        g_entryBits &= 0xfb;
    }
    return 0;
}

/* 0x441db0 */
uint32_t ObjUntyped::EntryBits_SetOrClearBit3(void)
{
    int32_t enable = (int32_t)this;
    if (enable == 1) {
        g_entryBits |= 0x8;
    } else {
        g_entryBits &= 0xf7;
    }
    return 0;
}

/* 0x441dd0 */
uint32_t ObjUntyped::Army_SetDword1OfArmy0IfArgIs1(void)
{
    int32_t affiliation_selector = (int32_t)this;
    return Army_SetAffiliation(0, 1, affiliation_selector == 1);
}

/* 0x441df0 */
uint32_t ObjUntyped::Army_SetDword2OfArmy0IfArgIs1(void)
{
    int32_t affiliation_selector = (int32_t)this;
    return Army_SetAffiliation(0, 2, affiliation_selector == 1);
}

/* 0x441e20 */
uint32_t ObjUntyped::Army_SetDword3OfArmy0IfArgIs1(void)
{
    int32_t affiliation_selector = (int32_t)this;
    return Army_SetAffiliation(0, 3, affiliation_selector == 1);
}

/* 0x441e50 */
uint32_t Game_DisableInputDelay(void)
{
    g_game->input_delay = -1;
    g_game->on_input_delay_done = 0;
    return 0;
}

/* 0x441e70 */
uint32_t ObjUntyped::Overlay_ShowBriefing(void)
{
    uint32_t image_path = (uint32_t)this;
    ((struct Game *)(g_game))->SetFlags(8);
    Net_BroadcastGameFlags(1, 8);
    Sarge_ReleaseVehicleAudio();
    ((struct ObjUntyped *)(image_path))->Briefing_ReplaceImage();
    g_overlayVisible = 1;
    g_game->input_delay = 0x32;
    g_game->on_input_delay_done = (am_fn_void)Game_DisableInputDelay;
    g_overlayType = 1;
    ((struct ObjUntyped *)((int32_t)g_mainFrame))->CMainFrame_InstallInputHandlers(g_overlayInputHandlers);
    return ((struct ObjUntyped *)((struct GameWnd *)g_mainFrame))->CMainFrame_SetKeyCallback((uint32_t)Game_RestoreInputOnKeyPress);
}

/* 0x441ef0 */
void Overlay_ShowDefaultBriefing(void)
{
    ((struct Game *)(g_game))->SetFlags(8U);
    Net_BroadcastGameFlags(1U, 8U);
    ((struct ObjUntyped *)(0U))->Briefing_ReplaceImage();
    g_overlayVisible = 1U;
    g_outcomeTextPending = 1U;
    g_game->input_delay = 25;
    g_game->on_input_delay_done = (void (*)(void))Game_DisableInputDelay;
    g_overlayType = 1U;
    ((struct ObjUntyped *)(g_mainWindowAddress))->CMainFrame_InstallInputHandlers(g_overlayInputHandlers);
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_SetKeyCallback((uint32_t)(uintptr_t)Game_RestoreInputOnKeyPress);
}

/* 0x441f70 */
uint32_t Overlay_ShowMap(void)
{

    if (g_mapImage != 0) {
        ((struct Image *)((struct Image *)g_overlayImage))->Release();
    }
    Map_LoadOverlayImage();
    g_overlayVisible = 1;
    g_overlayMarkerGate = 1;
    g_game->input_delay = 0x19;
    g_game->on_input_delay_done = (am_fn_void)Game_DisableInputDelay;
    g_overlayType = 2;
    ((struct ObjUntyped *)((int32_t)g_mainFrame))->CMainFrame_InstallInputHandlers(g_overlayInputHandlers);
    return ((struct ObjUntyped *)((struct GameWnd *)g_mainFrame))->CMainFrame_SetKeyCallback((uint32_t)Game_RestoreInputOrToggleFlag);
}

/* 0x441fe0 */
void AM_FASTCALL Overlay_Close(int32_t click_x, int32_t click_y)
{
    int32_t map_x;
    int32_t map_y;
    void *input_handlers;

    map_x = click_x;
    map_y = click_y;
    if ((((struct Game *)(g_game))->GetFlags() & 8U) != 0U) {
        ((struct Game *)(g_game))->ClearFlags(8U);
        Net_BroadcastGameFlags(0U, 8U);
    }
    if (((struct Game *)(g_game))->GetSubstate() == 2) {
        input_handlers = g_alternatePlayInputHandlers;
    } else {
        input_handlers = g_playInputHandlers;
    }
    ((struct ObjUntyped *)(g_mainWindowAddress))->CMainFrame_InstallInputHandlers(input_handlers);
    ((struct ObjUntyped *)(g_mainFrame))->CMainFrame_SetKeyCallback(0U);
    g_game->input_delay = (int)(imp_GetTickCount() + 100U);
    g_mouseFireDown = 0U;
    if (g_mapImage != 0U) {
        ((struct Image *)(g_overlayImage))->Release();
    }
    if (map_x < 0xaa) {
        map_x = 0;
    }
    if (map_x > 0x212) {
        map_x = 0;
    }
    if (map_y < 0x0c) {
        map_y = 0;
    }
    if (map_y > 0x174) {
        map_y = 0;
    }
    if (g_overlayMarkerGate != 0U && map_x != 0 && map_y != 0 && g_sargeControlMode == 1U) {
        Viewport_SetClampedCenter(((map_x - 0xaa) << 12) / 360, ((map_y - 0x0c) << 12) / 360);
    }
    g_overlayVisible = 0U;
    g_overlayMarkerGate = 0U;
}

/* 0x442110 */
uint32_t ObjUntyped::Dashboard_CreateFromRecords(void)
{
    const struct DashboardInitRecord * init_records = (const struct DashboardInitRecord *)this;
    g_dashboard = (struct Dashboard *)(uintptr_t)lib_malloc(sizeof(struct Dashboard));
    memset(g_dashboard, 0, sizeof(*g_dashboard));
    g_dashboard->entry_text_pointer = g_dashboard->chat_text;

    uint32_t entry_count = 0;
    for (const struct DashboardInitRecord *record = init_records;
         record->type != 9; ++record) {
        uint32_t record_type = record->type;
        uint32_t index = record->entry_index;

        switch (record_type) {
        case 0: {
            if (g_dashboard->entries[index] != NULL)
                return UINT32_MAX;
            struct DashboardEntry *entry =
                (struct DashboardEntry *)(uintptr_t)lib_malloc(sizeof(*entry));
            g_dashboard->entries[index] = entry;
            entry->type = 0;
            struct ImageWidgetState *data =
                (struct ImageWidgetState *)(uintptr_t)lib_malloc(sizeof(*data));
            entry->widget = data;
            memset(data, 0, sizeof(*data));
            data->type_0_value = record->payload;
            if (record->right > 0)
                ++entry_count;
            break;
        }
        case 1: {
            if (g_dashboard->entries[index] != NULL)
                return UINT32_MAX;
            struct DashboardEntry *entry =
                (struct DashboardEntry *)(uintptr_t)lib_malloc(sizeof(*entry));
            g_dashboard->entries[index] = entry;
            entry->type = 1;
            struct FlashImageSetWidgetState *data =
                (struct FlashImageSetWidgetState *)(uintptr_t)lib_malloc(sizeof(*data));
            entry->widget = data;
            memset(data, 0, sizeof(*data));
            data->image_count = record->first_argument;
            data->payload = record->payload;
            uint32_t allocation_bytes = data->image_count * 4u;
            data->first_images = (uint32_t *)(uintptr_t)lib_malloc(allocation_bytes);
            memset(data->first_images, 0, allocation_bytes);
            data->second_images = (uint32_t *)(uintptr_t)lib_malloc(allocation_bytes);
            memset(data->second_images, 0, allocation_bytes);
            if (record->right > 0)
                ++entry_count;
            switch (index) {
            case 23: data->activate_callback = (uintptr_t)Army_SelectWeaponSlot0; break;
            case 24: data->activate_callback = (uintptr_t)Army_SelectWeaponSlot1; break;
            case 25: data->activate_callback = (uintptr_t)Army_SelectWeaponSlot2; break;
            case 59: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot0; break;
            case 60: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot1; break;
            case 61: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot2; break;
            case 62: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot3; break;
            case 63: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot4; break;
            case 64: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot5; break;
            case 65: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot6; break;
            case 66: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot7; break;
            case 67: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot8; break;
            case 68: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot9; break;
            case 69: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot10; break;
            case 70: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot11; break;
            case 71: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot12; break;
            case 72: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot13; break;
            case 73: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot14; break;
            case 74: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot15; break;
            case 75: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot16; break;
            case 76: data->activate_callback = (uintptr_t)Deployment_ExchangeSlot17; break;
            case 77: data->activate_callback = (uintptr_t)Dashboard_NopActivateCallback; break;
            default: break;
            }
            break;
        }
        case 2: {
            if (g_dashboard->entries[index] != NULL)
                return UINT32_MAX;
            struct DashboardEntry *entry =
                (struct DashboardEntry *)(uintptr_t)lib_malloc(sizeof(*entry));
            g_dashboard->entries[index] = entry;
            entry->type = 2;
            struct ImageWidgetState *data =
                (struct ImageWidgetState *)(uintptr_t)lib_malloc(sizeof(*data));
            entry->widget = data;
            memset(data, 0, sizeof(*data));
            data->payload = record->payload;
            switch (index) {
            case 0:
                data->activate_callback = (uintptr_t)am_fnaddr_of(&ObjUntyped::Dashboard_HandleFirstEntry);
                break;
            case 7:
                data->activate_callback = (uintptr_t)am_fnaddr_of(&ObjUntyped::Army_SetDword1OfArmy0IfArgIs1);
                break;
            case 8:
                data->activate_callback = (uintptr_t)am_fnaddr_of(&ObjUntyped::Army_SetDword2OfArmy0IfArgIs1);
                break;
            case 9:
                data->activate_callback = (uintptr_t)am_fnaddr_of(&ObjUntyped::Army_SetDword3OfArmy0IfArgIs1);
                break;
            case 10:
                data->activate_callback = (uintptr_t)am_fnaddr_of(&ObjUntyped::EntryBits_SetOrClearBit1);
                data->selected = 1;
                break;
            case 11:
                data->activate_callback = (uintptr_t)am_fnaddr_of(&ObjUntyped::EntryBits_SetOrClearBit2);
                data->selected = 1;
                break;
            case 12:
                data->activate_callback = (uintptr_t)am_fnaddr_of(&ObjUntyped::EntryBits_SetOrClearBit3);
                data->selected = 1;
                break;
            default:
                break;
            }
            ++entry_count;
            break;
        }
        case 3: {
            struct DashboardEntry *entry = g_dashboard->entries[index];
            if (entry != NULL) {
                if (entry->type != 3)
                    return UINT32_MAX;
                struct ImageSelectionWidgetState *data = (struct ImageSelectionWidgetState *)entry->widget;
                if (data->selection_mode != record->type_3_selector ||
                    data->image_count != record->second_argument ||
                    data->slots[record->first_argument].payload_low_word != 0xffff)
                    return UINT32_MAX;
                data->slots[record->first_argument].payload = record->payload;
            } else {
                entry = (struct DashboardEntry *)(uintptr_t)lib_malloc(sizeof(*entry));
                g_dashboard->entries[index] = entry;
                entry->type = 3;
                struct ImageSelectionWidgetState *data =
                    (struct ImageSelectionWidgetState *)(uintptr_t)lib_malloc(sizeof(*data));
                entry->widget = data;
                memset(data, 0, sizeof(*data));
                data->selection_mode = (uint8_t)record->type_3_selector;
                data->image_count = (uint8_t)record->second_argument;
                uint32_t allocation_bytes = (uint32_t)data->image_count * 4u;
                data->slots = (union ImageSelectionSlot *)(uintptr_t)lib_malloc(allocation_bytes);
                for (unsigned i = 0; i < data->image_count; ++i)
                    data->slots[i].payload_low_word = 0xffff;
                data->normal_images = (uint32_t *)(uintptr_t)lib_malloc(allocation_bytes);
                memset(data->normal_images, 0, allocation_bytes);
                data->selected_images = (uint32_t *)(uintptr_t)lib_malloc(allocation_bytes);
                memset(data->selected_images, 0, allocation_bytes);
                entry_count += data->image_count;
                data->slots[record->first_argument].payload = record->payload;
            }
            break;
        }
        case 4: {
            if (g_dashboard->entries[index] != NULL)
                return UINT32_MAX;
            struct DashboardEntry *entry =
                (struct DashboardEntry *)(uintptr_t)lib_malloc(sizeof(*entry));
            g_dashboard->entries[index] = entry;
            entry->type = 4;
            struct TextWidget *data =
                (struct TextWidget *)(uintptr_t)lib_malloc(sizeof(*data));
            entry->widget = data;
            memset(data, 0, sizeof(*data));
            data->payload = record->payload;
            data->selection_mode = (uint8_t)(record->first_argument >> 16);
            data->line_capacity = (uint8_t)record->second_argument;
            data->line_height = (uint8_t)record->type_3_selector;
            data->unused_00c = record->first_argument & 0xffffu;
            if (index == 13) {
                data->line_count = data->line_capacity;
                data->activate_callback = (uintptr_t)am_fnaddr_of(&ObjUntyped::Army_SelectUnitFromRow);
                char **lines = (char **)(uintptr_t)Memory_AllocateZeroedRowTable(data->line_count, 64);
                data->line_table_base = lines;
                data->line_buffers = lines;
                for (unsigned i = 0; i < data->line_count; ++i) {
                    struct TextLineBuffer *line = (struct TextLineBuffer *)lines[i];
                    lines[i] = line->text;
                }
                g_textWrapWidth = (uint32_t)record->right - (uint32_t)record->left - 3u;
            } else if (index == 14) {
                data->line_count = 1;
                data->line_buffers = &g_dashboard->entry_text_pointer;
                data->activate_callback = (uintptr_t)Dashboard_BeginChatInput;
                data->allocation = (void *)(uintptr_t)lib_malloc(0x1c);
                memset(data->allocation, 0, 0x1c);
                data->draw_callback = (uintptr_t)Text_ReturnZero;
                g_savedChatControlMode = (uint32_t)(int32_t)(int8_t)g_sargeControlMode;
            }
            ++entry_count;
            break;
        }
        case 5: {
            if (g_dashboard->entries[index] != NULL)
                return UINT32_MAX;
            struct DashboardEntry *entry =
                (struct DashboardEntry *)(uintptr_t)lib_malloc(sizeof(*entry));
            g_dashboard->entries[index] = entry;
            entry->type = 5;
            struct TextLinesWidget *data =
                (struct TextLinesWidget *)(uintptr_t)lib_malloc(sizeof(*data));
            entry->widget = data;
            memset(data, 0, sizeof(*data));
            data->line_height = (uint8_t)record->first_argument;
            data->packed_point = record->payload;
            data->visible_line_count = (uint8_t)record->second_argument;
            data->type_3_selector = record->type_3_selector;
            if (index == 15) {
                struct DashboardLineTable *table =
                    (struct DashboardLineTable *)(uintptr_t)lib_malloc(sizeof(*table));
                memset(table, 0, sizeof(*table));
                for (unsigned i = 0; i < 6; ++i)
                    table->line_pointers[i] = table->lines[i];
                data->line_count = 6;
                data->lines = table->line_pointers;
                data->line_allocation = table;
            } else if (index == 16) {
                void *table = (void *)(uintptr_t)Memory_AllocateZeroedRowTable(2, 30);
                data->line_allocation = table;
                data->line_count = 2;
                data->lines = (void **)table;
            } else if (index == 18 || index == 22) {
                void *table = (void *)(uintptr_t)Memory_AllocateZeroedRowTable(2, 10);
                data->line_allocation = table;
                data->line_count = 2;
                data->lines = (void **)table;
            }
            break;
        }
        case 7:
            g_dashboard->background_x = (int16_t)record->payload;
            g_dashboard->background_y = (int16_t)(record->payload >> 16);
            g_dashboard->hit_region_top = record->first_argument;
            break;
        default:
            break;
        }

        struct DashboardEntry *entry = g_dashboard->entries[record->entry_index];
        if (entry != NULL)
            entry->enable_flag_index = record->enabled_index;
    }

    g_dashboard->region_count = entry_count;
    uint32_t allocation_bytes = entry_count * (uint32_t)sizeof(struct HitRegion);
    struct HitRegion *regions = (struct HitRegion *)(uintptr_t)lib_malloc(allocation_bytes);
    g_dashboard->regions = regions;
    memset(regions, 0, allocation_bytes);

    for (const struct DashboardInitRecord *record = init_records;
         record->type != 9; ++record) {
        uint32_t record_type = record->type;
        if (record_type > 4 || (record_type <= 1 && record->right <= 0))
            continue;

        regions->part_index = record_type == 3 ? (uint8_t)record->first_argument : 0;
        regions->row_height = 0;
        if (record_type == 4) {
            int32_t delta = (int32_t)((uint32_t)record->bottom -
                                      (uint32_t)record->top);
            regions->row_height = (uint8_t)(delta / (int32_t)record->second_argument);
        }
        regions->left = record->left;
        regions->top = record->top;
        regions->right = record->right;
        regions->bottom = record->bottom;
        regions->entry = g_dashboard->entries[record->entry_index];
        ++regions;
    }
    return 0;
}

/* 0x442b20 */
void * AM_FASTCALL Dashboard_FindImageByKey(struct DashboardImageRecord *image_records, int32_t key, struct Dashboard *dashboard)
{

    void **image_slots = dashboard->images;
    if (image_slots == NULL) {
        return NULL;
    }

    for (uint32_t i = 0; image_records[i].filename != NULL; ++i) {
        if (image_records[i].image_key == key) {
            return image_slots[image_records[i].image_slot];
        }
    }

    return NULL;
}

/* 0x442b80 */
int32_t AM_FASTCALL Dashboard_LoadImages(struct DashboardImageBinding *image_bindings, struct DashboardImageRecord *image_records)
{
    if (g_dashboard == NULL || g_dashboard->images_loaded != 0)
        return 0;

    g_dashboard->images_loaded = 1;

    int32_t archive_id = 0;
    if (g_useImageCache != 0) {
        archive_id = 0x12c;
        if (g_game->network_role != 0)
            archive_id = (int16_t)((struct ObjUntyped *)(0U))->Army_GetSlotMapping() + 0x12c;
    } else {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)g_dashboardDirectory))->DriveManager_ChdirDotThenPath();
        if (g_game->network_role != 0 && (int16_t)((struct ObjUntyped *)(0U))->Army_GetSlotMapping() != 0) {
            const void *color_directories[4] = { g_emptyCountFormat, g_tanDirectory, g_blueDirectory, g_greyDirectory };
            char dashboard_path[0x28];
            int32_t color_index = (int16_t)((struct ObjUntyped *)(0U))->Army_GetSlotMapping();
            lib_sprintf(dashboard_path, g_directoryJoinFormat, g_dashboardDirectory, color_directories[color_index]);
            ((struct ObjUntyped *)((int32_t)(uintptr_t)dashboard_path))->DriveManager_ChdirDotThenPath();
        }
    }

    int32_t count = 0;
    if (image_records[0].filename != NULL) {
        int32_t image_limit = (int32_t)(g_imageLimitBase + 0x3fU);
        int32_t image_index = 0;
        do {
            if (image_index < image_limit)
                count++;
            image_index++;
        } while (image_records[image_index].filename != NULL);
    }

    g_dashboard->images = (void **)(uintptr_t)lib_malloc((uint32_t)count * sizeof(void *));
    for (int32_t image_index = 0; image_index < count; ++image_index)
        g_dashboard->images[image_index] = NULL;
    g_dashboard->sprite_count = count;

    if (g_useImageCache != 0) {
        for (int32_t image_index = 0; image_index < count; ++image_index) {
            char primary_key_text[4];
            lib_crt_strncpy(primary_key_text, image_records[image_index].filename + 5, 3U);
            primary_key_text[3] = '\0';
            uint32_t primary_key = lib_atoi((uint32_t)(uintptr_t)primary_key_text);

            uint32_t secondary_key = 0U;
            if (strlen(image_records[image_index].filename) > 13U) {
                char secondary_key_text[4];
                lib_crt_strncpy(secondary_key_text, image_records[image_index].filename + 9, 2U);
                if (secondary_key_text[1] == '.')
                    secondary_key_text[1] = '\0';
                else
                    secondary_key_text[2] = '\0';
                secondary_key = lib_atoi((uint32_t)(uintptr_t)secondary_key_text);
            }

            g_dashboard->images[image_index] =
                (void *)(uintptr_t)ObjectArchive_AcquireImage((uint32_t)archive_id, primary_key, secondary_key);
            struct Image *sprite = (struct Image *)g_dashboard->images[image_index];
            if (sprite == NULL)
                return -1;
            if ((image_records[image_index].load_flags & 1U) != 0U)
                sprite->flags |= 1U;
            image_records[image_index].image_slot = (uint8_t)image_index;
        }
    } else {
        for (int32_t image_index = 0; image_index < count; ++image_index) {
            struct Image *sprite =
                (struct Image *)(uintptr_t)lib_malloc(sizeof(struct Image));
            g_dashboard->images[image_index] = sprite;
            if (Image_LoadBitmap((struct Image *)g_dashboard->images[image_index],
                           (const char *)(uintptr_t)image_records[image_index].filename,
                           image_records[image_index].load_flags) == 0) {
                return -1;
            }
            image_records[image_index].image_slot = (uint8_t)image_index;
        }
    }

    for (struct DashboardImageBinding *desc = image_bindings; desc->type != 9U; ++desc) {
        switch (desc->type) {
        case 0U: {
            struct DashboardEntry *entry = g_dashboard->entries[desc->entry_index];
            if (entry == NULL)
                return -1;
            struct FlashImageWidget *data = (struct FlashImageWidget *)entry->widget;
            if (data == NULL)
                return -1;
            void *bound_image = Dashboard_FindImageByKey(image_records, desc->first_image_key, g_dashboard);
            data->normal_image = bound_image;
            if (bound_image == NULL)
                return -1;
            if (desc->second_image_key != 0x5d) {
                bound_image = Dashboard_FindImageByKey(image_records, desc->second_image_key, g_dashboard);
                data->second_image = bound_image;
                if (bound_image == NULL)
                    return -1;
            }
            break;
        }
        case 1U: {
            struct DashboardEntry *entry = g_dashboard->entries[desc->entry_index];
            if (entry == NULL)
                return -1;
            struct FlashImageSetWidget *data = (struct FlashImageSetWidget *)entry->widget;
            if (data == NULL)
                return -1;
            for (int32_t image_index = 0; image_index < data->image_count; ++image_index) {
                if (desc->first_image_keys[image_index] != 0x5d) {
                    data->ptr_010[image_index] = Dashboard_FindImageByKey(image_records, desc->first_image_keys[image_index], g_dashboard);
                    if (data->ptr_010[image_index] == NULL)
                        return -1;
                }
                if (desc->second_image_keys[image_index] != 0x5d) {
                    data->flash_images[image_index] = Dashboard_FindImageByKey(image_records, desc->second_image_keys[image_index], g_dashboard);
                    if (data->flash_images[image_index] == NULL)
                        return -1;
                }
            }
            break;
        }
        case 2U: {
            struct DashboardEntry *entry = g_dashboard->entries[desc->entry_index];
            if (entry == NULL)
                return -1;
            struct DashboardEntryType2Data *data = (struct DashboardEntryType2Data *)entry->widget;
            if (data == NULL)
                return -1;
            if (desc->first_image_key != 0x5d) {
                void *bound_image = Dashboard_FindImageByKey(image_records, desc->first_image_key, g_dashboard);
                data->first_image = bound_image;
                if (bound_image == NULL)
                    return -1;
            }
            if (desc->second_image_key != 0x5d) {
                void *bound_image = Dashboard_FindImageByKey(image_records, desc->second_image_key, g_dashboard);
                data->second_image = bound_image;
                if (bound_image == NULL)
                    return -1;
            }
            break;
        }
        case 3U: {
            struct DashboardEntry *entry = g_dashboard->entries[desc->entry_index];
            if (entry == NULL)
                return -1;
            struct ImageSelectionWidget *data = (struct ImageSelectionWidget *)entry->widget;
            if (data == NULL)
                return -1;
            void *bound_image = Dashboard_FindImageByKey(image_records, desc->first_image_key, g_dashboard);
            data->normal_images[desc->image_slot_index] = bound_image;
            if (data->normal_images[desc->image_slot_index] == NULL)
                return -1;
            bound_image = Dashboard_FindImageByKey(image_records, desc->second_image_key, g_dashboard);
            data->selected_images[desc->image_slot_index] = bound_image;
            if (data->selected_images[desc->image_slot_index] == NULL)
                return -1;
            break;
        }
        case 7U: {
            g_dashboard->background_image = Dashboard_FindImageByKey(image_records, desc->first_image_key, g_dashboard);
            if (g_dashboard->background_image == NULL)
                return -1;
            break;
        }
        default:
            break;
        }
    }

    return 0;
}

/* 0x443070 */
uint32_t Dashboard_FreeImages(void)
{
    if (g_dashboard == NULL)
        return 0;

    g_dashboard->images_loaded = 0;
    if (g_dashboard->images != NULL) {
        int32_t image_index = 0;
        if ((int32_t)g_dashboard->sprite_count > 0) {
            do {
                void *image = g_dashboard->images[image_index];
                if (image != NULL) {
                    if (g_useImageCache == 0) {
                        ((struct Image *)((struct Image *)image))->Release();
                        lib_free(g_dashboard->images[image_index]);
                    } else {
                        ((struct Image *)((struct Image *)image))->ObjectArchive_ReleaseImage();
                    }
                }
                image_index++;
            } while (image_index < (int32_t)g_dashboard->sprite_count);
        }
        lib_free(g_dashboard->images);
        g_dashboard->images = NULL;
    }
    g_dashboard->sprite_count = 0;
    return (uint32_t)(uintptr_t)g_dashboard;
}

/* 0x443120 */
uint32_t Dashboard_Destroy(void)
{
    if (g_dashboard == NULL)
        return 0;
    for (int32_t i = 0; i < 0x4e; ++i) {
        struct DashboardEntry *entry = g_dashboard->entries[i];
        if (entry == NULL || (uint32_t)entry->type > 6)
            continue;
        switch (entry->type) {
        case 1: {
            struct FlashImageSetWidgetState *data = (struct FlashImageSetWidgetState *)(entry->widget);
            lib_free(data->first_images);
            lib_free(data->second_images);
            break;
        }
        case 3: {
            struct ImageSelectionWidgetState *data = (struct ImageSelectionWidgetState *)(entry->widget);
            lib_free(data->slots);
            lib_free(data->normal_images);
            lib_free(data->selected_images);
            break;
        }
        case 4: {
            struct TextWidget *data = (struct TextWidget *)(entry->widget);
            if (data->allocation != NULL)
                lib_free(data->allocation);
            if (data->line_table_base != NULL)
                lib_free(data->line_table_base);
            break;
        }
        case 5: {
            struct TextLinesWidget *data = (struct TextLinesWidget *)(entry->widget);
            if (data->line_allocation != NULL)
                lib_free(data->line_allocation);
            break;
        }
        default:
            break;
        }
        lib_free(g_dashboard->entries[i]->widget);
        lib_free(g_dashboard->entries[i]);
    }
    lib_free(g_dashboard->regions);
    lib_free(g_dashboard);
    g_dashboard = NULL;
    return Army_ClearSelectedUnit();
}

/* 0x4432a0 */
uint32_t Dashboard_LoadImagesForArmyCount(void)
{
    int32_t layout_index = Network_CountActiveSlots();
    layout_index--;
    if ((uint32_t)layout_index > 3U) {
        lib_exit(0xffffffff);
        return 0xffffffff;
    }
    switch (layout_index) {
    case 0:
        Dashboard_LoadImages((struct DashboardImageBinding *)(g_singleArmyDashboardRecords), (struct DashboardImageRecord *)(g_singleArmyImageRecords));
        return 0;
    case 1:
        Dashboard_LoadImages((struct DashboardImageBinding *)(g_twoArmyDashboardRecords), (struct DashboardImageRecord *)(g_twoArmyImageRecords));
        return 0;
    case 2:
    case 3:
        Dashboard_LoadImages((struct DashboardImageBinding *)(g_multiArmyDashboardRecordStorageAddress), (struct DashboardImageRecord *)(g_multiArmyImageRecords));
        return 0;
    default:
        lib_exit(0xffffffff);
        return 0xffffffff;
    }
}

/* 0x443300 */
void Dashboard_CreateForArmyCount(void)
{

    const uint32_t (*pair_table_a)[2] = (const uint32_t (*)[2])g_dashboardPairTableA;
    const uint32_t (*pair_table_b)[2] = (const uint32_t (*)[2])g_dashboardPairTableB;

    g_time_ms_a = g_game->simulation_time_ms;
    g_tableByte = 0;
    g_tableCountA = 0;
    g_tableCountB = 0;

    int32_t army_count = Network_CountActiveSlots();

    if (army_count == 4) {
        struct DashboardInitRecord *rec = (struct DashboardInitRecord *)&g_multiArmyDashboardRecordStorage;
        if (rec->type != 9)
        do {
            int32_t color_index;
            switch (rec->entry_index) {
            case 3:
                color_index = (int16_t)((struct ObjUntyped *)(1))->Army_GetSlotMapping();
                rec->table_pair[0] = pair_table_b[color_index][0];
                color_index = (int16_t)((struct ObjUntyped *)(1))->Army_GetSlotMapping();
                rec->table_pair[1] = pair_table_b[color_index][1];
                break;
            case 4:
                color_index = (int16_t)((struct ObjUntyped *)(2))->Army_GetSlotMapping();
                rec->table_pair[0] = pair_table_b[color_index][0];
                color_index = (int16_t)((struct ObjUntyped *)(2))->Army_GetSlotMapping();
                rec->table_pair[1] = pair_table_b[color_index][1];
                break;
            case 5:
                color_index = (int16_t)((struct ObjUntyped *)(3))->Army_GetSlotMapping();
                rec->table_pair[0] = pair_table_b[color_index][0];
                color_index = (int16_t)((struct ObjUntyped *)(3))->Army_GetSlotMapping();
                rec->table_pair[1] = pair_table_b[color_index][1];
                break;
            case 7:
            case 10:
                color_index = (int16_t)((struct ObjUntyped *)(1))->Army_GetSlotMapping();
                rec->table_pair[0] = pair_table_a[color_index][0];
                color_index = (int16_t)((struct ObjUntyped *)(1))->Army_GetSlotMapping();
                rec->table_pair[1] = pair_table_a[color_index][1];
                break;
            case 8:
            case 11:
                color_index = (int16_t)((struct ObjUntyped *)(2))->Army_GetSlotMapping();
                rec->table_pair[0] = pair_table_a[color_index][0];
                color_index = (int16_t)((struct ObjUntyped *)(2))->Army_GetSlotMapping();
                rec->table_pair[1] = pair_table_a[color_index][1];
                break;
            case 9:
            case 12:
                color_index = (int16_t)((struct ObjUntyped *)(3))->Army_GetSlotMapping();
                rec->table_pair[0] = pair_table_a[color_index][0];
                color_index = (int16_t)((struct ObjUntyped *)(3))->Army_GetSlotMapping();
                rec->table_pair[1] = pair_table_a[color_index][1];
                break;
            default:
                break;
            }
        } while ((rec++)[1].type != 9);
    } else if (army_count == 3) {
        struct DashboardInitRecord *rec = (struct DashboardInitRecord *)&g_multiArmyDashboardRecordStorage;
        if (rec->type != 9)
        do {
            int32_t color_index;
            switch (rec->entry_index) {
            case 3:
                color_index = (int16_t)((struct ObjUntyped *)(1))->Army_GetSlotMapping();
                rec->table_pair[0] = pair_table_b[color_index][0];
                color_index = (int16_t)((struct ObjUntyped *)(1))->Army_GetSlotMapping();
                rec->table_pair[1] = pair_table_b[color_index][1];
                break;
            case 4:
                color_index = (int16_t)((struct ObjUntyped *)(2))->Army_GetSlotMapping();
                rec->table_pair[0] = pair_table_b[color_index][0];
                color_index = (int16_t)((struct ObjUntyped *)(2))->Army_GetSlotMapping();
                rec->table_pair[1] = pair_table_b[color_index][1];
                break;
            case 5:
            case 9:
            case 12:
                rec->type = 8;
                break;
            case 7:
            case 10:
                color_index = (int16_t)((struct ObjUntyped *)(1))->Army_GetSlotMapping();
                rec->table_pair[0] = pair_table_a[color_index][0];
                color_index = (int16_t)((struct ObjUntyped *)(1))->Army_GetSlotMapping();
                rec->table_pair[1] = pair_table_a[color_index][1];
                break;
            case 8:
            case 11:
                color_index = (int16_t)((struct ObjUntyped *)(2))->Army_GetSlotMapping();
                rec->table_pair[0] = pair_table_a[color_index][0];
                color_index = (int16_t)((struct ObjUntyped *)(2))->Army_GetSlotMapping();
                rec->table_pair[1] = pair_table_a[color_index][1];
                break;
            default:
                break;
            }
        } while ((rec++)[1].type != 9);
    }

    switch (army_count) {
    case 1:
        ((struct ObjUntyped *)((const struct DashboardInitRecord *)g_singleArmyDashboardRecords))->Dashboard_CreateFromRecords();
        break;
    case 2:
        ((struct ObjUntyped *)((const struct DashboardInitRecord *)g_twoArmyDashboardRecords))->Dashboard_CreateFromRecords();
        break;
    case 3:
    case 4:
        ((struct ObjUntyped *)((const struct DashboardInitRecord *)&g_multiArmyDashboardRecordStorage))->Dashboard_CreateFromRecords();
        break;
    default:
        lib_exit((uint32_t)-1);
        break;
    }

    g_pendingUnit = 0;
    memset(&g_armyItemSlots, 0, 0x400);

    g_dashboard->entry_enabled[0] = 1;
    g_dashboard->entry_enabled[1] = 1;
    g_dashboard->entry_enabled[2] = 0;

    Dashboard_RefreshWidgets();

    if (army_count > 0) {
        uint8_t army_flags = g_entryBits;
        for (int32_t i = 0; i < army_count; i++) {
            army_flags |= (uint8_t)(1u << (i & 31));
        }
        g_entryBits = army_flags;
    }
}

/* 0x443760 */
uint32_t Dashboard_CollectArmyItems(void)
{
    return ((struct ObjUntyped *)(g_armyItemSlotsAddress))->Army_CollectSlotUnits();
}

/* 0x443770 */
uint32_t AM_STDCALL Dashboard_ClearByteAndReturnItsAddress(uint32_t unknown_unused_argument)
{
    g_clearedByte = 0;
    return (uint32_t)g_unused_6968e0Address;
}

/* 0x443780 */
uint32_t Dashboard_SubmitTextEntry(void)
{
    struct Dashboard *dashboard = g_dashboard;
    if (dashboard != NULL) {
        Dashboard_SubmitChat();
        PlayerControl_EndChat();
        dashboard = g_dashboard;
        dashboard->entry_enabled[1] = 0;
        g_dashboard->entry_enabled[2] = 1;
    }
    return (uint32_t)(uintptr_t)dashboard;
}

/* 0x4437b0 */
uint32_t Globals696eb4_ResetIfFlag4b8a88Set(void)
{
    if (g_sargeControlMode == 0) {
        return 0;
    }
    PlayerControl_ResetScrollInPlay();
    return 1;
}

/* 0x4437d0 */
uint32_t ObjUntyped::Briefing_ReplaceImage(void)
{
    uint32_t image_path = (uint32_t)this;
    uint32_t overlay_image = g_mapImage;
    if (overlay_image != 0) {
        ((struct Image *)(g_overlayImage))->Release();
    }
    if (g_game->network_role == 0) {
        return (uint32_t)((struct ObjUntyped *)(image_path))->Briefing_LoadCampaignImage();
    }
    return (uint32_t)((struct ObjUntyped *)(image_path))->Briefing_LoadNetworkImage();
}

/* 0x443810 */
uint32_t Map_LoadOverlayImage(void)
{
    char map_image_path[32];

    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_mapsDirectory))->DriveManager_ChdirDotThenPath();

    if (g_mapImage != 0) {
        ((struct Image *)((struct Image *)&g_mapImage))->Release();
    }

    lib_sprintf(map_image_path, g_mapImageFormat, g_stringSlotEnd, g_entryIndex + 1);

    return (uint32_t)Image_LoadBitmap((struct Image *)&g_mapImage, (const char *)((uint32_t)(uintptr_t)map_image_path), 0x41);
}

/* 0x443870 */
uint32_t ObjUntyped::Briefing_LoadCampaignImage(void)
{
    int32_t image_path_override = (int32_t)this;
    int32_t esi;
    uint32_t eax;
    uint32_t subrecord_offset;
    uint32_t ecx;

    esi = image_path_override;
    ((struct ObjUntyped *)(g_briefingDirectory))->DriveManager_ChdirDotThenPath();
    if (esi != 0) {
        goto	load_image;
    }
    eax = g_campaignIndex;
    esi = ((uint32_t *)g_campaignRecordsAddress)[eax];
    if (esi == 0) {
        goto	done;
    }
    ecx = g_game->scenario_id;
    eax = Progress_FindScenarioIndex((const struct AiDefaultRecord *)(esi), ecx);
    g_subrecordIndex = eax;
    subrecord_offset = eax;
    subrecord_offset <<= 6;
    subrecord_offset -= eax;
    subrecord_offset <<= 4;
    esi = subrecord_offset + esi + 0xd4;
    if (esi == 0) {
        goto	done;
    }
    eax = g_game->mission_id;
    eax = Progress_FindMissionIndex((const struct AiDefaultSubRecord *)(esi), eax);
    g_entryIndex = eax;
    ecx = eax;
    ecx = ecx + ecx * 4;
    eax = ecx + ecx * 4;
    eax = esi + eax * 8 + 0xd0;
    if (eax == 0) {
        goto	done;
    }
    esi = eax + 0x86;
    goto	load_image;
load_image:
    Image_LoadBitmap((struct Image *)(g_overlayImage), (const char *)(esi), 0x40);
done:
    return 0;
}

/* 0x443900 */
uint32_t ObjUntyped::Briefing_LoadNetworkImage(void)
{
    int32_t image_path_override = (int32_t)this;
    char path_buffer[32];
    int32_t image_path;

    image_path = image_path_override;
    ((struct ObjUntyped *)(g_briefingDirectory))->DriveManager_ChdirDotThenPath();

    if (image_path != 0) {
        goto	skip_sprintf;
    }

    lib_sprintf(path_buffer, g_briefingDirectory, g_stringFormatAddress, g_ruleBriefingImageName);
    image_path = (int32_t)(path_buffer + 16);

skip_sprintf:
    return (uint32_t)Image_LoadBitmap((struct Image *)(g_overlayImage), (const char *)(image_path), 0x40);
}
