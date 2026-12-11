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

#include "hybrid/055_misc_429530.h"

/* 0x429530 */
uint32_t Forward_fn_429540_429530(void)
{
    AM_TRACE(0x429530);
    return Get_g_4e3aa4_Then_Set_g_507f00_429540();
}

/* 0x429540 */
uint32_t Get_g_4e3aa4_Then_Set_g_507f00_429540(void)
{
    AM_TRACE(0x429540);
    g_507f00 = g_4e3aa4;
    return g_507f00;
}
