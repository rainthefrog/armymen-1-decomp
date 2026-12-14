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

/* 0x412610 */
uint32_t AM_FASTCALL File_ReadShortText(uint32_t base_name, char *text_buffer)
{

    char text_path[0x2c];
    uint32_t file_handle;
    uint32_t file_size;
    int32_t remaining_length;
    int32_t text_index;
    uint8_t character;

    lib_sprintf(text_path, g_textPathFormat, base_name);

    file_handle = lib_fopen((uint32_t)text_path, (uint32_t)g_textReadMode);
    if (file_handle == 0) {
        return 0;
    }

    lib_fseek(file_handle, 0, 2);

    file_size = lib_ftell(file_handle);

    lib_fseek(file_handle, 0, 0);

    if ((int32_t)file_size >= 0x20) {
        return 0;
    }

    lib_fread((uint32_t)text_buffer, file_size, 1, file_handle);

    text_index = 0;

    {
        char *scan_start = text_buffer;
        int32_t scan_counter = -1;
        while (scan_start[scan_counter + 0x7fffffff] != 0) {
            scan_counter--;
        }
        remaining_length = (~scan_counter) - 1;
    }

    if (remaining_length <= 0) {
        lib_fclose(file_handle);
        return 1;
    }

    do {
        character = (uint8_t)text_buffer[text_index];
        if (character == 0x0a || character == 0x0d || (int8_t)character < 0) {
            text_buffer[text_index] = 0x00;
        }
        text_index++;

        {
            char *scan_start = text_buffer + text_index;
            int32_t scan_counter = -1;
            while (scan_start[scan_counter + 0x7fffffff] != 0) {
                scan_counter--;
            }
            remaining_length = (~scan_counter) - 1;
        }
    } while (text_index < remaining_length);

    lib_fclose(file_handle);
    return 1;
}

/* 0x4126e0 */
int32_t AM_FASTCALL BitmapCache_AcquireBitmap(const char *name, struct ConvertedBitmap **bitmap_output, uint32_t flags, struct BitmapCacheEntry **cache_entry_output)
{
    int cache_index;
    struct BitmapCacheEntry *entry;
    int32_t loaded;

    for (cache_index = 0; cache_index < 256; cache_index++) {
        entry = &g_bitmapCache[cache_index];
        if (strcmp(name, entry->name) == 0) {
            if (flags != entry->requested_flags) {
                return 0;
            }
            *bitmap_output = &entry->bitmap;
            *cache_entry_output = entry;
            entry->reference_count++;
            return entry->load_result;
        }
    }

    entry = NULL;
    for (cache_index = 0; cache_index < 256; cache_index++) {
        if (g_bitmapCache[cache_index].name[0] == '\0') {
            entry = &g_bitmapCache[cache_index];
            break;
        }
    }
    if (entry == NULL) {
        return 0;
    }

    memset(entry, 0, sizeof(*entry));
    entry->requested_flags = flags;
    entry->bitmap.format_flags = flags;
    loaded = Bitmap_ConvertByName(name, &entry->bitmap);
    entry->load_result = loaded;
    if (loaded <= 0) {
        memset(entry, 0, sizeof(*entry));
        return 0;
    }

    entry->reference_count = 1;
    lib_sprintf(entry->name, g_stringFormat, name);
    *bitmap_output = &entry->bitmap;
    *cache_entry_output = entry;
    return entry->load_result;
}

