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
#include "mfc.h"

#include "hybrid/008_main_frame_2.h"

#if AM_HYBRID && !AM_STANDALONE
#define Dlg108_Create(m) ((void)((struct ObjUntyped *)((m)))->Dlg108_Construct(0))
#define Dlg108_Destroy(m) ((void)((struct ObjUntyped *)((m)))->fn_48cf14())
#define ConnectionDlg_Create(m) ((void)((struct ObjUntyped *)((m)))->Dlg129_Construct(0))
#define ConnectionDlg_Destroy(m) ((void)((struct ObjUntyped *)((m)))->fn_48cf14())
#else
#include "dialog_glue_dlg.h"
#endif

/* 0x407460 */
void Game_FrameTick(void)
{
    AM_TRACE(0x407460);
    if (g_4e2e2c == 0 || g_4e2e7c != 0)
        return;
    Audio_ServiceReleaseCompact_4037c0();
    Obj6a69a0_CallVtableSlot0AndClearField5_46c250();
    if (g_4e2e78 != 0) {
        Display_RestoreLostSurfaces(0);
        if (g_4e2e78 != 0)
            return;
    }
    if (Game_UpdateInputDelay() != 0)
        return;
    ((struct ObjUntyped *)(g_obj_4b41e4))->DDraw_PageLockOffscreenSurface();
    ((struct Game *)(g_game))->GameState_RunHandler();
    ((struct Display *)(g_obj_4b41e4))->Display_Flip_Entry();
    if (g_4e2e70 != 0) {
        if (g_4e2e64 == 0)
            g_4e2e64 = imp_GetTickCount();
        g_game->frame_delta_ms = 16;
        g_4e2e64 += 16;
        g_game->time_ms_a = g_4e2e64;
        g_game->time_ms_b = g_4e2e64;
        g_gameTimeSeconds = g_game->time_ms_b / 1000;
        g_gameTimeMillisPart = g_game->time_ms_b % 1000;
        g_game->last_tick_ms = g_4e2e64;
    } else {
        uint32_t now = imp_GetTickCount();
        if (((struct Game *)(g_game))->Game_GetFlags() & 8) {
            g_game->last_tick_ms = now;
        } else {
            g_game->frame_delta_ms = now - g_game->last_tick_ms;
            g_game->last_tick_ms = now;
            g_game->frame_delta_ms = g_game->frame_delta_ms < 66 ? g_game->frame_delta_ms : 66;
            g_game->time_ms_a += g_game->frame_delta_ms;
            g_game->time_ms_b += g_game->frame_delta_ms;
            g_gameTimeSeconds = g_game->time_ms_b / 1000;
            g_gameTimeMillisPart = g_game->time_ms_b % 1000;
        }
    }
    if (((struct Game *)(g_game))->Game_GetFlags() == 0 && g_obj_4b4188->net_session_active != 0)
        Net_ProcessQueue();
    ((struct Game *)(g_game))->Game_CallHandler14();
    if (((struct Game *)(g_game))->Game_GetFlags() == 0 && g_obj_4b4188->net_session_active != 0)
        ((struct ObjUntyped *)(0))->Net_SendPacketToPeers();
    if (g_obj_4b4188->net_session_active != 0) {
        Net_SendDueQueueEntries();
        Net_SendPendingQueueToPeers();
        Net_PostMessage46cToWindow_425f80();
        if ((int32_t)((struct NetQueue *)((int32_t)&g_6101d0_queue))->NetQueue_GetCount_432790() < 10)
            FormatStringAndSetState3Once_434260();
    }
    g_4e2e84 = 0;
}

/* 0x407690 */
uint32_t CMainFrame::KeyBinding_DispatchKey(const struct KeyDispatchEntry *rec, uint32_t value, uint32_t arg)
{
    struct CMainFrame * frame = this;
    AM_TRACE(0x407690);
    for (; rec->key_min <= rec->key_max; rec++) {
        if (rec->field_0x008 == NULL)
            return 0;
        if (value >= rec->key_min && value <= rec->key_max &&
            (rec->modifier_bits == frame->key_modifier_bits || rec->modifier_bits == 3)) {
            rec->field_0x008(value, arg);
            return 1;
        }
    }
    return 0;
}

/* 0x407710 */
uint32_t MainWnd_PostClose_407710(void)
{
    AM_TRACE(0x407710);
    uint32_t v0;
    v0 = Globals696eb4_ResetIfFlag4b8a88Set();
    if (v0 != 0) {
        goto	loc_40773e;
    }
    uint32_t v1;
    v1 = ((struct Game *)(g_game))->Game_GetState();
    if (v1 == 5) {
        goto	loc_40773e;
    }
    struct GameWnd * wnd;
    wnd = g_main_wnd;
    HWND hwnd;
    hwnd = wnd->hwnd;
    imp_PostMessageA(hwnd, 0x10, 0, 0);
loc_40773e:
    return 0;
}

/* 0x407740 */
uint32_t Audio_ToggleVolume_407740(void)
{
    AM_TRACE(0x407740);
    int toggled = g_game->music_enabled ^ 1;
    g_game->music_enabled = toggled;
    if (toggled == 0) {
        Table4d8108_MuteFlag8Entries();
        return 0;
    }
    Table4d8108_RestoreFlag8EntriesVolume();
    return 0;
}

/* 0x407750 */
uint32_t ToggleGameField2c_MuteOrRestoreFlag1Entries_407750(void)
{
    AM_TRACE(0x407750);
    uint32_t var1 = g_game->sfx_enabled ^ 1;
    g_game->sfx_enabled ^= 1;
    if (var1 == 0) {
        Table4d8108_MuteFlag1Entries();
        return 0;
    }
    Table4d8108_RestoreFlag1EntriesVolume();
    return 0;
}

/* 0x407760 */
uint32_t WM_COMMAND_32774_Set_g_60c2e0_1_407760(void)
{
    AM_TRACE(0x407760);
    return WM_COMMAND_32774_Set_g_60c2e0_1_409490();
}

/* 0x407770 */
uint32_t OnCommand40012_407770(void)
{
    AM_TRACE(0x407770);
    return CMainFrame_OnCommand40012_Set60c2e0To4_409a50();
}

/* 0x407780 */
uint32_t fn_407780(void)
{
    AM_TRACE(0x407780);
    return CMainFrame_OnCommand40017_Set60c2e0To3_409a70();
}

/* 0x407790 */
uint32_t fn_407790(void)
{
    AM_TRACE(0x407790);
    return WM_COMMAND_32778_Set_g_60c2e0_0_4098b0();
}

/* 0x4077a0 */
uint32_t ObjUntyped::CMainFrame_CreateObject(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4077a0);
    (void)arg_1;

    uint32_t prev_fs0 = __readfsdword(0);
    struct CMainFrame *frame = (struct CMainFrame *)(uintptr_t)lib_operator_new(0x118);
    uint32_t result = 0;

    if (frame != NULL)
        result = ((struct CMainFrame *)(frame))->CMainFrame_CMainFrame();

    __writefsdword(0, prev_fs0);
    return result;
}

