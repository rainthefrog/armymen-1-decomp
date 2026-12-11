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

#include "hybrid/078_misc_43b2c0.h"

/* 0x43b2c0 */
uint32_t ObjUntyped::Table4e3564_IsByteAtLeast696840(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x43b2c0);
    uint8_t val = *(uint8_t *)(arg_1 + g_cellMaxObjValueBytes);
    uint32_t cmp_val = g_696840;
    uint32_t result = (val >= cmp_val);
    return result;
}

/* 0x43b2e0 */
int32_t AM_FASTCALL Obj_CheckDistanceBandThenTraceLine(struct Weapon *weapon, struct ObjHead *shooter, uint32_t target_cell)
{
    int32_t kind;
    int32_t max_range;
    int32_t min_range;
    int32_t dist;
    uint32_t buf[1000];
    int32_t blocked;
    uint32_t count;
    int32_t i;

    AM_TRACE(0x43b2e0);

    kind = weapon->kind;
    max_range = (int32_t)((struct ObjUntyped *)(shooter))->Obj_Kind2SlotsMaxOrTable50504eShort_427b50();
    min_range = ((struct ObjUntyped *)(kind))->Table50504c_GetShort_445c50();
    dist = (int32_t)((uint32_t)Map_ApproxDistanceCells((uint32_t)shooter->field_0x00c, target_cell) << 4);

    if (dist > max_range) {
        return -1;
    }
    if (dist < min_range) {
        return -2;
    }
    if (kind == 2 || kind == 5) {
        return 1;
    }

    g_696840 = (uint32_t)((struct ObjHead *)(shooter))->ObjHead_40bd90();

    blocked = 0;
    count = Grid_TraceLineCells((uint32_t)shooter->field_0x00c, target_cell, buf);
    i = (int32_t)(count - 1U);
    if (i > 1) {
        do {
            if (((struct ObjUntyped *)((int32_t)buf[i]))->Table4e3564_IsByteAtLeast696840() != 0) {
                blocked = 1;
                break;
            }
            i--;
        } while (i > 1);
    }

    if (blocked == 1) {
        blocked = 0;
        count = Grid_TraceLineCells(target_cell, (uint32_t)shooter->field_0x00c, buf);
        i = (int32_t)(count - 1U);
        if (i > 1) {
            do {
                if (((struct ObjUntyped *)((int32_t)buf[i]))->Table4e3564_IsByteAtLeast696840() != 0) {
                    blocked = 1;
                    break;
                }
                i--;
            } while (i > 1);
        }
    }

    return (blocked != 1) ? 1 : 0;
}

/* 0x43b430 */
uint32_t Buf6968ac_AllocZeroed(void)
{
    AM_TRACE(0x43b430);

    uint32_t product = g_4e2fa0 * (uint32_t)g_4e2f9c;
    g_691a08 = product;
    uint32_t size = product + product;

    uint32_t buf = lib_malloc(size);
    g_6968ac = buf;

    if (buf != 0) {
        uint32_t dword_count = size >> 2;
        if (dword_count != 0) {
            memset((void *)buf, 0, dword_count * 4);
        }
        uint32_t byte_count = size & 3;
        if (byte_count != 0) {
            memset((void *)(buf + (dword_count * 4)), 0, byte_count);
        }
    }

    Table691a10_BuildLineStepDeltaLists();
    return 1;
}
