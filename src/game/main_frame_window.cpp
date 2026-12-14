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
#include "mfc.h"

#include "dialog_glue_dlg.h"

/* 0x407460 */
void Game_UpdateFrame(void)
{
    if (g_gameInitialized == 0 || g_dispatchBlocked != 0)
        return;
    Audio_Update();
    Movie_UpdateActivePlayer();
    if (g_surfaceRestorePending != 0) {
        Display_RestoreLostSurfaces(0);
        if (g_surfaceRestorePending != 0)
            return;
    }
    if (Game_UpdateInputDelay() != 0)
        return;
    ((struct ObjUntyped *)(g_displayMode))->Display_PageLockBackSurface();
    ((struct Game *)(g_game))->RunFocusedFrame();
    ((struct DisplayMode *)(g_displayMode))->Display_Flip_Entry();
    if (g_fixedTimestep != 0) {
        if (g_fixedTickMs == 0)
            g_fixedTickMs = imp_GetTickCount();
        g_game->frame_delta_ms = 16;
        g_fixedTickMs += 16;
        g_game->simulation_time_ms = g_fixedTickMs;
        g_game->play_time_ms = g_fixedTickMs;
        g_gameTimeSeconds = g_game->play_time_ms / 1000;
        g_gameTimeMillisPart = g_game->play_time_ms % 1000;
        g_game->last_tick_ms = g_fixedTickMs;
    } else {
        uint32_t tick_ms = imp_GetTickCount();
        if (((struct Game *)(g_game))->GetFlags() & 8) {
            g_game->last_tick_ms = tick_ms;
        } else {
            g_game->frame_delta_ms = tick_ms - g_game->last_tick_ms;
            g_game->last_tick_ms = tick_ms;
            g_game->frame_delta_ms = g_game->frame_delta_ms < 66 ? g_game->frame_delta_ms : 66;
            g_game->simulation_time_ms += g_game->frame_delta_ms;
            g_game->play_time_ms += g_game->frame_delta_ms;
            g_gameTimeSeconds = g_game->play_time_ms / 1000;
            g_gameTimeMillisPart = g_game->play_time_ms % 1000;
        }
    }
    if (((struct Game *)(g_game))->GetFlags() == 0 && g_netConnection->session_active != 0)
        Net_DispatchReceivedPackets();
    ((struct Game *)(g_game))->RunInputHandler();
    if (((struct Game *)(g_game))->GetFlags() == 0 && g_netConnection->session_active != 0)
        ((struct ObjUntyped *)(0))->Net_BroadcastBatch();
    if (g_netConnection->session_active != 0) {
        Net_SendDuePackets();
        Net_ResendPendingPackets();
        Net_PostPeerTimeouts();
        if ((int32_t)((struct NetQueue *)((int32_t)&g_packetQueue))->GetCount() < 10)
            Net_ReportQueueError();
    }
    g_frameResetWord = 0;
}

/* 0x407690 */
uint32_t CMainFrame::KeyBinding_DispatchKey(const struct KeyDispatchEntry *binding, uint32_t key_code, uint32_t key_flags)
{
    struct CMainFrame * frame = this;
    for (; binding->key_min <= binding->key_max; binding++) {
        if (binding->handler == NULL)
            return 0;
        if (key_code >= binding->key_min && key_code <= binding->key_max &&
            (binding->modifier_bits == frame->key_modifier_bits || binding->modifier_bits == 3)) {
            binding->handler(key_code, key_flags);
            return 1;
        }
    }
    return 0;
}

/* 0x407710 */
uint32_t CMainFrame_RequestClose(void)
{
    uint32_t reset_result;
    reset_result = Globals696eb4_ResetIfFlag4b8a88Set();
    if (reset_result != 0) {
        return reset_result;
    }
    uint32_t game_state;
    game_state = ((struct Game *)(g_game))->GetState();
    if (game_state == 5) {
        return game_state;
    }
    struct GameWnd * wnd;
    wnd = g_mainFrame;
    HWND window_handle;
    window_handle = wnd->hwnd;
    return (uint32_t)imp_PostMessageA(window_handle, WM_CLOSE, 0, 0);
}

/* 0x407740 */
uint32_t Audio_ToggleMusic(void)
{
    int toggled = g_game->music_enabled ^ 1;
    g_game->music_enabled = toggled;
    if (toggled == 0) {
        Audio_MuteMusic();
        return 0;
    }
    Audio_UnmuteMusic();
    return 0;
}

/* 0x407750 */
uint32_t Audio_ToggleSfx(void)
{
    uint32_t var1 = g_game->sfx_enabled ^ 1;
    g_game->sfx_enabled ^= 1;
    if (var1 == 0) {
        Audio_MuteSfx();
        return 0;
    }
    Audio_UnmuteSfx();
    return 0;
}

/* 0x407760 */
uint32_t Map_DispatchDebugModeOne(void)
{
    return Map_SelectDebugModeOne();
}

/* 0x407770 */
uint32_t Map_DispatchDebugModeFour(void)
{
    return Map_SelectDebugModeFour();
}

/* 0x407780 */
uint32_t Map_DispatchDebugModeThree(void)
{
    return Map_SelectDebugModeThree();
}

/* 0x407790 */
uint32_t Map_DispatchClearDebugMode(void)
{
    return Map_ClearDebugMode();
}

/* 0x4077a0 */
uint32_t ObjUntyped::CMainFrame_Allocate(void)
{
    uint32_t unused_ecx = (uint32_t)this;
    (void)unused_ecx;

    uint32_t exception_chain = __readfsdword(0);
    struct CMainFrame *frame = (struct CMainFrame *)(uintptr_t)lib_operator_new(0x118);
    uint32_t constructed_frame = 0;

    if (frame != NULL)
        constructed_frame = ((struct CMainFrame *)(frame))->CMainFrame_Construct();

    __writefsdword(0, exception_chain);
    return constructed_frame;
}

/* 0x4079b0 */
uint32_t CMainFrame::CMainFrame_CreateWindow(CString *frame_title)
{
    struct CMainFrame * frame = this;

    CString class_name;
    ICONINFO cursor_info;
    BITMAP cursor_mask;
    HCURSOR arrow_cursor;
    struct AfxModuleState *module_state;
    HICON window_icon;
    HGDIOBJ background_brush;
    char *registered_class;
    uint32_t window_created;

    ((struct ObjUntyped *)(&class_name))->CString_Construct();

    arrow_cursor = imp_LoadCursorA(NULL, IDC_ARROW);
    g_arrowCursor = (uint32_t)(uintptr_t)arrow_cursor;

    imp_GetIconInfo(arrow_cursor, &cursor_info);
    imp_GetObjectA(cursor_info.hbmMask, sizeof(BITMAP), &cursor_mask);

    if (cursor_info.hbmMask != NULL) {
        imp_DeleteObject(cursor_info.hbmMask);
    }
    if (cursor_info.hbmColor != NULL) {
        imp_DeleteObject(cursor_info.hbmColor);
    }

    g_arrowHotspotX = cursor_info.xHotspot;
    g_arrowHotspotY = cursor_info.yHotspot;
    g_arrowCursorWidth = (uint32_t)cursor_mask.bmWidth;
    g_arrowCursorHeight = (uint32_t)cursor_mask.bmHeight;

    module_state = (struct AfxModuleState *)(uintptr_t)lib_AfxGetModuleState();
    window_icon = imp_LoadIconA((HINSTANCE)module_state->instance_handle, (LPCSTR)0x87);
    background_brush = imp_GetStockObject(BLACK_BRUSH);
    registered_class = lib_AfxRegisterWndClass(3, (void *)(uintptr_t)g_arrowCursor, background_brush, window_icon);
    ((struct ObjUntyped *)(&class_name))->CString_AssignSz(registered_class);

    window_created = ((struct ObjUntyped *)(frame))->lib_CFrameWnd_Create((uint32_t)(uintptr_t)class_name.data, (uint32_t)(uintptr_t)frame_title->data, 0, g_initialFrameRect, 0, (char *)(uintptr_t)0x80, 8, 0);

    ((struct ObjUntyped *)(&class_name))->CString_Destruct();
    return window_created;
}

