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

#include "hybrid/058_map_4.h"

/* 0x42ff50 */
uint32_t AM_STDCALL Map_ApproxDistanceBetweenPoints(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x42ff50);

    int16_t high_1 = (int16_t)(arg_1 >> 16);
    int16_t low_1 = (int16_t)arg_1;
    int16_t high_2 = (int16_t)(arg_2 >> 16);
    int16_t low_2 = (int16_t)arg_2;
    int32_t coord_1;
    int32_t coord_2;

    high_1 = (int16_t)(high_1 >> 4);
    low_1 = (int16_t)(low_1 >> 4);
    high_2 = (int16_t)(high_2 >> 4);
    low_2 = (int16_t)(low_2 >> 4);

    coord_1 = (int32_t)high_1 * (int32_t)g_4e368c + (int32_t)low_1;
    coord_2 = (int32_t)high_2 * (int32_t)g_4e368c + (int32_t)low_2;

    return (uint32_t)Map_ApproxDistanceCells((uint32_t)coord_1, (uint32_t)coord_2);
}

/* 0x42ffa0 */
uint32_t AM_STDCALL Point_SnapToCellCenter(uint32_t arg_1)
{
    AM_TRACE(0x42ffa0);
    uint16_t low = (uint16_t)((arg_1 & 0xfff0u) + 8u);
    uint16_t high = (uint16_t)(((arg_1 >> 16) & 0xfff0u) + 8u);
    return ((uint32_t)high << 16) | (uint32_t)low;
}

/* 0x42ffd0 */
uint32_t ObjUntyped::Grid_CellIndexToCenterXY(void)
{
    uint32_t tile_idx = (uint32_t)this;
    AM_TRACE(0x42ffd0);
    uint32_t width = (uint32_t)g_4e368c;
    uint16_t x = (uint16_t)(((tile_idx % width) << 4) + 8);
    uint16_t y = (uint16_t)(((tile_idx / width) << 4) + 8);
    return ((uint32_t)y << 16) | (uint32_t)x;
}

/* 0x430010 */
uint32_t ObjUntyped::Map_CellIndexIfTable608434Bit8Set_430010(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x430010);
    uint32_t esi = arg_1;
    uint32_t eax = ((struct ObjUntyped *)(esi))->Map_IsCellAtLeast0fOrVehicleBlocked();
    if (eax != 0) {
        return 0;
    }
    eax = g_cellDirectionBits;
    uint8_t al = *(uint8_t *)(esi + eax);
    al = al & 0x8;
    eax = (al != 0) ? 0xffffffffu : 0;
    eax = eax & esi;
    return eax;
}

/* 0x430040 */
uint32_t ObjUntyped::Obj_AllocField0xe0Rec1e4AndInit_430040(void)
{
    void * self_ = (void *)this;
    AM_TRACE(0x430040);

    uint32_t *malloc_result = (uint32_t *)lib_malloc(0x1e4);
    uint32_t *this_u32 = (uint32_t *)self_;

    this_u32[0x38] = (uint32_t)malloc_result;

    ((uint32_t *)malloc_result)[0x70] = (uint32_t)self_;

    ((uint32_t *)malloc_result)[0x71] = 0;

    ((uint32_t *)malloc_result)[0x76] = 0;

    uint32_t esi_val = this_u32[0];

    uint32_t ecx = (esi_val >> 16) & 0x3f;
    ecx--;
    if (ecx == 2) {
        ecx = 0x400;
    } else if (ecx == 3) {
        ecx = 0x800;
    } else {
        ecx = 4 - ecx;
        ecx = (ecx == 0) ? 0 : 0x200;
    }

    ((uint32_t *)malloc_result)[0x6d] = esi_val;

    Obj4377c0_ResetOrGetWaypoint_4377c0((struct PathFollower *)(malloc_result), ecx | 0x40, g_4e3aa4, g_4e3aa4, 0);

    return (uint32_t)malloc_result;
}

/* 0x4300c0 */
uint32_t Vehicle::Obj416430_AimTrace_4300c0(void)
{
    struct Vehicle * self = this;
    AM_TRACE(0x4300c0);

    if (g_cheatParalysis != 0) {
        uint32_t type_minus_one = ((self->packed_type_flags >> 0x1a) & 7U) - 1U;
        if (type_minus_one != 0)
            return type_minus_one;
    }

    if (self->collision_mode == 0 && self->field_0x0e4 != 0) {
        self->collision_mode = 1;
        self->aim_mode_without_target_point = 2;
        self->aim_mode_with_target_point = 2;
    }

    if (self->collision_mode != 0) {
        const volatile struct TargetNode *flags = self->target_node;
        if ((flags->flags_bitmask & 0x08000000U) == 0) {
            Obj_SetOrClearFlagBitsField8((struct TargetNode *)self->target_node, 0x08000000U, 0);
        }
    }

    ((struct Vehicle *)(self))->Obj_TargetAimTrace_4309c0();
    return ((struct ObjUntyped *)((int32_t)(intptr_t)self))->Obj416430_FollowPath_430140();
}

