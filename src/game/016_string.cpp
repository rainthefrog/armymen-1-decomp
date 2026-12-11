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

#include "hybrid/016_string.h"

/* 0x40e730 */
void AM_FASTCALL StrSlots_Set_40e730(const char *text, int32_t slot)
{
    AM_TRACE(0x40e730);
    if (g_4e2ef8_strs[slot] == NULL)
        g_4e2ef8_strs[slot] = (char *)lib_malloc(0x40);
    if (g_4e2ef8_strs[slot] != NULL)
        strcpy(g_4e2ef8_strs[slot], text);
    g_4e3688 = slot + 1;
}

/* 0x40e790 */
uint32_t CopyToNames_40e790(void)
{
    AM_TRACE(0x40e790);

    uint32_t eax = g_4e3688;

    memcpy(g_4e35bc_names, g_4e2ef8_strs, 64);

    g_4e35b8_count = eax;

    return eax;
}

/* 0x40e7b0 */
uint32_t StrSlots_FreeAll_40e7b0(void)
{
    AM_TRACE(0x40e7b0);
    uint32_t *slot = (uint32_t *)a_4e2ef8;
    uint32_t *end = (uint32_t *)a_4e2f38;

    do {
        if (*slot != 0) {
            lib_free((void *)(uintptr_t)*slot);
        }
        *slot = 0;
        ++slot;
    } while (slot < end);

    g_4e3688 = 0;
    return 0;
}

/* 0x40e7f0 */
uint32_t ObjUntyped::File_ComputeDwordXorChecksum(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x40e7f0);
    uint32_t loc_4;
    uint32_t result;
    uint32_t file_handle;
    int read_count;

    result = 0;
    file_handle = lib_fopen((uint32_t)a_4abaf8, arg_1);
    if (file_handle != 0) {
        read_count = lib_fread((uint32_t)&loc_4, 4, 1, file_handle);
        while (read_count != 0) {
            result = result ^ loc_4;
            read_count = lib_fread((uint32_t)&loc_4, 4, 1, file_handle);
        }
        if (file_handle != 0) {
            lib_fclose(file_handle);
        }
    }
    return result;
}

/* 0x40e850 */
uint32_t ObjUntyped::File_ChecksumOfNamePlus_1txt(void)
{
    char * arg_1 = (char *)this;
    AM_TRACE(0x40e850);
    char local_buf[0x100];
    char *src;
    char *dst;
    uint32_t len;
    char *suffix;
    uint32_t suffix_len;

    len = 0xffffffff;
    src = arg_1;
    do {
        if (len == 0) break;
        len--;
        src++;
    } while (*src != '\0');
    len = ~len;

    dst = local_buf;
    src = arg_1;
    for (uint32_t n = len >> 2; n > 0; n--) {
        *(uint32_t *)dst = *(uint32_t *)src;
        src += 4;
        dst += 4;
    }
    for (uint32_t n = len & 3; n > 0; n--) {
        *dst++ = *src++;
    }

    suffix = (char *)s_4b046c;
    suffix_len = 0xffffffff;
    do {
        if (suffix_len == 0) break;
        suffix_len--;
        suffix++;
    } while (*suffix != '\0');
    suffix_len = ~suffix_len;

    dst = local_buf + len - 1;
    src = suffix;
    for (uint32_t n = suffix_len >> 2; n > 0; n--) {
        *(uint32_t *)dst = *(uint32_t *)src;
        src += 4;
        dst += 4;
    }
    for (uint32_t n = suffix_len & 3; n > 0; n--) {
        *dst++ = *src++;
    }

    return ((struct ObjUntyped *)((uint32_t)local_buf))->File_ComputeDwordXorChecksum();
}

