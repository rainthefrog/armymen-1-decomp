#include "mfc_classes.h"
#include <new.h>

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
    ON_WM_KEYDOWN()
    ON_WM_RBUTTONDOWN()
    ON_WM_RBUTTONUP()
    ON_WM_MOUSEMOVE()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
    ON_WM_PALETTECHANGED()
    ON_WM_CLOSE()
    ON_WM_KEYUP()
    ON_WM_TIMER()
    ON_COMMAND(0x8003, OnUseConstantFrameTime)
    ON_UPDATE_COMMAND_UI(0x8003, OnUpdateUseConstantFrameTime)
    ON_UPDATE_COMMAND_UI(0x8006, OnUpdateShowTermpPermUntrafficable)
    ON_UPDATE_COMMAND_UI(0x800a, OnUpdateClearMapOfMarks)
    ON_COMMAND(0x800b, OnShowElevationContours)
    ON_UPDATE_COMMAND_UI(0x800b, OnUpdateShowElevationContours)
    ON_COMMAND(0x800e, Command800e)
    ON_UPDATE_COMMAND_UI(0x800e, Update800e)
    ON_COMMAND(0x8010, OnValidateDataStructures)
    ON_UPDATE_COMMAND_UI(0x8010, OnUpdateValidateDataStructures)
    ON_WM_CHAR()
    ON_COMMAND(0x801b, OnRunWindowed)
    ON_UPDATE_COMMAND_UI(0x801b, OnUpdateRunWindowed)
    ON_COMMAND(0x801d, Command801d)
    ON_UPDATE_COMMAND_UI(0x801d, Update801d)
    ON_COMMAND(0x801e, OnDrawUnitRoutings)
    ON_UPDATE_COMMAND_UI(0x801e, OnUpdateDrawUnitRoutings)
    ON_COMMAND(0x801f, OnTraceUnitBehavior)
    ON_UPDATE_COMMAND_UI(0x801f, OnUpdateTraceUnitBehavior)
    ON_COMMAND(0x8020, OnEnableRandom)
    ON_UPDATE_COMMAND_UI(0x8020, OnUpdateEnableRandom)
    ON_UPDATE_COMMAND_UI(0x9c4c, OnUpdateShowPADS)
    ON_COMMAND(0x9c4e, OnFogOfWar)
    ON_UPDATE_COMMAND_UI(0x9c4e, OnUpdateFogOfWar)
    ON_UPDATE_COMMAND_UI(0x9c51, OnUpdateShowBITPADS)
    ON_COMMAND(0x9c5d, OnShowELEVATION)
    ON_COMMAND(0x9c5e, OnShowVISIBILITY)
    ON_COMMAND(0x9c5f, OnScriptsTrace)
    ON_UPDATE_COMMAND_UI(0x9c5f, OnUpdateScriptsTrace)
    ON_COMMAND(0x9c60, OnLabelForces)
    ON_UPDATE_COMMAND_UI(0x9c60, OnUpdateLabelForces)
    ON_COMMAND(0x9c61, OnFULLCHEATVIEW)
    ON_UPDATE_COMMAND_UI(0x9c61, OnUpdateFULLCHEATVIEW)
    ON_COMMAND(0x9c62, OnBw2)
    ON_UPDATE_COMMAND_UI(0x9c62, OnUpdateBw2)
    ON_COMMAND(0x9c63, OnImmobilizeFoeTroopers)
    ON_UPDATE_COMMAND_UI(0x9c63, OnUpdateImmobilizeFoeTroopers)
    ON_COMMAND(0x9c64, OnShowObjectsNearCursor)
    ON_UPDATE_COMMAND_UI(0x9c64, OnUpdateShowObjectsNearCursor)
    ON_COMMAND(0x9c65, OnNoCDOK)
    ON_UPDATE_COMMAND_UI(0x9c65, OnUpdateNoCDOK)
    ON_COMMAND(0x8006, OnShowTermpPermUntrafficable)
    ON_COMMAND(0x800a, OnClearMapOfMarks)
    ON_COMMAND(0x9c4c, OnShowPADS)
    ON_COMMAND(0x9c51, OnShowBITPADS)
    ON_WM_CREATE()
    ON_WM_DESTROY()
END_MESSAGE_MAP()

CMainFrame::CMainFrame()
{
    display_width = 0x280;
    display_height = 0x1e0;
    window_width = display_width;
    window_height = display_height;
    color_depth = 8;
    clipper = NULL;

    CoInitialize(NULL);

    for (size_t i = 0; i < sizeof(sub_0x0f0); i++)
        sub_0x0f0[i] = 0;

    lbutton_down_callback = 0;
    lbutton_up_callback = 0;
    rbutton_down_callback = 0;
    rbutton_up_callback = 0;
    mouse_move_callback = 0;
    key_dispatch_tables = NULL;
    key_dispatch_table = 0;
    key_up_callback = NULL;
    char_callback = NULL;
    timer_id = 0;
    key_modifier_bits = 0;
    records_marked = 0;

    MfcGlue_MainFrameConstructed();
}

