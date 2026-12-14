#include <windows.h>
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

/* 0x40e560 */
void MapObject::ClearPositionAndGrid(void)
{
    struct MapObject * map_object = this;
    if (g_enablePositionClear == 0)
        return;
    MapObject_RemoveCellContributions((int32_t)map_object, NULL);
    map_object->pickup_flags |= 0x60;
    map_object->x = 0;
    map_object->y = 0;
    map_object->cell_index = 0;
    map_object->embedded_sprite &= ~1u;
    if (map_object->object != 0)
        ((struct MapObject *)(map_object->object))->Object_ClearPointXLowByte();
    Sprite_ForceRelinkCells(&map_object->embedded_sprite, 1);
}

/* 0x40e5c0 */
uint32_t AM_FASTCALL MapObject_SetPosition(struct MapObject *map_object, int16_t *position)
{
    Object_SetPositionAndCell((struct ObjectHeader *)map_object, position);
    map_object->pickup_flags = (uint8_t)((map_object->pickup_flags & 0xdf) | 0x40);
    map_object->embedded_sprite |= 1;
    map_object->position_x = position[0];
    map_object->position_y = position[1];
    Sprite_ForceRelinkCells(&map_object->embedded_sprite, 1);
    return MapObject_UpdateCellGrids(map_object, 0, 0);
}

/* 0x40e600 */
uint32_t AM_FASTCALL GridObject_TestHitThreshold(struct GridObject *grid_object, int16_t impact_height)
{
    uint32_t object_subtype = (grid_object->first_hit.object_id >> OBJID_SUBTYPE_SHIFT) & OBJID_SUBTYPE_MASK;
    if (object_subtype == 2 || object_subtype == 26 || (object_subtype == 10 && grid_object->subtype == 11))
        return 0;

    if (impact_height > ((struct ObjectHeader *)(&grid_object->first_hit))->Object_GetHeight())
        return 0;

    uint8_t threshold = grid_object->hit_threshold;
    if (threshold == 0)
        return 1;

    if (g_game->network_role != 0)
        return threshold <= 250;

    uint32_t random_roll = lib_rand();
    return (random_roll & 0xff) > grid_object->hit_threshold;
}

/* 0x40e680 */
uint32_t MapObjectPositions_Nop(void)
{
    return 0;
}

/* 0x40e690 */
uint32_t ObjUntyped::Grid_ContainsPointInInnerBounds(void)
{
    uint32_t point = (uint32_t)this;
    return Rect_ContainsPoint(g_innerBounds, (void *)point);
}

/* 0x40e6a0 */
void ObjUntyped::MapObject_ClearArmyPositions(void)
{
    int32_t key = (int32_t)this;
    for (int32_t i = 0; i < g_mapObjectCount; i++) {
        struct MapObject *r = &g_mapObjects[i];
        if (r->army_list_class == 6 || r->army_index != key)
            continue;
        ((struct MapObject *)((int32_t)r))->ClearPositionAndGrid();
        r->pickup_flags |= 0x24;
    }
}

/* 0x40e700 */
uint32_t MapObject_ClearInactiveArmyPositions(void)
{
    uint8_t *army_active_slot = (uint8_t *)(&g_armies[0].active);
    int army_index = 0;
    while (1) {
        if (*(int *)army_active_slot == 0) {
            ((struct ObjUntyped *)(army_index))->MapObject_ClearArmyPositions();
        }
        army_active_slot += ARMY_SIZE;
        army_index++;
        if (army_active_slot >= (uint8_t *)g_activeArmyTableEnd) {
            break;
        }
    }
    return 0;
}
