#include <windows.h>
#include <math.h>
#include <string.h>
#include <stdarg.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "point_hit_test.h"
#include "imports.h"
#include "input.h"

/* 0x403f80 */
void AM_FASTCALL Pixels_CopyWithRemap(uint8_t *destination, const uint8_t *source, const uint8_t *remap, int32_t byte_count)
{
    if (remap == NULL) {
        memcpy(destination, source, (uint32_t)byte_count);
        return;
    }
    for (int32_t i = 0; i < byte_count; i++)
        destination[i] = remap[source[i]];
}

/* 0x403fd0 */
uint32_t AM_FASTCALL Rle_TestPointLongOffsets(uint32_t point_x, uint32_t point_y, void *sprite)
{
    const uint16_t x = (uint16_t)point_x;
    const uint16_t y = (uint16_t)point_y;
    const struct LongOffsetSprite * image = (const struct LongOffsetSprite *)sprite;
    const uint8_t *run;
    uint16_t column = 0;

    if (x > image->right || y > image->bottom)
        return 0;

    run = (const uint8_t *)image + image->row_offsets[y];
    for (;;) {
        column = (uint16_t)(column + *run++);
        if (column > x)
            return 0;

        const uint8_t literal_count = *run++;
        column = (uint16_t)(column + literal_count);
        if (column >= x)
            return 1;

        run += literal_count;
    }
}

/* 0x404040 */
uint32_t AM_FASTCALL Rle_TestPointShortOffsets(uint32_t point_x, uint32_t point_y, void *sprite)
{
    uint16_t x = (uint16_t)point_x;
    uint16_t y = (uint16_t)point_y;
    uint16_t *image = (uint16_t *)sprite;

    if (x > image[0] || y > image[1]) {
        return 0;
    }

    const uint8_t *run = (const uint8_t *)image + image[y + 2];
    uint16_t column = 0;
    for (;;) {
        column = (uint16_t)(column + *run++);
        if (column > x) {
            return 0;
        }
        uint8_t literal_count = *run++;
        column = (uint16_t)(column + literal_count);
        if (column >= x) {
            return 1;
        }
        run += literal_count;
    }
}

static void rle_draw(int32_t x, int32_t y, const uint8_t *data, uint32_t skip, int32_t row0,
                     uint32_t width, int32_t row1, int offset_bytes, const uint8_t *remap)
{
    uint8_t *row_dst = g_lockedMapPixels + y * g_backPitch + x;
    const uint8_t *row = data + 4 + row0 * offset_bytes;
    const uint8_t *end = data + 4 + row1 * offset_bytes;
    for (; row < end; row += offset_bytes, row_dst += g_backPitch) {
        uint32_t offset = offset_bytes == 4 ? *(const uint32_t *)row : *(const uint16_t *)row;
        const uint8_t *src = data + offset;
        uint8_t *dst = row_dst;
        uint32_t pos = 0;
        for (;;) {
            if (pos >= width)
                break;
            uint32_t n = *src++;
            if (pos >= skip)
                dst += n;
            else if (pos + n >= skip)
                dst += pos + n - skip;
            pos += n;
            if (pos >= width)
                break;
            n = *src++;
            uint32_t stop = pos + n;
            if (n != 0 && stop > skip) {
                uint32_t clip = skip >= pos ? skip - pos : 0;
                uint32_t start = pos + clip;
                if (stop > width)
                    stop = width;
                uint32_t cnt = stop - start;
                src += clip;
                if (remap == NULL) {
                    memcpy(dst, src, cnt);
                } else {
                    for (uint32_t i = 0; i < cnt; i++)
                        dst[i] = remap[src[i]];
                }
                dst += cnt;
                src += cnt;
                pos += clip + cnt;
            } else {
                pos += n;
                src += n;
            }
        }
    }
}

/* 0x4040c0 */
void AM_FASTCALL Rle_BlitLongOffsets(int32_t x, int32_t y, const uint8_t *sprite, uint32_t left, int32_t first_row, uint32_t right, int32_t end_row)
{
    rle_draw(x, y, sprite, left, first_row, right, end_row, 4, NULL);
}

/* 0x4041b0 */
void AM_FASTCALL Rle_BlitShortOffsets(int32_t x, int32_t y, const uint8_t *sprite, uint32_t left, int32_t first_row, uint32_t right, int32_t end_row)
{
    rle_draw(x, y, sprite, left, first_row, right, end_row, 2, NULL);
}

/* 0x4042a0 */
void AM_FASTCALL Rle_BlitRemappedShortOffsets(int32_t x, int32_t y, const uint8_t *sprite, uint32_t left, int32_t first_row, uint32_t right, int32_t end_row, const uint8_t *remap)
{
    rle_draw(x, y, sprite, left, first_row, right, end_row, 2, remap);
}

