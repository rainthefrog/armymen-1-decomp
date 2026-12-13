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

/* 0x43b660 */
uint32_t ArmyItem::ArmyItem_SetAlert(void)
{
    struct ArmyItem * arg_1 = this;
    struct Trooper **slot = (struct Trooper **)&arg_1->troopers[0];
    int32_t i = 0;
    struct Trooper *last = slot[0];

    arg_1->alert = 1;

    if (arg_1->last_trooper_index >= 0) {
        do {
            struct ActionState *rec = slot[i]->action_state;
            rec->sprite->flags |= 0x40000000;
            Sprite_DeactivateChain(rec->sprite, 0);
            last = slot[i + 1];
            i++;
        } while (i <= arg_1->last_trooper_index);
    }

    return (uint32_t)last;
}

/* 0x43b6c0 */
uint32_t ArmyItem::ArmyItem_ClearAlert(void)
{
    struct ArmyItem * arg_1 = this;
    struct Trooper **items = arg_1->troopers;
    int32_t count = arg_1->last_trooper_index;
    struct ActionState *rec;
    int32_t i = 0;

    arg_1->alert = 0;

    if (count >= 0) {
        do {
            rec = items[i]->action_state;
            rec->sprite->flags |= 1;
            i++;
        } while (i <= count);
    }

    return (uint32_t)items[i];
}

/* 0x43b710 */
uint32_t AM_FASTCALL ArmyItem_Update_43b710(struct ArmyItem *self_, const int16_t *dir)
{
    struct Trooper *selected = self_->troopers[self_->lead_trooper_index];
    int32_t i;

    if (selected == 0) {
        return 0;
    }
    ((struct ArmyItem *)(self_))->ArmyItem_GetPackedId();
    Trooper_ChooseModeAndHoldPosition(selected, dir);
    for (i = 0; i <= self_->last_trooper_index; i++) {
        struct Trooper *unit = self_->troopers[i];
        unit->aim_override_active = 0;
        if (unit != selected) {
            Trooper_UpdateFollowTarget(unit, (uint32_t)(int32_t)selected->direction);
        }
    }
    ((struct ArmyItem *)(self_))->ArmyItem_43baf0();
    return 0;
}

/* 0x43b780 */
uint32_t ArmyItem::ArmyItem_GetPackedId(void)
{
    struct ArmyItem * self_ = this;
    return self_->object_id;
}

/* 0x43b790 */
uint32_t ArmyItem::ArmyItem_ResetFollowTargets(uint32_t target)
{
    struct ArmyItem * self_ = this;

    uint32_t index = (uint32_t)self_->allocated |
                     ((uint32_t)(uint16_t)self_->identity_word << 16);
    struct Trooper *selected = self_->troopers[index];
    int32_t i;

    ((struct ArmyItem *)(self_))->ArmyItem_GetPackedId();
    ((struct Trooper *)(selected))->Trooper_FollowWaypoint(target);
    selected->move_wait_ticks = 0;

    for (i = 0; i <= self_->last_trooper_index; i++) {
        struct Trooper *unit = self_->troopers[i];
        unit->aim_override_active = 0;
        if (unit != selected) {
            unit->move_wait_ticks = 0;
            Trooper_UpdateFollowTarget(unit, (uint32_t)(int32_t)unit->direction);
        }
    }

    ((struct ArmyItem *)(self_))->ArmyItem_43baf0();
    return 0;
}

/* 0x43b810 */
uint32_t ArmyItem::ArmyItem_ClearTrooperTargets(void)
{
    struct ArmyItem * self_ = this;

    uint32_t r = ((struct ArmyItem *)(self_))->ArmyItem_GetPackedId();

    int32_t count = self_->last_trooper_index;

    if (count >= 0) {
        struct Trooper **ptr = self_->troopers;
        int32_t i = 0;
        do {
            ptr[i]->target = 0;
            ptr[i]->target_object_id = 0;
            ptr[i]->aim_override_active = 0;
            i++;
        } while (i <= count);
    }

    if (self_->link_object != 0) {
        ((struct ObjUntyped *)(self_->link_object))->ArmyItem_RefreshTargets();
    }

    for (int32_t j = 0; j <= self_->last_trooper_index; j++) {
        if ((int16_t)self_->troopers[j]->hit_points > 0) {
            ((struct Trooper *)(self_->troopers[j]))->Obj43b480_Update_43cba0();
        }
    }

    ((struct ArmyItem *)(self_))->ArmyItem_43baf0();

    return r;
}

/* 0x43b8a0 */
uint32_t AM_FASTCALL Trooper_ChooseTurnMode(int32_t arg_1, int32_t arg_2, int32_t arg_3)
{
    struct Trooper *a = (struct Trooper *)arg_1;
    struct Trooper *b = (struct Trooper *)arg_2;

    if (arg_3 != 0) {
        a->combat_phase = 1;
        return Trooper_SetMode(a, 0x13, (uint32_t)(int32_t)a->direction);
    }

    int32_t si = b->direction;
    if (*(int16_t *)((char *)b + 0xb8) < 0) {
        si += 0x80;
    }
    if (si >= 0x100) {
        si -= 0x100;
    }

    uint32_t pos = b->packed_position;
    int16_t v1 = (int16_t)(int32_t)(((double *)g_directionYStorage)[si] * *(double *)am_addr_0x4a0d10);
    int16_t cx = (int16_t)((int16_t)(pos >> 16) - v1);
    cx >>= 4;
    int32_t bp = (int32_t)cx * (int32_t)(uint32_t)g_mapCellWidth;

    int16_t v2 = (int16_t)(int32_t)(((double *)g_directionXStorage)[si] * *(double *)am_addr_0x4a0d10);
    int16_t di = (int16_t)((int16_t)pos - v2);
    di >>= 4;
    bp += (int32_t)di;

    int32_t cross = Map_CrossCellVectors((uint32_t)a->cell, (uint32_t)b->cell, (uint32_t)bp);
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

    uint32_t r = ((struct ObjUntyped *)((uint32_t)si))->Point_AlignIfDistant(a->packed_position, g_emptyPosition);
    uint32_t ret = Trooper_SetMode(a, 0, r);
    a->combat_phase = 1;
    return ret;
}

/* 0x43b9b0 */
uint32_t ObjUntyped::Point_AlignIfDistant(uint32_t a2, uint32_t a3)
{
    uint32_t self_ = (uint32_t)this;

    int32_t diff_x = (int16_t)(uint16_t)a2 - (int16_t)(uint16_t)a3;

    int32_t diff_y = (int16_t)(uint16_t)(a2 >> 16) - (int16_t)(uint16_t)(a3 >> 16);

    if (diff_x < 0)
        diff_x = -diff_x;
    if (diff_y < 0)
        diff_y = -diff_y;

    if (diff_x >= 0x30 || diff_y >= 0x30) {
        uint32_t shift = g_positionAlignmentShift & 0x1f;
        return (self_ >> shift) << shift;
    }

    return self_;
}

