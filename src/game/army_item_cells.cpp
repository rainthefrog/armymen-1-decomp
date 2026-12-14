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
#include "army.h"

/* 0x41b990 */
uint32_t AM_FASTCALL ArmyItem_SetOrder(int32_t item_address, int32_t order_type, uint32_t target_position, int32_t target_address, uint32_t idle_order, uint32_t travel_target_mode, uint32_t arrival_target_mode, uint32_t event_argument, uint32_t event_id)
{
    struct ArmyItem *item = (struct ArmyItem *)item_address;
    uint32_t order_position;
    uint32_t target_cell;
    struct Sarge *army;
    char target_description[200];

    if (item == NULL)
        return 0;
    if (item->deployment_state == 0 || item->deployment_state == 6)
        return item->deployment_state;
    item->arrival_pending = 0;
    if ((int32_t)item->deployment_state < 2)
        return item->deployment_state;
    if (item->deployment_state == 2 && item->vehicle->requested_speed != 0)
        return item->follow_target;

    army = ((struct ObjUntyped *)(OBJID_ARMY_PLUS1((int32_t)item->object_id) - 1))->Army_GetSarge();
    if (order_type == 3 && item->vehicle != NULL && army != NULL &&
        army->vehicle == item->vehicle)
        return (uint32_t)army;

    if (item->deployment_state == 2)
        Object_SetPositionAndNotifyScripts((uint32_t)item, (uint32_t)&item->vehicle->packed_point);

    if ((uint16_t)target_position != 0) {
        target_position = ((struct ArmyItem *)(item))->BacktrackBlockedTarget(target_position);
        if ((uint16_t)target_position != 0)
            target_position = ((struct ArmyItem *)(item))->AdjustReservedPosition(target_position);
    }
    order_position = target_position;

    if (g_targetTraceToggle != 0 && target_address != 0)
        lib_sprintf(target_description, g_stringFormat, ((struct ArmyItem *)((void *)target_address))->Object_FormatDescription());

    item->idle_order = idle_order;
    item->order_type = order_type;
    item->travel_target_mode = travel_target_mode;
    item->target_mode_at_cell = arrival_target_mode;
    item->waypoint_deadline_ms = 0;
    target_cell = (uint32_t)(((int16_t)(order_position >> 16) >> 4) * (int32_t)g_mapCellWidth + ((int16_t)order_position >> 4));
    item->order_target_cell = target_cell;
    if ((uint16_t)order_position != 0)
        order_position = ((struct ObjUntyped *)(target_cell))->Grid_GetCellCenter();
    item->order_target_position = order_position;
    item->order_target_address = target_address;
    item->event_argument = event_argument;
    item->event_id = event_id;
    item->at_order_cell = 0;
    item->path_target_position = g_emptyPosition;
    item->order_idle_storage = g_emptyPosition;
    if (item->deployment_state == 2)
        ArmyItem_ExitVehicle(item, 0, g_emptyPosition);

    if (item->cell != item->order_target_cell)
        return item->order_target_cell;
    item->at_order_cell = 1;
    item->arrival_pending = 1;
    return 1;
}

/* 0x41bb80 */
uint32_t ArmyItem::FindTrooperPlacement(uint32_t deploy_position)
{
    struct ArmyItem * item = this;

    for (int i = 0; i < 9; i++) {
        uint16_t position_x = (uint16_t)((uint16_t)deploy_position + (uint16_t)g_trooperPlacementOffsets[i][0]);
        uint16_t position_y = (uint16_t)((uint16_t)(deploy_position >> 16) + (uint16_t)g_trooperPlacementOffsets[i][1]);
        int32_t cell = ((int32_t)((int16_t)position_y >> 4)) * (int32_t)(uint32_t)g_mapCellWidth
                     + (int32_t)((int16_t)position_x >> 4);

        if (((struct ObjUntyped *)(cell))->Map_IsCellBlocked() != 0) {
            continue;
        }

        int free_cell = 1;
        int32_t last_idx = item->last_trooper_index;
        for (int32_t j = 0; j <= last_idx; j++) {
            if (cell == item->troopers[j]->cell) {
                free_cell = 0;
                break;
            }
        }

        if (free_cell) {
            return (uint32_t)position_x | ((uint32_t)position_y << 16);
        }
    }

    return deploy_position;
}

/* 0x41bc40 */
uint32_t Sprites_LoadUnitCatalogs(void)
{
    char unit_directory[32];
    char catalog_path[32];
    int32_t progress = 0xe10;
    int32_t i, j, k;

    lib_sprintf(unit_directory, g_unitDirectoryFormat, g_objectArchiveDirectory);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)unit_directory))->DriveManager_ChdirDotThenPath();

    for (i = 0; i < 8; i++) {
        int32_t type_count = 0;
        int32_t catalog_progress;

        for (k = 0; k < ARMY_COUNT; k++) {
            type_count += g_armySlots[k].item_counts[i];
        }
        type_count += (int8_t)g_extraSpriteTypeCounts[i];
        if (type_count == 0 || g_trooperAnimationTables[i] == NULL) {
            continue;
        }

        catalog_progress = progress;
        progress += 0x3b6;
        for (j = 0; j < 10; j++) {
            int32_t sprite_catalog;

            lib_sprintf(catalog_path, g_pathJoinFormat, (uint32_t)((struct ObjUntyped *)(i))->Trooper_GetTypeName(), g_spriteCatalogNames[j]);
            sprite_catalog = SpriteCatalog_LoadFile(catalog_path, 0x80);
            if (sprite_catalog != 0) {
                CSpriteCatalog_ForwardSlotBuild((uint32_t)sprite_catalog, (uint32_t)(uintptr_t)g_trooperAnimationTables[i]);
                g_trooperSpriteCatalogs[i * 10 + j] = (void *)(uintptr_t)sprite_catalog;
            }
            Progress_DrawBar(catalog_progress, 0x4e20);
            catalog_progress += 0x5f;
        }
        {
            struct SlotTable *first = (struct SlotTable *)g_trooperAnimationTables[0];

            ((struct ObjUntyped *)(i))->Trooper_GetTypeName();
            ((struct SlotTable *)((struct SlotTable *)g_trooperAnimationTables[i]))->BorrowMissingPayloads(first);
        }
    }
    return 0;
}

/* 0x41bd90 */
uint32_t AM_FASTCALL ArmyItem_Reset(uint32_t army_index, uint32_t item_type, int32_t item_address)
{
    struct ArmyItem *item = (struct ArmyItem *)(uintptr_t)item_address;

    ArmyItem_Init((int32_t)army_index, (struct ArmyItem *)((int32_t)item_address), item_type);
    item->time_ms = -1;
    item->second_fire_time = -1;
    item->third_fire_time = -1;
    item->fourth_fire_time = -1;
    return 0xffffffffu;
}

/* 0x41bdb0 */
uint32_t AM_FASTCALL ArmyItem_Init(int32_t army_index, struct ArmyItem *item, uint32_t item_type)
{
    int32_t roster_byte_offset;
    int32_t item_index;

    roster_byte_offset = (int32_t)((uint32_t)(uintptr_t)item - (uint32_t)(uintptr_t)g_armies[army_index].items_begin);
    item_index = roster_byte_offset / (int32_t)sizeof(struct ArmyItem);

    Object_SetPackedId(item, (uint32_t)army_index, 1, item_type, (uint32_t)item_index);

    item->deployment_state = 1;
    item->direction = 0;
    item->unused_014 = 0;
    item->order_type = 0;
    item->order_target_address = 0;
    item->order_target_cell = 0;
    item->order_target_position = g_emptyPosition;
    item->is_paratrooper = 0;
    item->cell = 0;
    item->position_x = 0;
    item->position_y = 0;

    return 0;
}

/* 0x41be40 */
uint32_t AM_FASTCALL ArmyItem_CreateTroopers(struct Sarge *item, int32_t trooper_count_override)
{
    int32_t item_type = OBJID_SUBTYPE((int32_t)item->object_id) - 1;
    struct UnitRecord *rec = &((struct UnitRecord *)g_trooperCompositions)[item_type];
    int32_t count = rec->trooper_count;
    if (trooper_count_override != 0) {
        count = trooper_count_override;
    }

    item->hit_points = 0;
    item->max_hit_points = 0;
    item->action = 0;
    item->last_trooper_index = -1;
    item->idle_action = 0;

    for (int32_t i = 0; i < count; i++) {
        void *trooper_storage = (void *)(uintptr_t)lib_malloc(0x2f0);
        uint32_t type = (rec->use_alternate_type[i] != 0) ? rec->alternate_type : rec->trooper_type;
        Trooper_InitForArmyItem((unsigned int *)((uint32_t)(uintptr_t)item), (struct Trooper *)(trooper_storage), (int32_t)type);
    }

    return 0;
}

/* 0x41bec0 */
void ArmyItem::Release(void)
{
    struct ArmyItem * item = this;
    ((struct ObjUntyped *)((int32_t)item))->Object_FreeName();
    for (int32_t i = 0; i <= item->last_trooper_index; i++) {
        struct Trooper *o = item->troopers[i];
        if (o != NULL) {
            ((struct Trooper *)((int32_t)o))->FreeActionState();
            lib_free(o);
            item->troopers[i] = NULL;
        }
    }
    item->last_trooper_index = -1;
    ((struct ObjUntyped *)((int32_t)item))->ArmyItem_UnlinkTargetNode();
}

/* 0x41bf30 */
uint32_t ObjUntyped::ArmyItem_UnlinkTargetNode(void)
{
    int32_t item_address = (int32_t)this;
    struct Game *game = (struct Game *)item_address;
    if (game->sfx_enabled != 0) {
        Armies_NopBracket();
        ((struct ObjUntyped *)((void *)game->sfx_enabled))->NodeList_UnlinkOwner();
        game->sfx_enabled = 0;
        Armies_NopBracket();
    }
    return 0;
}

/* 0x41bf60 */
uint32_t Armies_UpdateItemDeploymentStates(void)
{
    int32_t army_index;
    struct Army *army;
    struct ArmyItem *item;
    int32_t state;
    uint32_t target_in_range;

    army_index = 0;
    do {
        army = Army_Get(army_index);
        item = army->items_begin;
        while (item < army->items_end) {
            state = (int32_t)item->deployment_state;
            if (state >= 2 && state != 6) {
                if (state != 2) {
                    target_in_range = ((struct ArmyItem *)((int32_t)item))->IsTargetInRange();
                    state = (target_in_range != 0) + 4;
                }
                item->deployment_state = (uint32_t)state;
            }
            item++;
        }
        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextControlled();
    } while (army_index < ARMY_COUNT);

    return (uint32_t)army_index;
}

/* 0x41bfc0 */
uint32_t ArmyItem::IsTargetInRange(void)
{
    struct ArmyItem * item = this;

    struct ObjectHeader *target = item->target_object;
    if (target == NULL)
        return 0;

    uint32_t state = item->at_order_cell != 0
                   ? item->target_mode_at_cell : (uint32_t)item->travel_target_mode;
    if (state == 0 ||
        (state == 1 && item->deploy_time_ms + 10000u < g_game->simulation_time_ms))
        return 0;

    if (item->order_type == 3) {
        struct ObjectHeader *object = item->order_target_object;
        if (object == NULL) {
            item->arrival_pending = 1;
            ArmyItem_SetOrder((int32_t)(intptr_t)item, 1, item->position, 0,
                      1, 2, item->target_mode_at_cell, (uint32_t)-2, 0);
            return 0;
        }

        int32_t cell_distance = Map_ApproximateCellDistance(item->cell,
                                                       object->cell_index);
        if (item->troopers[item->lead_trooper_index]->combat_phase != 1) {
            int32_t follow_radius;
            if (item->deployment_state == 5) {
                const uint32_t *follow_radius_ptr = &g_engagedFollowRadius;
                follow_radius = (int32_t)*follow_radius_ptr;
            } else {
                const uint32_t *follow_radius_ptr = &g_followRadius;
                follow_radius = (int32_t)*follow_radius_ptr;
            }
            if (cell_distance > follow_radius)
                return 0;
        }
    }

    int32_t distance = Math_ApproximatePointDistance(&item->position,
                                                      &target->position);
    uint32_t target_range = ((struct ObjUntyped *)(target))->Object_GetWeaponRange();
    int32_t item_range = ((struct ArmyItem *)(item))->GetMaxWeaponRange();

    state = item->at_order_cell != 0
          ? item->target_mode_at_cell : (uint32_t)item->travel_target_mode;
    if (state == 8)
        return 0;

    return distance <= (int32_t)(target_range + 64u) ||
           distance <= (int32_t)((uint32_t)item_range + 16u);
}

/* 0x41c120 */
uint32_t ObjectHeader::Object_GetFreePosition(void)
{
    struct ObjectHeader * object = this;
    uint32_t pos;
    int32_t cell;

    if (object == NULL)
        return g_emptyPosition;
    pos = object->position;
    cell = (int16_t)((int16_t)(pos >> 16) >> 4) * (int32_t)g_mapCellWidth + (int16_t)((int16_t)pos >> 4);
    if (((struct ObjUntyped *)(cell))->Map_IsCellBlocked() == 0)
        return pos;
    return ((struct ObjUntyped *)(Map_FindCellInSquareRings((uint32_t)object, object->cell_index, 10, am_fnaddr_of(&ObjUntyped::Map_AcceptCellWithoutVehicle))))->Grid_GetCellCenter();
}

