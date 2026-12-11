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

#include "hybrid/097_text_2.h"

/* 0x44b740 */
int32_t AM_FASTCALL fn_44b740(int32_t table_index, char glyph)
{
    AM_TRACE(0x44b740);
    uint32_t entry = AM_AT(uint32_t, (uintptr_t)g_6975e0 +
                           (int32_t)table_index * sizeof(uint32_t));
    uint16_t value = AM_AT(uint16_t, (uintptr_t)entry +
                           (int32_t)(int8_t)glyph * sizeof(uint16_t) - 0x40);
    return (int32_t)(entry + value);
}

/* 0x44b760 */
int32_t AM_FASTCALL Text_DrawWrappedString(struct IDirectDrawSurface *surface, int32_t x, int32_t y, const char *text, uint32_t font_index, const struct tagSIZE *bounds, uint32_t colour)
{
    AM_TRACE(0x44b760);
    DDSURFACEDESC desc;
    desc.dwSize = sizeof(desc);
    const IDirectDrawSurfaceVtbl *vtable = surface->lpVtbl;
    HRESULT result = vtable->Lock(surface, NULL, &desc, DDLOCK_WAIT, NULL);
    const struct GlyphOffsetTable *font =
        ((const struct GlyphOffsetTable *const volatile *)(uintptr_t)g_6975e0)[font_index];
    if (result != 0)
        return result;

    g_backPixels = (unsigned char *)(desc.lpSurface);
    g_backPitch = desc.lPitch;

    uint32_t right = bounds ? (uint32_t)x + bounds->cx : 0x270;
    uint32_t bottom = bounds ? (uint32_t)y + bounds->cy : 0x1e0;
    uint32_t draw_x = x;
    uint32_t draw_y = y;
    int32_t length = 0;
    while (text[length] != '\0')
        ++length;

    int32_t first = (length >= 2 && text[0] == '#') ? 2 : 0;

    for (int32_t i = first; i < length; ++i) {
        uint8_t ch = (uint8_t)text[i];
        if (ch < 0x20) {
            colour = ((const uint8_t *)a_4be030)[ch];
            continue;
        }

        const struct GlyphHeader *glyph = (const struct GlyphHeader *)
            ((const uint8_t *)font + font->glyph_offsets[ch - 0x20]);
        uint32_t width = glyph->width;
        uint32_t height = glyph->height;
        if ((int32_t)(draw_x + width) > (int32_t)right) {
            draw_x = x;
            draw_y += height;
        }
        if ((int32_t)(draw_y + height) > (int32_t)bottom)
            break;

        Rle_FillClippedRuns((int32_t)draw_x, (int32_t)draw_y, (const uint8_t *)glyph,
                  0, 0, width, height, colour);
        draw_x += width;
    }

    return vtable->Unlock(surface, g_backPixels);
}

/* 0x44b920 */
uint32_t AM_FASTCALL Rle_DrawText_44b920(int32_t x, int32_t y, const char *text, uint32_t font_index, const struct tagSIZE *bounds, uint32_t colour)
{
    AM_TRACE(0x44b920);
    const struct GlyphOffsetTable *font =
        ((const struct GlyphOffsetTable *const *)(uintptr_t)g_6975e0)[font_index];
    int32_t max_width = bounds ? bounds->cx : 0x270 - x;
    int32_t max_height = bounds ? bounds->cy : 0x1e0 - y;
    int32_t length = 0;
    while (text[length] != '\0')
        ++length;
    int32_t draw_x = x;
    int32_t draw_y = y;
    int32_t first = (length >= 2 && text[0] == '#') ? 2 : 0;
    for (int32_t i = first; i < length; ++i) {
        int8_t ch = (int8_t)text[i];
        if (ch < 0x20) {
            colour = ((const uint8_t *)a_4be030)[ch];
            continue;
        }
        const struct GlyphHeader *glyph = (const struct GlyphHeader *)
            ((const uint8_t *)font + font->glyph_offsets[ch - 0x20]);
        int32_t width = glyph->width;
        int32_t height = glyph->height;
        if (draw_x + width > max_width + x) {
            draw_x = x;
            draw_y += height;
        }
        if (draw_y + height > max_height + y)
            return (uint32_t)(uintptr_t)glyph;
        Rle_FillClippedRuns(draw_x, draw_y, (const uint8_t *)glyph, 0, 0, width, height, colour);
        draw_x += width;
    }
    return length;
}

struct Result44ba60 {
    uint32_t width;
    uint32_t line_height;
};