#define CELL(p) ((int32_t)(int16_t)((int16_t)((p) >> 16) >> 4) * g_4e368c + (int16_t)((int16_t)(p) >> 4))
#define CELL_WORDS(lo, hi) ((int32_t)(int16_t)((hi) >> 4) * g_4e368c + (int16_t)((lo) >> 4))

/* 0x430140 */
uint32_t ObjUntyped::Obj416430_FollowPath_430140(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x430140);
    struct Vehicle *self = (struct Vehicle *)arg_1;
    struct VehiclePathState *router = self->vehicle_router;
    uint32_t pos = self->packed_point;
    int32_t health = (int32_t)((struct ObjUntyped *)(arg_1))->Obj416430_GetRequestedSpeed_427d30();
    int32_t maxhp = (int32_t)((struct Vehicle *)(self))->Obj416430_GetField0xbe_427d40();
    int32_t manual = (int8_t)(uint8_t)router->base.arrived;
    uint32_t orig_target = 0, target, ret;
    struct ObjHead *obj = NULL;
    int32_t moved = 0;
    int32_t dist;
    uint32_t steer, flags;
    uint32_t path;
    int32_t cell;

    if (self->retry_deadline != 0 && self->retry_deadline < g_game->last_tick_ms) {
        self->retry_deadline = 0;
        return ((struct Vehicle *)(self))->Obj_SetField0x100Minus2DispatchEvent_430970();
    }
    orig_target = self->target_point;
    target = orig_target;
    if (((struct ObjUntyped *)(arg_1))->Obj_IsDistanceWithinSlotMax_430700() != 0) {
        obj = (struct ObjHead *)((struct TargetNode *)(uintptr_t)((struct ObjUntyped *)(arg_1))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull_423560())->field_0x00c;
        if (self->aim_mode_with_target_point == 3) {
            target = Point_SnapToCellCenter(obj->field_0x004);
            if ((((int32_t)obj->field_0x000 >> 22) & 0xf) - 1 == 2) {
                int16_t p1[2];
                uint32_t p2;
                p2 = (uint32_t)((struct ObjHead *)(obj))->ObjHead_449d10();
                Obj_GetPointFromTableEntryPlusPos(self, p1);
                Math_ApproxDistanceShortPoints(p1, &p2);
                {
                    int32_t d1 = Math_ApproxDistanceShortPoints(&p2, &self->packed_point);
                    int32_t d2 = Math_ApproxDistanceShortPoints(p1, &self->packed_point);
                    if (d1 < d2) {
                        target = Map_FindCell_4308c0((int32_t)self, (int32_t)obj);
                        moved = 1;
                    }
                }
            }
        }
    }

    if ((uint16_t)target == 0) {
        if (self->collision_mode != 0 && health != 0) {
            return Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51_4306b0(self);
        }
        return 0;
    }

    if (obj != NULL && (((int32_t)obj->field_0x000 >> 22) & 0xf) - 1 == 2) {
        if ((int32_t)Map_ApproxDistanceCells(obj->field_0x00c, self->cell) < 8 && moved == 0) {
            if (self->collision_mode != 0 && health != 0) {
                return Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51_4306b0(self);
            }
            return 0;
        }
    }

    cell = CELL(target);
    if (((struct ObjUntyped *)(cell))->Map_CellIndexIfTable608434Bit8Set_430010() == 0) {
        uint32_t r;
        g_610190 = (uint32_t)self;
        r = ((struct ObjUntyped *)(Map_FindFirstCellInExpandingSquareRings((uint32_t)self, cell, 10, &ObjUntyped::Map_CellIndexIfTable608434Bit8Set_430010)))->Grid_CellIndexToCenterXY();
        if (Point16_AreEqual(target, orig_target) != 0) {
            self->target_point = r;
        }
        target = r;
    }

    if ((uint8_t)router->base.arrived == 0 && moved == 0) {
        if (Math_ApproxDistanceShortPoints(router, &target) <= 0x80) {
            target = router->base.target;
        }
    }

    steer = ((struct Vehicle *)(self))->Obj_RunAndClearIfField148Eq2();
    path = Obj4377c0_ResetOrGetWaypoint_4377c0((struct PathFollower *)router, router->base.flags, target, pos, (uint32_t)(int32_t)self->angle);
    Obj_IncrementGridMaskAndSetField148(self, steer);
    if (Math_ApproxDistanceShortPoints(&target, &pos) < 0x30) {
        ((struct ObjUntyped *)((int32_t)router))->SetThis4To1ThisCFromG4e3aa4This10To0_437b50();
    }

    if ((uint8_t)router->base.arrived == 0 && (uint16_t)path != 0) {
        if (Point16_AreEqual(router->last_vehicle_packed_position, pos) != 0 && router->base.field_0x00c_low != 0 && health == 0) {
            router->stuck_tick_count++;
        } else {
            router->stuck_tick_count = 0;
            router->last_vehicle_packed_position = pos;
        }
        if (router->base.route_failed == -1) {
            if (router->base.field_0x00c_low == 0) {
                return ((struct ObjUntyped *)(arg_1))->Obj_Call427f60WithCode51IfB8GreaterThanB4Else4();
            }
            router->base.route_failed = 0;
        }
        flags = ((struct Vehicle *)(arg_1))->CalcAngleDeltaFlags_427d50(router->base.reset_point);
        dist = (int32_t)Map_ApproxDistanceBetweenPoints(pos, router->base.target);
        Map_ApproxDistanceBetweenPoints(pos, router->base.reset_point);
        if (Point16_AreEqual(router->last_waypoint, router->base.reset_point) == 0) {
            router->unstick_maneuver_state = 0;
            router->last_waypoint = router->base.reset_point;
        }
        if (router->base.arrived != 0) {
            Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51_4306b0(self);
            router->movement_flags = (router->movement_flags & 0xd7u) | 0x10u;
            return router->movement_flags;
        }
        if (router->stuck_tick_count > 2 || router->unstick_maneuver_state != 0) {
            ret = ((struct Vehicle *)(self))->Obj416430_RunRecoveryStages_430780();
            if (ret != 0) {
                return ret;
            }
        }
        moved = 0;
        if (flags & 2) {
            Obj_AdjustFieldBc_427f50(arg_1, (flags & 0x400) ? 6 : 2);
            moved = 1;
        } else if (flags & 1) {
            Obj_AdjustFieldBc_427f50(arg_1, (flags & 0x400) ? 5 : 1);
            moved = 1;
        }
        if (dist > 0 && health < 25) {
            router->movement_flags |= 8;
        } else if (dist > 11 && health < 100) {
            router->movement_flags |= 8;
        } else if (dist < 4 && health > 70) {
            router->movement_flags &= ~8u;
        }
        if (router->movement_flags & 8) {
            if (self->health_threshold_mode == 0 && health > maxhp / 2 + 20) {
                return ((struct ObjUntyped *)(arg_1))->Obj_Call427f60WithCode51IfB8GreaterThanB4Else4();
            }
            if (moved == 0 || health <= 0) {
                if (self->health_threshold_mode == 0) {
                    if (health < maxhp / 2 - 10) {
                        return Obj_Call427f60WithCode3_4306c0(self);
                    }
                } else if (self->health_threshold_mode == 1 && health < maxhp) {
                    return Obj_Call427f60WithCode3_4306c0(self);
                }
            }
            if (self->health_threshold_mode != 0) {
                return (uint32_t)dist;
            }
            return (uint32_t)(maxhp / 2 + (moved != 0 && health > 0 ? 20 : -10));
        }
        if (dist < 4 && health > 70) {
            return ((struct ObjUntyped *)(arg_1))->Obj_Call427f60WithCode51IfB8GreaterThanB4Else4();
        }
        if (self->health_threshold_mode != 0) {
            return self->health_threshold_mode;
        }
        if (health <= maxhp / 2 + 20) {
            return (uint32_t)(maxhp / 2 + 20);
        }
        return ((struct ObjUntyped *)(arg_1))->Obj_Call427f60WithCode51IfB8GreaterThanB4Else4();
    }

    if (health != 0) {
        Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51_4306b0(self);
    }
    if (CELL_WORDS(self->field_0x0e4, self->target_point_y) == CELL(target)) {
        self->target_point = g_4e3aa4;
    }
    if (manual == 0) {
        if ((uint8_t)router->base.arrived != 0) {
            return ((struct Vehicle *)(self))->Obj_SetField0x100Minus2DispatchEvent_430970();
        }
        if (self->retry_deadline == 0) {
            self->retry_deadline = g_game->last_tick_ms + 0xbb8;
        }
        return self->retry_deadline;
    }
    return (uint32_t)manual;
}

