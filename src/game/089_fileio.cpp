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

#include "hybrid/089_fileio.h"

/* 0x444030 */
uint32_t AM_FASTCALL File_ReadChecked(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6)
{
    AM_TRACE(0x444030);
    (void)arg_5;
    (void)arg_6;
    if (arg_3 == 0U || arg_2 == 0U) {
        return 0U;
    }
    return (lib_fread(arg_1, arg_2, arg_3, arg_4) == arg_3) ? 1U : 0U;
}

/* 0x444060 */
uint16_t AM_FASTCALL fn_444060(const uint8_t *base, uint32_t byte_offset)
{
    uint16_t result;

    AM_TRACE(0x444060);
    memcpy(&result, base + byte_offset, sizeof(result));
    return result;
}

/* 0x444070 */
uint32_t AM_FASTCALL fn_444070(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x444070);
    return *(uint32_t *)((char *)arg_2 + arg_1);
}

/* 0x444080 */
uint32_t ObjUntyped::File_ReadWordOrZero(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x444080);
    uint32_t local_var;
    int result;
    local_var = arg_1;
    result = lib_fread((unsigned int)(&local_var), 2, 1, arg_1);
    if (result != 1) {
        local_var = 0;
    }
    return local_var;
}

/* 0x4440b0 */
uint32_t ObjUntyped::File_ReadDwordOrZero(void)
{
    uint32_t this_arg = (uint32_t)this;
    AM_TRACE(0x4440b0);
    uint32_t local_value = this_arg;
    uint32_t read_count = lib_fread((unsigned int)(&local_value), 4, 1, this_arg);

    return (read_count == 1) ? local_value : 0;
}

/* 0x4440e0 */
uint32_t AM_FASTCALL Bitmap_LoadDibResource(void *arg_1, struct BitmapInfo256 *arg_2)
{
    struct BitmapInfo256 *resource;
    uint32_t palette_bytes;
    uint32_t image_size;
    void *pixels;

    AM_TRACE(0x4440e0);
    resource = (struct BitmapInfo256 *)(uintptr_t)
        imp_LockResource(imp_LoadResource(NULL, (HRSRC)arg_1));
    if (resource == NULL) {
        return 0;
    }

    memcpy(&arg_2->header, &resource->header, sizeof(arg_2->header));
    if (arg_2->header.biClrUsed == 0) {
        arg_2->header.biClrUsed =
            1u << (arg_2->header.biBitCount & 0x1fu);
    }

    palette_bytes = arg_2->header.biClrUsed * sizeof(RGBQUAD);
    memcpy(arg_2->palette, resource->palette, palette_bytes);

    image_size = arg_2->header.biSizeImage;
    if (image_size == 0) {
        image_size = (image_size & 0xffff0000u) |
            (uint32_t)arg_2->header.biBitCount;
        image_size >>= 3;
        image_size *= (uint32_t)arg_2->header.biHeight;
        image_size *= ((uint32_t)arg_2->header.biWidth + 3u) & 0xfcu;
    }

    pixels = (void *)(uintptr_t)lib_malloc(image_size);
    if (pixels == NULL) {
        return 0;
    }
    memcpy(pixels, &resource->palette[arg_2->header.biClrUsed], image_size);
    return (uint32_t)(uintptr_t)pixels;
}

/* 0x444190 */
int32_t AM_FASTCALL Bitmap_ReadFromFile(uint32_t file, struct BitmapInfo256 *info)
{
    AM_TRACE(0x444190);
    BITMAPFILEHEADER file_header;
    uint32_t file_pos = lib_ftell(file);
    uint32_t source = (uint32_t)(uintptr_t)s_4bcd08;

    File_ReadChecked((uint32_t)(uintptr_t)&file_header, 1, 14, file, source, 0xfd);
    File_ReadChecked((uint32_t)(uintptr_t)&info->header, 1, 40, file, source, 0xff);

    if (info->header.biClrUsed == 0) {
        info->header.biClrUsed = 1u << (info->header.biBitCount & 31u);
    }
    File_ReadChecked((uint32_t)(uintptr_t)info->palette, 1,
                     info->header.biClrUsed << 2, file, source, 0x10d);

    lib_fseek(file, file_pos + file_header.bfOffBits, 0);

    uint32_t size = info->header.biSizeImage;
    if (size == 0) {
        uint32_t width = (uint32_t)info->header.biWidth;
        uint32_t row_bytes;

        if (info->header.biBitCount == 8) {
            row_bytes = width + 3u;
        } else {
            row_bytes = (uint32_t)((int32_t)(width + 7u) / 8);
        }
        size = (row_bytes & ~3u) * (uint32_t)info->header.biHeight;
    }

    uint32_t pixels = lib_malloc(size);
    if (pixels != 0) {
        File_ReadChecked(pixels, 1, size, file, source, 0x127);
    }
    return (int32_t)pixels;
}

/* 0x444290 */
uint32_t AM_FASTCALL Bitmap_ReadAndConvertDib(uint32_t file, uint32_t output)
{
    AM_TRACE(0x444290);
    struct BitmapInfo256 info;
    int32_t pixels = Bitmap_ReadFromFile(file, &info);
    uint32_t result = 0;
    if (pixels != 0) {
        result = Bitmap_ConvertDib(&info, pixels, (struct DibImage *)output, NULL);
        lib_free((void *)pixels);
    }
    return result;
}

/* 0x4442d0 */
uint32_t AM_FASTCALL Bitmap_LoadFromFileName(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x4442d0);
    uint32_t file_handle;
    uint32_t result;

    file_handle = lib_fopen(arg_1, (uint32_t)a_4abaf8);
    if (file_handle != 0) {
        result = Bitmap_ReadFromFile(file_handle, (struct BitmapInfo256 *)(arg_2));
        lib_fclose(file_handle);
        return result;
    }

    return 0;
}

