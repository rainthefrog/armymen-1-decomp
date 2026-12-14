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

/* 0x444030 */
uint32_t AM_FASTCALL File_ReadExact(uint32_t destination, uint32_t item_size, uint32_t item_count, uint32_t file_handle, uint32_t unused_arg_5, uint32_t unused_arg_6)
{
    (void)unused_arg_5;
    (void)unused_arg_6;
    if (item_count == 0U || item_size == 0U) {
        return 0U;
    }
    return (lib_fread(destination, item_size, item_count, file_handle) == item_count) ? 1U : 0U;
}

/* 0x444060 */
uint16_t AM_FASTCALL Buffer_ReadWord(const uint8_t *buffer, uint32_t byte_offset)
{
    uint16_t word;

    memcpy(&word, buffer + byte_offset, sizeof(word));
    return word;
}

/* 0x444070 */
uint32_t AM_FASTCALL Buffer_ReadDword(int32_t byte_offset, int32_t buffer)
{
    return *(uint32_t *)((char *)buffer + byte_offset);
}

/* 0x444080 */
uint32_t ObjUntyped::File_ReadWordOrZero(void)
{
    uint32_t file_handle = (uint32_t)this;
    uint32_t word;
    int read_count;
    word = file_handle;
    read_count = lib_fread((unsigned int)(&word), 2, 1, file_handle);
    if (read_count != 1) {
        word = 0;
    }
    return word;
}

/* 0x4440b0 */
uint32_t ObjUntyped::File_ReadDwordOrZero(void)
{
    uint32_t file_handle = (uint32_t)this;
    uint32_t dword = file_handle;
    uint32_t read_count = lib_fread((unsigned int)(&dword), 4, 1, file_handle);

    return (read_count == 1) ? dword : 0;
}

/* 0x4440e0 */
uint32_t AM_FASTCALL Bitmap_ReadResource(void *resource_handle, struct IndexedBitmapHeader *header_palette)
{
    struct IndexedBitmapHeader *resource;
    uint32_t palette_bytes;
    uint32_t pixel_bytes;
    void *pixels;

    resource = (struct IndexedBitmapHeader *)(uintptr_t)
        imp_LockResource(imp_LoadResource(NULL, (HRSRC)resource_handle));
    if (resource == NULL) {
        return 0;
    }

    memcpy(&header_palette->header, &resource->header, sizeof(header_palette->header));
    if (header_palette->header.biClrUsed == 0) {
        header_palette->header.biClrUsed =
            1u << (header_palette->header.biBitCount & 0x1fu);
    }

    palette_bytes = header_palette->header.biClrUsed * sizeof(RGBQUAD);
    memcpy(header_palette->palette, resource->palette, palette_bytes);

    pixel_bytes = header_palette->header.biSizeImage;
    if (pixel_bytes == 0) {
        pixel_bytes = (pixel_bytes & 0xffff0000u) |
            (uint32_t)header_palette->header.biBitCount;
        pixel_bytes >>= 3;
        pixel_bytes *= (uint32_t)header_palette->header.biHeight;
        pixel_bytes *= ((uint32_t)header_palette->header.biWidth + 3u) & 0xfcu;
    }

    pixels = (void *)(uintptr_t)lib_malloc(pixel_bytes);
    if (pixels == NULL) {
        return 0;
    }
    memcpy(pixels, &resource->palette[header_palette->header.biClrUsed], pixel_bytes);
    return (uint32_t)(uintptr_t)pixels;
}

/* 0x444190 */
int32_t AM_FASTCALL Bitmap_ReadFile(uint32_t file_handle, struct IndexedBitmapHeader *header_palette)
{
    BITMAPFILEHEADER file_header;
    uint32_t bitmap_offset = lib_ftell(file_handle);
    uint32_t source_path = (uint32_t)(uintptr_t)g_bitmapReadSourcePath;

    File_ReadExact((uint32_t)(uintptr_t)&file_header, 1, 14, file_handle, source_path, 0xfd);
    File_ReadExact((uint32_t)(uintptr_t)&header_palette->header, 1, 40, file_handle, source_path, 0xff);

    if (header_palette->header.biClrUsed == 0) {
        header_palette->header.biClrUsed = 1u << (header_palette->header.biBitCount & 31u);
    }
    File_ReadExact((uint32_t)(uintptr_t)header_palette->palette, 1,
                     header_palette->header.biClrUsed << 2, file_handle, source_path, 0x10d);

    lib_fseek(file_handle, bitmap_offset + file_header.bfOffBits, 0);

    uint32_t pixel_bytes = header_palette->header.biSizeImage;
    if (pixel_bytes == 0) {
        uint32_t width = (uint32_t)header_palette->header.biWidth;
        uint32_t row_bytes;

        if (header_palette->header.biBitCount == 8) {
            row_bytes = width + 3u;
        } else {
            row_bytes = (uint32_t)((int32_t)(width + 7u) / 8);
        }
        pixel_bytes = (row_bytes & ~3u) * (uint32_t)header_palette->header.biHeight;
    }

    uint32_t pixels = lib_malloc(pixel_bytes);
    if (pixels != 0) {
        File_ReadExact(pixels, 1, pixel_bytes, file_handle, source_path, 0x127);
    }
    return (int32_t)pixels;
}

/* 0x444290 */
uint32_t AM_FASTCALL Bitmap_ConvertFromStream(uint32_t file_handle, uint32_t converted_bitmap)
{
    struct IndexedBitmapHeader info;
    int32_t pixels = Bitmap_ReadFile(file_handle, &info);
    uint32_t conversion_result = 0;
    if (pixels != 0) {
        conversion_result = Bitmap_ConvertIndexedImage(&info, pixels, (struct ConvertedBitmap *)converted_bitmap, NULL);
        lib_free((void *)pixels);
    }
    return conversion_result;
}