/* 0x43b9f0 */
uint32_t AM_STDCALL Armies_AlertTroopersNearPoint(uint32_t arg_1)
{

    int16_t x = (int16_t)(arg_1 >> 16);
    int16_t y = (int16_t)(arg_1 & 0xffff);
    int32_t cell = (int32_t)(int16_t)(x >> 4) * (int32_t)g_mapCellWidth + (int32_t)(int16_t)(y >> 4);

    int32_t army_index = 0;
    for (;;) {
        if (g_armies[army_index].active != 0) {
            struct Army *army = Army_Get(army_index);

            for (struct ArmyItem *item = army->items_begin; item < army->items_end; item++) {
                if ((int32_t)item->deployment_state >= 2 && item->last_trooper_index >= 0) {
                    for (int32_t slot = 0; slot <= item->last_trooper_index; slot++) {
                        struct Trooper *obj = item->troopers[slot];
                        if (obj->hit_points != 0 && (int32_t)Map_ApproximateCellDistance(obj->cell, (uint32_t)cell) <= 20) {
                            obj->alert_time_ms = g_game->simulation_time_ms;
                        }
                    }
                }
            }
        }

        int32_t next = ((struct ObjUntyped *)(army_index))->Army_FindNextControlled();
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

    for (i = 0; i <= arg_1->last_trooper_index; i++) {
        ((struct Trooper *)(arg_1->troopers[i]))->Trooper_UpdateCombatMode();
    }
}

/* 0x43bb30 */
void Trooper::Trooper_UpdateCombatMode(void)
{
    struct Trooper * unit = this;
    struct ActionState *obj;
    struct ArmyItem *orig_item;
    int32_t orig_state;
    int32_t polled;
    int32_t state;
    int32_t cur_state;

    obj = unit->action_state;
    orig_state = unit->action;
    orig_item = unit->army_item;
    unit->combat_phase = 0;

    polled = ((struct ObjUntyped *)(obj))->ActionState_GetSequenceAction();
    if (polled == unit->mode) {
        unit->repeat_count = (int32_t)((uint32_t)unit->repeat_count + 1u);
    } else {
        if (unit->burst_shots_left != 0) {
            unit->burst_shots_left = (int32_t)((uint32_t)unit->burst_shots_left - 1u);
        }
        unit->repeat_count = 0;
        unit->mode = polled;
    }

    state = unit->action;
    if (state >= 15) {
        if (state <= 17) {
            if (ActionState_HasCompletedSequence(state, obj) != 0) {
                ((struct Trooper *)(unit))->Trooper_Remove();
            }
            return;
        }
        if (state == 20) {
            ((struct Trooper *)(unit))->Trooper_Remove();
            return;
        }
    }

    if ((((uint32_t)unit->object_id >> 16) & 0x3f) == 8) {
        return;
    }

    if (unit->mode12_hold_ticks != 0) {
        unit->mode12_hold_ticks = (int32_t)((uint32_t)unit->mode12_hold_ticks - 1u);
        if (state == 0 || state == 3) {
            Trooper_SetMode(unit, 12, (uint32_t)unit->heading);
            unit->combat_phase = 3;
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
            unit->combat_phase = 4;
            Trooper_SetMode(unit, unit->mode, (uint32_t)unit->last_heading);
        }

        dir = unit->direction;
        diff = (int32_t)((uint32_t)unit->heading - (uint32_t)dir);
        abs_diff = (diff < 0) ? (int32_t)(0u - (uint32_t)diff) : diff;
        step = (int32_t)g_combatStepLimit;
        if (abs_diff > step && unit->held_mode == 0) {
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

        ((struct ObjUntyped *)((int32_t)(uintptr_t)unit))->Trooper_UpdateAlertMode();

        cur_item = unit->army_item;
        if ((cur_item->target_mode_at_cell != 4 && cur_item->target_mode_at_cell != 7 &&
             cur_item->target_mode_at_cell != 6 && cur_item->target_mode_at_cell != 5) ||
            cur_item->at_order_cell != 1) {
            ((struct Trooper *)(unit))->Trooper_CheckNearbyVehicles();
        }

        state = unit->action;
        if (state == 0 || state == 3) {
            struct Trooper **slot = orig_item->troopers;
            int32_t i;
            for (i = 0; i <= orig_item->last_trooper_index; i++, slot++) {
                struct Trooper *other = *slot;
                int32_t pos_self;
                int32_t pos_other;

                if (other == unit) {
                    break;
                }
                pos_self = unit->destination;
                pos_other = other->destination;
                if (Math_ApproximatePointDistance(&pos_self, &pos_other) <= (int32_t)g_closeTrooperDistance) {
                    unit->combat_phase = 2;
                    Trooper_SetMode(unit, 19, (uint32_t)(int32_t)unit->direction);
                    unit->mode12_hold_ticks = 10;
                    break;
                }
            }
        }
    }

    cur_state = unit->action;
    if (orig_state != cur_state && (orig_state == 6 || orig_state == 5) &&
        cur_state != 19 && cur_state != 0) {
        Trooper_SetMode(unit, 6, (uint32_t)unit->heading);
    }
}

/* 0x43bdd0 */
uint32_t ObjUntyped::Trooper_UpdateAlertMode(void)
{
    int32_t unit_arg = (int32_t)this;
    struct Trooper *unit = (struct Trooper *)(uintptr_t)unit_arg;
    uint32_t timestamp = (uint32_t)unit->alert_time_ms;

    if (timestamp == 0)
        return 0;

    if (g_game->simulation_time_ms - timestamp > 3000U) {
        unit->alert_time_ms = 0;
        return timestamp;
    }

    return Trooper_SetMode(unit, 13, (uint32_t)unit->heading);
}

/* 0x43be10 */
uint32_t Trooper::Trooper_CheckNearbyVehicles(void)
{
    struct Trooper * unit = this;
    int32_t army_index;
    army_index = 0;
    int32_t elevation;
    elevation = g_cellTerrainBytes[unit->cell] >> 4;
    struct ArmyItem * item;
    item = unit->army_item;

    do {
        struct Army * army;
        army = Army_Get(army_index);
        for (int32_t i = 0; i < (int8_t)army->vehicle_count; ++i) {
            struct Vehicle * vehicle;
            vehicle = army->vehicles[i];
            if (vehicle->deployment_state != 1)
                continue;

            int32_t distance;
            distance = Map_ApproximateCellDistance(vehicle->cell_index, unit->cell);
            if (distance > (int32_t)g_vehicleDangerRange)
                continue;

            int32_t height_delta;
            height_delta = (g_cellTerrainBytes[vehicle->cell_index] >> 4) - elevation;
            if (height_delta >= 2 || height_delta <= -2)
                continue;

            int32_t bearing;
            bearing = (int16_t)Math_GetPointAngle(vehicle->position, unit->position);
            int32_t vehicle_army;
            vehicle_army = (int32_t)OBJID_ARMY_PLUS1(vehicle->object_id) - 1;
            if (vehicle_army != (int32_t)OBJID_ARMY_PLUS1(unit->object_id) - 1) {
                if (vehicle->requested_speed == 0 && vehicle->driver == NULL)
                    continue;
                goto	react_and_stop;
            }

            struct Sarge * army_object;
            army_object = ((struct ObjUntyped *)(vehicle_army))->Army_GetSarge();
            if (vehicle->collision_mode == 0) {
                if (army_object->vehicle != vehicle)
                    continue;
            } else if (vehicle->requested_speed == 0) {
                continue;
            }

            if (vehicle->requested_speed == 0 && unit->army_item->order_type != 3
                && Map_ApproximateCellDistance(item->order_target_cell, vehicle->cell_index) > (int32_t)g_vehicleDangerRange)
                continue;

            struct Vehicle * linked_vehicle;
            linked_vehicle = NULL;
            if (item->order_type == 3 && item->order_target_object != NULL) {
                struct ObjectHeader * object;
                object = item->order_target_object;
                uint32_t kind;
                kind = OBJID_KIND(object->field_0x000);
                if (kind == 3)
                    linked_vehicle = (struct Vehicle *)object;
                else if (kind == 6)
                    linked_vehicle = ((struct Sarge *)object)->vehicle;
            }

            if (vehicle->requested_speed == 0 && unit->army_item->order_type == 3
                && vehicle == linked_vehicle && ((struct ObjUntyped *)(vehicle))->Object_IsBoardableType() != 0)
                continue;

            int32_t heading;
            heading = vehicle->direction;
            if (vehicle->requested_speed < 0) {
                heading += 128;
                if (heading >= 256)
                    heading -= 256;
            }
            int32_t angle_delta;
            angle_delta = bearing - heading;
            if (angle_delta < 0)
                angle_delta = -angle_delta;

            if (((struct ObjUntyped *)(vehicle))->Object_IsBoardableType() == 0 && distance == (int32_t)g_vehicleStandoffRange
                && Map_ApproximateCellDistance(unit->previous_cell, vehicle->cell_index) > distance) {
                Trooper_ChooseTurnMode((intptr_t)unit, (intptr_t)vehicle, 1);
                continue;
            }
            if (((struct ObjUntyped *)(vehicle))->Object_IsBoardableType() == 0 && distance < (int32_t)g_vehicleStandoffRange)
                goto	react_and_stop;

            if (angle_delta >= 64) {
                if (item->order_type == 3 && vehicle->requested_speed != 0)
                    continue;
            } else if (vehicle->requested_speed != 0) {
                goto	react_and_stop;
            }
            Trooper_ChooseTurnMode((intptr_t)unit, (intptr_t)vehicle, 1);
            continue;

        react_and_stop:
            Trooper_ChooseTurnMode((intptr_t)unit, (intptr_t)vehicle, 0);
            army_index = 20;
            break;
        }

        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextActive();
    } while (army_index < 4);

    return (uint32_t)army_index;
}

/* 0x43c0b0 */
void ArmyItem::ArmyItem_43c0b0(void)
{
    struct ArmyItem * arg_1 = this;
    struct Trooper **unit_ptr = arg_1->troopers;
    int32_t i = 0;

    for (i = 0; i <= arg_1->last_trooper_index; i++) {
        struct Trooper *unit = *unit_ptr;
        uint32_t pos = ActionState_ProjectPosition(
            unit->action,
            unit->fire_action,
            (uint32_t)unit->heading,
            0,
            (struct ActionState *)unit->action_state);
        int32_t cell = (int32_t)(int16_t)((int16_t)(pos >> 16) >> 4) *
                       (int32_t)(uint32_t)g_mapCellWidth +
                       (int32_t)(int16_t)((int16_t)(pos & 0xffffU) >> 4);
        if (((struct ObjUntyped *)(cell))->Map_IsCellBlocked() != 0U) {
            Trooper_SetMode(unit, 0x13, (uint32_t)(int32_t)(int16_t)unit->direction_word);
        }
        ((struct Trooper *)(unit))->Trooper_UpdateAction();
        unit_ptr++;
    }
}

/* 0x43c150 */
void Trooper::Trooper_FireWeapon(void)
{
    struct Trooper * self_ = this;

    int32_t weapon_kind = self_->weapon->type;
    struct Trooper *target = (struct Trooper *)((struct ObjUntyped *)(self_->target_object_id))->ObjectId_Find();
    int32_t army = (((int32_t)self_->object_id >> 26) & 7) - 1;

    if (((struct ObjUntyped *)(army))->Army_IsLocallyControlled() != 0) {
        if (target == NULL || target->hit_points == 0) {
            return;
        }
    }

    if (self_->burst_shots_left != 0) {
        self_->burst_shots_left--;
    }

    struct ArmyItem *item = self_->army_item;
    if (item != NULL) {
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)item))->Object_StoreAllArmySightings();
        int32_t army2 = (((int32_t)self_->object_id >> 26) & 7) - 1;
        if (((struct ObjUntyped *)(army2))->Army_IsLocallyControlled() != 0 && target != NULL && target->hit_points != 0) {
            int32_t target_army = (((int32_t)target->object_id >> 26) & 7) - 1;
            if (target_army != -1) {
                item->fire_time_by_army[target_army] = (int32_t)g_game->simulation_time_ms;
                item->fire_position_by_army[target_army] = item->position;
            }
        }
    }

    struct tagPOINTS point;
    point.x = self_->position[0];
    point.y = self_->position[1];

    struct Sprite *sprite = self_->action_state->sprite;
    struct AnimationFrame *frame = &sprite->frames[sprite->frame_index];
    point.x = (int16_t)(point.x + frame->x_offset);
    point.y = (int16_t)(point.y + frame->y_offset);

    int32_t height = ((struct ObjectHeader *)((struct ObjectHeader *)self_))->Object_GetHeight() + 1;
    if (weapon_kind == 2 || weapon_kind == 5) {
        height += 4;
    }
    if (g_zeroWeaponFireHeight != 0) {
        height = 0;
    }

    uint32_t id = (uint32_t)self_->object_id;
    int32_t fire_army = (((int32_t)id >> 26) & 7) - 1;
    Weapon_DispatchFire(fire_army,
              self_->weapon,
              &point,
              height,
              (uint32_t)self_->aim_direction,
              (int32_t)(int16_t)self_->aim_range,
              (uint32_t)self_->aim_elevation,
              id);
}