/* 0x404380 */
uint32_t AM_STDCALL RleSprites_NopRet20(uint32_t unused_arg1, uint32_t unused_arg2, uint32_t unused_arg3, uint32_t unused_arg4, uint32_t unused_arg5)
{
    return 0x14;
}

static void remap_run(uint8_t *p, uint32_t n, const uint8_t *t)
{
    uint8_t *q = (uint8_t *)((uint32_t)p & ~3u);
    switch ((uint32_t)p & 3) {
    case 1:
        if (n == 1) {
            q[1] = t[q[1]];
            return;
        }
        if (n == 2) {
            uint8_t b1 = q[1], b2 = q[2];
            q[1] = t[b2];
            q[2] = t[b1];
            return;
        }
        q[1] = t[q[1]]; q[2] = t[q[2]]; q[3] = t[q[3]];
        n -= 3; q += 4;
        break;
    case 2:
        if (n == 1) {
            q[2] = t[q[2]];
            return;
        }
        q[2] = t[q[2]]; q[3] = t[q[3]];
        n -= 2; q += 4;
        break;
    case 3:
        q[3] = t[q[3]];
        n -= 1; q += 4;
        break;
    }
    for (uint32_t i = 0; i < n; i++)
        q[i] = t[q[i]];
}

/* 0x404390 */
void AM_FASTCALL Rle_RemapMaskedPixels(int32_t x, int32_t y, const uint8_t *mask, uint32_t left, uint32_t first_row, uint32_t right, uint32_t end_row)
{
    uint8_t *destination_row = g_lockedMapPixels + (uint32_t)(y * g_backPitch + x);
    uint32_t row_offset = (uint32_t)mask + first_row * 2 + 4;
    uint32_t end_offset = (uint32_t)mask + end_row * 2 + 4;
    for (; end_offset > row_offset; row_offset += 2, destination_row += g_backPitch) {
        const uint8_t *source_run = mask + *(const uint16_t *)row_offset;
        uint8_t *destination = destination_row;
        uint32_t column = 0;
        if (column >= right)
            continue;
        for (;;) {
            uint32_t skip_count = *source_run++;
            uint32_t run_end = column + skip_count;
            if (column >= left)
                destination += skip_count;
            else if (run_end >= left)
                destination += run_end - left;
            column = run_end;
            if (column >= right)
                break;
            uint32_t literal_count = *source_run++;
            run_end = column + literal_count;
            if (literal_count == 0 || run_end <= left) {
                column = run_end;
                continue;
            }
            uint32_t run_start = column < left ? left : column;
            if (run_end > right)
                run_end = right;
            uint32_t pixel_count = run_end - run_start;
            column = run_end;
            remap_run(destination, pixel_count, g_activeRemapTable);
            destination += pixel_count;
        }
    }
}

/* 0x404610 */
uint32_t AM_FASTCALL Rle_FillTerminatedMask(int32_t mask, int32_t x_and_color, int32_t y, uint8_t unused_arg)
{
    int32_t source_run = mask;
    int32_t pitch = g_backPitchWord;
    int32_t destination_row = pitch * y;
    uint8_t rows_remaining = ((uint8_t *)source_run)[1];
    destination_row += g_lockedMapPixelAddress;
    source_run += 2;
    destination_row += x_and_color;
    int32_t destination = destination_row;
    int32_t run_count = 0;
    uint8_t color_index = (uint8_t)x_and_color;

    do {
        do {
            run_count = ((uint8_t *)source_run)[0];
            source_run += 2;
            destination += run_count;
            run_count = ((uint8_t *)source_run)[-1];
            for (int32_t i = 0; i < run_count; i++) {
                ((uint8_t *)destination)[i] = color_index;
            }
        } while (((uint8_t *)source_run)[0] != 0xff);
        source_run += 1;
        destination_row += pitch;
        rows_remaining -= 1;
        destination = destination_row;
    } while (rows_remaining != 0);

    return 0;
}

/* 0x404660 */
void AM_FASTCALL Rle_FillMaskedPixels(int32_t x, int32_t y, const uint8_t *mask, uint32_t left, uint32_t first_row, uint32_t right, uint32_t end_row, uint32_t color_index)
{
    uint8_t *destination_row = g_lockedMapPixels + (uint32_t)(y * g_backPitch + x);
    uint32_t row_offset = (uint32_t)mask + first_row * 2 + 4;
    uint32_t end_offset = (uint32_t)mask + end_row * 2 + 4;
    for (; end_offset > row_offset; row_offset += 2, destination_row += g_backPitch) {
        const uint8_t *source_run = mask + *(const uint16_t *)row_offset;
        uint8_t *destination = destination_row;
        uint32_t column = 0;
        if (column >= right)
            continue;
        for (;;) {
            uint32_t skip_count = *source_run++;
            uint32_t run_end = column + skip_count;
            if (column >= left)
                destination += skip_count;
            else if (run_end >= left)
                destination += run_end - left;
            column = run_end;
            if (column >= right)
                break;
            uint32_t literal_count = *source_run++;
            run_end = column + literal_count;
            if (literal_count == 0 || run_end <= left) {
                column = run_end;
                continue;
            }
            uint32_t run_start = column < left ? left : column;
            if (run_end > right)
                run_end = right;
            uint32_t pixel_count = run_end - run_start;
            column = run_end;
            memset(destination, (uint8_t)color_index, pixel_count);
            destination += pixel_count;
        }
    }
}

