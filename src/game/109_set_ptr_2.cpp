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

#include "hybrid/109_set_ptr_2.h"

/* 0x45cb10 */
uint32_t SetPtr4c661c_Recon_45cb10(void)
{
    AM_TRACE(0x45cb10);
    return SetPtr4c661c_Recon_45cb20();
}

/* 0x45cb20 */
uint32_t SetPtr4c661c_Recon_45cb20(void)
{
    AM_TRACE(0x45cb20);
    g_4c661c = g_4bd548;
    return g_4c661c;
}

/* 0x45cb30 */
uint32_t SetPtr4c6634_FastAttack_45cb30(void)
{
    AM_TRACE(0x45cb30);
    return SetPtr4c6634_FastAttack_45cb40();
}

/* 0x45cb40 */
uint32_t SetPtr4c6634_FastAttack_45cb40(void)
{
    AM_TRACE(0x45cb40);
    g_4c6634 = g_4bd54c;
    return g_4c6634;
}

/* 0x45cb50 */
uint32_t SetPtr4c664c_FastDefend_45cb50(void)
{
    AM_TRACE(0x45cb50);
    return SetPtr4c664c_FastDefend_45cb60();
}

/* 0x45cb60 */
uint32_t SetPtr4c664c_FastDefend_45cb60(void)
{
    AM_TRACE(0x45cb60);
    g_4c664c = g_4bd550;
    return g_4c664c;
}

/* 0x45cb70 */
uint32_t InitSend_45cb70(void)
{
    AM_TRACE(0x45cb70);
    return SetPtr4c6664_Send_45cb80();
}

/* 0x45cb80 */
uint32_t SetPtr4c6664_Send_45cb80(void)
{
    AM_TRACE(0x45cb80);
    g_4c6664 = g_4bd554;
    return g_4c6664;
}

/* 0x45cb90 */
uint32_t SetPtr4c667c_UnitScroll_45cb90(void)
{
    AM_TRACE(0x45cb90);
    return SetPtr4c667c_UnitScroll_45cba0();
}

/* 0x45cba0 */
uint32_t SetPtr4c667c_UnitScroll_45cba0(void)
{
    AM_TRACE(0x45cba0);
    g_4c667c = g_4bd558;
    return g_4c667c;
}
