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
#include "army.h"

#include "hybrid/031_army_3.h"

/* 0x419430 */
uint32_t AM_FASTCALL LoadMissionStatsAndResetArmyTotals_419430(uint32_t arg_1)
{
    AM_TRACE(0x419430);
    struct Game *game = g_game;
    uint32_t group = g_leafEntryIndex;
    uint32_t selected;
    int32_t group_count;
    uint32_t value;
    int32_t army;

    if (game->net_role == 0) {
        struct AiDefaultRecord *record = g_4fe4c0_table[g_currentEntryIndex];
        struct AiDefaultSubRecord *sub = &record->sub_entries[g_subRecordIndex];
        struct Rec419430Entry *entries = (struct Rec419430Entry *)sub;

        selected = entries[group].field_0x010;
        group_count = sub->leaf_index_upper_bound;
    } else {
        selected = arg_1;
        group_count = 1;
    }

    if ((int32_t)group > 0) {
        value = g_6a6488_Get();
        game = g_game;
        if (game->mission_selected != 0)
            Stats_LoadMissionAsf(value, selected);
    }

    group = g_leafEntryIndex;
    if ((int32_t)group >= group_count)
        return 0;

    for (army = 0; army < 4; army++) {
        Army_ResetTotalsAndPlaceUnitRecords(army, (int32_t)g_leafEntryIndex);
        game = g_game;
        if (game->mission_selected != 0)
            Nop_423550();
    }
    return 1;
}

/* 0x4194f0 */
void AM_FASTCALL Army_ResetTotalsAndPlaceUnitRecords(int32_t army, int32_t group)
{
    AM_TRACE(0x4194f0);
    struct Army *a = &g_armies[army];
    struct ScenarioGroupArmy *sub = &g_4fdfac[group].armies[army];
    uint32_t ids[64];
    int32_t n, i;
    a->field_0x19c4 = 0;
    a->field_0x19c8 = 0;
    a->kills_by_kind5_attacker = 0;
    a->field_0x42c += (uint8_t)sub->extra_unit_counts[0];
    a->limit_level_state2 += (uint8_t)sub->extra_unit_counts[1];
    a->limit_level_state3 += (uint8_t)sub->extra_unit_counts[2];
    a->limit_level_state4 += (uint8_t)sub->extra_unit_counts[3];
    if ((int32_t)a->active <= 0)
        return;
    UnitRecords_PlaceAll(sub->records, sub->count, 0);
    n = Army_CollectEntryIdsAndCount_41b750((uint32_t)army, ids);
    for (i = 0; i < n; i++) {
        struct ArmyItem *item = ((struct ObjUntyped *)(ids[i]))->Army_GetRecordById();
        if (item->unit_slots[0] == NULL)
            Obj4490d0_SetField0xe0_ThenForward_ResetAndNewObj43b480s_41ace0((int32_t)item, item->field_0x0e0);
    }
}

/* 0x4195d0 */
void Armies_ClearObjHeadFields10To18_4195d0(void)
{
    int32_t army_idx;

    AM_TRACE(0x4195d0);
    for (army_idx = 0; army_idx < ARMY_COUNT; army_idx++) {
        struct Army *army = &g_armies[army_idx];
        if (army->active != 0U) {
            struct ArmyItem *it;
            int32_t i;
            struct Obj4490d0 *obj;

            for (it = army->items_begin; it < army->items_end; it++) {
                if ((int32_t)it->field_0x070 >= 2) {
                    ((struct ObjUntyped *)((int32_t)(intptr_t)it))->ObjHead_ClearFields10_12_14_18_449cf0();
                }
            }
            for (i = 0; i < (int8_t)army->deploy_count; i++) {
                struct Vehicle *veh = army->vehicles[i];
                if (veh->field_0x068 == 1U || veh->field_0x068 == 2U) {
                    ((struct ObjUntyped *)((int32_t)(intptr_t)veh))->ObjHead_ClearFields10_12_14_18_449cf0();
                }
            }
            obj = ((struct ObjUntyped *)(army_idx))->Army_GetObj4490d0();
            if (obj->field_0x004_low != 0U) {
                ((struct ObjUntyped *)((int32_t)(intptr_t)obj))->ObjHead_ClearFields10_12_14_18_449cf0();
            }
        }
    }
}

/* 0x419660 */
void Army_Items_Vehicles_Obj_419660(void)
{
    AM_TRACE(0x419660);

    for (int32_t i = 0; i < ARMY_COUNT; i++) {
        struct Army *army = &g_armies[i];
        if (army->active != 0) {
            for (struct ArmyItem *item = army->items_begin; item < army->items_end; item++) {
                ((struct ObjUntyped *)((int32_t)item))->Obj_UpdateScriptPadsOnCellChange_45b0b0();
            }
            for (int32_t j = 0; j < (int8_t)army->deploy_count; j++) {
                ((struct ObjUntyped *)((int32_t)army->vehicles[j]))->Obj_UpdateScriptPadsOnCellChange_45b0b0();
            }
            struct Obj4490d0 *obj = ((struct ObjUntyped *)(i))->Army_GetObj4490d0();
            ((struct ObjUntyped *)((int32_t)obj))->Obj_UpdateScriptPadsOnCellChange_45b0b0();
        }
    }
}

/* 0x4196e0 */
int32_t AM_FASTCALL UnitRecords_PlaceAll(void *records, int32_t count, int32_t restore)
{
    AM_TRACE(0x4196e0);
    struct MissionDeployment *entry = (struct MissionDeployment *)(records);
    int32_t found = 0;
    union {
        int16_t coordinates[2];
        uint32_t packed;
    } point;
    char sarge_text[100];
    char item_text[100];

    for (; count > 0; --count, ++entry) {
        if (entry->field_0x08 == NULL) {
            if (entry->object_id == 0)
                continue;
            entry->field_0x08 = ((struct ObjUntyped *)(entry->object_id))->ObjId_Lookup();
            point.coordinates[0] = (int16_t)entry->pos_x;
            point.coordinates[1] = (int16_t)entry->pos_y;
        } else {
            point.coordinates[0] = (int16_t)((entry->pos_x & 0xfff0) + 8);
            point.coordinates[1] = (int16_t)((entry->pos_y & 0xfff0) + 8);
        }

        uint32_t type = entry->field_0x00;
        uint16_t angle = entry->angle;
        int32_t named = 0;
        if ((type & 0x8000) == 0) {
            struct ArmyItem *item = (struct ArmyItem *)(entry->field_0x08);
            if (entry->skip_deploy != 0) {
                item->field_0x070 = 0;
                memcpy(item->position_bytes, &entry->stored_pos, sizeof entry->stored_pos);
                continue;
            }
            Obj4490d0_SetField0xe0_ThenForward_ResetAndNewObj43b480s_41ace0((int32_t)(uintptr_t)item, entry->field_0x12);
            ArmyItem_SetDword8aWord8e_41ad90(item, &point.packed, angle);
            if (restore != 0 && entry->link_object_id != 0) {
                named = (int32_t)(uintptr_t)((struct ObjUntyped *)(entry->link_object_id))->ObjId_Lookup();
                const char *description = (const char *)(uintptr_t)((struct ArmyItem *)(item))->FormatUnitString();
                lib_sprintf(item_text, s_4b2840, description);
            }
            if (entry->deployed != 0)
                DeployUnit_41ae60(item, angle, point.packed, 2, named);
        } else if ((type & 0x7fff) == 5) {
            struct Obj4490d0 *sarge = (struct Obj4490d0 *)(entry->field_0x08);
            if (found != 0) {
                ShowError(s_4b2d54);
                continue;
            }
            Obj_SetField2C8_448a70(sarge, &point.packed, angle);
            if (entry->skip_deploy != 0) {
                sarge->field_0x300 = entry->stored_pos;
                continue;
            }
            if (restore != 0 && entry->link_object_id != 0) {
                named = (int32_t)(uintptr_t)((struct ObjUntyped *)(entry->link_object_id))->ObjId_Lookup();
                const char *description = (const char *)(uintptr_t)((struct ArmyItem *)((struct ArmyItem *)sarge))->FormatUnitString();
                lib_sprintf(sarge_text, s_4b2840, description);
            }
            if (entry->deployed != 0)
                DeployUnit(sarge, point.coordinates, angle, named);
            if (restore != 0) {
                sarge->field_0x01c = entry->field_0x58;
                Obj4490d0_ScaleAndClamp_448720(sarge, 1);
            }
            found = 1;
        } else {
            struct Vehicle *unit = (struct Vehicle *)(entry->field_0x08);
            if (entry->skip_deploy != 0) {
                unit->field_0x068 = 3;
                unit->stored_pos = entry->stored_pos;
                continue;
            }
            ArmyItem_SetDword6cWord70_417330((struct ArmyItem *)unit, &point.packed, angle);
            if (entry->deployed != 0)
                DeployUnit_417010(unit, point.coordinates, angle);
            if (restore != 0)
                unit->field_0x01c = entry->field_0x58;
        }
    }
    return found;
}

