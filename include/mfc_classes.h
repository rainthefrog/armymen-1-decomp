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
    int32_t color_depth;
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
    afx_msg void OnUseConstantFrameTime();
    afx_msg void OnUpdateUseConstantFrameTime(CCmdUI *pCmdUI);
    afx_msg void OnUpdateShowTermpPermUntrafficable(CCmdUI *pCmdUI);
    afx_msg void OnUpdateClearMapOfMarks(CCmdUI *pCmdUI);
    afx_msg void OnShowElevationContours();
    afx_msg void OnUpdateShowElevationContours(CCmdUI *pCmdUI);
    afx_msg void Command800e();
    afx_msg void Update800e(CCmdUI *pCmdUI);
    afx_msg void OnValidateDataStructures();
    afx_msg void OnUpdateValidateDataStructures(CCmdUI *pCmdUI);
    afx_msg void OnRunWindowed();
    afx_msg void OnUpdateRunWindowed(CCmdUI *pCmdUI);
    afx_msg void Command801d();
    afx_msg void Update801d(CCmdUI *pCmdUI);
    afx_msg void OnDrawUnitRoutings();
    afx_msg void OnUpdateDrawUnitRoutings(CCmdUI *pCmdUI);
    afx_msg void OnTraceUnitBehavior();
    afx_msg void OnUpdateTraceUnitBehavior(CCmdUI *pCmdUI);
    afx_msg void OnEnableRandom();
    afx_msg void OnUpdateEnableRandom(CCmdUI *pCmdUI);
    afx_msg void OnUpdateShowPADS(CCmdUI *pCmdUI);
    afx_msg void OnFogOfWar();
    afx_msg void OnUpdateFogOfWar(CCmdUI *pCmdUI);
    afx_msg void OnUpdateShowBITPADS(CCmdUI *pCmdUI);
    afx_msg void OnShowELEVATION();
    afx_msg void OnShowVISIBILITY();
    afx_msg void OnScriptsTrace();
    afx_msg void OnUpdateScriptsTrace(CCmdUI *pCmdUI);
    afx_msg void OnLabelForces();
    afx_msg void OnUpdateLabelForces(CCmdUI *pCmdUI);
    afx_msg void OnFULLCHEATVIEW();
    afx_msg void OnUpdateFULLCHEATVIEW(CCmdUI *pCmdUI);
    afx_msg void OnBw2();
    afx_msg void OnUpdateBw2(CCmdUI *pCmdUI);
    afx_msg void OnImmobilizeFoeTroopers();
    afx_msg void OnUpdateImmobilizeFoeTroopers(CCmdUI *pCmdUI);
    afx_msg void OnShowObjectsNearCursor();
    afx_msg void OnUpdateShowObjectsNearCursor(CCmdUI *pCmdUI);
    afx_msg void OnNoCDOK();
    afx_msg void OnUpdateNoCDOK(CCmdUI *pCmdUI);
    afx_msg void OnShowTermpPermUntrafficable();
    afx_msg void OnClearMapOfMarks();
    afx_msg void OnShowPADS();
    afx_msg void OnShowBITPADS();
    DECLARE_MESSAGE_MAP()
};
MFC_STATIC_ASSERT(sizeof(CFrameWnd) == 0xbc, CFrameWnd_size_in_the_original);
MFC_STATIC_ASSERT(sizeof(struct CMainFrame) == 0x118, CMainFrame_runtime_class_size);
MFC_STATIC_ASSERT(offsetof(CMainFrame, m_hWnd) == 0x1c, CMainFrame_m_hWnd);
MFC_STATIC_ASSERT(offsetof(CMainFrame, color_depth) == 0xbc, CMainFrame_color_depth);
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
    afx_msg void OnAudioDiagnostics();
    afx_msg void OnOpen();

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
