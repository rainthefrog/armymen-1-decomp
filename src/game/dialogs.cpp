#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

#undef TreeView_InsertItem

#ifndef TV_FIRST
#define TV_FIRST                0x1100
#endif
#ifndef TVM_INSERTITEMA
#define TVM_INSERTITEMA         (TV_FIRST + 0)
#define TVM_SETIMAGELIST        (TV_FIRST + 9)
#define TVM_GETNEXTITEM         (TV_FIRST + 10)
#define TVM_SELECTITEM          (TV_FIRST + 11)
#define TVM_GETITEMA            (TV_FIRST + 12)
#define TVM_SETITEMA            (TV_FIRST + 13)
#define TVGN_ROOT               0x0000
#define TVGN_NEXT               0x0001
#define TVGN_CARET              0x0009
#endif

/* 0x44f250 */
uint32_t ObjUntyped::ProviderDialog_FilterScreenSaver(int32_t message, int32_t wparam, uint32_t lparam)
{
    uint32_t dialog = (uint32_t)this;
    if (message == WM_SYSCOMMAND && wparam == SC_SCREENSAVE) {
        return 1;
    }
    return ((struct ObjUntyped *)((void *)dialog))->lib_CWnd_WindowProc((uint32_t)message, (uint32_t)wparam, lparam);
}

/* 0x44f300 */
uint32_t ProviderDialog::InitProviderList(void)
{
    struct ProviderDialog * self = this;
    uint32_t length = 0x27;
    char provider[0x28];
    WCHAR provider_wide[0x28];
    int32_t dialog = (int32_t)(uintptr_t)self;

    ((struct ObjUntyped *)(dialog))->lib_CDialog_OnInitDialog();
    ((struct ObjUntyped *)(dialog))->lib_CWnd_SendDlgItemMessage(0x3eb, WM_SETFONT, g_italicDialogFont, (void *)1);

    struct ListBoxWindow *list = (struct ListBoxWindow *)(uintptr_t)((struct ObjUntyped *)(dialog))->lib_CWnd_GetDlgItem(0x3fd);
    if (list == NULL)
        return 1;

    g_providerListBox = (uint32_t)(uintptr_t)list;
    g_previousFocusWindow = ((struct ObjUntyped *)(dialog))->lib_CWnd_SetFocus();
    g_providerAddressBuffer = 0;
    g_providerInitResetWord = 0;
    uint32_t result = (uint32_t)(uintptr_t)((struct NetConnection *)(g_netConnection))->Net_CreateDirectPlay(0);
    if (result != 0) {
        ((struct ObjUntyped *)(result == 0x80040154u || result == 0x80040155u ? 0xef15 : 0x15))->Net_ShowResourceError();
        return 1;
    }

    struct NetConnection *connection = g_netConnection;
    ((struct NetConnection *)(connection))->Net_EnumerateConnections((uint32_t)(uintptr_t)connection->application_guid, (uint32_t)(uintptr_t)ProviderListBox_AddProvider, (uint32_t)(uintptr_t)list, 0);

    uint32_t found = ((struct NetConnection *)(g_netConnection))->Registry_ReadValue((uint32_t)(uintptr_t)g_providerRegistryName, (uint32_t)(uintptr_t)provider, (uint32_t)(uintptr_t)&length);
    LRESULT (WINAPI *send_message)(HWND, UINT, WPARAM, LPARAM) = imp_SendMessageA;
    if (found != 0) {
        Text_ConvertMultibyteToWide(provider_wide, provider, 0x27);
        Guid_ParseWideString((uint32_t)(uintptr_t)provider_wide, g_providerGuid);

        int32_t index = 0;
        LRESULT count = send_message((HWND)list->window_handle, LB_GETCOUNT, 0, 0);
        while (index < count) {
            LRESULT item = send_message((HWND)list->window_handle, LB_GETITEMDATA, index, 0);
            if (Guid_CompareEquality(g_providerGuid, (void *)(uintptr_t)item) != 0) {
                self->selected_index = index;
                break;
            }
            ++index;
            count = send_message((HWND)list->window_handle, LB_GETCOUNT, 0, 0);
        }
    }

    send_message((HWND)list->window_handle, LB_SETCURSEL, self->selected_index, 0);
    self->selected_index = (uint32_t)send_message((HWND)list->window_handle, LB_GETCURSEL, 0, 0);
    ((struct ObjUntyped *)(dialog))->lib_CWnd_SendDlgItemMessage(0x3f9, WM_SETCURSOR, 0, NULL);
    return 1;
}

/* 0x44f480 */
uint32_t ObjUntyped::ProviderDialog_CloseAfterListCleanup(void)
{
    uint32_t dialog = (uint32_t)this;
    uint32_t esi;
    uint32_t eax;
    uint32_t result;

    esi = dialog;
    eax = ProviderListBox_FreeProviderItems();
    ((struct ObjUntyped *)((void *)esi))->lib_CDialog_EndDialog(0x3f8);
    result = eax;
    return result;
}

/* 0x44f4a0 */
uint32_t ProviderDialog::ApplyProviderSelection(void)
{
    struct ProviderDialog * dialog = this;
    struct ConnectionListItem *item;
    struct ListBoxWindow *window;
    uint32_t result;

    ((struct ObjUntyped *)(g_netConnection))->Net_ResetSession();

    if (dialog->selected_index != -1) {
        window = (struct ListBoxWindow *)(uintptr_t)g_providerListBox;
        item = (struct ConnectionListItem *)(uintptr_t)imp_SendMessageA(
            window->window_handle, 0x199, dialog->selected_index, 0);
        if (item != NULL) {
            g_serviceProviderGuid = item->guid_dword_0;
            g_guid_dword_1 = item->guid_second_word;
            g_guid_dword_2 = item->guid_third_word;
            g_guid_dword_3 = item->guid_fourth_word;

            if (g_providerAddressBuffer != 0)
                lib_free((void *)(uintptr_t)g_providerAddressBuffer);
            g_providerAddressBuffer = 0;

            if (item->address_size != 0) {
                result = lib_malloc(item->address_size);
                g_providerAddressBuffer = result;
                if (result == 0) {
                    ProviderListBox_FreeProviderItems();
                    return ((struct ObjUntyped *)(dialog))->lib_CDialog_EndDialog(0x3f9);
                }
                memcpy((void *)(uintptr_t)result, item->address_data,
                       item->address_size);
            }

            if (((struct NetConnection *)(g_netConnection))->Net_CreateDirectPlay(g_providerAddressBuffer) != 0)
                ((struct ObjUntyped *)(0x15))->Net_ShowResourceError();
        }
    }

    ProviderListBox_FreeProviderItems();
    return ((struct ObjUntyped *)(dialog))->lib_CDialog_EndDialog(0x3f9);
}

/* 0x44f580 */
uint32_t ObjUntyped::ProviderDialog_CancelConnection(void)
{
    uint32_t dialog = (uint32_t)this;
    uint32_t pending;

    ProviderListBox_FreeProviderItems();
    ((struct ObjUntyped *)(g_netConnection))->Net_ResetSession();
    pending = g_providerAddressBuffer;
    if (pending != 0) {
        lib_free((void *)(uintptr_t)pending);
    }
    g_providerAddressBuffer = 0;
    return ((struct ObjUntyped *)((void *)(uintptr_t)dialog))->CDialog_OnCancel();
}

/* 0x44f5c0 */
uint32_t ProviderDialog::UpdateSelectedIndex(void)
{
    struct ProviderDialog * dialog = this;

    struct ListBoxWindow *window = (struct ListBoxWindow *)(uintptr_t)g_providerListBox;
    uint32_t result = (uint32_t)imp_SendMessageA((HWND)window->window_handle, LB_GETCURSEL, 0, 0);
    dialog->selected_index = result;
    return result;
}

