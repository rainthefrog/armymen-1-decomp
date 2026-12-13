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
    ON_COMMAND(0x8003, Command8003)
    ON_UPDATE_COMMAND_UI(0x8003, Update8003)
    ON_UPDATE_COMMAND_UI(0x8006, Update8006)
    ON_UPDATE_COMMAND_UI(0x800a, Update800a)
    ON_COMMAND(0x800b, Command800b)
    ON_UPDATE_COMMAND_UI(0x800b, Update800b)
    ON_COMMAND(0x800e, Command800e)
    ON_UPDATE_COMMAND_UI(0x800e, Update800e)
    ON_COMMAND(0x8010, Command8010)
    ON_UPDATE_COMMAND_UI(0x8010, Update8010)
    ON_WM_CHAR()
    ON_COMMAND(0x801b, Command801b)
    ON_UPDATE_COMMAND_UI(0x801b, Update801b)
    ON_COMMAND(0x801d, Command801d)
    ON_UPDATE_COMMAND_UI(0x801d, Update801d)
    ON_COMMAND(0x801e, Command801e)
    ON_UPDATE_COMMAND_UI(0x801e, Update801e)
    ON_COMMAND(0x801f, Command801f)
    ON_UPDATE_COMMAND_UI(0x801f, Update801f)
    ON_COMMAND(0x8020, Command8020)
    ON_UPDATE_COMMAND_UI(0x8020, Update8020)
    ON_UPDATE_COMMAND_UI(0x9c4c, Update9c4c)
    ON_COMMAND(0x9c4e, Command9c4e)
    ON_UPDATE_COMMAND_UI(0x9c4e, Update9c4e)
    ON_UPDATE_COMMAND_UI(0x9c51, Update9c51)
    ON_COMMAND(0x9c5d, Command9c5d)
    ON_COMMAND(0x9c5e, Command9c5e)
    ON_COMMAND(0x9c5f, Command9c5f)
    ON_UPDATE_COMMAND_UI(0x9c5f, Update9c5f)
    ON_COMMAND(0x9c60, Command9c60)
    ON_UPDATE_COMMAND_UI(0x9c60, Update9c60)
    ON_COMMAND(0x9c61, Command9c61)
    ON_UPDATE_COMMAND_UI(0x9c61, Update9c61)
    ON_COMMAND(0x9c62, Command9c62)
    ON_UPDATE_COMMAND_UI(0x9c62, Update9c62)
    ON_COMMAND(0x9c63, Command9c63)
    ON_UPDATE_COMMAND_UI(0x9c63, Update9c63)
    ON_COMMAND(0x9c64, Command9c64)
    ON_UPDATE_COMMAND_UI(0x9c64, Update9c64)
    ON_COMMAND(0x9c65, Command9c65)
    ON_UPDATE_COMMAND_UI(0x9c65, Update9c65)
    ON_COMMAND(0x8006, Command8006)
    ON_COMMAND(0x800a, Command800a)
    ON_COMMAND(0x9c4c, Command9c4c)
    ON_COMMAND(0x9c51, Command9c51)
    ON_WM_CREATE()
    ON_WM_DESTROY()
END_MESSAGE_MAP()

