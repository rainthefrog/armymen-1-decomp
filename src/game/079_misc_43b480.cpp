#include <windows.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"

#include "hybrid/079_misc_43b480.h"

/* 0x43b480 */
uint32_t AM_FASTCALL Obj43b480_InitObj43b480_43b480(uint32_t *item, struct Trooper *self, uint32_t kind)
{
    AM_TRACE(0x43b480);

    uint32_t *dst = (uint32_t *)self;
    uint32_t i;
    for (i = 0; i < 0xbc; i++) {
        dst[i] = 0;
    }

    ObjHead_449bd0(self, ((*item >> 0x1a) & 0x7) - 1, 4, kind, 0);

    uint16_t val = ((uint16_t *)a_50434c)[kind * 0x20];
    self->max_hit_points = (int16_t)val;
    self->hit_points = (int16_t)val;

    Obj_SetWrapped256Field74((int32_t)(uintptr_t)self, 0);

    self->field_0x068 = 0;
    self->fire_action_choice = 0xc;

    Obj43b480_CreateLinkedObj446190_43d570(self, kind);

    return Obj_AppendToArray0B8CountDC_43b5f0(self, (struct ArmyItem *)((void *)item));
}

/* 0x43b4f0 */
uint32_t AM_FASTCALL ObjHead_Init_43b4f0(uint32_t arg_1, void *arg_2, int32_t arg_3)
{
    AM_TRACE(0x43b4f0);

    struct Trooper *self = (struct Trooper *)arg_2;
    uint32_t *dst = (uint32_t *)self;
    uint32_t i;
    for (i = 0; i < 0xbc; i++) {
        dst[i] = 0;
    }

    self->owning_army_item = NULL;

    ObjHead_449bd0(self, arg_1, 4, (uint32_t)arg_3, 0);

    uint16_t val = ((uint16_t *)a_50434c)[(uint32_t)arg_3 * 0x20];
    self->max_hit_points = (int16_t)val;
    self->hit_points = (int16_t)val;

    Obj_SetWrapped256Field74((int32_t)(uintptr_t)self, 0);

    self->field_0x068 = 0;

    return Obj43b480_CreateLinkedObj446190_43d570(self, (uint32_t)arg_3);
}

/* 0x43b550 */
uint32_t AM_FASTCALL Obj43b480_InitSpriteAtPointWithDir_43b550(struct Trooper *arg_1, uint32_t arg_2, uint32_t arg_3)
{
    struct ActionState *obj;
    uint32_t updated_param_3;
    int16_t direction;

    AM_TRACE(0x43b550);
    updated_param_3 = arg_3;
    ObjHead_449bf0((struct ObjHead *)arg_1, (short *)(&updated_param_3));

    obj = arg_1->field_0x26c;
    if (obj != NULL) {
        ObjE4_SetFlag1Chain_414770(obj->sprite, 0);
    } else {
        obj = (struct ActionState *)((struct ObjUntyped *)(arg_1->object_id))->Obj4395b0_Create();
        arg_1->field_0x26c = obj;
        arg_1->field_0x068 = 1;
        arg_1->path.unit_id = arg_1->object_id;
    }

    direction = (int16_t)arg_2;
    arg_1->field_0x09c = 12;
    arg_1->field_0x078 = 12;
    arg_1->action_id = 12;
    arg_1->field_0x0a0 = (int32_t)direction;
    arg_1->field_0x098 = (int32_t)direction;
    Obj_SetWrapped256Field74((int32_t)arg_1, (int32_t)direction);
    arg_1->direction = direction;
    arg_1->alert_time_ms = 0;
    ((struct ActionState *)(obj))->Obj4395b0_SetPointAndDir_4396c0(updated_param_3);
    return Obj_CallObjE4SetFieldA0ThenStoreField0C_4396e0((uint32_t)(int32_t)direction, (struct ArmyItem *)((int32_t)(uintptr_t)obj));
}

/* 0x43b5f0 */
uint32_t AM_FASTCALL Obj_AppendToArray0B8CountDC_43b5f0(struct Trooper *unit, struct ArmyItem *item)
{
    AM_TRACE(0x43b5f0);
    int32_t idx = item->last_used_index + 1;
    item->last_used_index = idx;
    unit->owning_army_item = item;
    item->unit_slots[idx] = unit;

    uint32_t item_id = item->unit_type;
    uint32_t arg5 = (((item_id & 0xffffu) << 4) - 0x10u) | (uint32_t)idx;
    uint32_t arg4 = (uint32_t)(((unit->object_id >> 16) & 0x3f) - 1);
    uint32_t arg2 = (uint32_t)((((int32_t)item_id >> 26) & 7) - 1);
    ObjHead_449bd0(unit, arg2, 4, arg4, arg5);

    item->max_hit_points += unit->max_hit_points;
    item->field_0x01c += (uint16_t)unit->hit_points;
    uint32_t count = item->unit_count + 1;
    item->unit_count = count;
    return count;
}
