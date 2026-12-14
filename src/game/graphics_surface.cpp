#include <windows.h>
#include <math.h>
#include <string.h>
#include <stdarg.h>
#include <ddraw.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

/* 0x404c80 */
uint32_t Point16::Point_AddViewportOrigin(void)
{
    struct Point16 * point = this;
    point->x += g_drawViewX;
    point->y += g_drawViewY;
    return g_drawViewX;
}

/* 0x404ca0 */
uint32_t ObjUntyped::Point_SubtractViewportOrigin(void)
{
    void * viewport_point = (void *)this;
    struct Point16 *point = (struct Point16 *)(viewport_point);
    uint16_t origin_x = g_drawViewX;

    point->x = (int16_t)(point->x - origin_x);
    point->y = (int16_t)(point->y - g_drawViewY);
    return origin_x;
}

/* 0x404cc0 */
void AM_FASTCALL Line_SubtractViewportOrigin(void *start_point, void *end_point)
{
    struct Point16 *first = (struct Point16 *)(start_point);
    struct Point16 *second = (struct Point16 *)(end_point);

    first->x = (int16_t)(first->x - g_drawViewX);
    first->y = (int16_t)(first->y - g_drawViewY);
    second->x = (int16_t)(second->x - g_drawViewX);
    second->y = (int16_t)(second->y - g_drawViewY);
}

/* 0x404cf0 */
uint32_t AM_FASTCALL Viewport_ClipLine(struct tagPOINTS *start_point, struct tagPOINTS *end_point)
{
    struct tagRECT bounds;

    bounds.left = (int16_t)g_drawViewX;
    bounds.top = (int16_t)g_drawViewY;
    bounds.right = bounds.left + (int16_t)g_drawViewWidth;
    bounds.bottom = bounds.top + (int16_t)g_drawViewHeight;

    return Rect_ClipLine(start_point, end_point, &bounds);
}

/* 0x404d40 */
uint32_t AM_FASTCALL Point_LimitOffsetToViewport(void *anchor, void *point)
{

    int16_t anchor_x = ((int16_t *)anchor)[0];

    int16_t point_x = ((int16_t *)point)[0];

    int32_t offset_x = (int32_t)point_x - (int32_t)anchor_x;

    int32_t width = (int16_t)g_drawViewWidth;

    if (offset_x > width) {
        int32_t clamped_x = (int32_t)(int16_t)g_drawViewWidth + (int32_t)anchor_x;
        ((int16_t *)point)[0] = (int16_t)clamped_x;
    }

    int16_t anchor_y = ((int16_t *)anchor)[1];

    int16_t point_y = ((int16_t *)point)[1];

    int32_t offset_y = (int32_t)point_y - (int32_t)anchor_y;

    int32_t height = (int16_t)g_drawViewHeight;

    if (offset_y > height) {
        int32_t clamped_y = (int32_t)g_drawViewHeight + (int32_t)anchor_y;
        ((int16_t *)point)[1] = (int16_t)clamped_y;
    }

    return (uint32_t)((int16_t *)point)[1];
}

/* 0x404d90 */
uint8_t AM_FASTCALL Rect_ContainsPoint(void *bounds, void *position)
{
    int *rect = (int *)bounds;
    short *point = (short *)position;
    int eax;
    int edge;

    eax = (int)point[0];
    edge = rect[0];
    if (eax < edge) {
        eax = 0;
        return (uint8_t)eax;
    }
    if (eax >= rect[2]) {
        eax = 0;
        return (uint8_t)eax;
    }
    eax = (int)point[1];
    if (eax < rect[1]) {
        eax = 0;
        return (uint8_t)eax;
    }
    edge = rect[3];
    eax = (eax < edge) ? 1 : 0;
    return (uint8_t)eax;
}

/* 0x404dd0 */
uint32_t AM_FASTCALL Rect_ContainsPointByExtent(void *bounds, void *position)
{
    int16_t *rect = (int16_t *)bounds;
    int16_t *point = (int16_t *)position;
    int16_t ax, si;
    int edi, esi, eax;

    ax = point[0];
    si = rect[0];
    if (ax >= si) {
        edi = (int)rect[2];
        esi = (int)si;
        eax = (int)ax;
        edi += esi;
        if (eax < edi) {
            ax = point[1];
            si = rect[1];
            if (ax >= si) {
                edi = (int)rect[3];
                esi = (int)si;
                eax = (int)ax;
                edi += esi;
                eax = (eax < edi) ? 1 : 0;
                return (uint32_t)eax;
            }
        }
    }
    return 0;
}

/* 0x404e30 */
int32_t AM_FASTCALL Integer_ClampRange(int32_t input, int32_t minimum, int32_t maximum)
{

    int32_t bound = minimum;

    if (input <= bound) {
        return bound;
    }

    bound = maximum;

    if (input >= bound) {
        return bound;
    }

    return input;
}

/* 0x404e50 */
int16_t AM_FASTCALL Short_ClampRange(int16_t input, int16_t minimum, int16_t maximum)
{

    if (input <= minimum)
        return minimum;
    if (input >= maximum)
        return maximum;
    return input;
}

struct Record404e70Rect {
    int16_t min_x;
    int16_t padding_0x002;
    int16_t min_y;
    int16_t padding_0x006;
    int16_t max_x_exclusive;
    int16_t padding_0x00a;
    int16_t max_y_exclusive;
    int16_t padding_0x00e;
};

/* 0x404e70 */
uint32_t AM_FASTCALL Point_ClampToRect(struct SignedPoint *point, struct Record404e70Rect *rect)
{

    int16_t x = point->x;
    if (x < rect->min_x) {
        point->x = rect->min_x;
    } else if (x >= rect->max_x_exclusive) {
        point->x = (int16_t)(rect->max_x_exclusive - 1);
    }

    int16_t old_y = point->y;
    if (old_y < rect->min_y) {
        point->y = rect->min_y;
    } else if (old_y >= rect->max_y_exclusive) {
        point->y = (int16_t)(rect->max_y_exclusive - 1);
    }

    return (uint32_t)old_y;
}

/* 0x404eb0 */
uint32_t AM_FASTCALL Point_MarkBeyondRectEdges(void *position, void *bounds)
{
    int16_t *point = (int16_t *)position;
    int16_t *rect = (int16_t *)bounds;
    int16_t x = point[0];
    int16_t left = rect[0];
    if (x < left) {
        point[0] = -1;
    } else {
        int16_t right = rect[4];
        if (x < right) {
        } else {
            point[0] = -1;
        }
    }
    int16_t y = point[1];
    int16_t top = rect[2];
    if (y < top) {
    } else {
        int16_t bottom = rect[6];
        if (y < bottom) {
        } else {
            point[0] = -1;
        }
    }
    return 0;
}

/* 0x404ee0 */
int32_t AM_FASTCALL Rect_OffsetAndClip(const struct tagRECT *rect, int32_t *output_x, int32_t *output_y, struct tagRECT *clipped_rect)
{
    int32_t x = *output_x;
    int32_t top = rect->top, left = rect->left + x, right = rect->right + x, bottom = rect->bottom;
    const RECT *clip_rect = g_screenClipRect;
    int32_t y = *output_y;
    top += y;
    bottom += y;
    if (clip_rect->left < left) {
        if (clip_rect->right < left)
            return 0;
        clipped_rect->left = left;
    } else {
        if (right < clip_rect->left)
            return 0;
        clipped_rect->left = clip_rect->left;
    }
    if (clip_rect->right < right)
        right = clip_rect->right;
    clipped_rect->right = right;
    if (clipped_rect->left == right)
        return 0;
    if (clip_rect->top < top) {
        if (clip_rect->bottom < top)
            return 0;
        clipped_rect->top = top;
    } else {
        if (bottom < clip_rect->top)
            return 0;
        clipped_rect->top = clip_rect->top;
    }
    if (clip_rect->bottom < bottom)
        bottom = clip_rect->bottom;
    clipped_rect->bottom = bottom;
    if (clipped_rect->top == bottom)
        return 0;
    int32_t origin_x = *output_x;
    *output_x = clipped_rect->left;
    clipped_rect->left -= origin_x;
    clipped_rect->right -= origin_x;
    int32_t origin_y = *output_y;
    *output_y = clipped_rect->top;
    clipped_rect->top -= origin_y;
    clipped_rect->bottom -= origin_y;
    return 1;
}

