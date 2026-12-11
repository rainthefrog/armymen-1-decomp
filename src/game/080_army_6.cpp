#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/080_army_6.h"

/* 0x43b660 */
uint32_t ArmyItem::ArmyItem_43b660(void)
{
    struct ArmyItem * arg_1 = this;
    AM_TRACE(0x43b660);
    struct Trooper **slot = (struct Trooper **)&arg_1->unit_slots[0];
    int32_t i = 0;
    struct Trooper *last = slot[0];

    arg_1->field_0x2b4 = 1;

    if (arg_1->last_used_index >= 0) {
        do {
            struct ActionState *rec = slot[i]->field_0x26c;
            rec->sprite->flags_linked_0x2 |= 0x40000000;
            ObjE4_ClearBit0Chain_4147c0(rec->sprite, 0);
            last = slot[i + 1];
            i++;
        } while (i <= arg_1->last_used_index);
    }

    return (uint32_t)last;
}

/* 0x43b6c0 */
uint32_t ArmyItem::ArmyItem_43b6c0(void)
{
    struct ArmyItem * arg_1 = this;
    AM_TRACE(0x43b6c0);
    struct Trooper **items = arg_1->unit_slots;
    int32_t count = arg_1->last_used_index;
    struct Trooper *obj;
    int32_t *ptr;
    int32_t i = 0;

    arg_1->field_0x2b4 = 0;

    if (count > 0) {
        do {
            obj = items[i];
            ptr = (int32_t *)obj->hit_points;
            *ptr |= 1;
            i++;
        } while (i <= count);
    }

    return (uint32_t)items[i];
}

/* 0x43b710 */
uint32_t AM_FASTCALL ArmyItem_Update_43b710(struct ArmyItem *self_, const int16_t *dir)
{
    AM_TRACE(0x43b710);
    struct Trooper *selected = self_->unit_slots[self_->field_0x06c_dword];
    int32_t i;

    if (selected == 0) {
        return 0;
    }
    ((struct ArmyItem *)(self_))->Obj_GetId_43b780();
    Obj43b480_SetModeAndStorePos_43d680(selected, dir);
    for (i = 0; i <= self_->last_used_index; i++) {
        struct Trooper *unit = self_->unit_slots[i];
        unit->aim_override_active = 0;
        if (unit != selected) {
            Obj43b480_UpdateFollowTarget_43d960(unit, (uint32_t)(int32_t)selected->direction);
        }
    }
    ((struct ArmyItem *)(self_))->ArmyItem_43baf0();
    return 0;
}

/* 0x43b780 */
uint32_t ArmyItem::Obj_GetId_43b780(void)
{
    struct ArmyItem * self_ = this;
    AM_TRACE(0x43b780);
    return self_->unit_type;
}

/* 0x43b790 */
uint32_t ArmyItem::ArmyItem_Clear278AndUpdateFollowTargetsOfOthers_43b790(uint32_t target)
{
    struct ArmyItem * self_ = this;
    AM_TRACE(0x43b790);

    uint32_t index = (uint32_t)self_->allocated |
                     ((uint32_t)(uint16_t)self_->field_0x06e << 16);
    struct Trooper *selected = self_->unit_slots[index];
    int32_t i;

    ((struct ArmyItem *)(self_))->Obj_GetId_43b780();
    ((struct Trooper *)(selected))->Obj43b480_UpdatePathThenSetModeAndPos_43d900(target);
    selected->move_wait_ticks = 0;

    for (i = 0; i <= self_->last_used_index; i++) {
        struct Trooper *unit = self_->unit_slots[i];
        unit->aim_override_active = 0;
        if (unit != selected) {
            unit->move_wait_ticks = 0;
            Obj43b480_UpdateFollowTarget_43d960(unit, (uint32_t)(int32_t)unit->direction);
        }
    }

    ((struct ArmyItem *)(self_))->ArmyItem_43baf0();
    return 0;
}

/* 0x43b810 */
uint32_t ArmyItem::ArmyItem_ClearObj43b480_43b810(void)
{
    struct ArmyItem * self_ = this;
    AM_TRACE(0x43b810);

    uint32_t r = ((struct ArmyItem *)(self_))->Obj_GetId_43b780();

    int32_t count = self_->last_used_index;

    if (count >= 0) {
        struct Trooper **ptr = self_->unit_slots;
        int32_t i = 0;
        do {
            ptr[i]->target = 0;
            ptr[i]->target_object_id = 0;
            ptr[i]->aim_override_active = 0;
            i++;
        } while (i <= count);
    }

    if (self_->link_object != 0) {
        ((struct ObjUntyped *)(self_->link_object))->Obj_SetField0x30FromPtr10Field0c_423400();
    }

    for (int32_t j = 0; j <= self_->last_used_index; j++) {
        if ((int16_t)self_->unit_slots[j]->hit_points > 0) {
            ((struct Trooper *)(self_->unit_slots[j]))->Obj43b480_Update_43cba0();
        }
    }

    ((struct ArmyItem *)(self_))->ArmyItem_43baf0();

    return r;
}

/* 0x43b8a0 */
uint32_t AM_FASTCALL Obj43b480_SetModeFromCellCrossProductOrField8_43b8a0(int32_t arg_1, int32_t arg_2, int32_t arg_3)
{
    AM_TRACE(0x43b8a0);
    struct Trooper *a = (struct Trooper *)arg_1;
    struct Trooper *b = (struct Trooper *)arg_2;

    if (arg_3 != 0) {
        a->field_0x07c = 1;
        return Obj43b480_SetMode_43e110(a, 0x13, (uint32_t)(int32_t)a->direction);
    }

    int32_t si = b->direction;
    if (*(int16_t *)((char *)b + 0xb8) < 0) {
        si += 0x80;
    }
    if (si >= 0x100) {
        si -= 0x100;
    }

    uint32_t pos = b->field_0x004_packed;
    int16_t v1 = (int16_t)(int32_t)(((double *)a_4e9f78)[si] * *(double *)0x4a0d10);
    int16_t cx = (int16_t)((int16_t)(pos >> 16) - v1);
    cx >>= 4;
    int32_t bp = (int32_t)cx * (int32_t)(uint32_t)g_4e368c;

    int16_t v2 = (int16_t)(int32_t)(((double *)a_4ea778)[si] * *(double *)0x4a0d10);
    int16_t di = (int16_t)((int16_t)pos - v2);
    di >>= 4;
    bp += (int32_t)di;

    int32_t cross = Map_CellCrossProduct((uint32_t)a->cell, (uint32_t)b->cell, (uint32_t)bp);
    if (cross < 0) {
        si += 0x40;
    } else {
        si -= 0x40;
    }
    if (si < 0) {
        si += 0x100;
    }
    if (si >= 0x100) {
        si -= 0x100;
    }

    uint32_t r = ((struct ObjUntyped *)((uint32_t)si))->Round_ThisDownToShiftIfPointsFar_43b9b0(a->field_0x004_packed, g_4e3aa4);
    uint32_t ret = Obj43b480_SetMode_43e110(a, 0, r);
    a->field_0x07c = 1;
    return ret;
}

/* 0x43b9b0 */
uint32_t ObjUntyped::Round_ThisDownToShiftIfPointsFar_43b9b0(uint32_t a2, uint32_t a3)
{
    uint32_t self_ = (uint32_t)this;
    AM_TRACE(0x43b9b0);

    int32_t diff_x = (int16_t)(uint16_t)a2 - (int16_t)(uint16_t)a3;

    int32_t diff_y = (int16_t)(uint16_t)(a2 >> 16) - (int16_t)(uint16_t)(a3 >> 16);

    if (diff_x < 0)
        diff_x = -diff_x;
    if (diff_y < 0)
        diff_y = -diff_y;

    if (diff_x >= 0x30 || diff_y >= 0x30) {
        uint32_t shift = g_4b89a4 & 0x1f;
        return (self_ >> shift) << shift;
    }

    return self_;
}

/* 0x43b9f0 */
uint32_t AM_STDCALL Armies_SetField2b4OnItemsNearPoint(uint32_t arg_1)
{
    AM_TRACE(0x43b9f0);

    int16_t x = (int16_t)(arg_1 >> 16);
    int16_t y = (int16_t)(arg_1 & 0xffff);
    int32_t cell = (int32_t)(int16_t)(x >> 4) * (int32_t)g_4e368c + (int32_t)(int16_t)(y >> 4);

    int32_t army_index = 0;
    for (;;) {
        if (g_armies[army_index].active != 0) {
            struct Army *army = Army_Get(army_index);

            for (struct ArmyItem *item = army->items_begin; item < army->items_end; item++) {
                if ((int32_t)item->field_0x070 >= 2 && item->last_used_index >= 0) {
                    for (int32_t slot = 0; slot <= item->last_used_index; slot++) {
                        struct Trooper *obj = item->unit_slots[slot];
                        if (obj->hit_points != 0 && (int32_t)Map_ApproxDistanceCells(obj->cell, (uint32_t)cell) <= 20) {
                            obj->alert_time_ms = g_game->time_ms_a;
                        }
                    }
                }
            }
        }

        int32_t next = ((struct ObjUntyped *)(army_index))->Army_FindNextOccupied_41ac60();
        if (next >= 4) {
            return (uint32_t)next;
        }
        army_index = next;
    }
}

/* 0x43baf0 */
void ArmyItem::ArmyItem_43baf0(void)
{
    struct ArmyItem * arg_1 = this;
    int32_t i;

    AM_TRACE(0x43baf0);
    for (i = 0; i <= arg_1->last_used_index; i++) {
        ((struct Trooper *)(arg_1->unit_slots[i]))->Obj43b480_UpdateMode_43bb30();
    }
}

