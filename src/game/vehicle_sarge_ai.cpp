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

/* 0x42ff50 */
uint32_t AM_STDCALL Map_ApproximatePointDistance(uint32_t first_packed_point, uint32_t second_packed_point)
{

    int16_t high_1 = (int16_t)(first_packed_point >> 16);
    int16_t low_1 = (int16_t)first_packed_point;
    int16_t high_2 = (int16_t)(second_packed_point >> 16);
    int16_t low_2 = (int16_t)second_packed_point;
    int32_t coord_1;
    int32_t coord_2;

    high_1 = (int16_t)(high_1 >> 4);
    low_1 = (int16_t)(low_1 >> 4);
    high_2 = (int16_t)(high_2 >> 4);
    low_2 = (int16_t)(low_2 >> 4);

    coord_1 = (int32_t)high_1 * (int32_t)g_mapCellWidth + (int32_t)low_1;
    coord_2 = (int32_t)high_2 * (int32_t)g_mapCellWidth + (int32_t)low_2;

    return (uint32_t)Map_ApproximateCellDistance((uint32_t)coord_1, (uint32_t)coord_2);
}

/* 0x42ffa0 */
uint32_t AM_STDCALL Point_SnapToCellCenter(uint32_t packed_point)
{
    uint16_t low = (uint16_t)((packed_point & 0xfff0u) + 8u);
    uint16_t high = (uint16_t)(((packed_point >> 16) & 0xfff0u) + 8u);
    return ((uint32_t)high << 16) | (uint32_t)low;
}

/* 0x42ffd0 */
uint32_t ObjUntyped::Grid_GetCellCenter(void)
{
    uint32_t tile_idx = (uint32_t)this;
    uint32_t width = (uint32_t)g_mapCellWidth;
    uint16_t x = (uint16_t)(((tile_idx % width) << 4) + 8);
    uint16_t y = (uint16_t)(((tile_idx / width) << 4) + 8);
    return ((uint32_t)y << 16) | (uint32_t)x;
}

/* 0x430010 */
uint32_t ObjUntyped::Map_GetCellWithDirectionFlag(void)
{
    uint32_t cell = (uint32_t)this;
    uint32_t esi = cell;
    uint32_t eax = ((struct ObjUntyped *)(esi))->Map_IsCellBlocked();
    if (eax != 0) {
        return 0;
    }
    eax = g_cellDirectionFlags;
    uint8_t al = *(uint8_t *)(esi + eax);
    al = al & 0x8;
    eax = (al != 0) ? 0xffffffffu : 0;
    eax = eax & esi;
    return eax;
}

/* 0x430040 */
uint32_t ObjUntyped::Vehicle_AllocateRouter(void)
{
    void * self_ = (void *)this;

    uint32_t *malloc_result = (uint32_t *)lib_malloc(0x1e4);
    uint32_t *this_u32 = (uint32_t *)self_;

    this_u32[0x38] = (uint32_t)malloc_result;

    ((uint32_t *)malloc_result)[0x70] = (uint32_t)self_;

    ((uint32_t *)malloc_result)[0x71] = 0;

    ((uint32_t *)malloc_result)[0x76] = 0;

    uint32_t esi_val = this_u32[0];

    uint32_t ecx = (esi_val >> OBJID_SUBTYPE_SHIFT) & OBJID_SUBTYPE_MASK;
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

    return (uint32_t)PathFollower_SetTargetAndGetWaypoint((struct PathFollower *)(malloc_result), ecx | 0x40, g_emptyPosition, g_emptyPosition, 0);
}

