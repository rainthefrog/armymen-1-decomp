#include <windows.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"

/* 0x431320 */
void AM_FASTCALL Unit_TurnAcrossVehicleDirection(struct Sarge *unit, struct Sarge *vehicle, int32_t hold_position)
{

    if (hold_position != 0) {
        unit->action = 0x13;
        return;
    }

    int32_t target_direction = (int32_t)vehicle->direction;
    if ((int16_t)vehicle->movement_speed < 0) {
        target_direction += 0x80;
    }
    if (target_direction >= 0x100) {
        target_direction -= 0x100;
    }

    int16_t vehicle_x = vehicle->xy[0];
    int16_t vehicle_y = vehicle->xy[1];

    int16_t direction_offset_y = (int16_t)(int64_t)(g_directionY[target_direction] * -48.0);
    int16_t direction_offset_x = (int16_t)(int64_t)(g_directionX[target_direction] * -48.0);

    int16_t projected_cell_y = (int16_t)((int16_t)(vehicle_y - direction_offset_y) >> 4);
    int16_t projected_cell_x = (int16_t)((int16_t)(vehicle_x - direction_offset_x) >> 4);
    int32_t projected_cell = (int32_t)projected_cell_y * (int32_t)(uint32_t)g_mapCellWidth + (int32_t)projected_cell_x;

    if (Map_CrossCellVectors((uint32_t)unit->cell, (uint32_t)vehicle->cell, (uint32_t)projected_cell) < 0) {
        target_direction += 0x40;
    } else {
        target_direction -= 0x40;
    }

    if (target_direction < 0) {
        target_direction += 0x100;
    }
    if (target_direction >= 0x100) {
        target_direction -= 0x100;
    }

    unit->move_heading = target_direction;
    unit->action = 0;
}

