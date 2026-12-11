#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/100_dlg.h"

/* 0x44f250 */
uint32_t ObjUntyped::DlgWindowProc_NoScreenSave_44f250(int32_t arg_2, int32_t arg_3, uint32_t arg_4)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x44f250);
    if (arg_2 == 0x112 && arg_3 == 0xf140) {
        return 1;
    }
    return ((struct ObjUntyped *)((void *)arg_1))->lib_CWnd_WindowProc((uint32_t)arg_2, (uint32_t)arg_3, arg_4);
}

/* 0x44f300 */
uint32_t ConnectionDlg::Dialog_InitServiceProvider(void)
{
    struct ConnectionDlg * self = this;
    AM_TRACE(0x44f300);
    uint32_t length = 0x27;
    char provider[0x28];
    WCHAR provider_wide[0x28];
    int32_t dialog = (int32_t)(uintptr_t)self;

    ((struct ObjUntyped *)(dialog))->lib_CDialog_OnInitDialog();
    ((struct ObjUntyped *)(dialog))->lib_CWnd_SendDlgItemMessage(0x3eb, WM_SETFONT, g_italicDialogFont, (void *)1);

    struct Obj699ad0 *list = (struct Obj699ad0 *)(uintptr_t)((struct ObjUntyped *)(dialog))->lib_CWnd_GetDlgItem(0x3fd);
    if (list == NULL)
        return 1;

    g_699ad0 = (uint32_t)(uintptr_t)list;
    g_699b08 = ((struct ObjUntyped *)(dialog))->lib_CWnd_SetFocus();
    g_699ae8 = 0;
    g_699aec = 0;
    uint32_t result = (uint32_t)(uintptr_t)((struct NetConnection *)(g_obj_4b4188))->Net_CreateDirectPlay(0);
    if (result != 0) {
        ((struct ObjUntyped *)(result == 0x80040154u || result == 0x80040155u ? 0xef15 : 0x15))->LoadAndFormatString();
        return 1;
    }

    struct NetConnection *connection = g_obj_4b4188;
    ((struct NetConnection *)(connection))->NetConnection_EnumConnections_4265e0((uint32_t)(uintptr_t)connection->application_guid, (uint32_t)(uintptr_t)ConnectionList_AddEntryCallback, (uint32_t)(uintptr_t)list, 0);

    uint32_t found = ((struct NetConnection *)(g_obj_4b4188))->CheckRegValue((uint32_t)(uintptr_t)s_4c3ef8, (uint32_t)(uintptr_t)provider, (uint32_t)(uintptr_t)&length);
    LRESULT (WINAPI *send_message)(HWND, UINT, WPARAM, LPARAM) = imp_SendMessageA;
    if (found != 0) {
        wrap_MultiByteToWideChar(provider_wide, provider, 0x27);
        Guid_ParseBracedString((uint32_t)(uintptr_t)provider_wide, a_699ad8);

        int32_t index = 0;
        LRESULT count = send_message((HWND)list->hwnd, LB_GETCOUNT, 0, 0);
        while (index < count) {
            LRESULT item = send_message((HWND)list->hwnd, LB_GETITEMDATA, index, 0);
            if (Guid_IsEqual(a_699ad8, (void *)(uintptr_t)item) != 0) {
                self->list_index = index;
                break;
            }
            ++index;
            count = send_message((HWND)list->hwnd, LB_GETCOUNT, 0, 0);
        }
    }

    send_message((HWND)list->hwnd, LB_SETCURSEL, self->list_index, 0);
    self->list_index = (uint32_t)send_message((HWND)list->hwnd, LB_GETCURSEL, 0, 0);
    ((struct ObjUntyped *)(dialog))->lib_CWnd_SendDlgItemMessage(0x3f9, WM_SETCURSOR, 0, NULL);
    return 1;
}

/* 0x44f480 */
uint32_t ObjUntyped::Dialog_FreeListBoxDataAndEnd(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x44f480);
    uint32_t esi;
    uint32_t eax;
    uint32_t result;

    esi = arg_1;
    eax = ListBox_FreeAllItemData_451350();
    ((struct ObjUntyped *)((void *)esi))->lib_CDialog_EndDialog(0x3f8);
    result = eax;
    return result;
}

/* 0x44f4a0 */
uint32_t ConnectionDlg::ConnectionDlg_Cmd3f9_ApplySelectedItem(void)
{
    struct ConnectionDlg * self = this;
    struct ConnectionListItem *item;
    struct Obj699ad0 *window;
    uint32_t result;

    AM_TRACE(0x44f4a0);
    ((struct ObjUntyped *)(g_obj_4b4188))->Net_Reset();

    if (self->list_index != -1) {
        window = (struct Obj699ad0 *)(uintptr_t)g_699ad0;
        item = (struct ConnectionListItem *)(uintptr_t)imp_SendMessageA(
            window->hwnd, 0x199, self->list_index, 0);
        if (item != NULL) {
            g_serviceProviderGuid = item->guid_dword_0;
            g_699adc = item->guid_dword_1;
            g_699ae0 = item->guid_dword_2;
            g_699ae4 = item->guid_dword_3;

            if (g_699ae8 != 0)
                lib_free((void *)(uintptr_t)g_699ae8);
            g_699ae8 = 0;

            if (item->address_size != 0) {
                result = lib_malloc(item->address_size);
                g_699ae8 = result;
                if (result == 0) {
                    ListBox_FreeAllItemData_451350();
                    return ((struct ObjUntyped *)(self))->lib_CDialog_EndDialog(0x3f9);
                }
                memcpy((void *)(uintptr_t)result, item->address_data,
                       item->address_size);
            }

            if (((struct NetConnection *)(g_obj_4b4188))->Net_CreateDirectPlay(g_699ae8) != 0)
                ((struct ObjUntyped *)(0x15))->LoadAndFormatString();
        }
    }

    ListBox_FreeAllItemData_451350();
    return ((struct ObjUntyped *)(self))->lib_CDialog_EndDialog(0x3f9);
}

/* 0x44f580 */
uint32_t ObjUntyped::OnCancel_44f580(void)
{
    uint32_t dialog = (uint32_t)this;
    uint32_t pending;

    AM_TRACE(0x44f580);
    ListBox_FreeAllItemData_451350();
    ((struct ObjUntyped *)(g_obj_4b4188))->Net_Reset();
    pending = g_699ae8;
    if (pending != 0) {
        lib_free((void *)(uintptr_t)pending);
    }
    g_699ae8 = 0;
    return ((struct ObjUntyped *)((void *)(uintptr_t)dialog))->fn_48d6d3_this();
}

/* 0x44f5c0 */
uint32_t ConnectionDlg::wrap_SendMessageA_44f5c0(void)
{
    struct ConnectionDlg * self = this;
    AM_TRACE(0x44f5c0);

    struct Obj699ad0 *window = (struct Obj699ad0 *)(uintptr_t)g_699ad0;
    uint32_t result = (uint32_t)imp_SendMessageA((HWND)window->hwnd, 0x188, 0, 0);
    self->list_index = result;
    return result;
}

/* 0x44f5e0 */
uint32_t ObjUntyped::OnMove_44f5e0(uint32_t arg_2, uint32_t arg_3)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x44f5e0);
    Obj6a5944_SetFlagsOnAllGroupsAndItems_Then_CallCallbackThenFn4206a0_409ce0();
    ((struct ObjUntyped *)(g_main_wnd))->lib_CWnd_Default();
    imp_RedrawWindow(g_main_wnd->hwnd, 0, 0, 0x505);
    return 0;
}