/* 0x404730 */
uint32_t AM_FASTCALL Rle_EncodeLongOffsets(const uint8_t *pixels, uint8_t **encoded_output, int32_t width, int32_t height, int32_t unused, const uint8_t *remap)
{
    uint32_t workspace[50000];
    uint8_t *stream = (uint8_t *)workspace;
    uint32_t *row_offsets = &workspace[1];
    int32_t pitch = (width + 3) & ~3;
    int32_t row_count;
    const uint8_t *row;
    uint8_t color_key;
    uint8_t *destination;
    uint32_t byte_count;
    int32_t row_index;

    (void)unused;
    if (height > 0) {
        row = pixels + (height - 1) * pitch;
        pitch = -pitch;
        row_count = height;
    } else {
        row = pixels;
        row_count = -height;
    }

    stream[0] = (uint8_t)width;
    stream[1] = (uint8_t)(width >> 8);
    stream[2] = (uint8_t)row_count;
    stream[3] = (uint8_t)(row_count >> 8);

    color_key = *(const volatile uint8_t *)row;
    destination = (uint8_t *)&workspace[1 + row_count];

    for (row_index = 0; row_index < row_count; row_index++) {
        const uint8_t *source = row;
        const uint8_t *row_end = row + width;

        row_offsets[row_index] = (uint32_t)(destination - stream);
        do {
            int32_t skip_count = 0;
            int32_t literal_count = 0;

            while (source != row_end && *source == color_key && skip_count < 255) {
                source++;
                skip_count++;
            }
            *destination++ = (uint8_t)skip_count;

            while (source != row_end && *source != color_key && literal_count < 255) {
                source++;
                literal_count++;
            }
            *destination++ = (uint8_t)literal_count;

            if (literal_count > 0) {
                Pixels_CopyWithRemap(destination, source - literal_count, remap, literal_count);
                destination += literal_count;
            }
        } while (source != row_end);
        row += pitch;
    }

    byte_count = (uint32_t)(destination - stream);
    *encoded_output = (uint8_t *)(uintptr_t)lib_malloc(byte_count);
    memcpy(*encoded_output, stream, byte_count);
    return byte_count;
}

/* 0x404880 */
uint32_t AM_FASTCALL Rle_EncodeShortOffsets(const uint8_t *pixels, struct ConvertedBitmap *image, int32_t width, int32_t height, uint32_t unused, const uint8_t *remap)
{
    union {
        uint8_t bytes[200000];
        uint16_t words[100000];
    } stream;
    int32_t pitch = (int32_t)(((uint32_t)width + 3u) & ~3u);
    const uint8_t *source = pixels;
    (void)unused;

    if (height > 0) {
        source += (int32_t)((uint32_t)(height - 1) * (uint32_t)pitch);
        pitch = (int32_t)(0u - (uint32_t)pitch);
    } else {
        height = (int32_t)(0u - (uint32_t)height);
    }

    stream.words[0] = (uint16_t)width;
    stream.words[1] = (uint16_t)height;
    uint8_t color_key = *(const volatile uint8_t *)source;
    uint16_t *row_offset = &stream.words[2];
    uint32_t run_offset = 4u + (uint32_t)height * 2u;
    uint8_t *destination = stream.bytes + run_offset;

    for (int32_t rows = height; rows > 0; --rows) {
        const uint8_t *row = source;
        const uint8_t *row_end = row + width;

        *row_offset++ = (uint16_t)(destination - stream.bytes);
        do {
            int32_t skip_count = 0;
            int32_t literal_count = 0;

            while (source != row_end && *source == color_key && skip_count < 255) {
                ++source;
                ++skip_count;
            }
            *destination++ = (uint8_t)skip_count;

            while (source != row_end && *source != color_key && literal_count < 255) {
                ++source;
                ++literal_count;
            }
            *destination++ = (uint8_t)literal_count;

            if (literal_count > 0) {
                Pixels_CopyWithRemap(destination, source - literal_count, remap, literal_count);
                destination += literal_count;
            }
        } while (source != row_end);

        if (rows > 1) {
            source = row + pitch;
        }
    }

    uint32_t byte_count = (uint32_t)(destination - stream.bytes);
    void *buffer = (void *)(uintptr_t)lib_malloc(byte_count);
    image->storage = buffer;
    memcpy(buffer, stream.bytes, byte_count);
    return byte_count;
}

