#pragma once
#include <afxwin.h>
#include <objbase.h>
#include <stdint.h>
#include "mfc_glue.h"

#define MFC_THIS_PASTE(a, b) a##b
#define MFC_THIS MFC_THIS_PASTE(th, is)
#define MFC_STATIC_ASSERT(cond, msg) typedef char mfc_assert_##msg[(cond) ? 1 : -1]

extern "C++" {

struct CMainFrame : public CFrameWnd {
    DECLARE_DYNCREATE(CMainFrame)
public:
    int32_t field_0x0bc;
    int32_t display_width;
    int32_t display_height;
    void *clipper;
    void * lbutton_down_callback;
    int32_t lbutton_up_callback;
    int32_t rbutton_down_callback;
    int32_t rbutton_up_callback;
    int32_t mouse_move_callback;
    void * key_up_callback;
    void * char_callback;
    const void *const *key_dispatch_table;
    const void *const *key_dispatch_tables;
    uint8_t sub_0x0f0[0x10];
    int32_t window_width;
    int32_t window_height;
    int32_t flipped_to_gdi;
    int32_t records_marked;
    uint32_t key_modifier_bits;
    int32_t timer_id;

    CMainFrame();
    virtual ~CMainFrame();
    virtual void DoDataExchange(CDataExchange *pDX);
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

    uint32_t CMainFrame_Construct(void);

    afx_msg int OnCreate(LPCREATESTRUCT cs);
    afx_msg void OnDestroy();
    afx_msg void OnClose();
    afx_msg void OnPaletteChanged(CWnd *pFocusWnd);
    afx_msg void OnTimer(UINT nIDEvent);
    afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
    afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
    afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void Command8003();
    afx_msg void Update8003(CCmdUI *pCmdUI);
    afx_msg void Update8006(CCmdUI *pCmdUI);
    afx_msg void Update800a(CCmdUI *pCmdUI);
    afx_msg void Command800b();
    afx_msg void Update800b(CCmdUI *pCmdUI);
    afx_msg void Command800e();
    afx_msg void Update800e(CCmdUI *pCmdUI);
    afx_msg void Command8010();
    afx_msg void Update8010(CCmdUI *pCmdUI);
    afx_msg void Command801b();
    afx_msg void Update801b(CCmdUI *pCmdUI);
    afx_msg void Command801d();
    afx_msg void Update801d(CCmdUI *pCmdUI);
    afx_msg void Command801e();
    afx_msg void Update801e(CCmdUI *pCmdUI);
    afx_msg void Command801f();
    afx_msg void Update801f(CCmdUI *pCmdUI);
    afx_msg void Command8020();
    afx_msg void Update8020(CCmdUI *pCmdUI);
    afx_msg void Update9c4c(CCmdUI *pCmdUI);
    afx_msg void Command9c4e();
    afx_msg void Update9c4e(CCmdUI *pCmdUI);
    afx_msg void Update9c51(CCmdUI *pCmdUI);
    afx_msg void Command9c5d();
    afx_msg void Command9c5e();
    afx_msg void Command9c5f();
    afx_msg void Update9c5f(CCmdUI *pCmdUI);
    afx_msg void Command9c60();
    afx_msg void Update9c60(CCmdUI *pCmdUI);
    afx_msg void Command9c61();
    afx_msg void Update9c61(CCmdUI *pCmdUI);
    afx_msg void Command9c62();
    afx_msg void Update9c62(CCmdUI *pCmdUI);
    afx_msg void Command9c63();
    afx_msg void Update9c63(CCmdUI *pCmdUI);
    afx_msg void Command9c64();
    afx_msg void Update9c64(CCmdUI *pCmdUI);
    afx_msg void Command9c65();
    afx_msg void Update9c65(CCmdUI *pCmdUI);
    afx_msg void Command8006();
    afx_msg void Command800a();
    afx_msg void Command9c4c();
    afx_msg void Command9c51();
    DECLARE_MESSAGE_MAP()
};
MFC_STATIC_ASSERT(sizeof(CFrameWnd) == 0xbc, CFrameWnd_size_in_the_original);
MFC_STATIC_ASSERT(sizeof(struct CMainFrame) == 0x118, CMainFrame_runtime_class_size);
MFC_STATIC_ASSERT(offsetof(CMainFrame, m_hWnd) == 0x1c, CMainFrame_m_hWnd);
MFC_STATIC_ASSERT(offsetof(CMainFrame, field_0x0bc) == 0xbc, CMainFrame_field_0x0bc);
MFC_STATIC_ASSERT(offsetof(CMainFrame, display_width) == 0xc0, CMainFrame_display_width);
MFC_STATIC_ASSERT(offsetof(CMainFrame, rbutton_up_callback) == 0xd8, CMainFrame_rbutton_up_callback);
MFC_STATIC_ASSERT(offsetof(CMainFrame, key_up_callback) == 0xe0, CMainFrame_key_up_callback);
MFC_STATIC_ASSERT(offsetof(CMainFrame, char_callback) == 0xe4, CMainFrame_char_callback);
MFC_STATIC_ASSERT(offsetof(CMainFrame, sub_0x0f0) == 0xf0, CMainFrame_sub_0x0f0);
MFC_STATIC_ASSERT(offsetof(CMainFrame, window_width) == 0x100, CMainFrame_window_width);
MFC_STATIC_ASSERT(offsetof(CMainFrame, window_height) == 0x104, CMainFrame_window_height);
MFC_STATIC_ASSERT(offsetof(CMainFrame, flipped_to_gdi) == 0x108, CMainFrame_flipped_to_gdi);
MFC_STATIC_ASSERT(offsetof(CMainFrame, key_modifier_bits) == 0x110, CMainFrame_key_modifier_bits);
MFC_STATIC_ASSERT(offsetof(CMainFrame, timer_id) == 0x114, CMainFrame_timer_id);
struct App : public CWinApp {
public:
    uint32_t product_version_ms;
    uint32_t product_version_ls;
    uint32_t file_version_ms;
    uint32_t file_version_ls;

    App();
    virtual ~App();
    virtual BOOL InitInstance();
    virtual int Run();
    afx_msg void OnCommand9c4d();
    afx_msg void OnCmde101();

    uint32_t App_Construct(void);
    uint32_t App_Destroy(void);
    uint32_t App_InitInstance(void);
    uint32_t App_RunMessageLoop(void);

    DECLARE_MESSAGE_MAP()
};
MFC_STATIC_ASSERT(sizeof(CWinApp) == 0xc0, CWinApp_size_in_the_original);
MFC_STATIC_ASSERT(sizeof(struct App) == 0xd0, App_object_size);
MFC_STATIC_ASSERT(offsetof(App, m_pMainWnd) == 0x1c, App_m_pMainWnd);
MFC_STATIC_ASSERT(offsetof(App, m_hInstance) == 0x68, App_m_hInstance);
MFC_STATIC_ASSERT(offsetof(App, m_lpCmdLine) == 0x70, App_m_lpCmdLine);
MFC_STATIC_ASSERT(offsetof(App, m_nCmdShow) == 0x74, App_m_nCmdShow);
MFC_STATIC_ASSERT(offsetof(App, product_version_ms) == 0xc0, App_product_version_ms);
MFC_STATIC_ASSERT(offsetof(App, file_version_ls) == 0xcc, App_file_version_ls);

}