/* 0x41c190 */
uint32_t ObjUntyped::Object_FindFreeOffsetPosition(void)
{
    int32_t object_address = (int32_t)this;
    struct ArmyItem *esi = (struct ArmyItem *)object_address;

    if (esi == NULL) {
        return g_emptyPosition;
    }

    int32_t object_position = esi->position;
    uint32_t object_cell = esi->cell;
    uint32_t offset_direction = object_cell & 3;

    int16_t position_x = (int16_t)(object_position & 0xFFFF);
    int16_t position_y = (int16_t)((object_position >> 16) & 0xFFFF);

    if (offset_direction == 0) {
        position_x += 0x20;
    } else if (offset_direction == 1) {
        position_y += 0x20;
    } else if (offset_direction == 2) {
        position_x += 0xFFE0;
    } else {
        position_y += 0xFFE0;
    }

    uint32_t offset_position = ((uint32_t)(uint16_t)position_y << 16) | (uint32_t)(uint16_t)position_x;

    int32_t arg = ((int16_t)(position_y >> 4)) * (int32_t)(uint16_t)g_mapCellWidth
                + (int16_t)(position_x >> 4);

    if (((struct ObjUntyped *)((uint32_t)arg))->Map_IsCellBlocked() == 0) {
        return offset_position;
    }

    uint32_t free_cell = Map_FindCellInSquareRings((uint32_t)esi, object_cell, 10, &ObjUntyped::Map_AcceptCellWithoutVehicle);
    return ((struct ObjUntyped *)(free_cell))->Grid_GetCellCenter();
}

/* 0x41c230 */
uint32_t Armies_UpdateWaypointDeadlines(void)
{
    int32_t army_index;
    struct Army *army;
    struct ArmyItem *item;
    struct ArmyItem *items_end;
    uint32_t state;

    army_index = 0;
    do {
        army = Army_Get(army_index);
        item = army->items_begin;
        items_end = army->items_end;
        while (item < items_end) {
            if (item->waypoint_deadline_ms != 0 &&
                (uint32_t)item->waypoint_deadline_ms < g_game->last_tick_ms) {
                item->waypoint_deadline_ms = 0;
                item->arrival_pending = 1;
            }
            state = item->deployment_state;
            if (state == 3 || state == 4 || state == 5) {
                if (state == 5) {
                    g_lastEngagedItem = (uint32_t)(uintptr_t)item;
                } else if (state != 2) {
                    ((struct ArmyItem *)(item))->RequestOrderWaypoint();
                }
            }
            item++;
        }
        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextControlled();
    } while (army_index < ARMY_COUNT);

    return (uint32_t)army_index;
}

/* 0x41c2c0 */
void ArmyItem::RequestOrderWaypoint(void)
{
    struct ArmyItem * item = this;
    uint32_t waypoint_target;
    waypoint_target = (uint32_t)item;

    if (item->at_order_cell == 0) {
        if (item->travel_target_mode == 8 && item->target_address != 0) {
            waypoint_target = ((struct ArmyItem *)((int32_t)item))->FindFarthestFreeCellCenter();
            if ((uint16_t)waypoint_target != 0) {
                goto	send;
            }
        }
        if (item->order_target_address != 0) {
            waypoint_target = (uint32_t)((struct ArmyItem *)(item))->RefreshOrderTargetPosition();
        } else if ((uint16_t)item->order_target_position != 0) {
            waypoint_target = item->order_target_position;
            if (item->cell == item->order_target_cell) {
                if (item->pending_count == 0 && OBJID_ARMY_PLUS1((int32_t)item->object_id) == 1) {
                    ((struct ObjUntyped *)(8))->Audio_StartSoundForCode();
                }
                item->at_order_cell = 1;
                item->arrival_pending = 1;
            }
        }
    }

    if (item->at_order_cell != 0) {
        if (item->order_type == 3) {
            item->at_order_cell = 0;
            item->deployment_state = 3;
        }
        if (item->target_mode_at_cell == 3) {
            if (item->order_target_address != 0) {
                waypoint_target = (uint32_t)((struct ArmyItem *)(item))->RefreshOrderTargetPosition();
            } else {
                waypoint_target = ((struct ArmyItem *)((int32_t)item))->GetAttackDestination();
            }
            if (Point_AreEqual((uint32_t)item->position, waypoint_target) != 0) {
                item->deployment_state = 3;
                goto	send;
            }
        } else if (item->target_mode_at_cell == 8) {
            if (item->target_address != 0) {
                waypoint_target = ((struct ArmyItem *)((int32_t)item))->FindFarthestFreeCellCenter();
            } else {
                item->deployment_state = 3;
                waypoint_target = ((struct ArmyItem *)((int32_t)item))->GetDefenseDestination();
            }
            goto	send;
        } else {
            int32_t target_cell;
            waypoint_target = ((struct ArmyItem *)((int32_t)item))->GetDefenseDestination();
            target_cell = (int32_t)(int16_t)((int16_t)(waypoint_target >> 16) >> 4) * (int32_t)g_mapCellWidth
                 + (int32_t)(int16_t)((int16_t)waypoint_target >> 4);
            if (item->cell == (uint32_t)target_cell) {
                item->deployment_state = 3;
                goto	send;
            }
        }
        item->path.arrived = 0;
    }

send:
    item->path_target_position = waypoint_target;
    PathFollower_SetTargetAndGetWaypoint(&item->path, 0x40, waypoint_target, (uint32_t)item->position,
              (uint32_t)(int32_t)item->direction);
    if (item->path.waypoint_x == 0) {
        item->deployment_state = 3;
        if (item->path.arrived == 0 && item->waypoint_deadline_ms == 0) {
            item->waypoint_deadline_ms = (int32_t)(g_game->last_tick_ms + 3000);
        }
    }
}

/* 0x41c490 */
uint32_t ArmyItem::GetAttackDestination(void)
{
    struct ArmyItem * item = this;
    struct Sprite *sprite = (struct Sprite *)item->target_address;

    if (item->sprite != NULL && sprite != NULL) {
        int32_t cell_x = (int16_t)(uint16_t)(item->order_target_position & 0xffff) >> 4;
        int32_t cell_y = (int16_t)(uint16_t)(item->order_target_position >> 16) >> 4;
        uint32_t cell = (uint32_t)cell_y * (uint32_t)(uint16_t)g_mapCellWidth + (uint32_t)cell_x;
        int32_t target_distance = Map_ApproximateCellDistance(sprite->message_id, cell);
        if (target_distance <= (int32_t)g_attackRadius) {
            return (uint32_t)sprite->current_image;
        }
    }
    return item->order_target_position;
}

/* 0x41c500 */
uint32_t ArmyItem::GetDefenseDestination(void)
{
    struct ArmyItem * item = this;
    struct Sprite *sprite = (struct Sprite *)item->target_address;
    if (item->sprite != NULL && sprite != NULL) {
        int32_t cell_x = (int16_t)((int16_t)(item->order_target_position & 0xffff) >> 4);
        int32_t cell_y = (int16_t)((int16_t)(item->order_target_position >> 16) >> 4);
        uint32_t cell = (uint32_t)cell_y * (uint32_t)(uint16_t)g_mapCellWidth + (uint32_t)cell_x;
        int32_t target_distance = Map_ApproximateCellDistance(sprite->message_id, cell);
        if (target_distance <= (int32_t)g_combatCellRange) {
            return (uint32_t)sprite->current_image;
        }
    }
    return item->order_target_position;
}

/* 0x41c570 */
uint32_t ArmyItem::FindFarthestFreeCellCenter(void)
{
    struct ArmyItem * item = this;
    struct Sarge *obj = (struct Sarge *)item->target_object;
    if (obj->hit_points == 0) {
        return g_emptyPosition;
    }

    int32_t army_index = (int32_t)OBJID_ARMY_PLUS1(item->object_id) - 1;
    if (Object_HasArmySighting(army_index, obj) == 0) {
        return g_emptyPosition;
    }

    obj = (struct Sarge *)item->target_object;
    if (Math_ApproximatePointDistance(&obj->position, &item->position) > 0xbe) {
        return g_emptyPosition;
    }

    obj = (struct Sarge *)item->target_object;
    g_distanceOriginCell = (uint32_t)obj->cell;
    g_farthestCell = item->cell;
    g_farthestCellDistance = (uint32_t)Map_ApproximateCellDistance(g_distanceOriginCell, g_farthestCell);
    Map_FindCellInSquareRings((uint32_t)item, item->cell, 10, am_fnaddr_of(&ObjUntyped::Map_RecordFarthestFreeCell));
    return ((struct ObjUntyped *)(g_farthestCell))->Grid_GetCellCenter();
}

/* 0x41c600 */
uint32_t ObjUntyped::Map_RecordFarthestFreeCell(void)
{
    uint32_t cell = (uint32_t)this;
    uint32_t potential_target_cell;
    potential_target_cell = cell;
    uint32_t eax;
    eax = ((struct ObjUntyped *)(potential_target_cell))->Map_IsCellBlocked();
    if (eax != 0) {
        goto	end;
    }
    eax = Map_ApproximateCellDistance(potential_target_cell, g_distanceOriginCell);
    if (eax < g_farthestCellDistance) {
        goto	end;
    }
    g_farthestCellDistance = eax;
    g_farthestCell = potential_target_cell;
end:
    return 0;
}

/* 0x41c630 */
int32_t ArmyItem::RefreshOrderTargetPosition(void)
{
    struct ArmyItem * item = this;
    uint32_t potential_target_position;
    uint32_t adjusted_position;
    int32_t target_distance;
    int replace;
    struct ArmyItem *target;

    g_orderSearchItem = (uint32_t)item;
    potential_target_position = ((struct ObjUntyped *)((int32_t)item->order_target_address))->Object_FindFreeOffsetPosition();
    target_distance = Math_ApproximatePointDistance(&item->order_target_position, &potential_target_position);
    if ((uint16_t)potential_target_position != 0) {
        adjusted_position = ((struct ArmyItem *)((struct ArmyItem *)g_orderSearchItem))->AdjustReservedPosition(potential_target_position);
        if (Point_AreEqual(adjusted_position, potential_target_position) == 0) {
            target_distance = 1000;
            potential_target_position = adjusted_position;
        }
    }

    if ((uint16_t)item->order_target_position == 0) {
        replace = 1;
    } else {
        target = (struct ArmyItem *)item->order_target_address;
        if (OBJID_TYPE(target->object_id) == OBJ_TYPE_VEHICLE && item->order_type == 3)
            replace = target_distance > 0x180 && (lib_rand() & 0xf) == 1;
        else
            replace = target_distance > 0x80 && (lib_rand() & 0xf) == 1;
    }
    if (replace) {
        item->order_target_position = potential_target_position;
        item->order_target_cell = (int32_t)(int16_t)((int16_t)(potential_target_position >> 16) >> 4) * (int32_t)g_mapCellWidth
                          + (int16_t)((int16_t)potential_target_position >> 4);
    }

    if (Math_ApproximatePointDistance(&potential_target_position, &item->position) <= 0x3f) {
        target = (struct ArmyItem *)item->order_target_address;
        if (OBJID_ARMY_PLUS1(item->object_id) - 1 != OBJID_ARMY_PLUS1(target->object_id) - 1)
            return item->position;
    }

    potential_target_position = item->order_target_position;
    target = (struct ArmyItem *)item->order_target_address;
    if (target->hit_points != 0 &&
        Object_HasArmySighting((int32_t)OBJID_ARMY_PLUS1(item->object_id) - 1, (struct Sarge *)target) != 0)
        return (int32_t)potential_target_position;

    item->order_target_address = 0;
    item->at_order_cell = 0;
    potential_target_position = g_emptyPosition;
    if (item->order_type == 3) {
        item->arrival_pending = 1;
        ArmyItem_SetOrder((int32_t)item, 1, (uint32_t)item->position, 0, 1, 2, item->target_mode_at_cell,
                  0xfffffffe, 0);
    }
    return (int32_t)potential_target_position;
}

/* 0x41c7c0 */
uint32_t ObjUntyped::MapObject_CheckWeaponAndSendFire(void)
{
    int32_t object_address = (int32_t)this;
    struct MapObject *self = (struct MapObject *)(uintptr_t)object_address;
    struct Weapon *weapon = self->weapon;
    if (weapon == NULL || self->hit_points == 0 || g_cheatParalysis != 0)
        return 0;

    ((struct Weapon *)(weapon))->AdvanceReload();
    if (g_game->substate == PLAY_SETUP_SUB_STATE || weapon->use_count == 0 || ((struct Weapon *)(weapon))->IsReloaded() == 0)
        return 0;

    struct TargetNode *node = (struct TargetNode *)(uintptr_t)((struct ObjUntyped *)(object_address))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull();
    if (node == NULL)
        return 0;

    struct MapObject *target = (struct MapObject *)node->owner;
    if (target == NULL)
        return 0;

    int32_t result = Weapon_CheckRangeAndLine(
        weapon, (struct ObjectHeader *)self, target->cell_index);
    if (result <= 0)
        return 0;

    ((struct Sprite *)((struct Sprite *)weapon))->Weapon_ResetReload();
    return Object_FireAtTarget(self, target);
}

/* 0x41c840 */
uint32_t Armies_RefreshTargets(void)
{
    int32_t army_index = 0;
    int32_t checked_army_index;
    struct Army *army;
    struct ArmyItem *item;
    struct ArmyItem *end;
    int32_t map_object_index;

    checked_army_index = 0;
    do {
        ((struct ObjUntyped *)(checked_army_index))->NodeList_RefreshFlaggedNodes();
        checked_army_index = ((struct ObjUntyped *)(checked_army_index))->Army_FindNextControlled();
    } while (checked_army_index < ARMY_COUNT);

    TargetGrid_UpdateNodeTimers();
    Armies_NopBracket();

    army_index = 0;
    do {
        army = Army_Get(army_index);
        item = army->items_begin;
        end = army->items_end;
        while ((uintptr_t)item < (uintptr_t)end) {
            if (item->deployment_state == 3 || item->deployment_state == 4 || item->deployment_state == 5) {
                struct Vehicle *owner = (struct Vehicle *)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)item))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull();
                struct Trooper *obj = NULL;
                if (owner != NULL) {
                    obj = (struct Trooper *)(uintptr_t)owner->cell_index;
                }
                if (obj == NULL || obj->hit_points == 0) {
                    item->target_address = 0;
                } else {
                    Armies_NopBracket();
                    ArmyItem_SetTargetAndNotify(item, (uint32_t)(uintptr_t)obj);
                    Armies_NopBracket();
                }
            }
            item++;
        }

        map_object_index = 0;
        if ((int32_t)army->map_object_count > 0) {
            do {
                ((struct ObjUntyped *)(((uint32_t *)(uintptr_t)army->map_objects)[map_object_index]))->MapObject_CheckWeaponAndSendFire();
                map_object_index++;
            } while (map_object_index < (int32_t)army->map_object_count);
        }

        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextControlled();
    } while (army_index < ARMY_COUNT);
    return (uint32_t)army_index;
}