/* 0x412840 */
int32_t AM_FASTCALL Image_LoadBitmap(struct Image *image, const char *bitmap_name, uint32_t requested_flags)
{

    struct ConvertedBitmap out_img;
    struct ConvertedBitmap *bmp = &out_img;
    char redirect_name[0x20];
    int32_t load_result;

    memset(image, 0, sizeof(*image));

    if (File_ReadShortText((uint32_t)(uintptr_t)bitmap_name, redirect_name) != 0) {
        load_result = BitmapCache_AcquireBitmap(redirect_name, &bmp, requested_flags, &image->cache_entry);
    } else {
        out_img.format_flags = requested_flags;
        load_result = Bitmap_ConvertByName(bitmap_name, &out_img);
    }

    if (load_result == 0) {
        image->source_surface = NULL;
        return 0;
    }

    image->source_surface = (struct IDirectDrawSurface *)(bmp->storage);
    image->color_key_index = (uint8_t)bmp->color_key;
    image->source_rect.top = 0;
    image->source_rect.left = 0;
    image->source_rect.right = bmp->width;
    image->source_rect.bottom = bmp->height;
    image->hotspot_x = (int16_t)bmp->horizontal_pixel_density;
    image->hotspot_y = (int16_t)bmp->vertical_pixel_density;
    image->base_hotspot_words[0] = (uint16_t)(bmp->horizontal_pixel_density >> 16);
    image->base_hotspot_words[1] = (uint16_t)(bmp->vertical_pixel_density >> 16);

    {
        int16_t hotspot_component;
        hotspot_component = image->hotspot_x;
        if (hotspot_component > 0x2a8) image->hotspot_x = 0; else {
            if (hotspot_component < -0x2a8) image->hotspot_x = 0;
        }
        hotspot_component = image->hotspot_y;
        if (hotspot_component > 0x2a8) image->hotspot_y = 0; else {
            if (hotspot_component < -0x2a8) image->hotspot_y = 0;
        }
        hotspot_component = (int16_t)image->base_hotspot_words[0];
        if (hotspot_component > 0x2a8) image->base_hotspot_words[0] = 0; else {
            if (hotspot_component < -0x2a8) image->base_hotspot_words[0] = 0;
        }
        hotspot_component = (int16_t)image->base_hotspot_words[1];
        if (hotspot_component > 0x2a8) image->base_hotspot_words[1] = 0; else {
            if (hotspot_component < -0x2a8) image->base_hotspot_words[1] = 0;
        }
    }

    image->flags |= (uint16_t)(requested_flags & 3);
    image->flags |= (uint16_t)(bmp->format_flags & 0x1c);
    image->remap_table = NULL;

    if (bmp->format_flags & 4) {
        image->renderer = 0;
    } else if (bmp->format_flags & 8) {
        image->renderer = 1;
    } else if (bmp->format_flags & 0x10) {
        image->renderer = 2;
    } else if (requested_flags & 2) {
        image->renderer = 4;
    } else {
        image->renderer = 5;
    }
    return load_result;
}