/* 0x404fe0 */
uint32_t AM_FASTCALL Rect_IntersectInPlace(void *first_rect, void *second_rect)
{
    int32_t *destination = (int32_t *)first_rect;
    int32_t *bounds = (int32_t *)second_rect;

    int32_t first_left = destination[0];
    int32_t first_right = destination[2];
    int32_t first_top = destination[1];
    int32_t first_bottom = destination[3];

    int32_t second_left = bounds[0];
    int32_t second_right = bounds[2];
    int32_t second_top = bounds[1];
    int32_t second_bottom = bounds[3];

    if (first_right <= second_left) {
        return 0;
    }
    if (first_left >= second_right) {
        return 0;
    }
    if (first_bottom <= second_top) {
        return 0;
    }
    if (first_top >= second_bottom) {
        return 0;
    }

    int32_t overlap_left = second_left;
    if (first_left > second_left) {
        overlap_left = first_left;
    }
    destination[0] = overlap_left;

    int32_t overlap_right = second_right;
    if (first_right < second_right) {
        overlap_right = first_right;
    }
    destination[2] = overlap_right;

    int32_t overlap_top = second_top;
    if (first_top > second_top) {
        overlap_top = first_top;
    }
    destination[1] = overlap_top;

    int32_t overlap_bottom = second_bottom;
    if (first_bottom < second_bottom) {
        overlap_bottom = first_bottom;
    }
    destination[3] = overlap_bottom;

    return 1;
}

/* 0x405050 */
uint32_t AM_FASTCALL Rect_Intersect(const struct tagRECT *first_rect, const struct tagRECT *second_rect, struct tagRECT *overlap)
{
    RECT fallback_rect;
    if (overlap == NULL)
        overlap = &fallback_rect;
    if (first_rect->left < second_rect->left) {
        if (first_rect->right < second_rect->left)
            return 0;
        overlap->left = second_rect->left;
    } else {
        if (second_rect->right < first_rect->left)
            return 0;
        overlap->left = first_rect->left;
    }
    overlap->right = first_rect->right < second_rect->right ? first_rect->right : second_rect->right;
    if (first_rect->top < second_rect->top) {
        if (first_rect->bottom < second_rect->top)
            return 0;
        overlap->top = second_rect->top;
    } else {
        if (second_rect->bottom < first_rect->top)
            return 0;
        overlap->top = first_rect->top;
    }
    overlap->bottom = first_rect->bottom < second_rect->bottom ? first_rect->bottom : second_rect->bottom;
    return 1;
}

/* 0x4050f0 */
uint32_t AM_FASTCALL Rect_CombineOverlappingExtents(void *first_rect, void *second_rect, void *output_rect)
{
    int16_t * first_bounds;
    first_bounds = (int16_t *)first_rect;
    int16_t * second_bounds;
    second_bounds = (int16_t *)second_rect;
    int16_t * combined_bounds;
    combined_bounds = (int16_t *)output_rect;
    int16_t ax, si;
    int edi_val, eax, esi, ebx;

    ax = first_bounds[0];
    si = second_bounds[0];
    if (ax >= si) {
        goto	x_first_starts_later;
    }
    edi_val = (int)first_bounds[2];
    eax = (int)ax;
    eax = edi_val + eax - 1;
    edi_val = (int)si;
    if (eax >= edi_val) {
        goto	x_start_second;
    }
    eax = 0;
    return (uint32_t)eax;

x_start_second:
    combined_bounds[0] = si;
    goto	x_extent;

x_first_starts_later:
    edi_val = (int)second_bounds[2];
    eax = (int)si;
    eax = edi_val + eax - 1;
    edi_val = (int)ax;
    if (eax >= edi_val) {
        goto	x_start_first;
    }
    eax = 0;
    return (uint32_t)eax;

x_start_first:
    combined_bounds[0] = ax;

x_extent:
    eax = (int)first_bounds[2];
    eax += (int)first_bounds[0];
    edi_val = (int)second_bounds[2];
    edi_val += (int)second_bounds[0];
    if (eax < edi_val) {
        eax = edi_val;
    }
    eax -= (int)combined_bounds[0];
    combined_bounds[2] = (int16_t)eax;

    ax = first_bounds[1];
    si = second_bounds[1];
    if (ax >= si) {
        goto	y_first_starts_later;
    }
    edi_val = (int)first_bounds[3];
    eax = (int)ax;
    eax = edi_val + eax - 1;
    edi_val = (int)si;
    if (eax >= edi_val) {
        goto	y_start_second;
    }
    eax = 0;
    return (uint32_t)eax;

y_start_second:
    combined_bounds[1] = si;
    goto	y_extent;

y_first_starts_later:
    edi_val = (int)second_bounds[3];
    eax = (int)si;
    eax = edi_val + eax - 1;
    edi_val = (int)ax;
    if (eax >= edi_val) {
        goto	y_start_first;
    }
    eax = 0;
    return (uint32_t)eax;

y_start_first:
    combined_bounds[1] = ax;

y_extent:
    eax = (int)first_bounds[3];
    eax += (int)first_bounds[1];
    edi_val = (int)second_bounds[3];
    edi_val += (int)second_bounds[1];
    if (eax < edi_val) {
        eax = edi_val;
    }
    eax -= (int)combined_bounds[1];
    combined_bounds[3] = (int16_t)eax;

    eax = 1;
    return (uint32_t)eax;
}

static int32_t clip_intersection(int32_t rise, int32_t run,
                                 int32_t offset, int32_t base)
{
    long double slope = (long double)rise / run;
    return (int32_t)(slope * offset + base);
}

/* 0x4051e0 */
uint32_t AM_FASTCALL Rect_ClipLine(struct tagPOINTS *start_point, struct tagPOINTS *end_point, const struct tagRECT *bounds)
{

    if (start_point->x == end_point->x) {
        if (start_point->x < bounds->left || start_point->x > bounds->right)
            return 0;

        int32_t first_y = start_point->y;
        int32_t top = bounds->top;
        if (first_y <= top && end_point->y <= top)
            return 0;

        int32_t bottom = bounds->bottom;
        if (first_y >= bottom && end_point->y >= bottom)
            return 0;

        if (first_y < top)
            start_point->y = (int16_t)top;
        else if (first_y > bottom)
            start_point->y = (int16_t)bottom;

        if (end_point->y < bounds->top)
            end_point->y = (int16_t)bounds->top;
        else if (end_point->y > bounds->bottom)
            end_point->y = (int16_t)bounds->bottom;
        return 1;
    }

    int32_t edge = bounds->left;
    if (start_point->x < edge || end_point->x < edge) {
        POINTS *outside_point = start_point;
        const POINTS *anchor_point = end_point;
        if (start_point->x < edge) {
            if (end_point->x < edge)
                return 0;
            anchor_point = start_point;
        } else {
            outside_point = end_point;
        }

        int32_t clipped_y = clip_intersection(end_point->y - start_point->y, end_point->x - start_point->x,
                                      edge - anchor_point->x, anchor_point->y);
        if (clipped_y < bounds->top || clipped_y > bounds->bottom)
            return 0;
        outside_point->y = (int16_t)clipped_y;
        outside_point->x = (int16_t)bounds->left;
    }

    edge = bounds->right;
    if (start_point->x > edge || end_point->x > edge) {
        POINTS *outside_point = start_point;
        const POINTS *anchor_point = end_point;
        if (start_point->x > edge) {
            if (end_point->x > edge)
                return 0;
        } else {
            outside_point = end_point;
            anchor_point = start_point;
        }

        int32_t clipped_y = clip_intersection(end_point->y - start_point->y, end_point->x - start_point->x,
                                      edge - anchor_point->x, anchor_point->y);
        if (clipped_y < bounds->top || clipped_y > bounds->bottom)
            return 0;
        outside_point->y = (int16_t)clipped_y;
        outside_point->x = (int16_t)bounds->right;
    }

    edge = bounds->top;
    if (start_point->y < edge || end_point->y < edge) {
        POINTS *outside_point = start_point;
        if (start_point->y < edge) {
            if (end_point->y < edge)
                return 0;
        } else {
            outside_point = end_point;
        }

        int32_t x = clip_intersection(end_point->x - start_point->x, end_point->y - start_point->y,
                                      edge - outside_point->y, outside_point->x);
        if (x < bounds->left || x > bounds->right)
            return 0;
        int16_t clipped_y = (int16_t)bounds->top;
        outside_point->x = (int16_t)x;
        outside_point->y = clipped_y;
    }

    edge = bounds->bottom;
    if (start_point->y > edge || end_point->y > edge) {
        POINTS *outside_point = start_point;
        const POINTS *anchor_point = end_point;
        if (start_point->y > edge) {
            if (end_point->y > edge)
                return 0;
        } else {
            outside_point = end_point;
            anchor_point = start_point;
        }

        int32_t x = clip_intersection(end_point->x - start_point->x, end_point->y - start_point->y,
                                      edge - anchor_point->y, anchor_point->x);
        if (x < bounds->left || x > bounds->right)
            return 0;
        int16_t clipped_y = (int16_t)bounds->bottom;
        outside_point->x = (int16_t)x;
        outside_point->y = clipped_y;
    }
    return 1;
}

