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
uint32_t ObjUntyped::Window_Disable(void)
{
    int32_t window = (int32_t)this;
    return imp_EnableWindow(*(HWND **)(window + 0x1c), 0);
}

/* 0x4519e0 */
uint32_t ObjUntyped::Window_Enable(void)
{
    int32_t window = (int32_t)this;
    return imp_EnableWindow(*(HWND **)(window + 0x1c), 1);
}
