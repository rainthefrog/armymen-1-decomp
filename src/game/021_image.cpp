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

#include "hybrid/021_image.h"

/* 0x412610 */
AM_FASTCALL uint32_t File_LoadText(uint32_t arg_1, char *arg_2)
{
    AM_TRACE(0x412610);

    char local_buf[0x2c];
    uint32_t file_handle;
    uint32_t file_size;
    int32_t remaining;
    int32_t offset;
    uint8_t ch;

    lib_sprintf(local_buf, s_4b03e0, arg_1);

    file_handle = lib_fopen((uint32_t)local_buf, (uint32_t)a_4b283c);
    if (file_handle == 0) {
        return 0;
    }

    lib_fseek(file_handle, 0, 2);

    file_size = lib_ftell(file_handle);

    lib_fseek(file_handle, 0, 0);

    if ((int32_t)file_size >= 0x20) {
        return 0;
    }

    lib_fread((uint32_t)arg_2, file_size, 1, file_handle);

    offset = 0;

    {
        char *scan = arg_2;
        int32_t tmp_ecx = -1;
        while (scan[tmp_ecx + 0x7fffffff] != 0) {
            tmp_ecx--;
        }
        remaining = (~tmp_ecx) - 1;
    }

    if (remaining <= 0) {
        lib_fclose(file_handle);
        return 1;
    }

    do {
        ch = (uint8_t)arg_2[offset];
        if (ch == 0x0a || ch == 0x0d || (int8_t)ch < 0) {
            arg_2[offset] = 0x00;
        }
        offset++;

        {
            char *scan = arg_2 + offset;
            int32_t tmp_ecx = -1;
            while (scan[tmp_ecx + 0x7fffffff] != 0) {
                tmp_ecx--;
            }
            remaining = (~tmp_ecx) - 1;
        }
    } while (offset < remaining);

    lib_fclose(file_handle);
    return 1;
}

/* 0x4126e0 */
AM_FASTCALL int32_t NamedBitmapTable4e3b38_FindOrLoad(const char *name, struct DibImage **out_bitmap,
                              uint32_t flags, struct NamedBitmapRecord **out_rec)
{
    int i;
    struct NamedBitmapRecord *entry;
    int32_t loaded;

    AM_TRACE(0x4126e0);

    for (i = 0; i < 256; i++) {
        entry = &g_4e3b38_recs[i];
        if (strcmp(name, entry->name) == 0) {
            if (flags != entry->requested_flags_key) {
                return 0;
            }
            *out_bitmap = &entry->bitmap;
            *out_rec = entry;
            entry->use_count++;
            return entry->load_result;
        }
    }

    entry = NULL;
    for (i = 0; i < 256; i++) {
        if (g_4e3b38_recs[i].name[0] == '\0') {
            entry = &g_4e3b38_recs[i];
            break;
        }
    }
    if (entry == NULL) {
        return 0;
    }

    memset(entry, 0, sizeof(*entry));
    entry->requested_flags_key = flags;
    entry->bitmap.flags = flags;
    loaded = Bitmap_LoadByName(name, &entry->bitmap);
    entry->load_result = loaded;
    if (loaded <= 0) {
        memset(entry, 0, sizeof(*entry));
        return 0;
    }

    entry->use_count = 1;
    lib_sprintf(entry->name, s_4b2840, name);
    *out_bitmap = &entry->bitmap;
    *out_rec = entry;
    return entry->load_result;
}