/* 0x405610 */
uint32_t AM_FASTCALL Palette_MatchSurfaceColor(IDirectDrawSurface *surface, uint32_t color)
{
    HDC dc;
    uint32_t palette_index;

    if (color == CLR_INVALID) {
        if (IDirectDrawSurface_GetDC(surface, &dc) == DD_OK) {
            color = imp_GetPixel(dc, 0, 0);
            IDirectDrawSurface_ReleaseDC(surface, dc);
        }
    }

    dc = imp_GetDC(NULL);
    palette_index = (uint32_t)imp_GetNearestPaletteIndex(g_currentGdiPalette, color);
    imp_ReleaseDC(NULL, dc);
    return palette_index;
}

/* 0x405680 */
uint32_t AM_FASTCALL Palette_MatchColorOrReadCorner(const struct IndexedBitmap *image, uint32_t color)
{

    if (color != CLR_INVALID) {
        HDC dc = imp_GetDC(NULL);
        uint32_t palette_index = imp_GetNearestPaletteIndex(g_currentGdiPalette, color);
        imp_ReleaseDC(NULL, dc);
        return palette_index;
    }

    int32_t height = image->height;
    if (height <= 0) {
        return image->pixels[0];
    }

    uint32_t pitch = (image->width + 3u) & ~3u;
    uint32_t corner_offset = (uint32_t)(height - 1) * pitch;
    return image->pixels[(int32_t)corner_offset];
}

/* 0x4056f0 */
uint32_t AM_FASTCALL Surface_SetSourceColorKey(struct IDirectDrawSurface *surface, uint32_t color_key)
{
  DDCOLORKEY key_range;

  key_range.dwColorSpaceLowValue = color_key;
  key_range.dwColorSpaceHighValue = color_key;

  return (uint32_t)IDirectDrawSurface_SetColorKey(surface, 8, &key_range);
}

/* 0x405710 */
uint32_t Surface_TryLockBack(void)
{
    if (g_backLockState == 0) {
        DDSURFACEDESC surface_desc;
        g_backLockState = 2;
        surface_desc.dwSize = sizeof surface_desc;
        if (IDirectDrawSurface_Lock(g_backSurface, NULL, &surface_desc, DDLOCK_WAIT, NULL) != DD_OK)
            return 0;
        g_lockedMapPixels = (uint8_t *)surface_desc.lpSurface;
        g_backPitch = surface_desc.lPitch;
        g_backLockState = 1;
    }
    return 1;
}

/* 0x405780 */
uint32_t Surface_UnlockBackIfLocked(void)
{
    uint32_t unlock_result = g_backLockState;
    if (unlock_result != 0) {
        if (unlock_result == 1) {
            unlock_result = (uint32_t)IDirectDrawSurface_Unlock(g_backSurface, g_lockedMapPixels);
        }
        g_backLockState = 0;
    }
    return unlock_result;
}

/* 0x4057b0 */
void AM_FASTCALL Surface_PlotBackIndex(int32_t x, int32_t y)
{
    if (g_backLockState == 2) {
        DDSURFACEDESC surface_desc;
        surface_desc.dwSize = sizeof surface_desc;
        if (IDirectDrawSurface_Lock(g_backSurface, NULL, &surface_desc, DDLOCK_WAIT, NULL) != DD_OK)
            return;
        g_backLockState = 1;
        g_lockedMapPixels = (uint8_t *)surface_desc.lpSurface;
        g_backPitch = surface_desc.lPitch;
    }
    g_lockedMapPixels[y * g_backPitch + x] = (uint8_t)g_backColorIndex;
}

/* 0x405830 */
uint32_t AM_FASTCALL Surface_FillBackVerticalSpan(int32_t x, int32_t first_y, int32_t last_y)
{
    if (first_y > last_y) {
        int32_t swapped_y = last_y;
        last_y = first_y;
        first_y = swapped_y;
    }

    uint32_t pitch = (uint32_t)g_backPitch;
    uint32_t column_base = (uint32_t)(uintptr_t)g_lockedMapPixels + (uint32_t)x;
    uint32_t pixel = column_base + (uint32_t)first_y * pitch;
    uint32_t last_pixel = column_base + (uint32_t)last_y * pitch;
    uint32_t lock_result = g_backLockState;

    if (lock_result == 2) {
        DDSURFACEDESC surface_desc;
        surface_desc.dwSize = sizeof(surface_desc);
        HRESULT lock_status = IDirectDrawSurface_Lock(g_backSurface, NULL, &surface_desc, DDLOCK_WAIT, NULL);
        if (lock_status != 0) {
            return (uint32_t)lock_status;
        }

        g_lockedMapPixels = (uint8_t *)surface_desc.lpSurface;
        g_backPitch = surface_desc.lPitch;
        g_backLockState = 1;
        lock_result = (uint32_t)(uintptr_t)surface_desc.lpSurface;
    }

    while (pixel <= last_pixel) {
        *(uint8_t *)(uintptr_t)pixel = g_backColorIndex;
        pixel += (uint32_t)g_backPitch;
    }

    return lock_result;
}

/* 0x4058d0 */
uint32_t AM_FASTCALL Surface_FillBackHorizontalSpan(int32_t y, int32_t first_x, int32_t last_x)
{

    if (first_x > last_x) {
        int32_t swapped_x = first_x;
        first_x = last_x;
        last_x = swapped_x;
    }

    if (g_backLockState == 2) {
        DDSURFACEDESC surface_desc;
        HRESULT lock_status;
        surface_desc.dwSize = sizeof(surface_desc);
        lock_status = IDirectDrawSurface_Lock(g_backSurface, NULL, &surface_desc, DDLOCK_WAIT, NULL);
        if (lock_status != 0) {
            return (uint32_t)lock_status;
        }
        g_lockedMapPixels = (unsigned char *)(surface_desc.lpSurface);
        g_backPitch = surface_desc.lPitch;
        g_backLockState = 1;
    }

    uint8_t color_index = g_backColorIndex;
    uint32_t pixel_count = (uint32_t)last_x - (uint32_t)first_x + 1;
    uint32_t pixel_offset = (uint32_t)g_backPitch * (uint32_t)y + (uint32_t)first_x;
    uint8_t *destination = (uint8_t *)((uintptr_t)g_lockedMapPixels + pixel_offset);
    while (pixel_count != 0) {
        *destination++ = color_index;
        --pixel_count;
    }

    return (uint32_t)color_index * 0x01010101u;
}

/* 0x405980 */
uint32_t AM_FASTCALL Surface_DrawBackOutline(int32_t first_x, int32_t first_y, int32_t last_x, int32_t last_y)
{

    DDSURFACEDESC surface_desc;
    uint8_t *top_row;
    uint8_t *bottom_row;
    int32_t width;
    int32_t swapped_coordinate;

    if (first_x > last_x) {
        swapped_coordinate = first_x;
        first_x = last_x;
        last_x = swapped_coordinate;
    }
    if (first_y > last_y) {
        swapped_coordinate = first_y;
        first_y = last_y;
        last_y = swapped_coordinate;
    }
    if (first_x < (int32_t)g_screenLeft)
        first_x = (int32_t)g_screenLeft;
    if (last_x >= (int32_t)g_screenRight)
        last_x = (int32_t)g_screenRight - 1;
    if (first_y < (int32_t)g_screenTop)
        first_y = (int32_t)g_screenTop;
    if (last_y >= (int32_t)g_screenBottom)
        last_y = (int32_t)g_screenBottom - 1;

    if (g_backLockState == 2) {
        HRESULT lock_status;

        surface_desc.dwSize = sizeof(surface_desc);
        lock_status = IDirectDrawSurface_Lock(g_backSurface, NULL, &surface_desc, DDLOCK_WAIT, NULL);
        if (lock_status != 0)
            return (uint32_t)lock_status;
        g_lockedMapPixels = (uint8_t *)surface_desc.lpSurface;
        g_backPitch = surface_desc.lPitch;
        g_backLockState = 1;
    }

    top_row = g_lockedMapPixels + g_backPitch * first_y + first_x;
    bottom_row = g_lockedMapPixels + g_backPitch * last_y + first_x;
    width = last_x - first_x + 1;

    memset(top_row, g_backColorIndex, (uint32_t)width);
    memset(bottom_row, g_backColorIndex, (uint32_t)width);

    while (top_row <= bottom_row) {
        top_row[0] = g_backColorIndex;
        top_row[width] = g_backColorIndex;
        top_row += g_backPitch;
    }
    return (uint32_t)bottom_row;
}