/* 0x419910 */
void ObjUntyped::Army_CreateObjectsFromTable4fdfac(void)
{
    int32_t army = (int32_t)this;
    AM_TRACE(0x419910);

    for (int32_t group = 0; group < (int32_t)g_paraItemCount; group++) {
        struct ScenarioGroupArmy *sub = &g_4fdfac[group].armies[army];
        struct MissionDeployment *entry = (struct MissionDeployment *)sub->records;

        for (int32_t i = 0; i < (int32_t)sub->count; i++, entry++) {
            uint32_t flags = entry->field_0x00;
            uint32_t value;

            if ((flags & 0x8000u) != 0) {
                uint32_t key = flags & 0x7fffu;

                if (key == 5) {
                    struct Obj4490d0 *obj = ((struct ObjUntyped *)(army))->Army_GetObj4490d0();
                    ((struct ObjUntyped *)(army))->Army_InitSargeObject();
                    entry->field_0x08 = obj;
                    continue;
                }
                value = (uint32_t)Army_ClaimFreeItem((uint32_t)army, (int32_t)key);
            } else {
                value = (uint32_t)(uintptr_t)Army_FindItemAndSetField8a_41b7a0(army, (int32_t)flags);
            }

            Obj5c_SetStringTruncatedAtCtrl((int32_t)value, entry->mission_string);
            entry->field_0x08 = (void *)(uintptr_t)value;
        }
    }

    if (((struct ObjUntyped *)(army))->Army_GetObj4490d0()->field_0x000 == 0)
        ((struct ObjUntyped *)(army))->Army_InitSargeObject();
}

/* 0x4199e0 */
uint32_t Army_InitAllSlots_4199e0(void)
{
    AM_TRACE(0x4199e0);
    int32_t army;

    for (army = 0; army < ARMY_COUNT; army++) {
        struct ArmyBlock *slot = &g_4f7808_slots[army];
        int8_t sum_0x000[8] = {0};
        int8_t sum_0x008[6] = {0};
        int8_t sum_0x00e[4] = {0};
        int32_t total = 0;
        int32_t group_count;
        int32_t group;
        int32_t i;

        slot->in_use = 1;
        g_armies[army].active = 0;

        group_count = g_paraItemCount;
        for (group = 0; group < group_count; group++) {
            const struct ScenarioGroupArmy *sub = &g_4fdfac[group].armies[army];

            for (i = 0; i < 8; i++) {
                sum_0x000[i] = (int8_t)(sum_0x000[i] + sub->unit_counts[i]);
                total += sub->unit_counts[i];
            }
            for (i = 0; i < 6; i++) {
                sum_0x008[i] = (int8_t)(sum_0x008[i] + sub->group_byte_sum[i]);
                total += sub->unit_counts[i];
            }
            total += sub->count;
            sum_0x000[0] = (int8_t)(sum_0x000[0] + sub->extra_unit_counts[2]);
            sum_0x00e[2] = (int8_t)(sum_0x00e[2] + sub->extra_unit_counts[2]);
        }

        sum_0x00e[2] = (int8_t)(sum_0x00e[2] + (uint8_t)g_4fdfd0 + (uint8_t)g_4b2d10);
        sum_0x000[0] = (int8_t)(sum_0x000[0] + sum_0x00e[2]);

        for (i = 0; i < 8; i++)
            slot->obj_sums[i] = sum_0x000[i];
        for (i = 0; i < 6; i++)
            slot->field_0x00c[i] = sum_0x008[i];
        for (i = 0; i < 4; i++)
            slot->field_0x012[i] = sum_0x00e[i];

        if (total == 0) {
            for (i = 0; i < g_4e30e8_count; i++) {
                const struct MapObject *rec = &g_4e30ec_recs[i];

                if (rec->army_list_class == 6 &&
                    (((int32_t)rec->object_id >> 26) & 7) - 1 == army) {
                    total = 1;
                    break;
                }
            }
        }

        if (total > 0)
            g_armies[army].active = 1;

        if (g_armies[army].active != 0) {
            if (Army_InitFromSlot_419e90((uint32_t)army, (int32_t)(intptr_t)slot) == 0)
                return 1;
            ((struct ObjUntyped *)(army))->Army_CreateObjectsFromTable4fdfac();
        }
    }

    g_4b2d10 = 3;
    return 0;
}

/* 0x419ba0 */
void PlayState_RunFrameUpdate_419ba0(void)
{
    AM_TRACE(0x419ba0);
    Nop_40e680();
    if ((int32_t)g_6a5664 > 0) {
        int32_t left = (int32_t)g_6a5664 - (int32_t)g_game->frame_delta_ms;
        g_6a5664 = (uint32_t)left;
        if (left <= 0)
            g_6a5664 = 0;
    }
    GameState_IfSubState1Every0x4a_4295d0();
    ArmySub124_RunFrameUpdate_4479b0();
    Nop_40e680();
    Army_RunUpdateSequence();
    Nop_40e680();
    Army_UpdateAll_419c30();
    ObjE4Array67b498_UpdateActiveEntries();
    ObjectAnimation_UpdateFrames_40d9f0();
    List69a53c_ForEachNode();
    Army_Items_Vehicles_Obj_419660();
    Army_ForEachItemRunArmyItem4373c0();
    Nop_40e680();
}

/* 0x419c10 */
uint32_t Army_RunUpdatesAndAnimFrames_419c10(void)
{
    AM_TRACE(0x419c10);
    ArmySub124_RunFrameUpdate_4479b0();
    Army_RunUpdateSequence();
    Army_UpdateAll_419c30();
    ObjectAnimation_UpdateFrames_40d9f0();
    return 0;
}

/* 0x419c30 */
uint32_t Army_UpdateAll_419c30(void)
{
    uint32_t result = 0;
    int32_t army_index;

    AM_TRACE(0x419c30);
    for (army_index = 0; army_index < ARMY_COUNT; army_index++) {
        struct Army *army = &g_armies[army_index];
        int32_t count;
        int32_t i;

        result = army->active;
        if (result != 0) {
            count = (int8_t)army->deploy_count;
            for (i = 0; i < count; i++) {
                ((struct Vehicle *)(army->vehicles[i]))->Obj416430_UpdatePosition_4176f0();
            }
            Obj4490d0_StepMoveWithBlockedDirSearch_446c70(((struct ObjUntyped *)(army_index))->Army_GetObj4490d0(), 0);
            result = ((struct ObjUntyped *)(army_index))->Army_UpdateRec435220EntriesByKind_436e50();
        }
    }
    return result;
}

/* 0x419c90 */
uint32_t Army_ForEachItemRunArmyItem4373c0(void)
{
    AM_TRACE(0x419c90);
    int32_t i = 0;
    do {
        struct Army *army = &g_armies[i];
        if (army->active != 0) {
            struct ArmyItem *item = army->items_begin;
            if (item < army->items_end) {
                do {
                    if ((int32_t)item->field_0x070 >= 2) {
                        ((struct ArmyItem *)(item))->ArmyItem_4373c0();
                    }
                    item++;
                } while (item < army->items_end);
            }
        }
        i = ((struct ObjUntyped *)(i))->Army_FindNextOccupied_41ac60();
    } while (i < 4);
    return (uint32_t)i;
}

