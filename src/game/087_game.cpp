#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/087_game.h"

/* 0x441e50 */
uint32_t Game_ResetFields34And98_441e50(void)
{
    AM_TRACE(0x441e50);
    g_game->input_delay = -1;
    g_game->on_input_delay_done = 0;
    return 0;
}

/* 0x441e70 */
uint32_t ObjUntyped::Event_ShowBriefingAndInstallHandlers_441e70(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x441e70);
    ((struct Game *)(g_game))->Game_SetFlags(8);
    Net_SendPacket1_4254c0(1, 8);
    ReleaseLoopedAudio_418aa0();
    ((struct ObjUntyped *)(arg_1))->Brief_ReleaseImageAndLoad();
    g_505d00 = 1;
    g_game->input_delay = 0x32;
    g_game->on_input_delay_done = (am_fn_void)Game_ResetFields34And98_441e50;
    g_696ed8 = 1;
    ((struct CMainFrame *)((int32_t)g_main_wnd))->CMainFrame_fn_4088e0(a_4c5f98);
    return ((struct ObjUntyped *)((struct GameWnd *)g_main_wnd))->CMainFrame_4089d0((uint32_t)HandlerTable4c5f98_KeyCallback_45c140);
}

/* 0x441ef0 */
void Game_SetFlagsAndSendPacket_441ef0(void)
{
    AM_TRACE(0x441ef0);
    ((struct Game *)(g_game))->Game_SetFlags(8U);
    Net_SendPacket1_4254c0(1U, 8U);
    ((struct ObjUntyped *)(0U))->Brief_ReleaseImageAndLoad();
    g_505d00 = 1U;
    g_505d04 = 1U;
    g_game->input_delay = 25;
    g_game->on_input_delay_done = (void (*)(void))Game_ResetFields34And98_441e50;
    g_696ed8 = 1U;
    ((struct CMainFrame *)(g_4d80fc))->CMainFrame_fn_4088e0(a_4c5f98);
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4089d0((uint32_t)(uintptr_t)HandlerTable4c5f98_KeyCallback_45c140);
}

/* 0x441f70 */
uint32_t Map_ReleaseAndLoadImageThenInstallHandlerTable_441f70(void)
{
    AM_TRACE(0x441f70);

    if (g_mapImage != 0) {
        ((struct Image *)((struct Obj413050 *)a_505c70))->Image_Release();
    }
    Map_LoadImage();
    g_505d00 = 1;
    g_696ea8 = 1;
    g_game->input_delay = 0x19;
    g_game->on_input_delay_done = (am_fn_void)Game_ResetFields34And98_441e50;
    g_696ed8 = 2;
    ((struct CMainFrame *)((int32_t)g_main_wnd))->CMainFrame_fn_4088e0(a_4c5f98);
    return ((struct ObjUntyped *)((struct GameWnd *)g_main_wnd))->CMainFrame_4089d0((uint32_t)HandlerTable4c5f98_KeyCallbackToggle_45c160);
}

/* 0x441fe0 */
void AM_FASTCALL Game_InstallKeyHandlersAndResetInputDelay_ZeroOutOfRangeArgs_441fe0(int32_t arg_1, int32_t arg_2)
{
    int32_t x;
    int32_t y;
    void *input_tbl;

    AM_TRACE(0x441fe0);
    x = arg_1;
    y = arg_2;
    if ((((struct Game *)(g_game))->Game_GetFlags() & 8U) != 0U) {
        ((struct Game *)(g_game))->Game_ClearFlags(8U);
        Net_SendPacket1_4254c0(0U, 8U);
    }
    if (((struct Game *)(g_game))->GameState_GetSubState() == 2) {
        input_tbl = g_data_4d00b8;
    } else {
        input_tbl = g_data_4d0090;
    }
    ((struct CMainFrame *)(g_4d80fc))->CMainFrame_fn_4088e0(input_tbl);
    ((struct ObjUntyped *)(g_main_wnd))->CMainFrame_4089d0(0U);
    g_game->input_delay = (int)(imp_GetTickCount() + 100U);
    g_4fe464 = 0U;
    if (g_mapImage != 0U) {
        ((struct Image *)(a_505c70))->Image_Release();
    }
    if (x < 0xaa) {
        x = 0;
    }
    if (x > 0x212) {
        x = 0;
    }
    if (y < 0x0c) {
        y = 0;
    }
    if (y > 0x174) {
        y = 0;
    }
    if (g_696ea8 != 0U && x != 0 && y != 0 && g_4b8a88 == 1U) {
        Viewport_SetCenterClamped(((x - 0xaa) << 12) / 360, ((y - 0x0c) << 12) / 360);
    }
    g_505d00 = 0U;
    g_696ea8 = 0U;
}

