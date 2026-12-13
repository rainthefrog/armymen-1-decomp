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

/* 0x44b740 */
int32_t AM_FASTCALL Font_FindGlyph(int32_t font_index, char character)
{
    uint32_t entry = AM_AT(uint32_t, (uintptr_t)g_glyphTables +
                           (int32_t)font_index * sizeof(uint32_t));
    uint16_t value = AM_AT(uint16_t, (uintptr_t)entry +
                           (int32_t)(int8_t)character * sizeof(uint16_t) - 0x40);
    return (int32_t)(entry + value);
}

/* 0x44b760 */
int32_t AM_FASTCALL Text_DrawWrappedTextOnSurface(struct IDirectDrawSurface *surface, int32_t origin_x, int32_t origin_y, const char *input_text, uint32_t font_index, const struct tagSIZE *bounds, uint32_t colour)
{
    DDSURFACEDESC surface_desc;
    surface_desc.dwSize = sizeof(surface_desc);
    const IDirectDrawSurfaceVtbl *surface_vtable = surface->lpVtbl;
    HRESULT lock_status = surface_vtable->Lock(surface, NULL, &surface_desc, DDLOCK_WAIT, NULL);
    const struct GlyphOffsetTable *font =
        ((const struct GlyphOffsetTable *const volatile *)(uintptr_t)g_glyphTables)[font_index];
    if (lock_status != 0)
        return lock_status;

    g_lockedMapPixels = (unsigned char *)(surface_desc.lpSurface);
    g_backPitch = surface_desc.lPitch;

    uint32_t right_edge = bounds ? (uint32_t)origin_x + bounds->cx : 0x270;
    uint32_t bottom_edge = bounds ? (uint32_t)origin_y + bounds->cy : 0x1e0;
    uint32_t draw_x = origin_x;
    uint32_t draw_y = origin_y;
    int32_t text_length = 0;
    while (input_text[text_length] != '\0')
        ++text_length;

    int32_t first_index = (text_length >= 2 && input_text[0] == '#') ? 2 : 0;

    for (int32_t i = first_index; i < text_length; ++i) {
        uint8_t character = (uint8_t)input_text[i];
        if (character < 0x20) {
            colour = ((const uint8_t *)g_textColorTable)[character];
            continue;
        }

        const struct GlyphHeader *glyph = (const struct GlyphHeader *)
            ((const uint8_t *)font + font->glyph_offsets[character - 0x20]);
        uint32_t glyph_width = glyph->width;
        uint32_t glyph_height = glyph->height;
        if ((int32_t)(draw_x + glyph_width) > (int32_t)right_edge) {
            draw_x = origin_x;
            draw_y += glyph_height;
        }
        if ((int32_t)(draw_y + glyph_height) > (int32_t)bottom_edge)
            break;

        Rle_FillMaskedPixels((int32_t)draw_x, (int32_t)draw_y, (const uint8_t *)glyph,
                  0, 0, glyph_width, glyph_height, colour);
        draw_x += glyph_width;
    }

    return surface_vtable->Unlock(surface, g_lockedMapPixels);
}

/* 0x44b920 */
uint32_t AM_FASTCALL Text_DrawWrappedText(int32_t origin_x, int32_t origin_y, const char *input_text, uint32_t font_index, const struct tagSIZE *bounds, uint32_t colour)
{
    const struct GlyphOffsetTable *font =
        ((const struct GlyphOffsetTable *const *)(uintptr_t)g_glyphTables)[font_index];
    int32_t max_width = bounds ? bounds->cx : 0x270 - origin_x;
    int32_t max_height = bounds ? bounds->cy : 0x1e0 - origin_y;
    int32_t text_length = 0;
    while (input_text[text_length] != '\0')
        ++text_length;
    int32_t draw_x = origin_x;
    int32_t draw_y = origin_y;
    int32_t first_index = (text_length >= 2 && input_text[0] == '#') ? 2 : 0;
    for (int32_t i = first_index; i < text_length; ++i) {
        int8_t character = (int8_t)input_text[i];
        if (character < 0x20) {
            colour = ((const uint8_t *)g_textColorTable)[character];
            continue;
        }
        const struct GlyphHeader *glyph = (const struct GlyphHeader *)
            ((const uint8_t *)font + font->glyph_offsets[character - 0x20]);
        int32_t glyph_width = glyph->width;
        int32_t glyph_height = glyph->height;
        if (draw_x + glyph_width > max_width + origin_x) {
            draw_x = origin_x;
            draw_y += glyph_height;
        }
        if (draw_y + glyph_height > max_height + origin_y)
            return (uint32_t)(uintptr_t)glyph;
        Rle_FillMaskedPixels(draw_x, draw_y, (const uint8_t *)glyph, 0, 0, glyph_width, glyph_height, colour);
        draw_x += glyph_width;
    }
    return text_length;
}

struct Result44ba60 {
    uint32_t width;
    uint32_t line_height;
};