/* 0x40e8c0 */
uint32_t ObjUntyped::DirectDraw_ErrorString(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x40e8c0);
    if (arg_1 < -0x7fffbffa) {
        if (arg_1 == -0x7fffbffb) {
            return (uint32_t)s_4b1e48;
        }
        if (arg_1 == -0x7fffbfff) {
            return (uint32_t)s_4b1e5c;
        }
    } else if (arg_1 < -0x7ff8ffa8) {
        if (arg_1 == -0x7ff8ffa9) {
            return (uint32_t)s_4b1dbc;
        }
        if (arg_1 == -0x7ff8fff2) {
            return (uint32_t)s_4b1e04;
        }
    } else if (arg_1 < -0x7789fff5) {
        if (arg_1 == -0x7789fff6) {
            return (uint32_t)s_4b1d58;
        }
        if (arg_1 == -0x7789fffb) {
            return (uint32_t)s_4b1d94;
        }
    } else if (arg_1 < -0x7789ffd7) {
        if (arg_1 == -0x7789ffd8) {
            return (uint32_t)s_4b1cf0;
        }
        if (arg_1 == -0x7789ffec) {
            return (uint32_t)s_4b1d18;
        }
    } else if (arg_1 < -0x7789ffa5) {
        if (arg_1 == -0x7789ffa6) {
            return (uint32_t)s_4b1c64;
        }
        if (arg_1 == -0x7789ffc9) {
            return (uint32_t)s_4b1ca8;
        }
    } else if (arg_1 < -0x7789ff9b) {
        if (arg_1 == -0x7789ff9c) {
            return (uint32_t)s_4b1bcc;
        }
        if (arg_1 == -0x7789ffa1) {
            return (uint32_t)s_4b1c10;
        }
    } else if (arg_1 < -0x7789ff87) {
        if (arg_1 == -0x7789ff88) {
            return (uint32_t)s_4b1b64;
        }
        if (arg_1 == -0x7789ff92) {
            return (uint32_t)s_4b1b98;
        }
    } else if (arg_1 < -0x7789ff6e) {
        if (arg_1 == -0x7789ff6f) {
            return (uint32_t)s_4b1af0;
        }
        if (arg_1 == -0x7789ff7e) {
            return (uint32_t)s_4b1b1c;
        }
    } else if (arg_1 < -0x7789ff5f) {
        if (arg_1 == -0x7789ff60) {
            return (uint32_t)s_4b1a7c;
        }
        if (arg_1 == -0x7789ff6a) {
            return (uint32_t)s_4b1acc;
        }
    } else if (arg_1 < -0x7789ff4b) {
        if (arg_1 == -0x7789ff4c) {
            return (uint32_t)s_4b19f4;
        }
        if (arg_1 == -0x7789ff56) {
            return (uint32_t)s_4b1a60;
        }
    } else if (arg_1 < -0x7789ff2d) {
        if (arg_1 == -0x7789ff2e) {
            return (uint32_t)s_4b1974;
        }
        if (arg_1 == -0x7789ff33) {
            return (uint32_t)s_4b19dc;
        }
    } else if (arg_1 < -0x7789ff28) {
        if (arg_1 == -0x7789ff29) {
            return (uint32_t)s_4b18ec;
        }
        if (arg_1 == -0x7789ff2c) {
            return (uint32_t)s_4b1918;
        }
    } else if (arg_1 < -0x7789ff1e) {
        if (arg_1 == -0x7789ff1f) {
            return (uint32_t)s_4b1814;
        }
        if (arg_1 == -0x7789ff24) {
            return (uint32_t)s_4b1884;
        }
    } else if (arg_1 < -0x7789ff0f) {
        if (arg_1 == -0x7789ff10) {
            return (uint32_t)s_4b17c8;
        }
        if (arg_1 == -0x7789ff1a) {
            return (uint32_t)s_4b17e4;
        }
    } else if (arg_1 < -0x7789ff00) {
        if (arg_1 == -0x7789ff01) {
            return (uint32_t)s_4b1750;
        }
        if (arg_1 == -0x7789ff06) {
            return (uint32_t)s_4b1770;
        }
    } else if (arg_1 < -0x7789fee7) {
        if (arg_1 == -0x7789fee8) {
            return (uint32_t)s_4b1680;
        }
        if (arg_1 == -0x7789fefc) {
            return (uint32_t)s_4b16f0;
        }
    } else if (arg_1 < -0x7789fec9) {
        if (arg_1 == -0x7789feca) {
            return (uint32_t)s_4b15c4;
        }
        if (arg_1 == -0x7789fede) {
            return (uint32_t)s_4b1620;
        }
    } else if (arg_1 < -0x7789feb5) {
        if (arg_1 == -0x7789feb6) {
            return (uint32_t)s_4b1418;
        }
        if (arg_1 == -0x7789fec4) {
            return (uint32_t)s_4b1480;
        }
        if (arg_1 == -0x7789fec3) {
            return (uint32_t)s_4b14ec;
        }
        if (arg_1 == -0x7789fec0) {
            return (uint32_t)s_4b1564;
        }
    } else if (arg_1 < -0x7789feab) {
        if (arg_1 == -0x7789feac) {
            return (uint32_t)s_4b1340;
        }
        if (arg_1 == -0x7789feb1) {
            return (uint32_t)s_4b13a0;
        }
    } else if (arg_1 < -0x7789fe97) {
        if (arg_1 == -0x7789fe98) {
            return (uint32_t)s_4b1270;
        }
        if (arg_1 == -0x7789fea2) {
            return (uint32_t)s_4b12c0;
        }
    } else if (arg_1 < -0x7789fe6f) {
        if (arg_1 == -0x7789fe70) {
            return (uint32_t)s_4b1168;
        }
        switch (arg_1) {
        case -0x7789fe84:
            return (uint32_t)s_4b1e04;
        case -0x7789fe82:
            return (uint32_t)s_4b123c;
        case -0x7789fe80:
            return (uint32_t)s_4b11fc;
        case -0x7789fe7d:
            return (uint32_t)s_4b1198;
        }
    } else if (arg_1 < -0x7789fe5b) {
        if (arg_1 == -0x7789fe5c) {
            return (uint32_t)s_4b10c4;
        }
        if (arg_1 == -0x7789fe66) {
            return (uint32_t)s_4b111c;
        }
    } else if (arg_1 < -0x7789fe47) {
        if (arg_1 == -0x7789fe48) {
            return (uint32_t)s_4b1024;
        }
        if (arg_1 == -0x7789fe52) {
            return (uint32_t)s_4b1060;
        }
    } else if (arg_1 < -0x7789fe33) {
        if (arg_1 == -0x7789fe34) {
            return (uint32_t)s_4b0f54;
        }
        if (arg_1 == -0x7789fe3e) {
            return (uint32_t)s_4b0f7c;
        }
    } else if (arg_1 < -0x7789fe1f) {
        if (arg_1 == -0x7789fe20) {
            return (uint32_t)s_4b0ecc;
        }
        if (arg_1 == -0x7789fe2a) {
            return (uint32_t)s_4b0f24;
        }
    } else if (arg_1 < -0x7789fe01) {
        if (arg_1 == -0x7789fe02) {
            return (uint32_t)s_4b0e64;
        }
        if (arg_1 == -0x7789fe16) {
            return (uint32_t)s_4b0e9c;
        }
    } else if (arg_1 < -0x7789fde6) {
        if (arg_1 == -0x7789fde7) {
            return (uint32_t)s_4b0dfc;
        }
        if (arg_1 == -0x7789fdf8) {
            return (uint32_t)s_4b0e1c;
        }
    } else if (arg_1 < -0x7789fdcf) {
        if (arg_1 == -0x7789fdd0) {
            return (uint32_t)s_4b0d40;
        }
        if (arg_1 == -0x7789fde4) {
            return (uint32_t)s_4b0d88;
        }
    } else if (arg_1 < 1) {
        if (arg_1 == 0) {
            return (uint32_t)s_4b0490;
        }
        switch (arg_1) {
        case -0x7789fdcf:
            return (uint32_t)s_4b09c4;
        case -0x7789fdce:
            return (uint32_t)s_4b0bac;
        case -0x7789fdcd:
            return (uint32_t)s_4b0858;
        case -0x7789fdcc:
            return (uint32_t)s_4b0524;
        case -0x7789fdcb:
            return (uint32_t)s_4b0834;
        case -0x7789fdca:
            return (uint32_t)s_4b04ec;
        case -0x7789fdc9:
            return (uint32_t)s_4b0c08;
        case -0x7789fdc8:
            return (uint32_t)s_4b090c;
        case -0x7789fdc7:
            return (uint32_t)s_4b07cc;
        case -0x7789fdc6:
            return (uint32_t)s_4b0a68;
        case -0x7789fdc5:
            return (uint32_t)s_4b0ad8;
        case -0x7789fdc4:
            return (uint32_t)s_4b0718;
        case -0x7789fdc3:
            return (uint32_t)s_4b06e4;
        case -0x7789fdc2:
            return (uint32_t)s_4b0ce4;
        case -0x7789fdc1:
            return (uint32_t)s_4b093c;
        case -0x7789fdc0:
            return (uint32_t)s_4b08c0;
        case -0x7789fdbf:
            return (uint32_t)s_4b055c;
        case -0x7789fdbe:
            return (uint32_t)s_4b0748;
        case -0x7789fdbd:
            return (uint32_t)s_4b095c;
        case -0x7789fdbb:
            return (uint32_t)s_4b0b54;
        case -0x7789fdba:
            return (uint32_t)s_4b0658;
        case -0x7789fdb9:
            return (uint32_t)s_4b0c68;
        case -0x7789fdb8:
            return (uint32_t)s_4b05d8;
        case -0x7789fdb7:
            return (uint32_t)s_4b0cbc;
        case -0x7789fdb6:
            return (uint32_t)s_4b08e0;
        case -0x7789fdb5:
            return (uint32_t)s_4b049c;
        case -0x7789fdb4:
            return (uint32_t)s_4b0a18;
        case -0x7789fdb3:
            return (uint32_t)s_4b05a0;
        }
    }
    return (uint32_t)s_4b0474;
}

