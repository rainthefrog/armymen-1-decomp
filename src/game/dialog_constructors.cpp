#include <afxwin.h>
#include "dialog_glue.h"

#define DLG_ON_MOVE_PREFIX() Screen_RequestRedraw()

class HostWaitingDialog : public CDialog {
public:
    HostWaitingDialog(CWnd *pParent = NULL);
    virtual ~HostWaitingDialog();
protected:
    virtual void DoDataExchange(CDataExchange *pDX);
    afx_msg void OnMove(int x, int y);
    DECLARE_MESSAGE_MAP()
};

HostWaitingDialog::HostWaitingDialog(CWnd *pParent) : CDialog(0xc3, pParent) {}
HostWaitingDialog::~HostWaitingDialog() {}
void HostWaitingDialog::DoDataExchange(CDataExchange *) {}
BEGIN_MESSAGE_MAP(HostWaitingDialog, CDialog)
    ON_WM_MOVE()
END_MESSAGE_MAP()
void HostWaitingDialog::OnMove(int, int)
{
    DLG_ON_MOVE_PREFIX();
    Default();
    ::RedrawWindow(m_hWnd, NULL, NULL, DLG_REDRAW_FLAGS);
}

class JoinWaitingDialog : public CDialog {
public:
    JoinWaitingDialog(CWnd *pParent = NULL);
    virtual ~JoinWaitingDialog();
protected:
    virtual void DoDataExchange(CDataExchange *pDX);
    afx_msg void OnMove(int x, int y);
    DECLARE_MESSAGE_MAP()
};

JoinWaitingDialog::JoinWaitingDialog(CWnd *pParent) : CDialog(0xc4, pParent) {}
JoinWaitingDialog::~JoinWaitingDialog() {}
void JoinWaitingDialog::DoDataExchange(CDataExchange *) {}
BEGIN_MESSAGE_MAP(JoinWaitingDialog, CDialog)
    ON_WM_MOVE()
END_MESSAGE_MAP()
void JoinWaitingDialog::OnMove(int, int)
{
    DLG_ON_MOVE_PREFIX();
    Default();
    ::RedrawWindow(m_hWnd, NULL, NULL, DLG_REDRAW_FLAGS);
}

#define DLG_TEXT_DIALOG_MOVE() \
    DLG_ON_MOVE_PREFIX(); \
    if (m_mode) { \
        HWND owner = m_hWndOwner; \
        if (owner == NULL) \
            owner = ::GetParent(m_hWnd); \
        ::RedrawWindow(CWnd::FromHandle(owner)->m_hWnd, NULL, NULL, DLG_REDRAW_FLAGS); \
    } \
    Default(); \
    ::RedrawWindow(m_hWnd, NULL, NULL, DLG_REDRAW_FLAGS)

class Dialog205 : public CDialog {
public:
    Dialog205(CWnd *pParent = NULL);
    virtual ~Dialog205();
    CString m_text;
    int m_mode;
protected:
    virtual void DoDataExchange(CDataExchange *pDX);
    virtual BOOL OnInitDialog();
    afx_msg void OnMove(int x, int y);
    afx_msg void OnEnd();
    DECLARE_MESSAGE_MAP()
};

Dialog205::Dialog205(CWnd *pParent) : CDialog(0xcd, pParent) {}
Dialog205::~Dialog205() {}
void Dialog205::DoDataExchange(CDataExchange *) {}
BEGIN_MESSAGE_MAP(Dialog205, CDialog)
    ON_WM_MOVE()
    ON_COMMAND(0x456, OnEnd)
END_MESSAGE_MAP()
BOOL Dialog205::OnInitDialog()
{
    CDialog::OnInitDialog();
    CWnd *text = GetDlgItem(0x455);
    if (text != NULL)
        text->SetWindowText(m_text);
    return TRUE;
}
void Dialog205::OnMove(int, int) { DLG_TEXT_DIALOG_MOVE(); }
void Dialog205::OnEnd() { EndDialog(0); }

class DialogRes206 : public CDialog {
public:
    DialogRes206(CWnd *pParent = NULL);
    virtual ~DialogRes206();
    CString m_text;
    int m_mode;
protected:
    virtual void DoDataExchange(CDataExchange *pDX);
    virtual BOOL OnInitDialog();
    afx_msg void OnMove(int x, int y);
    afx_msg void OnEnd();
    DECLARE_MESSAGE_MAP()
};

DialogRes206::DialogRes206(CWnd *pParent) : CDialog(0xce, pParent) {}
DialogRes206::~DialogRes206() {}
void DialogRes206::DoDataExchange(CDataExchange *) {}
BEGIN_MESSAGE_MAP(DialogRes206, CDialog)
    ON_WM_MOVE()
    ON_COMMAND(0x456, OnEnd)
END_MESSAGE_MAP()
BOOL DialogRes206::OnInitDialog()
{
    CDialog::OnInitDialog();
    CWnd *text = GetDlgItem(0x455);
    if (text != NULL)
        text->SetWindowText(m_text);
    return TRUE;
}
void DialogRes206::OnMove(int, int) { DLG_TEXT_DIALOG_MOVE(); }
void DialogRes206::OnEnd() { EndDialog(0); }

extern "C" {

uint32_t Dialog205_RunModal(const char *text, int32_t mode)
{
    Dialog205 dialog(NULL);
    dialog.m_text = text;
    dialog.m_mode = mode;
    return (uint32_t)dialog.DoModal();
}

uint32_t DialogRes206_RunModal(const char *text, int32_t mode)
{
    DialogRes206 dialog(NULL);
    dialog.m_text = text;
    dialog.m_mode = mode;
    return (uint32_t)dialog.DoModal();
}

}

typedef char assert_size_HostWaitingDialog[sizeof(HostWaitingDialog) == 0x5c ? 1 : -1];
typedef char assert_size_JoinWaitingDialog[sizeof(JoinWaitingDialog) == 0x5c ? 1 : -1];
typedef char assert_size_Dialog205[sizeof(Dialog205) == 0x64 ? 1 : -1];
typedef char assert_size_DialogRes206[sizeof(DialogRes206) == 0x64 ? 1 : -1];
