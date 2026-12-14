#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x4157e0 */
void AnimationSequenceTable::CommandList_Check(void)
{
    struct AnimationSequenceTable * sequence_table = this;
    int32_t count = sequence_table->entry_count;
    struct AnimationSequenceEntry *entry = sequence_table->entries;

    for (int32_t i = 0; i < count; ++i, ++entry) {
        struct AnimationSequence *seq = entry->sequence;
        if (seq != NULL && seq->command_count > 32) {
            Dialog_ShowError(g_commandCountError, i);
        }
    }
}

/* 0x415830 */
void ObjUntyped::SequenceTable_ForwardCommandValidation(void)
{
    int32_t validation_context = (int32_t)this;
    ((struct AnimationSequenceTable *)((void *)((struct Game *)(validation_context))->boot_camp_active))->CommandList_Check();
}

/* 0x415840 */
uint32_t AM_FASTCALL Vehicle_TurnTurret(struct Vehicle *vehicle, int32_t turn_command, int32_t reference_angle)
{

    struct Sprite *sprites = vehicle->sprites;

    if ((int32_t)vehicle->turret_timer_ms >= 60) {
        int32_t angle = vehicle->turret_angle;
        int32_t dx, dy;

        vehicle->turret_timer_ms = 0;
        dx = g_mouseDeltaX;
        if (g_mouseDeltaRotate != 0 && dx != 0) {
            if (dx > 8)
                angle -= 8;
            else if (dx < -8)
                angle += 8;
            else
                angle -= dx;
        } else {
            dy = g_mouseDeltaY;
            if (dx == 0 && dy == 0) {
                switch (turn_command) {
                case 1: angle += 8; break;
                case 2: angle -= 8; break;
                case 5: angle += 2; break;
                case 6: angle -= 2; break;
                case 7: angle += 1; break;
                case 8: angle -= 1; break;
                default:
                    angle = (int32_t)((uint32_t)angle + (uint32_t)turn_command - 1000u);
                    break;
                }
            } else {
                int32_t mouse_x_magnitude = dx < 0 ? (int32_t)(0u - (uint32_t)dx) : dx;
                int32_t mouse_y_magnitude = dy < 0 ? (int32_t)(0u - (uint32_t)dy) : dy;

                if (mouse_y_magnitude <= mouse_x_magnitude && dx != 0) {
                    if (angle >= 0xda || angle <= 0x26)
                        angle -= dx;
                    else if (angle >= 0x5a && angle <= 0xa6)
                        angle += dx;
                    else if (angle > 0x40 && angle < 0xc0)
                        angle += dx >> 1;
                    else
                        angle -= dx >> 1;
                }
                if (dy != 0) {
                    if (angle >= 0x9a && angle <= 0xe6)
                        angle -= dy;
                    else if (angle >= 0x1c && angle <= 0x66)
                        angle += dy;
                    else if (angle >= 0x80)
                        angle -= dy >> 1;
                    else
                        angle += dy >> 1;
                }
            }
        }

        angle = ((struct ObjUntyped *)(angle))->Math_WrapAngle();

        g_turretTurnElapsedMs += g_game->frame_delta_ms;
        if ((int32_t)g_turretTurnElapsedMs > 120)
            g_turretTurnElapsedMs = 1;

        if (OBJID_SUBTYPE(vehicle->object_id) == VEHICLE_HALFTRACK) {
            int32_t angle_gap = angle - reference_angle;
            if (angle_gap < 0)
                angle_gap = (int32_t)(0u - (uint32_t)angle_gap);
            if (angle_gap > 0x20 && angle_gap < 0xe0)
                return 0;
        }

        vehicle->turret_angle = (int16_t)angle;
        Sprite_QueueTargetAngle(&sprites[1], angle);
    }

    return 1;
}

/* 0x415a20 */
uint32_t AM_FASTCALL Vehicle_IntegrateTurretTurn(struct Vehicle *vehicle, uint32_t turn_input)
{
    int32_t scaled_turn_input = (int32_t)(((uint32_t)g_game->frame_delta_ms * turn_input) << 3);
    int32_t angle_delta = (int32_t)((double)scaled_turn_input * *(const double *)am_addr_0x4a08d0);

    int32_t unwrapped_angle = (int32_t)vehicle->turret_angle - angle_delta;
    uint32_t wrapped = (uint32_t)((struct ObjUntyped *)(unwrapped_angle))->Math_WrapAngle();
    vehicle->turret_angle = (int16_t)wrapped;
    Sprite_QueueTargetAngle(vehicle->sprites + 1, (int32_t)wrapped);
    return wrapped;
}

