#include <afxwin.h>
#include <new>
#include "dialog_glue.h"
#include "dialog_glue_dlg.h"

class ConnectionDlg : public CDialog {
public:
    ConnectionDlg(CWnd *pParent = NULL);
    virtual ~ConnectionDlg();
    uint32_t list_index;
protected:
    virtual void DoDataExchange(CDataExchange *pDX);
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    virtual BOOL OnInitDialog();
    afx_msg void Cmd_44f580();
    afx_msg void Cmd_44f480();
    afx_msg void Cmd_44f4a0();
    afx_msg void Cmd_44f5c0();
    afx_msg void OnMove(int x, int y);
    DECLARE_MESSAGE_MAP()
};

ConnectionDlg::ConnectionDlg(CWnd *pParent) : CDialog(0x81, pParent)
{
    list_index = 0;
}
ConnectionDlg::~ConnectionDlg() {}
void ConnectionDlg::DoDataExchange(CDataExchange *) {}
BEGIN_MESSAGE_MAP(ConnectionDlg, CDialog)
    ON_COMMAND(2, Cmd_44f580)
    ON_COMMAND(1016, Cmd_44f480)
    ON_COMMAND(1017, Cmd_44f4a0)
    ON_CONTROL(1, 0x3fd, Cmd_44f5c0)
    ON_WM_MOVE()
END_MESSAGE_MAP()
LRESULT ConnectionDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    return (LRESULT)DlgGlue_44f250(DLG_SELF, message, wParam, lParam);
}
BOOL ConnectionDlg::OnInitDialog()
{
    return (BOOL)DlgGlue_44f300(DLG_SELF);
}
void ConnectionDlg::Cmd_44f580() { DlgGlue_44f580(DLG_SELF); }
void ConnectionDlg::Cmd_44f480() { DlgGlue_44f480(DLG_SELF); }
void ConnectionDlg::Cmd_44f4a0() { DlgGlue_44f4a0(DLG_SELF); }
void ConnectionDlg::Cmd_44f5c0() { DlgGlue_44f5c0(DLG_SELF); }
void ConnectionDlg::OnMove(int x, int y) { DlgGlue_44f5e0(DLG_SELF, x, y); }

class vt_4a1338 : public CDialog {
public:
    vt_4a1338(CWnd *pParent = NULL);
    virtual ~vt_4a1338();
protected:
    virtual void DoDataExchange(CDataExchange *pDX);
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    virtual BOOL OnInitDialog();
    DECLARE_MESSAGE_MAP()
};

vt_4a1338::vt_4a1338(CWnd *pParent) : CDialog(0x72, pParent)
{
}
vt_4a1338::~vt_4a1338() {}
void vt_4a1338::DoDataExchange(CDataExchange *) {}
BEGIN_MESSAGE_MAP(vt_4a1338, CDialog)
END_MESSAGE_MAP()
LRESULT vt_4a1338::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    return (LRESULT)DlgGlue_44f610(DLG_SELF, message, wParam, lParam);
}
BOOL vt_4a1338::OnInitDialog()
{
    return (BOOL)DlgGlue_44f6c0(DLG_SELF);
}

class vt_4a1410 : public CDialog {
public:
    vt_4a1410(CWnd *pParent = NULL);
    virtual ~vt_4a1410();
    uint32_t radio_choice;
    uint8_t unknown_0x060[8];
protected:
    virtual void DoDataExchange(CDataExchange *pDX);
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    virtual BOOL OnInitDialog();
    afx_msg void Cmd_44f930();
    afx_msg void Cmd_44f950();
    afx_msg void Cmd_44f990();
    afx_msg void Cmd_44f820();
    afx_msg void Cmd_44f810();
    afx_msg void OnMove(int x, int y);
    DECLARE_MESSAGE_MAP()
};

vt_4a1410::vt_4a1410(CWnd *pParent) : CDialog(0x6c, pParent)
{
}
vt_4a1410::~vt_4a1410() {}
void vt_4a1410::DoDataExchange(CDataExchange *) {}
BEGIN_MESSAGE_MAP(vt_4a1410, CDialog)
    ON_COMMAND(2, Cmd_44f930)
    ON_COMMAND(1027, Cmd_44f950)
    ON_COMMAND(1028, Cmd_44f990)
    ON_COMMAND(1017, Cmd_44f820)
    ON_COMMAND(1016, Cmd_44f810)
    ON_WM_MOVE()