/* 0x444310 */
int32_t AM_FASTCALL Bitmap_LoadByName(const char *name, struct DibImage *output)
{
    AM_TRACE(0x444310);
    struct BitmapInfo256 info;
    HRSRC resource = imp_FindResourceA(NULL, name, (LPCSTR)RT_BITMAP);
    uintptr_t pixels;
    if (resource != NULL)
        pixels = Bitmap_LoadDibResource(resource, &info);
    else
        pixels = Bitmap_LoadFromFileName((uintptr_t)name, (uintptr_t)&info);

    if (pixels == 0)
        return 0;

    int32_t result = Bitmap_ConvertDib((struct BitmapInfo256 *)((intptr_t)&info), pixels, output, NULL);
    lib_free((void *)pixels);
    return result;
}

/* 0x444370 */
uint32_t AM_FASTCALL Bitmap_TestMaskBit_444370(int32_t arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4, int32_t arg_5)
{
    AM_TRACE(0x444370);
    int32_t sign = arg_2 < 0 ? -1 : 0;
    uint32_t magnitude = ((uint32_t)arg_2 ^ (uint32_t)sign) -
                         (uint32_t)sign;
    int32_t low = (int32_t)((magnitude & 7u) ^ (uint32_t)sign);
    uint32_t bit = (uint32_t)1 << ((uint32_t)(7 - (low - sign)) & 31u);
    int32_t bit_index = (int32_t)((uint32_t)arg_2 >> 3);
    uint32_t row = (uint32_t)arg_4 - (uint32_t)arg_3 - 1u;
    if (arg_2 < 0)
        bit_index |= (int32_t)(uint32_t)0xe0000000;
    uint8_t value = ((uint8_t *)(uintptr_t)(uint32_t)arg_1)[
        (uint32_t)bit_index + row * (uint32_t)arg_5];

    return bit & value;
}

#pragma pack(push, 1)
struct BitmapFileHeader4443b0 {
    uint8_t prefix[10];
    uint32_t data_offset;
};
#pragma pack(pop)

struct BitmapInfoHeader4443b0 {
    uint32_t header_size;
    uint32_t width;
    uint32_t height;
    uint16_t planes;
    uint16_t bit_count;
    uint32_t compression;
    uint32_t image_size;
    uint32_t x_pixels_per_meter;
    uint32_t y_pixels_per_meter;
    uint32_t colors_used;
    uint32_t colors_important;
};

struct BitmapRuns4443b0 {
    uint16_t width;
    uint16_t height;
    uint16_t row_offsets[];
};

/* 0x4443b0 */
uint32_t ObjUntyped::Bitmap_LoadRunLengthMask(void)
{
    uint32_t filename = (uint32_t)this;
    AM_TRACE(0x4443b0);
    struct BitmapFileHeader4443b0 file_header;
    struct BitmapInfoHeader4443b0 info;
    uint32_t palette[256];

    uint32_t file;
    file = lib_fopen(filename, (uint32_t)(uintptr_t)a_4abaf8);
    if (!file)
        return 0;

    uint32_t start;
    start = lib_ftell(file);
    uint32_t source;
    source = (uint32_t)(uintptr_t)s_4bcd08;
    File_ReadChecked((uint32_t)(uintptr_t)&file_header, 1, 14, file, source, 0x185);
    File_ReadChecked((uint32_t)(uintptr_t)&info, 1, 40, file, source, 0x186);
    if (info.planes != 1)
        goto	close_file;

    File_ReadChecked((uint32_t)(uintptr_t)palette, 1, info.colors_used * 4, file, source, 0x190);
    lib_fseek(file, start + file_header.data_offset, 0);

    uint32_t image_size;
    image_size = info.image_size;
    if (!image_size)
        goto	close_file;

    uint32_t pixels;
    pixels = lib_malloc(image_size);
    if (!pixels)
        goto	close_file;

    File_ReadChecked(pixels, 1, image_size, file, source, 0x1a2);
    lib_fclose((int32_t)file);

    uint32_t stride;
    stride = image_size / info.height;
    uint32_t runs_address;
    runs_address = lib_malloc(info.height * 80);
    if (!runs_address) {
        lib_free((void *)(uintptr_t)pixels);
        goto	close_file;
    }

    struct BitmapRuns4443b0 * runs;
    runs = (struct BitmapRuns4443b0 *)(uintptr_t)runs_address;
    runs->width = (uint16_t)info.width;
    runs->height = (uint16_t)info.height;

    uint32_t used;
    used = 4 + info.height * 2;
    uint8_t * bytes;
    bytes = (uint8_t *)runs;
    for (int32_t row = 0; row < (int32_t)info.height; ++row) {
        runs->row_offsets[row] = (uint16_t)used;
        int32_t column;
        column = 0;
        do {
            uint8_t clear;
            clear = 0;
            while (column < (int32_t)info.width && clear < 255 &&
                   Bitmap_TestMaskBit_444370((int32_t)pixels, column, row, (int32_t)info.height,
                             (int32_t)stride) == 0) {
                ++clear;
                ++column;
            }
            bytes[used++] = clear;

            uint8_t set;
            set = 0;
            while (column < (int32_t)info.width && set < 255 &&
                   Bitmap_TestMaskBit_444370((int32_t)pixels, column, row, (int32_t)info.height,
                             (int32_t)stride) != 0) {
                ++set;
                ++column;
            }
            bytes[used++] = set;
        } while (column < (int32_t)(info.width - 1u));
    }
    lib_free((void *)(uintptr_t)pixels);

    uint32_t result;
    result = lib_malloc(used);
    if (result) {
        uint8_t * destination;
        destination = (uint8_t *)(uintptr_t)result;
        for (uint32_t i = 0; i < used; ++i)
            destination[i] = bytes[i];
    }
    lib_free(runs);
    if (result)
        return result;

close_file:
    lib_fclose((int32_t)file);
    return 0;
}