/* 0x4306b0 */
uint32_t AM_FASTCALL Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51_4306b0(void *self)
{
    AM_TRACE(0x4306b0);

    return Forward_Obj_UpdateSpeedWordB8ByMode_427f60((struct Vehicle *)((uint32_t)(uintptr_t)self), 0x51);
}

/* 0x4306c0 */
uint32_t AM_FASTCALL Obj_Call427f60WithCode3_4306c0(void *self)
{
    AM_TRACE(0x4306c0);

    return Forward_Obj_UpdateSpeedWordB8ByMode_427f60((struct Vehicle *)((uint32_t)(uintptr_t)self), 0x3);
}

/* 0x4306d0 */
uint32_t ObjUntyped::Obj_Call427f60WithCode51IfB8GreaterThanB4Else4(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4306d0);
    struct Vehicle *obj = (struct Vehicle *)arg_1;
    uint32_t mode;

    if ((int32_t)obj->requested_speed <= obj->deceleration_divisor) {
        mode = 4;
    } else {
        mode = 0x51;
    }

    return Forward_Obj_UpdateSpeedWordB8ByMode_427f60((struct Vehicle *)((uint32_t)arg_1), mode);
}

/* 0x430700 */
uint32_t ObjUntyped::Obj_IsDistanceWithinSlotMax_430700(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x430700);
    struct Vehicle *self = (struct Vehicle *)arg_1;
    struct TargetNode *node = (struct TargetNode *)(uintptr_t)((struct ObjUntyped *)(arg_1))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull_423560();
    struct ObjHead *target = NULL;

    if (node != NULL)
        target = (struct ObjHead *)node->field_0x00c;
    if (target == NULL)
        return 0;
    if ((self->field_0x0e4 != 0 ? self->aim_mode_with_target_point : self->aim_mode_without_target_point) == 0)
        return 0;

    int32_t distance = Math_ApproxDistanceShortPoints(self->coordinates, target->field_0x004_xy);
    int32_t target_max = (int32_t)((struct ObjUntyped *)(target))->Obj_Kind2SlotsMaxOrTable50504eShort_427b50();
    int32_t self_max = (int32_t)((struct ObjUntyped *)(self))->Obj_Kind2SlotsMaxOrTable50504eShort_427b50();
    if (distance > target_max)
        return distance <= self_max;
    return 1;
}