/* 0x405af0 */
uint32_t AM_FASTCALL Surface_DrawBackLine(struct Point16 *start_point, struct Point16 *end_point, unsigned long color, int32_t subtract_origin)
{
    struct Point16 p_from, p_to;
    HDC dc;
    HRESULT dc_status;
    HGDIOBJ stock, old_stock, old_pen;
    HPEN pen;

    p_from = *start_point;
    p_to = *end_point;
    if (subtract_origin != 0) {
        Line_SubtractViewportOrigin(&p_from, &p_to);
    }

    dc_status = IDirectDrawSurface_GetDC(g_backSurface, &dc);
    if (dc_status != DD_OK) {
        return (uint32_t)dc_status;
    }

    stock = imp_GetStockObject(NULL_BRUSH);
    if (stock != NULL) {
        pen = imp_CreatePen(PS_SOLID, 0, color);
        if (pen != NULL) {
            old_stock = imp_SelectObject(dc, stock);
            old_pen = imp_SelectObject(dc, pen);

            imp_MoveToEx(dc, p_from.x, p_from.y, NULL);
            imp_LineTo(dc, p_to.x, p_to.y);
            imp_SetPixel(dc, p_to.x, p_to.y, color);

            imp_SelectObject(dc, old_pen);
            imp_SelectObject(dc, old_stock);
            imp_DeleteObject(pen);
        }
    }

    return (uint32_t)IDirectDrawSurface_ReleaseDC(g_backSurface, dc);
}

struct Fn405c10Point {
    int16_t x;
    int16_t y;
};

/* 0x405c10 */
uint32_t AM_FASTCALL Gdi_DrawLine(void *dc, void *start_point, void *end_point, uint32_t color, int32_t subtract_origin)
{
    struct Fn405c10Point start = *(const struct Fn405c10Point *)start_point;
    struct Fn405c10Point end = *(const struct Fn405c10Point *)end_point;
    HGDIOBJ stock_brush;
    HPEN pen;
    HGDIOBJ previous_brush;
    HGDIOBJ previous_pen;

    if (subtract_origin != 0) {
        Line_SubtractViewportOrigin(&start, &end);
    }

    stock_brush = imp_GetStockObject(NULL_BRUSH);
    if (stock_brush == NULL) {
        return 0;
    }

    pen = imp_CreatePen(0, 0, (COLORREF)color);
    if (pen == NULL) {
        return 0;
    }

    previous_brush = imp_SelectObject((HDC)dc, stock_brush);
    previous_pen = imp_SelectObject((HDC)dc, pen);
    imp_MoveToEx((HDC)dc, start.x, start.y, NULL);
    imp_LineTo((HDC)dc, end.x, end.y);
    imp_SetPixel((HDC)dc, end.x, end.y, (COLORREF)color);
    imp_SelectObject((HDC)dc, previous_pen);
    imp_SelectObject((HDC)dc, previous_brush);
    return (uint32_t)imp_DeleteObject(pen);
}

/* 0x405cf0 */
uint32_t AM_FASTCALL Surface_PlotBackColor(const struct tagPOINTS *point, uint32_t color)
{
    DDSURFACEDESC surface_desc;
    POINTS pixel_point;
    uint8_t palette_index;

    palette_index = (uint8_t)imp_GetNearestPaletteIndex(g_currentGdiPalette, color);
    pixel_point = *point;
    surface_desc.dwSize = sizeof(DDSURFACEDESC);
    IDirectDrawSurface_Lock(g_backSurface, NULL, &surface_desc, DDLOCK_WAIT, NULL);
    g_backPitch = surface_desc.lPitch;
    g_lockedMapPixels = (uint8_t *)surface_desc.lpSurface;
    g_lockedMapPixels[(int32_t)g_backPitch * pixel_point.y + pixel_point.x] = palette_index;
    return IDirectDrawSurface_Unlock(g_backSurface, g_lockedMapPixels);
}

/* 0x405d70 */
uint32_t AM_FASTCALL Surface_PlotClippedBackColor(const struct tagPOINTS *viewport_point, uint32_t color)
{
    uint8_t palette_index = (uint8_t)imp_GetNearestPaletteIndex(g_currentGdiPalette, color);
    POINTS point = *viewport_point;

    ((struct ObjUntyped *)(&point))->Point_SubtractViewportOrigin();
    if (Rect_ContainsPoint(g_displayClipRect, &point) == 0)
        return 0;

    if (g_clippedBackLocked == 0) {
        DDSURFACEDESC surface_desc;

        surface_desc.dwSize = sizeof(DDSURFACEDESC);
        IDirectDrawSurface_Lock(g_backSurface, NULL, &surface_desc, DDLOCK_WAIT, NULL);
        g_lockedMapPixels = (uint8_t *)surface_desc.lpSurface;
        g_backPitch = surface_desc.lPitch;
        if (g_guardSurfaceLock != 0)
            g_clippedBackLocked = 1;
    }

    g_lockedMapPixels[(int32_t)g_backPitch * point.y + point.x] = palette_index;

    if (g_guardSurfaceLock == 0)
        return IDirectDrawSurface_Unlock(g_backSurface, g_lockedMapPixels);
    return g_guardSurfaceLock;
}

/* 0x405e40 */
uint32_t AM_FASTCALL Surface_DrawPrimaryLine(const struct tagPOINTS *start_point, const struct tagPOINTS *end_point, unsigned long color, int32_t subtract_origin)
{
    POINTS from = *start_point;
    POINTS to = *end_point;
    HDC dc;
    HRESULT dc_status;

    if (subtract_origin != 0)
        Line_SubtractViewportOrigin(&from, &to);

    from.x += (SHORT)g_primaryRect->left;
    to.x += (SHORT)g_primaryRect->left;
    from.y += (SHORT)g_primaryRect->top;
    to.y += (SHORT)g_primaryRect->top;

    dc_status = IDirectDrawSurface_GetDC(g_primarySurface, &dc);
    if (dc_status != 0)
        return dc_status;

    HGDIOBJ brush = imp_GetStockObject(NULL_BRUSH);
    if (brush != NULL) {
        HPEN pen = imp_CreatePen(PS_SOLID, 0, color);
        if (pen != NULL) {
            HGDIOBJ previous_brush = imp_SelectObject(dc, brush);
            HGDIOBJ previous_pen = imp_SelectObject(dc, pen);
            imp_MoveToEx(dc, from.x, from.y, NULL);
            imp_LineTo(dc, to.x, to.y);
            imp_SetPixel(dc, to.x, to.y, color);
            imp_SelectObject(dc, previous_pen);
            imp_SelectObject(dc, previous_brush);
            imp_DeleteObject(pen);
        }
    }
    return IDirectDrawSurface_ReleaseDC(g_primarySurface, dc);
}

/* 0x405f80 */
uint32_t AM_FASTCALL Surface_PlotClippedPrimaryColor(const struct tagPOINTS *viewport_point, uint32_t color)
{

    uint8_t palette_index = (uint8_t)imp_GetNearestPaletteIndex(g_currentGdiPalette, color);
    POINTS point = *viewport_point;

    ((struct ObjUntyped *)(&point))->Point_SubtractViewportOrigin();
    if (Rect_ContainsPoint(g_displayClipRect, &point) == 0)
        return 0;

    DDSURFACEDESC surface_desc = {0};
    surface_desc.dwSize = sizeof(surface_desc);
    IDirectDrawSurface_GetSurfaceDesc(g_primarySurface, &surface_desc);

    uint32_t hr = IDirectDrawSurface_Lock(
        g_primarySurface, g_primaryRect, &surface_desc, DDLOCK_WAIT, NULL);
    if (hr != DD_OK)
        return hr;

    int32_t pixel_offset = (int32_t)surface_desc.lPitch * (int16_t)point.y + (int16_t)point.x;
    ((uint8_t *)surface_desc.lpSurface)[pixel_offset] = palette_index;
    return IDirectDrawSurface_Unlock(g_primarySurface, surface_desc.lpSurface);
}

struct Fn406030Point {
    uint16_t x;
    uint16_t y;
};

/* 0x406030 */
uint32_t AM_FASTCALL Surface_PlotPrimaryColorGdi(uint32_t *viewport_point, uint32_t color)
{
    struct Fn406030Point point;
    HDC dc;
    HGDIOBJ brush;
    HGDIOBJ previous_brush;
    uint32_t dc_status;

    point = *(const struct Fn406030Point *)viewport_point;
    ((struct ObjUntyped *)(&point))->Point_SubtractViewportOrigin();
    point.x += (uint16_t)g_primaryRect->left;
    point.y += (uint16_t)g_primaryRect->top;

    dc_status = (uint32_t)IDirectDrawSurface_GetDC(g_primarySurface, &dc);
    if (dc_status == 0) {
        brush = imp_GetStockObject(NULL_BRUSH);
        if (brush != NULL) {
            previous_brush = imp_SelectObject(dc, brush);
            imp_SetPixel(dc, (int16_t)point.x, (int16_t)point.y,
                         (COLORREF)color);
            imp_SelectObject(dc, previous_brush);
        }
    }
    return (uint32_t)IDirectDrawSurface_ReleaseDC(g_primarySurface, dc);
}