/* 0x419d00 */
void AM_FASTCALL Army_FreeAndClear(int32_t arg_1, int32_t arg_2)
{
    int32_t handle;
    struct Army *army;
    struct Obj4490d0 *obj;
    struct ArmyItem *it;
    int32_t i;

    AM_TRACE(0x419d00);
    handle = g_obj_4b4188->player_id_by_army[arg_1];
    if (handle != -1 && arg_2 != 0) {
        ((struct NetConnection *)(g_obj_4b4188))->RemovePlayer_427630(handle);
    }
    ((struct ObjUntyped *)(arg_1))->Obj691960_ClearEntriesForArmy();
    ((struct ObjUntyped *)(arg_1))->Rec4e30ec_ClearForKey_40e6a0();
    ((struct ObjUntyped *)((uint32_t)arg_1))->Army_FreePtrList120AndClear();

    army = &g_armies[arg_1];
    if (army->active != 0U) {
        if (arg_1 == 0) {
            g_69195c = 0U;
        }
        for (i = 0; i < (int8_t)army->deploy_count; i++) {
            struct ArmyItem *entry = army->items[i];
            if (entry != NULL) {
                if (arg_2 != 0) {
                    ((struct Obj4490d0 *)((struct Obj4490d0 *)entry))->Obj_PlaySoundIfField4Nonzero_40d500();
                }
                ((struct ObjUntyped *)((int32_t)(intptr_t)entry))->Obj_FreeOwnedBlocksAndSelf();
            }
        }
        obj = ((struct ObjUntyped *)(arg_1))->Army_GetObj4490d0();
        if (arg_2 != 0) {
            ((struct Obj4490d0 *)(obj))->Obj_PlaySoundIfField4Nonzero_40d500();
        }
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)obj))->Call_Obj_Free0x268And0x2c_ZeroShort1c_ThenGame_FreeString_449770();
        if (army->items_begin != NULL) {
            if (arg_2 != 0) {
                for (it = army->items_begin; it < army->items_end; it++) {
                    ((struct Obj4490d0 *)((struct Obj4490d0 *)it))->Obj_PlaySoundIfField4Nonzero_40d500();
                }
            }
            ((struct Army *)(army))->Army_ReleaseItems();
            lib_free(army->items_begin);
        }
        for (i = 0; i < 20; i++) {
            ((struct ObjUntyped *)((int32_t)(intptr_t)&army->objE4_entries[i]))->ArmyItem_FreeObjE4AtField68();
            ((struct ObjUntyped *)((int32_t)(intptr_t)&army->field_0xed4_entries[i]))->ArmyItem_FreeObjE4AtField68();
        }
        lib_free((void *)(uintptr_t)army->rec4e30ec_ptrs);
        memset(g_4f7808_block + (size_t)arg_1 * sizeof(struct Army), 0, sizeof(struct Army));
    }
}

/* 0x419e60 */
uint32_t Armies_FreeAndClearAll(void)
{
    AM_TRACE(0x419e60);
    int esi = 0;
    do {
        Army_FreeAndClear(esi, 0);
        esi++;
    } while (esi < 4);
    return 0;
}

/* 0x419e80 */
uint32_t ObjUntyped::Army_IncrementByteTable4f91a4_419e80(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x419e80);
    uint32_t eax = ((struct ObjUntyped *)(arg_1))->WeaponType_GetIndex_449980();
    g_4f91a4[eax] += 1;
    return eax;
}

/* 0x419e90 */
uint32_t AM_FASTCALL Army_InitFromSlot_419e90(uint32_t army_index, int32_t slot_addr)
{
    AM_TRACE(0x419e90);
    struct ArmyBlock *slot = (struct ArmyBlock *)(intptr_t)slot_addr;
    struct Army *army = (struct Army *)slot->army_record;
    int32_t total;
    int32_t i;

    memset(army, 0, 0x65d * sizeof(uint32_t));

    for (i = 0; i < 20; i++) {
        uint32_t local = 0;

        ArmyItem_AllocObjE4AtField68(&army->objE4_entries[i], army_index, (uint32_t)(uintptr_t)&local);
        local = 0;
        ArmyItem_AllocObjE4AtField68(&army->field_0xed4_entries[i], army_index, (uint32_t)(uintptr_t)&local);
    }

    for (i = 1; i < 5; i++) {
        uint32_t n = (uint32_t)(int32_t)slot->field_0x00c[i];

        while (n != 0) {
            Army_AddDeployUnit_416d40(army_index, i);
            n--;
        }
    }

    total = 0;
    for (i = 0; i < 8; i++)
        total += slot->obj_sums[i];
    army->item_count = (uint32_t)total;

    uint32_t size = (uint32_t)total * sizeof(struct ArmyItem);
    uint32_t alloc_size = size != 0 ? size : 1;
    struct ArmyItem *items = (struct ArmyItem *)(uintptr_t)lib_malloc(alloc_size);

    army->items_begin = items;
    army->items_end = (struct ArmyItem *)(uintptr_t)((uint32_t)(uintptr_t)items + size);
    if (items == NULL)
        return 0;

    memset(items, 0, alloc_size);

    for (i = 0; i < 8; i++) {
        int32_t count = slot->obj_sums[i];
        struct ArmyItem *next = items + count;

        army->slot_ptr[i] = items;
        army->slot_ptr[8 + i] = next;
        Army_Init_41acf0((int32_t)army_index, (uint32_t)i, (struct ArmyItem *)((int32_t)(intptr_t)items), count);
        if (i == 0)
            Army_AssignParaItemNames((int32_t)army_index, slot_addr, (int32_t)(intptr_t)army, count);
        items = next;
    }

    return 1;
}

/* 0x419ff0 */
void AM_FASTCALL Army_AssignParaItemNames(int32_t army_index, int32_t slot_addr, int32_t army_addr, int32_t count)
{
    AM_TRACE(0x419ff0);
    const struct ArmyBlock *slot = (const struct ArmyBlock *)(intptr_t)slot_addr;
    const struct Army *army = (const struct Army *)(intptr_t)army_addr;
    const struct ScenarioGroup *groups = g_4fdfac;
    int32_t group_count = g_paraItemCount;
    int32_t group = 0;
    int32_t left = 0;
    int32_t number;
    int32_t threshold;
    int32_t seen = 0;
    struct ArmyItem *item;
    char name[0x64];

    while (group < group_count) {
        left = groups[group].armies[army_index].extra_unit_counts[2];
        group++;
        if (left != 0)
            break;
    }
    number = 0;
    if (left == 0) {
        left = 99;
        group = 0;
    }

    threshold = slot->obj_sums[0] - slot->field_0x012[2];

    for (item = army->items_begin; item < army->items_end; item++) {
        count = (int32_t)((uint32_t)count - 1);
        if (count < 0)
            break;
        if (++seen <= threshold)
            continue;

        item->para_assigned = 1;
        item->field_0x0e0 = g_paraCount;
        number++;
        lib_sprintf(name, s_4b2d6c,
                    ((const char *const *)a_4b2d00)[((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_GetArray218Entry(army_index)],
                    group, number);
        Obj5c_SetStringTruncatedAtCtrl((int32_t)(intptr_t)item, name);

        left--;
        if (left == 0) {
            if (group != 0) {
                while (group < (int32_t)g_paraItemCount) {
                    left = groups[group].armies[army_index].extra_unit_counts[2];
                    group++;
                    number = 0;
                    if (left != 0)
                        break;
                }
            }
            if (left == 0) {
                group = 0;
                left = 99;
                number = 0;
            }
        }
    }
}

/* 0x41a150 */
uint32_t ObjUntyped::Obj4490d0_GetField2d0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x41a150);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(arg_1))->Army_GetObj4490d0();
    return (unsigned int)(obj->vehicle);
}

/* 0x41a160 */
struct Army * AM_FASTCALL Army_Get(int32_t index)
{
    AM_TRACE(0x41a160);
    return &g_armies[index];
}

/* 0x41a180 */
uint32_t fn_41a180(void)
{
    AM_TRACE(0x41a180);
    return 0;
}

/* 0x41a190 */
uint32_t AM_FASTCALL Army_SetDwordAt4f9194(int32_t a, int32_t b, uint32_t value)
{
    AM_TRACE(0x41a190);
    g_armies[a].field_0x1974_by_army[b] = value;
    return value;
}

/* 0x41a1b0 */
uint32_t Army_ClearHeadDwordsAt4f9194(void)
{
    AM_TRACE(0x41a1b0);
    struct Army *army = &g_armies[0];

    do {
        army->field_0x1974_by_army[0] = 0;
        army->field_0x1974_by_army[1] = 0;
        army->field_0x1974_by_army[2] = 0;
        army->field_0x1974_by_army[3] = 0;
        army++;
    } while ((int32_t)&army->field_0x1974_by_army[0] < (int32_t)a_4ff934);
    return (uint32_t)&army->field_0x1974_by_army[0];
}

/* 0x41a1e0 */
uint32_t AM_FASTCALL Army_GetDwordAt4f9194(int32_t a, int32_t b)
{
    AM_TRACE(0x41a1e0);
    return g_armies[a].field_0x1974_by_army[b];
}

/* 0x41a200 */
int32_t ObjUntyped::Army_SumItemField68WhereField70AtLeast2(void)
{
    int32_t index = (int32_t)this;
    int32_t sum = 0;
    struct ArmyItem *item;
    struct ArmyItem *end;

    AM_TRACE(0x41a200);

    item = g_armies[index].items_begin;
    end = g_armies[index].items_end;

    while (item < end) {
        if ((int32_t)item->field_0x070 >= 2) {
            sum += (int32_t)item->unit_count;
        }
        item++;
    }

    return sum;
}