/* 0x44f610 */
uint32_t ObjUntyped::DlgWindowProc_NoScreenSave_44f610(int32_t arg_2, int32_t arg_3, uint32_t arg_4)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x44f610);
    if (arg_2 == 0x112 && arg_3 == 0xf140) {
        return 1;
    }
    return ((struct ObjUntyped *)((void *)arg_1))->lib_CWnd_WindowProc((uint32_t)arg_2, (uint32_t)arg_3, arg_4);
}

/* 0x44f690 */
uint32_t ObjUntyped::Dlg114_Destructor_44f690(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x44f690);
    return ((struct ObjUntyped *)(arg_1))->fn_48cf14();
}

/* 0x44f6c0 */
uint32_t ObjUntyped::OnInitDialog_44f6c0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x44f6c0);
    ((struct ObjUntyped *)(arg_1))->lib_CDialog_OnInitDialog();
    return 1;
}

/* 0x44f6d0 */
uint32_t ObjUntyped::DlgWindowProc_NoScreenSave_44f6d0(int32_t arg_2, int32_t arg_3, uint32_t arg_4)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x44f6d0);
    if (arg_2 == 0x112 && arg_3 == 0xf140) {
        return 1;
    }
    return ((struct ObjUntyped *)((void *)arg_1))->lib_CWnd_WindowProc((uint32_t)arg_2, (uint32_t)arg_3, arg_4);
}

/* 0x44f770 */
uint32_t ObjUntyped::OnInitDialog_44f770(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x44f770);
    ((struct ObjUntyped *)(arg_1))->lib_CDialog_OnInitDialog();
    ((struct ObjUntyped *)(arg_1))->lib_CWnd_SendDlgItemMessage(0x3ec, 0x30, g_italicDialogFont, (void *)(1));
    ((struct ObjUntyped *)(arg_1))->lib_CWnd_SendDlgItemMessage(0x404, 0x30, g_dialogFont, (void *)(1));
    ((struct ObjUntyped *)(arg_1))->lib_CWnd_SendDlgItemMessage(0x403, 0x30, g_dialogFont, (void *)(1));
    ((struct ObjUntyped *)(arg_1))->lib_CWnd_SendDlgItemMessage(0x403, 0xf1, 0, 0);
    ((struct ObjUntyped *)(arg_1))->lib_CWnd_SendDlgItemMessage(0x404, 0xf1, 1, 0);
    *(uint32_t *)(arg_1 + 0x5c) = 0;
    *(uint32_t *)(arg_1 + 0x60) = 0;
    *(uint32_t *)(arg_1 + 0x64) = 1;
    return 1;
}

/* 0x44f810 */
uint32_t ObjUntyped::EndDialog_44f810(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x44f810);
    return ((struct ObjUntyped *)((void *)arg_1))->lib_CDialog_EndDialog(0x3f8);
}

/* 0x44f820 */
uint32_t Dlg108::Dlg_OnCommand1017_ApplyRadioChoice(void)
{
    struct Dlg108 * self = this;
    AM_TRACE(0x44f820);

    if (self->radio_choice == 0) {
        if (((struct ObjUntyped *)((int32_t)(uintptr_t)self))->lib_CWnd_SendDlgItemMessage(0x404, 0xf0, 1, NULL) == 1) {
            g_obj_4b4188->is_host = 0;
            g_game->net_role = 2;
            g_game->in_play_enter = 1;
        }
    } else if (self->radio_choice == 1) {
        if (((struct ObjUntyped *)((int32_t)(uintptr_t)self))->lib_CWnd_SendDlgItemMessage(0x403, 0xf0, 1, NULL) == 1) {
            ((struct DriveManager *)(&g_drive_manager))->DriveManager_FindCdromByVolumeLabel(NULL);
            g_obj_4b4188->is_host = 1;
            g_game->net_role = 1;
            g_game->in_play_enter = 1;
        }
    }

    ((struct ObjUntyped *)(self))->lib_CDialog_OnOK();
    return ((struct ObjUntyped *)(self))->lib_CDialog_EndDialog(0x3f9);
}

/* 0x44f930 */
uint32_t ObjUntyped::Dlg108_OnCancel(void)
{
    uint32_t this_ = (uint32_t)this;
    AM_TRACE(0x44f930);
    ((struct ObjUntyped *)(g_obj_4b4188))->Net_Reset();
    return ((struct ObjUntyped *)((void *)(uintptr_t)this_))->fn_48d6d3_this();
}

/* 0x44f950 */
uint32_t ObjUntyped::Dlg108_OnCommand1027_CheckRadio403(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x44f950);
    int32_t *esi = (int32_t *)arg_1;
    int32_t eax = 1;
    esi[0x17] = eax;
    esi[0x18] = eax;
    ((struct ObjUntyped *)(arg_1))->lib_CWnd_SendDlgItemMessage(0x403, 0xf1, eax, (void *)0);
    esi[0x19] = 0;
    ((struct ObjUntyped *)(arg_1))->lib_CWnd_SendDlgItemMessage(0x404, 0xf1, 0, (void *)0);
    return 0;
}

/* 0x44f990 */
uint32_t ObjUntyped::Dlg108_OnCommand1028_CheckRadio404(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x44f990);
    struct GameWnd *esi = (struct GameWnd *)arg_1;
    esi->field_0x05c = 0;
    esi->field_0x060 = 0;
    ((struct ObjUntyped *)(esi))->lib_CWnd_SendDlgItemMessage(0x403, 0xf1, 0, 0);
    esi->field_0x064 = 1;
    ((struct ObjUntyped *)(esi))->lib_CWnd_SendDlgItemMessage(0x404, 0xf1, 1, 0);
    return 0;
}

/* 0x44f9e0 */
uint32_t ObjUntyped::Dialog44f710_RunModalBySelector(void)
{
    int32_t arg_1 = (int32_t)this;
    struct Dlg108 *dialog = (struct Dlg108 *)(uintptr_t)arg_1;

    AM_TRACE(0x44f9e0);
    if (dialog->radio_choice == 1)
        return Dlg131_RunModal();
    return Dlg130_RunModal();
}

/* 0x44fa60 */
uint32_t ObjUntyped::Dlg131_Destructor_44fa60(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x44fa60);
    return ((struct ObjUntyped *)(arg_1))->fn_48cf14();
}

/* 0x44fad0 */
uint32_t ObjUntyped::Vtable4a15c0_Destructor_44fad0(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x44fad0);
    return ((struct ObjUntyped *)(arg_1))->fn_48cf14();
}

/* 0x44fae0 */
uint32_t CWndControl::Wnd_DefaultThenRedraw_44fae0(uint32_t a2, uint32_t a3)
{
    struct CWndControl * self = this;
    AM_TRACE(0x44fae0);
    Obj6a5944_SetFlagsOnAllGroupsAndItems_Then_CallCallbackThenFn4206a0_409ce0();
    ((struct ObjUntyped *)(self))->lib_CWnd_Default();
    return imp_RedrawWindow(self->hwnd, NULL, NULL,
                            RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW | RDW_FRAME);
}

/* 0x44fb10 */
uint32_t ObjUntyped::DlgWindowProc_NoScreenSave_44fb10(int32_t arg_2, int32_t arg_3, uint32_t arg_4)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x44fb10);
    if (arg_2 == 0x112 && arg_3 == 0xf140) {
        return 1;
    }
    return ((struct ObjUntyped *)((void *)arg_1))->lib_CWnd_WindowProc((uint32_t)arg_2, (uint32_t)arg_3, arg_4);
}