/* 0x430780 */
uint32_t Vehicle::Obj416430_RunRecoveryStages_430780(void)
{
    struct Vehicle * self = this;
    struct VehiclePathState *router;

    AM_TRACE(0x430780);
    router = self->vehicle_router;

    if (router->stuck_tick_count > 2 && router->unstick_maneuver_state == 0) {
        uint32_t reset_pt = g_4e3aa4;
        router->base.queued_waypoint_count = 0;
        router->base.reset_point = reset_pt;
        router->start_point = self->packed_point;
        router->unstick_maneuver_state = 1;
        Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51_4306b0(self);
    }

    if (router->unstick_maneuver_state == 0) {
        return 0;
    }

    if (router->unstick_maneuver_state == 1) {
        if (self->requested_speed > 0) {
            Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51_4306b0(self);
            return 1;
        }
        router->unstick_maneuver_state = 2;
    }

    if (router->unstick_maneuver_state == 2) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Obj_Call427f60WithCode51IfB8GreaterThanB4Else4();
        if (self->requested_speed < 0) {
            router->unstick_maneuver_state = 3;
        }
        return 1;
    }

    if (router->unstick_maneuver_state == 3) {
        uint32_t cur_pos = self->packed_point;
        uint32_t start_pos = router->start_point;
        int32_t dist = (int32_t)Map_ApproxDistanceBetweenPoints(start_pos, cur_pos);
        if (self->requested_speed < 0 && dist < 2) {
            ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Obj_Call427f60WithCode51IfB8GreaterThanB4Else4();
            return 1;
        }
        router->unstick_maneuver_state = 4;
    }

    if (router->unstick_maneuver_state == 4) {
        Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51_4306b0(self);
        if (self->requested_speed != 0) {
            return 1;
        }
        router->unstick_maneuver_state = 5;
    }

    if (router->unstick_maneuver_state == 5) {
        router->unstick_maneuver_state = 0;
        router->stuck_tick_count = 0;
        return 1;
    }

    return 0;
}

/* 0x4308c0 */
uint32_t AM_FASTCALL Map_FindCell_4308c0(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x4308c0);
    struct Vehicle *self = (struct Vehicle *)arg_1;
    struct ObjHead *obj = (struct ObjHead *)arg_2;
    uint32_t cell = self->cell;
    uint32_t other_cell;
    int32_t r42b910;

    g_bestCellIndex = cell;
    g_610194 = cell;
    other_cell = (uint32_t)obj->field_0x00c;
    g_61019c = other_cell;

    r42b910 = Map_ApproxDistanceCells(cell, other_cell);

    g_6101a0 = (uint32_t)r42b910;
    g_6101a4 = 0;

    Map_FindFirstCellInExpandingSquareRings((uint32_t)(uintptr_t)self, g_610194, 8,
                                           &ObjUntyped::Map_KeepBestCellByDistanceScore_430910);

    return ((struct ObjUntyped *)(g_bestCellIndex))->Grid_CellIndexToCenterXY();
}

/* 0x430910 */
uint32_t ObjUntyped::Map_KeepBestCellByDistanceScore_430910(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x430910);
    uint32_t v1 = ((struct ObjUntyped *)(arg_1))->Map_CellIndexIfTable608434Bit8Set_430010();
    if (v1 != 0) {
        int32_t v2 = Map_ApproxDistanceCells(arg_1, g_61019c);
        if (v2 > (int32_t)g_6101a0) {
            int32_t v3 = Map_ApproxDistanceCells(arg_1, g_610194);
            int32_t v4 = (int32_t)((uint32_t)(v2 + 1) * 100u - (uint32_t)v3);
            if (v4 > (int32_t)g_6101a4) {
                g_6101a4 = (uint32_t)v4;
                g_6101a0 = (uint32_t)v2;
                g_bestCellIndex = arg_1;
            }
        }
    }
    return 0;
}

