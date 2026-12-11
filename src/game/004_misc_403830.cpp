#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x403830 */
uint32_t SetFromG4e221c_403830(void)
{
    return g_4e2440_SetFromG4e221c_403840();
}

/* 0x403840 */
uint32_t g_4e2440_SetFromG4e221c_403840(void)
{
    g_currentRemapTable = g_defaultRemapTable;
    return g_currentRemapTable;
}