/* 0x4060d0 */
uint32_t AM_FASTCALL Surface_FillRect(struct IDirectDrawSurface *surface, struct tagRECT *rect, uint32_t color)
{
    DDBLTFX blit_effects;

    blit_effects.dwFillColor = Palette_MatchSurfaceColor(surface, color);
    blit_effects.dwSize = sizeof(blit_effects);
    return (uint32_t)IDirectDrawSurface_Blt(surface, rect, NULL, NULL,
                                            DDBLT_COLORFILL | DDBLT_WAIT, &blit_effects);
}

/* 0x406110 */
uint32_t Bitmap_GetConversionBytes(void)
{
    return g_conversionBytes;
}

/* 0x406120 */
uint32_t Bitmap_ResetConversionBytes(void)
{
    g_conversionBytes = 0;
    return 0;
}

/* 0x406130 */
int32_t AM_FASTCALL Bitmap_CopyIndexedPixels(uint8_t *destination, int32_t destination_pitch, const uint8_t *source, int32_t width, int32_t height, const uint8_t *remap)
{
    int32_t source_pitch = (width + 3) & ~3;
    uint32_t row, step;
    if (height > 0) {
        row = (uint32_t)source + (uint32_t)((height - 1) * source_pitch);
        step = (uint32_t)-source_pitch;
    } else {
        row = (uint32_t)source;
        height = -height;
        step = (uint32_t)source_pitch;
    }
    for (int32_t n = height; n > 0; n--) {
        const uint8_t *source_row = (const uint8_t *)row;
        if (remap) {
            for (int32_t i = 0; i < width; i++)
                destination[i] = remap[source_row[i]];
        } else {
            for (int32_t i = 0; i < width; i++)
                destination[i] = source_row[i];
        }
        destination += destination_pitch;
        row += step;
    }
    return height * destination_pitch;
}

/* 0x4061f0 */
uint32_t AM_FASTCALL DirectDraw_ShowError(const char *context, int32_t error_code)
{
    Dialog_ShowError(g_drawErrorFormat, context, (const char *)((struct ObjUntyped *)(error_code))->DirectDraw_GetErrorMessage());
    return 0;
}

/* 0x406210 */
uint32_t AM_FASTCALL Surface_FillColor(struct IDirectDrawSurface *surface, uint32_t color)
{
    DDBLTFX blit_effects;
    HRESULT blit_status;

    blit_effects.dwFillColor = Palette_MatchSurfaceColor(surface, color);
    blit_effects.dwSize = sizeof(blit_effects);
    blit_status = IDirectDrawSurface_Blt(surface, NULL, NULL, NULL,
                                DDBLT_COLORFILL | DDBLT_WAIT, &blit_effects);
    return blit_status == DD_OK;
}

/* 0x406250 */
uint32_t Display_ClearSurfaces(void)
{
    uint32_t flip_status;

    if (Surface_ClearBack() == 0) {
        return 0;
    }
    if (g_displayMode->fullscreen == 0) {
        return Surface_ClearPrimary();
    }
    flip_status = IDirectDrawSurface_Flip(g_primarySurface, NULL, DDFLIP_WAIT);
    if (flip_status != 0) {
        return 0;
    }
    return Surface_ClearBack();
}

/* 0x406290 */
int32_t Surface_ClearPrimary(void)
{
    DDBLTFX blit_effects;
    blit_effects.dwSize = sizeof blit_effects;
    blit_effects.dwFillColor = 0;
    return IDirectDrawSurface_Blt(g_primarySurface, g_primaryRect, NULL, NULL,
                                  DDBLT_COLORFILL | DDBLT_WAIT, &blit_effects) == DD_OK;
}

/* 0x4062d0 */
uint32_t Surface_ClearBack(void)
{
    DDBLTFX blit_effects;
    IDirectDrawSurface *surface;
    HRESULT blit_status;

    blit_effects.dwSize = 0x64;
    blit_effects.dwFillColor = 0;
    surface = g_backSurface;
    blit_status = IDirectDrawSurface_Blt(surface, NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &blit_effects);
    return blit_status == DD_OK;
}

/* 0x406310 */
uint8_t Surface_BlitBackToPrimary(void)
{
    DDBLTFX blit_effects;

    blit_effects.dwSize = sizeof(blit_effects);
    return IDirectDrawSurface_Blt(g_primarySurface, g_primaryRect,
                                  g_backSurface, g_backSurfaceRect,
                                  DDBLT_WAIT, &blit_effects) == DD_OK;
}

/* 0x406350 */
uint32_t AM_FASTCALL Surface_FillBackRect(uint32_t rect, uint32_t color)
{
    DDBLTFX blit_effects;
    uint32_t palette_index;

    palette_index = Palette_MatchSurfaceColor(g_backSurface, color);
    blit_effects.dwSize = 0x64;
    return (uint32_t)IDirectDrawSurface_Blt(g_backSurface, (LPRECT)rect,
                                             NULL, NULL,
                                             DDBLT_COLORFILL | DDBLT_WAIT, &blit_effects);
}

/* 0x406390 */
void AM_FASTCALL Surface_FillPrimaryRect(const struct tagRECT *rect, uint32_t color)
{
    DDBLTFX blit_effects;
    blit_effects.dwFillColor = Palette_MatchSurfaceColor(g_primarySurface, color);
    RECT shifted_rect;
    shifted_rect.left = g_primaryRect->left + rect->left;
    shifted_rect.top = g_primaryRect->top + rect->top;
    shifted_rect.right = rect->right + g_primaryRect->left;
    shifted_rect.bottom = rect->bottom + g_primaryRect->top;
    blit_effects.dwSize = sizeof blit_effects;
    IDirectDrawSurface_Blt(g_primarySurface, &shifted_rect, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &blit_effects);
}

/* 0x406410 */
uint32_t ObjUntyped::Surface_ClearPrimaryRect(void)
{
    const struct tagRECT * rect = (const struct tagRECT *)this;
    DDBLTFX blit_effects;
    RECT shifted_rect;

    blit_effects.dwFillColor = Palette_MatchSurfaceColor(g_primarySurface, 0);
    blit_effects.dwSize = sizeof(blit_effects);
    shifted_rect.left = g_primaryRect->left + rect->left;
    shifted_rect.top = g_primaryRect->top + rect->top;
    shifted_rect.right = rect->right + g_primaryRect->left;
    shifted_rect.bottom = rect->bottom + g_primaryRect->top;
    return (uint32_t)IDirectDrawSurface_Blt(g_primarySurface, &shifted_rect, NULL, NULL,
                                            DDBLT_COLORFILL | DDBLT_WAIT, &blit_effects);
}

/* 0x406490 */
uint32_t AM_FASTCALL Surface_CreateOffscreenKeyed(uint32_t width, uint32_t height, uint8_t memory_flags, uint32_t color_key)
{

    DDSURFACEDESC surface_desc = {0};
    IDirectDrawSurface *surface = NULL;
    DDCOLORKEY key_range;
    HRESULT create_status;

    surface_desc.dwSize = 0x6c;
    surface_desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
    surface_desc.dwHeight = height;
    surface_desc.dwWidth = width;
    surface_desc.ddsCaps.dwCaps = (memory_flags & 0x40) ? (DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY)
                                         : DDSCAPS_OFFSCREENPLAIN;

    create_status = IDirectDraw2_CreateSurface(g_directDrawTwo, &surface_desc, &surface, NULL);
    if (create_status != DD_OK) {
        DirectDraw_ShowError(g_createSurfaceError, create_status);
        return 0;
    }

    key_range.dwColorSpaceLowValue = color_key;
    key_range.dwColorSpaceHighValue = color_key;
    IDirectDrawSurface_SetColorKey(surface, DDCKEY_SRCBLT, &key_range);
    return (uint32_t)(uintptr_t)surface;
}

/* 0x406540 */
int32_t AM_FASTCALL Surface_CreatePrimaryFormatKeyed(uint32_t width, uint32_t height, uint32_t memory_flags, uint32_t color_key)
{

    DDSURFACEDESC surface_desc = {0};
    IDirectDrawSurface *surface;

    surface_desc.dwSize = sizeof(surface_desc);
    HRESULT surface_status = IDirectDrawSurface_GetSurfaceDesc(g_primarySurface, &surface_desc);
    if (surface_status != 0) {
        DirectDraw_ShowError(g_createSurfaceError, surface_status);
        return 0;
    }

    surface_desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    surface_desc.ddsCaps.dwCaps = ((uint8_t)memory_flags & 0x40) ? 0x840 : 0x40;
    surface_desc.dwHeight = height;
    surface_desc.dwWidth = width;
    surface_status = IDirectDraw2_CreateSurface(g_directDrawTwo, &surface_desc, &surface, NULL);
    if (surface_status != 0) {
        DirectDraw_ShowError(g_createSurfaceError, surface_status);
        return 0;
    }

    DDCOLORKEY key_range = {color_key, color_key};
    IDirectDrawSurface_SetColorKey(surface, DDCKEY_SRCBLT, &key_range);
    return (int32_t)(intptr_t)surface;
}

