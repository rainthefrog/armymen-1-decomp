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

/* 0x46a5a0 */
uint32_t ObjUntyped::g_6a63b8_Set_46a5a0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    g_6a63b8 = arg_1;
    return 0;
}

/* 0x46a5b0 */
uint32_t Global6a63b8_Get_46a5b0(void)
{
    return g_6a63b8;
}

/* 0x46a5c0 */
uint32_t g_6a63b8_Toggle_46a5c0(void)
{
    g_6a63b8 ^= 1;
    return 0;
}

/* 0x46a5d0 */
uint32_t fn_46a5d0(void)
{
    return 0;
}
