#include <windows.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"

#include "hybrid/059_misc_431320.h"

/* 0x431320 */
void AM_FASTCALL Obj_TurnAngleBySideTest_431320(struct Obj4490d0 *self, struct Obj4490d0 *other, int32_t flag)
{
    AM_TRACE(0x431320);

    if (flag != 0) {
        self->action = 0x13;
        return;
    }

    int32_t dir = (int32_t)other->field_0x008_low;
    if ((int16_t)other->field_0x0b8 < 0) {
        dir += 0x80;
    }
    if (dir >= 0x100) {
        dir -= 0x100;
    }

    int16_t other_x = other->xy[0];
    int16_t other_y = other->xy[1];

    int16_t dy_off = (int16_t)(int64_t)(g_4e9f78_dir_dy[dir] * -48.0);
    int16_t dx_off = (int16_t)(int64_t)(g_4ea778_dir_dx[dir] * -48.0);

    int16_t cell_y = (int16_t)((int16_t)(other_y - dy_off) >> 4);
    int16_t cell_x = (int16_t)((int16_t)(other_x - dx_off) >> 4);
    int32_t target_cell = (int32_t)cell_y * (int32_t)(uint32_t)g_4e368c + (int32_t)cell_x;

    if (Map_CellCrossProduct((uint32_t)self->field_0x00c, (uint32_t)other->field_0x00c, (uint32_t)target_cell) < 0) {
        dir += 0x40;
    } else {
        dir -= 0x40;
    }

    if (dir < 0) {
        dir += 0x100;
    }
    if (dir >= 0x100) {
        dir -= 0x100;
    }

    self->field_0x074 = dir;
    self->action = 0;
}

/* 0x431400 */
uint32_t Obj4490d0::Obj4490d0_ArmyUnit_431400(void)
{
    struct Obj4490d0 * self = this;
    AM_TRACE(0x431400);

    int32_t state = self->action;
    if (state >= 15 && (state <= 17 || state == 20)) {
        return (uint32_t)state;
    }

    int32_t i = 0;
    int32_t self_row = g_4e355c_cells[self->field_0x00c] >> 4;

    do {
        struct Army *army = Army_Get(i);

        for (int32_t j = 0; j < (int8_t)army->deploy_count; j++) {
            struct Vehicle *unit = army->vehicles[j];

            if (unit->field_0x068 != 1) {
                continue;
            }

            int32_t d_unit = Map_ApproxDistanceCells(unit->cell, self->field_0x00c);
            if (d_unit > (int32_t)g_4b8994) {
                continue;
            }

            int32_t unit_row = g_4e355c_cells[unit->cell] >> 4;
            int32_t row_diff = unit_row - self_row;
            if (row_diff >= 2 || row_diff <= -2) {
                continue;
            }

            int16_t dist = (int16_t)Math_AngleBetweenShortPoints(unit->coordinates, self->xy);

            uint32_t self_team = ((uint32_t)self->field_0x000 >> 26) & 7u;
            uint32_t unit_team = ((uint32_t)unit->packed_type_flags >> 26) & 7u;

            if (self_team != unit_team) {
                if (unit->requested_speed != 0 || unit->reverse_link != NULL) {
                    Obj_TurnAngleBySideTest_431320((struct Obj4490d0 *)((int32_t)(uintptr_t)self), (struct Obj4490d0 *)((int32_t)(uintptr_t)unit), 0);
                    i = 0x14;
                    break;
                }
                continue;
            }

            if (unit->collision_mode != 0) {
                if (unit->requested_speed == 0) {
                    continue;
                }
            } else if (self->vehicle != unit) {
                continue;
            }

            int32_t angle = unit->angle;
            if (unit->requested_speed < 0) {
                angle += 0x80;
                if (angle >= 0x100) {
                    angle -= 0x100;
                }
            }

            int32_t off = (int32_t)dist - angle;
            if (off < 0) {
                off = -off;
            }

            if (d_unit == (int32_t)g_4b8998) {
                int32_t t_unit = Map_ApproxDistanceCells(self->field_0x018, unit->cell);
                if (t_unit > d_unit) {
                    Obj_TurnAngleBySideTest_431320((struct Obj4490d0 *)((int32_t)(uintptr_t)self), (struct Obj4490d0 *)((int32_t)(uintptr_t)unit), 1);
                    continue;
                }
            }

            if (d_unit < (int32_t)g_4b8998) {
                Obj_TurnAngleBySideTest_431320((struct Obj4490d0 *)((int32_t)(uintptr_t)self), (struct Obj4490d0 *)((int32_t)(uintptr_t)unit), 0);
                i = 0x14;
                break;
            }

            if (off >= 0x40 || unit->requested_speed == 0) {
                Obj_TurnAngleBySideTest_431320((struct Obj4490d0 *)((int32_t)(uintptr_t)self), (struct Obj4490d0 *)((int32_t)(uintptr_t)unit), 1);
                continue;
            }

            Obj_TurnAngleBySideTest_431320((struct Obj4490d0 *)((int32_t)(uintptr_t)self), (struct Obj4490d0 *)((int32_t)(uintptr_t)unit), 0);
            i = 0x14;
            break;
        }

        i = ((struct ObjUntyped *)(i))->Army_FindNextWithFirstDwordSet();
    } while (i < 4);

    return (uint32_t)i;
}

