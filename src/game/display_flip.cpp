#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x427960 */
uint32_t ObjUntyped::Display_PageLockBackSurface(void)
{
    void * display_mode = (void *)this;
    uint32_t *fullscreen_ptr = (uint32_t *)display_mode;
    uint32_t lock_result;
    uint32_t restore_result;

    if (*fullscreen_ptr == 0) {
        lock_result = ((uint32_t(__stdcall *)(uint32_t, uint32_t))(*(uint32_t **)g_backSurfaceTwo + 0x25))(g_backSurfaceTwo, 0);
        if (lock_result == 0x887601c2) {
            restore_result = ((uint32_t(__stdcall *)(uint32_t))(*(uint32_t **)g_backSurfaceAddress + 0x1b))(g_backSurfaceAddress);
            if (restore_result != 0) {
                DirectDraw_ShowError(g_restoreBackSurfaceError, lock_result);
                return restore_result;
            }
        }
        if (lock_result != 0) {
            DirectDraw_ShowError(g_pageLockError, lock_result);
            return lock_result;
        }
    }
    return 1;
}

/* 0x4279c0 */
uint32_t DisplayMode::Display_PresentBackSurface(void)
{
    struct DisplayMode * display_mode = this;
    struct CMainFrame *main_wnd = g_mainFrame;
    if (main_wnd->gdi_active != 0)
        return (uint32_t)(uintptr_t)main_wnd;

    if (display_mode->fullscreen == 0) {
        HRESULT present_result = IDirectDrawSurface_Blt(g_primarySurface, g_primaryRect,
                                               g_backSurface, g_backSurfaceRect,
                                               DDBLT_WAIT, NULL);
        if (present_result != DD_OK)
            DirectDraw_ShowError(g_blitBackSurfaceError, present_result);

        IDirectDrawSurface2 *back_surface_two = (IDirectDrawSurface2 *)(uintptr_t)g_backSurfaceTwo;
        present_result = IDirectDrawSurface2_PageUnlock(back_surface_two, 0);
        if (present_result != DD_OK)
            return DirectDraw_ShowError(g_pageUnlockError, present_result);
        return present_result;
    }

    HRESULT present_result = IDirectDrawSurface_Flip(g_primarySurface, NULL, 0);
    if (present_result == DD_OK)
        return present_result;

    BOOL (WINAPI *peek_message)(LPMSG,HWND,UINT,UINT,UINT) = (BOOL (WINAPI *)(LPMSG,HWND,UINT,UINT,UINT))(uintptr_t)imp_PeekMessageA;
    do {
        if (present_result == DDERR_SURFACELOST) {
            present_result = IDirectDrawSurface_Restore(g_primarySurface);
            if (present_result != DD_OK)
                return present_result;
        } else {
            MSG message;
            if (peek_message(&message, NULL, 0, 0, PM_NOREMOVE) &&
                ((struct ObjUntyped *)(g_app))->lib_CWinThread_PumpMessage() == 0) {
                imp_PostQuitMessage((int)message.wParam);
                return 0;
            }
        }
        present_result = IDirectDrawSurface_Flip(g_primarySurface, NULL, 0);
    } while (present_result != DD_OK);

    return present_result;
}
