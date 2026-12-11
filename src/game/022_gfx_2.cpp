#include <windows.h>
#include <ddraw.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"
#include "army.h"

#include "hybrid/022_gfx_2.h"

/* 0x413800 */
uint32_t Text_CreateFontsAndInitGlyphTables(void)
{
    AM_TRACE(0x413800);
    {
        HDC hdc;

        hdc = imp_GetDC((HWND)0);
        g_4e9f68 = 0;
        g_4e9f40 = 0;
        g_4e9f6c = 0xffffff;
        g_textColor = 0xff0000;
        g_fontHandles = Gfx_CreateFontFromStyleBits((char *)s_4b28a8, 14, 0);
        g_4e9f4c = Gfx_CreateFontFromStyleBits((char *)s_4b28a8, 18, 0);
        g_4e9f50 = Gfx_CreateFontFromStyleBits((char *)s_4b28a8, 20, 0);
        g_4e9f58 = Gfx_CreateFontFromStyleBits((char *)s_4b289c, 14, 0);
        g_4e9f5c = Gfx_CreateFontFromStyleBits((char *)s_4b289c, 20, 0);
        g_4e9f60 = Gfx_CreateFontFromStyleBits((char *)s_4b289c, 36, 0);
        g_4e9f54 = Gfx_CreateFontFromStyleBits((char *)s_4b289c, (int32_t)-10, 0);
        imp_ReleaseDC((HWND)0, hdc);
        Text_InitGlyphTables();
        return 0;
    }
}

/* 0x4138e0 */
uint32_t Shutdown_FreePtrArrayAndDeleteGdiTable4e9f48(void)
{
    AM_TRACE(0x4138e0);
    uint32_t result = 0;
    uint32_t *entry = &g_fontHandles;
    uint32_t *end = &g_4e9f68;

    PtrArray6975e0_FreeAllAndReset();
    while (entry < end) {
        result = (uint32_t)((struct ObjUntyped *)((void *)(uintptr_t)*entry))->Gdi_DeleteObjectIfNonNull();
        ++entry;
    }
    return result;
}

/* 0x413900 */
uint32_t AM_FASTCALL Surface_RestoreAndGetDC_413900(void *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x413900);
    IDirectDrawSurface *surface = (struct IDirectDrawSurface *)(arg_1);

    if (surface == NULL || IDirectDrawSurface_Restore(surface) != DD_OK)
        return 1;

    return IDirectDrawSurface_GetDC(surface, (HDC *)(uintptr_t)arg_2) != DD_OK;
}

/* 0x413930 */
uint32_t AM_FASTCALL fn_413930(void *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x413930);
    IDirectDrawSurface *surface = (struct IDirectDrawSurface *)(arg_1);
    return (uint32_t)IDirectDrawSurface_ReleaseDC(surface, (HDC)(uintptr_t)arg_2);
}

/* 0x413940 */
uint32_t AM_FASTCALL Gfx_TextOut(void *arg_1, int32_t arg_2, int32_t arg_3, char *arg_4, int32_t arg_5)
{
    AM_TRACE(0x413940);
    if (arg_5 != 0) {
        imp_SetTextColor(arg_1, g_textColor);
        imp_SetBkColor(arg_1, g_4e9f6c);
        imp_SetBkMode(arg_1, g_4b2878);
        imp_TextOutA(arg_1, arg_2, arg_3, arg_4, arg_5);
    }
    return 0;
}

/* 0x4139a0 */
uint32_t AM_FASTCALL wrap_SelectObject(void *arg_1, int32_t arg_2)
{
    AM_TRACE(0x4139a0);
    return (uint32_t)imp_SelectObject(arg_1, (void *)(*(int32_t *)((char *)a_4e9f48 + arg_2 * 4)));
}

/* 0x4139b0 */
void AM_FASTCALL Gfx_GetTextExtent(struct HDC__ *hdc, const char *text, struct tagSIZE *size)
{
    AM_TRACE(0x4139b0);
    int len = (int)strlen(text);
    if (len == 0) {
        size->cx = 0;
        size->cy = 0;
        return;
    }
    imp_GetTextExtentPoint32A(hdc, text, len, size);
}