/* 0x442110 */
uint32_t ObjUntyped::Obj696eac_CreateFromRecords(void)
{
    const struct Obj696eacInitRecord * records = (const struct Obj696eacInitRecord *)this;
    AM_TRACE(0x442110);
    g_dashboard = (struct Dashboard *)(uintptr_t)lib_malloc(sizeof(struct Dashboard));
    memset(g_dashboard, 0, sizeof(*g_dashboard));
    g_dashboard->entry_text_buffer = g_dashboard->entry_text;

    uint32_t count = 0;
    for (const struct Obj696eacInitRecord *record = records;
         record->tag != 9; ++record) {
        uint32_t tag = record->tag;
        uint32_t index = record->entry_index;

        switch (tag) {
        case 0: {
            if (g_dashboard->entries[index] != NULL)
                return UINT32_MAX;
            struct DashboardEntry *entry =
                (struct DashboardEntry *)(uintptr_t)lib_malloc(sizeof(*entry));
            g_dashboard->entries[index] = entry;
            entry->kind = 0;
            struct Obj696eacInitData02 *data =
                (struct Obj696eacInitData02 *)(uintptr_t)lib_malloc(sizeof(*data));
            entry->widget_data = data;
            memset(data, 0, sizeof(*data));
            data->type_0_value = record->payload;
            if (record->right > 0)
                ++count;
            break;
        }
        case 1: {
            if (g_dashboard->entries[index] != NULL)
                return UINT32_MAX;
            struct DashboardEntry *entry =
                (struct DashboardEntry *)(uintptr_t)lib_malloc(sizeof(*entry));
            g_dashboard->entries[index] = entry;
            entry->kind = 1;
            struct Obj696eacInitData1 *data =
                (struct Obj696eacInitData1 *)(uintptr_t)lib_malloc(sizeof(*data));
            entry->widget_data = data;
            memset(data, 0, sizeof(*data));
            data->array_count = record->field_0x030;
            data->field_0x00c = record->payload;
            uint32_t bytes = data->array_count * 4u;
            data->field_0x010 = (uint32_t *)(uintptr_t)lib_malloc(bytes);
            memset(data->field_0x010, 0, bytes);
            data->field_0x014 = (uint32_t *)(uintptr_t)lib_malloc(bytes);
            memset(data->field_0x014, 0, bytes);
            if (record->right > 0)
                ++count;
            switch (index) {
            case 23: data->callback = (uintptr_t)Army_SelectWeaponSlot0_ClearGlobals6969e0; break;
            case 24: data->callback = (uintptr_t)Army_SetCurrentWeaponAndClearGlobals6969e0_441b80; break;
            case 25: data->callback = (uintptr_t)Army_SetCurrentWeapon2_441bb0; break;
            case 59: data->callback = (uintptr_t)ObjSlots_SelectSlot0_441c40; break;
            case 60: data->callback = (uintptr_t)ObjSlots_SelectSlot1_441c50; break;
            case 61: data->callback = (uintptr_t)ObjSlots_ExchangeG6968b8WithSlot_441c60; break;
            case 62: data->callback = (uintptr_t)ObjSlots_SelectSlot3_441c70; break;
            case 63: data->callback = (uintptr_t)ObjSlots_SelectSlot4_441c80; break;
            case 64: data->callback = (uintptr_t)ObjSlots_ExchangeG6968b8WithSlot_441c90; break;
            case 65: data->callback = (uintptr_t)ObjSlots_ExchangeG6968b8WithSlot_441ca0; break;
            case 66: data->callback = (uintptr_t)ObjSlots_ExchangeSlot7_441cb0; break;
            case 67: data->callback = (uintptr_t)ObjSlots_ExchangeG6968b8WithSlot_441cc0; break;
            case 68: data->callback = (uintptr_t)ExchangeSlot9_441cd0; break;
            case 69: data->callback = (uintptr_t)ObjSlots_ExchangeG6968b8WithSlot_441ce0; break;
            case 70: data->callback = (uintptr_t)ObjSlots_SelectSlot0xb_441cf0; break;
            case 71: data->callback = (uintptr_t)ObjSlots_SelectSlot0xc_441d00; break;
            case 72: data->callback = (uintptr_t)ObjSlots_ExchangeSlot0xd_441d10; break;
            case 73: data->callback = (uintptr_t)ExchangeSlot14_441d20; break;
            case 74: data->callback = (uintptr_t)ObjSlots_SelectSlot0xf_441d30; break;
            case 75: data->callback = (uintptr_t)ObjSlots_SelectSlot0x10_441d40; break;
            case 76: data->callback = (uintptr_t)ObjSlots_ExchangeG6968b8WithSlot_441d50; break;
            case 77: data->callback = (uintptr_t)Nop_441d60; break;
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
            entry->kind = 2;
            struct Obj696eacInitData02 *data =
                (struct Obj696eacInitData02 *)(uintptr_t)lib_malloc(sizeof(*data));
            entry->widget_data = data;
            memset(data, 0, sizeof(*data));
            data->field_0x000 = record->payload;
            switch (index) {
            case 0:
                data->callback = (uintptr_t)am_fnaddr_of(&ObjUntyped::Dashboard_Entry0Callback_441a60);
                break;
            case 7:
                data->callback = (uintptr_t)am_fnaddr_of(&ObjUntyped::Army_SetDword1OfArmy0IfArgIs1_441dd0);
                break;
            case 8:
                data->callback = (uintptr_t)am_fnaddr_of(&ObjUntyped::Army_SetDword2OfArmy0IfArgIs1_441df0);
                break;
            case 9:
                data->callback = (uintptr_t)am_fnaddr_of(&ObjUntyped::Army_SetDword3OfArmy0IfArgIs1_441e20);
                break;
            case 10:
                data->callback = (uintptr_t)am_fnaddr_of(&ObjUntyped::SetOrClearBit_g_696ed4_441d70);
                data->hit_flag = 1;
                break;
            case 11:
                data->callback = (uintptr_t)am_fnaddr_of(&ObjUntyped::SetOrClearBit_g_696ed4_441d90);
                data->hit_flag = 1;
                break;
            case 12:
                data->callback = (uintptr_t)am_fnaddr_of(&ObjUntyped::SetOrClearBit8OfG696ed4ByEcx1_441db0);
                data->hit_flag = 1;
                break;
            default:
                break;
            }
            ++count;
            break;
        }
        case 3: {
            struct DashboardEntry *entry = g_dashboard->entries[index];
            if (entry != NULL) {
                if (entry->kind != 3)
                    return UINT32_MAX;
                struct Obj696eacInitData3 *data = (struct Obj696eacInitData3 *)entry->widget_data;
                if (data->selector_byte != record->type_3_selector ||
                    data->array_count != record->field_0x034 ||
                    data->slot_array[record->field_0x030].field_0x000_word != 0xffff)
                    return UINT32_MAX;
                data->slot_array[record->field_0x030].field_0x000 = record->payload;
            } else {
                entry = (struct DashboardEntry *)(uintptr_t)lib_malloc(sizeof(*entry));
                g_dashboard->entries[index] = entry;
                entry->kind = 3;
                struct Obj696eacInitData3 *data =
                    (struct Obj696eacInitData3 *)(uintptr_t)lib_malloc(sizeof(*data));
                entry->widget_data = data;
                memset(data, 0, sizeof(*data));
                data->selector_byte = (uint8_t)record->type_3_selector;
                data->array_count = (uint8_t)record->field_0x034;
                uint32_t bytes = (uint32_t)data->array_count * 4u;
                data->slot_array = (union Obj696eacInitSlot *)(uintptr_t)lib_malloc(bytes);
                for (unsigned i = 0; i < data->array_count; ++i)
                    data->slot_array[i].field_0x000_word = 0xffff;
                data->parallel_array = (uint32_t *)(uintptr_t)lib_malloc(bytes);
                memset(data->parallel_array, 0, bytes);
                data->second_parallel_array = (uint32_t *)(uintptr_t)lib_malloc(bytes);
                memset(data->second_parallel_array, 0, bytes);
                count += data->array_count;
                data->slot_array[record->field_0x030].field_0x000 = record->payload;
            }
            break;
        }
        case 4: {
            if (g_dashboard->entries[index] != NULL)
                return UINT32_MAX;
            struct DashboardEntry *entry =
                (struct DashboardEntry *)(uintptr_t)lib_malloc(sizeof(*entry));
            g_dashboard->entries[index] = entry;
            entry->kind = 4;
            struct Obj696eacTextData *data =
                (struct Obj696eacTextData *)(uintptr_t)lib_malloc(sizeof(*data));
            entry->widget_data = data;
            memset(data, 0, sizeof(*data));
            data->field_0x006 = record->payload;
            data->selection_mode = (uint8_t)(record->field_0x030 >> 16);
            data->field_0x003 = (uint8_t)record->field_0x034;
            data->line_height = (uint8_t)record->type_3_selector;
            data->field_0x00c = record->field_0x030 & 0xffffu;
            if (index == 13) {
                data->pointer_count = data->field_0x003;
                data->callback = (uintptr_t)am_fnaddr_of(&ObjUntyped::CallSetG69195cIfKind2Owner1_441ad0);
                char **lines = (char **)(uintptr_t)Mem_AllocZeroedRowPointerTable(data->pointer_count, 64);
                data->table_base = lines;
                data->text_table = lines;
                for (unsigned i = 0; i < data->pointer_count; ++i) {
                    struct Obj696eacTextBuffer *line = (struct Obj696eacTextBuffer *)lines[i];
                    lines[i] = line->text;
                }
                g_textWrapWidth = (uint32_t)record->right - (uint32_t)record->left - 3u;
            } else if (index == 14) {
                data->pointer_count = 1;
                data->text_table = &g_dashboard->entry_text_buffer;
                data->callback = (uintptr_t)Obj696eac_BeginTextEntry;
                data->allocation = (void *)(uintptr_t)lib_malloc(0x1c);
                memset(data->allocation, 0, 0x1c);
                data->drawn_callback = (uintptr_t)Nop_441a40;
                g_696a00 = (uint32_t)(int32_t)(int8_t)g_4b8a88;
            }
            ++count;
            break;
        }
        case 5: {
            if (g_dashboard->entries[index] != NULL)
                return UINT32_MAX;
            struct DashboardEntry *entry =
                (struct DashboardEntry *)(uintptr_t)lib_malloc(sizeof(*entry));
            g_dashboard->entries[index] = entry;
            entry->kind = 5;
            struct Obj696eacInitData5 *data =
                (struct Obj696eacInitData5 *)(uintptr_t)lib_malloc(sizeof(*data));
            entry->widget_data = data;
            memset(data, 0, sizeof(*data));
            data->line_height = (uint8_t)record->field_0x030;
            data->field_0x002 = record->payload;
            data->record_low_byte = (uint8_t)record->field_0x034;
            data->field_0x008 = record->type_3_selector;
            if (index == 15) {
                struct Obj696eacInitTable5 *table =
                    (struct Obj696eacInitTable5 *)(uintptr_t)lib_malloc(sizeof(*table));
                memset(table, 0, sizeof(*table));
                for (unsigned i = 0; i < 6; ++i)
                    table->row_pointers[i] = table->rows[i];
                data->pointer_count = 6;
                data->lines = table->row_pointers;
                data->allocation_base = table;
            } else if (index == 16) {
                void *table = (void *)(uintptr_t)Mem_AllocZeroedRowPointerTable(2, 30);
                data->allocation_base = table;
                data->pointer_count = 2;
                data->lines = (void **)table;
            } else if (index == 18 || index == 22) {
                void *table = (void *)(uintptr_t)Mem_AllocZeroedRowPointerTable(2, 10);
                data->allocation_base = table;
                data->pointer_count = 2;
                data->lines = (void **)table;
            }
            break;
        }
        case 7:
            g_dashboard->image_x = (int16_t)record->payload;
            g_dashboard->image_y = (int16_t)(record->payload >> 16);
            g_dashboard->hit_area_top_y = record->field_0x030;
            break;
        default:
            break;
        }

        struct DashboardEntry *entry = g_dashboard->entries[record->entry_index];
        if (entry != NULL)
            entry->enabled_index = record->entry_flag_index;
    }

    g_dashboard->region_count = count;
    uint32_t bytes = count * (uint32_t)sizeof(struct HitRegion);
    struct HitRegion *regions = (struct HitRegion *)(uintptr_t)lib_malloc(bytes);
    g_dashboard->regions = regions;
    memset(regions, 0, bytes);

    for (const struct Obj696eacInitRecord *record = records;
         record->tag != 9; ++record) {
        uint32_t tag = record->tag;
        if (tag > 4 || (tag <= 1 && record->right <= 0))
            continue;

        regions->part_index = tag == 3 ? (uint8_t)record->field_0x030 : 0;
        regions->row_height = 0;
        if (tag == 4) {
            int32_t delta = (int32_t)((uint32_t)record->bottom -
                                      (uint32_t)record->top);
            regions->row_height = (uint8_t)(delta / (int32_t)record->field_0x034);
        }
        regions->left = record->left;
        regions->top = record->top;
        regions->right = record->right;
        regions->bottom = record->bottom;
        regions->widget = g_dashboard->entries[record->entry_index];
        ++regions;
    }
    return 0;
}

/* 0x442b20 */
void * AM_FASTCALL Dashboard_FindObjectByKey_442b20(struct ImageLoadEntry *images, int32_t key, struct Dashboard *obj)
{
    AM_TRACE(0x442b20);

    void **slots = obj->sprites;
    if (slots == NULL) {
        return NULL;
    }

    for (uint32_t i = 0; images[i].image_filename != NULL; ++i) {
        if (images[i].key == key) {
            return slots[images[i].slot_index];
        }
    }

    return NULL;
}

/* 0x442b80 */
int32_t AM_FASTCALL LoadObjects_Dashboard(struct DashboardDescriptor *descs, struct ImageLoadEntry *images)
{
    AM_TRACE(0x442b80);
    if (g_dashboard == NULL || g_dashboard->images_loaded != 0)
        return 0;

    g_dashboard->images_loaded = 1;

    int32_t base_id = 0;
    if (g_4bcd04 != 0) {
        base_id = 0x12c;
        if (g_game->net_role != 0)
            base_id = (int16_t)((struct ObjUntyped *)(0U))->Obj4b4188_GetArray218Entry_418bb0() + 0x12c;
    } else {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4bcc3c))->DriveManager_ChdirDotThenPath();
        if (g_game->net_role != 0 && (int16_t)((struct ObjUntyped *)(0U))->Obj4b4188_GetArray218Entry_418bb0() != 0) {
            const void *dirs[4] = { a_696ee0, a_4bcc0c, s_4bcc04, s_4bcbfc };
            char path[0x28];
            int32_t idx = (int16_t)((struct ObjUntyped *)(0U))->Obj4b4188_GetArray218Entry_418bb0();
            lib_sprintf(path, s_4bcbf4, s_4bcc3c, dirs[idx]);
            ((struct ObjUntyped *)((int32_t)(uintptr_t)path))->DriveManager_ChdirDotThenPath();
        }
    }

    int32_t count = 0;
    if (images[0].image_filename != NULL) {
        int32_t limit = (int32_t)(g_4b8a8c + 0x3fU);
        int32_t i = 0;
        do {
            if (i < limit)
                count++;
            i++;
        } while (images[i].image_filename != NULL);
    }

    g_dashboard->sprites = (void **)(uintptr_t)lib_malloc((uint32_t)count * sizeof(void *));
    for (int32_t i = 0; i < count; ++i)
        g_dashboard->sprites[i] = NULL;
    g_dashboard->count = count;

    if (g_4bcd04 != 0) {
        for (int32_t i = 0; i < count; ++i) {
            char buf1[4];
            lib_crt_strncpy(buf1, images[i].image_filename + 5, 3U);
            buf1[3] = '\0';
            uint32_t id1 = lib_atoi((uint32_t)(uintptr_t)buf1);

            uint32_t id2 = 0U;
            if (strlen(images[i].image_filename) > 13U) {
                char buf2[4];
                lib_crt_strncpy(buf2, images[i].image_filename + 9, 2U);
                if (buf2[1] == '.')
                    buf2[1] = '\0';
                else
                    buf2[2] = '\0';
                id2 = lib_atoi((uint32_t)(uintptr_t)buf2);
            }

            g_dashboard->sprites[i] =
                (void *)(uintptr_t)Objects_AcquireByKey((uint32_t)base_id, id1, id2);
            struct Image *sprite = (struct Image *)g_dashboard->sprites[i];
            if (sprite == NULL)
                return -1;
            if ((images[i].load_flags & 1U) != 0U)
                sprite->flags |= 1U;
            images[i].slot_index = (uint8_t)i;
        }
    } else {
        for (int32_t i = 0; i < count; ++i) {
            struct Image *sprite =
                (struct Image *)(uintptr_t)lib_malloc(sizeof(struct Image));
            g_dashboard->sprites[i] = sprite;
            if (Image_Load((struct Image *)g_dashboard->sprites[i],
                           (const char *)(uintptr_t)images[i].image_filename,
                           images[i].load_flags) == 0) {
                return -1;
            }
            images[i].slot_index = (uint8_t)i;
        }
    }

    for (struct DashboardDescriptor *desc = descs; desc->kind != 9U; ++desc) {
        switch (desc->kind) {
        case 0U: {
            struct DashboardEntry *entry = g_dashboard->entries[desc->entry_index];
            if (entry == NULL)
                return -1;
            struct Obj696eacKind0Data *data = (struct Obj696eacKind0Data *)entry->widget_data;
            if (data == NULL)
                return -1;
            void *img = Dashboard_FindObjectByKey_442b20(images, desc->first_image_key, g_dashboard);
            data->lookup_result = img;
            if (img == NULL)
                return -1;
            if (desc->second_image_key != 0x5d) {
                img = Dashboard_FindObjectByKey_442b20(images, desc->second_image_key, g_dashboard);
                data->flash_image = img;
                if (img == NULL)
                    return -1;
            }
            break;
        }
        case 1U: {
            struct DashboardEntry *entry = g_dashboard->entries[desc->entry_index];
            if (entry == NULL)
                return -1;
            struct Obj696eacKind1Data *data = (struct Obj696eacKind1Data *)entry->widget_data;
            if (data == NULL)
                return -1;
            for (int32_t i = 0; i < data->array_element_count; ++i) {
                if (desc->first_image_key_array[i] != 0x5d) {
                    data->field_0x010[i] = Dashboard_FindObjectByKey_442b20(images, desc->first_image_key_array[i], g_dashboard);
                    if (data->field_0x010[i] == NULL)
                        return -1;
                }
                if (desc->second_image_key_array[i] != 0x5d) {
                    data->image_pointer_array[i] = Dashboard_FindObjectByKey_442b20(images, desc->second_image_key_array[i], g_dashboard);
                    if (data->image_pointer_array[i] == NULL)
                        return -1;
                }
            }
            break;
        }
        case 2U: {
            struct DashboardEntry *entry = g_dashboard->entries[desc->entry_index];
            if (entry == NULL)
                return -1;
            struct Obj696eacKind2Data *data = (struct Obj696eacKind2Data *)entry->widget_data;
            if (data == NULL)
                return -1;
            if (desc->first_image_key != 0x5d) {
                void *img = Dashboard_FindObjectByKey_442b20(images, desc->first_image_key, g_dashboard);
                data->field_0x004 = img;
                if (img == NULL)
                    return -1;
            }
            if (desc->second_image_key != 0x5d) {
                void *img = Dashboard_FindObjectByKey_442b20(images, desc->second_image_key, g_dashboard);
                data->second_image = img;
                if (img == NULL)
                    return -1;
            }
            break;
        }
        case 3U: {
            struct DashboardEntry *entry = g_dashboard->entries[desc->entry_index];
            if (entry == NULL)
                return -1;
            struct Obj696eacKind3Data *data = (struct Obj696eacKind3Data *)entry->widget_data;
            if (data == NULL)
                return -1;
            void *img = Dashboard_FindObjectByKey_442b20(images, desc->first_image_key, g_dashboard);
            data->normal_images[desc->image_slot_index] = img;
            if (data->normal_images[desc->image_slot_index] == NULL)
                return -1;
            img = Dashboard_FindObjectByKey_442b20(images, desc->second_image_key, g_dashboard);
            data->selected_images[desc->image_slot_index] = img;
            if (data->selected_images[desc->image_slot_index] == NULL)
                return -1;
            break;
        }
        case 7U: {
            g_dashboard->image = Dashboard_FindObjectByKey_442b20(images, desc->first_image_key, g_dashboard);
            if (g_dashboard->image == NULL)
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
    AM_TRACE(0x443070);
    if (g_dashboard == NULL)
        return 0;

    g_dashboard->images_loaded = 0;
    if (g_dashboard->sprites != NULL) {
        int32_t i = 0;
        if ((int32_t)g_dashboard->count > 0) {
            do {
                void *item = g_dashboard->sprites[i];
                if (item != NULL) {
                    if (g_4bcd04 == 0) {
                        ((struct Image *)((struct Image *)item))->Image_Release();
                        lib_free(g_dashboard->sprites[i]);
                    } else {
                        ((struct Image *)((struct Image *)item))->ObjSlots_DecrementRef();
                    }
                }
                i++;
            } while (i < (int32_t)g_dashboard->count);
        }
        lib_free(g_dashboard->sprites);
        g_dashboard->sprites = NULL;
    }
    g_dashboard->count = 0;
    return (uint32_t)(uintptr_t)g_dashboard;
}

/* 0x443120 */
uint32_t Obj696eac_Free(void)
{
    AM_TRACE(0x443120);
    if (g_dashboard == NULL)
        return 0;
    for (int32_t i = 0; i < 0x4e; ++i) {
        struct DashboardEntry *entry = g_dashboard->entries[i];
        if (entry == NULL || (uint32_t)entry->kind > 6)
            continue;
        switch (entry->kind) {
        case 1: {
            struct Obj696eacInitData1 *data = (struct Obj696eacInitData1 *)(entry->widget_data);
            lib_free(data->field_0x010);
            lib_free(data->field_0x014);
            break;
        }
        case 3: {
            struct Obj696eacInitData3 *data = (struct Obj696eacInitData3 *)(entry->widget_data);
            lib_free(data->slot_array);
            lib_free(data->parallel_array);
            lib_free(data->second_parallel_array);
            break;
        }
        case 4: {
            struct Obj696eacTextData *data = (struct Obj696eacTextData *)(entry->widget_data);
            if (data->allocation != NULL)
                lib_free(data->allocation);
            if (data->table_base != NULL)
                lib_free(data->table_base);
            break;
        }
        case 5: {
            struct Obj696eacInitData5 *data = (struct Obj696eacInitData5 *)(entry->widget_data);
            if (data->allocation_base != NULL)
                lib_free(data->allocation_base);
            break;
        }
        default:
            break;
        }
        lib_free(g_dashboard->entries[i]->widget_data);
        lib_free(g_dashboard->entries[i]);
    }
    lib_free(g_dashboard->regions);
    lib_free(g_dashboard);
    g_dashboard = NULL;
    return ArmySelection_ResetG69195c_441b30();
}

/* 0x4432a0 */
uint32_t LoadObjects_DashboardSelectTablePair(void)
{
    AM_TRACE(0x4432a0);
    int32_t eax = Obj4b4188_CountMatchingSlots1to3();
    eax--;
    if ((uint32_t)eax > 3U) {
        lib_exit(0xffffffff);
        return 0xffffffff;
    }
    switch (eax) {
    case 0:
        LoadObjects_Dashboard((struct DashboardDescriptor *)(a_4b8ea8), (struct ImageLoadEntry *)(a_4b97d0));
        return 0;
    case 1:
        LoadObjects_Dashboard((struct DashboardDescriptor *)(a_4b9b50), (struct ImageLoadEntry *)(a_4baac8));
        return 0;
    case 2:
    case 3:
        LoadObjects_Dashboard((struct DashboardDescriptor *)(a_4bae08), (struct ImageLoadEntry *)(a_4bbfa0));
        return 0;
    default:
        lib_exit(0xffffffff);
        return 0xffffffff;
    }
}

/* 0x443300 */
void Obj696eac_CreateForSelectedRecordTable(void)
{
    AM_TRACE(0x443300);

    const uint32_t (*table_4bc370)[2] = (const uint32_t (*)[2])a_4bc370;
    const uint32_t (*table_4bc390)[2] = (const uint32_t (*)[2])a_4bc390;

    g_696eb0 = g_game->time_ms_a;
    g_6968c0 = 0;
    g_6968c4 = 0;
    g_6968cc = 0;

    int32_t count = Obj4b4188_CountMatchingSlots1to3();

    if (count == 4) {
        struct Obj696eacInitRecord *rec = (struct Obj696eacInitRecord *)&g_4bae08;
        if (rec->tag != 9)
        do {
            int32_t idx;
            switch (rec->entry_index) {
            case 3:
                idx = (int16_t)((struct ObjUntyped *)(1))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[0] = table_4bc390[idx][0];
                idx = (int16_t)((struct ObjUntyped *)(1))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[1] = table_4bc390[idx][1];
                break;
            case 4:
                idx = (int16_t)((struct ObjUntyped *)(2))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[0] = table_4bc390[idx][0];
                idx = (int16_t)((struct ObjUntyped *)(2))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[1] = table_4bc390[idx][1];
                break;
            case 5:
                idx = (int16_t)((struct ObjUntyped *)(3))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[0] = table_4bc390[idx][0];
                idx = (int16_t)((struct ObjUntyped *)(3))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[1] = table_4bc390[idx][1];
                break;
            case 7:
            case 10:
                idx = (int16_t)((struct ObjUntyped *)(1))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[0] = table_4bc370[idx][0];
                idx = (int16_t)((struct ObjUntyped *)(1))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[1] = table_4bc370[idx][1];
                break;
            case 8:
            case 11:
                idx = (int16_t)((struct ObjUntyped *)(2))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[0] = table_4bc370[idx][0];
                idx = (int16_t)((struct ObjUntyped *)(2))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[1] = table_4bc370[idx][1];
                break;
            case 9:
            case 12:
                idx = (int16_t)((struct ObjUntyped *)(3))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[0] = table_4bc370[idx][0];
                idx = (int16_t)((struct ObjUntyped *)(3))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[1] = table_4bc370[idx][1];
                break;
            default:
                break;
            }
        } while ((rec++)[1].tag != 9);
    } else if (count == 3) {
        struct Obj696eacInitRecord *rec = (struct Obj696eacInitRecord *)&g_4bae08;
        if (rec->tag != 9)
        do {
            int32_t idx;
            switch (rec->entry_index) {
            case 3:
                idx = (int16_t)((struct ObjUntyped *)(1))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[0] = table_4bc390[idx][0];
                idx = (int16_t)((struct ObjUntyped *)(1))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[1] = table_4bc390[idx][1];
                break;
            case 4:
                idx = (int16_t)((struct ObjUntyped *)(2))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[0] = table_4bc390[idx][0];
                idx = (int16_t)((struct ObjUntyped *)(2))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[1] = table_4bc390[idx][1];
                break;
            case 5:
            case 9:
            case 12:
                rec->tag = 8;
                break;
            case 7:
            case 10:
                idx = (int16_t)((struct ObjUntyped *)(1))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[0] = table_4bc370[idx][0];
                idx = (int16_t)((struct ObjUntyped *)(1))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[1] = table_4bc370[idx][1];
                break;
            case 8:
            case 11:
                idx = (int16_t)((struct ObjUntyped *)(2))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[0] = table_4bc370[idx][0];
                idx = (int16_t)((struct ObjUntyped *)(2))->Obj4b4188_GetArray218Entry_418bb0();
                rec->unknown_0x00c[1] = table_4bc370[idx][1];
                break;
            default:
                break;
            }
        } while ((rec++)[1].tag != 9);
    }

    switch (count) {
    case 1:
        ((struct ObjUntyped *)((const struct Obj696eacInitRecord *)a_4b8ea8))->Obj696eac_CreateFromRecords();
        break;
    case 2:
        ((struct ObjUntyped *)((const struct Obj696eacInitRecord *)a_4b9b50))->Obj696eac_CreateFromRecords();
        break;
    case 3:
    case 4:
        ((struct ObjUntyped *)((const struct Obj696eacInitRecord *)&g_4bae08))->Obj696eac_CreateFromRecords();
        break;
    default:
        lib_exit((uint32_t)-1);
        break;
    }

    g_6968b8 = 0;
    memset(&g_armyItemSlots, 0, 0x400);

    g_dashboard->entry_enabled[0] = 1;
    g_dashboard->entry_enabled[1] = 1;
    g_dashboard->entry_enabled[2] = 0;

    Obj696eac_RefreshWidgets();

    if (count > 0) {
        uint8_t flags = g_696ed4;
        for (int32_t i = 0; i < count; i++) {
            flags |= (uint8_t)(1u << (i & 31));
        }
        g_696ed4 = flags;
    }
}

/* 0x443760 */
uint32_t ArmyItems_CollectInto696aa8_443760(void)
{
    AM_TRACE(0x443760);
    return ((struct ObjUntyped *)(a_696aa8))->ArmyItems_Collect_43e840();
}

/* 0x443770 */
uint32_t AM_STDCALL ClearByteG6968e0ReturnAddr_443770(uint32_t arg_1)
{
    AM_TRACE(0x443770);
    g_6968e0 = 0;
    return (uint32_t)a_6968e0;
}

/* 0x443780 */
uint32_t Obj696eac_SubmitTextEntryIfPresent_443780(void)
{
    AM_TRACE(0x443780);
    struct Dashboard *dashboard = g_dashboard;
    if (dashboard != NULL) {
        Obj696eac_SubmitTextEntry();
        Obj696eac_ToggleScrollAfterClear_440fc0();
        dashboard = g_dashboard;
        dashboard->entry_enabled[1] = 0;
        g_dashboard->entry_enabled[2] = 1;
    }
    return (uint32_t)(uintptr_t)dashboard;
}

/* 0x4437b0 */
uint32_t Globals696eb4_ResetIfFlag4b8a88Set(void)
{
    AM_TRACE(0x4437b0);
    if (g_4b8a88 == 0) {
        return 0;
    }
    Globals696eb4_ResetIfSubState1();
    return 1;
}

/* 0x4437d0 */
uint32_t ObjUntyped::Brief_ReleaseImageAndLoad(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4437d0);
    uint32_t v0 = g_mapImage;
    if (v0 != 0) {
        ((struct Image *)(a_505c70))->Image_Release();
    }
    if (g_game->net_role == 0) {
        ((struct ObjUntyped *)(arg_1))->Brief_LoadCurrentEntryImage();
        return 0;
    }
    ((struct ObjUntyped *)(arg_1))->Brief_LoadImage();
    return 0;
}

/* 0x443810 */
uint32_t Map_LoadImage(void)
{
    AM_TRACE(0x443810);
    char filename[32];

    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b03f0))->DriveManager_ChdirDotThenPath();

    if (g_mapImage != 0) {
        ((struct Image *)((struct Image *)&g_mapImage))->Image_Release();
    }

    lib_sprintf(filename, s_4bcc54, a_4e2f38, g_leafEntryIndex + 1);

    return (uint32_t)Image_Load((struct Image *)&g_mapImage, (const char *)((uint32_t)(uintptr_t)filename), 0x41);
}

