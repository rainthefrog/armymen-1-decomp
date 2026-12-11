#include <windows.h>
#include <math.h>
#include <string.h>
#include <stdarg.h>
#include <ddraw.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

#include "hybrid/007_gfx.h"

/* 0x404c80 */
uint32_t Point16::Vec2s16_AddOffsetFrom4e2de8(void)
{
    struct Point16 * self_ = this;
    AM_TRACE(0x404c80);
    self_->x += g_viewportOrigin;
    self_->y += g_4e2dea;
    return g_viewportOrigin;
}

/* 0x404ca0 */
uint32_t ObjUntyped::Point_SubtractGlobalOrigin4e2de8(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x404ca0);
    struct Point16 *point = (struct Point16 *)(arg_1);
    uint16_t origin_x = g_viewportOrigin;

    point->x = (int16_t)(point->x - origin_x);
    point->y = (int16_t)(point->y - g_4e2dea);
    return origin_x;
}

/* 0x404cc0 */
void AM_FASTCALL Pts_SubtractGlobalOffset4e2de8_FromTwo(void *from, void *to)
{
    AM_TRACE(0x404cc0);
    struct Point16 *first = (struct Point16 *)(from);
    struct Point16 *second = (struct Point16 *)(to);

    first->x = (int16_t)(first->x - g_viewportOrigin);
    first->y = (int16_t)(first->y - g_4e2dea);
    second->x = (int16_t)(second->x - g_viewportOrigin);
    second->y = (int16_t)(second->y - g_4e2dea);
}

/* 0x404cf0 */
uint32_t AM_FASTCALL Rect_ClipLineSegmentToRect4e2de8(struct tagPOINTS *first, struct tagPOINTS *second)
{
    AM_TRACE(0x404cf0);
    struct tagRECT bounds;

    bounds.left = (int16_t)g_viewportOrigin;
    bounds.top = (int16_t)g_4e2dea;
    bounds.right = bounds.left + (int16_t)g_viewportSize;
    bounds.bottom = bounds.top + (int16_t)g_4e2dee;

    return Rect_ClipLineSegment(first, second, &bounds);
}

/* 0x404d40 */
uint32_t AM_FASTCALL Point16_ClampOffsetFromPointToSize4e2dec(void *arg_1, void *arg_2)
{
    AM_TRACE(0x404d40);

    int16_t val1 = ((int16_t *)arg_1)[0];

    int16_t val2 = ((int16_t *)arg_2)[0];

    int32_t diff1 = (int32_t)val2 - (int32_t)val1;

    int32_t threshold1 = (int16_t)g_viewportSize;

    if (diff1 > threshold1) {
        int32_t result1 = (int32_t)(int16_t)g_viewportSize + (int32_t)val1;
        ((int16_t *)arg_2)[0] = (int16_t)result1;
    }

    int16_t val3 = ((int16_t *)arg_1)[1];

    int16_t val4 = ((int16_t *)arg_2)[1];

    int32_t diff2 = (int32_t)val4 - (int32_t)val3;

    int32_t threshold2 = (int16_t)g_4e2dee;

    if (diff2 > threshold2) {
        int32_t result2 = (int32_t)g_4e2dee + (int32_t)val3;
        ((int16_t *)arg_2)[1] = (int16_t)result2;
    }

    return (uint32_t)((int16_t *)arg_2)[1];
}

/* 0x404d90 */
uint8_t AM_FASTCALL Rect_ContainsPoint16(void *arg_1, void *arg_2)
{
    AM_TRACE(0x404d90);
    int *ecx = (int *)arg_1;
    short *edx = (short *)arg_2;
    int eax;
    int esi;

    eax = (int)edx[0];
    esi = ecx[0];
    if (eax < esi) {
        eax = 0;
        return (uint8_t)eax;
    }
    if (eax >= ecx[2]) {
        eax = 0;
        return (uint8_t)eax;
    }
    eax = (int)edx[1];
    if (eax < ecx[1]) {
        eax = 0;
        return (uint8_t)eax;
    }
    esi = ecx[3];
    eax = (eax < esi) ? 1 : 0;
    return (uint8_t)eax;
}

