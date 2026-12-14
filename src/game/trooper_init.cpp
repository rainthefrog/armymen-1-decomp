#include <windows.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"

/* 0x43b480 */
uint32_t AM_FASTCALL Trooper_InitForArmyItem(uint32_t *army_item, struct Trooper *trooper, uint32_t trooper_type)
{

    uint32_t *clear_words = (uint32_t *)trooper;
    uint32_t word_index;
    for (word_index = 0; word_index < 0xbc; word_index++) {
        clear_words[word_index] = 0;
    }

    Object_SetPackedId(trooper, ((*army_item >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK) - 1, 4, trooper_type, 0);

    uint16_t initial_hit_points = ((uint16_t *)g_unitMaxHitPoints)[trooper_type * 0x20];
    trooper->max_hit_points = (int16_t)initial_hit_points;
    trooper->hit_points = (int16_t)initial_hit_points;

    Obj_SetWrapped256Field74((int32_t)(uintptr_t)trooper, 0);

    trooper->movement_state = 0;
    trooper->fire_action = 0xc;

    Trooper_CreateWeapon(trooper, trooper_type);

    return ArmyItem_AppendTrooper(trooper, (struct ArmyItem *)((void *)army_item));
}

/* 0x43b4f0 */
uint32_t AM_FASTCALL Trooper_InitForArmy(uint32_t army_index, void *trooper, int32_t trooper_type)
{

    struct Trooper *self = (struct Trooper *)trooper;
    uint32_t *clear_words = (uint32_t *)self;
    uint32_t word_index;
    for (word_index = 0; word_index < 0xbc; word_index++) {
        clear_words[word_index] = 0;
    }

    self->army_item = NULL;

    Object_SetPackedId(self, army_index, 4, (uint32_t)trooper_type, 0);

    uint16_t initial_hit_points = ((uint16_t *)g_unitMaxHitPoints)[(uint32_t)trooper_type * 0x20];
    self->max_hit_points = (int16_t)initial_hit_points;
    self->hit_points = (int16_t)initial_hit_points;

    Obj_SetWrapped256Field74((int32_t)(uintptr_t)self, 0);

    self->movement_state = 0;

    return Trooper_CreateWeapon(self, (uint32_t)trooper_type);
}

/* 0x43b550 */
uint32_t AM_FASTCALL Trooper_PlaceSprite(struct Trooper *trooper, uint32_t placement_direction, uint32_t packed_point)
{
    struct ActionState *obj;
    uint32_t placement_point;
    int16_t initial_direction;

    placement_point = packed_point;
    Object_SetPositionAndCell((struct ObjectHeader *)trooper, (short *)(&placement_point));

    obj = trooper->action_state;
    if (obj != NULL) {
        Sprite_ActivateChain(obj->sprite, 0);
    } else {
        obj = (struct ActionState *)((struct ObjUntyped *)(trooper->object_id))->ActionState_Create();
        trooper->action_state = obj;
        trooper->movement_state = 1;
        trooper->path.unit_id = trooper->object_id;
    }

    initial_direction = (int16_t)placement_direction;
    trooper->previous_stored_action = 12;
    trooper->held_mode = 12;
    trooper->action = 12;
    trooper->previous_stored_direction = (int32_t)initial_direction;
    trooper->last_heading = (int32_t)initial_direction;
    Obj_SetWrapped256Field74((int32_t)trooper, (int32_t)initial_direction);
    trooper->direction = initial_direction;
    trooper->alert_time_ms = 0;
    ((struct ActionState *)(obj))->SetSpritePosition(placement_point);
    return ActionState_SetSpriteDirection((uint32_t)(int32_t)initial_direction, (struct ArmyItem *)((int32_t)(uintptr_t)obj));
}

/* 0x43b5f0 */
uint32_t AM_FASTCALL ArmyItem_AppendTrooper(struct Trooper *trooper, struct ArmyItem *item)
{
    int32_t unit_slot = item->last_trooper_index + 1;
    item->last_trooper_index = unit_slot;
    trooper->army_item = item;
    item->troopers[unit_slot] = trooper;

    uint32_t army_item_id = item->object_id;
    uint32_t unit_id_suffix = (((army_item_id & 0xffffu) << 4) - 0x10u) | (uint32_t)unit_slot;
    uint32_t trooper_type = (uint32_t)(OBJID_SUBTYPE(trooper->object_id) - 1);
    uint32_t army_index = (uint32_t)(OBJID_ARMY_PLUS1((int32_t)army_item_id) - 1);
    Object_SetPackedId(trooper, army_index, 4, trooper_type, unit_id_suffix);

    item->max_hit_points += trooper->max_hit_points;
    item->hit_points += (uint16_t)trooper->hit_points;
    uint32_t unit_count = item->trooper_count + 1;
    item->trooper_count = unit_count;
    return unit_count;
}