/* 0x44fbb0 */
uint32_t ObjUntyped::Dialog_InitPlayerSession(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x44fbb0);
    ((struct ObjUntyped *)(arg_1))->lib_CDialog_OnInitDialog();
    ((struct ObjUntyped *)(arg_1))->lib_CWnd_SendDlgItemMessage(0x3ed, 0x30, g_italicDialogFont, (void *)1);
    ((struct ObjUntyped *)(arg_1))->lib_CWnd_SendDlgItemMessage(0x3ee, 0x30, g_dialogFont, (void *)1);
    ((struct ObjUntyped *)(arg_1))->lib_CWnd_SendDlgItemMessage(0x3ef, 0x30, g_dialogFont, (void *)1);
    uint32_t size1 = 0x21, size2 = 0x21;
    *(char *)&g_netPlayerName = 0;
    *(char *)&g_netSessionName = 0;
    if (((struct NetConnection *)(g_obj_4b4188))->CheckRegValue((uint32_t)s_4c3f14, (uint32_t)&g_netPlayerName, (uint32_t)&size1)) {
        ((struct ObjUntyped *)(arg_1))->lib_CWnd_SetDlgItemText(0x3e9, (char *)&g_netPlayerName);
        const char *src = (const char *)&g_netPlayerName;
        char *dst = (char *)g_obj_4b4188->field_0x250;
        do { *dst++ = *src; } while (*src++ != '\0');
    }
    if (((struct NetConnection *)(g_obj_4b4188))->CheckRegValue((uint32_t)s_4c3f08, (uint32_t)&g_netSessionName, (uint32_t)&size2)) {
        ((struct ObjUntyped *)(arg_1))->lib_CWnd_SetDlgItemText(0x401, (char *)&g_netSessionName);
    }
    return 1;
}

/* 0x44fcb0 */
uint32_t ObjUntyped::EndDialog_44fcb0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x44fcb0);
    return ((struct ObjUntyped *)((void *)arg_1))->lib_CDialog_EndDialog(0x3f8);
}

/* 0x44fcc0 */
uint32_t ObjUntyped::Net_SaveLobbyConfig(void)
{
    void * dialog = (void *)this;
    AM_TRACE(0x44fcc0);
    char text[40];
    uint16_t wide[40];

    Guid_ToBracedWideString((int32_t)(uintptr_t)a_699ad8, wide);
    wrap_WideCharToMultiByte(text, wide, 0x4e);
    ((struct NetConnection *)(g_obj_4b4188))->RegSetValueExA_Succeeded((uint32_t)(uintptr_t)s_4c3ef8, (uint32_t)(uintptr_t)text, 0x27);
    strcpy((char *)g_obj_4b4188->field_0x250, (const char *)a_699b28);

    if (strlen((const char *)a_699bc8) == 0 || strlen((const char *)a_699b28) == 0)
        return 0;

    ((struct NetConnection *)(g_obj_4b4188))->RegSetValueExA_Succeeded_427860((uint32_t)(uintptr_t)s_4c3f14, (uint32_t)(uintptr_t)a_699b28, 0x21);
    ((struct NetConnection *)(g_obj_4b4188))->RegSetValueExA_Succeeded_427860((uint32_t)(uintptr_t)s_4c3f08, (uint32_t)(uintptr_t)a_699bc8, 0x21);

    if (Net_CreateSession_426430((char *)a_699bc8) != 0) {
        ((struct ObjUntyped *)(0x18))->LoadAndFormatString();
        return ((struct ObjUntyped *)(dialog))->lib_CDialog_EndDialog(2);
    }
    if (((struct NetConnection *)(g_obj_4b4188))->Net_CreatePlayerAndRegister((uint32_t)(uintptr_t)a_699b28, 0, 0, 0) != 0) {
        ((struct ObjUntyped *)(0x14))->LoadAndFormatString();
        return ((struct ObjUntyped *)(dialog))->lib_CDialog_EndDialog(2);
    }
    if (g_699ae8 != 0)
        lib_free((void *)(uintptr_t)g_699ae8);
    g_699ae8 = 0;
    return ((struct ObjUntyped *)(dialog))->lib_CDialog_EndDialog(0x3f9);
}

/* 0x44fe20 */
uint32_t ObjUntyped::ResetAndCancelDialog(void)
{
    void * dialog = (void *)this;
    AM_TRACE(0x44fe20);
    ((struct ObjUntyped *)(g_obj_4b4188))->Net_Reset();
    if (g_699ae8 != 0) {
        lib_free((void *)(uintptr_t)g_699ae8);
    }
    g_699ae8 = 0;
    return ((struct ObjUntyped *)(dialog))->fn_48d6d3_this();
}

/* 0x44fe60 */
uint32_t ObjUntyped::GetDlgItemText_44fe60(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x44fe60);
    return ((struct ObjUntyped *)(arg_1))->lib_CWnd_GetDlgItemText(0x3e9, a_699b28, 0x20);
}

/* 0x44fe80 */
uint32_t ObjUntyped::GetDlgItemText_44fe80(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x44fe80);
    return ((struct ObjUntyped *)(arg_1))->lib_CWnd_GetDlgItemText(0x401, a_699bc8, 0x20);
}

/* 0x44fea0 */
uint32_t ObjUntyped::OnMove_44fea0(uint32_t arg_2, uint32_t arg_3)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x44fea0);
    struct CWndControl *self = (struct CWndControl *)arg_1;
    Obj6a5944_SetFlagsOnAllGroupsAndItems_Then_CallCallbackThenFn4206a0_409ce0();
    ((struct ObjUntyped *)(self))->lib_CWnd_Default();
    imp_RedrawWindow(self->hwnd, NULL, NULL, 0x505);
    return 0;
}

/* 0x44fed0 */
uint32_t ObjUntyped::Wnd_WindowProc_IgnoreScreenSaveSysCommand(int32_t arg_2, int32_t arg_3, uint32_t arg_4)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x44fed0);
    if (arg_2 == 0x112 && arg_3 == 0xf140) {
        return 1;
    }
    return ((struct ObjUntyped *)((void *)arg_1))->lib_CWnd_WindowProc((uint32_t)arg_2, (uint32_t)arg_3, arg_4);
}