/* 0x412840 */
AM_FASTCALL int32_t Image_Load(struct Image *img, const char *name, uint32_t flags)
{
    AM_TRACE(0x412840);

    struct DibImage out_img;
    struct DibImage *bmp = &out_img;
    char name_buf[0x20];
    int32_t loaded;

    memset(img, 0, sizeof(*img));

    if (File_LoadText((uint32_t)(uintptr_t)name, name_buf) != 0) {
        loaded = NamedBitmapTable4e3b38_FindOrLoad(name_buf, &bmp, flags, &img->shared_record);
    } else {
        out_img.flags = flags;
        loaded = Bitmap_LoadByName(name, &out_img);
    }

    if (loaded == 0) {
        img->source_surface = NULL;
        return 0;
    }

    img->source_surface = (struct IDirectDrawSurface *)(bmp->surface);
    img->field_0x038 = (uint8_t)bmp->colour_key_index;
    img->source_rect.top = 0;
    img->source_rect.left = 0;
    img->source_rect.right = bmp->width;
    img->source_rect.bottom = bmp->height;
    img->field_0x028 = (int16_t)bmp->x_pels_per_meter;
    img->field_0x02a = (int16_t)bmp->y_pels_per_meter;
    img->field_0x02c_words[0] = (uint16_t)(bmp->x_pels_per_meter >> 16);
    img->field_0x02c_words[1] = (uint16_t)(bmp->y_pels_per_meter >> 16);

    {
        int16_t v;
        v = img->field_0x028;
        if (v > 0x2a8) img->field_0x028 = 0; else {
#ifdef __GNUC__
            __asm__ volatile("" : "+r"(v));
#endif
            if (v < -0x2a8) img->field_0x028 = 0;
        }
        v = img->field_0x02a;
        if (v > 0x2a8) img->field_0x02a = 0; else {
#ifdef __GNUC__
            __asm__ volatile("" : "+r"(v));
#endif
            if (v < -0x2a8) img->field_0x02a = 0;
        }
        v = (int16_t)img->field_0x02c_words[0];
        if (v > 0x2a8) img->field_0x02c_words[0] = 0; else {
#ifdef __GNUC__
            __asm__ volatile("" : "+r"(v));
#endif
            if (v < -0x2a8) img->field_0x02c_words[0] = 0;
        }
        v = (int16_t)img->field_0x02c_words[1];
        if (v > 0x2a8) img->field_0x02c_words[1] = 0; else {
#ifdef __GNUC__
            __asm__ volatile("" : "+r"(v));
#endif
            if (v < -0x2a8) img->field_0x02c_words[1] = 0;
        }
    }

    img->flags |= (uint16_t)(flags & 3);
    img->flags |= (uint16_t)(bmp->flags & 0x1c);
    img->remap_table = NULL;

    if (bmp->flags & 4) {
        img->renderer_selector = 0;
    } else if (bmp->flags & 8) {
        img->renderer_selector = 1;
    } else if (bmp->flags & 0x10) {
        img->renderer_selector = 2;
    } else if (flags & 2) {
        img->renderer_selector = 4;
    } else {
        img->renderer_selector = 5;
    }
    return loaded;
}