/* 0x44ba60 */
uint32_t AM_FASTCALL Font_MeasureString(char *text, int32_t font_index, void *result)
{
    AM_TRACE(0x44ba60);
    uint32_t font_base = AM_AT(uint32_t, (uintptr_t)g_6975e0 +
                               (uint32_t)font_index * sizeof(uint32_t));
    uint32_t width = 0;

    for (char *cursor = text; *(uint8_t *)cursor != 0; ++cursor) {
        uint8_t ch = *(uint8_t *)cursor;
        if ((int8_t)ch >= 0x1f) {
            uint16_t glyph_offset = AM_AT(uint16_t,
                font_base + (int32_t)(int8_t)ch * 2 - 0x40);
            width += AM_AT(uint16_t, font_base + glyph_offset);
        }
    }

    if (result != NULL) {
        struct Result44ba60 *output = (struct Result44ba60 *)(result);
        output->width = width;
        output->line_height =
            AM_AT(uint16_t, font_base +
                 AM_AT(uint16_t, font_base + 2) + 2);
    }
    return width;
}

/* 0x44bac0 */
void * ObjUntyped::fn_44bac0(uint8_t arg_2, int32_t arg_3)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x44bac0);

    uint8_t *out = (uint8_t *)arg_1;
    out[0] = arg_2;
    out[1] = (uint8_t)arg_3;
    out += 2;

    uint32_t loc_6c[4] = {0x6c, 0, 0, 0};
    uint32_t loc_24 = 2;
    uint32_t *g_4e2e4c_ptr = (uint32_t *)g_4e2e4c;
    int32_t ret = ((int32_t (__stdcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))g_4e2e4c_ptr[0x64/4])(
        (uint32_t)g_4e2e4c, 0, (uint32_t)&loc_24, 1, 0);
    if (ret != 0) {
        return (void *)2;
    }

    uint8_t *buf = (uint8_t *)loc_24;
    int32_t stride = loc_6c[0];
    uint8_t pattern = buf[stride * arg_3];
    uint8_t *p = buf;
    uint8_t *out_cur = out;

    if (arg_3 > 0) {
        do {
            uint8_t *end = p + stride;
            uint8_t *cur = p;
            int32_t count = 0;

            while (cur < end && *cur == pattern && count < 0xfe) {
                cur++;
                count++;
            }
            *out_cur = (uint8_t)count;
            out_cur++;

            count = 0;
            while (cur < end && *cur != pattern && count < 0xfe) {
                cur++;
                count++;
            }
            *out_cur = (uint8_t)count;
            out_cur++;

            while (cur != end) {
                count = 0;
                while (cur < end && *cur == pattern && count < 0xfe) {
                    cur++;
                    count++;
                }
                *out_cur = (uint8_t)count;
                out_cur++;

                count = 0;
                while (cur < end && *cur != pattern && count < 0xfe) {
                    cur++;
                    count++;
                }
                *out_cur = (uint8_t)count;
                out_cur++;

                cur += stride;
            }

            *out_cur = 0xff;
            out_cur++;

            p += stride;
            arg_3--;
        } while (arg_3 != 0);
    }

    uint8_t *fill_start = buf;
    int32_t loop_count = 0x19;
    do {
        uint8_t *fill_cur = fill_start;
        int32_t i = 6;
        uint32_t val = (pattern << 24) | (pattern << 16) | (pattern << 8) | pattern;
        while (i > 0) {
            *(uint32_t *)fill_cur = val;
            fill_cur += 4;
            i--;
        }
        *fill_cur = pattern;
        fill_cur++;
        fill_start += stride;
        loop_count--;
    } while (loop_count != 0);

    ((void (__stdcall *)(uint32_t, uint32_t))g_4e2e4c_ptr[0x80/4])((uint32_t)g_4e2e4c, (uint32_t)buf);

    return (void *)2;
}

#define COBJMACROS

typedef struct {
    uint16_t width;
    uint16_t height;
    uint16_t row_offsets[];
} SpriteRunHeader44bc00;

typedef struct {
    uint32_t fill_words[6];
    uint8_t last_pixel;
} SurfaceFillRow44bc00;