/* 0x412a00 */
int32_t AM_FASTCALL Image_LoadSprite(struct Image *image, const char *sprite_name, uint32_t requested_flags)
{
    char bitmap_path[0x2000];
    char shadow_path[0x2000];
    char rect_path[0x100];
    char mask_path[0x100];
    char redirect_name[0x2000];
    WIN32_FIND_DATAA find_record;
    struct ConvertedBitmap converted_bitmap;
    struct ConvertedBitmap *rec;
    uint32_t load_result;
    uint16_t image_flags;
    HANDLE find_handle;
    int word_index;

    for (word_index = 0; word_index < 0x12; word_index++) {
        ((uint32_t *)image)[word_index] = 0;
    }
    rec = &converted_bitmap;
    lib_sprintf(bitmap_path, g_bitmapPathFormat, sprite_name);
    if (File_ReadShortText((uint32_t)(uintptr_t)bitmap_path, redirect_name) == 0) {
        converted_bitmap.format_flags = requested_flags;
        load_result = Bitmap_ConvertByName(bitmap_path, &converted_bitmap);
        if (load_result == 0) {
            image->source_surface = NULL;
            return 0;
        }
    } else {
        lib_sprintf(shadow_path, g_bitmapPathFormat, redirect_name);
        load_result = BitmapCache_AcquireBitmap(shadow_path, &rec, requested_flags, &image->cache_entry);
        if (load_result == 0) {
            image->source_surface = NULL;
            return 0;
        }
    }

    image->pixels = (uint8_t *)rec->storage;
    image->color_key_index = (uint8_t)rec->color_key;
    image->source_rect.top = 0;
    image->source_rect.left = 0;
    image->source_rect.right = rec->width;
    image->source_rect.bottom = rec->height;
    image->hotspot_x = (int16_t)rec->horizontal_pixel_density;
    image->hotspot_y = (int16_t)rec->vertical_pixel_density;
    image->base_hotspot_words[0] = (uint16_t)(rec->horizontal_pixel_density >> 16);
    image->base_hotspot_words[1] = (uint16_t)(rec->vertical_pixel_density >> 16);
    if (image->hotspot_x > 0x2a8 || image->hotspot_x < -0x2a8) {
        image->hotspot_x = 0;
    }
    if (image->hotspot_y > 0x2a8 || image->hotspot_y < -0x2a8) {
        image->hotspot_y = 0;
    }
    if ((int16_t)image->base_hotspot_words[0] > 0x2a8 || (int16_t)image->base_hotspot_words[0] < -0x2a8) {
        image->base_hotspot_words[0] = 0;
    }
    if ((int16_t)image->base_hotspot_words[1] > 0x2a8 || (int16_t)image->base_hotspot_words[1] < -0x2a8) {
        image->base_hotspot_words[1] = 0;
    }

    image->flags |= (uint16_t)(requested_flags & 3);
    image->flags |= (uint16_t)(rec->format_flags & 4);
    image->flags |= (uint16_t)(rec->format_flags & 8);
    image->remap_table = NULL;
    image->flags |= (uint16_t)(rec->format_flags & 0x10);
    image_flags = image->flags;
    if (image_flags & 4) {
        image->renderer = 0;
    } else if (image_flags & 8) {
        image->renderer = 1;
    } else if (image_flags & 0x10) {
        image->renderer = 2;
    } else if (image_flags & 2) {
        image->renderer = 4;
    } else {
        image->renderer = 5;
    }

    if (image->cache_entry == NULL) {
        lib_sprintf(shadow_path, g_shadowPathFormat, sprite_name);
        find_handle = imp_FindFirstFileA(shadow_path, &find_record);
        if (find_handle != INVALID_HANDLE_VALUE) {
            Image_LoadShadow((int32_t)(uintptr_t)image, (uint32_t)(uintptr_t)shadow_path);
            imp_FindClose(find_handle);
        }
    } else if (image->cache_entry->cached_shadow_data == NULL) {
        lib_sprintf(shadow_path, g_shadowPathFormat, redirect_name);
        find_handle = imp_FindFirstFileA(shadow_path, &find_record);
        if (find_handle != INVALID_HANDLE_VALUE) {
            Image_LoadShadow((int32_t)(uintptr_t)image, (uint32_t)(uintptr_t)shadow_path);
            image->cache_entry->cached_shadow_data = image->shadow_runs;
            imp_FindClose(find_handle);
        }
    } else {
        image->shadow_runs = image->cache_entry->cached_shadow_data;
    }

    if (image->cache_entry == NULL) {
        lib_sprintf(mask_path, g_maskPathFormat, sprite_name);
        find_handle = imp_FindFirstFileA(mask_path, &find_record);
        if (find_handle != INVALID_HANDLE_VALUE) {
            Image_LoadMask((struct Image *)((int32_t)(uintptr_t)image), (uint32_t)(uintptr_t)mask_path);
            imp_FindClose(find_handle);
        }
    } else if (image->cache_entry->mask_pixels == NULL) {
        lib_sprintf(mask_path, g_maskPathFormat, redirect_name);
        find_handle = imp_FindFirstFileA(mask_path, &find_record);
        if (find_handle != INVALID_HANDLE_VALUE) {
            Image_LoadMask((struct Image *)((int32_t)(uintptr_t)image), (uint32_t)(uintptr_t)mask_path);
            image->cache_entry->mask_pixels = image->mask_pixels;
            imp_FindClose(find_handle);
        }
    } else {
        image->flags |= 0x40;
        image->mask_pixels = image->cache_entry->mask_pixels;
    }

    if (image->cache_entry == NULL) {
        lib_sprintf(rect_path, g_auxRectPathFormat, sprite_name);
        find_handle = imp_FindFirstFileA(rect_path, &find_record);
        if (find_handle != INVALID_HANDLE_VALUE) {
            Image_LoadAuxRect((struct Image *)((int32_t)(uintptr_t)image), (const char *)((uint32_t)(uintptr_t)rect_path));
            imp_FindClose(find_handle);
        }
        return (int32_t)load_result;
    }
    if (image->cache_entry->has_aux_rect == 0) {
        lib_sprintf(rect_path, g_auxRectPathFormat, redirect_name);
        find_handle = imp_FindFirstFileA(rect_path, &find_record);
        if (find_handle != INVALID_HANDLE_VALUE) {
            Image_LoadAuxRect((struct Image *)((int32_t)(uintptr_t)image), (const char *)((uint32_t)(uintptr_t)rect_path));
            for (word_index = 0; word_index < 4; word_index++) {
                image->cache_entry->aux_rect[word_index] = ((uint32_t *)image->aux_rect)[word_index];
            }
            image->cache_entry->has_aux_rect = 1;
            imp_FindClose(find_handle);
        }
        return (int32_t)load_result;
    }
    for (word_index = 0; word_index < 4; word_index++) {
        ((uint32_t *)image->aux_rect)[word_index] = image->cache_entry->aux_rect[word_index];
    }
    image->flags |= 0x20;
    return (int32_t)load_result;
}