/* 0x412a00 */
AM_FASTCALL int32_t Sprite_LoadAssets(struct Image *obj, const char *name, uint32_t flags)
{
    char bmp_name[0x2000];
    char sha_name[0x2000];
    char rec_name[0x100];
    char msk_name[0x100];
    char shared_name[0x2000];
    WIN32_FIND_DATAA find_data;
    struct DibImage local_rec;
    struct DibImage *rec;
    uint32_t loaded;
    uint16_t f;
    HANDLE h;
    int i;

    AM_TRACE(0x412a00);
    for (i = 0; i < 0x12; i++) {
        ((uint32_t *)obj)[i] = 0;
    }
    rec = &local_rec;
    lib_sprintf(bmp_name, s_4b286c, name);
    if (File_LoadText((uint32_t)(uintptr_t)bmp_name, shared_name) == 0) {
        local_rec.flags = flags;
        loaded = Bitmap_LoadByName(bmp_name, &local_rec);
        if (loaded == 0) {
            obj->source_surface = NULL;
            return 0;
        }
    } else {
        lib_sprintf(sha_name, s_4b286c, shared_name);
        loaded = NamedBitmapTable4e3b38_FindOrLoad(sha_name, &rec, flags, &obj->shared_record);
        if (loaded == 0) {
            obj->source_surface = NULL;
            return 0;
        }
    }

    obj->pixels = (uint8_t *)rec->surface;
    obj->field_0x038 = (uint8_t)rec->colour_key_index;
    obj->source_rect.top = 0;
    obj->source_rect.left = 0;
    obj->source_rect.right = rec->width;
    obj->source_rect.bottom = rec->height;
    obj->field_0x028 = (int16_t)rec->x_pels_per_meter;
    obj->field_0x02a = (int16_t)rec->y_pels_per_meter;
    obj->field_0x02c_words[0] = (uint16_t)(rec->x_pels_per_meter >> 16);
    obj->field_0x02c_words[1] = (uint16_t)(rec->y_pels_per_meter >> 16);
    if (obj->field_0x028 > 0x2a8 || obj->field_0x028 < -0x2a8) {
        obj->field_0x028 = 0;
    }
    if (obj->field_0x02a > 0x2a8 || obj->field_0x02a < -0x2a8) {
        obj->field_0x02a = 0;
    }
    if ((int16_t)obj->field_0x02c_words[0] > 0x2a8 || (int16_t)obj->field_0x02c_words[0] < -0x2a8) {
        obj->field_0x02c_words[0] = 0;
    }
    if ((int16_t)obj->field_0x02c_words[1] > 0x2a8 || (int16_t)obj->field_0x02c_words[1] < -0x2a8) {
        obj->field_0x02c_words[1] = 0;
    }

    obj->flags |= (uint16_t)(flags & 3);
    obj->flags |= (uint16_t)(rec->flags & 4);
    obj->flags |= (uint16_t)(rec->flags & 8);
    obj->remap_table = NULL;
    obj->flags |= (uint16_t)(rec->flags & 0x10);
    f = obj->flags;
    if (f & 4) {
        obj->renderer_selector = 0;
    } else if (f & 8) {
        obj->renderer_selector = 1;
    } else if (f & 0x10) {
        obj->renderer_selector = 2;
    } else if (f & 2) {
        obj->renderer_selector = 4;
    } else {
        obj->renderer_selector = 5;
    }

    if (obj->shared_record == NULL) {
        lib_sprintf(sha_name, s_4b2864, name);
        h = imp_FindFirstFileA(sha_name, &find_data);
        if (h != INVALID_HANDLE_VALUE) {
            LoadRunLengthMaskToThis30_444650((int32_t)(uintptr_t)obj, (uint32_t)(uintptr_t)sha_name);
            imp_FindClose(h);
        }
    } else if (obj->shared_record->cached_shadow_data == NULL) {
        lib_sprintf(sha_name, s_4b2864, shared_name);
        h = imp_FindFirstFileA(sha_name, &find_data);
        if (h != INVALID_HANDLE_VALUE) {
            LoadRunLengthMaskToThis30_444650((int32_t)(uintptr_t)obj, (uint32_t)(uintptr_t)sha_name);
            obj->shared_record->cached_shadow_data = obj->field_0x030;
            imp_FindClose(h);
        }
    } else {
        obj->field_0x030 = obj->shared_record->cached_shadow_data;
    }

    if (obj->shared_record == NULL) {
        lib_sprintf(msk_name, s_4b2854, name);
        h = imp_FindFirstFileA(msk_name, &find_data);
        if (h != INVALID_HANDLE_VALUE) {
            Sprite_LoadBitmap((struct Image *)((int32_t)(uintptr_t)obj), (uint32_t)(uintptr_t)msk_name);
            imp_FindClose(h);
        }
    } else if (obj->shared_record->cached_mask_data == NULL) {
        lib_sprintf(msk_name, s_4b2854, shared_name);
        h = imp_FindFirstFileA(msk_name, &find_data);
        if (h != INVALID_HANDLE_VALUE) {
            Sprite_LoadBitmap((struct Image *)((int32_t)(uintptr_t)obj), (uint32_t)(uintptr_t)msk_name);
            obj->shared_record->cached_mask_data = obj->field_0x004;
            imp_FindClose(h);
        }
    } else {
        obj->flags |= 0x40;
        obj->field_0x004 = obj->shared_record->cached_mask_data;
    }

    if (obj->shared_record == NULL) {
        lib_sprintf(rec_name, s_4b2844, name);
        h = imp_FindFirstFileA(rec_name, &find_data);
        if (h != INVALID_HANDLE_VALUE) {
            Obj_StoreFirst16BytesOfFile((struct Image *)((int32_t)(uintptr_t)obj), (const char *)((uint32_t)(uintptr_t)rec_name));
            imp_FindClose(h);
        }
        return (int32_t)loaded;
    }
    if (obj->shared_record->rect_cached_flag == 0) {
        lib_sprintf(rec_name, s_4b2844, shared_name);
        h = imp_FindFirstFileA(rec_name, &find_data);
        if (h != INVALID_HANDLE_VALUE) {
            Obj_StoreFirst16BytesOfFile((struct Image *)((int32_t)(uintptr_t)obj), (const char *)((uint32_t)(uintptr_t)rec_name));
            for (i = 0; i < 4; i++) {
                obj->shared_record->cached_rect[i] = ((uint32_t *)obj->file_header_dwords)[i];
            }
            obj->shared_record->rect_cached_flag = 1;
            imp_FindClose(h);
        }
        return (int32_t)loaded;
    }
    for (i = 0; i < 4; i++) {
        ((uint32_t *)obj->file_header_dwords)[i] = obj->shared_record->cached_rect[i];
    }
    obj->flags |= 0x20;
    return (int32_t)loaded;
}

