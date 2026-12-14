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
uint32_t Script_ClearSoundPosition_Thunk(void)
{
    return Script_ClearSoundPosition();
}

/* 0x429540 */
uint32_t Script_ClearSoundPosition(void)
{
    g_scriptSoundPosition = g_emptyPosition;
    return g_scriptSoundPosition;
}