/* 0x444650 */
uint32_t AM_FASTCALL LoadRunLengthMaskToThis30_444650(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x444650);
    uint32_t eax = ((struct ObjUntyped *)(arg_2))->Bitmap_LoadRunLengthMask();
    ((struct NetConnection *)arg_1)->field_0x030 = eax;
    return eax;
}

/* 0x444660 */
uint32_t AM_FASTCALL Image_ZeroAndLoadRunLengthMask_444660(struct Image *obj, const char *filename, const uint8_t *remap)
{
    volatile uint32_t *dwords;
    uint32_t i;
    const struct RunLengthMask *shadow;
    uint32_t width;
    uint32_t height;
    uint32_t half_w;
    uint32_t half_h;

    AM_TRACE(0x444660);

    dwords = (volatile uint32_t *)obj;
    for (i = 0; i < 0x12U; i++) {
        dwords[i] = 0;
    }
    obj->source_surface = NULL;
    LoadRunLengthMaskToThis30_444650((int32_t)(uintptr_t)obj, (uint32_t)(uintptr_t)filename);

    shadow = obj->shadow;
    if (shadow == NULL) {
        return 0;
    }

    obj->source_rect.top = 0;
    obj->source_rect.left = 0;
    width = shadow->field_0x000;
    obj->source_rect.right = (LONG)width;
    height = shadow->height;
    obj->source_rect.bottom = (LONG)height;
    obj->field_0x02c_words[0] = 0;

    half_w = width >> 1;
    half_h = height >> 1;
    obj->flags |= 0x20U;
    obj->field_0x028 = (int16_t)half_w;
    obj->field_0x02a = (int16_t)half_h;
    *(volatile uint16_t *)&obj->field_0x02c_words[1] = 0;
    obj->remap_table = remap;
    obj->renderer_selector = 3;

    return half_w;
}

/* 0x4446d0 */
uint32_t AM_FASTCALL Buffer_CopyRowsBottomUp(void *arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4)
{
    uint32_t dst;
    uint32_t src;
    int32_t quotient;
    int32_t remaining;

    AM_TRACE(0x4446d0);

    dst = (uint32_t)arg_1;
    src = (uint32_t)arg_2;
    quotient = arg_3 / arg_4;
    src += (uint32_t)(arg_4 - 1) * (uint32_t)quotient;

    if (arg_4 > 0) {
        remaining = arg_4;
        do {
            uint32_t dwords = (uint32_t)quotient >> 2;
            uint32_t bytes = (uint32_t)quotient & 3u;
            uint32_t i;

            for (i = 0; i < dwords; i++) {
                *(uint32_t *)(dst + i * 4u) =
                    *(uint32_t *)(src + i * 4u);
            }
            for (i = 0; i < bytes; i++) {
                *(uint8_t *)(dst + dwords * 4u + i) =
                    *(uint8_t *)(src + dwords * 4u + i);
            }

            dst += (uint32_t)quotient;
            src -= (uint32_t)quotient;
            remaining--;
        } while (remaining != 0);
    }

    return 1;
}

/* 0x444730 */
int32_t AM_FASTCALL Bitmap_LoadResourceOrFile(char *arg_1, struct NetConnection *arg_2, uint32_t *arg_3)
{
    void *resource;
    uint32_t bitmap;
    int32_t size;
    void *buffer;

    AM_TRACE(0x444730);
    *arg_3 = 0;
    resource = imp_FindResourceA(NULL, arg_1, (LPCSTR)2);
    if (resource != NULL) {
        bitmap = Bitmap_LoadDibResource(resource, (struct BitmapInfo256 *)(arg_2));
    } else {
        bitmap = Bitmap_LoadFromFileName((uint32_t)arg_1, (uint32_t)arg_2);
    }
    if (bitmap == 0) {
        return 0;
    }

    size = arg_2->field_0x014;
    if (size == 0) {
        return 0;
    }
    buffer = (void *)(uintptr_t)lib_malloc((uint32_t)size);
    if (buffer != NULL) {
        Buffer_CopyRowsBottomUp(buffer, bitmap, size, arg_2->field_0x008);
        *arg_3 = (uint32_t)size;
        lib_free((void *)(uintptr_t)bitmap);
    }
    return (int32_t)(uintptr_t)buffer;
}

/* 0x4447b0 */
uint32_t AM_FASTCALL Sprite_LoadBitmap(struct Image *obj, uint32_t name)
{
    uint32_t size;
    uint32_t dims[3];
    int32_t result;

    AM_TRACE(0x4447b0);

    result = Bitmap_LoadResourceOrFile((char *)(uintptr_t)name, (struct NetConnection *)((int32_t)(uintptr_t)dims), &size);
    obj->flags |= 0x40;
    obj->field_0x004 = (void *)(uintptr_t)result;
    if (result != 0) {
        if (dims[2] == (uint32_t)obj->source_rect.bottom &&
            dims[1] == (uint32_t)obj->source_rect.right) {
            return size;
        }
        lib_free((void *)(uintptr_t)result);
    }
    obj->flags &= 0xffbf;
    obj->field_0x004 = NULL;
    return 0;
}

