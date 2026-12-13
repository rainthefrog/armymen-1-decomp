#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x432450 */
int32_t AM_FASTCALL Random_SampleIntegerRange(int32_t lower_bound, int32_t upper_bound)
{
    {
        int32_t random_draw = lib_rand();
        int32_t range_width = upper_bound - lower_bound;
        int32_t draw_quotient;
        int32_t draw_remainder;

        draw_quotient = random_draw / range_width;
        draw_remainder = random_draw - draw_quotient * range_width;

        if (draw_remainder < 0) {
            draw_remainder += range_width;
        }

        return draw_remainder + lower_bound;
    }
}

/* 0x432470 */
double AM_STDCALL Random_SampleRealRange(double lower_bound, double upper_bound)
{

    uint32_t random_draw = lib_rand();
    double random_scale = *(double *)g_randomScale;

    double range_width = upper_bound - lower_bound;
    double range_sample = (double)random_draw * range_width * random_scale + lower_bound;

    return range_sample;
}

/* 0x4324a0 */
int32_t AM_FASTCALL Math_ApproximatePointDistance(void *first_point, void *second_point)
{
    int32_t distance_accumulator;
    int32_t x_distance;
    int32_t half_smaller_distance;

    distance_accumulator = (int16_t)((int16_t *)first_point)[0];
    half_smaller_distance = (int16_t)((int16_t *)first_point)[1];
    x_distance = (int16_t)((int16_t *)second_point)[0];
    x_distance = x_distance - distance_accumulator;
    if (x_distance < 0) {
        x_distance = -x_distance;
    }
    distance_accumulator = (int16_t)((int16_t *)second_point)[1];
    distance_accumulator = distance_accumulator - half_smaller_distance;
    if (distance_accumulator < 0) {
        distance_accumulator = -distance_accumulator;
    }
    if (x_distance > distance_accumulator) {
        half_smaller_distance = distance_accumulator;
    } else {
        half_smaller_distance = x_distance;
    }
    half_smaller_distance = half_smaller_distance >> 1;
    distance_accumulator = distance_accumulator - half_smaller_distance;
    distance_accumulator = distance_accumulator + x_distance;
    return distance_accumulator;
}