/* 0x4442d0 */
uint32_t AM_FASTCALL Bitmap_ReadPath(uint32_t bitmap_path, uint32_t header_palette)
{
    uint32_t file_handle;
    uint32_t pixels;

    file_handle = lib_fopen(bitmap_path, (uint32_t)s_rb);
    if (file_handle != 0) {
        pixels = Bitmap_ReadFile(file_handle, (struct IndexedBitmapHeader *)(header_palette));
        lib_fclose(file_handle);
        return pixels;
    }

    return 0;
}

/* 0x444310 */
int32_t AM_FASTCALL Bitmap_ConvertByName(const char *bitmap_name, struct ConvertedBitmap *converted_bitmap)
{
    struct IndexedBitmapHeader info;
    HRSRC resource_handle = imp_FindResourceA(NULL, bitmap_name, (LPCSTR)RT_BITMAP);
    uintptr_t pixels;
    if (resource_handle != NULL)
        pixels = Bitmap_ReadResource(resource_handle, &info);
    else
        pixels = Bitmap_ReadPath((uintptr_t)bitmap_name, (uintptr_t)&info);

    if (pixels == 0)
        return 0;

    int32_t conversion_result = Bitmap_ConvertIndexedImage((struct IndexedBitmapHeader *)((intptr_t)&info), pixels, converted_bitmap, NULL);
    lib_free((void *)pixels);
    return conversion_result;
}

