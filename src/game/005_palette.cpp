#include <windows.h>
#include <ddraw.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"
#include "platform_palette.h"

#include "hybrid/005_palette.h"

/* 0x403850 */
uint32_t Pal_ResetSystemPaletteUse(void)
{
    AM_TRACE(0x403850);
    HDC hdc;
    hdc = imp_GetDC((HWND)0);
    imp_SetSystemPaletteUse(hdc, 2);
    imp_SetSystemPaletteUse(hdc, 1);
    imp_ReleaseDC((HWND)0, hdc);
    return 0;
}

struct PaletteSourceEntry {
    uint8_t blue;
    uint8_t green;
    uint8_t red;
    uint8_t unused;
};

struct ByteTable {
    uint8_t values[0x400];
};

/* 0x403880 */
void * ObjUntyped::CreateSystemPalette(void)
{
    int32_t palette_bytes = (int32_t)this;
    struct PaletteSourceEntry *src;
    LOGPALETTE *palette;
    struct ByteTable *table1;
    struct ByteTable *table2;
    struct ByteTable *table3;
    unsigned int i;
    HPALETTE hPal;
    HDC hdc;
    HPALETTE hOldPal;
    unsigned int index;

    AM_TRACE(0x403880);

    Pal_ResetSystemPaletteUse();

    src = (struct PaletteSourceEntry *)(uintptr_t)palette_bytes;
    palette = (LOGPALETTE *)(uintptr_t)a_4ab6b8;
    for (i = 0; i < 0x100; ++i) {
        palette->palPalEntry[i].peRed = src[i].red;
        palette->palPalEntry[i].peGreen = src[i].green;
        palette->palPalEntry[i].peBlue = src[i].blue;
        palette->palPalEntry[i].peFlags = 0;
    }

    hPal = imp_CreatePalette(palette);
    if (hPal == NULL)
        return NULL;

    hdc = imp_GetDC(NULL);
    hOldPal = imp_SelectPalette(hdc, hPal, FALSE);
    imp_RealizePalette(hdc);
    imp_SelectPalette(hdc, hOldPal, FALSE);
    imp_DeleteObject(hPal);
    imp_ReleaseDC(NULL, hdc);
    imp_GetSystemPaletteEntries(
        hdc, 0, 0x100, (PALETTEENTRY *)(uintptr_t)a_4ab2b4);

    table1 = (struct ByteTable *)(uintptr_t)a_4ab68b;
    table2 = (struct ByteTable *)(uintptr_t)a_4ab2b7;
    for (index = 0; index < 0x28; index += 4) {
        table1->values[0x28 - index] = 0;
        table2->values[index] = 0;
    }

    table3 = (struct ByteTable *)(uintptr_t)a_4ab2df;
    for (index = 0; (uintptr_t)&table3->values[index] <
                    (uintptr_t)a_4ab68f; index += 4)
        table3->values[index] = 4;

    return imp_CreatePalette((const LOGPALETTE *)(uintptr_t)a_4ab2b0);
}

/* 0x403970 */
uint32_t AM_FASTCALL Bitmap_LoadData(char *arg_1, struct BitmapInfo256 *arg_2)
{
    AM_TRACE(0x403970);
    uint32_t hResInfo;
    uint32_t hResData;
    uint32_t pResource;
    uint32_t fp;
    BITMAPFILEHEADER file_header;
    uint32_t headerBytes;
    struct BitmapInfo256 *res;

    hResInfo = (uint32_t)(uintptr_t)imp_FindResourceA(NULL, arg_1, (LPCSTR)RT_BITMAP);
    if (hResInfo == 0) {
        fp = lib_fopen((uint32_t)(uintptr_t)arg_1, (uint32_t)(uintptr_t)a_4abaf8);
        if (fp == 0) {
            return 0;
        }
        lib_fread((uint32_t)(uintptr_t)&file_header, 1, 14, fp);
        lib_fread((uint32_t)(uintptr_t)arg_2, 1, 40, fp);
        if (arg_2->header.biBitCount > 8) {
            ShowError(s_4abad4, arg_1);
        }
        if (arg_2->header.biClrUsed == 0) {
            arg_2->header.biClrUsed = 1u << (arg_2->header.biBitCount & 0x1f);
        }
        lib_fread((uint32_t)(uintptr_t)arg_2->palette, arg_2->header.biClrUsed, 4, fp);
        lib_fclose(fp);
    } else {
        hResData = (uint32_t)(uintptr_t)imp_LoadResource(NULL, (HRSRC)(uintptr_t)hResInfo);
        pResource = (uint32_t)(uintptr_t)imp_LockResource((HGLOBAL)(uintptr_t)hResData);
        if (pResource == 0) {
            return 0;
        }
        res = (struct BitmapInfo256 *)(uintptr_t)pResource;
        memcpy(arg_2, res, 40);
        if (arg_2->header.biClrUsed == 0) {
            arg_2->header.biClrUsed = 1u << (arg_2->header.biBitCount & 0x1f);
        }
        headerBytes = arg_2->header.biClrUsed << 2;
        memcpy(arg_2->palette, res->palette, headerBytes);
    }

    if (arg_2->header.biSize < 40) {
        return 0;
    }
    return arg_2->header.biBitCount > 8 ? 0 : 1;
}

