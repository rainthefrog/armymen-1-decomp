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

#include "hybrid/092_name.h"

/* 0x446710 */
AM_THISCALL uint32_t Vehicle_GetTypeName(int32_t arg_1)
{
    AM_TRACE(0x446710);
    return ((uint32_t *)a_4bd06c)[arg_1 * 2];
}

/* 0x446720 */
AM_THISCALL void * UnitType_Name(int32_t arg_1)
{
    AM_TRACE(0x446720);
    if (arg_1 < 8) {
        return ((void **)a_4bd620)[arg_1];
    }
    return (void *)g_4bd640;
}

/* 0x446740 */
AM_THISCALL uint32_t TrooperType_Name(int32_t arg_1)
{
    AM_TRACE(0x446740);
    if (arg_1 < 8) {
        return *(uint32_t *)((char *)a_4bd648 + arg_1 * 4);
    }
    return g_4bd668;
}

/* 0x446760 */
AM_THISCALL char * GetWeaponString_446760(uint32_t arg_1)
{
    AM_TRACE(0x446760);
    uint32_t idx = arg_1 - 1;
    if (idx > 0x14) {
        return (char *)(s_4bdcd8);
    }
    switch (idx) {
    case 0:
        return (char *)(s_4bdd88);
    case 1:
        return (char *)(s_4bdd48);
    case 2:
        return (char *)(s_4bdd50);
    case 3:
        return (char *)(s_4bdd40);
    case 4:
        return (char *)(s_4bdd38);
    case 5:
        return (char *)(s_4bdd28);
    case 6:
        return (char *)(s_4bdd74);
    case 7:
        return (char *)(s_4bdd60);
    case 8:
        return (char *)(s_4bdd20);
    case 9:
        return (char *)(s_4bdd14);
    case 0xa:
        return (char *)(s_4bdcf0);
    case 0xb:
        return (char *)(s_4bdc40);
    case 0xc:
        return (char *)(s_4bdcf8);
    case 0x14:
        return (char *)(s_4bdd04);
    case 0x15:
        return (char *)(s_4bdce4);
    default:
        return (char *)(s_4bdcd8);
    }
}

/* 0x446830 */
AM_THISCALL uint32_t Item_GetName(struct ArmyItem *item)
{
    AM_TRACE(0x446830);
    if (item == NULL) {
        return (uint32_t)s_4bdd9c;
    }

    uint32_t packed = item->unit_type;
    uint32_t kind = (((uint32_t)((int32_t)packed >> 0x16)) & 0xf) - 1;
    switch (kind) {
    case 0:
        return (uint32_t)s_4bddb8;
    case 1:
        return Item_FormatName(item);
    case 2:
        return Vehicle_GetTypeName((int32_t)((((int32_t)packed >> 0x10) & 0x3f) - 1));
    case 4:
        return TrooperType_Name((int32_t)((((int32_t)packed >> 0x10) & 0x3f) - 1));
    case 5:
        return (uint32_t)s_4bdca0;
    case 6:
    case 7:
    case 8: {
        uint32_t idx = (packed & 0x3f0000) >> 0x10;
        return ((uint32_t *)a_4bd66c)[idx];
    }
    case 3:
    default:
        return (uint32_t)s_4bdda4;
    }
}
