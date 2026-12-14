#include <windows.h>
#include <ddraw.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"
#include "platform_palette.h"

/* 0x403850 */
uint32_t Palette_ResetSystemUse(void)
{
    HDC screen_dc;
    screen_dc = imp_GetDC((HWND)0);
    imp_SetSystemPaletteUse(screen_dc, SYSPAL_NOSTATIC);
    imp_SetSystemPaletteUse(screen_dc, 1);
    return (uint32_t)imp_ReleaseDC((HWND)0, screen_dc);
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
void * ObjUntyped::Palette_CreateSystemPalette(void)
{
    int32_t source_palette = (int32_t)this;
    struct PaletteSourceEntry *src;
    LOGPALETTE *logical_palette;
    struct ByteTable *table1;
    struct ByteTable *table2;
    struct ByteTable *table3;
    unsigned int palette_index;
    HPALETTE source_handle;
    HDC screen_dc;
    HPALETTE previous_palette;
    unsigned int flag_offset;

    Palette_ResetSystemUse();

    src = (struct PaletteSourceEntry *)(uintptr_t)source_palette;
    logical_palette = (LOGPALETTE *)(uintptr_t)g_sourceLogicalPalette;
    for (palette_index = 0; palette_index < 0x100; ++palette_index) {
        logical_palette->palPalEntry[palette_index].peRed = src[palette_index].red;
        logical_palette->palPalEntry[palette_index].peGreen = src[palette_index].green;
        logical_palette->palPalEntry[palette_index].peBlue = src[palette_index].blue;
        logical_palette->palPalEntry[palette_index].peFlags = 0;
    }

    source_handle = imp_CreatePalette(logical_palette);
    if (source_handle == NULL)
        return NULL;

    screen_dc = imp_GetDC(NULL);
    previous_palette = imp_SelectPalette(screen_dc, source_handle, FALSE);
    imp_RealizePalette(screen_dc);
    imp_SelectPalette(screen_dc, previous_palette, FALSE);
    imp_DeleteObject(source_handle);
    imp_ReleaseDC(NULL, screen_dc);
    imp_GetSystemPaletteEntries(
        screen_dc, 0, 0x100, (PALETTEENTRY *)(uintptr_t)g_systemPaletteEntries);

    table1 = (struct ByteTable *)(uintptr_t)g_systemPaletteTailFlags;
    table2 = (struct ByteTable *)(uintptr_t)g_systemPaletteFirstFlags;
    for (flag_offset = 0; flag_offset < 0x28; flag_offset += 4) {
        table1->values[0x28 - flag_offset] = 0;
        table2->values[flag_offset] = 0;
    }

    table3 = (struct ByteTable *)(uintptr_t)g_systemPaletteInteriorFlags;
    for (flag_offset = 0; (uintptr_t)&table3->values[flag_offset] <
                    (uintptr_t)g_systemPaletteInteriorEnd; flag_offset += 4)
        table3->values[flag_offset] = 4;

    return imp_CreatePalette((const LOGPALETTE *)(uintptr_t)g_systemLogicalPalette);
}

/* 0x403970 */
uint32_t AM_FASTCALL Bitmap_ReadIndexedHeader(char *bitmap_name, struct IndexedBitmapHeader *bitmap_header)
{
    uint32_t resource_handle;
    uint32_t loaded_resource;
    uint32_t resource_bytes;
    uint32_t file;
    BITMAPFILEHEADER file_header;
    uint32_t palette_bytes;
    struct IndexedBitmapHeader *res;

    resource_handle = (uint32_t)(uintptr_t)imp_FindResourceA(NULL, bitmap_name, (LPCSTR)RT_BITMAP);
    if (resource_handle == 0) {
        file = lib_fopen((uint32_t)(uintptr_t)bitmap_name, (uint32_t)(uintptr_t)s_rb);
        if (file == 0) {
            return 0;
        }
        lib_fread((uint32_t)(uintptr_t)&file_header, 1, 14, file);
        lib_fread((uint32_t)(uintptr_t)bitmap_header, 1, 40, file);
        if (bitmap_header->header.biBitCount > 8) {
            Dialog_ShowError(g_bitmapBitDepthError, bitmap_name);
        }
        if (bitmap_header->header.biClrUsed == 0) {
            bitmap_header->header.biClrUsed = 1u << (bitmap_header->header.biBitCount & 0x1f);
        }
        lib_fread((uint32_t)(uintptr_t)bitmap_header->palette, bitmap_header->header.biClrUsed, 4, file);
        lib_fclose(file);
    } else {
        loaded_resource = (uint32_t)(uintptr_t)imp_LoadResource(NULL, (HRSRC)(uintptr_t)resource_handle);
        resource_bytes = (uint32_t)(uintptr_t)imp_LockResource((HGLOBAL)(uintptr_t)loaded_resource);
        if (resource_bytes == 0) {
            return 0;
        }
        res = (struct IndexedBitmapHeader *)(uintptr_t)resource_bytes;
        memcpy(bitmap_header, res, 40);
        if (bitmap_header->header.biClrUsed == 0) {
            bitmap_header->header.biClrUsed = 1u << (bitmap_header->header.biBitCount & 0x1f);
        }
        palette_bytes = bitmap_header->header.biClrUsed << 2;
        memcpy(bitmap_header->palette, res->palette, palette_bytes);
    }

    if (bitmap_header->header.biSize < 40) {
        return 0;
    }
    return bitmap_header->header.biBitCount > 8 ? 0 : 1;
}

/* 0x403a80 */
uint32_t Palette_AttachPrimaryPalette(void)
{

    if (g_currentDrawPaletteAddress != 0 && g_primarySurface != NULL) {
        if (IDirectDrawSurface_SetPalette(
                g_primarySurface,
                (IDirectDrawPalette *)(uintptr_t)g_currentDrawPaletteAddress) == DDERR_SURFACELOST) {
            IDirectDrawSurface_Restore(g_primarySurface);
            if (IDirectDrawSurface_SetPalette(
                    g_primarySurface,
                    (IDirectDrawPalette *)(uintptr_t)g_currentDrawPaletteAddress) == DDERR_SURFACELOST) {
                g_surfaceRestorePending = 1;
                return 0;
            }
        }
    }

    return 1;
}

/* 0x403ae0 */
uint32_t PalettePair::Palette_SetCurrent(void)
{
    struct PalettePair * pair = this;

    g_currentGdiPaletteAddress = (uint32_t)pair->gdi_palette;
    g_currentDrawPaletteAddress = (uint32_t)pair->draw_palette;
    return Palette_AttachPrimaryPalette();
}

/* 0x403b00 */
void PalettePair::Palette_ReleasePair(void)
{
    struct PalettePair * pair = this;
    IDirectDrawPalette *ddpalette;
    HPALETTE hpalette;

    ddpalette = pair->draw_palette;
    if (ddpalette != NULL) {
        IDirectDrawPalette_Release(ddpalette);
        pair->draw_palette = NULL;
    }

    hpalette = pair->gdi_palette;
    if (hpalette != NULL) {
        imp_DeleteObject(hpalette);
        pair->gdi_palette = NULL;
    }
}

#define FTOL_BYTE(x) ((uint32_t)(uint8_t)(int64_t)(x))

static const double k_dim = 0.7, k_bright_rb = 1.333, k_bright_g = 1.666, k_max = 255.0;

static const double k_shade[4] = {0.4, 0.5, 0.6, 0.85};

static uint8_t nearest(uint32_t colorref)
{
    return (uint8_t)imp_GetNearestPaletteIndex(g_currentGdiPalette, colorref);
}

static double clamp255(double v)
{
    return v < k_max ? v : k_max;
}

/* 0x403b30 */
uint32_t AM_FASTCALL Palette_LoadSystemPalette(char *bitmap_name, struct PalettePair *palette_pair)
{
    struct IndexedBitmapHeader bmi;
    struct IDirectDrawPalette *ddpal = NULL;
    uint32_t attached = 0;
    HPALETTE palette_handle;
    HDC screen_dc;
    int i, k;

    if (((struct ObjUntyped *)((int32_t)(uintptr_t)g_mainFrame))->CMainFrame_GetColorDepth() != 8)
        return 1;
    Display_ClearSurfaces();
    g_shadeRemaps[0] = (uint8_t *)((uintptr_t)g_shadeRemapAlignmentEnd & ~(uintptr_t)3);
    for (k = 1; k < 4; k++)
        g_shadeRemaps[k] = g_shadeRemaps[k - 1] + 0x100;
    if (Bitmap_ReadIndexedHeader(bitmap_name, &bmi) == 0)
        return 0;
    platform_palette_zero_unloaded(&bmi);
    ((struct PalettePair *)(palette_pair))->Palette_ReleasePair();
    palette_handle = (HPALETTE)((struct ObjUntyped *)((int32_t)(uintptr_t)bmi.palette))->Palette_CreateSystemPalette();
    if (palette_handle != NULL) {
        IDirectDraw_CreatePalette(g_directDraw, DDPCAPS_8BIT, (LPPALETTEENTRY)g_systemPaletteEntries,
                                  (LPDIRECTDRAWPALETTE *)&ddpal, NULL);
        if (ddpal != NULL && IDirectDrawSurface_SetPalette(g_primarySurface, (LPDIRECTDRAWPALETTE)ddpal) == 0)
            attached = 1;
    }
    palette_pair->gdi_palette = palette_handle;
    g_currentGdiPalette = palette_handle;
    palette_pair->draw_palette = ddpal;
    g_displayPalette = ddpal;

    screen_dc = imp_GetDC(NULL);
    for (i = 0; i < 0x100; i++) {
        uint32_t blue = bmi.palette[i].rgbBlue, green = bmi.palette[i].rgbGreen, red = bmi.palette[i].rgbRed;
        uint32_t color = blue << 16 | green << 8 | red;
        uint8_t palette_index = nearest(color);
        double r = red, g = green, b = blue;

        g_bitmapRemap[i] = palette_index;
        g_reservedIndexRemap[i] = i <= 0x10 ? (uint8_t)i : palette_index;
        if (red > 0x30 || green > 0x30 || blue > 0x30)
            color = FTOL_BYTE(b * k_dim) << 16 | FTOL_BYTE(g * k_dim) << 8 | FTOL_BYTE(r * k_dim);
        g_dimRemap[palette_index] = nearest(color);
        color = FTOL_BYTE(clamp255(b * k_bright_rb)) << 16 | FTOL_BYTE(clamp255(g * k_bright_g)) << 8
              | FTOL_BYTE(clamp255(r * k_bright_rb));
        g_stripeRemapTable[palette_index] = nearest(color);
        g_whiteRemap[palette_index] = nearest(0xffffff);
        for (k = 0; k < 4; k++)
            g_shadeRemaps[k][palette_index] = nearest(FTOL_BYTE(k_shade[k] * b) << 16 | FTOL_BYTE(k_shade[k] * g) << 8
                                              | FTOL_BYTE(k_shade[k] * r));
    }
    imp_ReleaseDC(NULL, screen_dc);
    return attached;
}

/* 0x403eb0 */
uint32_t ObjUntyped::Palette_LoadFinal(void)
{
    uint32_t directory = (uint32_t)this;

    char bitmap_path[64];

    ((struct ObjUntyped *)(0))->DriveManager_ChdirDotThenPath();
    lib_sprintf(bitmap_path, g_finalPalettePathFormat, (const char *)directory);
    return Palette_LoadSystemPalette(bitmap_path, (struct PalettePair *)&g_mainFrame->palette_objects);
}

/* 0x403ef0 */
uint32_t Palette_LoadFinalIfFrameSlotClear(void)
{
    uint32_t eax = g_mainWindowAddress;
    int32_t frame_slot = g_mainFrame->vtable;
    if (frame_slot == 0) {
        return ((struct ObjUntyped *)(0))->Palette_LoadFinal();
    }
    return 0;
}

/* 0x403f10 */
uint32_t AM_FASTCALL Palette_LoadScatterRemap(uint32_t filename, int32_t output_remap)
{
    uint32_t file_handle;
    uint32_t bytes_read;
    uint8_t indices[0x100];
    int palette_index;
    uint8_t target_index;
    uint8_t *source_entry;
    uint8_t *output_table;

    file_handle = lib_fopen(filename, (uint32_t)s_rb);
    if (file_handle == 0) {
        return 0;
    }

    bytes_read = lib_fread((uint32_t)indices, 0x100, 1, file_handle);
    if (bytes_read != 0x100) {
        lib_fclose(file_handle);
        return 0;
    }

    palette_index = 0;
    do {
        target_index = indices[palette_index];
        source_entry = (uint8_t *)g_bitmapRemapBase + palette_index;
        output_table = (uint8_t *)output_remap;
        output_table[target_index] = *source_entry;
        palette_index++;
    } while (palette_index < 0x100);

    lib_fclose(file_handle);
    return 0;
}