/* 0x407940 */
CMainFrame::~CMainFrame()
{
    MfcGlue_MainFrameDestructing();
    CoUninitialize();
}

uint32_t CMainFrame::CMainFrame_Construct(void)
{
    ::new (MFC_THIS) CMainFrame;
    return (uint32_t)(uintptr_t)MFC_THIS;
}

void CMainFrame::DoDataExchange(CDataExchange *pDX)
{
    (void)pDX;
}

LRESULT CMainFrame::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    return MfcGlue_WindowProc(MFC_THIS, message, wParam, lParam);
}

int CMainFrame::OnCreate(LPCREATESTRUCT cs)
{
    return MfcGlue_OnCreate(MFC_THIS, cs);
}

void CMainFrame::OnDestroy()
{
    MfcGlue_OnDestroy(MFC_THIS);
}

void CMainFrame::OnClose()
{
    MfcGlue_OnClose(MFC_THIS);
}

void CMainFrame::OnPaletteChanged(CWnd *pFocusWnd)
{
    MfcGlue_OnPaletteChanged(pFocusWnd);
}

void CMainFrame::OnTimer(UINT nIDEvent)
{
    MfcGlue_OnTimer(MFC_THIS, nIDEvent);
}

void CMainFrame::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    MfcGlue_OnKeyDown(MFC_THIS, nChar, nRepCnt, nFlags);
}

void CMainFrame::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    MfcGlue_OnKeyUp(MFC_THIS, nChar, nRepCnt, nFlags);
}

void CMainFrame::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    MfcGlue_OnChar(MFC_THIS, nChar, nRepCnt, nFlags);
}

void CMainFrame::OnLButtonDown(UINT nFlags, CPoint point)
{
    MfcGlue_OnLButtonDown(MFC_THIS, nFlags, point.x, point.y);
}

void CMainFrame::OnLButtonUp(UINT nFlags, CPoint point)
{
    MfcGlue_OnLButtonUp(MFC_THIS, nFlags, point.x, point.y);
}

void CMainFrame::OnRButtonDown(UINT nFlags, CPoint point)
{
    MfcGlue_OnRButtonDown(MFC_THIS, nFlags, point.x, point.y);
}

void CMainFrame::OnRButtonUp(UINT nFlags, CPoint point)
{
    MfcGlue_OnRButtonUp(MFC_THIS, nFlags, point.x, point.y);
}

void CMainFrame::OnMouseMove(UINT nFlags, CPoint point)
{
    MfcGlue_OnMouseMove(MFC_THIS, nFlags, point.x, point.y);
}

void CMainFrame::OnUseConstantFrameTime()
{
    MfcGlue_Game_ToggleFixedTimestep();
}

void CMainFrame::OnUpdateUseConstantFrameTime(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_UpdateFixedTimestepCheck(pCmdUI);
}

void CMainFrame::OnUpdateShowTermpPermUntrafficable(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_OnUpdateUntrafficable(pCmdUI);
}

void CMainFrame::OnUpdateClearMapOfMarks(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_OnUpdateClearMapOfMarks(pCmdUI);
}

void CMainFrame::OnShowElevationContours()
{
    MfcGlue_Map_SelectDebugModeTwo();
}

void CMainFrame::OnUpdateShowElevationContours(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_OnUpdateShowElevationContours(pCmdUI);
}

void CMainFrame::Command800e()
{
    MfcGlue_CMainFrame_OnCommand800e();
}

void CMainFrame::Update800e(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_OnUpdateCommand800e(pCmdUI);
}

void CMainFrame::OnValidateDataStructures()
{
    MfcGlue_CMainFrame_Command_32784();
}

void CMainFrame::OnUpdateValidateDataStructures(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_UpdateLatchedCommandCheck(pCmdUI);
}

void CMainFrame::OnRunWindowed()
{
    MfcGlue_Display_ToggleKeepWindowed();
}

void CMainFrame::OnUpdateRunWindowed(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_UpdateKeepWindowedCheck(pCmdUI);
}

void CMainFrame::Command801d()
{
    MfcGlue_CMainFrame_EmptyCommand();
}

void CMainFrame::Update801d(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_OnUpdateCommand801d(pCmdUI);
}

void CMainFrame::OnDrawUnitRoutings()
{
    MfcGlue_Game_CycleWaypointMode();
}