/* 0x443870 */
uint32_t ObjUntyped::Brief_LoadCurrentEntryImage(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x443870);
    int32_t esi;
    uint32_t eax;
    uint32_t edx;
    uint32_t ecx;

    esi = arg_1;
    ((struct ObjUntyped *)(s_4bcc60))->DriveManager_ChdirDotThenPath();
    if (esi != 0) {
        goto	L_4438e6;
    }
    eax = g_currentEntryIndex;
    esi = ((uint32_t *)a_4fe4c0)[eax];
    if (esi == 0) {
        goto	L_4438f4;
    }
    ecx = g_game->sub_record_id;
    eax = Rec4fe4c0_FindSubIndexByWord((const struct AiDefaultRecord *)(esi), ecx);
    g_subRecordIndex = eax;
    edx = eax;
    edx <<= 6;
    edx -= eax;
    edx <<= 4;
    esi = edx + esi + 0xd4;
    if (esi == 0) {
        goto	L_4438f4;
    }
    eax = g_game->key;
    eax = Rec4fe4c0Sub_FindIndexByKey((const struct AiDefaultSubRecord *)(esi), eax);
    g_leafEntryIndex = eax;
    ecx = eax;
    ecx = ecx + ecx * 4;
    eax = ecx + ecx * 4;
    eax = esi + eax * 8 + 0xd0;
    if (eax == 0) {
        goto	L_4438f4;
    }
    esi = eax + 0x86;
    goto	L_4438e6;
L_4438e6:
    Image_Load((struct Image *)(a_505c70), (const char *)(esi), 0x40);
L_4438f4:
    return 0;
}

/* 0x443900 */
uint32_t ObjUntyped::Brief_LoadImage(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x443900);
    char local_buf[32];
    int32_t esi;

    esi = arg_1;
    ((struct ObjUntyped *)(s_4bcc60))->DriveManager_ChdirDotThenPath();

    if (esi != 0) {
        goto	skip_sprintf;
    }

    lib_sprintf(local_buf, s_4bcc60, a_4b2840, a_4e3648);
    esi = (int32_t)(local_buf + 16);

skip_sprintf:
    Image_Load((struct Image *)(a_505c70), (const char *)(esi), 0x40);

    return g_mapImage;
}