/* 0x404dd0 */
uint32_t AM_FASTCALL Rect16_ContainsPoint16(void *arg_1, void *arg_2)
{
    AM_TRACE(0x404dd0);
    int16_t *ecx = (int16_t *)arg_1;
    int16_t *edx = (int16_t *)arg_2;
    int16_t ax, si;
    int edi, esi, eax;

    ax = edx[0];
    si = ecx[0];
    if (ax >= si) {
        edi = (int)ecx[2];
        esi = (int)si;
        eax = (int)ax;
        edi += esi;
        if (eax < edi) {
            ax = edx[1];
            si = ecx[1];
            if (ax >= si) {
                edi = (int)ecx[3];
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
int32_t AM_FASTCALL Int32_ClampToRange(int32_t arg_1, int32_t arg_2, int32_t arg_3)
{
    AM_TRACE(0x404e30);

    int32_t result = arg_2;

    if (arg_1 <= result) {
        return result;
    }

    result = arg_3;

    if (arg_1 >= result) {
        return result;
    }

    return arg_1;
}

/* 0x404e50 */
int16_t AM_FASTCALL Int16_ClampToRange(int16_t value, int16_t lo, int16_t hi)
{
    AM_TRACE(0x404e50);

    if (value <= lo)
        return lo;
    if (value >= hi)
        return hi;
    return value;
}

struct Rec404e70Rect {
    int16_t field_0x000;
    int16_t field_0x002;
    int16_t field_0x004;
    int16_t field_0x006;
    int16_t field_0x008;
    int16_t field_0x00a;
    int16_t field_0x00c;
    int16_t field_0x00e;
};

/* 0x404e70 */
uint32_t AM_FASTCALL Point16_ClampToRectExclusive(struct Obj696eacPos16 *point, struct Rec404e70Rect *rect)
{
    AM_TRACE(0x404e70);

    int16_t x = point->x;
    if (x < rect->field_0x000) {
        point->x = rect->field_0x000;
    } else if (x >= rect->field_0x008) {
        point->x = (int16_t)(rect->field_0x008 - 1);
    }

    int16_t old_y = point->y;
    if (old_y < rect->field_0x004) {
        point->y = rect->field_0x004;
    } else if (old_y >= rect->field_0x00c) {
        point->y = (int16_t)(rect->field_0x00c - 1);
    }

    return (uint32_t)old_y;
}

/* 0x404eb0 */
uint32_t AM_FASTCALL Point16_SetXToMinus1IfOutsideRect(void *arg_1, void *arg_2)
{
    AM_TRACE(0x404eb0);
    int16_t *p1 = (int16_t *)arg_1;
    int16_t *p2 = (int16_t *)arg_2;
    int16_t val1 = p1[0];
    int16_t val2 = p2[0];
    if (val1 < val2) {
        p1[0] = -1;
    } else {
        int16_t val2_4 = p2[4];
        if (val1 < val2_4) {
        } else {
            p1[0] = -1;
        }
    }
    int16_t val1_1 = p1[1];
    int16_t val2_2 = p2[2];
    if (val1_1 < val2_2) {
    } else {
        int16_t val2_6 = p2[6];
        if (val1_1 < val2_6) {
        } else {
            p1[0] = -1;
        }
    }
    return 0;
}

/* 0x404ee0 */
int32_t AM_FASTCALL Rect_OffsetClip_404ee0(const struct tagRECT *r, int32_t *px, int32_t *py, struct tagRECT *out)
{
    AM_TRACE(0x404ee0);
    int32_t x = *px;
    int32_t top = r->top, left = r->left + x, right = r->right + x, bottom = r->bottom;
    const RECT *clip = g_4abad0_clip;
    int32_t y = *py;
    top += y;
    bottom += y;
    if (clip->left < left) {
        if (clip->right < left)
            return 0;
        out->left = left;
    } else {
        if (right < clip->left)
            return 0;
        out->left = clip->left;
    }
    if (clip->right < right)
        right = clip->right;
    out->right = right;
    if (out->left == right)
        return 0;
    if (clip->top < top) {
        if (clip->bottom < top)
            return 0;
        out->top = top;
    } else {
        if (bottom < clip->top)
            return 0;
        out->top = clip->top;
    }
    if (clip->bottom < bottom)
        bottom = clip->bottom;
    out->bottom = bottom;
    if (out->top == bottom)
        return 0;
    int32_t ox = *px;
    *px = out->left;
    out->left -= ox;
    out->right -= ox;
    int32_t oy = *py;
    *py = out->top;
    out->top -= oy;
    out->bottom -= oy;
    return 1;
}

/* 0x404fe0 */
uint32_t AM_FASTCALL Rect_IntersectInPlace(void *arg_1, void *arg_2)
{
    AM_TRACE(0x404fe0);
    int32_t *p1 = (int32_t *)arg_1;
    int32_t *p2 = (int32_t *)arg_2;

    int32_t p1_min_x = p1[0];
    int32_t p1_max_x = p1[2];
    int32_t p1_min_y = p1[1];
    int32_t p1_max_y = p1[3];

    int32_t p2_min_x = p2[0];
    int32_t p2_max_x = p2[2];
    int32_t p2_min_y = p2[1];
    int32_t p2_max_y = p2[3];

    if (p1_max_x <= p2_min_x) {
        return 0;
    }
    if (p1_min_x >= p2_max_x) {
        return 0;
    }
    if (p1_max_y <= p2_min_y) {
        return 0;
    }
    if (p1_min_y >= p2_max_y) {
        return 0;
    }

    int32_t new_min_x = p2_min_x;
    if (p1_min_x > p2_min_x) {
        new_min_x = p1_min_x;
    }
    p1[0] = new_min_x;

    int32_t new_max_x = p2_max_x;
    if (p1_max_x < p2_max_x) {
        new_max_x = p1_max_x;
    }
    p1[2] = new_max_x;

    int32_t new_min_y = p2_min_y;
    if (p1_min_y > p2_min_y) {
        new_min_y = p1_min_y;
    }
    p1[1] = new_min_y;

    int32_t new_max_y = p2_max_y;
    if (p1_max_y < p2_max_y) {
        new_max_y = p1_max_y;
    }
    p1[3] = new_max_y;

    return 1;
}

/* 0x405050 */
uint32_t AM_FASTCALL Rect_Intersect(const struct tagRECT *a, const struct tagRECT *b, struct tagRECT *out)
{
    AM_TRACE(0x405050);
    RECT local;
    if (out == NULL)
        out = &local;
    if (a->left < b->left) {
        if (a->right < b->left)
            return 0;
        out->left = b->left;
    } else {
        if (b->right < a->left)
            return 0;
        out->left = a->left;
    }
    out->right = a->right < b->right ? a->right : b->right;
    if (a->top < b->top) {
        if (a->bottom < b->top)
            return 0;
        out->top = b->top;
    } else {
        if (b->bottom < a->top)
            return 0;
        out->top = a->top;
    }
    out->bottom = a->bottom < b->bottom ? a->bottom : b->bottom;
    return 1;
}

/* 0x4050f0 */
uint32_t AM_FASTCALL Rect16_IntersectToOutput(void *arg_1, void *arg_2, void *arg_3)
{
    AM_TRACE(0x4050f0);
    int16_t * ecx;
    ecx = (int16_t *)arg_1;
    int16_t * edx;
    edx = (int16_t *)arg_2;
    int16_t * edi;
    edi = (int16_t *)arg_3;
    int16_t ax, si;
    int edi_val, eax, esi, ebx;

    ax = ecx[0];
    si = edx[0];
    if (ax >= si) {
        goto	label_405121;
    }
    edi_val = (int)ecx[2];
    eax = (int)ax;
    eax = edi_val + eax - 1;
    edi_val = (int)si;
    if (eax >= edi_val) {
        goto	label_405118;
    }
    eax = 0;
    return (uint32_t)eax;

label_405118:
    edi[0] = si;
    goto	label_405142;

label_405121:
    edi_val = (int)edx[2];
    eax = (int)si;
    eax = edi_val + eax - 1;
    edi_val = (int)ax;
    if (eax >= edi_val) {
        goto	label_40513b;
    }
    eax = 0;
    return (uint32_t)eax;

label_40513b:
    edi[0] = ax;

label_405142:
    eax = (int)ecx[2];
    eax += (int)ecx[0];
    edi_val = (int)edx[2];
    edi_val += (int)edx[0];
    if (eax < edi_val) {
        eax = edi_val;
    }
    eax -= (int)edi[0];
    edi[2] = (int16_t)eax;

    ax = ecx[1];
    si = edx[1];
    if (ax >= si) {
        goto	label_40518e;
    }
    edi_val = (int)ecx[3];
    eax = (int)ax;
    eax = edi_val + eax - 1;
    edi_val = (int)si;
    if (eax >= edi_val) {
        goto	label_405188;
    }
    eax = 0;
    return (uint32_t)eax;

label_405188:
    edi[1] = si;
    goto	label_4051ac;

label_40518e:
    edi_val = (int)edx[3];
    eax = (int)si;
    eax = edi_val + eax - 1;
    edi_val = (int)ax;
    if (eax >= edi_val) {
        goto	label_4051a8;
    }
    eax = 0;
    return (uint32_t)eax;

label_4051a8:
    edi[1] = ax;

label_4051ac:
    eax = (int)ecx[3];
    eax += (int)ecx[1];
    edi_val = (int)edx[3];
    edi_val += (int)edx[1];
    if (eax < edi_val) {
        eax = edi_val;
    }
    eax -= (int)edi[1];
    edi[3] = (int16_t)eax;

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
uint32_t AM_FASTCALL Rect_ClipLineSegment(struct tagPOINTS *first, struct tagPOINTS *second, const struct tagRECT *bounds)
{
    AM_TRACE(0x4051e0);

    if (first->x == second->x) {
        if (first->x < bounds->left || first->x > bounds->right)
            return 0;

        int32_t first_y = first->y;
        int32_t top = bounds->top;
        if (first_y <= top && second->y <= top)
            return 0;

        int32_t bottom = bounds->bottom;
        if (first_y >= bottom && second->y >= bottom)
            return 0;

        if (first_y < top)
            first->y = (int16_t)top;
        else if (first_y > bottom)
            first->y = (int16_t)bottom;

        if (second->y < bounds->top)
            second->y = (int16_t)bounds->top;
        else if (second->y > bounds->bottom)
            second->y = (int16_t)bounds->bottom;
        return 1;
    }

    int32_t edge = bounds->left;
    if (first->x < edge || second->x < edge) {
        POINTS *outside = first;
        const POINTS *anchor = second;
        if (first->x < edge) {
            if (second->x < edge)
                return 0;
            anchor = first;
        } else {
            outside = second;
        }

        int32_t y = clip_intersection(second->y - first->y, second->x - first->x,
                                      edge - anchor->x, anchor->y);
        if (y < bounds->top || y > bounds->bottom)
            return 0;
        outside->y = (int16_t)y;
        outside->x = (int16_t)bounds->left;
    }

    edge = bounds->right;
    if (first->x > edge || second->x > edge) {
        POINTS *outside = first;
        const POINTS *anchor = second;
        if (first->x > edge) {
            if (second->x > edge)
                return 0;
        } else {
            outside = second;
            anchor = first;
        }

        int32_t y = clip_intersection(second->y - first->y, second->x - first->x,
                                      edge - anchor->x, anchor->y);
        if (y < bounds->top || y > bounds->bottom)
            return 0;
        outside->y = (int16_t)y;
        outside->x = (int16_t)bounds->right;
    }

    edge = bounds->top;
    if (first->y < edge || second->y < edge) {
        POINTS *outside = first;
        if (first->y < edge) {
            if (second->y < edge)
                return 0;
        } else {
            outside = second;
        }

        int32_t x = clip_intersection(second->x - first->x, second->y - first->y,
                                      edge - outside->y, outside->x);
        if (x < bounds->left || x > bounds->right)
            return 0;
        int16_t y = (int16_t)bounds->top;
        outside->x = (int16_t)x;
        outside->y = y;
    }

    edge = bounds->bottom;
    if (first->y > edge || second->y > edge) {
        POINTS *outside = first;
        const POINTS *anchor = second;
        if (first->y > edge) {
            if (second->y > edge)
                return 0;
        } else {
            outside = second;
            anchor = first;
        }

        int32_t x = clip_intersection(second->x - first->x, second->y - first->y,
                                      edge - anchor->y, anchor->x);
        if (x < bounds->left || x > bounds->right)
            return 0;
        int16_t y = (int16_t)bounds->bottom;
        outside->x = (int16_t)x;
        outside->y = y;
    }
    return 1;
}

/* 0x405610 */
uint32_t AM_FASTCALL Pal_NearestIndex_405610(IDirectDrawSurface *surface, uint32_t color)
{
    HDC hdc;
    uint32_t idx;

    AM_TRACE(0x405610);

    if (color == CLR_INVALID) {
        if (IDirectDrawSurface_GetDC(surface, &hdc) == DD_OK) {
            color = imp_GetPixel(hdc, 0, 0);
            IDirectDrawSurface_ReleaseDC(surface, hdc);
        }
    }

    hdc = imp_GetDC(NULL);
    idx = (uint32_t)imp_GetNearestPaletteIndex(g_4e2db0_hpalette, color);
    imp_ReleaseDC(NULL, hdc);
    return idx;
}

/* 0x405680 */
uint32_t AM_FASTCALL Palette_GetNearestIndexOrCornerPixel(const struct PixelSurface *image, uint32_t color)
{
    AM_TRACE(0x405680);

    if (color != CLR_INVALID) {
        HDC dc = imp_GetDC(NULL);
        uint32_t index = imp_GetNearestPaletteIndex(g_4e2db0_hpalette, color);
        imp_ReleaseDC(NULL, dc);
        return index;
    }

    int32_t height = image->height;
    if (height <= 0) {
        return image->pixel_base[0];
    }

    uint32_t stride = (image->stride + 3u) & ~3u;
    uint32_t offset = (uint32_t)(height - 1) * stride;
    return image->pixel_base[(int32_t)offset];
}

/* 0x4056f0 */
uint32_t AM_FASTCALL Surface_SetSrcColorKey_4056f0(struct IDirectDrawSurface *surface, uint32_t colorkey)
{
  DDCOLORKEY key;
  AM_TRACE(0x4056f0);

  key.dwColorSpaceLowValue = colorkey;
  key.dwColorSpaceHighValue = colorkey;

  return (uint32_t)IDirectDrawSurface_SetColorKey(surface, 8, &key);
}

/* 0x405710 */
uint32_t DDraw_LockBackSurfaceIfUnlocked(void)
{
    AM_TRACE(0x405710);
    if (g_backSurfaceLockState == 0) {
        DDSURFACEDESC desc;
        g_backSurfaceLockState = 2;
        desc.dwSize = sizeof desc;
        if (IDirectDrawSurface_Lock(g_backSurface, NULL, &desc, DDLOCK_WAIT, NULL) != DD_OK)
            return 0;
        g_backPixels = (uint8_t *)desc.lpSurface;
        g_backPitch = desc.lPitch;
        g_backSurfaceLockState = 1;
    }
    return 1;
}

/* 0x405780 */
uint32_t DDraw_UnlockBackSurfaceIfLocked(void)
{
    AM_TRACE(0x405780);
    uint32_t result = g_backSurfaceLockState;
    if (result != 0) {
        if (result == 1) {
            result = (uint32_t)IDirectDrawSurface_Unlock(g_backSurface, g_backPixels);
        }
        g_backSurfaceLockState = 0;
    }
    return result;
}

/* 0x4057b0 */
void AM_FASTCALL Gfx_PutPixelCurrentColor(int32_t x, int32_t y)
{
    AM_TRACE(0x4057b0);
    if (g_backSurfaceLockState == 2) {
        DDSURFACEDESC desc;
        desc.dwSize = sizeof desc;
        if (IDirectDrawSurface_Lock(g_backSurface, NULL, &desc, DDLOCK_WAIT, NULL) != DD_OK)
            return;
        g_backSurfaceLockState = 1;
        g_backPixels = (uint8_t *)desc.lpSurface;
        g_backPitch = desc.lPitch;
    }
    g_backPixels[y * g_backPitch + x] = (uint8_t)g_4e2db8;
}

/* 0x405830 */
uint32_t AM_FASTCALL Gfx_FillBackSurfaceVSpanCurrentColor(int32_t x, int32_t y1, int32_t y2)
{
    AM_TRACE(0x405830);
    if (y1 > y2) {
        int32_t first = y2;
        y2 = y1;
        y1 = first;
    }

    uint32_t pitch = (uint32_t)g_backPitch;
    uint32_t base = (uint32_t)(uintptr_t)g_backPixels + (uint32_t)x;
    uint32_t pixel = base + (uint32_t)y1 * pitch;
    uint32_t last = base + (uint32_t)y2 * pitch;
    uint32_t result = g_backSurfaceLockState;

    if (result == 2) {
        DDSURFACEDESC desc;
        desc.dwSize = sizeof(desc);
        HRESULT status = IDirectDrawSurface_Lock(g_backSurface, NULL, &desc, DDLOCK_WAIT, NULL);
        if (status != 0) {
            return (uint32_t)status;
        }

        g_backPixels = (uint8_t *)desc.lpSurface;
        g_backPitch = desc.lPitch;
        g_backSurfaceLockState = 1;
        result = (uint32_t)(uintptr_t)desc.lpSurface;
    }

    while (pixel <= last) {
        *(uint8_t *)(uintptr_t)pixel = g_4e2db8;
        pixel += (uint32_t)g_backPitch;
    }

    return result;
}

/* 0x4058d0 */
uint32_t AM_FASTCALL Gfx_FillBackSurfaceHSpanCurrentColor(int32_t y, int32_t x1, int32_t x2)
{
    AM_TRACE(0x4058d0);

    if (x1 > x2) {
        int32_t endpoint = x1;
        x1 = x2;
        x2 = endpoint;
    }

    if (g_backSurfaceLockState == 2) {
        DDSURFACEDESC desc;
        HRESULT result;
        desc.dwSize = sizeof(desc);
        result = IDirectDrawSurface_Lock(g_backSurface, NULL, &desc, DDLOCK_WAIT, NULL);
        if (result != 0) {
            return (uint32_t)result;
        }
        g_backPixels = (unsigned char *)(desc.lpSurface);
        g_backPitch = desc.lPitch;
        g_backSurfaceLockState = 1;
    }

    uint8_t color = g_4e2db8;
    uint32_t count = (uint32_t)x2 - (uint32_t)x1 + 1;
    uint32_t offset = (uint32_t)g_backPitch * (uint32_t)y + (uint32_t)x1;
    uint8_t *dst = (uint8_t *)((uintptr_t)g_backPixels + offset);
    while (count != 0) {
        *dst++ = color;
        --count;
    }

    return (uint32_t)color * 0x01010101u;
}

/* 0x405980 */
uint32_t AM_FASTCALL Gfx_DrawBackSurfaceRectOutline_405980(int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    AM_TRACE(0x405980);

    DDSURFACEDESC desc;
    uint8_t *top;
    uint8_t *bottom;
    int32_t width;
    int32_t tmp;

    if (x1 > x2) {
        tmp = x1;
        x1 = x2;
        x2 = tmp;
    }
    if (y1 > y2) {
        tmp = y1;
        y1 = y2;
        y2 = tmp;
    }
    if (x1 < (int32_t)g_4abac0)
        x1 = (int32_t)g_4abac0;
    if (x2 >= (int32_t)g_4abac8)
        x2 = (int32_t)g_4abac8 - 1;
    if (y1 < (int32_t)g_4abac4)
        y1 = (int32_t)g_4abac4;
    if (y2 >= (int32_t)g_4abacc)
        y2 = (int32_t)g_4abacc - 1;

    if (g_backSurfaceLockState == 2) {
        HRESULT hr;

        desc.dwSize = sizeof(desc);
        hr = IDirectDrawSurface_Lock(g_backSurface, NULL, &desc, DDLOCK_WAIT, NULL);
        if (hr != 0)
            return (uint32_t)hr;
        g_backPixels = (uint8_t *)desc.lpSurface;
        g_backPitch = desc.lPitch;
        g_backSurfaceLockState = 1;
    }

    top = g_backPixels + g_backPitch * y1 + x1;
    bottom = g_backPixels + g_backPitch * y2 + x1;
    width = x2 - x1 + 1;

    memset(top, g_4e2db8, (uint32_t)width);
    memset(bottom, g_4e2db8, (uint32_t)width);

    while (top <= bottom) {
        top[0] = g_4e2db8;
        top[width] = g_4e2db8;
        top += g_backPitch;
    }
    return (uint32_t)bottom;
}

/* 0x405af0 */
uint32_t AM_FASTCALL Gfx_DrawLineGdi(struct Point16 *from, struct Point16 *to, unsigned long color, int32_t clip)
{
    AM_TRACE(0x405af0);
    struct Point16 p_from, p_to;
    HDC hdc;
    HRESULT hr;
    HGDIOBJ stock, old_stock, old_pen;
    HPEN pen;

    p_from = *from;
    p_to = *to;
    if (clip != 0) {
        Pts_SubtractGlobalOffset4e2de8_FromTwo(&p_from, &p_to);
    }

    hr = IDirectDrawSurface_GetDC(g_backSurface, &hdc);
    if (hr != DD_OK) {
        return (uint32_t)hr;
    }

    stock = imp_GetStockObject(5);
    if (stock != NULL) {
        pen = imp_CreatePen(PS_SOLID, 0, color);
        if (pen != NULL) {
            old_stock = imp_SelectObject(hdc, stock);
            old_pen = imp_SelectObject(hdc, pen);

            imp_MoveToEx(hdc, p_from.x, p_from.y, NULL);
            imp_LineTo(hdc, p_to.x, p_to.y);
            imp_SetPixel(hdc, p_to.x, p_to.y, color);

            imp_SelectObject(hdc, old_pen);
            imp_SelectObject(hdc, old_stock);
            imp_DeleteObject(pen);
        }
    }

    return (uint32_t)IDirectDrawSurface_ReleaseDC(g_backSurface, hdc);
}

struct Fn405c10Point {
    int16_t x;
    int16_t y;
};

/* 0x405c10 */
uint32_t AM_FASTCALL Gdi_DrawLineWithPen(void *arg_1, void *arg_2, void *arg_3, uint32_t arg_4, int32_t arg_5)
{
    struct Fn405c10Point start = *(const struct Fn405c10Point *)arg_2;
    struct Fn405c10Point end = *(const struct Fn405c10Point *)arg_3;
    HGDIOBJ stock;
    HPEN pen;
    HGDIOBJ old_stock;
    HGDIOBJ old_pen;

    AM_TRACE(0x405c10);

    if (arg_5 != 0) {
        Pts_SubtractGlobalOffset4e2de8_FromTwo(&start, &end);
    }

    stock = imp_GetStockObject(5);
    if (stock == NULL) {
        return 0;
    }

    pen = imp_CreatePen(0, 0, (COLORREF)arg_4);
    if (pen == NULL) {
        return 0;
    }

    old_stock = imp_SelectObject((HDC)arg_1, stock);
    old_pen = imp_SelectObject((HDC)arg_1, pen);
    imp_MoveToEx((HDC)arg_1, start.x, start.y, NULL);
    imp_LineTo((HDC)arg_1, end.x, end.y);
    imp_SetPixel((HDC)arg_1, end.x, end.y, (COLORREF)arg_4);
    imp_SelectObject((HDC)arg_1, old_pen);
    imp_SelectObject((HDC)arg_1, old_stock);
    return (uint32_t)imp_DeleteObject(pen);
}

/* 0x405cf0 */
uint32_t AM_FASTCALL Gfx_PutPixel(const struct tagPOINTS *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x405cf0);
    DDSURFACEDESC desc;
    POINTS pt;
    uint8_t index;

    index = (uint8_t)imp_GetNearestPaletteIndex(g_4e2db0_hpalette, arg_2);
    pt = *arg_1;
    desc.dwSize = sizeof(DDSURFACEDESC);
    IDirectDrawSurface_Lock(g_backSurface, NULL, &desc, DDLOCK_WAIT, NULL);
    g_backPitch = desc.lPitch;
    g_backPixels = (uint8_t *)desc.lpSurface;
    g_backPixels[(int32_t)g_backPitch * pt.y + pt.x] = index;
    return IDirectDrawSurface_Unlock(g_backSurface, g_backPixels);
}

/* 0x405d70 */
uint32_t AM_FASTCALL Gfx_PutPixelClipped(const struct tagPOINTS *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x405d70);
    uint8_t index = (uint8_t)imp_GetNearestPaletteIndex(g_4e2db0_hpalette, arg_2);
    POINTS point = *arg_1;

    ((struct ObjUntyped *)(&point))->Point_SubtractGlobalOrigin4e2de8();
    if (Rect_ContainsPoint16(g_4e2e00_rect, &point) == 0)
        return 0;

    if (g_surfaceLocked == 0) {
        DDSURFACEDESC desc;

        desc.dwSize = sizeof(DDSURFACEDESC);
        IDirectDrawSurface_Lock(g_backSurface, NULL, &desc, DDLOCK_WAIT, NULL);
        g_backPixels = (uint8_t *)desc.lpSurface;
        g_backPitch = desc.lPitch;
        if (g_4e2dc4 != 0)
            g_surfaceLocked = 1;
    }

    g_backPixels[(int32_t)g_backPitch * point.y + point.x] = index;

    if (g_4e2dc4 == 0)
        return IDirectDrawSurface_Unlock(g_backSurface, g_backPixels);
    return g_4e2dc4;
}

/* 0x405e40 */
uint32_t AM_FASTCALL Gdi_DrawLineOnPrimarySurfaceDC(const struct tagPOINTS *a, const struct tagPOINTS *b, unsigned long color, int32_t convert)
{
    AM_TRACE(0x405e40);
    POINTS from = *a;
    POINTS to = *b;
    HDC hdc;
    HRESULT result;

    if (convert != 0)
        Pts_SubtractGlobalOffset4e2de8_FromTwo(&from, &to);

    from.x += (SHORT)g_4e2dd8_rect->left;
    to.x += (SHORT)g_4e2dd8_rect->left;
    from.y += (SHORT)g_4e2dd8_rect->top;
    to.y += (SHORT)g_4e2dd8_rect->top;

    result = IDirectDrawSurface_GetDC(g_primarySurface, &hdc);
    if (result != 0)
        return result;

    HGDIOBJ brush = imp_GetStockObject(NULL_BRUSH);
    if (brush != NULL) {
        HPEN pen = imp_CreatePen(PS_SOLID, 0, color);
        if (pen != NULL) {
            HGDIOBJ oldBrush = imp_SelectObject(hdc, brush);
            HGDIOBJ oldPen = imp_SelectObject(hdc, pen);
            imp_MoveToEx(hdc, from.x, from.y, NULL);
            imp_LineTo(hdc, to.x, to.y);
            imp_SetPixel(hdc, to.x, to.y, color);
            imp_SelectObject(hdc, oldPen);
            imp_SelectObject(hdc, oldBrush);
            imp_DeleteObject(pen);
        }
    }
    return IDirectDrawSurface_ReleaseDC(g_primarySurface, hdc);
}

/* 0x405f80 */
uint32_t AM_FASTCALL Gfx_PutPixelClippedSurface4e2e48(const struct tagPOINTS *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x405f80);

    uint8_t index = (uint8_t)imp_GetNearestPaletteIndex(g_4e2db0_hpalette, arg_2);
    POINTS point = *arg_1;

    ((struct ObjUntyped *)(&point))->Point_SubtractGlobalOrigin4e2de8();
    if (Rect_ContainsPoint16(g_4e2e00_rect, &point) == 0)
        return 0;

    DDSURFACEDESC desc = {0};
    desc.dwSize = sizeof(desc);
    IDirectDrawSurface_GetSurfaceDesc(g_primarySurface, &desc);

    uint32_t hr = IDirectDrawSurface_Lock(
        g_primarySurface, g_4e2dd8_rect, &desc, DDLOCK_WAIT, NULL);
    if (hr != DD_OK)
        return hr;

    int32_t offset = (int32_t)desc.lPitch * (int16_t)point.y + (int16_t)point.x;
    ((uint8_t *)desc.lpSurface)[offset] = index;
    return IDirectDrawSurface_Unlock(g_primarySurface, desc.lpSurface);
}

struct Fn406030Point {
    uint16_t x;
    uint16_t y;
};

/* 0x406030 */
uint32_t AM_FASTCALL Display_SetPixelViaSurfaceDC(uint32_t *arg_1, uint32_t arg_2)
{
    struct Fn406030Point point;
    HDC hdc;
    HGDIOBJ brush;
    HGDIOBJ old_brush;
    uint32_t hr;

    AM_TRACE(0x406030);
    point = *(const struct Fn406030Point *)arg_1;
    ((struct ObjUntyped *)(&point))->Point_SubtractGlobalOrigin4e2de8();
    point.x += (uint16_t)g_4e2dd8_rect->left;
    point.y += (uint16_t)g_4e2dd8_rect->top;

    hr = (uint32_t)IDirectDrawSurface_GetDC(g_primarySurface, &hdc);
    if (hr == 0) {
        brush = imp_GetStockObject(5);
        if (brush != NULL) {
            old_brush = imp_SelectObject(hdc, brush);
            imp_SetPixel(hdc, (int16_t)point.x, (int16_t)point.y,
                         (COLORREF)arg_2);
            imp_SelectObject(hdc, old_brush);
        }
    }
    return (uint32_t)IDirectDrawSurface_ReleaseDC(g_primarySurface, hdc);
}

/* 0x4060d0 */
uint32_t AM_FASTCALL Surface_FillColor_4060d0(struct IDirectDrawSurface *surface, struct tagRECT *rect, uint32_t color)
{
    DDBLTFX fx;

    AM_TRACE(0x4060d0);
    fx.dwFillColor = Pal_NearestIndex_405610(surface, color);
    fx.dwSize = sizeof(fx);
    return (uint32_t)IDirectDrawSurface_Blt(surface, rect, NULL, NULL,
                                            DDBLT_COLORFILL | DDBLT_WAIT, &fx);
}

/* 0x406110 */
uint32_t fn_406110(void)
{
    AM_TRACE(0x406110);
    return g_4e2dbc;
}

/* 0x406120 */
uint32_t fn_406120(void)
{
    AM_TRACE(0x406120);
    g_4e2dbc = 0;
    return 0;
}

/* 0x406130 */
int32_t AM_FASTCALL Bitmap_CopyDib8(uint8_t *dst, int32_t dst_pitch, const uint8_t *src, int32_t width, int32_t height, const uint8_t *table)
{
    AM_TRACE(0x406130);
    int32_t stride = (width + 3) & ~3;
    uint32_t row, step;
    if (height > 0) {
        row = (uint32_t)src + (uint32_t)((height - 1) * stride);
        step = (uint32_t)-stride;
    } else {
        row = (uint32_t)src;
        height = -height;
        step = (uint32_t)stride;
    }
    for (int32_t n = height; n > 0; n--) {
        const uint8_t *s = (const uint8_t *)row;
        if (table) {
            for (int32_t i = 0; i < width; i++)
                dst[i] = table[s[i]];
        } else {
            for (int32_t i = 0; i < width; i++)
                dst[i] = s[i];
        }
        dst += dst_pitch;
        row += step;
    }
    return height * dst_pitch;
}

/* 0x4061f0 */
uint32_t AM_FASTCALL DirectDraw_ShowError(const char *text, int32_t code)
{
    AM_TRACE(0x4061f0);
    ShowError(s_4abb10, text, (const char *)((struct ObjUntyped *)(code))->DirectDraw_ErrorString());
    return 0;
}

/* 0x406210 */
uint32_t AM_FASTCALL Surface_ColorFillBlt(struct IDirectDrawSurface *surface, uint32_t color)
{
    DDBLTFX fx;
    HRESULT hr;

    AM_TRACE(0x406210);

    fx.dwFillColor = Pal_NearestIndex_405610(surface, color);
    fx.dwSize = sizeof(fx);
    hr = IDirectDrawSurface_Blt(surface, NULL, NULL, NULL,
                                DDBLT_COLORFILL | DDBLT_WAIT, &fx);
    return hr == DD_OK;
}

/* 0x406250 */
uint32_t DDraw_ClearBuffers(void)
{
    uint32_t hr;

    AM_TRACE(0x406250);

    if (DDraw_ColorFillBack() == 0) {
        return 0;
    }
    if (g_obj_4b41e4->fullscreen == 0) {
        return DDraw_ColorFillPrimary();
    }
    hr = IDirectDrawSurface_Flip(g_primarySurface, NULL, DDFLIP_WAIT);
    if (hr != 0) {
        return 0;
    }
    return DDraw_ColorFillBack();
}

/* 0x406290 */
int32_t DDraw_ColorFillPrimary(void)
{
    AM_TRACE(0x406290);
    DDBLTFX fx;
    fx.dwSize = sizeof fx;
    fx.dwFillColor = 0;
    return IDirectDrawSurface_Blt(g_primarySurface, g_4e2dd8_rect, NULL, NULL,
                                  DDBLT_COLORFILL | DDBLT_WAIT, &fx) == DD_OK;
}

/* 0x4062d0 */
uint32_t DDraw_ColorFillBack(void)
{
    DDBLTFX fx;
    IDirectDrawSurface *surface;
    HRESULT hr;

    AM_TRACE(0x4062d0);

    fx.dwSize = 0x64;
    fx.dwFillColor = 0;
    surface = g_backSurface;
    hr = IDirectDrawSurface_Blt(surface, NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);
    return hr == DD_OK;
}

/* 0x406310 */
uint8_t DDraw_BltBackToPrimary(void)
{
    AM_TRACE(0x406310);
    DDBLTFX effects;

    effects.dwSize = sizeof(effects);
    return IDirectDrawSurface_Blt(g_primarySurface, g_4e2dd8_rect,
                                  g_backSurface, g_4e2e18_rect,
                                  DDBLT_WAIT, &effects) == DD_OK;
}

/* 0x406350 */
uint32_t AM_FASTCALL DDraw_FillBackSurfaceRect(uint32_t arg_1, uint32_t arg_2)
{
    DDBLTFX fx;
    uint32_t nearest;

    AM_TRACE(0x406350);
    nearest = Pal_NearestIndex_405610(g_backSurface, arg_2);
    fx.dwSize = 0x64;
    return (uint32_t)IDirectDrawSurface_Blt(g_backSurface, (LPRECT)arg_1,
                                             NULL, NULL,
                                             DDBLT_COLORFILL | DDBLT_WAIT, &fx);
}

/* 0x406390 */
void AM_FASTCALL DDraw_BltColorFill(const struct tagRECT *rect, uint32_t edx)
{
    AM_TRACE(0x406390);
    DDBLTFX fx;
    fx.dwFillColor = Pal_NearestIndex_405610(g_primarySurface, edx);
    RECT r;
    r.left = g_4e2dd8_rect->left + rect->left;
    r.top = g_4e2dd8_rect->top + rect->top;
    r.right = rect->right + g_4e2dd8_rect->left;
    r.bottom = rect->bottom + g_4e2dd8_rect->top;
    fx.dwSize = sizeof fx;
    IDirectDrawSurface_Blt(g_primarySurface, &r, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx);
}

/* 0x406410 */
uint32_t ObjUntyped::DDraw_ColorFillRect_406410(void)
{
    const struct tagRECT * rect = (const struct tagRECT *)this;
    DDBLTFX fx;
    RECT dst;

    AM_TRACE(0x406410);

    fx.dwFillColor = Pal_NearestIndex_405610(g_primarySurface, 0);
    fx.dwSize = sizeof(fx);
    dst.left = g_4e2dd8_rect->left + rect->left;
    dst.top = g_4e2dd8_rect->top + rect->top;
    dst.right = rect->right + g_4e2dd8_rect->left;
    dst.bottom = rect->bottom + g_4e2dd8_rect->top;
    return (uint32_t)IDirectDrawSurface_Blt(g_primarySurface, &dst, NULL, NULL,
                                            DDBLT_COLORFILL | DDBLT_WAIT, &fx);
}

/* 0x406490 */
uint32_t AM_FASTCALL DDraw_CreateOffscreenSurface(uint32_t width, uint32_t height, uint8_t flags, uint32_t colorkey)
{
    AM_TRACE(0x406490);

    DDSURFACEDESC desc = {0};
    IDirectDrawSurface *surface = NULL;
    DDCOLORKEY key;
    HRESULT hr;

    desc.dwSize = 0x6c;
    desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
    desc.dwHeight = height;
    desc.dwWidth = width;
    desc.ddsCaps.dwCaps = (flags & 0x40) ? (DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY)
                                         : DDSCAPS_OFFSCREENPLAIN;

    hr = IDirectDraw2_CreateSurface(g_4e2e44_ddraw2, &desc, &surface, NULL);
    if (hr != DD_OK) {
        DirectDraw_ShowError(s_4abb18, hr);
        return 0;
    }

    key.dwColorSpaceLowValue = colorkey;
    key.dwColorSpaceHighValue = colorkey;
    IDirectDrawSurface_SetColorKey(surface, DDCKEY_SRCBLT, &key);
    return (uint32_t)(uintptr_t)surface;
}

/* 0x406540 */
int32_t AM_FASTCALL DDraw_CreateColorKeyedSurface(uint32_t width, uint32_t height, uint32_t flags, uint32_t color)
{
    AM_TRACE(0x406540);

    DDSURFACEDESC desc = {0};
    IDirectDrawSurface *surface;

    desc.dwSize = sizeof(desc);
    HRESULT result = IDirectDrawSurface_GetSurfaceDesc(g_primarySurface, &desc);
    if (result != 0) {
        DirectDraw_ShowError(s_4abb18, result);
        return 0;
    }

    desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    desc.ddsCaps.dwCaps = ((uint8_t)flags & 0x40) ? 0x840 : 0x40;
    desc.dwHeight = height;
    desc.dwWidth = width;
    result = IDirectDraw2_CreateSurface(g_4e2e44_ddraw2, &desc, &surface, NULL);
    if (result != 0) {
        DirectDraw_ShowError(s_4abb18, result);
        return 0;
    }

    DDCOLORKEY key = {color, color};
    IDirectDrawSurface_SetColorKey(surface, DDCKEY_SRCBLT, &key);
    return (int32_t)(intptr_t)surface;
}

/* 0x406620 */
struct HDC__ * Surface4e2e4c_GetDCReturnSelfOrNull_406620(void)
{
    AM_TRACE(0x406620);
    HDC hdc;
    if (IDirectDrawSurface_GetDC(g_backSurface, &hdc) != DD_OK)
        return NULL;
    return (struct HDC__ *)(hdc);
}

/* 0x406640 */
long ObjUntyped::DDraw_ReleaseBackSurfaceDC_406640(void)
{
    struct HDC__ * hdc = (struct HDC__ *)this;
    AM_TRACE(0x406640);
    return IDirectDrawSurface_ReleaseDC(g_backSurface, hdc);
}

/* 0x406650 */
int32_t DDraw_LockBackSurface(void)
{
    AM_TRACE(0x406650);
    DDSURFACEDESC desc;
    desc.dwSize = sizeof desc;
    if (IDirectDrawSurface_Lock(g_backSurface, NULL, &desc, DDLOCK_WAIT, NULL) != DD_OK)
        return 0;
    g_backPixels = (uint8_t *)desc.lpSurface;
    g_backPitch = desc.lPitch;
    return 1;
}

/* 0x4066a0 */
long DDraw_UnlockBackBuffer(void)
{
    IDirectDrawSurface *surface;

    AM_TRACE(0x4066a0);

    surface = g_backSurface;
    return IDirectDrawSurface_Unlock(surface, g_backPixels);
}

/* 0x4066c0 */
uint32_t AM_FASTCALL DDraw_RemapBackBufferRect_4066c0(uint32_t x, uint32_t y, const uint8_t *shape, struct ObjE4 *obj, uint32_t param5)
{
    AM_TRACE(0x4066c0);
    uint32_t result;
    uint32_t local_buf[4];

    result = DDraw_LockBackSurface();
    if (result == 0) {
        goto	end;
    }

    g_4e2440_table = (const unsigned char *)(param5);
    local_buf[0] = obj->flags_linked_0x2;
    local_buf[1] = (unsigned int)(obj->current_image);
    local_buf[2] = obj->field_0x008;
    local_buf[3] = obj->field_0x00c;
    RemapBackBufferPixels(x, y, shape, local_buf[0], local_buf[1], local_buf[2], local_buf[3]);
    DDraw_UnlockBackBuffer();
    g_4e2440_table = g_4e221c_table;
    result = (unsigned int)(g_4e221c_table);

end:
    return result;
}

/* 0x406720 */
int32_t AM_FASTCALL Bitmap_ConvertDib(struct BitmapInfo256 *dib, int32_t src, struct DibImage *rec, void *table)
{
  uint8_t pal[256];
  uint32_t flags;
  int32_t result = 0;
  AM_TRACE(0x406720);

  flags = rec->flags;
  rec->width = dib->header.biWidth;
  rec->height = dib->header.biHeight;
  rec->x_pels_per_meter = dib->header.biXPelsPerMeter;
  rec->y_pels_per_meter = dib->header.biYPelsPerMeter;

  if (table == NULL) {
    int32_t i = 0;
    HDC dc;
    if ((flags & 0x80u) != 0) {
      for (i = 0; i < 16; i++) {
        pal[i] = (uint8_t)i;
      }
    }
    dc = imp_GetDC(NULL);
    for (; i < 256; i++) {
      const RGBQUAD *c = &dib->palette[i];
      COLORREF col = ((uint32_t)c->rgbBlue << 16) | ((uint32_t)c->rgbGreen << 8) | c->rgbRed;
      pal[i] = (uint8_t)imp_GetNearestPaletteIndex(g_4e2db0_hpalette, col);
    }
    imp_ReleaseDC(NULL, dc);
    table = pal;
  }

  if ((rec->flags & 0x8000u) != 0) {
    uint32_t size = dib->header.biSizeImage;
    void *buf = (void *)lib_malloc(size);
    if (buf == NULL) {
      return 0;
    }
    rec->colour_key_index = 0;
    if ((rec->flags & 0x10u) != 0) {
      result = (int32_t)Rows_CopyRunsWithLookup_4049e0((unsigned char *)(buf), (const unsigned char *)((void *)(uintptr_t)src), rec->height, (const unsigned char *)(table), size);
      if (result == 0) {
        lib_free(buf);
        return result;
      }
      rec->surface = buf;
      rec->flags |= 0x10u;
      g_4e2dbc += (uint32_t)result;
      return result;
    }
    if ((rec->flags & 0x8u) != 0) {
      result = (int32_t)Rows_CopyRunsWithLookup_4049e0((unsigned char *)(buf), (const unsigned char *)((void *)(uintptr_t)src), rec->height, (const unsigned char *)(table), size);
      if (result == 0) {
        return result;
      }
      rec->surface = buf;
      rec->flags |= 0x8u;
      g_4e2dbc += (uint32_t)result;
      return result;
    }
    result = RunRows_Copy((char *)(buf), (char *)((void *)(uintptr_t)src), rec->height, (uint32_t)(uintptr_t)table, size);
    if (result == 0) {
      lib_free(buf);
      return result;
    }
    rec->surface = buf;
    rec->flags |= 0x2u;
    g_4e2dbc += (uint32_t)(rec->height * rec->width);
    return result;
  }

  if ((rec->flags & 0x100u) != 0) {
    rec->flags &= ~0x100u;
    rec->colour_key_index = 0;
    if (rec->width * rec->height < 60000) {
      result = (int32_t)Bitmap_EncodeRowRuns_Offsets16_original(
          (const uint8_t *)(uintptr_t)src, rec, rec->width, rec->height, 0, (const uint8_t *)table);
      rec->flags |= 0x8u;
    } else {
      result = (int32_t)Bitmap_EncodeRowRuns_Offsets32_original(
          (const uint8_t *)(uintptr_t)src, (uint8_t **)&rec->surface, rec->width, rec->height, 0, (const uint8_t *)table);
      rec->flags |= 0x4u;
    }
    g_4e2dbc += (uint32_t)result;
    return result;
  }

  if ((rec->flags & 0x400u) != 0) {
    rec->flags &= ~0x100u;
    rec->colour_key_index = 0;
    result = (int32_t)Bitmap_EncodeRowRuns_Offsets16_original(
        (const uint8_t *)(uintptr_t)src, rec, rec->width, rec->height, 0, (const uint8_t *)table);
    rec->flags |= 0x10u;
    return result;
  }

  if ((rec->flags & 0x2u) != 0) {
    uint32_t size = (uint32_t)(rec->height * rec->width) << 1;
    void *buf = (void *)lib_malloc(size);
    if (buf == NULL) {
      return 0;
    }
    if ((rec->flags & 0x100u) != 0) {
      rec->colour_key_index = 0xff;
    } else {
      const uint8_t *pix = (const uint8_t *)(uintptr_t)src;
      int32_t stride = (rec->width + 3) & ~3;
      rec->colour_key_index = pix[stride * (rec->height - 1)];
    }
    result = Bitmap_EncodeSkipLiteralRuns(buf, (void *)(uintptr_t)src, rec->width, rec->height, rec->colour_key_index,
                       (uint32_t)(uintptr_t)table, size);
    if (result == 0) {
      lib_free(buf);
      return result;
    }
    rec->surface = (void *)lib_realloc(buf, (uint32_t)result);
    g_4e2dbc += size >> 1;
    return result;
  }

  {
    DDSURFACEDESC desc;
    DDSCAPS caps;
    DWORD total, avail;
    LPDIRECTDRAWSURFACE surf;

    desc.dwSize = 0x6c;
    desc.dwFlags = 7;
    desc.dwHeight = rec->height;
    desc.dwWidth = rec->width;
    desc.ddsCaps.dwCaps = 0x40;
    caps.dwCaps = 0x40;
    if ((rec->flags & 0x40u) == 0) {
      if (g_4e2e44_ddraw2 == NULL) {
        rec->flags |= 0x40u;
      } else {
        IDirectDraw2_GetAvailableVidMem(g_4e2e44_ddraw2, &caps, &total, &avail);
        if (avail < (uint32_t)(rec->width * rec->height)) {
          rec->flags |= 0x40u;
        }
      }
    }
    if ((rec->flags & 0x40u) != 0) {
      desc.ddsCaps.dwCaps |= 0x800;
    }
    if (IDirectDraw_CreateSurface(g_4e2e40_ddraw, &desc, &surf, NULL) != 0) {
      if ((rec->flags & 0x40u) != 0) {
        return 0;
      }
      rec->flags |= 0x40u;
      desc.ddsCaps.dwCaps |= 0x800;
      if (IDirectDraw_CreateSurface(g_4e2e40_ddraw, &desc, &surf, NULL) != 0) {
        return 0;
      }
    }
    IDirectDrawSurface_Restore(surf);
    if (IDirectDrawSurface_Lock(surf, NULL, &desc, 1, NULL) != 0) {
      IDirectDrawSurface_Release(surf);
      return 0;
    }
    result = Bitmap_CopyDib8((uint8_t *)desc.lpSurface, (int32_t)desc.lPitch, (const uint8_t *)(uintptr_t)src,
                             rec->width, rec->height, (const uint8_t *)table);
    if (result == 0) {
      IDirectDrawSurface_Release(surf);
      return result;
    }
    IDirectDrawSurface_Unlock(surf, desc.lpSurface);
    rec->surface = surf;
    rec->colour_key_index = Pal_NearestIndex_405610(surf, (uint32_t)-1);
    Surface_SetSrcColorKey_4056f0(surf, rec->colour_key_index);
    g_4e2dbc += (uint32_t)result;
    return result;
  }
}

/* 0x406c50 */
uint32_t AM_FASTCALL RunRows_Blit(void *arg_1, int32_t arg_2, void *arg_3, int32_t arg_4)
{
    AM_TRACE(0x406c50);
    uint8_t *src = (uint8_t *)arg_3;
    uint8_t *row = (uint8_t *)arg_1;
    uint8_t *dst = row;
    uint8_t *end = row + arg_4 * arg_2;

    do {
        do {
            dst += *src++;
            uint8_t length = *src++;
            uint32_t dword_bytes = (uint32_t)(length >> 2) * 4;
            memcpy(dst, src, dword_bytes);
            dst += dword_bytes;
            uint32_t byte_count = length & 3;
            memcpy(dst, src + dword_bytes, byte_count);
            dst += byte_count;
            src += dword_bytes + byte_count;
        } while (*src != 0xff);

        ++src;
        row += arg_2;
        dst = row;
    } while (row != end);

    return 1;
}

/* 0x406cb0 */
uint32_t AM_FASTCALL Image_BlitTransparentRunRowsClipped_406cb0(char *arg_1, int32_t arg_2, char *arg_3, void *arg_4)
{
    AM_TRACE(0x406cb0);
    int32_t *ecx_ptr = (int32_t *)arg_2;
    int32_t edx_val = (int32_t)arg_3;
    int32_t i_v8 = ecx_ptr[3];
    int32_t i_v3 = ecx_ptr[1];
    int32_t i_v6 = ecx_ptr[2] - i_v8;
    int32_t i_v4 = ecx_ptr[0];
    int32_t i_v7 = 0;
    char *pc_v5 = arg_1;
    char *loc_c = arg_1;
    char *reg_in_edx = (char *)edx_val;

    while (i_v8 > 0) {
        char c_v2 = pc_v5[1];
        int32_t skip = (int32_t)(uint8_t)c_v2 + 2;
        pc_v5 += skip;
        if (pc_v5[-1] == -1) {
            pc_v5++;
            i_v8--;
        }
    }

    while (1) {
        do {
            char c_v2 = *pc_v5;
            char *pc_v1 = pc_v5 + 1;
            pc_v5 += 2;
            uint8_t u_v10 = (uint8_t)(c_v2 - 1);
            if (c_v2 != 0) {
                int32_t iVar8_inner = u_v10 + 1;
                do {
                    if (i_v3 <= i_v7 && i_v7 <= i_v4 - 1) {
                        reg_in_edx++;
                    }
                    i_v7++;
                    iVar8_inner--;
                } while (iVar8_inner != 0);
            }

            char c_v1 = *pc_v1;
            uint8_t u_v11 = (uint8_t)(c_v1 - 1);
            if (c_v1 != 0) {
                int32_t iVar8_inner = u_v11 + 1;
                do {
                    if (i_v3 <= i_v7 && i_v7 <= i_v4 - 1) {
                        *reg_in_edx = *pc_v5;
                        reg_in_edx++;
                    }
                    pc_v5++;
                    i_v7++;
                    iVar8_inner--;
                } while (iVar8_inner != 0);
            }
        } while (*pc_v5 != -1);

        reg_in_edx = loc_c + edx_val;
        pc_v5++;
        if (reg_in_edx == loc_c + i_v6 * edx_val) break;
        i_v7 = 0;
        loc_c = reg_in_edx;
    }

    return 1;
}

/* 0x406dc0 */
uint32_t AM_FASTCALL RunRows_BlitWithLookup(uint8_t *dest, int32_t stride, const uint8_t *src, int32_t rows, const uint8_t *table)
{
    uint8_t *row;
    uint8_t *out;
    int32_t r;

    AM_TRACE(0x406dc0);

    row = dest;
    out = dest;
    r = 0;
    for (;;) {
        uint8_t len = *src++;
        uint8_t rep = *src++;

        out += len;
        if (rep != 0) {
            uint8_t n = rep;

            do {
                uint8_t idx = *src++;

                *out++ = table[idx];
                n--;
            } while (n != 0);
        }
        if (*src != 0xff) {
            continue;
        }
        src++;
        r++;
        if (r == rows) {
            break;
        }
        row += stride;
        out = row;
    }

    return 1;
}

/* 0x406e40 */
uint32_t AM_FASTCALL WriteTable_406e40(uint8_t *dest, int32_t pitch, const uint8_t *src, struct tagRECT *clip, const uint8_t *table)
{
    AM_TRACE(0x406e40);
    int32_t lower = clip->left;
    int32_t upper = clip->right - 1;
    int32_t rows_to_skip = clip->top;
    uint8_t *dst_limit = dest + (clip->bottom - clip->top) * pitch;
    uint8_t *row_base = dest;
    uint8_t *dst = dest;
    const uint8_t *p = src;
    int32_t idx = 0;
    uint32_t n;

    while (rows_to_skip > 0) {
        p += 2 + p[1];
        if (*p == 0xff) {
            p++;
            rows_to_skip--;
        }
    }

    for (;;) {
        uint8_t b = p[0];
        uint8_t c = p[1];
        p += 2;

        for (n = b; n != 0; n--) {
            if (idx >= lower && idx <= upper) {
                dst++;
            }
            idx++;
        }

        for (n = c; n != 0; n--) {
            if (idx >= lower && idx <= upper) {
                *dst++ = table[*p];
            }
            p++;
            idx++;
        }

        if (*p != 0xff) {
            continue;
        }
        p++;
        row_base += pitch;
        dst = row_base;
        idx = 0;
        if (row_base == dst_limit) {
            break;
        }
    }

    return 1;
}

/* 0x406f50 */
uint32_t AM_FASTCALL Pixels_CopyRectThroughLookup(void *arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4, void *arg_5, int32_t arg_6, int32_t arg_7)
{
    AM_TRACE(0x406f50);

    RECT *rect = (RECT *)arg_5;
    int32_t col_count = rect->right - rect->left;
    int32_t row_count = rect->bottom - rect->top;
    uint8_t *src = (uint8_t *)(uintptr_t)(arg_3 + rect->top * arg_4 + rect->left);
    uint8_t *dst = (uint8_t *)arg_1;
    int32_t dst_row_delta = arg_2 - col_count;
    int32_t src_row_delta = arg_4 - col_count;
    uint8_t *lookup = (uint8_t *)(uintptr_t)arg_7;

    if (arg_6 == -1) {
        while (row_count > 0) {
            int32_t count = col_count;
            while (count > 0) {
                *dst++ = lookup[*src++];
                --count;
            }
            dst += dst_row_delta;
            src += src_row_delta;
            --row_count;
        }
    } else {
        uint8_t transparent = (uint8_t)arg_6;
        while (row_count > 0) {
            int32_t count = col_count;
            while (count > 0) {
                uint8_t pixel = *src++;
                if (pixel != transparent)
                    *dst = lookup[pixel];
                ++dst;
                --count;
            }
            dst += dst_row_delta;
            src += src_row_delta;
            --row_count;
        }
    }

    return 1;
}

/* 0x407010 */
int32_t AM_FASTCALL Gfx_SaveBitmapToFile(uint32_t filename, struct IDirectDrawSurface *surface)
{
    AM_TRACE(0x407010);
    const IDirectDrawSurfaceVtbl *vtable = surface->lpVtbl;
    DDSURFACEDESC desc;
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    vtable->GetSurfaceDesc(surface, &desc);

    struct {
        BITMAPINFOHEADER header;
        RGBQUAD colors[256];
    } dib;
    uint16_t bit_count = (uint16_t)desc.ddpfPixelFormat.dwRGBBitCount;
    uint32_t image_size = (uint32_t)(bit_count >> 3) * desc.dwWidth * desc.dwHeight;
#ifdef _MSC_VER
    BITMAPINFOHEADER header = {
        sizeof(dib.header),
        (LONG)desc.dwWidth,
        (LONG)desc.dwHeight,
        1,
        bit_count,
        BI_RGB,
        image_size,
        0,
        0,
        256,
        256,
    };
    dib.header = header;
#else
    dib.header = (BITMAPINFOHEADER){
        .biSize = sizeof(dib.header),
        .biWidth = (LONG)desc.dwWidth,
        .biHeight = (LONG)desc.dwHeight,
        .biPlanes = 1,
        .biBitCount = bit_count,
        .biSizeImage = image_size,
        .biClrUsed = 256,
        .biClrImportant = 256,
    };
#endif

    const PALETTEENTRY *palette = (const PALETTEENTRY *)a_4ab2b4;
    for (unsigned int i = 0; i < 256; ++i) {
#ifdef _MSC_VER
        RGBQUAD color = {
            palette[i].peBlue,
            palette[i].peGreen,
            palette[i].peRed,
            0,
        };
        dib.colors[i] = color;
#else
        dib.colors[i] = (RGBQUAD){
            .rgbBlue = palette[i].peBlue,
            .rgbGreen = palette[i].peGreen,
            .rgbRed = palette[i].peRed,
        };
#endif
    }

    HDC mem_dc = imp_CreateCompatibleDC(NULL);
    if (mem_dc == NULL)
        return 0;

    void *bits;
    HBITMAP bitmap = imp_CreateDIBSection(mem_dc, (const BITMAPINFO *)&dib,
                                         DIB_RGB_COLORS, &bits, NULL, 0);
    if (bitmap != NULL) {
        imp_SelectObject(mem_dc, bitmap);
        HDC surface_dc;
        if (vtable->GetDC(surface, &surface_dc) == DD_OK) {
            int width = (int)desc.dwWidth;
            int height = (int)desc.dwHeight;
            imp_StretchBlt(mem_dc, 0, 0, width, height, surface_dc,
                           0, 0, width, height, SRCCOPY);
            vtable->ReleaseDC(surface, surface_dc);
        }
    }
    imp_DeleteDC(mem_dc);
    if (bitmap == NULL)
        return 0;

    BITMAPFILEHEADER file_header;
    file_header.bfType = 0x4d42;
    file_header.bfSize = image_size + sizeof(file_header) + sizeof(dib);
    file_header.bfOffBits = sizeof(file_header) + sizeof(dib);
    uint32_t file = lib_fopen(filename, (uint32_t)(uintptr_t)a_4abb30);
    if (file != 0) {
        lib_fwrite((uint32_t)(uintptr_t)&file_header, 1, sizeof(file_header), file);
        lib_fwrite((uint32_t)(uintptr_t)&dib, 1, sizeof(dib), file);
        lib_fwrite((uint32_t)(uintptr_t)bits, image_size, 1, file);
        lib_fclose(file);
    }
    imp_DeleteObject(bitmap);
    return 1;
}

/* 0x407220 */
uint32_t ObjUntyped::Gfx_InitBitmapInfoFromSurfaceDesc_407220(void)
{
    void * arg_1 = (void *)this;
    struct IDirectDrawSurface *surface = (struct IDirectDrawSurface *)arg_1;
    const IDirectDrawSurfaceVtbl *vtable = surface->lpVtbl;
    DDSURFACEDESC desc;
    uint32_t image_size;
    uint32_t i;
    uint32_t result;

    AM_TRACE(0x407220);

    desc.dwSize = 0x6c;
    desc.dwFlags = 0x1006;
    vtable->GetSurfaceDesc(surface, &desc);

    g_4e2466 = (uint16_t)desc.ddpfPixelFormat.dwRGBBitCount;
    g_4e2460 = desc.dwHeight;
    g_bitmapInfo = 0x28;
    g_4e245c = desc.dwWidth;
    g_4e2464 = 1;
    g_4e2468 = 0;
    g_4e2470 = 0;
    g_4e2474 = 0;
    g_4e2478 = 0x100;
    g_4e247c = 0x100;

    image_size = ((uint32_t)g_4e2466 >> 3) * g_4e245c * g_4e2460;
    g_bitmapPixelDataSize = image_size;

    for (i = 0; i < 0x400; i += 4) {
        ((uint8_t *)a_4e2482)[i] = ((const uint8_t *)a_4ab2b4)[i];
        ((uint8_t *)a_4e2481)[i] = ((const uint8_t *)a_4ab2b5)[i];
        ((uint8_t *)a_4e2480)[i] = ((const uint8_t *)a_4ab2b6)[i];
        ((uint8_t *)a_4e2483)[i] = 0;
    }

    g_4e2220 = 0x4d42;
    g_4e2222 = image_size + 0x436;
    g_4e222a = 0x436;
    result = (uint32_t)(uintptr_t)imp_CreateCompatibleDC(NULL);
    g_compatibleDc = result;
    return result;
}

/* 0x407320 */
uint32_t AM_FASTCALL Gfx_CreateDibSectionFromSurface(struct IDirectDrawSurface *surface, struct HBITMAP__ **out_bitmap, void **out_bits)
{
    HDC mem_dc;
    const BITMAPINFO *bmi;
    void *bits;
    HBITMAP bitmap;
    const IDirectDrawSurfaceVtbl *vtable;
    HDC surface_dc;
    int32_t width;
    int32_t height;

    AM_TRACE(0x407320);

    mem_dc = (HDC)(uintptr_t)g_compatibleDc;
    if (mem_dc == NULL) {
        return (uint32_t)(uintptr_t)out_bits;
    }

    bmi = (const BITMAPINFO *)a_4e2458;
    bitmap = imp_CreateDIBSection(mem_dc, bmi, DIB_RGB_COLORS, &bits, NULL, 0);
    *out_bitmap = (struct HBITMAP__ *)(bitmap);
    *out_bits = bits;
    if (bitmap == NULL) {
        return (uint32_t)(uintptr_t)out_bits;
    }

    imp_SelectObject((HDC)(uintptr_t)g_compatibleDc, bitmap);

    vtable = surface->lpVtbl;
    if (vtable->GetDC(surface, &surface_dc) == DD_OK) {
        height = bmi->bmiHeader.biHeight;
        width = bmi->bmiHeader.biWidth;
        imp_StretchBlt((HDC)(uintptr_t)g_compatibleDc, 0, 0, width, height,
                       surface_dc, 0, 0, width, height, SRCCOPY);
        vtable->ReleaseDC(surface, surface_dc);
    }

    return 1;
}

/* 0x4073d0 */
uint32_t AM_FASTCALL Bitmap_WriteFileAndDelete(uint32_t arg_1, void *arg_2, void *arg_3)
{
    AM_TRACE(0x4073d0);
    int32_t file_handle;
    int32_t hobj;

    hobj = *(int32_t *)arg_2;
    if (hobj != 0) {
        file_handle = lib_fopen(arg_1, (uint32_t)a_4abb30);
        if (file_handle != 0) {
            lib_fwrite((uint32_t)a_4e2220, 1, 0xe, (uint32_t)file_handle);
            lib_fwrite((uint32_t)a_4e2458, 1, 0x428, (uint32_t)file_handle);
            lib_fwrite((uint32_t)arg_3, g_bitmapPixelDataSize, 1, (uint32_t)file_handle);
            lib_fclose(file_handle);
        }
        imp_DeleteObject((HGDIOBJ)hobj);
        *(int32_t *)arg_2 = 0;
        *(int32_t *)arg_3 = 0;
    }
    return 0;
}