END_MESSAGE_MAP()
LRESULT vt_4a1410::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    return (LRESULT)DlgGlue_44f6d0(DLG_SELF, message, wParam, lParam);
}
BOOL vt_4a1410::OnInitDialog()
{
    return (BOOL)DlgGlue_44f770(DLG_SELF);
}
void vt_4a1410::Cmd_44f930() { DlgGlue_44f930(DLG_SELF); }
void vt_4a1410::Cmd_44f950() { DlgGlue_44f950(DLG_SELF); }
void vt_4a1410::Cmd_44f990() { DlgGlue_44f990(DLG_SELF); }
void vt_4a1410::Cmd_44f820() { DlgGlue_44f820(DLG_SELF); }
void vt_4a1410::Cmd_44f810() { DlgGlue_44f810(DLG_SELF); }
void vt_4a1410::OnMove(int x, int y) { DlgGlue_44fae0(DLG_SELF, x, y); }

class vt_4a14e8 : public CDialog {
public:
    vt_4a14e8(CWnd *pParent = NULL);
    virtual ~vt_4a14e8();
protected:
    virtual void DoDataExchange(CDataExchange *pDX);
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    virtual BOOL OnInitDialog();
    afx_msg void Cmd_44fcb0();
    afx_msg void Cmd_44fcc0();
    afx_msg void Cmd_44fe20();
    afx_msg void Cmd_44fe60();
    afx_msg void Cmd_44fe80();
    afx_msg void OnMove(int x, int y);
    DECLARE_MESSAGE_MAP()
};

vt_4a14e8::vt_4a14e8(CWnd *pParent) : CDialog(0x83, pParent)
{
}
vt_4a14e8::~vt_4a14e8() {}
void vt_4a14e8::DoDataExchange(CDataExchange *) {}
BEGIN_MESSAGE_MAP(vt_4a14e8, CDialog)
    ON_COMMAND(108, Cmd_44fcb0)
    ON_COMMAND(1017, Cmd_44fcc0)
    ON_COMMAND(2, Cmd_44fe20)
    ON_CONTROL(768, 0x3e9, Cmd_44fe60)
    ON_CONTROL(768, 0x401, Cmd_44fe80)
    ON_COMMAND(1016, Cmd_44fcb0)
    ON_WM_MOVE()
END_MESSAGE_MAP()
LRESULT vt_4a14e8::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    return (LRESULT)DlgGlue_44fb10(DLG_SELF, message, wParam, lParam);
}
BOOL vt_4a14e8::OnInitDialog()
{
    return (BOOL)DlgGlue_44fbb0(DLG_SELF);
}
void vt_4a14e8::Cmd_44fcb0() { DlgGlue_44fcb0(DLG_SELF); }
void vt_4a14e8::Cmd_44fcc0() { DlgGlue_44fcc0(DLG_SELF); }
void vt_4a14e8::Cmd_44fe20() { DlgGlue_44fe20(DLG_SELF); }
void vt_4a14e8::Cmd_44fe60() { DlgGlue_44fe60(DLG_SELF); }
void vt_4a14e8::Cmd_44fe80() { DlgGlue_44fe80(DLG_SELF); }
void vt_4a14e8::OnMove(int x, int y) { DlgGlue_44fea0(DLG_SELF, x, y); }

class vt_4a15c0 : public CDialog {
public:
    vt_4a15c0(CWnd *pParent = NULL);
    virtual ~vt_4a15c0();
protected:
    virtual void DoDataExchange(CDataExchange *pDX);
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    virtual BOOL OnInitDialog();
    afx_msg void Cmd_4505d0();
    afx_msg void Cmd_4503b0();
    afx_msg void Cmd_450410();
    afx_msg void Cmd_450220();
    afx_msg void Notify_4501b0(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnTimer(UINT nIDEvent);
    DECLARE_MESSAGE_MAP()
};

vt_4a15c0::vt_4a15c0(CWnd *pParent) : CDialog(0x82, pParent)
{
}
vt_4a15c0::~vt_4a15c0() {}
void vt_4a15c0::DoDataExchange(CDataExchange *) {}
BEGIN_MESSAGE_MAP(vt_4a15c0, CDialog)
    ON_COMMAND(2, Cmd_4505d0)
    ON_COMMAND(1016, Cmd_4503b0)
    ON_COMMAND(1017, Cmd_450410)
    ON_CONTROL(1024, 0x402, Cmd_450220)
    ON_NOTIFY(65135, 0x400, Notify_4501b0)
    ON_WM_TIMER()
END_MESSAGE_MAP()
LRESULT vt_4a15c0::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    return (LRESULT)DlgGlue_44fed0(DLG_SELF, message, wParam, lParam);
}
BOOL vt_4a15c0::OnInitDialog()
{
    return (BOOL)DlgGlue_44ff70(DLG_SELF);
}
void vt_4a15c0::Cmd_4505d0() { DlgGlue_4505d0(DLG_SELF); }
void vt_4a15c0::Cmd_4503b0() { DlgGlue_4503b0(DLG_SELF); }
void vt_4a15c0::Cmd_450410() { DlgGlue_450410(DLG_SELF); }
void vt_4a15c0::Cmd_450220() { DlgGlue_450220(DLG_SELF); }
void vt_4a15c0::Notify_4501b0(NMHDR *pNMHDR, LRESULT *pResult) { DlgGlue_4501b0(DLG_SELF, pNMHDR, pResult); }
void vt_4a15c0::OnTimer(UINT nIDEvent) { DlgGlue_450260(DLG_SELF, nIDEvent); }

