#include <afxwin.h>
#include <new>
#include "dialog_glue.h"
#include "dialog_glue_dlg.h"

class ProviderDialog : public CDialog {
public:
    ProviderDialog(CWnd *pParent = NULL);
    virtual ~ProviderDialog();
    uint32_t list_index;
protected:
    virtual void DoDataExchange(CDataExchange *pDX);
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    virtual BOOL OnInitDialog();
    afx_msg void OnCancelClicked();
    afx_msg void OnBackClicked();
    afx_msg void OnNextClicked();
    afx_msg void OnProviderListSelChange();
    afx_msg void OnMove(int x, int y);
    DECLARE_MESSAGE_MAP()
};

ProviderDialog::ProviderDialog(CWnd *pParent) : CDialog(0x81, pParent)
{
    list_index = 0;
}
ProviderDialog::~ProviderDialog() {}
void ProviderDialog::DoDataExchange(CDataExchange *) {}
BEGIN_MESSAGE_MAP(ProviderDialog, CDialog)
    ON_COMMAND(2, OnCancelClicked)
    ON_COMMAND(1016, OnBackClicked)
    ON_COMMAND(1017, OnNextClicked)
    ON_CONTROL(1, 0x3fd, OnProviderListSelChange)
    ON_WM_MOVE()
END_MESSAGE_MAP()
LRESULT ProviderDialog::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    return (LRESULT)DialogGlue_ProviderDialog_FilterScreenSaver(DLG_SELF, message, wParam, lParam);
}
BOOL ProviderDialog::OnInitDialog()
{
    return (BOOL)DialogGlue_ProviderDialog_InitProviderList(DLG_SELF);
}
void ProviderDialog::OnCancelClicked() { DialogGlue_ProviderDialog_OnCancelClicked(DLG_SELF); }
void ProviderDialog::OnBackClicked() { DialogGlue_ProviderDialog_OnBackClicked(DLG_SELF); }
void ProviderDialog::OnNextClicked() { DialogGlue_ProviderDialog_OnNextClicked(DLG_SELF); }
void ProviderDialog::OnProviderListSelChange() { DialogGlue_ProviderDialog_OnProviderListSelChange(DLG_SELF); }
void ProviderDialog::OnMove(int x, int y) { DialogGlue_ProviderDialog_RedrawMainWindowOnMove(DLG_SELF, x, y); }

class ConnectionStatusDialog : public CDialog {
public:
    ConnectionStatusDialog(CWnd *pParent = NULL);
    virtual ~ConnectionStatusDialog();
protected:
    virtual void DoDataExchange(CDataExchange *pDX);
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    virtual BOOL OnInitDialog();
    DECLARE_MESSAGE_MAP()
};

ConnectionStatusDialog::ConnectionStatusDialog(CWnd *pParent) : CDialog(0x72, pParent)
{
}
ConnectionStatusDialog::~ConnectionStatusDialog() {}
void ConnectionStatusDialog::DoDataExchange(CDataExchange *) {}
BEGIN_MESSAGE_MAP(ConnectionStatusDialog, CDialog)
END_MESSAGE_MAP()
LRESULT ConnectionStatusDialog::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    return (LRESULT)DialogGlue_BaseInitDialog_FilterScreenSaver(DLG_SELF, message, wParam, lParam);
}
BOOL ConnectionStatusDialog::OnInitDialog()
{
    return (BOOL)DialogGlue_BaseInitDialog_Init(DLG_SELF);
}

class NetworkRoleDialog : public CDialog {
public:
    NetworkRoleDialog(CWnd *pParent = NULL);
    virtual ~NetworkRoleDialog();
    uint32_t radio_choice;
    uint8_t unknown_0x060[8];
protected:
    virtual void DoDataExchange(CDataExchange *pDX);
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    virtual BOOL OnInitDialog();
    afx_msg void OnCancelClicked();
    afx_msg void OnStartWarClicked();
    afx_msg void OnJoinFrayClicked();
    afx_msg void OnNextClicked();
    afx_msg void OnBackClicked();
    afx_msg void OnMove(int x, int y);
    DECLARE_MESSAGE_MAP()
};

