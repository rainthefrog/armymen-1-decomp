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

#include "hybrid/094_misc_449a40.h"

/* 0x449a40 */
AM_THISCALL uint32_t Obj4b4188_SetFlagByArrayIndex(uint32_t arg_1)
{
    AM_TRACE(0x449a40);
    uint32_t result = Obj4b4188_FindIndexInArray218(g_obj_4b4188, arg_1);
    *(uint8_t *)((char *)a_697528 + result) = 0x1;
    return result;
}

/* 0x449a60 */
AM_THISCALL uint32_t Array697528_ClearEntryForItem(uint32_t arg_1)
{
    AM_TRACE(0x449a60);
    uint32_t result = Obj4b4188_FindIndexInArray218(g_obj_4b4188, arg_1);
    ((uint8_t *)a_697528)[result] = 0;
    return result;
}

/* 0x449a80 */
uint32_t ReturnConst_5_449a80(void)
{
    AM_TRACE(0x449a80);
    return 5;
}