/* 0x415a80 */
uint32_t AM_FASTCALL Vehicle_AdjustAngleDelta(int32_t vehicle_pointer, uint32_t turn_command)
{
    struct Vehicle *obj = (struct Vehicle *)(uintptr_t)vehicle_pointer;

    if ((int32_t)obj->steering_timer_ms < 60)
        return 0;

    int32_t value = obj->angle_delta;
    obj->steering_timer_ms = 0;
    switch (turn_command) {
    case 1:
        value += 8;
        break;
    case 2:
        value -= 8;
        break;
    case 5:
        value += 2;
        break;
    case 6:
        value -= 2;
        break;
    }
    obj->angle_delta = (int16_t)value;
    return (uint32_t)value;
}

/* 0x415af0 */
void AM_FASTCALL Vehicle_RampRequestedSpeed(struct Vehicle *vehicle, int32_t throttle_request)
{
    int32_t target_speed;
    uint32_t speed_step;

    if (throttle_request >= 0) {
        target_speed = (int32_t)((uint32_t)(int32_t)vehicle->forward_speed_limit * (uint32_t)throttle_request) / 1000;
    } else {
        target_speed = (int32_t)((uint32_t)(int32_t)vehicle->reverse_speed_limit * (uint32_t)throttle_request) / -1000;
    }
    if (g_controlInputBits & 0x100) {
        target_speed >>= 1;
    }

    if (target_speed > 0) {
        if (vehicle->requested_speed < 0) {
            speed_step = ((uint32_t)g_game->frame_delta_ms << 4) / (uint32_t)vehicle->deceleration_divisor;
            vehicle->requested_speed += (int16_t)speed_step;
            if (vehicle->requested_speed > 0) {
                vehicle->requested_speed = 0;
            }
        } else if (vehicle->requested_speed < target_speed) {
            speed_step = ((uint32_t)g_game->frame_delta_ms << 4) / (uint32_t)vehicle->acceleration_divisor;
            vehicle->requested_speed += (int16_t)speed_step;
        } else if (vehicle->requested_speed > target_speed) {
            speed_step = ((uint32_t)g_game->frame_delta_ms << 4) / (uint32_t)vehicle->deceleration_divisor;
            vehicle->requested_speed -= (int16_t)speed_step;
            if (vehicle->requested_speed < target_speed) {
                vehicle->requested_speed = (int16_t)target_speed;
            }
            return;
        } else {
            return;
        }
        if (vehicle->requested_speed > target_speed) {
            vehicle->requested_speed = (int16_t)target_speed;
        }
    } else if (target_speed < 0) {
        if (vehicle->requested_speed > 0) {
            speed_step = ((uint32_t)g_game->frame_delta_ms << 4) / (uint32_t)vehicle->deceleration_divisor;
            vehicle->requested_speed -= (int16_t)speed_step;
            if (vehicle->requested_speed < 0) {
                vehicle->requested_speed = 0;
            }
        } else if (vehicle->requested_speed > target_speed) {
            speed_step = ((uint32_t)g_game->frame_delta_ms << 4) / (uint32_t)vehicle->reverse_acceleration_divisor;
            vehicle->requested_speed -= (int16_t)speed_step;
        } else if (vehicle->requested_speed < target_speed) {
            speed_step = ((uint32_t)g_game->frame_delta_ms << 4) / (uint32_t)vehicle->deceleration_divisor;
            vehicle->requested_speed += (int16_t)speed_step;
            if (vehicle->requested_speed > target_speed) {
                vehicle->requested_speed = (int16_t)target_speed;
            }
            return;
        } else {
            return;
        }
        if (vehicle->requested_speed < target_speed) {
            vehicle->requested_speed = (int16_t)target_speed;
        }
    } else {
        speed_step = ((uint32_t)g_game->frame_delta_ms << 4) / (uint32_t)vehicle->deceleration_divisor;
        if (vehicle->requested_speed > 0) {
            vehicle->requested_speed -= (int16_t)speed_step;
            if (vehicle->requested_speed < 0) {
                vehicle->requested_speed = 0;
            }
        } else if (vehicle->requested_speed < 0) {
            vehicle->requested_speed += (int16_t)speed_step;
            if (vehicle->requested_speed > 0) {
                vehicle->requested_speed = 0;
            }
        }
    }
}