/* 0x41a240 */
uint32_t ObjUntyped::PlayerTable4f91c4_GetField20(void)
{
    int32_t index = (int32_t)this;
    AM_TRACE(0x41a240);
    return g_armies[index].field_0x19c4;
}

/* 0x41a260 */
uint32_t ObjUntyped::PlayerTable4f91c4_GetField24(void)
{
    int32_t army_index = (int32_t)this;
    AM_TRACE(0x41a260);
    return g_armies[army_index].field_0x19c8;
}

/* 0x41a280 */
int32_t ObjUntyped::PlayerTable4f91c4_SumField20ExceptIndex(void)
{
    int32_t excluded_army = (int32_t)this;
    AM_TRACE(0x41a280);
    int32_t sum = 0;

    for (int32_t i = 0; i < ARMY_COUNT; i++) {
        if (i != excluded_army) {
            sum += (int32_t)g_armies[i].field_0x19c4;
        }
    }

    return sum;
}

/* 0x41a2b0 */
int32_t ObjUntyped::PlayerTable4f91c4_SumField24ExceptIndex(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x41a2b0);
    int32_t *edx = (int *)(&g_armies[0].field_0x19c8);
    int32_t esi = 0;
    int32_t eax = 0;

    while (1) {
        if (esi != arg_1) {
            eax += *edx;
        }
        edx += 0x67a;
        esi += 1;
        if ((int32_t)edx >= (int32_t)a_4ff988) {
            break;
        }
    }
    return eax;
}

/* 0x41a2e0 */
uint32_t ObjUntyped::PlayerTable4f91c4_GetField28(void)
{
    int32_t index = (int32_t)this;
    AM_TRACE(0x41a2e0);
    return g_armies[index].kills_by_kind5_attacker;
}

/* 0x41a300 */
int32_t ObjUntyped::Army4f91c4_SumFirst4Dwords(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x41a300);
    int32_t v1 = arg_1;
    int32_t v2 = v1 + v1 * 2;
    int32_t v3 = 0;
    v2 = v2 * 8;
    v2 = v2 - v1;
    struct Army *army = &g_armies[0];
    int32_t *v4 = (int *)(&army->field_0x19a4 + v1 * 0x19e8 / 4);
    int32_t v5 = 4;
    do {
        int32_t v6 = *v4;
        v4 = v4 + 1;
        v3 = v3 + v6;
        v5 = v5 - 1;
    } while (v5 != 0);
    return v3;
}

/* 0x41a330 */
int32_t ObjUntyped::Army_SumOtherSlotsTable4f91b4(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x41a330);
    int32_t total = 0;
    int32_t i = 0;

    do {
        if (i != arg_1) {
            int32_t idx = i;
            int32_t ecx = arg_1;
            int32_t edx;

            edx = ecx + (ecx << 1);
            edx = edx << 3;
            edx = edx - ecx;
            edx = edx + (edx << 3);
            edx = ecx + (edx << 2);
            edx = i + (edx << 1);
            total += *(int32_t *)((char *)&g_armies[0].field_0x1994 + edx * 4);
        }
        i++;
    } while (i < 4);

    return total;
}

/* 0x41a360 */
uint32_t AM_FASTCALL Army4f91c4_GetDwordArrayElement(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x41a360);
    return g_armies[arg_1].field_0x19b4_by_army[arg_2];
}

/* 0x41a380 */
uint32_t AM_FASTCALL Army4f91c4_IncrementDwordArrayElement(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x41a380);
    uint32_t count;

    count = g_armies[arg_1].field_0x19b4_by_army[arg_2] + 1;
    g_armies[arg_1].field_0x19b4_by_army[arg_2] = count;
    return count;
}

/* 0x41a3c0 */
uint32_t ObjUntyped::Army_GetField198c_41a3c0(void)
{
    int32_t index = (int32_t)this;
    AM_TRACE(0x41a3c0);
    return g_armies[index].field_0x198c;
}

static void write_mission_data(uint32_t stream, const void *data, uint32_t size)
{
    lib_fwrite((uint32_t)(uintptr_t)data, size, 1, stream);
}

static void copy_mission_string(char *dest, const char *src)
{
    if (src != NULL) {
        while ((*dest++ = *src++) != '\0') {
        }
    }
}

/* 0x41a3e0 */
uint32_t ObjUntyped::SaveMissionData(void)
{
    uint32_t stream = (uint32_t)this;
    AM_TRACE(0x41a3e0);
    struct Game *game = g_game;
    uint32_t mission_tag = 0x4e53494d;
    uint32_t player_tag = 0x59414c50;
    uint32_t deployment_tag = 0x594c5044;
    enum { MISSION_SIZE = 96, TEXT_SIZE = 100 };
    char mission_and_item_text[MISSION_SIZE + TEXT_SIZE];
    char commander_text[TEXT_SIZE];
    uint32_t size = MISSION_SIZE;

    if (game->net_role != 0)
        return (uint32_t)(uintptr_t)game;

    int32_t index = ((struct ObjUntyped *)(game->record_id))->Table4fe4c0_FindIndexById();
    const struct AiDefaultRecord *record = g_4fe4c0_table[index];
    index = Rec4fe4c0_FindSubIndexByWord(record, g_game->sub_record_id);
    const struct AiDefaultSubRecord *sub = &record->sub_entries[index];
    index = Rec4fe4c0Sub_FindIndexByKey(sub, g_game->key);
    const struct AiDefaultLeafRecord *leaf = &sub->leaf_entries[index];

    write_mission_data(stream, &mission_tag, 4);
    memset(mission_and_item_text, 0, MISSION_SIZE);
    copy_mission_string(mission_and_item_text, leaf->mission_text);
    copy_mission_string(&mission_and_item_text[64], leaf->mission_string);
    write_mission_data(stream, &size, 4);
    write_mission_data(stream, mission_and_item_text, MISSION_SIZE);

    for (int i = 0; i < ARMY_COUNT; ++i) {
        struct Army *army = &g_armies[i];
        uint32_t count = 0;
        size = 4;
        write_mission_data(stream, &player_tag, 4);
        write_mission_data(stream, &size, 4);
        write_mission_data(stream, &army->active, 4);
        if (army->active == 0)
            continue;

        for (int j = 0; j < 4; ++j) {
            int32_t value = (int8_t)army->limit_levels[j];
            write_mission_data(stream, &size, 4);
            write_mission_data(stream, &value, 4);
        }

        for (struct ArmyItem *item = army->items_begin; item < army->items_end; ++item)
            count += item->field_0x070 != 1;
        for (int j = 0; j < (int8_t)army->deploy_count; ++j)
            count += army->vehicles[j]->field_0x068 != 0;
        ++count;

        size = 4;
        write_mission_data(stream, &size, 4);
        write_mission_data(stream, &count, 4);
        size = count * sizeof(struct MissionDeployment);
        struct MissionDeployment *records = (struct MissionDeployment *)((void *)(uintptr_t)lib_malloc(size));
        memset(records, 0, size);
        write_mission_data(stream, &deployment_tag, 4);
        write_mission_data(stream, &size, 4);

        struct MissionDeployment *out = records;
        for (struct ArmyItem *item = army->items_begin; item < army->items_end; ++item) {
            if (item->field_0x070 == 1)
                continue;
            out->field_0x00 = ((item->unit_type >> 16) & 0x3f) - 1;
            out->pos_x = item->field_0x004_x;
            out->pos_y = item->position_y;
            out->angle = (uint8_t)item->field_0x008;
            out->deployed = 1;
            out->field_0x12 = (uint8_t)item->unit_count;
            out->object_id = item->unit_type;
            out->field_0x08 = NULL;
            out->field_0x58 = item->field_0x01c;
            out->stored_pos = ((struct ObjHead *)((struct ObjHead *)item))->ObjHead_44b0a0();
            out->skip_deploy = item->field_0x070 == 0;
            struct Vehicle *link = item->field_0x0ac_link;
            out->link_object_id = link != NULL ? link->packed_type_flags : 0;
            out->mission_string[0] = '\0';
            copy_mission_string(out->mission_string, item->unit_name);
            lib_sprintf(&mission_and_item_text[MISSION_SIZE], s_4b2840,
                        (const char *)(uintptr_t)((struct ArmyItem *)(item))->FormatUnitString());
            ++out;
        }

        for (int j = 0; j < (int8_t)army->deploy_count; ++j) {
            struct Vehicle *vehicle = army->vehicles[j];
            if (vehicle->field_0x068 == 0)
                continue;
            out->field_0x00 = (((vehicle->packed_type_flags >> 16) & 0x3f) - 1) | 0x8000;
            out->pos_x = vehicle->coordinates[0];
            out->pos_y = vehicle->coordinates[1];
            out->angle = (uint8_t)vehicle->angle;
            out->deployed = 1;
            out->object_id = vehicle->packed_type_flags;
            out->stored_pos = ((struct ObjHead *)((struct ObjHead *)vehicle))->ObjHead_44b0a0();
            out->field_0x08 = NULL;
            out->skip_deploy = vehicle->field_0x068 == 2 || vehicle->field_0x068 == 3;
            out->weapon_count = (uint8_t)vehicle->weapon->count;
            out->field_0x58 = vehicle->field_0x01c;
            out->mission_string[0] = '\0';
            copy_mission_string(out->mission_string, vehicle->mission_string);
            ++out;
        }

        struct Obj4490d0 *commander = &army->sarge_obj;
        out->field_0x00 = 0x8005;
        out->pos_x = commander->field_0x004_low;
        out->pos_y = commander->point_y;
        out->angle = (uint8_t)commander->next_node;
        out->object_id = commander->field_0x000;
        out->field_0x08 = NULL;
        out->field_0x58 = commander->field_0x01c;
        out->stored_pos = ((struct ObjHead *)((struct ObjHead *)commander))->ObjHead_44b0a0();
        struct Vehicle *link = commander->vehicle;
        out->link_object_id = link != NULL ? link->packed_type_flags : 0;
        out->deployed = commander->field_0x098 >= 1;
        out->mission_string[0] = '\0';
        copy_mission_string(out->mission_string, commander->mission_string);
        lib_sprintf(commander_text, s_4b2840,
                    (const char *)(uintptr_t)((struct ArmyItem *)((struct ArmyItem *)commander))->FormatUnitString());
        write_mission_data(stream, records, size);
        lib_free(records);
    }

    return ((struct ObjUntyped *)(stream))->Save_WriteFlaggedObjectRecords();
}