/* 0x444370 */
uint32_t AM_FASTCALL Bitmap_TestMaskBit(int32_t mask_pixels, int32_t column, int32_t y, int32_t height, int32_t row_stride)
{
    int32_t column_sign = column < 0 ? -1 : 0;
    uint32_t magnitude = ((uint32_t)column ^ (uint32_t)column_sign) -
                         (uint32_t)column_sign;
    int32_t column_remainder = (int32_t)((magnitude & 7u) ^ (uint32_t)column_sign);
    uint32_t bit_mask = (uint32_t)1 << ((uint32_t)(7 - (column_remainder - column_sign)) & 31u);
    int32_t byte_index = (int32_t)((uint32_t)column >> 3);
    uint32_t bitmap_row = (uint32_t)height - (uint32_t)y - 1u;
    if (column < 0)
        byte_index |= (int32_t)(uint32_t)0xe0000000;
    uint8_t value = ((uint8_t *)(uintptr_t)(uint32_t)mask_pixels)[
        (uint32_t)byte_index + bitmap_row * (uint32_t)row_stride];

    return bit_mask & value;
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
uint32_t ObjUntyped::Bitmap_EncodeMaskRuns(void)
{
    uint32_t bitmap_path = (uint32_t)this;
    struct BitmapFileHeader4443b0 file_header;
    struct BitmapInfoHeader4443b0 info;
    uint32_t palette[256];

    uint32_t file_handle;
    file_handle = lib_fopen(bitmap_path, (uint32_t)(uintptr_t)s_rb);
    if (!file_handle)
        return 0;

    uint32_t bitmap_offset;
    bitmap_offset = lib_ftell(file_handle);
    uint32_t source_path;
    source_path = (uint32_t)(uintptr_t)g_bitmapReadSourcePath;
    File_ReadExact((uint32_t)(uintptr_t)&file_header, 1, 14, file_handle, source_path, 0x185);
    File_ReadExact((uint32_t)(uintptr_t)&info, 1, 40, file_handle, source_path, 0x186);
    if (info.planes != 1)
        goto	close_file;

    File_ReadExact((uint32_t)(uintptr_t)palette, 1, info.colors_used * 4, file_handle, source_path, 0x190);
    lib_fseek(file_handle, bitmap_offset + file_header.data_offset, 0);

    uint32_t pixel_bytes;
    pixel_bytes = info.image_size;
    if (!pixel_bytes)
        goto	close_file;

    uint32_t pixels;
    pixels = lib_malloc(pixel_bytes);
    if (!pixels)
        goto	close_file;

    File_ReadExact(pixels, 1, pixel_bytes, file_handle, source_path, 0x1a2);
    lib_fclose((int32_t)file_handle);

    uint32_t row_stride;
    row_stride = pixel_bytes / info.height;
    uint32_t run_buffer;
    run_buffer = lib_malloc(info.height * 80);
    if (!run_buffer) {
        lib_free((void *)(uintptr_t)pixels);
        goto	close_file;
    }

    struct BitmapRuns4443b0 * runs;
    runs = (struct BitmapRuns4443b0 *)(uintptr_t)run_buffer;
    runs->width = (uint16_t)info.width;
    runs->height = (uint16_t)info.height;

    uint32_t run_bytes;
    run_bytes = 4 + info.height * 2;
    uint8_t * run_output;
    run_output = (uint8_t *)runs;
    for (int32_t row = 0; row < (int32_t)info.height; ++row) {
        runs->row_offsets[row] = (uint16_t)run_bytes;
        int32_t column;
        column = 0;
        do {
            uint8_t clear_length;
            clear_length = 0;
            while (column < (int32_t)info.width && clear_length < 255 &&
                   Bitmap_TestMaskBit((int32_t)pixels, column, row, (int32_t)info.height,
                             (int32_t)row_stride) == 0) {
                ++clear_length;
                ++column;
            }
            run_output[run_bytes++] = clear_length;

            uint8_t set_length;
            set_length = 0;
            while (column < (int32_t)info.width && set_length < 255 &&
                   Bitmap_TestMaskBit((int32_t)pixels, column, row, (int32_t)info.height,
                             (int32_t)row_stride) != 0) {
                ++set_length;
                ++column;
            }
            run_output[run_bytes++] = set_length;
        } while (column < (int32_t)(info.width - 1u));
    }
    lib_free((void *)(uintptr_t)pixels);

    uint32_t mask_runs;
    mask_runs = lib_malloc(run_bytes);
    if (mask_runs) {
        uint8_t * destination_bytes;
        destination_bytes = (uint8_t *)(uintptr_t)mask_runs;
        for (uint32_t i = 0; i < run_bytes; ++i)
            destination_bytes[i] = run_output[i];
    }
    lib_free(runs);
    if (mask_runs)
        return mask_runs;

close_file:
    lib_fclose((int32_t)file_handle);
    return 0;
}

/* 0x444650 */
uint32_t AM_FASTCALL Image_LoadShadow(int32_t image, uint32_t shadow_path)
{
    uint32_t shadow_runs = ((struct ObjUntyped *)(shadow_path))->Bitmap_EncodeMaskRuns();
    ((struct NetConnection *)image)->shadow_run_word = shadow_runs;
    return shadow_runs;
}

/* 0x444660 */
uint32_t AM_FASTCALL Image_InitFromShadow(struct Image *image, const char *shadow_path, const uint8_t *remap)
{
    volatile uint32_t *image_words;
    uint32_t word_index;
    const struct MaskRuns *shadow_header;
    uint32_t width;
    uint32_t height;
    uint32_t half_w;
    uint32_t half_h;

    image_words = (volatile uint32_t *)image;
    for (word_index = 0; word_index < 0x12U; word_index++) {
        image_words[word_index] = 0;
    }
    image->source_surface = NULL;
    Image_LoadShadow((int32_t)(uintptr_t)image, (uint32_t)(uintptr_t)shadow_path);

    shadow_header = image->shadow;
    if (shadow_header == NULL) {
        return 0;
    }

    image->source_rect.top = 0;
    image->source_rect.left = 0;
    width = shadow_header->width;
    image->source_rect.right = (LONG)width;
    height = shadow_header->height;
    image->source_rect.bottom = (LONG)height;
    image->base_hotspot_words[0] = 0;

    half_w = width >> 1;
    half_h = height >> 1;
    image->flags |= 0x20U;
    image->hotspot_x = (int16_t)half_w;
    image->hotspot_y = (int16_t)half_h;
    *(volatile uint16_t *)&image->base_hotspot_words[1] = 0;
    image->remap_table = remap;
    image->renderer = 3;

    return half_w;
}

/* 0x4446d0 */
uint32_t AM_FASTCALL Buffer_CopyRowsBottomUp(void *destination, int32_t source, int32_t pixel_bytes, int32_t row_count)
{
    uint32_t destination_row;
    uint32_t source_row;
    int32_t row_stride;
    int32_t remaining_rows;

    destination_row = (uint32_t)destination;
    source_row = (uint32_t)source;
    row_stride = pixel_bytes / row_count;
    source_row += (uint32_t)(row_count - 1) * (uint32_t)row_stride;

    if (row_count > 0) {
        remaining_rows = row_count;
        do {
            uint32_t row_dwords = (uint32_t)row_stride >> 2;
            uint32_t trailing_bytes = (uint32_t)row_stride & 3u;
            uint32_t copy_index;

            for (copy_index = 0; copy_index < row_dwords; copy_index++) {
                *(uint32_t *)(destination_row + copy_index * 4u) =
                    *(uint32_t *)(source_row + copy_index * 4u);
            }
            for (copy_index = 0; copy_index < trailing_bytes; copy_index++) {
                *(uint8_t *)(destination_row + row_dwords * 4u + copy_index) =
                    *(uint8_t *)(source_row + row_dwords * 4u + copy_index);
            }

            destination_row += (uint32_t)row_stride;
            source_row -= (uint32_t)row_stride;
            remaining_rows--;
        } while (remaining_rows != 0);
    }

    return 1;
}

/* 0x444730 */
int32_t AM_FASTCALL Bitmap_LoadResourceOrFile(char *bitmap_name, struct NetConnection *header_palette, uint32_t *size_output)
{
    void *resource_handle;
    uint32_t bottom_up_pixels;
    int32_t pixel_bytes;
    void *top_down_pixels;

    *size_output = 0;
    resource_handle = imp_FindResourceA(NULL, bitmap_name, (LPCSTR)2);
    if (resource_handle != NULL) {
        bottom_up_pixels = Bitmap_ReadResource(resource_handle, (struct IndexedBitmapHeader *)(header_palette));
    } else {
        bottom_up_pixels = Bitmap_ReadPath((uint32_t)bitmap_name, (uint32_t)header_palette);
    }
    if (bottom_up_pixels == 0) {
        return 0;
    }

    pixel_bytes = header_palette->send_ring_index;
    if (pixel_bytes == 0) {
        return 0;
    }
    top_down_pixels = (void *)(uintptr_t)lib_malloc((uint32_t)pixel_bytes);
    if (top_down_pixels != NULL) {
        Buffer_CopyRowsBottomUp(top_down_pixels, bottom_up_pixels, pixel_bytes, header_palette->header_height_word);
        *size_output = (uint32_t)pixel_bytes;
        lib_free((void *)(uintptr_t)bottom_up_pixels);
    }
    return (int32_t)(uintptr_t)top_down_pixels;
}

/* 0x4447b0 */
uint32_t AM_FASTCALL Image_LoadMask(struct Image *image, uint32_t mask_name)
{
    uint32_t mask_bytes;
    uint32_t mask_header[3];
    int32_t result;

    result = Bitmap_LoadResourceOrFile((char *)(uintptr_t)mask_name, (struct NetConnection *)((int32_t)(uintptr_t)mask_header), &mask_bytes);
    image->flags |= 0x40;
    image->mask_pixels = (void *)(uintptr_t)result;
    if (result != 0) {
        if (mask_header[2] == (uint32_t)image->source_rect.bottom &&
            mask_header[1] == (uint32_t)image->source_rect.right) {
            return mask_bytes;
        }
        lib_free((void *)(uintptr_t)result);
    }
    image->flags &= 0xffbf;
    image->mask_pixels = NULL;
    return 0;
}

/* 0x444820 */
uint32_t AM_FASTCALL File_ReadHeader(uint32_t file_path, uint32_t header_output)
{
    uint32_t open_result;
    uint32_t file_handle;
    int32_t read_destination;
    int32_t open_path;

    read_destination = (int32_t)header_output;
    open_path = (int32_t)file_path;
    file_handle = lib_fopen((uint32_t)open_path, (uint32_t)(uintptr_t)s_rb);
    if (file_handle == 0) {
        open_result = 0;
    } else {
        File_ReadExact((uint32_t)read_destination, 1, 0x10, file_handle, (uint32_t)(uintptr_t)g_bitmapReadSourcePath, 0x28d);
        lib_fclose(file_handle);
        open_result = 1;
    }
    return open_result;
}

/* 0x444870 */
void AM_FASTCALL Image_LoadAuxRect(struct Image *image, const char *rect_path)
{
    uint8_t rect_bytes[0x10];
    int byte_index;

    if (File_ReadHeader((uint32_t)(uintptr_t)rect_path, (uint32_t)(uintptr_t)rect_bytes) == 0) {
        image->flags &= (uint16_t)~0x0020;
        return;
    }

    image->flags |= 0x0020;
    for (byte_index = 0; byte_index < 0x10; byte_index++) {
        image->aux_rect[byte_index] = rect_bytes[byte_index];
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
uint32_t AM_FASTCALL Bitmap_ReadRemappedRuns(uint32_t file_handle, uint32_t run_bytes, uint32_t run_format)
{

    uint32_t run_buffer = lib_malloc(run_bytes);
    if (run_buffer == 0) {
        return 0;
    }
    if (lib_fread(run_buffer, run_bytes, 1, file_handle) != 1) {
        lib_free((void *)(uintptr_t)run_buffer);
        return 0;
    }

    const struct Image4448c0Header *run_header = (const struct Image4448c0Header *)((const void *)(uintptr_t)run_buffer);
    const uint16_t width = run_header->width;
    const uint16_t row_count = run_header->row_count;
    const uint8_t *remap_table = run_format == 2 ? g_reservedIndexRemap : g_bitmapRemap;
    const struct Image4448c0Wide *wide_runs = (const struct Image4448c0Wide *)((const void *)run_header);
    const struct Image4448c0Narrow *narrow_runs = (const struct Image4448c0Narrow *)((const void *)run_header);
    const uint32_t offset_size = run_format == 0 ? sizeof(wide_runs->offsets[0]) : sizeof(narrow_runs->offsets[0]);
    uintptr_t offset_cursor = run_format == 0 ? (uintptr_t)wide_runs->offsets : (uintptr_t)narrow_runs->offsets;
    const uintptr_t offset_end = offset_cursor + row_count * offset_size;

    for (; offset_cursor < offset_end; offset_cursor += offset_size) {
        const uint32_t offset = run_format == 0 ? *(const volatile uint32_t *)offset_cursor
                                          : *(const volatile uint16_t *)offset_cursor;
        uint8_t *run_cursor = (uint8_t *)(uintptr_t)(run_buffer + offset);
        uint16_t column = 0;

        while (column < width) {
            const uint8_t skip_length = *run_cursor++;
            uint8_t pixel_count = *run_cursor++;
            column = (uint16_t)(column + skip_length + pixel_count);

            while (pixel_count != 0) {
                *run_cursor = remap_table[*run_cursor];
                ++run_cursor;
                --pixel_count;
            }
        }
    }
    return run_buffer;
}

/* 0x444a30 */
uint32_t ObjUntyped::LoadObjects(void)
{
    uint32_t sprite_directory = (uint32_t)this;
    int32_t load_stats[5];
    int32_t origin_delta_x = 0, origin_dy = 0;
    int32_t object_index;

    g_activeAnimationCount = 0;
    if (g_useImageCache != 0)
        ((struct ObjUntyped *)((uint32_t)g_objectArchiveDirectory))->ObjectArchive_Open();
    if (g_mapObjectCount <= 0)
        return (uint32_t)g_mapObjectCount;

    for (object_index = 0; object_index < g_mapObjectCount; object_index++) {
        int32_t object_type = g_mapObjects[object_index].type;
        struct ObjectSpriteImage *image;
        struct MapObject *rec;

        long double scale = (long double)g_loadProgressSpan / g_mapObjectCount;
        int32_t load_progress = (int32_t)(int64_t)(scale * object_index - g_loadProgressOffset);
        Progress_DrawBar(load_progress, 0x4e20);
        if (g_useImageCache != 0) {
            struct Image *dat_image = ObjectArchive_AcquireImage(object_type, g_mapObjects[object_index].subtype, 0);
            g_mapObjects[object_index].image = (struct ObjectSpriteImage *)dat_image;
            if (dat_image != NULL) {
                origin_delta_x = dat_image->hotspot_x - (int16_t)dat_image->base_hotspot_words[0];
                origin_dy = dat_image->hotspot_y - (int16_t)dat_image->base_hotspot_words[1];
            }
        } else {
            struct ObjectAnimation *group = g_objectAnimationGroups[object_type];
            int32_t index = g_mapObjects[object_index].animation_index;

            if (group != 0) {
                struct ObjectAnimation *entry = &group[index];

                if (entry->images == 0)
                    ObjectAnimation_LoadImages((uint32_t)object_index, entry, (uint32_t)(int32_t)g_mapObjects[object_index].subtype,
                                        object_type, sprite_directory, load_stats);
                if (entry->images != 0) {
                    if (g_mapObjects[object_index].pickup_flags & 4) {
                        g_mapObjects[object_index].image = &entry->images[entry->base_image_count - 1];
                        g_mapObjects[object_index].animation_frame = (int8_t)((uint8_t)entry->base_image_count - 1);
                    } else {
                        g_mapObjects[object_index].image = entry->images;
                    }
                    image = entry->images;
                    origin_delta_x = image->pivot_x - image->base_hotspot_x;
                    origin_dy = image->pivot_y - image->base_hotspot_y;
                    if (entry->frame_count > 0) {
                        int32_t active_animation_index = (int16_t)g_activeAnimationCount;
                        struct ActiveAnimation *anim = &((struct ActiveAnimation *)g_activeAnimations)[active_animation_index];

                        rec = &g_mapObjects[object_index];
                        g_activeAnimationCount++;
                        anim->map_object = rec;
                        anim->frame_index = (int16_t)((int32_t)lib_rand() % entry->frame_count);
                        if (entry->frame_duration_ms != 0)
                            anim->elapsed_ms = (int16_t)((int32_t)lib_rand() % entry->frame_duration_ms);
                        else
                            anim->elapsed_ms = 0;
                    }
                } else {
                    g_mapObjects[object_index].embedded_sprite = 0x80000000;
                }
            }
        }

        g_mapObjects[object_index].embedded_sprite = 0x80000000;
        rec = &g_mapObjects[object_index];
        Sprite_SetLookupId(&rec->embedded_sprite, (int32_t)rec);
        if (g_mapObjects[object_index].image == 0)
            continue;

        g_mapObjects[object_index].embedded_sprite |= 1;
        if (g_mapObjects[object_index].pickup_flags & 0x10)
            g_mapObjects[object_index].embedded_sprite |= 0x40000000;
        if (g_mapObjects[object_index].pickup_flags & 0x20)
            g_mapObjects[object_index].embedded_sprite &= ~1u;
        g_mapObjects[object_index].position_x = (int16_t)(g_mapObjects[object_index].position_x + origin_delta_x);
        g_mapObjects[object_index].position_y = (int16_t)(g_mapObjects[object_index].position_y + origin_dy);
        g_mapObjects[object_index].cell_index =
            (uint32_t)((int16_t)(g_mapObjects[object_index].position_y >> 4) * (int32_t)g_mapCellWidth
                       + (int16_t)(g_mapObjects[object_index].position_x >> 4));
        g_mapObjects[object_index].record_key = (int16_t)(object_index + 1);
        if (g_mapObjects[object_index].type == 25)
            g_mapObjects[object_index].record_key += 5000;

        rec = &g_mapObjects[object_index];
        Sprite_AllocateCellLinks((int32_t)((uint32_t)rec->image->width + 0x20),
                     (int32_t)((uint32_t)rec->image->height + 0x20),
                     (struct Sprite *)&rec->embedded_sprite, rec->layer);
        MapObject_UpdateCellGrids(&g_mapObjects[object_index], 0, 0);
    }
    return (uint32_t)g_mapObjects;
}

/* 0x444db0 */
uint32_t AM_FASTCALL ObjectAnimation_LoadImages(uint32_t index, struct ObjectAnimation *animation, uint32_t object_subtype, int32_t object_type, uint32_t sprite_directory, int32_t *load_stats)
{
    int32_t image_count;
    int32_t search_done = 0;
    int32_t array_bytes;
    int32_t load_result;
    int32_t image_index;
    HANDLE find_handle;
    char bitmap_prefix[9];
    char matching_name[MAX_PATH];
    WIN32_FIND_DATAA find_record;
    char search_pattern[0x100];
    char object_directory[0x104];

    (void)index;
    load_stats[0] = 0;
    load_stats[1] = 0;
    load_stats[2] = 0;
    load_stats[3] = 0;
    load_stats[4] = 0;

    lib_sprintf(object_directory, g_objectDirectoryFormat, sprite_directory, ((const char *const *)g_objectTypeDirectories)[object_type]);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)object_directory))->DriveManager_ChdirDotThenPath();
    lib_sprintf(search_pattern, g_bitmapSearchFormat, object_subtype);
    find_handle = imp_FindFirstFileA(search_pattern, &find_record);
    if (find_handle == INVALID_HANDLE_VALUE)
        return (uint32_t)-1;
    if (find_record.cFileName[8] != '_')
        strcpy(matching_name, find_record.cFileName);
    memcpy(bitmap_prefix, find_record.cFileName, 8);
    bitmap_prefix[8] = 0;
    image_count = 1;

    do {
        if (imp_FindNextFileA(find_handle, &find_record)) {
            if (lib_strnicmp(bitmap_prefix, find_record.cFileName, 8) == 0) {
                if (find_record.cFileName[8] != '_')
                    strcpy(matching_name, find_record.cFileName);
                image_count++;
            }
        } else if (imp_GetLastError() == ERROR_NO_MORE_FILES) {
            search_done = 1;
        }
    } while (!search_done);
    imp_FindClose(find_handle);

    lib_sprintf(search_pattern, g_animationSearchFormat, bitmap_prefix);
    find_handle = imp_FindFirstFileA(search_pattern, &find_record);
    if (find_handle != INVALID_HANDLE_VALUE) {
        find_record.cFileName[12] = 0;
        animation->frame_count = (int16_t)lib_atoi((uint32_t)(uintptr_t)&find_record.cFileName[10]);
        animation->frame_duration_ms = (int16_t)lib_atoi((uint32_t)(uintptr_t)&find_record.cFileName[13]);
        imp_FindClose(find_handle);
        animation->base_image_count = (int16_t)(image_count - animation->frame_count + 1);
    } else {
        animation->frame_count = 0;
        animation->base_image_count = (int16_t)image_count;
    }

    load_stats[0] = image_count;
    array_bytes = image_count * (int32_t)sizeof(struct ObjectSpriteImage);
    load_stats[1] = array_bytes;
    animation->images = (struct ObjectSpriteImage *)(uintptr_t)lib_malloc((uint32_t)array_bytes);
    if (animation->images == 0)
        return (uint32_t)-1;
    memset(animation->images, 0, (uint32_t)array_bytes);

    load_result = Image_LoadSprite((struct Image *)animation->images, bitmap_prefix, 0x100);
    if (load_result == 0)
        return (uint32_t)-1;
    load_stats[2] += load_result;
    load_stats[3] += load_result;

    for (image_index = 1; image_index < image_count; image_index++) {
        lib_sprintf(search_pattern, g_frameNameFormat, bitmap_prefix, image_index - 1);
        load_result = Image_LoadSprite((struct Image *)&animation->images[image_index], search_pattern, 0x100);
        if (load_result == 0)
            return (uint32_t)-1;
        load_stats[2] += load_result;
    }
    return 1;
}