/* 0x415cb0 */
uint32_t AM_FASTCALL Vehicle_ApplySpeedMode(struct Vehicle *vehicle, int32_t movement_mode)
{

    uint32_t speed_result = g_game->frame_delta_ms;
    uint32_t division_scratch;
    uint32_t speed_step;
    struct Sprite *sprite = vehicle->sprites;

    if (movement_mode == 0x51) {
        uint32_t scaled_elapsed_ms = speed_result << 4;
        uint32_t speed_divisor = (uint32_t)vehicle->deceleration_divisor;

        speed_step = scaled_elapsed_ms / speed_divisor;
        division_scratch = scaled_elapsed_ms % speed_divisor;
        division_scratch = (division_scratch & 0xffff0000u) | (uint16_t)vehicle->requested_speed;
        if ((int16_t)division_scratch >= 0) {
            if ((int16_t)division_scratch <= 0)
                return speed_step;
            division_scratch -= speed_step;
            vehicle->requested_speed = (int16_t)division_scratch;
            if ((int16_t)division_scratch >= 0)
                return speed_step;
            vehicle->requested_speed = 0;
            return speed_step;
        }
        speed_result = speed_step + division_scratch;
        vehicle->requested_speed = (int16_t)speed_result;
        if ((int16_t)speed_result <= 0)
            return speed_result;
        vehicle->requested_speed = 0;
        return speed_result;
    }

    if (movement_mode == 4) {
        uint32_t scaled_elapsed_ms = speed_result << 4;
        uint32_t speed_divisor = (uint32_t)(sprite->speed < 0
            ? vehicle->reverse_acceleration_divisor : vehicle->deceleration_divisor);

        speed_step = scaled_elapsed_ms / speed_divisor;
        division_scratch = scaled_elapsed_ms % speed_divisor;
        division_scratch = (division_scratch & 0xffff0000u) | (uint16_t)vehicle->reverse_speed_limit;
        vehicle->requested_speed -= (int16_t)speed_step;
        if (vehicle->requested_speed > (int16_t)division_scratch)
            speed_result = (speed_result & 0xffff0000u) | (uint16_t)vehicle->requested_speed;
        else
            speed_result = division_scratch;
        vehicle->requested_speed = (int16_t)speed_result;
        return speed_result;
    }

    if (movement_mode == 3) {
        uint32_t scaled_elapsed_ms = speed_result << 4;
        uint32_t speed_divisor = (uint32_t)(sprite->speed >= 0
            ? vehicle->acceleration_divisor : vehicle->deceleration_divisor);

        speed_step = scaled_elapsed_ms / speed_divisor;
        division_scratch = scaled_elapsed_ms % speed_divisor;
        division_scratch = (division_scratch & 0xffff0000u) | (uint16_t)vehicle->forward_speed_limit;
        vehicle->requested_speed += (int16_t)speed_step;
        speed_result = vehicle->requested_speed;
        if ((int16_t)speed_result >= (int16_t)division_scratch)
            speed_result = division_scratch;
        vehicle->requested_speed = (int16_t)speed_result;
        return speed_result;
    }

    return speed_result;
}

/* 0x415dc0 */
uint32_t Vehicle_Nop1(void)
{
    return 0;
}

/* 0x415dd0 */
uint32_t Table_CopyColumnsToRows(void)
{
    const uint16_t (*source)[4] = (const uint16_t (*)[4])g_sourceColumns;
    uint16_t (*destination)[16] = (uint16_t (*)[16])g_destinationRows;
    static const unsigned int source_columns[] = {2, 0, 1, 1};

    for (unsigned int row = 0; row < 4; ++row) {
        for (unsigned int entry = 0; entry < 16; ++entry) {
            destination[row][entry] = source[entry][source_columns[row]];
        }
    }

    return 1;
}

/* 0x415e70 */
uint32_t Vehicle_Nop2(void)
{
    return 0;
}