/* 0x40ee30 */
char * ObjUntyped::DirectSound_ErrorString(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x40ee30);
    if (arg_1 > -0x7ffbfeef) {
        if (arg_1 == -0x7ff8ffa9) {
            return (char *)s_4b20e4;
        }
        if (arg_1 == -0x7ff8fff2) {
            return (char *)s_4b2120;
        }
    } else {
        if (arg_1 == -0x7ffbfef0) {
            return (char *)s_4b2180;
        }
        if (arg_1 == -0x7fffbfff) {
            return (char *)s_4b21a8;
        }
        if (arg_1 == -0x7fffbffe) {
            return (char *)s_4b21d8;
        }
        if (arg_1 == -0x7fffbffb) {
            return (char *)s_4b2204;
        }
    }
    int32_t tmp = arg_1 + 0x7787fff6;
    if (tmp > 0xa0) {
        return (char *)s_4b0474;
    }
    switch (arg_1) {
        case -0x7787fff6:
            return (char *)s_4b207c;
        case -0x7787ffe2:
            return (char *)s_4b1fa8;
        case -0x7787ffce:
            return (char *)s_4b1f68;
        case -0x7787ffba:
            return (char *)s_4b1ef0;
        case -0x7787ff9c:
            return (char *)s_4b202c;
        case -0x7787ff88:
            return (char *)s_4b1f40;
        case -0x7787ff7e:
            return (char *)s_4b2058;
        case -0x7787ff6a:
            return (char *)s_4b1ff8;
        case -0x7787ff56:
            return (char *)s_4b1e74;
        default:
            return (char *)s_4b0474;
    }
}