/* 0x406620 */
struct HDC__ * Surface_GetBackDc(void)
{
    HDC dc;
    if (IDirectDrawSurface_GetDC(g_backSurface, &dc) != DD_OK)
        return NULL;
    return (struct HDC__ *)(dc);
}

/* 0x406640 */
long ObjUntyped::Surface_ReleaseBackDc(void)
{
    struct HDC__ * dc = (struct HDC__ *)this;
    return IDirectDrawSurface_ReleaseDC(g_backSurface, dc);
}

/* 0x406650 */
int32_t Surface_LockBack(void)
{
    DDSURFACEDESC surface_desc;
    surface_desc.dwSize = sizeof surface_desc;
    if (IDirectDrawSurface_Lock(g_backSurface, NULL, &surface_desc, DDLOCK_WAIT, NULL) != DD_OK)
        return 0;
    g_lockedMapPixels = (uint8_t *)surface_desc.lpSurface;
    g_backPitch = surface_desc.lPitch;
    return 1;
}

/* 0x4066a0 */
long Surface_UnlockBack(void)
{
    IDirectDrawSurface *surface;

    surface = g_backSurface;
    return IDirectDrawSurface_Unlock(surface, g_lockedMapPixels);
}

/* 0x4066c0 */
uint32_t AM_FASTCALL Surface_RemapBackMask(uint32_t x, uint32_t y, const uint8_t *mask, struct Sprite *clip_rect, uint32_t remap)
{
    uint32_t remap_result;
    uint32_t clip_edges[4];

    remap_result = Surface_LockBack();
    if (remap_result == 0) {
        goto	end;
    }

    g_activeRemapTable = (const unsigned char *)(remap);
    clip_edges[0] = clip_rect->flags;
    clip_edges[1] = (unsigned int)(clip_rect->current_image);
    clip_edges[2] = clip_rect->draw_or_sound_word;
    clip_edges[3] = clip_rect->message_id;
    Rle_RemapMaskedPixels(x, y, mask, clip_edges[0], clip_edges[1], clip_edges[2], clip_edges[3]);
    Surface_UnlockBack();
    g_activeRemapTable = g_dimRemap;
    remap_result = (unsigned int)(g_dimRemap);

end:
    return remap_result;
}

/* 0x406720 */
int32_t AM_FASTCALL Bitmap_ConvertIndexedImage(struct IndexedBitmapHeader *dib, int32_t source_pixels, struct ConvertedBitmap *image, void *remap)
{
  uint8_t palette_remap[256];
  uint32_t flags;
  int32_t byte_count = 0;

  flags = image->format_flags;
  image->width = dib->header.biWidth;
  image->height = dib->header.biHeight;
  image->horizontal_pixel_density = dib->header.biXPelsPerMeter;
  image->vertical_pixel_density = dib->header.biYPelsPerMeter;

  if (remap == NULL) {
    int32_t palette_index = 0;
    HDC screen_dc;
    if ((flags & 0x80u) != 0) {
      for (palette_index = 0; palette_index < 16; palette_index++) {
        palette_remap[palette_index] = (uint8_t)palette_index;
      }
    }
    screen_dc = imp_GetDC(NULL);
    for (; palette_index < 256; palette_index++) {
      const RGBQUAD *palette_entry = &dib->palette[palette_index];
      COLORREF color = ((uint32_t)palette_entry->rgbBlue << 16) | ((uint32_t)palette_entry->rgbGreen << 8) | palette_entry->rgbRed;
      palette_remap[palette_index] = (uint8_t)imp_GetNearestPaletteIndex(g_currentGdiPalette, color);
    }
    imp_ReleaseDC(NULL, screen_dc);
    remap = palette_remap;
  }

  if ((image->format_flags & 0x8000u) != 0) {
    uint32_t allocation_bytes = dib->header.biSizeImage;
    void *buffer = (void *)lib_malloc(allocation_bytes);
    if (buffer == NULL) {
      return 0;
    }
    image->color_key = 0;
    if ((image->format_flags & 0x10u) != 0) {
      byte_count = (int32_t)Rle_CopyOffsetRowsWithRemap((unsigned char *)(buffer), (const unsigned char *)((void *)(uintptr_t)source_pixels), image->height, (const unsigned char *)(remap), allocation_bytes);
      if (byte_count == 0) {
        lib_free(buffer);
        return byte_count;
      }
      image->storage = buffer;
      image->format_flags |= 0x10u;
      g_conversionBytes += (uint32_t)byte_count;
      return byte_count;
    }
    if ((image->format_flags & 0x8u) != 0) {
      byte_count = (int32_t)Rle_CopyOffsetRowsWithRemap((unsigned char *)(buffer), (const unsigned char *)((void *)(uintptr_t)source_pixels), image->height, (const unsigned char *)(remap), allocation_bytes);
      if (byte_count == 0) {
        return byte_count;
      }
      image->storage = buffer;
      image->format_flags |= 0x8u;
      g_conversionBytes += (uint32_t)byte_count;
      return byte_count;
    }
    byte_count = Rle_CopyTerminatedRows((char *)(buffer), (char *)((void *)(uintptr_t)source_pixels), image->height, (uint32_t)(uintptr_t)remap, allocation_bytes);
    if (byte_count == 0) {
      lib_free(buffer);
      return byte_count;
    }
    image->storage = buffer;
    image->format_flags |= 0x2u;
    g_conversionBytes += (uint32_t)(image->height * image->width);
    return byte_count;
  }

  if ((image->format_flags & 0x100u) != 0) {
    image->format_flags &= ~0x100u;
    image->color_key = 0;
    if (image->width * image->height < 60000) {
      byte_count = (int32_t)Bitmap_EncodeRowRuns_Offsets16_original(
          (const uint8_t *)(uintptr_t)source_pixels, image, image->width, image->height, 0, (const uint8_t *)remap);
      image->format_flags |= 0x8u;
    } else {
      byte_count = (int32_t)Bitmap_EncodeRowRuns_Offsets32_original(
          (const uint8_t *)(uintptr_t)source_pixels, (uint8_t **)&image->storage, image->width, image->height, 0, (const uint8_t *)remap);
      image->format_flags |= 0x4u;
    }
    g_conversionBytes += (uint32_t)byte_count;
    return byte_count;
  }

  if ((image->format_flags & 0x400u) != 0) {
    image->format_flags &= ~0x100u;
    image->color_key = 0;
    byte_count = (int32_t)Bitmap_EncodeRowRuns_Offsets16_original(
        (const uint8_t *)(uintptr_t)source_pixels, image, image->width, image->height, 0, (const uint8_t *)remap);
    image->format_flags |= 0x10u;
    return byte_count;
  }

  if ((image->format_flags & 0x2u) != 0) {
    uint32_t allocation_bytes = (uint32_t)(image->height * image->width) << 1;
    void *buffer = (void *)lib_malloc(allocation_bytes);
    if (buffer == NULL) {
      return 0;
    }
    if ((image->format_flags & 0x100u) != 0) {
      image->color_key = 0xff;
    } else {
      const uint8_t *pixels = (const uint8_t *)(uintptr_t)source_pixels;
      int32_t pitch = (image->width + 3) & ~3;
      image->color_key = pixels[pitch * (image->height - 1)];
    }
    byte_count = Rle_EncodeTerminatedRows(buffer, (void *)(uintptr_t)source_pixels, image->width, image->height, image->color_key,
                       (uint32_t)(uintptr_t)remap, allocation_bytes);
    if (byte_count == 0) {
      lib_free(buffer);
      return byte_count;
    }
    image->storage = (void *)lib_realloc(buffer, (uint32_t)byte_count);
    g_conversionBytes += allocation_bytes >> 1;
    return byte_count;
  }

  {
    DDSURFACEDESC surface_desc;
    DDSCAPS surface_caps;
    DWORD total, avail;
    LPDIRECTDRAWSURFACE surface;

    surface_desc.dwSize = 0x6c;
    surface_desc.dwFlags = 7;
    surface_desc.dwHeight = image->height;
    surface_desc.dwWidth = image->width;
    surface_desc.ddsCaps.dwCaps = 0x40;
    surface_caps.dwCaps = 0x40;
    if ((image->format_flags & 0x40u) == 0) {
      if (g_directDrawTwo == NULL) {
        image->format_flags |= 0x40u;
      } else {
        IDirectDraw2_GetAvailableVidMem(g_directDrawTwo, &surface_caps, &total, &avail);
        if (avail < (uint32_t)(image->width * image->height)) {
          image->format_flags |= 0x40u;
        }
      }
    }
    if ((image->format_flags & 0x40u) != 0) {
      surface_desc.ddsCaps.dwCaps |= 0x800;
    }
    if (IDirectDraw_CreateSurface(g_directDraw, &surface_desc, &surface, NULL) != 0) {
      if ((image->format_flags & 0x40u) != 0) {
        return 0;
      }
      image->format_flags |= 0x40u;
      surface_desc.ddsCaps.dwCaps |= 0x800;
      if (IDirectDraw_CreateSurface(g_directDraw, &surface_desc, &surface, NULL) != 0) {
        return 0;
      }
    }
    IDirectDrawSurface_Restore(surface);
    if (IDirectDrawSurface_Lock(surface, NULL, &surface_desc, 1, NULL) != 0) {
      IDirectDrawSurface_Release(surface);
      return 0;
    }
    byte_count = Bitmap_CopyIndexedPixels((uint8_t *)surface_desc.lpSurface, (int32_t)surface_desc.lPitch, (const uint8_t *)(uintptr_t)source_pixels,
                             image->width, image->height, (const uint8_t *)remap);
    if (byte_count == 0) {
      IDirectDrawSurface_Release(surface);
      return byte_count;
    }
    IDirectDrawSurface_Unlock(surface, surface_desc.lpSurface);
    image->storage = surface;
    image->color_key = Palette_MatchSurfaceColor(surface, (uint32_t)-1);
    Surface_SetSourceColorKey(surface, image->color_key);
    g_conversionBytes += (uint32_t)byte_count;
    return byte_count;
  }
}

