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

/* 0x403830 */
uint32_t SetFromG4e221c_403830(void)
{
    AM_TRACE(0x403830);
    return g_4e2440_SetFromG4e221c_403840();
}

/* 0x403840 */
uint32_t g_4e2440_SetFromG4e221c_403840(void)
{
    AM_TRACE(0x403840);
    g_currentRemapTable = g_defaultRemapTable;
    return g_currentRemapTable;
}