/* 0x44f5e0 */
uint32_t ObjUntyped::ProviderDialog_RedrawMainWindowOnMove(uint32_t x, uint32_t y)
{
    int32_t dialog_address = (int32_t)this;
    Screen_RequestRedraw();
    ((struct ObjUntyped *)(g_mainFrame))->lib_CWnd_Default();
    return (uint32_t)imp_RedrawWindow(g_mainFrame->hwnd, 0, 0, (RDW_FRAME | RDW_UPDATENOW | RDW_ERASE | RDW_INVALIDATE));
}

/* 0x44f610 */
uint32_t ObjUntyped::BaseInitDialog_FilterScreenSaver(int32_t message, int32_t wparam, uint32_t lparam)
{
    uint32_t dialog = (uint32_t)this;
    if (message == WM_SYSCOMMAND && wparam == SC_SCREENSAVE) {
        return 1;
    }
    return ((struct ObjUntyped *)((void *)dialog))->lib_CWnd_WindowProc((uint32_t)message, (uint32_t)wparam, lparam);
}

/* 0x44f690 */
uint32_t ObjUntyped::BaseInitDialog_Destroy(void)
{
    void * dialog = (void *)this;
    return ((struct ObjUntyped *)(dialog))->lib_CDialog_Destruct();
}

/* 0x44f6c0 */
uint32_t ObjUntyped::BaseInitDialog_Init(void)
{
    uint32_t dialog = (uint32_t)this;
    ((struct ObjUntyped *)(dialog))->lib_CDialog_OnInitDialog();
    return 1;
}

/* 0x44f6d0 */
uint32_t ObjUntyped::NetworkRoleDialog_FilterScreenSaver(int32_t message, int32_t wparam, uint32_t lparam)
{
    uint32_t dialog = (uint32_t)this;
    if (message == WM_SYSCOMMAND && wparam == SC_SCREENSAVE) {
        return 1;
    }
    return ((struct ObjUntyped *)((void *)dialog))->lib_CWnd_WindowProc((uint32_t)message, (uint32_t)wparam, lparam);
}

/* 0x44f770 */
uint32_t ObjUntyped::NetworkRoleDialog_InitRoleChoice(void)
{
    int32_t dialog = (int32_t)this;
    ((struct ObjUntyped *)(dialog))->lib_CDialog_OnInitDialog();
    ((struct ObjUntyped *)(dialog))->lib_CWnd_SendDlgItemMessage(0x3ec, 0x30, g_italicDialogFont, (void *)(1));
    ((struct ObjUntyped *)(dialog))->lib_CWnd_SendDlgItemMessage(0x404, 0x30, g_dialogFont, (void *)(1));
    ((struct ObjUntyped *)(dialog))->lib_CWnd_SendDlgItemMessage(0x403, 0x30, g_dialogFont, (void *)(1));
    ((struct ObjUntyped *)(dialog))->lib_CWnd_SendDlgItemMessage(0x403, 0xf1, 0, 0);
    ((struct ObjUntyped *)(dialog))->lib_CWnd_SendDlgItemMessage(0x404, 0xf1, 1, 0);
    *(uint32_t *)(dialog + 0x5c) = 0;
    *(uint32_t *)(dialog + 0x60) = 0;
    *(uint32_t *)(dialog + 0x64) = 1;
    return 1;
}

/* 0x44f810 */
uint32_t ObjUntyped::NetworkRoleDialog_Close(void)
{
    uint32_t dialog = (uint32_t)this;
    return ((struct ObjUntyped *)((void *)dialog))->lib_CDialog_EndDialog(0x3f8);
}

/* 0x44f820 */
uint32_t NetworkRoleDialog::ApplyRoleChoice(void)
{
    struct NetworkRoleDialog * dialog = this;

    if (dialog->network_role_choice == 0) {
        if (((struct ObjUntyped *)((int32_t)(uintptr_t)dialog))->lib_CWnd_SendDlgItemMessage(0x404, 0xf0, 1, NULL) == 1) {
            g_netConnection->is_host = 0;
            g_game->network_role = 2;
            g_game->entering_play = 1;
        }
    } else if (dialog->network_role_choice == 1) {
        if (((struct ObjUntyped *)((int32_t)(uintptr_t)dialog))->lib_CWnd_SendDlgItemMessage(0x403, 0xf0, 1, NULL) == 1) {
            ((struct DriveManager *)(&g_driveManager))->FindCdrom(NULL);
            g_netConnection->is_host = 1;
            g_game->network_role = 1;
            g_game->entering_play = 1;
        }
    }

    ((struct ObjUntyped *)(dialog))->lib_CDialog_OnOK();
    return ((struct ObjUntyped *)(dialog))->lib_CDialog_EndDialog(0x3f9);
}

/* 0x44f930 */
uint32_t ObjUntyped::NetworkRoleDialog_Cancel(void)
{
    uint32_t this_ = (uint32_t)this;
    ((struct ObjUntyped *)(g_netConnection))->Net_ResetSession();
    return ((struct ObjUntyped *)((void *)(uintptr_t)this_))->CDialog_OnCancel();
}

/* 0x44f950 */
uint32_t ObjUntyped::NetworkRoleDialog_SelectHost(void)
{
    int32_t dialog = (int32_t)this;
    int32_t *esi = (int32_t *)dialog;
    int32_t eax = 1;
    esi[0x17] = eax;
    esi[0x18] = eax;
    ((struct ObjUntyped *)(dialog))->lib_CWnd_SendDlgItemMessage(0x403, 0xf1, eax, (void *)0);
    esi[0x19] = 0;
    ((struct ObjUntyped *)(dialog))->lib_CWnd_SendDlgItemMessage(0x404, 0xf1, 0, (void *)0);
    return 0;
}

/* 0x44f990 */
uint32_t ObjUntyped::NetworkRoleDialog_SelectJoin(void)
{
    int32_t dialog = (int32_t)this;
    struct GameWnd *esi = (struct GameWnd *)dialog;
    esi->radio_clear_first = 0;
    esi->radio_clear_second = 0;
    ((struct ObjUntyped *)(esi))->lib_CWnd_SendDlgItemMessage(0x403, 0xf1, 0, 0);
    esi->radio_selected = 1;
    ((struct ObjUntyped *)(esi))->lib_CWnd_SendDlgItemMessage(0x404, 0xf1, 1, 0);
    return 0;
}

/* 0x44f9e0 */
uint32_t ObjUntyped::NetworkRoleDialog_RunSessionDialog(void)
{
    int32_t dialog_address = (int32_t)this;
    struct NetworkRoleDialog *dialog = (struct NetworkRoleDialog *)(uintptr_t)dialog_address;

    if (dialog->network_role_choice == 1)
        return Dialog131_RunModal();
    return Dialog130_RunModal();
}

/* 0x44fa60 */
uint32_t ObjUntyped::HostDialog_Destroy(void)
{
    void * dialog = (void *)this;
    return ((struct ObjUntyped *)(dialog))->lib_CDialog_Destruct();
}

/* 0x44fad0 */
uint32_t ObjUntyped::JoinDialog_Destroy(void)
{
    void * dialog = (void *)this;
    return ((struct ObjUntyped *)(dialog))->lib_CDialog_Destruct();
}

/* 0x44fae0 */
uint32_t DialogWindow::NetworkRoleDialog_RedrawOnMove(uint32_t move_x, uint32_t move_y)
{
    struct DialogWindow * dialog = this;
    Screen_RequestRedraw();
    ((struct ObjUntyped *)(dialog))->lib_CWnd_Default();
    return imp_RedrawWindow(dialog->hwnd, NULL, NULL,
                            RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW | RDW_FRAME);
}

/* 0x44fb10 */
uint32_t ObjUntyped::HostDialog_FilterScreenSaver(int32_t message, int32_t wparam, uint32_t lparam)
{
    uint32_t dialog = (uint32_t)this;
    if (message == WM_SYSCOMMAND && wparam == SC_SCREENSAVE) {
        return 1;
    }
    return ((struct ObjUntyped *)((void *)dialog))->lib_CWnd_WindowProc((uint32_t)message, (uint32_t)wparam, lparam);
}