/* 0x41a970 */
uint32_t AM_FASTCALL Stats_LoadMissionAsf(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x41a970);
    char path[32];
    uint8_t mission_block[0x60];
    uint8_t loc_1c[12];
    uint8_t value[4];
    uint32_t len;
    uint32_t count = 0;
    int32_t army;
    uint32_t row;
    struct CrtFile *file;

    (void)arg_1;
    row = g_6a6488_Get();
    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b2d88))->DriveManager_ChdirDotThenPath();
    lib_sprintf(path, s_4b2d7c, g_playerNames[row], arg_2);
    file = (struct CrtFile *)(uintptr_t)lib_fopen((uint32_t)(uintptr_t)path,
                                                  (uint32_t)(uintptr_t)a_4abaf8);
    if (file == NULL)
        return 0;

    memset(mission_block, 0, sizeof mission_block);
    if (File_ScanToDword(file, 0x4e53494d  ) != 0) {
        len = sizeof mission_block;
        File_ReadClampedBlock((uint32_t)(uintptr_t)file, (uint32_t)(uintptr_t)mission_block, &len);
    }

    for (army = 0; army < 4; army++) {
        struct MissionDeployment *records;
        uint32_t size;

        if (File_FindChunk(file, 0x59414c50  ) != 0) {
            int32_t i;

            len = 4;
            File_ReadClampedBlock((uint32_t)(uintptr_t)file,
                                  (uint32_t)(uintptr_t)&g_armies[army].active, &len);
            if (g_armies[army].active == 0)
                continue;
            len = 4;
            for (i = 0; i < 4; i++) {
                File_ReadClampedBlock((uint32_t)(uintptr_t)file, (uint32_t)(uintptr_t)value, &len);
                g_armies[army].limit_levels[i] = value[0];
            }
            len = 4;
            File_ReadClampedBlock((uint32_t)(uintptr_t)file, (uint32_t)(uintptr_t)&count, &len);
        }

        size = count * sizeof(struct MissionDeployment);
        len = size;
        records = (struct MissionDeployment *)(uintptr_t)lib_malloc(size);
        memset(records, 0, size);
        if (File_FindChunk(file, 0x594c5044  ) != 0)
            File_ReadClampedBlock((uint32_t)(uintptr_t)file, (uint32_t)(uintptr_t)records, &len);
        UnitRecords_PlaceAll(records, (int32_t)count, 1);
        Records_ObjIdLookupSetField0xc_41ab30(records, (int32_t)count, army == 0 ? (uint32_t)(uintptr_t)loc_1c : 0);
        lib_free(records);
    }

    ((struct ObjUntyped *)((int32_t)(uintptr_t)file))->Object_LoadAsf();
    return lib_fclose((int32_t)(uintptr_t)file);
}

/* 0x41ab30 */
uint32_t AM_FASTCALL Records_ObjIdLookupSetField0xc_41ab30(void *arg_1, int32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x41ab30);
    struct MissionDeployment *item;
    struct Vehicle *vehicle;
    int32_t count;

    (void)arg_3;
    if (arg_2 > 0) {
        item = (struct MissionDeployment *)arg_1;
        count = arg_2;
        do {
            if (item->field_0x08 == NULL) {
                item->field_0x08 = ((struct ObjUntyped *)((int32_t)item->object_id))->ObjId_Lookup();
            }
            if ((item->field_0x00 & 0x8000) != 0 && (item->field_0x00 & 0x7fff) != 5) {
                vehicle = (struct Vehicle *)item->field_0x08;
                vehicle->weapon->count = (int16_t)(int8_t)item->weapon_count;
            }
            item++;
            count--;
        } while (count != 0);
    }

    return 0;
}

/* 0x41ab80 */
uint32_t Table4fe4c0_IsCurrentKeyAtIndexZero(void)
{
    AM_TRACE(0x41ab80);
    struct Game *game = g_game;
    int32_t res1 = ((struct ObjUntyped *)(game->record_id))->Table4fe4c0_FindIndexById();
    const struct AiDefaultRecord *rec = g_4fe4c0_table[res1];
    int32_t res2 = Rec4fe4c0_FindSubIndexByWord(rec, game->sub_record_id);
    const struct AiDefaultSubRecord *sub = &rec->sub_entries[res2];
    int32_t res3 = Rec4fe4c0Sub_FindIndexByKey(sub, game->key);
    return (uint32_t)(res3 == 0);
}

/* 0x41abd0 */
int32_t ObjUntyped::Army_FindNextWithFirstDwordSet(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x41abd0);
    int32_t index = arg_1 + 1;
    while (index < 4) {
        if (g_armies[index].active != 0) {
            return index;
        }
        index++;
    }
    return index;
}

/* 0x41ac10 */
uint32_t ObjUntyped::Army_IsOccupied_41ac10(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x41ac10);
    if (arg_1 != -1) {
        if (g_game->net_role == 0) {
            return 1;
        }
        int32_t result = ((struct NetConnection *)(g_obj_4b4188))->NetConnection_GetSlotStatus_427410(arg_1);
        if (arg_1 == 0) {
            return 1;
        }
        if (result != 1 && g_game->net_role == 1) {
            return 1;
        }
    }
    return 0;
}

/* 0x41ac60 */
int32_t ObjUntyped::Army_FindNextOccupied_41ac60(void)
{
    int32_t army = (int32_t)this;
    AM_TRACE(0x41ac60);
    int32_t i;
    for (i = army + 1; i < ARMY_COUNT; i++)
        if (g_armies[i].active != 0 && ((struct ObjUntyped *)(i))->Army_IsOccupied_41ac10() != 0)
            break;
    return i;
}

/* 0x41acb0 */
uint32_t Units_InitSprites(void)
{
    AM_TRACE(0x41acb0);
    if (g_4fe120 == 0) {
        uint32_t result = Units_LoadSprites();
        if (result != 0) {
            return 1;
        }
        g_4fe120 = 1;
    }
    return 0;
}

/* 0x41ace0 */
uint32_t AM_FASTCALL Obj4490d0_SetField0xe0_ThenForward_ResetAndNewObj43b480s_41ace0(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x41ace0);
    ((struct NetConnection *)arg_1)->field_0x0e0 = arg_2;
    return Obj4490d0_ResetAndNewObj43b480s_41be40((struct Obj4490d0 *)(arg_1), arg_2);
}