/* 0x4300c0 */
uint32_t Vehicle::UpdateAI(void)
{
    struct Vehicle * self = this;

    if (g_cheatParalysis != 0) {
        uint32_t type_minus_one = ((self->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U) - 1U;
        if (type_minus_one != 0)
            return type_minus_one;
    }

    if (self->collision_mode == 0 && self->order_target != 0) {
        self->collision_mode = 1;
        self->aim_mode_without_target = 2;
        self->aim_mode_with_target = 2;
    }

    if (self->collision_mode != 0) {
        const volatile struct TargetNode *flags = self->target_node;
        if ((flags->flags & 0x08000000U) == 0) {
            TargetNode_UpdateFlags((struct TargetNode *)self->target_node, 0x08000000U, 0);
        }
    }

    ((struct Vehicle *)(self))->AimAtTarget();
    return ((struct ObjUntyped *)((int32_t)(intptr_t)self))->Vehicle_FollowPath();
}

#define CELL(p) ((int32_t)(int16_t)((int16_t)((p) >> 16) >> 4) * g_mapCellWidth + (int16_t)((int16_t)(p) >> 4))
#define CELL_WORDS(lo, hi) ((int32_t)(int16_t)((hi) >> 4) * g_mapCellWidth + (int16_t)((lo) >> 4))

/* 0x430140 */
uint32_t ObjUntyped::Vehicle_FollowPath(void)
{
    int32_t vehicle = (int32_t)this;
    struct Vehicle *self = (struct Vehicle *)vehicle;
    struct VehiclePathState *router = self->router;
    uint32_t pos = self->packed_point;
    int32_t health = (int32_t)((struct ObjUntyped *)(vehicle))->Vehicle_GetRequestedSpeed();
    int32_t maxhp = (int32_t)((struct Vehicle *)(self))->GetForwardSpeedLimit();
    int32_t manual = (int8_t)(uint8_t)router->base.arrived;
    uint32_t orig_target = 0, target, ret;
    struct ObjectHeader *obj = NULL;
    int32_t moved = 0;
    int32_t dist;
    uint32_t steer, flags;
    uint32_t path;
    int32_t cell;

    if (self->retry_deadline != 0 && self->retry_deadline < g_game->last_tick_ms) {
        self->retry_deadline = 0;
        return ((struct Vehicle *)(self))->DispatchPendingEvent();
    }
    orig_target = self->target_position;
    target = orig_target;
    if (((struct ObjUntyped *)(vehicle))->Vehicle_IsTargetInRange() != 0) {
        obj = (struct ObjectHeader *)((struct TargetNode *)(uintptr_t)((struct ObjUntyped *)(vehicle))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull())->owner;
        if (self->aim_mode_with_target == 3) {
            target = Point_SnapToCellCenter(obj->position);
            if (OBJID_TYPE((int32_t)obj->object_id) - 1 == OBJ_TYPE_VEHICLE - 1) {
                int16_t p1[2];
                uint32_t p2;
                p2 = (uint32_t)((struct ObjectHeader *)(obj))->Object_GetSpriteCenter();
                Vehicle_GetWeaponOrigin(self, p1);
                Math_ApproximatePointDistance(p1, &p2);
                {
                    int32_t d1 = Math_ApproximatePointDistance(&p2, &self->packed_point);
                    int32_t d2 = Math_ApproximatePointDistance(p1, &self->packed_point);
                    if (d1 < d2) {
                        target = Vehicle_FindRetreatPoint((int32_t)self, (int32_t)obj);
                        moved = 1;
                    }
                }
            }
        }
    }

    if ((uint16_t)target == 0) {
        if (self->collision_mode != 0 && health != 0) {
            return Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51(self);
        }
        return 0;
    }

    if (obj != NULL && OBJID_TYPE((int32_t)obj->object_id) - 1 == OBJ_TYPE_VEHICLE - 1) {
        if ((int32_t)Map_ApproximateCellDistance(obj->cell_index, self->cell_index) < 8 && moved == 0) {
            if (self->collision_mode != 0 && health != 0) {
                return Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51(self);
            }
            return 0;
        }
    }

    cell = CELL(target);
    if (((struct ObjUntyped *)(cell))->Map_GetCellWithDirectionFlag() == 0) {
        uint32_t r;
        g_routingVehicle = (uint32_t)self;
        r = ((struct ObjUntyped *)(Map_FindCellInSquareRings((uint32_t)self, cell, 10, &ObjUntyped::Map_GetCellWithDirectionFlag)))->Grid_GetCellCenter();
        if (Point_AreEqual(target, orig_target) != 0) {
            self->target_position = r;
        }
        target = r;
    }

    if ((uint8_t)router->base.arrived == 0 && moved == 0) {
        if (Math_ApproximatePointDistance(router, &target) <= 0x80) {
            target = router->base.target_point;
        }
    }

    steer = ((struct Vehicle *)(self))->ClearRegisteredFootprint();
    path = PathFollower_SetTargetAndGetWaypoint((struct PathFollower *)router, router->base.flags, target, pos, (uint32_t)(int32_t)self->direction);
    Vehicle_RegisterFootprint(self, steer);
    if (Math_ApproximatePointDistance(&target, &pos) < 0x30) {
        ((struct ObjUntyped *)((int32_t)router))->PathFollower_MarkArrival();
    }

    if ((uint8_t)router->base.arrived == 0 && (uint16_t)path != 0) {
        if (Point_AreEqual(router->previous_position, pos) != 0 && router->base.waypoint_x != 0 && health == 0) {
            router->stalled_ticks++;
        } else {
            router->stalled_ticks = 0;
            router->previous_position = pos;
        }
        if (router->base.route_failed == -1) {
            if (router->base.waypoint_x == 0) {
                return ((struct ObjUntyped *)(vehicle))->Vehicle_SelectSlowdownMode();
            }
            router->base.route_failed = 0;
        }
        flags = ((struct Vehicle *)(vehicle))->GetSteeringFlags(router->base.current_waypoint);
        dist = (int32_t)Map_ApproximatePointDistance(pos, router->base.target_point);
        Map_ApproximatePointDistance(pos, router->base.current_waypoint);
        if (Point_AreEqual(router->last_waypoint, router->base.current_waypoint) == 0) {
            router->recovery_state = 0;
            router->last_waypoint = router->base.current_waypoint;
        }
        if (router->base.arrived != 0) {
            Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51(self);
            router->movement_flags = (router->movement_flags & 0xd7u) | 0x10u;
            return router->movement_flags;
        }
        if (router->stalled_ticks > 2 || router->recovery_state != 0) {
            ret = ((struct Vehicle *)(self))->RecoverFromStall();
            if (ret != 0) {
                return ret;
            }
        }
        moved = 0;
        if (flags & 2) {
            Vehicle_ForwardAngleAdjustment(vehicle, (flags & 0x400) ? 6 : 2);
            moved = 1;
        } else if (flags & 1) {
            Vehicle_ForwardAngleAdjustment(vehicle, (flags & 0x400) ? 5 : 1);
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
                return ((struct ObjUntyped *)(vehicle))->Vehicle_SelectSlowdownMode();
            }
            if (moved == 0 || health <= 0) {
                if (self->health_threshold_mode == 0) {
                    if (health < maxhp / 2 - 10) {
                        return Vehicle_ForwardSpeedModeStop(self);
                    }
                } else if (self->health_threshold_mode == 1 && health < maxhp) {
                    return Vehicle_ForwardSpeedModeStop(self);
                }
            }
            if (self->health_threshold_mode != 0) {
                return (uint32_t)dist;
            }
            return (uint32_t)(maxhp / 2 + (moved != 0 && health > 0 ? 20 : -10));
        }
        if (dist < 4 && health > 70) {
            return ((struct ObjUntyped *)(vehicle))->Vehicle_SelectSlowdownMode();
        }
        if (self->health_threshold_mode != 0) {
            return self->health_threshold_mode;
        }
        if (health <= maxhp / 2 + 20) {
            return (uint32_t)(maxhp / 2 + 20);
        }
        return ((struct ObjUntyped *)(vehicle))->Vehicle_SelectSlowdownMode();
    }

    if (health != 0) {
        Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51(self);
    }
    if (CELL_WORDS(self->order_target, self->target_point_y) == CELL(target)) {
        self->target_position = g_emptyPosition;
    }
    if (manual == 0) {
        if ((uint8_t)router->base.arrived != 0) {
            return ((struct Vehicle *)(self))->DispatchPendingEvent();
        }
        if (self->retry_deadline == 0) {
            self->retry_deadline = g_game->last_tick_ms + 0xbb8;
        }
        return self->retry_deadline;
    }
    return (uint32_t)manual;
}