class ListBoxDialog : public CDialog {
public:
    ListBoxDialog(CWnd *pParent = NULL);
    virtual ~ListBoxDialog();
    uint32_t button_id;
    uint32_t selected_index;
    uint32_t field_0x064;
protected:
    virtual void DoDataExchange(CDataExchange *pDX);
    virtual BOOL OnInitDialog();
    afx_msg void Cmd_450880();
    afx_msg void Cmd_450900();
    afx_msg void Cmd_450a00();
    afx_msg void Cmd_450aa0();
    afx_msg void Cmd_450be0();
    afx_msg void Cmd_450b00();
    afx_msg void Cmd_450980();
    DECLARE_MESSAGE_MAP()
};

ListBoxDialog::ListBoxDialog(CWnd *pParent) : CDialog(0xb5, pParent)
{
    selected_index = 0;
    field_0x064 = 0xffffffff;
    button_id = 0;
    Audio_Close();
}
ListBoxDialog::~ListBoxDialog() {}
void ListBoxDialog::DoDataExchange(CDataExchange *) {}
BEGIN_MESSAGE_MAP(ListBoxDialog, CDialog)
    ON_COMMAND(1085, Cmd_450880)
    ON_COMMAND(1084, Cmd_450900)
    ON_COMMAND(1086, Cmd_450a00)
    ON_COMMAND(1087, Cmd_450aa0)
    ON_CONTROL(1, 0x440, Cmd_450be0)
    ON_COMMAND(1090, Cmd_450b00)
    ON_COMMAND(1091, Cmd_450980)
END_MESSAGE_MAP()
BOOL ListBoxDialog::OnInitDialog()
{
    return (BOOL)DlgGlue_4506e0(DLG_SELF);
}
void ListBoxDialog::Cmd_450880() { DlgGlue_450880(DLG_SELF); }
void ListBoxDialog::Cmd_450900() { DlgGlue_450900(DLG_SELF); }
void ListBoxDialog::Cmd_450a00() { DlgGlue_450a00(DLG_SELF); }
void ListBoxDialog::Cmd_450aa0() { DlgGlue_450aa0(DLG_SELF); }
void ListBoxDialog::Cmd_450be0() { DlgGlue_450be0(DLG_SELF); }
void ListBoxDialog::Cmd_450b00() { DlgGlue_450b00(DLG_SELF); }
void ListBoxDialog::Cmd_450980() { DlgGlue_450980(DLG_SELF); }

extern "C" {

void *ConnectionDlg_Create(void *mem) { return new (mem) ConnectionDlg(NULL); }
void ConnectionDlg_Destroy(void *obj) { ((ConnectionDlg *)obj)->~ConnectionDlg(); }
typedef char assert_size_ConnectionDlg[sizeof(ConnectionDlg) <= 0x60 ? 1 : -1];
typedef char assert_size_vt_4a1338[sizeof(vt_4a1338) <= 0x5c ? 1 : -1];
void *Dlg108_Create(void *mem) { return new (mem) vt_4a1410(NULL); }
void Dlg108_Destroy(void *obj) { ((vt_4a1410 *)obj)->~vt_4a1410(); }
typedef char assert_size_vt_4a1410[sizeof(vt_4a1410) <= 0x68 ? 1 : -1];
uint32_t Dlg131_RunModal(void)
{
    vt_4a14e8 dialog(NULL);
    return (uint32_t)dialog.DoModal();
}
typedef char assert_size_vt_4a14e8[sizeof(vt_4a14e8) <= 0x5c ? 1 : -1];
uint32_t Dlg130_RunModal(void)
{
    vt_4a15c0 dialog(NULL);
    return (uint32_t)dialog.DoModal();
}
typedef char assert_size_vt_4a15c0[sizeof(vt_4a15c0) <= 0x5c ? 1 : -1];
uint32_t Dlg450640_RunModal(void)
{
    ListBoxDialog dialog(NULL);
    return (uint32_t)dialog.DoModal();
}
typedef char assert_size_ListBoxDialog[sizeof(ListBoxDialog) <= 0x68 ? 1 : -1];

}
