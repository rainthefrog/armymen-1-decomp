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

/* 0x419430 */
uint32_t AM_FASTCALL Mission_RestoreAndPlaceArmies(uint32_t save_number)
{
    struct Game *game = g_game;
    uint32_t group_index = g_entryIndex;
    uint32_t selected_save_number;
    int32_t group_limit;
    uint32_t player_index;
    int32_t army_index;

    if (game->network_role == 0) {
        struct AiDefaultRecord *record = g_campaignRecords[g_campaignIndex];
        struct AiDefaultSubRecord *sub = &record->scenarios[g_subrecordIndex];
        struct MissionSaveEntry *entries = (struct MissionSaveEntry *)sub;

        selected_save_number = entries[group_index].save_number;
        group_limit = sub->mission_count;
    } else {
        selected_save_number = save_number;
        group_limit = 1;
    }

    if ((int32_t)group_index > 0) {
        player_index = Player_GetSelectedIndex();
        game = g_game;
        if (game->mission_selected != 0)
            Mission_LoadSave(player_index, selected_save_number);
    }

    group_index = g_entryIndex;
    if ((int32_t)group_index >= group_limit)
        return 0;

    for (army_index = 0; army_index < ARMY_COUNT; army_index++) {
        Army_ApplyScenarioDeployments(army_index, (int32_t)g_entryIndex);
        game = g_game;
        if (game->mission_selected != 0)
            ArmyItem_Nop();
    }
    return 1;
}

/* 0x4194f0 */
void AM_FASTCALL Army_ApplyScenarioDeployments(int32_t army_index, int32_t group_index)
{
    struct Army *a = &g_armies[army_index];
    struct ScenarioArmy *sub = &g_scenarioGroups[group_index].armies[army_index];
    uint32_t item_ids[64];
    int32_t n, i;
    a->first_stat_total = 0;
    a->second_stat_total = 0;
    a->trooper_kills = 0;
    a->first_limit_level += (uint8_t)sub->extra_counts[0];
    a->strike_count += (uint8_t)sub->extra_counts[1];
    a->paradrop_count += (uint8_t)sub->extra_counts[2];
    a->recon_count += (uint8_t)sub->extra_counts[3];
    if ((int32_t)a->active <= 0)
        return;
    Deployment_PlaceRecords(sub->deployments, sub->deployment_count, 0);
    n = Army_CollectReserveParatrooperIds((uint32_t)army_index, item_ids);
    for (i = 0; i < n; i++) {
        struct ArmyItem *item = ((struct ObjUntyped *)(item_ids[i]))->Army_FindItemById();
        if (item->troopers[0] == NULL)
            ArmyItem_SetCountAndCreateTroopers((int32_t)item, item->trooper_count_override);
    }
}

/* 0x4195d0 */
void Armies_ClearStoredPositions(void)
{
    int32_t army_index;

    for (army_index = 0; army_index < ARMY_COUNT; army_index++) {
        struct Army *army = &g_armies[army_index];
        if (army->active != 0U) {
            struct ArmyItem *it;
            int32_t vehicle_index;
            struct Sarge *obj;

            for (it = army->items_begin; it < army->items_end; it++) {
                if ((int32_t)it->deployment_state >= 2) {
                    ((struct ObjUntyped *)((int32_t)(intptr_t)it))->Object_ClearStoredPosition();
                }
            }
            for (vehicle_index = 0; vehicle_index < (int8_t)army->vehicle_count; vehicle_index++) {
                struct Vehicle *veh = army->vehicles[vehicle_index];
                if (veh->deployment_state == 1U || veh->deployment_state == 2U) {
                    ((struct ObjUntyped *)((int32_t)(intptr_t)veh))->Object_ClearStoredPosition();
                }
            }
            obj = ((struct ObjUntyped *)(army_index))->Army_GetSarge();
            if (obj->point_x != 0U) {
                ((struct ObjUntyped *)((int32_t)(intptr_t)obj))->Object_ClearStoredPosition();
            }
        }
    }
}

/* 0x419660 */
void Armies_UpdateScriptPads(void)
{

    for (int32_t i = 0; i < ARMY_COUNT; i++) {
        struct Army *army = &g_armies[i];
        if (army->active != 0) {
            for (struct ArmyItem *item = army->items_begin; item < army->items_end; item++) {
                ((struct ObjUntyped *)((int32_t)item))->Pad_UpdateObjectMembership();
            }
            for (int32_t j = 0; j < (int8_t)army->vehicle_count; j++) {
                ((struct ObjUntyped *)((int32_t)army->vehicles[j]))->Pad_UpdateObjectMembership();
            }
            struct Sarge *obj = ((struct ObjUntyped *)(i))->Army_GetSarge();
            ((struct ObjUntyped *)((int32_t)obj))->Pad_UpdateObjectMembership();
        }
    }
}

/* 0x4196e0 */
int32_t AM_FASTCALL Deployment_PlaceRecords(void *deployments, int32_t deployment_count, int32_t restore_saved_state)
{
    struct MissionDeployment *entry = (struct MissionDeployment *)(deployments);
    int32_t sarge_placed = 0;
    union {
        int16_t position_coordinates[2];
        uint32_t packed_position;
    } point;
    char sarge_name[100];
    char item_name[100];

    for (; deployment_count > 0; --deployment_count, ++entry) {
        if (entry->object == NULL) {
            if (entry->object_id == 0)
                continue;
            entry->object = ((struct ObjUntyped *)(entry->object_id))->ObjectId_Find();
            point.position_coordinates[0] = (int16_t)entry->position_x;
            point.position_coordinates[1] = (int16_t)entry->position_y;
        } else {
            point.position_coordinates[0] = (int16_t)((entry->position_x & 0xfff0) + 8);
            point.position_coordinates[1] = (int16_t)((entry->position_y & 0xfff0) + 8);
        }

        uint32_t type = entry->type_flags;
        uint16_t angle = entry->angle;
        int32_t linked_object = 0;
        if ((type & 0x8000) == 0) {
            struct ArmyItem *item = (struct ArmyItem *)(entry->object);
            if (entry->skip_deploy != 0) {
                item->deployment_state = 0;
                memcpy(item->stored_position, &entry->stored_position, sizeof entry->stored_position);
                continue;
            }
            ArmyItem_SetCountAndCreateTroopers((int32_t)(uintptr_t)item, entry->trooper_count);
            ArmyItem_SetDeployment(item, &point.packed_position, angle);
            if (restore_saved_state != 0 && entry->link_object_id != 0) {
                linked_object = (int32_t)(uintptr_t)((struct ObjUntyped *)(entry->link_object_id))->ObjectId_Find();
                const char *unit_description = (const char *)(uintptr_t)((struct ArmyItem *)(item))->Object_FormatDescription();
                lib_sprintf(item_name, g_stringFormat, unit_description);
            }
            if (entry->deployed != 0)
                ArmyItem_Deploy(item, angle, point.packed_position, 2, linked_object);
        } else if ((type & 0x7fff) == 5) {
            struct Sarge *sarge = (struct Sarge *)(entry->object);
            if (sarge_placed != 0) {
                Dialog_ShowError(g_duplicateSargeError);
                continue;
            }
            Sarge_SetDeployPositionAndAngle(sarge, &point.packed_position, angle);
            if (entry->skip_deploy != 0) {
                sarge->stored_position = entry->stored_position;
                continue;
            }
            if (restore_saved_state != 0 && entry->link_object_id != 0) {
                linked_object = (int32_t)(uintptr_t)((struct ObjUntyped *)(entry->link_object_id))->ObjectId_Find();
                const char *unit_description = (const char *)(uintptr_t)((struct ArmyItem *)((struct ArmyItem *)sarge))->Object_FormatDescription();
                lib_sprintf(sarge_name, g_stringFormat, unit_description);
            }
            if (entry->deployed != 0)
                Sarge_Deploy(sarge, point.position_coordinates, angle, linked_object);
            if (restore_saved_state != 0) {
                sarge->hit_points = entry->hit_points;
                Sarge_ScaleHealth(sarge, 1);
            }
            sarge_placed = 1;
        } else {
            struct Vehicle *unit = (struct Vehicle *)(entry->object);
            if (entry->skip_deploy != 0) {
                unit->deployment_state = 3;
                unit->stored_position = entry->stored_position;
                continue;
            }
            ArmyItem_SetDword6cWord70((struct ArmyItem *)unit, &point.packed_position, angle);
            if (entry->deployed != 0)
                Vehicle_Deploy(unit, point.position_coordinates, angle);
            if (restore_saved_state != 0)
                unit->hit_points = entry->hit_points;
        }
    }
    return sarge_placed;
}