/* 0x4450c0 */
uint32_t ObjUntyped::File_Exists(void)
{
    char * file_path = (char *)this;
    struct {
        uint8_t find_record[0x140];
    } find_data;
    HANDLE find_handle;
    int file_exists;

    find_handle = imp_FindFirstFileA(file_path, (struct _WIN32_FIND_DATAA *)((void *)&find_data));
    imp_FindClose(find_handle);
    file_exists = 1;
    if (find_handle == (HANDLE)0xffffffff) {
        file_exists = 0;
    }
    return file_exists;
}

/* 0x4450f0 */
uint32_t ObjUntyped::ObjectArchive_Open(void)
{
    uint32_t archive_directory = (uint32_t)this;

    uint32_t archive_signature;
    uint32_t file_handle;
    int32_t slot_count;
    struct ObjectArchiveSlot *entries;
    int32_t slot_index;

    archive_signature = 0;

    if (g_objectArchiveFile != 0) {
        ObjectArchive_Close();
    }

    ((struct ObjUntyped *)((int32_t)archive_directory))->DriveManager_ChdirDotThenPath();

    file_handle = lib_fopen((uint32_t)(uintptr_t)g_objectArchiveName, (uint32_t)(uintptr_t)s_rb);
    g_objectArchiveFile = file_handle;
    if (file_handle == 0) {
        return 0;
    }

    lib_fread((uint32_t)(uintptr_t)&archive_signature, 4, 1, file_handle);
    if (archive_signature != 0x7e47eb9) {
        return 0;
    }

    lib_fread((uint32_t)(uintptr_t)g_objectArchiveHeaderTable, 4, 0x100, file_handle);
    lib_fread((uint32_t)(uintptr_t)&g_objectArchiveSlotCount, 4, 1, file_handle);

    slot_count = (int32_t)g_objectArchiveSlotCount;
    g_archiveSlotDiskBytes = 8;

    if (slot_count <= 0) {
        return 1;
    }

    entries = (struct ObjectArchiveSlot *)(uintptr_t)lib_malloc((uint32_t)slot_count * sizeof(struct ObjectArchiveSlot));
    g_objectArchiveSlots = (uint32_t)(uintptr_t)entries;
    if (entries == NULL) {
        return 0;
    }

    memset(entries, 0, (size_t)slot_count * sizeof(struct ObjectArchiveSlot));

    slot_index = 0;
    do {
        lib_fread((uint32_t)(uintptr_t)&entries[slot_index], g_archiveSlotDiskBytes, 1, file_handle);
        slot_index++;
    } while (slot_index < slot_count);

    return 1;
}