/* 0x406c50 */
uint32_t AM_FASTCALL Rle_BlitTerminatedRows(void *destination, int32_t pitch, void *stream, int32_t row_count)
{
    uint8_t *source_run = (uint8_t *)stream;
    uint8_t *destination_row = (uint8_t *)destination;
    uint8_t *destination_pixel = destination_row;
    uint8_t *end_row = destination_row + row_count * pitch;

    do {
        do {
            destination_pixel += *source_run++;
            uint8_t literal_count = *source_run++;
            uint32_t aligned_bytes = (uint32_t)(literal_count >> 2) * 4;
            memcpy(destination_pixel, source_run, aligned_bytes);
            destination_pixel += aligned_bytes;
            uint32_t tail_bytes = literal_count & 3;
            memcpy(destination_pixel, source_run + aligned_bytes, tail_bytes);
            destination_pixel += tail_bytes;
            source_run += aligned_bytes + tail_bytes;
        } while (*source_run != 0xff);

        ++source_run;
        destination_row += pitch;
        destination_pixel = destination_row;
    } while (destination_row != end_row);

    return 1;
}

/* 0x406cb0 */
uint32_t AM_FASTCALL Rle_WalkClippedTerminatedRows(char *row_data, int32_t clip_bounds, char *row_stride, void *unused_arg)
{
    int32_t *ecx_ptr = (int32_t *)clip_bounds;
    int32_t edx_val = (int32_t)row_stride;
    int32_t rows_to_skip = ecx_ptr[3];
    int32_t left = ecx_ptr[1];
    int32_t row_count = ecx_ptr[2] - rows_to_skip;
    int32_t right = ecx_ptr[0];
    int32_t column = 0;
    char *source_run = row_data;
    char *destination_row = row_data;
    char *destination_pixel = (char *)edx_val;

    while (rows_to_skip > 0) {
        char skipped_literal_count = source_run[1];
        int32_t run_bytes = (int32_t)(uint8_t)skipped_literal_count + 2;
        source_run += run_bytes;
        if (source_run[-1] == -1) {
            source_run++;
            rows_to_skip--;
        }
    }

    while (1) {
        do {
            char skip_count = *source_run;
            char *length_byte = source_run + 1;
            source_run += 2;
            uint8_t skip_minus_one = (uint8_t)(skip_count - 1);
            if (skip_count != 0) {
                int32_t run_remaining = skip_minus_one + 1;
                do {
                    if (left <= column && column <= right - 1) {
                        destination_pixel++;
                    }
                    column++;
                    run_remaining--;
                } while (run_remaining != 0);
            }

            char literal_count = *length_byte;
            uint8_t literal_minus_one = (uint8_t)(literal_count - 1);
            if (literal_count != 0) {
                int32_t run_remaining = literal_minus_one + 1;
                do {
                    if (left <= column && column <= right - 1) {
                        *destination_pixel = *source_run;
                        destination_pixel++;
                    }
                    source_run++;
                    column++;
                    run_remaining--;
                } while (run_remaining != 0);
            }
        } while (*source_run != -1);

        destination_pixel = destination_row + edx_val;
        source_run++;
        if (destination_pixel == destination_row + row_count * edx_val) break;
        column = 0;
        destination_row = destination_pixel;
    }

    return 1;
}

/* 0x406dc0 */
uint32_t AM_FASTCALL Rle_BlitRemappedTerminatedRows(uint8_t *destination, int32_t pitch, const uint8_t *source, int32_t row_count, const uint8_t *remap)
{
    uint8_t *destination_row;
    uint8_t *destination_pixel;
    int32_t row_index;

    destination_row = destination;
    destination_pixel = destination;
    row_index = 0;
    for (;;) {
        uint8_t skip_count = *source++;
        uint8_t literal_count = *source++;

        destination_pixel += skip_count;
        if (literal_count != 0) {
            uint8_t pixels_remaining = literal_count;

            do {
                uint8_t palette_index = *source++;

                *destination_pixel++ = remap[palette_index];
                pixels_remaining--;
            } while (pixels_remaining != 0);
        }
        if (*source != 0xff) {
            continue;
        }
        source++;
        row_index++;
        if (row_index == row_count) {
            break;
        }
        destination_row += pitch;
        destination_pixel = destination_row;
    }

    return 1;
}

/* 0x406e40 */
uint32_t AM_FASTCALL Rle_BlitClippedRemappedRows(uint8_t *destination, int32_t pitch, const uint8_t *source, struct tagRECT *clip_rect, const uint8_t *remap)
{
    int32_t lower = clip_rect->left;
    int32_t upper = clip_rect->right - 1;
    int32_t rows_to_skip = clip_rect->top;
    uint8_t *end_row = destination + (clip_rect->bottom - clip_rect->top) * pitch;
    uint8_t *destination_row = destination;
    uint8_t *destination_pixel = destination;
    const uint8_t *source_run = source;
    int32_t column = 0;
    uint32_t pixels_remaining;

    while (rows_to_skip > 0) {
        source_run += 2 + source_run[1];
        if (*source_run == 0xff) {
            source_run++;
            rows_to_skip--;
        }
    }

    for (;;) {
        uint8_t skip_count = source_run[0];
        uint8_t literal_count = source_run[1];
        source_run += 2;

        for (pixels_remaining = skip_count; pixels_remaining != 0; pixels_remaining--) {
            if (column >= lower && column <= upper) {
                destination_pixel++;
            }
            column++;
        }

        for (pixels_remaining = literal_count; pixels_remaining != 0; pixels_remaining--) {
            if (column >= lower && column <= upper) {
                *destination_pixel++ = remap[*source_run];
            }
            source_run++;
            column++;
        }

        if (*source_run != 0xff) {
            continue;
        }
        source_run++;
        destination_row += pitch;
        destination_pixel = destination_row;
        column = 0;
        if (destination_row == end_row) {
            break;
        }
    }

    return 1;
}

/* 0x406f50 */
uint32_t AM_FASTCALL Pixels_CopyRemappedRect(void *destination, int32_t destination_pitch, int32_t source, int32_t source_pitch, void *source_rect, int32_t color_key, int32_t remap)
{

    RECT *rect = (RECT *)source_rect;
    int32_t column_count = rect->right - rect->left;
    int32_t row_count = rect->bottom - rect->top;
    uint8_t *source_pixel = (uint8_t *)(uintptr_t)(source + rect->top * source_pitch + rect->left);
    uint8_t *destination_pixel = (uint8_t *)destination;
    int32_t destination_row_gap = destination_pitch - column_count;
    int32_t source_row_gap = source_pitch - column_count;
    uint8_t *lookup_table = (uint8_t *)(uintptr_t)remap;

    if (color_key == -1) {
        while (row_count > 0) {
            int32_t pixels_remaining = column_count;
            while (pixels_remaining > 0) {
                *destination_pixel++ = lookup_table[*source_pixel++];
                --pixels_remaining;
            }
            destination_pixel += destination_row_gap;
            source_pixel += source_row_gap;
            --row_count;
        }
    } else {
        uint8_t transparent_index = (uint8_t)color_key;
        while (row_count > 0) {
            int32_t pixels_remaining = column_count;
            while (pixels_remaining > 0) {
                uint8_t pixel = *source_pixel++;
                if (pixel != transparent_index)
                    *destination_pixel = lookup_table[pixel];
                ++destination_pixel;
                --pixels_remaining;
            }
            destination_pixel += destination_row_gap;
            source_pixel += source_row_gap;
            --row_count;
        }
    }

    return 1;
}

