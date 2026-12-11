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
#include "mfc_glue.h"

void MfcGlue_MainFrameConstructed(void)
{
    ((struct Display *)(g_obj_4b41e4))->Obj507e18_SetField0(0);
}

void MfcGlue_MainFrameDestructing(void)
{
    if (g_menuHandle != 0) {
        imp_DestroyMenu((HMENU)g_menuHandle);
        g_menuHandle = 0;
    }
}

void MfcGlue_AppConstructed(void)
{
    Obj699ad0_ResetGlobalsInitFont();
}

void MfcGlue_AppDestructing(void)
{
    HANDLE mutex = (HANDLE)(uintptr_t)g_appMutex;
    if (mutex != NULL)
        imp_ReleaseMutex(mutex);

    DeleteGdiObjectsIfNonNull_44f240();
}

int MfcGlue_AppInitInstance(void *app)
{
    return (int)((struct App *)((struct App *)app))->App_InitInstance();
}

int MfcGlue_AppRun(void *app)
{
    return (int)((struct App *)((struct App *)app))->App_MessageLoop();
}

long MfcGlue_WindowProc(void *frame, unsigned message, unsigned wParam, long lParam)
{
    return (long)((struct CMainFrame *)((struct CMainFrame *)frame))->CMainFrame_WindowProc(message, wParam, (int32_t)lParam);
}

int MfcGlue_OnCreate(void *frame, void *createstruct)
{
    return (int)((struct ObjUntyped *)((uint32_t)(uintptr_t)frame))->Game_Init((uint32_t)(uintptr_t)createstruct);
}

void MfcGlue_OnDestroy(void *frame)
{
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)frame))->Game_Shutdown();
}

void MfcGlue_OnClose(void *frame)
{
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)frame))->CMainFrame_OnClose();
}

void MfcGlue_OnPaletteChanged(void *focus_wnd)
{
    CMainFrame_OnPaletteChanged((uint32_t)(uintptr_t)focus_wnd);
}

void MfcGlue_OnTimer(void *frame, unsigned id)
{
    ((struct ObjUntyped *)((int32_t)(uintptr_t)frame))->GameWnd_OnTimer((int32_t)id);
}

void MfcGlue_OnKeyDown(void *frame, unsigned ch, unsigned rep, unsigned flags)
{
    ((struct CMainFrame *)((struct CMainFrame *)frame))->KeyBinding_ProcessKey(ch, rep, flags);
}

void MfcGlue_OnKeyUp(void *frame, unsigned ch, unsigned rep, unsigned flags)
{
    ((struct CMainFrame *)((struct CMainFrame *)frame))->CMainFrame_OnKeyUp(ch, rep, flags);
}

void MfcGlue_OnChar(void *frame, unsigned ch, unsigned rep, unsigned flags)
{
    ((struct CMainFrame *)((struct CMainFrame *)frame))->CMainFrame_OnChar(ch, rep, flags);
}

void MfcGlue_OnLButtonDown(void *frame, unsigned flags, int x, int y)
{
    ((struct CMainFrame *)((struct CMainFrame *)frame))->CMainFrame_OnLButtonDown(flags, x, y);
}

void MfcGlue_OnLButtonUp(void *frame, unsigned flags, int x, int y)
{
    ((struct ObjUntyped *)((int32_t)(uintptr_t)frame))->CMainFrame_OnLButtonUp(flags, x, y);
}

void MfcGlue_OnRButtonDown(void *frame, unsigned flags, int x, int y)
{
    ((struct ObjUntyped *)((int32_t)(uintptr_t)frame))->CMainFrame_OnRButtonDown(flags, x, y);
}

void MfcGlue_OnRButtonUp(void *frame, unsigned flags, int x, int y)
{
    ((struct ObjUntyped *)((int32_t)(uintptr_t)frame))->CMainFrame_OnRButtonUp(flags, x, y);
}

void MfcGlue_OnMouseMove(void *frame, unsigned flags, int x, int y)
{
    ((struct ObjUntyped *)((int32_t)(uintptr_t)frame))->GameWnd_OnMouseMove(flags, x, y);
}

