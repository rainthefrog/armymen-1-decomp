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
    ON_COMMAND(0x8003, Cmd8003)
    ON_UPDATE_COMMAND_UI(0x8003, Upd8003)
    ON_UPDATE_COMMAND_UI(0x8006, Upd8006)
    ON_UPDATE_COMMAND_UI(0x800a, Upd800a)
    ON_COMMAND(0x800b, Cmd800b)
    ON_UPDATE_COMMAND_UI(0x800b, Upd800b)
    ON_COMMAND(0x800e, Cmd800e)
    ON_UPDATE_COMMAND_UI(0x800e, Upd800e)
    ON_COMMAND(0x8010, Cmd8010)
    ON_UPDATE_COMMAND_UI(0x8010, Upd8010)
    ON_WM_CHAR()
    ON_COMMAND(0x801b, Cmd801b)
    ON_UPDATE_COMMAND_UI(0x801b, Upd801b)
    ON_COMMAND(0x801d, Cmd801d)
    ON_UPDATE_COMMAND_UI(0x801d, Upd801d)
    ON_COMMAND(0x801e, Cmd801e)
    ON_UPDATE_COMMAND_UI(0x801e, Upd801e)
    ON_COMMAND(0x801f, Cmd801f)
    ON_UPDATE_COMMAND_UI(0x801f, Upd801f)
    ON_COMMAND(0x8020, Cmd8020)
    ON_UPDATE_COMMAND_UI(0x8020, Upd8020)
    ON_UPDATE_COMMAND_UI(0x9c4c, Upd9c4c)
    ON_COMMAND(0x9c4e, Cmd9c4e)
    ON_UPDATE_COMMAND_UI(0x9c4e, Upd9c4e)
    ON_UPDATE_COMMAND_UI(0x9c51, Upd9c51)
    ON_COMMAND(0x9c5d, Cmd9c5d)
    ON_COMMAND(0x9c5e, Cmd9c5e)
    ON_COMMAND(0x9c5f, Cmd9c5f)
    ON_UPDATE_COMMAND_UI(0x9c5f, Upd9c5f)
    ON_COMMAND(0x9c60, Cmd9c60)
    ON_UPDATE_COMMAND_UI(0x9c60, Upd9c60)
    ON_COMMAND(0x9c61, Cmd9c61)
    ON_UPDATE_COMMAND_UI(0x9c61, Upd9c61)
    ON_COMMAND(0x9c62, Cmd9c62)
    ON_UPDATE_COMMAND_UI(0x9c62, Upd9c62)
    ON_COMMAND(0x9c63, Cmd9c63)
    ON_UPDATE_COMMAND_UI(0x9c63, Upd9c63)
    ON_COMMAND(0x9c64, Cmd9c64)
    ON_UPDATE_COMMAND_UI(0x9c64, Upd9c64)
    ON_COMMAND(0x9c65, Cmd9c65)
    ON_UPDATE_COMMAND_UI(0x9c65, Upd9c65)
    ON_COMMAND(0x8006, Cmd8006)
    ON_COMMAND(0x800a, Cmd800a)
    ON_COMMAND(0x9c4c, Cmd9c4c)
    ON_COMMAND(0x9c51, Cmd9c51)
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

uint32_t CMainFrame::CMainFrame_CMainFrame(void)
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

void CMainFrame::Cmd8003()
{
    MfcGlue_Cmd_409430();
}

void CMainFrame::Upd8003(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_409440(pCmdUI);
}

void CMainFrame::Upd8006(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_4094a0(pCmdUI);
}

void CMainFrame::Upd800a(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_4098c0(pCmdUI);
}

void CMainFrame::Cmd800b()
{
    MfcGlue_Cmd_4098d0();
}

void CMainFrame::Upd800b(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_4098e0(pCmdUI);
}

void CMainFrame::Cmd800e()
{
    MfcGlue_Cmd_4098f0();
}

