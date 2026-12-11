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

#include "hybrid/077_map_5.h"

/* 0x43b190 */
int32_t AM_FASTCALL Map_CellIndexFromPixelCoords(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x43b190);
    int32_t eax = arg_2;
    int32_t edx = 0;
    uint16_t dx = g_4e368c;
    eax >>= 4;
    eax *= dx;
    arg_1 >>= 4;
    eax += arg_1;
    return eax;
}

/* 0x43b1b0 */
uint32_t ObjUntyped::Map_ColorFillSquareAtCell(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x43b1b0);
    uint32_t loc_14;
    uint32_t loc_10;
    uint32_t loc_c;
    uint32_t loc_8;
    uint32_t loc_4;
    uint16_t temp1;
    uint16_t temp2;
    uint32_t divisor;
    uint32_t remainder1;
    uint32_t remainder2;
    uint32_t quotient1;
    uint32_t quotient2;
    int32_t val1;
    int32_t val2;

    divisor = g_4e368c;
    if (divisor == 0) {
        divisor = 1;
    }

    quotient1 = arg_1 / divisor;
    remainder1 = arg_1 % divisor;

    quotient2 = quotient1 / divisor;
    remainder2 = quotient1 % divisor;

    loc_4 = remainder1 << 4;
    loc_8 = remainder2 << 4;

    loc_c = quotient2;

    ((struct ObjUntyped *)(&loc_4))->Point_SubtractGlobalOrigin4e2de8();

    val1 = (int32_t)(loc_4 & 0xffff);
    val2 = (int32_t)(loc_8 & 0xffff);

    loc_10 = val1 - 5;
    loc_14 = val1 + 5;
    loc_c = val2 - 5;
    loc_8 = val2 + 5;

    DDraw_BltColorFill((const struct tagRECT *)(&loc_10), 0xffffff);

    return loc_14;
}

/* 0x43b220 */
uint32_t AM_FASTCALL DDraw_FillWhiteMarkerAtPoint(int16_t arg_1, int16_t arg_2)
{
    AM_TRACE(0x43b220);
    {
        int16_t cx = arg_1;
        int16_t dx = arg_2;
        ((struct ObjUntyped *)(&cx))->Point_SubtractGlobalOrigin4e2de8();
    }
    {
        struct tagRECT rect;
        int16_t cx = arg_1;
        int16_t dx = arg_2;
        rect.left = cx - 5;
        rect.top = dx - 5;
        rect.right = cx + 5;
        rect.bottom = dx + 5;
        DDraw_BltColorFill(&rect, 0xffffff);
    }
    return 0;
}

/* 0x43b270 */
uint32_t AM_STDCALL DrawBoxAtPoint_43b270(uint32_t arg_1)
{
    AM_TRACE(0x43b270);
    struct tagRECT rect;
    ((struct ObjUntyped *)(&rect))->Point_SubtractGlobalOrigin4e2de8();
    int16_t x = (int16_t)(arg_1 & 0xFFFF);
    int16_t y = (int16_t)((arg_1 >> 16) & 0xFFFF);
    rect.left = x - 5;
    rect.top = y - 5;
    rect.right = x + 5;
    rect.bottom = y + 5;
    DDraw_BltColorFill(&rect, 0xffffff);
    return 0;
}