/* 0x412e30 */
AM_FASTCALL int32_t Image_InitFromBitmap_412e30(struct Image *self, uint32_t dib,
                                                uint32_t src, struct DibImage *rec, uint32_t table)
{
    AM_TRACE(0x412e30);
    int32_t result;
    uint16_t flags;

    memset(self, 0, sizeof *self);
    result = Bitmap_ConvertDib((struct BitmapInfo256 *)(uintptr_t)dib, (int32_t)src, rec,
                               (void *)(uintptr_t)table);
    if (result == 0) {
        return 0;
    }

    self->field_0x004 = NULL;
    self->source_surface = (IDirectDrawSurface *)rec->surface;
    self->field_0x030 = NULL;
    self->source_rect.top = 0;
    self->field_0x038 = (uint8_t)rec->colour_key_index;
    self->source_rect.left = 0;
    self->source_rect.right = rec->width;
    self->source_rect.bottom = rec->height;
    self->field_0x028 = (int16_t)rec->x_pels_per_meter;
    self->field_0x02a = (int16_t)rec->y_pels_per_meter;
    if (self->field_0x028 > 0x2a8 || self->field_0x028 < -0x2a8) {
        self->field_0x028 = 0;
    }
    if (self->field_0x02a > 0x2a8 || self->field_0x02a < -0x2a8) {
        self->field_0x02a = 0;
    }

    self->flags &= 0xffdf;
    self->flags |= (uint16_t)(rec->flags & 0x1);
    self->flags |= (uint16_t)(rec->flags & 0x2);
    self->flags |= (uint16_t)(rec->flags & 0x4);
    self->flags |= (uint16_t)(rec->flags & 0x8);
    flags = (uint16_t)(self->flags | (rec->flags & 0x10));
    self->remap_table = NULL;
    self->flags = flags;

    if (flags & 0x4) {
        self->renderer_selector = 0;
    } else if (flags & 0x8) {
        self->renderer_selector = 1;
    } else if (flags & 0x10) {
        self->renderer_selector = 2;
    } else if (flags & 0x2) {
        self->renderer_selector = 4;
    } else {
        self->renderer_selector = 5;
    }
    return result;
}

/* 0x412f70 */
AM_FASTCALL uint32_t Obj_Blit_412f70(struct Image *obj, int32_t a2, int32_t a3)
{
    AM_TRACE(0x412f70);
    uint32_t result = 0;
    DDSURFACEDESC desc;
    uint16_t flags;
    int32_t height;
    uint8_t *dest;
    HRESULT hr;

    if (obj == NULL || obj->source_surface == NULL) {
        return result;
    }
    flags = obj->flags;
    if ((flags & 0x3c) != 0) {
        return result;
    }

    if ((flags & 2) == 0) {
        uint32_t trans = 0x11;
        if ((flags & 1) != 0) {
            trans = 0x10;
        }
        hr = IDirectDrawSurface_BltFast(g_backSurface, (DWORD)(a2 - obj->field_0x028),
                                        (DWORD)(a3 - obj->field_0x02a), obj->source_surface,
                                        &obj->source_rect, trans);
        return (uint32_t)hr;
    }

    height = obj->source_rect.bottom - obj->source_rect.top;
    desc.dwSize = sizeof(DDSURFACEDESC);
    hr = IDirectDrawSurface_Lock(g_backSurface, NULL, &desc, DDLOCK_WAIT, NULL);
    if (hr != DD_OK) {
        return (uint32_t)hr;
    }

    dest = (uint8_t *)desc.lpSurface + desc.lPitch * (a3 - obj->field_0x02a) + (a2 - obj->field_0x028);
    if (obj->remap_table == NULL) {
        RunRows_Blit(dest, desc.lPitch, obj->source_surface, height);
    } else {
        RunRows_BlitWithLookup(dest, desc.lPitch, (const unsigned char *)(obj->source_surface), height, (const unsigned char *)((uint32_t)(uintptr_t)obj->remap_table));
    }

    hr = IDirectDrawSurface_Unlock(g_backSurface, desc.lpSurface);
    return (uint32_t)hr;
}