/* 0x407010 */
int32_t AM_FASTCALL Bitmap_SaveSurface(uint32_t filename, struct IDirectDrawSurface *surface)
{
    const IDirectDrawSurfaceVtbl *vtable = surface->lpVtbl;
    DDSURFACEDESC surface_desc;
    surface_desc.dwSize = sizeof(surface_desc);
    surface_desc.dwFlags = DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    vtable->GetSurfaceDesc(surface, &surface_desc);

    struct {
        BITMAPINFOHEADER header;
        RGBQUAD palette_entries[256];
    } dib;
    uint16_t bit_count = (uint16_t)surface_desc.ddpfPixelFormat.dwRGBBitCount;
    uint32_t pixel_bytes = (uint32_t)(bit_count >> 3) * surface_desc.dwWidth * surface_desc.dwHeight;
    BITMAPINFOHEADER header = {
        sizeof(dib.header),
        (LONG)surface_desc.dwWidth,
        (LONG)surface_desc.dwHeight,
        1,
        bit_count,
        BI_RGB,
        pixel_bytes,
        0,
        0,
        256,
        256,
    };
    dib.header = header;

    const PALETTEENTRY *palette = (const PALETTEENTRY *)g_systemPaletteEntries;
    for (unsigned int i = 0; i < 256; ++i) {
        RGBQUAD color = {
            palette[i].peBlue,
            palette[i].peGreen,
            palette[i].peRed,
            0,
        };
        dib.palette_entries[i] = color;
    }

    HDC memory_dc = imp_CreateCompatibleDC(NULL);
    if (memory_dc == NULL)
        return 0;

    void *pixels;
    HBITMAP bitmap = imp_CreateDIBSection(memory_dc, (const BITMAPINFO *)&dib,
                                         DIB_RGB_COLORS, &pixels, NULL, 0);
    if (bitmap != NULL) {
        imp_SelectObject(memory_dc, bitmap);
        HDC surface_dc;
        if (vtable->GetDC(surface, &surface_dc) == DD_OK) {
            int width = (int)surface_desc.dwWidth;
            int height = (int)surface_desc.dwHeight;
            imp_StretchBlt(memory_dc, 0, 0, width, height, surface_dc,
                           0, 0, width, height, SRCCOPY);
            vtable->ReleaseDC(surface, surface_dc);
        }
    }
    imp_DeleteDC(memory_dc);
    if (bitmap == NULL)
        return 0;

    BITMAPFILEHEADER file_header;
    file_header.bfType = 0x4d42;
    file_header.bfSize = pixel_bytes + sizeof(file_header) + sizeof(dib);
    file_header.bfOffBits = sizeof(file_header) + sizeof(dib);
    uint32_t file = lib_fopen(filename, (uint32_t)(uintptr_t)g_binaryWriteMode);
    if (file != 0) {
        lib_fwrite((uint32_t)(uintptr_t)&file_header, 1, sizeof(file_header), file);
        lib_fwrite((uint32_t)(uintptr_t)&dib, 1, sizeof(dib), file);
        lib_fwrite((uint32_t)(uintptr_t)pixels, pixel_bytes, 1, file);
        lib_fclose(file);
    }
    imp_DeleteObject(bitmap);
    return 1;
}

/* 0x407220 */
uint32_t ObjUntyped::Bitmap_InitSurfaceCapture(void)
{
    void * capture_surface = (void *)this;
    struct IDirectDrawSurface *surface = (struct IDirectDrawSurface *)capture_surface;
    const IDirectDrawSurfaceVtbl *vtable = surface->lpVtbl;
    DDSURFACEDESC surface_desc;
    uint32_t pixel_bytes;
    uint32_t palette_offset;
    uint32_t memory_dc;

    surface_desc.dwSize = 0x6c;
    surface_desc.dwFlags = 0x1006;
    vtable->GetSurfaceDesc(surface, &surface_desc);

    g_captureBitCount = (uint16_t)surface_desc.ddpfPixelFormat.dwRGBBitCount;
    g_captureHeight = surface_desc.dwHeight;
    g_captureHeaderBytes = 0x28;
    g_captureWidth = surface_desc.dwWidth;
    g_capturePlanes = 1;
    g_captureCompression = 0;
    g_captureHorizontalPixelDensity = 0;
    g_captureVerticalPixelDensity = 0;
    g_capturePaletteCount = 0x100;
    g_captureImportantColorCount = 0x100;

    pixel_bytes = ((uint32_t)g_captureBitCount >> 3) * g_captureWidth * g_captureHeight;
    g_capturePixelBytes = pixel_bytes;

    for (palette_offset = 0; palette_offset < 0x400; palette_offset += 4) {
        ((uint8_t *)g_capturePaletteRed)[palette_offset] = ((const uint8_t *)g_systemPaletteEntries)[palette_offset];
        ((uint8_t *)g_capturePaletteGreen)[palette_offset] = ((const uint8_t *)g_systemPaletteGreen)[palette_offset];
        ((uint8_t *)g_capturePaletteBlue)[palette_offset] = ((const uint8_t *)g_systemPaletteBlue)[palette_offset];
        ((uint8_t *)g_capturePaletteReserved)[palette_offset] = 0;
    }

    g_captureFileSignature = 0x4d42;
    g_captureFileBytes = pixel_bytes + 0x436;
    g_capturePixelOffset = 0x436;
    memory_dc = (uint32_t)(uintptr_t)imp_CreateCompatibleDC(NULL);
    g_captureMemoryDc = memory_dc;
    return memory_dc;
}

/* 0x407320 */
uint32_t AM_FASTCALL Bitmap_CaptureSurface(struct IDirectDrawSurface *surface, struct HBITMAP__ **bitmap_output, void **pixels_output)
{
    HDC memory_dc;
    const BITMAPINFO *bitmap_header;
    void *pixels;
    HBITMAP bitmap;
    const IDirectDrawSurfaceVtbl *vtable;
    HDC surface_dc;
    int32_t width;
    int32_t height;

    memory_dc = (HDC)(uintptr_t)g_captureMemoryDc;
    if (memory_dc == NULL) {
        return (uint32_t)(uintptr_t)pixels_output;
    }

    bitmap_header = (const BITMAPINFO *)g_captureBitmapHeader;
    bitmap = imp_CreateDIBSection(memory_dc, bitmap_header, DIB_RGB_COLORS, &pixels, NULL, 0);
    *bitmap_output = (struct HBITMAP__ *)(bitmap);
    *pixels_output = pixels;
    if (bitmap == NULL) {
        return (uint32_t)(uintptr_t)pixels_output;
    }

    imp_SelectObject((HDC)(uintptr_t)g_captureMemoryDc, bitmap);

    vtable = surface->lpVtbl;
    if (vtable->GetDC(surface, &surface_dc) == DD_OK) {
        height = bitmap_header->bmiHeader.biHeight;
        width = bitmap_header->bmiHeader.biWidth;
        imp_StretchBlt((HDC)(uintptr_t)g_captureMemoryDc, 0, 0, width, height,
                       surface_dc, 0, 0, width, height, SRCCOPY);
        vtable->ReleaseDC(surface, surface_dc);
    }

    return 1;
}

/* 0x4073d0 */
uint32_t AM_FASTCALL Bitmap_WriteCaptureAndDelete(uint32_t filename, void *bitmap_handle, void *pixels)
{
    int32_t file_handle;
    int32_t bitmap;

    bitmap = *(int32_t *)bitmap_handle;
    if (bitmap != 0) {
        file_handle = lib_fopen(filename, (uint32_t)g_binaryWriteMode);
        if (file_handle != 0) {
            lib_fwrite((uint32_t)g_captureFileHeader, 1, 0xe, (uint32_t)file_handle);
            lib_fwrite((uint32_t)g_captureBitmapHeader, 1, 0x428, (uint32_t)file_handle);
            lib_fwrite((uint32_t)pixels, g_capturePixelBytes, 1, (uint32_t)file_handle);
            lib_fclose(file_handle);
        }
        imp_DeleteObject((HGDIOBJ)bitmap);
        *(int32_t *)bitmap_handle = 0;
        *(int32_t *)pixels = 0;
    }
    return 0;
}
