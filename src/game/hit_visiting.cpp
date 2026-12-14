#include <windows.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"

/* 0x4396e0 */
uint32_t AM_FASTCALL ActionState_SetSpriteDirection(uint32_t target_direction, struct ArmyItem *action_state)
{
    struct Sprite *obj = (struct Sprite *)(uintptr_t)action_state->obj_e4_ptr;
    Sprite_QueueTargetAngle(obj, (int32_t)target_direction);
    action_state->cell = target_direction;
    if (target_direction != 0xffffffffu)
        return obj->flags;
    return 0;
}

/* 0x439700 */
uint32_t AM_FASTCALL Trooper_CheckTargetWithDelay(struct Trooper *trooper, struct Sarge *target_unit)
{
    struct Weapon *record;
    uint32_t current_time_ms;
    int32_t target_army_index;
    int32_t weapon_type;

    if (target_unit->linked_item == (int32_t)(intptr_t)trooper)
        return UINT32_MAX;
    if (trooper->type != 25)
        return 0;
    record = trooper->weapon;
    if (record == NULL)
        return 0;

    current_time_ms = g_game->simulation_time_ms;
    if (current_time_ms - (uint32_t)trooper->path.queued_waypoints[5] < 0x1388u)
        return 0;
    trooper->path.queued_waypoints[5] = (int32_t)current_time_ms;

    switch (record->type) {
    case 22:
        if ((int16_t)target_unit->hit_points >= (int16_t)target_unit->max_hit_points)
            return 0;
        break;
    case 24:
        target_army_index = (int32_t)((target_unit->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U) - 1;
        if ((int8_t)Army_Get(target_army_index)->strike_count >= 3)
            return 0;
        break;
    case 25:
        target_army_index = (int32_t)((target_unit->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U) - 1;
        if ((int8_t)Army_Get(target_army_index)->paradrop_count >= 3)
            return 0;
        break;
    case 26:
        target_army_index = (int32_t)((target_unit->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U) - 1;
        if ((int8_t)Army_Get(target_army_index)->recon_count >= 3)
            return 0;
        break;
    }

    weapon_type = (int32_t)trooper->weapon->type;
    return weapon_type < 6 || weapon_type > 8;
}

/* 0x439800 */
void ActionState::ProcessSpriteOverlaps(void)
{
    struct ActionState * action_state = this;
    struct Sprite *image;
    struct Sarge *target;
    struct GridObject *current;
    uint32_t sprite_point;
    int32_t keep_link;
    int32_t target_index;

    image = action_state->sprite;
    target = image->linked_unit;
    if (OBJID_TYPE((int32_t)target->object_id) != OBJ_TYPE_SARGE)
        target = NULL;

    sprite_point = image->packed_point;
    current = (struct GridObject *)(intptr_t)((struct ObjUntyped *)((int16_t *)&sprite_point))->Grid_CollectPointHits();
    keep_link = 0;
    while (current != NULL) {
        if (current != (struct GridObject *)(intptr_t)target) {
            if (target != NULL && target->vehicle == NULL && target->hit_points != 0) {
                int32_t result = (int32_t)Trooper_CheckTargetWithDelay((struct Trooper *)(intptr_t)current,
                                                    (struct Sarge *)(intptr_t)target);
                if (result == 1) {
                    Sarge_PickUpItemAndNotify(target, (struct MapObject *)(intptr_t)current, 0);
                    keep_link = 1;
                } else if (result < 0) {
                    keep_link = 1;
                }
            }
            if (current->type == 9 && current->subtype == 11)
                MapObject_UpdateTriggeredEffect((struct Sarge *)((int32_t)(intptr_t)current), (const unsigned int *)((void *)(intptr_t)target));
        }
        current = current->next_hit;
    }

    target_index = target != NULL ? (int32_t)target->weapon_slot : 0;
    if (target != NULL) {
        if ((int32_t)((struct ObjUntyped *)(target_index))->Sarge_GetWeaponSlotType() == 20)
            ((struct Sarge *)((uint32_t)(intptr_t)target))->Unit_ProcessNeighborCells();
        if (keep_link == 0)
            target->linked_item = 0;
    }
}

/* 0x4398d0 */
void AM_FASTCALL MapObject_UpdateTriggeredEffect(struct Sarge *map_object, const uint32_t *target_id)
{

    if (target_id != NULL) {
        int32_t target_army_index = (int32_t)((*target_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U) - 1;
        int32_t weapon_slot = ((struct ObjUntyped *)(target_army_index))->Army_GetSargeWeaponIndex();
        if (((struct ObjUntyped *)(weapon_slot))->Sarge_GetWeaponSlotType() == 0x14u) {
            if (((uint32_t)map_object->placement_word & 0x40000000u) != 0) {
                map_object->placement_word &= (int32_t)0xbfffffffu;
                map_object->pickup_flags &= 0xefu;
                Sprite_ForceRelinkCells(&map_object->placement_word, 1);
            }
            if (target_army_index == 0 && (g_controlInputBits & 1) != 0) {
                ((struct ObjUntyped *)((uint32_t)map_object))->MapObject_NotifyRemoval();
            }
            return;
        }
    }

    uint32_t army_active = ((struct ObjUntyped *)((int32_t)(int8_t)map_object->army_index))->Army_IsLocallyControlled();
    uint32_t elapsed_ms = g_game->simulation_time_ms - (uint32_t)map_object->position_set_time_ms;
    if (elapsed_ms > 0x1770u && (army_active & 1u) != 0) {
        ((struct NetConnection *)((uint32_t)map_object))->MapObject_NotifyAndStartExplosion();
    }
}

/* 0x439970 */
uint32_t NetConnection::MapObject_NotifyAndStartExplosion(void)
{
    struct NetConnection * map_object = this;
    uint32_t packed_point;
    uint32_t position_y;
    int32_t damage_scale;
    struct Sarge *obj;
    uint32_t source_id;

    damage_scale = (int32_t)(int16_t)g_explosionDamageScale;
    packed_point = (uint32_t)map_object->following_word;
    position_y = packed_point >> 16;
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)map_object))->MapObject_NotifyRemoval();
    obj = ((struct ObjUntyped *)((intptr_t)(int8_t)map_object->record_lookup_payload))->Army_GetSarge();
    if (obj != NULL)
        source_id = obj->object_id;
    else
        source_id = 0;
    return Explosion_StartAtShortPoint(packed_point, position_y, 0x8b, (uint32_t)(uintptr_t)g_impactAreaBounds, 0x45,
                     (uint32_t)damage_scale, 0, 1, source_id, 0x3eb);
}

/* 0x4399d0 */
uint32_t Sarge::Unit_ProcessNeighborCells(void)
{
    struct Sarge * unit = this;
    union {
        struct Sarge *unit;
        int16_t adjusted_position[2];
    } pos;
    int32_t center_cell;

    pos.unit = unit;

    Object_ComputeFirePoint(unit, (struct tagPOINTS *)(&pos));
    center_cell = (int16_t)(pos.adjusted_position[1] >> 4) * g_mapCellWidth + (int16_t)(pos.adjusted_position[0] >> 4);

    Grid_ClearCellTrigger(unit, center_cell - 1, 1);
    Grid_ClearCellTrigger(unit, center_cell + 1, 1);
    Grid_ClearCellTrigger(unit, center_cell - g_mapCellWidth, 1);
    Grid_ClearCellTrigger(unit, center_cell + g_mapCellWidth, 1);
    Grid_ClearCellTrigger(unit, center_cell - g_mapCellWidth - 1, 1);
    Grid_ClearCellTrigger(unit, center_cell - g_mapCellWidth + 1, 1);
    Grid_ClearCellTrigger(unit, center_cell + g_mapCellWidth - 1, 1);
    Grid_ClearCellTrigger(unit, center_cell + g_mapCellWidth + 1, 1);

    Grid_ClearCellTrigger(unit, center_cell - 2, 0);
    Grid_ClearCellTrigger(unit, center_cell + 2, 0);
    Grid_ClearCellTrigger(unit, center_cell - g_mapCellWidth * 2, 0);
    Grid_ClearCellTrigger(unit, center_cell + g_mapCellWidth * 2, 0);
    Grid_ClearCellTrigger(unit, center_cell - g_mapCellWidth - 2, 0);
    Grid_ClearCellTrigger(unit, center_cell - g_mapCellWidth * 2 - 1, 0);
    Grid_ClearCellTrigger(unit, center_cell - g_mapCellWidth + 2, 0);
    Grid_ClearCellTrigger(unit, center_cell - g_mapCellWidth * 2 + 1, 0);
    Grid_ClearCellTrigger(unit, center_cell + g_mapCellWidth - 2, 0);
    Grid_ClearCellTrigger(unit, center_cell + g_mapCellWidth * 2 - 1, 0);
    Grid_ClearCellTrigger(unit, center_cell + g_mapCellWidth + 2, 0);
    return Grid_ClearCellTrigger(unit, center_cell + g_mapCellWidth * 2 + 1, 0);
}

/* 0x439bb0 */
uint32_t AM_FASTCALL Grid_ClearCellTrigger(void *sweeping_unit, uint32_t target_cell, uint32_t unused)
{
    struct Sarge *self = (struct Sarge *)sweeping_unit;
    struct Sarge *entry;
    uint32_t cell_center;

    (void)unused;
    cell_center = ((struct ObjUntyped *)(target_cell))->Grid_GetCellCenter();
    entry = (struct Sarge *)(uintptr_t)((struct ObjUntyped *)((int16_t *)&cell_center))->Grid_CollectPointHits();
    while (entry != NULL) {
        if (entry->type == 9 && entry->subtype == 11) {
            if (((uint32_t)entry->placement_word & 0x40000000u) != 0) {
                entry->placement_word &= (int32_t)0xbfffffffu;
                entry->pickup_flags &= 0xefu;
                Sprite_ForceRelinkCells(&entry->placement_word, 1);
            }
            if ((((uint32_t)self->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U) == 1u &&
                (g_controlInputBits & 1) != 0) {
                ((struct Sarge *)(entry))->Explosion_StartAtObjectPoint();
                Effect_SpawnScar((uint32_t)(int32_t)entry->xy[0],
                          (uint32_t)(int32_t)entry->xy[1], 0);
                ((struct ObjUntyped *)((uint32_t)(uintptr_t)entry))->MapObject_NotifyRemoval();
            }
        }
        entry = (struct Sarge *)(uintptr_t)entry->next_hit;
    }
    return 0;
}