/* 0x41acf0 */
void AM_FASTCALL Army_Init_41acf0(int32_t army_index, uint32_t context, struct ArmyItem *items, int32_t count)
{
    AM_TRACE(0x41acf0);

    struct Army *army = Army_Get(army_index);
    if (army->cell_buffer == NULL && g_armies[army_index].active != 0) {
        uint32_t size = g_4e2fa0 * (uint32_t)g_4e2f9c;
        void *buf = (void *)(uintptr_t)lib_malloc(size);
        army->cell_buffer = buf;
        if (buf != NULL) {
            memset(buf, 0, size);
        }
    }

    if (count > 0) {
        for (int32_t i = 0; i < count; i++) {
            items[i].slot_number = (uint32_t)(i + 1);
            ArmyItem_Reset_41bd90((uint32_t)army_index, context, (int32_t)(uintptr_t)&items[i]);
        }
    }
}

/* 0x41ad90 */
uint32_t AM_FASTCALL ArmyItem_SetDword8aWord8e_41ad90(struct ArmyItem *arg_1, uint32_t *arg_2, uint16_t arg_3)
{
    AM_TRACE(0x41ad90);
    uint32_t value = *arg_2;
    arg_1->field_0x08a_dword = value;
    arg_1->field_0x08e = arg_3;
    return value;
}

/* 0x41adb0 */
uint32_t ObjUntyped::Map_FindCell_Callback_NoChainHit_41adb0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x41adb0);
    uint32_t esi;
    esi = arg_1;
    uint32_t eax;
    eax = ((struct ObjUntyped *)(arg_1))->Map_IsCellAtLeast0fOrVehicleBlocked();
    if (eax == 0) {
        goto	loc_41adc2;
    }
    eax = 0;
    goto	loc_41adc1;

loc_41adc2:
    uint32_t pt;
    pt = ((struct ObjUntyped *)(arg_1))->Grid_CellIndexToCenterXY();
    eax = ((struct ObjUntyped *)((uint32_t)(uintptr_t)&pt))->Grid_ChainHitsAtPoint_42fce0();
    eax = ~eax;
    eax = eax & esi;
loc_41adc1:
    return eax;
}

/* 0x41adf0 */
uint32_t ObjUntyped::Map_CellOrZeroIfBlockedOrKind3HitAt_41adf0(void)
{
    uint32_t self_ = (uint32_t)this;
    AM_TRACE(0x41adf0);

    uint16_t point[2];
    struct Node42fca0 *node;

    if (((struct ObjUntyped *)(self_))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0) {
        return 0;
    }

    point[0] = (uint16_t)((self_ % g_4e368c) << 4);
    point[1] = (uint16_t)((self_ / g_4e368c) << 4);

    node = (struct Node42fca0 *)(uintptr_t)((struct ObjUntyped *)((int16_t *)point))->Grid_CollectHitsAtPoint();
    if (node == NULL) {
        return self_;
    }

    do {
        uint32_t type = ((uint32_t)node->object_id >> 22) & 0xf;
        if (type == 3) {
            return 0;
        }
        node = node->next;
    } while (node != NULL);

    return self_;
}

/* 0x41ae60 */
uint32_t AM_FASTCALL DeployUnit_41ae60(struct ArmyItem *item, int16_t arg2, uint32_t position, uint32_t arg4, int32_t arg5)
{
    AM_TRACE(0x41ae60);
    int32_t x = (int16_t)position;
    int32_t y = (int16_t)(position >> 16);
    uint32_t cell = (y >> 4) * g_4e368c + (x >> 4);

    if (OBJID_ARMY_PLUS1(item->unit_type) != 1 && g_game->net_role == 0)
        item->pending_count = 1;

    if (((struct ObjUntyped *)(cell))->Map_CellOrZeroIfBlockedOrKind3HitAt_41adf0() == 0 && arg5 == 0) {
        ((struct ArmyItem *)(item))->FormatUnitString();
        Nop_423710();
        cell = Map_FindFirstCellInExpandingSquareRings((uintptr_t)item, cell, 100, am_fnaddr_of(&ObjUntyped::Map_CellOrZeroIfBlockedOrKind3HitAt_41adf0));
        if (cell == 0)
            return 0;
        uint32_t width = g_4e368c;
        position = (uint16_t)((cell % width) << 4) | ((uint32_t)(uint16_t)((cell / width) << 4) << 16);
    }

    item->field_0x070 = 3;
    ArmyItem_41aff0(item, arg2, position);
    Obj_SetPosNotifyCell_44b080((uintptr_t)item, (uintptr_t)&position);
    Node691968_CreateForOwner(OBJID_ARMY_PLUS1(item->unit_type) - 1, 1, (struct Node691968Owner *)item, 0x08000000);

    item->field_0x0f0_path.unit_id = item->unit_type;
    uint32_t path_default = g_4e3aa4;
    Obj4377c0_ResetOrGetWaypoint_4377c0(&item->field_0x0f0_path, 0, path_default, path_default, 0);
    ArmyItem_StorePos94AndCell98_41b990((intptr_t)item, 1, position, 0, 1, arg4, arg4, (uint32_t)-2, 0);
    item->field_0x09c_value = 1;

    uint32_t result = g_69195c;
    if (result == 0) {
        result = OBJID_ARMY_PLUS1(item->unit_type) - 1;
        if (result == 0) {
            result = item->pending_count;
            if (result == 0)
                g_69195c = (uintptr_t)item;
        }
    }

    if (arg5 != 0)
        return ArmyItem_41d800(item, (struct ArmyItem *)(intptr_t)arg5);
    return result;
}

/* 0x41aff0 */
uint32_t AM_FASTCALL ArmyItem_41aff0(struct ArmyItem *arg_1, uint32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x41aff0);

    struct ArmyItem * esi;
    esi = arg_1;
    int32_t count;
    count = esi->last_used_index;
    struct Trooper ** ebx;
    ebx = (struct Trooper **)&esi->unit_slots;
    struct Trooper ** ebp;
    ebp = (struct Trooper **)&esi->unit_slots;
    int32_t edi;
    edi = 0;

    if (count < 0) {
        goto	end_loop;
    }

    do {
        uint32_t ret_41bb80;
        ret_41bb80 = ((struct ArmyItem *)(esi))->ArmyItem_41bb80(arg_3);
        Obj43b480_InitSpriteAtPointWithDir_43b550(*ebx, arg_2, ret_41bb80);

        ebx++;
        ebp++;
        edi++;
    } while (edi <= count);

end_loop:
    Obj_RecordSightingByArmy((struct Obj4490d0 *)esi, (struct SightedObject *)(esi));

    return 0;
}

/* 0x41b050 */
void AM_FASTCALL DeployUnitAndSendMsg_41b050(struct ArmyItem *arg_1, uint32_t *arg_2, uint32_t arg_3, uint32_t arg_4)
{
    AM_TRACE(0x41b050);

    uint32_t position = *arg_2;

    DeployUnit_41ae60(arg_1, (int16_t)arg_3, position, arg_4, 0);

    ((struct ArmyItem *)(arg_1))->Net_SendMsgType0xc();
}

/* 0x41b080 */
uint32_t Armies_ResetState_41b080(void)
{
    struct Army *army;
    struct Obj4490d0 *obj;
    struct ArmyItem *item;
    struct ArmyItem *squad;
    uint32_t index;
    int32_t squad_count;
    int32_t i;

    AM_TRACE(0x41b080);
    g_4fe158 = 0;

    index = 0;
    do {
        if (g_armies[index].active != 0) {
            army = Army_Get(index);
            obj = ((struct ObjUntyped *)(index))->Army_GetObj4490d0();
            obj->field_0x304 = 0;
            obj->target_pos = g_4e3aa4;
            obj->field_0x2d4 = -2;

            item = army->items_begin;
            while (item < army->items_end) {
                item->field_0x2b0 = 0;
                item->source_item_id = 0;
                item->arrived_at_target_cell = 0;
                item->field_0x2b4 = 0;
                item->field_0x0ec = item->position;
                item->deploy_time_ms = 0;
                item->field_0x0e4 = 0;
                item->deadline_tick_ms = 0;
                item->event_arg = -2;
                item++;
            }

            squad_count = (int8_t)army->deploy_count;
            if (squad_count > 0) {
                i = 0;
                do {
                    squad = army->items[i];
                    i++;
                    squad->field_0x0e4 = g_4e3aa4;
                    squad->field_0x108 = 0;
                    squad->field_0x100 = -2;
                    squad->field_0x0f4 = 2;
                    squad->field_0x0f8 = 2;
                } while (i < squad_count);
            }
        }
        index++;
    } while ((uintptr_t)&g_armies[index].active < (uintptr_t)a_4ff950);

    g_armyUpdateTimeMs = 0;
    return (uint32_t)(uintptr_t)a_4ff950;
}

