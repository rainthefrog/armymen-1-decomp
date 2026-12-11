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

#include "hybrid/020_misc_4125b0.h"

/* 0x4125b0 */
uint32_t fn_4125b0(void)
{
    AM_TRACE(0x4125b0);
    return 0;
}

/* 0x4125c0 */
uint32_t Rec4e3b38_ClearAll(void)
{
    AM_TRACE(0x4125c0);
    memset(g_4e3b38_recs, 0, 0x6400);
    return 0;
}

/* 0x4125e0 */
uint32_t fn_4125e0(void)
{
    AM_TRACE(0x4125e0);
    return 0;
}

/* 0x4125f0 */
void ObjE4::Obj_SetHalfExtentsFromSize(void)
{
    struct ObjE4 * self_ = this;
    AM_TRACE(0x4125f0);

    if (self_ != NULL) {
        int32_t val_20 = self_->field_0x020;
        int32_t val_24 = self_->field_0x024;

        int32_t half_20 = (val_20 - (val_20 >> 31)) >> 1;
        int32_t half_24 = (val_24 - (val_24 >> 31)) >> 1;

        uint32_t *p = (uint32_t *)&self_->bottom;
        uint32_t tmp = *p;
        tmp = (tmp & 0xFFFF0000) | ((uint16_t)half_20);
        tmp = (tmp & 0x0000FFFF) | (((uint16_t)half_24) << 16);
        *p = tmp;
    }
}