/* 0x40eec0 */
uint32_t DirectSound_ErrorString_ControlNotAvailableCase_40eec0(void)
{
    AM_TRACE(0x40eec0);
    return (uint32_t)s_4b1fa8;
}

/* 0x40efb0 */
char * ObjUntyped::Errno_ErrorString(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x40efb0);
    uint32_t idx = arg_1 - 2;
    if (idx > 0x22) {
        return (char *)(s_4b0474);
    }
    switch (idx) {
    case 0:  return (char *)(s_4b22bc);
    case 5:  return (char *)(s_4b23e0);
    case 6:  return (char *)(s_4b22a4);
    case 7:  return (char *)(s_4b2368);
    case 8:  return (char *)(s_4b2350);
    case 9:  return (char *)(s_4b237c);
    case 10: return (char *)(s_4b228c);
    case 11: return (char *)(s_4b23c8);
    case 15: return (char *)(s_4b2308);
    case 16: return (char *)(s_4b2244);
    case 20: return (char *)(s_4b22f4);
    case 22: return (char *)(s_4b22dc);
    case 26: return (char *)(s_4b2270);
    case 31: return (char *)(s_4b2318);
    case 32: return (char *)(s_4b225c);
    case 34: return (char *)(s_4b232c);
    default: return (char *)(s_4b0474);
    }
}