/* 0x43c280 */
void AM_FASTCALL Trooper_CalculateAim(struct Trooper *arg_1, uint32_t arg_2)
{
    struct ObjectHeader *target;
    uint32_t local_pos;
    uint64_t aim;
    int32_t elev;
    int32_t target_h;
    int32_t max_elev;

    target = (struct ObjectHeader *)((struct ObjUntyped *)(arg_1->target_object_id))->ObjectId_Find();
    if (target == NULL) {
        return;
    }
    local_pos = ((struct Trooper *)(arg_1))->Trooper_GetFramePosition();
    aim = Weapon_ComputeFireAngleAndRange(arg_1->weapon, (void *)((uint32_t)(uintptr_t)&local_pos), arg_2, (struct ObjectHeader *)((int32_t)(intptr_t)target));
    arg_1->aim_direction = (uint8_t)aim;
    arg_1->aim_range = (uint16_t)(aim >> 32);

    elev = (int32_t)((struct ObjectHeader *)(target))->Object_GetTerrainHeight() + 1;
    target_h = (int32_t)((struct ObjectHeader *)(target))->Object_GetRelativeHeight();
    if (target_h < 8) {
        elev += (int32_t)lib_rand() % (8 - target_h);
    }
    max_elev = ((struct ObjectHeader *)((struct ObjectHeader *)arg_1))->Object_GetHeight() + 4;
    if (elev > max_elev) {
        elev = max_elev;
    }
    arg_1->aim_elevation = (uint8_t)elev;
}

/* 0x43c300 */
uint32_t Trooper::Trooper_GetFramePosition(void)
{
    struct Trooper * unit = this;
    uint16_t x, y;
    const struct Sprite *sprite;
    const struct AnimationFrame *frame;

    x = (uint16_t)unit->position[0];
    y = (uint16_t)unit->position[1];

    if (unit->action_state != NULL && unit->weapon != NULL) {
        sprite = unit->action_state->sprite;
        frame = &sprite->frames[sprite->frame_index];
        x = (uint16_t)(x + frame->x_offset);
        y = (uint16_t)(y + frame->y_offset);
    }
    return (uint32_t)x | ((uint32_t)y << 16);
}

