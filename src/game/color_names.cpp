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

/* 0x4609f0 */
uint32_t Arr6a5058_ForEachCall460a20(void)
{
    int32_t control_count = g_controlCount;
    if (control_count <= 0) {
        return 0;
    }
    struct Control **table = a_6a5058;
    int32_t control_index = 0;
    do {
        Obj_FirstDwordBit0();
        control_index++;
        table++;
    } while (control_index < control_count);
    return 0;
}

/* 0x460a20 */
uint32_t Obj_FirstDwordBit0(void)
{
    return 0;
}

/* 0x460a30 */
char * ObjUntyped::Color_GetName(void)
{
    uint32_t colour_index = (uint32_t)this;
    if (colour_index > 0x10) {
        return (char *)(s_4cff9c);
    }
    switch (colour_index) {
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

/* 0x460a60 */
uint32_t Color_GetDarkMagentaName(void)
{
    return (uint32_t)s_4d0028;
}

/* 0x460a90 */
uint32_t Color_GetMagentaName(void)
{
    return (uint32_t)s_4cffbc;
}
