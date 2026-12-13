#include <windows.h>
#include <ddraw.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"
#include "army.h"

/* 0x413800 */
uint32_t Text_InitFontsAndGlyphs(void)
{
    {
        HDC screen_dc;

        screen_dc = imp_GetDC((HWND)0);
        g_fontHandleEnd = 0;
        g_glyphBackgroundColor = 0;
        g_textBackgroundColor = 0xffffff;
        g_textColor = 0xff0000;
        g_firstFontHandle = Text_CreateFont((char *)g_timesNewRomanFace, 14, 0);
        g_timesMediumFont = Text_CreateFont((char *)g_timesNewRomanFace, 18, 0);
        g_timesLargeFont = Text_CreateFont((char *)g_timesNewRomanFace, 20, 0);
        g_arialMediumFont = Text_CreateFont((char *)g_arialNarrowFace, 14, 0);
        g_arialLargeFont = Text_CreateFont((char *)g_arialNarrowFace, 20, 0);
        g_arialLargestFont = Text_CreateFont((char *)g_arialNarrowFace, 36, 0);
        g_arialSmallFont = Text_CreateFont((char *)g_arialNarrowFace, (int32_t)-10, 0);
        imp_ReleaseDC((HWND)0, screen_dc);
        Font_InitGlyphTables();
        return 0;
    }
}

/* 0x4138e0 */
uint32_t Text_ReleaseFontsAndGlyphs(void)
{
    uint32_t delete_result = 0;
    uint32_t *font_entry = &g_firstFontHandle;
    uint32_t *font_end = &g_fontHandleEnd;

    Font_FreeGlyphTables();
    while (font_entry < font_end) {
        delete_result = (uint32_t)((struct ObjUntyped *)((void *)(uintptr_t)*font_entry))->Gdi_DeleteObjectIfPresent();
        ++font_entry;
    }
    return delete_result;
}

/* 0x413900 */
uint32_t AM_FASTCALL Surface_RestoreAndGetDc(void *source_surface, uint32_t dc_output)
{
    IDirectDrawSurface *surface = (struct IDirectDrawSurface *)(source_surface);

    if (surface == NULL || IDirectDrawSurface_Restore(surface) != DD_OK)
        return 1;

    return IDirectDrawSurface_GetDC(surface, (HDC *)(uintptr_t)dc_output) != DD_OK;
}

/* 0x413930 */
uint32_t AM_FASTCALL Surface_ReleaseDc(void *source_surface, uint32_t dc)
{
    IDirectDrawSurface *surface = (struct IDirectDrawSurface *)(source_surface);
    return (uint32_t)IDirectDrawSurface_ReleaseDC(surface, (HDC)(uintptr_t)dc);
}

/* 0x413940 */
uint32_t AM_FASTCALL Text_DrawOnDc(void *dc, int32_t x, int32_t y, char *text, int32_t character_count)
{
    if (character_count != 0) {
        imp_SetTextColor(dc, g_textColor);
        imp_SetBkColor(dc, g_textBackgroundColor);
        imp_SetBkMode(dc, g_textBackgroundMode);
        imp_TextOutA(dc, x, y, text, character_count);
    }
    return 0;
}

/* 0x4139a0 */
uint32_t AM_FASTCALL Text_SelectFontOnDc(void *dc, int32_t font_index)
{
    return (uint32_t)imp_SelectObject(dc, (void *)(*(int32_t *)((char *)g_fontHandleBase + font_index * 4)));
}

/* 0x4139b0 */
void AM_FASTCALL Text_MeasureOnDc(struct HDC__ *dc, const char *text, struct tagSIZE *extent)
{
    int character_count = (int)strlen(text);
    if (character_count == 0) {
        extent->cx = 0;
        extent->cy = 0;
        return;
    }
    imp_GetTextExtentPoint32A(dc, text, character_count, extent);
}

/* 0x4139f0 */
uint32_t AM_FASTCALL Text_SetSpacingAndMapMode(void *dc, int32_t map_mode, int32_t character_spacing)
{
    int32_t gdi_result = imp_SetTextCharacterExtra(dc, character_spacing);
    if (gdi_result != 0x80000000) {
        gdi_result = imp_SetMapMode(dc, map_mode);
    }
    return gdi_result;
}

/* 0x413a20 */
void ObjUntyped::Text_SetTransparentBackground(void)
{
    int32_t transparent = (int32_t)this;
    g_textBackgroundMode = transparent ? 1 : 2;
}

/* 0x413a30 */
uint32_t AM_FASTCALL Text_DrawOnSurface(void *surface, uint32_t x, int32_t y, char *text, int32_t font_index, void *extent_output)
{
    uint32_t draw_status = 1;
    int character_count = (int)strlen(text);
    uint32_t colours[16] = {
        0xff0000, 0x00ff00, 0x0000ff, 0xffff00, 0x00ffff, 0xff00ff, 0x000000, 0xffffff,
        0x800000, 0x008000, 0x000080, 0xff0080, 0x00ff80, 0x0080ff, 0xff8000, 0x80ff00
    };
    struct tagSIZE *extent = (struct tagSIZE *)extent_output;
    IDirectDrawSurface *draw_surface = (IDirectDrawSurface *)surface;
    HGDIOBJ font_handle;
    HDC dc;

    if (character_count == 0) {
        if (extent != NULL) {
            extent->cx = 0;
            extent->cy = 0;
        }
        return 0;
    }
    if (text[0] == '#') {
        if (character_count < 2)
            return 0;
        Text_SetColors(colours[(signed char)text[1] - 'a'], g_textBackgroundColor);
        text += 2;
        character_count -= 2;
    }
    font_handle = g_fontHandles[font_index];
    if (IDirectDrawSurface_GetDC(draw_surface, &dc) == 0) {
        imp_SelectObject(dc, font_handle);
        imp_SetTextColor(dc, g_textColor);
        imp_SetBkColor(dc, g_textBackgroundColor);
        imp_SetBkMode(dc, g_textBackgroundMode);
        imp_TextOutA(dc, x, y, text, character_count);
        if (extent != NULL)
            Text_MeasureOnDc((struct HDC__ *)(dc), text, extent);
        if (IDirectDrawSurface_ReleaseDC(draw_surface, dc) == 0)
            draw_status = 0;
    }
    return draw_status;
}

