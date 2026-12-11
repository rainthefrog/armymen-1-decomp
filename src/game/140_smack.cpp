#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/140_smack.h"

#define SMACK_OPEN_FLAGS_CLEAR 0xfe040
#define SMACK_OPEN_FLAGS_SET   0x1fe440

/* 0x46bbd0 */
uint32_t SmackMovie::SmackVideo_ConstructAndOpen(char *path, uint32_t width, uint32_t height, uint32_t flag)
{
    struct SmackMovie * self = this;
    struct Smack *smack;

    AM_TRACE(0x46bbd0);

    self->open_flags = flag;
    self->requested_width = width;
    self->vtable = g_vtbl_4a1adc;
    self->timer_running = 0;
    self->playing = 0;
    self->rect_from_args = 0;
    self->timer_callback_set = 0;
    self->field_0x0ac = 0;
    self->field_0x0b0 = 0;
    self->field_0x0b4 = 0;
    self->field_0x0b8 = 0;
    self->requested_height = height;
    self->timer_event_id = 0;
    self->movie_handle = NULL;
    self->field_0x020 = 0;
    strcpy(self->path, path);

    if (self->requested_width != -1)
        self->rect_from_args = 1;

    if (g_6a99a8 == 0) {
        g_6a69a4 = Audio_GetGlobalPtr4e3af4_4104d0();
        if (g_6a69a4 != 0) {
            imp_SmackSoundUseDirectSound(g_6a69a4);
            g_6a99a8 = 1;
        }
    }

    self->field_0x0ac = 0;
    self->field_0x0b0 = 0;
    smack = imp_SmackOpen(path,
                          self->open_flags != 0 ? SMACK_OPEN_FLAGS_SET : SMACK_OPEN_FLAGS_CLEAR,
                          -1);
    self->movie_handle = smack;
    if (smack != NULL) {
        if (self->rect_from_args != 0) {
            self->field_0x0b4 = self->requested_width - 1;
            self->field_0x0b8 = self->requested_height - 1;
        } else {
            self->field_0x0b4 = smack->width;
            self->field_0x0b8 = smack->height;
        }
    }

    self->dd_surface = (IDirectDrawSurface *)(uintptr_t)Orig_DDraw_CreateColorKeyedSurface640x480();
    self->surface_type = imp_SmackDDSurfaceType(self->dd_surface);
    Palette6a65a0_LoadSystemEntriesAndSetFlags();
    return (uint32_t)(uintptr_t)self;
}

/* 0x46bd30 */
uint32_t SmackMovie::Timer_StopEvent(void)
{
    struct SmackMovie * self = this;
    uint32_t smack_handle;
    IDirectDrawSurface *surface;

    AM_TRACE(0x46bd30);

    smack_handle = (uint32_t)(uintptr_t)self->movie_handle;
    self->vtable = g_vtbl_4a1adc;
    if (smack_handle != 0 && self->timer_running != 0) {
        if (self->timer_event_id != 0)
            imp_timeKillEvent(self->timer_event_id);

        surface = self->dd_surface;
        self->timer_event_id = 0;
        self->timer_running = 0;
        IDirectDrawSurface_Release(surface);
        self->dd_surface = NULL;
        return imp_SmackClose((void *)(uintptr_t)smack_handle);
    }

    return 0;
}

/* 0x46bd80 */
uint32_t Palette6a65a0_LoadSystemEntriesAndSetFlags(void)
{
    AM_TRACE(0x46bd80);
    struct GameWnd *wnd = g_main_wnd;
    HWND hWnd = (HWND)(uintptr_t)wnd->hwnd;
    HDC hdc = imp_GetDC(hWnd);
    imp_GetSystemPaletteEntries(hdc, 0, 0x100, (struct tagPALETTEENTRY *)(a_6a65a0));
    {
        uint8_t *p = (uint8_t *)a_6a65a3;
        while ((uintptr_t)p < (uintptr_t)a_6a65cb) {
            *p = 0;
            p += 4;
        }
    }
    {
        uint8_t *p = (uint8_t *)a_6a65cb;
        while ((uintptr_t)p < (uintptr_t)a_6a697b) {
            *p = 4;
            p += 4;
        }
    }
    {
        uint8_t *p = (uint8_t *)a_6a697b;
        while ((uintptr_t)p < (uintptr_t)a_6a69a3) {
            *p = 0;
            p += 4;
        }
    }
    imp_ReleaseDC(hWnd, hdc);
    return 0;
}