/* 0x419910 */
void ObjUntyped::Army_BindScenarioObjects(void)
{
    int32_t army_index = (int32_t)this;

    for (int32_t group = 0; group < (int32_t)g_scenarioGroupCount; group++) {
        struct ScenarioArmy *sub = &g_scenarioGroups[group].armies[army_index];
        struct MissionDeployment *entry = (struct MissionDeployment *)sub->deployments;

        for (int32_t i = 0; i < (int32_t)sub->deployment_count; i++, entry++) {
            uint32_t flags = entry->type_flags;
            uint32_t object_address;

            if ((flags & 0x8000u) != 0) {
                uint32_t vehicle_type = flags & 0x7fffu;

                if (vehicle_type == 5) {
                    struct Sarge *obj = ((struct ObjUntyped *)(army_index))->Army_GetSarge();
                    ((struct ObjUntyped *)(army_index))->Army_InitSarge();
                    entry->object = obj;
                    continue;
                }
                object_address = (uint32_t)Army_ClaimVehicle((uint32_t)army_index, (int32_t)vehicle_type);
            } else {
                object_address = (uint32_t)(uintptr_t)Army_ClaimReserveItem(army_index, (int32_t)flags);
            }

            Object_SetName((int32_t)object_address, entry->unit_name);
            entry->object = (void *)(uintptr_t)object_address;
        }
    }

    if (((struct ObjUntyped *)(army_index))->Army_GetSarge()->object_id == 0)
        ((struct ObjUntyped *)(army_index))->Army_InitSarge();
}

/* 0x4199e0 */
uint32_t Armies_InitScenarioRoster(void)
{
    int32_t army_index;

    for (army_index = 0; army_index < ARMY_COUNT; army_index++) {
        struct ArmySlot *slot = &g_armySlots[army_index];
        int8_t sum_0x000[8] = {0};
        int8_t sum_0x008[6] = {0};
        int8_t sum_0x00e[4] = {0};
        int32_t roster_total = 0;
        int32_t scenario_group_count;
        int32_t group_index;
        int32_t entry_index;

        slot->in_use = 1;
        g_armies[army_index].active = 0;

        scenario_group_count = g_scenarioGroupCount;
        for (group_index = 0; group_index < scenario_group_count; group_index++) {
            const struct ScenarioArmy *scenario_army = &g_scenarioGroups[group_index].armies[army_index];

            for (entry_index = 0; entry_index < 8; entry_index++) {
                sum_0x000[entry_index] = (int8_t)(sum_0x000[entry_index] + scenario_army->item_counts[entry_index]);
                roster_total += scenario_army->item_counts[entry_index];
            }
            for (entry_index = 0; entry_index < 6; entry_index++) {
                sum_0x008[entry_index] = (int8_t)(sum_0x008[entry_index] + scenario_army->vehicle_counts[entry_index]);
                roster_total += scenario_army->item_counts[entry_index];
            }
            roster_total += scenario_army->deployment_count;
            sum_0x000[0] = (int8_t)(sum_0x000[0] + scenario_army->extra_counts[2]);
            sum_0x00e[2] = (int8_t)(sum_0x00e[2] + scenario_army->extra_counts[2]);
        }

        sum_0x00e[2] = (int8_t)(sum_0x00e[2] + (uint8_t)g_extraParatrooperCount + (uint8_t)g_defaultParatrooperCount);
        sum_0x000[0] = (int8_t)(sum_0x000[0] + sum_0x00e[2]);

        for (entry_index = 0; entry_index < 8; entry_index++)
            slot->item_counts[entry_index] = sum_0x000[entry_index];
        for (entry_index = 0; entry_index < 6; entry_index++)
            slot->vehicle_counts[entry_index] = sum_0x008[entry_index];
        for (entry_index = 0; entry_index < 4; entry_index++)
            slot->paratrooper_counts[entry_index] = sum_0x00e[entry_index];

        if (roster_total == 0) {
            for (entry_index = 0; entry_index < g_mapObjectCount; entry_index++) {
                const struct MapObject *map_object = &g_mapObjects[entry_index];

                if (map_object->army_list_class == 6 &&
                    OBJID_ARMY_PLUS1((int32_t)map_object->object_id) - 1 == army_index) {
                    roster_total = 1;
                    break;
                }
            }
        }

        if (roster_total > 0)
            g_armies[army_index].active = 1;

        if (g_armies[army_index].active != 0) {
            if (Army_AllocateRoster((uint32_t)army_index, (int32_t)(intptr_t)slot) == 0)
                return 1;
            ((struct ObjUntyped *)(army_index))->Army_BindScenarioObjects();
        }
    }

    g_defaultParatrooperCount = 3;
    return 0;
}

/* 0x419ba0 */
void PlayState_UpdateArmyFrame(void)
{
    MapObjectPositions_Nop();
    if ((int32_t)g_sightingCountdownMs > 0) {
        int32_t countdown_remaining = (int32_t)g_sightingCountdownMs - (int32_t)g_game->frame_delta_ms;
        g_sightingCountdownMs = (uint32_t)countdown_remaining;
        if (countdown_remaining <= 0)
            g_sightingCountdownMs = 0;
    }
    MapAI_UpdateArmies();
    Sarge_UpdateFrame();
    MapObjectPositions_Nop();
    Armies_UpdateOrdersAndSightings();
    MapObjectPositions_Nop();
    Armies_UpdateMovement();
    Explosion_UpdateActiveSprites();
    Map_AdvanceObjectAnimations();
    Animator_UpdateAll();
    Armies_UpdateScriptPads();
    Army_ForEachItemRunArmyItem4373c0();
    MapObjectPositions_Nop();
}

/* 0x419c10 */
uint32_t Armies_UpdateAndAnimate(void)
{
    Sarge_UpdateFrame();
    Armies_UpdateOrdersAndSightings();
    Armies_UpdateMovement();
    Map_AdvanceObjectAnimations();
    return 0;
}

/* 0x419c30 */
uint32_t Armies_UpdateMovement(void)
{
    uint32_t update_result = 0;
    int32_t army_index;

    for (army_index = 0; army_index < ARMY_COUNT; army_index++) {
        struct Army *army = &g_armies[army_index];
        int32_t count;
        int32_t vehicle_index;

        update_result = army->active;
        if (update_result != 0) {
            count = (int8_t)army->vehicle_count;
            for (vehicle_index = 0; vehicle_index < count; vehicle_index++) {
                ((struct Vehicle *)(army->vehicles[vehicle_index]))->UpdateMovement();
            }
            Sarge_UpdateMovement(((struct ObjUntyped *)(army_index))->Army_GetSarge(), 0);
            update_result = ((struct ObjUntyped *)(army_index))->Army_UpdateProjectiles();
        }
    }
    return update_result;
}

/* 0x419c90 */
uint32_t Army_ForEachItemRunArmyItem4373c0(void)
{
    int32_t army_index = 0;
    do {
        struct Army *army = &g_armies[army_index];
        if (army->active != 0) {
            struct ArmyItem *item = army->items_begin;
            if (item < army->items_end) {
                do {
                    if ((int32_t)item->deployment_state >= 2) {
                        ((struct ArmyItem *)(item))->Net_QueueTrooperDeltas();
                    }
                    item++;
                } while (item < army->items_end);
            }
        }
        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextControlled();
    } while (army_index < ARMY_COUNT);
    return (uint32_t)army_index;
}