/* 0x44fbb0 */
uint32_t ObjUntyped::HostDialog_LoadNames(void)
{
    uint32_t dialog = (uint32_t)this;
    ((struct ObjUntyped *)(dialog))->lib_CDialog_OnInitDialog();
    ((struct ObjUntyped *)(dialog))->lib_CWnd_SendDlgItemMessage(0x3ed, 0x30, g_italicDialogFont, (void *)1);
    ((struct ObjUntyped *)(dialog))->lib_CWnd_SendDlgItemMessage(0x3ee, 0x30, g_dialogFont, (void *)1);
    ((struct ObjUntyped *)(dialog))->lib_CWnd_SendDlgItemMessage(0x3ef, 0x30, g_dialogFont, (void *)1);
    uint32_t size1 = 0x21, size2 = 0x21;
    *(char *)&g_netPlayerName = 0;
    *(char *)&g_netSessionName = 0;
    if (((struct NetConnection *)(g_netConnection))->Registry_ReadValue((uint32_t)g_playerRegistryName, (uint32_t)&g_netPlayerName, (uint32_t)&size1)) {
        ((struct ObjUntyped *)(dialog))->lib_CWnd_SetDlgItemText(0x3e9, (char *)&g_netPlayerName);
        const char *src = (const char *)&g_netPlayerName;
        char *dst = (char *)g_netConnection->local_army_name;
        do { *dst++ = *src; } while (*src++ != '\0');
    }
    if (((struct NetConnection *)(g_netConnection))->Registry_ReadValue((uint32_t)g_sessionRegistryName, (uint32_t)&g_netSessionName, (uint32_t)&size2)) {
        ((struct ObjUntyped *)(dialog))->lib_CWnd_SetDlgItemText(0x401, (char *)&g_netSessionName);
    }
    return 1;
}

/* 0x44fcb0 */
uint32_t ObjUntyped::HostDialog_Close(void)
{
    uint32_t dialog = (uint32_t)this;
    return ((struct ObjUntyped *)((void *)dialog))->lib_CDialog_EndDialog(0x3f8);
}

/* 0x44fcc0 */
uint32_t ObjUntyped::HostDialog_CreateSession(void)
{
    void * dialog = (void *)this;
    char text[40];
    uint16_t wide[40];

    Guid_FormatWideString((int32_t)(uintptr_t)g_providerGuid, wide);
    Text_ConvertWideToMultibyte(text, wide, 0x4e);
    ((struct NetConnection *)(g_netConnection))->Registry_WriteRecord((uint32_t)(uintptr_t)g_providerRegistryName, (uint32_t)(uintptr_t)text, 0x27);
    strcpy((char *)g_netConnection->local_army_name, (const char *)g_netPlayerNameAddress);

    if (strlen((const char *)g_sessionName) == 0 || strlen((const char *)g_netPlayerNameAddress) == 0)
        return 0;

    ((struct NetConnection *)(g_netConnection))->Registry_WriteSetting((uint32_t)(uintptr_t)g_playerRegistryName, (uint32_t)(uintptr_t)g_netPlayerNameAddress, 0x21);
    ((struct NetConnection *)(g_netConnection))->Registry_WriteSetting((uint32_t)(uintptr_t)g_sessionRegistryName, (uint32_t)(uintptr_t)g_sessionName, 0x21);

    if (Net_CreateSession((char *)g_sessionName) != 0) {
        ((struct ObjUntyped *)(0x18))->Net_ShowResourceError();
        return ((struct ObjUntyped *)(dialog))->lib_CDialog_EndDialog(2);
    }
    if (((struct NetConnection *)(g_netConnection))->Net_CreatePlayerAndRegister((uint32_t)(uintptr_t)g_netPlayerNameAddress, 0, 0, 0) != 0) {
        ((struct ObjUntyped *)(0x14))->Net_ShowResourceError();
        return ((struct ObjUntyped *)(dialog))->lib_CDialog_EndDialog(2);
    }
    if (g_providerAddressBuffer != 0)
        lib_free((void *)(uintptr_t)g_providerAddressBuffer);
    g_providerAddressBuffer = 0;
    return ((struct ObjUntyped *)(dialog))->lib_CDialog_EndDialog(0x3f9);
}

/* 0x44fe20 */
uint32_t ObjUntyped::HostDialog_Cancel(void)
{
    void * dialog = (void *)this;
    ((struct ObjUntyped *)(g_netConnection))->Net_ResetSession();
    if (g_providerAddressBuffer != 0) {
        lib_free((void *)(uintptr_t)g_providerAddressBuffer);
    }
    g_providerAddressBuffer = 0;
    return ((struct ObjUntyped *)(dialog))->CDialog_OnCancel();
}

/* 0x44fe60 */
uint32_t ObjUntyped::HostDialog_ReadPlayerName(void)
{
    uint32_t dialog = (uint32_t)this;
    return ((struct ObjUntyped *)(dialog))->lib_CWnd_GetDlgItemText(0x3e9, g_netPlayerNameAddress, 0x20);
}

/* 0x44fe80 */
uint32_t ObjUntyped::HostDialog_ReadSessionName(void)
{
    uint32_t dialog = (uint32_t)this;
    return ((struct ObjUntyped *)(dialog))->lib_CWnd_GetDlgItemText(0x401, g_sessionName, 0x20);
}

/* 0x44fea0 */
uint32_t ObjUntyped::HostDialog_RedrawOnMove(uint32_t x, uint32_t y)
{
    int32_t dialog_address = (int32_t)this;
    struct DialogWindow *dialog = (struct DialogWindow *)dialog_address;
    Screen_RequestRedraw();
    ((struct ObjUntyped *)(dialog))->lib_CWnd_Default();
    return (uint32_t)imp_RedrawWindow(dialog->hwnd, NULL, NULL, (RDW_FRAME | RDW_UPDATENOW | RDW_ERASE | RDW_INVALIDATE));
}

/* 0x44fed0 */
uint32_t ObjUntyped::JoinDialog_FilterScreenSaver(int32_t message, int32_t wparam, uint32_t lparam)
{
    uint32_t dialog = (uint32_t)this;
    if (message == WM_SYSCOMMAND && wparam == SC_SCREENSAVE) {
        return 1;
    }
    return ((struct ObjUntyped *)((void *)dialog))->lib_CWnd_WindowProc((uint32_t)message, (uint32_t)wparam, lparam);
}