/* 0x44ff70 */
uint32_t ObjUntyped::Dialog_InitPlayerName(void)
{
    int32_t self = (int32_t)this;
    AM_TRACE(0x44ff70);

    ((struct ObjUntyped *)(self))->lib_CDialog_OnInitDialog();

    struct TreeViewWnd *control = (struct TreeViewWnd *)(uintptr_t)((struct ObjUntyped *)(self))->lib_CWnd_GetDlgItem(0x400);
    g_treeViewWnd = (uint32_t)(uintptr_t)control;
    HWND tree = control->field_0x01c;

    ((struct ObjUntyped *)(self))->lib_CWnd_SendDlgItemMessage(0x3f0, WM_SETFONT, g_italicDialogFont, (void *)1);
    ((struct ObjUntyped *)(self))->lib_CWnd_SendDlgItemMessage(0x3f1, WM_SETFONT, g_dialogFont, (void *)1);

    uint32_t size = 0x21;
    g_netPlayerName = 0;
    if (((struct NetConnection *)(g_obj_4b4188))->CheckRegValue((uint32_t)(uintptr_t)s_4c3f14, (uint32_t)(uintptr_t)a_699b28, (uint32_t)(uintptr_t)&size)) {
        ((struct ObjUntyped *)(self))->lib_CWnd_SetDlgItemText(0x402, (char *)a_699b28);
        strcpy((char *)g_obj_4b4188->field_0x250, (const char *)a_699b28);
    }

    if (tree) {
        ((struct ObjUntyped *)(tree))->Dialog_InitPlayerName_ImageList();

        LRESULT (WINAPI *send_message)(HWND, UINT, WPARAM, LPARAM) = imp_SendMessageA;
        send_message(tree, 0x1101, 0, (LPARAM)0xffff0000);

        if (((struct NetConnection *)(g_obj_4b4188))->Net_EnumSessions_426560(0, (uint32_t)(uintptr_t)TreeView_SelectItemFromNode, (uint32_t)(uintptr_t)tree, 0) == 0x88770118u)
            ((struct DlgMap4a0fe0Obj *)(self))->DlgMap4a0fe0_OnCancel_4505d0();

        g_timerId = (uint32_t)imp_SetTimer(((struct TreeViewWnd *)(uintptr_t)self)->field_0x01c,
                                          3, 10000, NULL);

        if (((struct NetConnection *)(g_obj_4b4188))->Net_EnumSessions_426560(0, (uint32_t)(uintptr_t)TreeView_SelectItemFromNode, (uint32_t)(uintptr_t)tree, g_timerId ? 0x10 : 0) == 0x88770118u)
            ((struct DlgMap4a0fe0Obj *)(self))->DlgMap4a0fe0_OnCancel_4505d0();

        uint32_t item = (uint32_t)send_message(tree, 0x110a, 5, 0);
        g_699bc4 = item;
        while (item != 0) {
            uint32_t child = (uint32_t)send_message(tree, 0x110a, 4, item);
            g_treeViewSelectedItem = child;
            while (child != 0) {
                child = (uint32_t)send_message(tree, 0x110a, 1, child);
                send_message(tree, 0x1101, 0, g_treeViewSelectedItem);
                g_treeViewSelectedItem = child;
            }

            g_699aac = g_699bc4;
            g_699ab8 = (uint32_t)(uintptr_t)a_699bc8;
            g_699abc = 0x20;
            send_message(tree, 0x110c, 0, (LPARAM)a_699aa8);
            Net_EnumPlayers(g_699acc, (uint32_t)(uintptr_t)PlayerName_InsertItem_450cf0,
                      (uint32_t)(uintptr_t)tree, 0x80);

            item = (uint32_t)send_message(tree, 0x110a, 6, g_699bc4);
            g_699bc4 = item;
        }

        ((struct ObjUntyped *)(self))->lib_CWnd_GetDlgItemText(0x402, (char *)a_699b28, 0x20);
        g_treeViewSelectedItem = (uint32_t)send_message(tree, 0x110a, 9, 0);
        g_699b08 = ((struct ObjUntyped *)(self))->lib_CWnd_SetFocus();
    }

    return 1;
}

/* 0x4501b0 */
uint32_t ObjUntyped::Obj699bec_StoreRecordGetTreeSelection(void *record, void *result)
{
    uint32_t self = (uint32_t)this;
    AM_TRACE(0x4501b0);
    memcpy(a_699b58, record, 0x68);

    struct TreeViewWnd *control = (struct TreeViewWnd *)(uintptr_t)g_treeViewWnd;
    HWND tree = (HWND)control->field_0x01c;
    if (tree == NULL) {
        *(uint32_t *)result = 0xffffffffu;
        return (uint32_t)(uintptr_t)result;
    }

    ((struct ObjUntyped *)((int32_t)self))->lib_CWnd_GetDlgItemText(0x402, (char *)a_699b28, 0x20);
    uint32_t selected = (uint32_t)imp_SendMessageA(tree, 0x110a, 9, 0);
    g_treeViewSelectedItem = selected;
    *(uint32_t *)result = 0;
    return selected;
}

/* 0x450220 */
uint32_t ObjUntyped::Dlg450220_GetItemTextAndTreeSelection(void)
{
    uint32_t self = (uint32_t)this;
  AM_TRACE(0x450220);
  uint32_t result = g_treeViewWnd;
  struct TreeViewWnd *control = (struct TreeViewWnd *)(uintptr_t)g_treeViewWnd;
  HWND tree = control->field_0x01c;
  if (tree != NULL) {
    ((struct ObjUntyped *)((int32_t)self))->lib_CWnd_GetDlgItemText(0x402, (char *)a_699b28, 0x20);
    result = (uint32_t)imp_SendMessageA(tree, 0x110a, 9, 0);
    g_treeViewSelectedItem = result;
  }
  return result;
}

/* 0x450260 */
uint32_t ObjUntyped::OnTimer_450260(int32_t value)
{
    uint32_t self = (uint32_t)this;
    AM_TRACE(0x450260);

    if ((uint32_t)value != g_timerId)
        return (uint32_t)value;

    struct TreeViewWnd *tree = (struct TreeViewWnd *)(uintptr_t)g_treeViewWnd;
    if (!tree)
        return 0;

    HWND window = tree->field_0x01c;
    TreeView_ResetRootItemParams();
    if (((struct NetConnection *)(g_obj_4b4188))->Net_EnumSessions_426560(0, (uint32_t)(uintptr_t)TreeView_SelectItemFromNode, (uint32_t)(uintptr_t)window, 0x10) == 0x88770118u)
        ((struct DlgMap4a0fe0Obj *)((int32_t)self))->DlgMap4a0fe0_OnCancel_4505d0();
    Tree699bec_FreeItemDataAndDeleteAll();

    LRESULT (WINAPI *send_message)(HWND, UINT, WPARAM, LPARAM) = imp_SendMessageA;
    uint32_t item = (uint32_t)send_message(window, 0x110a, 5, 0);
    g_699bc4 = item;
    while (item != 0) {
        uint32_t child = (uint32_t)send_message(window, 0x110a, 4, item);
        g_treeViewSelectedItem = child;
        while (child != 0) {
            child = (uint32_t)send_message(window, 0x110a, 1, child);
            send_message(window, 0x1101, 0, g_treeViewSelectedItem);
            g_treeViewSelectedItem = child;
        }

        g_699aac = g_699bc4;
        g_699ab8 = (uint32_t)(uintptr_t)a_699bc8;
        g_699abc = 0x20;
        send_message(window, 0x110c, 0, (LPARAM)a_699aa8);
        Net_EnumPlayers(g_699acc, (uint32_t)(uintptr_t)PlayerName_InsertItem_450cf0,
                  (uint32_t)(uintptr_t)window, 0x80);

        item = (uint32_t)send_message(window, 0x110a, 6, g_699bc4);
        g_699bc4 = item;
    }

    ((struct ObjUntyped *)((int32_t)self))->lib_CWnd_GetDlgItemText(0x402, a_699b28, 0x20);
    uint32_t selected = (uint32_t)send_message(window, 0x110a, 9, 0);
    g_treeViewSelectedItem = selected;
    return selected;
}

/* 0x4503b0 */
uint32_t ObjUntyped::Net_ResetAndEndDialog(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4503b0);
    TreeView_FreeItemLParams();
    if (g_timerId != 0) {
        imp_KillTimer(*(HWND **)(arg_1 + 0x1c), g_timerId);
        g_timerId = 0;
    }
    ((struct ObjUntyped *)(g_obj_4b4188))->Net_Reset();
    void *eax = ((struct NetConnection *)(g_obj_4b4188))->Net_CreateDirectPlay(g_699ae8);
    if (eax == 0) {
    } else {
        ((struct ObjUntyped *)(0x15))->LoadAndFormatString();
    }
    ((struct ObjUntyped *)((void *)arg_1))->lib_CDialog_EndDialog(0x3f8);
    return 0;
}