/* 0x43c350 */
void AM_FASTCALL Trooper_ApplyDamage(struct Trooper *unit, int32_t damage, uint32_t damage_type, uint32_t pos, uint32_t attacker_id)
{
    struct ArmyItem *item = unit->army_item;
    int16_t prev_hp = (int16_t)item->hit_points;
    uint16_t new_hp = (uint16_t)(prev_hp - damage);
    item->hit_points = new_hp;
    if (new_hp == 0) {
        item->deployment_state = 6;
    }

    unit->hit_points = (int16_t)(unit->hit_points - damage);

    int16_t cur_hp = (int16_t)item->hit_points;
    if (cur_hp != 0) {
        Event_DispatchDamageChange(item, (int32_t)prev_hp, (int32_t)cur_hp, (int32_t)item->max_hit_points);
    }

    if (unit->hit_points != 0) {
        return;
    }

    int32_t action;
    if (unit->weapon != NULL && unit->weapon->type == 3) {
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
            Explosion_StartAtShortPoint((uint16_t)unit->position[0], (uint16_t)unit->position[1],
                      0x8b, (uint32_t)(uintptr_t)g_defaultAreaBounds, 0x45, (uint32_t)action,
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
    int32_t dir = (int16_t)Math_GetPointAngle(unit->position, target_pos);
    if (dir == -1) {
        dir = (int32_t)unit->direction;
    }

    item = unit->army_item;
    if (item->alert != 0) {
        item->alert = 0;
    }

    Trooper_SetMode(unit, action, (uint32_t)dir);

    int32_t army_idx = (int32_t)(((attacker_id >> 26) & 7u) - 1u);
    if (army_idx >= 0 && ((((attacker_id >> 22) & 0xfu) - 1u) == 5u)) {
        g_armies[army_idx].trooper_kills++;
    }
}

/* 0x43c5a0 */
void AM_FASTCALL Trooper_HandleDamage(struct Trooper *unit, int32_t damage, int32_t kind, uint32_t *point, uint32_t source_id)
{
    struct ObjectHeader *source;
    struct Trooper *source_unit = NULL;
    struct ArmyItem *item;
    void *source_item;
    int32_t reduction;
    int32_t adjusted = damage;

    source = (struct ObjectHeader *)((struct ObjUntyped *)(source_id))->ObjectId_Find();
    source_item = source;
    if (source != NULL && OBJID_KIND(source->field_0x000) == 5) {
        source_unit = (struct Trooper *)source;
        source_item = source_unit->army_item;
    }

    if (unit->hit_points == 0)
        return;

    switch (kind) {
    case 0:
        Audio_PlaySfxAtObject(0x3f8, (intptr_t)unit);
        break;
    case 6:
        Audio_PlaySfxAtObject(0x3f3, (intptr_t)unit);
        Effect_SpawnRandomDebris((uintptr_t)point,
                  ((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(unit->object_id) - 1))->Army_GetSlotRemap(), 0);
        break;
    case 0x45:
        Audio_PlaySfxAtObject(0x3f5, (intptr_t)unit);
        break;
    }

    if (((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(unit->object_id) - 1))->Army_IsLocallyControlled() == 0) {
        Net_QueueTrooperDamage(unit, damage, kind, (const short *)(point), source_id);
        return;
    }

    item = unit->army_item;
    item->deploy_time_ms = g_game->simulation_time_ms;
    if (source_item != NULL)
        ArmyItem_ChooseDefenderTarget((struct ArmyItem *)(source_item), item);

    item = unit->army_item;
    if ((item->target_mode_at_cell == 2 || item->target_mode_at_cell == 4) &&
        item->at_order_cell == 1) {
        reduction = damage >> 2;
        if (reduction == 0 && Random_SampleIntegerRange(0, 3) == 1)
            reduction = damage;
        adjusted -= reduction;
    }
    if (unit->action_state != NULL && ((struct ObjUntyped *)(unit->action_state))->ActionState_GetSequenceAction() == 13) {
        reduction = damage >> 3;
        if (reduction == 0 && Random_SampleIntegerRange(0, 7) == 1)
            reduction = damage;
        adjusted -= reduction;
    }

    if (adjusted > unit->hit_points)
        adjusted = unit->hit_points;
    if (source_unit != NULL &&
        Map_ApproximateCellDistance(source_unit->cell, unit->cell) < 3)
        adjusted = unit->hit_points;

    Trooper_ApplyDamage((struct Trooper *)((uintptr_t)unit), adjusted, kind, *point, source_id);
}

/* 0x43c740 */
uint32_t Trooper::Trooper_PlayActionSound(void)
{
    struct Trooper * unit = this;

    if ((((uint32_t)unit->object_id >> 26) & 7) == 1 && g_playerActionSoundPlayed == 0) {
        g_playerActionSoundPlayed = 1;
        ((struct ObjUntyped *)(7))->Audio_StartSoundForCode();
    }

    if (unit->action == 0x10 && ((struct ObjUntyped *)(unit->action_state))->ActionState_GetSequenceAction() == 0xc) {
        Effect_SpawnDirectionalDebris(unit->position, unit->heading,
                  unit->action_state->sprite->draw_or_sound_word);
    }

    int32_t index = (int32_t)lib_rand() % 8;
    int32_t effect = AM_AT(int32_t, (uintptr_t)g_actionSoundTable + (uint32_t)index * 4);
    Audio_PlaySfxAtObject(effect, (int32_t)(intptr_t)unit);

    int32_t group = ((uint32_t)unit->object_id >> 26) & 7;
    unit->movement_state = 2;
    if (group == 0) {
        AM_AT(uint32_t, a_4f77fc)++;
    } else {
        g_armies[group - 1].first_stat_total++;
    }

    group = ((uint32_t)unit->object_id >> 26) & 7;
    if (((struct ObjUntyped *)(group - 1))->Army_IsLocallyControlled() != 0) {
        return ((struct ObjUntyped *)(unit))->Net_QueueTrooperSound();
    }
    return 0;
}

/* 0x43c810 */
uint32_t Trooper::Trooper_UpdateAction(void)
{
    struct Trooper * unit = this;
    struct ActionState *path = unit->action_state;
    uint32_t step[2];
    uint32_t pos;
    int16_t x, y;
    int32_t blocked;

    if ((g_game->network_role == 0 || ((struct ObjUntyped *)(((unit->object_id >> 26) & 7) - 1))->Army_IsLocallyControlled() != 0) &&
        ((struct ObjUntyped *)(unit->cell))->Map_IsCellBlocked() != 0 && unit->movement_state != 2) {
        Trooper_ApplyDamage((struct Trooper *)((uintptr_t)unit), (int32_t)unit->hit_points, 0, unit->packed_position, 0);
        return 0;
    }

    pos = ActionState_ProjectPosition(unit->action, unit->fire_action, unit->heading, 0, path);
    step[1] = pos;
    x = (int16_t)pos;
    y = (int16_t)(pos >> 16);
    if (Army_FindItemAtCell((int32_t)(x >> 4), (int32_t)(y >> 4)) != 0 &&
        (x != unit->position[0] || y != unit->position[1]))
        Trooper_SetMode(unit, 0x13, (int32_t)unit->direction);
    if (g_validatePositionCell != 0)
        ((struct ObjUntyped *)(((unit->object_id >> 26) & 7) - 1))->Army_IsLocallyControlled();
    if (((struct ObjUntyped *)((int16_t)(y >> 4) * (int32_t)g_mapCellWidth + (int16_t)(x >> 4)))->Map_IsCellBlocked() != 0 &&
        unit->movement_state != 2) {
        ((struct ObjUntyped *)(((unit->object_id >> 26) & 7) - 1))->Army_IsLocallyControlled();
        Trooper_SetMode(unit, 0x13, (int32_t)unit->direction);
    }
    if (((struct ObjUntyped *)(((unit->object_id >> 26) & 7) - 1))->Army_IsLocallyControlled() != 0 &&
        (unit->action == 0xc || unit->action == 0x13) && unit->aim_override_active != 0) {
        int32_t m = unit->held_mode;
        blocked = (m == 0 || m == 3 || m == 1 || m == 5);
        if (!blocked || unit->action != 0x13) {
            unit->action = 6;
            unit->heading = unit->aim_heading;
        }
    }

    ActionState_SetAction(unit->action, unit->fire_action, unit->heading, 1, (struct ActionState *)((int32_t)path));
    pos = ((struct ActionState *)(path))->ActionState_GetSpritePosition();
    step[1] = pos;
    step[0] = pos;
    x = (int16_t)pos;
    y = (int16_t)(pos >> 16);
    if (((struct ObjUntyped *)((int16_t)(y >> 4) * (int32_t)g_mapCellWidth + (int16_t)(x >> 4)))->Map_IsCellBlocked() != 0 &&
        unit->movement_state != 2 && g_game->network_role == 0 &&
        ((struct ObjUntyped *)(unit->cell))->Map_IsCellBlocked() != 0 && unit->movement_state != 2) {
        Trooper_ApplyDamage((struct Trooper *)((uintptr_t)unit), (int32_t)unit->hit_points, 0, unit->packed_position, 0);
        return 0;
    }

    if (Point_AreEqual(step[0], (uint32_t)unit->last_step_point) == 0) {
        unit->last_step_point = (int32_t)step[0];
        unit->last_update_counter = (int32_t)g_frameNumber;
    } else if (unit->action == 0 || unit->action == 3) {
        step[1] = (uint32_t)unit->held_mode;
    }
    ((struct ObjectHeader *)((struct ObjectHeader *)unit))->Object_SavePositionAndCell();
    unit->previous_stored_action = unit->held_mode;
    {
        int32_t old98 = unit->last_heading;
        unit->held_mode = unit->action;
        unit->last_heading = unit->heading;
        unit->previous_stored_direction = old98;
    }
    Object_SetPositionAndCell((struct ObjectHeader *)unit, (short *)(step));
    unit->direction = path->last_direction;
    return ((struct Weapon *)(unit->weapon))->Weapon_AdvanceReload();
}

/* 0x43caa0 */
void Trooper::ArmyItem_FreeActionState(void)
{
    struct Trooper * self_ = this;

    ((struct ObjectHeader *)((struct ObjectHeader *)self_))->Object_SavePositionAndCell();

    uint32_t arg = g_emptyPosition;
    Object_SetPositionAndCell((struct ObjectHeader *)self_, (short *)(&arg));

    ((struct ActionState *)(self_->action_state))->ActionState_Free();
    self_->action_state = NULL;
}

/* 0x43cae0 */
uint32_t Trooper::Trooper_FreeActionState(void)
{
    struct Trooper * arg_1 = this;
    struct ActionState *obj = arg_1->action_state;
    if (obj != NULL) {
        ((struct ActionState *)(obj))->ActionState_Free();
    }
    return 0;
}

/* 0x43caf0 */
uint32_t Trooper_FreeSearchBuffers(void)
{
    uint32_t *ptr = &g_cellListBuffer;
    if (*ptr) {
        lib_free((void *)*ptr);
    }
    *ptr = 0;
    return Grid_FreeLineStepBuffer();
}

/* 0x43cb20 */
struct Trooper * ObjUntyped::ArmyItem_FindTrooperById(void)
{
    uint32_t id = (uint32_t)this;
    int32_t army = (int32_t)OBJID_ARMY_PLUS1(id) - 1;
    if (g_armies[army].active != 0) {
        struct Army *a = Army_Get(army);
        int32_t item_idx = ((int32_t)(id & 0xffffU) - 1) >> 4;
        struct ArmyItem *item = &a->items_begin[item_idx];
        int32_t max_idx = item->last_trooper_index;
        for (int32_t i = 0; i <= max_idx; i++) {
            struct Trooper *unit = item->troopers[i];
            if (unit != NULL && (uint32_t)unit->object_id == id) {
                return unit;
            }
        }
    }
    return NULL;
}

static int32_t packed_cell_43cba0(uint32_t position)
{
    return ((int16_t)(position >> 16) >> 4) * g_mapCellWidth +
           ((int16_t)position >> 4);
}

/* 0x43cba0 */
uint32_t Trooper::Obj43b480_Update_43cba0(void)
{
    struct Trooper * unit = this;
    struct ArmyItem *initial_owner = unit->army_item;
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

    uint32_t restricted = owner_state == 4 && initial_owner->at_order_cell == 1
                              ? 1 : ((struct Trooper *)(unit))->Map_TestAnyOffsetCell();
    if (unit->hit_points <= 0)
        return restricted;

    struct Weapon *weapon = unit->weapon;
    int32_t weapon_kind = weapon->type;
    struct ObjectHeader *target = (struct ObjectHeader *)(unit->target);
    unit->target_object_id = target ? target->field_0x000 : 0;
    if (!target) {
        Trooper_SetCombatStep(unit, 0);
        Trooper_SetMode(unit, action, unit->direction);
        return ((struct ObjUntyped *)(&unit->path))->PathFollower_ReplaceTarget(unit->packed_position);
    }

    int32_t target_range = (int32_t)(((struct ObjUntyped *)(target))->Object_GetWeaponRange() + 15u) >> 4;
    int32_t weapon_range = ((struct ObjUntyped *)(weapon_kind))->Weapon_GetMinRange() >> 4;
    int32_t unit_range = (int32_t)(((struct ObjUntyped *)(unit))->Object_GetWeaponRange() + 15u) >> 4;
    int32_t distance = Map_ApproximateCellDistance(unit->cell, target->cell_index);
    int32_t shot = Weapon_CheckRangeAndLine(weapon, (struct ObjectHeader *)unit,
                                                       target->cell_index);

    struct ArmyItem *owner = unit->army_item;
    int32_t owner_cell = packed_cell_43cba0(owner->path_target_position);
    owner_state = owner->target_mode_at_cell;
    if (owner_state >= 4 && owner_state <= 7 && owner->at_order_cell == 1 &&
        Map_ApproximateCellDistance(owner_cell, unit->cell) > (int32_t)g_combatCellRange) {
        int32_t target_cell = packed_cell_43cba0(((struct ObjectHeader *)(target))->Object_GetFreePosition());
        if (Map_ApproximateCellDistance(target_cell, owner_cell) > (int32_t)g_combatCellRange && shot <= 0) {
            ((struct ObjUntyped *)(&unit->path))->PathFollower_ReplaceTarget(unit->packed_position);
            Trooper_SetModeAndPosition(unit, action, unit->packed_position, unit->direction);
            Trooper_SetCombatStep(unit, 5);
            return 0;
        }
    }

    if (unit->combat_step == 6) {
        uint32_t waypoint = PathFollower_SetTargetAndGetWaypoint(&unit->path, 0,
                                       unit->path.target_point,
                                       unit->packed_position, unit->direction);
        if ((uint16_t)waypoint != 0) {
            Trooper_SetModeAndPosition(unit, 0, waypoint, unit->direction);
            return 0;
        }
    }

    uint32_t moved = 0;
    if (distance < target_range + 5 && restricted == 0) {
        owner = unit->army_item;
        owner_state = owner->target_mode_at_cell;
        if (!(owner_state >= 4 && owner_state <= 7 && owner->at_order_cell == 1)) {
            uint32_t timer_or_cell = unit->move_wait_ticks;
            if (timer_or_cell > 0 && timer_or_cell < 250) {
                unit->move_wait_ticks = timer_or_cell - 1;
            } else if (unit->held_mode == 19) {
                unit->move_wait_ticks = 249;
            } else {
                if (timer_or_cell == 0) {
                    int32_t count = 0;
                    g_listedCellCount = 0;
                    for (int32_t i = 0; i <= initial_owner->last_trooper_index; ++i) {
                        struct Trooper *peer = initial_owner->troopers[i];
                        if (peer != unit) {
                            g_listedCellCount = ++count;
                            g_listedCells[count] = peer->move_wait_ticks < 250
                                ? (uint32_t)peer->cell : peer->move_wait_ticks;
                        }
                    }
                    ((struct ArmyItem *)(initial_owner))->Map_ListArmyItemCells();
                    timer_or_cell = ((struct Trooper *)(unit))->Map_TestCellsNearArmyItem();
                    unit->move_wait_ticks = timer_or_cell;
                }
                moved = Trooper_MoveToCellCenter(unit, timer_or_cell);
            }
        }
    }

    uint32_t cell = unit->cell;
    int32_t width = g_mapCellWidth;
    int32_t column = cell % (uint32_t)width;
    uint32_t near_edge = column < 16 || column >= width - 16 ||
                         column >= (int32_t)g_mapCellHeight - 16;
    if (moved != 0) {
        Trooper_SetCombatStep(unit, 1);
        return near_edge;
    }

    if (shot == 0 || shot == -1 || near_edge) {
        owner = unit->army_item;
        owner_state = owner->target_mode_at_cell;
        if (owner_state >= 4 && owner_state <= 7 && owner->at_order_cell == 1)
            return owner_state;
        unit->move_wait_ticks = 150;
        Trooper_UpdateWaypoint(unit, target);
        int32_t adjusted_distance = (int32_t)((uint32_t)distance + 5u);
        Trooper_SetCombatStep(unit, adjusted_distance > target_range ? 4 : 2);
        return adjusted_distance;
    }

    if (shot != -2) {
        Trooper_SetCombatStep(unit, 3);
        unit->path.arrived = 1;
        return Trooper_AimAndChooseFireMode(unit, target, distance,
                                                         weapon_range, unit_range, target_range);
    }

    owner = unit->army_item;
    owner_state = owner->target_mode_at_cell;
    if (owner_state >= 4 && owner_state <= 7 && owner->at_order_cell == 1)
        return owner_state;

    g_bestCombatCell = cell;
    g_combatSearchOriginCell = cell;
    g_combatThreatCell = target->cell_index;
    g_bestCombatCellDistance = Map_ApproximateCellDistance(cell, g_combatThreatCell);
    g_bestCombatCellScore = 0;
    Map_CollectCellsInRings(unit, g_combatSearchOriginCell, 3, &ObjUntyped::Map_ScoreCombatCell);
    uint32_t position = ((struct ObjUntyped *)(g_bestCombatCell))->Grid_GetCellCenter();
    uint32_t waypoint = PathFollower_SetTargetAndGetWaypoint(&unit->path, 0, position,
                                   unit->packed_position, unit->direction);
    action = (uint16_t)waypoint == 0 ? unit->mode : 0;
    Trooper_SetCombatStep(unit, 6);
    Trooper_SetModeAndPosition(unit, action, waypoint, unit->direction);
    return 0;
}

/* 0x43d0d0 */
uint32_t AM_FASTCALL Trooper_AimAndChooseFireMode(struct Trooper *unit, struct ObjectHeader *target, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6)
{
    int32_t state = 6;
    switch (unit->army_item->target_mode_at_cell) {
    case 4:
    case 6:
        unit->fire_action = 0xb;
        break;
    case 5:
        unit->fire_action = 0xd;
        break;
    case 7:
        unit->fire_action = 0xc;
        break;
    default:
        if (arg3 <= arg6 && arg3 > ((int32_t)((uint32_t)arg4 + (uint32_t)arg5) >> 1)) {
            state = 5;
            unit->fire_action = 0xc;
        }
        break;
    }

    uint32_t centre = ((struct ObjectHeader *)(target))->Object_GetSpriteCenter();
    int16_t target_point[2] = {(int16_t)centre, (int16_t)(centre >> 16)};
    uint32_t from = ((struct Trooper *)(unit))->Trooper_GetFramePosition();
    if (Math_ApproximatePointDistance(unit->position, target_point) < 8)
        from = unit->packed_position;
    int16_t source_point[2] = {(int16_t)from, (int16_t)(from >> 16)};
    int32_t heading = (int16_t)Math_GetPointAngle(source_point, target_point);
    if (heading == -1)
        heading = unit->direction;
    unit->aim_override_active = 1;
    unit->aim_heading = heading;

    if (state == 6) {
        if (unit->burst_shots_left == 0) {
            struct ArmyItem *owner = unit->army_item;
            uint32_t owner_state = owner->target_mode_at_cell;
            if (owner_state < 4 || owner_state > 7 || owner->at_order_cell != 1) {
                unit->burst_shots_left = (int32_t)lib_rand() % 3 + 2;
                uint32_t unit_type = ((uint32_t)unit->object_id >> 16) & 0x3f;
                int32_t selector = 0xb;
                if (unit_type == 2 || unit_type == 3)
                    selector += (int32_t)lib_rand() % 2;
                else if (unit_type != 6)
                    selector += (int32_t)lib_rand() % 3;
                unit->fire_action = selector;
            }
        }

        int32_t selector = unit->fire_action;
        if (ActionState_GetSequenceActionFromSecondArgument(6, unit->action_state) != selector)
            state = selector;
        uint32_t point = ((struct ObjectHeader *)(target))->Object_GetFreePosition();
        ((struct ObjUntyped *)(&unit->path))->PathFollower_ReplaceTarget(point);
    }
    return Trooper_SetMode(unit, state, heading);
}

/* 0x43d2b0 */
uint32_t AM_FASTCALL Trooper_MoveToCellCenter(struct Trooper *unit, uint32_t cell)
{
    uint32_t target = ((struct ObjUntyped *)(cell))->Grid_GetCellCenter();
    uint32_t waypoint = PathFollower_SetTargetAndGetWaypoint(&unit->path, 0, target, unit->packed_position,
                                  unit->direction);
    uint32_t state = ((struct Trooper *)(unit))->Trooper_ChooseCellMode(target);
    if ((uint16_t)waypoint == 0) {
        unit->move_wait_ticks = 1;
        return 0;
    }

    Trooper_SetModeAndPosition(unit, state, waypoint, unit->direction);
    return 1;
}

/* 0x43d310 */
void AM_FASTCALL Trooper_UpdateWaypoint(struct Trooper *arg_1, struct ObjectHeader *arg_2)
{
    uint32_t local_pos;
    uint32_t next_pt;

    if ((uint32_t)arg_1->path_retry_object_id == arg_2->field_0x000 &&
        (uint32_t)arg_1->path_retry_deadline > g_game->last_tick_ms) {
        Trooper_SetMode(arg_1, arg_1->mode, (uint32_t)(int32_t)(int16_t)arg_1->direction_word);
        return;
    }

    ActionState_GetSequenceActionFromSecondArgument(arg_1->mode, arg_1->action_state);
    local_pos = ((struct ObjectHeader *)(arg_2))->Object_GetFreePosition();
    if ((uint16_t)arg_1->waypoint == 0U ||
        Math_ApproximatePointDistance(&local_pos, &arg_1->waypoint) > 63) {
        arg_1->waypoint = local_pos;
    }

    next_pt = PathFollower_SetTargetAndGetWaypoint(
        &arg_1->path,
        0U,
        arg_1->waypoint,
        arg_1->packed_position,
        (uint32_t)(int32_t)(int16_t)arg_1->direction_word);

    if ((uint16_t)next_pt == 0U) {
        arg_1->path_retry_object_id = (int32_t)arg_2->field_0x000;
        arg_1->path_retry_deadline = (int32_t)(g_game->last_tick_ms + 0x5dcU);
        Trooper_SetMode(arg_1, arg_1->mode, (uint32_t)(int32_t)(int16_t)arg_1->direction_word);
        return;
    }

    Trooper_SetModeAndPosition(
        arg_1,
        (int32_t)((struct Trooper *)(arg_1))->Trooper_ChooseCellMode(local_pos),
        (int32_t)next_pt,
        (uint32_t)(int32_t)(int16_t)arg_1->direction_word);
}

/* 0x43d410 */
int32_t Trooper::Map_TestCellsNearArmyItem(void)
{
    struct Trooper * unit = this;
    int32_t cell = Map_CollectCellsInRings(unit, unit->cell, 10, &ObjUntyped::Map_TestCellAgainstListedCells);
    return cell != 0 ? cell : unit->cell;
}

/* 0x43d430 */
uint32_t ObjUntyped::Map_TestCellAgainstListedCells(void)
{
    uint32_t cell = (uint32_t)this;
    for (const uint32_t *entry = g_listedCells + 1;
         entry - g_listedCells <= g_listedCellCount; ++entry) {
        if (Map_ApproximateCellDistance(*entry, cell) < 5)
            return 0;
    }
    return ((struct ObjUntyped *)(cell))->Map_IsCellBlocked() != 0 ? g_cellListSource : 0;
}

/* 0x43d480 */
uint32_t AM_FASTCALL Trooper_SetCombatStep(struct Trooper *arg_1, uint32_t arg_2)
{
    arg_1->combat_step = arg_2;
    return 0;
}

/* 0x43d490 */
void ArmyItem::Map_ListArmyItemCells(void)
{
    struct ArmyItem * self_ = this;
    struct ArmyItem *item = (struct ArmyItem *)(uintptr_t)self_->target_address;

    if (((item->object_id >> 0x16) & 0xf) == 2) {
        if (item->last_trooper_index >= 0) {
            int32_t i = 0;
            struct Trooper *slot = item->troopers[0];
            do {
                g_listedCellCount = g_listedCellCount + 1;
                g_listedCells[g_listedCellCount] = slot->cell;
                i += 1;
                if (i <= item->last_trooper_index) {
                    slot = item->troopers[i];
                }
            } while (i <= item->last_trooper_index);
        }
        return;
    }

    g_listedCellCount = g_listedCellCount + 1;
    g_listedCells[g_listedCellCount] = item->cell;
}

/* 0x43d510 */
uint32_t ObjUntyped::Map_ScoreCombatCell(void)
{
    uint32_t arg_1 = (uint32_t)this;
    uint32_t v1;
    v1 = ((struct ObjUntyped *)(arg_1))->Map_IsCellBlocked();
    if (v1 != 0) {
        goto	L_done;
    }
    int32_t v2;
    v2 = Map_ApproximateCellDistance(arg_1, g_combatThreatCell);
    int32_t v3;
    v3 = g_bestCombatCellDistance;
    if (v2 <= v3) {
        goto	L_done;
    }
    int32_t v4;
    v4 = Map_ApproximateCellDistance(arg_1, g_combatSearchOriginCell);
    int32_t v5;
    v5 = (v2 + 1) * 100 - v4;
    if (v5 > g_bestCombatCellScore) {
        g_bestCombatCellScore = v5;
        g_bestCombatCellDistance = v2;
        g_bestCombatCell = arg_1;
    }
L_done:
    return 0;
}

/* 0x43d570 */
uint32_t AM_FASTCALL Trooper_CreateWeapon(struct Trooper *arg_1, uint32_t arg_2)
{

    uint32_t edx = arg_2;
    uint32_t eax = ((struct ObjUntyped *)(edx))->a_5042c4_Get_427f80();
    struct Weapon *ecx = Weapon_Init(&arg_1->weapon_object, eax, 0xf230);
    arg_1->weapon = ecx;
    return (uint32_t)Sprite_SetCurrentImage((int)(ecx), (unsigned int)(arg_1));
}

/* 0x43d5a0 */
void Trooper::Trooper_Remove(void)
{
    struct Trooper * arg_1 = this;
    struct ArmyItem *item;
    struct ActionState *sub;
    int32_t i;

    item = arg_1->army_item;
    arg_1->move_wait_ticks = 0;
    if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1(arg_1->object_id) - 1))->Army_IsLocallyControlled() != 0U) {
        ((struct ObjUntyped *)(arg_1))->Net_QueueTrooperRemoval();
    }
    sub = arg_1->action_state;
    if (arg_1->action >= 0x0f && arg_1->action <= 0x11 &&
        ActionState_HasCompletedSequence(arg_1->action, sub) != 0U) {
        ((struct ObjUntyped *)((int32_t)(intptr_t)sub->sprite))->RemainsPool_CopySprite();
    } else {
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)sub))->Effect_SpawnDebrisBurst();
    }
    ((struct Trooper *)(arg_1))->Trooper_FreeActionState();

    for (i = 0; i <= item->last_trooper_index; i++) {
        if (item->troopers[i] == arg_1) {
            lib_free(arg_1);
            item->troopers[i] = NULL;
            if (i == item->last_trooper_index) {
                break;
            }
            item->troopers[i] = item->troopers[item->last_trooper_index];
        }
    }
    item->last_trooper_index--;
    item->trooper_count--;
    item->lead_trooper_index = 0U;
}