/* 0x44ff70 */
uint32_t ObjUntyped::JoinDialog_InitSessionTree(void)
{
    int32_t dialog = (int32_t)this;

    ((struct ObjUntyped *)(dialog))->lib_CDialog_OnInitDialog();

    struct TreeViewWnd *control = (struct TreeViewWnd *)(uintptr_t)((struct ObjUntyped *)(dialog))->lib_CWnd_GetDlgItem(0x400);
    g_sessionTreeView = (uint32_t)(uintptr_t)control;
    HWND tree = control->hwnd;

    ((struct ObjUntyped *)(dialog))->lib_CWnd_SendDlgItemMessage(0x3f0, WM_SETFONT, g_italicDialogFont, (void *)1);
    ((struct ObjUntyped *)(dialog))->lib_CWnd_SendDlgItemMessage(0x3f1, WM_SETFONT, g_dialogFont, (void *)1);

    uint32_t size = 0x21;
    g_netPlayerName = 0;
    if (((struct NetConnection *)(g_netConnection))->Registry_ReadValue((uint32_t)(uintptr_t)g_playerRegistryName, (uint32_t)(uintptr_t)g_netPlayerNameAddress, (uint32_t)(uintptr_t)&size)) {
        ((struct ObjUntyped *)(dialog))->lib_CWnd_SetDlgItemText(0x402, (char *)g_netPlayerNameAddress);
        strcpy((char *)g_netConnection->local_army_name, (const char *)g_netPlayerNameAddress);
    }

    if (tree) {
        ((struct ObjUntyped *)(tree))->SessionTree_InitImageList();

        LRESULT (WINAPI *send_message)(HWND, UINT, WPARAM, LPARAM) = imp_SendMessageA;
        send_message(tree, 0x1101, 0, (LPARAM)0xffff0000);

        if (((struct NetConnection *)(g_netConnection))->Net_EnumerateSessions(0, (uint32_t)(uintptr_t)SessionTree_AddAndSelectSession, (uint32_t)(uintptr_t)tree, 0) == 0x88770118u)
            ((struct JoinDialog *)(dialog))->Cancel();

        g_sessionRefreshTimer = (uint32_t)imp_SetTimer(((struct TreeViewWnd *)(uintptr_t)dialog)->hwnd,
                                          3, 10000, NULL);

        if (((struct NetConnection *)(g_netConnection))->Net_EnumerateSessions(0, (uint32_t)(uintptr_t)SessionTree_AddAndSelectSession, (uint32_t)(uintptr_t)tree, g_sessionRefreshTimer ? 0x10 : 0) == 0x88770118u)
            ((struct JoinDialog *)(dialog))->Cancel();

        uint32_t item = (uint32_t)send_message(tree, 0x110a, 5, 0);
        g_enumeratedSessionItem = item;
        while (item != 0) {
            uint32_t child = (uint32_t)send_message(tree, 0x110a, 4, item);
            g_treeSelectedItem = child;
            while (child != 0) {
                child = (uint32_t)send_message(tree, 0x110a, 1, child);
                send_message(tree, 0x1101, 0, g_treeSelectedItem);
                g_treeSelectedItem = child;
            }

            g_treeQueryItem = g_enumeratedSessionItem;
            g_treeQueryText = (uint32_t)(uintptr_t)g_sessionName;
            g_treeQueryTextCapacity = 0x20;
            send_message(tree, 0x110c, 0, (LPARAM)g_treeItemQuery);
            Net_EnumeratePlayers(g_treeQueryPayload, (uint32_t)(uintptr_t)SessionTree_AddPlayer,
                      (uint32_t)(uintptr_t)tree, 0x80);

            item = (uint32_t)send_message(tree, 0x110a, 6, g_enumeratedSessionItem);
            g_enumeratedSessionItem = item;
        }

        ((struct ObjUntyped *)(dialog))->lib_CWnd_GetDlgItemText(0x402, (char *)g_netPlayerNameAddress, 0x20);
        g_treeSelectedItem = (uint32_t)send_message(tree, 0x110a, 9, 0);
        g_previousFocusWindow = ((struct ObjUntyped *)(dialog))->lib_CWnd_SetFocus();
    }

    return 1;
}

/* 0x4501b0 */
uint32_t ObjUntyped::JoinDialog_HandleTreeNotification(void *record, void *result)
{
    uint32_t dialog = (uint32_t)this;
    memcpy(g_treeNotification, record, 0x68);

    struct TreeViewWnd *control = (struct TreeViewWnd *)(uintptr_t)g_sessionTreeView;
    HWND tree = (HWND)control->hwnd;
    if (tree == NULL) {
        *(uint32_t *)result = 0xffffffffu;
        return (uint32_t)(uintptr_t)result;
    }

    ((struct ObjUntyped *)((int32_t)dialog))->lib_CWnd_GetDlgItemText(0x402, (char *)g_netPlayerNameAddress, 0x20);
    uint32_t selected = (uint32_t)imp_SendMessageA(tree, TVM_GETNEXTITEM, TVGN_CARET, 0);
    g_treeSelectedItem = selected;
    *(uint32_t *)result = 0;
    return selected;
}

/* 0x450220 */
uint32_t ObjUntyped::JoinDialog_UpdateNameAndSelection(void)
{
    uint32_t dialog = (uint32_t)this;
  uint32_t result = g_sessionTreeView;
  struct TreeViewWnd *control = (struct TreeViewWnd *)(uintptr_t)g_sessionTreeView;
  HWND tree = control->hwnd;
  if (tree != NULL) {
    ((struct ObjUntyped *)((int32_t)dialog))->lib_CWnd_GetDlgItemText(0x402, (char *)g_netPlayerNameAddress, 0x20);
    result = (uint32_t)imp_SendMessageA(tree, TVM_GETNEXTITEM, TVGN_CARET, 0);
    g_treeSelectedItem = result;
  }
  return result;
}

/* 0x450260 */
uint32_t ObjUntyped::JoinDialog_RefreshSessionTree(int32_t value)
{
    uint32_t dialog = (uint32_t)this;

    if ((uint32_t)value != g_sessionRefreshTimer)
        return (uint32_t)value;

    struct TreeViewWnd *tree = (struct TreeViewWnd *)(uintptr_t)g_sessionTreeView;
    if (!tree)
        return 0;

    HWND window = tree->hwnd;
    SessionTree_ClearSessionMarks();
    if (((struct NetConnection *)(g_netConnection))->Net_EnumerateSessions(0, (uint32_t)(uintptr_t)SessionTree_AddAndSelectSession, (uint32_t)(uintptr_t)window, 0x10) == 0x88770118u)
        ((struct JoinDialog *)((int32_t)dialog))->Cancel();
    SessionTree_RemoveUnmarkedSessions();

    LRESULT (WINAPI *send_message)(HWND, UINT, WPARAM, LPARAM) = imp_SendMessageA;
    uint32_t item = (uint32_t)send_message(window, 0x110a, 5, 0);
    g_enumeratedSessionItem = item;
    while (item != 0) {
        uint32_t child = (uint32_t)send_message(window, 0x110a, 4, item);
        g_treeSelectedItem = child;
        while (child != 0) {
            child = (uint32_t)send_message(window, 0x110a, 1, child);
            send_message(window, 0x1101, 0, g_treeSelectedItem);
            g_treeSelectedItem = child;
        }

        g_treeQueryItem = g_enumeratedSessionItem;
        g_treeQueryText = (uint32_t)(uintptr_t)g_sessionName;
        g_treeQueryTextCapacity = 0x20;
        send_message(window, 0x110c, 0, (LPARAM)g_treeItemQuery);
        Net_EnumeratePlayers(g_treeQueryPayload, (uint32_t)(uintptr_t)SessionTree_AddPlayer,
                  (uint32_t)(uintptr_t)window, 0x80);

        item = (uint32_t)send_message(window, 0x110a, 6, g_enumeratedSessionItem);
        g_enumeratedSessionItem = item;
    }

    ((struct ObjUntyped *)((int32_t)dialog))->lib_CWnd_GetDlgItemText(0x402, g_netPlayerNameAddress, 0x20);
    uint32_t selected = (uint32_t)send_message(window, 0x110a, 9, 0);
    g_treeSelectedItem = selected;
    return selected;
}

/* 0x4503b0 */
uint32_t ObjUntyped::JoinDialog_ResetConnectionAndClose(void)
{
    int32_t dialog = (int32_t)this;
    SessionTree_FreeSessionPayloads();
    if (g_sessionRefreshTimer != 0) {
        imp_KillTimer(*(HWND **)(dialog + 0x1c), g_sessionRefreshTimer);
        g_sessionRefreshTimer = 0;
    }
    ((struct ObjUntyped *)(g_netConnection))->Net_ResetSession();
    void *eax = ((struct NetConnection *)(g_netConnection))->Net_CreateDirectPlay(g_providerAddressBuffer);
    if (eax == 0) {
    } else {
        ((struct ObjUntyped *)(0x15))->Net_ShowResourceError();
    }
    ((struct ObjUntyped *)((void *)dialog))->lib_CDialog_EndDialog(0x3f8);
    return 0;
}

