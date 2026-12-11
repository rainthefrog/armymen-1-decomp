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

#include "hybrid/134_misc_46a5a0.h"

/* 0x46a5a0 */
uint32_t ObjUntyped::g_6a63b8_Set_46a5a0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x46a5a0);
    g_6a63b8 = arg_1;
    return 0;
}

/* 0x46a5b0 */
uint32_t Global6a63b8_Get_46a5b0(void)
{
    AM_TRACE(0x46a5b0);
    return g_6a63b8;
}

/* 0x46a5c0 */
uint32_t g_6a63b8_Toggle_46a5c0(void)
{
    AM_TRACE(0x46a5c0);
    g_6a63b8 ^= 1;
    return 0;
}

/* 0x46a5d0 */
uint32_t fn_46a5d0(void)
{
    AM_TRACE(0x46a5d0);
    return 0;
}