/* 0x413050 */
AM_FASTCALL void Obj413050_BltToPrimary(struct Image *obj, int32_t x, int32_t y)
{
    AM_TRACE(0x413050);
    if (obj == NULL || obj->source_surface == NULL)
        return;
    uint16_t flags = obj->flags;
    if (flags & 0x3e)
        return;
    RECT dst;
    dst.left = g_4e2dd8_rect->left - obj->field_0x028 + x;
    dst.top = g_4e2dd8_rect->top - obj->field_0x02a + y;
    dst.right = obj->source_rect.right + dst.left;
    dst.bottom = obj->source_rect.bottom + dst.top;
    DWORD blt = (flags & 1) ? DDBLT_WAIT : (DDBLT_WAIT | DDBLT_KEYSRC);
    IDirectDrawSurface_Blt(g_primarySurface, &dst, obj->source_surface, &obj->source_rect, blt, NULL);
}

/* 0x4130e0 */
AM_FASTCALL void Obj413050_Draw(struct Image *obj, int32_t x, int32_t y)
{
    int32_t dst_x;
    int32_t dst_y;
    RECT clip;
    uint16_t flags;

    AM_TRACE(0x4130e0);
    if (obj == NULL) {
        return;
    }
    if (obj->renderer_selector == 3u) {
        if (obj->field_0x030 == NULL) {
            return;
        }
    } else if (obj->source_surface == NULL) {
        return;
    }

    dst_x = x - (int32_t)obj->field_0x028;
    dst_y = y - (int32_t)obj->field_0x02a;
    if (Rect_OffsetClip_404ee0(&obj->source_rect, &dst_x, &dst_y, &clip) == 0) {
        return;
    }

    flags = obj->flags;
    if ((flags & 0x3eu) != 0u) {
        int guarded = (g_4e2dc4 != 0u);
        if (!guarded || g_surfaceLocked == 0u) {
            DDSURFACEDESC desc;
            desc.dwSize = sizeof(desc);
            if (IDirectDrawSurface_Lock(g_backSurface, NULL, &desc, DDLOCK_WAIT, NULL) == DD_OK) {
                g_backPixels = (uint8_t *)desc.lpSurface;
                g_backPitch = desc.lPitch;
                if (guarded) {
                    g_surfaceLocked = 1u;
                }
            }
        }
        if (g_backPixels != NULL) {
            if ((flags & 0x3cu) != 0u) {
                switch (obj->renderer_selector) {
                case 0:
                    Gfx_DrawRleSprite(dst_x, dst_y, obj->pixels,
                                      (uint32_t)clip.left, clip.top,
                                      (uint32_t)clip.right, clip.bottom);
                    break;
                case 1:
                    Gfx_BlitRleRowsToScreenBuffer(dst_x, dst_y, obj->pixels,
                              (uint32_t)clip.left, clip.top,
                              (uint32_t)clip.right, clip.bottom);
                    break;
                case 2:
                    if (obj->remap_table != NULL) {
                        Gfx_DrawRleSpriteRemap(dst_x, dst_y, obj->pixels,
                                  (uint32_t)clip.left, clip.top,
                                  (uint32_t)clip.right, clip.bottom,
                                  obj->remap_table);
                    } else {
                        Gfx_BlitRleRowsToScreenBuffer(dst_x, dst_y, obj->pixels,
                                  (uint32_t)clip.left, clip.top,
                                  (uint32_t)clip.right, clip.bottom);
                    }
                    break;
                default:
                    break;
                }
                if (obj->field_0x030 != NULL) {
                    RemapBackBufferPixels(dst_x, dst_y, (const uint8_t *)obj->field_0x030,
                              (uint32_t)clip.left, (uint32_t)clip.top,
                              (uint32_t)clip.right, (uint32_t)clip.bottom);
                }
            } else {
                uint32_t offset = (uint32_t)dst_y * (uint32_t)g_backPitch + (uint32_t)dst_x;
                uint8_t *dest = g_backPixels + offset;
                if (obj->remap_table != NULL) {
                    WriteTable_406e40(dest, g_backPitch, obj->pixels,
                              &clip, obj->remap_table);
                } else {
                    Image_BlitTransparentRunRowsClipped_406cb0((char *)dest, g_backPitch,
                              (char *)obj->pixels, &clip);
                }
            }
        }
        if (!guarded) {
            IDirectDrawSurface_Unlock(g_backSurface, g_backPixels);
        }
        return;
    }

    if (g_surfaceLocked != 0u) {
        IDirectDrawSurface_Unlock(g_backSurface, g_backPixels);
        g_surfaceLocked = 0u;
    }
    {
        DWORD blt_flags = (obj->flags & 1u)
            ? DDBLTFAST_WAIT
            : (DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY);
        IDirectDrawSurface_BltFast(g_backSurface, (DWORD)dst_x, (DWORD)dst_y,
                                   obj->source_surface, &clip, blt_flags);
    }
}