/* 0x407ae0 */
struct tagRECT * CMainFrame::CMainFrame_CenterWindowAndCursor(struct tagRECT *output_rect)
{
    struct CMainFrame * frame = this;
    int32_t width;
    int32_t height;
    RECT window_rect;
    struct DisplayMode *display_cfg;

    width = frame->display_width;
    height = frame->display_height;
    frame->window_width = width;
    frame->window_height = height;

    display_cfg = g_displayMode;

    window_rect.left = 0;
    window_rect.top = 0;
    window_rect.right = width;
    window_rect.bottom = height;

    *g_backSurfaceRect = window_rect;
    *g_displayClipRect = window_rect;

    if (display_cfg->fullscreen == 0) {
        RECT work_area;
        int32_t horizontal_margin;
        int32_t vertical_margin;
        struct CMainFrame *main_wnd;

        window_rect.right = (int32_t)((uint32_t)window_rect.right + 4U);
        window_rect.bottom = (int32_t)((uint32_t)window_rect.bottom + 4U);
        imp_AdjustWindowRectEx(&window_rect, (WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_MINIMIZEBOX), TRUE, 0U);
        imp_SystemParametersInfoA(SPI_GETWORKAREA, 0U, &work_area, 0U);

        horizontal_margin = (int32_t)((uint32_t)work_area.right - (uint32_t)window_rect.right
                       - (uint32_t)work_area.left + (uint32_t)window_rect.left) / 2;
        vertical_margin = (int32_t)((uint32_t)work_area.bottom - (uint32_t)window_rect.bottom
                       - (uint32_t)work_area.top + (uint32_t)window_rect.top) / 2;

        if (horizontal_margin < 0) {
            window_rect.left = work_area.left;
            window_rect.right = work_area.right;
        } else {
            uint32_t horizontal_shift = (uint32_t)work_area.left - (uint32_t)window_rect.left + (uint32_t)horizontal_margin;
            window_rect.right = (int32_t)((uint32_t)window_rect.right + horizontal_shift);
            window_rect.left = (int32_t)((uint32_t)work_area.left + (uint32_t)horizontal_margin);
        }

        if (vertical_margin < 0) {
            window_rect.top = work_area.top;
            window_rect.bottom = work_area.bottom;
        } else {
            uint32_t vertical_shift = (uint32_t)work_area.top - (uint32_t)window_rect.top + (uint32_t)vertical_margin;
            window_rect.bottom = (int32_t)((uint32_t)window_rect.bottom + vertical_shift);
            window_rect.top = (int32_t)((uint32_t)work_area.top + (uint32_t)vertical_margin);
        }

        frame->window_width = (int32_t)((uint32_t)window_rect.right - (uint32_t)window_rect.left);
        frame->window_height = (int32_t)((uint32_t)window_rect.bottom - (uint32_t)window_rect.top);

        main_wnd = g_mainFrame;
        g_cursorScreenPoint->x = main_wnd->window_width / 2;
        g_cursorScreenPoint->y = main_wnd->window_height / 2;

        imp_ClientToScreen(frame->hwnd, g_cursorScreenPoint);
        imp_SetCursorPos(g_cursorScreenPoint->x, g_cursorScreenPoint->y);
    }

    *output_rect = window_rect;
    return output_rect;
}

/* 0x407ca0 */
uint32_t ObjUntyped::CMainFrame_GetWindowHandle(void)
{
    int32_t frame = (int32_t)this;
    return (unsigned int)(((struct CMainFrame *)frame)->hwnd);
}

/* 0x407cb0 */
uint32_t ObjUntyped::CMainFrame_ApplyLayout(void)
{
    int32_t frame = (int32_t)this;
    return ((struct ObjUntyped *)(frame))->Display_UpdateWindowLayout();
}

/* 0x407cc0 */
uint32_t ObjUntyped::Display_UpdateWindowLayout(void)
{
    int32_t frame_address = (int32_t)this;
    struct CMainFrame *self = (struct CMainFrame *)(intptr_t)frame_address;
    RECT centered_rect;
    RECT window_rect = *((struct CMainFrame *)(self))->CMainFrame_CenterWindowAndCursor(&centered_rect);
    int32_t window_width = (int32_t)((uint32_t)window_rect.right - (uint32_t)window_rect.left);
    int32_t window_height = (int32_t)((uint32_t)window_rect.bottom - (uint32_t)window_rect.top);

    if (g_displayMode->fullscreen != 0) {
        ((struct ObjUntyped *)(frame_address))->lib_CWnd_SetWindowPos((int32_t)(intptr_t)g_fullscreenInsertAfter, window_rect.left, window_rect.top, window_width, window_height, 0x10);
        *g_primaryRect = window_rect;
        *g_clientRect = window_rect;
        return (uint32_t)window_rect.top;
    }

    HMENU current_menu = imp_GetMenu(self->hwnd);
    if (lib_CMenu_FromHandle((uint32_t)(uintptr_t)current_menu) == 0) {
        struct {
            const void *vtable;
            HMENU handle;
        } menu = {g_menuVtable, NULL};

        if (g_menuHandle != 0) {
            imp_DestroyMenu((HMENU)(uintptr_t)g_menuHandle);
            g_menuHandle = 0;
        }

        struct AfxModuleState *state =
            (struct AfxModuleState *)(uintptr_t)lib_AfxGetModuleState();
        HMENU loaded_menu = imp_LoadMenuA(state->resource_handle, MAKEINTRESOURCEA(128));
        int32_t menu_address = (int32_t)(intptr_t)&menu;
        ((struct ObjUntyped *)(menu_address))->lib_CMenu_Attach((int32_t)(intptr_t)loaded_menu);
        imp_SetMenu(self->hwnd, menu.handle);
        g_menuHandle = (uint32_t)((struct ObjUntyped *)(menu_address))->lib_CMenu_Detach();
        menu.vtable = g_menuVtable;
        ((struct ObjUntyped *)(menu_address))->lib_CMenu_DestroyMenu();
        menu.vtable = g_objectVtable;
    }

    ((struct ObjUntyped *)(frame_address))->lib_CWnd_ModifyStyle(0x80000000U, 0xce0000U, 0);
    ((struct ObjUntyped *)(frame_address))->lib_CWnd_SetWindowPos((int32_t)(intptr_t)g_windowedInsertAfter, window_rect.left, window_rect.top, window_width, window_height, 0x10);
    imp_GetClientRect(self->hwnd, g_clientRect);
    *g_primaryRect = *g_clientRect;
    BOOL (WINAPI *client_to_screen)(HWND, LPPOINT) = imp_ClientToScreen;
    client_to_screen(self->hwnd, (POINT *)&g_primaryRect->left);
    return (uint32_t)client_to_screen(self->hwnd, (POINT *)&g_primaryRect->right);
}

