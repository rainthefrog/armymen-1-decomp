#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/062_misc_432450.h"

/* 0x432450 */
AM_FASTCALL int32_t GetRandomInRange_432450(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x432450);
    {
        int32_t rand_val = lib_rand();
        int32_t range = arg_2 - arg_1;
        int32_t quotient;
        int32_t remainder;

        quotient = rand_val / range;
        remainder = rand_val - quotient * range;

        if (remainder < 0) {
            remainder += range;
        }

        return remainder + arg_1;
    }
}

/* 0x432470 */
AM_STDCALL double Rand_DoubleInRange(double arg_1, double arg_2)
{
    AM_TRACE(0x432470);

    uint32_t r = lib_rand();
    double scale = *(double *)g_4a0cb0;

    double diff = arg_2 - arg_1;
    double result = (double)r * diff * scale + arg_1;

    return result;
}

/* 0x4324a0 */
AM_FASTCALL int32_t Math_ApproxDistanceShortPoints(void * arg_1, void * arg_2)
{
    AM_TRACE(0x4324a0);
    int32_t var_eax;
    int32_t var_esi;
    int32_t var_ecx;

    var_eax = (int16_t)((int16_t *)arg_1)[0];
    var_ecx = (int16_t)((int16_t *)arg_1)[1];
    var_esi = (int16_t)((int16_t *)arg_2)[0];
    var_esi = var_esi - var_eax;
    if (var_esi < 0) {
        var_esi = -var_esi;
    }
    var_eax = (int16_t)((int16_t *)arg_2)[1];
    var_eax = var_eax - var_ecx;
    if (var_eax < 0) {
        var_eax = -var_eax;
    }
    if (var_esi > var_eax) {
        var_ecx = var_eax;
    } else {
        var_ecx = var_esi;
    }
    var_ecx = var_ecx >> 1;
    var_eax = var_eax - var_ecx;
    var_eax = var_eax + var_esi;
    return var_eax;
}