/* 0x43d680 */
void AM_FASTCALL Trooper_ChooseModeAndHoldPosition(struct Trooper *unit, const int16_t *dir)
{

    if (unit->hit_points <= 0) {
        return;
    }

    struct ArmyItem *item = unit->army_item;
    struct ActionState *saved_obj = unit->action_state;
    int32_t ebp;

    if (*dir == 0) {
        ebp = (int32_t)unit->direction;
    } else {
        uint32_t r = Math_GetPointAngle(unit->position, dir);
        ebp = (int32_t)(int16_t)(uint16_t)r;
        if (ebp == -1) {
            ebp = (int32_t)unit->direction;
        }
    }

    ((struct ObjUntyped *)(&unit->path))->PathFollower_ReplaceTarget(unit->packed_position);

    int32_t edi = 0xc;

    if (item->target_mode_at_cell == 0 && item->at_order_cell == 1) {
        edi = 0xc;
    } else if (item->target_mode_at_cell == 7 && item->at_order_cell == 1) {
        edi = 0xc;
    } else if (item->target_mode_at_cell == 6 && item->at_order_cell == 1) {
        edi = 0xb;
    } else if (item->target_mode_at_cell == 5 && item->at_order_cell == 1) {
        edi = 0xd;
    } else if (unit->army_item->target_address != 0) {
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
            if (((struct Trooper *)(unit))->Map_TestAnyOffsetCell() != 0) {
                edi = 0xd;
            }
            break;
        }
    }

    Trooper_SetMode(unit, (uint32_t)edi, (uint32_t)ebp);

    uint32_t ret = ActionState_ProjectPosition(0xc, 0xc, (uint32_t)(int32_t)unit->direction, 1, saved_obj);
    unit->destination = (int32_t)ret;
}