/* 0x450410 */
uint32_t ObjUntyped::JoinDialog_JoinSession(void)
{
    int32_t dialog = (int32_t)this;

    uint32_t result = 2;
    struct TreeViewWnd *control = (struct TreeViewWnd *)(uintptr_t)((struct ObjUntyped *)(dialog))->lib_CWnd_GetDlgItem(0x400);
    g_joinTreeControl = (uint32_t)(uintptr_t)control;
    HWND tree = control->hwnd;

    if (tree) {
        if (strlen((const char *)g_netPlayerNameAddress) == 0)
            return 0;

        uint32_t value = g_joinSessionPayload;
        if (value == 0) {
            LRESULT (WINAPI *send_message)(HWND, UINT, WPARAM, LPARAM) = imp_SendMessageA;
            uint32_t parent = (uint32_t)send_message(tree, 0x110a, 3, g_joinChildItem);
            g_treeSelectedItem = parent;
            if (parent == 0)
                return 0;
            g_treeQueryItem = parent;
            g_treeQueryText = (uint32_t)(uintptr_t)g_sessionName;
            g_treeQueryTextCapacity = 0x20;
            send_message(tree, 0x110c, 0, (LPARAM)g_treeItemQuery);
            value = g_treeQueryPayload;
        }

        if (g_sessionRefreshTimer != 0) {
            imp_KillTimer(((struct TreeViewWnd *)(uintptr_t)dialog)->hwnd, g_sessionRefreshTimer);
            g_sessionRefreshTimer = 0;
        }

        if (((struct NetConnection *)(g_netConnection))->Net_JoinSession((void *)(uintptr_t)value) != 0) {
            ((struct ObjUntyped *)(0x17))->Net_ShowResourceError();
        } else if (((struct NetConnection *)(g_netConnection))->Net_CreatePlayerAndRegister((uint32_t)(uintptr_t)g_netPlayerNameAddress, 0, 0, 0) != 0) {
            ((struct ObjUntyped *)(0x14))->Net_ShowResourceError();
        } else {
            uint16_t wide[40];
            char text[40];
            Guid_FormatWideString((int32_t)(uintptr_t)g_providerGuid, wide);
            Text_ConvertWideToMultibyte(text, wide, 0x4e);
            ((struct NetConnection *)(g_netConnection))->Registry_WriteRecord((uint32_t)(uintptr_t)g_providerRegistryName, (uint32_t)(uintptr_t)text, 0x27);
            strcpy((char *)g_netConnection->local_army_name, (const char *)g_netPlayerNameAddress);
            ((struct NetConnection *)(g_netConnection))->Registry_WriteSetting((uint32_t)(uintptr_t)g_playerRegistryName, (uint32_t)(uintptr_t)g_netPlayerNameAddress, 0x21);
            result = 0x3f9;
            Net_RefreshPlayerRoster();
        }
    }

    SessionTree_FreeSessionPayloads();
    if (g_providerAddressBuffer != 0)
        lib_free((void *)(uintptr_t)g_providerAddressBuffer);
    g_providerAddressBuffer = 0;
    return ((struct ObjUntyped *)((void *)(uintptr_t)dialog))->lib_CDialog_EndDialog(result);
}

/* 0x4505d0 */
uint32_t JoinDialog::Cancel(void)
{
    struct JoinDialog * dialog = this;
    SessionTree_FreeSessionPayloads();
    if (g_sessionRefreshTimer != 0) {
        imp_KillTimer((HWND)(intptr_t)dialog->window_handle, g_sessionRefreshTimer);
        g_sessionRefreshTimer = 0;
    }
    ((struct ObjUntyped *)(g_netConnection))->Net_ResetSession();
    return ((struct ObjUntyped *)((void *)dialog))->CDialog_OnCancel();
}

/* 0x450610 */
uint32_t ObjUntyped::Dialog_RedrawOnMove(uint32_t x, uint32_t y)
{
    int32_t dialog = (int32_t)this;
    Screen_RequestRedraw();
    ((struct ObjUntyped *)(dialog))->lib_CWnd_Default();
    return (uint32_t)imp_RedrawWindow(*(HWND *)(dialog + 0x1c), 0, 0, (RDW_FRAME | RDW_UPDATENOW | RDW_ERASE | RDW_INVALIDATE));
}

/* 0x4506e0 */
uint32_t AudioPreviewDialog::InitSoundList(void)
{
    struct AudioPreviewDialog * dialog = this;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)dialog))->lib_CDialog_OnInitDialog();
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)g_mainFrame->hwnd))->Audio_Open();
    Audio_MuteSfx();
    Audio_MuteMusic();
    Audio_MuteVoice();

    ((struct ObjUntyped *)((int32_t)(uintptr_t)dialog))->lib_CWnd_SendDlgItemMessage(0x43b, WM_SETFONT, g_italicDialogFont, (void *)1);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)dialog))->lib_CWnd_SendDlgItemMessage(0x43d, WM_SETFONT, g_dialogFont, (void *)1);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)dialog))->lib_CWnd_SendDlgItemMessage(0x43c, WM_SETFONT, g_dialogFont, (void *)1);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)dialog))->lib_CWnd_SendDlgItemMessage(0x443, WM_SETFONT, g_dialogFont, (void *)1);

    ((struct ObjUntyped *)((int32_t)(uintptr_t)dialog))->lib_CWnd_SendDlgItemMessage(0x43d, BM_SETCHECK, dialog->sound_category == 0, (void *)0);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)dialog))->lib_CWnd_SendDlgItemMessage(0x43c, BM_SETCHECK, dialog->sound_category == 1, (void *)0);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)dialog))->lib_CWnd_SendDlgItemMessage(0x443, BM_SETCHECK, dialog->sound_category == 2, (void *)0);

    if (g_soundListBox == 0) {
        g_soundListBox = (struct DialogWindow *)(uintptr_t)
            ((struct ObjUntyped *)((int32_t)(uintptr_t)dialog))->lib_CWnd_GetDlgItem(0x440);
        if (g_soundListBox == 0)
            return 1;
    }

    ((struct ObjUntyped *)(0))->SoundListBox_PopulateCategory();

    {
        typedef LRESULT (WINAPI *SendMessageA_t)(HWND, UINT, WPARAM, LPARAM);
        SendMessageA_t send_message = (SendMessageA_t)(uintptr_t)imp_SendMessageA;

        send_message(g_soundListBox->hwnd, LB_SETCURSEL, dialog->selected_index, 0);
        dialog->selected_index = (uint32_t)send_message(g_soundListBox->hwnd, LB_GETCURSEL, 0, 0);
    }

    if (g_game->sfx_enabled != 0)
        g_savedAudioFlags |= 1;
    g_game->sfx_enabled = 1;
    Audio_UnmuteSfx();

    if (g_game->music_enabled != 0)
        g_savedAudioFlags |= 8;
    g_game->music_enabled = 1;
    Audio_UnmuteMusic();

    if (g_game->voice_enabled != 0)
        g_savedAudioFlags |= 4;
    g_game->voice_enabled = 1;
    Audio_UnmuteVoice();

    return 1;
}

/* 0x450880 */
uint32_t AudioListDialog::AudioPreviewDialog_ShowSfx(void)
{
    struct AudioListDialog * dialog = this;
    uint32_t result;
    HWND hwnd;

    if (g_soundListBox == NULL) {
        result = ((struct ObjUntyped *)((int32_t)dialog))->lib_CWnd_GetDlgItem(0x440);
        g_soundListBox = (struct DialogWindow *)(uintptr_t)result;
        if (result == 0)
            return 0;
    } else {
        SoundListBox_ClearSounds();
    }

    ((struct ObjUntyped *)(0))->SoundListBox_PopulateCategory();
    dialog->selected_index = 0;
    hwnd = g_soundListBox->hwnd;
    imp_SendMessageA(hwnd, LB_SETCURSEL, 0, 0);
    result = (uint32_t)imp_SendMessageA(g_soundListBox->hwnd, LB_GETCURSEL, 0, 0);
    dialog->selected_index = result;
    return result;
}