/* 0x4079b0 */
uint32_t CMainFrame::CMainFrame_4079b0(CString *title)
{
    struct CMainFrame * self = this;
    AM_TRACE(0x4079b0);

    CString class_name;
    ICONINFO icon_info;
    BITMAP bmp;
    HCURSOR hcursor;
    struct AfxModuleState *module_state;
    HICON hicon;
    HGDIOBJ hbrush;
    char *wnd_class;
    uint32_t result;

    ((struct ObjUntyped *)(&class_name))->CString_Construct();

    hcursor = imp_LoadCursorA(NULL, (LPCSTR)0x7f00);
    g_4fe1b8 = (uint32_t)(uintptr_t)hcursor;

    imp_GetIconInfo(hcursor, &icon_info);
    imp_GetObjectA(icon_info.hbmMask, sizeof(BITMAP), &bmp);

    if (icon_info.hbmMask != NULL) {
        imp_DeleteObject(icon_info.hbmMask);
    }
    if (icon_info.hbmColor != NULL) {
        imp_DeleteObject(icon_info.hbmColor);
    }

    g_4fe440 = icon_info.xHotspot;
    g_4fe444 = icon_info.yHotspot;
    g_4fe3f0 = (uint32_t)bmp.bmWidth;
    g_4fe1bc = (uint32_t)bmp.bmHeight;

    module_state = (struct AfxModuleState *)(uintptr_t)lib_AfxGetModuleState();
    hicon = imp_LoadIconA((HINSTANCE)module_state->hInstance, (LPCSTR)0x87);
    hbrush = imp_GetStockObject(4);
    wnd_class = lib_AfxRegisterWndClass(3, (void *)(uintptr_t)g_4fe1b8, hbrush, hicon);
    ((struct ObjUntyped *)(&class_name))->CString_AssignSz(wnd_class);

    result = ((struct ObjUntyped *)(self))->lib_CFrameWnd_Create((uint32_t)(uintptr_t)class_name.data, (uint32_t)(uintptr_t)title->data, 0, a_6a99f0, 0, (char *)(uintptr_t)0x80, 8, 0);

    ((struct ObjUntyped *)(&class_name))->CString_Destruct();
    return result;
}

/* 0x407ae0 */
struct tagRECT * CMainFrame::MainFrame_CenterWindowAndCursor(struct tagRECT *out_rect)
{
    struct CMainFrame * self = this;
    int32_t width;
    int32_t height;
    RECT win_rect;
    struct Display *display_cfg;

    AM_TRACE(0x407ae0);

    width = self->display_width;
    height = self->display_height;
    self->window_width = width;
    self->window_height = height;

    display_cfg = g_obj_4b41e4;

    win_rect.left = 0;
    win_rect.top = 0;
    win_rect.right = width;
    win_rect.bottom = height;

    *g_4e2e18_rect = win_rect;
    *g_4e2e00_rect = win_rect;

    if (display_cfg->fullscreen == 0) {
        RECT work_area;
        int32_t dx;
        int32_t dy;
        struct CMainFrame *main_wnd;

        win_rect.right = (int32_t)((uint32_t)win_rect.right + 4U);
        win_rect.bottom = (int32_t)((uint32_t)win_rect.bottom + 4U);
        imp_AdjustWindowRectEx(&win_rect, 0x00ce0000U, TRUE, 0U);
        imp_SystemParametersInfoA(SPI_GETWORKAREA, 0U, &work_area, 0U);

        dx = (int32_t)((uint32_t)work_area.right - (uint32_t)win_rect.right
                       - (uint32_t)work_area.left + (uint32_t)win_rect.left) / 2;
        dy = (int32_t)((uint32_t)work_area.bottom - (uint32_t)win_rect.bottom
                       - (uint32_t)work_area.top + (uint32_t)win_rect.top) / 2;

        if (dx < 0) {
            win_rect.left = work_area.left;
            win_rect.right = work_area.right;
        } else {
            uint32_t shift_x = (uint32_t)work_area.left - (uint32_t)win_rect.left + (uint32_t)dx;
            win_rect.right = (int32_t)((uint32_t)win_rect.right + shift_x);
            win_rect.left = (int32_t)((uint32_t)work_area.left + (uint32_t)dx);
        }

        if (dy < 0) {
            win_rect.top = work_area.top;
            win_rect.bottom = work_area.bottom;
        } else {
            uint32_t shift_y = (uint32_t)work_area.top - (uint32_t)win_rect.top + (uint32_t)dy;
            win_rect.bottom = (int32_t)((uint32_t)win_rect.bottom + shift_y);
            win_rect.top = (int32_t)((uint32_t)work_area.top + (uint32_t)dy);
        }

        self->window_width = (int32_t)((uint32_t)win_rect.right - (uint32_t)win_rect.left);
        self->window_height = (int32_t)((uint32_t)win_rect.bottom - (uint32_t)win_rect.top);

        main_wnd = g_main_wnd;
        g_4fe3e8_pt->x = main_wnd->window_width / 2;
        g_4fe3e8_pt->y = main_wnd->window_height / 2;

        imp_ClientToScreen(self->hwnd, g_4fe3e8_pt);
        imp_SetCursorPos(g_4fe3e8_pt->x, g_4fe3e8_pt->y);
    }

    *out_rect = win_rect;
    return out_rect;
}

/* 0x407ca0 */
uint32_t ObjUntyped::CMainFrame_GetWindowHandle(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x407ca0);
    return (unsigned int)(((struct CMainFrame *)arg_1)->hwnd);
}

/* 0x407cb0 */
uint32_t ObjUntyped::CMainFrame_407cb0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x407cb0);
    return ((struct ObjUntyped *)(arg_1))->Display_UpdateMenuAndRects();
}

/* 0x407cc0 */
uint32_t ObjUntyped::Display_UpdateMenuAndRects(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x407cc0);
    struct CMainFrame *self = (struct CMainFrame *)(intptr_t)arg_1;
    RECT centered;
    RECT rect = *((struct CMainFrame *)(self))->MainFrame_CenterWindowAndCursor(&centered);
    int32_t width = (int32_t)((uint32_t)rect.right - (uint32_t)rect.left);
    int32_t height = (int32_t)((uint32_t)rect.bottom - (uint32_t)rect.top);

    if (g_obj_4b41e4->fullscreen != 0) {
        ((struct ObjUntyped *)(arg_1))->lib_CWnd_SetWindowPos((int32_t)(intptr_t)a_6ab250, rect.left, rect.top, width, height, 0x10);
        *g_4e2dd8_rect = rect;
        *g_4e2df0_rect = rect;
        return (uint32_t)rect.top;
    }

    HMENU current_menu = imp_GetMenu(self->hwnd);
    if (lib_CMenu_FromHandle((uint32_t)(uintptr_t)current_menu) == 0) {
        struct {
            const void *vtable;
            HMENU handle;
        } menu = {a_4a2ba4, NULL};

        if (g_menuHandle != 0) {
            imp_DestroyMenu((HMENU)(uintptr_t)g_menuHandle);
            g_menuHandle = 0;
        }

        struct AfxModuleState *state =
            (struct AfxModuleState *)(uintptr_t)lib_AfxGetModuleState();
        HMENU loaded = imp_LoadMenuA(state->hResource, MAKEINTRESOURCEA(128));
        int32_t menu_this = (int32_t)(intptr_t)&menu;
        ((struct ObjUntyped *)(menu_this))->lib_CMenu_Attach((int32_t)(intptr_t)loaded);
        imp_SetMenu(self->hwnd, menu.handle);
        g_menuHandle = (uint32_t)((struct ObjUntyped *)(menu_this))->lib_CMenu_Detach();
        menu.vtable = a_4a2ba4;
        ((struct ObjUntyped *)(menu_this))->lib_CMenu_DestroyMenu();
        menu.vtable = g_vtbl_4a1cc4;
    }

    ((struct ObjUntyped *)(arg_1))->lib_CWnd_ModifyStyle(0x80000000U, 0xce0000U, 0);
    ((struct ObjUntyped *)(arg_1))->lib_CWnd_SetWindowPos((int32_t)(intptr_t)a_6ab290, rect.left, rect.top, width, height, 0x10);
    imp_GetClientRect(self->hwnd, g_4e2df0_rect);
    *g_4e2dd8_rect = *g_4e2df0_rect;
    BOOL (WINAPI *client_to_screen)(HWND, LPPOINT) = imp_ClientToScreen;
    client_to_screen(self->hwnd, (POINT *)&g_4e2dd8_rect->left);
    return (uint32_t)client_to_screen(self->hwnd, (POINT *)&g_4e2dd8_rect->right);
}

