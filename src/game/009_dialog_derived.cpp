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
#include "dialog_glue.h"

#include "hybrid/009_dialog_derived.h"

/* 0x409660 */
AM_THISCALL uint32_t Dlg129_Destructor_409660(void * arg_1)
{
    AM_TRACE(0x409660);
    return fn_48cf14(arg_1);
}

/* 0x409670 */
AM_STDCALL uint32_t UI_RunModalDialogRes205WithText(uint32_t text, int32_t mode)
{
    AM_TRACE(0x409670);
    uint32_t result;

    if (mode == 0) {
        SetSubState_420610(0);
        Cursor_SetVisible(1);
    }
    result = Dialog205_RunModal((const char *)(uintptr_t)text, mode);
    if (mode == 0) {
        SetSubState_420610(1);
        Cursor_SetVisible(0);
    }
    return result;
}

/* 0x409780 */
AM_STDCALL uint32_t UI_RunModalDialog_409780(uint32_t text, int32_t mode)
{
    AM_TRACE(0x409780);
    uint32_t result;

    if (mode == 0) {
        SetSubState_420610(0);
        Cursor_SetVisible(1);
    }
    result = DialogRes206_RunModal((const char *)(uintptr_t)text, mode);
    if (mode == 0) {
        SetSubState_420610(1);
        Cursor_SetVisible(0);
    }
    return result;
}