/* 0x431400 */
uint32_t Sarge::Unit_CheckActionAndAvoidVehicles(void)
{
    struct Sarge * self = this;

    int32_t current_action = self->action;
    if (current_action >= 15 && (current_action <= 17 || current_action == 20)) {
        return (uint32_t)current_action;
    }

    int32_t army_index = 0;
    int32_t unit_cell_height = g_cellTerrainBytes[self->cell] >> 4;

    do {
        struct Army *army = Army_Get(army_index);

        for (int32_t j = 0; j < (int8_t)army->vehicle_count; j++) {
            struct Vehicle *unit = army->vehicles[j];

            if (unit->deployment_state != 1) {
                continue;
            }

            int32_t vehicle_distance = Map_ApproximateCellDistance(unit->cell_index, self->cell);
            if (vehicle_distance > (int32_t)g_vehicleDangerRange) {
                continue;
            }

            int32_t vehicle_cell_height = g_cellTerrainBytes[unit->cell_index] >> 4;
            int32_t cell_height_delta = vehicle_cell_height - unit_cell_height;
            if (cell_height_delta >= 2 || cell_height_delta <= -2) {
                continue;
            }

            int16_t vehicle_bearing = (int16_t)Math_GetPointAngle(unit->position, self->xy);

            uint32_t unit_army = ((uint32_t)self->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U;
            uint32_t vehicle_army = ((uint32_t)unit->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U;

            if (unit_army != vehicle_army) {
                if (unit->requested_speed != 0 || unit->driver != NULL) {
                    Unit_TurnAcrossVehicleDirection((struct Sarge *)((int32_t)(uintptr_t)self), (struct Sarge *)((int32_t)(uintptr_t)unit), 0);
                    army_index = 0x14;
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

            int32_t vehicle_direction = unit->direction;
            if (unit->requested_speed < 0) {
                vehicle_direction += 0x80;
                if (vehicle_direction >= 0x100) {
                    vehicle_direction -= 0x100;
                }
            }

            int32_t direction_delta = (int32_t)vehicle_bearing - vehicle_direction;
            if (direction_delta < 0) {
                direction_delta = -direction_delta;
            }

            if (vehicle_distance == (int32_t)g_vehicleStandoffRange) {
                int32_t previous_distance = Map_ApproximateCellDistance(self->previous_cell, unit->cell_index);
                if (previous_distance > vehicle_distance) {
                    Unit_TurnAcrossVehicleDirection((struct Sarge *)((int32_t)(uintptr_t)self), (struct Sarge *)((int32_t)(uintptr_t)unit), 1);
                    continue;
                }
            }

            if (vehicle_distance < (int32_t)g_vehicleStandoffRange) {
                Unit_TurnAcrossVehicleDirection((struct Sarge *)((int32_t)(uintptr_t)self), (struct Sarge *)((int32_t)(uintptr_t)unit), 0);
                army_index = 0x14;
                break;
            }

            if (direction_delta >= 0x40 || unit->requested_speed == 0) {
                Unit_TurnAcrossVehicleDirection((struct Sarge *)((int32_t)(uintptr_t)self), (struct Sarge *)((int32_t)(uintptr_t)unit), 1);
                continue;
            }

            Unit_TurnAcrossVehicleDirection((struct Sarge *)((int32_t)(uintptr_t)self), (struct Sarge *)((int32_t)(uintptr_t)unit), 0);
            army_index = 0x14;
            break;
        }

        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextActive();
    } while (army_index < ARMY_COUNT);

    return (uint32_t)army_index;
}

/* 0x431420 */
uint32_t Sarge::Unit_AvoidNearbyVehicles(void)
{
    struct Sarge * unit = this;

    int32_t army_index = 0;
    int32_t unit_cell_height = g_cellTerrainBytes[unit->cell] >> 4;
    do {
        struct Army *army = Army_Get(army_index);
        struct Vehicle **entry = army->vehicles;
        for (int32_t i = 0; i < (int8_t)army->vehicle_count; ++i, ++entry) {
            struct Vehicle *vehicle = *entry;
            if (vehicle->deployment_state != 1) {
                continue;
            }
            int32_t vehicle_distance = Map_ApproximateCellDistance(vehicle->cell_index, unit->cell);
            if (vehicle_distance > (int32_t)g_vehicleDangerRange) {
                continue;
            }
            int32_t cell_height_delta = (g_cellTerrainBytes[vehicle->cell_index] >> 4) - unit_cell_height;
            if (cell_height_delta <= -2 || cell_height_delta >= 2) {
                continue;
            }

            int32_t bearing = (int16_t)Math_GetPointAngle(vehicle->position,
                                                                  unit->xy);
            uint32_t unit_army = OBJID_ARMY_PLUS1(unit->object_id);
            uint32_t vehicle_army = OBJID_ARMY_PLUS1(vehicle->object_id);
            struct Sarge *other = (struct Sarge *)vehicle;

            if (unit_army == vehicle_army) {
                if (vehicle->collision_mode == 0) {
                    if (unit->vehicle != vehicle) {
                        continue;
                    }
                } else if (vehicle->requested_speed == 0) {
                    continue;
                }

                int32_t vehicle_direction = vehicle->direction;
                if (vehicle->requested_speed < 0) {
                    vehicle_direction += 128;
                    if (vehicle_direction >= 256) {
                        vehicle_direction -= 256;
                    }
                }
                int32_t direction_delta = bearing - vehicle_direction;
                if (direction_delta < 0) {
                    direction_delta = -direction_delta;
                }

                if (vehicle_distance == (int32_t)g_vehicleStandoffRange) {
                    int32_t previous_distance =
                        Map_ApproximateCellDistance(unit->previous_cell, vehicle->cell_index);
                    if (previous_distance > vehicle_distance) {
                        Unit_TurnAcrossVehicleDirection(unit, other, 1);
                        continue;
                    }
                }
                if (vehicle_distance >= (int32_t)g_vehicleStandoffRange
                    && (direction_delta >= 64 || vehicle->requested_speed == 0)) {
                    Unit_TurnAcrossVehicleDirection(unit, other, 1);
                    continue;
                }
            } else if (vehicle->requested_speed == 0 && vehicle->driver == NULL) {
                continue;
            }

            Unit_TurnAcrossVehicleDirection(unit, other, 0);
            army_index = 20;
            break;
        }
        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextActive();
    } while (army_index < ARMY_COUNT);

    return (uint32_t)army_index;
}