/* 0x444820 */
uint32_t AM_FASTCALL File_ReadFirst16Bytes(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x444820);
    uint32_t result;
    uint32_t file_handle;
    int32_t arg2;
    int32_t arg3;

    arg2 = (int32_t)arg_2;
    arg3 = (int32_t)arg_1;
    file_handle = lib_fopen((unsigned int)(a_4abaf8), (unsigned int)(s_4bcd08));
    if (file_handle == 0) {
        result = 0;
    } else {
        File_ReadChecked(0x10, file_handle, (unsigned int)(s_4bcd08), 0x28d, arg2, arg3);
        lib_fclose(file_handle);
        result = 1;
    }
    return result;
}

/* 0x444870 */
void AM_FASTCALL Obj_StoreFirst16BytesOfFile(struct Image *obj, const char *filename)
{
    AM_TRACE(0x444870);
    uint8_t buf[0x10];
    int i;

    if (File_ReadFirst16Bytes((uint32_t)(uintptr_t)filename, (uint32_t)(uintptr_t)buf) == 0) {
        obj->flags &= (uint16_t)~0x0020;
        return;
    }

    obj->flags |= 0x0020;
    for (i = 0; i < 0x10; i++) {
        obj->file_header_dwords[i] = buf[i];
    }
}

struct Image4448c0Header {
    uint16_t width;
    uint16_t row_count;
};

struct Image4448c0Wide {
    struct Image4448c0Header header;
    uint32_t offsets[];
};

struct Image4448c0Narrow {
    struct Image4448c0Header header;
    uint16_t offsets[];
};

/* 0x4448c0 */
uint32_t AM_FASTCALL File_ReadBlockTranslateRunBytes(uint32_t stream, uint32_t size, uint32_t mode)
{
    AM_TRACE(0x4448c0);

    uint32_t buffer = lib_malloc(size);
    if (buffer == 0) {
        return 0;
    }
    if (lib_fread(buffer, size, 1, stream) != 1) {
        lib_free((void *)(uintptr_t)buffer);
        return 0;
    }

    const struct Image4448c0Header *header = (const struct Image4448c0Header *)((const void *)(uintptr_t)buffer);
    const uint16_t width = header->width;
    const uint16_t row_count = header->row_count;
    const uint8_t *table = mode == 2 ? g_697000_table : g_696f00_table;
    const struct Image4448c0Wide *wide = (const struct Image4448c0Wide *)((const void *)header);
    const struct Image4448c0Narrow *narrow = (const struct Image4448c0Narrow *)((const void *)header);
    const uint32_t entry_size = mode == 0 ? sizeof(wide->offsets[0]) : sizeof(narrow->offsets[0]);
    uintptr_t entry = mode == 0 ? (uintptr_t)wide->offsets : (uintptr_t)narrow->offsets;
    const uintptr_t end = entry + row_count * entry_size;

    for (; entry < end; entry += entry_size) {
        const uint32_t offset = mode == 0 ? *(const volatile uint32_t *)entry
                                          : *(const volatile uint16_t *)entry;
        uint8_t *run = (uint8_t *)(uintptr_t)(buffer + offset);
        uint16_t column = 0;

        while (column < width) {
            const uint8_t skip = *run++;
            uint8_t count = *run++;
            column = (uint16_t)(column + skip + count);

            while (count != 0) {
                *run = table[*run];
                ++run;
                --count;
            }
        }
    }
    return buffer;
}