/* 0x41c920 */
void AM_FASTCALL ArmyItem_SetTargetAndNotify(struct ArmyItem *item, uint32_t target_address)
{
    uint32_t prev = item->announced_target;
    item->target_address = target_address;
    if (prev != target_address && item->pending_count == 0 && OBJID_ARMY_PLUS1(item->object_id) == 1) {
        item->announced_target = target_address;
        ((struct ObjUntyped *)(6))->Audio_StartSoundForCode();
    }
    if (item->sprite == (struct Sprite *)(1) && item->target_mode_at_cell == 3)
        item->order_target_address = target_address;
}

/* 0x41c980 */
static int32_t ObjectId_GetArmyIndex(uint32_t id) { return (int32_t)OBJID_ARMY_PLUS1(id) - 1; }

/* 0x41c980 */
uint32_t Armies_CleanupTargetsAndUpdateTroopers(void)
{
    int32_t army_index = 0;
    do {
        struct Army *army = Army_Get(army_index);
        struct Sarge *head = ((struct ObjUntyped *)(army_index))->Army_GetSarge();
        struct ArmyItem *item;
        for (item = army->items_begin; item < army->items_end; item++) {
            struct Vehicle *target, *sel;
            uint32_t recently_sighted;
            int32_t i, alive = 0;

            if ((int32_t)item->deployment_state < 2)
                continue;
            target = (struct Vehicle *)(uintptr_t)item->order_target_address;
            if (target != NULL && target->hit_points == 0) {
                item->order_target_address = 0;
                item->order_target_position = (uint32_t)item->position;
                if (item->order_type == 3) {
                    item->arrival_pending = 1;
                    ArmyItem_SetOrder((int32_t)(uintptr_t)item, 1, (uint32_t)item->position, 0, 1, 2,
                              item->target_mode_at_cell, 0xfffffffeu, 0);
                }
            }
            recently_sighted = Object_IsVisibleToArmy(0, item);
            if (item->last_trooper_index >= 0) {
                for (i = 0; i <= item->last_trooper_index; i++) {
                    struct Trooper *unit = item->troopers[i];
                    if (((struct ObjUntyped *)(ObjectId_GetArmyIndex((uint32_t)unit->object_id)))->Army_IsLocallyControlled() != 0
                        && unit->hit_points <= 0 && unit->movement_state != 2)
                        ((struct Trooper *)(unit))->PlayActionSound();
                    if (unit->hit_points > 0)
                        alive = 1;
                    if (recently_sighted == 0 || item->alert != 0)
                        unit->flags_0x4_image_bit30_0x8_seq63_64 |= 4;
                    else
                        unit->flags_0x4_image_bit30_0x8_seq63_64 &= 0xfb;
                }
            }
            if (!alive) {
                ((struct ObjUntyped *)((int32_t)(uintptr_t)item))->ArmyItem_UnlinkTargetNode();
                item->order_target_address = 0;
                item->order_target_position = (uint32_t)item->position;
                if (item->order_type == 3)
                    item->order_type = 1;
            }
            sel = NULL;
            target = (struct Vehicle *)(uintptr_t)item->order_target_address;
            if (target != NULL) {
                uint32_t target_type_index = OBJID_TYPE(target->object_id) - 1;
                if (target_type_index == OBJ_TYPE_VEHICLE - 1)
                    sel = target;
                else if (target_type_index == OBJ_TYPE_SARGE - 1)
                    sel = head->vehicle;
            }
            if (item->last_trooper_index == -1 && item->deployment_state != 0) {
                ((struct ArmyItem *)(item))->Deactivate();
            } else if (((struct ObjUntyped *)(ObjectId_GetArmyIndex(item->object_id)))->Army_IsLocallyControlled() != 0 && item->deployment_state != 2
                       && item->order_type == 3 && sel != NULL && sel->requested_speed == 0
                       && item->hit_points != 0 && ((struct ObjUntyped *)(sel))->Object_IsBoardableType() != 0
                       && Map_ApproximateCellDistance(sel->cell_index, item->cell) < 8) {
                return ArmyItem_EnterVehicle(item, (struct ArmyItem *)sel);
            }
            if (item->arrival_pending != 0 && item->hit_points != 0 && item->cell != 0) {
                item->arrival_pending = 0;
                ((struct ArmyItem *)(item))->CompleteArrivalEvent();
            } else {
                item->arrival_pending = 0;
            }
        }
        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextActive();
    } while (army_index < ARMY_COUNT);
    return (uint32_t)army_index;
}

/* 0x41cbd0 */
void ArmyItem::CompleteArrivalEvent(void)
{
    struct ArmyItem * item = this;
    uint32_t pending_event_arg = item->event_argument;
    item->event_argument = (uint32_t)-2;
    if (pending_event_arg == (uint32_t)-3) {
        item->pending_count--;
        if (g_selectedItem == 0 && item->pending_count == 0)
            g_selectedItem = ((struct ObjUntyped *)(0))->Army_FindNextSelectableItem();
    } else if (pending_event_arg != (uint32_t)-2) {
        Event_Post(item->event_id, pending_event_arg, item->object_id, 0, 0);
    }
}

/* 0x41cc30 */
uint32_t Armies_UpdateTrooperTargets(void)
{

    int32_t army_index = 0;

    do {
        struct Army *army = Army_Get(army_index);
        struct ArmyItem *item;

        for (item = army->items_begin; item < army->items_end; item++) {
            if ((int32_t)item->deployment_state >= 2 && item->alert != 1) {
                int update_follow_target = 0;

                if (g_cheatParalysis == 0 || army_index == 0) {
                    switch (item->deployment_state) {
                    case 3:
                    case 6:
                        update_follow_target = 1;
                        break;
                    case 4:
                        ((struct ArmyItem *)((int32_t)(uintptr_t)item))->ResetFollowTargets(item->follow_update_arg);
                        break;
                    case 5:
                        ((struct ArmyItem *)((int32_t)(uintptr_t)item))->ClearTrooperTargets();
                        break;
                    default:
                        break;
                    }
                } else {
                    update_follow_target = 1;
                }

                if (update_follow_target) {
                    uint32_t target_position;
                    if (item->target_address != 0) {
                        target_position = ((struct Trooper *)(uintptr_t)item->target_address)->packed_position;
                    } else {
                        target_position = g_emptyPosition;
                    }
                    ArmyItem_UpdateFollowTargets((struct ArmyItem *)((int32_t)(uintptr_t)item), (const short *)((uint32_t)(uintptr_t)&target_position));
                }
            }
        }

        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextControlled();
    } while (army_index < ARMY_COUNT);

    return Armies_UpdateDeployedItemPositions();
}

/* 0x41cd30 */
uint32_t Armies_UpdateDeployedItemPositions(void)
{
    int32_t army_index = 0;
    int32_t next_army_index;

    do {
        struct Army *army = Army_Get(army_index);
        struct ArmyItem *item = army->items_begin;

        while (item < army->items_end) {
            if ((int32_t)item->deployment_state > 2) {
                ((struct ArmyItem *)(item))->UpdateTroopersActions();
                ((struct ArmyItem *)((int32_t)(intptr_t)item))->SyncPosition();
            }
            item++;
        }
        next_army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextActive();
        army_index = next_army_index;
    } while (next_army_index < ARMY_COUNT);
    return (uint32_t)next_army_index;
}

/* 0x41cd80 */
void ArmyItem::SyncPosition(void)
{
    struct ArmyItem * item = this;
    struct Trooper *unit;

    if (item->deployment_state == 2) {
        Object_SetPositionAndNotifyCellChange((uint32_t)(uintptr_t)item, item->follow_target + 4);
        return;
    }

    unit = item->troopers[item->lead_trooper_index];
    if (unit != NULL) {
        Object_SetPositionAndNotifyCellChange((uint32_t)(uintptr_t)item,
                  (uint32_t)(uintptr_t)&unit->position);
        item->direction = unit->direction;
    }
}

/* 0x41cdc0 */
uint32_t Armies_RecordSightings(void)
{
    int32_t army_index;
    Armies_SnapshotSightings();
    army_index = 0;
    for (;;) {
        struct Army *army = Army_Get(army_index);
        struct Sarge *region = ((struct ObjUntyped *)(army_index))->Army_GetSarge();
        struct ArmyItem *item;
        int32_t other_army;
        int32_t object_index;

        if (region->cell != 0) {
            other_army = 0;
            do {
                if (g_armies[other_army].active != 0 && other_army != army_index)
                    Army_RecordSightingsOf((int32_t)(uintptr_t)region, (uint32_t)other_army);
                other_army = ((struct ObjUntyped *)(other_army))->Army_FindNextActive();
            } while (other_army < ARMY_COUNT);
        }

        for (item = army->items_begin; (uintptr_t)item < (uintptr_t)army->items_end; item++) {
            if ((int32_t)item->deployment_state > 2) {
                other_army = 0;
                do {
                    if (other_army != army_index)
                        Army_RecordSightingsOf((int32_t)(uintptr_t)item, (uint32_t)other_army);
                    other_army = ((struct ObjUntyped *)(other_army))->Army_FindNextActive();
                } while (other_army < ARMY_COUNT);
            }
        }

        for (object_index = 0; object_index < (int8_t)army->vehicle_count; object_index++) {
            item = army->vehicle_items[object_index];
            if (item->trooper_count == 1 && item->cell != 0) {
                other_army = 0;
                do {
                    if (other_army != army_index)
                        Army_RecordSightingsOf((int32_t)(uintptr_t)item, (uint32_t)other_army);
                    other_army = ((struct ObjUntyped *)(other_army))->Army_FindNextActive();
                } while (other_army < ARMY_COUNT);
            }
        }

        for (object_index = 0; object_index < (int32_t)army->map_object_count; object_index++) {
            item = ((struct ArmyItem **)(uintptr_t)army->map_objects)[object_index];
            if (item->link_object != 0) {
                other_army = 0;
                do {
                    if (other_army != army_index)
                        Army_RecordSightingsOf((int32_t)(uintptr_t)item, (uint32_t)other_army);
                    other_army = ((struct ObjUntyped *)(other_army))->Army_FindNextActive();
                } while (other_army < ARMY_COUNT);
            }
        }

        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextControlled();
        if (army_index >= 4)
            break;
    }
    return Armies_DispatchNewSightingEvents();
}

/* 0x41cf20 */
uint32_t AM_FASTCALL Army_RecordSightingsOf(int32_t observer_address, uint32_t observed_army)
{
    struct Sarge *src = (struct Sarge *)(uintptr_t)observer_address;
    struct Army *army;
    struct ArmyItem *item;
    struct Sarge *obj;
    int32_t object_index;

    if (src->cell == 0 || src->hit_points == 0)
        return 0;
    army = Army_Get(observed_army);
    for (item = army->items_begin; item < army->items_end; item++) {
        if ((int32_t)item->deployment_state >= 2 && item->follow_target == 0)
            Object_RecordSighting(src, (struct SightedObject *)item);
    }
    obj = ((struct ObjUntyped *)(observed_army))->Army_GetSarge();
    if (obj->vehicle == 0)
        Object_RecordSighting(src, (struct SightedObject *)obj);
    for (object_index = 0; object_index < (int8_t)army->vehicle_count; object_index++) {
        struct Vehicle *v = army->vehicles[object_index];
        if (v->cell_index != 0)
            Object_RecordSighting(src, (struct SightedObject *)v);
    }
    for (object_index = 0; object_index < (int32_t)army->map_object_count; object_index++)
        Object_RecordSighting(src, ((struct SightedObject **)(uintptr_t)army->map_objects)[object_index]);
    return 0;
}

/* 0x41d000 */
uint32_t Armies_SnapshotSightings(void)
{

    int32_t army_index = 0;
    int32_t next_army_index;

    do {
        struct Army *army;
        struct Sarge *obj;
        struct ArmyItem *item;
        struct ArmyItem *end;
        int32_t object_index;

        army = Army_Get(army_index);
        obj = ((struct ObjUntyped *)(army_index))->Army_GetSarge();
        obj->sighted_before = ((struct ObjUntyped *)(obj))->Object_IsSightedByOtherArmy();

        item = army->items_begin;
        end = army->items_end;
        if ((uintptr_t)item < (uintptr_t)end) {
            do {
                item->sighted_before = ((struct ObjUntyped *)(item))->Object_IsSightedByOtherArmy();
                item++;
            } while ((uintptr_t)item < (uintptr_t)end);
        }

        if ((int8_t)army->vehicle_count > 0) {
            for (object_index = 0; object_index < (int8_t)army->vehicle_count; object_index++) {
                item = army->vehicle_items[object_index];
                item->sighted_before = ((struct ObjUntyped *)(item))->Object_IsSightedByOtherArmy();
            }
        }

        if ((int32_t)army->map_object_count > 0) {
            for (object_index = 0; object_index < (int32_t)army->map_object_count; object_index++) {
                item = ((struct ArmyItem **)(uintptr_t)army->map_objects)[object_index];
                item->sighted_before = ((struct ObjUntyped *)(item))->Object_IsSightedByOtherArmy();
            }
        }

        next_army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextControlled();
        army_index = next_army_index;
    } while (next_army_index < ARMY_COUNT);

    return (uint32_t)next_army_index;
}

/* 0x41d0c0 */
uint32_t ObjUntyped::Object_IsSightedByOtherArmy(void)
{
    void * object = (void *)this;
    int observer_army = 0;
    int eax;
    int edx;
    int ecx;

    do {
        eax = *(int *)object;
        eax = eax >> OBJID_ARMY_SHIFT;
        eax = eax & OBJID_ARMY_MASK;
        eax = eax - 1;
        if (observer_army != eax) {
            ecx = observer_army;
            edx = (int)(object);
            eax = Object_HasArmySighting(ecx, (struct Sarge *)(edx));
            if (eax != 0) {
                return 1;
            }
        }
        ecx = observer_army;
        observer_army = ((struct ObjUntyped *)(ecx))->Army_FindNextActive();
    } while (observer_army < ARMY_COUNT);

    return 0;
}

