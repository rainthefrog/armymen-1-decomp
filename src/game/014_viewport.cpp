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

#include "hybrid/014_viewport.h"

/* 0x40dcb0 */
uint32_t AM_FASTCALL Short_ClampInPlace(void *arg_1, int32_t arg_2, int32_t arg_3)
{
    AM_TRACE(0x40dcb0);
    int16_t *in_ecx = (int16_t *)arg_1;
    int32_t in_edx = arg_2;
    int32_t val = arg_3;

    if ((int32_t)*in_ecx < in_edx) {
        *in_ecx = (int16_t)in_edx;
    }
    if (val < (int32_t)*in_ecx) {
        *in_ecx = (int16_t)val;
    }
    return 0;
}

/* 0x40dcd0 */
void Viewport_UpdateRectFromCenter(void)
{
    AM_TRACE(0x40dcd0);
    uint32_t cam = g_viewportCenter;
    int32_t w = (int16_t)g_viewportWidth, h = (int16_t)g_4e2fba;
    int16_t left = (int16_t)(cam - (uint32_t)(w / 2));
    g_4e2fb4 = (uint16_t)left;
    int16_t top = (int16_t)(g_4e3052 - (uint16_t)(h / 2));
    g_4e2fb6 = (uint16_t)top;
    int32_t ty = (int32_t)top >> 4;
    if ((int16_t)g_4e2fae != ty) {
        g_4e30e4 = 2;
        g_4e2fae = (uint16_t)ty;
    }
    int32_t tx = (int32_t)left >> 4;
    if ((int16_t)g_4e2fac != tx) {
        g_4e30e4 = 2;
        g_4e2fac = (uint16_t)tx;
    }
    uint32_t size = (uint32_t)g_viewportWidth | ((uint32_t)g_4e2fba << 16);
    g_viewportRect = (uint32_t)(int32_t)left;
    g_viewportOriginY = (uint32_t)(int32_t)top;
    g_4e2fdc = (uint32_t)((int32_t)left + w);
    g_4e304c = cam;
    g_4e2fe0 = (uint32_t)((int32_t)top + h);
    g_4e2de8_pair = (uint32_t)g_4e2fb4 | ((uint32_t)g_4e2fb6 << 16);
    g_viewportSize = size;
}

/* 0x40dda0 */
uint64_t Viewport_GetOriginAndSize_40dda0(void)
{
    uint32_t lo;
    uint32_t hi;

    AM_TRACE(0x40dda0);
    lo = (uint32_t)g_4e2fb4 | ((uint32_t)g_4e2fb6 << 16);
    hi = (uint32_t)g_viewportWidth | ((uint32_t)g_4e2fba << 16);
    return ((uint64_t)hi << 32) | (uint64_t)lo;
}

#define FALLOFF_NEAR   1.0f

#define FALLOFF_SCALE  0.001953125

/* 0x40ddb0 */
void AM_FASTCALL Extents4e3034_UpdateMaxByDistance_40ddb0(const int16_t *pt, int32_t strength)
{
    AM_TRACE(0x40ddb0);
    int32_t s = strength > 10 ? 10 : strength;
    int32_t cx = (int16_t)(((int16_t)g_viewportWidth >> 1) + g_viewportRect);
    int32_t cy = (int16_t)(((int16_t)g_4e2fba >> 1) + g_viewportOriginY);
    int32_t dx = pt[0] - cx, dy = pt[1] - cy;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    int32_t m = dx > dy ? dy : dx;
    int32_t d = dx - (m >> 1) + dy;
    if (d >= 0x340)
        return;
    long double f = FALLOFF_NEAR;
    if (d > 0x140)
        f = (long double)(0x340 - d) * FALLOFF_SCALE;
    int32_t i = (int32_t)((long double)s * f);
    if (i < 1)
        return;
    const struct Rec4b0320 *r = &g_4b0320_table[i];
    Extents4e3034_UpdateMax(r->field_0x000, (uint32_t)r->field_0x004, (uint32_t)r->field_0x008, r->field_0x00c);
}