/* 0x46bdf0 */
uint32_t SmackMovie::Timer_StartEvent(uint32_t unused)
{
    struct SmackMovie * self = this;
    uint32_t timer_id;
    struct SmackMovie *old_obj;

    AM_TRACE(0x46bdf0);
    if (g_6a99a8 == 0)
        return 0;

    if (self->movie_handle != 0 && self->playing == 0) {
        self->playing = 1;
#ifdef _MSC_VER
        (g_obj_6a69a0->*g_obj_6a69a0->vtable->slot_0x00)();
#else
        g_obj_6a69a0->vtable->slot_0x00(g_obj_6a69a0);
#endif
        timer_id = imp_timeSetEvent(0x32, 0xa,
                                    (LPTIMECALLBACK)(void *)TimeSetEventCallback_46c200,
                                    0, 1);
        self->timer_event_id = timer_id;
        if (timer_id != 0) {
            self->timer_running = 1;
            ((struct ObjUntyped *)(0))->Cursor_SetVisible();
            ((struct ObjUntyped *)(0))->SetSubState_420610();
            return 1;
        }

        old_obj = g_obj_6a69a0;
        if (old_obj != NULL) {
            ((struct SmackMovie *)(old_obj))->Timer_StopEvent();
            lib_operator_delete((uint32_t)(uintptr_t)old_obj);
        }
        g_obj_6a69a0 = NULL;
        imp_PostMessageA(g_main_wnd->hwnd, 0x402, 0, 0);
    }

    return 0;
}

/* 0x46beb0 */
void SmackMovie::SmackVideo_SetVolume(uint32_t volume)
{
    struct SmackMovie * self = this;
    AM_TRACE(0x46beb0);

    if (g_6a99a8 != 0) {
        imp_SmackVolumePan(self->movie_handle, 0x2000, volume, 0x7ff6);
        imp_SmackVolumePan(self->movie_handle, 0x4000, volume, 0x7ff6);
        imp_SmackVolumePan(self->movie_handle, 0x8000, volume, 0x7ff6);
        imp_SmackVolumePan(self->movie_handle, 0x10000, volume, 0x7ff6);
        imp_SmackVolumePan(self->movie_handle, 0x20000, volume, 0x7ff6);
        imp_SmackVolumePan(self->movie_handle, 0x40000, volume, 0x7ff6);
        imp_SmackVolumePan(self->movie_handle, 0x80000, volume, 0x7ff6);
    }
}

/* 0x46bf50 */
uint32_t SmackMovie::Smack_ApplyPaletteToSurface(struct Obj46bf50Source *arg_2)
{
    struct SmackMovie * arg_1 = this;
    AM_TRACE(0x46bf50);

    const uint8_t *src = arg_1->movie_handle->frame_bytes;
    uint8_t *dst = (uint8_t *)a_6a65c9;
    uint8_t *end = (uint8_t *)a_6a6979;

    do {
        dst[-1] = src[0];
        dst[0] = src[1];
        dst[1] = src[2];
        src += 3;
        dst += 4;
    } while (dst < end);

    struct Obj46bf50Resource *resource = NULL;
#ifdef _MSC_VER
    arg_2->vtable->slot_0x50(arg_2, &resource);
    if (resource != NULL) {
        resource->vtable->slot_0x18(resource, 0, 0, 0x100, a_6a65a0);
        resource->vtable->slot_0x08(resource);
    }
#else
    arg_2->vtable->slot_0x50(arg_2, &resource);
    if (resource != NULL) {
        resource->vtable->slot_0x18(resource, 0, 0, 0x100, a_6a65a0);
        resource->vtable->slot_0x08(resource);
    }
#endif

    return 0;
}

/* 0x46bfc0 */
uint32_t SmackMovie::Smack_WaitAndStep(void)
{
    struct SmackMovie * self = this;
    AM_TRACE(0x46bfc0);

    if (self->playing != 0) {
        if (imp_SmackWait(self->movie_handle) == 0) {
            ((struct SmackMovie *)(self))->Smack_ProcessFrame((uint32_t)(uintptr_t)g_primarySurface);
        }
    }
    return 1;
}

/* 0x46bff0 */
void SmackMovie::Smack_ProcessFrame(uint32_t dst_surface)
{
    struct SmackMovie * self = this;
    AM_TRACE(0x46bff0);
    DDSURFACEDESC ddsd;
    HWND main_hwnd;
    IDirectDrawSurface *surface = (IDirectDrawSurface *)(uintptr_t)dst_surface;

    main_hwnd = (HWND)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)g_main_wnd))->CMainFrame_GetWindowHandle();
    if (imp_GetFocus() != main_hwnd)
        return;

    if (self->movie_handle->field_0x068 != 0 && self->surface_type == 0) {
        ((struct SmackMovie *)(self))->Smack_ApplyPaletteToSurface((struct Obj46bf50Source *)(surface));
        if (IDirectDrawSurface_Lock(self->dd_surface, NULL, &ddsd, DDLOCK_WAIT, NULL)
                == DDERR_SURFACELOST) {
            if (IDirectDrawSurface_Restore(self->dd_surface) != 0)
                return;
            IDirectDrawSurface_SetPalette(self->dd_surface, g_4e2db4_ddpalette);
            ((struct SmackMovie *)(self))->Smack_ApplyPaletteToSurface((struct Obj46bf50Source *)(surface));
        }
    }

    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = sizeof(ddsd);
    if (IDirectDrawSurface_Lock(self->dd_surface, NULL, &ddsd, DDLOCK_WAIT, NULL)
            == DDERR_SURFACELOST) {
        if (IDirectDrawSurface_Restore(self->dd_surface) != 0)
            return;
    }

    imp_SmackToBuffer(self->movie_handle, 0, 0, ddsd.lPitch, self->movie_handle->height,
                      ddsd.lpSurface, self->surface_type);
    imp_SmackDoFrame(self->movie_handle);
    IDirectDrawSurface_Unlock(self->dd_surface, NULL);
    ((struct SmackMovie *)(self))->Smack_BlitFrameCentered(surface);

    if (self->movie_handle->frame_index == self->movie_handle->last_frame - 1) {
        self->playing = 0;
        wrap_PostMessageA_46c220();
    } else {
        imp_SmackNextFrame(self->movie_handle);
    }
}