/* 0x419d00 */
void AM_FASTCALL Army_ReleaseRoster(int32_t army_index, int32_t remove_player)
{
    int32_t player_id;
    struct Army *army;
    struct Sarge *obj;
    struct ArmyItem *it;
    int32_t entry_index;

    player_id = g_netConnection->player_ids[army_index];
    if (player_id != -1 && remove_player != 0) {
        ((struct NetConnection *)(g_netConnection))->Net_DisconnectPlayer(player_id);
    }
    ((struct ObjUntyped *)(army_index))->MapView_ClearArmyMarkers();
    ((struct ObjUntyped *)(army_index))->MapObject_ClearArmyPositions();
    ((struct ObjUntyped *)((uint32_t)army_index))->Army_FreeObjectList();

    army = &g_armies[army_index];
    if (army->active != 0U) {
        if (army_index == 0) {
            g_selectedItem = 0U;
        }
        for (entry_index = 0; entry_index < (int8_t)army->vehicle_count; entry_index++) {
            struct ArmyItem *entry = army->vehicle_items[entry_index];
            if (entry != NULL) {
                if (remove_player != 0) {
                    ((struct Sarge *)((struct Sarge *)entry))->Explosion_StartAtObjectPoint();
                }
                ((struct ObjUntyped *)((int32_t)(intptr_t)entry))->Vehicle_Free();
            }
        }
        obj = ((struct ObjUntyped *)(army_index))->Army_GetSarge();
        if (remove_player != 0) {
            ((struct Sarge *)(obj))->Explosion_StartAtObjectPoint();
        }
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)obj))->Sarge_Free();
        if (army->items_begin != NULL) {
            if (remove_player != 0) {
                for (it = army->items_begin; it < army->items_end; it++) {
                    ((struct Sarge *)((struct Sarge *)it))->Explosion_StartAtObjectPoint();
                }
            }
            ((struct Army *)(army))->ReleaseItems();
            lib_free(army->items_begin);
        }
        for (entry_index = 0; entry_index < 20; entry_index++) {
            ((struct ObjUntyped *)((int32_t)(intptr_t)&army->projectiles[entry_index]))->Projectile_FreeSprite();
            ((struct ObjUntyped *)((int32_t)(intptr_t)&army->alternate_projectiles[entry_index]))->Projectile_FreeSprite();
        }
        lib_free((void *)(uintptr_t)army->map_objects);
        memset(g_armySlotStorage + (size_t)army_index * sizeof(struct Army), 0, sizeof(struct Army));
    }
}

/* 0x419e60 */
uint32_t Armies_ReleaseRosters(void)
{
    int army_index = 0;
    do {
        Army_ReleaseRoster(army_index, 0);
        army_index++;
    } while (army_index < ARMY_COUNT);
    return 0;
}

/* 0x419e80 */
uint32_t ObjUntyped::Sprites_CountAdditionalTrooperType(void)
{
    uint32_t weapon_type = (uint32_t)this;
    uint32_t type_index = ((struct ObjUntyped *)(weapon_type))->Weapon_GetAnimationIndex();
    g_extraSpriteTypeCounts[type_index] += 1;
    return type_index;
}

/* 0x419e90 */
uint32_t AM_FASTCALL Army_AllocateRoster(uint32_t army_index, int32_t slot_address)
{
    struct ArmySlot *slot = (struct ArmySlot *)(intptr_t)slot_address;
    struct Army *army = (struct Army *)slot->army;
    int32_t total;
    int32_t slot_index;

    memset(army, 0, 0x65d * sizeof(uint32_t));

    for (slot_index = 0; slot_index < 20; slot_index++) {
        uint32_t local = 0;

        Projectile_AllocateSprite(&army->projectiles[slot_index], army_index, (uint32_t)(uintptr_t)&local);
        local = 0;
        Projectile_AllocateSprite(&army->alternate_projectiles[slot_index], army_index, (uint32_t)(uintptr_t)&local);
    }

    for (slot_index = 1; slot_index < 5; slot_index++) {
        uint32_t vehicles_remaining = (uint32_t)(int32_t)slot->vehicle_counts[slot_index];

        while (vehicles_remaining != 0) {
            Army_AllocateVehicle(army_index, slot_index);
            vehicles_remaining--;
        }
    }

    total = 0;
    for (slot_index = 0; slot_index < 8; slot_index++)
        total += slot->item_counts[slot_index];
    army->item_count = (uint32_t)total;

    uint32_t roster_bytes = (uint32_t)total * sizeof(struct ArmyItem);
    uint32_t allocation_bytes = roster_bytes != 0 ? roster_bytes : 1;
    struct ArmyItem *items = (struct ArmyItem *)(uintptr_t)lib_malloc(allocation_bytes);

    army->items_begin = items;
    army->items_end = (struct ArmyItem *)(uintptr_t)((uint32_t)(uintptr_t)items + roster_bytes);
    if (items == NULL)
        return 0;

    memset(items, 0, allocation_bytes);

    for (slot_index = 0; slot_index < 8; slot_index++) {
        int32_t slot_item_count = slot->item_counts[slot_index];
        struct ArmyItem *next = items + slot_item_count;

        army->slot_bounds[slot_index] = items;
        army->slot_bounds[8 + slot_index] = next;
        Army_InitItemSlot((int32_t)army_index, (uint32_t)slot_index, (struct ArmyItem *)((int32_t)(intptr_t)items), slot_item_count);
        if (slot_index == 0)
            Army_NameParatroopers((int32_t)army_index, slot_address, (int32_t)(intptr_t)army, slot_item_count);
        items = next;
    }

    return 1;
}

/* 0x419ff0 */
void AM_FASTCALL Army_NameParatroopers(int32_t army_index, int32_t slot_address, int32_t army_address, int32_t slot_item_count)
{
    const struct ArmySlot *slot = (const struct ArmySlot *)(intptr_t)slot_address;
    const struct Army *army = (const struct Army *)(intptr_t)army_address;
    const struct ScenarioGroup *scenario_groups = g_scenarioGroups;
    int32_t scenario_group_count = g_scenarioGroupCount;
    int32_t group_number = 0;
    int32_t paratroopers_remaining = 0;
    int32_t paratrooper_number;
    int32_t regular_item_count;
    int32_t items_seen = 0;
    struct ArmyItem *item;
    char paratrooper_name[0x64];

    while (group_number < scenario_group_count) {
        paratroopers_remaining = scenario_groups[group_number].armies[army_index].extra_counts[2];
        group_number++;
        if (paratroopers_remaining != 0)
            break;
    }
    paratrooper_number = 0;
    if (paratroopers_remaining == 0) {
        paratroopers_remaining = 99;
        group_number = 0;
    }

    regular_item_count = slot->item_counts[0] - slot->paratrooper_counts[2];

    for (item = army->items_begin; item < army->items_end; item++) {
        slot_item_count = (int32_t)((uint32_t)slot_item_count - 1);
        if (slot_item_count < 0)
            break;
        if (++items_seen <= regular_item_count)
            continue;

        item->is_paratrooper = 1;
        item->trooper_count_override = g_paratrooperTrooperCount;
        paratrooper_number++;
        lib_sprintf(paratrooper_name, g_paratrooperNameFormat,
                    ((const char *const *)g_paratrooperNamePrefixes)[((struct NetConnection *)(g_netConnection))->Net_GetSlotArmy(army_index)],
                    group_number, paratrooper_number);
        Object_SetName((int32_t)(intptr_t)item, paratrooper_name);

        paratroopers_remaining--;
        if (paratroopers_remaining == 0) {
            if (group_number != 0) {
                while (group_number < (int32_t)g_scenarioGroupCount) {
                    paratroopers_remaining = scenario_groups[group_number].armies[army_index].extra_counts[2];
                    group_number++;
                    paratrooper_number = 0;
                    if (paratroopers_remaining != 0)
                        break;
                }
            }
            if (paratroopers_remaining == 0) {
                group_number = 0;
                paratroopers_remaining = 99;
                paratrooper_number = 0;
            }
        }
    }
}

/* 0x41a150 */
uint32_t ObjUntyped::Army_GetSargeVehicle(void)
{
    uint32_t army_index = (uint32_t)this;
    struct Sarge *obj = ((struct ObjUntyped *)(army_index))->Army_GetSarge();
    return (unsigned int)(obj->vehicle);
}

/* 0x41a160 */
struct Army * AM_FASTCALL Army_Get(int32_t army_index)
{
    return &g_armies[army_index];
}

/* 0x41a180 */
uint32_t Armies_Nop1(void)
{
    return 0;
}

/* 0x41a190 */
uint32_t AM_FASTCALL Army_SetAffiliation(int32_t army_index, int32_t other_army, uint32_t affiliation_flag)
{
    g_armies[army_index].affiliation_flags[other_army] = affiliation_flag;
    return affiliation_flag;
}

/* 0x41a1b0 */
uint32_t Armies_ClearAffiliations(void)
{
    struct Army *army = &g_armies[0];

    do {
        army->affiliation_flags[0] = 0;
        army->affiliation_flags[1] = 0;
        army->affiliation_flags[2] = 0;
        army->affiliation_flags[3] = 0;
        army++;
    } while ((int32_t)&army->affiliation_flags[0] < (int32_t)g_affiliationTableEnd);
    return (uint32_t)&army->affiliation_flags[0];
}

