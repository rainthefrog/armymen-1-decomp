#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"
#include "dialog_glue.h"

/* 0x409660 */
uint32_t ObjUntyped::Dialog_DestroyConnection(void)
{
    void * dialog = (void *)this;
    return ((struct ObjUntyped *)(dialog))->lib_CDialog_Destruct();
}

/* 0x409670 */
uint32_t AM_STDCALL Dialog_RunModalWithSubstate(uint32_t dialog_text, int32_t dialog_mode)
{
    uint32_t modal_result;

    if (dialog_mode == 0) {
        ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
        ((struct ObjUntyped *)(1))->Cursor_SetSystemVisibility();
    }
    modal_result = Dialog205_RunModal((const char *)(uintptr_t)dialog_text, dialog_mode);
    if (dialog_mode == 0) {
        ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
        ((struct ObjUntyped *)(0))->Cursor_SetSystemVisibility();
    }
    return modal_result;
}

/* 0x409780 */
uint32_t AM_STDCALL UI_RunModalDialog(uint32_t dialog_text, int32_t dialog_mode)
{
    uint32_t modal_result;

    if (dialog_mode == 0) {
        ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
        ((struct ObjUntyped *)(1))->Cursor_SetSystemVisibility();
    }
    modal_result = DialogRes206_RunModal((const char *)(uintptr_t)dialog_text, dialog_mode);
    if (dialog_mode == 0) {
        ((struct ObjUntyped *)(1))->Cursor_SetSoftwareMode();
        ((struct ObjUntyped *)(0))->Cursor_SetSystemVisibility();
    }
    return modal_result;
}