/* 0x430970 */
uint32_t Vehicle::Obj_SetField0x100Minus2DispatchEvent_430970(void)
{
    struct Vehicle * self = this;
    AM_TRACE(0x430970);
    int32_t state = self->pending_event_id;
    uint32_t cell = self->cell;
    self->pending_event_id = -2;

    if (g_4e3554_cells[cell] >= 15)
        return cell;

    if (state == -3)
        --self->collision_mode;
    else if (state != -2)
        return Event_DispatchOrQueue(self->field_0x104, (uint32_t)state, self->packed_type_flags, 0, 0);

    return cell;
}

/* 0x4309c0 */
uint32_t Vehicle::Obj_TargetAimTrace_4309c0(void)
{
    struct Vehicle * self = this;
    AM_TRACE(0x4309c0);
    if ((self->field_0x0e4 != 0 ? self->aim_mode_with_target_point : self->aim_mode_without_target_point) == 0)
        return 0;

    int32_t vehicle = (int32_t)(intptr_t)self;
    struct TargetNode *node = (struct TargetNode *)(uintptr_t)((struct ObjUntyped *)(vehicle))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull_423560();
    if (node == NULL)
        return 0;

    struct ObjHead *target = (struct ObjHead *)node->field_0x00c;
    if (OBJID_KIND(target->field_0x000) == 2) {
        target = (struct ObjHead *)ArmyItem_FindNearestSlotToPoint((struct ArmyItem *)target, self->coordinates);
        if (target == NULL)
            return 0;
    }

    union {
        uint32_t packed;
        int16_t xy[2];
    } target_pos;
    int16_t weapon_pos[2];

    target_pos.packed = (uint32_t)((struct ObjHead *)(target))->ObjHead_449d10();
    Obj_GetPointFromTableEntryPlusPos((struct Vehicle *)(vehicle), weapon_pos);
    Math_ApproxDistanceShortPoints(weapon_pos, target_pos.xy);
    int32_t target_distance = Math_ApproxDistanceShortPoints(target_pos.xy, self->coordinates);
    int32_t weapon_distance = Math_ApproxDistanceShortPoints(weapon_pos, self->coordinates);

    if (target_distance < weapon_distance) {
        uint32_t kind = OBJID_KIND(target->field_0x000);
        if ((kind == 5 || kind == 6) && OBJID_KIND(self->packed_type_flags) == 3) {
            weapon_distance = (int32_t)((uint32_t)weapon_distance - 5);
            if (target_distance < weapon_distance)
                return Obj_AdjustFieldBc_427f50(vehicle, 2);
        }
        return (uint32_t)weapon_distance;
    }

    AM_THISCALL uint32_t (*aim_action)(int32_t, uint32_t) =
        (AM_THISCALL uint32_t (*)(int32_t, uint32_t))(uintptr_t)am_fnaddr_of(&Vehicle::Obj_TargetAimTurn_427dd0);
    uint32_t action = (((struct ObjUntyped *)(vehicle))->*am_pmf_at((const void *)(aim_action), (uint32_t (ObjUntyped::**)(uint32_t))0))(target_pos.packed);
    if ((action == 7 && self->action == 8) ||
        (action == 8 && self->action == 7))
        action = 0;
    else
        self->action = action;

    if (action != 0)
        return Call415840WithShortAt8_427f70((struct Vehicle *)(vehicle), action);

    struct Weapon *weapon = self->weapon;
    if (weapon->count == 0 || ((struct Weapon *)((int32_t)(intptr_t)weapon))->Weapon_IntervalElapsed_446120() == 0)
        return 0;

    self->action = 0;
    uint32_t cell = (uint32_t)((target_pos.xy[1] >> 4) * g_4e368c + (target_pos.xy[0] >> 4));
    int32_t result = Obj_CheckDistanceBandThenTraceLine(self->weapon, (struct ObjHead *)self, cell);
    if (result <= 0)
        return (uint32_t)result;

    if (g_4fe148 != 0 && g_4fe150 != 0) {
        char buffer[0x34];
        const char *name = (const char *)(uintptr_t)((struct ArmyItem *)(self))->FormatUnitString();
        lib_sprintf(buffer, s_4b2840, name);
    }
    return ((struct Vehicle *)(self))->Obj_FireWeapon_416c60();
}