CMainFrame::CMainFrame()
{
    display_width = 0x280;
    display_height = 0x1e0;
    window_width = display_width;
    window_height = display_height;
    field_0x0bc = 8;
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

void CMainFrame::Command8003()
{
    MfcGlue_Command_409430();
}

void CMainFrame::Update8003(CCmdUI *pCmdUI)
{
    MfcGlue_Update_409440(pCmdUI);
}

void CMainFrame::Update8006(CCmdUI *pCmdUI)
{
    MfcGlue_Update_4094a0(pCmdUI);
}

void CMainFrame::Update800a(CCmdUI *pCmdUI)
{
    MfcGlue_Update_4098c0(pCmdUI);
}

void CMainFrame::Command800b()
{
    MfcGlue_Command_4098d0();
}

void CMainFrame::Update800b(CCmdUI *pCmdUI)
{
    MfcGlue_Update_4098e0(pCmdUI);
}

void CMainFrame::Command800e()
{
    MfcGlue_Command_4098f0();
}

void CMainFrame::Update800e(CCmdUI *pCmdUI)
{
    MfcGlue_Update_409900(pCmdUI);
}

void CMainFrame::Command8010()
{
    MfcGlue_Command_409910();
}

void CMainFrame::Update8010(CCmdUI *pCmdUI)
{
    MfcGlue_Update_409920(pCmdUI);
}

void CMainFrame::Command801b()
{
    MfcGlue_Command_409460();
}

void CMainFrame::Update801b(CCmdUI *pCmdUI)
{
    MfcGlue_Update_409470(pCmdUI);
}

void CMainFrame::Command801d()
{
    MfcGlue_Command_409960();
}

void CMainFrame::Update801d(CCmdUI *pCmdUI)
{
    MfcGlue_Update_409970(pCmdUI);
}

void CMainFrame::Command801e()
{
    MfcGlue_Command_409980();
}

void CMainFrame::Update801e(CCmdUI *pCmdUI)
{
    MfcGlue_Update_4099a0(pCmdUI);
}

void CMainFrame::Command801f()
{
    MfcGlue_Command_4099c0();
}

void CMainFrame::Update801f(CCmdUI *pCmdUI)
{
    MfcGlue_Update_4099d0(pCmdUI);
}

void CMainFrame::Command8020()
{
    MfcGlue_Command_4099e0();
}

void CMainFrame::Update8020(CCmdUI *pCmdUI)
{
    MfcGlue_Update_409a00(pCmdUI);
}

void CMainFrame::Update9c4c(CCmdUI *pCmdUI)
{
    MfcGlue_Update_409a60(pCmdUI);
}

void CMainFrame::Command9c4e()
{
    MfcGlue_Command_409a90();
}

void CMainFrame::Update9c4e(CCmdUI *pCmdUI)
{
    MfcGlue_Update_409aa0(pCmdUI);
}

void CMainFrame::Update9c51(CCmdUI *pCmdUI)
{
    MfcGlue_Update_409a80(pCmdUI);
}

void CMainFrame::Command9c5d()
{
    MfcGlue_Command_409ab0();
}

void CMainFrame::Command9c5e()
{
    MfcGlue_Command_409ac0();
}

void CMainFrame::Command9c5f()
{
    MfcGlue_Command_409ad0();
}

void CMainFrame::Update9c5f(CCmdUI *pCmdUI)
{
    MfcGlue_Update_409af0(pCmdUI);
}

void CMainFrame::Command9c60()
{
    MfcGlue_Command_409b40();
}

void CMainFrame::Update9c60(CCmdUI *pCmdUI)
{
    MfcGlue_Update_409b60(pCmdUI);
}

void CMainFrame::Command9c61()
{
    MfcGlue_Command_409b80();
}

void CMainFrame::Update9c61(CCmdUI *pCmdUI)
{
    MfcGlue_Update_409be0(pCmdUI);
}

void CMainFrame::Command9c62()
{
    MfcGlue_Command_409c00();
}

void CMainFrame::Update9c62(CCmdUI *pCmdUI)
{
    MfcGlue_Update_409c20(pCmdUI);
}

void CMainFrame::Command9c63()
{
    MfcGlue_Command_409c40();
}

void CMainFrame::Update9c63(CCmdUI *pCmdUI)
{
    MfcGlue_Update_409c60(pCmdUI);
}

void CMainFrame::Command9c64()
{
    MfcGlue_Command_409c80();
}

void CMainFrame::Update9c64(CCmdUI *pCmdUI)
{
    MfcGlue_Update_409ca0(pCmdUI);
}

void CMainFrame::Command9c65()
{
    MfcGlue_Command_409cc0();
}

void CMainFrame::Update9c65(CCmdUI *pCmdUI)
{
    MfcGlue_Update_409cd0(pCmdUI);
}

void CMainFrame::Command8006()
{
    MfcGlue_Command_409490();
}

void CMainFrame::Command800a()
{
    MfcGlue_Command_4098b0();
}

void CMainFrame::Command9c4c()
{
    MfcGlue_Command_409a50();
}

void CMainFrame::Command9c51()
{
    MfcGlue_Command_409a70();
}

BEGIN_MESSAGE_MAP(App, CWinApp)
    ON_COMMAND(0x9c4d, OnCommand9c4d)
    ON_COMMAND(0xe101, OnCmde101)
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

void App::OnCommand9c4d()
{
    MfcGlue_AppCommand_401690();
}

void App::OnCmde101()
{
    MfcGlue_AppCommand_401530();
}