/* 0x450410 */
uint32_t ObjUntyped::ProviderDlg_Cmd3f9_ConnectAndSaveRegistry(void)
{
    int32_t self = (int32_t)this;
    AM_TRACE(0x450410);

    uint32_t result = 2;
    struct TreeViewWnd *control = (struct TreeViewWnd *)(uintptr_t)((struct ObjUntyped *)(self))->lib_CWnd_GetDlgItem(0x400);
    g_699b20 = (uint32_t)(uintptr_t)control;
    HWND tree = control->field_0x01c;

    if (tree) {
        if (strlen((const char *)a_699b28) == 0)
            return 0;

        uint32_t value = g_699bb4;
        if (value == 0) {
            LRESULT (WINAPI *send_message)(HWND, UINT, WPARAM, LPARAM) = imp_SendMessageA;
            uint32_t parent = (uint32_t)send_message(tree, 0x110a, 3, g_699b94);
            g_treeViewSelectedItem = parent;
            if (parent == 0)
                return 0;
            g_699aac = parent;
            g_699ab8 = (uint32_t)(uintptr_t)a_699bc8;
            g_699abc = 0x20;
            send_message(tree, 0x110c, 0, (LPARAM)a_699aa8);
            value = g_699acc;
        }

        if (g_timerId != 0) {
            imp_KillTimer(((struct TreeViewWnd *)(uintptr_t)self)->field_0x01c, g_timerId);
            g_timerId = 0;
        }

        if (((struct NetConnection *)(g_obj_4b4188))->Net_OpenSessionJoin((void *)(uintptr_t)value) != 0) {
            ((struct ObjUntyped *)(0x17))->LoadAndFormatString();
        } else if (((struct NetConnection *)(g_obj_4b4188))->Net_CreatePlayerAndRegister((uint32_t)(uintptr_t)a_699b28, 0, 0, 0) != 0) {
            ((struct ObjUntyped *)(0x14))->LoadAndFormatString();
        } else {
            uint16_t wide[40];
            char text[40];
            Guid_ToBracedWideString((int32_t)(uintptr_t)a_699ad8, wide);
            wrap_WideCharToMultiByte(text, wide, 0x4e);
            ((struct NetConnection *)(g_obj_4b4188))->RegSetValueExA_Succeeded((uint32_t)(uintptr_t)s_4c3ef8, (uint32_t)(uintptr_t)text, 0x27);
            strcpy((char *)g_obj_4b4188->field_0x250, (const char *)a_699b28);
            ((struct NetConnection *)(g_obj_4b4188))->RegSetValueExA_Succeeded_427860((uint32_t)(uintptr_t)s_4c3f14, (uint32_t)(uintptr_t)a_699b28, 0x21);
            result = 0x3f9;
            Net_QuerySessionAndEnumPlayers();
        }
    }

    TreeView_FreeItemLParams();
    if (g_699ae8 != 0)
        lib_free((void *)(uintptr_t)g_699ae8);
    g_699ae8 = 0;
    return ((struct ObjUntyped *)((void *)(uintptr_t)self))->lib_CDialog_EndDialog(result);
}

/* 0x4505d0 */
uint32_t DlgMap4a0fe0Obj::DlgMap4a0fe0_OnCancel_4505d0(void)
{
    struct DlgMap4a0fe0Obj * self = this;
    AM_TRACE(0x4505d0);
    TreeView_FreeItemLParams();
    if (g_timerId != 0) {
        imp_KillTimer((HWND)(intptr_t)self->hwnd, g_timerId);
        g_timerId = 0;
    }
    ((struct ObjUntyped *)(g_obj_4b4188))->Net_Reset();
    return ((struct ObjUntyped *)((void *)self))->fn_48d6d3_this();
}

/* 0x450610 */
uint32_t ObjUntyped::Wnd_DefaultThenRedraw_450610(uint32_t arg_2, uint32_t arg_3)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x450610);
    Obj6a5944_SetFlagsOnAllGroupsAndItems_Then_CallCallbackThenFn4206a0_409ce0();
    ((struct ObjUntyped *)(arg_1))->lib_CWnd_Default();
    imp_RedrawWindow(*(HWND *)(arg_1 + 0x1c), 0, 0, 0x505);
    return 0;
}

/* 0x4506e0 */
uint32_t ListBoxDialog::OnInitDialog_4506e0(void)
{
    struct ListBoxDialog * self = this;
    AM_TRACE(0x4506e0);

    ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->lib_CDialog_OnInitDialog();
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)g_main_wnd->hwnd))->Audio_Open();
    Table4d8108_MuteFlag1Entries();
    Table4d8108_MuteFlag8Entries();
    Table4d8108_MuteFlag4Entries();

    ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->lib_CWnd_SendDlgItemMessage(0x43b, WM_SETFONT, g_italicDialogFont, (void *)1);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->lib_CWnd_SendDlgItemMessage(0x43d, WM_SETFONT, g_dialogFont, (void *)1);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->lib_CWnd_SendDlgItemMessage(0x43c, WM_SETFONT, g_dialogFont, (void *)1);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->lib_CWnd_SendDlgItemMessage(0x443, WM_SETFONT, g_dialogFont, (void *)1);

    ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->lib_CWnd_SendDlgItemMessage(0x43d, BM_SETCHECK, self->button_id == 0, (void *)0);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->lib_CWnd_SendDlgItemMessage(0x43c, BM_SETCHECK, self->button_id == 1, (void *)0);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->lib_CWnd_SendDlgItemMessage(0x443, BM_SETCHECK, self->button_id == 2, (void *)0);

    if (g_listBox == 0) {
        g_listBox = (struct CWndControl *)(uintptr_t)
            ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->lib_CWnd_GetDlgItem(0x440);
        if (g_listBox == 0)
            return 1;
    }

    ((struct ObjUntyped *)(0))->Dlg699bc0_FillListBoxFromModeTable();

    {
        typedef LRESULT (WINAPI *SendMessageA_t)(HWND, UINT, WPARAM, LPARAM);
        SendMessageA_t send_message = (SendMessageA_t)(uintptr_t)imp_SendMessageA;

        send_message(g_listBox->hwnd, LB_SETCURSEL, self->selected_index, 0);
        self->selected_index = (uint32_t)send_message(g_listBox->hwnd, LB_GETCURSEL, 0, 0);
    }

    if (g_game->sfx_enabled != 0)
        g_699bf0 |= 1;
    g_game->sfx_enabled = 1;
    Table4d8108_RestoreFlag1EntriesVolume();

    if (g_game->music_enabled != 0)
        g_699bf0 |= 8;
    g_game->music_enabled = 1;
    Table4d8108_RestoreFlag8EntriesVolume();

    if (g_game->voice_enabled != 0)
        g_699bf0 |= 4;
    g_game->voice_enabled = 1;
    Audio_ReapplyVolumeToFlaggedEntries();

    return 1;
}

/* 0x450880 */
uint32_t Obj450880::Dlg699bc0_ShowMode0_SelectFirstGetSel(void)
{
    struct Obj450880 * self = this;
    AM_TRACE(0x450880);
    uint32_t result;
    HWND hwnd;

    if (g_listBox == NULL) {
        result = ((struct ObjUntyped *)((int32_t)self))->lib_CWnd_GetDlgItem(0x440);
        g_listBox = (struct CWndControl *)(uintptr_t)result;
        if (result == 0)
            return 0;
    } else {
        Dlg699bc0_ResetListBoxReleaseItems();
    }

    ((struct ObjUntyped *)(0))->Dlg699bc0_FillListBoxFromModeTable();
    self->selected_index = 0;
    hwnd = g_listBox->hwnd;
    imp_SendMessageA(hwnd, 0x186, 0, 0);
    result = (uint32_t)imp_SendMessageA(g_listBox->hwnd, 0x188, 0, 0);
    self->selected_index = result;
    return result;
}