/* 0x407eb0 */
uint32_t ObjUntyped::CMainFrame_407eb0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x407eb0);
    struct GameWnd *wnd = (struct GameWnd *)arg_1;
    return (uint32_t)wnd->field_0x0bc;
}

/* 0x407ec0 */
uint32_t ObjUntyped::CMainFrame_407ec0(uint32_t value)
{
    struct GameWnd * frame = (struct GameWnd *)this;
    AM_TRACE(0x407ec0);
    frame->field_0x0bc = value;
    return 0;
}

#ifdef __cplusplus
#define IID_AT(p) (*(const IID *)(p))
#else
#define IID_AT(p) (p)
#endif

/* 0x407ed0 */
uint32_t CMainFrame::Display_Init(void)
{
    struct CMainFrame * self = this;
    AM_TRACE(0x407ed0);
    HDC dc = imp_GetDC(self->hwnd);
    int depth = imp_GetDeviceCaps(dc, BITSPIXEL);
    HRESULT hr;

    imp_ReleaseDC(self->hwnd, dc);
    ((struct ObjUntyped *)((int32_t)(intptr_t)self))->Display_UpdateMenuAndRects();

    if (g_4e2e40_ddraw == NULL) {
        hr = imp_DirectDrawCreate(NULL, &g_4e2e40_ddraw, NULL);
        if (hr != DD_OK)
            return DirectDraw_ShowError(s_4abd94, hr);
    }

    hr = IDirectDraw_QueryInterface(g_4e2e40_ddraw, IID_AT(a_4a0b70),
                                    (void **)&g_4e2e44_ddraw2);
    if (hr != DD_OK)
        return DirectDraw_ShowError(s_4abd6c, hr);

    DWORD cooperative = g_obj_4b41e4->fullscreen
        ? DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE : DDSCL_NORMAL;
    hr = IDirectDraw2_SetCooperativeLevel(g_4e2e44_ddraw2, self->hwnd, cooperative);
    if (hr != DD_OK)
        return DirectDraw_ShowError(s_4abd4c, hr);

    if (g_obj_4b41e4->fullscreen) {
        hr = IDirectDraw2_SetDisplayMode(g_4e2e44_ddraw2, self->display_width,
                                         self->display_height, 8, 0, 0);
        if (hr != DD_OK)
            return DirectDraw_ShowError(s_4abd1c, hr);

        hr = IDirectDraw2_SetCooperativeLevel(g_4e2e44_ddraw2, self->hwnd,
                                              DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE);
        if (hr != DD_OK)
            return DirectDraw_ShowError(s_4abd4c, hr);
    } else if (depth != 8) {
        hr = IDirectDraw_SetCooperativeLevel(g_4e2e40_ddraw, self->hwnd,
                                             DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE);
        if (hr != DD_OK)
            return DirectDraw_ShowError(s_4abcf4, hr);

        IDirectDraw *ddraw = g_4e2e40_ddraw;
        int height = imp_GetSystemMetrics(SM_CYSCREEN);
        int width = imp_GetSystemMetrics(SM_CXSCREEN);
        hr = IDirectDraw_SetDisplayMode(ddraw, width, height, 8);
        if (hr != DD_OK)
            return DirectDraw_ShowError(s_4abcf4, hr);

        hr = IDirectDraw_SetCooperativeLevel(g_4e2e40_ddraw, self->hwnd, DDSCL_NORMAL);
        if (hr != DD_OK)
            return DirectDraw_ShowError(s_4abcf4, hr);
        depth = 8;
    }

    DDSURFACEDESC desc = {0};
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS;
    desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
    if (g_obj_4b41e4->fullscreen) {
        desc.dwFlags |= DDSD_BACKBUFFERCOUNT;
        desc.ddsCaps.dwCaps |= DDSCAPS_COMPLEX | DDSCAPS_FLIP;
        desc.dwBackBufferCount = 1;
    }
    hr = IDirectDraw2_CreateSurface(g_4e2e44_ddraw2, &desc, &g_primarySurface, NULL);
    if (hr != DD_OK)
        return DirectDraw_ShowError(s_4abcd0, hr);

    if (!g_obj_4b41e4->fullscreen && depth != 8) {
        char warning[63];
        memcpy(warning, s_4abc90, sizeof(warning));
        lib_AfxMessageBox((uint32_t)(uintptr_t)warning, 0, 0);
        g_4e2e88 = 1;
    }

    ((struct ObjUntyped *)(g_primarySurface))->Surface_SetupTextDC();
    DDPIXELFORMAT format = {0};
    format.dwSize = sizeof(format);
    IDirectDrawSurface_GetPixelFormat(g_primarySurface, &format);
    ((struct ObjUntyped *)((struct GameWnd *)g_main_wnd))->CMainFrame_407ec0(format.dwRGBBitCount);

    if (g_obj_4b41e4->fullscreen) {
        DDSCAPS caps = {DDSCAPS_BACKBUFFER};
        hr = IDirectDrawSurface_GetAttachedSurface(g_primarySurface, &caps,
                                                   &g_backSurface);
        if (hr != DD_OK)
            return DirectDraw_ShowError(s_4abc60, hr);
    } else {
        g_backSurface = (IDirectDrawSurface *)(uintptr_t)
            DDraw_CreateOffscreenSurface(self->display_width, self->display_height,
                                         DDSCAPS_OFFSCREENPLAIN, 0);
        if (g_backSurface == NULL)
            return 0;

        ((struct ObjUntyped *)(g_backSurface))->Surface_SetupTextDC();
        hr = IDirectDrawSurface_QueryInterface(g_backSurface, IID_AT(a_4a0ba0),
                                               (void **)&g_ddrawSurface2);
        if (hr != DD_OK)
            return DirectDraw_ShowError(s_4abc38, hr);

        hr = IDirectDraw_CreateClipper(g_4e2e40_ddraw, 0, &self->clipper, NULL);
        if (hr != DD_OK)
            return DirectDraw_ShowError(s_4abc20, hr);

        hr = IDirectDrawClipper_SetHWnd(self->clipper, 0, self->hwnd);
        if (hr != DD_OK)
            return DirectDraw_ShowError(s_4abc00, hr);

        hr = IDirectDrawSurface_SetClipper(g_primarySurface, self->clipper);
        if (hr != DD_OK)
            return DirectDraw_ShowError(s_4abbd8, hr);
    }

    DDSCAPS caps = {DDSCAPS_OFFSCREENPLAIN};
    DWORD total, free;
    IDirectDraw2_GetAvailableVidMem(g_4e2e44_ddraw2, &caps, &total, &free);
    g_4e2e5c = (IDirectDrawSurface *)(uintptr_t)
        DDraw_CreateOffscreenSurface(self->display_width, (uint32_t)self->display_height - 80,
                                     DDSCAPS_OFFSCREENPLAIN, 0);
    if (g_4e2e5c == NULL)
        return 0;

    DDraw_ClearBuffers();
    if (g_obj_4b4188->connected) {
        ((struct ObjUntyped *)((int32_t)(intptr_t)s_4abbd0))->DriveManager_ChdirDotThenPath();
        InitSystemPalette((char *)s_4abbc0, (struct GdiObjectPair *)((void *)g_main_wnd->sub_0x0f0));
    } else {
        ((struct ObjUntyped *)((int32_t)(intptr_t)a_4abbbc))->DriveManager_ChdirDotThenPath();
        InitSystemPalette((char *)s_4abbac, (struct GdiObjectPair *)((void *)g_main_wnd->sub_0x0f0));
    }
    ((struct GdiObjectPair *)((void *)g_main_wnd->sub_0x0f0))->Palette_SetCurrent();
    return 1;
}