/* 0x445220 */
uint32_t ObjectArchive_Close(void)
{

    if (g_objectArchiveFile != 0) {
        lib_fclose((int32_t)g_objectArchiveFile);
        int32_t slot_count = (int32_t)g_objectArchiveSlotCount;
        g_objectArchiveFile = 0;

        if (slot_count > 0) {
            int32_t slot_index = 0;
            do {
                struct ObjectArchiveSlot *entries = (struct ObjectArchiveSlot *)(uintptr_t)g_objectArchiveSlots;
                struct Image *obj = entries[slot_index].image;
                if (obj != NULL) {
                    ((struct Image *)(obj))->Release();
                    entries = (struct ObjectArchiveSlot *)(uintptr_t)g_objectArchiveSlots;
                    lib_free(entries[slot_index].image);
                }
                slot_index++;
            } while (slot_index < (int32_t)g_objectArchiveSlotCount);
        }

        if (g_objectArchiveSlots != 0) {
            lib_free((void *)(uintptr_t)g_objectArchiveSlots);
        }

        memset(g_objectArchiveStateAddress, 0, 0x103 * sizeof(uint32_t));
    }

    return 0;
}

/* 0x4452a0 */
int32_t AM_FASTCALL ObjectArchive_PackKey(int32_t object_type, int32_t object_subtype, int32_t frame_index)
{
    int32_t packed_key = object_type;
    packed_key = packed_key << 10;
    packed_key = packed_key + object_subtype;
    packed_key = packed_key << 5;
    packed_key = packed_key + frame_index;
    return packed_key;
}