/* 0x430b80 */
uint32_t Obj4490d0::Obj4490d0_UpdateTargetAngle_430b80(void)
{
    struct Obj4490d0 * self = this;
    AM_TRACE(0x430b80);
    if (g_cheatParalysis == 0 || (((int32_t)self->field_0x000 >> 0x1a) & 7) == 1) {
        ((struct Obj4490d0 *)(self))->Obj4490d0_ChooseMoveActionTowardDest_430bb0();
        ((struct Obj4490d0 *)(self))->Weapon_SetTargetAngle_431220();
        return ((struct Obj4490d0 *)(self))->Obj4490d0_ArmyUnit_431400();
    }
    return 0;
}

union PackedXY430bb0 {
    uint32_t packed;
    int16_t xy[2];
    struct {
        int16_t x;
        int16_t y;
    };
};

/* 0x430bb0 */
void Obj4490d0::Obj4490d0_ChooseMoveActionTowardDest_430bb0(void)
{
    struct Obj4490d0 * self = this;
    AM_TRACE(0x430bb0);

    struct TargetNode *node = (struct TargetNode *)self->released_object;
    if ((node->flags_bitmask & 0x8000000U) == 0U) {
    Obj_SetOrClearFlagBitsField8((struct TargetNode *)(uintptr_t)(int32_t)node, 0x8000000U, 0);
    }

    int32_t saved_a0 = (int32_t)self->field_0x0a0_b0;
    union PackedXY430bb0 target_pos;
    target_pos.packed = (uint32_t)self->target_pos;
    int32_t using_rec = 0;

    int32_t rec_idx = self->rec4e30ec_index;
    struct MapObject *rec = NULL;
    if (rec_idx != 0) {
        rec = &g_4e30ec_recs[rec_idx];
    }

    if (rec != NULL && ((rec->field_0x070 & 0x20U) != 0U || rec->cell == 0U)) {
        rec = NULL;
        self->rec4e30ec_index = 0;
    } else if (self->weapon_slots[1] != NULL) {
        if (rec != NULL) {
            self->rec4e30ec_index = 0;
            rec = NULL;
        }
    } else if (rec == NULL && rec_idx == 0) {
        uint32_t now = (uint32_t)g_game->last_tick_ms;
        if ((uint32_t)self->next_check_time_ms < now && (int32_t)g_505d0c > 200) {
            self->next_check_time_ms = (int32_t)(now + 5000U);
            ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->ObjHead_FindNearRec_4310b0();
            if (self->rec4e30ec_index != 0) {
                rec = &g_4e30ec_recs[self->rec4e30ec_index];
            }
        }
    }

    if (((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Obj_IsDistanceWithinSlotMaxB_431030() != 0U) {
        const volatile struct TargetNode *target_node =
            (const volatile struct TargetNode *)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull_423560();
        struct ObjHead *target_obj = (struct ObjHead *)target_node->field_0x00c;
        if (self->field_0x08c == 3) {
            uint32_t snapped = Point_SnapToCellCenter(target_obj->field_0x004);
            target_pos.packed = snapped;
            if ((target_obj->x_coord & 1) != 0) {
                int32_t dy = ((target_obj->y & 1) != 0) ? 48 : -48;
                target_pos.y = (int16_t)((int32_t)target_pos.y + dy);
                target_pos.x = (int16_t)((int32_t)target_pos.x +
                    ((int32_t)target_obj->x_coord % 96) - 48);
            } else {
                target_pos.x = (int16_t)((int32_t)target_pos.x - 48);
                target_pos.y = (int16_t)((int32_t)target_pos.y +
                    ((int32_t)target_obj->y % 96) - 48);
            }
            int32_t dist = Math_ApproxDistanceShortPoints(self->xy, target_pos.xy);
            struct Weapon *weapon = (struct Weapon *)self->current_weapon;
            if (dist + 15 < ((struct ObjUntyped *)(weapon->kind))->Table50504c_GetShort_445c50()) {
                self->action = 19;
                return;
            }
        }
    } else if (rec != NULL) {
        target_pos.packed = (uint32_t)((struct ObjHead *)((struct ObjHead *)rec))->ObjHead_449d10();
        using_rec = 1;
    }

    if (target_pos.x == 0) {
        self->action = 12;
        return;
    }

    union PackedXY430bb0 waypoint;
    waypoint.packed = Obj4377c0_ResetOrGetWaypoint_4377c0(&self->field_0x09c_path, 0x40U, target_pos.packed,
        self->field_0x004, (uint32_t)(int32_t)self->field_0x008_low);
    int32_t action = (int32_t)((struct Obj4490d0 *)((int32_t)(uintptr_t)self))->Obj4490d0_ChooseActionByDistanceToPoint_431170(waypoint.packed);

    if (self->field_0x0a0_b0 != 0 || waypoint.x == 0) {
        int32_t prev_2d4 = self->field_0x2d4;
        self->action = 12;
        if (using_rec != 0) {
            self->rec4e30ec_index = 0;
        }
        int32_t width = (int32_t)(uint32_t)g_4e368c;
        int32_t dest_cell = (int32_t)(self->target_y >> 4) * width +
            (int32_t)(self->target_x >> 4);
        int32_t target_cell = (int32_t)(target_pos.y >> 4) * width +
            (int32_t)(target_pos.x >> 4);
        if (dest_cell == target_cell) {
            self->target_pos = (int32_t)g_4e3aa4;
            if (saved_a0 == 0) {
                self->field_0x2d4 = -2;
                if (prev_2d4 != -2) {
                    Event_DispatchOrQueue(self->field_0x2d8, (uint32_t)prev_2d4,
                        self->field_0x000, 0, 0U);
                }
            }
        }
        return;
    }

    self->action = action;
    int32_t dir = (int16_t)Math_AngleBetweenShortPoints(self->xy, waypoint.xy);
    if (dir == -1) {
        dir = (int32_t)self->field_0x008_low;
    }
    struct ActionState *sprite = self->field_0x268;
    self->field_0x074 = dir;

    union PackedXY430bb0 step_pos;
    step_pos.packed = Obj43b480_ComputeAndStorePos_439fa0(action, 12, (uint32_t)dir, 1, sprite);
    int32_t width = (int32_t)(uint32_t)g_4e368c;
    int32_t step_cell = (int32_t)(step_pos.y >> 4) * width + (int32_t)(step_pos.x >> 4);
    if (((struct ObjUntyped *)(step_cell))->Map_IsCellAtLeast0fOrVehicleBlocked() == 0U) {
        step_pos.packed = Obj43b480_ComputeAndStorePos_439fa0(action, 12, (uint32_t)dir, 0, sprite);
    }

    width = (int32_t)(uint32_t)g_4e368c;
    step_cell = (int32_t)(step_pos.y >> 4) * width + (int32_t)(step_pos.x >> 4);
    if (((struct ObjUntyped *)(step_cell))->Map_IsCellAtLeast0fOrVehicleBlocked() == 0U) {
        return;
    }

    uint32_t retry_wp = Obj4377c0_ResetOrGetWaypoint_4377c0(&self->field_0x09c_path, (uint32_t)self->field_0x0a4,
        target_pos.packed, self->field_0x004, (uint32_t)(int32_t)self->field_0x008_low);
    if ((uint16_t)retry_wp == 0U) {
        self->target_pos = (int32_t)g_4e3aa4;
        self->action = 12;
        if (using_rec != 0) {
            self->rec4e30ec_index = 0;
        }
        return;
    }

    union PackedXY430bb0 edge_pos;
    edge_pos.packed = Point_CellCornerTowardPoint_43dcc0(self->field_0x004, retry_wp);
    if (edge_pos.x != 0) {
        if (self->field_0x004_low == (uint16_t)edge_pos.x &&
            self->point_y == (uint16_t)edge_pos.y) {
            int32_t d = (int16_t)Math_AngleBetweenShortPoints(self->xy, waypoint.xy);
            if (d == -1) {
                self->action = 19;
            } else {
                self->field_0x074 = d;
                self->action = 3;
            }
        } else {
            int32_t d = (int16_t)Math_AngleBetweenShortPoints(self->xy, edge_pos.xy);
            self->field_0x074 = d;
            self->action = 3;
        }
    }

    union PackedXY430bb0 final_pos;
    final_pos.packed = Obj43b480_ComputeAndStorePos_439fa0(self->action, 12, (uint32_t)self->field_0x074,
        0, self->field_0x268);
    width = (int32_t)(uint32_t)g_4e368c;
    int32_t final_cell = (int32_t)(final_pos.y >> 4) * width + (int32_t)(final_pos.x >> 4);
    if (((struct ObjUntyped *)(final_cell))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0U) {
        self->action = 19;
        self->field_0x074 = (int32_t)self->field_0x008_low;
    }
}

/* 0x431030 */
uint32_t ObjUntyped::Obj_IsDistanceWithinSlotMaxB_431030(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x431030);
    uint32_t eax;
    uint32_t edi;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint8_t cl;

    ecx = arg_1;
    eax = ((struct ObjUntyped *)(ecx))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull_423560();
    edi = 0;
    if (eax == 0) {
        goto	ret_zero;
    }
    edi = ((struct Obj4490d0 *)eax)->field_0x00c;
    if (edi == 0) {
        goto	ret_zero;
    }
    if (((struct Obj4490d0 *)ecx)->field_0x0e4 == 0) {
        if (((struct Obj4490d0 *)ecx)->field_0x0f8 == 0) {
            goto	ret_zero;
        }
    } else {
        if (((struct Obj4490d0 *)ecx)->field_0x0f4 == 0) {
            goto	ret_zero;
        }
    }
    edx = edi + 4;
    ecx = ecx + 4;
    eax = Math_ApproxDistanceShortPoints((void *)ecx, (void *)edx);
    ecx = edi;
    ebx = eax;
    eax = ((struct ObjUntyped *)((void *)ecx))->Obj_Kind2SlotsMaxOrTable50504eShort_427b50();
    ecx = arg_1;
    edi = eax;
    eax = ((struct ObjUntyped *)((void *)ecx))->Obj_Kind2SlotsMaxOrTable50504eShort_427b50();
    if (ebx > edi) {
        goto	ret_one;
    }
    ecx = 0;
    if (ebx <= eax) {
        cl = 1;
    } else {
        cl = 0;
    }
    eax = cl;
    goto	ret_end;

ret_zero:
    eax = 0;
    goto	ret_end;

ret_one:
    eax = 1;
    goto	ret_end;

ret_end:
    return eax;
}

/* 0x4310b0 */
uint32_t ObjUntyped::ObjHead_FindNearRec_4310b0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4310b0);
    struct ObjHead *obj = (struct ObjHead *)arg_1;
    int32_t count = g_4e30e8;
    if (count <= 0) {
        return 0;
    }
    int32_t i = 0;
    int32_t offset = 0;
    struct MapObject *rec = g_4e30ec_recs;
    for (; i < count; i++, offset += 0xd0, rec++) {
        if ((rec->field_0x070 & 0x20) == 0 &&
            rec->field_0x068 == 0x19 &&
            rec->weapon != NULL &&
            *(int32_t *)rec->weapon >= 2 &&
            *(int32_t *)rec->weapon <= 5 &&
            Map_ApproxDistanceCells(rec->cell, obj->stored_pos) < 0x1f &&
            ((struct ObjHead *)((struct ObjHead *)rec))->ObjHead_449d10() == 0 &&
            Obj4377c0_ResetOrGetWaypoint_4377c0((struct PathFollower *)((void *)&obj->field_0x004), obj->field_0x004, obj->field_0x008, obj->field_0x00c, (uint32_t)rec) == 0) {
            obj->field_0x008 = i;
            return 1;
        }
    }
    return 0;
}

