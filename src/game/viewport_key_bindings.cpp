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

/* 0x46bac0 */
uint32_t Input_InstallBindingOverride(void)
{
    if (g_bindingOverrideActive == 0) {
        g_savedOverrideCenterX = g_committedViewportCenter;
        g_savedOverrideCenterY = g_committedViewportCenterY;
        g_savedBindingLists = (unsigned int)(g_activeBindingLists);
        g_activeBindingLists = (struct InputBinding ** )(g_overrideBindingLists);
        g_bindingOverrideActive = 1;
    }
    return 0;
}

/* 0x46bb00 */
uint32_t Input_RestoreBindingOverride(void)
{
    if (g_bindingOverrideActive) {
        g_activeBindingLists = (struct InputBinding **)g_savedBindingLists;
        Viewport_SetClampedCenter(g_savedOverrideCenterX, g_savedOverrideCenterY);
        g_bindingOverrideActive = 0;
    }
    return 0;
}

/* 0x46bb30 */
uint32_t AM_FASTCALL Viewport_SetOverrideCenter(uint16_t center_x, uint16_t center_y)
{
    if (g_bindingOverrideActive != 0) {
        return Viewport_SetClampedCenter(center_x, center_y);
    }
    return 0;
}

/* 0x46bb40 */
uint32_t ObjUntyped::Viewport_CenterOverrideOnSprite(void)
{
    uint32_t sprite_ptr = (uint32_t)this;

    if (g_bindingOverrideActive != 0) {
        g_overrideCenterSprite = sprite_ptr;
        return Viewport_CenterOnSprite((void *)sprite_ptr, 1, 0, 0);
    }
    return 0;
}

/* 0x46bb60 */
uint32_t AM_FASTCALL Viewport_ApplyOverrideCenterDelta(uint32_t point_x, uint32_t point_y, uint32_t unknown_unused_argument)
{
    uint32_t incoming_eax = 0;

    if (g_bindingOverrideActive != 0)
    {
        uint32_t (AM_FASTCALL *forward)(uint32_t, uint32_t) =
            (uint32_t (AM_FASTCALL *)(uint32_t, uint32_t))Viewport_ApplyCenterAndVerticalDelta;
        return forward(point_x, point_y);
    }

    return (incoming_eax & 0xffffff00u) | g_bindingOverrideActive;
}

/* 0x46bb80 */
uint32_t AM_STDCALL Event_ReturnFour(uint32_t unknown_unused_argument)
{
    return 0x4;
}

/* 0x46bb90 */
uint32_t ViewportKeyBindings_Nop1(void)
{
    return 0;
}

/* 0x46bba0 */
uint32_t ViewportKeyBindings_Nop2(void)
{
    return 0;
}

/* 0x46bbb0 */
uint32_t ViewportKeyBindings_Nop3(void)
{
    return 0;
}

/* 0x46bbc0 */
uint32_t ViewportKeyBindings_Nop4(void)
{
    return 0;
}
