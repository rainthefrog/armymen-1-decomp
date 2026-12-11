#include <windows.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"

#include "hybrid/073_then.h"

/* 0x4396e0 */
uint32_t AM_FASTCALL Obj_CallObjE4SetFieldA0ThenStoreField0C_4396e0(uint32_t value, struct ArmyItem *item)
{
    AM_TRACE(0x4396e0);
    struct ObjE4 *obj = (struct ObjE4 *)(uintptr_t)item->obj_e4_ptr;
    ObjE4_SetFieldA0_4146c0(obj, (int32_t)value);
    item->field_0x00c = value;
    if (value != 0xffffffffu)
        return obj->flags_linked_0x2;
    return 0;
}

/* 0x439700 */
uint32_t AM_FASTCALL Obj_RateLimitedTargetCheck_439700(struct Trooper *obj, struct Obj4490d0 *target)
{
    struct Weapon *record;
    uint32_t now;
    int32_t army_index;
    int32_t type;

    AM_TRACE(0x439700);
    if (target->field_0x294 == (int32_t)(intptr_t)obj)
        return UINT32_MAX;
    if (obj->field_0x068_low != 25)
        return 0;
    record = obj->weapon;
    if (record == NULL)
        return 0;

    now = g_game->time_ms_a;
    if (now - (uint32_t)obj->path.field_0x014[5] < 0x1388u)
        return 0;
    obj->path.field_0x014[5] = (int32_t)now;

    switch (record->kind) {
    case 22:
        if ((int16_t)target->field_0x01c >= (int16_t)target->field_0x01e)
            return 0;
        break;
    case 24:
        army_index = (int32_t)((target->field_0x000 >> 26) & 7u) - 1;
        if ((int8_t)Army_GetByIndex_41a160(army_index)->limit_level_state2 >= 3)
            return 0;
        break;
    case 25:
        army_index = (int32_t)((target->field_0x000 >> 26) & 7u) - 1;
        if ((int8_t)Army_GetByIndex_41a160(army_index)->limit_level_state3 >= 3)
            return 0;
        break;
    case 26:
        army_index = (int32_t)((target->field_0x000 >> 26) & 7u) - 1;
        if ((int8_t)Army_GetByIndex_41a160(army_index)->limit_level_state4 >= 3)
            return 0;
        break;
    }

    type = (int32_t)obj->weapon->kind;
    return type < 6 || type > 8;
}

/* 0x439800 */
void ActionState::Obj_CollectHitsAndVisitSurroundingCells_439800(void)
{
    struct ActionState * self = this;
    struct ObjE4 *image;
    struct Obj4490d0 *target;
    struct Obj42ff20 *current;
    uint32_t point;
    int32_t rejected;
    int32_t target_index;

    AM_TRACE(0x439800);
    image = self->sprite;
    target = image->field_0x00c_army;
    if ((((int32_t)target->field_0x000 >> 0x16) & 0xf) != 6)
        target = NULL;

    point = image->packed_point;
    current = (struct Obj42ff20 *)(intptr_t)((struct ObjUntyped *)((int16_t *)&point))->Grid_CollectHitsAtPoint();
    rejected = 0;
    while (current != NULL) {
        if (current != (struct Obj42ff20 *)(intptr_t)target) {
            if (target != NULL && target->vehicle == NULL && target->field_0x01c != 0) {
                int32_t result = (int32_t)Obj_RateLimitedTargetCheck_439700((struct Trooper *)(intptr_t)current,
                                                    (struct Obj4490d0 *)(intptr_t)target);
                if (result == 1) {
                    Obj4490d0_ApplyRecordAndSend_4495c0(target, (struct MapObject *)(intptr_t)current, 0);
                    rejected = 1;
                } else if (result < 0) {
                    rejected = 1;
                }
            }
            if (current->field_0x068 == 9 && current->field_0x06a == 11)
                Obj_ClearBit30OrCall439970After6000ms_4398d0((struct Obj4490d0 *)((int32_t)(intptr_t)current), (const unsigned int *)((void *)(intptr_t)target));
        }
        current = current->field_0x060;
    }

    target_index = target != NULL ? (int32_t)target->current_weapon_index : 0;
    if (target != NULL) {
        if ((int32_t)((struct ObjUntyped *)(target_index))->Army0Obj_GetWeaponSlotFirstDword() == 20)
            ((struct Obj4490d0 *)((uint32_t)(intptr_t)target))->Obj_VisitSurroundingCells();
        if (rejected == 0)
            target->field_0x294 = 0;
    }
}

/* 0x4398d0 */
void AM_FASTCALL Obj_ClearBit30OrCall439970After6000ms_4398d0(struct Obj4490d0 *self, const uint32_t *arg_2)
{
    AM_TRACE(0x4398d0);

    if (arg_2 != NULL) {
        int32_t idx = (int32_t)((*arg_2 >> 26) & 7u) - 1;
        int32_t obj = ((struct ObjUntyped *)(idx))->ArmySub124_GetField2c4ByArmyIndex();
        if (((struct ObjUntyped *)(obj))->Army0Obj_GetWeaponSlotFirstDword() == 0x14u) {
            if (((uint32_t)self->field_0x07c & 0x40000000u) != 0) {
                self->field_0x07c &= (int32_t)0xbfffffffu;
                self->field_0x070_b0 &= 0xefu;
                ObjE4_ForceRelinkGridCells_42d4e0(&self->field_0x07c, 1);
            }
            if (idx == 0 && (g_controlInputBits & 1) != 0) {
                ((struct ObjUntyped *)((uint32_t)self))->Obj_SendMsgType7ThenCall4463b0_446390();
            }
            return;
        }
    }

    uint32_t res = ((struct ObjUntyped *)((int32_t)(int8_t)self->field_0x074_b0))->Army_IsOccupied_41ac10();
    uint32_t elapsed = g_game->time_ms_a - (uint32_t)self->position_set_time_ms;
    if (elapsed > 0x1770u && (res & 1u) != 0) {
        ((struct NetConnection *)((uint32_t)self))->Obj_Call446390ThenPlaySound8b_439970();
    }
}

