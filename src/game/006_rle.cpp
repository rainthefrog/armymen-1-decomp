#include <windows.h>
#include <math.h>
#include <string.h>
#include <stdarg.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "point_hit_test.h"
#include "imports.h"
#include "input.h"

#include "hybrid/006_rle.h"

/* 0x403f80 */
AM_FASTCALL void Bytes_CopyWithOptionalLookup(uint8_t *dst, const uint8_t *src, const uint8_t *remap, int32_t n)
{
    AM_TRACE(0x403f80);
    if (remap == NULL) {
        memcpy(dst, src, (uint32_t)n);
        return;
    }
    for (int32_t i = 0; i < n; i++)
        dst[i] = remap[src[i]];
}

/* 0x403fd0 */
AM_FASTCALL uint32_t PointHitTest_403fd0(uint32_t arg_1, uint32_t arg_2, void *arg_3)
{
    AM_TRACE(0x403fd0);
    const uint16_t x = (uint16_t)arg_1;
    const uint16_t y = (uint16_t)arg_2;
    const struct Obj403fd0 * image = (const struct Obj403fd0 *)arg_3;
    const uint8_t *run;
    uint16_t position = 0;

    if (x > image->x_bound || y > image->y_bound)
        return 0;

    run = (const uint8_t *)image + image->row_offsets[y];
    for (;;) {
        position = (uint16_t)(position + *run++);
        if (position > x)
            return 0;

        const uint8_t length = *run++;
        position = (uint16_t)(position + length);
        if (position >= x)
            return 1;

        run += length;
    }
}

/* 0x404040 */
AM_FASTCALL uint32_t Rle_HitTestPoint(uint32_t arg_1, uint32_t arg_2, void * arg_3)
{
    AM_TRACE(0x404040);
    uint16_t x = (uint16_t)arg_1;
    uint16_t y = (uint16_t)arg_2;
    uint16_t *img = (uint16_t *)arg_3;

    if (x > img[0] || y > img[1]) {
        return 0;
    }

    const uint8_t *p = (const uint8_t *)img + img[y + 2];
    uint16_t acc = 0;
    for (;;) {
        acc = (uint16_t)(acc + *p++);
        if (acc > x) {
            return 0;
        }
        uint8_t n = *p++;
        acc = (uint16_t)(acc + n);
        if (acc >= x) {
            return 1;
        }
        p += n;
    }
}