/* 0x41a1e0 */
uint32_t AM_FASTCALL Army_GetAffiliation(int32_t army_index, int32_t other_army)
{
    return g_armies[army_index].affiliation_flags[other_army];
}

/* 0x41a200 */
int32_t ObjUntyped::Army_CountDeployedTroopers(void)
{
    int32_t army_index = (int32_t)this;
    int32_t trooper_total = 0;
    struct ArmyItem *item;
    struct ArmyItem *end;

    item = g_armies[army_index].items_begin;
    end = g_armies[army_index].items_end;

    while (item < end) {
        if ((int32_t)item->deployment_state >= 2) {
            trooper_total += (int32_t)item->trooper_count;
        }
        item++;
    }

    return trooper_total;
}

/* 0x41a240 */
uint32_t ObjUntyped::PlayerTable4f91c4_GetField20(void)
{
    int32_t army_index = (int32_t)this;
    return g_armies[army_index].first_stat_total;
}

/* 0x41a260 */
uint32_t ObjUntyped::PlayerTable4f91c4_GetField24(void)
{
    int32_t army_index = (int32_t)this;
    return g_armies[army_index].second_stat_total;
}

/* 0x41a280 */
int32_t ObjUntyped::PlayerTable4f91c4_SumField20ExceptIndex(void)
{
    int32_t excluded_army = (int32_t)this;
    int32_t stat_total = 0;

    for (int32_t i = 0; i < ARMY_COUNT; i++) {
        if (i != excluded_army) {
            stat_total += (int32_t)g_armies[i].first_stat_total;
        }
    }

    return stat_total;
}

/* 0x41a2b0 */
int32_t ObjUntyped::PlayerTable4f91c4_SumField24ExceptIndex(void)
{
    int32_t excluded_army = (int32_t)this;
    int32_t *stat_cursor = (int *)(&g_armies[0].second_stat_total);
    int32_t army_index = 0;
    int32_t stat_total = 0;

    while (1) {
        if (army_index != excluded_army) {
            stat_total += *stat_cursor;
        }
        stat_cursor += 0x67a;
        army_index += 1;
        if ((int32_t)stat_cursor >= (int32_t)g_armyStatTableEnd) {
            break;
        }
    }
    return stat_total;
}

/* 0x41a2e0 */
uint32_t ObjUntyped::Army_GetTrooperKills(void)
{
    int32_t army_index = (int32_t)this;
    return g_armies[army_index].trooper_kills;
}

/* 0x41a300 */
int32_t ObjUntyped::Army_SumKillsByAttacker(void)
{
    int32_t army_index = (int32_t)this;
    int32_t selected_army = army_index;
    int32_t v2 = selected_army + selected_army * 2;
    int32_t kill_total = 0;
    v2 = v2 * 8;
    v2 = v2 - selected_army;
    struct Army *army = &g_armies[0];
    int32_t *kill_cursor = (int *)(&army->kills_first_attacker + selected_army * ARMY_SIZE / 4);
    int32_t armies_remaining = 4;
    do {
        int32_t attacker_kills = *kill_cursor;
        kill_cursor = kill_cursor + 1;
        kill_total = kill_total + attacker_kills;
        armies_remaining = armies_remaining - 1;
    } while (armies_remaining != 0);
    return kill_total;
}

/* 0x41a330 */
int32_t ObjUntyped::Army_SumKillsOfOtherArmies(void)
{
    int32_t army_index = (int32_t)this;
    int32_t kill_total = 0;
    int32_t victim_army = 0;

    do {
        if (victim_army != army_index) {
            int32_t idx = victim_army;
            int32_t ecx = army_index;
            int32_t counter_index;

            counter_index = ecx + (ecx << 1);
            counter_index = counter_index << 3;
            counter_index = counter_index - ecx;
            counter_index = counter_index + (counter_index << 3);
            counter_index = ecx + (counter_index << 2);
            counter_index = victim_army + (counter_index << 1);
            kill_total += *(int32_t *)((char *)&g_armies[0].kills_first_victim + counter_index * 4);
        }
        victim_army++;
    } while (victim_army < ARMY_COUNT);

    return kill_total;
}

/* 0x41a360 */
uint32_t AM_FASTCALL Army_GetSlotPairCount(int32_t army_index, int32_t other_army)
{
    return g_armies[army_index].slot_pair_counts[other_army];
}

/* 0x41a380 */
uint32_t AM_FASTCALL Army_IncrementSlotPairCount(int32_t army_index, int32_t other_army)
{
    uint32_t pair_count;

    pair_count = g_armies[army_index].slot_pair_counts[other_army] + 1;
    g_armies[army_index].slot_pair_counts[other_army] = pair_count;
    return pair_count;
}

