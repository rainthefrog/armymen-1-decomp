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

#include "hybrid/104_misc_4519f0.h"

/* 0x4519f0 */
int32_t ObjUntyped::Str_AtoiNonNegative(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4519f0);
    int32_t v0 = lib_atoi(arg_1);
    if (v0 < 0) {
        v0 = 0;
    }
    return v0;
}

/* 0x451a00 */
int32_t ObjUntyped::Str_ParseDecimalTimes10_451a00(void)
{
    char * arg_1 = (char *)this;
    AM_TRACE(0x451a00);

    char *ebx = arg_1;

    if (ebx == NULL) {
        return 0;
    }

    if (ebx[0] == '-') {
        int32_t res = ((struct ObjUntyped *)(ebx + 1))->Str_ParseDecimalTimes10_451a00();
        return -res;
    }

    char *edi = ebx;
    uint32_t ecx = 0xffffffff;

    while (ecx != 0) {
        if (*edi == 0) {
            ecx--;
            break;
        }
        edi++;
        ecx--;
    }

    ecx = ~ecx;
    ecx--;

    uint32_t len_minus_1 = ecx;

    if (len_minus_1 <= 0) {
        uint32_t res = lib_atoi((uint32_t)ebx);
        int32_t result = (int32_t)(res * 5) * 2;
        return result;
    }

    uint32_t esi = 0;
    while (esi < len_minus_1) {
        if (ebx[esi] == '.') {
            int32_t edx = 0;

            if (esi > 0) {
                ebx[esi] = 0;
                uint32_t atoi_res = lib_atoi((uint32_t)ebx);
                edx = (int32_t)(atoi_res * 5) * 2;
            }

            uint32_t edi_after = len_minus_1 - 1;

            if (esi < edi_after) {
                int32_t digit = (int8_t)ebx[esi + 1];
                edx = edx + digit - 0x30;
            }

            return edx;
        }
        esi++;
    }

    uint32_t res = lib_atoi((uint32_t)ebx);
    int32_t result = (int32_t)(res * 5) * 2;
    return result;
}