/* 0x444a30 */
uint32_t ObjUntyped::LoadObjects(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x444a30);
    int32_t stats[5];
    int32_t origin_dx = 0, origin_dy = 0;
    int32_t i;

    g_objectAnimationGroupCount = 0;
    if (g_4bcd04 != 0)
        ((struct ObjUntyped *)((uint32_t)g_obj_4e2f59))->LoadObjectsDat();
    if (g_4e30e8_count <= 0)
        return (uint32_t)g_4e30e8_count;

    for (i = 0; i < g_4e30e8_count; i++) {
        int32_t type = g_4e30ec_recs[i].field_0x068;
        struct ObjE4Image *image;
        struct MapObject *rec;

        long double scale = (long double)g_4a0d30_double / g_4e30e8_count;
        int32_t progress = (int32_t)(int64_t)(scale * i - g_4a0d38_float);
        Progress_DrawBar_441990(progress, 0x4e20);
        if (g_4bcd04 != 0) {
            struct Image *dat_image = Objects_AcquireByKey(type, g_4e30ec_recs[i].field_0x06a, 0);
            g_4e30ec_recs[i].sprite_image = (struct ObjE4Image *)dat_image;
            if (dat_image != NULL) {
                origin_dx = dat_image->field_0x028 - (int16_t)dat_image->field_0x02c_words[0];
                origin_dy = dat_image->field_0x02a - (int16_t)dat_image->field_0x02c_words[1];
            }
        } else {
            struct ObjectAnimation *group = g_4e3124_groups[type];
            int32_t index = g_4e30ec_recs[i].frame_index;

            if (group != 0) {
                struct ObjectAnimation *entry = &group[index];

                if (entry->images == 0)
                    LoadObjects_Objects((uint32_t)i, entry, (uint32_t)(int32_t)g_4e30ec_recs[i].field_0x06a,
                                        type, arg_1, stats);
                if (entry->images != 0) {
                    if (g_4e30ec_recs[i].field_0x070 & 4) {
                        g_4e30ec_recs[i].sprite_image = &entry->images[entry->image_count - 1];
                        g_4e30ec_recs[i].animation_state = (int8_t)((uint8_t)entry->image_count - 1);
                    } else {
                        g_4e30ec_recs[i].sprite_image = entry->images;
                    }
                    image = entry->images;
                    origin_dx = image->hotspot_x - image->base_hotspot_x;
                    origin_dy = image->hotspot_y - image->base_hotspot_y;
                    if (entry->frame_count_divisor > 0) {
                        int32_t n = (int16_t)g_objectAnimationGroupCount;
                        struct Rec4e322c *anim = &((struct Rec4e322c *)a_4e322c)[n];

                        rec = &g_4e30ec_recs[i];
                        g_objectAnimationGroupCount++;
                        anim->record = rec;
                        anim->frame_index = (int16_t)((int32_t)lib_rand() % entry->frame_count_divisor);
                        if (entry->frame_count != 0)
                            anim->elapsed_ms = (int16_t)((int32_t)lib_rand() % entry->frame_count);
                        else
                            anim->elapsed_ms = 0;
                    }
                } else {
                    g_4e30ec_recs[i].embedded_sprite = 0x80000000;
                }
            }
        }

        g_4e30ec_recs[i].embedded_sprite = 0x80000000;
        rec = &g_4e30ec_recs[i];
        ObjE4_SetField0C_414810(&rec->embedded_sprite, (int32_t)rec);
        if (g_4e30ec_recs[i].sprite_image == 0)
            continue;

        g_4e30ec_recs[i].embedded_sprite |= 1;
        if (g_4e30ec_recs[i].field_0x070 & 0x10)
            g_4e30ec_recs[i].embedded_sprite |= 0x40000000;
        if (g_4e30ec_recs[i].field_0x070 & 0x20)
            g_4e30ec_recs[i].embedded_sprite &= ~1u;
        g_4e30ec_recs[i].field_0x08c = (int16_t)(g_4e30ec_recs[i].field_0x08c + origin_dx);
        g_4e30ec_recs[i].position_y = (int16_t)(g_4e30ec_recs[i].position_y + origin_dy);
        g_4e30ec_recs[i].cell =
            (uint32_t)((int16_t)(g_4e30ec_recs[i].position_y >> 4) * (int32_t)g_4e368c
                       + (int16_t)(g_4e30ec_recs[i].field_0x08c >> 4));
        g_4e30ec_recs[i].field_0x0b8 = (int16_t)(i + 1);
        if (g_4e30ec_recs[i].field_0x068 == 25)
            g_4e30ec_recs[i].field_0x0b8 += 5000;

        rec = &g_4e30ec_recs[i];
        CreateObject((int32_t)((uint32_t)rec->sprite_image->image_width + 0x20),
                     (int32_t)((uint32_t)rec->sprite_image->image_height + 0x20),
                     (struct ObjE4 *)&rec->embedded_sprite, rec->object_layer);
        Rec4e30ec_UpdateCells_40ce70(&g_4e30ec_recs[i], 0, 0);
    }
    return (uint32_t)g_4e30ec_recs;
}

/* 0x444db0 */
uint32_t AM_FASTCALL LoadObjects_Objects(uint32_t index, struct ObjectAnimation *entry, uint32_t number, int32_t type, uint32_t dir, int32_t *stats)
{
    AM_TRACE(0x444db0);
    int32_t count;
    int32_t done = 0;
    int32_t size;
    int32_t loaded;
    int32_t i;
    HANDLE find;
    char prefix[9];
    char name_copy[MAX_PATH];
    WIN32_FIND_DATAA data;
    char pattern[0x100];
    char path[0x104];

    (void)index;
    stats[0] = 0;
    stats[1] = 0;
    stats[2] = 0;
    stats[3] = 0;
    stats[4] = 0;

    lib_sprintf(path, s_4bcd44, dir, ((const char *const *)a_4c40f0)[type]);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)path))->DriveManager_ChdirDotThenPath();
    lib_sprintf(pattern, s_4bcd34, number);
    find = imp_FindFirstFileA(pattern, &data);
    if (find == INVALID_HANDLE_VALUE)
        return (uint32_t)-1;
    if (data.cFileName[8] != '_')
        strcpy(name_copy, data.cFileName);
    memcpy(prefix, data.cFileName, 8);
    prefix[8] = 0;
    count = 1;

    do {
        if (imp_FindNextFileA(find, &data)) {
            if (lib_strnicmp(prefix, data.cFileName, 8) == 0) {
                if (data.cFileName[8] != '_')
                    strcpy(name_copy, data.cFileName);
                count++;
            }
        } else if (imp_GetLastError() == ERROR_NO_MORE_FILES) {
            done = 1;
        }
    } while (!done);
    imp_FindClose(find);

    lib_sprintf(pattern, s_4bcd2c, prefix);
    find = imp_FindFirstFileA(pattern, &data);
    if (find != INVALID_HANDLE_VALUE) {
        data.cFileName[12] = 0;
        entry->frame_count_divisor = (int16_t)lib_atoi((uint32_t)(uintptr_t)&data.cFileName[10]);
        entry->frame_count = (int16_t)lib_atoi((uint32_t)(uintptr_t)&data.cFileName[13]);
        imp_FindClose(find);
        entry->image_count = (int16_t)(count - entry->frame_count_divisor + 1);
    } else {
        entry->frame_count_divisor = 0;
        entry->image_count = (int16_t)count;
    }

    stats[0] = count;
    size = count * (int32_t)sizeof(struct ObjE4Image);
    stats[1] = size;
    entry->images = (struct ObjE4Image *)(uintptr_t)lib_malloc((uint32_t)size);
    if (entry->images == 0)
        return (uint32_t)-1;
    memset(entry->images, 0, (uint32_t)size);

    loaded = Sprite_LoadAssets((struct Image *)entry->images, prefix, 0x100);
    if (loaded == 0)
        return (uint32_t)-1;
    stats[2] += loaded;
    stats[3] += loaded;

    for (i = 1; i < count; i++) {
        lib_sprintf(pattern, s_4bcd24, prefix, i - 1);
        loaded = Sprite_LoadAssets((struct Image *)&entry->images[i], pattern, 0x100);
        if (loaded == 0)
            return (uint32_t)-1;
        stats[2] += loaded;
    }
    return 1;
}