/* 0x40f0a0 */
char * ObjUntyped::DirectInput_ErrorString(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x40f0a0);
    if (arg_1 < -0x7ffbfeef) {
        if (arg_1 == -0x7ffbfef0) {
            return (char *)(s_4b2734);
        }
        if (arg_1 == -0x7fffbfff) {
            return (char *)(s_4b2760);
        }
        if (arg_1 == -0x7fffbffe) {
            return (char *)(s_4b2794);
        }
        if (arg_1 == -0x7fffbffb) {
            return (char *)(s_4b27d0);
        }
    } else if (arg_1 < -0x7ff8fffd) {
        if (arg_1 == -0x7ff8fffe) {
            return (char *)(s_4b26c8);
        }
        if (arg_1 == -0x7ffbfeac) {
            return (char *)(s_4b26f0);
        }
    } else if (arg_1 < -0x7ff8fff1) {
        if (arg_1 == -0x7ff8fff2) {
            return (char *)(s_4b2618);
        }
        if (arg_1 == -0x7ff8fffb) {
            return (char *)(s_4b2678);
        }
    } else if (arg_1 < -0x7ff8ffe1) {
        if (arg_1 == -0x7ff8ffe2) {
            return (char *)(s_4b25ac);
        }
        if (arg_1 == -0x7ff8ffeb) {
            return (char *)(s_4b25f0);
        }
    } else if (arg_1 < -0x7ff8ff88) {
        if (arg_1 == -0x7ff8ff89) {
            return (char *)(s_4b2528);
        }
        if (arg_1 == -0x7ff8ffa9) {
            return (char *)(s_4b2570);
        }
    } else if (arg_1 < -0x7ff8fb81) {
        if (arg_1 == -0x7ff8fb82) {
            return (char *)(s_4b24a8);
        }
        if (arg_1 == -0x7ff8ff56) {
            return (char *)(s_4b24e4);
        }
    } else if (arg_1 < -0x7ff8fb20) {
        if (arg_1 == -0x7ff8fb21) {
            return (char *)(s_4b1d94);
        }
        if (arg_1 == -0x7ff8fb7f) {
            return (char *)(s_4b2454);
        }
    } else {
        if (arg_1 == 0) {
            return (char *)(s_4b0490);
        }
        if (arg_1 == 1) {
            return (char *)(s_4b23fc);
        }
        if (arg_1 == 2) {
            return (char *)(s_4b2430);
        }
    }
    return (char *)(s_4b0474);
}