/* 0x43d7a0 */
uint32_t Trooper::Trooper_ChooseCellMode(uint32_t arg_2)
{
    struct Trooper * arg_1 = this;
    struct ArmyItem *unit;
    int16_t tx;
    int16_t ty;
    int32_t dx;
    int32_t dy;
    int32_t cell;

    unit = arg_1->army_item;
    tx = (int16_t)(arg_2 & 0xffff);
    ty = (int16_t)(arg_2 >> 16);

    dx = (int32_t)tx - (int32_t)arg_1->position[0];
    if (dx < 0)
        dx = -dx;
    dy = (int32_t)ty - (int32_t)arg_1->position[1];
    if (dy < 0)
        dy = -dy;

    if (tx == 0) {
        if ((uintptr_t)unit->sprite == 1) {
            if (unit->target_mode_at_cell == 6)
                return 0xb;
            if (unit->target_mode_at_cell == 5)
                return 0xd;
        }
        return 0xc;
    }

    cell = (int32_t)(int16_t)(ty >> 4) * (int32_t)(uint16_t)g_mapCellWidth + (int32_t)(int16_t)(tx >> 4);
    if (cell == arg_1->cell)
        return (arg_1->held_mode == 0x13) ? 0xc : 0x13;

    if (dx < 8 && dy < 8)
        return 3;
    if (dx < 0x32 && dy < 0x32)
        return 1;

    if ((uintptr_t)unit->sprite == 1 && unit->target_mode_at_cell == 3 &&
        unit->deployment_state != 5 && unit->order_target_address == 0)
        return 1;

    return (unit->idle_order == 0) ? 1 : 0;
}