/* 0x4083c0 */
uint32_t ObjUntyped::Gfx_DDraw_Release(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4083c0);

    ((struct CMainFrame *)((int32_t)arg_1))->Gfx_ReleaseDDrawObjectsAndRestoreDisplayMode();
    if (g_4e2e40_ddraw != NULL) {
        uint32_t result = (uint32_t)IDirectDraw_Release(g_4e2e40_ddraw);
        g_4e2e40_ddraw = NULL;
        return result;
    }
    return 0;
}

/* 0x4083e0 */
void CMainFrame::Gfx_ReleaseDDrawObjectsAndRestoreDisplayMode(void)
{
    struct CMainFrame * self_ = this;
    IDirectDraw2 *ddraw2;
    struct Display *obj;
    IDirectDrawSurface *backSurface;
    IDirectDrawSurface *primary;
    IDirectDrawSurface *tiles;

    AM_TRACE(0x4083e0);

    ddraw2 = g_4e2e44_ddraw2;
    if (ddraw2 != NULL) {
        IDirectDraw2_Release(ddraw2);
    }
    g_4e2e44_ddraw2 = NULL;

    if (g_4e2e40_ddraw != NULL) {
        obj = g_obj_4b41e4;
        if (obj->fullscreen == 0) {
            if (self_->clipper != NULL) {
                IDirectDrawClipper_Release(self_->clipper);
            }
            self_->clipper = NULL;

            backSurface = g_backSurface;
            if (backSurface != NULL) {
                IDirectDrawSurface_Release(backSurface);
            }
        }

        g_backSurface = NULL;
        g_ddrawSurface2 = 0;

        ((struct GdiObjectPair *)((struct GdiObjectPair *)&self_->sub_0x0f0[0]))->GdiObjectPair_Release();
        ((struct GdiObjectPair *)((struct GdiObjectPair *)&self_->sub_0x0f0[8]))->GdiObjectPair_Release();

        primary = g_primarySurface;
        if (primary != NULL) {
            IDirectDrawSurface_Release(primary);
        }
        g_primarySurface = NULL;

        tiles = g_4e2e5c;
        if (tiles != NULL) {
            IDirectDrawSurface_Release(tiles);
        }
        g_4e2e5c = NULL;

        if (g_obj_4b41e4->fullscreen != 0) {
            IDirectDraw_RestoreDisplayMode(g_4e2e40_ddraw);
        }
    }
}

struct AfxModuleState_4084a0 {
    uint32_t field_0x000;
    uint32_t field_0x004;
    uint32_t hInstance;
};

/* 0x4084a0 */
uint32_t ObjUntyped::Game_Init(uint32_t arg_2)
{
    uint32_t arg_1 = (uint32_t)this;
    struct CMainFrame *self = (struct CMainFrame *)(uintptr_t)arg_1;
    uint32_t result;
    uint32_t module_state;

    AM_TRACE(0x4084a0);

    (void)arg_2;

    if (g_obj_4b4188->lobby_connect_started == 0) {
        ((struct NetConnection *)(g_obj_4b4188))->Net_ConnectFromLobby();
    }

    result = ((struct CMainFrame *)((int32_t)(intptr_t)self))->Display_Init();
    if (result == 0) {
        return 0xffffffff;
    }

    result = ((struct ObjUntyped *)((uint32_t)(uintptr_t)self->hwnd))->Input_InitDirectInput();
    if (result == 0) {
        return 0xffffffff;
    }
    if (Text_CreateFontsAndInitGlyphTables() != 0 || Rec4e3b38_ClearAll() != 0 || Audio_InitSettings() != 0 ||
        Set_g_696ee4_Zero_443950() != 0 || Player_ClearFlagBytesAndTable() != 0 || InitPlayerStats() != 0) {
        return 0xffffffff;
    }

    Math_InitSinCosTables64();
    Cursor_Init();
    g_4e2e64 = 0;
    g_mainFrameWnd = ((struct ObjUntyped *)((int32_t)(intptr_t)self))->CMainFrame_GetWindowHandle();
    module_state = lib_AfxGetModuleState();
    g_moduleInstance = ((struct AfxModuleState_4084a0 *)(uintptr_t)module_state)->hInstance;

    if (g_obj_4b4188->connected == 0) {
        ((struct ObjUntyped *)(0))->Globals696ee4_SetFromArgAndTable4fe71c();
        ((struct Game *)(g_game))->Game_SetState(2);
    } else {
        ((struct Game *)(g_game))->Game_SetState(3);
    }
    g_4e2e2c = 1;
    return 0;
}

/* 0x4085b0 */
uint32_t ObjUntyped::Game_Shutdown(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4085b0);
    g_4e2e2c = 0;
    ((struct ObjUntyped *)(0xffffffff))->Obj6a5944_CallStateHandler();
    ((struct Game *)(g_game))->Game_SetState(0);
    Nop_46a6e0();
    FreeBuf6a5944AndReleaseGlobals();
    Ai_FreeDataAfterEmptyCall43a3c0_4235b0();
    thunk_Obj696ef4_DeleteAndClear_443960();
    Audio_CloseOrFreeTables();
    Shutdown_FreePtrArrayAndDeleteGdiTable4e9f48();
    Objs4fe474_ReleaseAll();
    Globals4fe3f8_ReleaseImageAndReleaseObj4fe49c();
    ((struct ObjUntyped *)(arg_1))->Gfx_DDraw_Release();
    imp_CoUninitialize();
    return 0;
}

/* 0x408610 */
uint32_t AM_STDCALL Key_MapNavVkToNumpadVk(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x408610);
    if ((arg_1 > 0x20) && (arg_1 < 0x2f) && ((arg_2 & 0x100) == 0)) {
        arg_1 = *(uint32_t *)(a_4abae4 + arg_1 * 4);
    }
    return arg_1;
}

/* 0x408640 */
void CMainFrame::CMainFrame_OnKeyUp(uint32_t key, uint32_t repeat, uint32_t flags)
{
    struct CMainFrame * frame = this;
    AM_TRACE(0x408640);
    (void)repeat;
    if (key == 0x10)
        frame->key_modifier_bits &= ~1u;
    else if (key == 0x11)
        frame->key_modifier_bits &= ~2u;
    uint32_t code = Key_MapNavVkToNumpadVk(key, flags);
    if (g_game->input_delay != 0)
        return;
    if (frame->key_up_callback != NULL && frame->key_up_callback(code, 0) != 0)
        return;
    int unhandled = 1;
    const struct KeyDispatchEntry *const *t = frame->key_dispatch_tables;
    if (t != NULL) {
        for (; *t != NULL; t++) {
            if (!unhandled)
                return;
            unhandled = ((struct CMainFrame *)(frame))->KeyBinding_DispatchKey(*t, code, flags) == 0;
        }
    }
    if (unhandled)
        ((struct CMainFrame *)(frame))->KeyBinding_DispatchKey(g_4abb48_keys, code, flags);
}