/* 0x431170 */
uint32_t Obj4490d0::Obj4490d0_ChooseActionByDistanceToPoint_431170(uint32_t target_xy)
{
    struct Obj4490d0 * self = this;
    AM_TRACE(0x431170);

    int16_t tx = (int16_t)(target_xy & 0xffffu);
    int16_t ty = (int16_t)(target_xy >> 16);

    int32_t dx = (int32_t)tx - (int32_t)self->xy[0];
    if (dx < 0) {
        dx = -dx;
    }

    int32_t dy = (int32_t)ty - (int32_t)self->xy[1];
    if (dy < 0) {
        dy = -dy;
    }

    if (tx == 0) {
        return 0xc;
    }

    int32_t tile_idx = (int32_t)(int16_t)(ty >> 4) * (int32_t)(uint32_t)g_4e368c
                     + (int32_t)(int16_t)(tx >> 4);
    if (tile_idx == self->field_0x00c) {
        if (self->last_action == 0x13) {
            return 0xc;
        }
        return 0x13;
    }

    if (dx < 8 && dy < 8) {
        return 3;
    }

    if (dx < 0x32 && dy < 0x32) {
        return 1;
    }

    return 0;
}

/* 0x431220 */
void Obj4490d0::Weapon_SetTargetAngle_431220(void)
{
    struct Obj4490d0 * self = this;
    struct TargetNode *node;
    struct ObjHead *target;
    struct Weapon *weapon;
    int32_t dir;

    AM_TRACE(0x431220);

    if (self->field_0x25c_low != 0U) {
        if (self->field_0x08c == 0) {
            return;
        }
    } else if (self->field_0x090 == 0) {
        return;
    }

    node = (struct TargetNode *)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull_423560();
    if (node == NULL) {
        return;
    }

    target = (struct ObjHead *)node->field_0x00c;
    if (OBJID_KIND(target->field_0x000) == 2U) {
        target = (struct ObjHead *)ArmyItem_FindNearestSlotToPoint((struct ArmyItem *)target, self->xy);
    }
    if (target == NULL) {
        return;
    }

    dir = (int16_t)Math_AngleBetweenShortPoints(self->xy, target->field_0x004_xy);
    if (dir == -1) {
        dir = self->field_0x008_low;
    }

    weapon = self->current_weapon;
    if (weapon->count == 0) {
        return;
    }
    if (((struct Weapon *)((int32_t)(uintptr_t)weapon))->Weapon_IntervalElapsed_446120() == 0U) {
        return;
    }
    if (Obj_CheckDistanceBandThenTraceLine(self->current_weapon, (struct ObjHead *)self, (uint32_t)target->field_0x00c) <= 0) {
        return;
    }

    self->field_0x074 = dir;

    if (g_4fe148 != 0U && g_4fe150 != 0U) {
        char buf[52];
        lib_sprintf(buf, s_4b2840, (const char *)(uintptr_t)((struct ArmyItem *)(self))->FormatUnitString());
    }

    if (Map_ApproxDistanceCells((uint32_t)self->field_0x00c, (uint32_t)target->field_0x00c) < 5) {
        self->action = 6;
    } else {
        self->action = 5;
    }
}
