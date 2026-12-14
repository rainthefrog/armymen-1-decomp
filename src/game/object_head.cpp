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

/* 0x449a90 */
uint32_t AM_FASTCALL Object_StoreArmySighting(int32_t army_index, struct Sarge *object)
{
    object->sighting_times[army_index] = (int32_t)g_game->simulation_time_ms;
    object->sighting_positions[army_index] = object->position;
    return object->position;
}

/* 0x449ab0 */
uint32_t AM_FASTCALL Object_HasArmySighting(int32_t army_index, struct Sarge *object)
{
    int32_t sighting_time = object->sighting_times[army_index];
    if (sighting_time == -1)
        return 0;
    int32_t object_id = (int32_t)object->object_id;
    if (OBJID_ARMY_PLUS1(object_id) - 1 == army_index)
        return 1;
    switch (OBJID_TYPE(object_id) - 1) {
    case OBJ_TYPE_UNIT - 1: case OBJ_TYPE_VEHICLE - 1: case OBJ_TYPE_SARGE - 1:
        return (uint32_t)(g_game->simulation_time_ms - (uint32_t)sighting_time) < g_sightingTimeoutMs;
    default:
        return 1;
    }
}

/* 0x449b10 */
uint32_t AM_FASTCALL Object_IsVisibleToArmy(uint32_t army_index, void *target)
{
    struct Sarge *obj = (struct Sarge *)target;
    uint8_t visibility_mode = g_allahMode;
    uint32_t owner_index;

    if (visibility_mode == 1 || g_sightingCountdownMs != 0)
        return 1;

    owner_index = ((uint32_t)((int32_t)obj->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U) - 1u;
    if (owner_index == army_index) {
        if (visibility_mode == 0)
            return 1;
        if (visibility_mode == 2)
            army_index = army_index == 0;
    } else if (visibility_mode == 2) {
        return 1;
    }

    int32_t sighting_time = obj->sighting_times[army_index];
    if (sighting_time == -1)
        return 0;

    uint32_t type_index = ((uint32_t)((int32_t)obj->object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK_U) - 1u;
    if (type_index == OBJ_TYPE_UNIT - 1 || type_index == OBJ_TYPE_SARGE - 1 || type_index == OBJ_TYPE_VEHICLE - 1)
        return (uint32_t)(g_game->simulation_time_ms - (uint32_t)sighting_time) < g_sightingTimeoutMs;
    return 1;
}

/* 0x449bd0 */
uint32_t AM_FASTCALL Object_SetPackedId(void *object, uint32_t army_index, uint32_t object_type, uint32_t type_index, uint32_t object_index)
{
    uint32_t packed_id = ObjectId_Pack(army_index, object_type, type_index, object_index);
    *(uint32_t *)object = packed_id;
    return packed_id;
}

/* 0x449bf0 */
uint32_t AM_FASTCALL Object_SetPositionAndCell(struct ObjectHeader *object, int16_t *point)
{

    object->x = point[0];
    object->y = point[1];

    int32_t cell = (int32_t)(int16_t)(point[1] >> 4) * (int32_t)(uint32_t)g_mapCellWidth
                 + (int32_t)(int16_t)(point[0] >> 4);
    object->cell_index = cell;

    uint32_t eax = g_validatePositionCell;
    if (eax == 0 || cell == 0) {
        return eax;
    }

    eax = ((struct ObjUntyped *)(cell))->Map_IsCellBlocked();
    if (eax == 0) {
        return 0;
    }

    int32_t object_id = (int32_t)object->object_id;
    int32_t object_type = (object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;
    int32_t type_index = object_type - 1;
    if (type_index == OBJ_TYPE_UNIT - 1 || type_index == OBJ_TYPE_TROOPER - 1 || type_index == OBJ_TYPE_VEHICLE - 1) {
        int32_t army_index = OBJID_ARMY_PLUS1(object_id) - 1;
        return ((struct ObjUntyped *)(army_index))->Army_IsLocallyControlled();
    }

    return (uint32_t)type_index;
}

/* 0x449c80 */
uint32_t ObjectHeader::Object_SavePositionAndCell(void)
{
    struct ObjectHeader * object = this;
    uint32_t current_cell = object->cell_index;
    uint32_t current_position = object->position;
    uint16_t current_word = object->facing_angle;

    object->stored_cell = current_cell;
    object->stored_position = current_position;
    object->stored_facing_angle = current_word;

    if (g_validatePositionCell != 0 && current_cell != 0) {
        uint32_t is_blocked = ((struct ObjUntyped *)(current_cell))->Map_IsCellBlocked();
        if (is_blocked != 0) {
            uint32_t val = object->cell_index;
            uint32_t shifted = val >> OBJID_TYPE_SHIFT;
            uint32_t masked = (shifted & OBJID_TYPE_MASK) - 1;

            if (masked == 1 || masked == 4) {
            } else if (masked == 2) {
            } else {
                return 0;
            }

            uint32_t val2 = object->cell_index;
            uint32_t shifted2 = val2 >> OBJID_ARMY_SHIFT;
            uint32_t masked2 = (shifted2 & OBJID_ARMY_MASK) - 1;
            ((struct ObjUntyped *)(masked2))->Army_IsLocallyControlled();
        }
    }
    return 0;
}

/* 0x449cf0 */
uint32_t ObjUntyped::Object_ClearStoredPosition(void)
{
    int32_t object = (int32_t)this;
    struct Sarge *obj = (struct Sarge *)(uintptr_t)object;

    obj->previous_cell = 0;
    obj->stored_position_x = 0;
    obj->stored_position_y = 0;
    obj->stored_facing_angle = 0;
    return 0;
}

static uint32_t rect_center(int32_t x0, int32_t y0, int32_t x1, int32_t y1)
{
    uint16_t x = (uint16_t)((uint16_t)((x1 - x0) >> 1) + (uint16_t)x0);
    uint16_t y = (uint16_t)((uint16_t)((y1 - y0) >> 1) + (uint16_t)y0);
    return (uint32_t)x | ((uint32_t)y << 16);
}

/* 0x449d10 */
int32_t ObjectHeader::Object_GetSpriteCenter(void)
{
    struct ObjectHeader * object = this;
    struct Sprite *s = NULL;
    switch (OBJID_TYPE(object->object_id)) {
    case OBJ_TYPE_VEHICLE:
        s = ((struct ArmyItem *)object)->sprite;
        break;
    case OBJ_TYPE_TROOPER:
        s = ((struct Trooper *)object)->action_state->sprite;
        break;
    case OBJ_TYPE_SARGE:
        s = ((struct Sarge *)object)->action_state->sprite;
        break;
    case OBJ_TYPE_7: case OBJ_TYPE_8: case OBJ_TYPE_9: {
        struct MapObject *r = (struct MapObject *)object;
        return (int32_t)rect_center(r->rect_left, r->rect_top, r->rect_right, r->rect_bottom);
    }
    case 10: {
        struct DamageableObject *r = (struct DamageableObject *)object;
        return (int32_t)rect_center(r->rect_left, r->rect_top, r->rect_right, r->rect_bottom);
    }
    }
    if (s == NULL)
        return (int32_t)object->position;
    return (int32_t)rect_center(s->rect_left, s->rect_top, s->rect_right, s->rect_bottom);
}

/* 0x449db0 */
uint32_t ObjectHeader::Object_GetTerrainHeight(void)
{
    struct ObjectHeader * object = this;
    uint32_t terrain_height = 0;
    switch (OBJID_TYPE((int32_t)object->object_id)) {
    case OBJ_TYPE_VEHICLE:
        if (((struct ArmyItem *)object)->sprite != NULL) {
            struct Sprite *s = ((struct ArmyItem *)object)->sprite;
            return (g_cellTerrainBytes[(int16_t)(s->y >> 4) * g_mapCellWidth + (int16_t)(s->x >> 4)] & 0xf0) >> 2;
        }
        return (g_cellTerrainBytes[object->cell_index] & 0xf0) >> 2;
    case OBJ_TYPE_TROOPER:
        if (((struct Trooper *)object)->action_state != NULL)
            return (g_cellTerrainBytes[object->cell_index] & 0xf0) >> 2;
        break;
    case OBJ_TYPE_SARGE:
        if (((struct Sarge *)object)->action_state != NULL)
            return (g_cellTerrainBytes[object->cell_index] & 0xf0) >> 2;
        break;
    case OBJ_TYPE_7: case OBJ_TYPE_8: case OBJ_TYPE_9: case OBJ_TYPE_10:
        terrain_height = (g_cellTerrainBytes[object->cell_index] & 0xf0) >> 2;
    }
    return terrain_height;
}

/* 0x449e90 */
uint32_t ObjectHeader::Object_GetRelativeHeight(void)
{
    struct ObjectHeader * object = this;
    int32_t object_id;
    int32_t object_type;
    const struct ActionState *sub;

    if (object == NULL) {
        return 0U;
    }
    object_id = object->object_id;
    object_type = (object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;
    switch (object_type) {
    case OBJ_TYPE_VEHICLE:
        return (uint32_t)(int32_t)g_unitTypeCellAddend[(object_id >> OBJID_SUBTYPE_SHIFT) & OBJID_SUBTYPE_MASK];
    case OBJ_TYPE_TROOPER:
        sub = ((const struct Trooper *)object)->action_state;
        if (sub == NULL) {
            return 0U;
        }
        {
            int32_t action_code = ((struct ObjUntyped *)(sub))->ActionState_GetSequenceAction();
            return ((struct ObjUntyped *)(action_code))->Action_GetHeight();
        }
    case OBJ_TYPE_SARGE:
        sub = ((const struct Sarge *)object)->action_state;
        if (sub == NULL) {
            return 0U;
        }
        {
            int32_t action_code = ((struct ObjUntyped *)(sub))->ActionState_GetSequenceAction();
            return ((struct ObjUntyped *)(action_code))->Action_GetHeight();
        }
    case OBJ_TYPE_7:
    case OBJ_TYPE_8:
    case OBJ_TYPE_9:
        return (uint32_t)((const struct MapObject *)object)->relative_height;
    case OBJ_TYPE_10:
        return (uint32_t)((const struct DamageableObject *)object)->relative_height;
    default:
        return 0U;
    }
}

/* 0x449f20 */
int32_t ObjectHeader::Object_GetHeight(void)
{
    struct ObjectHeader * object = this;
    int32_t object_height = 0;
    if (object == NULL)
        return object_height;
    switch (OBJID_TYPE((int32_t)object->object_id)) {
    case OBJ_TYPE_VEHICLE: {
        struct Sprite *s = ((struct ArmyItem *)object)->sprite;
        int32_t cell = s == NULL ? object->cell_index
                                 : (int16_t)(s->y >> 4) * g_mapCellWidth + (int16_t)(s->x >> 4);
        return ((g_cellTerrainBytes[cell] & 0xf0) >> 2) + g_unitTypeCellAddend[((int32_t)object->object_id >> OBJID_SUBTYPE_SHIFT) & OBJID_SUBTYPE_MASK];
    }
    case 5:
        if (((struct Trooper *)object)->action_state != NULL) {
            int32_t action_code = ((struct ObjUntyped *)(((struct Trooper *)object)->action_state))->ActionState_GetSequenceAction();
            return (int32_t)((struct ObjUntyped *)(action_code))->Action_GetHeight()
                   + ((g_cellTerrainBytes[object->cell_index] & 0xf0) >> 2);
        }
        break;
    case 6:
        if (((struct Sarge *)object)->action_state != NULL) {
            int32_t action_code = ((struct ObjUntyped *)(((struct Sarge *)object)->action_state))->ActionState_GetSequenceAction();
            return (int32_t)((struct ObjUntyped *)(action_code))->Action_GetHeight()
                   + ((g_cellTerrainBytes[object->cell_index] & 0xf0) >> 2);
        }
        break;
    case 7: case 8: case 9:
        object_height = ((g_cellTerrainBytes[object->cell_index] & 0xf0) >> 2) + ((struct MapObject *)object)->relative_height;
        break;
    case 10:
        object_height = ((g_cellTerrainBytes[object->cell_index] & 0xf0) >> 2) + ((struct DamageableObject *)object)->relative_height;
        break;
    }
    return object_height;
}

/* 0x44a030 */
uint32_t ArmyItem::Object_FormatDescription(void)
{
    struct ArmyItem * army_item = this;
    char name_buffer[100];
    char *description = (char *)g_itemDescriptionBuffer;
    uint32_t packed_id;
    int32_t army_index;
    int32_t object_index;

    if (army_item == NULL) {
        lib_sprintf(description, (const char *)g_nullDescription);
        return (uint32_t)(uintptr_t)description;
    }

    army_index = (int32_t)OBJID_ARMY_PLUS1(army_item->object_id) - 1;
    if (army_item->unit_name != NULL)
        lib_sprintf(name_buffer, g_stringFormat, army_item->unit_name);
    else
        name_buffer[0] = 0;

    packed_id = army_item->object_id;
    object_index = (int32_t)(packed_id & 0xffff) - 1;
    switch (OBJID_TYPE(packed_id)) {
    case OBJ_TYPE_UNIT:
        lib_sprintf(description, g_unitDescriptionFormat, g_gameTimeSeconds, g_gameTimeMillisPart, object_index, army_index, name_buffer);
        break;
    case OBJ_TYPE_VEHICLE:
        switch (OBJID_SUBTYPE(packed_id)) {
        case VEHICLE_JEEP:
            lib_sprintf(description, g_jeepDescriptionFormat, g_gameTimeSeconds, g_gameTimeMillisPart, object_index, army_index, name_buffer);
            break;
        case VEHICLE_TANK:
            lib_sprintf(description, g_tankDescriptionFormat, g_gameTimeSeconds, g_gameTimeMillisPart, object_index, army_index, name_buffer);
            break;
        case VEHICLE_HALFTRACK:
            lib_sprintf(description, g_halftrackDescriptionFormat, g_gameTimeSeconds, g_gameTimeMillisPart, object_index, army_index, name_buffer);
            break;
        case VEHICLE_CONVOY:
            lib_sprintf(description, g_convoyDescriptionFormat, g_gameTimeSeconds, g_gameTimeMillisPart, object_index, army_index, name_buffer);
            break;
        default:
            lib_sprintf(description, g_vehicleDescriptionFormat, g_gameTimeSeconds, g_gameTimeMillisPart, object_index, army_index, name_buffer);
            break;
        }
        break;
    case OBJ_TYPE_TROOPER: {
        const char *parent_name = army_item->parent_unit->unit_name;
        if (parent_name != NULL)
            lib_sprintf(name_buffer, g_stringFormat, parent_name);
        else
            name_buffer[0] = 0;
        packed_id = army_item->object_id;
        object_index = (int32_t)(packed_id & 0xffff) - 1;
        lib_sprintf(description, g_trooperDescriptionFormat, g_gameTimeSeconds, g_gameTimeMillisPart,
                    (int32_t)((packed_id - 1) & 0xf), object_index >> 4, army_index, name_buffer);
        break;
    }
    case OBJ_TYPE_SARGE:
        lib_sprintf(description, g_sargeDescriptionFormat, g_gameTimeSeconds, g_gameTimeMillisPart, army_index, name_buffer);
        break;
    default:
        lib_sprintf(description, g_unknownDescriptionFormat, g_gameTimeSeconds, g_gameTimeMillisPart, object_index, army_index);
        break;
    }
    return (uint32_t)(uintptr_t)description;
}

/* 0x44a2f0 */
uint32_t ObjUntyped::Object_StoreAllArmySightings(void)
{
    uint32_t object = (uint32_t)this;
    Object_StoreArmySighting(0, (struct Sarge *)(object));
    Object_StoreArmySighting(1, (struct Sarge *)(object));
    Object_StoreArmySighting(2, (struct Sarge *)(object));
    return (uint32_t)Object_StoreArmySighting(3, (struct Sarge *)(object));
}

/* 0x44a330 */
uint32_t Sarge::Object_UpdateCellList(void)
{
    struct Sarge * object = this;

    uint32_t cell_node_address = (uint32_t)(uintptr_t)object->cell_node;
    if (cell_node_address == 0) {
        return cell_node_address;
    }

    uint32_t current_cell = object->cell;
    uint32_t stored_cell = object->previous_cell;
    if (current_cell == stored_cell) {
        return cell_node_address;
    }

    uint32_t current_position = object->position;
    uint32_t stored_position = object->update_position;

    uint32_t object_id = object->object_id;
    uint32_t type_index = ((int32_t)object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;
    type_index--;

    return TargetGrid_MoveCellNode(type_index, (int32_t)(uintptr_t)object, (struct Sarge *)(stored_position), current_position);
}

/* 0x44a360 */
void AM_FASTCALL Object_RecordSighting(struct Sarge *observer, struct SightedObject *target)
{
    int32_t army_index;
    army_index = (int32_t)OBJID_ARMY_PLUS1(observer->object_id) - 1;
    if (g_suppressPrimarySargeSighting != 0 && OBJID_ARMY_PLUS1(target->header.object_id) == 1
        && OBJID_TYPE(target->header.object_id) == OBJ_TYPE_SARGE)
        return;
    if (target->sighting_times[army_index + 1] == g_game->simulation_time_ms)
        return;

    uint32_t already_seen;
    already_seen = Object_HasArmySighting(army_index, (struct Sarge *)target);
    uint32_t observer_id;
    observer_id = observer->object_id;
    if (OBJID_TYPE(observer_id) == OBJ_TYPE_SARGE) {
        struct Weapon * entry;
        entry = observer->current_weapon;
        if (OBJID_ARMY_PLUS1(observer_id) == 1 && (g_controlInputBits & 1) != 0 && entry->type == 5) {
            int32_t target_distance;
            target_distance = Math_ApproximatePointDistance(&observer->position, &target->header.position);
            int32_t sight_range;
            sight_range = (int32_t)(((struct ObjUntyped *)(observer))->Object_GetWeaponRange() + 48);
            if (target_distance < sight_range)
                goto	seen;
        }
        if (Rect_ContainsPointByExtent(observer->view_rect, &target->header.position) == 0)
            return;
    } else if (OBJID_SUBTYPE(observer_id) == 11) {
        if (observer->subtype == 201) {
            if (OBJID_TYPE(target->header.object_id) == OBJ_TYPE_TROOPER) {
                struct Trooper * unit;
                unit = (struct Trooper *)target;
                if (unit->action_state->sprite->flags & 0x40000000u)
                    return;
            }
            if (Map_AreCellsWithinAlternateSeparation(observer->cell, target->header.cell_index) == 0)
                return;
        } else if (Map_AreCellsWithinSeparation(observer->cell, target->header.cell_index) == 0) {
            return;
        }
    } else if (Object_IsCellWithinDistance((struct ObjectHeader *)((intptr_t)observer), target->header.cell_index) == 0) {
        return;
    }

seen:
    Object_StoreArmySighting(army_index, (struct Sarge *)((intptr_t)target));
    if (already_seen == 0 && OBJID_ARMY_PLUS1(observer->object_id) != OBJID_ARMY_PLUS1(target->header.object_id)
        && target->hit_points != 0)
        Event_Post(5, target->event_id, observer->object_id, 0, 0);
}

/* 0x44a4e0 */
uint32_t AM_FASTCALL Map_AreCellsWithinSeparation(uint32_t first_cell, uint32_t second_cell)
{
    uint32_t map_width = g_mapCellWidth;
    int32_t column_distance = (int32_t)(((first_cell % map_width) << 4) - ((second_cell % map_width) << 4));
    int32_t row_distance = (int32_t)(((first_cell / map_width) << 4) - ((second_cell / map_width) << 4));

    if (column_distance > (int32_t)g_maxColumnSeparation || column_distance < (int32_t)(0u - g_maxColumnSeparation))
        return 0;
    if (row_distance > (int32_t)g_maxRowSeparation || row_distance < (int32_t)(0u - g_maxRowSeparation))
        return 0;
    return 1;
}

/* 0x44a550 */
uint32_t AM_FASTCALL Map_AreCellsWithinAlternateSeparation(uint32_t first_cell, uint32_t second_cell)
{
    uint32_t map_width = g_mapCellWidth;
    int32_t column_distance = (int32_t)((first_cell % map_width) << 4) - (int32_t)((second_cell % map_width) << 4);
    int32_t row_distance = (int32_t)((first_cell / map_width) << 4) - (int32_t)((second_cell / map_width) << 4);

    if (column_distance > (int32_t)g_alternateColumnSeparation || column_distance < -(int32_t)g_alternateColumnSeparation)
        return 0;
    if (row_distance > (int32_t)g_alternateRowSeparation || row_distance < -(int32_t)g_alternateRowSeparation)
        return 0;
    return 1;
}

/* 0x44a5c0 */
uint32_t AM_FASTCALL Object_SetPositionAndNotifyCellChange(uint32_t object, uint32_t point)
{
    uint32_t new_position = point;
    uint32_t object_ptr = object;
    uint32_t result1 = ((struct ObjectHeader *)(object_ptr))->Object_SavePositionAndCell();
    uint32_t result2 = Object_SetPositionAndCell((struct ObjectHeader *)(object_ptr), (short *)(new_position));
    uint32_t result3 = ((struct Sarge *)(object_ptr))->Object_UpdateCellList();
    return result3;
}

#define CALL_CELL_CB(fn, cell_idx) ((((struct ObjUntyped *)(uintptr_t)(cell_idx))->*(fn))())

/* 0x44a5e0 */
uint32_t AM_FASTCALL Map_FindCellInSquareRings(uint32_t search_context, uint32_t center_cell, int32_t ring_count, CellCallback44a5e0 cell_callback)
{
    uint32_t x, y, flag, res;
    int32_t r, xl, xr, yt, yb, cxl, cxr, cyt, cyb, i;

    g_cellSearchContext = search_context;
    x = center_cell % g_mapCellWidth;
    y = center_cell / g_mapCellWidth;
    g_useWideEdgeMargin = 1;
    if (((struct ObjUntyped *)(center_cell))->Grid_IsCellInEdgeMargin() != 0) {
        g_useWideEdgeMargin = 0;
        flag = 0;
    } else {
        flag = g_useWideEdgeMargin;
    }
    xr = (int32_t)(x + 1);
    yt = (int32_t)(y - 1);
    for (r = 1; r <= ring_count; r++, xr++, yt--) {
        xl = (int32_t)(x - y) + yt;
        yb = (int32_t)(y - x) + xr;
        cxl = xl;
        cxr = xr;
        cyt = yt;
        cyb = yb;
        if (flag == 0) {
            if (cxl < 5 || cxl >= (int32_t)g_mapCellWidth - 5) cxl = 0;
            if (cxr < 5 || cxr >= (int32_t)g_mapCellWidth - 5) cxr = 0;
            if (cyt < 5 || cyt >= (int32_t)g_mapCellHeight - 5) cyt = 0;
            if (cyb < 5 || cyb >= (int32_t)g_mapCellHeight - 5) cyb = 0;
        } else {
            if (cxl < 14 || cxl >= (int32_t)g_mapCellWidth - 14) cxl = 0;
            if (cxr < 14 || cxr >= (int32_t)g_mapCellWidth - 14) cxr = 0;
            if (cyt < 14 || cyt >= (int32_t)g_mapCellHeight - 14) cyt = 0;
            if (cyb < 14 || cyb >= (int32_t)g_mapCellHeight - 14) cyb = 0;
        }
        for (i = xl; i <= xr; i++) {
            if (flag != 0) {
                if (i < 14 || i >= (int32_t)g_mapCellWidth - 14) continue;
            } else {
                if (i < 5 || i >= (int32_t)g_mapCellWidth - 5) continue;
            }
            if (cyt != 0) {
                res = CALL_CELL_CB(cell_callback, g_mapCellWidth * (uint32_t)cyt + (uint32_t)i);
                if (res != 0) return res;
                flag = g_useWideEdgeMargin;
            }
            if (cyb != 0) {
                res = CALL_CELL_CB(cell_callback, g_mapCellWidth * (uint32_t)cyb + (uint32_t)i);
                if (res != 0) return res;
                flag = g_useWideEdgeMargin;
            }
        }
        for (i = yt + 1; i <= yb - 1; i++) {
            if (flag != 0) {
                if (i < 14 || i >= (int32_t)g_mapCellHeight - 14) continue;
            } else {
                if (i < 5 || i >= (int32_t)g_mapCellHeight - 5) continue;
            }
            if (cxl != 0) {
                res = CALL_CELL_CB(cell_callback, g_mapCellWidth * (uint32_t)i + (uint32_t)cxl);
                if (res != 0) return res;
                flag = g_useWideEdgeMargin;
            }
            if (cxr != 0) {
                res = CALL_CELL_CB(cell_callback, g_mapCellWidth * (uint32_t)i + (uint32_t)cxr);
                if (res != 0) return res;
                flag = g_useWideEdgeMargin;
            }
        }
    }
    return 0;
}

#define CALL_CELL_CB(fn, cell_idx) ((((struct ObjUntyped *)(uintptr_t)(cell_idx))->*(fn))())
#pragma optimize("g", off)

/* 0x44a8c0 */
uint32_t AM_FASTCALL Map_FindCellInInsetRings(uint32_t search_context, uint32_t center_cell, int32_t ring_count, CellCallback44aca0 cell_callback)
{
    uint16_t map_width;
    uint32_t center_x;
    uint32_t center_y;
    uint32_t ring_index;
    uint32_t min_y_u;
    uint32_t max_x_u;
    uint32_t dx_minus_dy;
    uint32_t dy_minus_dx;

    map_width = g_mapCellWidth;
    center_x = center_cell % (uint32_t)map_width;
    g_cellSearchContext = search_context;
    g_ringSearchResetWord = 0U;
    g_ringSearchResetFlag = 0U;
    center_y = center_cell / (uint32_t)map_width;

    ring_index = (uint32_t)ring_count;
    if (ring_index == 0U) {
        return 0U;
    }

    max_x_u = center_x + ring_index;
    min_y_u = center_y - ring_index;
    dx_minus_dy = center_x - center_y;
    dy_minus_dx = center_y - center_x;

    do {
        int32_t min_x = (int32_t)(dx_minus_dy + min_y_u);
        int32_t max_x = (int32_t)max_x_u;
        int32_t min_y = (int32_t)min_y_u;
        int32_t max_y = (int32_t)(dy_minus_dx + max_x_u);
        int32_t left_x = min_x;
        int32_t right_x = max_x;
        int32_t top_y = min_y;
        int32_t bottom_y = max_y;

        if (min_x < 14 || min_x >= (int32_t)(uint32_t)map_width - 14) {
            left_x = 0;
        }
        if (max_x < 14 || max_x >= (int32_t)(uint32_t)map_width - 14) {
            right_x = 0;
        }
        if (min_y < 14 || min_y >= (int32_t)(uint32_t)g_mapCellHeight - 14) {
            top_y = 0;
        }
        if (max_y < 14 || max_y >= (int32_t)(uint32_t)g_mapCellHeight - 14) {
            bottom_y = 0;
        }

        if (min_x <= max_x) {
            int32_t column = min_x;
            do {
                if (column >= 14 && column < (int32_t)(uint32_t)map_width - 14) {
                    if (top_y != 0) {
                        uint32_t callback_result = CALL_CELL_CB(cell_callback, (uint32_t)top_y * (uint32_t)map_width + (uint32_t)column);
                        if (callback_result != 0U) {
                            return callback_result;
                        }
                        map_width = g_mapCellWidth;
                    }
                    if (bottom_y != 0) {
                        uint32_t callback_result = CALL_CELL_CB(cell_callback, (uint32_t)map_width * (uint32_t)bottom_y + (uint32_t)column);
                        if (callback_result != 0U) {
                            return callback_result;
                        }
                        map_width = g_mapCellWidth;
                    }
                }
                column = (int32_t)((uint32_t)column + 1U);
            } while (column <= max_x);
        }

        {
            int32_t row = (int32_t)(min_y_u + 1U);
            int32_t end_y = (int32_t)((uint32_t)max_y - 1U);
            if (row <= end_y) {
                do {
                    if (row >= 14 && row < (int32_t)(uint32_t)g_mapCellHeight - 14) {
                        if (left_x != 0) {
                            uint32_t callback_result = CALL_CELL_CB(cell_callback, (uint32_t)map_width * (uint32_t)row + (uint32_t)left_x);
                            if (callback_result != 0U) {
                                return callback_result;
                            }
                            map_width = g_mapCellWidth;
                        }
                        if (right_x != 0) {
                            uint32_t callback_result = CALL_CELL_CB(cell_callback, (uint32_t)map_width * (uint32_t)row + (uint32_t)right_x);
                            if (callback_result != 0U) {
                                return callback_result;
                            }
                            map_width = g_mapCellWidth;
                        }
                    }
                    row = (int32_t)((uint32_t)row + 1U);
                } while (row <= end_y);
            }
        }

        ring_index--;
        max_x_u--;
        min_y_u++;
    } while (ring_index != 0U);

    return 0U;
}
#pragma optimize("", on)

/* 0x44aab0 */
uint32_t AM_FASTCALL Map_FindCellInRings(uint32_t search_context, uint32_t center_cell, int32_t radius, uint32_t (*cell_callback)(uint32_t), int32_t horizontal_side, int32_t vertical_side)
{
    uint32_t map_width;
    uint32_t map_height;
    uint32_t center_x;
    uint32_t center_y;
    int32_t min_x;
    int32_t max_x;
    int32_t min_y;
    int32_t max_y;
    int32_t left_x;
    int32_t right_x;
    int32_t top_y;
    int32_t bottom_y;

    map_width = (uint32_t)g_mapCellWidth;
    g_cellSearchContext = search_context;
    center_x = center_cell % map_width;
    center_y = center_cell / map_width;

    min_x = (int32_t)(center_x - (uint32_t)radius);
    max_x = (int32_t)(center_x + (uint32_t)radius);
    min_y = (int32_t)(center_y - (uint32_t)radius);
    max_y = (int32_t)(center_y + (uint32_t)radius);

    left_x = min_x;
    if (min_x < 14 || min_x >= (int32_t)map_width - 14) {
        left_x = 0;
    }
    right_x = max_x;
    if (max_x < 14 || max_x >= (int32_t)map_width - 14) {
        right_x = 0;
    }

    map_height = (uint32_t)g_mapCellHeight;
    top_y = min_y;
    if (min_y < 14 || min_y >= (int32_t)map_height - 14) {
        top_y = 0;
    }
    bottom_y = max_y;
    if (max_y < 14 || max_y >= (int32_t)map_height - 14) {
        bottom_y = 0;
    }

    if (vertical_side < 0 && top_y != 0) {
        if (min_x <= max_x) {
            int32_t column = min_x;
            do {
                if (column >= 14) {
                    uint32_t cur_w = (uint32_t)g_mapCellWidth;
                    if (column < (int32_t)cur_w - 14) {
                        uint32_t callback_result = (((struct ObjUntyped *)((uint32_t)top_y * cur_w + (uint32_t)column))->*am_pmf_at((const void *)(cell_callback), (int32_t (ObjUntyped::**)(void))0))();
                        if (callback_result != 0U) {
                            return callback_result;
                        }
                    }
                }
                column = (int32_t)((uint32_t)column + 1U);
            } while (column <= max_x);
        }
    }

    if (vertical_side > 0 && bottom_y != 0) {
        if (min_x <= max_x) {
            int32_t column = min_x;
            do {
                if (column >= 14) {
                    uint32_t cur_w = (uint32_t)g_mapCellWidth;
                    if (column < (int32_t)cur_w - 14) {
                        uint32_t callback_result = (((struct ObjUntyped *)((uint32_t)bottom_y * cur_w + (uint32_t)column))->*am_pmf_at((const void *)(cell_callback), (int32_t (ObjUntyped::**)(void))0))();
                        if (callback_result != 0U) {
                            return callback_result;
                        }
                    }
                }
                column = (int32_t)((uint32_t)column + 1U);
            } while (column <= max_x);
        }
    }

    if (horizontal_side < 0 && left_x != 0) {
        if (min_y <= max_y) {
            int32_t row = min_y;
            do {
                if (row >= 14) {
                    uint32_t cur_h = (uint32_t)g_mapCellHeight;
                    if (row < (int32_t)cur_h - 14) {
                        uint32_t cur_w = (uint32_t)g_mapCellWidth;
                        uint32_t callback_result = (((struct ObjUntyped *)(cur_w * (uint32_t)row + (uint32_t)left_x))->*am_pmf_at((const void *)(cell_callback), (int32_t (ObjUntyped::**)(void))0))();
                        if (callback_result != 0U) {
                            return callback_result;
                        }
                    }
                }
                row = (int32_t)((uint32_t)row + 1U);
            } while (row <= max_y);
        }
    }

    if (horizontal_side > 0 && right_x != 0) {
        if (min_y <= max_y) {
            int32_t row = min_y;
            do {
                if (row >= 14) {
                    uint32_t cur_h = (uint32_t)g_mapCellHeight;
                    if (row < (int32_t)cur_h - 14) {
                        uint32_t cur_w = (uint32_t)g_mapCellWidth;
                        uint32_t callback_result = (((struct ObjUntyped *)(cur_w * (uint32_t)row + (uint32_t)right_x))->*am_pmf_at((const void *)(cell_callback), (int32_t (ObjUntyped::**)(void))0))();
                        if (callback_result != 0U) {
                            return callback_result;
                        }
                    }
                }
                row = (int32_t)((uint32_t)row + 1U);
            } while (row <= max_y);
        }
    }

    return 0U;
}

/* 0x44aca0 */
uint32_t AM_FASTCALL Map_CollectCellsInRings(void *object, int32_t center_cell, int32_t ring_count, CellCallback44aca0 cell_callback)
{
  int32_t cell_list[1000];
  int32_t *entry;
  int32_t cell_count;
  int32_t cell_index;
  int32_t cell;

  g_cellSearchContext = (uint32_t)(uintptr_t)object;
  g_cellListCallback = *(uint32_t *)&cell_callback;
  g_cellCallbackResult = 0;

  ((uint16_t *)(uintptr_t)g_cellListBuffer)[center_cell] = (uint16_t)center_cell;
  cell_list[0] = 2;
  cell_list[1] = center_cell;
  cell_list[2] = 0;
  entry = &cell_list[1];
  cell_index = 1;

  do {
    cell = *entry;
    g_cellListSource = (uint32_t)cell;
    if (cell == 0) {
      if (ring_count - 1 <= 0)
        break;
      ring_count--;
      cell_count = cell_list[0];
      if (cell_index < cell_count) {
        cell_count++;
        cell_list[0] = cell_count;
        cell_list[cell_count] = 0;
      }
    } else {
      cell_count = cell_list[0];
      if (cell_count >= 0x3d4)
        break;
      if (Map_AppendClearCell(cell + 1, cell_list) != 0 ||
          Map_AppendClearCell(cell - 1, cell_list) != 0 ||
          Map_AppendClearCell(cell + (int32_t)g_cellListStride, cell_list) != 0 ||
          Map_AppendClearCell(cell - (int32_t)g_cellListStride, cell_list) != 0)
        break;
    }
    cell_count = cell_list[0];
    cell_index++;
    entry++;
  } while (cell_index <= cell_count);

  cell_count = cell_list[0];
  while (cell_count != 0) {
    cell = cell_list[cell_count];
    ((uint16_t *)(uintptr_t)g_cellListBuffer)[cell] = 0;
    cell_count--;
  }
  return g_cellCallbackResult;
}

/* 0x44add0 */
uint32_t AM_FASTCALL Map_AppendClearCell(int32_t cell_index, int32_t *cell_list)
{
    uint16_t *cell_buffer;
    int32_t cell_count;

    if (((uint16_t *)(uintptr_t)g_cellListBuffer)[cell_index] != 0)
        return 0;
    if (((struct ObjUntyped *)((uint32_t)cell_index))->Grid_IsCellInEdgeMargin() != 0)
        return 0;
    g_cellCallbackResult = ((uint32_t (AM_FASTCALL *)(uint32_t))(uintptr_t)g_cellListCallback)((uint32_t)cell_index);
    if (((struct ObjUntyped *)(cell_index))->Map_IsCellBlocked() == 0) {
        cell_count = cell_list[0] + 1;
        cell_list[0] = cell_count;
        cell_list[cell_count] = cell_index;
        cell_buffer = (uint16_t *)(uintptr_t)g_cellListBuffer;
        cell_buffer[cell_index] = (uint16_t)g_cellListSource;
    }
    return g_cellCallbackResult;
}

/* 0x44ae40 */
uint32_t AM_FASTCALL Object_SetName(int32_t object, char *edx)
{
  struct MapObject *self = (struct MapObject *)(uintptr_t)object;
  char *source_name = edx;
  uint32_t name_length = 0;
  char *name_copy;

  if (source_name != NULL && source_name[0] != '\0') {
    name_copy = source_name + 1;
    while (*name_copy != '\0') {
      if ((uint8_t)*name_copy == '\n' || (uint8_t)*name_copy == '\r' || (uint8_t)*name_copy == '\t') {
        *name_copy = '\0';
        break;
      }
      ++name_copy;
    }
  }

  name_copy = source_name;
  while (*name_copy != '\0') {
    ++name_copy;
    ++name_length;
  }
  ++name_length;

  if (self->name != NULL)
    lib_free(self->name);
  self->name = (char *)(uintptr_t)lib_malloc(name_length);
  memcpy(self->name, source_name, name_length);
  return name_length;
}

/* 0x44aed0 */
uint32_t ObjUntyped::Object_FreeName(void)
{
    int32_t object = (int32_t)this;
    struct Game * const self_ = (struct Game *)object;
    if (self_->rule_filename.data != 0) {
        lib_free((void *)self_->rule_filename.data);
    }
    self_->rule_filename.data = 0;
    return 0;
}

/* 0x44aef0 */
uint32_t ObjUntyped::Map_IsCellWeightAtLeast(void)
{
    int32_t cell_index = (int32_t)this;
    uint8_t *weight_grid = (uint8_t *)(uintptr_t)g_cellMaxObjectWeights;
    int32_t cell_weight = (int32_t)weight_grid[cell_index];
    return (uint32_t)(cell_weight >= (int32_t)g_minimumCellWeight);
}

/* 0x44af10 */
uint32_t AM_FASTCALL Object_IsCellWithinDistance(struct ObjectHeader *object, uint32_t target_cell)
{
    uint32_t map_width;
    int32_t column_distance;
    int32_t row_distance;
    int32_t max_column_distance;
    int32_t max_row_distance;
    uint32_t source_cell;

    map_width = (uint32_t)g_mapCellWidth;
    column_distance = (int32_t)(int16_t)(object->position & 0xffffU) - (int32_t)((target_cell % map_width) << 4);
    row_distance = (int32_t)(int16_t)(object->position >> 16) - (int32_t)((target_cell / map_width) << 4);
    max_column_distance = (int32_t)g_maxColumnSeparation;
    if (column_distance > max_column_distance || column_distance < -max_column_distance) {
        return 0U;
    }
    max_row_distance = (int32_t)g_maxRowSeparation;
    if (row_distance > max_row_distance || row_distance < -max_row_distance) {
        return 0U;
    }
    source_cell = (uint32_t)object->cell_index;
    g_minimumCellWeight = (uint32_t)((struct ObjectHeader *)(object))->Object_ClassifyActionState();
    return (Map_VisitLineSteps(source_cell, target_cell, (void *)(uintptr_t)am_fnaddr_of(&ObjUntyped::Map_IsCellWeightAtLeast)) == 0) ? 1U : 0U;
}

typedef int32_t (*Map_VisitLineSteps_callback)(uint32_t);

/* 0x44af90 */
int32_t AM_FASTCALL Map_VisitLineSteps(uint32_t start_cell, uint32_t end_cell, void *cell_callback_ptr)
{
    Map_VisitLineSteps_callback cell_callback = (Map_VisitLineSteps_callback)cell_callback_ptr;

    uint32_t first_cell = start_cell;
    uint32_t last_cell = end_cell;

    if (first_cell == last_cell) {
        return 0;
    }
    if (first_cell > last_cell) {
        uint32_t tmp = first_cell;
        first_cell = last_cell;
        last_cell = tmp;
    }

    uint32_t map_width = (uint32_t)g_mapCellWidth;
    uint32_t first_row = first_cell / map_width;
    uint32_t last_row = last_cell / map_width;
    uint32_t last_column = last_cell % map_width;
    uint32_t index = ((last_row - first_row) * (g_lineStepRadius + 1U)) << 1;
    index -= first_cell % map_width;
    index += g_lineStepRadius + last_column;

    uint32_t offset = ((const uint32_t *)g_lineStepListOffsets)[index];
    const int16_t *line_steps = (const int16_t *)(uintptr_t)g_lineStepDeltas;
    int16_t cell_delta = line_steps[offset];

    if (cell_delta != 0) {
        const int16_t *next_cell = line_steps + offset + 1;
        do {
            first_cell += (uint32_t)cell_delta;
            int32_t callback_result = (((struct ObjUntyped *)(first_cell))->*am_pmf_at((const void *)(cell_callback), (int32_t (ObjUntyped::**)(void))0))();
            if (callback_result != 0) {
                return callback_result;
            }
            cell_delta = *next_cell++;
        } while (cell_delta != 0);
    }

    return 0;
}

/* 0x44b020 */
int32_t ObjUntyped::Object_GetAssociatedVehicle(void)
{
    void * object_pointer = (void *)this;
    struct ObjectHeader *object = (struct ObjectHeader *)(object_pointer);
    uint32_t object_type = OBJID_TYPE(object->object_id);

    if (object_type == OBJ_TYPE_SARGE) {
        return (int32_t)(uintptr_t)((struct Sarge *)object_pointer)->vehicle;
    }
    if (object_type == OBJ_TYPE_UNIT) {
        return (int32_t)((struct ArmyItem *)object_pointer)->follow_target;
    }

    int32_t army_index = 0;
    do {
        struct Sarge *army_object = ((struct ObjUntyped *)(army_index))->Army_GetSarge();
        if (army_object && (army_object->first_slot_item == object_pointer ||
                            army_object->position_link == object_pointer)) {
            return (int32_t)(uintptr_t)army_object;
        }
        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextActive();
    } while (army_index < ARMY_COUNT);

    return 0;
}

/* 0x44b080 */
uint32_t AM_FASTCALL Object_SetPositionAndNotifyScripts(uint32_t object, uint32_t point)
{
    uint32_t new_position = point;
    uint32_t object_ptr = object;
    uint32_t result1 = Object_SetPositionAndNotifyCellChange(object, point);
    uint32_t result2 = ((struct ObjUntyped *)(object_ptr))->Pad_UpdateObjectMembership();
    uint32_t result3 = Object_SetPositionAndNotifyCellChange(object_ptr, new_position);
    return result3;
}

/* 0x44b0a0 */
int32_t ObjectHeader::Object_GetPosition(void)
{
    struct ObjectHeader * object = this;
    int32_t packed_position;
    switch ((int32_t)OBJID_TYPE(object->object_id) - 1) {
    case 1:
        memcpy(&packed_position, ((struct ArmyItem *)object)->stored_position, sizeof packed_position);
        return packed_position;
    case 2:
        return (int32_t)((struct Vehicle *)object)->stored_position;
    case 5:
        return ((struct Sarge *)object)->stored_position;
    default:
        return (int32_t)object->stored_position;
    }
}
