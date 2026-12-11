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

#include "hybrid/013_map_2.h"

/* 0x40db10 */
void Map_BuildCellPositionTable_40db10(void)
{
    AM_TRACE(0x40db10);
    int32_t i;
    uint32_t cell;

    for (i = 0; i < 256; i++) {
        g_4e36a0_entries[i].x = 0;
        g_4e36a0_entries[i].y = 0;
    }

    if (g_4e354c != 0) {
        for (cell = 0; cell < g_6083c8; cell++) {
            uint8_t mask = ((const uint8_t *)g_4e354c)[cell];
            if (mask == 0)
                continue;
            for (i = 0; i < 8; i++) {
                if (mask & (1 << i)) {
                    struct Rec4e36a0 *e = &g_4e36a0_entries[i];
                    if (((struct ObjUntyped *)((int16_t)(e->y >> 4) * (int32_t)g_4e368c
                                  + (int16_t)(e->x >> 4)))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0) {
                        e->x = (int16_t)((cell % g_4e368c) << 4);
                        e->y = (int16_t)((cell / g_4e368c) << 4);
                    }
                }
            }
        }
    }

    if (g_4e3550 != 0) {
        for (cell = 0; cell < g_6083c8; cell++) {
            int32_t n = ((const uint8_t *)g_4e3550)[cell];
            if (n >= 8) {
                struct Rec4e36a0 *e = &g_4e36a0_entries[n];
                if (((struct ObjUntyped *)((int16_t)(e->y >> 4) * (int32_t)g_4e368c
                              + (int16_t)(e->x >> 4)))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0) {
                    e->x = (int16_t)((cell % g_4e368c) << 4);
                    e->y = (int16_t)((cell / g_4e368c) << 4);
                }
            }
        }
    }
}

/* 0x40dc90 */
int32_t AM_FASTCALL MapPadPosition_Read_40dc90(int32_t arg_1, void *arg_2)
{
    AM_TRACE(0x40dc90);

    int16_t val1 = ((int16_t *)((uint8_t *)a_4e36a0 + arg_1 * 4))[0];
    ((int16_t *)arg_2)[0] = val1;
    int16_t val2 = ((int16_t *)((uint8_t *)a_4e36a2 + arg_1 * 4))[0];
    ((int16_t *)arg_2)[1] = val2;

    int32_t eax = (val1 == 0) ? -1 : 0;
    return eax;
}