/* 0x43d900 */
void Trooper::Trooper_FollowWaypoint(uint32_t target)
{
    struct Trooper * unit = this;
    if (unit->hit_points <= 0)
        return;

    struct ArmyItem *owner = unit->army_item;
    uint32_t waypoint = PathFollower_SetTargetAndGetWaypoint(&unit->path, 0x40, target, unit->packed_position,
                                  unit->direction);
    uint32_t state = ((struct Trooper *)(unit))->Trooper_ChooseCellMode(owner->path_target_position);
    Trooper_SetModeAndPosition(unit, state, waypoint, unit->direction);
}

/* 0x43d960 */
void AM_FASTCALL Trooper_UpdateFollowTarget(struct Trooper *obj, uint32_t arg_2)
{

    struct Trooper *other;
    uint32_t next;
    uint32_t target;
    int follow;

    if (obj->hit_points <= 0)
        return;

    next = g_emptyPosition;
    follow = 0;
    other = obj->army_item->troopers[obj->army_item->lead_trooper_index];

    if ((Point_AreEqual(obj->waypoint, other->path.target_point) &&
         (uint16_t)obj->path.target_point != 0) ||
        (Map_ApproximateCellDistance(obj->cell, other->cell) > 8 && other->held_mode == 0))
        follow = 1;

    if (follow)
        next = PathFollower_SetTargetAndGetWaypoint(&obj->path, 0x40, obj->path.target_point,
                         obj->packed_position, obj->direction);

    if ((uint16_t)next == 0) {
        if ((obj->army_item->target_mode_at_cell == 4 || obj->army_item->target_mode_at_cell == 7 ||
             obj->army_item->target_mode_at_cell == 6 || obj->army_item->target_mode_at_cell == 5) &&
            (uintptr_t)obj->army_item->sprite == 1)
            target = obj->packed_position;
        else
            target = ((struct Trooper *)(obj))->Trooper_GetFollowOffsetPosition();

        obj->waypoint = other->path.target_point;
        obj->follow_target_cell = ((int16_t)(target >> 16) >> 4) * (int32_t)g_mapCellWidth +
                           ((int16_t)target >> 4);
        next = PathFollower_SetTargetAndGetWaypoint(&obj->path, 0x40, target,
                         obj->packed_position, obj->direction);
    }

    Trooper_SetModeAndPosition(obj, ((struct Trooper *)(obj))->Trooper_ChooseCellMode(next), next, arg_2);
}

/* 0x43daa0 */
uint32_t Trooper::Trooper_GetFollowOffsetPosition(void)
{
    struct Trooper * unit = this;
    struct ArmyItem *item;
    struct Trooper *target_obj;
    uint32_t target;
    uint16_t x;
    uint16_t y;
    int32_t slot;
    int32_t cell;
    struct Sarge *army_obj;

    item = unit->army_item;
    target_obj = item->troopers[item->lead_trooper_index];
    target = (uint32_t)target_obj->path.target_point;
    x = (uint16_t)target;
    y = (uint16_t)(target >> 16);

    slot = (int32_t)(((uint32_t)unit->object_id - 1U) & 7U) - 1;
    if (target_obj->cell == 0 || (int16_t)x < 100 || (int16_t)y < 100)
        return (uint32_t)unit->packed_position;

    if (slot < 0)
        slot = 0;
    if (slot >= 4)
        slot = 3;

    x = (uint16_t)(x + ((const uint16_t *)g_followOffsetXTable)[slot * 3]);
    y = (uint16_t)(y + ((const uint16_t *)g_followOffsetYTable)[slot * 3]);
    cell = (int32_t)(int16_t)(y >> 4) * (int32_t)(uint16_t)g_mapCellWidth +
           (int32_t)(int16_t)(x >> 4);

    army_obj = ((struct ObjUntyped *)((int32_t)(((uint32_t)unit->object_id >> 26) & 7U) - 1))->Army_GetSarge();
    if (army_obj != NULL && army_obj->cell == cell)
        return Trooper_FindOffsetPosition(unit, cell);

    if (((struct ObjUntyped *)(cell))->Map_IsCellBlocked() != 0 || ((struct ObjUntyped *)((uint32_t)cell))->Grid_IsCellInEdgeMargin() != 0)
        return Trooper_FindOffsetPosition(unit, cell);

    return ((uint32_t)y << 16) | (uint32_t)x;
}

/* 0x43dba0 */
uint32_t AM_FASTCALL Trooper_FindOffsetPosition(struct Trooper *unit, int32_t arg_2)
{
    uint32_t best_pos;
    struct ArmyItem *item;
    struct Trooper *prev;
    int32_t max_idx;
    int32_t i;
    int32_t dir;
    uint32_t prev_pos;
    const int16_t (*offsets)[2];

    best_pos = g_emptyPosition;
    item = unit->army_item;
    prev = NULL;
    max_idx = item->last_trooper_index;

    for (i = 0; i <= max_idx; i++) {
        struct Trooper *cur = item->troopers[i];
        if (cur == unit) {
            break;
        }
        prev = cur;
    }

    if (prev == NULL) {
        return unit->packed_position;
    }

    dir = ((int32_t)prev->direction >> 5) + 4;
    if (dir > 7) {
        dir -= 8;
    }

    prev_pos = (uint32_t)prev->destination;
    offsets = (const int16_t (*)[2])g_neighborPointOffsets;

    for (i = dir - 1; i <= dir + 1; i++) {
        uint16_t cand_y = (uint16_t)((uint16_t)(prev_pos >> 16) + (uint16_t)offsets[i + 8][1]);
        uint16_t cand_x = (uint16_t)((uint16_t)(prev_pos & 0xffffu) + (uint16_t)offsets[i + 8][0]);
        int32_t cell = ((int32_t)(int16_t)cand_y >> 4) * (int32_t)(uint32_t)g_mapCellWidth +
                       ((int32_t)(int16_t)cand_x >> 4);
        if (((struct ObjUntyped *)(cell))->Map_IsCellBlocked() == 0u &&
            ((struct ObjUntyped *)((uint32_t)cell))->Grid_IsCellInEdgeMargin() == 0u &&
            cell != arg_2 &&
            Map_ApproximateCellDistance((uint32_t)unit->cell, (uint32_t)cell) < 0xf4240) {
            best_pos = ((uint32_t)cand_y << 16) | (uint32_t)cand_x;
        }
    }

    if ((uint16_t)best_pos != 0u) {
        return best_pos;
    }
    return prev_pos;
}