/* 0x44ba60 */
uint32_t AM_FASTCALL Font_MeasureText(char *input_text, int32_t font_index, void *measurement)
{
    uint32_t font_base = AM_AT(uint32_t, (uintptr_t)g_glyphTables +
                               (uint32_t)font_index * sizeof(uint32_t));
    uint32_t text_width = 0;

    for (char *cursor = input_text; *(uint8_t *)cursor != 0; ++cursor) {
        uint8_t character = *(uint8_t *)cursor;
        if ((int8_t)character >= 0x1f) {
            uint16_t glyph_offset = AM_AT(uint16_t,
                font_base + (int32_t)(int8_t)character * 2 - 0x40);
            text_width += AM_AT(uint16_t, font_base + glyph_offset);
        }
    }

    if (measurement != NULL) {
        struct Result44ba60 *output = (struct Result44ba60 *)(measurement);
        output->width = text_width;
        output->line_height =
            AM_AT(uint16_t, font_base +
                 AM_AT(uint16_t, font_base + 2) + 2);
    }
    return text_width;
}

/* 0x44bac0 */
void * ObjUntyped::Surface_EncodeTerminatedRuns(uint8_t header_byte, int32_t row_count)
{
    void * run_buffer = (void *)this;

    uint8_t *run_start = (uint8_t *)run_buffer;
    run_start[0] = header_byte;
    run_start[1] = (uint8_t)row_count;
    run_start += 2;

    uint32_t lock_words[4] = {0x6c, 0, 0, 0};
    uint32_t lock_pixel_word = 2;
    uint32_t *surface_dispatch = (uint32_t *)g_backSurfaceAddress;
    int32_t ret = ((int32_t (__stdcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))surface_dispatch[0x64/4])(
        (uint32_t)g_backSurfaceAddress, 0, (uint32_t)&lock_pixel_word, 1, 0);
    if (ret != 0) {
        return (void *)2;
    }

    uint8_t *surface_pixels = (uint8_t *)lock_pixel_word;
    int32_t row_pitch = lock_words[0];
    uint8_t background_colour = surface_pixels[row_pitch * row_count];
    uint8_t *scan_row = surface_pixels;
    uint8_t *run_output = run_start;

    if (row_count > 0) {
        do {
            uint8_t *row_end = scan_row + row_pitch;
            uint8_t *scan_pixel = scan_row;
            int32_t run_length = 0;

            while (scan_pixel < row_end && *scan_pixel == background_colour && run_length < 0xfe) {
                scan_pixel++;
                run_length++;
            }
            *run_output = (uint8_t)run_length;
            run_output++;

            run_length = 0;
            while (scan_pixel < row_end && *scan_pixel != background_colour && run_length < 0xfe) {
                scan_pixel++;
                run_length++;
            }
            *run_output = (uint8_t)run_length;
            run_output++;

            while (scan_pixel != row_end) {
                run_length = 0;
                while (scan_pixel < row_end && *scan_pixel == background_colour && run_length < 0xfe) {
                    scan_pixel++;
                    run_length++;
                }
                *run_output = (uint8_t)run_length;
                run_output++;

                run_length = 0;
                while (scan_pixel < row_end && *scan_pixel != background_colour && run_length < 0xfe) {
                    scan_pixel++;
                    run_length++;
                }
                *run_output = (uint8_t)run_length;
                run_output++;

                scan_pixel += row_pitch;
            }

            *run_output = 0xff;
            run_output++;

            scan_row += row_pitch;
            row_count--;
        } while (row_count != 0);
    }

    uint8_t *fill_row = surface_pixels;
    int32_t fill_rows = 0x19;
    do {
        uint8_t *fill_pixel = fill_row;
        int32_t fill_words = 6;
        uint32_t fill_word = (background_colour << 24) | (background_colour << 16) | (background_colour << 8) | background_colour;
        while (fill_words > 0) {
            *(uint32_t *)fill_pixel = fill_word;
            fill_pixel += 4;
            fill_words--;
        }
        *fill_pixel = background_colour;
        fill_pixel++;
        fill_row += row_pitch;
        fill_rows--;
    } while (fill_rows != 0);

    ((void (__stdcall *)(uint32_t, uint32_t))surface_dispatch[0x80/4])((uint32_t)g_backSurfaceAddress, (uint32_t)surface_pixels);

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
int32_t ObjUntyped::Glyph_EncodeRuns(uint32_t glyph_width, int32_t glyph_height)
{
    void * run_buffer = (void *)this;

    volatile SpriteRunHeader44bc00 *run_header = (volatile SpriteRunHeader44bc00 *)(run_buffer);
    uint32_t encoded_size = 4u + 2u * (uint32_t)glyph_height;
    run_header->width = (uint16_t)glyph_width;
    run_header->height = (uint16_t)glyph_height;

    DDSURFACEDESC surface_desc;
    surface_desc.dwSize = sizeof(surface_desc);
    if (IDirectDrawSurface_Lock(g_backSurface, NULL, &surface_desc, DDLOCK_WAIT, NULL) != DD_OK)
        return (int32_t)encoded_size;

    uint8_t *surface_pixels = (unsigned char *)(surface_desc.lpSurface);
    uint8_t background_colour = surface_pixels[100 * (uintptr_t)surface_desc.lPitch];

    for (int32_t row = 0; row < glyph_height; ++row) {
        uintptr_t scan_pixel = (uintptr_t)surface_pixels + (uintptr_t)row * surface_desc.lPitch;
        uintptr_t row_end = scan_pixel + glyph_width;
        run_header->row_offsets[row] = (uint16_t)encoded_size;
        do {
            uint8_t background_run = 0;
            while (scan_pixel < row_end && *(const uint8_t *)scan_pixel == background_colour && background_run < 254) {
                ++scan_pixel;
                ++background_run;
            }
            ((uint8_t *)run_buffer)[encoded_size++] = background_run;

            uint8_t foreground_run = 0;
            while (scan_pixel < row_end && *(const uint8_t *)scan_pixel != background_colour && foreground_run < 254) {
                ++scan_pixel;
                ++foreground_run;
            }
            ((uint8_t *)run_buffer)[encoded_size++] = foreground_run;
        } while (scan_pixel != row_end);
    }

    uint32_t fill_word = 0x01010101u * background_colour;
    uintptr_t fill_row = (uintptr_t)surface_pixels;
    for (int row = 0; row < 25; ++row) {
        volatile SurfaceFillRow44bc00 *row_pixels = (volatile SurfaceFillRow44bc00 *)(uintptr_t)fill_row;
        for (int word = 0; word < 6; ++word)
            row_pixels->fill_words[word] = fill_word;
        row_pixels->last_pixel = background_colour;
        fill_row += surface_desc.lPitch;
    }

    IDirectDrawSurface_Unlock(g_backSurface, surface_pixels);
    return (int32_t)encoded_size;
}

/* 0x44bd60 */
uint32_t ObjUntyped::Font_BuildGlyphTable(void)
{
    uint32_t font_id = (uint32_t)this;

    Surface_FillColor(g_backSurface, g_glyphBackgroundColor);

    uint8_t *build_buffer = (uint8_t *)(uintptr_t)lib_malloc(0x8000);
    uint16_t *glyph_offsets = (uint16_t *)build_buffer;
    uint8_t *glyph_output = build_buffer + 0xc0;

    for (int ch = 0x20; ch < 0x80; ch++) {
        char glyph_text[8];
        SIZE glyph_size;

        glyph_offsets[ch - 0x20] = (uint16_t)(glyph_output - build_buffer);
        lib_sprintf(glyph_text, g_glyphTextFormat, (int)(int8_t)ch);
        Text_DrawOnSurface(g_backSurface, 0, 0, glyph_text, (int32_t)font_id, &glyph_size);
        glyph_output += ((struct ObjUntyped *)(glyph_output))->Glyph_EncodeRuns((uint32_t)glyph_size.cx, (int32_t)glyph_size.cy);
    }

    uint32_t table_size = (uint32_t)(glyph_output - build_buffer);
    void *glyph_table = (void *)(uintptr_t)lib_malloc(table_size);
    void **glyph_tables = (void **)(uintptr_t)g_glyphTables;
    glyph_tables[g_glyphTableCount] = glyph_table;
    memcpy(glyph_tables[g_glyphTableCount], build_buffer, table_size);
    lib_free(build_buffer);

    uint32_t table_count = g_glyphTableCount + 1;
    g_glyphTableCount = table_count;
    return table_count;
}

/* 0x44be60 */
uint32_t Font_FreeGlyphTables(void)
{
    uint32_t table_count;
    table_count = g_glyphTableCount;
    uint32_t * glyph_tables;
    glyph_tables = (uint32_t *)g_glyphTables;
    uint32_t table_index;
    table_index = 0;

    if ((int32_t)table_count <= 0) {
        goto	skip_loop;
    }

    do {
        uint32_t glyph_table;
        glyph_table = glyph_tables[table_index];
        if (glyph_table != 0) {
            lib_free((void *)glyph_table);
        }
        table_index++;
        glyph_tables[table_index - 1] = 0;
    } while (table_index < table_count);

skip_loop:
    if (g_glyphTables != 0) {
        lib_free((void *)g_glyphTables);
        g_glyphTables = 0;
    }
    g_glyphTableCount = 0;
    return 0;
}

/* 0x44bed0 */
uint32_t Font_InitGlyphTables(void)
{
    Font_FreeGlyphTables();
    ((struct ObjUntyped *)(1))->Text_SetTransparentBackground();
    g_glyphTables = lib_malloc(0xc);
    ((struct ObjUntyped *)(3))->Font_BuildGlyphTable();
    ((struct ObjUntyped *)(2))->Font_BuildGlyphTable();
    return (uint32_t)((struct ObjUntyped *)(7))->Font_BuildGlyphTable();
}