/* 0x413610 */
AM_FASTCALL uint32_t Image_BltToPrimaryClipped_413610(struct Image *obj, int32_t x, int32_t y)
{
    int32_t dst_x;
    int32_t dst_y;
    RECT source;
    RECT destination;
    uint32_t flags;

    AM_TRACE(0x413610);

    if (obj->source_surface == NULL) {
        return 0;
    }

    dst_x = x - (int32_t)obj->field_0x028;
    dst_y = y - (int32_t)obj->field_0x02a;
    if (Rect_OffsetClip_404ee0(&obj->source_rect, &dst_x, &dst_y, &source) == 0) {
        return 0;
    }

    if (g_surfaceLocked != 0u) {
        IDirectDrawSurface_Unlock(g_primarySurface, g_backPixels);
        g_surfaceLocked = 0u;
    }

    flags = (obj->flags & 1u) != 0u ? 0x1000000u : 0x1008000u;

    destination.left = dst_x + g_4e2dd8_rect->left;
    destination.top = dst_y + g_4e2ddc;
    destination.right = destination.left - source.left + source.right;
    destination.bottom = destination.top - source.top + source.bottom;

    return (uint32_t)IDirectDrawSurface_Blt(g_primarySurface, &destination,
                                             obj->source_surface, &source,
                                             flags, NULL);
}

static void release_413700(struct Image *img)
{
    if (img->source_surface != NULL) {
        if (img->flags & 0x1e)
            lib_free(img->source_surface);
        else
            IDirectDrawSurface_Release(img->source_surface);
        img->source_surface = NULL;
    }
    if (img->field_0x004 != NULL && (img->flags & 0x40))
        lib_free(img->field_0x004);
    img->field_0x004 = NULL;
    if (img->field_0x030 != NULL) {
        lib_free(img->field_0x030);
        img->field_0x030 = NULL;
    }
}

/* 0x413700 */
AM_THISCALL void Image_Release(struct Image *img)
{
    struct NamedBitmapRecord *shared;

    AM_TRACE(0x413700);
    shared = img->shared_record;
    if (shared == NULL) {
        release_413700(img);
        return;
    }
    if (--shared->use_count != 0)
        return;
    release_413700(img);
    memset(shared, 0, sizeof *shared);
}

/* 0x4137d0 */
AM_FASTCALL uint32_t Image_GetBounds(const struct Image *obj, struct Box16 *out)
{
    AM_TRACE(0x4137d0);
    out->x = (int16_t)obj->source_rect.left;
    out->y = (int16_t)obj->source_rect.top;
    out->width = (int16_t)((uint16_t)obj->source_rect.right - (uint16_t)obj->source_rect.left);
    out->height = (int16_t)((uint16_t)obj->source_rect.bottom - (uint16_t)obj->source_rect.top);
    return 0;
}