/* 0x43dcc0 */
uint32_t AM_STDCALL Point_GetCellCornerTowardPoint(uint32_t arg_1, uint32_t arg_2)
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

    x2 = (int16_t)(arg_2 & 0xffffU);
    if (x2 == 0) {
        return g_emptyPosition;
    }
    x1 = (int16_t)(arg_1 & 0xffffU);
    y1 = (int16_t)(arg_1 >> 16);
    y2 = (int16_t)(arg_2 >> 16);
    width = (uint32_t)g_mapCellWidth;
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
void AM_FASTCALL Trooper_SetModeAndPosition(struct Trooper *arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
    struct ArmyItem *item;
    struct ActionState *sub;
    uint32_t local_from;
    uint32_t local_to;
    int32_t action;
    uint32_t facing;
    uint32_t dest_pos;
    int32_t cell;

    item = arg_1->army_item;
    sub = arg_1->action_state;
    local_to = arg_3;
    if ((int16_t)(local_to & 0xffffU) == 0) {
        local_to = arg_1->packed_position;
    }
    local_from = arg_1->packed_position;
    action = arg_2;
    if ((int16_t)(local_to & 0xffffU) == 0) {
        action = 0x0c;
    }

    if (action == 0x13 || action == 0x0c || action == 0x0b || action == 0x0d) {
        facing = arg_4;
        dest_pos = ActionState_ProjectPosition(action, arg_1->fire_action, facing, 0, sub);
        if ((item->target_mode_at_cell == 0U && item->at_order_cell == 1U) ||
            (item->target_mode_at_cell == 7U && item->at_order_cell == 1U)) {
            action = 0x0c;
        } else if (item->target_mode_at_cell == 6U && item->at_order_cell == 1U) {
            action = 0x0b;
        } else if (item->target_mode_at_cell == 5U && item->at_order_cell == 1U) {
            action = 0x0d;
        } else if (item->target_address != 0U) {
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
                if (((struct Trooper *)(arg_1))->Map_TestAnyOffsetCell() != 0U) {
                    action = 0x0d;
                }
                break;
            }
        }
    } else {
        int32_t dir = (int32_t)(int16_t)Math_GetPointAngle((const int16_t *)&local_from,
                                                                     (const int16_t *)&local_to);
        if (dir == -1) {
            dir = (int32_t)arg_1->direction;
        }
        facing = ((struct ObjUntyped *)((uint32_t)dir))->Point_AlignIfDistant(local_from, local_to);
        dest_pos = ActionState_ProjectPosition(action, arg_1->fire_action, facing, 1, sub);
        cell = (int32_t)(int16_t)((int16_t)(dest_pos >> 16) >> 4) *
               (int32_t)(uint32_t)g_mapCellWidth +
               (int32_t)(int16_t)((int16_t)(dest_pos & 0xffffU) >> 4);
        if (((struct ObjUntyped *)(cell))->Map_IsCellBlocked() == 0U) {
            dest_pos = ActionState_ProjectPosition(action, arg_1->fire_action, facing, 0, sub);
        }
    }

    Trooper_SetMode(arg_1, action, facing);
    arg_1->destination = (int32_t)dest_pos;
    cell = (int32_t)(int16_t)(arg_1->y >> 4) *
           (int32_t)(uint32_t)g_mapCellWidth +
           (int32_t)(int16_t)(arg_1->x >> 4);
    if (((struct ObjUntyped *)(cell))->Map_IsCellBlocked() != 0U) {
        Trooper_SetHeadingAndDestination(arg_1, (uint32_t)action,
                                               (uint32_t)arg_1->path.target_point,
                                               (const int16_t *)&local_from);
    }
}

/* 0x43dfd0 */
uint32_t AM_FASTCALL Trooper_SetHeadingAndDestination(struct Trooper *unit, uint32_t unused_edx, uint32_t target, const int16_t *origin)
{
    (void)unused_edx;
    uint32_t waypoint = PathFollower_SetTargetAndGetWaypoint(&unit->path, unit->path.flags,
                                  target, unit->packed_position, unit->direction);
    uint32_t corrected = Point_GetCellCornerTowardPoint(unit->packed_position, waypoint);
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
        heading = (int16_t)Math_GetPointAngle(origin, point);
        if (at_current && heading == -1) {
            state = 0x13;
            heading = unit->direction;
        }
    }

    uint32_t next = ActionState_ProjectPosition(state, unit->fire_action, heading, 0, (struct ActionState *)((intptr_t)unit->action_state));
    int32_t cell = ((int16_t)(next >> 16) >> 4) * g_mapCellWidth + ((int16_t)next >> 4);
    if (((struct ObjUntyped *)(cell))->Map_IsCellBlocked() != 0) {
        state = 0x13;
        heading = unit->direction;
    }

    Trooper_SetMode(unit, state, heading);
    uint32_t result = ActionState_ProjectPosition(unit->action, unit->fire_action, heading, 1,
                               (struct ActionState *)((intptr_t)unit->action_state));
    unit->destination = result;
    return result;
}

/* 0x43e0f0 */
uint32_t AM_FASTCALL Obj_SetWrapped256Field74(int32_t item, int32_t value)
{
    int32_t wrapped_value = value;
    if (wrapped_value < 0) {
        wrapped_value += 0x100;
    }
    if (wrapped_value > 0xff) {
        wrapped_value -= 0x100;
    }
    ((struct ArmyItem *)item)->order_type = wrapped_value;
    return 0;
}

/* 0x43e110 */
uint32_t AM_FASTCALL Trooper_SetMode(struct Trooper *unit, int32_t value, uint32_t arg)
{
    uint32_t k;
    k = (uint32_t)unit->held_mode;
    if ((k == 15 || k == 20 || k == 16 || k == 17) && (uint32_t)value != k)
        return k;
    k = (uint32_t)unit->action;
    if ((k == 15 || k == 20 || k == 16 || k == 17) && (uint32_t)value != k)
        return k;
    unit->action = value;
    return Obj_SetWrapped256Field74((int32_t)unit, (int32_t)arg);
}

/* 0x43e160 */
uint32_t Trooper::Map_TestAnyOffsetCell(void)
{
    struct Trooper * arg_1 = this;
    const int16_t (*offsets)[2] = (const int16_t (*)[2])g_neighborPointOffsets;
    int32_t i;

    for (i = 0; i < 8; i++) {
        int16_t y = (int16_t)(offsets[i][1] + arg_1->position[1]);
        int16_t x = (int16_t)(offsets[i][0] + arg_1->position[0]);
        int32_t cell = (int32_t)(int16_t)(y >> 4) * (int32_t)(uint32_t)g_mapCellWidth +
                       (int32_t)(int16_t)(x >> 4);
        if (((struct ObjUntyped *)(cell))->Map_IsCellBlocked() != 0U) {
            return 1U;
        }
    }
    return 0U;
}

/* 0x43e1c0 */
uint32_t AM_FASTCALL Trooper_TestFireAction(struct Trooper *self_, uint16_t arg_2)
{
    uint32_t loc_0 = ((uint32_t)(uintptr_t)self_ & 0xffff0000u) | arg_2;
    int32_t table_entry = ((struct ObjUntyped *)(self_->action_state))->ActionState_GetSequenceAction();
    return fn_43a270_edx((uint32_t)table_entry, loc_0);
}

/* 0x43e1e0 */
void Trooper::Sprite_RemapOverlay(void)
{
    struct Trooper * unit = this;
    const struct Sprite *sprite;
    const struct Image *overlay;
    RECT bounds, clipped;
    uint32_t x, y;

    if (unit->action_state == NULL || unit->army_item->alert == 1)
        return;

    sprite = unit->action_state->sprite;
    if (sprite->current_image == NULL || sprite->x == 0 ||
        sprite->y == 0)
        return;

    overlay = g_stripeMaskImages[1];
    bounds.left = (uint32_t)sprite->x - (overlay->source_rect.right >> 1);
    bounds.top = (uint32_t)sprite->current_image->height -
                 sprite->current_image->pivot_y + sprite->y;
    bounds.right = (uint32_t)bounds.left + overlay->source_rect.right;
    bounds.bottom = (uint32_t)bounds.top + overlay->source_rect.bottom;
    if (Rect_Intersect(g_viewportBoundsAddress, &bounds, &clipped) == 0)
        return;

    x = (uint32_t)clipped.left - g_viewportLeft;
    y = (uint32_t)clipped.top - g_viewportTop;
    clipped.left = (uint32_t)clipped.left - bounds.left;
    clipped.top = (uint32_t)clipped.top - bounds.top;
    clipped.right = (uint32_t)clipped.right - bounds.left;
    clipped.bottom = (uint32_t)clipped.bottom - bounds.top;
    Surface_RemapBackMask(x, y, (const uint8_t *)(uintptr_t)g_stripeMaskImages[1]->shadow_runs,
              (struct Sprite *)&clipped, g_overlayRemapTable);
}
