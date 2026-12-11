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

#include "hybrid/115_misc_45fd80.h"

/* 0x45fd80 */
uint32_t Obj6a5458_ReleaseAndClear_45fd80(void)
{
    AM_TRACE(0x45fd80);
    uint32_t result = ((struct Obj6a5050 *)((void *)g_6a5458))->Obj45e2a0_ReleaseImagesAndFree();
    g_6a5458 = 0;
    return result;
}

/* 0x45fda0 */
uint32_t Obj45e2a0_ReleaseGlobal_6a545c(void)
{
    AM_TRACE(0x45fda0);
    uint32_t result = ((struct Obj6a5050 *)((void *)g_6a545c))->Obj45e2a0_ReleaseImagesAndFree();
    g_6a545c = 0;
    return result;
}

/* 0x45fdc0 */
uint32_t Obj45e2a0_ReleaseGlobal_6a5460(void)
{
    AM_TRACE(0x45fdc0);
    uint32_t result = ((struct Obj6a5050 *)((void *)g_6a5460))->Obj45e2a0_ReleaseImagesAndFree();
    g_6a5460 = 0;
    return result;
}

/* 0x45fde0 */
uint32_t Obj45e2a0_ReleaseGlobal_6a5464(void)
{
    AM_TRACE(0x45fde0);
    uint32_t result = ((struct Obj6a5050 *)((void *)g_6a5464))->Obj45e2a0_ReleaseImagesAndFree();
    g_6a5464 = 0;
    return result;
}

/* 0x45fe00 */
uint32_t Obj45e2a0_ReleaseGlobal_6a5468(void)
{
    AM_TRACE(0x45fe00);
    uint32_t result = ((struct Obj6a5050 *)((void *)g_6a5468))->Obj45e2a0_ReleaseImagesAndFree();
    g_6a5468 = 0;
    return result;
}