/* 0x41d100 */
uint32_t Armies_DispatchNewSightingEvents(void)
{
    int32_t army_index = 0;
    struct ArmyItem *last = NULL;

    do {
        struct Army *army = Army_Get(army_index);
        struct Sarge *obj = ((struct ObjUntyped *)(army_index))->Army_GetSarge();
        uint32_t is_sighted = ((struct ObjUntyped *)(obj))->Object_IsSightedByOtherArmy();
        if (obj->sighted_before == 0 && is_sighted != 0 && obj->hit_points != 0) {
            Event_Post(6, obj->event_id, 0, 0, 0);
        }

        struct ArmyItem *item;
        for (item = army->items_begin; item < army->items_end; item++) {
            is_sighted = ((struct ObjUntyped *)(item))->Object_IsSightedByOtherArmy();
            if (item->sighted_before == 0 && is_sighted != 0 && item->hit_points != 0) {
                Event_Post(6, item->script_item_number, 0, 0, 0);
            }
        }

        int32_t object_index;
        for (object_index = 0; object_index < (int8_t)army->vehicle_count; object_index++) {
            last = army->vehicle_items[object_index];
            is_sighted = ((struct ObjUntyped *)(last))->Object_IsSightedByOtherArmy();
            if (last->sighted_before == 0 && is_sighted != 0 && last->hit_points != 0) {
                Event_Post(6, last->script_item_number, 0, 0, 0);
            }
        }

        for (object_index = 0; object_index < (int32_t)army->map_object_count; object_index++) {
            struct ArmyItem *entry = ((struct ArmyItem **)army->map_objects)[object_index];
            is_sighted = ((struct ObjUntyped *)(entry))->Object_IsSightedByOtherArmy();
            if (entry->sighted_before == 0 && is_sighted != 0 && last->hit_points != 0) {
                Event_Post(6, entry->script_item_number, 0, 0, 0);
            }
        }

        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextControlled();
    } while (army_index < ARMY_COUNT);
    return (uint32_t)army_index;
}

/* 0x41d250 */
uint32_t ArmyItem::BacktrackBlockedTarget(uint32_t target_position)
{
    struct ArmyItem * item = this;

    uint32_t line_cells[3000];
    int32_t target_cell_y = (int16_t)(target_position >> 16) >> 4;
    int32_t target_cell_x = (int16_t)(target_position & 0xffff) >> 4;
    uint32_t target_cell = (uint32_t)g_mapCellWidth * (uint32_t)target_cell_y + (uint32_t)target_cell_x;

    if (target_cell == item->cell) {
        return target_position;
    }

    if (((struct ObjUntyped *)((int32_t)target_cell))->Map_IsCellBlocked() == 0) {
        return target_position;
    }

    target_cell = (uint32_t)g_mapCellWidth * (uint32_t)target_cell_y + (uint32_t)target_cell_x;
    Map_TraceCellsWithDetours(item->cell, target_cell, line_cells);

    uint32_t cells_remaining = line_cells[0];
    if (cells_remaining == 0) {
        return target_position;
    }

    uint32_t adjusted_position = target_position;
    uint32_t *cell_cursor = &line_cells[cells_remaining];
    do {
        uint32_t cell_center = ((struct ObjUntyped *)(*cell_cursor))->Grid_GetCellCenter();
        int32_t center_cell_y = (int16_t)(cell_center >> 16) >> 4;
        int32_t center_cell_x = (int16_t)(cell_center & 0xffff) >> 4;
        int32_t potential_target_cell = (int32_t)((uint32_t)g_mapCellWidth * (uint32_t)center_cell_y + (uint32_t)center_cell_x);
        adjusted_position = cell_center;
        if (((struct ObjUntyped *)(potential_target_cell))->Map_IsCellBlocked() == 0) {
            return cell_center;
        }
        cells_remaining--;
        cell_cursor--;
    } while (cells_remaining != 0);

    return adjusted_position;
}

/* 0x41d340 */
uint32_t Armies_NopBracket(void)
{
    return 0;
}

/* 0x41d350 */
uint32_t Sarge::Map_VisitCellsNearObject(void)
{
    struct Sarge * object = this;
    struct Sarge *fallback = ((struct ObjUntyped *)(0))->Army_GetSarge();

    if (object == NULL) {
        object = fallback;
    } else if (object->cell == 0) {
        return 0;
    }

    int32_t search_radius = (int32_t)g_lineStepRadius;
    g_cellSearchObject = (uint32_t)object;
    return Map_FindCellInSquareRings((uint32_t)object, (uint32_t)object->cell,
                                                  search_radius, &ObjUntyped::Map_VisitObjectCell);
}

/* 0x41d390 */
uint32_t ObjUntyped::Map_VisitObjectCell(void)
{
    uint32_t cell = (uint32_t)this;
    Object_IsCellWithinDistance((struct ObjectHeader *)(g_cellSearchObject), cell);
    return 0;
}

/* 0x41d3a0 */
uint32_t ArmyItem::Map_VisitCellsInWeaponRange(void)
{
    struct ArmyItem * item = this;
    struct Sarge *obj;
    int32_t max_range;
    int32_t weapon_type;
    void *search_object;
    uint32_t search_cell;

    obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (item == NULL) {
        max_range = (int32_t)((struct ObjUntyped *)(obj))->Object_GetWeaponRange();
        g_maximumSearchRange = (uint32_t)max_range;
        g_reducedSearchRange = (uint32_t)((max_range * 7) / 10);
        g_minimumSearchRange = (uint32_t)((struct ObjUntyped *)(*(int32_t *)obj->current_weapon))->Weapon_GetMinRange();
        weapon_type = *(int32_t *)obj->current_weapon;
        g_markRangeCells = (weapon_type == WEAPON_GRENADE || weapon_type == WEAPON_MORTAR) ? 0u : 1u;
        search_object = obj;
        search_cell = (uint32_t)obj->cell;
    } else {
        if (item->cell == 0) {
            return 0;
        }
        max_range = ((struct ArmyItem *)(item))->GetMaxWeaponRange();
        g_maximumSearchRange = (uint32_t)max_range;
        g_reducedSearchRange = (uint32_t)((max_range * 7) / 10);
        g_minimumSearchRange = ((struct Sarge *)((struct Sarge *)item))->ArmyItem_GetMinRangeOfLongestRangeWeapon();
        weapon_type = item->troopers[item->lead_trooper_index]->weapon->type;
        g_markRangeCells = (weapon_type == WEAPON_GRENADE || weapon_type == WEAPON_MORTAR) ? 0u : 1u;
        search_object = item;
        search_cell = item->cell;
    }

    g_cellSearchObject = (uint32_t)search_object;
    return (uint32_t)Map_FindCellInSquareRings((uint32_t)search_object, search_cell,
                               (int32_t)g_maximumSearchRange >> 4, am_fnaddr_of(&ObjUntyped::Map_VisitCellInWeaponRange));
}

/* 0x41d4b0 */
uint32_t Sarge::ArmyItem_GetMinRangeOfLongestRangeWeapon(void)
{
    struct Sarge * item = this;
    int32_t count = item->last_trooper_index;
    struct Trooper **ptr = (struct Trooper ** )(item->trooper_slots);
    int32_t trooper_index = 0;
    uint32_t longest_range = 0;
    uint32_t minimum_range = 0;

    if (count >= 0) {
        do {
            uint32_t trooper_range = ((struct ObjUntyped *)((void *)ptr[trooper_index]))->Object_GetWeaponRange();
            if (longest_range < trooper_range) {
                struct Sarge *obj = (struct Sarge *)ptr[trooper_index]->weapon;
                minimum_range = ((struct ObjUntyped *)(obj->current_weapon))->Weapon_GetMinRange();
                longest_range = trooper_range;
            }
            trooper_index++;
        } while (trooper_index <= count);
    }

    return minimum_range;
}

/* 0x41d520 */
uint32_t ObjUntyped::Map_VisitCellInWeaponRange(void)
{
    uint32_t cell = (uint32_t)this;

    struct ObjectHeader * obj;
    obj = (struct ObjectHeader *)g_cellSearchObject;
    int32_t cell_distance;
    cell_distance = Map_ApproximateCellDistance(obj->cell_index, cell);

    uint32_t world_distance;
    world_distance = (uint32_t)(cell_distance << 4);

    if ((int32_t)world_distance > (int32_t)g_maximumSearchRange)
        goto	done;
    if ((int32_t)world_distance < (int32_t)g_minimumSearchRange)
        goto	done;
    if (g_markRangeCells == 0)
        goto	done;

    Object_IsCellWithinDistance(obj, cell);

done:
    return 0;
}

/* 0x41d570 */
uint32_t ArmyItem::AdjustReservedPosition(uint32_t target_position)
{
    struct ArmyItem * item = this;
    int32_t cell = (int16_t)((int16_t)(target_position >> 16) >> 4) * (int32_t)g_mapCellWidth
                   + (int16_t)((int16_t)target_position >> 4);
    int32_t army_index = OBJID_ARMY_PLUS1((int32_t)item->object_id) - 1;
    struct Army *army = Army_Get(army_index);
    struct Sarge *obj;
    struct ArmyItem *other;

    g_orderCellBuffer = (uint32_t)(uintptr_t)army->cell_buffer;
    obj = ((struct ObjUntyped *)(army_index))->Army_GetSarge();
    if (obj != 0)
        ((uint8_t *)(uintptr_t)g_orderCellBuffer)[obj->cell] |= 0x80;

    for (other = army->items_begin; other < army->items_end; other++) {
        uint32_t a, b;
        const int16_t *neighbor_offset;

        if ((int32_t)other->deployment_state <= 2)
            continue;
        if (other == item)
            break;
        a = other->order_target_cell;
        if (other->order_target_object != 0)
            a = other->order_target_object->cell_index;
        if (a == 0 || a >= g_mapCellCount)
            continue;
        ((uint8_t *)(uintptr_t)g_orderCellBuffer)[a] |= 0x80;
        b = other->cell;
        ((uint8_t *)(uintptr_t)g_orderCellBuffer)[b] |= 0x80;
        neighbor_offset = (const int16_t *)g_cellExclusionOffsets;
        do {
            ((uint8_t *)(uintptr_t)g_orderCellBuffer)[(int32_t)g_mapCellWidth * neighbor_offset[1] + a + neighbor_offset[0]] |= 0x80;
            ((uint8_t *)(uintptr_t)g_orderCellBuffer)[(int32_t)g_mapCellWidth * neighbor_offset[1] + b + neighbor_offset[0]] |= 0x80;
            neighbor_offset += 2;
        } while ((int32_t)(uintptr_t)neighbor_offset <= (int32_t)(uintptr_t)g_lastCellExclusionOffset);
    }

    if (((uint8_t *)(uintptr_t)g_orderCellBuffer)[cell] & 0x80)
        target_position = ((struct ObjUntyped *)(Map_CollectCellsInRings(0, cell, 10, (CellCallback44aca0)&ObjUntyped::Map_AcceptUnreservedCell)))->Grid_GetCellCenter();

    for (other = army->items_begin; other < army->items_end; other++) {
        uint32_t a, b;
        const int16_t *neighbor_offset;

        if ((int32_t)other->deployment_state <= 2)
            continue;
        if (other == item)
            break;
        a = other->order_target_cell;
        if (other->order_target_object != 0)
            a = other->order_target_object->cell_index;
        if (a == 0 || a >= g_mapCellCount)
            continue;
        ((uint8_t *)(uintptr_t)g_orderCellBuffer)[a] &= 0x7f;
        b = other->cell;
        ((uint8_t *)(uintptr_t)g_orderCellBuffer)[b] &= 0x7f;
        neighbor_offset = (const int16_t *)g_cellExclusionOffsets;
        do {
            ((uint8_t *)(uintptr_t)g_orderCellBuffer)[(int32_t)g_mapCellWidth * neighbor_offset[1] + a + neighbor_offset[0]] &= 0x7f;
            ((uint8_t *)(uintptr_t)g_orderCellBuffer)[(int32_t)g_mapCellWidth * neighbor_offset[1] + b + neighbor_offset[0]] &= 0x7f;
            neighbor_offset += 2;
        } while ((int32_t)(uintptr_t)neighbor_offset <= (int32_t)(uintptr_t)g_lastCellExclusionOffset);
    }

    if (obj != 0)
        ((uint8_t *)(uintptr_t)g_orderCellBuffer)[obj->cell] &= 0x7f;
    return target_position;
}

/* 0x41d7d0 */
uint32_t ObjUntyped::Map_AcceptUnreservedCell(void)
{
    uint32_t cell = (uint32_t)this;
    uint8_t *cell_flags = (uint8_t *)(uintptr_t)g_orderCellBuffer;
    uint32_t blocked;

    if ((cell_flags[cell] & 0x80) != 0)
        return 0;
    blocked = ((struct ObjUntyped *)(cell))->Map_IsCellBlocked();
    return blocked == 0 ? cell : 0;
}

/* 0x41d800 */
uint32_t AM_FASTCALL ArmyItem_EnterVehicle(struct ArmyItem *item, struct ArmyItem *vehicle)
{
    int32_t count;
    int32_t trooper_index;
    struct Trooper *slot;
    int32_t trooper_action;
    uint32_t eax = 0;

    if (vehicle->hit_points != 0) {
        count = item->last_trooper_index;
        if (count >= 0) {
            for (trooper_index = 0; trooper_index <= count; trooper_index++) {
                slot = item->troopers[trooper_index];
                if (slot->movement_state == 2) {
                    return (uint32_t)slot;
                }
                trooper_action = slot->held_mode;
                if (trooper_action == 0 || trooper_action == 1 || trooper_action == 3 || trooper_action == 5) {
                    return (uint32_t)trooper_action;
                }
            }
        }

        item->follow_target = (uint32_t)vehicle;
        item->deployment_state = 2;
        ((struct ObjUntyped *)((int32_t)item))->ArmyItem_UnlinkTargetNode();

        if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1((int32_t)item->object_id) - 1))->Army_IsLocallyControlled() != 0) {
            Net_QueueArmyItemLink(item, (uint32_t)vehicle, 1);
        }
        eax = ((struct ArmyItem *)(item))->SetAlert();
    }

    eax = (eax & 0xffffff00u) | item->pending_count;
    if (item->pending_count != 0) {
        item->arrival_pending = 1;
    }
    return eax;
}