/* 0x450900 */
uint32_t ObjUntyped::AudioPreviewDialog_ShowMusic(void)
{
    int32_t dialog_address = (int32_t)this;
    struct DialogWindow *dialog = (struct DialogWindow *)(uintptr_t)(uint32_t)dialog_address;
    struct DialogWindow *control = g_soundListBox;
    uint32_t result;

    if (control != NULL) {
        SoundListBox_ClearSounds();
    } else {
        result = ((struct ObjUntyped *)((int32_t)(uintptr_t)dialog))->lib_CWnd_GetDlgItem(0x440);
        g_soundListBox = (struct DialogWindow *)(uintptr_t)result;
        if (result == 0)
            return result;
        control = g_soundListBox;
    }

    ((struct ObjUntyped *)(1))->SoundListBox_PopulateCategory();
    dialog->selected_index = 0;
    imp_SendMessageA(control->hwnd, LB_SETCURSEL, 0, 0);
    result = (uint32_t)imp_SendMessageA(control->hwnd, LB_GETCURSEL, 0, 0);
    dialog->selected_index = result;
    return result;
}

/* 0x450980 */
uint32_t ObjUntyped::AudioPreviewDialog_ShowVoice(void)
{
    int32_t dialog_address = (int32_t)this;
    struct DialogWindow *dialog = (struct DialogWindow *)(uintptr_t)(uint32_t)dialog_address;
    struct DialogWindow *control = g_soundListBox;
    uint32_t result;

    if (control != NULL) {
        SoundListBox_ClearSounds();
    } else {
        result = ((struct ObjUntyped *)((int32_t)(uintptr_t)dialog))->lib_CWnd_GetDlgItem(0x440);
        g_soundListBox = (struct DialogWindow *)(uintptr_t)result;
        if (result == 0)
            return result;
        control = g_soundListBox;
    }

    ((struct ObjUntyped *)(2))->SoundListBox_PopulateCategory();
    dialog->selected_index = 0;
    imp_SendMessageA(control->hwnd, LB_SETCURSEL, 0, 0);
    result = (uint32_t)imp_SendMessageA(control->hwnd, LB_GETCURSEL, 0, 0);
    dialog->selected_index = result;
    return result;
}

/* 0x450a00 */
uint32_t ObjUntyped::AudioPreviewDialog_PlaySelectedSound(void)
{
    int32_t dialog_address = (int32_t)this;
    struct DialogWindow *dialog = (struct DialogWindow *)(uintptr_t)(uint32_t)dialog_address;
    struct DialogWindow *wnd = g_soundListBox;
    uint64_t selected_items_buffer;
    LRESULT result;

    if (dialog->previous_selected_index != UINT32_MAX) {
        imp_SendMessageA(wnd->hwnd, 0x189, dialog->previous_selected_index, (LPARAM)&selected_items_buffer);
        result = imp_SendMessageA(wnd->hwnd, 0x199, dialog->previous_selected_index, 0);
        if (result != (LRESULT)-1)
            ((struct ObjUntyped *)((int32_t)result))->Audio_StopSoundChain();
        dialog->previous_selected_index = UINT32_MAX;
    }

    imp_SendMessageA(wnd->hwnd, 0x189, dialog->selected_index, (LPARAM)&selected_items_buffer);
    result = imp_SendMessageA(wnd->hwnd, 0x199, dialog->selected_index, 0);
    if (result != (LRESULT)-1)
        return ((struct ObjUntyped *)((int32_t)result))->Audio_StartChannel();
    return (uint32_t)result;
}

/* 0x450aa0 */
uint32_t ObjUntyped::AudioPreviewDialog_StopSelectedSound(void)
{
    int32_t dialog_address = (int32_t)this;
    struct ListBoxDialogSelection *dialog = (struct ListBoxDialogSelection *)(uintptr_t)dialog_address;
    char stack_buf[0x44];
    uint32_t result;

    imp_SendMessageA(g_soundListBox->hwnd, 0x189, dialog->selected_index, (LPARAM)(uintptr_t)stack_buf);
    result = (uint32_t)imp_SendMessageA(g_soundListBox->hwnd, 0x199, dialog->selected_index, 0);
    if (result != 0xffffffffU) {
        result = (uint32_t)((struct ObjUntyped *)((int32_t)result))->Audio_StopChannel();
    }
    dialog->unused_064 = 0xffffffffU;
    return result;
}

/* 0x450b00 */
uint32_t ObjUntyped::AudioPreviewDialog_RestoreAudioAndAccept(void)
{
    uint32_t dialog_address = (uint32_t)this;
    uint32_t esi = dialog_address;
    uint32_t edi = 0;
    uint8_t al;

    SoundListBox_ClearSounds();

    al = g_savedAudioFlags;
    if ((al & 1) == 1) {
        g_savedAudioFlags = al & 0xfe;
        g_game->sfx_enabled = 1;
        Audio_UnmuteSfx();
    } else {
        g_game->sfx_enabled = edi;
        Audio_MuteSfx();
    }

    al = g_savedAudioFlags;
    if ((al & 8) == 8) {
        g_savedAudioFlags = al & 0xf7;
        g_game->music_enabled = 1;
        Audio_UnmuteMusic();
    } else {
        g_game->music_enabled = edi;
        Audio_MuteMusic();
    }

    al = g_savedAudioFlags;
    if ((al & 4) == 4) {
        g_savedAudioFlags = al & 0xfb;
        g_game->voice_enabled = 1;
        Audio_UnmuteVoice();
        g_soundListBox = (struct DialogWindow *)(edi);
        ((struct ObjUntyped *)((void *)esi))->lib_CDialog_OnOK();
        return 0;
    }

    g_game->voice_enabled = edi;
    Audio_MuteVoice();
    g_soundListBox = (struct DialogWindow *)(edi);
    ((struct ObjUntyped *)((void *)esi))->lib_CDialog_OnOK();
    return 0;
}

/* 0x450be0 */
uint32_t ObjUntyped::AudioPreviewDialog_UpdateSelectedIndex(void)
{
    int32_t dialog_address = (int32_t)this;
    uint32_t *esi = (uint32_t *)dialog_address;
    uint32_t eax = esi[0x18];
    esi[0x18] = eax;
    esi[0x19] = eax;

    struct DialogWindow *ecx = g_soundListBox;
    HWND hwnd = (HWND)ecx->hwnd;
    uint32_t result = imp_SendMessageA(hwnd, LB_GETCURSEL, 0, 0);

    esi[0x18] = result;
    return result;
}

/* 0x450c10 */
uint32_t AM_STDCALL ProviderListBox_AddProvider(void *provider_guid, void *address_source, uint32_t address_size, int32_t provider_descriptor, uint32_t enum_flags, int32_t list_box)
{
    void ** name_descriptor;
    name_descriptor = (void **)provider_descriptor;
    void * provider_name;
    provider_name = name_descriptor[2];
    void * handle_pointer;
    handle_pointer = (void **)(list_box + 0x1c);
    void * window_handle;
    window_handle = *(void **)handle_pointer;
    void *provider_item;
    void *address_buffer;
    uint32_t copy_size;
    copy_size = address_size;
    void * source_buffer;
    source_buffer = address_source;
    void * guid_first_word;
    guid_first_word = ((void **)provider_guid)[0];
    void * guid_second_word;
    guid_second_word = ((void **)provider_guid)[1];
    void * guid_third_word;
    guid_third_word = ((void **)provider_guid)[2];
    void * guid_fourth_word;
    guid_fourth_word = ((void **)provider_guid)[3];
    void *item_index;

    if (lib_strstr(provider_name, (char *)g_heatFilter) != 0) {
        goto	L_done;
    }
    if (lib_strstr(provider_name, (char *)g_mplayerFilter) != 0) {
        goto	L_done;
    }

    item_index = (void *)imp_SendMessageA((HWND)window_handle, LB_ADDSTRING, 0, (LPARAM)provider_name);
    if ((int32_t)item_index == -1) {
        goto	L_done;
    }

    provider_item = (void *)lib_malloc(0x18);
    if (provider_item == 0) {
        goto	L_done;
    }

    *(void **)provider_item = guid_first_word;
    ((void **)provider_item)[1] = guid_second_word;
    ((void **)provider_item)[2] = guid_third_word;
    ((void **)provider_item)[3] = guid_fourth_word;
    ((void **)provider_item)[4] = 0;
    ((void **)provider_item)[5] = 0;

    address_buffer = (void *)lib_malloc(copy_size);
    ((void **)provider_item)[4] = address_buffer;
    if (address_buffer == 0) {
        goto	L_done;
    }
    ((void **)provider_item)[5] = (void *)copy_size;

    {
        uint32_t remaining_units;
        remaining_units = copy_size >> 2;
        uint32_t * destination_word;
        destination_word = (uint32_t *)address_buffer;
        uint32_t * source_word;
        source_word = (uint32_t *)source_buffer;
        while (remaining_units > 0) {
            *destination_word = *source_word;
            destination_word++;
            source_word++;
            remaining_units--;
        }
        remaining_units = copy_size & 3;
        uint8_t * destination_byte;
        destination_byte = (uint8_t *)destination_word;
        uint8_t * source_byte;
        source_byte = (uint8_t *)source_word;
        while (remaining_units > 0) {
            *destination_byte = *source_byte;
            destination_byte++;
            source_byte++;
            remaining_units--;
        }
    }

    imp_SendMessageA((HWND)window_handle, 0x19a, (WPARAM)item_index, (LPARAM)provider_item);

L_done:
    return 1;
}

