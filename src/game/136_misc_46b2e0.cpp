#include <windows.h>
#include <string.h>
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

#include "hybrid/136_misc_46b2e0.h"

/* 0x46b2e0 */
uint32_t ObjUntyped::fn_46b2e0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x46b2e0);
    void *ptr;
    if (arg_1 == -1) {
        ptr = a_6a6490;
    } else {
        ptr = a_6a6430;
    }
    return ((uint32_t *)ptr)[2];
}

/* 0x46b300 */
uint32_t ObjUntyped::fn_46b300(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x46b300);
    void *ptr;
    if (arg_1 == -1) {
        ptr = a_6a6490;
    } else {
        ptr = a_6a6430;
    }
    return ((uint32_t *)ptr)[3];
}

/* 0x46b320 */
uint32_t ObjUntyped::fn_46b320(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x46b320);
    void *ptr;
    if (arg_1 == -1) {
        ptr = a_6a6490;
    } else {
        ptr = a_6a6430;
    }
    return ((uint32_t *)ptr)[5];
}

/* 0x46b340 */
uint32_t ObjUntyped::fn_46b340(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x46b340);
    void *ptr;
    if (arg_1 == -1) {
        ptr = a_6a6490;
    } else {
        ptr = a_6a6430;
    }
    return ((uint32_t *)ptr)[6];
}

/* 0x46b360 */
uint32_t ObjUntyped::fn_46b360(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x46b360);
    void *ptr;
    if (arg_1 == -1) {
        ptr = a_6a6490;
    } else {
        ptr = a_6a6430;
    }
    return ((uint32_t *)ptr)[4];
}

/* 0x46b380 */
uint32_t ObjUntyped::fn_46b380(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x46b380);
    void *ptr;
    if (arg_1 == -1) {
        ptr = a_6a6490;
    } else {
        ptr = a_6a6430;
    }
    return ((uint32_t *)ptr)[7];
}

/* 0x46b3a0 */
uint32_t ObjUntyped::fn_46b3a0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x46b3a0);
    void *ptr;
    if (arg_1 == -1) {
        ptr = a_6a6490;
    } else {
        ptr = a_6a6430;
    }
    return ((uint32_t *)ptr)[8];
}

/* 0x46b3c0 */
uint32_t ObjUntyped::fn_46b3c0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x46b3c0);
    void *target;
    if (arg_1 == -1) {
        target = a_6a6490;
    } else {
        target = a_6a6430;
    }
    return ((uint32_t *)target)[9];
}

/* 0x46b3e0 */
uint32_t AM_FASTCALL CheckNewPlayer(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x46b3e0);
    const char *name = g_playerNames[arg_1];
    char buf[0x14];
    if (strcmp(name, s_4bd368) == 0)
        return 0;
    lib_sprintf(buf, s_4b2d7c, name, (int32_t)(arg_2 & 0xffff));
    return File_IsMissing(buf) == 0;
}

/* 0x46b470 */
int32_t ObjUntyped::Table6a63e8_ContainsStringIgnoreCase(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x46b470);
    int32_t edi = 0;
    char *esi = (char *)a_6a63e8;

    while (1) {
        if ((uint32_t)esi >= (uint32_t)a_6a6430) {
            break;
        }
        if (lib_stricmp((void *)esi, (void *)arg_1) == 0) {
            edi = 1;
            break;
        }
        esi += 0x12;
    }

    return edi;
}

/* 0x46b4b0 */
uint32_t ObjUntyped::Table6a63e8_ClearEntryMatchingString(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x46b4b0);

    uint32_t loc_0;
    loc_0 = 0;
    uint8_t * edi;
    edi = (uint8_t *)g_playerNames;
    const uint8_t *end = (const uint8_t *)a_6a6430;
    uint32_t found;
    found = 0;

    while (edi < end) {
        const uint8_t *str = (const uint8_t *)arg_1;
        const uint8_t *row = edi;

        while (1) {
            uint8_t str_byte;
            str_byte = str[0];
            uint8_t row_byte;
            row_byte = row[0];

            if (str_byte != row_byte) {
                goto	next_row;
            }

            if (str_byte == 0) {
                found = 1;
                goto	done;
            }

            uint8_t str_byte1;
            str_byte1 = str[1];
            uint8_t row_byte1;
            row_byte1 = row[1];

            if (str_byte1 != row_byte1) {
                goto	next_row;
            }

            if (str_byte1 == 0) {
                goto	done;
            }

            str += 2;
            row += 2;
        }

next_row:
        loc_0++;
        edi += 0x12;
    }

done:
    if (found) {
        uint32_t offset;
        offset = loc_0 * 9;
        ((uint8_t *)g_playerNames)[offset * 2] = 0;
    }

    return found;
}

/* 0x46b530 */
uint32_t Rec4fe4c0_SetBit0OnAllRecordsAndSubentries(void)
{
    AM_TRACE(0x46b530);
    uint32_t eax = g_campaignCount;
    uint32_t ebx = 0;
    uint32_t esi = 1;
    uint32_t edi = (uint32_t)a_4fe4c0;
    uint32_t ebp;

    if ((int32_t)eax <= 0) {
        g_campaignCount = 0xffffffff;
        return 0;
    }

    if ((int32_t)eax <= 0) {
        return 0;
    }

    do {
        uint32_t *pu_v1 = (uint32_t *)*(uint32_t *)edi;
        *pu_v1 |= esi;
        ebp = 0;
        if ((int32_t)pu_v1[0x34] > 0) {
            uint32_t *pu_v2 = pu_v1 + 0x35;
            do {
                *pu_v2 |= esi;
                ebp++;
                pu_v2[0x34] |= esi;
                pu_v2 += 0xfc;
            } while ((int32_t)ebp < (int32_t)pu_v1[0x34]);
        }
        ebx++;
        edi += 4;
    } while ((int32_t)ebx < (int32_t)g_campaignCount);

    return 0;
}

/* 0x46b5b0 */
uint32_t fn_46b5b0(void)
{
    AM_TRACE(0x46b5b0);
    return 0;
}