/* 0x4306b0 */
uint32_t AM_FASTCALL Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51(void *self)
{

    return Vehicle_ForwardSpeedMode((struct Vehicle *)((uint32_t)(uintptr_t)self), 0x51);
}

/* 0x4306c0 */
uint32_t AM_FASTCALL Vehicle_ForwardSpeedModeStop(void *self)
{

    return Vehicle_ForwardSpeedMode((struct Vehicle *)((uint32_t)(uintptr_t)self), 0x3);
}

/* 0x4306d0 */
uint32_t ObjUntyped::Vehicle_SelectSlowdownMode(void)
{
    int32_t vehicle = (int32_t)this;
    struct Vehicle *obj = (struct Vehicle *)vehicle;
    uint32_t mode;

    if ((int32_t)obj->requested_speed <= obj->deceleration_divisor) {
        mode = 4;
    } else {
        mode = 0x51;
    }

    return Vehicle_ForwardSpeedMode((struct Vehicle *)((uint32_t)vehicle), mode);
}

/* 0x430700 */
uint32_t ObjUntyped::Vehicle_IsTargetInRange(void)
{
    int32_t receiver = (int32_t)this;
    struct Vehicle *self = (struct Vehicle *)receiver;
    struct TargetNode *node = (struct TargetNode *)(uintptr_t)((struct ObjUntyped *)(receiver))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull();
    struct ObjectHeader *target = NULL;

    if (node != NULL)
        target = (struct ObjectHeader *)node->owner;
    if (target == NULL)
        return 0;
    if ((self->order_target != 0 ? self->aim_mode_with_target : self->aim_mode_without_target) == 0)
        return 0;

    int32_t distance = Math_ApproximatePointDistance(self->position, target->xy);
    int32_t target_max = (int32_t)((struct ObjUntyped *)(target))->Object_GetWeaponRange();
    int32_t self_max = (int32_t)((struct ObjUntyped *)(self))->Object_GetWeaponRange();
    if (distance > target_max)
        return distance <= self_max;
    return 1;
}