void CMainFrame::Upd800e(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_409900(pCmdUI);
}

void CMainFrame::Cmd8010()
{
    MfcGlue_Cmd_409910();
}

void CMainFrame::Upd8010(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_409920(pCmdUI);
}

void CMainFrame::Cmd801b()
{
    MfcGlue_Cmd_409460();
}

void CMainFrame::Upd801b(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_409470(pCmdUI);
}

void CMainFrame::Cmd801d()
{
    MfcGlue_Cmd_409960();
}

void CMainFrame::Upd801d(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_409970(pCmdUI);
}

void CMainFrame::Cmd801e()
{
    MfcGlue_Cmd_409980();
}

void CMainFrame::Upd801e(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_4099a0(pCmdUI);
}

void CMainFrame::Cmd801f()
{
    MfcGlue_Cmd_4099c0();
}

void CMainFrame::Upd801f(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_4099d0(pCmdUI);
}

void CMainFrame::Cmd8020()
{
    MfcGlue_Cmd_4099e0();
}

void CMainFrame::Upd8020(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_409a00(pCmdUI);
}

void CMainFrame::Upd9c4c(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_409a60(pCmdUI);
}

void CMainFrame::Cmd9c4e()
{
    MfcGlue_Cmd_409a90();
}

void CMainFrame::Upd9c4e(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_409aa0(pCmdUI);
}

void CMainFrame::Upd9c51(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_409a80(pCmdUI);
}

void CMainFrame::Cmd9c5d()
{
    MfcGlue_Cmd_409ab0();
}

void CMainFrame::Cmd9c5e()
{
    MfcGlue_Cmd_409ac0();
}

void CMainFrame::Cmd9c5f()
{
    MfcGlue_Cmd_409ad0();
}

void CMainFrame::Upd9c5f(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_409af0(pCmdUI);
}

void CMainFrame::Cmd9c60()
{
    MfcGlue_Cmd_409b40();
}

void CMainFrame::Upd9c60(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_409b60(pCmdUI);
}

void CMainFrame::Cmd9c61()
{
    MfcGlue_Cmd_409b80();
}

void CMainFrame::Upd9c61(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_409be0(pCmdUI);
}

void CMainFrame::Cmd9c62()
{
    MfcGlue_Cmd_409c00();
}

void CMainFrame::Upd9c62(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_409c20(pCmdUI);
}

void CMainFrame::Cmd9c63()
{
    MfcGlue_Cmd_409c40();
}

void CMainFrame::Upd9c63(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_409c60(pCmdUI);
}

void CMainFrame::Cmd9c64()
{
    MfcGlue_Cmd_409c80();
}

void CMainFrame::Upd9c64(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_409ca0(pCmdUI);
}

void CMainFrame::Cmd9c65()
{
    MfcGlue_Cmd_409cc0();
}

void CMainFrame::Upd9c65(CCmdUI *pCmdUI)
{
    MfcGlue_Upd_409cd0(pCmdUI);
}

void CMainFrame::Cmd8006()
{
    MfcGlue_Cmd_409490();
}

void CMainFrame::Cmd800a()
{
    MfcGlue_Cmd_4098b0();
}

void CMainFrame::Cmd9c4c()
{
    MfcGlue_Cmd_409a50();
}

void CMainFrame::Cmd9c51()
{
    MfcGlue_Cmd_409a70();
}

BEGIN_MESSAGE_MAP(App, CWinApp)
    ON_COMMAND(0x9c4d, OnCmd9c4d)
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

uint32_t App::App_Constructor(void)
{
    ::new (MFC_THIS) App;
    return (uint32_t)(uintptr_t)MFC_THIS;
}

uint32_t App::App_Destructor(void)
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

void App::OnCmd9c4d()
{
    MfcGlue_AppCmd_401690();
}

void App::OnCmde101()
{
    MfcGlue_AppCmd_401530();
}
