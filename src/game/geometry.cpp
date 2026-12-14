#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x415e80 */
uint32_t AM_STDCALL Geometry_TestCrossProductSign(uint32_t origin_point, uint32_t edge_point, uint32_t test_point)
{

    int32_t origin_x = (int16_t)(origin_point & 0xFFFF);
    int32_t origin_y = (int16_t)(origin_point >> 16);
    int32_t edge_x = (int16_t)(edge_point & 0xFFFF);
    int32_t edge_y = (int16_t)(edge_point >> 16);
    int32_t test_x = (int16_t)(test_point & 0xFFFF);
    int32_t test_y = (int16_t)(test_point >> 16);

    int32_t test_x_delta = (int16_t)(uint16_t)(test_x - origin_x);
    int32_t inverse_edge_y = (int16_t)(uint16_t)(origin_y - edge_y);
    int32_t test_y_delta = (int16_t)(uint16_t)(test_y - origin_y);
    int32_t edge_x_delta = (int16_t)(uint16_t)(edge_x - origin_x);

    uint32_t cross_product = (uint32_t)(test_x_delta * inverse_edge_y) + (uint32_t)(test_y_delta * edge_x_delta);

    return (cross_product & 0x80000000u) ? 0 : 1;
}

/* 0x415ed0 */
uint32_t AM_STDCALL Geometry_TestPointInQuad(uint32_t first_vertex, uint32_t second_vertex, uint32_t third_vertex, uint32_t fourth_vertex, uint32_t test_point)
{
    uint32_t edge_passes;

    edge_passes = Geometry_TestCrossProductSign(first_vertex, second_vertex, test_point);
    if (edge_passes == 0) {
        return 0;
    }

    edge_passes = Geometry_TestCrossProductSign(second_vertex, third_vertex, test_point);
    if (edge_passes == 0) {
        return 0;
    }

    edge_passes = Geometry_TestCrossProductSign(third_vertex, fourth_vertex, test_point);
    if (edge_passes == 0) {
        return 0;
    }

    edge_passes = Geometry_TestCrossProductSign(fourth_vertex, first_vertex, test_point);
    if (edge_passes == 0) {
        return 0;
    }

    return 1;
}

/* 0x415f40 */
void Geometry_BuildFootprintSpans(void)
{
    uint8_t (*spans)[16] = (uint8_t (*)[16])g_footprintSpans;
    uint32_t *span_storage = (uint32_t *)g_footprintSpans;
    int i, rec, step, qx, qy, row, col;

    for (i = 0; i < 0x3000; i++)
        span_storage[i] = 0;

    for (rec = 0; rec < G_FOOTPRINT_EXTENT_COUNT; rec++) {
        const struct FootprintExtents *footprint = &g_footprintExtents[rec];
        for (step = 0; step < 32; step++) {
            int side_angle_index = 64 + step * 8;
            int side_angle = side_angle_index % 256;
            int back_angle = (side_angle_index + 128) % 256;
            for (qx = 0; qx < 4; qx++) {
                float center_x = (float)(int16_t)(qx * 4 + 0x82);
                for (qy = 0; qy < 4; qy++) {
                    float center_y = (float)(int16_t)(qy * 4 + 0x82);
                    union { POINTS pt; uint32_t packed; } p0, p1, p2, p3, cell;
                    uint8_t hit[16][16];
                    float fa = (float)footprint->forward_extent;
                    float fb = (float)footprint->side_extent;
                    float fd = (float)footprint->back_vector_extent;
                    float forward_x_component = (float)g_directionX[step * 8];
                    float forward_y_component = (float)g_directionY[step * 8];
                    double side_projection_x = g_directionX[side_angle] * fb;
                    double forward_projection_x = (double)footprint->forward_extent * forward_x_component;
                    float saC, as0, cbD, bc0, bs0;
                    double back_projection_y;

                    p0.pt.x = (int16_t)(int64_t)(center_x + side_projection_x + forward_projection_x);
                    saC = (float)(g_directionY[side_angle] * fb);
                    as0 = (float)(g_directionY[step * 8] * fa);
                    p0.pt.y = (int16_t)(int64_t)((double)center_y + saC + as0);
                    {
                        double back_projection_x = g_directionX[back_angle] * fd;
                        cbD = (float)back_projection_x;
                        p1.pt.x = (int16_t)(int64_t)(back_projection_x + center_x + forward_projection_x);
                    }
                    back_projection_y = g_directionY[back_angle] * fd;
                    p1.pt.y = (int16_t)(int64_t)(back_projection_y + center_y + as0);
                    bc0 = (float)((double)footprint->backward_extent * forward_x_component);
                    p2.pt.x = (int16_t)(int64_t)((double)cbD - bc0 + center_x);
                    bs0 = (float)((double)footprint->backward_extent * forward_y_component);
                    p2.pt.y = (int16_t)(int64_t)(back_projection_y - bs0 + center_y);
                    p3.pt.x = (int16_t)(int64_t)(side_projection_x - bc0 + center_x);
                    p3.pt.y = (int16_t)(int64_t)((double)saC - bs0 + center_y);

                    for (row = 0; row < 16; row++)
                        for (col = 0; col < 16; col++)
                            hit[row][col] = 0;

                    for (col = 0; col < 16; col++) {
                        cell.pt.x = (int16_t)((col << 4) + 8);
                        for (row = 0; row < 16; row++) {
                            cell.pt.y = (int16_t)((row << 4) + 8);
                            if (Geometry_TestPointInQuad(p0.packed, p1.packed, p2.packed, p3.packed, cell.packed) != 0)
                                hit[row][col] = 1;
                        }
                    }

                    for (row = 0; row < 16; row++) {
                        int first_hit_column = -1, last = -1;
                        uint8_t *span_output;
                        for (col = 0; col < 16; col++) {
                            if (hit[row][col] != 0) {
                                if (first_hit_column == -1)
                                    first_hit_column = col;
                                last = col;
                            }
                        }
                        span_output = &spans[(((rec + 1) * 32 + step) * 4 + qx) * 4 + qy][row];
                        if (first_hit_column == -1)
                            *span_output = 0x40;
                        else
                            *span_output = (uint8_t)((first_hit_column << 4) + last);
                    }
                }
            }
        }
    }
}