/* 0x407eb0 */
uint32_t ObjUntyped::CMainFrame_GetColorDepth(void)
{
    int32_t frame_address = (int32_t)this;
    struct GameWnd *wnd = (struct GameWnd *)frame_address;
    return (uint32_t)wnd->color_depth;
}

/* 0x407ec0 */
uint32_t ObjUntyped::CMainFrame_SetColorDepth(uint32_t value)
{
    struct GameWnd * frame = (struct GameWnd *)this;
    frame->color_depth = value;
    return 0;
}

#define IID_AT(p) (*(const IID *)(p))

/* 0x407ed0 */
uint32_t CMainFrame::Display_Init(void)
{
    struct CMainFrame * frame = this;
    HDC window_dc = imp_GetDC(frame->hwnd);
    int desktop_depth = imp_GetDeviceCaps(window_dc, BITSPIXEL);
    HRESULT draw_result;

    imp_ReleaseDC(frame->hwnd, window_dc);
    ((struct ObjUntyped *)((int32_t)(intptr_t)frame))->Display_UpdateWindowLayout();

    if (g_directDraw == NULL) {
        draw_result = imp_DirectDrawCreate(NULL, &g_directDraw, NULL);
        if (draw_result != DD_OK)
            return DirectDraw_ShowError(g_createDirectDrawMessage, draw_result);
    }

    draw_result = IDirectDraw_QueryInterface(g_directDraw, IID_AT(g_directDrawTwoIid),
                                    (void **)&g_directDrawTwo);
    if (draw_result != DD_OK)
        return DirectDraw_ShowError(g_queryDirectDrawTwoMessage, draw_result);

    DWORD cooperative = g_displayMode->fullscreen
        ? DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE : DDSCL_NORMAL;
    draw_result = IDirectDraw2_SetCooperativeLevel(g_directDrawTwo, frame->hwnd, cooperative);
    if (draw_result != DD_OK)
        return DirectDraw_ShowError(g_setCooperativeLevelMessage, draw_result);

    if (g_displayMode->fullscreen) {
        draw_result = IDirectDraw2_SetDisplayMode(g_directDrawTwo, frame->display_width,
                                         frame->display_height, 8, 0, 0);
        if (draw_result != DD_OK)
            return DirectDraw_ShowError(g_setFullscreenModeMessage, draw_result);

        draw_result = IDirectDraw2_SetCooperativeLevel(g_directDrawTwo, frame->hwnd,
                                              DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE);
        if (draw_result != DD_OK)
            return DirectDraw_ShowError(g_setCooperativeLevelMessage, draw_result);
    } else if (desktop_depth != 8) {
        draw_result = IDirectDraw_SetCooperativeLevel(g_directDraw, frame->hwnd,
                                             DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE);
        if (draw_result != DD_OK)
            return DirectDraw_ShowError(g_setDesktopColorModeMessage, draw_result);

        IDirectDraw *direct_draw = g_directDraw;
        int screen_height = imp_GetSystemMetrics(SM_CYSCREEN);
        int screen_width = imp_GetSystemMetrics(SM_CXSCREEN);
        draw_result = IDirectDraw_SetDisplayMode(direct_draw, screen_width, screen_height, 8);
        if (draw_result != DD_OK)
            return DirectDraw_ShowError(g_setDesktopColorModeMessage, draw_result);

        draw_result = IDirectDraw_SetCooperativeLevel(g_directDraw, frame->hwnd, DDSCL_NORMAL);
        if (draw_result != DD_OK)
            return DirectDraw_ShowError(g_setDesktopColorModeMessage, draw_result);
        desktop_depth = 8;
    }

    DDSURFACEDESC surface_desc = {0};
    surface_desc.dwSize = sizeof(surface_desc);
    surface_desc.dwFlags = DDSD_CAPS;
    surface_desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
    if (g_displayMode->fullscreen) {
        surface_desc.dwFlags |= DDSD_BACKBUFFERCOUNT;
        surface_desc.ddsCaps.dwCaps |= DDSCAPS_COMPLEX | DDSCAPS_FLIP;
        surface_desc.dwBackBufferCount = 1;
    }
    draw_result = IDirectDraw2_CreateSurface(g_directDrawTwo, &surface_desc, &g_primarySurface, NULL);
    if (draw_result != DD_OK)
        return DirectDraw_ShowError(g_createPrimarySurfaceMessage, draw_result);

    if (!g_displayMode->fullscreen && desktop_depth != 8) {
        char color_warning[63];
        memcpy(color_warning, g_windowedColorMessage, sizeof(color_warning));
        lib_AfxMessageBox((uint32_t)(uintptr_t)color_warning, 0, 0);
        g_windowedColorWarning = 1;
    }

    ((struct ObjUntyped *)(g_primarySurface))->Text_InitSurfaceDc();
    DDPIXELFORMAT pixel_format = {0};
    pixel_format.dwSize = sizeof(pixel_format);
    IDirectDrawSurface_GetPixelFormat(g_primarySurface, &pixel_format);
    ((struct ObjUntyped *)((struct GameWnd *)g_mainFrame))->CMainFrame_SetColorDepth(pixel_format.dwRGBBitCount);

    if (g_displayMode->fullscreen) {
        DDSCAPS surface_caps = {DDSCAPS_BACKBUFFER};
        draw_result = IDirectDrawSurface_GetAttachedSurface(g_primarySurface, &surface_caps,
                                                   &g_backSurface);
        if (draw_result != DD_OK)
            return DirectDraw_ShowError(g_getBackBufferMessage, draw_result);
    } else {
        g_backSurface = (IDirectDrawSurface *)(uintptr_t)
            Surface_CreateOffscreenKeyed(frame->display_width, frame->display_height,
                                         DDSCAPS_OFFSCREENPLAIN, 0);
        if (g_backSurface == NULL)
            return 0;

        ((struct ObjUntyped *)(g_backSurface))->Text_InitSurfaceDc();
        draw_result = IDirectDrawSurface_QueryInterface(g_backSurface, IID_AT(g_surfaceTwoIid),
                                               (void **)&g_backSurfaceTwo);
        if (draw_result != DD_OK)
            return DirectDraw_ShowError(g_directXVersionMessage, draw_result);

        draw_result = IDirectDraw_CreateClipper(g_directDraw, 0, &frame->clipper, NULL);
        if (draw_result != DD_OK)
            return DirectDraw_ShowError(g_createClipperMessage, draw_result);

        draw_result = IDirectDrawClipper_SetHWnd(frame->clipper, 0, frame->hwnd);
        if (draw_result != DD_OK)
            return DirectDraw_ShowError(g_setClipperWindowMessage, draw_result);

        draw_result = IDirectDrawSurface_SetClipper(g_primarySurface, frame->clipper);
        if (draw_result != DD_OK)
            return DirectDraw_ShowError(g_setClipperMessage, draw_result);
    }

    DDSCAPS surface_caps = {DDSCAPS_OFFSCREENPLAIN};
    DWORD total, free;
    IDirectDraw2_GetAvailableVidMem(g_directDrawTwo, &surface_caps, &total, &free);
    g_mapDrawSurface = (IDirectDrawSurface *)(uintptr_t)
        Surface_CreateOffscreenKeyed(frame->display_width, (uint32_t)frame->display_height - 80,
                                     DDSCAPS_OFFSCREENPLAIN, 0);
    if (g_mapDrawSurface == NULL)
        return 0;

    Display_ClearSurfaces();
    if (g_netConnection->lobby_connected) {
        ((struct ObjUntyped *)((int32_t)(intptr_t)g_screensDirectory))->DriveManager_ChdirDotThenPath();
        Palette_LoadSystemPalette((char *)g_legalTitlePath, (struct PalettePair *)((void *)g_mainFrame->palette_objects));
    } else {
        ((struct ObjUntyped *)((int32_t)(intptr_t)g_aviDirectory))->DriveManager_ChdirDotThenPath();
        Palette_LoadSystemPalette((char *)g_grayscaleBitmapFilename, (struct PalettePair *)((void *)g_mainFrame->palette_objects));
    }
    ((struct PalettePair *)((void *)g_mainFrame->palette_objects))->Palette_SetCurrent();
    return 1;
}