/* 0x44bc00 */
int32_t ObjUntyped::Glyph_RleEncodeFromSurface(uint32_t width, int32_t height)
{
    void * output = (void *)this;
    AM_TRACE(0x44bc00);

    volatile SpriteRunHeader44bc00 *header = (volatile SpriteRunHeader44bc00 *)(output);
    uint32_t size = 4u + 2u * (uint32_t)height;
    header->width = (uint16_t)width;
    header->height = (uint16_t)height;

    DDSURFACEDESC desc;
    desc.dwSize = sizeof(desc);
    if (IDirectDrawSurface_Lock(g_backSurface, NULL, &desc, DDLOCK_WAIT, NULL) != DD_OK)
        return (int32_t)size;

    uint8_t *surface = (unsigned char *)(desc.lpSurface);
    uint8_t background = surface[100 * (uintptr_t)desc.lPitch];

    for (int32_t row = 0; row < height; ++row) {
        uintptr_t pixel = (uintptr_t)surface + (uintptr_t)row * desc.lPitch;
        uintptr_t end = pixel + width;
        header->row_offsets[row] = (uint16_t)size;
        do {
            uint8_t matching = 0;
            while (pixel < end && *(const uint8_t *)pixel == background && matching < 254) {
                ++pixel;
                ++matching;
            }
            ((uint8_t *)output)[size++] = matching;

            uint8_t different = 0;
            while (pixel < end && *(const uint8_t *)pixel != background && different < 254) {
                ++pixel;
                ++different;
            }
            ((uint8_t *)output)[size++] = different;
        } while (pixel != end);
    }

    uint32_t fill_word = 0x01010101u * background;
    uintptr_t fill_row = (uintptr_t)surface;
    for (int row = 0; row < 25; ++row) {
        volatile SurfaceFillRow44bc00 *pixels = (volatile SurfaceFillRow44bc00 *)(uintptr_t)fill_row;
        for (int word = 0; word < 6; ++word)
            pixels->fill_words[word] = fill_word;
        pixels->last_pixel = background;
        fill_row += desc.lPitch;
    }

    IDirectDrawSurface_Unlock(g_backSurface, surface);
    return (int32_t)size;
}

/* 0x44bd60 */
uint32_t ObjUntyped::Text_BuildGlyphTable(void)
{
    uint32_t font_id = (uint32_t)this;
    AM_TRACE(0x44bd60);

    Surface_ColorFillBlt(g_backSurface, g_4e9f40);

    uint8_t *buf = (uint8_t *)(uintptr_t)lib_malloc(0x8000);
    uint16_t *offsets = (uint16_t *)buf;
    uint8_t *out = buf + 0xc0;

    for (int ch = 0x20; ch < 0x80; ch++) {
        char str[8];
        SIZE size;

        offsets[ch - 0x20] = (uint16_t)(out - buf);
        lib_sprintf(str, s_4be050, (int)(int8_t)ch);
        Gfx_DrawText(g_backSurface, 0, 0, str, (int32_t)font_id, &size);
        out += ((struct ObjUntyped *)(out))->Glyph_RleEncodeFromSurface((uint32_t)size.cx, (int32_t)size.cy);
    }

    uint32_t total_size = (uint32_t)(out - buf);
    void *final_buf = (void *)(uintptr_t)lib_malloc(total_size);
    void **table = (void **)(uintptr_t)g_6975e0;
    table[g_6975dc] = final_buf;
    memcpy(table[g_6975dc], buf, total_size);
    lib_free(buf);

    uint32_t count = g_6975dc + 1;
    g_6975dc = count;
    return count;
}

/* 0x44be60 */
uint32_t PtrArray6975e0_FreeAllAndReset(void)
{
    AM_TRACE(0x44be60);
    uint32_t count;
    count = g_6975dc;
    uint32_t * ptr;
    ptr = (uint32_t *)g_6975e0;
    uint32_t i;
    i = 0;

    if ((int32_t)count <= 0) {
        goto	skip_loop;
    }

    do {
        uint32_t item;
        item = ptr[i];
        if (item != 0) {
            lib_free((void *)item);
        }
        i++;
        ptr[i - 1] = 0;
    } while (i < count);

skip_loop:
    if (g_6975e0 != 0) {
        lib_free((void *)g_6975e0);
        g_6975e0 = 0;
    }
    g_6975dc = 0;
    return 0;
}

/* 0x44bed0 */
uint32_t Text_InitGlyphTables(void)
{
    AM_TRACE(0x44bed0);
    PtrArray6975e0_FreeAllAndReset();
    ((struct ObjUntyped *)(1))->Set_g_4b2878_ToTwoMinusEcxNonzero_413a20();
    g_6975e0 = lib_malloc(0xc);
    ((struct ObjUntyped *)(3))->Text_BuildGlyphTable();
    ((struct ObjUntyped *)(2))->Text_BuildGlyphTable();
    ((struct ObjUntyped *)(7))->Text_BuildGlyphTable();
    return 0;
}
