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

#include "hybrid/103_window.h"

/* 0x4519d0 */
AM_THISCALL uint32_t wrap_EnableWindow_4519d0(int32_t arg_1)
{
    AM_TRACE(0x4519d0);
    return imp_EnableWindow(*(HWND **)(arg_1 + 0x1c), 0);
}

/* 0x4519e0 */
AM_THISCALL uint32_t wrap_EnableWindow_4519e0(int32_t arg_1)
{
    AM_TRACE(0x4519e0);
    return imp_EnableWindow(*(HWND **)(arg_1 + 0x1c), 1);
}