/* 0x40de80 */
uint32_t AM_FASTCALL Extents4e3034_UpdateMax(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, int32_t arg_4)
{
    AM_TRACE(0x40de80);
    uint32_t old_3034 = g_4e3034;
    g_4e3038 = 0;
    g_4e3040 = 0;
    if (arg_1 > (int32_t)old_3034) {
        g_4e3034 = (uint32_t)arg_1;
    }

    uint32_t sign_2 = (uint32_t)-(int32_t)(arg_2 >> 31);
    uint32_t abs_2 = (arg_2 ^ sign_2) - sign_2;
    uint32_t old_303c = g_4e303c;
    uint32_t sign_old_303c = (uint32_t)-(int32_t)(old_303c >> 31);
    uint32_t abs_old_303c = (old_303c ^ sign_old_303c) - sign_old_303c;
    if ((int32_t)abs_2 > (int32_t)abs_old_303c) {
        g_4e303c = arg_2;
    }

    uint32_t sign_3 = (uint32_t)-(int32_t)(arg_3 >> 31);
    uint32_t abs_3 = (arg_3 ^ sign_3) - sign_3;
    uint32_t old_3044 = g_4e3044;
    uint32_t sign_old_3044 = (uint32_t)-(int32_t)(old_3044 >> 31);
    uint32_t abs_old_3044 = (old_3044 ^ sign_old_3044) - sign_old_3044;
    if ((int32_t)abs_3 > (int32_t)abs_old_3044) {
        g_4e3044 = arg_3;
    }

    if (arg_4 > (int32_t)g_4e3048) {
        g_4e3048 = (uint32_t)arg_4;
    }
    return (uint32_t)arg_4;
}

#define F_3038 (*(float *)&g_4e3038)
#define F_3040 (*(float *)&g_4e3040)

/* 0x40df00 */
uint32_t Viewport_Move_40df00(void)
{
    AM_TRACE(0x40df00);
    int32_t dt = (int32_t)g_game->frame_delta_ms;
    int32_t rem = (int32_t)g_4e3034 - dt;
    int32_t limit, d;
    double v;
    int32_t r;

    g_4e3034 = (uint32_t)rem;
    if (rem <= 0) {
        g_4e3034 = 0;
        g_4e303c = 0;
        g_4e3044 = 0;
        g_4e3048 = 0;
        F_3038 = 0;
        F_3040 = 0;
        return 0;
    }
    if (rem > 0x400)
        limit = (int32_t)g_4e3048;
    else
        limit = (rem * (int32_t)g_4e3048) >> 10;

    d = (int32_t)g_4e303c;
    v = (double)(dt * d) * 0.001 + (double)F_3038;
    F_3038 = (float)v;
    if (v > (double)limit) {
        F_3038 = (float)limit;
        g_4e303c = (uint32_t)-d;
    } else if ((double)-limit > (double)F_3038) {
        F_3038 = -(float)limit;
        g_4e303c = (uint32_t)-d;
    }
    r = (int32_t)(int64_t)F_3038;
    g_4e2fd4_viewport.left += r;
    g_4e2fdc += r;

    d = (int32_t)g_4e3044;
    v = (double)(dt * d) * 0.001 + (double)F_3040;
    F_3040 = (float)v;
    if (v > (double)limit) {
        F_3040 = (float)limit;
        g_4e3044 = (uint32_t)-d;
    } else if ((double)-limit > (double)F_3040) {
        F_3040 = -(float)limit;
        g_4e3044 = (uint32_t)-d;
    }
    r = (int32_t)(int64_t)F_3040;
    g_viewportOriginY += r;
    g_4e2fe0 += r;
    return (uint32_t)r;
}

/* 0x40e090 */
uint32_t MousePoint_CopyTo_g_4e3050_40e090(void)
{
    AM_TRACE(0x40e090);
    g_viewportCenter = g_4e304c;
    return g_viewportCenter;
}

/* 0x40e0a0 */
void AM_FASTCALL Vec2s16_ClampLengthTo32(int16_t *x, int16_t *y)
{
    AM_TRACE(0x40e0a0);
    int32_t vx = *x, vy = *y;
    int32_t sq = vx * vx + vy * vy;
    if (sq <= 0x400)
        return;
    long double len = sqrtl((long double)sq);
    *x = (int16_t)(int32_t)((long double)(vx << 5) / len);
    *y = (int16_t)(int32_t)((long double)((int32_t)*y << 5) / len);
}

