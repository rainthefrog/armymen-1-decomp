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

#include "hybrid/139_viewport_2.h"

/* 0x46bac0 */
uint32_t KeyBindings_InstallListOnce_46bac0(void)
{
    AM_TRACE(0x46bac0);
    if (g_6a659c == 0) {
        g_6a6590 = g_4e304c;
        g_6a6594 = g_4e304e;
        g_savedKeyBindings = (unsigned int)(g_key_bindings);
        g_key_bindings = (struct KeyBinding ** )(a_4d3bf8);
        g_6a659c = 1;
    }
    return 0;
}

/* 0x46bb00 */
uint32_t Viewport_SetCenterClampedFromG6a6590If6a659c_46bb00(void)
{
    AM_TRACE(0x46bb00);
    if (g_6a659c) {
        g_key_bindings = (struct KeyBinding **)g_savedKeyBindings;
        Viewport_SetCenterClamped(g_6a6590, g_6a6594);
        g_6a659c = 0;
    }
    return 0;
}

/* 0x46bb30 */
uint32_t AM_FASTCALL Viewport_SetCenterClampedIfG6a659c_46bb30(uint16_t arg_1, uint16_t arg_2)
{
    AM_TRACE(0x46bb30);
    if (g_6a659c != 0) {
        return Viewport_SetCenterClamped(arg_1, arg_2);
    }
    return 0;
}

/* 0x46bb40 */
uint32_t ObjUntyped::Viewport_StoreArgAndSetCenterFromObj_46bb40(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x46bb40);

    if (g_6a659c != 0) {
        g_6a6598 = arg_1;
        return Viewport_SetCenterFromObj_40e520((void *)arg_1, 1, 0, 0);
    }
    return 0;
}

/* 0x46bb60 */
uint32_t AM_FASTCALL MousePoint_AddDeltaClampedIf_g_6a659c_46bb60(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3)
{
    uint32_t incoming_eax = 0;

    AM_TRACE(0x46bb60);

    if (g_6a659c != 0)
    {
        uint32_t (AM_FASTCALL *forward)(uint32_t, uint32_t) =
            (uint32_t (AM_FASTCALL *)(uint32_t, uint32_t))MousePoint_AddDeltaClamped_40e2b0;
        return forward(arg_1, arg_2);
    }

    return (incoming_eax & 0xffffff00u) | g_6a659c;
}

/* 0x46bb80 */
uint32_t AM_STDCALL fn_46bb80(uint32_t arg_1)
{
    AM_TRACE(0x46bb80);
    return 0x4;
}

/* 0x46bb90 */
uint32_t Nop_46bb90(void)
{
    AM_TRACE(0x46bb90);
    return 0;
}

/* 0x46bba0 */
uint32_t Nop_46bba0(void)
{
    AM_TRACE(0x46bba0);
    return 0;
}

/* 0x46bbb0 */
uint32_t Nop_46bbb0(void)
{
    AM_TRACE(0x46bbb0);
    return 0;
}

/* 0x46bbc0 */
uint32_t Nop_46bbc0(void)
{
    AM_TRACE(0x46bbc0);
    return 0;
}