/* 0x4139f0 */
uint32_t AM_FASTCALL Gdi_SetTextCharExtraThenMapMode(void *arg_1, int32_t arg_2, int32_t arg_3)
{
    AM_TRACE(0x4139f0);
    int32_t result = imp_SetTextCharacterExtra(arg_1, arg_3);
    if (result != 0x80000000) {
        imp_SetMapMode(arg_1, arg_2);
    }
    return 0;
}

/* 0x413a20 */
void ObjUntyped::Set_g_4b2878_ToTwoMinusEcxNonzero_413a20(void)
{
    int32_t x = (int32_t)this;
    AM_TRACE(0x413a20);
    g_4b2878 = x ? 1 : 2;
}

/* 0x413a30 */
uint32_t AM_FASTCALL Gfx_DrawText(void *surface, uint32_t x, int32_t y, char *text, int32_t font, void *size)
{
    AM_TRACE(0x413a30);
    uint32_t result = 1;
    int len = (int)strlen(text);
    uint32_t colours[16] = {
        0xff0000, 0x00ff00, 0x0000ff, 0xffff00, 0x00ffff, 0xff00ff, 0x000000, 0xffffff,
        0x800000, 0x008000, 0x000080, 0xff0080, 0x00ff80, 0x0080ff, 0xff8000, 0x80ff00
    };
    struct tagSIZE *extent = (struct tagSIZE *)size;
    IDirectDrawSurface *dds = (IDirectDrawSurface *)surface;
    HGDIOBJ handle;
    HDC hdc;

    if (len == 0) {
        if (extent != NULL) {
            extent->cx = 0;
            extent->cy = 0;
        }
        return 0;
    }
    if (text[0] == '#') {
        if (len < 2)
            return 0;
        SetTextColours_413e00(colours[(signed char)text[1] - 'a'], g_4e9f6c);
        text += 2;
        len -= 2;
    }
    handle = g_4e9f48_fonts[font];
    if (IDirectDrawSurface_GetDC(dds, &hdc) == 0) {
        imp_SelectObject(hdc, handle);
        imp_SetTextColor(hdc, g_textColor);
        imp_SetBkColor(hdc, g_4e9f6c);
        imp_SetBkMode(hdc, g_4b2878);
        imp_TextOutA(hdc, x, y, text, len);
        if (extent != NULL)
            Gfx_GetTextExtent((struct HDC__ *)(hdc), text, extent);
        if (IDirectDrawSurface_ReleaseDC(dds, hdc) == 0)
            result = 0;
    }
    return result;
}

/* 0x413be0 */
int32_t AM_FASTCALL Gfx_TextWidth(const char *text, int32_t font)
{
    AM_TRACE(0x413be0);
    if (strlen(text) == 0)
        return 0;
    IDirectDrawSurface *surf = g_primarySurface;
    HGDIOBJ f = g_4e9f48_fonts[font];
    HDC hdc;
    SIZE size;
    IDirectDrawSurface_GetDC(surf, &hdc);
    imp_SelectObject(hdc, f);
    Gfx_GetTextExtent((struct HDC__ *)(hdc), (char *)text, &size);
    IDirectDrawSurface_ReleaseDC(surf, hdc);
    return size.cx;
}

/* 0x413c50 */
int32_t AM_FASTCALL Gfx_MeasureText(const char *text, int16_t *out, int32_t font)
{
    AM_TRACE(0x413c50);
    if (strlen(text) == 0)
        return 0;
    IDirectDrawSurface *surf = g_primarySurface;
    HGDIOBJ f = g_4e9f48_fonts[font];
    HDC hdc;
    SIZE size;
    if (IDirectDrawSurface_GetDC(surf, &hdc) != DD_OK)
        return 1;
    imp_SelectObject(hdc, f);
    Gfx_GetTextExtent((struct HDC__ *)(hdc), (char *)text, &size);
    if (IDirectDrawSurface_ReleaseDC(surf, hdc) != DD_OK)
        return 1;
    out[2] = (int16_t)size.cx;
    out[3] = (int16_t)size.cy;
    return 0;
}