/* 0x40e100 */
void AM_FASTCALL MousePoint_AddDeltaClamped_40e100(int32_t dx, int32_t dy)
{
    AM_TRACE(0x40e100);
    int16_t vx = (int16_t)dx, vy = (int16_t)dy;
    Vec2s16_ClampLengthTo32(&vx, &vy);
    a_4e3050[0] += vx;
    uint8_t mode = g_flipAllahMode;
    a_4e3050[1] += vy;
    if (mode == 2) {
        int32_t hw = (int16_t)g_viewportWidth >> 1;
        int32_t right = (int32_t)g_4e2fcc;
        int32_t bottom = (int32_t)g_4e2fd0 - 0x10;
        Short_ClampInPlace(&a_4e3050[0], hw + 0x10, right - hw - 0x11);
        int32_t hh = (int16_t)g_4e2fba >> 1;
        Short_ClampInPlace(&a_4e3050[1], hh + 0x10, bottom - hh - 1);
    } else {
        int32_t hw = (int16_t)g_viewportWidth >> 1;
        int32_t right = (int32_t)g_4e2ffc;
        int32_t left = (int32_t)g_4e2ff4;
        Short_ClampInPlace(&a_4e3050[0], hw + left, right - hw - 1);
        int32_t hh = (int16_t)g_4e2fba >> 1;
        int32_t bottom = (int32_t)g_4e3000;
        int32_t top = (int32_t)g_4e2ff8;
        Short_ClampInPlace(&a_4e3050[1], hh + top, bottom - hh - 1);
    }
}

/* 0x40e1e0 */
uint32_t AM_FASTCALL MousePoint_Delta_40e1e0(uint32_t arg_1, uint32_t arg_2, void *arg_3, void *arg_4)
{
    AM_TRACE(0x40e1e0);
    uint32_t saved_val = g_viewportCenter;
    uint16_t saved_dx = (uint16_t)arg_2;
    uint16_t saved_cx = (uint16_t)arg_1;

    MousePoint_AddDeltaClamped_40e100(saved_cx, saved_dx);

    uint32_t new_val = g_viewportCenter;
    ((uint16_t *)arg_3)[0] = (uint16_t)(new_val - saved_val);

    uint16_t high_word = (uint16_t)(saved_val >> 16);
    ((uint16_t *)arg_4)[0] = (uint16_t)(g_4e3052 - high_word);

    return 0;
}

/* 0x40e230 */
uint32_t AM_FASTCALL MousePoint_AddScaledDeltaFromOrigin_40e230(uint32_t arg_1, uint32_t arg_2)
{
    int32_t dx;
    int32_t dy;

    AM_TRACE(0x40e230);

    dx = (int32_t)(arg_1 - (uint32_t)(int32_t)(int16_t)g_4e304c);
    dy = (int32_t)(arg_2 - (uint32_t)(int32_t)(int16_t)g_4e304e);

    if (dx < 0)
        dx = (dx - 8) / 10;
    else if (dx > 0)
        dx = (dx + 8) / 10;

    if (dy < 0)
        dy = (dy - 8) / 10;
    else if (dy > 0)
        dy = (dy + 8) / 10;

    MousePoint_AddDeltaClamped_40e100(dx, dy);
    return 0;
}

/* 0x40e2b0 */
uint32_t AM_FASTCALL MousePoint_AddDeltaClamped_40e2b0(int16_t arg_1, int16_t arg_2)
{
    AM_TRACE(0x40e2b0);
    int32_t eax = g_4e304c;
    int16_t dx = arg_2 - g_4e304e;
    int32_t ecx = eax;
    MousePoint_AddDeltaClamped_40e100(ecx, dx);
    return 0;
}

/* 0x40e2d0 */
uint32_t AM_FASTCALL Viewport_SetCenterClamped(int32_t x, int32_t y)
{
    AM_TRACE(0x40e2d0);
    int32_t hw = (int16_t)g_viewportWidth >> 1;
    a_4e3050[0] = (int16_t)x;
    a_4e3050[1] = (int16_t)y;
    Short_ClampInPlace(&a_4e3050[0], (int32_t)g_4e2ff4 + hw, (int32_t)g_4e2ffc - hw - 1);
    int32_t hh = (int16_t)g_4e2fba >> 1;
    return Short_ClampInPlace(&a_4e3050[1], (int32_t)g_4e2ff8 + hh, (int32_t)g_4e3000 - hh - 1);
}