/* 0x408700 */
void CMainFrame::CMainFrame_OnChar(uint32_t ch, uint32_t rep, uint32_t flags)
{
    struct CMainFrame * frame = this;
    AM_TRACE(0x408700);
    (void)rep; (void)flags;
    int32_t delay = g_game->input_delay;
    if (delay == 0 && frame->char_callback != NULL)
        frame->char_callback(ch, delay);
}

/* 0x408720 */
uint32_t CMainFrame::KeyBinding_ProcessKey(uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    struct CMainFrame * self_ = this;
    uint32_t value;
    uint32_t input_delay;
    uint32_t found;
    uint32_t reg;

    AM_TRACE(0x408720);

    lib_AfxGetModuleState();

    if (arg2 > 1)
        return arg2;

    if (arg1 == 0x10)
        self_->key_modifier_bits |= 1u;
    else if (arg1 == 0x11)
        self_->key_modifier_bits |= 2u;

    value = Key_MapNavVkToNumpadVk(arg1, arg3);

    input_delay = (uint32_t)g_game->input_delay;
    if (input_delay != 0 && input_delay != 0xffffffffu)
        return input_delay;

    if (self_->key_up_callback != NULL) {
        uint32_t ret = (uint32_t)self_->key_up_callback(value, arg3);
        if (ret != 0)
            return ret;
    }

    found = 1;
    reg = 0;
    if (self_->char_callback == NULL && self_->key_dispatch_table != NULL) {
        const struct KeyDispatchEntry *const *p = self_->key_dispatch_table;
        const struct KeyDispatchEntry *rec = *p;

        reg = (uint32_t)(uintptr_t)rec;
        while (rec != NULL && found != 0) {
            uint32_t ret = ((struct CMainFrame *)(self_))->KeyBinding_DispatchKey(rec, value, arg3);
            found = (ret == 0);
            p++;
            rec = *p;
            reg = (uint32_t)(uintptr_t)rec;
        }
        if (found == 0)
            return reg;
    }

    return ((struct CMainFrame *)(self_))->KeyBinding_DispatchKey((const struct KeyDispatchEntry *)a_4abb58, value, arg3);
}

/* 0x408800 */
uint32_t DDraw_FlipToGDISurface(void)
{
    AM_TRACE(0x408800);

    ((struct Game *)(g_game))->Game_SetFlags(4);
    return IDirectDraw_FlipToGDISurface(g_4e2e40_ddraw);
}

/* 0x408820 */
uint32_t CMainFrame::MainFrame_ClearGameFlagsAndRestoreSurfaces(void)
{
    struct CMainFrame * frame = this;
    (void)frame;
    AM_TRACE(0x408820);
    ((struct Game *)(g_game))->Game_ClearFlags(4);
    return Display_RestoreLostSurfaces(0);
}

/* 0x408840 */
uint32_t CMainFrame::CMainFrame_EnterFullScreen(void)
{
    struct CMainFrame * self_ = this;
    AM_TRACE(0x408840);

    if (g_obj_4b41e4->fullscreen != 0) {
        return 0;
    }

    ((struct CMainFrame *)((int32_t)self_))->Gfx_ReleaseDDrawObjectsAndRestoreDisplayMode();
    PtrArray6975e0_FreeAllAndReset();

    g_obj_4b41e4->fullscreen = (g_obj_4b41e4->fullscreen == 0);

    ((struct ObjUntyped *)((int32_t)self_))->lib_CWnd_ModifyStyle(0xce0000, 0x800000, 0);

    imp_SetMenu(self_->hwnd, NULL);

    ((struct CMainFrame *)((int32_t)self_))->Display_Init();
    Text_InitGlyphTables();

    return 0;
}

/* 0x4088a0 */
uint32_t CMainFrame::CMainFrame_4088a0(void)
{
    struct CMainFrame * self = this;
    AM_TRACE(0x4088a0);

    self->flipped_to_gdi = 1;
    return IDirectDraw_FlipToGDISurface(g_4e2e40_ddraw);
}

/* 0x4088c0 */
uint32_t ObjUntyped::CMainFrame_4088c0(void)
{
    struct GameWnd * arg_1 = (struct GameWnd *)this;
    AM_TRACE(0x4088c0);
    arg_1->flipped_to_gdi = 0;
    return Display_RestoreLostSurfaces(0);
}

struct CMainFrameHandlerTable {
    CMainFrameMouseFn field_0x00;
    int32_t field_0x04;
    int32_t field_0x08;
    int32_t field_0x0c;
    int32_t field_0x10;
    const struct KeyDispatchEntry *const *field_0x14;
    const struct KeyDispatchEntry *const *field_0x18;
    CMainFrameKeyFn field_0x1c;
    CMainFrameCharFn field_0x20;
};

/* 0x4088e0 */
void CMainFrame::CMainFrame_fn_4088e0(const void *table_address)
{
    struct CMainFrame * frame_address = this;
    AM_TRACE(0x4088e0);
    uint32_t previous_table = g_4e2e8c;
    struct CMainFrame *frame = (struct CMainFrame *)frame_address;
    const struct CMainFrameHandlerTable * table = (const struct CMainFrameHandlerTable *)table_address;

    if (frame != NULL) {
        if (table != NULL) {
            frame->lbutton_down_callback = table->field_0x00;
            frame->lbutton_up_callback = table->field_0x04;
            frame->rbutton_down_callback = table->field_0x08;
            frame->rbutton_up_callback = table->field_0x0c;
            frame->mouse_move_callback = table->field_0x10;
            frame->key_dispatch_table = table->field_0x14;
            frame->key_dispatch_tables = table->field_0x18;
            frame->key_up_callback = table->field_0x1c;
            frame->char_callback = table->field_0x20;
        } else {
            frame->lbutton_down_callback = NULL;
            frame->lbutton_up_callback = 0;
            frame->rbutton_down_callback = 0;
            frame->rbutton_up_callback = 0;
            frame->mouse_move_callback = 0;
            frame->key_dispatch_table = NULL;
            frame->key_dispatch_tables = NULL;
            frame->key_up_callback = NULL;
            frame->char_callback = NULL;
        }
    }

    g_4e2e8c = (uint32_t)table_address;
    { (void)(previous_table); return; }
}

/* 0x4089a0 */
uint32_t ObjUntyped::fn_4089a0(uint32_t a2)
{
    void * self_ = (void *)this;
    AM_TRACE(0x4089a0);
    ((struct NetConnection *)self_)->field_0x0e8 = a2;
    return a2;
}

/* 0x4089b0 */
uint32_t CMainFrame::CMainFrame_SetKeyDispatchTable_4089b0(uint32_t arg_2)
{
    struct CMainFrame * self = this;
    AM_TRACE(0x4089b0);
    self->key_dispatch_tables = (const struct KeyDispatchEntry *const *)(uintptr_t)arg_2;
    return arg_2;
}

/* 0x4089c0 */
uint32_t CMainFrame::CMainFrame_4089c0(uint32_t arg_2)
{
    struct CMainFrame * arg_1 = this;
    AM_TRACE(0x4089c0);
    arg_1->char_callback = (void (__fastcall *)(unsigned int,int))(arg_2);
    return 0;
}