NetworkRoleDialog::NetworkRoleDialog(CWnd *pParent) : CDialog(0x6c, pParent)
{
}
NetworkRoleDialog::~NetworkRoleDialog() {}
void NetworkRoleDialog::DoDataExchange(CDataExchange *) {}
BEGIN_MESSAGE_MAP(NetworkRoleDialog, CDialog)
    ON_COMMAND(2, OnCancelClicked)
    ON_COMMAND(1027, OnStartWarClicked)
    ON_COMMAND(1028, OnJoinFrayClicked)
    ON_COMMAND(1017, OnNextClicked)
    ON_COMMAND(1016, OnBackClicked)
    ON_WM_MOVE()
END_MESSAGE_MAP()
LRESULT NetworkRoleDialog::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    return (LRESULT)DialogGlue_NetworkRoleDialog_FilterScreenSaver(DLG_SELF, message, wParam, lParam);
}
BOOL NetworkRoleDialog::OnInitDialog()
{
    return (BOOL)DialogGlue_NetworkRoleDialog_InitRoleChoice(DLG_SELF);
}
void NetworkRoleDialog::OnCancelClicked() { DialogGlue_NetworkRoleDialog_OnCancelClicked(DLG_SELF); }
void NetworkRoleDialog::OnStartWarClicked() { DialogGlue_NetworkRoleDialog_OnStartWarClicked(DLG_SELF); }
void NetworkRoleDialog::OnJoinFrayClicked() { DialogGlue_NetworkRoleDialog_OnJoinFrayClicked(DLG_SELF); }
void NetworkRoleDialog::OnNextClicked() { DialogGlue_NetworkRoleDialog_OnNextClicked(DLG_SELF); }
void NetworkRoleDialog::OnBackClicked() { DialogGlue_NetworkRoleDialog_OnBackClicked(DLG_SELF); }
void NetworkRoleDialog::OnMove(int x, int y) { DialogGlue_NetworkRoleDialog_RedrawOnMove(DLG_SELF, x, y); }

class HostDialog : public CDialog {
public:
    HostDialog(CWnd *pParent = NULL);
    virtual ~HostDialog();
protected:
    virtual void DoDataExchange(CDataExchange *pDX);
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    virtual BOOL OnInitDialog();
    afx_msg void OnBackClicked();
    afx_msg void OnNextClicked();
    afx_msg void OnCancelClicked();
    afx_msg void OnSargeNameChange();
    afx_msg void OnBattleNameChange();
    afx_msg void OnMove(int x, int y);
    DECLARE_MESSAGE_MAP()
};

HostDialog::HostDialog(CWnd *pParent) : CDialog(0x83, pParent)
{
}
HostDialog::~HostDialog() {}
void HostDialog::DoDataExchange(CDataExchange *) {}
BEGIN_MESSAGE_MAP(HostDialog, CDialog)
    ON_COMMAND(108, OnBackClicked)
    ON_COMMAND(1017, OnNextClicked)
    ON_COMMAND(2, OnCancelClicked)
    ON_CONTROL(768, 0x3e9, OnSargeNameChange)
    ON_CONTROL(768, 0x401, OnBattleNameChange)
    ON_COMMAND(1016, OnBackClicked)
    ON_WM_MOVE()