/* 0x43bb30 */
void Trooper::Obj43b480_UpdateMode_43bb30(void)
{
    struct Trooper * unit = this;
    struct ActionState *obj;
    struct ArmyItem *orig_item;
    int32_t orig_state;
    int32_t polled;
    int32_t state;
    int32_t cur_state;

    AM_TRACE(0x43bb30);
    obj = unit->field_0x26c;
    orig_state = unit->action_id;
    orig_item = unit->owning_army_item;
    unit->field_0x07c = 0;

    polled = ((struct ObjUntyped *)(obj))->Obj4395b0_GetTable4b83b0Entry8_43a140();
    if (polled == unit->mode) {
        unit->repeat_count = (int32_t)((uint32_t)unit->repeat_count + 1u);
    } else {
        if (unit->burst_shots_left != 0) {
            unit->burst_shots_left = (int32_t)((uint32_t)unit->burst_shots_left - 1u);
        }
        unit->repeat_count = 0;
        unit->mode = polled;
    }

    state = unit->action_id;
    if (state >= 15) {
        if (state <= 17) {
            if (Obj4395b0_Code14OrSeq_439f40(state, obj) != 0) {
                ((struct Trooper *)(unit))->Obj43b480_Remove_43d5a0();
            }
            return;
        }
        if (state == 20) {
            ((struct Trooper *)(unit))->Obj43b480_Remove_43d5a0();
            return;
        }
    }

    if ((((uint32_t)unit->object_id >> 16) & 0x3f) == 8) {
        return;
    }

    if (unit->mode12_hold_ticks != 0) {
        unit->mode12_hold_ticks = (int32_t)((uint32_t)unit->mode12_hold_ticks - 1u);
        if (state == 0 || state == 3) {
            Obj43b480_SetMode_43e110(unit, 12, (uint32_t)unit->heading_wrapped_256);
            unit->field_0x07c = 3;
        }
    } else {
        int32_t match_state = 0;
        int32_t dir;
        int32_t diff;
        int32_t abs_diff;
        int32_t step;
        struct ArmyItem *cur_item;

        if ((state == 0 && (unit->mode == 13 || unit->mode == 11)) ||
            (state == 11 && (unit->mode == 13 || unit->mode == 12)) ||
            (state == 13 && (unit->mode == 11 || unit->mode == 12))) {
            match_state = 1;
        }
        if (match_state != 0 && unit->repeat_count < (int32_t)g_trooperPoseRate) {
            unit->field_0x07c = 4;
            Obj43b480_SetMode_43e110(unit, unit->mode, (uint32_t)unit->field_0x098);
        }

        dir = unit->direction;
        diff = (int32_t)((uint32_t)unit->heading_wrapped_256 - (uint32_t)dir);
        abs_diff = (diff < 0) ? (int32_t)(0u - (uint32_t)diff) : diff;
        step = (int32_t)g_4b899c;
        if (abs_diff > step && unit->field_0x078 == 0) {
            if (diff > 0) {
                dir = (int32_t)((uint32_t)dir + (uint32_t)step);
            } else {
                dir = (int32_t)((uint32_t)dir - (uint32_t)step);
            }
            if (dir < 0) {
                uint32_t adjustment = ((0xffu - (uint32_t)dir) >> 8) << 8;
                dir = (int32_t)((uint32_t)dir + adjustment);
            }
            if (dir >= 0x100) {
                dir -= (dir >> 8) * 0x100;
            }
            Obj_SetWrapped256Field74((int32_t)(uintptr_t)unit, dir);
        }

        ((struct ObjUntyped *)((int32_t)(uintptr_t)unit))->Obj43b480_ClearField2b4AfterTimeoutElseSetMode_43bdd0();

        cur_item = unit->owning_army_item;
        if ((cur_item->target_mode_at_cell != 4 && cur_item->target_mode_at_cell != 7 &&
             cur_item->target_mode_at_cell != 6 && cur_item->target_mode_at_cell != 5) ||
            cur_item->field_0x09c_value != 1) {
            ((struct Trooper *)(unit))->Obj43b480_ForEachNearVehicle_43be10();
        }

        state = unit->action_id;
        if (state == 0 || state == 3) {
            struct Trooper **slot = orig_item->unit_slots;
            int32_t i;
            for (i = 0; i <= orig_item->last_used_index; i++, slot++) {
                struct Trooper *other = *slot;
                int32_t pos_self;
                int32_t pos_other;

                if (other == unit) {
                    break;
                }
                pos_self = unit->destination;
                pos_other = other->destination;
                if (Math_ApproxDistanceShortPoints(&pos_self, &pos_other) <= (int32_t)g_4b8990) {
                    unit->field_0x07c = 2;
                    Obj43b480_SetMode_43e110(unit, 19, (uint32_t)(int32_t)unit->direction);
                    unit->mode12_hold_ticks = 10;
                    break;
                }
            }
        }
    }

    cur_state = unit->action_id;
    if (orig_state != cur_state && (orig_state == 6 || orig_state == 5) &&
        cur_state != 19 && cur_state != 0) {
        Obj43b480_SetMode_43e110(unit, 6, (uint32_t)unit->heading_wrapped_256);
    }
}

/* 0x43bdd0 */
uint32_t ObjUntyped::Obj43b480_ClearField2b4AfterTimeoutElseSetMode_43bdd0(void)
{
    int32_t unit_arg = (int32_t)this;
    AM_TRACE(0x43bdd0);
    struct Trooper *unit = (struct Trooper *)(uintptr_t)unit_arg;
    uint32_t timestamp = (uint32_t)unit->alert_time_ms;

    if (timestamp == 0)
        return 0;

    if (g_game->time_ms_a - timestamp > 3000U) {
        unit->alert_time_ms = 0;
        return timestamp;
    }

    return Obj43b480_SetMode_43e110(unit, 13, (uint32_t)unit->heading_wrapped_256);
}

/* 0x43be10 */
uint32_t Trooper::Obj43b480_ForEachNearVehicle_43be10(void)
{
    struct Trooper * unit = this;
    AM_TRACE(0x43be10);
    int32_t army_index;
    army_index = 0;
    int32_t elevation;
    elevation = g_4e355c_cells[unit->cell] >> 4;
    struct ArmyItem * item;
    item = unit->owning_army_item;

    do {
        struct Army * army;
        army = Army_Get(army_index);
        for (int32_t i = 0; i < (int8_t)army->deploy_count; ++i) {
            struct Vehicle * vehicle;
            vehicle = army->vehicles[i];
            if (vehicle->field_0x068 != 1)
                continue;

            int32_t distance;
            distance = Map_ApproxDistanceCells(vehicle->cell, unit->cell);
            if (distance > (int32_t)g_4b8994)
                continue;

            int32_t height_delta;
            height_delta = (g_4e355c_cells[vehicle->cell] >> 4) - elevation;
            if (height_delta >= 2 || height_delta <= -2)
                continue;

            int32_t bearing;
            bearing = (int16_t)Math_AngleBetweenShortPoints(vehicle->coordinates, unit->position);
            int32_t vehicle_army;
            vehicle_army = (int32_t)OBJID_ARMY_PLUS1(vehicle->packed_type_flags) - 1;
            if (vehicle_army != (int32_t)OBJID_ARMY_PLUS1(unit->object_id) - 1) {
                if (vehicle->requested_speed == 0 && vehicle->reverse_link == NULL)
                    continue;
                goto	react_and_stop;
            }

            struct Obj4490d0 * army_object;
            army_object = ((struct ObjUntyped *)(vehicle_army))->Army_GetObj4490d0();
            if (vehicle->collision_mode == 0) {
                if (army_object->vehicle != vehicle)
                    continue;
            } else if (vehicle->requested_speed == 0) {
                continue;
            }

            if (vehicle->requested_speed == 0 && unit->owning_army_item->order_kind != 3
                && Map_ApproxDistanceCells(item->order_target_cell, vehicle->cell) > (int32_t)g_4b8994)
                continue;

            struct Vehicle * linked_vehicle;
            linked_vehicle = NULL;
            if (item->order_kind == 3 && item->order_target_object != NULL) {
                struct ObjHead * object;
                object = item->order_target_object;
                uint32_t kind;
                kind = OBJID_KIND(object->field_0x000);
                if (kind == 3)
                    linked_vehicle = (struct Vehicle *)object;
                else if (kind == 6)
                    linked_vehicle = ((struct Obj4490d0 *)object)->vehicle;
            }

            if (vehicle->requested_speed == 0 && unit->owning_army_item->order_kind == 3
                && vehicle == linked_vehicle && ((struct ObjUntyped *)(vehicle))->Obj_HasBits16to21Equal4Or5() != 0)
                continue;

            int32_t heading;
            heading = vehicle->angle;
            if (vehicle->requested_speed < 0) {
                heading += 128;
                if (heading >= 256)
                    heading -= 256;
            }
            int32_t angle_delta;
            angle_delta = bearing - heading;
            if (angle_delta < 0)
                angle_delta = -angle_delta;

            if (((struct ObjUntyped *)(vehicle))->Obj_HasBits16to21Equal4Or5() == 0 && distance == (int32_t)g_4b8998
                && Map_ApproxDistanceCells(unit->prev_cell, vehicle->cell) > distance) {
                Obj43b480_SetModeFromCellCrossProductOrField8_43b8a0((intptr_t)unit, (intptr_t)vehicle, 1);
                continue;
            }
            if (((struct ObjUntyped *)(vehicle))->Obj_HasBits16to21Equal4Or5() == 0 && distance < (int32_t)g_4b8998)
                goto	react_and_stop;

            if (angle_delta >= 64) {
                if (item->order_kind == 3 && vehicle->requested_speed != 0)
                    continue;
            } else if (vehicle->requested_speed != 0) {
                goto	react_and_stop;
            }
            Obj43b480_SetModeFromCellCrossProductOrField8_43b8a0((intptr_t)unit, (intptr_t)vehicle, 1);
            continue;

        react_and_stop:
            Obj43b480_SetModeFromCellCrossProductOrField8_43b8a0((intptr_t)unit, (intptr_t)vehicle, 0);
            army_index = 20;
            break;
        }

        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextWithFirstDwordSet();
    } while (army_index < 4);

    return (uint32_t)army_index;
}