/* 0x413be0 */
int32_t AM_FASTCALL Text_GetPrimaryWidth(const char *text, int32_t font_index)
{
    if (strlen(text) == 0)
        return 0;
    IDirectDrawSurface *surface = g_primarySurface;
    HGDIOBJ font_handle = g_fontHandles[font_index];
    HDC dc;
    SIZE extent;
    IDirectDrawSurface_GetDC(surface, &dc);
    imp_SelectObject(dc, font_handle);
    Text_MeasureOnDc((struct HDC__ *)(dc), (char *)text, &extent);
    IDirectDrawSurface_ReleaseDC(surface, dc);
    return extent.cx;
}

/* 0x413c50 */
int32_t AM_FASTCALL Text_MeasureOnPrimary(const char *text, int16_t *output_rect, int32_t font_index)
{
    if (strlen(text) == 0)
        return 0;
    IDirectDrawSurface *surface = g_primarySurface;
    HGDIOBJ font_handle = g_fontHandles[font_index];
    HDC dc;
    SIZE extent;
    if (IDirectDrawSurface_GetDC(surface, &dc) != DD_OK)
        return 1;
    imp_SelectObject(dc, font_handle);
    Text_MeasureOnDc((struct HDC__ *)(dc), (char *)text, &extent);
    if (IDirectDrawSurface_ReleaseDC(surface, dc) != DD_OK)
        return 1;
    output_rect[2] = (int16_t)extent.cx;
    output_rect[3] = (int16_t)extent.cy;
    return 0;
}

/* 0x413cf0 */
uint32_t AM_FASTCALL Text_SelectFontOnSurface(void *surface, int32_t font_index)
{
    void **vtable;
    HGDIOBJ font_handle;
    HDC dc;
    uint32_t surface_status;

    font_handle = g_fontHandles[font_index];
    vtable = *(void ***)surface;
    surface_status = ((uint32_t (AM_STDCALL *)(void *))vtable[0x6c / 4])(surface);
    if (surface_status == 0) {
        surface_status = ((uint32_t (AM_STDCALL *)(void *, HDC *))vtable[0x44 / 4])(surface, &dc);
        if (surface_status == 0) {
            imp_SelectObject(dc, font_handle);
            surface_status = ((uint32_t (AM_STDCALL *)(void *, HDC))vtable[0x68 / 4])(surface, dc);
        }
    }
    return surface_status;
}

/* 0x413d30 */
uint32_t AM_FASTCALL Text_CreateFont(char *face_name, int32_t height, uint32_t style_flags)
{
    uint32_t style = style_flags & 0xffff;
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
int32_t ObjUntyped::Gdi_DeleteObjectIfPresent(void)
{
    void * object = (void *)this;
    if (object != NULL) {
        return (int32_t)imp_DeleteObject(object);
    }
    return 1;
}

/* 0x413d90 */
uint32_t AM_FASTCALL Text_MeasureOnSurface(void *source_surface, char *text, void *extent_output)
{
    IDirectDrawSurface *surface = (struct IDirectDrawSurface *)(source_surface);
    SIZE *extent = (struct tagSIZE *)(extent_output);
    const char *text_end = text;
    HRESULT surface_status;

    while (*text_end != '\0')
        ++text_end;

    if (text_end == text) {
        extent->cx = 0;
        extent->cy = 0;
        return (uint32_t)(uintptr_t)extent;
    }

    surface_status = IDirectDrawSurface_Restore(surface);
    if (surface_status != DD_OK)
        return (uint32_t)surface_status;

    HDC dc = (HDC)source_surface;
    surface_status = IDirectDrawSurface_GetDC(surface, &dc);
    if (surface_status != DD_OK)
        return (uint32_t)surface_status;

    imp_GetTextExtentPoint32A(dc, text, (int)(text_end - text), extent);
    return (uint32_t)IDirectDrawSurface_ReleaseDC(surface, dc);
}

/* 0x413e00 */
uint32_t AM_FASTCALL Text_SetColors(uint32_t text_color, uint32_t background_color)
{
    g_textColor = text_color;
    g_textBackgroundColor = background_color;
    return 0;
}

/* 0x413e10 */
uint32_t AM_FASTCALL Text_GetColors(void *text_color_output, void *background_color_output)
{
    *(uint32_t *)text_color_output = g_textColor;
    *(uint32_t *)background_color_output = g_textBackgroundColor;
    return 0;
}

/* 0x413e20 */
int32_t ObjUntyped::Text_InitSurfaceDc(void)
{
    struct IDirectDrawSurface * surface = (struct IDirectDrawSurface *)this;
    const IDirectDrawSurfaceVtbl *vtable;
    HDC dc;
    HRESULT surface_status;

    vtable = surface->lpVtbl;
    surface_status = vtable->Restore(surface);
    if (surface_status != DD_OK) {
        return surface_status;
    }

    surface_status = vtable->GetDC(surface, &dc);
    if (surface_status != DD_OK) {
        return surface_status;
    }

    if ((uint32_t)imp_SetTextCharacterExtra(dc, 2) != 0x80000000U) {
        imp_SetMapMode(dc, MM_TEXT);
    }

    return vtable->ReleaseDC(surface, dc);
}