/* 0x4089d0 */
uint32_t ObjUntyped::CMainFrame_4089d0(uint32_t arg_2)
{
    struct GameWnd * arg_1 = (struct GameWnd *)this;
    AM_TRACE(0x4089d0);
    arg_1->key_up_callback = (int (__fastcall *)(unsigned int,int))(arg_2);
    return 0;
}

/* 0x4089e0 */
void CMainFrame::CMainFrame_OnLButtonDown(uint32_t flags, int32_t x, int32_t y)
{
    struct CMainFrame * frame = this;
    AM_TRACE(0x4089e0);

    if (g_game->input_delay <= 0) {
        CMainFrameMouseFn cb = frame->lbutton_down_callback;
        if (cb != NULL) {
            POINT pt = { x, y };
            cb(flags, pt);
        }
    }
}

/* 0x408a10 */
uint32_t ObjUntyped::CMainFrame_OnLButtonUp(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x408a10);
    if (g_game->input_delay > 0)
        return 0;
    void (AM_FASTCALL *handler)(uint32_t, uint32_t, uint32_t, uint32_t) =
        *(void (AM_FASTCALL **)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)(arg_1 + 0xd0);
    if (handler != NULL)
        handler(arg_2, arg_3, arg_3, arg_4);
    return 0;
}

/* 0x408a40 */
uint32_t ObjUntyped::CMainFrame_OnRButtonDown(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x408a40);
    uint32_t *g_4b3f70_ptr = (uint32_t *)g_4b3f70;
    int32_t val = g_4b3f70_ptr[0x34 / sizeof(int32_t)];
    if (val < 1) {
        void (AM_FASTCALL *handler)(uint32_t, uint32_t, uint32_t, uint32_t) =
            *(void (AM_FASTCALL **)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)(arg_1 + 0xd4);
        if (handler != NULL) {
            handler(arg_2, arg_3, arg_3, arg_4);
        }
    }
    return 0;
}

/* 0x408a70 */
uint32_t ObjUntyped::CMainFrame_OnRButtonUp(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x408a70);
    if (g_game->input_delay > 0)
        return 0;
    void (AM_FASTCALL *handler)(uint32_t, uint32_t, uint32_t, uint32_t) =
        *(void (AM_FASTCALL **)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)(arg_1 + 0xd8);
    if (handler != NULL)
        handler(arg_2, arg_3, arg_3, arg_4);
    return 0;
}

/* 0x408aa0 */
uint32_t ObjUntyped::GameWnd_OnMouseMove(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x408aa0);
    struct CMainFrame *frame = (struct CMainFrame *)(uintptr_t)arg_1;
    uint32_t (AM_FASTCALL *handler)(uint32_t, uint32_t, uint32_t, uint32_t) =
        (uint32_t (AM_FASTCALL *)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)frame->mouse_move_callback;
    if (handler != NULL) {
        return handler(arg_2, arg_3, arg_3, arg_4);
    }
    return 0;
}