/* 0x43c0b0 */
void ArmyItem::ArmyItem_43c0b0(void)
{
    struct ArmyItem * arg_1 = this;
    struct Trooper **unit_ptr = arg_1->unit_slots;
    int32_t i = 0;

    AM_TRACE(0x43c0b0);
    for (i = 0; i <= arg_1->last_used_index; i++) {
        struct Trooper *unit = *unit_ptr;
        uint32_t pos = Obj43b480_ComputeAndStorePos_439fa0(
            unit->action_id,
            unit->fire_action_choice,
            (uint32_t)unit->heading_wrapped_256,
            0,
            (struct ActionState *)unit->field_0x26c);
        int32_t cell = (int32_t)(int16_t)((int16_t)(pos >> 16) >> 4) *
                       (int32_t)(uint32_t)g_4e368c +
                       (int32_t)(int16_t)((int16_t)(pos & 0xffffU) >> 4);
        if (((struct ObjUntyped *)(cell))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0U) {
            Obj43b480_SetMode_43e110(unit, 0x13, (uint32_t)(int32_t)(int16_t)unit->field_0x008);
        }
        ((struct Trooper *)(unit))->Obj_StorePosAndSetAction_43c810();
        unit_ptr++;
    }
}

/* 0x43c150 */
void Trooper::Obj43b480_FireWeaponFromSpritePoint_43c150(void)
{
    struct Trooper * self_ = this;
    AM_TRACE(0x43c150);

    int32_t weapon_kind = self_->weapon->kind;
    struct Trooper *target = (struct Trooper *)((struct ObjUntyped *)(self_->target_object_id))->ObjId_Lookup();
    int32_t army = (((int32_t)self_->object_id >> 26) & 7) - 1;

    if (((struct ObjUntyped *)(army))->Army_IsOccupied_41ac10() != 0) {
        if (target == NULL || target->hit_points == 0) {
            return;
        }
    }

    if (self_->burst_shots_left != 0) {
        self_->burst_shots_left--;
    }

    struct ArmyItem *item = self_->owning_army_item;
    if (item != NULL) {
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)item))->Obj_Call449a90ForSlots0To3();
        int32_t army2 = (((int32_t)self_->object_id >> 26) & 7) - 1;
        if (((struct ObjUntyped *)(army2))->Army_IsOccupied_41ac10() != 0 && target != NULL && target->hit_points != 0) {
            int32_t target_army = (((int32_t)target->object_id >> 26) & 7) - 1;
            if (target_army != -1) {
                item->field_0x034_by_index[target_army] = (int32_t)g_game->time_ms_a;
                item->fire_position_by_target_army[target_army] = item->position;
            }
        }
    }

    struct tagPOINTS point;
    point.x = self_->position[0];
    point.y = self_->position[1];

    struct ObjE4 *sprite = self_->field_0x26c->sprite;
    struct ObjE4Frame *frame = &sprite->frame_array[sprite->frame_index];
    point.x = (int16_t)(point.x + frame->x_offset);
    point.y = (int16_t)(point.y + frame->y_offset);

    int32_t height = ((struct ObjHead *)((struct ObjHead *)self_))->Obj_GetKindValuePlusCellNibble_449f20() + 1;
    if (weapon_kind == 2 || weapon_kind == 5) {
        height += 4;
    }
    if (g_6968b4 != 0) {
        height = 0;
    }

    uint32_t id = (uint32_t)self_->object_id;
    int32_t fire_army = (((int32_t)id >> 26) & 7) - 1;
    Obj_FireWeaponDispatch_445c70(fire_army,
              self_->weapon,
              &point,
              height,
              (uint32_t)self_->aim_direction,
              (int32_t)(int16_t)self_->aim_range,
              (uint32_t)self_->aim_elevation,
              id);
}

/* 0x43c280 */
void AM_FASTCALL Obj_StoreFireRangeAndAngleToTarget_43c280(struct Trooper *arg_1, uint32_t arg_2)
{
    struct ObjHead *target;
    uint32_t local_pos;
    uint64_t aim;
    int32_t elev;
    int32_t target_h;
    int32_t max_elev;

    AM_TRACE(0x43c280);
    target = (struct ObjHead *)((struct ObjUntyped *)(arg_1->target_object_id))->ObjId_Lookup();
    if (target == NULL) {
        return;
    }
    local_pos = ((struct Trooper *)(arg_1))->Obj43b480_GetPosWithFrameOffset_43c300();
    aim = GetFireRangeAndAngle_445fe0(arg_1->weapon, (void *)((uint32_t)(uintptr_t)&local_pos), arg_2, (struct ObjHead *)((int32_t)(intptr_t)target));
    arg_1->aim_direction = (uint8_t)aim;
    arg_1->aim_range = (uint16_t)(aim >> 32);

    elev = (int32_t)((struct ObjHead *)(target))->Obj_GetHighNibbleX4_From4e355c() + 1;
    target_h = (int32_t)((struct ObjHead *)(target))->ObjHead_449e90();
    if (target_h < 8) {
        elev += (int32_t)lib_rand() % (8 - target_h);
    }
    max_elev = ((struct ObjHead *)((struct ObjHead *)arg_1))->Obj_GetKindValuePlusCellNibble_449f20() + 4;
    if (elev > max_elev) {
        elev = max_elev;
    }
    arg_1->aim_elevation = (uint8_t)elev;
}

/* 0x43c300 */
uint32_t Trooper::Obj43b480_GetPosWithFrameOffset_43c300(void)
{
    struct Trooper * unit = this;
    uint16_t x, y;
    const struct ObjE4 *sprite;
    const struct ObjE4Frame *frame;

    AM_TRACE(0x43c300);
    x = (uint16_t)unit->position[0];
    y = (uint16_t)unit->position[1];

    if (unit->field_0x26c != NULL && unit->weapon != NULL) {
        sprite = unit->field_0x26c->sprite;
        frame = &sprite->frame_array[sprite->frame_index];
        x = (uint16_t)(x + frame->x_offset);
        y = (uint16_t)(y + frame->y_offset);
    }
    return (uint32_t)x | ((uint32_t)y << 16);
}

/* 0x43c350 */
void AM_FASTCALL Obj43b480_SubtractField1cAndHandleZero_43c350(struct Trooper *unit, int32_t damage, uint32_t damage_type, uint32_t pos, uint32_t attacker_id)
{
    AM_TRACE(0x43c350);
    struct ArmyItem *item = unit->owning_army_item;
    int16_t prev_hp = (int16_t)item->field_0x01c;
    uint16_t new_hp = (uint16_t)(prev_hp - damage);
    item->field_0x01c = new_hp;
    if (new_hp == 0) {
        item->field_0x070 = 6;
    }

    unit->hit_points = (int16_t)(unit->hit_points - damage);

    int16_t cur_hp = (int16_t)item->field_0x01c;
    if (cur_hp != 0) {
        Obj_Dispatch44f080_Type4_IfArgsMatch(item, (int32_t)prev_hp, (int32_t)cur_hp, (int32_t)item->max_hit_points);
    }

    if (unit->hit_points != 0) {
        return;
    }

    int32_t action;
    if (unit->weapon != NULL && unit->weapon->kind == 3) {
        switch (damage_type) {
        case 0x0:
        case 0x8:
            action = 0x11;
            break;
        case 0x3:
        case 0x4:
        case 0x7:
        case 0x41:
        case 0x42:
        case 0x45:
            action = 0xf;
            Obj_PlaySoundWithZeroArg_434b90((uint16_t)unit->position[0], (uint16_t)unit->position[1],
                      0x8b, (uint32_t)(uintptr_t)a_4b4878, 0x45, (uint32_t)action,
                      0, 1, attacker_id, 0x3ed);
            break;
        default:
            action = 0x10;
            break;
        }
    } else {
        switch (damage_type) {
        case 0x0:
        case 0x8:
            action = 0x11;
            break;
        case 0x7:
            action = 0xf;
            break;
        case 0x41:
        case 0x42:
        case 0x45:
            switch (lib_rand() & 3u) {
            case 0:
            case 1:
                action = 0x14;
                break;
            case 2:
                action = 0xf;
                break;
            case 3:
                action = 0x10;
                break;
            default:
                action = (int32_t)damage_type;
                break;
            }
            break;
        default:
            action = (int32_t)((((~lib_rand()) & 1u) | 4u) << 2);
            break;
        }
    }

    int16_t target_pos[2];
    target_pos[0] = (int16_t)(pos & 0xffffu);
    target_pos[1] = (int16_t)(pos >> 16);
    int32_t dir = (int16_t)Math_AngleBetweenShortPoints(unit->position, target_pos);
    if (dir == -1) {
        dir = (int32_t)unit->direction;
    }

    item = unit->owning_army_item;
    if (item->field_0x2b4 != 0) {
        item->field_0x2b4 = 0;
    }

    Obj43b480_SetMode_43e110(unit, action, (uint32_t)dir);

    int32_t army_idx = (int32_t)(((attacker_id >> 26) & 7u) - 1u);
    if (army_idx >= 0 && ((((attacker_id >> 22) & 0xfu) - 1u) == 5u)) {
        g_armies[army_idx].kills_by_kind5_attacker++;
    }
}

