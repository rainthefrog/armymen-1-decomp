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

#include "hybrid/084_obj_slots.h"

/* 0x441ad0 */
uint32_t ObjUntyped::CallSetG69195cIfKind2Owner1_441ad0(int32_t arg_2)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x441ad0);
    int *pi_v1;
    int32_t i_v2;

    pi_v1 = *(int **)(*(int **)(arg_2 + arg_1 * 4) - 4);
    if (pi_v1 != NULL) {
        i_v2 = *pi_v1;
        if (((i_v2 >> 0x16) & 0xf) == 2) {
            if (((i_v2 >> 0x1a) & 7) == 1) {
                ((struct ObjUntyped *)(i_v2))->ArmySelection_SetG69195c_441b10();
            }
        }
    }
    return 0;
}

/* 0x441b10 */
uint32_t ObjUntyped::ArmySelection_SetG69195c_441b10(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x441b10);
    if (arg_1 == 0) {
        ArmySelection_ResetG69195c_441b30();
    }
    g_69195c = arg_1;
    return 0;
}

/* 0x441b30 */
uint32_t ArmySelection_ResetG69195c_441b30(void)
{
    AM_TRACE(0x441b30);
    g_69195c = 0;
    return 0;
}

/* 0x441b40 */
uint32_t ArmySelection_SelectNextEligible(void)
{
    AM_TRACE(0x441b40);
    uint32_t ecx = g_69195c;
    uint32_t eax = ((struct ObjUntyped *)(ecx))->ArmyRecords_FindNextEligibleWrapping();
    if (eax == 0) {
        return 0;
    }
    ecx = eax;
    return ((struct ObjUntyped *)(ecx))->ArmySelection_SetG69195c_441b10();
}

/* 0x441b60 */
uint32_t Army_SelectWeaponSlot0_ClearGlobals6969e0(void)
{
    AM_TRACE(0x441b60);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    SetCurrentWeapon((struct Obj4490d0 *)((int32_t)obj), 0);
    return Globals6969e0_Clear();
}

/* 0x441b80 */
uint32_t Army_SetCurrentWeaponAndClearGlobals6969e0_441b80(void)
{
    AM_TRACE(0x441b80);
    struct Obj4490d0 *var_441b80 = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (var_441b80->vehicle == 0) {
        SetCurrentWeapon(var_441b80, 1);
        Globals6969e0_Clear();
    }
    return 0;
}

/* 0x441bb0 */
uint32_t Army_SetCurrentWeapon2_441bb0(void)
{
    AM_TRACE(0x441bb0);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();

    if (obj->vehicle != NULL)
        return (uint32_t)(uintptr_t)obj;

    SetCurrentWeapon(obj, 2);
    return Globals6969e0_Clear();
}

/* 0x441be0 */
uint32_t ObjUntyped::ObjSlots_ExchangeG6968b8WithSlot_441be0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x441be0);
    if (g_4b8a88 == 0x2) {
        uint32_t val = ((uint32_t *)a_696aa8)[arg_1];
        uint32_t temp = g_6968b8;
        ((uint32_t *)a_696aa8)[arg_1] = temp;
        g_6968b8 = val;
        if (val == 0) {
            ((struct ObjUntyped *)(1))->Control_Scroll_Toggle_43f6c0();
        }
    } else {
        g_6968b8 = ((uint32_t *)a_696aa8)[arg_1];
        if (g_6968b8 != 0) {
            ((uint32_t *)a_696aa8)[arg_1] = 0;
            ObjSlots_SelectSlotByG6968b8KindAndTypeAndSetState2_43f740();
        }
    }
    return 0;
}

/* 0x441c40 */
uint32_t ObjSlots_SelectSlot0_441c40(void)
{
    AM_TRACE(0x441c40);
    return ((struct ObjUntyped *)(0))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
}

/* 0x441c50 */
uint32_t ObjSlots_SelectSlot1_441c50(void)
{
    AM_TRACE(0x441c50);
    return ((struct ObjUntyped *)(1))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
}

/* 0x441c60 */
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441c60(void)
{
    AM_TRACE(0x441c60);
    return ((struct ObjUntyped *)(2))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
}

/* 0x441c70 */
uint32_t ObjSlots_SelectSlot3_441c70(void)
{
    AM_TRACE(0x441c70);
    return ((struct ObjUntyped *)(3))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
}

/* 0x441c80 */
uint32_t ObjSlots_SelectSlot4_441c80(void)
{
    AM_TRACE(0x441c80);
    return ((struct ObjUntyped *)(4))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
}

/* 0x441c90 */
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441c90(void)
{
    AM_TRACE(0x441c90);
    return ((struct ObjUntyped *)(5))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
}

/* 0x441ca0 */
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441ca0(void)
{
    AM_TRACE(0x441ca0);
    return ((struct ObjUntyped *)(6))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
}

/* 0x441cb0 */
uint32_t ObjSlots_ExchangeSlot7_441cb0(void)
{
    AM_TRACE(0x441cb0);
    return ((struct ObjUntyped *)(7))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
}

/* 0x441cc0 */
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441cc0(void)
{
    AM_TRACE(0x441cc0);
    ((struct ObjUntyped *)(8))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
    return 0;
}

/* 0x441cd0 */
uint32_t ExchangeSlot9_441cd0(void)
{
    AM_TRACE(0x441cd0);
    return ((struct ObjUntyped *)(9))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
}

/* 0x441ce0 */
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441ce0(void)
{
    AM_TRACE(0x441ce0);
    ((struct ObjUntyped *)(0xa))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
    return 0;
}

/* 0x441cf0 */
uint32_t ObjSlots_SelectSlot0xb_441cf0(void)
{
    AM_TRACE(0x441cf0);
    ((struct ObjUntyped *)(0xb))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
    return 0;
}

/* 0x441d00 */
uint32_t ObjSlots_SelectSlot0xc_441d00(void)
{
    AM_TRACE(0x441d00);
    return ((struct ObjUntyped *)(0xc))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
}

/* 0x441d10 */
uint32_t ObjSlots_ExchangeSlot0xd_441d10(void)
{
    AM_TRACE(0x441d10);
    ((struct ObjUntyped *)(0xd))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
    return 0;
}

/* 0x441d20 */
uint32_t ExchangeSlot14_441d20(void)
{
    AM_TRACE(0x441d20);
    return ((struct ObjUntyped *)(0xe))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
}

/* 0x441d30 */
uint32_t ObjSlots_SelectSlot0xf_441d30(void)
{
    AM_TRACE(0x441d30);
    return ((struct ObjUntyped *)(0xf))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
}

/* 0x441d40 */
uint32_t ObjSlots_SelectSlot0x10_441d40(void)
{
    AM_TRACE(0x441d40);
    return ((struct ObjUntyped *)(0x10))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
}

/* 0x441d50 */
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441d50(void)
{
    AM_TRACE(0x441d50);
    return ((struct ObjUntyped *)(0x11))->ObjSlots_ExchangeG6968b8WithSlot_441be0();
}

/* 0x441d60 */
uint32_t Nop_441d60(void)
{
    AM_TRACE(0x441d60);
    return 0;
}