/* 0x41b1a0 */
uint32_t AM_FASTCALL Army_DispatchToItems_41b1a0(struct ArmyItem *item, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    AM_TRACE(0x41b1a0);
    uint32_t eax;
    uint32_t snd;
    struct Army *army;
    struct ArmyItem *cur;

    army = Army_Get((int32_t)((item->unit_type >> 0x1a) & 7) - 1);

    snd = 9;
    if ((uint16_t)a3 != 0 && Point16_AreEqual(item->position, a3) == 0) {
        snd = 10;
    }
    ((struct ObjUntyped *)((int32_t)snd))->Audio_StartMappedSoundForCode();

    if (g_game->net_role != 0 || g_game->boot_camp_active != 0) {
        return ArmyItem_StorePos94Cell98ByEdxSelector_41b270((struct Obj4490d0 *)item, (int32_t)a2, a3,
                         (struct Obj4490d0 *)(uintptr_t)a4, a5);
    }

    eax = (uint32_t)army->items_end;
    if ((uint32_t)army->items_begin >= (uint32_t)army->items_end) {
        return eax;
    }

    cur = army->items_begin;
    do {
        eax = (eax & 0xffffff00u) | cur->pending_count;
        if (cur->pending_count == 0) {
            eax = cur->field_0x070;
            if (eax != 0 && eax != 6 && eax != 1) {
                eax = ArmyItem_StorePos94Cell98ByEdxSelector_41b270((struct Obj4490d0 *)cur, (int32_t)a2, a3,
                                (struct Obj4490d0 *)(uintptr_t)a4, a5);
            }
        }
        cur++;
    } while ((uint32_t)cur < (uint32_t)army->items_end);

    return eax;
}

/* 0x41b270 */
uint32_t AM_FASTCALL ArmyItem_StorePos94Cell98ByEdxSelector_41b270(struct Obj4490d0 *a1, int32_t a2, uint32_t a3, struct Obj4490d0 *a4, uint32_t a5)
{
    AM_TRACE(0x41b270);
    struct Obj4490d0 *esi;
    uint32_t ebx;
    uint32_t result;

    if (a1 == NULL) {
        return 0;
    }

    if (a1->field_0x070 == 0 || a1->field_0x070 == 6 || a1->field_0x070 < 2) {
        return (uint32_t)a1->field_0x070;
    }

    if (a2 == 3) {
        esi = ((struct ObjUntyped *)((int32_t)(((a1->field_0x000 >> 0x1a) & 7) - 1)))->Army_GetObj4490d0();
        ebx = g_4e3aa4;
    } else {
        esi = a4;
        ebx = a3;
    }

    if (esi != NULL && ((struct ObjUntyped *)(esi->field_0x00c))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0 && ((esi->field_0x000 >> 0x16) & 0xf) != 6) {
        ebx = esi->field_0x004;
    }

    result = (a2 == 2) ? 3 : 2;

    return ArmyItem_StorePos94AndCell98_41b990((int32_t)(intptr_t)a1, a2, ebx, (int32_t)(intptr_t)esi, 1, result, result,
                     0xfffffffeu, 0);
}

/* 0x41b310 */
void Army_RunUpdateSequence(void)
{
    AM_TRACE(0x41b310);
    g_armyUpdateTimeMs = (uint32_t)g_game->time_ms_a;
    if (g_game->sub_state != 2)
        Armies_RefreshItemTargets_41c840();
    Nop_41d340();
    Armies_SetItemsField70_41bf60();
    Armies_ExpireItemsField2bc_41c230();
    Army_ProcessItems();
    ArmyItem_ResetAndUnlink_41c980();
    Armies_RecordSightings_41cdc0();
    Nop_41d340();
}

/* 0x41b350 */
uint32_t ArmyItem::ArmyItem_Dispatch_41b350(void)
{
    struct ArmyItem * self = this;
    AM_TRACE(0x41b350);

    struct Army *army;
    struct ArmyItem *item;
    struct ArmyItem *items_begin;
    struct ArmyItem *items_end;
    uint32_t pos;

    self->field_0x070 = 0;

    pos = (uint32_t)self->position;
    self->position_bytes[0] = (uint8_t)pos;
    self->position_bytes[1] = (uint8_t)(pos >> 8);
    self->position_bytes[2] = (uint8_t)(pos >> 16);
    self->position_bytes[3] = (uint8_t)(pos >> 24);

    Obj_SetPosNotifyCell_44b080((uint32_t)self, (uint32_t)&g_4e3aa4);
    ((struct SightedObject *)((struct SightedObject *)self))->Obj_Dispatch44f080_Type3();

    self->follow_target = 0;

    if ((uint32_t)self != g_69195c) {
        return g_69195c;
    }

    g_69195c = 0;

    army = Army_Get((int32_t)(((uint32_t)self->unit_type >> 26) & 7) - 1);
    items_begin = army->items_begin;
    items_end = army->items_end;

    if (items_begin < items_end) {
        item = items_begin;
        for (;;) {
            if ((int32_t)item->field_0x070 >= 2 && item->pending_count == 0) {
                g_69195c = (uint32_t)item;
                break;
            }
            item++;
            if (item >= items_end) {
                break;
            }
        }
    }

    return (uint32_t)items_end;
}

/* 0x41b3d0 */
uint32_t ArmyItem::ArmyItem_41b3d0(void)
{
    struct ArmyItem * self = this;
    AM_TRACE(0x41b3d0);

    int32_t prev_2c = self->link_object;
    self->field_0x070 = 1;
    self->follow_target = 0;

    if (prev_2c != 0) {
        Nop_41d340();
        ((struct ObjUntyped *)((void *)self->link_object))->Obj_Unlink_423540();
        self->link_object = 0;
        Nop_41d340();
    }

    for (int32_t i = 0; i <= self->last_used_index; i++) {
        ((struct Trooper *)((int32_t)self->unit_slots[i]))->ArmyItem_FreeObj4395b0Member();
    }

    return Obj_SetPosNotifyCell_44b080((uint32_t)self, (uint32_t)&g_4e3aa4);
}

/* 0x41b440 */
void Army::Army_ReleaseItems(void)
{
    struct Army * army = this;
    AM_TRACE(0x41b440);
    if (army->cell_buffer != NULL) {
        lib_free(army->cell_buffer);
        army->cell_buffer = NULL;
    }
    for (struct ArmyItem *it = army->items_begin; it < army->items_end; it++)
        ((struct ArmyItem *)(it))->Item_Release_41bec0();
}

/* 0x41b480 */
void Table4fdfd8_ReleaseAllAndAnimSeqs(void)
{
    AM_TRACE(0x41b480);
    if (g_4fe120 == 0)
        return;
    for (int group = 0; group < 8; group++) {
        for (int k = 0; k < 10; k++) {
            ((struct CSpriteCatalog *)(g_4fdfd8_table[group * 10 + k]))->SpriteCatalog_Release();
            g_4fdfd8_table[group * 10 + k] = NULL;
        }
        if (g_4b5920_table[group] != NULL)
            ((struct ObjE4SeqTable *)(g_4b5920_table[group]))->AnimSeq_DeleteAll();
    }
    g_4fe120 = 0;
}

/* 0x41b4e0 */
uint32_t fn_41b4e0(void)
{
    AM_TRACE(0x41b4e0);
    return 0;
}

/* 0x41b4f0 */
uint32_t fn_41b4f0(void)
{
    AM_TRACE(0x41b4f0);
    return 0;
}

/* 0x41b500 */
uint32_t Army_FindNextWithFirstDwordSetLoop_41b500(void)
{
    AM_TRACE(0x41b500);
    int32_t esi = 0;
    do {
        struct Army *army = Army_Get(esi);
        uint32_t items_begin = (uint32_t)army->items_begin;
        uint32_t items_end = (uint32_t)army->items_end;
        while (items_begin >= items_end) {
            items_begin += 0x2c4;
        }
        esi = ((struct ObjUntyped *)(esi))->Army_FindNextWithFirstDwordSet();
    } while (esi < 4);
    return 0;
}

/* 0x41b530 */
int32_t ObjUntyped::fn_41b530(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x41b530);
    struct ArmyItem *self = (struct ArmyItem *)arg_1;
    return self->last_used_index + 1;
}

