#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/051_misc_427960.h"

/* 0x427960 */
uint32_t ObjUntyped::DDraw_PageLockOffscreenSurface(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x427960);
    uint32_t *ecx = (uint32_t *)arg_1;
    uint32_t v1;
    uint32_t v2;

    if (*ecx == 0) {
        v1 = ((uint32_t(__stdcall *)(uint32_t, uint32_t))(*(uint32_t **)g_ddrawSurface2 + 0x25))(g_ddrawSurface2, 0);
        if (v1 == 0x887601c2) {
            v2 = ((uint32_t(__stdcall *)(uint32_t))(*(uint32_t **)g_4e2e4c + 0x1b))(g_4e2e4c);
            if (v2 != 0) {
                DirectDraw_ShowError(s_4b4210, v1);
                return v2;
            }
        }
        if (v1 != 0) {
            DirectDraw_ShowError(s_4b41e8, v1);
            return v1;
        }
    }
    return 1;
}

/* 0x4279c0 */
uint32_t Display::Display_Flip(void)
{
    struct Display * self = this;
    AM_TRACE(0x4279c0);
    struct CMainFrame *main_wnd = g_main_wnd;
    if (main_wnd->flipped_to_gdi != 0)
        return (uint32_t)(uintptr_t)main_wnd;

    if (self->fullscreen == 0) {
        HRESULT result = IDirectDrawSurface_Blt(g_primarySurface, g_4e2dd8_rect,
                                               g_backSurface, g_4e2e18_rect,
                                               DDBLT_WAIT, NULL);
        if (result != DD_OK)
            DirectDraw_ShowError(s_4b4258, result);

        IDirectDrawSurface2 *surface = (IDirectDrawSurface2 *)(uintptr_t)g_ddrawSurface2;
        result = IDirectDrawSurface2_PageUnlock(surface, 0);
        if (result != DD_OK)
            return DirectDraw_ShowError(s_4b4230, result);
        return result;
    }

    HRESULT result = IDirectDrawSurface_Flip(g_primarySurface, NULL, 0);
    if (result == DD_OK)
        return result;

    BOOL (WINAPI *peek_message)(LPMSG,HWND,UINT,UINT,UINT) = (BOOL (WINAPI *)(LPMSG,HWND,UINT,UINT,UINT))(uintptr_t)imp_PeekMessageA;
    do {
        if (result == DDERR_SURFACELOST) {
            result = IDirectDrawSurface_Restore(g_primarySurface);
            if (result != DD_OK)
                return result;
        } else {
            MSG msg;
            if (peek_message(&msg, NULL, 0, 0, PM_NOREMOVE) &&
                ((struct ObjUntyped *)(g_app))->lib_CWinThread_PumpMessage() == 0) {
                imp_PostQuitMessage((int)msg.wParam);
                return 0;
            }
        }
        result = IDirectDrawSurface_Flip(g_primarySurface, NULL, 0);
    } while (result != DD_OK);

    return result;
}