/* 0x450900 */
uint32_t ObjUntyped::Dlg699bc0_ShowMode1_SelectFirstGetSel(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x450900);
    struct CWndControl *self = (struct CWndControl *)(uintptr_t)(uint32_t)arg_1;
    struct CWndControl *control = g_listBox;
    uint32_t result;

    if (control != NULL) {
        Dlg699bc0_ResetListBoxReleaseItems();
    } else {
        result = ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->lib_CWnd_GetDlgItem(0x440);
        g_listBox = (struct CWndControl *)(uintptr_t)result;
        if (result == 0)
            return result;
        control = g_listBox;
    }

    ((struct ObjUntyped *)(1))->Dlg699bc0_FillListBoxFromModeTable();
    self->selected_index = 0;
    imp_SendMessageA(control->hwnd, 0x186, 0, 0);
    result = (uint32_t)imp_SendMessageA(control->hwnd, 0x188, 0, 0);
    self->selected_index = result;
    return result;
}

/* 0x450980 */
uint32_t ObjUntyped::Dlg699bc0_ShowMode2_SelectFirstGetSel(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x450980);
    struct CWndControl *self = (struct CWndControl *)(uintptr_t)(uint32_t)arg_1;
    struct CWndControl *control = g_listBox;
    uint32_t result;

    if (control != NULL) {
        Dlg699bc0_ResetListBoxReleaseItems();
    } else {
        result = ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->lib_CWnd_GetDlgItem(0x440);
        g_listBox = (struct CWndControl *)(uintptr_t)result;
        if (result == 0)
            return result;
        control = g_listBox;
    }

    ((struct ObjUntyped *)(2))->Dlg699bc0_FillListBoxFromModeTable();
    self->selected_index = 0;
    imp_SendMessageA(control->hwnd, 0x186, 0, 0);
    result = (uint32_t)imp_SendMessageA(control->hwnd, 0x188, 0, 0);
    self->selected_index = result;
    return result;
}

/* 0x450a00 */
uint32_t ObjUntyped::Dlg699bc0_StopPrevStartSelectedItem_450a00(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x450a00);
    struct CWndControl *self = (struct CWndControl *)(uintptr_t)(uint32_t)arg_1;
    struct CWndControl *wnd = g_listBox;
    uint64_t loc_40;
    LRESULT result;

    if (self->previous_selected_index != UINT32_MAX) {
        imp_SendMessageA(wnd->hwnd, 0x189, self->previous_selected_index, (LPARAM)&loc_40);
        result = imp_SendMessageA(wnd->hwnd, 0x199, self->previous_selected_index, 0);
        if (result != (LRESULT)-1)
            ((struct ObjUntyped *)((int32_t)result))->Audio_KillEntryTimerChainById();
        self->previous_selected_index = UINT32_MAX;
    }

    imp_SendMessageA(wnd->hwnd, 0x189, self->selected_index, (LPARAM)&loc_40);
    result = imp_SendMessageA(wnd->hwnd, 0x199, self->selected_index, 0);
    if (result != (LRESULT)-1)
        return ((struct ObjUntyped *)((int32_t)result))->Audio_StartEntryById();
    return (uint32_t)result;
}

/* 0x450aa0 */
uint32_t ObjUntyped::ListBox_DispatchItemDataAtIndex(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x450aa0);
    struct Obj450aa0 *self = (struct Obj450aa0 *)(uintptr_t)arg_1;
    char stack_buf[0x44];
    uint32_t result;

    imp_SendMessageA(g_listBox->hwnd, 0x189, self->selected_index, (LPARAM)(uintptr_t)stack_buf);
    result = (uint32_t)imp_SendMessageA(g_listBox->hwnd, 0x199, self->selected_index, 0);
    if (result != 0xffffffffU) {
        result = (uint32_t)((struct ObjUntyped *)((int32_t)result))->StopEntryById_401fe0();
    }
    self->field_0x064 = 0xffffffffU;
    return result;
}

/* 0x450b00 */
uint32_t ObjUntyped::OnOK_450b00(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x450b00);
    uint32_t esi = arg_1;
    uint32_t edi = 0;
    uint8_t al;

    Dlg699bc0_ResetListBoxReleaseItems();

    al = g_699bf0;
    if ((al & 1) == 1) {
        g_699bf0 = al & 0xfe;
        g_game->sfx_enabled = 1;
        Table4d8108_RestoreFlag1EntriesVolume();
    } else {
        g_game->sfx_enabled = edi;
        Table4d8108_MuteFlag1Entries();
    }

    al = g_699bf0;
    if ((al & 8) == 8) {
        g_699bf0 = al & 0xf7;
        g_game->music_enabled = 1;
        Table4d8108_RestoreFlag8EntriesVolume();
    } else {
        g_game->music_enabled = edi;
        Table4d8108_MuteFlag8Entries();
    }

    al = g_699bf0;
    if ((al & 4) == 4) {
        g_699bf0 = al & 0xfb;
        g_game->voice_enabled = 1;
        Audio_ReapplyVolumeToFlaggedEntries();
        g_listBox = (struct CWndControl *)(edi);
        ((struct ObjUntyped *)((void *)esi))->lib_CDialog_OnOK();
        return 0;
    }

    g_game->voice_enabled = edi;
    Table4d8108_MuteFlag4Entries();
    g_listBox = (struct CWndControl *)(edi);
    ((struct ObjUntyped *)((void *)esi))->lib_CDialog_OnOK();
    return 0;
}

/* 0x450be0 */
uint32_t ObjUntyped::wrap_SendMessageA_450be0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x450be0);
    uint32_t *esi = (uint32_t *)arg_1;
    uint32_t eax = esi[0x18];
    esi[0x18] = eax;
    esi[0x19] = eax;

    struct CWndControl *ecx = g_listBox;
    HWND hwnd = (HWND)ecx->hwnd;
    uint32_t result = imp_SendMessageA(hwnd, 0x188, 0, 0);

    esi[0x18] = result;
    return result;
}