/* 0x43c5a0 */
void AM_FASTCALL Obj43b480_SubtractOrSendMsgType1_43c5a0(struct Trooper *unit, int32_t damage, int32_t kind, uint32_t *point, uint32_t source_id)
{
    struct ObjHead *source;
    struct Trooper *source_unit = NULL;
    struct ArmyItem *item;
    void *source_item;
    int32_t reduction;
    int32_t adjusted = damage;

    AM_TRACE(0x43c5a0);
    source = (struct ObjHead *)((struct ObjUntyped *)(source_id))->ObjId_Lookup();
    source_item = source;
    if (source != NULL && OBJID_KIND(source->field_0x000) == 5) {
        source_unit = (struct Trooper *)source;
        source_item = source_unit->owning_army_item;
    }

    if (unit->hit_points == 0)
        return;

    switch (kind) {
    case 0:
        Audio_PlayBufferScaledByCategory1(0x3f8, (intptr_t)unit);
        break;
    case 6:
        Audio_PlayBufferScaledByCategory1(0x3f3, (intptr_t)unit);
        Rand_Call44cba0RandomTimes((uintptr_t)point,
                  ((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(unit->object_id) - 1))->Table4f75e8_GetEntry_418ba0(), 0);
        break;
    case 0x45:
        Audio_PlayBufferScaledByCategory1(0x3f5, (intptr_t)unit);
        break;
    }

    if (((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(unit->object_id) - 1))->Army_IsOccupied_41ac10() == 0) {
        Net_SendMsgType1(unit, damage, kind, (const short *)(point), source_id);
        return;
    }

    item = unit->owning_army_item;
    item->deploy_time_ms = g_game->time_ms_a;
    if (source_item != NULL)
        ArmyItem_SetDefenderTarget_423300((struct ArmyItem *)(source_item), item);

    item = unit->owning_army_item;
    if ((item->target_mode_at_cell == 2 || item->target_mode_at_cell == 4) &&
        item->field_0x09c_value == 1) {
        reduction = damage >> 2;
        if (reduction == 0 && GetRandomInRange_432450(0, 3) == 1)
            reduction = damage;
        adjusted -= reduction;
    }
    if (unit->field_0x26c != NULL && ((struct ObjUntyped *)(unit->field_0x26c))->Obj4395b0_GetTable4b83b0Entry8_43a140() == 13) {
        reduction = damage >> 3;
        if (reduction == 0 && GetRandomInRange_432450(0, 7) == 1)
            reduction = damage;
        adjusted -= reduction;
    }

    if (adjusted > unit->hit_points)
        adjusted = unit->hit_points;
    if (source_unit != NULL &&
        Map_ApproxDistanceCells(source_unit->cell, unit->cell) < 3)
        adjusted = unit->hit_points;

    Obj43b480_SubtractField1cAndHandleZero_43c350((struct Trooper *)((uintptr_t)unit), adjusted, kind, *point, source_id);
}

/* 0x43c740 */
uint32_t Trooper::Unit_PlayRandomSoundAndSendMsg(void)
{
    struct Trooper * unit = this;
    AM_TRACE(0x43c740);

    if ((((uint32_t)unit->object_id >> 26) & 7) == 1 && g_4fe158 == 0) {
        g_4fe158 = 1;
        ((struct ObjUntyped *)(7))->Audio_StartMappedSoundForCode();
    }

    if (unit->action_id == 0x10 && ((struct ObjUntyped *)(unit->field_0x26c))->Obj4395b0_GetTable4b83b0Entry8_43a140() == 0xc) {
        Rect_AppendRandomizedOctant_44d280(unit->position, unit->heading_wrapped_256,
                  unit->field_0x26c->sprite->field_0x008);
    }

    int32_t index = (int32_t)lib_rand() % 8;
    int32_t effect = AM_AT(int32_t, (uintptr_t)a_4bdde8 + (uint32_t)index * 4);
    Audio_PlayBufferScaledByCategory1(effect, (int32_t)(intptr_t)unit);

    int32_t group = ((uint32_t)unit->object_id >> 26) & 7;
    unit->field_0x068 = 2;
    if (group == 0) {
        AM_AT(uint32_t, a_4f77fc)++;
    } else {
        g_armies[group - 1].field_0x19c4++;
    }

    group = ((uint32_t)unit->object_id >> 26) & 7;
    if (((struct ObjUntyped *)(group - 1))->Army_IsOccupied_41ac10() != 0) {
        return ((struct ObjUntyped *)(unit))->Net_SendMsgType0xf();
    }
    return 0;
}

/* 0x43c810 */
uint32_t Trooper::Obj_StorePosAndSetAction_43c810(void)
{
    struct Trooper * unit = this;
    AM_TRACE(0x43c810);
    struct ActionState *path = unit->field_0x26c;
    uint32_t step[2];
    uint32_t pos;
    int16_t x, y;
    int32_t blocked;

    if ((g_game->net_role == 0 || ((struct ObjUntyped *)(((unit->object_id >> 26) & 7) - 1))->Army_IsOccupied_41ac10() != 0) &&
        ((struct ObjUntyped *)(unit->cell))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0 && unit->field_0x068 != 2) {
        Obj43b480_SubtractField1cAndHandleZero_43c350((struct Trooper *)((uintptr_t)unit), (int32_t)unit->hit_points, 0, unit->field_0x004_packed, 0);
        return 0;
    }

    pos = Obj43b480_ComputeAndStorePos_439fa0(unit->action_id, unit->fire_action_choice, unit->heading_wrapped_256, 0, path);
    step[1] = pos;
    x = (int16_t)pos;
    y = (int16_t)(pos >> 16);
    if (Army_FindItemAtCell((int32_t)(x >> 4), (int32_t)(y >> 4)) != 0 &&
        (x != unit->position[0] || y != unit->position[1]))
        Obj43b480_SetMode_43e110(unit, 0x13, (int32_t)unit->direction);
    if (g_6975d4 != 0)
        ((struct ObjUntyped *)(((unit->object_id >> 26) & 7) - 1))->Army_IsOccupied_41ac10();
    if (((struct ObjUntyped *)((int16_t)(y >> 4) * (int32_t)g_4e368c + (int16_t)(x >> 4)))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0 &&
        unit->field_0x068 != 2) {
        ((struct ObjUntyped *)(((unit->object_id >> 26) & 7) - 1))->Army_IsOccupied_41ac10();
        Obj43b480_SetMode_43e110(unit, 0x13, (int32_t)unit->direction);
    }
    if (((struct ObjUntyped *)(((unit->object_id >> 26) & 7) - 1))->Army_IsOccupied_41ac10() != 0 &&
        (unit->action_id == 0xc || unit->action_id == 0x13) && unit->aim_override_active != 0) {
        int32_t m = unit->field_0x078;
        blocked = (m == 0 || m == 3 || m == 1 || m == 5);
        if (!blocked || unit->action_id != 0x13) {
            unit->action_id = 6;
            unit->heading_wrapped_256 = unit->aim_heading;
        }
    }

    Obj4395b0_SetAction_439c50(unit->action_id, unit->fire_action_choice, unit->heading_wrapped_256, 1, (struct ActionState *)((int32_t)path));
    pos = ((struct ActionState *)(path))->Obj_GetPtr1cField10_43a2e0();
    step[1] = pos;
    step[0] = pos;
    x = (int16_t)pos;
    y = (int16_t)(pos >> 16);
    if (((struct ObjUntyped *)((int16_t)(y >> 4) * (int32_t)g_4e368c + (int16_t)(x >> 4)))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0 &&
        unit->field_0x068 != 2 && g_game->net_role == 0 &&
        ((struct ObjUntyped *)(unit->cell))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0 && unit->field_0x068 != 2) {
        Obj43b480_SubtractField1cAndHandleZero_43c350((struct Trooper *)((uintptr_t)unit), (int32_t)unit->hit_points, 0, unit->field_0x004_packed, 0);
        return 0;
    }

    if (Point16_AreEqual(step[0], (uint32_t)unit->last_step_point) == 0) {
        unit->last_step_point = (int32_t)step[0];
        unit->field_0x2c0 = (int32_t)g_505d0c;
    } else if (unit->action_id == 0 || unit->action_id == 3) {
        step[1] = (uint32_t)unit->field_0x078;
    }
    ((struct ObjHead *)((struct ObjHead *)unit))->ObjHead_449c80();
    unit->field_0x09c = unit->field_0x078;
    {
        int32_t old98 = unit->field_0x098;
        unit->field_0x078 = unit->action_id;
        unit->field_0x098 = unit->heading_wrapped_256;
        unit->field_0x0a0 = old98;
    }
    ObjHead_449bf0((struct ObjHead *)unit, (short *)(step));
    unit->direction = path->last_direction;
    return ((struct Weapon *)(unit->weapon))->Obj_AddGlobal4b3f70Field4c_ToField8();
}

/* 0x43caa0 */
void Trooper::ArmyItem_FreeObj4395b0Member(void)
{
    struct Trooper * self_ = this;
    AM_TRACE(0x43caa0);

    ((struct ObjHead *)((struct ObjHead *)self_))->ObjHead_449c80();

    uint32_t arg = g_4e3aa4;
    ObjHead_449bf0((struct ObjHead *)self_, (short *)(&arg));

    ((struct ActionState *)(self_->field_0x26c))->Obj4395b0_Free();
    self_->field_0x26c = NULL;
}

/* 0x43cae0 */
uint32_t Trooper::Obj_FreeMember26c_IfSet(void)
{
    struct Trooper * arg_1 = this;
    AM_TRACE(0x43cae0);
    struct ActionState *obj = arg_1->field_0x26c;
    if (obj != NULL) {
        ((struct ActionState *)(obj))->Obj4395b0_Free();
    }
    return 0;
}

/* 0x43caf0 */
uint32_t Bufs6968ac_6968b0_FreeAll(void)
{
    AM_TRACE(0x43caf0);
    uint32_t *ptr = &g_6968ac;
    if (*ptr) {
        lib_free((void *)*ptr);
    }
    *ptr = 0;
    return Ptr6968b0_FreeAndClear();
}

/* 0x43cb20 */
struct Trooper * ObjUntyped::ObjId_FindInArmyItemSlots(void)
{
    uint32_t id = (uint32_t)this;
    AM_TRACE(0x43cb20);
    int32_t army = (int32_t)OBJID_ARMY_PLUS1(id) - 1;
    if (g_armies[army].active != 0) {
        struct Army *a = Army_Get(army);
        int32_t item_idx = ((int32_t)(id & 0xffffU) - 1) >> 4;
        struct ArmyItem *item = &a->items_begin[item_idx];
        int32_t max_idx = item->last_used_index;
        for (int32_t i = 0; i <= max_idx; i++) {
            struct Trooper *unit = item->unit_slots[i];
            if (unit != NULL && (uint32_t)unit->object_id == id) {
                return unit;
            }
        }
    }
    return NULL;
}

static int32_t packed_cell_43cba0(uint32_t position)
{
    return ((int16_t)(position >> 16) >> 4) * g_4e368c +
           ((int16_t)position >> 4);
}