void CMainFrame::OnUpdateDrawUnitRoutings(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_UpdateWaypointModeCheck(pCmdUI);
}

void CMainFrame::OnTraceUnitBehavior()
{
    MfcGlue_Game_RequestTargetTrace();
}

void CMainFrame::OnUpdateTraceUnitBehavior(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_EnableTargetTraceCommand(pCmdUI);
}

void CMainFrame::OnEnableRandom()
{
    MfcGlue_Game_ToggleVariableTimestepOption();
}

void CMainFrame::OnUpdateEnableRandom(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_UpdateVariableTimestepCommand(pCmdUI);
}

void CMainFrame::OnUpdateShowPADS(CCmdUI *pCmdUI)
{
    MfcGlue_ShowPads_UpdateUI(pCmdUI);
}

void CMainFrame::OnFogOfWar()
{
    MfcGlue_CMainFrame_Command_40014();
}

void CMainFrame::OnUpdateFogOfWar(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_OnUpdateFogOfWar(pCmdUI);
}

void CMainFrame::OnUpdateShowBITPADS(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_OnUpdateShowBITPADS(pCmdUI);
}

void CMainFrame::OnShowELEVATION()
{
    MfcGlue_Map_SelectDebugModeFive();
}

void CMainFrame::OnShowVISIBILITY()
{
    MfcGlue_Map_SelectDebugModeSix();
}

void CMainFrame::OnScriptsTrace()
{
    MfcGlue_Game_ToggleTargetTrace();
}

void CMainFrame::OnUpdateScriptsTrace(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_UpdateTargetTraceCheck(pCmdUI);
}

void CMainFrame::OnLabelForces()
{
    MfcGlue_Game_CycleCheatMode();
}

void CMainFrame::OnUpdateLabelForces(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_UpdateCheatModeCheck(pCmdUI);
}

void CMainFrame::OnFULLCHEATVIEW()
{
    MfcGlue_Game_ToggleCombinedCheat();
}

void CMainFrame::OnUpdateFULLCHEATVIEW(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_UpdateCombinedCheatCheck(pCmdUI);
}

void CMainFrame::OnBw2()
{
    MfcGlue_Flag4e2e3c_Toggle();
}

void CMainFrame::OnUpdateBw2(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_OnUpdateCommand0x9c62_Flag4e2e3c(pCmdUI);
}

void CMainFrame::OnImmobilizeFoeTroopers()
{
    MfcGlue_Game_ToggleParalysis();
}

void CMainFrame::OnUpdateImmobilizeFoeTroopers(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_UpdateParalysisCheck(pCmdUI);
}

void CMainFrame::OnShowObjectsNearCursor()
{
    MfcGlue_Flag4e2e38_Toggle();
}

void CMainFrame::OnUpdateShowObjectsNearCursor(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_OnUpdateCommand0x9c64_Flag4e2e38(pCmdUI);
}

void CMainFrame::OnNoCDOK()
{
    MfcGlue_CMainFrame_OnNoCDOK();
}

void CMainFrame::OnUpdateNoCDOK(CCmdUI *pCmdUI)
{
    MfcGlue_CMainFrame_OnUpdateNoCDOK(pCmdUI);
}

void CMainFrame::OnShowTermpPermUntrafficable()
{
    MfcGlue_Map_SelectDebugModeOne();
}

void CMainFrame::OnClearMapOfMarks()
{
    MfcGlue_Map_ClearDebugMode();
}

void CMainFrame::OnShowPADS()
{
    MfcGlue_Map_SelectDebugModeFour();
}

void CMainFrame::OnShowBITPADS()
{
    MfcGlue_Map_SelectDebugModeThree();
}

BEGIN_MESSAGE_MAP(App, CWinApp)
    ON_COMMAND(0x9c4d, OnAudioDiagnostics)
    ON_COMMAND(0xe101, OnOpen)
END_MESSAGE_MAP()

App::App() : CWinApp(NULL)
{
    MfcGlue_AppConstructed();
}

/* 0x4010c0 */
App::~App()
{
    MfcGlue_AppDestructing();
}

uint32_t App::App_Construct(void)
{
    ::new (MFC_THIS) App;
    return (uint32_t)(uintptr_t)MFC_THIS;
}

uint32_t App::App_Destroy(void)
{
    MFC_THIS->~App();
    return 0;
}

BOOL App::InitInstance()
{
    return MfcGlue_AppInitInstance(MFC_THIS);
}

int App::Run()
{
    return MfcGlue_AppRun(MFC_THIS);
}

void App::OnAudioDiagnostics()
{
    MfcGlue_Dialog_RunModalCommand();
}

void App::OnOpen()
{
    MfcGlue_Map_SelectFile();
}