/* 0x412e30 */
int32_t AM_FASTCALL Image_InitFromDib(struct Image *image, uint32_t header_palette, uint32_t source_pixels, struct ConvertedBitmap *converted_bitmap, uint32_t table)
{
    int32_t conversion_result;
    uint16_t image_flags;

    memset(image, 0, sizeof *image);
    conversion_result = Bitmap_ConvertIndexedImage((struct IndexedBitmapHeader *)(uintptr_t)header_palette, (int32_t)source_pixels, converted_bitmap,
                               (void *)(uintptr_t)table);
    if (conversion_result == 0) {
        return 0;
    }

    image->mask_pixels = NULL;
    image->source_surface = (IDirectDrawSurface *)converted_bitmap->storage;
    image->shadow_runs = NULL;
    image->source_rect.top = 0;
    image->color_key_index = (uint8_t)converted_bitmap->color_key;
    image->source_rect.left = 0;
    image->source_rect.right = converted_bitmap->width;
    image->source_rect.bottom = converted_bitmap->height;
    image->hotspot_x = (int16_t)converted_bitmap->horizontal_pixel_density;
    image->hotspot_y = (int16_t)converted_bitmap->vertical_pixel_density;
    if (image->hotspot_x > 0x2a8 || image->hotspot_x < -0x2a8) {
        image->hotspot_x = 0;
    }
    if (image->hotspot_y > 0x2a8 || image->hotspot_y < -0x2a8) {
        image->hotspot_y = 0;
    }

    image->flags &= 0xffdf;
    image->flags |= (uint16_t)(converted_bitmap->format_flags & 0x1);
    image->flags |= (uint16_t)(converted_bitmap->format_flags & 0x2);
    image->flags |= (uint16_t)(converted_bitmap->format_flags & 0x4);
    image->flags |= (uint16_t)(converted_bitmap->format_flags & 0x8);
    image_flags = (uint16_t)(image->flags | (converted_bitmap->format_flags & 0x10));
    image->remap_table = NULL;
    image->flags = image_flags;

    if (image_flags & 0x4) {
        image->renderer = 0;
    } else if (image_flags & 0x8) {
        image->renderer = 1;
    } else if (image_flags & 0x10) {
        image->renderer = 2;
    } else if (image_flags & 0x2) {
        image->renderer = 4;
    } else {
        image->renderer = 5;
    }
    return conversion_result;
}

/* 0x412f70 */
uint32_t AM_FASTCALL Image_BlitToBack(struct Image *image, int32_t x, int32_t y)
{
    uint32_t empty_result = 0;
    DDSURFACEDESC surface_desc;
    uint16_t image_flags;
    int32_t row_count;
    uint8_t *destination_pixels;
    HRESULT surface_result;

    if (image == NULL || image->source_surface == NULL) {
        return empty_result;
    }
    image_flags = image->flags;
    if ((image_flags & 0x3c) != 0) {
        return empty_result;
    }

    if ((image_flags & 2) == 0) {
        uint32_t blit_flags = 0x11;
        if ((image_flags & 1) != 0) {
            blit_flags = 0x10;
        }
        surface_result = IDirectDrawSurface_BltFast(g_backSurface, (DWORD)(x - image->hotspot_x),
                                        (DWORD)(y - image->hotspot_y), image->source_surface,
                                        &image->source_rect, blit_flags);
        return (uint32_t)surface_result;
    }

    row_count = image->source_rect.bottom - image->source_rect.top;
    surface_desc.dwSize = sizeof(DDSURFACEDESC);
    surface_result = IDirectDrawSurface_Lock(g_backSurface, NULL, &surface_desc, DDLOCK_WAIT, NULL);
    if (surface_result != DD_OK) {
        return (uint32_t)surface_result;
    }

    destination_pixels = (uint8_t *)surface_desc.lpSurface + surface_desc.lPitch * (y - image->hotspot_y) + (x - image->hotspot_x);
    if (image->remap_table == NULL) {
        Rle_BlitTerminatedRows(destination_pixels, surface_desc.lPitch, image->source_surface, row_count);
    } else {
        Rle_BlitRemappedTerminatedRows(destination_pixels, surface_desc.lPitch, (const unsigned char *)(image->source_surface), row_count, (const unsigned char *)((uint32_t)(uintptr_t)image->remap_table));
    }

    surface_result = IDirectDrawSurface_Unlock(g_backSurface, surface_desc.lpSurface);
    return (uint32_t)surface_result;
}