/* 0x413cf0 */
uint32_t AM_FASTCALL Gfx_SelectFontOnSurfaceDC_413cf0(void *arg_1, int32_t arg_2)
{
    void **methods;
    HGDIOBJ font;
    HDC dc;
    uint32_t result;

    AM_TRACE(0x413cf0);
    font = g_4e9f48_fonts[arg_2];
    methods = *(void ***)arg_1;
    result = ((uint32_t (AM_STDCALL *)(void *))methods[0x6c / 4])(arg_1);
    if (result == 0) {
        result = ((uint32_t (AM_STDCALL *)(void *, HDC *))methods[0x44 / 4])(arg_1, &dc);
        if (result == 0) {
            imp_SelectObject(dc, font);
            result = ((uint32_t (AM_STDCALL *)(void *, HDC))methods[0x68 / 4])(arg_1, dc);
        }
    }
    return result;
}

/* 0x413d30 */
uint32_t AM_FASTCALL Gfx_CreateFontFromStyleBits(char *face_name, int32_t height, uint32_t flags)
{
    AM_TRACE(0x413d30);
    uint32_t style = flags & 0xffff;
    return (uint32_t)(uintptr_t)imp_CreateFontA(
        height,
        0,
        0,
        0,
        0x190,
        style & 1,
        (style >> 1) & 1,
        (style >> 2) & 1,
        0,
        0,
        0,
        1,
        2,
        (LPCSTR)face_name
    );
}

/* 0x413d70 */
int32_t ObjUntyped::Gdi_DeleteObjectIfNonNull(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x413d70);
    if (arg_1 != NULL) {
        return (int32_t)imp_DeleteObject(arg_1);
    }
    return 1;
}

/* 0x413d90 */
uint32_t AM_FASTCALL Gfx_GetTextExtentViaSurfaceDC(void *arg_1, char *arg_2, void *arg_3)
{
    AM_TRACE(0x413d90);
    IDirectDrawSurface *surface = (struct IDirectDrawSurface *)(arg_1);
    SIZE *extent = (struct tagSIZE *)(arg_3);
    const char *end = arg_2;
    HRESULT result;

    while (*end != '\0')
        ++end;

    if (end == arg_2) {
        extent->cx = 0;
        extent->cy = 0;
        return (uint32_t)(uintptr_t)extent;
    }

    result = IDirectDrawSurface_Restore(surface);
    if (result != DD_OK)
        return (uint32_t)result;

    HDC dc = (HDC)arg_1;
    result = IDirectDrawSurface_GetDC(surface, &dc);
    if (result != DD_OK)
        return (uint32_t)result;

    imp_GetTextExtentPoint32A(dc, arg_2, (int)(end - arg_2), extent);
    return (uint32_t)IDirectDrawSurface_ReleaseDC(surface, dc);
}

/* 0x413e00 */
uint32_t AM_FASTCALL SetTextColours_413e00(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x413e00);
    g_textColor = arg_1;
    g_4e9f6c = arg_2;
    return 0;
}

/* 0x413e10 */
uint32_t AM_FASTCALL fn_413e10(void *arg_1, void *arg_2)
{
    AM_TRACE(0x413e10);
    *(uint32_t *)arg_1 = g_textColor;
    *(uint32_t *)arg_2 = g_4e9f6c;
    return 0;
}

/* 0x413e20 */
int32_t ObjUntyped::Surface_SetupTextDC(void)
{
    struct IDirectDrawSurface * surface = (struct IDirectDrawSurface *)this;
    const IDirectDrawSurfaceVtbl *vtable;
    HDC hdc;
    HRESULT hr;

    AM_TRACE(0x413e20);

    vtable = surface->lpVtbl;
    hr = vtable->Restore(surface);
    if (hr != DD_OK) {
        return hr;
    }

    hr = vtable->GetDC(surface, &hdc);
    if (hr != DD_OK) {
        return hr;
    }

    if ((uint32_t)imp_SetTextCharacterExtra(hdc, 2) != 0x80000000U) {
        imp_SetMapMode(hdc, MM_TEXT);
    }

    return vtable->ReleaseDC(surface, hdc);
}
