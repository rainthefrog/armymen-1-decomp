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

#include "hybrid/061_guid.h"

/* 0x432200 */
uint32_t AM_FASTCALL Guid_ToBracedWideString(int32_t arg_1, void *arg_2)
{
    AM_TRACE(0x432200);
    uint16_t *dst = (uint16_t *)arg_2;
    const uint8_t *src = (const uint8_t *)a_4a0c70;
    const uint16_t *lookup = (const uint16_t *)a_4a0c88;
    int esi = 0;

    dst[0] = 0x7b;
    dst += 1;

    do {
        if (src[esi] == 0x2d) {
            dst[0] = 0x2d;
            dst += 1;
        } else {
            uint8_t byte_val = src[esi];
            uint8_t high_nibble = ((const uint8_t *)arg_1)[byte_val] >> 4;
            dst[0] = lookup[high_nibble];
            uint8_t low_nibble = ((const uint8_t *)arg_1)[byte_val] & 0xf;
            dst[1] = lookup[low_nibble];
            dst += 2;
        }
        esi++;
    } while (esi < 0x14);

    dst[0] = 0x7d;
    dst[1] = 0;

    return 0x26;
}

/* 0x432270 */
uint32_t AM_FASTCALL Guid_IsEqual(void *arg_1, void *arg_2)
{
    AM_TRACE(0x432270);
    int * ecx = (int *)(arg_1);
    int * edx = (int *)(arg_2);
    if (*ecx != *edx) {
        return 0;
    }
    if (ecx[1] != edx[1]) {
        return 0;
    }
    if (ecx[2] != edx[2]) {
        return 0;
    }
    if (ecx[3] != edx[3]) {
        return 0;
    }
    return 1;
}

/* 0x4322a0 */
int32_t ObjUntyped::Str_HexDigitValue(void)
{
    char * arg_1 = (char *)this;
    AM_TRACE(0x4322a0);
    char al;
    int eax;

    al = *arg_1;
    if (al > 0x2f && al < 0x3a) {
        eax = (int)al;
        eax -= 0x30;
        return eax;
    }
    if (al > 0x60 && al < 0x67) {
        eax = (int)al;
        eax -= 0x57;
        return eax;
    }
    if (al > 0x40 && al < 0x47) {
        eax = (int)al;
        eax -= 0x37;
        return eax;
    }
    eax = 0;
    return eax;
}

/* 0x4322e0 */
void AM_FASTCALL Guid_ParseHexBytes(uint8_t *dst, char **pstr, int32_t count, int32_t reverse)
{
    AM_TRACE(0x4322e0);

    for (int32_t i = 0; i < count; i++) {
        if (**pstr == '-') {
            (*pstr)++;
        }

        uint8_t lo = (uint8_t)((struct ObjUntyped *)(*pstr + 1))->Str_HexDigitValue();
        uint8_t hi = (uint8_t)((struct ObjUntyped *)(*pstr))->Str_HexDigitValue();
        uint8_t byte = (uint8_t)(lo + (uint8_t)(hi << 4));

        if (reverse == 1) {
            dst[count - i - 1] = byte;
        } else {
            dst[i] = byte;
        }

        *pstr += 2;
    }
}

/* 0x432360 */
uint32_t AM_FASTCALL Guid_ParseBracedString(uint32_t arg_1, void *arg_2)
{
    AM_TRACE(0x432360);
    char loc_40;
    char loc_3f;
    void *edi = arg_2;

    wrap_WideCharToMultiByte(&loc_40, (void *)(arg_1), 0x40);
    if (loc_40 != 0x7b) {
        return 0x80004005;
    }

    Guid_ParseHexBytes((unsigned char *)(4), (char ** )(1), 0, 0);
    Guid_ParseHexBytes((unsigned char *)(2), (char ** )(1), 0, 0);
    Guid_ParseHexBytes((unsigned char *)(2), (char ** )(1), 0, 0);
    Guid_ParseHexBytes((unsigned char *)(8), 0, 0, 0);

    if (loc_3f != 0x7d) {
        ((int32_t *)edi)[0] = 0;
        ((int32_t *)edi)[1] = 0;
        ((int32_t *)edi)[2] = 0;
        ((int32_t *)edi)[3] = 0;
        return 0x80004005;
    }

    return 0;
}

/* 0x432410 */
uint32_t AM_FASTCALL wrap_WideCharToMultiByte(char *arg_1, void *arg_2, int32_t arg_3)
{
    AM_TRACE(0x432410);
    return imp_WideCharToMultiByte(0, 0, (const unsigned short *)(arg_2), -1, arg_1, arg_3, a_4b46e8, &arg_3);
}

/* 0x432430 */
uint32_t AM_FASTCALL wrap_MultiByteToWideChar(void *arg_1, char *arg_2, int32_t arg_3)
{
    AM_TRACE(0x432430);
    return imp_MultiByteToWideChar(0, 0, arg_2, -1, (unsigned short *)(arg_1), arg_3);
}