/* 0x43cba0 */
uint32_t Trooper::Obj43b480_Update_43cba0(void)
{
    struct Trooper * unit = this;
    AM_TRACE(0x43cba0);
    struct ArmyItem *initial_owner = unit->owning_army_item;
    uint32_t owner_state = initial_owner->target_mode_at_cell;
    int32_t action = unit->mode;
    switch (owner_state) {
    case 4:
    case 6:
        action = 11;
        break;
    case 5:
        action = 13;
        break;
    case 7:
        action = 12;
        break;
    }

    uint32_t restricted = owner_state == 4 && initial_owner->field_0x09c_value == 1
                              ? 1 : ((struct Trooper *)(unit))->Table4b89b0_AnyEntryPasses();
    if (unit->hit_points <= 0)
        return restricted;

    struct Weapon *weapon = unit->weapon;
    int32_t weapon_kind = weapon->kind;
    struct ObjHead *target = (struct ObjHead *)(unit->target);
    unit->target_object_id = target ? target->field_0x000 : 0;
    if (!target) {
        Obj43b480_SetField6C_43d480(unit, 0);
        Obj43b480_SetMode_43e110(unit, action, unit->direction);
        return ((struct ObjUntyped *)(&unit->path))->SetPoint16IfDifferent_437c80(unit->field_0x004_packed);
    }

    int32_t target_range = (int32_t)(((struct ObjUntyped *)(target))->Obj_Kind2SlotsMaxOrTable50504eShort_427b50() + 15u) >> 4;
    int32_t weapon_range = ((struct ObjUntyped *)(weapon_kind))->Table50504c_GetShort_445c50() >> 4;
    int32_t unit_range = (int32_t)(((struct ObjUntyped *)(unit))->Obj_Kind2SlotsMaxOrTable50504eShort_427b50() + 15u) >> 4;
    int32_t distance = Map_ApproxDistanceCells(unit->cell, target->field_0x00c);
    int32_t shot = Obj_CheckDistanceBandThenTraceLine(weapon, (struct ObjHead *)unit,
                                                       target->field_0x00c);

    struct ArmyItem *owner = unit->owning_army_item;
    int32_t owner_cell = packed_cell_43cba0(owner->field_0x0ec);
    owner_state = owner->target_mode_at_cell;
    if (owner_state >= 4 && owner_state <= 7 && owner->field_0x09c_value == 1 &&
        Map_ApproxDistanceCells(owner_cell, unit->cell) > (int32_t)g_4b2e14) {
        int32_t target_cell = packed_cell_43cba0(((struct ObjHead *)(target))->Obj_GetPositionOrCenteredIfCellBlocked_41c120());
        if (Map_ApproxDistanceCells(target_cell, owner_cell) > (int32_t)g_4b2e14 && shot <= 0) {
            ((struct ObjUntyped *)(&unit->path))->SetPoint16IfDifferent_437c80(unit->field_0x004_packed);
            Obj43b480_SetModeAndPos_43ddc0(unit, action, unit->field_0x004_packed, unit->direction);
            Obj43b480_SetField6C_43d480(unit, 5);
            return 0;
        }
    }

    if (unit->combat_step == 6) {
        uint32_t waypoint = Obj4377c0_ResetOrGetWaypoint_4377c0(&unit->path, 0,
                                       unit->path.target,
                                       unit->field_0x004_packed, unit->direction);
        if ((uint16_t)waypoint != 0) {
            Obj43b480_SetModeAndPos_43ddc0(unit, 0, waypoint, unit->direction);
            return 0;
        }
    }

    uint32_t moved = 0;
    if (distance < target_range + 5 && restricted == 0) {
        owner = unit->owning_army_item;
        owner_state = owner->target_mode_at_cell;
        if (!(owner_state >= 4 && owner_state <= 7 && owner->field_0x09c_value == 1)) {
            uint32_t timer_or_cell = unit->move_wait_ticks;
            if (timer_or_cell > 0 && timer_or_cell < 250) {
                unit->move_wait_ticks = timer_or_cell - 1;
            } else if (unit->field_0x078 == 19) {
                unit->move_wait_ticks = 249;
            } else {
                if (timer_or_cell == 0) {
                    int32_t count = 0;
                    g_listedCellLastIndex = 0;
                    for (int32_t i = 0; i <= initial_owner->last_used_index; ++i) {
                        struct Trooper *peer = initial_owner->unit_slots[i];
                        if (peer != unit) {
                            g_listedCellLastIndex = ++count;
                            g_696858_cells[count] = peer->move_wait_ticks < 250
                                ? (uint32_t)peer->cell : peer->move_wait_ticks;
                        }
                    }
                    ((struct ArmyItem *)(initial_owner))->List696858_AppendLinkedObjOrMembers();
                    timer_or_cell = ((struct Trooper *)(unit))->Map_AddCellsToListOrCell_43d410();
                    unit->move_wait_ticks = timer_or_cell;
                }
                moved = Obj43b480_SetModeAndPosFromCellCenter_43d2b0(unit, timer_or_cell);
            }
        }
    }

    uint32_t cell = unit->cell;
    int32_t width = g_4e368c;
    int32_t column = cell % (uint32_t)width;
    uint32_t near_edge = column < 16 || column >= width - 16 ||
                         column >= (int32_t)g_4e2ef0 - 16;
    if (moved != 0) {
        Obj43b480_SetField6C_43d480(unit, 1);
        return near_edge;
    }

    if (shot == 0 || shot == -1 || near_edge) {
        owner = unit->owning_army_item;
        owner_state = owner->target_mode_at_cell;
        if (owner_state >= 4 && owner_state <= 7 && owner->field_0x09c_value == 1)
            return owner_state;
        unit->move_wait_ticks = 150;
        Obj43b480_UpdatePosition_43d310(unit, target);
        int32_t adjusted_distance = (int32_t)((uint32_t)distance + 5u);
        Obj43b480_SetField6C_43d480(unit, adjusted_distance > target_range ? 4 : 2);
        return adjusted_distance;
    }

    if (shot != -2) {
        Obj43b480_SetField6C_43d480(unit, 3);
        unit->path.arrived = 1;
        return Obj43b480_SetAngleToTargetAndMode_43d0d0(unit, target, distance,
                                                         weapon_range, unit_range, target_range);
    }

    owner = unit->owning_army_item;
    owner_state = owner->target_mode_at_cell;
    if (owner_state >= 4 && owner_state <= 7 && owner->field_0x09c_value == 1)
        return owner_state;

    g_targetBestCellIndex = cell;
    g_696854 = cell;
    g_696834 = target->field_0x00c;
    g_bestCellApproxDistance = Map_ApproxDistanceCells(cell, g_696834);
    g_69683c = 0;
    Map_AddCellsToList_44aca0(unit, g_696854, 3, &ObjUntyped::Map_UpdateBestCellByApproxDistance_43d510);
    uint32_t position = ((struct ObjUntyped *)(g_targetBestCellIndex))->Grid_CellIndexToCenterXY();
    uint32_t waypoint = Obj4377c0_ResetOrGetWaypoint_4377c0(&unit->path, 0, position,
                                   unit->field_0x004_packed, unit->direction);
    action = (uint16_t)waypoint == 0 ? unit->mode : 0;
    Obj43b480_SetField6C_43d480(unit, 6);
    Obj43b480_SetModeAndPos_43ddc0(unit, action, waypoint, unit->direction);
    return 0;
}

/* 0x43d0d0 */
uint32_t AM_FASTCALL Obj43b480_SetAngleToTargetAndMode_43d0d0(struct Trooper *unit, struct ObjHead *target, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6)
{
    AM_TRACE(0x43d0d0);
    int32_t state = 6;
    switch (unit->owning_army_item->target_mode_at_cell) {
    case 4:
    case 6:
        unit->fire_action_choice = 0xb;
        break;
    case 5:
        unit->fire_action_choice = 0xd;
        break;
    case 7:
        unit->fire_action_choice = 0xc;
        break;
    default:
        if (arg3 <= arg6 && arg3 > ((int32_t)((uint32_t)arg4 + (uint32_t)arg5) >> 1)) {
            state = 5;
            unit->fire_action_choice = 0xc;
        }
        break;
    }

    uint32_t centre = ((struct ObjHead *)(target))->ObjHead_449d10();
    int16_t target_point[2] = {(int16_t)centre, (int16_t)(centre >> 16)};
    uint32_t from = ((struct Trooper *)(unit))->Obj43b480_GetPosWithFrameOffset_43c300();
    if (Math_ApproxDistanceShortPoints(unit->position, target_point) < 8)
        from = unit->field_0x004_packed;
    int16_t source_point[2] = {(int16_t)from, (int16_t)(from >> 16)};
    int32_t heading = (int16_t)Math_AngleBetweenShortPoints(source_point, target_point);
    if (heading == -1)
        heading = unit->direction;
    unit->aim_override_active = 1;
    unit->aim_heading = heading;

    if (state == 6) {
        if (unit->burst_shots_left == 0) {
            struct ArmyItem *owner = unit->owning_army_item;
            uint32_t owner_state = owner->target_mode_at_cell;
            if (owner_state < 4 || owner_state > 7 || owner->field_0x09c_value != 1) {
                unit->burst_shots_left = (int32_t)lib_rand() % 3 + 2;
                uint32_t unit_type = ((uint32_t)unit->object_id >> 16) & 0x3f;
                int32_t selector = 0xb;
                if (unit_type == 2 || unit_type == 3)
                    selector += (int32_t)lib_rand() % 2;
                else if (unit_type != 6)
                    selector += (int32_t)lib_rand() % 3;
                unit->fire_action_choice = selector;
            }
        }

        int32_t selector = unit->fire_action_choice;
        if (Forward_Obj4395b0_GetTable4b83b0Entry8_43a160(6, unit->field_0x26c) != selector)
            state = selector;
        uint32_t point = ((struct ObjHead *)(target))->Obj_GetPositionOrCenteredIfCellBlocked_41c120();
        ((struct ObjUntyped *)(&unit->path))->SetPoint16IfDifferent_437c80(point);
    }
    return Obj43b480_SetMode_43e110(unit, state, heading);
}