END_MESSAGE_MAP()
LRESULT HostDialog::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    return (LRESULT)DialogGlue_HostDialog_FilterScreenSaver(DLG_SELF, message, wParam, lParam);
}
BOOL HostDialog::OnInitDialog()
{
    return (BOOL)DialogGlue_HostDialog_LoadNames(DLG_SELF);
}
void HostDialog::OnBackClicked() { DialogGlue_HostDialog_OnBackClicked(DLG_SELF); }
void HostDialog::OnNextClicked() { DialogGlue_HostDialog_OnNextClicked(DLG_SELF); }
void HostDialog::OnCancelClicked() { DialogGlue_HostDialog_OnCancelClicked(DLG_SELF); }
void HostDialog::OnSargeNameChange() { DialogGlue_HostDialog_OnSargeNameChange(DLG_SELF); }
void HostDialog::OnBattleNameChange() { DialogGlue_HostDialog_OnBattleNameChange(DLG_SELF); }
void HostDialog::OnMove(int x, int y) { DialogGlue_HostDialog_RedrawOnMove(DLG_SELF, x, y); }

class JoinDialog : public CDialog {
public:
    JoinDialog(CWnd *pParent = NULL);
    virtual ~JoinDialog();
protected:
    virtual void DoDataExchange(CDataExchange *pDX);
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    virtual BOOL OnInitDialog();
    afx_msg void OnCancelClicked();
    afx_msg void OnBackClicked();
    afx_msg void OnNextClicked();
    afx_msg void OnSargeNameUpdate();
    afx_msg void OnSessionTreeSelChanging(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnTimer(UINT nIDEvent);
    DECLARE_MESSAGE_MAP()
};

JoinDialog::JoinDialog(CWnd *pParent) : CDialog(0x82, pParent)
{
}
JoinDialog::~JoinDialog() {}
void JoinDialog::DoDataExchange(CDataExchange *) {}
BEGIN_MESSAGE_MAP(JoinDialog, CDialog)
    ON_COMMAND(2, OnCancelClicked)
    ON_COMMAND(1016, OnBackClicked)
    ON_COMMAND(1017, OnNextClicked)
    ON_CONTROL(1024, 0x402, OnSargeNameUpdate)
    ON_NOTIFY(65135, 0x400, OnSessionTreeSelChanging)
    ON_WM_TIMER()
END_MESSAGE_MAP()
LRESULT JoinDialog::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    return (LRESULT)DialogGlue_JoinDialog_FilterScreenSaver(DLG_SELF, message, wParam, lParam);
}
BOOL JoinDialog::OnInitDialog()
{
    return (BOOL)DialogGlue_JoinDialog_InitSessionTree(DLG_SELF);
}
void JoinDialog::OnCancelClicked() { DialogGlue_JoinDialog_OnCancelClicked(DLG_SELF); }
void JoinDialog::OnBackClicked() { DialogGlue_JoinDialog_OnBackClicked(DLG_SELF); }
void JoinDialog::OnNextClicked() { DialogGlue_JoinDialog_OnNextClicked(DLG_SELF); }
void JoinDialog::OnSargeNameUpdate() { DialogGlue_JoinDialog_OnSargeNameUpdate(DLG_SELF); }
void JoinDialog::OnSessionTreeSelChanging(NMHDR *pNMHDR, LRESULT *pResult) { DialogGlue_JoinDialog_OnSessionTreeSelChanging(DLG_SELF, pNMHDR, pResult); }
void JoinDialog::OnTimer(UINT nIDEvent) { DialogGlue_JoinDialog_RefreshSessionTree(DLG_SELF, nIDEvent); }

class AudioPreviewDialog : public CDialog {
public:
    AudioPreviewDialog(CWnd *pParent = NULL);
    virtual ~AudioPreviewDialog();
    uint32_t button_id;
    uint32_t selected_index;
    uint32_t previous_selected_index;
protected:
    virtual void DoDataExchange(CDataExchange *pDX);
    virtual BOOL OnInitDialog();
    afx_msg void OnSfxSoundsClicked();
    afx_msg void OnMusicClicked();
    afx_msg void OnPlayClicked();
    afx_msg void OnStopClicked();
    afx_msg void OnSoundListSelChange();
    afx_msg void OnExitClicked();
    afx_msg void OnVoiceClicked();
    DECLARE_MESSAGE_MAP()
};