/* 0x40e330 */
uint32_t AM_FASTCALL Point_OffsetByHeading_40e330(void *pos, int32_t reverse, uint32_t dir, int32_t min_dist)
{
    AM_TRACE(0x40e330);

    int16_t *pt = (int16_t *)pos;

    if (reverse != 0) {
        dir = (uint32_t)((struct ObjUntyped *)((int32_t)(dir + 0x80)))->Math_Mod256_414160();
    }

    double dx = g_4ea778_dir_dx[dir];
    double dy = g_4e9f78_dir_dy[dir];

    int16_t step_x = (int16_t)(int64_t)(dx * 90.0);
    int16_t step_y = (int16_t)(int64_t)(dy * 40.0);

    int16_t out[2];
    out[0] = (int16_t)(pt[0] + step_x);
    out[1] = (int16_t)(pt[1] + step_y);

    if (Math_ApproxDistanceShortPoints(pos, out) < min_dist) {
        double dist = (double)min_dist;
        out[0] = (int16_t)(int64_t)(dx * dist + (double)pt[0]);
        out[1] = (int16_t)(int64_t)(dy * dist + (double)pt[1]);
    }

    return (uint32_t)(uint16_t)out[0] | ((uint32_t)(uint16_t)out[1] << 16);
}

/* 0x40e400 */
uint32_t Obj4490d0::SetPaddedRectFromPoint_40e400(void)
{
    struct Obj4490d0 * self_ = this;
    AM_TRACE(0x40e400);
    struct ActionState *sprite = self_->field_0x268;
    if (sprite == NULL) {
        return 0;
    }
    struct ObjE4 *obj = sprite->sprite;

    uint32_t point = obj->packed_point;
    int16_t pos[2];
    pos[0] = (int16_t)(uint16_t)point;
    pos[1] = (int16_t)(uint16_t)(point >> 16);

    uint32_t packed = Point_OffsetByHeading_40e330(pos, 0, (uint32_t)(int32_t)obj->dir_index, 0);
    pos[0] = (int16_t)(uint16_t)packed;
    pos[1] = (int16_t)(uint16_t)(packed >> 16);

    int32_t w = (int16_t)g_viewportWidth;
    int32_t h = (int16_t)g_4e2fba;

    uint32_t half_w = (uint32_t)(w >> 1);
    Short_ClampInPlace(&pos[0], (int32_t)(g_4e2ff4 + half_w), (int32_t)(g_4e2ffc - half_w - 1));

    uint32_t half_h = (uint32_t)(h >> 1);
    Short_ClampInPlace(&pos[1], (int32_t)(g_4e2ff8 + half_h), (int32_t)(g_4e3000 - half_h - 1));

    int32_t round_w = (w - (w >> 31)) >> 1;
    self_->rect[0] = (int16_t)(pos[0] - round_w - 0x20);
    int32_t round_h = (h - (h >> 31)) >> 1;
    self_->rect[1] = (int16_t)(pos[1] - round_h - 0x20);
    self_->rect[2] = (int16_t)(w + 0x40);
    self_->rect[3] = (int16_t)(h + 0x40);

    uint32_t ret = ((uint32_t)g_viewportWidth | ((uint32_t)g_4e2fba << 16)) + 0x40;
    return ret;
}

/* 0x40e4e0 */
uint32_t AM_FASTCALL ObjE4_40e4e0(struct ObjE4 *obj, int32_t flag, int32_t a, int32_t b)
{
    AM_TRACE(0x40e4e0);
    uint32_t pos = (uint16_t)obj->x | ((uint32_t)(uint16_t)obj->y << 16);

    if (flag)
        pos = Point_OffsetByHeading_40e330(&pos, a, (uint32_t)(int32_t)obj->dir_index, b);

    return MousePoint_AddScaledDeltaFromOrigin_40e230((int16_t)pos, (int16_t)(pos >> 16));
}

/* 0x40e520 */
uint32_t AM_FASTCALL Viewport_SetCenterFromObj_40e520(void *p, int32_t flag, int32_t a, int32_t b)
{
    AM_TRACE(0x40e520);
    struct ObjE4 *obj = (struct ObjE4 *)(p);
    uint32_t pos = (uint32_t)(uint16_t)obj->x | ((uint32_t)(uint16_t)obj->y << 16);
    if (flag)
        pos = Point_OffsetByHeading_40e330(&pos, a, (uint32_t)(int32_t)obj->dir_index, b);
    return Viewport_SetCenterClamped((int16_t)pos, (int16_t)(pos >> 16));
}