/* 0x431420 */
uint32_t Obj4490d0::Obj4490d0_ForEachNearVehicle_431420(void)
{
    struct Obj4490d0 * self = this;
    AM_TRACE(0x431420);

    int32_t army_index = 0;
    int32_t self_height = g_4e355c_cells[self->field_0x00c] >> 4;
    do {
        struct Army *army = Army_Get(army_index);
        struct Vehicle **entry = army->vehicles;
        for (int32_t i = 0; i < (int8_t)army->deploy_count; ++i, ++entry) {
            struct Vehicle *vehicle = *entry;
            if (vehicle->field_0x068 != 1) {
                continue;
            }
            int32_t distance = Map_ApproxDistanceCells(vehicle->cell, self->field_0x00c);
            if (distance > (int32_t)g_4b8994) {
                continue;
            }
            int32_t height_delta = (g_4e355c_cells[vehicle->cell] >> 4) - self_height;
            if (height_delta <= -2 || height_delta >= 2) {
                continue;
            }

            int32_t bearing = (int16_t)Math_AngleBetweenShortPoints(vehicle->coordinates,
                                                                  self->xy);
            uint32_t self_team = OBJID_ARMY_PLUS1(self->field_0x000);
            uint32_t vehicle_team = OBJID_ARMY_PLUS1(vehicle->packed_type_flags);
            struct Obj4490d0 *other = (struct Obj4490d0 *)vehicle;

            if (self_team == vehicle_team) {
                if (vehicle->collision_mode == 0) {
                    if (self->vehicle != vehicle) {
                        continue;
                    }
                } else if (vehicle->requested_speed == 0) {
                    continue;
                }

                int32_t facing = vehicle->angle;
                if (vehicle->requested_speed < 0) {
                    facing += 128;
                    if (facing >= 256) {
                        facing -= 256;
                    }
                }
                int32_t angle_delta = bearing - facing;
                if (angle_delta < 0) {
                    angle_delta = -angle_delta;
                }

                if (distance == (int32_t)g_4b8998) {
                    int32_t previous_distance =
                        Map_ApproxDistanceCells(self->field_0x018, vehicle->cell);
                    if (previous_distance > distance) {
                        Obj_TurnAngleBySideTest_431320(self, other, 1);
                        continue;
                    }
                }
                if (distance >= (int32_t)g_4b8998
                    && (angle_delta >= 64 || vehicle->requested_speed == 0)) {
                    Obj_TurnAngleBySideTest_431320(self, other, 1);
                    continue;
                }
            } else if (vehicle->requested_speed == 0 && vehicle->reverse_link == NULL) {
                continue;
            }

            Obj_TurnAngleBySideTest_431320(self, other, 0);
            army_index = 20;
            break;
        }
        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextWithFirstDwordSet();
    } while (army_index < 4);

    return (uint32_t)army_index;
}