/* 0x450cf0 */
uint32_t AM_STDCALL SessionTree_AddPlayer(uint32_t player_id, uint32_t player_type, struct Sarge *player_descriptor, uint32_t enum_flags, void *tree_handle)
{
    TreeView_InsertItem(tree_handle, (uint32_t)player_descriptor->next_node, 0, -1);
    return 1;
}

/* 0x450d10 */
uint32_t AM_STDCALL SessionTree_AddAndSelectSession(int32_t session_descriptor, uint32_t timeout_pointer, uint8_t enum_flags, void *tree_handle)
{
    uint8_t callback_flags = enum_flags;
    void *session_payload;
    int32_t ebp;
    int32_t session_name;
    int32_t edx;
    int32_t ecx;
    int32_t item_handle;

    if ((callback_flags & 1) != 0) {
        return 0;
    }

    if (tree_handle == 0) {
        return 0;
    }

    session_payload = (void *)(uintptr_t)lib_malloc(0x14);
    if (session_payload == 0) {
        return 0;
    }

    ebp = ((struct NetConnection *)session_descriptor)->header_height_word;
    ((struct NetConnection *)session_payload)->leading_word = ebp;
    ebp = ((struct NetConnection *)session_descriptor)->map_object_cell_alias;
    ((struct NetConnection *)session_payload)->following_word = ebp;
    ebp = ((struct NetConnection *)session_descriptor)->linked_record;
    ((struct NetConnection *)session_payload)->header_height_word = ebp;
    ebp = ((struct NetConnection *)session_descriptor)->send_ring_index;
    ((struct NetConnection *)session_payload)->linked_record = 1;
    ((struct NetConnection *)session_payload)->map_object_cell_alias = ebp;

    session_name = ((struct NetConnection *)session_descriptor)->shadow_run_word;
    item_handle = (int32_t)TreeView_InsertItem(tree_handle, (uint32_t)session_name, (uint32_t)(uintptr_t)session_payload, 1);

    if (item_handle != 0) {
        imp_SendMessageA((HWND)tree_handle, TVM_SELECTITEM, TVGN_CARET, item_handle);
        return 1;
    }

    lib_free(session_payload);
    return 1;
}

struct SoundListEntry {
    uint32_t id;
    char text[0x44];
};

/* 0x450db0 */
uint32_t ObjUntyped::SoundListBox_PopulateCategory(void)
{
    int32_t sound_category = (int32_t)this;
    const struct SoundListEntry *sound_entry = NULL;

    if (sound_category == 0) {
        sound_entry = (const struct SoundListEntry *)g_sfxNames;
    } else if (sound_category == 1) {
        sound_entry = (const struct SoundListEntry *)g_musicNames;
    } else if (sound_category == 2) {
        sound_entry = (const struct SoundListEntry *)g_voiceNames;
    }

    if (g_soundListBox == NULL) {
        return 0;
    }

    while (sound_entry->id != 0xffffffffu) {
        SoundListBox_AddSound(sound_entry->id, (void *)sound_entry->text, (struct DialogWindow *)((int32_t)g_soundListBox), sound_category);
        sound_entry++;
    }

    g_soundListPopulated = 1;
    return 1;
}

/* 0x450e20 */
uint32_t AM_FASTCALL SoundListBox_AddSound(int32_t sound_id, void *sound_name, struct DialogWindow *list_box, int32_t sound_category)
{
    LRESULT item_index;
    uint32_t sound_source;
    uint32_t channel_flags;
    int32_t channel_handle;

    item_index = imp_SendMessageA(list_box->hwnd, LB_ADDSTRING, 0, (LPARAM)sound_name);

    if (sound_category == 0) {
        sound_source = g_sfxArchiveId;
        channel_flags = 0x1;
    } else if (sound_category == 1) {
        sound_source = g_musicArchiveId;
        channel_flags = 0x80a;
    } else if (sound_category == 2) {
        sound_source = g_voiceArchiveId;
        channel_flags = 0x806;
    } else {
        return 1;
    }

    if (item_index == -1) {
        return 1;
    }

    channel_handle = Audio_CreateChannel(sound_source, sound_id, 0, channel_flags);
    if (channel_handle == -1) {
        return 0;
    }

    Audio_AddActiveSound(sound_id, channel_handle, channel_flags);
    imp_SendMessageA(list_box->hwnd, 0x19a, (WPARAM)item_index, (LPARAM)channel_handle);
    return 1;
}

/* 0x450ec0 */
uint32_t ObjUntyped::SessionTree_InitImageList(void)
{
    void * tree_handle = (void *)this;
    void *image_list;
    HBITMAP session_bitmap;
    HBITMAP child_bitmap;

    g_treeInsertAfter = 0xffff0001;
    image_list = imp_ImageList_Create(25, 25, 0, 2, 0);
    if (image_list == NULL) {
        return 0;
    }

    session_bitmap = imp_LoadBitmapA((void *)(g_moduleHandle), MAKEINTRESOURCE(0x65));
    g_sessionImageIndex = (uint32_t)imp_ImageList_Add(image_list, session_bitmap, NULL);
    if (g_sessionImageIndex == 0xffffffff) {
        return 0;
    }

    imp_DeleteObject(session_bitmap);

    child_bitmap = imp_LoadBitmapA((void *)(g_moduleHandle), MAKEINTRESOURCE(0x67));
    g_treeChildImageIndex = (uint32_t)imp_ImageList_Add(image_list, child_bitmap, NULL);
    if (g_treeChildImageIndex == 0xffffffff) {
        return 0;
    }

    imp_DeleteObject(child_bitmap);

    if ((int32_t)imp_ImageList_GetImageCount(image_list) < 2) {
        return 0;
    }
    imp_SendMessageA((HWND)tree_handle, TVM_SETIMAGELIST, 0, (LPARAM)image_list);
    return 1;
}

/* 0x450f90 */
void * AM_FASTCALL SessionTree_MarkMatchingSession(uint32_t unused_ecx, uint32_t session_guid)
{
    struct TreeViewWnd *tree;
    struct ControlColorScheme *item;
    uint32_t item_query[10];
    uint32_t item_handle;
    HWND tree_handle;

    (void)unused_ecx;
    tree = (struct TreeViewWnd *)(uintptr_t)g_sessionTreeView;
    if (tree == NULL)
        return NULL;

    memset(item_query, 0, sizeof(item_query));
    tree_handle = (HWND)tree->hwnd;
    item_handle = (uint32_t)imp_SendMessageA(tree_handle, TVM_GETNEXTITEM, TVGN_ROOT, 0);
    if (item_handle == 0)
        return NULL;

    do {
        item_query[0] = 4;
        item_query[1] = item_handle;
        imp_SendMessageA(tree_handle, TVM_GETITEMA, 0, (LPARAM)item_query);
        item = (struct ControlColorScheme *)(uintptr_t)item_query[9];
        if (Guid_CompareEquality(item, (void *)(uintptr_t)session_guid) != 0) {
            item->alternate_state_color = 1;
            imp_SendMessageA(tree_handle, TVM_SETITEMA, 0, (LPARAM)item_query);
            return (void *)(uintptr_t)item_handle;
        }
        item_handle = (uint32_t)imp_SendMessageA(tree_handle, TVM_GETNEXTITEM, TVGN_NEXT, item_handle);
    } while (item_handle != 0);

    return NULL;
}