/* 0x4452c0 */
int32_t ObjUntyped::ObjectArchive_FindSlot(void)
{
    int32_t key = (int32_t)this;

    uint32_t slot_count = g_objectArchiveSlotCount;
    struct ObjectArchiveSlot *table = (struct ObjectArchiveSlot *)g_objectArchiveSlots;
    uint32_t lower_index = 0;
    uint32_t upper_index = slot_count;

    if (slot_count <= 0) {
        return -1;
    }

    while (lower_index < upper_index) {
        uint32_t middle_index = lower_index + ((upper_index - lower_index) >> 1);
        int32_t slot_key = table[middle_index].key;
        if (slot_key == key) {
            return (int32_t)middle_index;
        }
        if (slot_key < key) {
            lower_index = middle_index + 1;
        } else {
            upper_index = middle_index;
        }
    }

    return -1;
}

/* 0x445300 */
struct IDirectDrawSurface * AM_FASTCALL Surface_LoadPixels(void *file_handle, uint32_t pixel_bytes, int32_t width, int32_t height)
{
    uint8_t *pixels;
    DDSURFACEDESC surface_desc;
    DDSCAPS surface_caps;
    DWORD total_video_bytes;
    DWORD free_video_bytes;
    uint32_t use_system_memory;
    IDirectDrawSurface *surface;
    volatile uint32_t stack_frame_padding[4];

    stack_frame_padding[0] = 0;