/* 0x450c10 */
uint32_t AM_STDCALL ConnectionList_AddEntryCallback(void *arg_1, void *arg_2, uint32_t arg_3, int32_t arg_4, uint32_t arg_5, int32_t arg_6)
{
    AM_TRACE(0x450c10);
    void ** loc_4;
    loc_4 = (void **)arg_4;
    void * str_ptr;
    str_ptr = loc_4[2];
    void * wnd_hwnd_ptr;
    wnd_hwnd_ptr = (void **)(arg_6 + 0x1c);
    void * wnd_hwnd;
    wnd_hwnd = *(void **)wnd_hwnd_ptr;
    void *dst;
    void *data_buf;
    uint32_t data_size;
    data_size = arg_3;
    void * src_data;
    src_data = arg_2;
    void * src_0;
    src_0 = ((void **)arg_1)[0];
    void * src_1;
    src_1 = ((void **)arg_1)[1];
    void * src_2;
    src_2 = ((void **)arg_1)[2];
    void * src_3;
    src_3 = ((void **)arg_1)[3];
    void *result;

    if (lib_strstr(str_ptr, (char *)s_4c3f28) != 0) {
        goto	L_done;
    }
    if (lib_strstr(str_ptr, (char *)s_4c3f20) != 0) {
        goto	L_done;
    }

    result = (void *)imp_SendMessageA((HWND)wnd_hwnd, 0x180, 0, (LPARAM)str_ptr);
    if ((int32_t)result == -1) {
        goto	L_done;
    }

    dst = (void *)lib_malloc(0x18);
    if (dst == 0) {
        goto	L_done;
    }

    *(void **)dst = src_0;
    ((void **)dst)[1] = src_1;
    ((void **)dst)[2] = src_2;
    ((void **)dst)[3] = src_3;
    ((void **)dst)[4] = 0;
    ((void **)dst)[5] = 0;

    data_buf = (void *)lib_malloc(data_size);
    ((void **)dst)[4] = data_buf;
    if (data_buf == 0) {
        goto	L_done;
    }
    ((void **)dst)[5] = (void *)data_size;

    {
        uint32_t count;
        count = data_size >> 2;
        uint32_t * dst_u32;
        dst_u32 = (uint32_t *)data_buf;
        uint32_t * src_u32;
        src_u32 = (uint32_t *)src_data;
        while (count > 0) {
            *dst_u32 = *src_u32;
            dst_u32++;
            src_u32++;
            count--;
        }
        count = data_size & 3;
        uint8_t * dst_u8;
        dst_u8 = (uint8_t *)dst_u32;
        uint8_t * src_u8;
        src_u8 = (uint8_t *)src_u32;
        while (count > 0) {
            *dst_u8 = *src_u8;
            dst_u8++;
            src_u8++;
            count--;
        }
    }

    imp_SendMessageA((HWND)wnd_hwnd, 0x19a, (WPARAM)result, (LPARAM)dst);

L_done:
    return 1;
}

/* 0x450cf0 */
uint32_t AM_STDCALL PlayerName_InsertItem_450cf0(uint32_t arg_1, uint32_t arg_2, struct Obj4490d0 *arg_3, uint32_t arg_4, void *arg_5)
{
    AM_TRACE(0x450cf0);
    TreeView_InsertItem(arg_5, (uint32_t)arg_3->next_node, 0, -1);
    return 1;
}

/* 0x450d10 */
uint32_t AM_STDCALL TreeView_SelectItemFromNode(int32_t arg_1, uint32_t arg_2, uint8_t arg_3, void *arg_4)
{
    AM_TRACE(0x450d10);
    uint8_t al = arg_3;
    void *esi;
    int32_t ebp;
    int32_t eax;
    int32_t edx;
    int32_t ecx;
    int32_t lParam;

    if ((al & 1) != 0) {
        return 0;
    }

    if (arg_4 == 0) {
        return 0;
    }

    esi = (void *)(uintptr_t)lib_malloc(0x14);
    if (esi == 0) {
        return 0;
    }

    ebp = ((struct NetConnection *)arg_1)->field_0x008;
    ((struct NetConnection *)esi)->field_0x000 = ebp;
    ebp = ((struct NetConnection *)arg_1)->field_0x00c;
    ((struct NetConnection *)esi)->field_0x004 = ebp;
    ebp = ((struct NetConnection *)arg_1)->field_0x010;
    ((struct NetConnection *)esi)->field_0x008 = ebp;
    ebp = ((struct NetConnection *)arg_1)->field_0x014;
    ((struct NetConnection *)esi)->field_0x010 = 1;
    ((struct NetConnection *)esi)->field_0x00c = ebp;

    eax = ((struct NetConnection *)arg_1)->field_0x030;
    lParam = (int32_t)TreeView_InsertItem(arg_4, (uint32_t)eax, (uint32_t)(uintptr_t)esi, 1);

    if (lParam != 0) {
        imp_SendMessageA((HWND)arg_4, 0x110b, 9, lParam);
        return 1;
    }

    lib_free(esi);
    return 1;
}

struct SoundListEntry {
    uint32_t id;
    char text[0x44];
};

/* 0x450db0 */
uint32_t ObjUntyped::Dlg699bc0_FillListBoxFromModeTable(void)
{
    int32_t mode = (int32_t)this;
    AM_TRACE(0x450db0);
    const struct SoundListEntry *entry = NULL;

    if (mode == 0) {
        entry = (const struct SoundListEntry *)a_4be618;
    } else if (mode == 1) {
        entry = (const struct SoundListEntry *)a_4bf8a8;
    } else if (mode == 2) {
        entry = (const struct SoundListEntry *)a_4bfbc0;
    }

    if (g_listBox == NULL) {
        return 0;
    }

    while (entry->id != 0xffffffffu) {
        Dlg_ListBoxAddStringSetItemData(entry->id, (void *)entry->text, (struct CWndControl *)((int32_t)g_listBox), mode);
        entry++;
    }

    g_699b1c = 1;
    return 1;
}

/* 0x450e20 */
uint32_t AM_FASTCALL Dlg_ListBoxAddStringSetItemData(int32_t id, void *text, struct CWndControl *wnd, int32_t mode)
{
    AM_TRACE(0x450e20);
    LRESULT idx;
    uint32_t src;
    uint32_t flags;
    int32_t handle;

    idx = imp_SendMessageA(wnd->hwnd, 0x180, 0, (LPARAM)text);

    if (mode == 0) {
        src = g_4e2130;
        flags = 0x1;
    } else if (mode == 1) {
        src = g_4e211c;
        flags = 0x80a;
    } else if (mode == 2) {
        src = g_4e2114;
        flags = 0x806;
    } else {
        return 1;
    }

    if (idx == -1) {
        return 1;
    }

    handle = Audio_CreateBufferDispatchByFlags(src, id, 0, flags);
    if (handle == -1) {
        return 0;
    }

    Audio_AddEntry(id, handle, flags);
    imp_SendMessageA(wnd->hwnd, 0x19a, (WPARAM)idx, (LPARAM)handle);
    return 1;
}

/* 0x450ec0 */
uint32_t ObjUntyped::Dialog_InitPlayerName_ImageList(void)
{
    void * this_ = (void *)this;
    AM_TRACE(0x450ec0);
    void *himl;
    HBITMAP ho;
    HBITMAP ho2;

    g_treeViewInsertAfter = 0xffff0001;
    himl = imp_ImageList_Create(25, 25, 0, 2, 0);
    if (himl == NULL) {
        return 0;
    }

    ho = imp_LoadBitmapA((void *)(g_moduleInstance), MAKEINTRESOURCE(0x65));
    g_treeItemImageIndex = (uint32_t)imp_ImageList_Add(himl, ho, NULL);
    if (g_treeItemImageIndex == 0xffffffff) {
        return 0;
    }

    imp_DeleteObject(ho);

    ho2 = imp_LoadBitmapA((void *)(g_moduleInstance), MAKEINTRESOURCE(0x67));
    g_699b54 = (uint32_t)imp_ImageList_Add(himl, ho2, NULL);
    if (g_699b54 == 0xffffffff) {
        return 0;
    }

    imp_DeleteObject(ho2);

    if ((int32_t)imp_ImageList_GetImageCount(himl) < 2) {
        return 0;
    }
    imp_SendMessageA((HWND)this_, 0x1109, 0, (LPARAM)himl);
    return 1;
}