/* 0x43d2b0 */
uint32_t AM_FASTCALL Obj43b480_SetModeAndPosFromCellCenter_43d2b0(struct Trooper *unit, uint32_t cell)
{
    AM_TRACE(0x43d2b0);
    uint32_t target = ((struct ObjUntyped *)(cell))->Grid_CellIndexToCenterXY();
    uint32_t waypoint = Obj4377c0_ResetOrGetWaypoint_4377c0(&unit->path, 0, target, unit->field_0x004_packed,
                                  unit->direction);
    uint32_t state = ((struct Trooper *)(unit))->Obj43b480_Cell_43d7a0(target);
    if ((uint16_t)waypoint == 0) {
        unit->move_wait_ticks = 1;
        return 0;
    }

    Obj43b480_SetModeAndPos_43ddc0(unit, state, waypoint, unit->direction);
    return 1;
}

/* 0x43d310 */
void AM_FASTCALL Obj43b480_UpdatePosition_43d310(struct Trooper *arg_1, struct ObjHead *arg_2)
{
    uint32_t local_pos;
    uint32_t next_pt;

    AM_TRACE(0x43d310);
    if ((uint32_t)arg_1->path_retry_object_id == arg_2->field_0x000 &&
        (uint32_t)arg_1->path_retry_until_ms > g_game->last_tick_ms) {
        Obj43b480_SetMode_43e110(arg_1, arg_1->mode, (uint32_t)(int32_t)(int16_t)arg_1->field_0x008);
        return;
    }

    Forward_Obj4395b0_GetTable4b83b0Entry8_43a160(arg_1->mode, arg_1->field_0x26c);
    local_pos = ((struct ObjHead *)(arg_2))->Obj_GetPositionOrCenteredIfCellBlocked_41c120();
    if ((uint16_t)arg_1->waypoint_pos == 0U ||
        Math_ApproxDistanceShortPoints(&local_pos, &arg_1->waypoint_pos) > 63) {
        arg_1->waypoint_pos = local_pos;
    }

    next_pt = Obj4377c0_ResetOrGetWaypoint_4377c0(
        &arg_1->path,
        0U,
        arg_1->waypoint_pos,
        arg_1->field_0x004_packed,
        (uint32_t)(int32_t)(int16_t)arg_1->field_0x008);

    if ((uint16_t)next_pt == 0U) {
        arg_1->path_retry_object_id = (int32_t)arg_2->field_0x000;
        arg_1->path_retry_until_ms = (int32_t)(g_game->last_tick_ms + 0x5dcU);
        Obj43b480_SetMode_43e110(arg_1, arg_1->mode, (uint32_t)(int32_t)(int16_t)arg_1->field_0x008);
        return;
    }

    Obj43b480_SetModeAndPos_43ddc0(
        arg_1,
        (int32_t)((struct Trooper *)(arg_1))->Obj43b480_Cell_43d7a0(local_pos),
        (int32_t)next_pt,
        (uint32_t)(int32_t)(int16_t)arg_1->field_0x008);
}

/* 0x43d410 */
int32_t Trooper::Map_AddCellsToListOrCell_43d410(void)
{
    struct Trooper * unit = this;
    AM_TRACE(0x43d410);
    int32_t cell = Map_AddCellsToList_44aca0(unit, unit->cell, 10, &ObjUntyped::Map_CellNearListedEntryOrVehicleBlocked_43d430);
    return cell != 0 ? cell : unit->cell;
}

/* 0x43d430 */
uint32_t ObjUntyped::Map_CellNearListedEntryOrVehicleBlocked_43d430(void)
{
    uint32_t cell = (uint32_t)this;
    AM_TRACE(0x43d430);
    for (const uint32_t *entry = g_696858_cells + 1;
         entry - g_696858_cells <= g_listedCellLastIndex; ++entry) {
        if (Map_ApproxDistanceCells(*entry, cell) < 5)
            return 0;
    }
    return ((struct ObjUntyped *)(cell))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0 ? g_69754c : 0;
}

/* 0x43d480 */
uint32_t AM_FASTCALL Obj43b480_SetField6C_43d480(struct Trooper *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x43d480);
    arg_1->combat_step = arg_2;
    return 0;
}

/* 0x43d490 */
void ArmyItem::List696858_AppendLinkedObjOrMembers(void)
{
    struct ArmyItem * self_ = this;
    AM_TRACE(0x43d490);
    struct ArmyItem *item = (struct ArmyItem *)(uintptr_t)self_->field_0x0e4;

    if (((item->unit_type >> 0x16) & 0xf) == 2) {
        if (item->last_used_index >= 0) {
            int32_t i = 0;
            struct Trooper *slot = item->unit_slots[0];
            do {
                g_listedCellLastIndex = g_listedCellLastIndex + 1;
                g_696858_cells[g_listedCellLastIndex] = slot->cell;
                i += 1;
                if (i <= item->last_used_index) {
                    slot = item->unit_slots[i];
                }
            } while (i <= item->last_used_index);
        }
        return;
    }

    g_listedCellLastIndex = g_listedCellLastIndex + 1;
    g_696858_cells[g_listedCellLastIndex] = item->field_0x00c;
}

/* 0x43d510 */
uint32_t ObjUntyped::Map_UpdateBestCellByApproxDistance_43d510(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x43d510);
    uint32_t v1;
    v1 = ((struct ObjUntyped *)(arg_1))->Map_IsCellAtLeast0fOrVehicleBlocked();
    if (v1 != 0) {
        goto	L_done;
    }
    int32_t v2;
    v2 = Map_ApproxDistanceCells(arg_1, g_696834);
    int32_t v3;
    v3 = g_bestCellApproxDistance;
    if (v2 <= v3) {
        goto	L_done;
    }
    int32_t v4;
    v4 = Map_ApproxDistanceCells(arg_1, g_696854);
    int32_t v5;
    v5 = (v2 + 1) * 100 - v4;
    if (v5 > g_69683c) {
        g_69683c = v5;
        g_bestCellApproxDistance = v2;
        g_targetBestCellIndex = arg_1;
    }
L_done:
    return 0;
}

/* 0x43d570 */
uint32_t AM_FASTCALL Obj43b480_CreateLinkedObj446190_43d570(struct Trooper *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x43d570);

    uint32_t edx = arg_2;
    uint32_t eax = ((struct ObjUntyped *)(edx))->a_5042c4_Get_427f80();
    struct Weapon *ecx = Obj446190_Init_446190(&arg_1->weapon_object, eax, 0xf230);
    arg_1->weapon = ecx;
    ObjE4_SetCurrentImage_446700((int)(ecx), (unsigned int)(arg_1));
    return eax;
}

/* 0x43d5a0 */
void Trooper::Obj43b480_Remove_43d5a0(void)
{
    struct Trooper * arg_1 = this;
    struct ArmyItem *item;
    struct ActionState *sub;
    int32_t i;

    AM_TRACE(0x43d5a0);
    item = arg_1->owning_army_item;
    arg_1->move_wait_ticks = 0;
    if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1(arg_1->object_id) - 1))->Army_IsOccupied_41ac10() != 0U) {
        ((struct ObjUntyped *)(arg_1))->Net_SendMsgType0x10();
    }
    sub = arg_1->field_0x26c;
    if (arg_1->action_id >= 0x0f && arg_1->action_id <= 0x11 &&
        Obj4395b0_Code14OrSeq_439f40(arg_1->action_id, sub) != 0U) {
        ((struct ObjUntyped *)((int32_t)(intptr_t)sub->sprite))->Pool698d88_AllocAndFillEntry_44d500();
    } else {
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)sub))->Rect_AppendRandomizedRecords_44ccb0();
    }
    ((struct Trooper *)(arg_1))->Obj_FreeMember26c_IfSet();

    for (i = 0; i <= item->last_used_index; i++) {
        if (item->unit_slots[i] == arg_1) {
            lib_free(arg_1);
            item->unit_slots[i] = NULL;
            if (i == item->last_used_index) {
                break;
            }
            item->unit_slots[i] = item->unit_slots[item->last_used_index];
        }
    }
    item->last_used_index--;
    item->unit_count--;
    item->field_0x06c_dword = 0U;
}

/* 0x43d680 */
void AM_FASTCALL Obj43b480_SetModeAndStorePos_43d680(struct Trooper *unit, const int16_t *dir)
{
    AM_TRACE(0x43d680);

    if (unit->hit_points <= 0) {
        return;
    }

    struct ArmyItem *item = unit->owning_army_item;
    struct ActionState *saved_obj = unit->field_0x26c;
    int32_t ebp;

    if (*dir == 0) {
        ebp = (int32_t)unit->direction;
    } else {
        uint32_t r = Math_AngleBetweenShortPoints(unit->position, dir);
        ebp = (int32_t)(int16_t)(uint16_t)r;
        if (ebp == -1) {
            ebp = (int32_t)unit->direction;
        }
    }

    ((struct ObjUntyped *)(&unit->path))->SetPoint16IfDifferent_437c80(unit->field_0x004_packed);

    int32_t edi = 0xc;

    if (item->target_mode_at_cell == 0 && item->field_0x09c_value == 1) {
        edi = 0xc;
    } else if (item->target_mode_at_cell == 7 && item->field_0x09c_value == 1) {
        edi = 0xc;
    } else if (item->target_mode_at_cell == 6 && item->field_0x09c_value == 1) {
        edi = 0xb;
    } else if (item->target_mode_at_cell == 5 && item->field_0x09c_value == 1) {
        edi = 0xd;
    } else if (unit->owning_army_item->field_0x0e4 != 0) {
        int32_t kind = ((int32_t)unit->object_id >> 0x10) & 0x3f;
        switch (kind) {
        case 6:
            edi = 0xb;
            break;
        case 2:
        case 3:
            edi = 0xc;
            break;
        default:
            if (((struct Trooper *)(unit))->Table4b89b0_AnyEntryPasses() != 0) {
                edi = 0xd;
            }
            break;
        }
    }

    Obj43b480_SetMode_43e110(unit, (uint32_t)edi, (uint32_t)ebp);

    uint32_t ret = Obj43b480_ComputeAndStorePos_439fa0(0xc, 0xc, (uint32_t)(int32_t)unit->direction, 1, saved_obj);
    unit->destination = (int32_t)ret;
}