static void rle_draw(int32_t x, int32_t y, const uint8_t *data, uint32_t skip, int32_t row0,
                     uint32_t width, int32_t row1, int offset_bytes, const uint8_t *remap)
{
    uint8_t *row_dst = g_backPixels + y * g_backPitch + x;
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
AM_FASTCALL void Gfx_DrawRleSprite(int32_t x, int32_t y, const uint8_t *data, uint32_t skip,
                                   int32_t row0, uint32_t width, int32_t row1)
{
    AM_TRACE(0x4040c0);
    rle_draw(x, y, data, skip, row0, width, row1, 4, NULL);
}

/* 0x4041b0 */
AM_FASTCALL void Gfx_BlitRleRowsToScreenBuffer(int32_t x, int32_t y, const uint8_t *data, uint32_t skip,
                           int32_t row0, uint32_t width, int32_t row1)
{
    AM_TRACE(0x4041b0);
    rle_draw(x, y, data, skip, row0, width, row1, 2, NULL);
}

/* 0x4042a0 */
AM_FASTCALL void Gfx_DrawRleSpriteRemap(int32_t x, int32_t y, const uint8_t *data, uint32_t skip,
                           int32_t row0, uint32_t width, int32_t row1, const uint8_t *remap)
{
    AM_TRACE(0x4042a0);
    rle_draw(x, y, data, skip, row0, width, row1, 2, remap);
}

/* 0x404380 */
AM_STDCALL uint32_t fn_404380(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5)
{
    AM_TRACE(0x404380);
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
AM_FASTCALL void RemapBackBufferPixels(int32_t x, int32_t y, const uint8_t *shape, uint32_t left,
                           uint32_t first_row, uint32_t right, uint32_t end_row)
{
    AM_TRACE(0x404390);
    uint8_t *row_dst = g_backPixels + (uint32_t)(y * g_backPitch + x);
    uint32_t row = (uint32_t)shape + first_row * 2 + 4;
    uint32_t row_end = (uint32_t)shape + end_row * 2 + 4;
    for (; row_end > row; row += 2, row_dst += g_backPitch) {
        const uint8_t *src = shape + *(const uint16_t *)row;
        uint8_t *dst = row_dst;
        uint32_t pos = 0;
        if (pos >= right)
            continue;
        for (;;) {
            uint32_t skip = *src++;
            uint32_t end = pos + skip;
            if (pos >= left)
                dst += skip;
            else if (end >= left)
                dst += end - left;
            pos = end;
            if (pos >= right)
                break;
            uint32_t n = *src++;
            end = pos + n;
            if (n == 0 || end <= left) {
                pos = end;
                continue;
            }
            uint32_t start = pos < left ? left : pos;
            if (end > right)
                end = right;
            uint32_t count = end - start;
            pos = end;
            remap_run(dst, count, g_4e2440_table);
            dst += count;
        }
    }
}

/* 0x404610 */
AM_FASTCALL uint32_t Rle_FillShapeRunsUnclipped(int32_t arg_1, int32_t arg_2, int32_t arg_3, uint8_t arg_4)
{
    AM_TRACE(0x404610);
    int32_t esi = arg_1;
    int32_t ebx = g_4e2880;
    int32_t edx = ebx * arg_3;
    uint8_t ah = ((uint8_t *)esi)[1];
    edx += g_4e2444;
    esi += 2;
    edx += arg_2;
    int32_t edi = edx;
    int32_t ecx = 0;
    uint8_t al = (uint8_t)arg_2;

    do {
        do {
            ecx = ((uint8_t *)esi)[0];
            esi += 2;
            edi += ecx;
            ecx = ((uint8_t *)esi)[-1];
            for (int32_t i = 0; i < ecx; i++) {
                ((uint8_t *)edi)[i] = al;
            }
        } while (((uint8_t *)esi)[0] != 0xff);
        esi += 1;
        edx += ebx;
        ah -= 1;
        edi = edx;
    } while (ah != 0);

    return 0;
}

/* 0x404660 */
AM_FASTCALL void Rle_FillClippedRuns(int32_t x, int32_t y, const uint8_t *shape, uint32_t left,
                           uint32_t first_row, uint32_t right, uint32_t end_row, uint32_t colour)
{
    AM_TRACE(0x404660);
    uint8_t *row_dst = g_backPixels + (uint32_t)(y * g_backPitch + x);
    uint32_t row = (uint32_t)shape + first_row * 2 + 4;
    uint32_t row_end = (uint32_t)shape + end_row * 2 + 4;
    for (; row_end > row; row += 2, row_dst += g_backPitch) {
        const uint8_t *src = shape + *(const uint16_t *)row;
        uint8_t *dst = row_dst;
        uint32_t pos = 0;
        if (pos >= right)
            continue;
        for (;;) {
            uint32_t skip = *src++;
            uint32_t end = pos + skip;
            if (pos >= left)
                dst += skip;
            else if (end >= left)
                dst += end - left;
            pos = end;
            if (pos >= right)
                break;
            uint32_t n = *src++;
            end = pos + n;
            if (n == 0 || end <= left) {
                pos = end;
                continue;
            }
            uint32_t start = pos < left ? left : pos;
            if (end > right)
                end = right;
            uint32_t count = end - start;
            pos = end;
            memset(dst, (uint8_t)colour, count);
            dst += count;
        }
    }
}

/* 0x404730 */
AM_FASTCALL uint32_t Bitmap_EncodeRowRuns_Offsets32(const uint8_t *pixels, uint8_t **out, int32_t width,
                                                    int32_t height, int32_t unused, const uint8_t *remap)
{
    AM_TRACE(0x404730);
    uint32_t work[50000];
    uint8_t *base = (uint8_t *)work;
    uint32_t *row_table = &work[1];
    int32_t stride = (width + 3) & ~3;
    int32_t rows;
    const uint8_t *row;
    uint8_t transparent;
    uint8_t *dst;
    uint32_t size;
    int32_t i;

    (void)unused;
    if (height > 0) {
        row = pixels + (height - 1) * stride;
        stride = -stride;
        rows = height;
    } else {
        row = pixels;
        rows = -height;
    }

    base[0] = (uint8_t)width;
    base[1] = (uint8_t)(width >> 8);
    base[2] = (uint8_t)rows;
    base[3] = (uint8_t)(rows >> 8);

    transparent = *(const volatile uint8_t *)row;
    dst = (uint8_t *)&work[1 + rows];

    for (i = 0; i < rows; i++) {
        const uint8_t *src = row;
        const uint8_t *end = row + width;

        row_table[i] = (uint32_t)(dst - base);
        do {
            int32_t skip = 0;
            int32_t run = 0;

            while (src != end && *src == transparent && skip < 255) {
                src++;
                skip++;
            }
            *dst++ = (uint8_t)skip;

            while (src != end && *src != transparent && run < 255) {
                src++;
                run++;
            }
            *dst++ = (uint8_t)run;

            if (run > 0) {
                Bytes_CopyWithOptionalLookup(dst, src - run, remap, run);
                dst += run;
            }
        } while (src != end);
        row += stride;
    }

    size = (uint32_t)(dst - base);
    *out = (uint8_t *)(uintptr_t)lib_malloc(size);
    memcpy(*out, base, size);
    return size;
}

/* 0x404880 */
AM_FASTCALL uint32_t Bitmap_EncodeRowRuns_Offsets16(const uint8_t *bits, struct DibImage *out,
                                                 int32_t width, int32_t height, uint32_t unused,
                                                 const uint8_t *remap)
{
    AM_TRACE(0x404880);
    union {
        uint8_t bytes[200000];
        uint16_t words[100000];
    } stream;
    int32_t pitch = (int32_t)(((uint32_t)width + 3u) & ~3u);
    const uint8_t *src = bits;
    (void)unused;

    if (height > 0) {
        src += (int32_t)((uint32_t)(height - 1) * (uint32_t)pitch);
        pitch = (int32_t)(0u - (uint32_t)pitch);
    } else {
        height = (int32_t)(0u - (uint32_t)height);
    }

    stream.words[0] = (uint16_t)width;
    stream.words[1] = (uint16_t)height;
    uint8_t key = *(const volatile uint8_t *)src;
    uint16_t *row_offset = &stream.words[2];
    uint32_t data_offset = 4u + (uint32_t)height * 2u;
    uint8_t *dst = stream.bytes + data_offset;

    for (int32_t rows = height; rows > 0; --rows) {
        const uint8_t *row = src;
        const uint8_t *end = row + width;

        *row_offset++ = (uint16_t)(dst - stream.bytes);
        do {
            int32_t skip = 0;
            int32_t count = 0;

            while (src != end && *src == key && skip < 255) {
                ++src;
                ++skip;
            }
            *dst++ = (uint8_t)skip;

            while (src != end && *src != key && count < 255) {
                ++src;
                ++count;
            }
            *dst++ = (uint8_t)count;

            if (count > 0) {
                Bytes_CopyWithOptionalLookup(dst, src - count, remap, count);
                dst += count;
            }
        } while (src != end);

        if (rows > 1) {
            src = row + pitch;
        }
    }

    uint32_t size = (uint32_t)(dst - stream.bytes);
    void *buffer = (void *)(uintptr_t)lib_malloc(size);
    out->surface = buffer;
    memcpy(buffer, stream.bytes, size);
    return size;
}

/* 0x4049e0 */
AM_FASTCALL uint32_t Rows_CopyRunsWithLookup_4049e0(uint8_t *dst, const uint8_t *src, int32_t count,
                               const uint8_t *remap, uint32_t n)
{
    AM_TRACE(0x4049e0);

    const uint16_t *src_words = (const uint16_t *)src;
    uint16_t limit = src_words[0];

    memcpy(dst, src, n);

    if (remap != NULL && count > 0) {
        for (int32_t i = 0; i < count; i++) {
            const uint16_t *dst_words = (const uint16_t *)dst;
            uint8_t *p = dst + dst_words[2 + i];
            const uint8_t *q = src + src_words[2 + i];
            uint16_t sum = 0;

            if (limit != 0) {
                do {
                    sum += *p++;
                    uint8_t len = *p++;
                    q += 2;
                    if (sum >= limit) {
                        break;
                    }
                    if (len != 0) {
                        Bytes_CopyWithOptionalLookup(p, q, remap, (int32_t)len);
                        p += len;
                        q += len;
                        sum += len;
                    }
                } while (sum < limit);
            }
        }
    }

    return n;
}

/* 0x404ae0 */
AM_FASTCALL int32_t RunRows_Copy(char * arg_1, char * arg_2, int32_t arg_3, uint32_t arg_4, uint32_t arg_5)
{
    AM_TRACE(0x404ae0);
    char * esi;
    esi = arg_1;
    char * edi;
    edi = arg_2;
    int32_t ebp;
    ebp = 0;
    int32_t loc_4;
    loc_4 = 0;

    if (arg_3 <= 0) {
        goto	L_done;
    }

L_loop:
    {
        char al;
        al = *edi;
        ebp += 2;
        *esi = al;
        al = *(edi + 1);
        *(esi + 1) = al;
        esi += 2;
        edi += 2;

        if (al == 0) {
            goto	L_check_ff;
        }

        {
            int32_t ebx;
            ebx = (int8_t)al;
            ebp += ebx;
            Bytes_CopyWithOptionalLookup((uint8_t *)esi, (const uint8_t *)edi, (const uint8_t *)arg_4, ebx);
            esi += ebx;
            edi += ebx;
        }

L_check_ff:
        if (*edi == (char)0xff) {
            *esi = (char)0xff;
            esi++;
            edi++;
            loc_4++;
            ebp++;
        }
    }

    if (loc_4 < arg_3) {
        goto	L_loop;
    }

L_done:
    return ebp;
}

/* 0x404b50 */
AM_FASTCALL int32_t Bitmap_EncodeSkipLiteralRuns(void *dst_arg, void *src_arg, int32_t width,
                              uint32_t height_arg, uint32_t match_arg,
                              uint32_t remap_arg, uint32_t size)
{
    AM_TRACE(0x404b50);

    uint8_t *dst = (uint8_t *)dst_arg;
    const uint8_t *src = (const uint8_t *)src_arg;
    uint32_t match = match_arg;
    const uint8_t *remap = (const uint8_t *)remap_arg;
    int32_t stride = (width + 3) & ~3;
    int32_t rows;
    int32_t written = 0;

    if ((int32_t)height_arg <= 0) {
        rows = -(int32_t)height_arg;
    } else {
        rows = (int32_t)height_arg;
        src += (rows - 1) * stride;
        stride = -stride;
    }

    while (rows > 0) {
        const uint8_t *row_end = src + width;
        const uint8_t *p = src;
        do {
            uint8_t skip = 0;

            while (p != row_end && *p == match && skip < 0xfe) {
                ++p;
                ++skip;
            }
            *dst++ = skip;
            ++written;

            uint8_t literal_count = 0;
            const uint8_t *literal_src = p;
            while (p != row_end && *p != match && literal_count < 0xfe) {
                ++p;
                ++literal_count;
            }
            *dst++ = literal_count;
            ++written;

            if (literal_count != 0) {
                Bytes_CopyWithOptionalLookup(dst, literal_src, remap, literal_count);
                dst += literal_count;
                written += literal_count;
            }
        } while (p != row_end);

        *dst++ = 0xff;
        ++written;
        src += stride;
        --rows;
    }

    return written;
}