/* 0x4450c0 */
uint32_t ObjUntyped::File_Exists(void)
{
    char * arg_1 = (char *)this;
    AM_TRACE(0x4450c0);
    struct {
        uint8_t unknown_0x000[0x140];
    } loc_140;
    HANDLE hFindFile;
    int result;

    hFindFile = imp_FindFirstFileA(arg_1, (struct _WIN32_FIND_DATAA *)((void *)&loc_140));
    imp_FindClose(hFindFile);
    result = 1;
    if (hFindFile == (HANDLE)0xffffffff) {
        result = 0;
    }
    return result;
}

/* 0x4450f0 */
uint32_t ObjUntyped::LoadObjectsDat(void)
{
    uint32_t this_arg = (uint32_t)this;
    AM_TRACE(0x4450f0);

    uint32_t magic;
    uint32_t file_handle;
    int32_t obj_count;
    struct ObjectsDatSlot *entries;
    int32_t i;

    magic = 0;

    if (g_objectsDatHandle != 0) {
        ObjectsDat_Release();
    }

    ((struct ObjUntyped *)((int32_t)this_arg))->DriveManager_ChdirDotThenPath();

    file_handle = lib_fopen((uint32_t)(uintptr_t)s_4bcd60, (uint32_t)(uintptr_t)a_4abaf8);
    g_objectsDatHandle = file_handle;
    if (file_handle == 0) {
        return 0;
    }

    lib_fread((uint32_t)(uintptr_t)&magic, 4, 1, file_handle);
    if (magic != 0x7e47eb9) {
        return 0;
    }

    lib_fread((uint32_t)(uintptr_t)a_69710c, 4, 0x100, file_handle);
    lib_fread((uint32_t)(uintptr_t)&g_objectsCount, 4, 1, file_handle);

    obj_count = (int32_t)g_objectsCount;
    g_4bcd00 = 8;

    if (obj_count <= 0) {
        return 1;
    }

    entries = (struct ObjectsDatSlot *)(uintptr_t)lib_malloc((uint32_t)obj_count * sizeof(struct ObjectsDatSlot));
    g_objectsDatSlots = (uint32_t)(uintptr_t)entries;
    if (entries == NULL) {
        return 0;
    }

    memset(entries, 0, (size_t)obj_count * sizeof(struct ObjectsDatSlot));

    i = 0;
    do {
        lib_fread((uint32_t)(uintptr_t)&entries[i], g_4bcd00, 1, file_handle);
        i++;
    } while (i < obj_count);

    return 1;
}

/* 0x445220 */
uint32_t ObjectsDat_Release(void)
{
    AM_TRACE(0x445220);

    if (g_objectsDatHandle != 0) {
        lib_fclose((int32_t)g_objectsDatHandle);
        int32_t count = (int32_t)g_objectsCount;
        g_objectsDatHandle = 0;

        if (count > 0) {
            int32_t i = 0;
            do {
                struct ObjectsDatSlot *entries = (struct ObjectsDatSlot *)(uintptr_t)g_objectsDatSlots;
                struct Image *obj = entries[i].field_0x00c;
                if (obj != NULL) {
                    ((struct Image *)(obj))->Image_Release();
                    entries = (struct ObjectsDatSlot *)(uintptr_t)g_objectsDatSlots;
                    lib_free(entries[i].field_0x00c);
                }
                i++;
            } while (i < (int32_t)g_objectsCount);
        }

        if (g_objectsDatSlots != 0) {
            lib_free((void *)(uintptr_t)g_objectsDatSlots);
        }

        memset(a_697100, 0, 0x103 * sizeof(uint32_t));
    }

    return 0;
}

/* 0x4452a0 */
int32_t AM_FASTCALL Objects_MakeKey(int32_t arg_1, int32_t arg_2, int32_t arg_3)
{
    AM_TRACE(0x4452a0);
    int32_t eax = arg_1;
    eax = eax << 10;
    eax = eax + arg_2;
    eax = eax << 5;
    eax = eax + arg_3;
    return eax;
}

/* 0x4452c0 */
int32_t ObjUntyped::Objects_FindIndexByKey(void)
{
    int32_t key = (int32_t)this;
    AM_TRACE(0x4452c0);

    uint32_t count = g_objectsCount;
    struct ObjectsDatSlot *table = (struct ObjectsDatSlot *)g_objectsDatSlots;
    uint32_t low = 0;
    uint32_t high = count;

    if (count <= 0) {
        return -1;
    }

    while (low < high) {
        uint32_t mid = low + ((high - low) >> 1);
        int32_t val = table[mid].first_dword;
        if (val == key) {
            return (int32_t)mid;
        }
        if (val < key) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }

    return -1;
}

/* 0x445300 */
struct IDirectDrawSurface * AM_FASTCALL DDraw_LoadSurfaceFromFile(void *file, uint32_t size, int32_t width, int32_t height)
{
    uint8_t *buf;
    DDSURFACEDESC ddsd;
    DDSCAPS ddscaps;
    DWORD dw_total;
    DWORD dw_free;
    uint32_t force_sysmem;
    IDirectDrawSurface *surface;
    volatile uint32_t stack_frame_padding[4];

    AM_TRACE(0x445300);

    stack_frame_padding[0] = 0;

    buf = (uint8_t *)(uintptr_t)lib_malloc(size);
    if (buf == NULL) {
        return NULL;
    }