    pixels = (uint8_t *)(uintptr_t)lib_malloc(pixel_bytes);
    if (pixels == NULL) {
        return NULL;
    }

    if (lib_fread((uint32_t)(uintptr_t)pixels, pixel_bytes, 1U, (uint32_t)(uintptr_t)file_handle) != 1U) {
        lib_free(pixels);
        return NULL;
    }

    surface_desc.dwSize = sizeof(surface_desc);
    surface_desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
    surface_desc.dwHeight = (DWORD)height;
    surface_desc.dwWidth = (DWORD)width;
    surface_desc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;

    surface_caps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
    use_system_memory = 0U;
    if (g_directDrawTwo != NULL) {
        free_video_bytes = 0;
        IDirectDraw2_GetAvailableVidMem(g_directDrawTwo, &surface_caps, &total_video_bytes, &free_video_bytes);
        if (free_video_bytes < pixel_bytes) {
            use_system_memory = DDSCAPS_OFFSCREENPLAIN;
        }
    } else {
        use_system_memory = DDSCAPS_OFFSCREENPLAIN;
    }

    if (use_system_memory != 0U) {
        surface_desc.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY;
    }

    if (IDirectDraw_CreateSurface(g_directDraw, &surface_desc, &surface, NULL) != DD_OK) {
        if (use_system_memory != 0U) {
            return NULL;
        }
        surface_desc.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY;
        if (IDirectDraw_CreateSurface(g_directDraw, &surface_desc, &surface, NULL) != DD_OK) {
            return NULL;
        }
    }

    IDirectDrawSurface_Restore(surface);
    if (IDirectDrawSurface_Lock(surface, NULL, &surface_desc, DDLOCK_WAIT, NULL) == DD_OK) {
        if (Bitmap_CopyIndexedPixels((uint8_t *)surface_desc.lpSurface, surface_desc.lPitch, pixels, width, height, g_bitmapRemap) != 0) {
            uint32_t color_key_index;

            IDirectDrawSurface_Unlock(surface, surface_desc.lpSurface);
            color_key_index = Palette_MatchSurfaceColor(surface, 0xffffffffU);
            Surface_SetSourceColorKey(surface, color_key_index);
        } else {
            IDirectDrawSurface_Release(surface);
        }
    } else {
        IDirectDrawSurface_Release(surface);
    }

    lib_free(pixels);
    return surface;
}

/* 0x4454c0 */
struct Image * ObjUntyped::ObjectArchive_LoadImage(void)
{
    int32_t slot_index = (int32_t)this;
    struct Image *obj;
    uint32_t flags_or_size;
    uint32_t dimension;
    uint32_t image_key;

#define ENTRY (((struct ObjectArchiveSlot *)(uintptr_t)g_objectArchiveSlots)[slot_index])
    ENTRY.image = (struct Image *)(uintptr_t)lib_malloc(sizeof(struct Image));
    obj = ENTRY.image;
    if (obj == NULL) {
        return NULL;
    }
    ENTRY.reference_count = 1;
    memset(obj, 0, sizeof(*obj));

    if (lib_fseek(g_objectArchiveFile, ENTRY.file_offset, 0) != 0) {
        goto	fail;
    }
    lib_fread((uint32_t)(uintptr_t)&image_key, 4, 1, g_objectArchiveFile);
    if (image_key != ENTRY.key) {
        goto	fail;
    }

    lib_fread((uint32_t)(uintptr_t)&dimension, 4, 1, g_objectArchiveFile);
    obj->source_rect.top = 0;
    obj->source_rect.left = 0;
    obj->source_rect.right = (LONG)dimension;
    lib_fread((uint32_t)(uintptr_t)&dimension, 4, 1, g_objectArchiveFile);
    obj->source_rect.bottom = (LONG)dimension;

    lib_fread((uint32_t)(uintptr_t)&flags_or_size, 4, 1, g_objectArchiveFile);
    obj->flags = (uint16_t)flags_or_size;
    if (flags_or_size & 0x04) {
        obj->renderer = 0;
    } else if (flags_or_size & 0x08) {
        obj->renderer = 1;
    } else if (flags_or_size & 0x10) {
        obj->renderer = 2;
    } else if (flags_or_size & 0x20) {
        obj->renderer = 3;
    } else if (flags_or_size & 0x02) {
        obj->renderer = 4;
    } else {
        obj->renderer = 5;
    }

    lib_fread((uint32_t)(uintptr_t)&obj->hotspot_x, 4, 1, g_objectArchiveFile);
    lib_fread((uint32_t)(uintptr_t)obj->base_hotspot_bytes, 4, 1, g_objectArchiveFile);

    lib_fread((uint32_t)(uintptr_t)&flags_or_size, 4, 1, g_objectArchiveFile);
    if ((int32_t)flags_or_size > 0) {
        if (obj->renderer == 5) {
            obj->source_surface = Surface_LoadPixels((void *)(uintptr_t)g_objectArchiveFile, flags_or_size,
                                         obj->source_rect.right, obj->source_rect.bottom);
        } else {
            obj->source_surface = (IDirectDrawSurface *)(uintptr_t)
                Bitmap_ReadRemappedRuns(g_objectArchiveFile, flags_or_size, obj->renderer);
        }
    }

    lib_fread((uint32_t)(uintptr_t)&flags_or_size, 4, 1, g_objectArchiveFile);
    if ((int32_t)flags_or_size > 0) {
        obj->shadow_runs = (void *)(uintptr_t)lib_malloc(flags_or_size);
        if (obj->shadow_runs == NULL) {
            goto	fail;
        }
        lib_fread((uint32_t)(uintptr_t)obj->shadow_runs, flags_or_size, 1, g_objectArchiveFile);
    }

    lib_fread((uint32_t)(uintptr_t)&flags_or_size, 4, 1, g_objectArchiveFile);
    if ((int32_t)flags_or_size > 0) {
        obj->mask_pixels = (void *)(uintptr_t)lib_malloc(flags_or_size);
        if (obj->mask_pixels == NULL) {
            goto	fail;
        }
        lib_fread((uint32_t)(uintptr_t)obj->mask_pixels, flags_or_size, 1, g_objectArchiveFile);
    }

