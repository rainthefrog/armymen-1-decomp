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

#include "hybrid/019_misc_412580.h"

/* 0x412580 */
uint32_t ObjUntyped::g_4e3b10_Set_412580(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x412580);
    g_4e3b10 = arg_1;
    return 0;
}

/* 0x412590 */
uint32_t Global4e3b10_Get_412590(void)
{
    AM_TRACE(0x412590);
    return g_4e3b10;
}

/* 0x4125a0 */
uint32_t Global4e3b10_Toggle_4125a0(void)
{
    AM_TRACE(0x4125a0);
    g_4e3b10 ^= 1;
    return 0;
}