/* 0x41d8a0 */
uint32_t AM_FASTCALL ArmyItem_ExitVehicle(struct ArmyItem *item, uint32_t deploy_angle, uint32_t exit_position)
{

    struct Vehicle *link = item->vehicle;
    uint32_t resolved_position;

    ((struct Vehicle *)(link))->ClearRegisteredFootprint();
    Vehicle_RegisterFootprint(link, 1);

    resolved_position = exit_position;
    if ((uint16_t)resolved_position == 0)
        resolved_position = ((struct ObjUntyped *)((uint32_t)(uintptr_t)link))->ArmyItem_FindCellCenterBehindVehicle();

    item->deployment_state = 4;
    ArmyItem_PlaceTroopers(item, deploy_angle, resolved_position);

    NodeList_LinkOwner((int32_t)(OBJID_ARMY_PLUS1(item->object_id) - 1), 1,
              (struct TargetOwner *)(uintptr_t)item, 0x08000000);

    item->follow_target = 0;
    if (((struct ObjUntyped *)((int32_t)(OBJID_ARMY_PLUS1(item->object_id) - 1)))->Army_IsLocallyControlled() != 0)
        Net_QueueArmyItemLink(item, item->follow_target, 0);

    return ((struct ArmyItem *)(item))->ClearAlert();
}