/* 0x41a3c0 */
uint32_t ObjUntyped::Army_GetField198c(void)
{
    int32_t army_index = (int32_t)this;
    return g_armies[army_index].player_stat;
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
uint32_t ObjUntyped::Mission_WriteDeployments(void)
{
    uint32_t save_stream = (uint32_t)this;
    struct Game *game = g_game;
    uint32_t mission_tag = 0x4e53494d;
    uint32_t player_tag = 0x59414c50;
    uint32_t deployment_tag = 0x594c5044;
    enum { MISSION_SIZE = 96, TEXT_SIZE = 100 };
    char mission_text_buffer[MISSION_SIZE + TEXT_SIZE];
    char sarge_name[TEXT_SIZE];
    uint32_t chunk_size = MISSION_SIZE;

    if (game->network_role != 0)
        return (uint32_t)(uintptr_t)game;

    int32_t record_index = ((struct ObjUntyped *)(game->campaign_id))->Progress_FindCampaignIndex();
    const struct AiDefaultRecord *campaign_record = g_campaignRecords[record_index];
    record_index = Progress_FindScenarioIndex(campaign_record, g_game->scenario_id);
    const struct AiDefaultSubRecord *mission_record = &campaign_record->scenarios[record_index];
    record_index = Progress_FindMissionIndex(mission_record, g_game->mission_id);
    const struct AiDefaultLeafRecord *mission_entry = &mission_record->missions[record_index];

    write_mission_data(save_stream, &mission_tag, 4);
    memset(mission_text_buffer, 0, MISSION_SIZE);
    copy_mission_string(mission_text_buffer, mission_entry->mission_text);
    copy_mission_string(&mission_text_buffer[64], mission_entry->map_basename);
    write_mission_data(save_stream, &chunk_size, 4);
    write_mission_data(save_stream, mission_text_buffer, MISSION_SIZE);

    for (int i = 0; i < ARMY_COUNT; ++i) {
        struct Army *army = &g_armies[i];
        uint32_t deployment_count = 0;
        chunk_size = 4;
        write_mission_data(save_stream, &player_tag, 4);
        write_mission_data(save_stream, &chunk_size, 4);
        write_mission_data(save_stream, &army->active, 4);
        if (army->active == 0)
            continue;

        for (int j = 0; j < 4; ++j) {
            int32_t limit_level = (int8_t)army->limit_levels[j];
            write_mission_data(save_stream, &chunk_size, 4);
            write_mission_data(save_stream, &limit_level, 4);
        }

        for (struct ArmyItem *item = army->items_begin; item < army->items_end; ++item)
            deployment_count += item->deployment_state != 1;
        for (int j = 0; j < (int8_t)army->vehicle_count; ++j)
            deployment_count += army->vehicles[j]->deployment_state != 0;
        ++deployment_count;

        chunk_size = 4;
        write_mission_data(save_stream, &chunk_size, 4);
        write_mission_data(save_stream, &deployment_count, 4);
        chunk_size = deployment_count * sizeof(struct MissionDeployment);
        struct MissionDeployment *records = (struct MissionDeployment *)((void *)(uintptr_t)lib_malloc(chunk_size));
        memset(records, 0, chunk_size);
        write_mission_data(save_stream, &deployment_tag, 4);
        write_mission_data(save_stream, &chunk_size, 4);

        struct MissionDeployment *out = records;
        for (struct ArmyItem *item = army->items_begin; item < army->items_end; ++item) {
            if (item->deployment_state == 1)
                continue;
            out->type_flags = OBJID_SUBTYPE(item->object_id) - 1;
            out->position_x = item->position_x;
            out->position_y = item->position_y;
            out->angle = (uint8_t)item->direction_storage;
            out->deployed = 1;
            out->trooper_count = (uint8_t)item->trooper_count;
            out->object_id = item->object_id;
            out->object = NULL;
            out->hit_points = item->hit_points;
            out->stored_position = ((struct ObjectHeader *)((struct ObjectHeader *)item))->Object_GetPosition();
            out->skip_deploy = item->deployment_state == 0;
            struct Vehicle *link = item->vehicle;
            out->link_object_id = link != NULL ? link->object_id : 0;
            out->unit_name[0] = '\0';
            copy_mission_string(out->unit_name, item->unit_name);
            lib_sprintf(&mission_text_buffer[MISSION_SIZE], g_stringFormat,
                        (const char *)(uintptr_t)((struct ArmyItem *)(item))->Object_FormatDescription());
            ++out;
        }

        for (int j = 0; j < (int8_t)army->vehicle_count; ++j) {
            struct Vehicle *vehicle = army->vehicles[j];
            if (vehicle->deployment_state == 0)
                continue;
            out->type_flags = (OBJID_SUBTYPE(vehicle->object_id) - 1) | 0x8000;
            out->position_x = vehicle->position[0];
            out->position_y = vehicle->position[1];
            out->angle = (uint8_t)vehicle->direction;
            out->deployed = 1;
            out->object_id = vehicle->object_id;
            out->stored_position = ((struct ObjectHeader *)((struct ObjectHeader *)vehicle))->Object_GetPosition();
            out->object = NULL;
            out->skip_deploy = vehicle->deployment_state == 2 || vehicle->deployment_state == 3;
            out->ammo_count = (uint8_t)vehicle->weapon->use_count;
            out->hit_points = vehicle->hit_points;
            out->unit_name[0] = '\0';
            copy_mission_string(out->unit_name, vehicle->mission_string);
            ++out;
        }

        struct Sarge *commander = &army->sarge;
        out->type_flags = 0x8005;
        out->position_x = commander->point_x;
        out->position_y = commander->position_y;
        out->angle = (uint8_t)commander->next_node;
        out->object_id = commander->object_id;
        out->object = NULL;
        out->hit_points = commander->hit_points;
        out->stored_position = ((struct ObjectHeader *)((struct ObjectHeader *)commander))->Object_GetPosition();
        struct Vehicle *link = commander->vehicle;
        out->link_object_id = link != NULL ? link->object_id : 0;
        out->deployed = commander->deployed_flag >= 1;
        out->unit_name[0] = '\0';
        copy_mission_string(out->unit_name, commander->mission_string);
        lib_sprintf(sarge_name, g_stringFormat,
                    (const char *)(uintptr_t)((struct ArmyItem *)((struct ArmyItem *)commander))->Object_FormatDescription());
        write_mission_data(save_stream, records, chunk_size);
        lib_free(records);
    }

    return ((struct ObjUntyped *)(save_stream))->Object_WriteSaveChunks();
}

/* 0x41a970 */
uint32_t AM_FASTCALL Mission_LoadSave(uint32_t unknown_unused_ecx, uint32_t save_number)
{
    char save_path[32];
    uint8_t mission_block[0x60];
    uint8_t unused_01c[12];
    uint8_t limit_bytes[4];
    uint32_t read_size;
    uint32_t deployment_count = 0;
    int32_t army_index;
    uint32_t player_index;
    struct FileStream *file;

    (void)unknown_unused_ecx;
    player_index = Player_GetSelectedIndex();
    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_saveDirectory))->DriveManager_ChdirDotThenPath();
    lib_sprintf(save_path, g_missionSaveFormat, g_playerNames[player_index], save_number);
    file = (struct FileStream *)(uintptr_t)lib_fopen((uint32_t)(uintptr_t)save_path,
                                                  (uint32_t)(uintptr_t)s_rb);
    if (file == NULL)
        return 0;

    memset(mission_block, 0, sizeof mission_block);
    if (File_FindChunkFromStart(file, 0x4e53494d  ) != 0) {
        read_size = sizeof mission_block;
        File_ReadClampedChunk((uint32_t)(uintptr_t)file, (uint32_t)(uintptr_t)mission_block, &read_size);
    }

    for (army_index = 0; army_index < ARMY_COUNT; army_index++) {
        struct MissionDeployment *records;
        uint32_t deployment_bytes;

        if (File_FindChunk(file, 0x59414c50  ) != 0) {
            int32_t limit_index;

            read_size = 4;
            File_ReadClampedChunk((uint32_t)(uintptr_t)file,
                                  (uint32_t)(uintptr_t)&g_armies[army_index].active, &read_size);
            if (g_armies[army_index].active == 0)
                continue;
            read_size = 4;
            for (limit_index = 0; limit_index < 4; limit_index++) {
                File_ReadClampedChunk((uint32_t)(uintptr_t)file, (uint32_t)(uintptr_t)limit_bytes, &read_size);
                g_armies[army_index].limit_levels[limit_index] = limit_bytes[0];
            }
            read_size = 4;
            File_ReadClampedChunk((uint32_t)(uintptr_t)file, (uint32_t)(uintptr_t)&deployment_count, &read_size);
        }

        deployment_bytes = deployment_count * sizeof(struct MissionDeployment);
        read_size = deployment_bytes;
        records = (struct MissionDeployment *)(uintptr_t)lib_malloc(deployment_bytes);
        memset(records, 0, deployment_bytes);
        if (File_FindChunk(file, 0x594c5044  ) != 0)
            File_ReadClampedChunk((uint32_t)(uintptr_t)file, (uint32_t)(uintptr_t)records, &read_size);
        Deployment_PlaceRecords(records, (int32_t)deployment_count, 1);
        Deployment_RestoreVehicleAmmo(records, (int32_t)deployment_count, army_index == 0 ? (uint32_t)(uintptr_t)unused_01c : 0);
        lib_free(records);
    }

    ((struct ObjUntyped *)((int32_t)(uintptr_t)file))->Object_LoadSaveChunks();
    return lib_fclose((int32_t)(uintptr_t)file);
}

/* 0x41ab30 */
uint32_t AM_FASTCALL Deployment_RestoreVehicleAmmo(void *deployments, int32_t deployment_count, uint32_t unknown_unused_argument)
{
    struct MissionDeployment *item;
    struct Vehicle *vehicle;
    int32_t records_remaining;

    (void)unknown_unused_argument;
    if (deployment_count > 0) {
        item = (struct MissionDeployment *)deployments;
        records_remaining = deployment_count;
        do {
            if (item->object == NULL) {
                item->object = ((struct ObjUntyped *)((int32_t)item->object_id))->ObjectId_Find();
            }
            if ((item->type_flags & 0x8000) != 0 && (item->type_flags & 0x7fff) != 5) {
                vehicle = (struct Vehicle *)item->object;
                vehicle->weapon->use_count = (int16_t)(int8_t)item->ammo_count;
            }
            item++;
            records_remaining--;
        } while (records_remaining != 0);
    }

    return 0;
}

/* 0x41ab80 */
uint32_t Mission_IsFirstEntry(void)
{
    struct Game *game = g_game;
    int32_t campaign_index = ((struct ObjUntyped *)(game->campaign_id))->Progress_FindCampaignIndex();
    const struct AiDefaultRecord *campaign_record = g_campaignRecords[campaign_index];
    int32_t mission_index = Progress_FindScenarioIndex(campaign_record, game->scenario_id);
    const struct AiDefaultSubRecord *mission_record = &campaign_record->scenarios[mission_index];
    int32_t entry_index = Progress_FindMissionIndex(mission_record, game->mission_id);
    return (uint32_t)(entry_index == 0);
}

/* 0x41abd0 */
int32_t ObjUntyped::Army_FindNextActive(void)
{
    int32_t previous_army = (int32_t)this;
    int32_t army_index = previous_army + 1;
    while (army_index < ARMY_COUNT) {
        if (g_armies[army_index].active != 0) {
            return army_index;
        }
        army_index++;
    }
    return army_index;
}

/* 0x41ac10 */
uint32_t ObjUntyped::Army_IsLocallyControlled(void)
{
    int32_t army_index = (int32_t)this;
    if (army_index != -1) {
        if (g_game->network_role == 0) {
            return 1;
        }
        int32_t slot_status = ((struct NetConnection *)(g_netConnection))->Net_GetSlotOccupancy(army_index);
        if (army_index == 0) {
            return 1;
        }
        if (slot_status != 1 && g_game->network_role == 1) {
            return 1;
        }
    }
    return 0;
}

/* 0x41ac60 */
int32_t ObjUntyped::Army_FindNextControlled(void)
{
    int32_t previous_army = (int32_t)this;
    int32_t army_index;
    for (army_index = previous_army + 1; army_index < ARMY_COUNT; army_index++)
        if (g_armies[army_index].active != 0 && ((struct ObjUntyped *)(army_index))->Army_IsLocallyControlled() != 0)
            break;
    return army_index;
}