/* 0x4083c0 */
uint32_t ObjUntyped::Display_ReleaseDirectDraw(void)
{
    uint32_t frame = (uint32_t)this;

    ((struct CMainFrame *)((int32_t)frame))->Display_ReleaseSurfaces();
    if (g_directDraw != NULL) {
        uint32_t remaining_references = (uint32_t)IDirectDraw_Release(g_directDraw);
        g_directDraw = NULL;
        return remaining_references;
    }
    return 0;
}

/* 0x4083e0 */
void CMainFrame::Display_ReleaseSurfaces(void)
{
    struct CMainFrame * frame = this;
    IDirectDraw2 *direct_draw_two;
    struct DisplayMode *obj;
    IDirectDrawSurface *back_surface;
    IDirectDrawSurface *primary_surface;
    IDirectDrawSurface *tile_surface;

    direct_draw_two = g_directDrawTwo;
    if (direct_draw_two != NULL) {
        IDirectDraw2_Release(direct_draw_two);
    }
    g_directDrawTwo = NULL;

    if (g_directDraw != NULL) {
        obj = g_displayMode;
        if (obj->fullscreen == 0) {
            if (frame->clipper != NULL) {
                IDirectDrawClipper_Release(frame->clipper);
            }
            frame->clipper = NULL;

            back_surface = g_backSurface;
            if (back_surface != NULL) {
                IDirectDrawSurface_Release(back_surface);
            }
        }

        g_backSurface = NULL;
        g_backSurfaceTwo = 0;

        ((struct PalettePair *)((struct PalettePair *)&frame->palette_objects[0]))->Palette_ReleasePair();
        ((struct PalettePair *)((struct PalettePair *)&frame->palette_objects[8]))->Palette_ReleasePair();

        primary_surface = g_primarySurface;
        if (primary_surface != NULL) {
            IDirectDrawSurface_Release(primary_surface);
        }
        g_primarySurface = NULL;

        tile_surface = g_mapDrawSurface;
        if (tile_surface != NULL) {
            IDirectDrawSurface_Release(tile_surface);
        }
        g_mapDrawSurface = NULL;

        if (g_displayMode->fullscreen != 0) {
            IDirectDraw_RestoreDisplayMode(g_directDraw);
        }
    }
}

struct AfxModuleStateView {
    uint32_t vtable;
    uint32_t current_app;
    uint32_t hInstance;
};

/* 0x4084a0 */
uint32_t ObjUntyped::Game_Init(uint32_t unused_arg_2)
{
    uint32_t frame_address = (uint32_t)this;
    struct CMainFrame *self = (struct CMainFrame *)(uintptr_t)frame_address;
    uint32_t init_result;
    uint32_t module_state;

    (void)unused_arg_2;

    if (g_netConnection->lobby_connect_started == 0) {
        ((struct NetConnection *)(g_netConnection))->Net_ConnectFromLobby();
    }

    init_result = ((struct CMainFrame *)((int32_t)(intptr_t)self))->Display_Init();
    if (init_result == 0) {
        return 0xffffffff;
    }

    init_result = ((struct ObjUntyped *)((uint32_t)(uintptr_t)self->hwnd))->Input_InitDirectInput();
    if (init_result == 0) {
        return 0xffffffff;
    }
    if (Text_InitFontsAndGlyphs() != 0 || Bitmap_ClearCache() != 0 || Audio_LoadSettingsAndOpen() != 0 ||
        Movie_ResetSelectionArgument() != 0 || Player_InitTable() != 0 || Stats_InitPlayers() != 0) {
        return 0xffffffff;
    }

    Math_BuildDirectionTables();
    Cursor_LoadResources();
    g_fixedTickMs = 0;
    g_mainFrameWindow = ((struct ObjUntyped *)((int32_t)(intptr_t)self))->CMainFrame_GetWindowHandle();
    module_state = lib_AfxGetModuleState();
    g_moduleHandle = ((struct AfxModuleStateView *)(uintptr_t)module_state)->hInstance;

    if (g_netConnection->lobby_connected == 0) {
        ((struct ObjUntyped *)(0))->Movie_SnapshotSelection();
        ((struct Game *)(g_game))->SetState(GAME_MOVIE_STATE);
    } else {
        ((struct Game *)(g_game))->SetState(GAME_TITLE_SCREEN_STATE);
    }
    g_gameInitialized = 1;
    return 0;
}

/* 0x4085b0 */
uint32_t ObjUntyped::Game_Shutdown(void)
{
    uint32_t frame = (uint32_t)this;
    g_gameInitialized = 0;
    ((struct ObjUntyped *)(0xffffffff))->Screen_ChangeState();
    ((struct Game *)(g_game))->SetState(GAME_NULL_STATE);
    Stats_ShutdownStub();
    Screen_FreeResources();
    Keywords_FreeCampaigns();
    Movie_DeletePlayer_Thunk();
    Audio_Shutdown();
    Text_ReleaseFontsAndGlyphs();
    Input_ReleaseDirectInput();
    Cursor_ReleaseResources();
    ((struct ObjUntyped *)(frame))->Display_ReleaseDirectDraw();
    imp_CoUninitialize();
    return 0;
}

/* 0x408610 */
uint32_t AM_STDCALL Key_MapNavigationToNumpad(uint32_t key_code, uint32_t key_flags)
{
    if ((key_code > 0x20) && (key_code < 0x2f) && ((key_flags & 0x100) == 0)) {
        key_code = *(uint32_t *)(g_numpadKeyByVirtualKey + key_code * 4);
    }
    return key_code;
}

/* 0x408640 */
void CMainFrame::CMainFrame_OnKeyUp(uint32_t key_code, uint32_t repeat, uint32_t key_flags)
{
    struct CMainFrame * frame = this;
    (void)repeat;
    if (key_code == 0x10)
        frame->key_modifier_bits &= ~1u;
    else if (key_code == 0x11)
        frame->key_modifier_bits &= ~2u;
    uint32_t mapped_key = Key_MapNavigationToNumpad(key_code, key_flags);
    if (g_game->input_delay != 0)
        return;
    if (frame->key_callback != NULL && frame->key_callback(mapped_key, 0) != 0)
        return;
    int unhandled = 1;
    const struct KeyDispatchEntry *const *t = frame->key_up_tables;
    if (t != NULL) {
        for (; *t != NULL; t++) {
            if (!unhandled)
                return;
            unhandled = ((struct CMainFrame *)(frame))->KeyBinding_DispatchKey(*t, mapped_key, key_flags) == 0;
        }
    }
    if (unhandled)
        ((struct CMainFrame *)(frame))->KeyBinding_DispatchKey(g_defaultKeyUpBindings, mapped_key, key_flags);
}