/* 0x4049e0 */
uint32_t AM_FASTCALL Rle_CopyOffsetRowsWithRemap(uint8_t *destination, const uint8_t *source, int32_t row_count, const uint8_t *remap, uint32_t byte_count)
{

    const uint16_t *source_header = (const uint16_t *)source;
    uint16_t width = source_header[0];

    memcpy(destination, source, byte_count);

    if (remap != NULL && row_count > 0) {
        for (int32_t i = 0; i < row_count; i++) {
            const uint16_t *destination_header = (const uint16_t *)destination;
            uint8_t *destination_run = destination + destination_header[2 + i];
            const uint8_t *source_run = source + source_header[2 + i];
            uint16_t column = 0;

            if (width != 0) {
                do {
                    column += *destination_run++;
                    uint8_t literal_count = *destination_run++;
                    source_run += 2;
                    if (column >= width) {
                        break;
                    }
                    if (literal_count != 0) {
                        Pixels_CopyWithRemap(destination_run, source_run, remap, (int32_t)literal_count);
                        destination_run += literal_count;
                        source_run += literal_count;
                        column += literal_count;
                    }
                } while (column < width);
            }
        }
    }

    return byte_count;
}

/* 0x404ae0 */
int32_t AM_FASTCALL Rle_CopyTerminatedRows(char *destination, char *source, int32_t row_count, uint32_t remap, uint32_t unused_arg)
{
    char * destination_run;
    destination_run = destination;
    char * source_run;
    source_run = source;
    int32_t byte_count;
    byte_count = 0;
    int32_t rows_copied;
    rows_copied = 0;

    if (row_count <= 0) {
        goto	L_done;
    }

L_loop:
    {
        char run_byte;
        run_byte = *source_run;
        byte_count += 2;
        *destination_run = run_byte;
        run_byte = *(source_run + 1);
        *(destination_run + 1) = run_byte;
        destination_run += 2;
        source_run += 2;

        if (run_byte == 0) {
            goto	L_check_ff;
        }

        {
            int32_t literal_count;
            literal_count = (int8_t)run_byte;
            byte_count += literal_count;
            Pixels_CopyWithRemap((uint8_t *)destination_run, (const uint8_t *)source_run, (const uint8_t *)remap, literal_count);
            destination_run += literal_count;
            source_run += literal_count;
        }

L_check_ff:
        if (*source_run == (char)0xff) {
            *destination_run = (char)0xff;
            destination_run++;
            source_run++;
            rows_copied++;
            byte_count++;
        }
    }

    if (rows_copied < row_count) {
        goto	L_loop;
    }

L_done:
    return byte_count;
}

/* 0x404b50 */
int32_t AM_FASTCALL Rle_EncodeTerminatedRows(void *destination, void *source, int32_t width, uint32_t height, uint32_t color_key, uint32_t remap_table, uint32_t size)
{

    uint8_t *destination_run = (uint8_t *)destination;
    const uint8_t *source_row = (const uint8_t *)source;
    uint32_t transparent_index = color_key;
    const uint8_t *remap = (const uint8_t *)remap_table;
    int32_t pitch = (width + 3) & ~3;
    int32_t rows_remaining;
    int32_t bytes_written = 0;

    if ((int32_t)height <= 0) {
        rows_remaining = -(int32_t)height;
    } else {
        rows_remaining = (int32_t)height;
        source_row += (rows_remaining - 1) * pitch;
        pitch = -pitch;
    }

    while (rows_remaining > 0) {
        const uint8_t *row_end = source_row + width;
        const uint8_t *source_pixel = source_row;
        do {
            uint8_t skip_count = 0;

            while (source_pixel != row_end && *source_pixel == transparent_index && skip_count < 0xfe) {
                ++source_pixel;
                ++skip_count;
            }
            *destination_run++ = skip_count;
            ++bytes_written;

            uint8_t literal_count = 0;
            const uint8_t *literal_source = source_pixel;
            while (source_pixel != row_end && *source_pixel != transparent_index && literal_count < 0xfe) {
                ++source_pixel;
                ++literal_count;
            }
            *destination_run++ = literal_count;
            ++bytes_written;

            if (literal_count != 0) {
                Pixels_CopyWithRemap(destination_run, literal_source, remap, literal_count);
                destination_run += literal_count;
                bytes_written += literal_count;
            }
        } while (source_pixel != row_end);

        *destination_run++ = 0xff;
        ++bytes_written;
        source_row += pitch;
        --rows_remaining;
    }

    return bytes_written;
}
