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

#include "hybrid/085_misc_441d70.h"

/* 0x441d70 */
uint32_t ObjUntyped::SetOrClearBit_g_696ed4_441d70(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x441d70);
    if (arg_1 == 1) {
        g_696ed4 = g_696ed4 | 2;
    } else {
        g_696ed4 = g_696ed4 & 0xfd;
    }
    return 0;
}

/* 0x441d90 */
uint32_t ObjUntyped::SetOrClearBit_g_696ed4_441d90(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x441d90);
    if (arg_1 == 1) {
        g_696ed4 |= 4;
    } else {
        g_696ed4 &= 0xfb;
    }
    return 0;
}

/* 0x441db0 */
uint32_t ObjUntyped::SetOrClearBit8OfG696ed4ByEcx1_441db0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x441db0);
    if (arg_1 == 1) {
        g_696ed4 |= 0x8;
    } else {
        g_696ed4 &= 0xf7;
    }
    return 0;
}