/* 0x408700 */
void CMainFrame::CMainFrame_OnChar(uint32_t character, uint32_t rep, uint32_t flags)
{
    struct CMainFrame * frame = this;
    (void)rep; (void)flags;
    int32_t delay = g_game->input_delay;
    if (delay == 0 && frame->char_callback != NULL)
        frame->char_callback(character, delay);
}

/* 0x408720 */
uint32_t CMainFrame::CMainFrame_OnKeyDown(uint32_t key_code, uint32_t repeat_count, uint32_t key_flags)
{
    struct CMainFrame * frame = this;
    uint32_t mapped_key;
    uint32_t input_delay;
    uint32_t unhandled;
    uint32_t next_binding_table;

    lib_AfxGetModuleState();

    if (repeat_count > 1)
        return repeat_count;

    if (key_code == 0x10)
        frame->key_modifier_bits |= 1u;
    else if (key_code == 0x11)
        frame->key_modifier_bits |= 2u;

    mapped_key = Key_MapNavigationToNumpad(key_code, key_flags);

    input_delay = (uint32_t)g_game->input_delay;
    if (input_delay != 0 && input_delay != 0xffffffffu)
        return input_delay;

    if (frame->key_callback != NULL) {
        uint32_t dispatch_result = (uint32_t)frame->key_callback(mapped_key, key_flags);
        if (dispatch_result != 0)
            return dispatch_result;
    }

    unhandled = 1;
    next_binding_table = 0;
    if (frame->char_callback == NULL && frame->key_down_tables != NULL) {
        const struct KeyDispatchEntry *const *p = frame->key_down_tables;
        const struct KeyDispatchEntry *binding_table = *p;

        next_binding_table = (uint32_t)(uintptr_t)binding_table;
        while (binding_table != NULL && unhandled != 0) {
            uint32_t dispatch_result = ((struct CMainFrame *)(frame))->KeyBinding_DispatchKey(binding_table, mapped_key, key_flags);
            unhandled = (dispatch_result == 0);
            p++;
            binding_table = *p;
            next_binding_table = (uint32_t)(uintptr_t)binding_table;
        }
        if (unhandled == 0)
            return next_binding_table;
    }

    return ((struct CMainFrame *)(frame))->KeyBinding_DispatchKey((const struct KeyDispatchEntry *)g_defaultKeyDownBindings, mapped_key, key_flags);
}

/* 0x408800 */
uint32_t Display_EnterGdi(void)
{

    ((struct Game *)(g_game))->SetFlags(4);
    return IDirectDraw_FlipToGDISurface(g_directDraw);
}

/* 0x408820 */
uint32_t CMainFrame::Display_LeaveGdi(void)
{
    struct CMainFrame * frame = this;
    (void)frame;
    ((struct Game *)(g_game))->ClearFlags(4);
    return Display_RestoreLostSurfaces(0);
}

/* 0x408840 */
uint32_t CMainFrame::CMainFrame_EnterFullscreen(void)
{
    struct CMainFrame * frame = this;

    if (g_displayMode->fullscreen != 0) {
        return 0;
    }

    ((struct CMainFrame *)((int32_t)frame))->Display_ReleaseSurfaces();
    Font_FreeGlyphTables();

    g_displayMode->fullscreen = (g_displayMode->fullscreen == 0);

    ((struct ObjUntyped *)((int32_t)frame))->lib_CWnd_ModifyStyle(0xce0000, 0x800000, 0);

    imp_SetMenu(frame->hwnd, NULL);

    ((struct CMainFrame *)((int32_t)frame))->Display_Init();
    Font_InitGlyphTables();

    return 0;
}

/* 0x4088a0 */
uint32_t CMainFrame::CMainFrame_ShowGdiSurface(void)
{
    struct CMainFrame * frame = this;

    frame->gdi_active = 1;
    return IDirectDraw_FlipToGDISurface(g_directDraw);
}

/* 0x4088c0 */
uint32_t ObjUntyped::CMainFrame_ResumePresentation(void)
{
    struct GameWnd * frame = (struct GameWnd *)this;
    frame->gdi_active = 0;
    return Display_RestoreLostSurfaces(0);
}

struct CMainFrameHandlerTable {
    CMainFrameMouseFn lbutton_down_callback;
    int32_t lbutton_up_callback;
    int32_t rbutton_down_callback;
    int32_t rbutton_up_callback;
    int32_t mouse_move_callback;
    const struct KeyDispatchEntry *const *key_down_tables;
    const struct KeyDispatchEntry *const *key_up_tables;
    CMainFrameKeyFn key_callback;
    CMainFrameCharFn char_callback;
};

/* 0x4088e0 */
uint32_t ObjUntyped::CMainFrame_InstallInputHandlers(void *handler_address)
{
    int32_t frame_address = (int32_t)this;
    uint32_t previous_table = g_inputHandlerTable;
    struct CMainFrame *frame = (struct CMainFrame *)frame_address;
    const struct CMainFrameHandlerTable * handler_table = (const struct CMainFrameHandlerTable *)handler_address;

    if (frame != NULL) {
        if (handler_table != NULL) {
            frame->lbutton_down_callback = handler_table->lbutton_down_callback;
            frame->lbutton_up_callback = handler_table->lbutton_up_callback;
            frame->rbutton_down_callback = handler_table->rbutton_down_callback;
            frame->rbutton_up_callback = handler_table->rbutton_up_callback;
            frame->mouse_move_callback = handler_table->mouse_move_callback;
            frame->key_down_tables = handler_table->key_down_tables;
            frame->key_up_tables = handler_table->key_up_tables;
            frame->key_callback = handler_table->key_callback;
            frame->char_callback = handler_table->char_callback;
        } else {
            frame->lbutton_down_callback = NULL;
            frame->lbutton_up_callback = 0;
            frame->rbutton_down_callback = 0;
            frame->rbutton_up_callback = 0;
            frame->mouse_move_callback = 0;
            frame->key_down_tables = NULL;
            frame->key_up_tables = NULL;
            frame->key_callback = NULL;
            frame->char_callback = NULL;
        }
    }

    g_inputHandlerTable = (uint32_t)handler_address;
    return previous_table;
}

/* 0x4089a0 */
uint32_t ObjUntyped::CMainFrame_SetKeyDownTables(uint32_t a2)
{
    void * main_frame = (void *)this;
    ((struct CMainFrame *)main_frame)->key_down_tables = (const struct KeyDispatchEntry *const *)(uintptr_t)a2;
    return a2;
}

/* 0x4089b0 */
uint32_t CMainFrame::CMainFrame_SetKeyUpTables(uint32_t key_up_tables)
{
    struct CMainFrame * frame = this;
    frame->key_up_tables = (const struct KeyDispatchEntry *const *)(uintptr_t)key_up_tables;
    return key_up_tables;
}

/* 0x4089c0 */
uint32_t CMainFrame::CMainFrame_SetCharCallback(uint32_t char_callback)
{
    struct CMainFrame * frame = this;
    frame->char_callback = (void (__fastcall *)(unsigned int,int))(char_callback);
    return 0;
}

