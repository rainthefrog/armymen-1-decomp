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
    ((struct DisplayMode *)(g_displayMode))->Display_SetFullscreen(0);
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
    Dialog_InitControlsAndFont();
}

void MfcGlue_AppDestructing(void)
{
    HANDLE mutex = (HANDLE)(uintptr_t)g_appMutex;
    if (mutex != NULL)
        imp_ReleaseMutex(mutex);

    Display_DeleteGdiObjects();
}

int MfcGlue_AppInitInstance(void *app)
{
    return (int)((struct App *)((struct App *)app))->App_InitInstance();
}

int MfcGlue_AppRun(void *app)
{
    return (int)((struct App *)((struct App *)app))->App_RunMessageLoop();
}

long MfcGlue_WindowProc(void *frame, unsigned message, unsigned wParam, long lParam)
{
    return (long)((struct CMainFrame *)((struct CMainFrame *)frame))->CMainFrame_DispatchWindowMessage(message, wParam, (int32_t)lParam);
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
    ((struct ObjUntyped *)((int32_t)(uintptr_t)frame))->CMainFrame_OnTimer((int32_t)id);
}

void MfcGlue_OnKeyDown(void *frame, unsigned ch, unsigned rep, unsigned flags)
{
    ((struct CMainFrame *)((struct CMainFrame *)frame))->CMainFrame_OnKeyDown(ch, rep, flags);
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
    ((struct ObjUntyped *)((int32_t)(uintptr_t)frame))->CMainFrame_OnMouseMove(flags, x, y);
}

/* 0x409430 */
void MfcGlue_Command_409430(void)
{
    Game_ToggleFixedTimestep();
}

/* 0x409440 */
void MfcGlue_Update_409440(void *cmdui)
{
    CMainFrame_UpdateFixedTimestepCheck(cmdui);
}

/* 0x4094a0 */
void MfcGlue_Update_4094a0(void *cmdui)
{
    CMainFrame_OnUpdateUntrafficable(cmdui);
}

/* 0x4098c0 */
void MfcGlue_Update_4098c0(void *cmdui)
{
    CMainFrame_OnUpdateCommand32778_CallVtableSlot0With1_4098c0(cmdui);
}

/* 0x4098d0 */
void MfcGlue_Command_4098d0(void)
{
    Map_SelectDebugModeTwo();
}

/* 0x4098e0 */
void MfcGlue_Update_4098e0(void *cmdui)
{
    CMainFrame_OnUpdateCommand32779_CallVtableSlot0With1_4098e0(cmdui);
}

/* 0x4098f0 */
void MfcGlue_Command_4098f0(void)
{
    CMainFrame_OnCommand32782_Empty_4098f0();
}

/* 0x409900 */
void MfcGlue_Update_409900(void *cmdui)
{
    CMainFrame_OnUpdateCommand32782_Empty_409900((uint32_t)(uintptr_t)cmdui);
}

/* 0x409910 */
void MfcGlue_Command_409910(void)
{
    CMainFrame_Command_32784();
}

/* 0x409920 */
void MfcGlue_Update_409920(void *cmdui)
{
    CMainFrame_UpdateLatchedCommandCheck(cmdui);
}

/* 0x409460 */
void MfcGlue_Command_409460(void)
{
    Display_ToggleKeepWindowed();
}

/* 0x409470 */
void MfcGlue_Update_409470(void *cmdui)
{
    CMainFrame_UpdateKeepWindowedCheck(cmdui);
}

/* 0x409960 */
void MfcGlue_Command_409960(void)
{
    CMainFrame_EmptyCommand();
}

/* 0x409970 */
void MfcGlue_Update_409970(void *cmdui)
{
    CMainFrame_OnUpdateCommand32797_Empty_409970((uint32_t)(uintptr_t)cmdui);
}

/* 0x409980 */
void MfcGlue_Command_409980(void)
{
    Game_CycleWaypointMode();
}

/* 0x4099a0 */
void MfcGlue_Update_4099a0(void *cmdui)
{
    CMainFrame_UpdateWaypointModeCheck(cmdui);
}

/* 0x4099c0 */
void MfcGlue_Command_4099c0(void)
{
    Game_RequestTargetTrace();
}

