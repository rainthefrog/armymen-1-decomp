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

#include "hybrid/050_misc_4278f0.h"

/* 0x4278f0 */
uint32_t StaticInit_4278f0(void)
{
    AM_TRACE(0x4278f0);
    ReturnAddrOf_g_507e18_427900();
    return RegisterAtexit_427910();
}

/* 0x427900 */
uint32_t ReturnAddrOf_g_507e18_427900(void)
{
    AM_TRACE(0x427900);
    return ((struct ObjUntyped *)(a_507e18))->ReturnArg_Ecx_427930();
}

/* 0x427910 */
int RegisterAtexit_427910(void)
{
    AM_TRACE(0x427910);
    return crt_atexit((am_fn_void)Forward_fn_427940_WithG_507e18_427920);
}

/* 0x427920 */
uint32_t Forward_fn_427940_WithG_507e18_427920(void)
{
    AM_TRACE(0x427920);
    return 0;
}

/* 0x427930 */
uint32_t ObjUntyped::ReturnArg_Ecx_427930(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x427930);
    return arg_1;
}

/* 0x427950 */
void Display::Obj507e18_SetField0(int32_t value)
{
    struct Display * obj = this;
    AM_TRACE(0x427950);
    obj->fullscreen = value;
}
