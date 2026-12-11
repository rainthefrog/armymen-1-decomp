#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/026_geom.h"

/* 0x415e80 */
uint32_t AM_STDCALL Geom_CrossProductSignNonNegative(uint32_t a1, uint32_t a2, uint32_t a3)
{
    AM_TRACE(0x415e80);

    int32_t x1 = (int16_t)(a1 & 0xFFFF);
    int32_t y1 = (int16_t)(a1 >> 16);
    int32_t x2 = (int16_t)(a2 & 0xFFFF);
    int32_t y2 = (int16_t)(a2 >> 16);
    int32_t x3 = (int16_t)(a3 & 0xFFFF);
    int32_t y3 = (int16_t)(a3 >> 16);

    int32_t dx31 = (int16_t)(uint16_t)(x3 - x1);
    int32_t dy12 = (int16_t)(uint16_t)(y1 - y2);
    int32_t dy31 = (int16_t)(uint16_t)(y3 - y1);
    int32_t dx21 = (int16_t)(uint16_t)(x2 - x1);

    uint32_t sum = (uint32_t)(dx31 * dy12) + (uint32_t)(dy31 * dx21);

    return (sum & 0x80000000u) ? 0 : 1;
}

/* 0x415ed0 */
uint32_t AM_STDCALL Geom_IsPointInConvexQuad(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5)
{
    AM_TRACE(0x415ed0);
    uint32_t eax;

    eax = Geom_CrossProductSignNonNegative(arg_1, arg_2, arg_5);
    if (eax == 0) {
        return 0;
    }

    eax = Geom_CrossProductSignNonNegative(arg_2, arg_3, arg_5);
    if (eax == 0) {
        return 0;
    }

    eax = Geom_CrossProductSignNonNegative(arg_3, arg_4, arg_5);
    if (eax == 0) {
        return 0;
    }

    eax = Geom_CrossProductSignNonNegative(arg_4, arg_1, arg_5);
    if (eax == 0) {
        return 0;
    }

    return 1;
}

/* 0x415f40 */
void Table4eb2a8_Build_415f40(void)
{
    AM_TRACE(0x415f40);
    uint8_t (*spans)[16] = (uint8_t (*)[16])a_4eb2a8;
    uint32_t *clear = (uint32_t *)a_4eb2a8;
    int i, rec, step, qx, qy, row, col;

    for (i = 0; i < 0x3000; i++)
        clear[i] = 0;

    for (rec = 0; rec < G_4B2B28_REC_COUNT; rec++) {
        const struct Rec4b2b28 *r = &g_4b2b28_recs[rec];
        for (step = 0; step < 32; step++) {
            int angle = 64 + step * 8;
            int side = angle % 256;
            int back = (angle + 128) % 256;
            for (qx = 0; qx < 4; qx++) {
                float x = (float)(int16_t)(qx * 4 + 0x82);
                for (qy = 0; qy < 4; qy++) {
                    float y = (float)(int16_t)(qy * 4 + 0x82);
                    union { POINTS pt; uint32_t packed; } p0, p1, p2, p3, cell;
                    uint8_t hit[16][16];
                    float fa = (float)r->forward_extent;
                    float fb = (float)r->field_0x4;
                    float fd = (float)r->field_0x6;
                    float c0 = (float)g_4ea778_dir_dx[step * 8];
                    float s0 = (float)g_4e9f78_dir_dy[step * 8];
                    double caC = g_4ea778_dir_dx[side] * fb;
                    double ac0 = (double)r->forward_extent * c0;
                    float saC, as0, cbD, bc0, bs0;
                    double sbD;

                    p0.pt.x = (int16_t)(int64_t)(x + caC + ac0);
                    saC = (float)(g_4e9f78_dir_dy[side] * fb);
                    as0 = (float)(g_4e9f78_dir_dy[step * 8] * fa);
                    p0.pt.y = (int16_t)(int64_t)((double)y + saC + as0);
                    {
                        double t = g_4ea778_dir_dx[back] * fd;
                        cbD = (float)t;
                        p1.pt.x = (int16_t)(int64_t)(t + x + ac0);
                    }
                    sbD = g_4e9f78_dir_dy[back] * fd;
                    p1.pt.y = (int16_t)(int64_t)(sbD + y + as0);
                    bc0 = (float)((double)r->backward_extent * c0);
                    p2.pt.x = (int16_t)(int64_t)((double)cbD - bc0 + x);
                    bs0 = (float)((double)r->backward_extent * s0);
                    p2.pt.y = (int16_t)(int64_t)(sbD - bs0 + y);
                    p3.pt.x = (int16_t)(int64_t)(caC - bc0 + x);
                    p3.pt.y = (int16_t)(int64_t)((double)saC - bs0 + y);

                    for (row = 0; row < 16; row++)
                        for (col = 0; col < 16; col++)
                            hit[row][col] = 0;

                    for (col = 0; col < 16; col++) {
                        cell.pt.x = (int16_t)((col << 4) + 8);
                        for (row = 0; row < 16; row++) {
                            cell.pt.y = (int16_t)((row << 4) + 8);
                            if (Geom_IsPointInConvexQuad(p0.packed, p1.packed, p2.packed, p3.packed, cell.packed) != 0)
                                hit[row][col] = 1;
                        }
                    }

                    for (row = 0; row < 16; row++) {
                        int first = -1, last = -1;
                        uint8_t *out;
                        for (col = 0; col < 16; col++) {
                            if (hit[row][col] != 0) {
                                if (first == -1)
                                    first = col;
                                last = col;
                            }
                        }
                        out = &spans[(((rec + 1) * 32 + step) * 4 + qx) * 4 + qy][row];
                        if (first == -1)
                            *out = 0x40;
                        else
                            *out = (uint8_t)((first << 4) + last);
                    }
                }
            }
        }
    }
}
