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
    struct Control **table = g_controls;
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
        return (char *)(g_illegalColorName);
    }
    switch (colour_index) {
    case 0:
        return (char *)(g_transparentColorName);
    case 1:
        return (char *)(g_darkRedColorName);
    case 2:
        return (char *)(g_darkGreenColorName);
    case 3:
        return (char *)(g_brownColorName);
    case 4:
        return (char *)(g_darkBlueColorName);
    case 5:
        return (char *)(g_darkMagentaColorName);
    case 6:
        return (char *)(g_darkCyanColorName);
    case 7:
        return (char *)(g_greyColorName);
    case 8:
        return (char *)(g_darkGreyColorName);
    case 9:
        return (char *)(g_redColorName);
    case 10:
        return (char *)(g_greenColorName);
    case 0xb:
        return (char *)(g_yellowColorName);
    case 0xc:
        return (char *)(g_blueColorName);
    case 0xd:
        return (char *)(g_magentaColorName);
    case 0xe:
        return (char *)(g_cyanColorName);
    case 0xf:
        return (char *)(g_whiteColorName);
    case 0x10:
        return (char *)(g_blackColorName);
    default:
        return (char *)(g_illegalColorName);
    }
}

/* 0x460a60 */
uint32_t Color_GetDarkMagentaName(void)
{
    return (uint32_t)g_darkMagentaColorName;
}

/* 0x460a90 */
uint32_t Color_GetMagentaName(void)
{
    return (uint32_t)g_magentaColorName;
}
