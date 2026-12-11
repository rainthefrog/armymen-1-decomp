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

#include "hybrid/117_misc_4609f0.h"

/* 0x4609f0 */
uint32_t Arr6a5058_ForEachCall460a20(void)
{
    AM_TRACE(0x4609f0);
    int32_t count = g_playerListCount;
    if (count <= 0) {
        return 0;
    }
    struct Obj6a5050 **table = a_6a5058;
    int32_t i = 0;
    do {
        Obj_FirstDwordBit0_460a20();
        i++;
        table++;
    } while (i < count);
    return 0;
}

/* 0x460a20 */
uint32_t Obj_FirstDwordBit0_460a20(void)
{
    AM_TRACE(0x460a20);
    return 0;
}

/* 0x460a30 */
char * ObjUntyped::SBTN_GetString_460a30(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x460a30);
    if (arg_1 > 0x10) {
        return (char *)(s_4cff9c);
    }
    switch (arg_1) {
    case 0:
        return (char *)(s_4d007c);
    case 1:
        return (char *)(s_4d0064);
    case 2:
        return (char *)(s_4d0054);
    case 3:
        return (char *)(s_4d0048);
    case 4:
        return (char *)(s_4d0038);
    case 5:
        return (char *)(s_4d0028);
    case 6:
        return (char *)(s_4d0018);
    case 7:
        return (char *)(s_4d000c);
    case 8:
        return (char *)(s_4cfffc);
    case 9:
        return (char *)(s_4cfff0);
    case 10:
        return (char *)(s_4cffe4);
    case 0xb:
        return (char *)(s_4cffd8);
    case 0xc:
        return (char *)(s_4cffcc);
    case 0xd:
        return (char *)(s_4cffbc);
    case 0xe:
        return (char *)(s_4cffb0);
    case 0xf:
        return (char *)(s_4cffa4);
    case 0x10:
        return (char *)(s_4d0070);
    default:
        return (char *)(s_4cff9c);
    }
}
