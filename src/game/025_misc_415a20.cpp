#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/025_misc_415a20.h"

/* 0x415a20 */
uint32_t AM_FASTCALL Obj416430_UpdateAngle_415a20(struct Vehicle *obj, uint32_t count)
{
    AM_TRACE(0x415a20);
    int32_t scaled = (int32_t)(((uint32_t)g_game->frame_delta_ms * count) << 3);
    int32_t converted = (int32_t)((double)scaled * *(const double *)0x4a08d0);

    int32_t angle = (int32_t)obj->turret_facing_angle - converted;
    uint32_t wrapped = (uint32_t)((struct ObjUntyped *)(angle))->Math_Mod256_414160();
    obj->turret_facing_angle = (int16_t)wrapped;
    ObjE4_SetFieldA0_4146c0(obj->sprite + 1, (int32_t)wrapped);
    return wrapped;
}

/* 0x415a80 */
uint32_t AM_FASTCALL Obj_AdjustFieldBcByCodeAfter0x3cTicks_415a80(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x415a80);
    struct Vehicle *obj = (struct Vehicle *)(uintptr_t)arg_1;

    if ((int32_t)obj->incremented_timer_ms < 60)
        return 0;

    int32_t value = obj->angle_delta;
    obj->incremented_timer_ms = 0;
    switch (arg_2) {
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
void AM_FASTCALL Obj_RampSpeedWordB8TowardTarget(struct Vehicle *self_, int32_t request)
{
    AM_TRACE(0x415af0);
    int32_t target;
    uint32_t step;

    if (request >= 0) {
        target = (int32_t)((uint32_t)(int32_t)self_->forward_speed_limit * (uint32_t)request) / 1000;
    } else {
        target = (int32_t)((uint32_t)(int32_t)self_->reverse_speed_limit * (uint32_t)request) / -1000;
    }
    if (g_controlInputBits & 0x100) {
        target >>= 1;
    }

    if (target > 0) {
        if (self_->requested_speed < 0) {
            step = ((uint32_t)g_game->frame_delta_ms << 4) / (uint32_t)self_->deceleration_divisor;
            self_->requested_speed += (int16_t)step;
            if (self_->requested_speed > 0) {
                self_->requested_speed = 0;
            }
        } else if (self_->requested_speed < target) {
            step = ((uint32_t)g_game->frame_delta_ms << 4) / (uint32_t)self_->acceleration_divisor;
            self_->requested_speed += (int16_t)step;
        } else if (self_->requested_speed > target) {
            step = ((uint32_t)g_game->frame_delta_ms << 4) / (uint32_t)self_->deceleration_divisor;
            self_->requested_speed -= (int16_t)step;
            if (self_->requested_speed < target) {
                self_->requested_speed = (int16_t)target;
            }
            return;
        } else {
            return;
        }
        if (self_->requested_speed > target) {
            self_->requested_speed = (int16_t)target;
        }
    } else if (target < 0) {
        if (self_->requested_speed > 0) {
            step = ((uint32_t)g_game->frame_delta_ms << 4) / (uint32_t)self_->deceleration_divisor;
            self_->requested_speed -= (int16_t)step;
            if (self_->requested_speed < 0) {
                self_->requested_speed = 0;
            }
        } else if (self_->requested_speed > target) {
            step = ((uint32_t)g_game->frame_delta_ms << 4) / (uint32_t)self_->mode_divisor;
            self_->requested_speed -= (int16_t)step;
        } else if (self_->requested_speed < target) {
            step = ((uint32_t)g_game->frame_delta_ms << 4) / (uint32_t)self_->deceleration_divisor;
            self_->requested_speed += (int16_t)step;
            if (self_->requested_speed > target) {
                self_->requested_speed = (int16_t)target;
            }
            return;
        } else {
            return;
        }
        if (self_->requested_speed < target) {
            self_->requested_speed = (int16_t)target;
        }
    } else {
        step = ((uint32_t)g_game->frame_delta_ms << 4) / (uint32_t)self_->deceleration_divisor;
        if (self_->requested_speed > 0) {
            self_->requested_speed -= (int16_t)step;
            if (self_->requested_speed < 0) {
                self_->requested_speed = 0;
            }
        } else if (self_->requested_speed < 0) {
            self_->requested_speed += (int16_t)step;
            if (self_->requested_speed > 0) {
                self_->requested_speed = 0;
            }
        }
    }
}

/* 0x415cb0 */
uint32_t AM_FASTCALL Obj_UpdateSpeedWordB8ByMode(struct Vehicle *self, int32_t mode)
{
    AM_TRACE(0x415cb0);

    uint32_t eax = g_game->frame_delta_ms;
    uint32_t edx;
    uint32_t quotient;
    struct ObjE4 *sprite = self->sprite;

    if (mode == 0x51) {
        uint32_t value = eax << 4;
        uint32_t divisor = (uint32_t)self->deceleration_divisor;

        quotient = value / divisor;
        edx = value % divisor;
        edx = (edx & 0xffff0000u) | (uint16_t)self->requested_speed;
        if ((int16_t)edx >= 0) {
            if ((int16_t)edx <= 0)
                return quotient;
            edx -= quotient;
            self->requested_speed = (int16_t)edx;
            if ((int16_t)edx >= 0)
                return quotient;
            self->requested_speed = 0;
            return quotient;
        }
        eax = quotient + edx;
        self->requested_speed = (int16_t)eax;
        if ((int16_t)eax <= 0)
            return eax;
        self->requested_speed = 0;
        return eax;
    }

    if (mode == 4) {
        uint32_t value = eax << 4;
        uint32_t divisor = (uint32_t)(sprite->speed < 0
            ? self->mode_divisor : self->deceleration_divisor);

        quotient = value / divisor;
        edx = value % divisor;
        edx = (edx & 0xffff0000u) | (uint16_t)self->reverse_speed_limit;
        self->requested_speed -= (int16_t)quotient;
        if (self->requested_speed > (int16_t)edx)
            eax = (eax & 0xffff0000u) | (uint16_t)self->requested_speed;
        else
            eax = edx;
        self->requested_speed = (int16_t)eax;
        return eax;
    }

    if (mode == 3) {
        uint32_t value = eax << 4;
        uint32_t divisor = (uint32_t)(sprite->speed >= 0
            ? self->acceleration_divisor : self->deceleration_divisor);

        quotient = value / divisor;
        edx = value % divisor;
        edx = (edx & 0xffff0000u) | (uint16_t)self->forward_speed_limit;
        self->requested_speed += (int16_t)quotient;
        eax = self->requested_speed;
        if ((int16_t)eax >= (int16_t)edx)
            eax = edx;
        self->requested_speed = (int16_t)eax;
        return eax;
    }

    return eax;
}

/* 0x415dc0 */
uint32_t Nop_415dc0(void)
{
    AM_TRACE(0x415dc0);
    return 0;
}

/* 0x415dd0 */
uint32_t Table4f7330_LoadFromTable4fe9f4(void)
{
    AM_TRACE(0x415dd0);
    const uint16_t (*source)[4] = (const uint16_t (*)[4])a_4fe9f4;
    uint16_t (*destination)[16] = (uint16_t (*)[16])a_4f7330;
    static const unsigned int source_columns[] = {2, 0, 1, 1};

    for (unsigned int row = 0; row < 4; ++row) {
        for (unsigned int entry = 0; entry < 16; ++entry) {
            destination[row][entry] = source[entry][source_columns[row]];
        }
    }

    return 1;
}

/* 0x415e70 */
uint32_t fn_415e70(void)
{
    AM_TRACE(0x415e70);
    return 0;
}