AudioPreviewDialog::AudioPreviewDialog(CWnd *pParent) : CDialog(0xb5, pParent)
{
    selected_index = 0;
    previous_selected_index = 0xffffffff;
    button_id = 0;
    Audio_Close();
}
AudioPreviewDialog::~AudioPreviewDialog() {}
void AudioPreviewDialog::DoDataExchange(CDataExchange *) {}
BEGIN_MESSAGE_MAP(AudioPreviewDialog, CDialog)
    ON_COMMAND(1085, OnSfxSoundsClicked)
    ON_COMMAND(1084, OnMusicClicked)
    ON_COMMAND(1086, OnPlayClicked)
    ON_COMMAND(1087, OnStopClicked)
    ON_CONTROL(1, 0x440, OnSoundListSelChange)
    ON_COMMAND(1090, OnExitClicked)
    ON_COMMAND(1091, OnVoiceClicked)
END_MESSAGE_MAP()
BOOL AudioPreviewDialog::OnInitDialog()
{
    return (BOOL)DialogGlue_AudioPreviewDialog_InitSoundList(DLG_SELF);
}
void AudioPreviewDialog::OnSfxSoundsClicked() { DialogGlue_AudioPreviewDialog_OnSfxSoundsClicked(DLG_SELF); }
void AudioPreviewDialog::OnMusicClicked() { DialogGlue_AudioPreviewDialog_OnMusicClicked(DLG_SELF); }
void AudioPreviewDialog::OnPlayClicked() { DialogGlue_AudioPreviewDialog_OnPlayClicked(DLG_SELF); }
void AudioPreviewDialog::OnStopClicked() { DialogGlue_AudioPreviewDialog_OnStopClicked(DLG_SELF); }
void AudioPreviewDialog::OnSoundListSelChange() { DialogGlue_AudioPreviewDialog_OnSoundListSelChange(DLG_SELF); }
void AudioPreviewDialog::OnExitClicked() { DialogGlue_AudioPreviewDialog_OnExitClicked(DLG_SELF); }
void AudioPreviewDialog::OnVoiceClicked() { DialogGlue_AudioPreviewDialog_OnVoiceClicked(DLG_SELF); }

extern "C" {

void *ConnectionDlg_Create(void *mem) { return new (mem) ProviderDialog(NULL); }
void ConnectionDlg_Destroy(void *obj) { ((ProviderDialog *)obj)->~ProviderDialog(); }
typedef char assert_size_ConnectionDlg[sizeof(ProviderDialog) <= 0x60 ? 1 : -1];
typedef char assert_size_ConnectionStatusDialog[sizeof(ConnectionStatusDialog) <= 0x5c ? 1 : -1];
void *Dialog108_Create(void *mem) { return new (mem) NetworkRoleDialog(NULL); }
void Dialog108_Destroy(void *obj) { ((NetworkRoleDialog *)obj)->~NetworkRoleDialog(); }
typedef char assert_size_NetworkRoleDialog[sizeof(NetworkRoleDialog) <= 0x68 ? 1 : -1];
uint32_t Dialog131_RunModal(void)
{
    HostDialog dialog(NULL);
    return (uint32_t)dialog.DoModal();
}
typedef char assert_size_HostDialog[sizeof(HostDialog) <= 0x5c ? 1 : -1];
uint32_t Dialog130_RunModal(void)
{
    JoinDialog dialog(NULL);
    return (uint32_t)dialog.DoModal();
}
typedef char assert_size_JoinDialog[sizeof(JoinDialog) <= 0x5c ? 1 : -1];
uint32_t Dialog_RunModalCommand(void)
{
    AudioPreviewDialog dialog(NULL);
    return (uint32_t)dialog.DoModal();
}
typedef char assert_size_ListBoxDialog[sizeof(AudioPreviewDialog) <= 0x68 ? 1 : -1];

}
