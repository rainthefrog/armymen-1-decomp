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
uint32_t ObjUntyped::Dlg129_Destructor_409660(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x409660);
    return ((struct ObjUntyped *)(arg_1))->fn_48cf14();
}

/* 0x409670 */
uint32_t AM_STDCALL UI_RunModalDialogRes205WithText(uint32_t text, int32_t mode)
{
    AM_TRACE(0x409670);
    uint32_t result;

    if (mode == 0) {
        ((struct ObjUntyped *)(0))->SetSubState_420610();
        ((struct ObjUntyped *)(1))->Cursor_SetVisible();
    }
    result = Dialog205_RunModal((const char *)(uintptr_t)text, mode);
    if (mode == 0) {
        ((struct ObjUntyped *)(1))->SetSubState_420610();
        ((struct ObjUntyped *)(0))->Cursor_SetVisible();
    }
    return result;
}

/* 0x409780 */
uint32_t AM_STDCALL UI_RunModalDialog_409780(uint32_t text, int32_t mode)
{
    AM_TRACE(0x409780);
    uint32_t result;

    if (mode == 0) {
        ((struct ObjUntyped *)(0))->SetSubState_420610();
        ((struct ObjUntyped *)(1))->Cursor_SetVisible();
    }
    result = DialogRes206_RunModal((const char *)(uintptr_t)text, mode);
    if (mode == 0) {
        ((struct ObjUntyped *)(1))->SetSubState_420610();
        ((struct ObjUntyped *)(0))->Cursor_SetVisible();
    }
    return result;
}