/* 0x403a80 */
uint32_t DDraw_SetPrimaryPalette(void)
{
    AM_TRACE(0x403a80);

    if (g_primaryPalette != 0 && g_primarySurface != NULL) {
        if (IDirectDrawSurface_SetPalette(
                g_primarySurface,
                (IDirectDrawPalette *)(uintptr_t)g_primaryPalette) == DDERR_SURFACELOST) {
            IDirectDrawSurface_Restore(g_primarySurface);
            if (IDirectDrawSurface_SetPalette(
                    g_primarySurface,
                    (IDirectDrawPalette *)(uintptr_t)g_primaryPalette) == DDERR_SURFACELOST) {
                g_4e2e78 = 1;
                return 0;
            }
        }
    }

    return 1;
}

/* 0x403ae0 */
uint32_t GdiObjectPair::Palette_SetCurrent(void)
{
    struct GdiObjectPair * pair = this;
    AM_TRACE(0x403ae0);

    g_gdiPalette = (uint32_t)pair->hpalette;
    g_primaryPalette = (uint32_t)pair->ddpalette;
    return DDraw_SetPrimaryPalette();
}

/* 0x403b00 */
void GdiObjectPair::GdiObjectPair_Release(void)
{
    struct GdiObjectPair * pair = this;
    IDirectDrawPalette *ddpalette;
    HPALETTE hpalette;

    AM_TRACE(0x403b00);

    ddpalette = pair->ddpalette;
    if (ddpalette != NULL) {
        IDirectDrawPalette_Release(ddpalette);
        pair->ddpalette = NULL;
    }

    hpalette = pair->hpalette;
    if (hpalette != NULL) {
        imp_DeleteObject(hpalette);
        pair->hpalette = NULL;
    }
}

#define FTOL_BYTE(x) ((uint32_t)(uint8_t)(int64_t)(x))

static const double k_dim = 0.7, k_bright_rb = 1.333, k_bright_g = 1.666, k_max = 255.0;

static const double k_shade[4] = {0.4, 0.5, 0.6, 0.85};

static uint8_t nearest(uint32_t colorref)
{
    return (uint8_t)imp_GetNearestPaletteIndex(g_4e2db0_hpalette, colorref);
}

static double clamp255(double v)
{
    return v < k_max ? v : k_max;
}