/* 0x409430 */
void MfcGlue_Cmd_409430(void)
{
    WM_COMMAND_32771_Toggle_g_4e2e70_409430();
}

/* 0x409440 */
void MfcGlue_Upd_409440(void *cmdui)
{
    CMainFrame_OnUpdateCommand32771_SetCheckFrom4e2e70(cmdui);
}

/* 0x4094a0 */
void MfcGlue_Upd_4094a0(void *cmdui)
{
    CMainFrame_OnUpdateUntrafficable_4094a0(cmdui);
}

/* 0x4098c0 */
void MfcGlue_Upd_4098c0(void *cmdui)
{
    CMainFrame_OnUpdateCommand32778_CallVtableSlot0With1_4098c0(cmdui);
}

/* 0x4098d0 */
void MfcGlue_Cmd_4098d0(void)
{
    CMainFrame_OnCommand32779_Set60c2e0To2_4098d0();
}

/* 0x4098e0 */
void MfcGlue_Upd_4098e0(void *cmdui)
{
    CMainFrame_OnUpdateCommand32779_CallVtableSlot0With1_4098e0(cmdui);
}

/* 0x4098f0 */
void MfcGlue_Cmd_4098f0(void)
{
    CMainFrame_OnCommand32782_Empty_4098f0();
}

/* 0x409900 */
void MfcGlue_Upd_409900(void *cmdui)
{
    CMainFrame_OnUpdateCommand32782_Empty_409900((uint32_t)(uintptr_t)cmdui);
}

/* 0x409910 */
void MfcGlue_Cmd_409910(void)
{
    CMainFrame_Command_32784_409910();
}

/* 0x409920 */
void MfcGlue_Upd_409920(void *cmdui)
{
    CMainFrame_OnUpdateCommand32784_SetCheckFromByte4fe140(cmdui);
}

/* 0x409460 */
void MfcGlue_Cmd_409460(void)
{
    CMainFrame_Command_32795_409460();
}

/* 0x409470 */
void MfcGlue_Upd_409470(void *cmdui)
{
    CMainFrame_OnUpdateCommand32795_SetCheckFromDword4d8100(cmdui);
}

/* 0x409960 */
void MfcGlue_Cmd_409960(void)
{
    CMainFrame_EmptyCommand_409960();
}

/* 0x409970 */
void MfcGlue_Upd_409970(void *cmdui)
{
    CMainFrame_OnUpdateCommand32797_Empty_409970((uint32_t)(uintptr_t)cmdui);
}

/* 0x409980 */
void MfcGlue_Cmd_409980(void)
{
    Counter4e2e74_IncrementMod3();
}

/* 0x4099a0 */
void MfcGlue_Upd_4099a0(void *cmdui)
{
    CMainFrame_OnUpdateCommand32798_SetCheckFrom4e2e74(cmdui);
}

/* 0x4099c0 */
void MfcGlue_Cmd_4099c0(void)
{
    CMainFrame_OnCommand32799_Set4fe150To1_4099c0();
}

/* 0x4099d0 */
void MfcGlue_Upd_4099d0(void *cmdui)
{
    CMainFrame_OnUpdateCommand32799_Enable_4099d0(cmdui);
}

/* 0x4099e0 */
void MfcGlue_Cmd_4099e0(void)
{
    Flag4abb38_ToggleAndSetFlag4e2e70();
}

/* 0x409a00 */
void MfcGlue_Upd_409a00(void *cmdui)
{
    CMainFrame_OnUpdateCmd0x8020(cmdui);
}

/* 0x409a60 */
void MfcGlue_Upd_409a60(void *cmdui)
{
    ShowPads_UpdateUI_409a60(cmdui);
}

/* 0x409a90 */
void MfcGlue_Cmd_409a90(void)
{
    CMainFrame_Command_40014_409a90();
}