/* 0x41d940 */
uint32_t AM_FASTCALL Order_SetObjectDestination(int32_t id, uint32_t arg2, int32_t arg3, int32_t arg4, int32_t idle_selector, uint32_t fallback_position, uint32_t target_object_id, int32_t event_arg, int32_t event_id)
{
    struct ArmyItem *unit = NULL;
    struct ArmyItem *item = NULL;
    struct Sarge *obj = NULL;
    uint32_t object_type_index;
    uint32_t r;
    uint32_t target;
    uint32_t idle;
    uint32_t eax;
    int32_t army_number;

    if (id == -4 || id == -3 || id == -5 || id == -2)
        return Army_ApplyDestinationToItems(id, arg2, arg3, arg4, idle_selector, fallback_position, target_object_id, event_arg, event_id);

    army_number = (id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK;
    if (g_armies[army_number - 1].active == 0)
        return (uint32_t)army_number;

    object_type_index = ((uint32_t)(id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK) - 1;
    if (object_type_index == OBJ_TYPE_UNIT - 1) {
        struct Army *a;
        struct ArmyItem *it;

        unit = ((struct ObjUntyped *)((uint32_t)id))->Army_FindItemById();
        if (unit == NULL)
            return 0;
        r = ((struct ArmyItem *)(unit))->Object_HasPendingOrder();
        if (r == 0)
            return 0;
        a = Army_Get((int32_t)OBJID_ARMY_PLUS1(unit->object_id) - 1);
        for (it = a->items_begin; it < a->items_end; it++) {
            if (it->source_item_id == (uint32_t)id)
                Order_SetObjectDestination((int32_t)it->object_id, arg2, arg3, arg4, idle_selector, fallback_position, target_object_id, event_arg, event_id);
        }
        if (unit->deployment_state == 0 || unit->deployment_state == 6 || (int32_t)unit->deployment_state < 2)
            return unit->deployment_state;
    } else if (object_type_index == OBJ_TYPE_SARGE - 1) {
        obj = ((struct ObjUntyped *)((uint32_t)id))->Army_GetSargeByObjectId();
        if (obj == NULL)
            return 0;
        r = ((struct ArmyItem *)((struct ArmyItem *)obj))->Object_HasPendingOrder();
        if (r == 0)
            return 0;
        if (obj->hit_points == 0 || obj->cell == 0)
            return r;
    } else if (object_type_index == OBJ_TYPE_VEHICLE - 1) {
        item = ((struct ObjUntyped *)((uint32_t)id))->Army_GetItemById();
        if (item == NULL)
            return 0;
        r = ((struct ArmyItem *)(item))->Object_HasPendingOrder();
        if (r == 0)
            return 0;
        if (item->hit_points == 0 || item->cell == 0)
            return r;
    }

    idle = (idle_selector == 0);
    target = ObjectId_SnapPositionToCellCenter((int32_t)target_object_id, (const uint32_t *)fallback_position);
    eax = 0;
    if (unit != NULL) {
        ArmyItem_SetOrder((int32_t)unit, 1, target, 0, idle, (uint32_t)arg3, (uint32_t)arg4, (uint32_t)event_arg,
                  (uint32_t)event_id);
        unit->path_order_frame = (int32_t)g_frameNumber;
        eax = g_frameNumber;
    } else if (item != NULL) {
        item->travel_mode_storage = arg3;
        item->order_frame = (int32_t)g_frameNumber;
        item->order_event_arg = event_arg;
        item->arrival_mode_storage = arg4;
        item->target_address = target;
        item->order_idle_storage = (int32_t)idle;
        item->order_reset_word = 0;
        item->order_event_id = event_id;
        if (item->path_object == NULL)
            ((struct ObjUntyped *)(item))->Vehicle_AllocateRouter();
        item->path_object->target_point = (int32_t)g_emptyPosition;
        item->path_object->arrived = 0;
        eax = item->trooper_count_override;
    } else if (obj != NULL) {
        obj->travel_target_mode = arg3;
        obj->arrival_target_mode = arg4;
        obj->target_position = (int32_t)target;
        obj->idle_order = (int32_t)idle;
        obj->pending_event_argument = event_arg;
        obj->pending_event_id = event_id;
        obj->order_reset_word = 0;
        obj->path.target_point = (int32_t)g_emptyPosition;
        obj->path.arrived = 0;
        eax = g_emptyPosition;
    }

    if (g_targetTraceToggle != 0 && (unit != NULL || item != NULL || obj != NULL)) {
        struct PathFollower path;
        uint32_t packed_object_id;
        uint32_t object_position;
        int16_t object_direction;

        if (obj != NULL) {
            packed_object_id = obj->object_id;
            object_position = obj->position;
            object_direction = obj->direction;
        } else {
            struct ArmyItem *u = unit != NULL ? unit : item;
            packed_object_id = u->object_id;
            object_position = (uint32_t)u->position;
            object_direction = u->direction;
        }
        path.unit_id = (int32_t)packed_object_id;
        path.target_point = (int32_t)g_emptyPosition;
        return PathFollower_SetTargetAndGetWaypoint(&path, ((uint32_t)((int32_t)packed_object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK) - 1 == 2 ? 0x440 : 0x40,
                         target, object_position, (uint32_t)(int32_t)object_direction);
    }
    return (eax & 0xffffff00u) | g_targetTraceToggle;
}

/* 0x41dd10 */
uint32_t ArmyItem::Object_HasPendingOrder(void)
{
    struct ArmyItem * object = this;
    int32_t object_type_index = (int32_t)object->object_id;
    object_type_index >>= OBJID_TYPE_SHIFT;
    object_type_index &= OBJID_TYPE_MASK;
    object_type_index--;

    if (object_type_index == OBJ_TYPE_SARGE - 1) {
        if (((struct Sarge *)object)->alternate_action_mode != 0) {
            return 1;
        }
    }
    if (object_type_index == OBJ_TYPE_UNIT - 1) {
        if (object->pending_count != 0) {
            return 1;
        }
    }
    if (object_type_index == OBJ_TYPE_VEHICLE - 1) {
        if (object->deploy_time_ms != 0) {
            return 1;
        }
    }
    return 0;
}

/* 0x41dd60 */
uint32_t AM_FASTCALL ObjectId_SnapPositionToCellCenter(int32_t object_id, const uint32_t *fallback_position)
{
    struct ObjectHeader *obj = object_id ? (struct ObjectHeader *)((struct ObjUntyped *)(object_id))->ObjectId_Find() : NULL;
    uint32_t v;
    if (obj == NULL) {
        v = (fallback_position != NULL && *(const int16_t *)fallback_position != 0) ? *fallback_position : g_emptyPosition;
    } else {
        switch (OBJID_TYPE(obj->object_id)) {
        case OBJ_TYPE_UNIT: case OBJ_TYPE_TROOPER: case OBJ_TYPE_SARGE: case OBJ_TYPE_10:
            v = obj->position;
            break;
        case OBJ_TYPE_VEHICLE:
            v = ((struct ObjUntyped *)((uint32_t)obj))->ArmyItem_FindCellCenterBehindVehicle();
            break;
        case OBJ_TYPE_7: case OBJ_TYPE_8: case OBJ_TYPE_9: {
            int32_t holding_sarge = ((struct ObjUntyped *)((int32_t)obj))->Armies_FindSargeHoldingItem();
            v = (uint32_t)((struct ObjectHeader *)(holding_sarge ? (void *)holding_sarge : (void *)obj))->Object_GetSpriteCenter();
            break;
        }
        default:
            v = (uint32_t)object_id;
            break;
        }
        if ((uint16_t)v == 0) {
            v = (uint32_t)((struct ObjectHeader *)(obj))->Object_GetPosition();
            if ((uint16_t)v == 0 && OBJID_TYPE(obj->object_id) == OBJ_TYPE_UNIT)
                {
                const struct ArmyItem *army_item = (const struct ArmyItem *)obj;
                v = (uint16_t)army_item->deploy_position_x | (uint32_t)(uint16_t)army_item->deploy_position_y << 16;
            }
        }
    }
    if ((uint16_t)v != 0)
        return Point_SnapToCellCenter(v);
    return v;
}

/* 0x41de30 */
int32_t ObjUntyped::Armies_FindSargeHoldingItem(void)
{
    int32_t item_address = (int32_t)this;
    int32_t army_index;
    army_index = 0;
    struct Sarge *eax;

    do {
        eax = ((struct ObjUntyped *)(army_index))->Army_GetSarge();
        if (eax != 0) {
            if (eax->first_slot_item == (void *)(item_address) ) {
                goto	end;
            }
            if (eax->position_link == (void *)(item_address) ) {
                goto	end;
            }
        }
        army_index++;
    } while (army_index < ARMY_COUNT);

    eax = 0;

end:
    return (int32_t)eax;
}

/* 0x41de60 */
uint32_t AM_FASTCALL Army_ApplyDestinationToItems(int32_t army_selector, uint32_t event_id, uint32_t travel_target_mode, uint32_t arrival_target_mode, uint32_t idle_selector, uint32_t fallback_position, uint32_t target_object_id, uint32_t event_argument, uint32_t unused_arg_9)
{

    uint32_t slot_index;
    int32_t esi;
    int32_t ebp;
    struct Army *army;

    if (army_selector == -4) {
        slot_index = 2;
    } else if (army_selector == -5) {
        slot_index = 3;
    } else if (army_selector == -2) {
        slot_index = 0;
    } else if (army_selector == -3) {
        slot_index = 1;
    } else {
        goto	apply_to_army_items;
    }

    ((struct NetConnection *)((struct NetConnection *)g_netConnection))->Net_FindArmySlot((int32_t)slot_index);

apply_to_army_items:
    army = Army_Get(0);

    esi = army->item_count;
    ebp = army->item_count;

    if (esi < ebp) {
        do {
            if (((struct ArmyItem *)esi)->deployed != 0) {
                Order_SetObjectDestination(army_selector, event_id, travel_target_mode, arrival_target_mode, idle_selector, fallback_position, target_object_id, esi, event_id);
            }

            esi += 0x2c4;
        } while (esi < ebp);
    }

    if (army->vehicle_count > 0) {
        int32_t vehicle_index;
        vehicle_index = 0;
        int32_t vehicle_cursor;
        vehicle_cursor = (int32_t)&army->vehicle_items;

        do {
            Order_SetObjectDestination(army_selector, event_id, 1, arrival_target_mode, idle_selector, fallback_position, target_object_id, *(int32_t *)vehicle_cursor, event_id);

            vehicle_index++;
            vehicle_cursor += 4;
        } while (vehicle_index < army->vehicle_count);
    }

    return 0;
}

/* 0x41df50 */
uint32_t AM_FASTCALL ArmyItem_UpdateAlertById(int32_t object_id, int32_t clear_alert)
{
    int32_t army_number = (object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK;
    int32_t army_byte_offset = army_number * ARMY_SIZE;
    void *ptr = *(void **)((char *)g_armySlotActiveBase + army_byte_offset);

    if (ptr == NULL) {
        return 0;
    }

    int32_t object_type = (object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;
    if (object_type != OBJ_TYPE_UNIT) {
        return 0;
    }

    struct ArmyItem *result_ptr = ((struct ObjUntyped *)(object_id))->Army_FindItemById();
    uint32_t result = (uint32_t)result_ptr;
    if (result == 0) {
        return 0;
    }

    struct Sarge *obj = (struct Sarge *)result;
    int32_t deployment_state = obj->action_pending;
    if (deployment_state == 0) {
        return 0;
    }

    if (deployment_state == 6 || deployment_state == 1 || deployment_state < 2) {
        return 0;
    }

    if (clear_alert != 0) {
        ((struct ArmyItem *)(result))->ClearAlert();
    } else {
        ((struct ArmyItem *)(result))->SetAlert();
    }

    return 0;
}

/* 0x41dfc0 */
uint32_t AM_FASTCALL Deployment_DeployById(int32_t deployment_id, uint32_t target_mode, uint32_t fallback_position, uint32_t target_object_id)
{

    uint32_t resolved, position, type, eax;
    int32_t army_index;

    if (deployment_id == -2) {
        eax = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(0);
        return ((struct ObjUntyped *)(eax))->Army_DeployReservedRoster();
    }
    if (deployment_id == -3) {
        eax = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(1);
        return ((struct ObjUntyped *)(eax))->Army_DeployReservedRoster();
    }
    if (deployment_id == -4) {
        eax = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(2);
        return ((struct ObjUntyped *)(eax))->Army_DeployReservedRoster();
    }
    if (deployment_id == -5) {
        eax = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(3);
        return ((struct ObjUntyped *)(eax))->Army_DeployReservedRoster();
    }

    resolved = ObjectId_SnapPositionToCellCenter((int32_t)target_object_id, (const uint32_t *)(uintptr_t)fallback_position);
    army_index = (int32_t)OBJID_ARMY_PLUS1(deployment_id) - 1;
    eax = g_armies[army_index].active;
    if (eax == 0)
        return 0;
    position = fallback_position;
    if ((uint16_t)resolved != 0)
        position = resolved;

    type = (uint32_t)(deployment_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;
    eax = type;

    if (type == 2) {
        struct ArmyItem *item = ((struct ObjUntyped *)((uint32_t)deployment_id))->Army_FindItemById();
        if (item == NULL || item->deployment_state == 0 || item->deployment_state == 6 ||
            item->deployment_state != type - 1)
            return (uint32_t)(uintptr_t)item;
        if ((uint16_t)resolved == 0)
            position = (uint16_t)item->deploy_position_x |
                       (uint32_t)(uint16_t)item->deploy_position_y << 16;
        return ArmyItem_Deploy(item, (int16_t)item->deploy_angle, position, target_mode, 0);
    } else if (type == 3) {
        struct ArmyItem *item = ((struct ObjUntyped *)((uint32_t)deployment_id))->Army_GetItemById();
        if (item == NULL)
            return 0;
        if (item->trooper_count != 0)
            return item->trooper_count;
        if ((uint16_t)resolved == 0)
            position = (uint32_t)item->lead_trooper_index;
        Vehicle_Deploy((struct Vehicle *)item, (int16_t *)&position, (int16_t)item->deployment_state);
        item->travel_mode_storage = (int32_t)target_mode;
        item->arrival_mode_storage = (int32_t)target_mode;
        eax = target_mode;
    } else if (type == 6) {
        struct Sarge *obj = ((struct ObjUntyped *)((uint32_t)deployment_id))->Army_GetSargeByObjectId();
        if (obj == NULL)
            return 0;
        if ((uint16_t)resolved == 0)
            position = (uint32_t)obj->deploy_position;
        Sarge_Deploy(obj, &position, (int16_t)obj->deploy_angle, 0);
        obj->travel_target_mode = (int32_t)target_mode;
        obj->arrival_target_mode = (int32_t)target_mode;
        eax = target_mode;
    }
    return eax;
}

/* 0x41e140 */
uint32_t ObjUntyped::Army_DeployReservedRoster(void)
{
    uint32_t army_index = (uint32_t)this;

    struct Army *army = Army_Get(army_index);
    struct ArmyItem *item = army->items_begin;

    while (item < army->items_end) {
        if (item->deployment_state == 1 && item->is_paratrooper == 0 &&
            item->deploy_position_x >= 5) {
            uint32_t position = item->deploy_position;
            item->deployed = 1;
            ArmyItem_Deploy(item, (int16_t)item->deploy_angle, position, 3, 0);
            item->pending_count++;
        }
        item++;
    }

    for (int32_t i = 0; i < (int8_t)army->vehicle_count; i++) {
        struct Vehicle *vehicle = army->vehicles[i];
        if (vehicle->deployment_state == 0 && vehicle->deploy_position[0] >= 5) {
            Vehicle_Deploy(vehicle, vehicle->deploy_position,
                              vehicle->deploy_angle);
            uint32_t position = vehicle->packed_point;
            vehicle->aim_mode_without_target = 3;
            vehicle->aim_mode_with_target = 3;
            vehicle->health_threshold_mode = 0;
            vehicle->target_position = position;
            vehicle->collision_mode++;
        }
    }

    struct Sarge *result = ((struct ObjUntyped *)((int32_t)army_index))->Army_GetSarge();
    if (result != NULL) {
        result->alternate_action_mode++;
        result->arrival_target_mode = 3;
        result->travel_target_mode = 3;
        result->target_position = result->position;
    }

    return (uint32_t)(uintptr_t)result;
}

/* 0x41e250 */
uint32_t AM_FASTCALL Army_ReplenishSargeOrLimits(int32_t army_selector, int32_t replenish_mode)
{
    int32_t ecx = army_selector;
    int32_t ebp = replenish_mode;
    int32_t army_stride;
    int32_t army_offset;
    struct NetConnection *obj;
    struct Army *army;
    struct Sarge *item;
    uint32_t slot_index;

    army_stride = ecx + ecx * 2;
    army_stride = army_stride * 8 - ecx;
    army_stride = army_stride + army_stride * 8;
    army_offset = ecx + army_stride * 4;

    obj = (struct NetConnection *)*(void **)((char *)&g_armies[0].active + army_offset * 8);
    if (obj == NULL) {
        return 0;
    }

    if (ecx == -2) {
        slot_index = 0;
    } else if (ecx == -3) {
        slot_index = 1;
    } else if (ecx == -4) {
        slot_index = 2;
    } else if (ecx == -5) {
        slot_index = 3;
    } else {
        return 0;
    }

    obj = (struct NetConnection *)((struct NetConnection *)(obj))->Net_FindArmySlot((int32_t)slot_index);
    if (obj == NULL) {
        return 0;
    }

    army = Army_Get((int)obj);

    item = ((struct ObjUntyped *)((intptr_t)army))->Army_GetSarge();
    if (item == NULL) {
        return 0;
    }

    if (ebp == 1) {
        uint16_t tmp = item->max_hit_points;
        item->hit_points = tmp;
    } else if (ebp == 2) {
        if ((int8_t)army->strike_count < 3) {
            army->strike_count = 3;
        }
    } else if (ebp == 3) {
        if ((int8_t)army->recon_count < 3) {
            army->recon_count = 3;
        }
    }

    return 0;
}

/* 0x41e300 */
uint32_t ObjUntyped::ObjectId_WithdrawObject(void)
{
    int32_t object_id = (int32_t)this;

    uint32_t slot_index;
    int32_t army_index;
    int32_t object_type;
    struct ArmyItem *item;
    struct Sarge *object;

    if (object_id == -2) {
        slot_index = 0;
    } else if (object_id == -3) {
        slot_index = 1;
    } else if (object_id == -4) {
        slot_index = 2;
    } else if (object_id == -5) {
        slot_index = 3;
    } else {
        army_index = (int32_t)OBJID_ARMY_PLUS1((uint32_t)object_id) - 1;
        if (g_armies[army_index].active == 0) {
            return 0;
        }

        object_type = (int32_t)OBJID_TYPE((uint32_t)object_id);
        if (object_type == OBJ_TYPE_UNIT) {
            item = ((struct ObjUntyped *)((uint32_t)object_id))->Army_FindItemById();
            if (item == NULL || item->deployment_state == 0 ||
                item->deployment_state == 6 || item->deployment_state == 1 ||
                (uint16_t)item->position == 0) {
                return 0;
            }
            memcpy(item->stored_position, &item->position, sizeof item->position);
            return ((struct ArmyItem *)(item))->ReturnToRoster();
        }
        if (object_type == OBJ_TYPE_VEHICLE) {
            object = (struct Sarge *)((struct ObjUntyped *)((uint32_t)object_id))->Army_GetItemById();
            if (object == NULL || object->hit_points == 0 ||
                object->position == 0) {
                return 0;
            }
            object->vehicle_stored_position = object->position;
            ((struct Vehicle *)((struct Vehicle *)object))->Deactivate();
            return 0;
        }
        if (object_type == OBJ_TYPE_SARGE) {
            object = ((struct ObjUntyped *)((uint32_t)object_id))->Army_GetSargeByObjectId();
            if (object == NULL ||
                (OBJID_ARMY_PLUS1((uint32_t)object->object_id) - 1) != 0 ||
                object->hit_points == 0 || object->position == 0) {
                return 0;
            }
            object->stored_position = object->position;
            return ((struct ObjUntyped *)(army_index))->Army_DetachSargeAndFreeName();
        }
        return 0;
    }

    slot_index = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot((int32_t)slot_index);
    return ((struct ObjUntyped *)((int32_t)slot_index))->Army_DropSlotItemsAndRelease();
}

/* 0x41e420 */
uint32_t ObjUntyped::Army_DropSlotItemsAndRelease(void)
{
    int32_t army_index = (int32_t)this;

    int32_t removed_army = army_index;
    int32_t other_army = 0;

    if (g_netConnection->is_host != 0 && g_game->network_role != 0) {
        do {
            struct Sarge *esi = ((struct ObjUntyped *)(other_army))->Army_GetSarge();
            for (int32_t slot = 2; slot >= 1; slot--) {
                struct Sarge *item = (struct Sarge *)esi->slot_items[slot];
                if (item != NULL && (int8_t)item->army_index == removed_army) {
                    Object_SetPositionAndCell((struct ObjectHeader *)item, (short *)((void *)&esi->position));
                    Net_QueueArmyObjectRecord((uint32_t)(uintptr_t)esi, item, 3, (uint32_t)slot);
                    Sarge_SendSlotItemMessage(esi, slot, (uint32_t)esi->position);
                }
            }
            other_army = ((struct ObjUntyped *)(other_army))->Army_FindNextActive();
        } while ((int32_t)other_army < ARMY_COUNT);
    }

    struct Sarge *esi = ((struct ObjUntyped *)(removed_army))->Army_GetSarge();
    if (esi) {
        Sarge_SendSlotItemMessage(esi, 2, (uint32_t)esi->position);
        Sarge_SendSlotItemMessage(esi, 1, (uint32_t)esi->position);
    }

    Army_ReleaseRoster(removed_army, 1);
    return 0;
}

/* 0x41e530 */
uint32_t ObjUntyped::ObjectId_DispatchResolvedObject(void)
{
    int32_t object_id = (int32_t)this;
    int32_t army_index = (int32_t)(((uint32_t)object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U) - 1;
    uint32_t eax = (uint32_t)army_index * 829u;
    struct ObjectHeader *obj;

    if (army_index != -1) {
        if (g_armies[army_index].active == 0U) {
            return eax;
        }
    }
    obj = (struct ObjectHeader *)((struct ObjUntyped *)(object_id))->ObjectId_Find();
    eax = (uint32_t)(intptr_t)obj;
    if (obj == NULL || g_eventHostState != 2) {
        return eax;
    }
    eax = Object_DispatchDamageByType(obj, 0x2710, 9, &obj->position, 0);
    return eax;
}

/* 0x41e580 */
uint32_t AM_FASTCALL ArmyItem_CopyOrderById(uint32_t destination_item_id, uint32_t source_item_id)
{
    struct ArmyItem *dst;
    struct ArmyItem *src;
    uint32_t source_deployment_state;

    dst = ((struct ObjUntyped *)(destination_item_id))->Army_FindItemById();
    if (dst == NULL)
        return 0;
    if (((struct ArmyItem *)(dst))->Object_HasPendingOrder() == 0)
        return 0;

    src = ((struct ObjUntyped *)(source_item_id))->Army_FindItemById();
    if (src == NULL)
        return 0;

    source_deployment_state = src->deployment_state;
    if (source_deployment_state == 0 || source_deployment_state == 6 || (int32_t)source_deployment_state < 2)
        return source_deployment_state;

    dst->pending_count = 0;
    if (g_selectedItem == 0)
        g_selectedItem = ((struct ObjUntyped *)(0))->Army_FindNextSelectableItem();

    if (src->hit_points == 0)
        return Army_IssueItemOrders((struct ArmyItem *)((int32_t)(uintptr_t)dst), 3, g_emptyPosition, 0, 1);

    dst->order_type = src->order_type;
    dst->idle_order = src->idle_order;
    dst->travel_target_mode = src->travel_target_mode;
    dst->target_mode_at_cell = src->target_mode_at_cell;
    dst->order_target_cell = src->order_target_cell;
    dst->order_target_position = src->order_target_position;
    dst->order_target_address = src->order_target_address;
    dst->event_argument = (uint32_t)-2;
    dst->at_order_cell = 0;
    dst->event_id = src->event_id;
    dst->path_target_position = src->path_target_position;
    dst->order_idle_storage = g_emptyPosition;
    dst->source_item_id = src->object_id;
    return g_emptyPosition;
}

/* 0x41e6a0 */
uint32_t AM_FASTCALL Army_SetRecordField07c(uint32_t item_id, uint32_t field_value)
{
    uint32_t esi;
    esi = field_value;
    uint32_t item_address;
    item_address = (uint32_t)((struct ObjUntyped *)(item_id))->Army_FindItemById();
    if (item_address == 0) {
        goto	done;
    }
    ((struct NetConnection *)item_address)->object_flag_alias = esi;
done:
    return item_address;
}

/* 0x41e6c0 */
uint32_t ObjUntyped::ObjectId_ClearPendingOrder(void)
{
    int32_t object_id = (int32_t)this;
    uint32_t object_type = ((uint32_t)object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;

    switch (object_type) {
    case OBJ_TYPE_UNIT: {
        struct ArmyItem *record = ((struct ObjUntyped *)(object_id))->Army_FindItemById();
        if (record && record->pending_count) {
            int32_t threshold = (int32_t)record->deployment_state;
            record->pending_count = 0;
            if (threshold >= 2 && record->hit_points)
                g_selectedItem = (uint32_t)(uintptr_t)record;
        }
        return (uint32_t)(uintptr_t)record;
    }
    case OBJ_TYPE_SARGE: {
        struct Sarge *obj = ((struct ObjUntyped *)(object_id))->Army_GetSargeByObjectId();
        if (obj && obj->alternate_action_mode) {
            struct TargetNode *node = (struct TargetNode *)(obj->cell_node);
            obj->alternate_action_mode = 0;
            return TargetNode_UpdateFlags(node, 0x08000000, 1);
        }
        return (uint32_t)(uintptr_t)obj;
    }
    case OBJ_TYPE_VEHICLE: {
        struct ArmyItem *item = ((struct ObjUntyped *)(object_id))->Army_GetItemById();
        if (item && item->deploy_time_ms)
            item->deploy_time_ms = 0;
        return (uint32_t)(uintptr_t)item;
    }
    default:
        return object_type - 1;
    }
}

/* 0x41e750 */
uint32_t ObjUntyped::ObjectId_SetPendingOrder(void)
{
    int32_t object_id = (int32_t)this;
    uint32_t object_type_index;
    object_type_index = ((uint32_t)(object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK_U) - 1U;

    if (object_type_index == OBJ_TYPE_UNIT - 1U) {
        struct ArmyItem *item = ((struct ObjUntyped *)((uint32_t)object_id))->Army_FindItemById();
        uint32_t result = (uint32_t)(uintptr_t)item;
        if (item != NULL) {
            item->pending_count = 1;
            if (g_selectedItem == result) {
                result = ((struct ObjUntyped *)(result))->Army_FindNextSelectableItem();
                g_selectedItem = result;
            }
        }
        return result;
    }

    if (object_type_index == OBJ_TYPE_SARGE - 1U) {
        struct Sarge *obj = ((struct ObjUntyped *)((uint32_t)object_id))->Army_GetSargeByObjectId();
        uint32_t result = (uint32_t)(uintptr_t)obj;
        if (obj == NULL)
            return result;
        if (obj->alternate_action_mode == 0) {
            result = TargetNode_UpdateFlags((struct TargetNode *)obj->cell_node,
              0x8000000U, 0);
        }
        obj->alternate_action_mode = 1;
        return result;
    }

    if (object_type_index == OBJ_TYPE_VEHICLE - 1U) {
        struct ArmyItem *item = ((struct ObjUntyped *)((uint32_t)object_id))->Army_GetItemById();
        if (item != NULL)
            item->deploy_time_ms = 1;
        return (uint32_t)(uintptr_t)item;
    }

    return object_type_index;
}

/* 0x41e7e0 */
uint32_t AM_FASTCALL ObjectId_AdjustHitPointsByPercent(int32_t object_id, int32_t heal_percent)
{
    uint32_t packed_id = (uint32_t)object_id;
    uint32_t percent = (uint32_t)heal_percent;
    uint32_t object_type = (uint32_t)((int32_t)packed_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;
    uint32_t result = 0;

    if (object_type == OBJ_TYPE_UNIT) {
        struct ArmyItem *esi = ((struct ObjUntyped *)(packed_id))->Army_FindItemById();
        if (esi != NULL) {
            int32_t count = esi->last_trooper_index;
            if (count >= 0) {
                struct ArmyItem **items = (struct ArmyItem **)(esi->troopers);
                int32_t trooper_index = 0;
                do {
                    struct ArmyItem *item = items[trooper_index];
                    if (item != NULL) {
                        int16_t val_1c = item->hit_points;
                        if (val_1c != 0) {
                            int16_t val_1e = item->max_hit_points;
                            int32_t scaled_hit_points = (int32_t)percent * (int32_t)val_1e;
                            int32_t hit_point_delta;
                            hit_point_delta = (int32_t)(((int64_t)scaled_hit_points * 0x51eb851f) >> 32);
                            hit_point_delta = (hit_point_delta >> 5);
                            hit_point_delta += (int32_t)((uint32_t)hit_point_delta >> 31);
                            int32_t new_hit_points = (int32_t)val_1c + hit_point_delta;
                            if ((int16_t)new_hit_points > (int16_t)val_1e) {
                                new_hit_points = (int32_t)val_1e;
                            }
                            item->hit_points = (int16_t)new_hit_points;
                            esi->hit_points = esi->hit_points - val_1c + (int16_t)new_hit_points;
                        }
                    }
                    trooper_index++;
                } while (trooper_index <= count);
            }
        }
    } else if (object_type == OBJ_TYPE_SARGE) {
        struct Sarge *obj = ((struct ObjUntyped *)(packed_id))->Army_GetSargeByObjectId();
        if (obj != NULL) {
            int16_t val_1c = obj->hit_points;
            if (val_1c != 0) {
                int16_t val_1e = obj->max_hit_points;
                int32_t scaled_hit_points = (int32_t)percent * (int32_t)val_1e;
                int32_t hit_point_delta;
                hit_point_delta = (int32_t)(((int64_t)scaled_hit_points * 0x51eb851f) >> 32);
                hit_point_delta = (hit_point_delta >> 5);
                hit_point_delta += (int32_t)((uint32_t)hit_point_delta >> 31);
                int32_t new_hit_points = (int32_t)val_1c + hit_point_delta;
                obj->hit_points = (int16_t)new_hit_points;
                if ((int16_t)new_hit_points > (int16_t)val_1e) {
                    obj->hit_points = val_1e;
                }
            }
        }
    }
    return result;
}

/* 0x41e8e0 */
uint32_t ObjUntyped::ObjectId_FindArmyItem(void)
{
    uint32_t item_id = (uint32_t)this;
    return (uint32_t)((struct ObjUntyped *)(item_id))->Army_FindItemById();
}

/* 0x41e8f0 */
uint32_t AM_FASTCALL Army_ApplyFollowOrderToItems(int32_t army_selector, uint32_t target_object_id, uint32_t travel_target_mode, uint32_t arrival_target_mode, uint32_t event_arg, uint32_t event_id)
{
    uint32_t army_index = 0;
    uint32_t eax;
    struct Army *army;
    struct ArmyItem *item;
    struct ArmyItem **slot_ptr;
    int32_t vehicle_index;

    if (army_selector == -4) {
        army_index = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(2);
    } else if (army_selector == -5) {
        army_index = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(3);
    } else if (army_selector == -2) {
        army_index = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(0);
    } else if (army_selector == -3) {
        army_index = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(1);
    }

    army = Army_Get(army_index);
    item = army->items_begin;
    if (item < army->items_end) {
        do {
            if (item->deployed != 0) {
                Order_SetItemFollowTarget(item->object_id, target_object_id, travel_target_mode, arrival_target_mode, event_arg, event_id);
            }
            item++;
        } while (item < army->items_end);
    }

    eax = (uint32_t)(uintptr_t)army->items_end;
    eax = (eax & 0xffffff00u) | army->vehicle_count;
    if ((int8_t)army->vehicle_count > 0) {
        slot_ptr = &army->vehicle_items[0];
        vehicle_index = 0;
        do {
            item = *slot_ptr;
            item->order_idle_storage = 0;
            eax = Order_SetItemFollowTarget(item->object_id, target_object_id, travel_target_mode, arrival_target_mode, event_arg, event_id);
            vehicle_index++;
            slot_ptr++;
        } while (vehicle_index < (int8_t)army->vehicle_count);
    }
    return eax;
}

/* 0x41e9c0 */
uint32_t AM_FASTCALL Order_SetItemFollowTarget(int32_t item_id, uint32_t target_object_id, uint32_t travel_target_mode, uint32_t arrival_target_mode, uint32_t event_arg, uint32_t event_id)
{
    struct ArmyItem *rec;
    uint32_t object_type_index;
    int32_t state;
    void *follow_target;
    uint32_t eax;

    if (item_id == -4 || item_id == -3 || item_id == -5 || item_id == -2)
        return Army_ApplyFollowOrderToItems(item_id, target_object_id, travel_target_mode, arrival_target_mode, event_arg, event_id);

    object_type_index = (uint32_t)OBJID_TYPE(item_id) - 1;
    if (object_type_index != OBJ_TYPE_UNIT - 1)
        return object_type_index;
    rec = ((struct ObjUntyped *)((uint32_t)item_id))->Army_FindItemById();
    if (rec == NULL)
        return 0;
    eax = ((struct ArmyItem *)(rec))->Object_HasPendingOrder();
    if (eax == 0)
        return 0;
    state = (int32_t)rec->deployment_state;
    if (state == 0 || state == 6 || state <= 2)
        return (uint32_t)state;
    if (OBJID_ARMY_PLUS1(item_id) == 1 && rec->pending_count == 0 && g_followOrderMode != 3)
        return (uint32_t)state & 0xffffff00u;
    follow_target = ((struct ObjUntyped *)((int32_t)target_object_id))->ObjectId_Find();
    if (follow_target == NULL)
        return 0;
    eax = ArmyItem_SetOrder((int32_t)(uintptr_t)rec, 3, g_emptyPosition, (int32_t)(uintptr_t)follow_target, 1,
                    travel_target_mode, arrival_target_mode, event_arg, event_id);
    rec->path_order_frame = (int32_t)g_frameNumber;
    return eax;
}

/* 0x41eac0 */
uint32_t AM_FASTCALL Event_QueueAtSnappedPosition(uint32_t fallback_position, uint32_t object_id)
{
    uint32_t snapped_position = ObjectId_SnapPositionToCellCenter(object_id, (const unsigned int *)(fallback_position));
    AirSupport_RequestEvent(0, 1, snapped_position);
    return snapped_position;
}

/* 0x41eae0 */
uint32_t AM_FASTCALL Event_ConsumeLimitAndQueueAtPosition(uint32_t fallback_position, uint32_t unknown_unused_argument, uint32_t army_index)
{
    uint32_t snapped_position = ObjectId_SnapPositionToCellCenter(2, &fallback_position);
    uint32_t event_result = AirSupport_RequestEvent(2, army_index, snapped_position);
    return event_result;
}

/* 0x41eb00 */
uint32_t AM_FASTCALL Deployment_RedeployById(int32_t object_id, uint32_t fallback_position, uint32_t target_object_id)
{

    uint32_t snapped_position = ObjectId_SnapPositionToCellCenter((int32_t)target_object_id, (const uint32_t *)fallback_position);

    int32_t object_type = ((int32_t)object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;

    if (object_type == OBJ_TYPE_UNIT) {
        target_object_id = snapped_position;
        struct ArmyItem *var2 = ((struct ObjUntyped *)((uint32_t)object_id))->Army_FindItemById();
        if (var2 != NULL) {
            int32_t army_index = ((int32_t)var2->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK;
            army_index -= 1;
            if (((struct ObjUntyped *)(army_index))->Army_IsLocallyControlled() != 0) {
                int32_t reset_army_index = ((int32_t)var2->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK;
                int32_t item_type = ((int32_t)var2->object_id >> OBJID_SUBTYPE_SHIFT) & OBJID_SUBTYPE_MASK;
                reset_army_index -= 1;
                item_type -= 1;
                ArmyItem_Reset((uint32_t)reset_army_index, (uint32_t)item_type, (int32_t)(uintptr_t)var2);
                ArmyItem_SetCountAndCreateTroopers((int32_t)(uintptr_t)var2, var2->trooper_count_override);
                ArmyItem_Deploy(var2, (int16_t)0, target_object_id, 2, 0);
                return 0;
            }
        }
        return 0;
    } else if (object_type == OBJ_TYPE_SARGE) {
        target_object_id = snapped_position;
        struct Sarge *var4 = ((struct ObjUntyped *)((uint32_t)object_id))->Army_GetSargeByObjectId();
        if (var4 != NULL) {
            int32_t army_index = ((int32_t)*(int32_t *)var4 >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK;
            army_index -= 1;
            if (((struct ObjUntyped *)(army_index))->Army_IsLocallyControlled() != 0) {
                Sarge_DeployAndCenterViewport((struct Sarge *)((void *)(uintptr_t)var4), (unsigned int)(&target_object_id), 0);
                return 0;
            }
        }
        return 0;
    } else if (object_type == OBJ_TYPE_VEHICLE) {
        target_object_id = snapped_position;
        struct ArmyItem *var3 = ((struct ObjUntyped *)((uint32_t)object_id))->Army_GetItemById();
        if (var3 != NULL) {
            int32_t army_index = ((int32_t)var3->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK;
            army_index -= 1;
            if (((struct ObjUntyped *)(army_index))->Army_IsLocallyControlled() != 0) {
                uint16_t deploy_angle = (uint16_t)var3->deployment_state;
                uint32_t packed_deploy_argument = ((fallback_position & 0xFFFF0000) | deploy_angle);
                Vehicle_DeployAndNotify((uint32_t)(uintptr_t)var3, (unsigned int)(&target_object_id), packed_deploy_argument);
                return 0;
            }
        }
        return 0;
    }

    return 0;
}

/* 0x41ebf0 */
uint32_t AM_FASTCALL Army_SetMutualAffiliation(uint32_t first_slot, uint32_t second_slot)
{
    uint32_t eax;
    uint32_t first_army;
    uint32_t second_army;

    {
        struct NetConnection *ecx = g_netConnection;
        eax = ((struct NetConnection *)(ecx))->Net_FindArmySlot(first_slot);
        first_army = eax;
    }
    {
        struct NetConnection *ecx = g_netConnection;
        second_army = ((struct NetConnection *)(ecx))->Net_FindArmySlot(second_slot);
    }
    Army_SetAffiliation(first_army, second_army, 1);
    return (uint32_t)Army_SetAffiliation(second_army, first_army, 1);
}

/* 0x41ec30 */
uint32_t AM_FASTCALL Army_ClearMutualAffiliation(uint32_t first_slot, uint32_t second_slot)
{
    uint32_t eax;
    uint32_t first_army;
    uint32_t second_army;
    uint32_t ecx;
    uint32_t edx;

    ecx = (unsigned int)(g_netConnection);
    second_army = second_slot;
    eax = ((struct NetConnection *)(ecx))->Net_FindArmySlot(first_slot);
    ecx = (unsigned int)(g_netConnection);
    first_army = eax;
    eax = ((struct NetConnection *)(ecx))->Net_FindArmySlot(second_slot);
    second_army = eax;
    ecx = first_army;
    edx = second_army;
    eax = Army_SetAffiliation(ecx, edx, 0);
    edx = first_army;
    ecx = second_army;
    eax = Army_SetAffiliation(ecx, edx, 0);
    return eax;
}

/* 0x41ec70 */
uint32_t AM_FASTCALL Event_PlaySoundAtObject(const uint32_t *fallback_position, int32_t object_id, int32_t sound_code)
{
    struct ObjectHeader *obj = NULL;
    uint32_t sound_position;

    if (object_id != 0) {
        obj = (struct ObjectHeader *)((struct ObjUntyped *)(object_id))->ObjectId_Find();
    }

    if (obj == NULL) {
        sound_position = *fallback_position;
    } else {
        int32_t object_type_index = (int32_t)OBJID_TYPE(object_id) - 1;
        if (object_type_index >= 6 && object_type_index <= 8) {
            struct MapObject *rec = (struct MapObject *)obj;
            if (rec->type == 9 && rec->subtype == 12) {
                rec->pickup_flags |= 4;
            }
            sound_position = rec->placed_position;
        } else {
            sound_position = obj->position;
        }

        if ((uint16_t)sound_position == 0) {
            sound_position = (uint32_t)((struct ObjectHeader *)(obj))->Object_GetPosition();
            if ((uint16_t)sound_position == 0 && object_type_index == 1) {
                const struct ArmyItem *item = (const struct ArmyItem *)obj;
                sound_position = (uint16_t)item->deploy_position_x | ((uint32_t)(uint16_t)item->deploy_position_y << 16);
            }
        }
    }

    if (sound_code == -1) {
        sound_code = 0x7f;
    }

    uint32_t s4, s8;
    if (sound_code == 0x7e || sound_code == 0x84) {
        s8 = (uint32_t)-1;
        s4 = 0;
    } else {
        s4 = 0x96;
        s8 = 0x3ec;
    }

    return Explosion_StartAtShortPoint(sound_position, sound_position >> 16, (uint32_t)sound_code, 0, 0x45, s4, 0, 0, 0, s8);
}

/* 0x41ed40 */
uint32_t AM_FASTCALL Event_MoveMapObject(int32_t map_object_id, uint32_t *fallback_position, int32_t target_object_id)
{

    if (map_object_id == 0) {
        return 0;
    }

    struct MapObject *rec = (struct MapObject *)((struct ObjUntyped *)(map_object_id))->ObjectId_Find();
    if (rec == NULL) {
        return 0;
    }

    if (rec->weapon != NULL && rec->weapon->use_count == 0) {
        return (uint32_t)(uintptr_t)rec->weapon;
    }

    int32_t army_index = 0;
    do {
        if (Army_IsSargeHoldingItem((uint32_t)army_index, (int32_t)(uintptr_t)rec) != 0) {
            return 1;
        }
        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextActive();
    } while (army_index < ARMY_COUNT);

    int32_t map_object_type = OBJID_TYPE(map_object_id) - 1;
    if (map_object_type < 6 || map_object_type > 8) {
        return (uint32_t)map_object_type;
    }

    struct ObjectHeader *obj4 = NULL;
    if (target_object_id != 0) {
        obj4 = (struct ObjectHeader *)((struct ObjUntyped *)(target_object_id))->ObjectId_Find();
    }

    uint32_t destination_position;
    if (obj4 == NULL) {
        destination_position = *fallback_position;
    } else {
        int32_t target_type = OBJID_TYPE(target_object_id) - 1;
        uint32_t target_position;
        if (target_type < 6 || target_type > 8) {
            target_position = obj4->position;
        } else {
            target_position = ((struct MapObject *)obj4)->placed_position;
        }

        if ((int16_t)target_position != 0) {
            destination_position = target_position;
        } else {
            int32_t stored_position = ((struct ObjectHeader *)(obj4))->Object_GetPosition();
            if ((int16_t)stored_position != 0) {
                destination_position = (uint32_t)stored_position;
            }
        }
    }

    return MapObject_SetPosition(rec, (int16_t *)&destination_position);
}

/* 0x41ee20 */
uint32_t AM_FASTCALL Army_IsSargeHoldingItem(uint32_t army_index, int32_t item_address)
{
    struct Sarge *obj = ((struct ObjUntyped *)(army_index))->Army_GetSarge();
    if (obj == NULL) {
        return 0;
    }
    if (obj->first_slot_item == (void *)(item_address) ) {
        return 1;
    }
    return (obj->position_link == (void *)(item_address) ) ? 1 : 0;
}

/* 0x41ee50 */
uint32_t AM_FASTCALL Army_UpdateSlotPairCountOrIcons(int32_t first_slot_code, int32_t second_slot_code, int32_t update_mode)
{
    uint32_t eax = 0;
    int32_t first_army = -1;
    int32_t second_army = -1;
    int32_t slot_index;

    if (update_mode == 2) {
        g_game->draw_unoccupied_slot_icons = 1;
        eax = (uint32_t)(uintptr_t)g_game;
        return eax;
    }

    if (first_slot_code == -2 || first_slot_code == -3 || first_slot_code == -4 || first_slot_code == -5) {
        if (first_slot_code == -2) {
            slot_index = 0;
        } else if (first_slot_code == -3) {
            slot_index = 1;
        } else if (first_slot_code == -4) {
            slot_index = 2;
        } else {
            slot_index = 3;
        }
        eax = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(slot_index);
        first_army = (int32_t)eax;
    }

    if (second_slot_code == -2 || second_slot_code == -3 || second_slot_code == -4 || second_slot_code == -5) {
        if (second_slot_code == -2) {
            slot_index = 0;
        } else if (second_slot_code == -3) {
            slot_index = 1;
        } else if (second_slot_code == -4) {
            slot_index = 2;
        } else {
            slot_index = 3;
        }
        eax = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(slot_index);
        second_army = (int32_t)eax;
    }

    if (first_army >= 0 && second_army >= 0 && update_mode == 1) {
        eax = Army_IncrementSlotPairCount(first_army, second_army);
    }

    return eax;
}

/* 0x41ef00 */
uint32_t ObjUntyped::Event_ClearMapObjectPosition(void)
{
    int32_t object_id = (int32_t)this;
    struct NetConnection * edi;
    edi = (struct NetConnection *)((struct ObjUntyped *)(object_id))->ObjectId_Find();
    if (!edi) goto	L_done;
    if (!edi->map_object_cell_alias) goto	L_done;
    struct Game * g;
    g = g_game;
    if (g->network_role) {
        int32_t army_index;
        army_index = 0;
        do {
            Army_DropMatchingSlotItem((uint32_t)army_index, (int32_t)edi);
            army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextActive();
        } while (army_index < ARMY_COUNT);
    }
    int32_t object_type;
    object_type = object_id;
    object_type = (object_type >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;
    int32_t object_type_index;
    object_type_index = object_type - 1;
    if (object_type_index <= 5 || object_type_index >= 9) goto	L_done;
    if (!(edi->object_flag_alias & 1)) goto	L_done;
    ((struct MapObject *)((int32_t)edi))->ClearPositionAndGrid();
L_done:
    return 0;
}

/* 0x41ef60 */
uint32_t AM_FASTCALL Army_DropMatchingSlotItem(uint32_t army_index, int32_t item_address)
{
    struct Sarge *esi = ((struct ObjUntyped *)(army_index))->Army_GetSarge();
    if (esi != 0) {
        if (esi->first_slot_item == (void *)(item_address) ) {
            Sarge_DropSlotItem((struct Sarge *)(esi->position), 1, 0);
            ((struct Sarge *)((int32_t)esi))->Explosion_StartAtObjectPoint();
        }
        if (esi->position_link == (void *)(item_address) ) {
            Sarge_DropSlotItem((struct Sarge *)(esi->position), 2, 0);
            ((struct Sarge *)((int32_t)esi))->Explosion_StartAtObjectPoint();
        }
    }
    return 0;
}

/* 0x41efb0 */
uint32_t Armies_DispatchInactiveObjectEvents(void)
{

    int32_t army_index = 0;

    do {
        struct Army *army = Army_Get(army_index);

        struct ArmyItem *esi = army->items_begin;
        struct ArmyItem *eax_limit = army->items_end;

        while ((uint32_t)esi < (uint32_t)eax_limit) {
            uint32_t field_058 = esi->script_item_number;
            if (field_058 != 0 && field_058 != (uint32_t)-2) {
                if (esi->deployment_state == 0) {
                    ((struct SightedObject *)((struct SightedObject *)esi))->Event_DispatchObjectRemoval();
                }
            }
            esi = (struct ArmyItem *)((char *)esi + sizeof(struct ArmyItem));
        }

        int8_t count = (int8_t)army->vehicle_count;
        if (count > 0) {
            struct ArmyItem **esi_ptr = &army->vehicle_items[0];
            int32_t vehicle_index = 0;

            do {
                struct ArmyItem *ecx_val = *esi_ptr;
                if (ecx_val->trooper_count == 2) {
                    uint32_t field_058 = ecx_val->script_item_number;
                    if (field_058 != 0 && field_058 != (uint32_t)-2) {
                        ((struct SightedObject *)((struct SightedObject *)ecx_val))->Event_DispatchObjectRemoval();
                    }
                }
                vehicle_index++;
                esi_ptr++;
            } while (vehicle_index < count);
        }

        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextActive();
    } while (army_index < ARMY_COUNT);

    int32_t map_object_count = g_mapObjectCount;
    if (map_object_count > 0) {
        struct MapObject *rec = g_mapObjects;
        uint32_t map_object_index = 0;

        do {
            if (rec->hit_points == 0 && rec->max_hit_points != 0) {
                uint32_t field_058 = rec->script_item_number;
                if (field_058 != 0 && field_058 != (uint32_t)-2) {
                    ((struct SightedObject *)((struct SightedObject *)rec))->Event_DispatchObjectRemoval();
                }
            }
            map_object_index++;
            rec++;
        } while (map_object_index < (uint32_t)map_object_count);
    }

    return 0;
}

/* 0x41f080 */
int32_t AM_FASTCALL Armies_FindTrooperAtCell(int32_t cell_x, int32_t cell_y)
{
    int32_t army_index = 0;
    int32_t next_army_index = 0;
    int32_t target = (int32_t)((uint32_t)g_mapCellWidth * (uint32_t)cell_y +
                               (uint32_t)cell_x);

    do {
        struct Army *army = Army_Get(army_index);
        struct ArmyItem *item = army->items_begin;

        while (item < army->items_end) {
            if (item->deployment_state >= 2) {
                int32_t count = item->last_trooper_index;
                if (count >= 0) {
                    for (int32_t i = 0; i <= count; i++) {
                        struct Trooper *object = item->troopers[i];
                        if (object->cell == target)
                            return (int32_t)(uintptr_t)object;
                    }
                }
            }
            item++;
        }

        next_army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextActive();
        army_index = next_army_index;
    } while (next_army_index < ARMY_COUNT);

    return 0;
}

/* 0x41f110 */
uint32_t ObjUntyped::Object_IsBoardableType(void)
{
    void * object = (void *)this;
    uint32_t object_type = ((uint32_t *)object)[0] >> OBJID_SUBTYPE_SHIFT & OBJID_SUBTYPE_MASK;
    if (object_type != 5 && object_type != 4) {
        return 0;
    }
    return 1;
}

/* 0x41f130 */
uint32_t ObjUntyped::ArmyItem_FindCellCenterBehindVehicle(void)
{
    uint32_t item_address = (uint32_t)this;
    struct ArmyItem *item = (struct ArmyItem *)item_address;
    struct Sprite *sprite = item->sprite;
    double radius = sprite->pivot_to_bottom;
    int32_t dir, row, col;

    dir = Math_AddSignedRemainder((int16_t)item->direction_storage, 0x80);
    row = (int16_t)(int64_t)(g_directionY[dir] * radius + sprite->y) >> 4;
    col = (int16_t)(int64_t)(g_directionX[dir] * radius + sprite->x) >> 4;
    return ((struct ObjUntyped *)((uint32_t)Map_FindCellInSquareRings(item_address, row * g_mapCellWidth + col, 8, (CellCallback44a5e0)&ObjUntyped::Map_AcceptCellWithoutArmyItem)))->Grid_GetCellCenter();
}

/* 0x41f1d0 */
int32_t ObjUntyped::Map_AcceptCellWithoutArmyItem(void)
{
    int32_t cell = (int32_t)this;
    int32_t army_index;
    struct Army *army;
    struct ArmyItem *item;
    struct ArmyItem *end;

    army_index = (int32_t)OBJID_ARMY_PLUS1(AM_AT(int32_t, g_cellSearchContext)) - 1;
    ((struct ObjUntyped *)((uint32_t)cell))->Grid_GetCellCenter();
    if (((struct ObjUntyped *)(cell))->Map_IsCellBlocked() != 0)
        return 0;

    army = Army_Get(army_index);
    item = army->items_begin;
    end = army->items_end;
    while (item < end) {
        if (item->deployment_state >= 2) {
            if (item->cell == cell)
                return 0;
            for (int32_t i = 0; i <= item->last_trooper_index; i++) {
                if (item->troopers[i]->cell == cell)
                    return 0;
            }
        }
        item++;
    }
    return cell;
}

/* 0x41f260 */
uint32_t Armies_ResetMovementOrders(void)
{

  int32_t army_index = 0;

  do {
    struct Army *army = Army_Get(army_index);
    struct ArmyItem *item = army->items_begin;

    while (item < army->items_end) {
      if ((int32_t)item->deployment_state >= 2 && item->hit_points != 0 && item->follow_target == 0) {
        ArmyItem_SetOrder((intptr_t)item, 1, item->position, 0, 1, 2, 2, (uint32_t)-2, 0);
        item->at_order_cell = 1;
      }
      item++;
    }

    if ((int8_t)army->vehicle_count > 0) {
      int32_t count = (int8_t)army->vehicle_count;
      for (int32_t i = 0; i < count; i++) {
        struct Vehicle *vehicle = army->vehicles[i];
        if (vehicle->cell_index != 0) {
          vehicle->pending_event_id = -2;
          vehicle->target_position = g_emptyPosition;
          vehicle->requested_speed = 0;
          vehicle->current_speed = 0;
        }
      }
    }

    army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextActive();
  } while (army_index < ARMY_COUNT);

  return (uint32_t)army_index;
}