    lib_fread((uint32_t)(uintptr_t)obj->aux_rect, sizeof(obj->aux_rect), 1, g_objectArchiveFile);
    obj->archive_slot_number = slot_index + 1;
    return obj;

fail:
    ENTRY.reference_count = 0;
    if (obj->source_surface != NULL) {
        lib_free(obj->source_surface);
    }
    if (obj->shadow_runs != NULL) {
        lib_free(obj->shadow_runs);
    }
    if (obj->mask_pixels != NULL) {
        lib_free(obj->mask_pixels);
    }
    lib_free(ENTRY.image);
    ENTRY.image = NULL;
    return NULL;
}

/* 0x445790 */
struct Image * AM_FASTCALL ObjectArchive_AcquireImage(int32_t object_type, int32_t object_subtype, int32_t frame_index)
{

    if (g_objectArchiveFile == 0) {
        return NULL;
    }

    int32_t packed_key = ObjectArchive_PackKey(object_type, object_subtype, frame_index);
    int32_t slot_index = ((struct ObjUntyped *)(packed_key))->ObjectArchive_FindSlot();
    if (slot_index < 0) {
        return NULL;
    }

    struct ObjectArchiveSlot *entries = (struct ObjectArchiveSlot *)(uintptr_t)g_objectArchiveSlots;
    if (entries[slot_index].reference_count > 0) {
        entries[slot_index].reference_count++;
        entries = (struct ObjectArchiveSlot *)(uintptr_t)g_objectArchiveSlots;
        return entries[slot_index].image;
    }

    if (((struct ObjUntyped *)(slot_index))->ObjectArchive_LoadImage() == NULL) {
        return NULL;
    }

    entries = (struct ObjectArchiveSlot *)(uintptr_t)g_objectArchiveSlots;
    return entries[slot_index].image;
}

/* 0x445800 */
void Image::ObjectArchive_ReleaseImage(void)
{
    struct Image * obj = this;
    int32_t slot_number;
    uint32_t slot_index;

    if (obj == NULL) {
        return;
    }
    slot_number = obj->archive_slot_number;
    if (slot_number < 1 || slot_number > (int32_t)g_objectArchiveSlotCount) {
        return;
    }

    slot_index = (uint32_t)(slot_number - 1);
#define ENTRY (((struct ObjectArchiveSlot *)(uintptr_t)g_objectArchiveSlots)[slot_index])
    ENTRY.reference_count = (int32_t)((uint32_t)ENTRY.reference_count - 1U);
    if (ENTRY.reference_count <= 0) {
        ((struct Image *)(ENTRY.image))->Release();
        lib_free(ENTRY.image);
        ENTRY.image = NULL;
    }
}

/* 0x445860 */
uint32_t ObjectArchive_ReloadLostSurfaces(void)
{

    if (g_useImageCache == 0) {
        return 0;
    }
    int32_t slot_count = (int32_t)g_objectArchiveSlotCount;
    if (slot_count <= 0) {
        return (uint32_t)slot_count;
    }

    int32_t slot_index = 0;
#define ENTRY (((struct ObjectArchiveSlot *)(uintptr_t)g_objectArchiveSlots)[slot_index])
    do {
        if (ENTRY.reference_count <= 0) {
            continue;
        }
        struct Image *obj = ENTRY.image;
        if (obj == NULL || obj->renderer != 5 || obj->source_surface == NULL) {
            continue;
        }

        IDirectDrawSurface *surface = obj->source_surface;
        const IDirectDrawSurfaceVtbl *surface_vtable = surface->lpVtbl;
        if (surface_vtable->IsLost(surface) != DDERR_SURFACELOST) {
            continue;
        }
        surface_vtable->Release(surface);
        obj->source_surface = NULL;

        if (lib_fseek(g_objectArchiveFile, ENTRY.file_offset, 0) == 0) {
            uint32_t image_key;
            lib_fread((uint32_t)(uintptr_t)&image_key, 4, 1, g_objectArchiveFile);
            if (image_key == ENTRY.key) {
                uint32_t skipped_dimension;
                uint32_t pixel_bytes;
                uint32_t skipped_hotspots;
                lib_fread((uint32_t)(uintptr_t)&skipped_dimension, 4, 1, g_objectArchiveFile);
                lib_fread((uint32_t)(uintptr_t)&skipped_dimension, 4, 1, g_objectArchiveFile);
                lib_fread((uint32_t)(uintptr_t)&pixel_bytes, 4, 1, g_objectArchiveFile);
                lib_fread((uint32_t)(uintptr_t)&skipped_hotspots, 4, 1, g_objectArchiveFile);
                lib_fread((uint32_t)(uintptr_t)&skipped_hotspots, 4, 1, g_objectArchiveFile);
                lib_fread((uint32_t)(uintptr_t)&pixel_bytes, 4, 1, g_objectArchiveFile);
                if ((int32_t)pixel_bytes > 0) {
                    obj->source_surface = Surface_LoadPixels((void *)(uintptr_t)g_objectArchiveFile, pixel_bytes,
                                                 obj->source_rect.right,
                                                 obj->source_rect.bottom);
                }
                obj->archive_slot_number = slot_index + 1;
                continue;
            }
        }

        ENTRY.reference_count = 0;
        if (obj->source_surface != NULL) {
            lib_free(obj->source_surface);
        }
        if (obj->shadow_runs != NULL) {
            lib_free(obj->shadow_runs);
        }
        if (obj->mask_pixels != NULL) {
            lib_free(obj->mask_pixels);
        }
        lib_free(ENTRY.image);
        ENTRY.image = NULL;
    } while (++slot_index < (int32_t)g_objectArchiveSlotCount);
    return (uint32_t)slot_index;
}