/* 0x43d7a0 */
uint32_t Trooper::Obj43b480_Cell_43d7a0(uint32_t arg_2)
{
    struct Trooper * arg_1 = this;
    struct ArmyItem *unit;
    int16_t tx;
    int16_t ty;
    int32_t dx;
    int32_t dy;
    int32_t cell;

    AM_TRACE(0x43d7a0);
    unit = arg_1->owning_army_item;
    tx = (int16_t)(arg_2 & 0xffff);
    ty = (int16_t)(arg_2 >> 16);

    dx = (int32_t)tx - (int32_t)arg_1->position[0];
    if (dx < 0)
        dx = -dx;
    dy = (int32_t)ty - (int32_t)arg_1->position[1];
    if (dy < 0)
        dy = -dy;

    if (tx == 0) {
        if ((uintptr_t)unit->field_0x09c == 1) {
            if (unit->target_mode_at_cell == 6)
                return 0xb;
            if (unit->target_mode_at_cell == 5)
                return 0xd;
        }
        return 0xc;
    }

    cell = (int32_t)(int16_t)(ty >> 4) * (int32_t)(uint16_t)g_4e368c + (int32_t)(int16_t)(tx >> 4);
    if (cell == arg_1->cell)
        return (arg_1->field_0x078 == 0x13) ? 0xc : 0x13;

    if (dx < 8 && dy < 8)
        return 3;
    if (dx < 0x32 && dy < 0x32)
        return 1;

    if ((uintptr_t)unit->field_0x09c == 1 && unit->target_mode_at_cell == 3 &&
        unit->field_0x070 != 5 && unit->field_0x090 == 0)
        return 1;

    return (unit->idle_order == 0) ? 1 : 0;
}

/* 0x43d900 */
void Trooper::Obj43b480_UpdatePathThenSetModeAndPos_43d900(uint32_t target)
{
    struct Trooper * unit = this;
    AM_TRACE(0x43d900);
    if (unit->hit_points <= 0)
        return;

    struct ArmyItem *owner = unit->owning_army_item;
    uint32_t waypoint = Obj4377c0_ResetOrGetWaypoint_4377c0(&unit->path, 0x40, target, unit->field_0x004_packed,
                                  unit->direction);
    uint32_t state = ((struct Trooper *)(unit))->Obj43b480_Cell_43d7a0(owner->field_0x0ec);
    Obj43b480_SetModeAndPos_43ddc0(unit, state, waypoint, unit->direction);
}

/* 0x43d960 */
void AM_FASTCALL Obj43b480_UpdateFollowTarget_43d960(struct Trooper *obj, uint32_t arg_2)
{
    AM_TRACE(0x43d960);

    struct Trooper *other;
    uint32_t next;
    uint32_t target;
    int follow;

    if (obj->hit_points <= 0)
        return;

    next = g_4e3aa4;
    follow = 0;
    other = obj->owning_army_item->unit_slots[obj->owning_army_item->field_0x06c_dword];

    if ((Point16_AreEqual(obj->waypoint_pos, other->path.target) &&
         (uint16_t)obj->path.target != 0) ||
        (Map_ApproxDistanceCells(obj->cell, other->cell) > 8 && other->field_0x078 == 0))
        follow = 1;

    if (follow)
        next = Obj4377c0_ResetOrGetWaypoint_4377c0(&obj->path, 0x40, obj->path.target,
                         obj->field_0x004_packed, obj->direction);

    if ((uint16_t)next == 0) {
        if ((obj->owning_army_item->target_mode_at_cell == 4 || obj->owning_army_item->target_mode_at_cell == 7 ||
             obj->owning_army_item->target_mode_at_cell == 6 || obj->owning_army_item->target_mode_at_cell == 5) &&
            (uintptr_t)obj->owning_army_item->field_0x09c == 1)
            target = obj->field_0x004_packed;
        else
            target = ((struct Trooper *)(obj))->GetTargetPosWithDirOffset_43daa0();

        obj->waypoint_pos = other->path.target;
        obj->follow_target_cell = ((int16_t)(target >> 16) >> 4) * (int32_t)g_4e368c +
                           ((int16_t)target >> 4);
        next = Obj4377c0_ResetOrGetWaypoint_4377c0(&obj->path, 0x40, target,
                         obj->field_0x004_packed, obj->direction);
    }

    Obj43b480_SetModeAndPos_43ddc0(obj, ((struct Trooper *)(obj))->Obj43b480_Cell_43d7a0(next), next, arg_2);
}

/* 0x43daa0 */
uint32_t Trooper::GetTargetPosWithDirOffset_43daa0(void)
{
    struct Trooper * unit = this;
    struct ArmyItem *item;
    struct Trooper *target_obj;
    uint32_t target;
    uint16_t x;
    uint16_t y;
    int32_t slot;
    int32_t cell;
    struct Obj4490d0 *army_obj;

    AM_TRACE(0x43daa0);
    item = unit->owning_army_item;
    target_obj = item->unit_slots[item->field_0x06c_dword];
    target = (uint32_t)target_obj->path.target;
    x = (uint16_t)target;
    y = (uint16_t)(target >> 16);

    slot = (int32_t)(((uint32_t)unit->object_id - 1U) & 7U) - 1;
    if (target_obj->cell == 0 || (int16_t)x < 100 || (int16_t)y < 100)
        return (uint32_t)unit->field_0x004_packed;

    if (slot < 0)
        slot = 0;
    if (slot >= 4)
        slot = 3;

    x = (uint16_t)(x + ((const uint16_t *)a_4b8978)[slot * 3]);
    y = (uint16_t)(y + ((const uint16_t *)a_4b897a)[slot * 3]);
    cell = (int32_t)(int16_t)(y >> 4) * (int32_t)(uint16_t)g_4e368c +
           (int32_t)(int16_t)(x >> 4);

    army_obj = ((struct ObjUntyped *)((int32_t)(((uint32_t)unit->object_id >> 26) & 7U) - 1))->Army_GetObj4490d0();
    if (army_obj != NULL && army_obj->field_0x00c == cell)
        return PrevDirPos_43dba0(unit, cell);

    if (((struct ObjUntyped *)(cell))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0 || ((struct ObjUntyped *)((uint32_t)cell))->Grid_IsIndexInEdgeMargin() != 0)
        return PrevDirPos_43dba0(unit, cell);

    return ((uint32_t)y << 16) | (uint32_t)x;
}

/* 0x43dba0 */
uint32_t AM_FASTCALL PrevDirPos_43dba0(struct Trooper *unit, int32_t arg_2)
{
    uint32_t best_pos;
    struct ArmyItem *item;
    struct Trooper *prev;
    int32_t max_idx;
    int32_t i;
    int32_t dir;
    uint32_t prev_pos;
    const int16_t (*offsets)[2];

    AM_TRACE(0x43dba0);
    best_pos = g_4e3aa4;
    item = unit->owning_army_item;
    prev = NULL;
    max_idx = item->last_used_index;

    for (i = 0; i <= max_idx; i++) {
        struct Trooper *cur = item->unit_slots[i];
        if (cur == unit) {
            break;
        }
        prev = cur;
    }

    if (prev == NULL) {
        return unit->field_0x004_packed;
    }

    dir = ((int32_t)prev->direction >> 5) + 4;
    if (dir > 7) {
        dir -= 8;
    }

    prev_pos = (uint32_t)prev->destination;
    offsets = (const int16_t (*)[2])a_4b89b0;

    for (i = dir - 1; i <= dir + 1; i++) {
        uint16_t cand_y = (uint16_t)((uint16_t)(prev_pos >> 16) + (uint16_t)offsets[i + 8][1]);
        uint16_t cand_x = (uint16_t)((uint16_t)(prev_pos & 0xffffu) + (uint16_t)offsets[i + 8][0]);
        int32_t cell = ((int32_t)(int16_t)cand_y >> 4) * (int32_t)(uint32_t)g_4e368c +
                       ((int32_t)(int16_t)cand_x >> 4);
        if (((struct ObjUntyped *)(cell))->Map_IsCellAtLeast0fOrVehicleBlocked() == 0u &&
            ((struct ObjUntyped *)((uint32_t)cell))->Grid_IsIndexInEdgeMargin() == 0u &&
            cell != arg_2 &&
            Map_ApproxDistanceCells((uint32_t)unit->cell, (uint32_t)cell) < 0xf4240) {
            best_pos = ((uint32_t)cand_y << 16) | (uint32_t)cand_x;
        }
    }

    if ((uint16_t)best_pos != 0u) {
        return best_pos;
    }
    return prev_pos;
}

/* 0x43dcc0 */
uint32_t AM_STDCALL Point_CellCornerTowardPoint_43dcc0(uint32_t arg_1, uint32_t arg_2)
{
    int16_t x1;
    int16_t y1;
    int16_t x2;
    int16_t y2;
    uint32_t width;
    uint32_t cell;
    int32_t dx;
    int32_t dy;
    uint16_t out_x;
    uint16_t out_y;

    AM_TRACE(0x43dcc0);
    x2 = (int16_t)(arg_2 & 0xffffU);
    if (x2 == 0) {
        return g_4e3aa4;
    }
    x1 = (int16_t)(arg_1 & 0xffffU);
    y1 = (int16_t)(arg_1 >> 16);
    y2 = (int16_t)(arg_2 >> 16);
    width = (uint32_t)g_4e368c;
    cell = (uint32_t)((int32_t)(y1 >> 4) * (int32_t)width + (int32_t)(x1 >> 4));
    dx = ((int32_t)x1 - (int32_t)x2) >> 4;
    dy = ((int32_t)y1 - (int32_t)y2) >> 4;
    out_x = (uint16_t)((cell % width) << 4);
    out_y = (uint16_t)((cell / width) << 4);
    if (dx < 0) {
        out_x = (uint16_t)(out_x + 15U);
    }
    if (dy < 0) {
        out_y = (uint16_t)(out_y + 15U);
    }
    return ((uint32_t)out_y << 16) | (uint32_t)out_x;
}