/* 0x403b30 */
uint32_t AM_FASTCALL InitSystemPalette(char *name, struct GdiObjectPair *out)
{
    struct BitmapInfo256 bmi;
    struct IDirectDrawPalette *ddpal = NULL;
    uint32_t ok = 0;
    HPALETTE hpal;
    HDC dc;
    int i, k;

    AM_TRACE(0x403b30);
    if (((struct ObjUntyped *)((int32_t)(uintptr_t)g_main_wnd))->CMainFrame_407eb0() != 8)
        return 1;
    DDraw_ClearBuffers();
    g_4e2448_shades[0] = (uint8_t *)((uintptr_t)a_4e299b & ~(uintptr_t)3);
    for (k = 1; k < 4; k++)
        g_4e2448_shades[k] = g_4e2448_shades[k - 1] + 0x100;
    if (Bitmap_LoadData(name, &bmi) == 0)
        return 0;
    platform_palette_zero_unloaded(&bmi);
    ((struct GdiObjectPair *)(out))->GdiObjectPair_Release();
    hpal = (HPALETTE)((struct ObjUntyped *)((int32_t)(uintptr_t)bmi.palette))->CreateSystemPalette();
    if (hpal != NULL) {
        IDirectDraw_CreatePalette(g_4e2e40_ddraw, DDPCAPS_8BIT, (LPPALETTEENTRY)a_4ab2b4,
                                  (LPDIRECTDRAWPALETTE *)&ddpal, NULL);
        if (ddpal != NULL && IDirectDrawSurface_SetPalette(g_primarySurface, (LPDIRECTDRAWPALETTE)ddpal) == 0)
            ok = 1;
    }
    out->hpalette = hpal;
    g_4e2db0_hpalette = hpal;
    out->ddpalette = ddpal;
    g_4e2db4_ddpalette = ddpal;

    dc = imp_GetDC(NULL);
    for (i = 0; i < 0x100; i++) {
        uint32_t blue = bmi.palette[i].rgbBlue, green = bmi.palette[i].rgbGreen, red = bmi.palette[i].rgbRed;
        uint32_t color = blue << 16 | green << 8 | red;
        uint8_t idx = nearest(color);
        double r = red, g = green, b = blue;

        g_696f00_table[i] = idx;
        g_697000_table[i] = i <= 0x10 ? (uint8_t)i : idx;
        if (red > 0x30 || green > 0x30 || blue > 0x30)
            color = FTOL_BYTE(b * k_dim) << 16 | FTOL_BYTE(g * k_dim) << 8 | FTOL_BYTE(r * k_dim);
        g_4e221c_table[idx] = nearest(color);
        color = FTOL_BYTE(clamp255(b * k_bright_rb)) << 16 | FTOL_BYTE(clamp255(g * k_bright_g)) << 8
              | FTOL_BYTE(clamp255(r * k_bright_rb));
        g_4e2da8_table[idx] = nearest(color);
        g_4e2218_table[idx] = nearest(0xffffff);
        for (k = 0; k < 4; k++)
            g_4e2448_shades[k][idx] = nearest(FTOL_BYTE(k_shade[k] * b) << 16 | FTOL_BYTE(k_shade[k] * g) << 8
                                              | FTOL_BYTE(k_shade[k] * r));
    }
    imp_ReleaseDC(NULL, dc);
    return ok;
}

/* 0x403eb0 */
uint32_t ObjUntyped::Palette_LoadFinal(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x403eb0);

    char name[64];

    ((struct ObjUntyped *)(0))->DriveManager_ChdirDotThenPath();
    lib_sprintf(name, s_4abafc, (const char *)arg_1);
    return InitSystemPalette(name, (struct GdiObjectPair *)&g_main_wnd->sub_0x0f0);
}

/* 0x403ef0 */
uint32_t Palette_LoadFinalUnlessMainFrameFlagSet(void)
{
    AM_TRACE(0x403ef0);
    uint32_t eax = g_4d80fc;
    int32_t edx = g_main_wnd->vtable;
    if (edx == 0) {
        return ((struct ObjUntyped *)(0))->Palette_LoadFinal();
    }
    return 0;
}

/* 0x403f10 */
uint32_t AM_FASTCALL Table696f00_ScatterReadFile256(uint32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x403f10);
    uint32_t file_handle;
    uint32_t bytes_read;
    uint8_t buffer[0x100];
    int i;
    uint8_t val;
    uint8_t *src;
    uint8_t *dst;

    file_handle = lib_fopen(arg_1, (uint32_t)a_4abaf8);
    if (file_handle == 0) {
        return 0;
    }

    bytes_read = lib_fread((uint32_t)buffer, 0x100, 1, file_handle);
    if (bytes_read != 0x100) {
        lib_fclose(file_handle);
        return 0;
    }

    i = 0;
    do {
        val = buffer[i];
        src = (uint8_t *)a_696f00 + i;
        dst = (uint8_t *)arg_2;
        dst[val] = *src;
        i++;
    } while (i < 0x100);

    lib_fclose(file_handle);
    return 0;
}