/* 0x409aa0 */
void MfcGlue_Upd_409aa0(void *cmdui)
{
    CMainFrame_OnUpdateCommand40014_Empty_409aa0((uint32_t)(uintptr_t)cmdui);
}

/* 0x409a80 */
void MfcGlue_Upd_409a80(void *cmdui)
{
    CMainFrame_OnUpdateCommand40017_409a80(cmdui);
}

/* 0x409ab0 */
void MfcGlue_Cmd_409ab0(void)
{
    CMainFrame_OnCommand40029_Set60c2e0To5_409ab0();
}

/* 0x409ac0 */
void MfcGlue_Cmd_409ac0(void)
{
    CMainFrame_OnCommand40030_Set60c2e0To6_409ac0();
}

/* 0x409ad0 */
void MfcGlue_Cmd_409ad0(void)
{
    Flag4fe148_Toggle();
}

/* 0x409af0 */
void MfcGlue_Upd_409af0(void *cmdui)
{
    CMainFrame_OnUpdateCmd0x9c5f_Flag4fe148(cmdui);
}

/* 0x409b40 */
void MfcGlue_Cmd_409b40(void)
{
    CMainFrame_OnCmd0x9c60_CycleByte4e2e80();
}

/* 0x409b60 */
void MfcGlue_Upd_409b60(void *cmdui)
{
    CMainFrame_OnUpdateCmd0x9c60_Mode4e2e80(cmdui);
}

/* 0x409b80 */
void MfcGlue_Cmd_409b80(void)
{
    Globals4e2e30_ToggleFlagPair(0, 0);
}

/* 0x409be0 */
void MfcGlue_Upd_409be0(void *cmdui)
{
    CMainFrame_OnUpdateCmd0x9c61_Flag4e2e30(cmdui);
}

/* 0x409c00 */
void MfcGlue_Cmd_409c00(void)
{
    Flag4e2e3c_Toggle();
}

/* 0x409c20 */
void MfcGlue_Upd_409c20(void *cmdui)
{
    CMainFrame_OnUpdateCmd0x9c62_Flag4e2e3c(cmdui);
}

/* 0x409c40 */
void MfcGlue_Cmd_409c40(void)
{
    Flag4e2e34_Toggle();
}

/* 0x409c60 */
void MfcGlue_Upd_409c60(void *cmdui)
{
    CMainFrame_OnUpdateCmd0x9c63_Flag4e2e34(cmdui);
}

/* 0x409c80 */
void MfcGlue_Cmd_409c80(void)
{
    Flag4e2e38_Toggle();
}

/* 0x409ca0 */
void MfcGlue_Upd_409ca0(void *cmdui)
{
    CMainFrame_OnUpdateCmd0x9c64_Flag4e2e38(cmdui);
}

/* 0x409cc0 */
void MfcGlue_Cmd_409cc0(void)
{
    CMainFrame_OnCommand40037_Empty_409cc0();
}

/* 0x409cd0 */
void MfcGlue_Upd_409cd0(void *cmdui)
{
    CMainFrame_OnUpdateCommand40037_Empty_409cd0((uint32_t)(uintptr_t)cmdui);
}

/* 0x409490 */
void MfcGlue_Cmd_409490(void)
{
    WM_COMMAND_32774_Set_g_60c2e0_1_409490();
}

/* 0x4098b0 */
void MfcGlue_Cmd_4098b0(void)
{
    WM_COMMAND_32778_Set_g_60c2e0_0_4098b0();
}

/* 0x409a50 */
void MfcGlue_Cmd_409a50(void)
{
    CMainFrame_OnCommand40012_Set60c2e0To4_409a50();
}

/* 0x409a70 */
void MfcGlue_Cmd_409a70(void)
{
    CMainFrame_OnCommand40017_Set60c2e0To3_409a70();
}

/* 0x401690 */
void MfcGlue_AppCmd_401690(void)
{
    Dlg450640_RunModal();
}

/* 0x401530 */
void MfcGlue_AppCmd_401530(void)
{
    Map_OpenFileDialog();
}