/* 0x43ddc0 */
void AM_FASTCALL Obj43b480_SetModeAndPos_43ddc0(struct Trooper *arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
    struct ArmyItem *item;
    struct ActionState *sub;
    uint32_t local_from;
    uint32_t local_to;
    int32_t action;
    uint32_t facing;
    uint32_t dest_pos;
    int32_t cell;

    AM_TRACE(0x43ddc0);
    item = arg_1->owning_army_item;
    sub = arg_1->field_0x26c;
    local_to = arg_3;
    if ((int16_t)(local_to & 0xffffU) == 0) {
        local_to = arg_1->field_0x004_packed;
    }
    local_from = arg_1->field_0x004_packed;
    action = arg_2;
    if ((int16_t)(local_to & 0xffffU) == 0) {
        action = 0x0c;
    }

    if (action == 0x13 || action == 0x0c || action == 0x0b || action == 0x0d) {
        facing = arg_4;
        dest_pos = Obj43b480_ComputeAndStorePos_439fa0(action, arg_1->fire_action_choice, facing, 0, sub);
        if ((item->target_mode_at_cell == 0U && item->field_0x09c_value == 1U) ||
            (item->target_mode_at_cell == 7U && item->field_0x09c_value == 1U)) {
            action = 0x0c;
        } else if (item->target_mode_at_cell == 6U && item->field_0x09c_value == 1U) {
            action = 0x0b;
        } else if (item->target_mode_at_cell == 5U && item->field_0x09c_value == 1U) {
            action = 0x0d;
        } else if (item->field_0x0e4 != 0U) {
            int32_t subtype = (arg_1->object_id >> 16) & 0x3f;
            switch (subtype) {
            case 6:
                action = 0x0b;
                break;
            case 2:
            case 3:
                action = 0x0c;
                break;
            default:
                if (((struct Trooper *)(arg_1))->Table4b89b0_AnyEntryPasses() != 0U) {
                    action = 0x0d;
                }
                break;
            }
        }
    } else {
        int32_t dir = (int32_t)(int16_t)Math_AngleBetweenShortPoints((const int16_t *)&local_from,
                                                                     (const int16_t *)&local_to);
        if (dir == -1) {
            dir = (int32_t)arg_1->direction;
        }
        facing = ((struct ObjUntyped *)((uint32_t)dir))->Round_ThisDownToShiftIfPointsFar_43b9b0(local_from, local_to);
        dest_pos = Obj43b480_ComputeAndStorePos_439fa0(action, arg_1->fire_action_choice, facing, 1, sub);
        cell = (int32_t)(int16_t)((int16_t)(dest_pos >> 16) >> 4) *
               (int32_t)(uint32_t)g_4e368c +
               (int32_t)(int16_t)((int16_t)(dest_pos & 0xffffU) >> 4);
        if (((struct ObjUntyped *)(cell))->Map_IsCellAtLeast0fOrVehicleBlocked() == 0U) {
            dest_pos = Obj43b480_ComputeAndStorePos_439fa0(action, arg_1->fire_action_choice, facing, 0, sub);
        }
    }

    Obj43b480_SetMode_43e110(arg_1, action, facing);
    arg_1->destination = (int32_t)dest_pos;
    cell = (int32_t)(int16_t)(arg_1->y >> 4) *
           (int32_t)(uint32_t)g_4e368c +
           (int32_t)(int16_t)(arg_1->field_0x274_x >> 4);
    if (((struct ObjUntyped *)(cell))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0U) {
        Obj43b480_SetHeadingTowardPoint_43dfd0(arg_1, (uint32_t)action,
                                               (uint32_t)arg_1->path.target,
                                               (const int16_t *)&local_from);
    }
}

/* 0x43dfd0 */
uint32_t AM_FASTCALL Obj43b480_SetHeadingTowardPoint_43dfd0(struct Trooper *unit, uint32_t unused_edx, uint32_t target, const int16_t *origin)
{
    AM_TRACE(0x43dfd0);
    (void)unused_edx;
    uint32_t waypoint = Obj4377c0_ResetOrGetWaypoint_4377c0(&unit->path, unit->path.flags,
                                  target, unit->field_0x004_packed, unit->direction);
    uint32_t corrected = Point_CellCornerTowardPoint_43dcc0(unit->field_0x004_packed, waypoint);
    int16_t point[2] = {(int16_t)corrected, (int16_t)(corrected >> 16)};

    int32_t state;
    int32_t heading;
    if (point[0] == 0) {
        state = 0xc;
        heading = unit->direction;
    } else {
        int at_current = point[0] == unit->position[0] && point[1] == unit->position[1];
        if (at_current) {
            point[0] = (int16_t)waypoint;
            point[1] = (int16_t)(waypoint >> 16);
        }
        state = 3;
        heading = (int16_t)Math_AngleBetweenShortPoints(origin, point);
        if (at_current && heading == -1) {
            state = 0x13;
            heading = unit->direction;
        }
    }

    uint32_t next = Obj43b480_ComputeAndStorePos_439fa0(state, unit->fire_action_choice, heading, 0, (struct ActionState *)((intptr_t)unit->field_0x26c));
    int32_t cell = ((int16_t)(next >> 16) >> 4) * g_4e368c + ((int16_t)next >> 4);
    if (((struct ObjUntyped *)(cell))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0) {
        state = 0x13;
        heading = unit->direction;
    }

    Obj43b480_SetMode_43e110(unit, state, heading);
    uint32_t result = Obj43b480_ComputeAndStorePos_439fa0(unit->action_id, unit->fire_action_choice, heading, 1,
                               (struct ActionState *)((intptr_t)unit->field_0x26c));
    unit->destination = result;
    return result;
}

/* 0x43e0f0 */
uint32_t AM_FASTCALL Obj_SetWrapped256Field74(int32_t item, int32_t value)
{
    AM_TRACE(0x43e0f0);
    int32_t wrapped_value = value;
    if (wrapped_value < 0) {
        wrapped_value += 0x100;
    }
    if (wrapped_value > 0xff) {
        wrapped_value -= 0x100;
    }
    ((struct ArmyItem *)item)->order_kind = wrapped_value;
    return 0;
}

/* 0x43e110 */
uint32_t AM_FASTCALL Obj43b480_SetMode_43e110(struct Trooper *unit, int32_t value, uint32_t arg)
{
    uint32_t k;
    AM_TRACE(0x43e110);
    k = (uint32_t)unit->field_0x078;
    if ((k == 15 || k == 20 || k == 16 || k == 17) && (uint32_t)value != k)
        return k;
    k = (uint32_t)unit->action_id;
    if ((k == 15 || k == 20 || k == 16 || k == 17) && (uint32_t)value != k)
        return k;
    unit->action_id = value;
    return Obj_SetWrapped256Field74((int32_t)unit, (int32_t)arg);
}

/* 0x43e160 */
uint32_t Trooper::Table4b89b0_AnyEntryPasses(void)
{
    struct Trooper * arg_1 = this;
    const int16_t (*offsets)[2] = (const int16_t (*)[2])a_4b89b0;
    int32_t i;

    AM_TRACE(0x43e160);
    for (i = 0; i < 8; i++) {
        int16_t y = (int16_t)(offsets[i][1] + arg_1->position[1]);
        int16_t x = (int16_t)(offsets[i][0] + arg_1->position[0]);
        int32_t cell = (int32_t)(int16_t)(y >> 4) * (int32_t)(uint32_t)g_4e368c +
                       (int32_t)(int16_t)(x >> 4);
        if (((struct ObjUntyped *)(cell))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0U) {
            return 1U;
        }
    }
    return 0U;
}

/* 0x43e1c0 */
uint32_t AM_FASTCALL Table4b83b0Entry8OfField26c_Code_Map0B0C0DAtLeastEdx_43e1c0(struct Trooper *self_, uint16_t arg_2)
{
    AM_TRACE(0x43e1c0);
    uint32_t loc_0 = ((uint32_t)(uintptr_t)self_ & 0xffff0000u) | arg_2;
    int32_t table_entry = ((struct ObjUntyped *)(self_->field_0x26c))->Obj4395b0_GetTable4b83b0Entry8_43a140();
    return fn_43a270_edx((uint32_t)table_entry, loc_0);
}

/* 0x43e1e0 */
void Trooper::RemapOverlayRect_43e1e0(void)
{
    struct Trooper * unit = this;
    const struct ObjE4 *sprite;
    const struct Image *overlay;
    RECT bounds, clipped;
    uint32_t x, y;

    AM_TRACE(0x43e1e0);
    if (unit->field_0x26c == NULL || unit->owning_army_item->field_0x2b4 == 1)
        return;

    sprite = unit->field_0x26c->sprite;
    if (sprite->current_image == NULL || sprite->x == 0 ||
        sprite->y == 0)
        return;

    overlay = g_6975ec_images[1];
    bounds.left = (uint32_t)sprite->x - (overlay->source_rect.right >> 1);
    bounds.top = (uint32_t)sprite->current_image->image_height -
                 sprite->current_image->hotspot_y + sprite->y;
    bounds.right = (uint32_t)bounds.left + overlay->source_rect.right;
    bounds.bottom = (uint32_t)bounds.top + overlay->source_rect.bottom;
    if (Rect_Intersect(g_4e2fd4_rect, &bounds, &clipped) == 0)
        return;

    x = (uint32_t)clipped.left - g_viewportRect;
    y = (uint32_t)clipped.top - g_viewportOriginY;
    clipped.left = (uint32_t)clipped.left - bounds.left;
    clipped.top = (uint32_t)clipped.top - bounds.top;
    clipped.right = (uint32_t)clipped.right - bounds.left;
    clipped.bottom = (uint32_t)clipped.bottom - bounds.top;
    DDraw_RemapBackBufferRect_4066c0(x, y, (const uint8_t *)(uintptr_t)g_6975ec_images[1]->field_0x030,
              (struct ObjE4 *)&clipped, g_paletteRemapTable);
}