/* 0x4089d0 */
uint32_t ObjUntyped::CMainFrame_SetKeyCallback(uint32_t key_callback)
{
    struct GameWnd * frame = (struct GameWnd *)this;
    frame->key_callback = (int (__fastcall *)(unsigned int,int))(key_callback);
    return 0;
}

/* 0x4089e0 */
void CMainFrame::CMainFrame_OnLButtonDown(uint32_t mouse_flags, int32_t cursor_x, int32_t cursor_y)
{
    struct CMainFrame * frame = this;

    if (g_game->input_delay <= 0) {
        CMainFrameMouseFn callback = frame->lbutton_down_callback;
        if (callback != NULL) {
            POINT cursor_point = { cursor_x, cursor_y };
            callback(mouse_flags, cursor_point);
        }
    }
}

/* 0x408a10 */
uint32_t ObjUntyped::CMainFrame_OnLButtonUp(uint32_t mouse_flags, uint32_t cursor_x, uint32_t cursor_y)
{
    int32_t frame = (int32_t)this;
    if (g_game->input_delay > 0)
        return 0;
    void (AM_FASTCALL *handler)(uint32_t, uint32_t, uint32_t, uint32_t) =
        *(void (AM_FASTCALL **)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)(frame + 0xd0);
    if (handler != NULL)
        handler(mouse_flags, cursor_x, cursor_x, cursor_y);
    return 0;
}

/* 0x408a40 */
uint32_t ObjUntyped::CMainFrame_OnRButtonDown(uint32_t mouse_flags, uint32_t cursor_x, uint32_t cursor_y)
{
    int32_t frame = (int32_t)this;
    uint32_t *game = (uint32_t *)g_gameAddress;
    int32_t input_delay = game[0x34 / sizeof(int32_t)];
    if (input_delay < 1) {
        void (AM_FASTCALL *handler)(uint32_t, uint32_t, uint32_t, uint32_t) =
            *(void (AM_FASTCALL **)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)(frame + 0xd4);
        if (handler != NULL) {
            handler(mouse_flags, cursor_x, cursor_x, cursor_y);
        }
    }
    return 0;
}

/* 0x408a70 */
uint32_t ObjUntyped::CMainFrame_OnRButtonUp(uint32_t mouse_flags, uint32_t cursor_x, uint32_t cursor_y)
{
    int32_t frame = (int32_t)this;
    if (g_game->input_delay > 0)
        return 0;
    void (AM_FASTCALL *handler)(uint32_t, uint32_t, uint32_t, uint32_t) =
        *(void (AM_FASTCALL **)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)(frame + 0xd8);
    if (handler != NULL)
        handler(mouse_flags, cursor_x, cursor_x, cursor_y);
    return 0;
}

/* 0x408aa0 */
uint32_t ObjUntyped::CMainFrame_OnMouseMove(uint32_t mouse_flags, uint32_t cursor_x, uint32_t cursor_y)
{
    int32_t frame_address = (int32_t)this;
    struct CMainFrame *frame = (struct CMainFrame *)(uintptr_t)frame_address;
    uint32_t (AM_FASTCALL *handler)(uint32_t, uint32_t, uint32_t, uint32_t) =
        (uint32_t (AM_FASTCALL *)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)frame->mouse_move_callback;
    if (handler != NULL) {
        return handler(mouse_flags, cursor_x, cursor_x, cursor_y);
    }
    return 0;
}