/* 0x413050 */
void AM_FASTCALL Image_BlitToPrimary(struct Image *image, int32_t x, int32_t y)
{
    if (image == NULL || image->source_surface == NULL)
        return;
    uint16_t image_flags = image->flags;
    if (image_flags & 0x3e)
        return;
    RECT destination_rect;
    destination_rect.left = g_primaryRect->left - image->hotspot_x + x;
    destination_rect.top = g_primaryRect->top - image->hotspot_y + y;
    destination_rect.right = image->source_rect.right + destination_rect.left;
    destination_rect.bottom = image->source_rect.bottom + destination_rect.top;
    DWORD blit_flags = (image_flags & 1) ? DDBLT_WAIT : (DDBLT_WAIT | DDBLT_KEYSRC);
    IDirectDrawSurface_Blt(g_primarySurface, &destination_rect, image->source_surface, &image->source_rect, blit_flags, NULL);
}

/* 0x4130e0 */
void AM_FASTCALL Image_DrawClipped(struct Image *image, int32_t x, int32_t y)
{
    int32_t destination_x;
    int32_t destination_y;
    RECT clipped_rect;
    uint16_t image_flags;

    if (image == NULL) {
        return;
    }
    if (image->renderer == 3u) {
        if (image->shadow_runs == NULL) {
            return;
        }
    } else if (image->source_surface == NULL) {
        return;
    }

    destination_x = x - (int32_t)image->hotspot_x;
    destination_y = y - (int32_t)image->hotspot_y;
    if (Rect_OffsetAndClip(&image->source_rect, &destination_x, &destination_y, &clipped_rect) == 0) {
        return;
    }

    image_flags = image->flags;
    if ((image_flags & 0x3eu) != 0u) {
        int reuse_lock = (g_guardSurfaceLock != 0u);
        if (!reuse_lock || g_clippedBackLocked == 0u) {
            DDSURFACEDESC surface_desc;
            surface_desc.dwSize = sizeof(surface_desc);
            if (IDirectDrawSurface_Lock(g_backSurface, NULL, &surface_desc, DDLOCK_WAIT, NULL) == DD_OK) {
                g_lockedMapPixels = (uint8_t *)surface_desc.lpSurface;
                g_backPitch = surface_desc.lPitch;
                if (reuse_lock) {
                    g_clippedBackLocked = 1u;
                }
            }
        }
        if (g_lockedMapPixels != NULL) {
            if ((image_flags & 0x3cu) != 0u) {
                switch (image->renderer) {
                case 0:
                    Rle_BlitLongOffsets(destination_x, destination_y, image->pixels,
                                      (uint32_t)clipped_rect.left, clipped_rect.top,
                                      (uint32_t)clipped_rect.right, clipped_rect.bottom);
                    break;
                case 1:
                    Rle_BlitShortOffsets(destination_x, destination_y, image->pixels,
                              (uint32_t)clipped_rect.left, clipped_rect.top,
                              (uint32_t)clipped_rect.right, clipped_rect.bottom);
                    break;
                case 2:
                    if (image->remap_table != NULL) {
                        Rle_BlitRemappedShortOffsets(destination_x, destination_y, image->pixels,
                                  (uint32_t)clipped_rect.left, clipped_rect.top,
                                  (uint32_t)clipped_rect.right, clipped_rect.bottom,
                                  image->remap_table);
                    } else {
                        Rle_BlitShortOffsets(destination_x, destination_y, image->pixels,
                                  (uint32_t)clipped_rect.left, clipped_rect.top,
                                  (uint32_t)clipped_rect.right, clipped_rect.bottom);
                    }
                    break;
                default:
                    break;
                }
                if (image->shadow_runs != NULL) {
                    Rle_RemapMaskedPixels(destination_x, destination_y, (const uint8_t *)image->shadow_runs,
                              (uint32_t)clipped_rect.left, (uint32_t)clipped_rect.top,
                              (uint32_t)clipped_rect.right, (uint32_t)clipped_rect.bottom);
                }
            } else {
                uint32_t pixel_offset = (uint32_t)destination_y * (uint32_t)g_backPitch + (uint32_t)destination_x;
                uint8_t *destination_pixels = g_lockedMapPixels + pixel_offset;
                if (image->remap_table != NULL) {
                    Rle_BlitClippedRemappedRows(destination_pixels, g_backPitch, image->pixels,
                              &clipped_rect, image->remap_table);
                } else {
                    Rle_WalkClippedTerminatedRows((char *)destination_pixels, g_backPitch,
                              (char *)image->pixels, &clipped_rect);
                }
            }
        }
        if (!reuse_lock) {
            IDirectDrawSurface_Unlock(g_backSurface, g_lockedMapPixels);
        }
        return;
    }

    if (g_clippedBackLocked != 0u) {
        IDirectDrawSurface_Unlock(g_backSurface, g_lockedMapPixels);
        g_clippedBackLocked = 0u;
    }
    {
        DWORD blt_flags = (image->flags & 1u)
            ? DDBLTFAST_WAIT
            : (DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY);
        IDirectDrawSurface_BltFast(g_backSurface, (DWORD)destination_x, (DWORD)destination_y,
                                   image->source_surface, &clipped_rect, blt_flags);
    }
}