/* 0x46c130 */
void SmackMovie::Smack_BlitFrameCentered(struct IDirectDrawSurface *dst_surface)
{
    struct SmackMovie * self = this;
    struct Smack *smack;
    uint32_t left;
    uint32_t top;
    RECT dst;
    RECT src;

    AM_TRACE(0x46c130);

    smack = self->movie_handle;
    if (dst_surface == g_primarySurface) {
        left = (((uint32_t)g_4e2dd8_rect->right - (uint32_t)g_4e2dd8_rect->left -
                 smack->width) >> 1) + (uint32_t)g_4e2dd8_rect->left;
        top = (((uint32_t)g_4e2dd8_rect->bottom - (uint32_t)g_4e2dd8_rect->top -
                smack->height) >> 1) + (uint32_t)g_4e2dd8_rect->top;
    } else {
        left = ((uint32_t)g_4e2dd8_rect->right - (uint32_t)g_4e2dd8_rect->left -
                smack->width) >> 1;
        top = ((uint32_t)g_4e2dd8_rect->bottom - (uint32_t)g_4e2dd8_rect->top -
               smack->height) >> 1;
    }

    dst.left = (LONG)left;
    dst.top = (LONG)top;
    dst.right = (LONG)(left + smack->width);
    dst.bottom = (LONG)(top + smack->height);

    src.left = 0;
    src.top = 0;
    src.right = (LONG)smack->width;
    src.bottom = (LONG)smack->height;

    IDirectDrawSurface_Blt(dst_surface, &dst, self->dd_surface, &src,
                           DDBLT_WAIT | DDBLT_ASYNC, NULL);
}

/* 0x46c200 */
uint32_t AM_STDCALL TimeSetEventCallback_46c200(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5)
{
    AM_TRACE(0x46c200);
    uint32_t *ptr = (uint32_t *)g_6a69a0;
    if (ptr) {
        ptr[0x14 / 4] = 1;
    }
    return 0x14;
}

/* 0x46c220 */
uint32_t wrap_PostMessageA_46c220(void)
{
    AM_TRACE(0x46c220);
    return (uint32_t)imp_PostMessageA(g_main_wnd->hwnd, 0x400, 0, 0);
}

/* 0x46c240 */
uint32_t ObjUntyped::SetG6a69a0FromEcx_46c240(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x46c240);
    g_6a69a0 = arg_1;
    return 0;
}

/* 0x46c250 */
uint32_t Obj6a69a0_CallVtableSlot0AndClearField5_46c250(void)
{
    uint32_t result = 0;

    AM_TRACE(0x46c250);
    if (g_obj_6a69a0 != NULL) {
#ifdef _MSC_VER
        result = (g_obj_6a69a0->*g_obj_6a69a0->vtable->slot_0x00)();
#else
        result = g_obj_6a69a0->vtable->slot_0x00(g_obj_6a69a0);
#endif
        g_obj_6a69a0->timer_callback_set = 0;
    }
    return result;
}

/* 0x46c270 */
uint32_t Obj6a69a0_ClearFieldAndPostMessage(void)
{
    AM_TRACE(0x46c270);
    uint32_t *ptr = (uint32_t *)g_6a69a0;
    if (ptr != 0) {
        ptr[3] = 0;
        wrap_PostMessageA_46c220();
        g_6a69a0 = 0;
    }
    return 0;
}

/* 0x46c290 */
uint32_t ClearG6a69a0_46c290(void)
{
    AM_TRACE(0x46c290);
    if (g_6a69a0 != 0) {
        g_6a69a0 = 0;
    }
    return 0;
}

/* 0x46c2b0 */
uint32_t DDraw_CreateColorKeyedSurface640x480(void)
{
    AM_TRACE(0x46c2b0);
    return (uint32_t)DDraw_CreateColorKeyedSurface(640, 480, 0x40, 0);
}