/* 0x408ac0 */
uint32_t CMainFrame::CMainFrame_DispatchWindowMessage(uint32_t message, uint32_t word_param, int32_t long_param)
{
    struct CMainFrame * frame = this;

    if (g_dispatchBlocked != 0) {
        return 1;
    }

    if (message <= WM_SYSKEYUP && message >= WM_SYSKEYDOWN) {
        return 1;
    }

    switch (message) {
    case 0x03:
    case 0x05:
        if (g_displayMode->fullscreen != 0) {
            return 0;
        }
        imp_GetClientRect(frame->hwnd, g_clientRect);
        *g_primaryRect = *g_clientRect;
        imp_ClientToScreen(frame->hwnd, (POINT *)&g_primaryRect->left);
        imp_ClientToScreen(frame->hwnd, (POINT *)&g_primaryRect->right);
        Map_RequestInitAndSyncViewport();
        return 0;

    case 0x1c:
        if (word_param != 0) {
            ((struct ObjUntyped *)(0))->Cursor_SetSystemVisibility();
            ((struct Game *)(g_game))->ClearFlags(1);
            if (g_game->network_role != 0) {
                Net_BroadcastGameFlags(0, 8);
            }
            if (g_game->restore_on_activate != 0) {
                Display_RestoreLostSurfaces(1);
            }
            return 0;
        }
        ((struct Game *)(g_game))->SetFlags(1);
        if (g_game->network_role != 0) {
            Net_BroadcastGameFlags(1, 8);
        }
        if (imp_IsIconic(frame->hwnd) != 0) {
            g_game->restore_on_activate = 1;
        }
        return 0;

    case 0x24:   {
        MINMAXINFO * track_limits;
        track_limits = (MINMAXINFO *)(uintptr_t)long_param;
        track_limits->ptMaxTrackSize.x = frame->window_width;
        track_limits->ptMaxTrackSize.y = frame->window_height;
        track_limits->ptMinTrackSize.x = frame->window_width / 2;
        track_limits->ptMinTrackSize.y = frame->window_height / 2;
        return 0;
    }

    case 0x104:
    case 0x105:
        return 1;

    case WM_SYSCOMMAND:
        switch (word_param - SC_SCREENSAVE) {
        case 0:
            return 1;
        case SC_MONITORPOWER - SC_SCREENSAVE:
            ((struct ObjUntyped *)(0))->Cursor_SetSystemVisibility();
            break;
        }
        goto	default_window_proc;

    case 0x211:
        ((struct Game *)(g_game))->SetFlags(2);
        Display_EnterGdi();
        imp_DrawMenuBar(frame->hwnd);
        return 0;

    case 0x212:
        ((struct Game *)(g_game))->ClearFlags(2);
        ((struct CMainFrame *)(g_mainFrame))->Display_LeaveGdi();
        return 0;

    case 0x30f:
        if (g_displayPalette != NULL && g_primarySurface != NULL) {
            if (IDirectDrawSurface_SetPalette(
                    g_primarySurface,
                    g_displayPalette) == DDERR_SURFACELOST) {
                IDirectDrawSurface_Restore(g_primarySurface);
                if (IDirectDrawSurface_SetPalette(
                        g_primarySurface,
                        g_displayPalette) == DDERR_SURFACELOST) {
                    g_surfaceRestorePending = 1;
                }
            }
        }
        return 1;

    case 0x311:
        if ((HWND)(uintptr_t)word_param == frame->hwnd) {
            return 0;
        }
        ((struct PalettePair *)(&frame->palette_objects))->Palette_SetCurrent();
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
        Net_DispatchReceivedPackets();
        return 1;

    case 0x468 - (WM_USER + 2):
        return 1;

    case 0x469 - (WM_USER + 2):
        if (g_game->network_role != 0) {
            g_game->entering_play = 0;
            ((struct ObjUntyped *)((int32_t)(uintptr_t)g_campaignsDirectory))->DriveManager_ChdirDotThenPath();
            ((struct ObjUntyped *)(g_campaignFilename))->Keywords_LoadInput();
            ((struct ObjUntyped *)(-1))->Screen_ChangeState();
            Surface_ClearPrimary();
            ((struct CMainFrame *)(frame))->Game_PreparePlay();
        }
        return 1;

    case 0x46a - (WM_USER + 2):
        if (g_game->network_role != 0) {
            ((struct ObjUntyped *)(0))->DriveManager_ChdirDotThenPath();
        }
        return 1;

    case 0x46b - (WM_USER + 2):
        Net_ReportQueueError();
        return 1;

    case 0x46c - (WM_USER + 2): {
        if (word_param == 0 || word_param == 0xffffffffU) {
            return 1;
        }
        if (((struct NetConnection *)(g_netConnection))->Net_FindArmyByPlayerId((int32_t)word_param) == 0xffffffffU) {
            return 1;
        }
        if (((struct Game *)(g_game))->GetState() == 3) {
            uint32_t player_slot;
            player_slot = Net_LookupRemotePlayerSlot(word_param);
            uint32_t slot_removed;
            g_netConnection->player_names[player_slot][0] = '\0';
            slot_removed = Net_RemoveAndCompactSlot((int32_t)word_param);
            ((struct ObjUntyped *)((int32_t)word_param))->Net_RemovePlayer();
            if (slot_removed != 0 && g_netConnection->is_host != 0) {
                ((struct ObjUntyped *)(1))->Net_BroadcastPlayerRoster();
                Lobby_RefreshFocusedHostScreen();
            } else {
                Lobby_RefreshFocusedClientScreen();
            }
            if ((uint32_t)g_netConnection->slot_count < 4U && g_netConnection->is_host != 0) {
                struct DirectPlaySessionDescriptor *desc;
                ((struct NetConnection *)(g_netConnection))->Net_RefreshSessionDescriptor();
                desc = g_netConnection->session_descriptor;
                if (desc != NULL) {
                    desc->session_flags &= ~0x21U;
                    ((struct NetConnection *)(g_netConnection))->Net_SetSessionDescriptor((uint32_t)(uintptr_t)desc, 0);
                }
            }
            return 1;
        }
        if (((struct Game *)(g_game))->GetSubstate() == 1) {
            int32_t event_id;
            if (((struct NetConnection *)(g_netConnection))->Net_FindArmyByPlayerId((int32_t)word_param) == 0) {
                event_id = (int32_t)((struct ObjUntyped *)((void *)g_greenNotPlayingEvent))->Event_RegisterControlName();
                if (event_id > 0) {
                    Event_Post(8, (uint32_t)event_id, 0, 0, 1);
                }
            }
            if (((struct NetConnection *)(g_netConnection))->Net_FindArmyByPlayerId((int32_t)word_param) == 2) {
                event_id = (int32_t)((struct ObjUntyped *)((void *)g_blueNotPlayingEvent))->Event_RegisterControlName();
                if (event_id > 0) {
                    Event_Post(8, (uint32_t)event_id, 0, 0, 1);
                }
            }
            if (((struct NetConnection *)(g_netConnection))->Net_FindArmyByPlayerId((int32_t)word_param) == 1) {
                event_id = (int32_t)((struct ObjUntyped *)((void *)g_tanNotPlayingEvent))->Event_RegisterControlName();
                if (event_id > 0) {
                    Event_Post(8, (uint32_t)event_id, 0, 0, 1);
                }
            }
            if (((struct NetConnection *)(g_netConnection))->Net_FindArmyByPlayerId((int32_t)word_param) == 3) {
                event_id = (int32_t)((struct ObjUntyped *)((void *)g_grayNotPlayingEvent))->Event_RegisterControlName();
                if (event_id > 0) {
                    Event_Post(8, (uint32_t)event_id, 0, 0, 1);
                }
            }
        }
        if (((struct NetConnection *)(g_netConnection))->Net_DisconnectPlayer((int32_t)word_param) != 0 &&
            ((struct Game *)(g_game))->GetSubstate() == 2 &&
            g_netConnection->is_host != 0) {
            Net_StartPlayWhenReady();
        }
        return 1;
    }

    case 0x46d - (WM_USER + 2): {
        g_netConnection->is_host = 1;
        g_game->network_role = 1;
        if (g_eventHostState == 1) {
            g_eventHostState = 2;
        }
        if (((struct Game *)(g_game))->GetState() == 3) {
            ((struct ObjUntyped *)(5))->Screen_ChangeState();
        }
        g_game->expected_rule_checksum = g_game->rule_checksum;
        if (((struct Game *)(g_game))->GetSubstate() == 1) {
            int32_t event_id;
            if (((struct ObjUntyped *)(0))->Net_GetArmySlotStatus() == 0) {
                event_id = (int32_t)((struct ObjUntyped *)((void *)g_greenNotPlayingEvent))->Event_RegisterControlName();
                if (event_id > 0) {
                    Event_Post(8, (uint32_t)event_id, 0, 0, 1);
                }
            }
            if (((struct ObjUntyped *)(1))->Net_GetArmySlotStatus() == 0) {
                event_id = (int32_t)((struct ObjUntyped *)((void *)g_tanNotPlayingEvent))->Event_RegisterControlName();
                if (event_id > 0) {
                    Event_Post(8, (uint32_t)event_id, 0, 0, 1);
                }
            }
            if (((struct ObjUntyped *)(2))->Net_GetArmySlotStatus() == 0) {
                event_id = (int32_t)((struct ObjUntyped *)((void *)g_blueNotPlayingEvent))->Event_RegisterControlName();
                if (event_id > 0) {
                    Event_Post(8, (uint32_t)event_id, 0, 0, 1);
                }
            }
            if (((struct ObjUntyped *)(3))->Net_GetArmySlotStatus() == 0) {
                event_id = (int32_t)((struct ObjUntyped *)((void *)g_grayNotPlayingEvent))->Event_RegisterControlName();
                if (event_id > 0) {
                    Event_Post(8, (uint32_t)event_id, 0, 0, 1);
                }
            }
        }
        if (((struct Game *)(g_game))->GetSubstate() == 2) {
            Net_StartPlayWhenReady();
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
            uint32_t unused_004;
            uint32_t (*unused_008)(void);
        };
        const struct StateHandlerEntry *state_handlers = (const struct StateHandlerEntry *)g_stateHandlers;
        Surface_ClearPrimary();
        state_handlers[Movie_GetSelectionArgument()].handler();
    }

default_window_proc:
    return ((struct ObjUntyped *)(frame))->lib_CWnd_WindowProc(message, word_param, (uint32_t)long_param);
}

/* 0x409290 */
uint32_t AM_STDCALL Display_RestoreLostSurfaces(uint32_t refresh_lobby)
{
    if (g_primarySurface == NULL)
        return 0;
    if (IDirectDrawSurface_IsLost(g_primarySurface) == DDERR_SURFACELOST &&
        IDirectDrawSurface_Restore(g_primarySurface) != DD_OK) {
        g_surfaceRestorePending = 1;
        return 0;
    }
    if (g_mapDrawSurface == NULL)
        return 0;
    if (IDirectDrawSurface_IsLost(g_mapDrawSurface) == DDERR_SURFACELOST &&
        IDirectDrawSurface_Restore(g_mapDrawSurface) != DD_OK) {
        g_surfaceRestorePending = 1;
        return 0;
    }
    Surface_ClearPrimary();
    Map_ReloadLostTileSurface();
    ObjectArchive_ReloadLostSurfaces();
    Screen_Invalidate();
    if (Palette_AttachPrimaryPalette() == 0)
        return 0;
    g_game->restore_on_activate = 0;
    g_viewportRedrawState = 1;
    g_surfaceRestorePending = 0;
    if (refresh_lobby != 0 && ((struct Game *)(g_game))->GetState() == 3) {
        if (g_game->network_role == 1)
            ((struct ObjUntyped *)(5))->Screen_ChangeState();
        if (g_game->network_role == 2)
            ((struct ObjUntyped *)(6))->Screen_ChangeState();
    }
    return 1;
}

/* 0x409390 */
void * ObjUntyped::Object_DeleteScalar(uint8_t destructor_flags)
{
    void * object_address = (void *)this;
    void * object = object_address;
    uint8_t delete_flags = destructor_flags;
    *(void **)object = g_objectVtableAddress;
    if (delete_flags & 0x1) {
        lib_operator_delete((uint32_t)object);
    }
    return object;
}

/* 0x4093b0 */
void __fastcall Object_SetVtable(void *object)
{
	*(void **)object = (void *)(g_objectVtable);
}

/* 0x4093c0 */
uint32_t AM_STDCALL CMainFrame_OnPaletteChanged(uint32_t focus_window)
{
    return ((struct ObjUntyped *)(focus_window))->lib_CFrameWnd_OnPaletteChanged(0);
}

/* 0x4093d0 */
uint32_t ObjUntyped::CMainFrame_OnClose(void)
{
    uint32_t frame_address = (uint32_t)this;
    uint32_t frame = frame_address;
    Audio_MuteActiveCategories();
    ((struct Game *)(g_game))->SetState(GAME_EXIT_PLAY_STATE);
    ((struct ObjUntyped *)(-1))->Screen_ChangeState();
    Net_ShutdownSession();
    Campaign_FreeRecords();
    if (*(int *)g_displayModeAddress != 0) {
        ((struct Game *)(g_game))->Nop1();
        ((struct CMainFrame *)(frame))->Display_ReleaseSurfaces();
        *(int *)g_displayModeAddress = 0;
        ((struct CMainFrame *)(frame))->Display_Init();
    }
    ((struct ObjUntyped *)((void *)frame))->lib_CFrameWnd_OnClose();
    return 0;
}

/* 0x409430 */
uint32_t Game_ToggleFixedTimestep(void)
{
    g_fixedTimestep ^= 1;
    return 0;
}

/* 0x409440 */
uint32_t AM_STDCALL CMainFrame_UpdateFixedTimestepCheck(void *cmdui)
{
    struct Fn409440Vtable {
        void *slot_0;
        uint32_t (*slot_1)(void *, int32_t);
    } *vtable;
    int32_t value;

    value = (int32_t)(int8_t)g_fixedTimestep;
    vtable = *(struct Fn409440Vtable **)cmdui;
    return (((struct ObjUntyped *)(cmdui))->*am_pmf_at((const void *)(vtable->slot_1), (uint32_t (ObjUntyped::**)(int32_t))0))(value);
}

/* 0x409460 */
uint32_t Display_ToggleKeepWindowed(void)
{
    g_keepWindowed ^= 1;
    return 0;
}

/* 0x409470 */
uint32_t AM_STDCALL CMainFrame_UpdateKeepWindowedCheck(void *cmdui)
{
    struct CCmdUI * ui = (struct CCmdUI *)cmdui;
    (((struct CCmdUI *)(ui))->*(ui->vtbl->SetCheck))((int32_t)g_keepWindowed);
    return 0;
}

/* 0x409490 */
uint32_t Map_SelectDebugModeOne(void)
{

    return ((struct ObjUntyped *)(1))->Map_SetDebugModeAndEnableCellSearch();
}

/* 0x4094a0 */
uint32_t AM_STDCALL CMainFrame_OnUpdateUntrafficable(void *cmdui)
{
    struct CCmdUI *ui = (struct CCmdUI *)(cmdui);
    (ui->*ui->vtbl->Enable)(1);
    return 0;
}

/* 0x4094b0 */
void CMainFrame::Game_PreparePlay(void)
{
    struct CMainFrame * frame = this;
    g_playSetupStarted = 1;
    if (g_keepWindowed == 0)
        ((struct CMainFrame *)(frame))->CMainFrame_EnterFullscreen();
    Armies_ResetOrders();
    MapAI_ResetState();
    g_playSetupFlag = 1;
    if (g_game->network_role == 0 && Mission_IsFirstEntry() == 0 && g_game->mission_selected == 0) {
        ((struct ObjUntyped *)((uint32_t)g_objectArchiveDirectory))->Palette_LoadFinal();
        ((struct Game *)(g_game))->SetState(GAME_PLAY_STATE);
    } else {
        ((struct Game *)(g_game))->SetState(GAME_INIT_PLAY_STATE);
    }
}

/* 0x409520 */
int32_t Dialog_RunLobbySetupLoop(void)
{
    struct NetworkRoleDialog dialog;
    int32_t dialog_done;
    int32_t modal_result;
    int32_t selector_result;

    Dialog108_Create(&dialog);
    dialog_done = 0;
    ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
    ((struct ObjUntyped *)(1))->Cursor_SetSystemVisibility();

    do {
        modal_result = (((struct ObjUntyped *)(&dialog))->*am_pmf_at((const void *)(lib_CDialog_DoModal), (int32_t (ObjUntyped::**)(void))0))();
        selector_result = modal_result;
        if (modal_result == 0x3f9) {
            selector_result = ((struct ObjUntyped *)((int32_t)(uintptr_t)&dialog))->NetworkRoleDialog_RunSessionDialog();
            if (selector_result == 0x3f8 || selector_result == 0x6c)
                continue;
        }
        dialog_done = 1;
        break;
    } while (dialog_done == 0);

    dialog_done = -1;
    Dialog108_Destroy(&dialog);
    return selector_result;
}

/* 0x4095c0 */
uint32_t ObjUntyped::Dialog_DestroyLobbySetup(void)
{
    void * dialog = (void *)this;
    return ((struct ObjUntyped *)(dialog))->lib_CDialog_Destruct();
}

/* 0x4095d0 */
int32_t ObjUntyped::Dialog_RunConnectionLoop(void)
{
    uint32_t unused_ecx = (uint32_t)this;
    struct Dialog129 dlg;
    int32_t modal_result;
    int32_t dialog_done = 0;

    (void)unused_ecx;
    ConnectionDlg_Create(&dlg);
    ((struct ObjUntyped *)(0))->Cursor_SetSoftwareMode();
    ((struct ObjUntyped *)(1))->Cursor_SetSystemVisibility();
    do {
        modal_result = (((struct ObjUntyped *)(&dlg))->*am_pmf_at((const void *)(lib_CDialog_DoModal), (int32_t (ObjUntyped::**)(void))0))();
        if (modal_result == 0x3f9) {
            modal_result = Dialog_RunLobbySetupLoop();
            if (modal_result != 0x3f8)
                dialog_done = 1;
        } else {
            dialog_done = 1;
        }
    } while (!dialog_done);
    ConnectionDlg_Destroy(&dlg);
    return modal_result;
}