/* 0x413610 */
uint32_t AM_FASTCALL Image_BlitClippedToPrimary(struct Image *image, int32_t x, int32_t y)
{
    int32_t destination_x;
    int32_t destination_y;
    RECT source;
    RECT destination_rect;
    uint32_t blit_flags;

    if (image->source_surface == NULL) {
        return 0;
    }

    destination_x = x - (int32_t)image->hotspot_x;
    destination_y = y - (int32_t)image->hotspot_y;
    if (Rect_OffsetAndClip(&image->source_rect, &destination_x, &destination_y, &source) == 0) {
        return 0;
    }

    if (g_clippedBackLocked != 0u) {
        IDirectDrawSurface_Unlock(g_primarySurface, g_lockedMapPixels);
        g_clippedBackLocked = 0u;
    }

    blit_flags = (image->flags & 1u) != 0u ? 0x1000000u : 0x1008000u;

    destination_rect.left = destination_x + g_primaryRect->left;
    destination_rect.top = destination_y + g_primaryOriginY;
    destination_rect.right = destination_rect.left - source.left + source.right;
    destination_rect.bottom = destination_rect.top - source.top + source.bottom;

    return (uint32_t)IDirectDrawSurface_Blt(g_primarySurface, &destination_rect,
                                             image->source_surface, &source,
                                             blit_flags, NULL);
}

static void Image_ReleaseData(struct Image *img)
{
    if (img->source_surface != NULL) {
        if (img->flags & 0x1e)
            lib_free(img->source_surface);
        else
            IDirectDrawSurface_Release(img->source_surface);
        img->source_surface = NULL;
    }
    if (img->mask_pixels != NULL && (img->flags & 0x40))
        lib_free(img->mask_pixels);
    img->mask_pixels = NULL;
    if (img->shadow_runs != NULL) {
        lib_free(img->shadow_runs);
        img->shadow_runs = NULL;
    }
}

/* 0x413700 */
void Image::Release(void)
{
    struct Image * image = this;
    struct BitmapCacheEntry *shared;

    shared = image->cache_entry;
    if (shared == NULL) {
        Image_ReleaseData(image);
        return;
    }
    if (--shared->reference_count != 0)
        return;
    Image_ReleaseData(image);
    memset(shared, 0, sizeof *shared);
}

/* 0x4137d0 */
uint32_t AM_FASTCALL Image_GetBounds(const struct Image *image, struct Bounds *bounds)
{
    bounds->x = (int16_t)image->source_rect.left;
    bounds->y = (int16_t)image->source_rect.top;
    bounds->width = (int16_t)((uint16_t)image->source_rect.right - (uint16_t)image->source_rect.left);
    bounds->height = (int16_t)((uint16_t)image->source_rect.bottom - (uint16_t)image->source_rect.top);
    return 0;
}
