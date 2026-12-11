#include <windows.h>
#include <math.h>
#include <stdarg.h>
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

#include "hybrid/043_misc_4236d0.h"

/* 0x4236d0 */
int ShowError(const char *fmt, ...)
{
    AM_TRACE(0x4236d0);
    va_list ap;
    va_start(ap, fmt);
    crt_vsprintf(g_505ac8_message, fmt, ap);
    va_end(ap);
    IDirectDraw_FlipToGDISurface(g_4e2e40_ddraw);
    return imp_MessageBoxA(g_main_wnd->hwnd, g_505ac8_message, s_4b3f64, MB_OK);
}

/* 0x423710 */
uint32_t Nop_423710(void)
{
    AM_TRACE(0x423710);
    return 0;
}

/* 0x423720 */
uint32_t Net_ClassifySlotSampleAverages_423720(void)
{
    AM_TRACE(0x423720);
    struct NetConnection * obj;
    obj = g_obj_4b4188;
    int32_t count;
    count = obj->slot_count;
    int32_t idx;
    idx = 1;
    int32_t offset;
    offset = 0x244;
    void * start_ptr;
    start_ptr = a_4be546;
    void * end_ptr;
    end_ptr = a_4be544;
    void * range_ptr;
    range_ptr = (char *)end_ptr - offset;

    if (obj->direct_play_interface == 0) {
        goto	cleanup;
    }
    if (count <= 1) {
        goto	cleanup;
    }

    do {
        int32_t item_val;
        item_val = *(int32_t *)((char *)obj + offset);
        if (item_val != -1) {
            int32_t res1;
            res1 = ((struct ObjUntyped *)(item_val))->Net_FindEntryInTable674268ByFirstDword();
            if (res1 == 0) {
                goto	cleanup;
            }
            int32_t res2;
            res2 = ((struct NetPlayerRecord *)(res1))->Samples32_Average();
            int32_t category;
            category = 0;
            if (res2 > 0x2ee) {
                category = 1;
            }
            if (res2 > 0x4e2) {
                category = 2;
            }
            if (res2 > 0x6d6) {
                category = 3;
            }
            uint8_t arg0;
            arg0 = *(uint8_t *)((char *)a_4b3f60 + category);
            int16_t arg1;
            arg1 = *(int16_t *)((char *)start_ptr + offset);
            int16_t arg2;
            arg2 = *(int16_t *)((char *)range_ptr + offset);
            DDraw_FillBackSurfaceRects_4237f0(res1 + 0x420, arg0, arg1, (unsigned int *)(arg2));
        }
        idx++;
        offset += 4;
    } while (idx < count);

cleanup:
    return 0;
}

/* 0x4237f0 */
uint32_t AM_FASTCALL DDraw_FillBackSurfaceRects_4237f0(int32_t a1, int32_t a2, uint32_t a3, uint32_t *a4)
{
    AM_TRACE(0x4237f0);
    uint32_t result;
    int32_t i;

    if (g_505bc8 == 0)
        Rects505348_Init_4238c0();

    result = 0;
    for (i = 0; i < G_505348_RECT_COUNT; i++) {
        uint32_t flag = a4[i];

        result = flag;
        if (flag != 0) {
            RECT dest;
            DDBLTFX fx;

            dest.left = a1 + g_505348_rects[i].left;
            dest.top = a2 + g_505348_rects[i].top;
            dest.right = a1 + g_505348_rects[i].right;
            dest.bottom = a2 + g_505348_rects[i].bottom;

            fx.dwSize = sizeof fx;
            if (flag <= 1)
                fx.dwFillColor = a3 & 0xff;
            else
                fx.dwFillColor = 0xf9;

            result = (uint32_t)IDirectDrawSurface_Blt(g_backSurface, &dest, NULL, NULL,
                                                      DDBLT_COLORFILL | DDBLT_WAIT, &fx);
        }
    }
    return result;
}

/* 0x4238c0 */
void Rects505348_Init_4238c0(void)
{
    AM_TRACE(0x4238c0);

    RECT *r = g_505348_rects;
    int i;

    r[0].left = -4;
    r[0].top = -4;
    r[0].right = -2;
    r[0].bottom = 0;
    for (i = 1; i < 32; i++) {
        r[i].left = r[i - 1].left + 2;
        r[i].right = r[i].left + 2;
        r[i].top = r[i - 1].top;
        r[i].bottom = r[i].top + 4;
    }

    r[32].left = r[31].left + 2;
    r[32].right = r[32].left + 4;
    r[32].top = r[31].top;
    r[32].bottom = r[32].top + 2;
    for (i = 33; i < 60; i++) {
        r[i].left = r[i - 1].left;
        r[i].right = r[i].left + 4;
        r[i].top = r[i - 1].top + 2;
        r[i].bottom = r[i].top + 2;
    }

    r[60].left = r[59].right - 2;
    r[60].right = r[60].left + 2;
    r[60].top = r[59].top + 2;
    r[60].bottom = r[60].top + 4;
    for (i = 61; i < 92; i++) {
        r[i].left = r[i - 1].left - 2;
        r[i].right = r[i].left + 2;
        r[i].top = r[i - 1].top;
        r[i].bottom = r[i].top + 4;
    }

    r[92].left = r[91].left - 4;
    r[92].right = r[92].left + 4;
    r[92].top = r[91].top + 2;
    r[92].bottom = r[92].top + 2;
    for (i = 93; i < G_505348_RECT_COUNT; i++) {
        r[i].left = r[i - 1].left;
        r[i].right = r[i].left + 4;
        r[i].top = r[i - 1].top - 2;
        r[i].bottom = r[i].top + 2;
    }

    g_505bc8 = 1;
}