/* 0x430780 */
uint32_t Vehicle::RecoverFromStall(void)
{
    struct Vehicle * self = this;
    struct VehiclePathState *router;

    router = self->router;

    if (router->stalled_ticks > 2 && router->recovery_state == 0) {
        uint32_t reset_pt = g_emptyPosition;
        router->base.queued_waypoint_count = 0;
        router->base.current_waypoint = reset_pt;
        router->start_point = self->packed_point;
        router->recovery_state = 1;
        Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51(self);
    }

    if (router->recovery_state == 0) {
        return 0;
    }

    if (router->recovery_state == 1) {
        if (self->requested_speed > 0) {
            Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51(self);
            return 1;
        }
        router->recovery_state = 2;
    }

    if (router->recovery_state == 2) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Vehicle_SelectSlowdownMode();
        if (self->requested_speed < 0) {
            router->recovery_state = 3;
        }
        return 1;
    }

    if (router->recovery_state == 3) {
        uint32_t cur_pos = self->packed_point;
        uint32_t start_pos = router->start_point;
        int32_t dist = (int32_t)Map_ApproximatePointDistance(start_pos, cur_pos);
        if (self->requested_speed < 0 && dist < 2) {
            ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Vehicle_SelectSlowdownMode();
            return 1;
        }
        router->recovery_state = 4;
    }

    if (router->recovery_state == 4) {
        Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51(self);
        if (self->requested_speed != 0) {
            return 1;
        }
        router->recovery_state = 5;
    }

    if (router->recovery_state == 5) {
        router->recovery_state = 0;
        router->stalled_ticks = 0;
        return 1;
    }

    return 0;
}

/* 0x4308c0 */
uint32_t AM_FASTCALL Vehicle_FindRetreatPoint(int32_t vehicle, int32_t threat_object)
{
    struct Vehicle *self = (struct Vehicle *)vehicle;
    struct ObjectHeader *obj = (struct ObjectHeader *)threat_object;
    uint32_t cell = self->cell_index;
    uint32_t other_cell;
    int32_t r42b910;

    g_bestRetreatCell = cell;
    g_retreatStartCell = cell;
    other_cell = (uint32_t)obj->cell_index;
    g_retreatThreatCell = other_cell;

    r42b910 = Map_ApproximateCellDistance(cell, other_cell);

    g_retreatStartDistance = (uint32_t)r42b910;
    g_bestRetreatScore = 0;

    Map_FindCellInSquareRings((uint32_t)(uintptr_t)self, g_retreatStartCell, 8,
                                           &ObjUntyped::Map_ScoreRetreatCell);

    return ((struct ObjUntyped *)(g_bestRetreatCell))->Grid_GetCellCenter();
}

