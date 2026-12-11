#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"
#include "dialog_glue_dlg.h"

#include "hybrid/100_dlg_glue.h"

/* 0x44f250 */
uint32_t DlgGlue_44f250(void *self, int32_t a2, int32_t a3, uint32_t a4)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->DlgWindowProc_NoScreenSave_44f250(a2, a3, a4);
}

/* 0x44f300 */
uint32_t DlgGlue_44f300(void *self)
{
    return (uint32_t)((struct ConnectionDlg *)((struct ConnectionDlg *)self))->Dialog_InitServiceProvider();
}

/* 0x44f580 */
uint32_t DlgGlue_44f580(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->OnCancel_44f580();
}

/* 0x44f480 */
uint32_t DlgGlue_44f480(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->Dialog_FreeListBoxDataAndEnd();
}

/* 0x44f4a0 */
uint32_t DlgGlue_44f4a0(void *self)
{
    return (uint32_t)((struct ConnectionDlg *)((struct ConnectionDlg *)self))->ConnectionDlg_Cmd3f9_ApplySelectedItem();
}

/* 0x44f5c0 */
uint32_t DlgGlue_44f5c0(void *self)
{
    return (uint32_t)((struct ConnectionDlg *)((struct ConnectionDlg *)self))->wrap_SendMessageA_44f5c0();
}

/* 0x44f5e0 */
uint32_t DlgGlue_44f5e0(void *self, uint32_t a2, uint32_t a3)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->OnMove_44f5e0(a2, a3);
}

/* 0x44f610 */
uint32_t DlgGlue_44f610(void *self, int32_t a2, int32_t a3, uint32_t a4)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->DlgWindowProc_NoScreenSave_44f610(a2, a3, a4);
}

/* 0x44f6c0 */
uint32_t DlgGlue_44f6c0(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->OnInitDialog_44f6c0();
}

/* 0x44f6d0 */
uint32_t DlgGlue_44f6d0(void *self, int32_t a2, int32_t a3, uint32_t a4)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->DlgWindowProc_NoScreenSave_44f6d0(a2, a3, a4);
}

/* 0x44f770 */
uint32_t DlgGlue_44f770(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->OnInitDialog_44f770();
}

/* 0x44f930 */
uint32_t DlgGlue_44f930(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->Dlg108_OnCancel();
}

/* 0x44f950 */
uint32_t DlgGlue_44f950(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Dlg108_OnCommand1027_CheckRadio403();
}

/* 0x44f990 */
uint32_t DlgGlue_44f990(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Dlg108_OnCommand1028_CheckRadio404();
}

/* 0x44f820 */
uint32_t DlgGlue_44f820(void *self)
{
    return (uint32_t)((struct Dlg108 *)((struct Dlg108 *)self))->Dlg_OnCommand1017_ApplyRadioChoice();
}

/* 0x44f810 */
uint32_t DlgGlue_44f810(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->EndDialog_44f810();
}

/* 0x44fae0 */
uint32_t DlgGlue_44fae0(void *self, uint32_t a2, uint32_t a3)
{
    return (uint32_t)((struct CWndControl *)((struct CWndControl *)self))->Wnd_DefaultThenRedraw_44fae0(a2, a3);
}

/* 0x44fb10 */
uint32_t DlgGlue_44fb10(void *self, int32_t a2, int32_t a3, uint32_t a4)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->DlgWindowProc_NoScreenSave_44fb10(a2, a3, a4);
}

/* 0x44fbb0 */
uint32_t DlgGlue_44fbb0(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->Dialog_InitPlayerSession();
}

/* 0x44fcb0 */
uint32_t DlgGlue_44fcb0(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->EndDialog_44fcb0();
}

/* 0x44fcc0 */
uint32_t DlgGlue_44fcc0(void *self)
{
    return (uint32_t)((struct ObjUntyped *)(self))->Net_SaveLobbyConfig();
}

/* 0x44fe20 */
uint32_t DlgGlue_44fe20(void *self)
{
    return (uint32_t)((struct ObjUntyped *)(self))->ResetAndCancelDialog();
}

/* 0x44fe60 */
uint32_t DlgGlue_44fe60(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->GetDlgItemText_44fe60();
}

/* 0x44fe80 */
uint32_t DlgGlue_44fe80(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->GetDlgItemText_44fe80();
}

/* 0x44fea0 */
uint32_t DlgGlue_44fea0(void *self, uint32_t a2, uint32_t a3)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->OnMove_44fea0(a2, a3);
}

/* 0x44fed0 */
uint32_t DlgGlue_44fed0(void *self, int32_t a2, int32_t a3, uint32_t a4)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->Wnd_WindowProc_IgnoreScreenSaveSysCommand(a2, a3, a4);
}

/* 0x44ff70 */
uint32_t DlgGlue_44ff70(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Dialog_InitPlayerName();
}

/* 0x4505d0 */
uint32_t DlgGlue_4505d0(void *self)
{
    return (uint32_t)((struct DlgMap4a0fe0Obj *)((struct DlgMap4a0fe0Obj *)self))->DlgMap4a0fe0_OnCancel_4505d0();
}

/* 0x4503b0 */
uint32_t DlgGlue_4503b0(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Net_ResetAndEndDialog();
}

/* 0x450410 */
uint32_t DlgGlue_450410(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->ProviderDlg_Cmd3f9_ConnectAndSaveRegistry();
}

/* 0x450220 */
uint32_t DlgGlue_450220(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->Dlg450220_GetItemTextAndTreeSelection();
}

/* 0x4501b0 */
uint32_t DlgGlue_4501b0(void *self, void * a2, void * a3)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->Obj699bec_StoreRecordGetTreeSelection(a2, a3);
}

/* 0x450260 */
uint32_t DlgGlue_450260(void *self, int32_t a2)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->OnTimer_450260(a2);
}

/* 0x4506e0 */
uint32_t DlgGlue_4506e0(void *self)
{
    return (uint32_t)((struct ListBoxDialog *)((struct ListBoxDialog *)self))->OnInitDialog_4506e0();
}

/* 0x450880 */
uint32_t DlgGlue_450880(void *self)
{
    return (uint32_t)((struct Obj450880 *)((struct Obj450880 *)self))->Dlg699bc0_ShowMode0_SelectFirstGetSel();
}

/* 0x450900 */
uint32_t DlgGlue_450900(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Dlg699bc0_ShowMode1_SelectFirstGetSel();
}

/* 0x450a00 */
uint32_t DlgGlue_450a00(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Dlg699bc0_StopPrevStartSelectedItem_450a00();
}

/* 0x450aa0 */
uint32_t DlgGlue_450aa0(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->ListBox_DispatchItemDataAtIndex();
}

/* 0x450be0 */
uint32_t DlgGlue_450be0(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->wrap_SendMessageA_450be0();
}

/* 0x450b00 */
uint32_t DlgGlue_450b00(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->OnOK_450b00();
}

/* 0x450980 */
uint32_t DlgGlue_450980(void *self)
{
    return (uint32_t)((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Dlg699bc0_ShowMode2_SelectFirstGetSel();
}