/* 0x41b540 */
int32_t ArmyItem::Obj_MaxOf427b50OverSlotsB4(void)
{
    struct ArmyItem * item = this;
    AM_TRACE(0x41b540);
    int32_t best = 0;
    for (int32_t i = 0; i <= item->last_used_index; i++) {
        int32_t v = (int32_t)((struct ObjUntyped *)(item->unit_slots[i]))->Obj_Kind2SlotsMaxOrTable50504eShort_427b50();
        if (v > best)
            best = v;
    }
    return best;
}

/* 0x41b590 */
struct Trooper * AM_FASTCALL ArmyItem_FindNearestSlotToPoint(struct ArmyItem *item, void *p)
{
    AM_TRACE(0x41b590);
    struct Trooper *best = NULL;
    int32_t best_d = 1000000;
    for (int32_t i = 0; i <= item->last_used_index; i++) {
        struct Trooper *o = item->unit_slots[i];
        if (o->hit_points > 0) {
            int32_t d = Math_ApproxDistanceShortPoints(p, o->position);
            if (d < best_d) {
                best_d = d;
                best = o;
            }
        }
    }
    return best;
}

/* 0x41b610 */
uint32_t AM_FASTCALL fn_41b610(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x41b610);

    struct ArmyItem *army = (struct ArmyItem *)arg_1;

    if (army == NULL) {
        return 0;
    }

    int32_t last = army->last_used_index;
    if (last < 0) {
        return 0;
    }

    for (int32_t i = 0; i <= last; i++) {
        struct Trooper *unit = army->unit_slots[i];
        if ((((uint32_t)unit->object_id) & 7) != arg_2) {
            continue;
        }
        int16_t hp = (int16_t)unit->hit_points;
        if (hp == 0) {
            return 0;
        }
        int16_t max_hp = unit->max_hit_points;
        if (hp <= (int16_t)(max_hp >> 2)) {
            return 1;
        }
        return (uint32_t)(hp > (int16_t)(max_hp >> 1)) + 2;
    }

    return 0;
}

/* 0x41b690 */
struct ArmyItem * ObjUntyped::Army_GetRecordById(void)
{
    uint32_t id = (uint32_t)this;
    int32_t army_index;
    struct Army *army;
    struct ArmyItem *item;
    uint32_t item_no;

    AM_TRACE(0x41b690);

    army_index = (int32_t)(((int32_t)id >> 0x1a) & 7) - 1;
    if (g_armies[army_index].active == 0) {
        return NULL;
    }

    army = Army_Get(army_index);
    if (army->items_begin == NULL) {
        return NULL;
    }

    item_no = id & 0xffff;
    item = army->items_begin + ((int32_t)item_no - 1);
    if ((item->unit_type & 0xffff) == item_no) {
        return item;
    }
    return NULL;
}

/* 0x41b700 */
int32_t AM_FASTCALL Army_CollectItemIds_41b700(uint32_t arg_1, int32_t arg_2, void *arg_3)
{
    struct Army *army;
    struct ArmyItem *cur;
    uint32_t *out;
    int32_t count;

    AM_TRACE(0x41b700);
    army = Army_Get(arg_1);
    out = (uint32_t *)arg_3;
    count = 0;
    cur = army->slot_ptr[arg_2];
    if (cur >= army->slot_ptr[arg_2 + 8]) {
        return count;
    }
    do {
        if (cur->field_0x070 == 1 && cur->para_assigned == 0) {
            *out = cur->unit_type;
            out++;
            count++;
        }
        cur++;
    } while (cur < army->slot_ptr[arg_2 + 8]);
    return count;
}

/* 0x41b750 */
int32_t AM_FASTCALL Army_CollectEntryIdsAndCount_41b750(uint32_t arg_1, void *arg_2)
{
    AM_TRACE(0x41b750);

    struct Army *army = Army_Get(arg_1);
    struct ArmyItem *cur = (struct ArmyItem *)army->items_capacity_end;
    struct ArmyItem *end = (struct ArmyItem *)(uintptr_t)army->field_0x02c;
    int32_t count = 0;
    uint32_t **out = (uint32_t **)arg_2;

    while (cur < end) {
        if (cur->field_0x070 == 1 && cur->para_assigned != 0) {
            uint32_t val = cur->unit_type;
            count++;
            *out = (uint32_t *)val;
            out++;
        }
        cur++;
    }

    return count;
}

/* 0x41b7a0 */
struct ArmyItem * AM_FASTCALL Army_FindItemAndSetField8a_41b7a0(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x41b7a0);
    struct Army *army = Army_Get(arg_1);
    struct ArmyItem *item = army->slot_ptr[arg_2];
    struct ArmyItem *end = army->slot_ptr[arg_2 + 8];

    if (item >= end) {
        return NULL;
    }
    while (item < end) {
        if (item->field_0x070 == 1 && item->para_assigned == 0 && item->deploy_position_x == 0) {
            item->deploy_position_x = 1;
            return item;
        }
        item++;
    }
    return NULL;
}

/* 0x41b800 */
uint32_t ObjUntyped::Army_FindFirstItem_41b800(void)
{
    uint32_t arg_1 = (uint32_t)this;
    struct Army *army;
    struct ArmyItem *item;
    struct ArmyItem *end;

    AM_TRACE(0x41b800);
    army = Army_Get(arg_1);
    item = army->items_capacity_end;
    end = (struct ArmyItem *)(uintptr_t)army->field_0x02c;

    while (item < end) {
        if (item->field_0x070 == 1 && item->para_assigned != 0)
            return (uint32_t)(uintptr_t)item;
        item++;
    }

    return 0;
}

/* 0x41b840 */
int32_t AM_FASTCALL Army_GetEntryCountByIndex_41b840(uint32_t arg_1, int32_t arg_2)
{
    struct Army *army;
    uint32_t *words;
    int32_t diff;

    AM_TRACE(0x41b840);
    army = Army_Get(arg_1);
    if (arg_2 == 0) {
        return army->item_count;
    }
    words = (uint32_t *)(void *)army;
    diff = (int32_t)(words[arg_2 + 11] - words[arg_2 + 3]);
    return diff / 708;
}

/* 0x41b880 */
uint32_t ObjUntyped::ArmyRecords_FindNextEligibleWrapping(void)
{
    uint32_t arg_1 = (uint32_t)this;
    struct ArmyItem *current = (struct ArmyItem *)(uintptr_t)arg_1;
    struct Army *army;
    struct ArmyItem *p;

    AM_TRACE(0x41b880);
    army = Army_Get(0);
    for (p = army->items_begin; p < army->items_end; p++) {
        if (p > current && (int32_t)p->field_0x070 >= 2 && p->pending_count == 0)
            return (uint32_t)(uintptr_t)p;
    }
    for (p = army->items_begin; p < army->items_end; p++) {
        if ((int32_t)p->field_0x070 >= 2 && p->pending_count == 0)
            return (uint32_t)(uintptr_t)p;
    }
    return 0;
}

/* 0x41b8e0 */
int32_t ObjUntyped::Army_FindNextKind345ItemAtTimeA_41b8e0(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x41b8e0);
    struct ArmyItem *this_ptr = (struct ArmyItem *)arg_1;
    int32_t limit;
    int32_t index = 0;

    for (;;) {
        limit = 1;
        if (this_ptr != NULL) {
            limit = (((int32_t)this_ptr->unit_type >> 26) & 7) - 1;
        }

        for (;;) {
            if (index != 0 && index >= limit) {
                struct Army *army = Army_Get(index);

                if (index != limit) {
                    struct Obj4490d0 *obj = ((struct ObjUntyped *)(index))->Army_GetObj4490d0();
                    if ((uint32_t)(uintptr_t)obj <= (uint32_t)(uintptr_t)this_ptr &&
                        obj->field_0x034 == (int32_t)g_game->time_ms_a) {
                        return (int32_t)(uint32_t)(uintptr_t)obj;
                    }
                    limit = index;
                } else {
                    struct ArmyItem *item = army->items_begin;
                    struct ArmyItem *end = army->items_end;

                    while ((uint32_t)(uintptr_t)item < (uint32_t)(uintptr_t)end) {
                        if ((uint32_t)(uintptr_t)item > (uint32_t)(uintptr_t)this_ptr &&
                            (item->field_0x070 == 3 || item->field_0x070 == 4 ||
                             item->field_0x070 == 5) &&
                            item->time_ms == (int32_t)g_game->time_ms_a) {
                            return (int32_t)(uint32_t)(uintptr_t)item;
                        }
                        item++;
                    }
                }
            }

            index = ((struct ObjUntyped *)(index))->Army_FindNextWithFirstDwordSet();
            if (index >= 4) {
                break;
            }
        }

        if (this_ptr == NULL) {
            return 0;
        }
        this_ptr = NULL;
        index = 0;
    }
}