/* 0x451060 */
uint32_t AM_FASTCALL TreeView_InsertItem(void *tree_handle, uint32_t item_text, uint32_t item_payload, int32_t item_category)
{
    struct TreeInsertRequest msg;
    uint32_t item_descriptor[10];
    uint32_t image_index;
    uint32_t value;
    uint32_t inserted_item;

    if (item_category == 1 && SessionTree_MarkMatchingSession((uint32_t)(uintptr_t)tree_handle, item_payload) != NULL)
        return 0;

    item_descriptor[0] = 0x27;
    if (item_category == 1) {
        item_descriptor[0] = 0x2f;
        item_descriptor[2] = 2;
    }

    image_index = (item_category == 1) ? g_sessionImageIndex : g_treeChildImageIndex;
    item_descriptor[4] = item_text;
    item_descriptor[6] = image_index;
    item_descriptor[7] = image_index;
    item_descriptor[9] = item_payload;

    msg.insert_after = g_treeInsertAfter;
    memcpy(&msg.item_mask, item_descriptor, sizeof item_descriptor);

    if (item_category == -1)
        value = g_enumeratedSessionItem;
    else if (item_category == 1)
        value = 0xffff0000u;
    else if (item_category == 2)
        value = g_insertedSessionItem;
    else
        value = g_treeBranchItem;
    msg.parent_item = value;

    inserted_item = (uint32_t)imp_SendMessageA((HWND)tree_handle, TVM_INSERTITEMA, 0, (LPARAM)(uintptr_t)&msg);

    g_treeInsertAfter = inserted_item;
    if (item_category == 1) {
        g_insertedSessionItem = inserted_item;
        return inserted_item;
    }
    if (item_category == 2)
        g_treeBranchItem = inserted_item;
    return inserted_item;
}

/* 0x451160 */
uint32_t SessionTree_ClearSessionMarks(void)
{
    LPARAM item_query[10];
    int queried_item;
    int item_payload;
    int remaining_words;
    LPARAM *query_word;
    HWND tree_handle;
    int item_handle;

    if (g_sessionTreeView == 0) {
        return 0;
    }

    tree_handle = *(HWND *)(g_sessionTreeView + 0x1c);

    query_word = item_query;
    for (remaining_words = 10; remaining_words != 0; remaining_words = remaining_words - 1) {
        *query_word = 0;
        query_word = query_word + 1;
    }

    item_handle = imp_SendMessageA(tree_handle, TVM_GETNEXTITEM, TVGN_ROOT, 0);
    if (item_handle == 0) {
        return 0;
    }

    do {
        item_query[0] = 4;
        queried_item = item_handle;

        imp_SendMessageA(tree_handle, TVM_GETITEMA, 0, (LPARAM)item_query);

        if (item_payload != 0) {
            ((struct ControlColorScheme *)&item_payload)->alternate_state_color = 0;
        }

        imp_SendMessageA(tree_handle, TVM_SETITEMA, 0, (LPARAM)item_query);

        item_handle = imp_SendMessageA(tree_handle, TVM_GETNEXTITEM, TVGN_NEXT, item_handle);
    } while (item_handle != 0);

    return 0;
}

/* 0x451210 */
void SessionTree_RemoveUnmarkedSessions(void)
{
    struct TreeViewWnd *tree = (struct TreeViewWnd *)(uintptr_t)g_sessionTreeView;
    if (!tree) {
        return;
    }

    uint32_t item_query[10] = {0};

    LRESULT (WINAPI *send_message)(HWND, UINT, WPARAM, LPARAM) = imp_SendMessageA;
    HWND tree_handle = (HWND)tree->hwnd;
    uint32_t item_handle = (uint32_t)send_message(tree_handle, 0x110a, 0, 0);
    if (item_handle == 0) {
        return;
    }

    do {
        uint32_t next_item = (uint32_t)send_message(tree_handle, 0x110a, 1, (LPARAM)item_handle);

        item_query[0] = 4;
        item_query[1] = item_handle;
        send_message(tree_handle, 0x110c, 0, (LPARAM)item_query);

        struct TreeItemPayload *data = (struct TreeItemPayload *)(uintptr_t)item_query[9];
        if (data != NULL && data->retain_item == 0) {
            lib_free(data);
            send_message(tree_handle, 0x1101, 0, (LPARAM)item_handle);
        }

        item_handle = next_item;
    } while (item_handle != 0);
}

/* 0x4512c0 */
uint32_t SessionTree_FreeSessionPayloads(void)
{
    uint32_t result;
    uint32_t item_handle;

    if (g_sessionTreeView != 0) {
        item_handle = imp_SendMessageA(*(HWND *)(g_sessionTreeView + 0x1c), TVM_GETNEXTITEM, TVGN_ROOT, 0);
        while (item_handle != 0) {
            g_treeQueryItem = item_handle;
            g_treeQueryText = (uint32_t)g_sessionName;
            g_treeQueryTextCapacity = 0x20;
            imp_SendMessageA(*(HWND *)(g_sessionTreeView + 0x1c), TVM_GETITEMA, 0, (long)(g_treeItemQuery));
            if (g_treeQueryPayload != 0) {
                lib_free((void *)g_treeQueryPayload);
            }
            item_handle = imp_SendMessageA(*(HWND *)(g_sessionTreeView + 0x1c), TVM_GETNEXTITEM, TVGN_NEXT, item_handle);
        }
    }
    return 0;
}

/* 0x451350 */
uint32_t ProviderListBox_FreeProviderItems(void)
{
    struct GameWnd {
        uint8_t unknown_0x000[0x1c];
        HWND window_handle;
    };
    struct GameWnd *gw;
    int item_count;
    int item_index;
    void *provider_item;

    gw = (struct GameWnd *)g_providerListBox;
    if (gw == NULL) {
        return 0;
    }
    item_count = (int)imp_SendMessageA(gw->window_handle, LB_GETCOUNT, 0, 0);
    if (item_count <= 0) {
        return 0;
    }
    item_index = 0;
    do {
        provider_item = (void *)imp_SendMessageA(gw->window_handle, 0x199, (WPARAM)item_index, 0);
        if (provider_item != NULL && ((struct Sarge *)provider_item)->update_position != 0) {
            lib_free((void *)(((struct Sarge *)provider_item)->update_position));
        }
        lib_free(provider_item);
        item_index++;
    } while (item_index < item_count);
    return 0;
}

/* 0x4513c0 */
void SoundListBox_ClearSounds(void)
{

    struct DialogWindow *control;
    HWND window_handle;
    int32_t item_count;
    int32_t item_index;
    int32_t channel_handle;

    control = g_soundListBox;
    if (control == NULL) {
        return;
    }
    if (g_soundListPopulated == 0) {
        return;
    }

    window_handle = control->hwnd;

    item_count = (int32_t)imp_SendMessageA(window_handle, LB_GETCOUNT, 0, 0);

    item_index = 0;
    if (item_count > 0) {
        do {
            channel_handle = (int32_t)imp_SendMessageA(window_handle, LB_GETITEMDATA, item_index, 0);
            if (channel_handle != -1) {
                ((struct ObjUntyped *)(channel_handle))->Audio_RemoveActiveSound();
            }
            item_index++;
        } while (item_index < item_count);
    }

    imp_SendMessageA(window_handle, LB_RESETCONTENT, 0, 0);

    ((struct ObjUntyped *)(0))->Audio_SetActiveSoundCount();
    g_soundListPopulated = 0;
}
