#include <windows.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/081_misc_43e2f0.h"

/* 0x43e2f0 */
void Table691a10_BuildLineStepDeltaLists(void)
{
    uint32_t origin;
    int16_t *tmp_buf;
    int16_t *cur_ptr;
    int32_t radius;
    int32_t dx;
    uint32_t total_count = 0;
    uint32_t byte_size;
    int16_t *final_buf;

    AM_TRACE(0x43e2f0);

    origin = ((uint32_t)g_4e368c + 1U) * 100U;

    {
        uint32_t r1 = g_4b432c + 1U;
        uint32_t radius_sq_4 = (r1 * r1) << 2;
        g_691a0c = (uint32_t)((int32_t)radius_sq_4 / 2);
    }

    tmp_buf = (int16_t *)(uintptr_t)lib_malloc(0x53020U);
    cur_ptr = tmp_buf;
    radius = (int32_t)g_4b432c;
    dx = (int32_t)(-(uint32_t)radius);

    if (dx <= radius) {
        do {
            int32_t dy = 0;
            if (radius >= 0) {
                do {
                    uint32_t width = (uint32_t)g_4e368c;
                    uint32_t target = (uint32_t)dy * width + (uint32_t)dx + origin;
                    if (target > origin) {
                        uint32_t origin_y = origin / width;
                        uint32_t target_y = target / width;
                        uint32_t target_x = target % width;
                        uint32_t origin_x = origin % width;
                        uint32_t index = target_x
                            + ((target_y - origin_y) * ((uint32_t)radius + 1U)) * 2U
                            - origin_x
                            + (uint32_t)radius;
                        int32_t count;

                        ((uint32_t *)a_691a10)[index] = total_count;
                        count = Map_BuildLineStepDeltas(origin, target, cur_ptr);
                        radius = (int32_t)g_4b432c;
                        total_count += (uint32_t)count;
                        cur_ptr += count;
                    }
                    dy = (int32_t)((uint32_t)dy + 1U);
                } while (dy <= radius);
            }
            dx = (int32_t)((uint32_t)dx + 1U);
        } while (dx <= radius);
    }

    byte_size = total_count * 2U + 4U;
    final_buf = (int16_t *)(uintptr_t)lib_malloc(byte_size);
    g_lineStepDeltaLists = (uint32_t)(uintptr_t)final_buf;
    memcpy(final_buf, tmp_buf, byte_size);
    lib_free(tmp_buf);
}

/* 0x43e440 */
AM_FASTCALL int32_t Map_BuildLineStepDeltas(uint32_t arg_1, uint32_t arg_2, int16_t *arg_3)
{
    AM_TRACE(0x43e440);

    uint32_t width = g_4e368c;
    uint32_t x1 = arg_1 % width;
    uint32_t y1 = arg_1 / width;
    uint32_t x2 = arg_2 % width;
    uint32_t y2 = arg_2 / width;

    if (arg_1 == arg_2) {
        arg_3[0] = 0;
        return 1;
    }

    int32_t dx = (int32_t)(x2 - x1);
    int32_t dy = (int32_t)(y2 - y1);
    int32_t abs_dx = (dx < 0) ? (int32_t)(-(uint32_t)dx) : dx;
    int32_t abs_dy = (dy < 0) ? (int32_t)(-(uint32_t)dy) : dy;

    uint32_t prev = arg_1;
    int32_t count = 0;

    if (abs_dx >= abs_dy) {
        int32_t step_x = (dx > 0) ? 1 : -1;
        if (abs_dx >= 1) {
            uint32_t x = x1;
            uint32_t acc = 0;
            count = abs_dx;
            for (int32_t i = 0; i < abs_dx; i++) {
                x += (uint32_t)step_x;
                acc += (uint32_t)dy;
                uint32_t cur = ((uint32_t)((int32_t)acc / abs_dx) + y1) * (uint32_t)g_4e368c + x;
                arg_3[i] = (int16_t)(cur - prev);
                prev = cur;
            }
        }
    } else {
        int32_t step_y = (dy > 0) ? 1 : -1;
        if (abs_dy >= 1) {
            uint32_t y = y1;
            uint32_t acc = 0;
            count = abs_dy;
            for (int32_t i = 0; i < abs_dy; i++) {
                acc += (uint32_t)dx;
                y += (uint32_t)step_y;
                uint32_t cur = (uint32_t)((int32_t)acc / abs_dy) + x1 + (uint32_t)g_4e368c * y;
                arg_3[i] = (int16_t)(cur - prev);
                prev = cur;
            }
        }
    }

    arg_3[count - 1] = 0;
    return count + 1;
}

/* 0x43e5d0 */
uint32_t Ptr6968b0_FreeAndClear(void)
{
    AM_TRACE(0x43e5d0);
    uint32_t *ptr = &g_lineStepDeltaLists;
    if (*ptr) {
        lib_free((void *)*ptr);
        *ptr = 0;
    }
    return 0;
}
