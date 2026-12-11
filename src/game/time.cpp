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

/* 0x409d70 */
uint32_t Time_StoreCurrentTime_409d70(void)
{
    return Time_StoreCurrentTime();
}

/* 0x409d80 */
uint32_t Time_StoreCurrentTime(void)
{
    g_storedTimeSeconds = lib_time((void *)0);
    return g_storedTimeSeconds;
}