/* 0x41acb0 */
uint32_t Sprites_InitUnitCatalogs(void)
{
    if (g_unitSpritesLoaded == 0) {
        uint32_t load_result = Sprites_LoadUnitCatalogs();
        if (load_result != 0) {
            return 1;
        }
        g_unitSpritesLoaded = 1;
    }
    return 0;
}

/* 0x41ace0 */
uint32_t AM_FASTCALL ArmyItem_SetCountAndCreateTroopers(int32_t item_address, uint32_t trooper_count_override)
{
    ((struct NetConnection *)item_address)->trooper_count_alias = trooper_count_override;
    return ArmyItem_CreateTroopers((struct Sarge *)(item_address), trooper_count_override);
}

/* 0x41acf0 */
void AM_FASTCALL Army_InitItemSlot(int32_t army_index, uint32_t item_type, struct ArmyItem *items, int32_t item_count)
{

    struct Army *army = Army_Get(army_index);
    if (army->cell_buffer == NULL && g_armies[army_index].active != 0) {
        uint32_t cell_buffer_size = g_cellListStride * (uint32_t)g_footprintGridStride;
        void *buf = (void *)(uintptr_t)lib_malloc(cell_buffer_size);
        army->cell_buffer = buf;
        if (buf != NULL) {
            memset(buf, 0, cell_buffer_size);
        }
    }

    if (item_count > 0) {
        for (int32_t i = 0; i < item_count; i++) {
            items[i].slot_number = (uint32_t)(i + 1);
            ArmyItem_Reset((uint32_t)army_index, item_type, (int32_t)(uintptr_t)&items[i]);
        }
    }
}

/* 0x41ad90 */
uint32_t AM_FASTCALL ArmyItem_SetDeployment(struct ArmyItem *item, uint32_t *packed_position_ptr, uint16_t deploy_angle)
{
    uint32_t packed_position = *packed_position_ptr;
    item->deploy_position = packed_position;
    item->deploy_angle = deploy_angle;
    return packed_position;
}

/* 0x41adb0 */
uint32_t ObjUntyped::Map_AcceptCellWithoutHits(void)
{
    uint32_t cell = (uint32_t)this;
    uint32_t potential_target_cell;
    potential_target_cell = cell;
    uint32_t eax;
    eax = ((struct ObjUntyped *)(cell))->Map_IsCellBlocked();
    if (eax == 0) {
        goto	test_cell_center;
    }
    eax = 0;
    goto	done;

test_cell_center:
    uint32_t cell_center;
    cell_center = ((struct ObjUntyped *)(cell))->Grid_GetCellCenter();
    eax = ((struct ObjUntyped *)((uint32_t)(uintptr_t)&cell_center))->Grid_HasPointHit();
    eax = ~eax;
    eax = eax & potential_target_cell;
done:
    return eax;
}