/* 0x430910 */
uint32_t ObjUntyped::Map_ScoreRetreatCell(void)
{
    uint32_t cell = (uint32_t)this;
    uint32_t v1 = ((struct ObjUntyped *)(cell))->Map_GetCellWithDirectionFlag();
    if (v1 != 0) {
        int32_t v2 = Map_ApproximateCellDistance(cell, g_retreatThreatCell);
        if (v2 > (int32_t)g_retreatStartDistance) {
            int32_t v3 = Map_ApproximateCellDistance(cell, g_retreatStartCell);
            int32_t v4 = (int32_t)((uint32_t)(v2 + 1) * 100u - (uint32_t)v3);
            if (v4 > (int32_t)g_bestRetreatScore) {
                g_bestRetreatScore = (uint32_t)v4;
                g_retreatStartDistance = (uint32_t)v2;
                g_bestRetreatCell = cell;
            }
        }
    }
    return 0;
}

/* 0x430970 */
uint32_t Vehicle::DispatchPendingEvent(void)
{
    struct Vehicle * self = this;
    int32_t state = self->pending_event_id;
    uint32_t cell = self->cell_index;
    self->pending_event_id = -2;

    if (g_terrainBlockCells[cell] >= 15)
        return cell;

    if (state == -3)
        --self->collision_mode;
    else if (state != -2)
        return Event_Post(self->pending_event_type, (uint32_t)state, self->object_id, 0, 0);

    return cell;
}

/* 0x4309c0 */
uint32_t Vehicle::AimAtTarget(void)
{
    struct Vehicle * self = this;
    if ((self->order_target != 0 ? self->aim_mode_with_target : self->aim_mode_without_target) == 0)
        return 0;

    int32_t vehicle = (int32_t)(intptr_t)self;
    struct TargetNode *node = (struct TargetNode *)(uintptr_t)((struct ObjUntyped *)(vehicle))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull();
    if (node == NULL)
        return 0;

    struct ObjectHeader *target = (struct ObjectHeader *)node->owner;
    if (OBJID_TYPE(target->object_id) == OBJ_TYPE_UNIT) {
        target = (struct ObjectHeader *)ArmyItem_FindNearestLivingTrooper((struct ArmyItem *)target, self->position);
        if (target == NULL)
            return 0;
    }

    union {
        uint32_t packed;
        int16_t xy[2];
    } target_pos;
    int16_t weapon_pos[2];

    target_pos.packed = (uint32_t)((struct ObjectHeader *)(target))->Object_GetSpriteCenter();
    Vehicle_GetWeaponOrigin((struct Vehicle *)(vehicle), weapon_pos);
    Math_ApproximatePointDistance(weapon_pos, target_pos.xy);
    int32_t target_distance = Math_ApproximatePointDistance(target_pos.xy, self->position);
    int32_t weapon_distance = Math_ApproximatePointDistance(weapon_pos, self->position);

    if (target_distance < weapon_distance) {
        uint32_t type = OBJID_TYPE(target->object_id);
        if ((type == OBJ_TYPE_TROOPER || type == OBJ_TYPE_SARGE) && OBJID_TYPE(self->object_id) == OBJ_TYPE_VEHICLE) {
            weapon_distance = (int32_t)((uint32_t)weapon_distance - 5);
            if (target_distance < weapon_distance)
                return Vehicle_ForwardAngleAdjustment(vehicle, 2);
        }
        return (uint32_t)weapon_distance;
    }

    uint32_t (*aim_action)(int32_t, uint32_t) =
        (uint32_t (*)(int32_t, uint32_t))(uintptr_t)am_fnaddr_of(&Vehicle::GetTurretTurnCommand);
    uint32_t action = (((struct ObjUntyped *)(vehicle))->*am_pmf_at((const void *)(aim_action), (uint32_t (ObjUntyped::**)(uint32_t))0))(target_pos.packed);
    if ((action == 7 && self->action == 8) ||
        (action == 8 && self->action == 7))
        action = 0;
    else
        self->action = action;

    if (action != 0)
        return Vehicle_TurnTurretRelativeToBody((struct Vehicle *)(vehicle), action);

    struct Weapon *weapon = self->weapon;
    if (weapon->use_count == 0 || ((struct Weapon *)((int32_t)(intptr_t)weapon))->IsReloaded() == 0)
        return 0;

    self->action = 0;
    uint32_t cell = (uint32_t)((target_pos.xy[1] >> 4) * g_mapCellWidth + (target_pos.xy[0] >> 4));
    int32_t result = Weapon_CheckRangeAndLine(self->weapon, (struct ObjectHeader *)self, cell);
    if (result <= 0)
        return (uint32_t)result;

    if (g_targetTraceToggle != 0 && g_targetDebugLabels != 0) {
        char buffer[0x34];
        const char *name = (const char *)(uintptr_t)((struct ArmyItem *)(self))->Object_FormatDescription();
        lib_sprintf(buffer, g_stringFormat, name);
    }
    return ((struct Vehicle *)(self))->FireWeapon();
}