/* 0x408ac0 */
uint32_t CMainFrame::CMainFrame_WindowProc(uint32_t message, uint32_t wParam, int32_t lParam)
{
    struct CMainFrame * self = this;
    AM_TRACE(0x408ac0);

    if (g_4e2e7c != 0) {
        return 1;
    }

    if (message <= WM_SYSKEYUP && message >= WM_SYSKEYDOWN) {
        return 1;
    }

    switch (message) {
    case 0x03:
    case 0x05:
        if (g_obj_4b41e4->fullscreen != 0) {
            return 0;
        }
        imp_GetClientRect(self->hwnd, g_4e2df0_rect);
        *g_4e2dd8_rect = *g_4e2df0_rect;
        imp_ClientToScreen(self->hwnd, (POINT *)&g_4e2dd8_rect->left);
        imp_ClientToScreen(self->hwnd, (POINT *)&g_4e2dd8_rect->right);
        Set_g_4e30e4_40c5c0();
        return 0;

    case 0x1c:
        if (wParam != 0) {
            ((struct ObjUntyped *)(0))->Cursor_SetVisible();
            ((struct Game *)(g_game))->Game_ClearFlags(1);
            if (g_game->net_role != 0) {
                Net_SendPacket1_4254c0(0, 8);
            }
            if (g_game->field_0x018 != 0) {
                Display_RestoreLostSurfaces(1);
            }
            return 0;
        }
        ((struct Game *)(g_game))->Game_SetFlags(1);
        if (g_game->net_role != 0) {
            Net_SendPacket1_4254c0(1, 8);
        }
        if (imp_IsIconic(self->hwnd) != 0) {
            g_game->field_0x018 = 1;
        }
        return 0;

    case 0x24:   {
        MINMAXINFO * mmi;
        mmi = (MINMAXINFO *)(uintptr_t)lParam;
        mmi->ptMaxTrackSize.x = self->window_width;
        mmi->ptMaxTrackSize.y = self->window_height;
        mmi->ptMinTrackSize.x = self->window_width / 2;
        mmi->ptMinTrackSize.y = self->window_height / 2;
        return 0;
    }

    case 0x104:
    case 0x105:
        return 1;

    case WM_SYSCOMMAND:
        switch (wParam - SC_SCREENSAVE) {
        case 0:
            return 1;
        case SC_MONITORPOWER - SC_SCREENSAVE:
            ((struct ObjUntyped *)(0))->Cursor_SetVisible();
            break;
        }
        goto	default_window_proc;

    case 0x211:
        ((struct Game *)(g_game))->Game_SetFlags(2);
        DDraw_FlipToGDISurface();
        imp_DrawMenuBar(self->hwnd);
        return 0;

    case 0x212:
        ((struct Game *)(g_game))->Game_ClearFlags(2);
        ((struct CMainFrame *)(g_main_wnd))->MainFrame_ClearGameFlagsAndRestoreSurfaces();
        return 0;

    case 0x30f:
        if (g_4e2db4_ddpalette != NULL && g_primarySurface != NULL) {
            if (IDirectDrawSurface_SetPalette(
                    g_primarySurface,
                    g_4e2db4_ddpalette) == DDERR_SURFACELOST) {
                IDirectDrawSurface_Restore(g_primarySurface);
                if (IDirectDrawSurface_SetPalette(
                        g_primarySurface,
                        g_4e2db4_ddpalette) == DDERR_SURFACELOST) {
                    g_4e2e78 = 1;
                }
            }
        }
        return 1;

    case 0x311:
        if ((HWND)(uintptr_t)wParam == self->hwnd) {
            return 0;
        }
        ((struct GdiObjectPair *)(&self->sub_0x0f0))->Palette_SetCurrent();
        return 1;

    case WM_USER:
        goto	dispatch_state_handler;

    default:
        break;
    }

    {
    const uint32_t private_message = message - (WM_USER + 2);
    if (private_message > 0x6b) {
        goto	default_window_proc;
    }

    switch (private_message) {
    case 0:
        goto	dispatch_state_handler;

    case 0x464 - (WM_USER + 2):
        Net_ProcessQueue();
        return 1;

    case 0x468 - (WM_USER + 2):
        return 1;

    case 0x469 - (WM_USER + 2):
        if (g_game->net_role != 0) {
            g_game->in_play_enter = 0;
            ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4abdc0))->DriveManager_ChdirDotThenPath();
            ((struct ObjUntyped *)(s_4abdb0))->Ai_LoadResource();
            ((struct ObjUntyped *)(-1))->Obj6a5944_CallStateHandler();
            DDraw_ColorFillPrimary();
            ((struct CMainFrame *)(self))->CMainFrame_4094b0();
        }
        return 1;

    case 0x46a - (WM_USER + 2):
        if (g_game->net_role != 0) {
            ((struct ObjUntyped *)(0))->DriveManager_ChdirDotThenPath();
        }
        return 1;

    case 0x46b - (WM_USER + 2):
        FormatStringAndSetState3Once_434260();
        return 1;

    case 0x46c - (WM_USER + 2): {
        if (wParam == 0 || wParam == 0xffffffffU) {
            return 1;
        }
        if (((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_LookupByKey((int32_t)wParam) == 0xffffffffU) {
            return 1;
        }
        if (((struct Game *)(g_game))->Game_GetState() == 3) {
            uint32_t slot;
            slot = Obj4b4188_FindNonLocalPlayerSlot_Forward_4270d0(wParam);
            uint32_t removed;
            g_obj_4b4188->army_name_buffers[slot][0] = '\0';
            removed = Table4b4188_RemoveEntryAndShiftDown((int32_t)wParam);
            ((struct ObjUntyped *)((int32_t)wParam))->Net_RemovePlayer();
            if (removed != 0 && g_obj_4b4188->is_host != 0) {
                ((struct ObjUntyped *)(1))->Net_SnapshotPlayerInfoAndSend();
                Lobby_RefreshOnFocus();
            } else {
                Lobby_CheckFocusUpdate();
            }
            if ((uint32_t)g_obj_4b4188->slot_count < 4U && g_obj_4b4188->is_host != 0) {
                struct DirectPlaySessionDesc *desc;
                ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_QueryIntoGrowableBuffer();
                desc = g_obj_4b4188->field_0x290_desc;
                if (desc != NULL) {
                    desc->field_0x004 &= ~0x21U;
                    ((struct NetConnection *)(g_obj_4b4188))->Net_SetSessionDesc((uint32_t)(uintptr_t)desc, 0);
                }
            }
            return 1;
        }
        if (((struct Game *)(g_game))->GameState_GetSubState() == 1) {
            int32_t ev;
            if (((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_LookupByKey((int32_t)wParam) == 0) {
                ev = (int32_t)((struct ObjUntyped *)((void *)s_4abdfc))->ValidateEventName();
                if (ev > 0) {
                    Event_DispatchOrQueue(8, (uint32_t)ev, 0, 0, 1);
                }
            }
            if (((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_LookupByKey((int32_t)wParam) == 2) {
                ev = (int32_t)((struct ObjUntyped *)((void *)s_4abddc))->ValidateEventName();
                if (ev > 0) {
                    Event_DispatchOrQueue(8, (uint32_t)ev, 0, 0, 1);
                }
            }
            if (((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_LookupByKey((int32_t)wParam) == 1) {
                ev = (int32_t)((struct ObjUntyped *)((void *)s_4abdec))->ValidateEventName();
                if (ev > 0) {
                    Event_DispatchOrQueue(8, (uint32_t)ev, 0, 0, 1);
                }
            }
            if (((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_LookupByKey((int32_t)wParam) == 3) {
                ev = (int32_t)((struct ObjUntyped *)((void *)s_4abdcc))->ValidateEventName();
                if (ev > 0) {
                    Event_DispatchOrQueue(8, (uint32_t)ev, 0, 0, 1);
                }
            }
        }
        if (((struct NetConnection *)(g_obj_4b4188))->RemovePlayer_427630((int32_t)wParam) != 0 &&
            ((struct Game *)(g_game))->GameState_GetSubState() == 2 &&
            g_obj_4b4188->is_host != 0) {
            Net_SendPacket_SetSubState_425780();
        }
        return 1;
    }

    case 0x46d - (WM_USER + 2): {
        g_obj_4b4188->is_host = 1;
        g_game->net_role = 1;
        if (g_699a94 == 1) {
            g_699a94 = 2;
        }
        if (((struct Game *)(g_game))->Game_GetState() == 3) {
            ((struct ObjUntyped *)(5))->Obj6a5944_CallStateHandler();
        }
        g_game->expected_rule_file_checksum = g_game->rule_file_checksum;
        if (((struct Game *)(g_game))->GameState_GetSubState() == 1) {
            int32_t ev;
            if (((struct ObjUntyped *)(0))->Obj4b4188_GetSlotStatusById() == 0) {
                ev = (int32_t)((struct ObjUntyped *)((void *)s_4abdfc))->ValidateEventName();
                if (ev > 0) {
                    Event_DispatchOrQueue(8, (uint32_t)ev, 0, 0, 1);
                }
            }
            if (((struct ObjUntyped *)(1))->Obj4b4188_GetSlotStatusById() == 0) {
                ev = (int32_t)((struct ObjUntyped *)((void *)s_4abdec))->ValidateEventName();
                if (ev > 0) {
                    Event_DispatchOrQueue(8, (uint32_t)ev, 0, 0, 1);
                }
            }
            if (((struct ObjUntyped *)(2))->Obj4b4188_GetSlotStatusById() == 0) {
                ev = (int32_t)((struct ObjUntyped *)((void *)s_4abddc))->ValidateEventName();
                if (ev > 0) {
                    Event_DispatchOrQueue(8, (uint32_t)ev, 0, 0, 1);
                }
            }
            if (((struct ObjUntyped *)(3))->Obj4b4188_GetSlotStatusById() == 0) {
                ev = (int32_t)((struct ObjUntyped *)((void *)s_4abdcc))->ValidateEventName();
                if (ev > 0) {
                    Event_DispatchOrQueue(8, (uint32_t)ev, 0, 0, 1);
                }
            }
        }
        if (((struct Game *)(g_game))->GameState_GetSubState() == 2) {
            Net_SendPacket_SetSubState_425780();
        }
        return 1;
    }

    default:
        break;
    }
    }

    goto	default_window_proc;

dispatch_state_handler: {
        struct StateHandlerEntry {
            uint32_t (*handler)(void);
            uint32_t field_0x004;
            uint32_t (*field_0x008)(void);
        };
        const struct StateHandlerEntry *handlers = (const struct StateHandlerEntry *)a_4bcca0;
        DDraw_ColorFillPrimary();
        handlers[Get_g_696ee4_4439a0()].handler();
    }

default_window_proc:
    return ((struct ObjUntyped *)(self))->lib_CWnd_WindowProc(message, wParam, (uint32_t)lParam);
}

/* 0x409290 */
uint32_t AM_STDCALL Display_RestoreLostSurfaces(uint32_t flag)
{
    AM_TRACE(0x409290);
    if (g_primarySurface == NULL)
        return 0;
    if (IDirectDrawSurface_IsLost(g_primarySurface) == DDERR_SURFACELOST &&
        IDirectDrawSurface_Restore(g_primarySurface) != DD_OK) {
        g_4e2e78 = 1;
        return 0;
    }
    if (g_4e2e5c == NULL)
        return 0;
    if (IDirectDrawSurface_IsLost(g_4e2e5c) == DDERR_SURFACELOST &&
        IDirectDrawSurface_Restore(g_4e2e5c) != DD_OK) {
        g_4e2e78 = 1;
        return 0;
    }
    DDraw_ColorFillPrimary();
    Map_RestoreLostTileSurface();
    DDraw_ReloadLostSurfaces();
    Obj6a5944_SetFlagsOnAllGroupsAndItems();
    if (DDraw_SetPrimaryPalette() == 0)
        return 0;
    g_game->field_0x018 = 0;
    g_4e30e4 = 1;
    g_4e2e78 = 0;
    if (flag != 0 && ((struct Game *)(g_game))->Game_GetState() == 3) {
        if (g_game->net_role == 1)
            ((struct ObjUntyped *)(5))->Obj6a5944_CallStateHandler();
        if (g_game->net_role == 2)
            ((struct ObjUntyped *)(6))->Obj6a5944_CallStateHandler();
    }
    return 1;
}

/* 0x409390 */
void * ObjUntyped::CObject_ScalarDeletingDestructor_409390(uint8_t arg_2)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x409390);
    void * esi = arg_1;
    uint8_t al = arg_2;
    *(void **)esi = a_4a1cc4;
    if (al & 0x1) {
        lib_operator_delete((uint32_t)esi);
    }
    return esi;
}

/* 0x4093b0 */
void __fastcall CObject_SetVtable_4093b0(void *self_)
{
	AM_TRACE(0x4093b0);
	*(void **)self_ = (void *)(g_vtbl_4a1cc4);
}

/* 0x4093c0 */
uint32_t AM_STDCALL CMainFrame_OnPaletteChanged(uint32_t arg_1)
{
    AM_TRACE(0x4093c0);
    return ((struct ObjUntyped *)(arg_1))->lib_CFrameWnd_OnPaletteChanged(0);
}

/* 0x4093d0 */
uint32_t ObjUntyped::CMainFrame_OnClose(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4093d0);
    uint32_t esi = arg_1;
    Table4d8108_MuteActiveCategories();
    ((struct Game *)(g_game))->Game_SetState(6);
    ((struct ObjUntyped *)(-1))->Obj6a5944_CallStateHandler();
    Net_ShutdownSession();
    Ai_FreeData();
    if (*(int *)g_4b41e4 != 0) {
        ((struct Game *)(g_game))->Game_Nop_423f20();
        ((struct CMainFrame *)(esi))->Gfx_ReleaseDDrawObjectsAndRestoreDisplayMode();
        *(int *)g_4b41e4 = 0;
        ((struct CMainFrame *)(esi))->Display_Init();
    }
    ((struct ObjUntyped *)((void *)esi))->lib_CFrameWnd_OnClose();
    return 0;
}

/* 0x409430 */
uint32_t WM_COMMAND_32771_Toggle_g_4e2e70_409430(void)
{
    AM_TRACE(0x409430);
    g_4e2e70 ^= 1;
    return 0;
}

/* 0x409440 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCommand32771_SetCheckFrom4e2e70(void *arg_1)
{
    struct Fn409440Vtable {
        void *slot_0;
        AM_THISCALL uint32_t (*slot_1)(void *, int32_t);
    } *vtable;
    int32_t value;

    AM_TRACE(0x409440);
    value = (int32_t)(int8_t)g_4e2e70;
    vtable = *(struct Fn409440Vtable **)arg_1;
    return (((struct ObjUntyped *)(arg_1))->*am_pmf_at((const void *)(vtable->slot_1), (uint32_t (ObjUntyped::**)(int32_t))0))(value);
}

/* 0x409460 */
uint32_t CMainFrame_Command_32795_409460(void)
{
    AM_TRACE(0x409460);
    g_4d8100 ^= 1;
    return 0;
}

/* 0x409470 */
uint32_t AM_STDCALL CMainFrame_OnUpdateCommand32795_SetCheckFromDword4d8100(void *arg_1)
{
    AM_TRACE(0x409470);
    struct CCmdUI * ui = (struct CCmdUI *)arg_1;
    (((struct CCmdUI *)(ui))->*(ui->vtbl->SetCheck))((int32_t)g_4d8100);
    return 0;
}

/* 0x409490 */
uint32_t WM_COMMAND_32774_Set_g_60c2e0_1_409490(void)
{
    AM_TRACE(0x409490);

    return ((struct ObjUntyped *)(1))->Set_g_60c2e0_Clear_g_60c2e4_ThenForward_Map60c2e4_SetIfBuffersAllocated_WithEcx0_42b8f0();
}

/* 0x4094a0 */
uint32_t AM_STDCALL CMainFrame_OnUpdateUntrafficable_4094a0(void *arg_1)
{
    AM_TRACE(0x4094a0);
    struct CCmdUI *ui = (struct CCmdUI *)(arg_1);
#ifdef _MSC_VER
    (ui->*ui->vtbl->Enable)(1);
#else
    (((struct CCmdUI *)(ui))->*(ui->vtbl->Enable))(1);
#endif
    return 0;
}

/* 0x4094b0 */
void CMainFrame::CMainFrame_4094b0(void)
{
    struct CMainFrame * frame = this;
    AM_TRACE(0x4094b0);
    g_4e2e68 = 1;
    if (g_4d8100 == 0)
        ((struct CMainFrame *)(frame))->CMainFrame_EnterFullScreen();
    Armies_ResetState_41b080();
    Reset_429560();
    g_505d08 = 1;
    if (g_game->net_role == 0 && Table4fe4c0_IsCurrentKeyAtIndexZero() == 0 && g_game->mission_selected == 0) {
        ((struct ObjUntyped *)((uint32_t)g_obj_4e2f59))->Palette_LoadFinal();
        ((struct Game *)(g_game))->Game_SetState(5);
    } else {
        ((struct Game *)(g_game))->Game_SetState(4);
    }
}

/* 0x409520 */
int32_t Dialog44f710_RunModalLoop(void)
{
    struct Dlg108 dialog;
    int32_t loc_0;
    int32_t result;
    int32_t selector_result;

    AM_TRACE(0x409520);

    Dlg108_Create(&dialog);
    loc_0 = 0;
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    ((struct ObjUntyped *)(1))->Cursor_SetVisible();

    do {
        result = (((struct ObjUntyped *)(&dialog))->*am_pmf_at((const void *)(lib_CDialog_DoModal), (int32_t (ObjUntyped::**)(void))0))();
        selector_result = result;
        if (result == 0x3f9) {
            selector_result = ((struct ObjUntyped *)((int32_t)(uintptr_t)&dialog))->Dialog44f710_RunModalBySelector();
            if (selector_result == 0x3f8 || selector_result == 0x6c)
                continue;
        }
        loc_0 = 1;
        break;
    } while (loc_0 == 0);

    loc_0 = -1;
    Dlg108_Destroy(&dialog);
    return selector_result;
}

/* 0x4095c0 */
uint32_t ObjUntyped::Dlg108_Destructor_4095c0(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x4095c0);
    return ((struct ObjUntyped *)(arg_1))->fn_48cf14();
}

/* 0x4095d0 */
int32_t ObjUntyped::CMainFrame_4095d0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4095d0);
    struct Dlg129 dlg;
    int32_t result;
    int32_t done = 0;

    (void)arg_1;
    ConnectionDlg_Create(&dlg);
    ((struct ObjUntyped *)(0))->SetSubState_420610();
    ((struct ObjUntyped *)(1))->Cursor_SetVisible();
    do {
        result = (((struct ObjUntyped *)(&dlg))->*am_pmf_at((const void *)(lib_CDialog_DoModal), (int32_t (ObjUntyped::**)(void))0))();
        if (result == 0x3f9) {
            result = Dialog44f710_RunModalLoop();
            if (result != 0x3f8)
                done = 1;
        } else {
            done = 1;
        }
    } while (!done);
    ConnectionDlg_Destroy(&dlg);
    return result;
}