/* 0x41adf0 */
uint32_t ObjUntyped::Map_AcceptCellWithoutVehicle(void)
{
    uint32_t cell = (uint32_t)this;

    uint16_t cell_position[2];
    struct CellHitNode *node;

    if (((struct ObjUntyped *)(cell))->Map_IsCellBlocked() != 0) {
        return 0;
    }

    cell_position[0] = (uint16_t)((cell % g_mapCellWidth) << 4);
    cell_position[1] = (uint16_t)((cell / g_mapCellWidth) << 4);

    node = (struct CellHitNode *)(uintptr_t)((struct ObjUntyped *)((int16_t *)cell_position))->Grid_CollectPointHits();
    if (node == NULL) {
        return cell;
    }

    do {
        uint32_t packed_type = ((uint32_t)node->object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;
        if (packed_type == 3) {
            return 0;
        }
        node = node->next;
    } while (node != NULL);

    return cell;
}

/* 0x41ae60 */
uint32_t AM_FASTCALL ArmyItem_Deploy(struct ArmyItem *item, int16_t deploy_angle, uint32_t position, uint32_t target_mode, int32_t vehicle_address)
{
    int32_t x = (int16_t)position;
    int32_t y = (int16_t)(position >> 16);
    uint32_t cell = (y >> 4) * g_mapCellWidth + (x >> 4);

    if (OBJID_ARMY_PLUS1(item->object_id) != 1 && g_game->network_role == 0)
        item->pending_count = 1;

    if (((struct ObjUntyped *)(cell))->Map_AcceptCellWithoutVehicle() == 0 && vehicle_address == 0) {
        ((struct ArmyItem *)(item))->Object_FormatDescription();
        Indicator_Nop();
        cell = Map_FindCellInSquareRings((uintptr_t)item, cell, 100, am_fnaddr_of(&ObjUntyped::Map_AcceptCellWithoutVehicle));
        if (cell == 0)
            return 0;
        uint32_t map_cell_width = g_mapCellWidth;
        position = (uint16_t)((cell % map_cell_width) << 4) | ((uint32_t)(uint16_t)((cell / map_cell_width) << 4) << 16);
    }

    item->deployment_state = 3;
    ArmyItem_PlaceTroopers(item, deploy_angle, position);
    Object_SetPositionAndNotifyScripts((uintptr_t)item, (uintptr_t)&position);
    NodeList_LinkOwner(OBJID_ARMY_PLUS1(item->object_id) - 1, 1, (struct TargetOwner *)item, 0x08000000);

    item->path.unit_id = item->object_id;
    uint32_t empty_position = g_emptyPosition;
    PathFollower_SetTargetAndGetWaypoint(&item->path, 0, empty_position, empty_position, 0);
    ArmyItem_SetOrder((intptr_t)item, 1, position, 0, 1, target_mode, target_mode, (uint32_t)-2, 0);
    item->at_order_cell = 1;

    uint32_t result = g_selectedItem;
    if (result == 0) {
        result = OBJID_ARMY_PLUS1(item->object_id) - 1;
        if (result == 0) {
            result = item->pending_count;
            if (result == 0)
                g_selectedItem = (uintptr_t)item;
        }
    }

    if (vehicle_address != 0)
        return ArmyItem_EnterVehicle(item, (struct ArmyItem *)(intptr_t)vehicle_address);
    return result;
}

/* 0x41aff0 */
uint32_t AM_FASTCALL ArmyItem_PlaceTroopers(struct ArmyItem *item, uint32_t deploy_angle, uint32_t deploy_position)
{

    struct ArmyItem * esi;
    esi = item;
    int32_t count;
    count = esi->last_trooper_index;
    struct Trooper ** ebx;
    ebx = (struct Trooper **)&esi->troopers;
    struct Trooper ** ebp;
    ebp = (struct Trooper **)&esi->troopers;
    int32_t trooper_index;
    trooper_index = 0;

    if (count < 0) {
        goto	end_loop;
    }

    do {
        uint32_t trooper_position;
        trooper_position = ((struct ArmyItem *)(esi))->FindTrooperPlacement(deploy_position);
        Trooper_PlaceSprite(*ebx, deploy_angle, trooper_position);

        ebx++;
        ebp++;
        trooper_index++;
    } while (trooper_index <= count);

end_loop:
    Object_RecordSighting((struct Sarge *)esi, (struct SightedObject *)(esi));

    return 0;
}

/* 0x41b050 */
void AM_FASTCALL ArmyItem_DeployAndNotify(struct ArmyItem *item, uint32_t *deploy_position, uint32_t deploy_angle, uint32_t target_mode)
{

    uint32_t packed_position = *deploy_position;

    ArmyItem_Deploy(item, (int16_t)deploy_angle, packed_position, target_mode, 0);

    ((struct ArmyItem *)(item))->Net_QueueArmyDeploy();
}

/* 0x41b080 */
uint32_t Armies_ResetOrders(void)
{
    struct Army *army;
    struct Sarge *obj;
    struct ArmyItem *item;
    struct ArmyItem *squad;
    uint32_t army_index;
    int32_t squad_count;
    int32_t vehicle_index;

    g_playerActionSoundPlayed = 0;

    army_index = 0;
    do {
        if (g_armies[army_index].active != 0) {
            army = Army_Get(army_index);
            obj = ((struct ObjUntyped *)(army_index))->Army_GetSarge();
            obj->order_reset_word = 0;
            obj->target_position = g_emptyPosition;
            obj->pending_event_argument = -2;

            item = army->items_begin;
            while (item < army->items_end) {
                item->announced_target = 0;
                item->source_item_id = 0;
                item->arrival_pending = 0;
                item->alert = 0;
                item->path_target_position = item->position;
                item->deploy_time_ms = 0;
                item->target_address = 0;
                item->waypoint_deadline_ms = 0;
                item->event_argument = -2;
                item++;
            }

            squad_count = (int8_t)army->vehicle_count;
            if (squad_count > 0) {
                vehicle_index = 0;
                do {
                    squad = army->vehicle_items[vehicle_index];
                    vehicle_index++;
                    squad->target_address = g_emptyPosition;
                    squad->order_reset_word = 0;
                    squad->order_event_arg = -2;
                    squad->travel_mode_storage = 2;
                    squad->arrival_mode_storage = 2;
                } while (vehicle_index < squad_count);
            }
        }
        army_index++;
    } while ((uintptr_t)&g_armies[army_index].active < (uintptr_t)g_activeArmyTableEnd);

    g_armyUpdateTimeMs = 0;
    return (uint32_t)(uintptr_t)g_activeArmyTableEnd;
}

/* 0x41b1a0 */
uint32_t AM_FASTCALL Army_IssueItemOrders(struct ArmyItem *item, uint32_t order_type, uint32_t target_position, uint32_t target_address, uint32_t a5)
{
    uint32_t eax;
    uint32_t sound_code;
    struct Army *army;
    struct ArmyItem *cur;

    army = Army_Get((int32_t)OBJID_ARMY_PLUS1(item->object_id) - 1);

    sound_code = 9;
    if ((uint16_t)target_position != 0 && Point_AreEqual(item->position, target_position) == 0) {
        sound_code = 10;
    }
    ((struct ObjUntyped *)((int32_t)sound_code))->Audio_StartSoundForCode();

    if (g_game->network_role != 0 || g_game->boot_camp_active != 0) {
        return ArmyItem_IssueSelectedOrder((struct Sarge *)item, (int32_t)order_type, target_position,
                         (struct Sarge *)(uintptr_t)target_address, a5);
    }

    eax = (uint32_t)army->items_end;
    if ((uint32_t)army->items_begin >= (uint32_t)army->items_end) {
        return eax;
    }

    cur = army->items_begin;
    do {
        eax = (eax & 0xffffff00u) | cur->pending_count;
        if (cur->pending_count == 0) {
            eax = cur->deployment_state;
            if (eax != 0 && eax != 6 && eax != 1) {
                eax = ArmyItem_IssueSelectedOrder((struct Sarge *)cur, (int32_t)order_type, target_position,
                                (struct Sarge *)(uintptr_t)target_address, a5);
            }
        }
        cur++;
    } while ((uint32_t)cur < (uint32_t)army->items_end);

    return eax;
}

/* 0x41b270 */
uint32_t AM_FASTCALL ArmyItem_IssueSelectedOrder(struct Sarge *item, int32_t order_type, uint32_t target_position, struct Sarge *target_object, uint32_t a5)
{
    struct Sarge *esi;
    uint32_t order_position;
    uint32_t target_mode;

    if (item == NULL) {
        return 0;
    }

    if (item->action_pending == 0 || item->action_pending == 6 || item->action_pending < 2) {
        return (uint32_t)item->action_pending;
    }

    if (order_type == 3) {
        esi = ((struct ObjUntyped *)((int32_t)(OBJID_ARMY_PLUS1(item->object_id) - 1)))->Army_GetSarge();
        order_position = g_emptyPosition;
    } else {
        esi = target_object;
        order_position = target_position;
    }

    if (esi != NULL && ((struct ObjUntyped *)(esi->cell))->Map_IsCellBlocked() != 0 && OBJID_TYPE(esi->object_id) != OBJ_TYPE_SARGE) {
        order_position = esi->position;
    }

    target_mode = (order_type == 2) ? 3 : 2;

    return ArmyItem_SetOrder((int32_t)(intptr_t)item, order_type, order_position, (int32_t)(intptr_t)esi, 1, target_mode, target_mode,
                     0xfffffffeu, 0);
}

/* 0x41b310 */
void Armies_UpdateOrdersAndSightings(void)
{
    g_armyUpdateTimeMs = (uint32_t)g_game->simulation_time_ms;
    if (g_game->substate != PLAY_SETUP_SUB_STATE)
        Armies_RefreshTargets();
    Armies_NopBracket();
    Armies_UpdateItemDeploymentStates();
    Armies_UpdateWaypointDeadlines();
    Armies_UpdateTrooperTargets();
    Armies_CleanupTargetsAndUpdateTroopers();
    Armies_RecordSightings();
    Armies_NopBracket();
}

/* 0x41b350 */
uint32_t ArmyItem::Deactivate(void)
{
    struct ArmyItem * item_to_deactivate = this;

    struct Army *army;
    struct ArmyItem *item;
    struct ArmyItem *items_begin;
    struct ArmyItem *items_end;
    uint32_t pos;

    item_to_deactivate->deployment_state = 0;

    pos = (uint32_t)item_to_deactivate->position;
    memcpy(item_to_deactivate->stored_position, &pos, sizeof pos);

    Object_SetPositionAndNotifyScripts((uint32_t)item_to_deactivate, (uint32_t)&g_emptyPosition);
    ((struct SightedObject *)((struct SightedObject *)item_to_deactivate))->Event_DispatchObjectRemoval();

    item_to_deactivate->follow_target = 0;

    if ((uint32_t)item_to_deactivate != g_selectedItem) {
        return g_selectedItem;
    }

    g_selectedItem = 0;

    army = Army_Get((int32_t)OBJID_ARMY_PLUS1((uint32_t)item_to_deactivate->object_id) - 1);
    items_begin = army->items_begin;
    items_end = army->items_end;

    if (items_begin < items_end) {
        item = items_begin;
        for (;;) {
            if ((int32_t)item->deployment_state >= 2 && item->pending_count == 0) {
                g_selectedItem = (uint32_t)item;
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
uint32_t ArmyItem::ReturnToRoster(void)
{
    struct ArmyItem * item = this;

    int32_t target_node = item->link_object;
    item->deployment_state = 1;
    item->follow_target = 0;

    if (target_node != 0) {
        Armies_NopBracket();
        ((struct ObjUntyped *)((void *)item->link_object))->NodeList_UnlinkOwner();
        item->link_object = 0;
        Armies_NopBracket();
    }

    for (int32_t i = 0; i <= item->last_trooper_index; i++) {
        ((struct Trooper *)((int32_t)item->troopers[i]))->ArmyItem_FreeActionState();
    }

    return Object_SetPositionAndNotifyScripts((uint32_t)item, (uint32_t)&g_emptyPosition);
}

/* 0x41b440 */
void Army::ReleaseItems(void)
{
    struct Army * army = this;
    if (army->cell_buffer != NULL) {
        lib_free(army->cell_buffer);
        army->cell_buffer = NULL;
    }
    for (struct ArmyItem *it = army->items_begin; it < army->items_end; it++)
        ((struct ArmyItem *)(it))->Release();
}

/* 0x41b480 */
void Sprites_ReleaseUnitCatalogs(void)
{
    if (g_unitSpritesLoaded == 0)
        return;
    for (int group = 0; group < 8; group++) {
        for (int k = 0; k < 10; k++) {
            ((struct CSpriteCatalog *)(g_trooperSpriteCatalogs[group * 10 + k]))->SpriteCatalog_Release();
            g_trooperSpriteCatalogs[group * 10 + k] = NULL;
        }
        if (g_trooperAnimationTables[group] != NULL)
            ((struct AnimationSequenceTable *)(g_trooperAnimationTables[group]))->SequenceTable_ClearEntries();
    }
    g_unitSpritesLoaded = 0;
}

/* 0x41b4e0 */
uint32_t Armies_Nop2(void)
{
    return 0;
}

/* 0x41b4f0 */
uint32_t Armies_Nop3(void)
{
    return 0;
}

/* 0x41b500 */
uint32_t Army_FindNextWithFirstDwordSetLoop(void)
{
    int32_t army_index = 0;
    do {
        struct Army *army = Army_Get(army_index);
        uint32_t items_begin = (uint32_t)army->items_begin;
        uint32_t items_end = (uint32_t)army->items_end;
        while (items_begin >= items_end) {
            items_begin += 0x2c4;
        }
        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextActive();
    } while (army_index < ARMY_COUNT);
    return (uint32_t)army_index;
}

/* 0x41b530 */
int32_t ObjUntyped::ArmyItem_GetTrooperSlotCount(void)
{
    int32_t item_address = (int32_t)this;
    struct ArmyItem *self = (struct ArmyItem *)item_address;
    return self->last_trooper_index + 1;
}

/* 0x41b540 */
int32_t ArmyItem::GetMaxWeaponRange(void)
{
    struct ArmyItem * item = this;
    int32_t max_range = 0;
    for (int32_t i = 0; i <= item->last_trooper_index; i++) {
        int32_t trooper_range = (int32_t)((struct ObjUntyped *)(item->troopers[i]))->Object_GetWeaponRange();
        if (trooper_range > max_range)
            max_range = trooper_range;
    }
    return max_range;
}

/* 0x41b590 */
struct Trooper * AM_FASTCALL ArmyItem_FindNearestLivingTrooper(struct ArmyItem *item, void *p)
{
    struct Trooper *best = NULL;
    int32_t nearest_distance = 1000000;
    for (int32_t i = 0; i <= item->last_trooper_index; i++) {
        struct Trooper *o = item->troopers[i];
        if (o->hit_points > 0) {
            int32_t trooper_distance = Math_ApproximatePointDistance(p, o->position);
            if (trooper_distance < nearest_distance) {
                nearest_distance = trooper_distance;
                best = o;
            }
        }
    }
    return best;
}

/* 0x41b610 */
uint32_t AM_FASTCALL ArmyItem_GetTrooperHealthBand(int32_t item_address, uint32_t trooper_selector)
{

    struct ArmyItem *army = (struct ArmyItem *)item_address;

    if (army == NULL) {
        return 0;
    }

    int32_t last = army->last_trooper_index;
    if (last < 0) {
        return 0;
    }

    for (int32_t i = 0; i <= last; i++) {
        struct Trooper *unit = army->troopers[i];
        if ((((uint32_t)unit->object_id) & 7) != trooper_selector) {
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
struct ArmyItem * ObjUntyped::Army_FindItemById(void)
{
    uint32_t id = (uint32_t)this;
    int32_t army_index;
    struct Army *army;
    struct ArmyItem *item;
    uint32_t item_number;

    army_index = (int32_t)OBJID_ARMY_PLUS1((int32_t)id) - 1;
    if (g_armies[army_index].active == 0) {
        return NULL;
    }

    army = Army_Get(army_index);
    if (army->items_begin == NULL) {
        return NULL;
    }

    item_number = id & 0xffff;
    item = army->items_begin + ((int32_t)item_number - 1);
    if ((item->object_id & 0xffff) == item_number) {
        return item;
    }
    return NULL;
}

/* 0x41b700 */
int32_t AM_FASTCALL Army_CollectReserveItemIds(uint32_t army_index, int32_t slot_index, void *item_ids)
{
    struct Army *army;
    struct ArmyItem *cur;
    uint32_t *id_cursor;
    int32_t ids_written;

    army = Army_Get(army_index);
    id_cursor = (uint32_t *)item_ids;
    ids_written = 0;
    cur = army->slot_bounds[slot_index];
    if (cur >= army->slot_bounds[slot_index + 8]) {
        return ids_written;
    }
    do {
        if (cur->deployment_state == 1 && cur->is_paratrooper == 0) {
            *id_cursor = cur->object_id;
            id_cursor++;
            ids_written++;
        }
        cur++;
    } while (cur < army->slot_bounds[slot_index + 8]);
    return ids_written;
}

/* 0x41b750 */
int32_t AM_FASTCALL Army_CollectReserveParatrooperIds(uint32_t army_index, void *item_ids)
{

    struct Army *army = Army_Get(army_index);
    struct ArmyItem *cur = (struct ArmyItem *)army->paratrooper_begin;
    struct ArmyItem *end = (struct ArmyItem *)(uintptr_t)army->paratrooper_end;
    int32_t ids_written = 0;
    uint32_t **id_cursor = (uint32_t **)item_ids;

    while (cur < end) {
        if (cur->deployment_state == 1 && cur->is_paratrooper != 0) {
            uint32_t item_id = cur->object_id;
            ids_written++;
            *id_cursor = (uint32_t *)item_id;
            id_cursor++;
        }
        cur++;
    }

    return ids_written;
}

/* 0x41b7a0 */
struct ArmyItem * AM_FASTCALL Army_ClaimReserveItem(int32_t army_index, int32_t slot_index)
{
    struct Army *army = Army_Get(army_index);
    struct ArmyItem *item = army->slot_bounds[slot_index];
    struct ArmyItem *end = army->slot_bounds[slot_index + 8];

    if (item >= end) {
        return NULL;
    }
    while (item < end) {
        if (item->deployment_state == 1 && item->is_paratrooper == 0 && item->deploy_position_x == 0) {
            item->deploy_position_x = 1;
            return item;
        }
        item++;
    }
    return NULL;
}

/* 0x41b800 */
uint32_t ObjUntyped::Army_FindReserveParatrooper(void)
{
    uint32_t army_index = (uint32_t)this;
    struct Army *army;
    struct ArmyItem *item;
    struct ArmyItem *end;

    army = Army_Get(army_index);
    item = army->paratrooper_begin;
    end = (struct ArmyItem *)(uintptr_t)army->paratrooper_end;

    while (item < end) {
        if (item->deployment_state == 1 && item->is_paratrooper != 0)
            return (uint32_t)(uintptr_t)item;
        item++;
    }

    return 0;
}

/* 0x41b840 */
int32_t AM_FASTCALL Army_CountSlotItems(uint32_t army_index, int32_t slot_index)
{
    struct Army *army;
    uint32_t *army_words;
    int32_t slot_bytes;

    army = Army_Get(army_index);
    if (slot_index == 0) {
        return army->item_count;
    }
    army_words = (uint32_t *)(void *)army;
    slot_bytes = (int32_t)(army_words[slot_index + 11] - army_words[slot_index + 3]);
    return slot_bytes / 708;
}

/* 0x41b880 */
uint32_t ObjUntyped::Army_FindNextSelectableItem(void)
{
    uint32_t current_item_address = (uint32_t)this;
    struct ArmyItem *current = (struct ArmyItem *)(uintptr_t)current_item_address;
    struct Army *army;
    struct ArmyItem *p;

    army = Army_Get(0);
    for (p = army->items_begin; p < army->items_end; p++) {
        if (p > current && (int32_t)p->deployment_state >= 2 && p->pending_count == 0)
            return (uint32_t)(uintptr_t)p;
    }
    for (p = army->items_begin; p < army->items_end; p++) {
        if ((int32_t)p->deployment_state >= 2 && p->pending_count == 0)
            return (uint32_t)(uintptr_t)p;
    }
    return 0;
}

/* 0x41b8e0 */
int32_t ObjUntyped::Army_FindNextObjectAtGameTime(void)
{
    void * previous_object = (void *)this;
    struct ArmyItem *this_ptr = (struct ArmyItem *)previous_object;
    int32_t resume_army;
    int32_t army_index = 0;

    for (;;) {
        resume_army = 1;
        if (this_ptr != NULL) {
            resume_army = OBJID_ARMY_PLUS1((int32_t)this_ptr->object_id) - 1;
        }

        for (;;) {
            if (army_index != 0 && army_index >= resume_army) {
                struct Army *army = Army_Get(army_index);

                if (army_index != resume_army) {
                    struct Sarge *obj = ((struct ObjUntyped *)(army_index))->Army_GetSarge();
                    if ((uint32_t)(uintptr_t)obj <= (uint32_t)(uintptr_t)this_ptr &&
                        obj->first_sighting_slot == (int32_t)g_game->simulation_time_ms) {
                        return (int32_t)(uint32_t)(uintptr_t)obj;
                    }
                    resume_army = army_index;
                } else {
                    struct ArmyItem *item = army->items_begin;
                    struct ArmyItem *end = army->items_end;

                    while ((uint32_t)(uintptr_t)item < (uint32_t)(uintptr_t)end) {
                        if ((uint32_t)(uintptr_t)item > (uint32_t)(uintptr_t)this_ptr &&
                            (item->deployment_state == 3 || item->deployment_state == 4 ||
                             item->deployment_state == 5) &&
                            item->time_ms == (int32_t)g_game->simulation_time_ms) {
                            return (int32_t)(uint32_t)(uintptr_t)item;
                        }
                        item++;
                    }
                }
            }

            army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextActive();
            if (army_index >= 4) {
                break;
            }
        }

        if (this_ptr == NULL) {
            return 0;
        }
        this_ptr = NULL;
        army_index = 0;
    }
}