/* 0x450f90 */
void * AM_FASTCALL TreeView_MarkFirstMatchingItem(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x450f90);
    struct TreeViewWnd *tree;
    struct Rec4c8290 *item;
    uint32_t loc_28[10];
    uint32_t handle;
    HWND window;

    (void)arg_1;
    tree = (struct TreeViewWnd *)(uintptr_t)g_treeViewWnd;
    if (tree == NULL)
        return NULL;

    memset(loc_28, 0, sizeof(loc_28));
    window = (HWND)tree->field_0x01c;
    handle = (uint32_t)imp_SendMessageA(window, 0x110a, 0, 0);
    if (handle == 0)
        return NULL;

    do {
        loc_28[0] = 4;
        loc_28[1] = handle;
        imp_SendMessageA(window, 0x110c, 0, (LPARAM)loc_28);
        item = (struct Rec4c8290 *)(uintptr_t)loc_28[9];
        if (Guid_IsEqual(item, (void *)(uintptr_t)arg_2) != 0) {
            item->state4_colour_index = 1;
            imp_SendMessageA(window, 0x110d, 0, (LPARAM)loc_28);
            return (void *)(uintptr_t)handle;
        }
        handle = (uint32_t)imp_SendMessageA(window, 0x110a, 1, handle);
    } while (handle != 0);

    return NULL;
}

/* 0x451060 */
uint32_t AM_FASTCALL TreeView_InsertItem(void *hwnd, uint32_t a2, uint32_t a3, int32_t a4)
{
    AM_TRACE(0x451060);
    struct Msg1100Block msg;
    uint32_t src[10];
    uint32_t var1;
    uint32_t value;
    uint32_t result;

    if (a4 == 1 && TreeView_MarkFirstMatchingItem((uint32_t)(uintptr_t)hwnd, a3) != NULL)
        return 0;

    src[0] = 0x27;
    if (a4 == 1) {
        src[0] = 0x2f;
        src[2] = 2;
    }

    var1 = (a4 == 1) ? g_treeItemImageIndex : g_699b54;
    src[4] = a2;
    src[6] = var1;
    src[7] = var1;
    src[9] = a3;

    msg.stride = g_treeViewInsertAfter;
    memcpy(&msg.remaining_count, src, sizeof src);

    if (a4 == -1)
        value = g_699bc4;
    else if (a4 == 1)
        value = 0xffff0000u;
    else if (a4 == 2)
        value = g_699b24;
    else
        value = g_699af0;
    msg.start = value;

    result = (uint32_t)imp_SendMessageA((HWND)hwnd, 0x1100, 0, (LPARAM)(uintptr_t)&msg);

    g_treeViewInsertAfter = result;
    if (a4 == 1) {
        g_699b24 = result;
        return result;
    }
    if (a4 == 2)
        g_699af0 = result;
    return result;
}

/* 0x451160 */
uint32_t TreeView_ResetRootItemParams(void)
{
    AM_TRACE(0x451160);
    LPARAM LStack_28[10];
    int istk_24;
    int istk_4;
    int i_v1;
    LPARAM *pLVar2;
    HWND hWnd;
    int result;

    if (g_treeViewWnd == 0) {
        return 0;
    }

    hWnd = *(HWND *)(g_treeViewWnd + 0x1c);

    pLVar2 = LStack_28;
    for (i_v1 = 10; i_v1 != 0; i_v1 = i_v1 - 1) {
        *pLVar2 = 0;
        pLVar2 = pLVar2 + 1;
    }

    result = imp_SendMessageA(hWnd, 0x110a, 0, 0);
    if (result == 0) {
        return 0;
    }

    do {
        LStack_28[0] = 4;
        istk_24 = result;

        imp_SendMessageA(hWnd, 0x110c, 0, (LPARAM)LStack_28);

        if (istk_4 != 0) {
            ((struct Rec4c8290 *)&istk_4)->state4_colour_index = 0;
        }

        imp_SendMessageA(hWnd, 0x110d, 0, (LPARAM)LStack_28);

        result = imp_SendMessageA(hWnd, 0x110a, 1, result);
    } while (result != 0);

    return 0;
}

/* 0x451210 */
void Tree699bec_FreeItemDataAndDeleteAll(void)
{
    AM_TRACE(0x451210);
    struct TreeViewWnd *tree = (struct TreeViewWnd *)(uintptr_t)g_treeViewWnd;
    if (!tree) {
        return;
    }

    uint32_t tvi[10] = {0};

    LRESULT (WINAPI *send_message)(HWND, UINT, WPARAM, LPARAM) = imp_SendMessageA;
    HWND hwnd = (HWND)tree->field_0x01c;
    uint32_t item = (uint32_t)send_message(hwnd, 0x110a, 0, 0);
    if (item == 0) {
        return;
    }

    do {
        uint32_t next = (uint32_t)send_message(hwnd, 0x110a, 1, (LPARAM)item);

        tvi[0] = 4;
        tvi[1] = item;
        send_message(hwnd, 0x110c, 0, (LPARAM)tvi);

        struct TreeItemData *data = (struct TreeItemData *)(uintptr_t)tvi[9];
        if (data != NULL && data->keep_on_clear == 0) {
            lib_free(data);
            send_message(hwnd, 0x1101, 0, (LPARAM)item);
        }

        item = next;
    } while (item != 0);
}

/* 0x4512c0 */
uint32_t TreeView_FreeItemLParams(void)
{
    AM_TRACE(0x4512c0);
    uint32_t result;
    uint32_t lParam;

    if (g_treeViewWnd != 0) {
        lParam = imp_SendMessageA(*(HWND *)(g_treeViewWnd + 0x1c), 0x110a, 0, 0);
        while (lParam != 0) {
            g_699aac = lParam;
            g_699ab8 = (uint32_t)a_699bc8;
            g_699abc = 0x20;
            imp_SendMessageA(*(HWND *)(g_treeViewWnd + 0x1c), 0x110c, 0, (long)(a_699aa8));
            if (g_699acc != 0) {
                lib_free((void *)g_699acc);
            }
            lParam = imp_SendMessageA(*(HWND *)(g_treeViewWnd + 0x1c), 0x110a, 1, lParam);
        }
    }
    return 0;
}

/* 0x451350 */
uint32_t ListBox_FreeAllItemData_451350(void)
{
    AM_TRACE(0x451350);
    struct GameWnd {
        uint8_t unknown_0x000[0x1c];
        HWND field_0x01c;
    };
    struct GameWnd *gw;
    int count;
    int i;
    void *item;

    gw = (struct GameWnd *)g_699ad0;
    if (gw == NULL) {
        return 0;
    }
    count = (int)imp_SendMessageA(gw->field_0x01c, 0x18b, 0, 0);
    if (count <= 0) {
        return 0;
    }
    i = 0;
    do {
        item = (void *)imp_SendMessageA(gw->field_0x01c, 0x199, (WPARAM)i, 0);
        if (item != NULL && ((struct Obj4490d0 *)item)->field_0x010 != 0) {
            lib_free((void *)(((struct Obj4490d0 *)item)->field_0x010));
        }
        lib_free(item);
        i++;
    } while (i < count);
    return 0;
}

/* 0x4513c0 */
void Dlg699bc0_ResetListBoxReleaseItems(void)
{
    AM_TRACE(0x4513c0);

    struct CWndControl *control;
    HWND hwnd;
    int32_t count;
    int32_t i;
    int32_t result;

    control = g_listBox;
    if (control == NULL) {
        return;
    }
    if (g_699b1c == 0) {
        return;
    }

    hwnd = control->hwnd;

    count = (int32_t)imp_SendMessageA(hwnd, 0x18b, 0, 0);

    i = 0;
    if (count > 0) {
        do {
            result = (int32_t)imp_SendMessageA(hwnd, 0x199, i, 0);
            if (result != -1) {
                ((struct ObjUntyped *)(result))->Table4d8108_ClearEntryById();
            }
            i++;
        } while (i < count);
    }

    imp_SendMessageA(hwnd, 0x184, 0, 0);

    ((struct ObjUntyped *)(0))->Table4d8108_SetCount();
    g_699b1c = 0;
}