/* 0x439970 */
uint32_t NetConnection::Obj_Call446390ThenPlaySound8b_439970(void)
{
    struct NetConnection * self = this;
    AM_TRACE(0x439970);
    uint32_t edi;
    uint32_t edx_arg;
    int32_t ebx;
    struct Obj4490d0 *obj;
    uint32_t result;

    ebx = (int32_t)(int16_t)g_50515c;
    edi = (uint32_t)self->field_0x004;
    edx_arg = edi >> 16;
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->Obj_SendMsgType7ThenCall4463b0_446390();
    obj = ((struct ObjUntyped *)((intptr_t)(int8_t)self->field_0x074))->Army_GetObj4490d0();
    if (obj != NULL)
        result = obj->field_0x000;
    else
        result = 0;
    return Obj_PlaySoundWithZeroArg_434b90(edi, edx_arg, 0x8b, (uint32_t)(uintptr_t)a_4b4868, 0x45,
                     (uint32_t)ebx, 0, 1, result, 0x3eb);
}

/* 0x4399d0 */
uint32_t Obj4490d0::Obj_VisitSurroundingCells(void)
{
    struct Obj4490d0 * obj = this;
    AM_TRACE(0x4399d0);
    union {
        struct Obj4490d0 *obj;
        int16_t xy[2];
    } pos;
    int32_t cell;

    pos.obj = obj;

    Obj_GetPointAdjustedByFrameOrHeading_447a80(obj, (struct tagPOINTS *)(&pos));
    cell = (int16_t)(pos.xy[1] >> 4) * g_4e368c + (int16_t)(pos.xy[0] >> 4);

    Obj_ClearHit_439bb0(obj, cell - 1, 1);
    Obj_ClearHit_439bb0(obj, cell + 1, 1);
    Obj_ClearHit_439bb0(obj, cell - g_4e368c, 1);
    Obj_ClearHit_439bb0(obj, cell + g_4e368c, 1);
    Obj_ClearHit_439bb0(obj, cell - g_4e368c - 1, 1);
    Obj_ClearHit_439bb0(obj, cell - g_4e368c + 1, 1);
    Obj_ClearHit_439bb0(obj, cell + g_4e368c - 1, 1);
    Obj_ClearHit_439bb0(obj, cell + g_4e368c + 1, 1);

    Obj_ClearHit_439bb0(obj, cell - 2, 0);
    Obj_ClearHit_439bb0(obj, cell + 2, 0);
    Obj_ClearHit_439bb0(obj, cell - g_4e368c * 2, 0);
    Obj_ClearHit_439bb0(obj, cell + g_4e368c * 2, 0);
    Obj_ClearHit_439bb0(obj, cell - g_4e368c - 2, 0);
    Obj_ClearHit_439bb0(obj, cell - g_4e368c * 2 - 1, 0);
    Obj_ClearHit_439bb0(obj, cell - g_4e368c + 2, 0);
    Obj_ClearHit_439bb0(obj, cell - g_4e368c * 2 + 1, 0);
    Obj_ClearHit_439bb0(obj, cell + g_4e368c - 2, 0);
    Obj_ClearHit_439bb0(obj, cell + g_4e368c * 2 - 1, 0);
    Obj_ClearHit_439bb0(obj, cell + g_4e368c + 2, 0);
    return Obj_ClearHit_439bb0(obj, cell + g_4e368c * 2 + 1, 0);
}

/* 0x439bb0 */
uint32_t AM_FASTCALL Obj_ClearHit_439bb0(void *owner, uint32_t cell_index, uint32_t unused)
{
    AM_TRACE(0x439bb0);
    struct Obj4490d0 *self = (struct Obj4490d0 *)owner;
    struct Obj4490d0 *entry;
    uint32_t point;

    (void)unused;
    point = ((struct ObjUntyped *)(cell_index))->Grid_CellIndexToCenterXY();
    entry = (struct Obj4490d0 *)(uintptr_t)((struct ObjUntyped *)((int16_t *)&point))->Grid_CollectHitsAtPoint();
    while (entry != NULL) {
        if (entry->field_0x068_low == 9 && entry->field_0x06a == 11) {
            if (((uint32_t)entry->field_0x07c & 0x40000000u) != 0) {
                entry->field_0x07c &= (int32_t)0xbfffffffu;
                entry->field_0x070_b0 &= 0xefu;
                ObjE4_ForceRelinkGridCells_42d4e0(&entry->field_0x07c, 1);
            }
            if ((((uint32_t)self->field_0x000 >> 26) & 7u) == 1u &&
                (g_controlInputBits & 1) != 0) {
                ((struct Obj4490d0 *)(entry))->Obj_PlaySoundIfField4Nonzero_40d500();
                List6975f8_FillNodeFromTable6975f4_44da60((uint32_t)(int32_t)entry->xy[0],
                          (uint32_t)(int32_t)entry->xy[1], 0);
                ((struct ObjUntyped *)((uint32_t)(uintptr_t)entry))->Obj_SendMsgType7ThenCall4463b0_446390();
            }
        }
        entry = (struct Obj4490d0 *)(uintptr_t)entry->field_0x060;
    }
    return 0;
}