    if (lib_fread((uint32_t)(uintptr_t)buf, size, 1U, (uint32_t)(uintptr_t)file) != 1U) {
        lib_free(buf);
        return NULL;
    }

    ddsd.dwSize = sizeof(ddsd);
    ddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
    ddsd.dwHeight = (DWORD)height;
    ddsd.dwWidth = (DWORD)width;
    ddsd.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;

    ddscaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
    force_sysmem = 0U;
    if (g_4e2e44_ddraw2 != NULL) {
        dw_free = 0;
        IDirectDraw2_GetAvailableVidMem(g_4e2e44_ddraw2, &ddscaps, &dw_total, &dw_free);
        if (dw_free < size) {
            force_sysmem = DDSCAPS_OFFSCREENPLAIN;
        }
    } else {
        force_sysmem = DDSCAPS_OFFSCREENPLAIN;
    }

    if (force_sysmem != 0U) {
        ddsd.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY;
    }

    if (IDirectDraw_CreateSurface(g_4e2e40_ddraw, &ddsd, &surface, NULL) != DD_OK) {
        if (force_sysmem != 0U) {
            return NULL;
        }
        ddsd.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY;
        if (IDirectDraw_CreateSurface(g_4e2e40_ddraw, &ddsd, &surface, NULL) != DD_OK) {
            return NULL;
        }
    }

    IDirectDrawSurface_Restore(surface);
    if (IDirectDrawSurface_Lock(surface, NULL, &ddsd, DDLOCK_WAIT, NULL) == DD_OK) {
        if (Bitmap_CopyDib8((uint8_t *)ddsd.lpSurface, ddsd.lPitch, buf, width, height, g_696f00_table) != 0) {
            uint32_t colorkey;

            IDirectDrawSurface_Unlock(surface, ddsd.lpSurface);
            colorkey = Pal_NearestIndex_405610(surface, 0xffffffffU);
            Surface_SetSrcColorKey_4056f0(surface, colorkey);
        } else {
            IDirectDrawSurface_Release(surface);
        }
    } else {
        IDirectDrawSurface_Release(surface);
    }

    lib_free(buf);
    return surface;
}

/* 0x4454c0 */
struct Image * ObjUntyped::Objects_LoadEntry(void)
{
    int32_t index = (int32_t)this;
    struct Image *obj;
    uint32_t value;
    uint32_t extent;
    uint32_t id;

    AM_TRACE(0x4454c0);

#define ENTRY (((struct ObjectsDatSlot *)(uintptr_t)g_objectsDatSlots)[index])
    ENTRY.field_0x00c = (struct Image *)(uintptr_t)lib_malloc(sizeof(struct Image));
    obj = ENTRY.field_0x00c;
    if (obj == NULL) {
        return NULL;
    }
    ENTRY.field_0x008 = 1;
    memset(obj, 0, sizeof(*obj));

    if (lib_fseek(g_objectsDatHandle, ENTRY.fseek_offset, 0) != 0) {
        goto	fail;
    }
    lib_fread((uint32_t)(uintptr_t)&id, 4, 1, g_objectsDatHandle);
    if (id != ENTRY.first_dword) {
        goto	fail;
    }

    lib_fread((uint32_t)(uintptr_t)&extent, 4, 1, g_objectsDatHandle);
    obj->source_rect.top = 0;
    obj->source_rect.left = 0;
    obj->source_rect.right = (LONG)extent;
    lib_fread((uint32_t)(uintptr_t)&extent, 4, 1, g_objectsDatHandle);
    obj->source_rect.bottom = (LONG)extent;

    lib_fread((uint32_t)(uintptr_t)&value, 4, 1, g_objectsDatHandle);
    obj->flags = (uint16_t)value;
    if (value & 0x04) {
        obj->renderer_selector = 0;
    } else if (value & 0x08) {
        obj->renderer_selector = 1;
    } else if (value & 0x10) {
        obj->renderer_selector = 2;
    } else if (value & 0x20) {
        obj->renderer_selector = 3;
    } else if (value & 0x02) {
        obj->renderer_selector = 4;
    } else {
        obj->renderer_selector = 5;
    }

    lib_fread((uint32_t)(uintptr_t)&obj->field_0x028, 4, 1, g_objectsDatHandle);
    lib_fread((uint32_t)(uintptr_t)obj->field_0x02c, 4, 1, g_objectsDatHandle);

    lib_fread((uint32_t)(uintptr_t)&value, 4, 1, g_objectsDatHandle);
    if ((int32_t)value > 0) {
        if (obj->renderer_selector == 5) {
            obj->source_surface = DDraw_LoadSurfaceFromFile((void *)(uintptr_t)g_objectsDatHandle, value,
                                         obj->source_rect.right, obj->source_rect.bottom);
        } else {
            obj->source_surface = (IDirectDrawSurface *)(uintptr_t)
                File_ReadBlockTranslateRunBytes(g_objectsDatHandle, value, obj->renderer_selector);
        }
    }

    lib_fread((uint32_t)(uintptr_t)&value, 4, 1, g_objectsDatHandle);
    if ((int32_t)value > 0) {
        obj->field_0x030 = (void *)(uintptr_t)lib_malloc(value);
        if (obj->field_0x030 == NULL) {
            goto	fail;
        }
        lib_fread((uint32_t)(uintptr_t)obj->field_0x030, value, 1, g_objectsDatHandle);
    }

    lib_fread((uint32_t)(uintptr_t)&value, 4, 1, g_objectsDatHandle);
    if ((int32_t)value > 0) {
        obj->field_0x004 = (void *)(uintptr_t)lib_malloc(value);
        if (obj->field_0x004 == NULL) {
            goto	fail;
        }
        lib_fread((uint32_t)(uintptr_t)obj->field_0x004, value, 1, g_objectsDatHandle);
    }

