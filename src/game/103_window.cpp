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

/* 0x4519d0 */
uint32_t ObjUntyped::wrap_EnableWindow_4519d0(void)
{
    int32_t arg_1 = (int32_t)this;
    return imp_EnableWindow(*(HWND **)(arg_1 + 0x1c), 0);
}

/* 0x4519e0 */
uint32_t ObjUntyped::wrap_EnableWindow_4519e0(void)
{
    int32_t arg_1 = (int32_t)this;
    return imp_EnableWindow(*(HWND **)(arg_1 + 0x1c), 1);
}