/* 0x430b80 */
uint32_t Sarge::UpdateAI(void)
{
    struct Sarge * self = this;
    if (g_cheatParalysis == 0 || OBJID_ARMY_PLUS1((int32_t)self->object_id) == 1) {
        ((struct Sarge *)(self))->ChooseMoveAction();
        ((struct Sarge *)(self))->AimWeapon();
        return ((struct Sarge *)(self))->Unit_CheckActionAndAvoidVehicles();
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
void Sarge::ChooseMoveAction(void)
{
    struct Sarge * self = this;

    struct TargetNode *node = (struct TargetNode *)self->cell_node;
    if ((node->flags & 0x8000000U) == 0U) {
    TargetNode_UpdateFlags((struct TargetNode *)(uintptr_t)(int32_t)node, 0x8000000U, 0);
    }

    int32_t saved_a0 = (int32_t)self->unknown_0x0a0;
    union PackedXY430bb0 target_pos;
    target_pos.packed = (uint32_t)self->target_position;
    int32_t using_rec = 0;

    int32_t rec_idx = self->map_object_index;
    struct MapObject *rec = NULL;
    if (rec_idx != 0) {
        rec = &g_mapObjects[rec_idx];
    }

    if (rec != NULL && ((rec->pickup_flags & 0x20U) != 0U || rec->cell_index == 0U)) {
        rec = NULL;
        self->map_object_index = 0;
    } else if (self->weapon_slots[1] != NULL) {
        if (rec != NULL) {
            self->map_object_index = 0;
            rec = NULL;
        }
    } else if (rec == NULL && rec_idx == 0) {
        uint32_t now = (uint32_t)g_game->last_tick_ms;
        if ((uint32_t)self->next_check_time_ms < now && (int32_t)g_frameNumber > 200) {
            self->next_check_time_ms = (int32_t)(now + 5000U);
            ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Sarge_FindNearbyMapObject();
            if (self->map_object_index != 0) {
                rec = &g_mapObjects[self->map_object_index];
            }
        }
    }

    if (((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Sarge_IsTargetInRange() != 0U) {
        const volatile struct TargetNode *target_node =
            (const volatile struct TargetNode *)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull();
        struct ObjectHeader *target_obj = (struct ObjectHeader *)target_node->owner;
        if (self->travel_target_mode == 3) {
            uint32_t snapped = Point_SnapToCellCenter(target_obj->position);
            target_pos.packed = snapped;
            if ((target_obj->x & 1) != 0) {
                int32_t dy = ((target_obj->y & 1) != 0) ? 48 : -48;
                target_pos.y = (int16_t)((int32_t)target_pos.y + dy);
                target_pos.x = (int16_t)((int32_t)target_pos.x +
                    ((int32_t)target_obj->x % 96) - 48);
            } else {
                target_pos.x = (int16_t)((int32_t)target_pos.x - 48);
                target_pos.y = (int16_t)((int32_t)target_pos.y +
                    ((int32_t)target_obj->y % 96) - 48);
            }
            int32_t dist = Math_ApproximatePointDistance(self->xy, target_pos.xy);
            struct Weapon *weapon = (struct Weapon *)self->current_weapon;
            if (dist + 15 < ((struct ObjUntyped *)(weapon->type))->Weapon_GetMinRange()) {
                self->action = 19;
                return;
            }
        }
    } else if (rec != NULL) {
        target_pos.packed = (uint32_t)((struct ObjectHeader *)((struct ObjectHeader *)rec))->Object_GetSpriteCenter();
        using_rec = 1;
    }

    if (target_pos.x == 0) {
        self->action = 12;
        return;
    }

    union PackedXY430bb0 waypoint;
    waypoint.packed = PathFollower_SetTargetAndGetWaypoint(&self->path, 0x40U, target_pos.packed,
        self->position, (uint32_t)(int32_t)self->direction);
    int32_t action = (int32_t)((struct Sarge *)((int32_t)(uintptr_t)self))->ChooseActionForPoint(waypoint.packed);

    if (self->unknown_0x0a0 != 0 || waypoint.x == 0) {
        int32_t prev_2d4 = self->pending_event_argument;
        self->action = 12;
        if (using_rec != 0) {
            self->map_object_index = 0;
        }
        int32_t width = (int32_t)(uint32_t)g_mapCellWidth;
        int32_t dest_cell = (int32_t)(self->target_y >> 4) * width +
            (int32_t)(self->target_x >> 4);
        int32_t target_cell = (int32_t)(target_pos.y >> 4) * width +
            (int32_t)(target_pos.x >> 4);
        if (dest_cell == target_cell) {
            self->target_position = (int32_t)g_emptyPosition;
            if (saved_a0 == 0) {
                self->pending_event_argument = -2;
                if (prev_2d4 != -2) {
                    Event_Post(self->pending_event_id, (uint32_t)prev_2d4,
                        self->object_id, 0, 0U);
                }
            }
        }
        return;
    }

    self->action = action;
    int32_t dir = (int16_t)Math_GetPointAngle(self->xy, waypoint.xy);
    if (dir == -1) {
        dir = (int32_t)self->direction;
    }
    struct ActionState *sprite = self->action_state;
    self->move_heading = dir;

    union PackedXY430bb0 step_pos;
    step_pos.packed = ActionState_ProjectPosition(action, 12, (uint32_t)dir, 1, sprite);
    int32_t width = (int32_t)(uint32_t)g_mapCellWidth;
    int32_t step_cell = (int32_t)(step_pos.y >> 4) * width + (int32_t)(step_pos.x >> 4);
    if (((struct ObjUntyped *)(step_cell))->Map_IsCellBlocked() == 0U) {
        step_pos.packed = ActionState_ProjectPosition(action, 12, (uint32_t)dir, 0, sprite);
    }

    width = (int32_t)(uint32_t)g_mapCellWidth;
    step_cell = (int32_t)(step_pos.y >> 4) * width + (int32_t)(step_pos.x >> 4);
    if (((struct ObjUntyped *)(step_cell))->Map_IsCellBlocked() == 0U) {
        return;
    }

    uint32_t retry_wp = PathFollower_SetTargetAndGetWaypoint(&self->path, (uint32_t)self->retry_position,
        target_pos.packed, self->position, (uint32_t)(int32_t)self->direction);
    if ((uint16_t)retry_wp == 0U) {
        self->target_position = (int32_t)g_emptyPosition;
        self->action = 12;
        if (using_rec != 0) {
            self->map_object_index = 0;
        }
        return;
    }

    union PackedXY430bb0 edge_pos;
    edge_pos.packed = Point_GetCellCornerTowardPoint(self->position, retry_wp);
    if (edge_pos.x != 0) {
        if (self->point_x == (uint16_t)edge_pos.x &&
            self->position_y == (uint16_t)edge_pos.y) {
            int32_t d = (int16_t)Math_GetPointAngle(self->xy, waypoint.xy);
            if (d == -1) {
                self->action = 19;
            } else {
                self->move_heading = d;
                self->action = 3;
            }
        } else {
            int32_t d = (int16_t)Math_GetPointAngle(self->xy, edge_pos.xy);
            self->move_heading = d;
            self->action = 3;
        }
    }

    union PackedXY430bb0 final_pos;
    final_pos.packed = ActionState_ProjectPosition(self->action, 12, (uint32_t)self->move_heading,
        0, self->action_state);
    width = (int32_t)(uint32_t)g_mapCellWidth;
    int32_t final_cell = (int32_t)(final_pos.y >> 4) * width + (int32_t)(final_pos.x >> 4);
    if (((struct ObjUntyped *)(final_cell))->Map_IsCellBlocked() != 0U) {
        self->action = 19;
        self->move_heading = (int32_t)self->direction;
    }
}

/* 0x431030 */
uint32_t ObjUntyped::Sarge_IsTargetInRange(void)
{
    int32_t sarge = (int32_t)this;
    uint32_t eax;
    uint32_t edi;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint8_t cl;

    ecx = sarge;
    eax = ((struct ObjUntyped *)(ecx))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull();
    edi = 0;
    if (eax == 0) {
        goto	ret_zero;
    }
    edi = ((struct Sarge *)eax)->cell;
    if (edi == 0) {
        goto	ret_zero;
    }
    if (((struct Sarge *)ecx)->target_x_word != 0) {
        if (((struct Sarge *)ecx)->travel_target_mode == 0) {
            goto	ret_zero;
        }
    } else {
        if (((struct Sarge *)ecx)->arrival_target_mode == 0) {
            goto	ret_zero;
        }
    }
    edx = edi + 4;
    ecx = ecx + 4;
    eax = Math_ApproximatePointDistance((void *)ecx, (void *)edx);
    ecx = edi;
    ebx = eax;
    eax = ((struct ObjUntyped *)((void *)ecx))->Object_GetWeaponRange();
    ecx = sarge;
    edi = eax;
    eax = ((struct ObjUntyped *)((void *)ecx))->Object_GetWeaponRange();
    if ((int32_t)ebx <= (int32_t)edi) {
        goto	ret_one;
    }
    ecx = 0;
    if ((int32_t)ebx <= (int32_t)eax) {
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
uint32_t ObjUntyped::Sarge_FindNearbyMapObject(void)
{
    int32_t sarge = (int32_t)this;
    struct Sarge *obj = (struct Sarge *)sarge;
    int32_t count = g_mapObjectCountRaw;
    if (count <= 0) {
        return 0;
    }
    for (int32_t i = 0; i < count; i++) {
        struct MapObject *rec = &g_mapObjects[i];
        if ((rec->pickup_flags & 0x20) == 0 &&
            rec->type == 0x19 &&
            rec->weapon != NULL &&
            *(int32_t *)rec->weapon >= 2 &&
            *(int32_t *)rec->weapon <= 5 &&
            Map_ApproximateCellDistance((uint32_t)obj->cell, rec->cell_index) <= 0x1e) {
            struct PathFollower path;
            path.target_point = (int32_t)g_emptyPosition;
            path.unit_id = (int32_t)obj->object_id;
            uint32_t rec_target = (uint32_t)((struct ObjectHeader *)((struct ObjectHeader *)rec))->Object_GetSpriteCenter();
            if ((uint16_t)PathFollower_SetTargetAndGetWaypoint(&path, (uint32_t)obj->retry_position, rec_target,
                                                              (uint32_t)obj->position,
                                                              (uint32_t)(int32_t)obj->direction) != 0) {
                obj->map_object_index = i;
                return 1;
            }
        }
    }
    return 0;
}

/* 0x431170 */
uint32_t Sarge::ChooseActionForPoint(uint32_t target_xy)
{
    struct Sarge * self = this;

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

    int32_t tile_idx = (int32_t)(int16_t)(ty >> 4) * (int32_t)(uint32_t)g_mapCellWidth
                     + (int32_t)(int16_t)(tx >> 4);
    if (tile_idx == self->cell) {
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
void Sarge::AimWeapon(void)
{
    struct Sarge * self = this;
    struct TargetNode *node;
    struct ObjectHeader *target;
    struct Weapon *weapon;
    int32_t dir;

    if (self->target_x_word != 0U) {
        if (self->travel_target_mode == 0) {
            return;
        }
    } else if (self->arrival_target_mode == 0) {
        return;
    }

    node = (struct TargetNode *)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull();
    if (node == NULL) {
        return;
    }

    target = (struct ObjectHeader *)node->owner;
    if (OBJID_TYPE(target->object_id) == 2U) {
        target = (struct ObjectHeader *)ArmyItem_FindNearestLivingTrooper((struct ArmyItem *)target, self->xy);
    }
    if (target == NULL) {
        return;
    }

    dir = (int16_t)Math_GetPointAngle(self->xy, target->xy);
    if (dir == -1) {
        dir = self->direction;
    }

    weapon = self->current_weapon;
    if (weapon->use_count == 0) {
        return;
    }
    if (((struct Weapon *)((int32_t)(uintptr_t)weapon))->IsReloaded() == 0U) {
        return;
    }
    if (Weapon_CheckRangeAndLine(self->current_weapon, (struct ObjectHeader *)self, (uint32_t)target->cell_index) <= 0) {
        return;
    }

    self->move_heading = dir;

    if (g_targetTraceToggle != 0U && g_targetDebugLabels != 0U) {
        char buf[52];
        lib_sprintf(buf, g_stringFormat, (const char *)(uintptr_t)((struct ArmyItem *)(self))->Object_FormatDescription());
    }

    if (Map_ApproximateCellDistance((uint32_t)self->cell, (uint32_t)target->cell_index) < 5) {
        self->action = 6;
    } else {
        self->action = 5;
    }
}