    lib_fread((uint32_t)(uintptr_t)obj->file_header_dwords, sizeof(obj->file_header_dwords), 1, g_objectsDatHandle);
    obj->slot_index = index + 1;
    return obj;

fail:
    ENTRY.field_0x008 = 0;
    if (obj->source_surface != NULL) {
        lib_free(obj->source_surface);
    }
    if (obj->field_0x030 != NULL) {
        lib_free(obj->field_0x030);
    }
    if (obj->field_0x004 != NULL) {
        lib_free(obj->field_0x004);
    }
    lib_free(ENTRY.field_0x00c);
    ENTRY.field_0x00c = NULL;
    return NULL;
#undef ENTRY
}

/* 0x445790 */
struct Image * AM_FASTCALL Objects_AcquireByKey(int32_t arg_1, int32_t arg_2, int32_t arg_3)
{
    AM_TRACE(0x445790);

    if (g_objectsDatHandle == 0) {
        return NULL;
    }

    int32_t key = Objects_MakeKey(arg_1, arg_2, arg_3);
    int32_t index = ((struct ObjUntyped *)(key))->Objects_FindIndexByKey();
    if (index < 0) {
        return NULL;
    }

    struct ObjectsDatSlot *entries = (struct ObjectsDatSlot *)(uintptr_t)g_objectsDatSlots;
    if (entries[index].field_0x008 > 0) {
        entries[index].field_0x008++;
        entries = (struct ObjectsDatSlot *)(uintptr_t)g_objectsDatSlots;
        return entries[index].field_0x00c;
    }

    if (((struct ObjUntyped *)(index))->Objects_LoadEntry() == NULL) {
        return NULL;
    }

    entries = (struct ObjectsDatSlot *)(uintptr_t)g_objectsDatSlots;
    return entries[index].field_0x00c;
}

/* 0x445800 */
void Image::ObjSlots_DecrementRef(void)
{
    struct Image * obj = this;
    int32_t index;
    uint32_t slot;

    AM_TRACE(0x445800);
    if (obj == NULL) {
        return;
    }
    index = obj->slot_index;
    if (index < 1 || index > (int32_t)g_objectsCount) {
        return;
    }

    slot = (uint32_t)(index - 1);
#define ENTRY (((struct ObjectsDatSlot *)(uintptr_t)g_objectsDatSlots)[slot])
    ENTRY.field_0x008 = (int32_t)((uint32_t)ENTRY.field_0x008 - 1U);
    if (ENTRY.field_0x008 <= 0) {
        ((struct Image *)(ENTRY.field_0x00c))->Image_Release();
        lib_free(ENTRY.field_0x00c);
        ENTRY.field_0x00c = NULL;
    }
#undef ENTRY
}

/* 0x445860 */
uint32_t DDraw_ReloadLostSurfaces(void)
{
    AM_TRACE(0x445860);

    if (g_4bcd04 == 0) {
        return 0;
    }
    int32_t count = (int32_t)g_objectsCount;
    if (count <= 0) {
        return (uint32_t)count;
    }

    int32_t index = 0;
#define ENTRY (((struct ObjectsDatSlot *)(uintptr_t)g_objectsDatSlots)[index])
    do {
        if (ENTRY.field_0x008 <= 0) {
            continue;
        }
        struct Image *obj = ENTRY.field_0x00c;
        if (obj == NULL || obj->renderer_selector != 5 || obj->source_surface == NULL) {
            continue;
        }

        IDirectDrawSurface *surface = obj->source_surface;
        const IDirectDrawSurfaceVtbl *vtable = surface->lpVtbl;
        if (vtable->IsLost(surface) != DDERR_SURFACELOST) {
            continue;
        }
        vtable->Release(surface);
        obj->source_surface = NULL;

        if (lib_fseek(g_objectsDatHandle, ENTRY.fseek_offset, 0) == 0) {
            uint32_t id;
            lib_fread((uint32_t)(uintptr_t)&id, 4, 1, g_objectsDatHandle);
            if (id == ENTRY.first_dword) {
                uint32_t extent;
                uint32_t size;
                uint32_t metadata;
                lib_fread((uint32_t)(uintptr_t)&extent, 4, 1, g_objectsDatHandle);
                lib_fread((uint32_t)(uintptr_t)&extent, 4, 1, g_objectsDatHandle);
                lib_fread((uint32_t)(uintptr_t)&size, 4, 1, g_objectsDatHandle);
                lib_fread((uint32_t)(uintptr_t)&metadata, 4, 1, g_objectsDatHandle);
                lib_fread((uint32_t)(uintptr_t)&metadata, 4, 1, g_objectsDatHandle);
                lib_fread((uint32_t)(uintptr_t)&size, 4, 1, g_objectsDatHandle);
                if ((int32_t)size > 0) {
                    obj->source_surface = DDraw_LoadSurfaceFromFile((void *)(uintptr_t)g_objectsDatHandle, size,
                                                 obj->source_rect.right,
                                                 obj->source_rect.bottom);
                }
                obj->slot_index = index + 1;
                continue;
            }
        }

        ENTRY.field_0x008 = 0;
        if (obj->source_surface != NULL) {
            lib_free(obj->source_surface);
        }
        if (obj->field_0x030 != NULL) {
            lib_free(obj->field_0x030);
        }
        if (obj->field_0x004 != NULL) {
            lib_free(obj->field_0x004);
        }
        lib_free(ENTRY.field_0x00c);
        ENTRY.field_0x00c = NULL;
    } while (++index < (int32_t)g_objectsCount);
#undef ENTRY
    return (uint32_t)index;
}
