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

/* 0x429530 */
uint32_t Forward_fn_429540_429530(void)
{
    return Get_g_4e3aa4_Then_Set_g_507f00_429540();
}

/* 0x429540 */
uint32_t Get_g_4e3aa4_Then_Set_g_507f00_429540(void)
{
    g_scriptSoundPosition = g_emptyPosition;
    return g_scriptSoundPosition;
}