/* 0x4099d0 */
void MfcGlue_Update_4099d0(void *cmdui)
{
    CMainFrame_EnableTargetTraceCommand(cmdui);
}

/* 0x4099e0 */
void MfcGlue_Command_4099e0(void)
{
    Game_ToggleVariableTimestepOption();
}

/* 0x409a00 */
void MfcGlue_Update_409a00(void *cmdui)
{
    CMainFrame_UpdateVariableTimestepCommand(cmdui);
}

/* 0x409a60 */
void MfcGlue_Update_409a60(void *cmdui)
{
    ShowPads_UpdateUI(cmdui);
}

/* 0x409a90 */
void MfcGlue_Command_409a90(void)
{
    CMainFrame_Command_40014();
}

/* 0x409aa0 */
void MfcGlue_Update_409aa0(void *cmdui)
{
    CMainFrame_OnUpdateCommand40014_Empty_409aa0((uint32_t)(uintptr_t)cmdui);
}

/* 0x409a80 */
void MfcGlue_Update_409a80(void *cmdui)
{
    CMainFrame_OnUpdateCommand40017_409a80(cmdui);
}

/* 0x409ab0 */
void MfcGlue_Command_409ab0(void)
{
    Map_SelectDebugModeFive();
}

/* 0x409ac0 */
void MfcGlue_Command_409ac0(void)
{
    Map_SelectDebugModeSix();
}

/* 0x409ad0 */
void MfcGlue_Command_409ad0(void)
{
    Game_ToggleTargetTrace();
}

/* 0x409af0 */
void MfcGlue_Update_409af0(void *cmdui)
{
    CMainFrame_UpdateTargetTraceCheck(cmdui);
}

/* 0x409b40 */
void MfcGlue_Command_409b40(void)
{
    Game_CycleCheatMode();
}

/* 0x409b60 */
void MfcGlue_Update_409b60(void *cmdui)
{
    CMainFrame_UpdateCheatModeCheck(cmdui);
}

/* 0x409b80 */
void MfcGlue_Command_409b80(void)
{
    Game_ToggleCombinedCheat(0, 0);
}

/* 0x409be0 */
void MfcGlue_Update_409be0(void *cmdui)
{
    CMainFrame_UpdateCombinedCheatCheck(cmdui);
}

/* 0x409c00 */
void MfcGlue_Command_409c00(void)
{
    Flag4e2e3c_Toggle();
}

/* 0x409c20 */
void MfcGlue_Update_409c20(void *cmdui)
{
    CMainFrame_OnUpdateCommand0x9c62_Flag4e2e3c(cmdui);
}

/* 0x409c40 */
void MfcGlue_Command_409c40(void)
{
    Game_ToggleParalysis();
}

/* 0x409c60 */
void MfcGlue_Update_409c60(void *cmdui)
{
    CMainFrame_UpdateParalysisCheck(cmdui);
}

/* 0x409c80 */
void MfcGlue_Command_409c80(void)
{
    Flag4e2e38_Toggle();
}

/* 0x409ca0 */
void MfcGlue_Update_409ca0(void *cmdui)
{
    CMainFrame_OnUpdateCommand0x9c64_Flag4e2e38(cmdui);
}

/* 0x409cc0 */
void MfcGlue_Command_409cc0(void)
{
    CMainFrame_OnCommand40037_Empty_409cc0();
}

/* 0x409cd0 */
void MfcGlue_Update_409cd0(void *cmdui)
{
    CMainFrame_OnUpdateCommand40037_Empty_409cd0((uint32_t)(uintptr_t)cmdui);
}

/* 0x409490 */
void MfcGlue_Command_409490(void)
{
    Map_SelectDebugModeOne();
}

/* 0x4098b0 */
void MfcGlue_Command_4098b0(void)
{
    Map_ClearDebugMode();
}

/* 0x409a50 */
void MfcGlue_Command_409a50(void)
{
    Map_SelectDebugModeFour();
}

/* 0x409a70 */
void MfcGlue_Command_409a70(void)
{
    Map_SelectDebugModeThree();
}

/* 0x401690 */
void MfcGlue_AppCommand_401690(void)
{
    Dialog_RunModalCommand();
}

/* 0x401530 */
void MfcGlue_AppCommand_401530(void)
{
    Map_SelectFile();
}
