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

#include "hybrid/138_cheat.h"

/* 0x46b840 */
uint32_t Cheat_Succumb_46b840(void)
{
    AM_TRACE(0x46b840);
    return ((struct ObjUntyped *)(1))->Script_FireArmyWinsEvent_424870();
}

/* 0x46b850 */
uint32_t Game_FireArmyWinsEventIfSubState1(void)
{
    AM_TRACE(0x46b850);
    if (((struct Game *)(g_game))->GameState_GetSubState() != 1) {
        return 0;
    }
    return ((struct ObjUntyped *)(0))->Script_FireArmyWinsEvent_424870();
}

/* 0x46b870 */
uint32_t FlipAllahMode_Cycle_46b870(void)
{
    AM_TRACE(0x46b870);
    uint8_t al = g_flipAllahMode;
    al++;
    if (al == 3) {
        al = 0;
    }
    g_flipAllahMode = al;
    if (g_4d3bb0 == 5) {
        int32_t eax = al;
        eax++;
        int32_t ecx = 3;
        int32_t edx = 0;
        if (eax >= 0) {
            edx = 0;
        } else {
            edx = -1;
        }
        int32_t quotient = eax / ecx;
        edx = eax % ecx;
        (void)quotient;
        lib_sprintf((char *)a_6a64e8, s_4d3bd8, ((void **)a_4d3bb8)[edx]);
    }
    if (al == 1) {
        int32_t i = 0;
        int32_t j = 0;
        while (i < g_4e30e8) {
            struct MapObject *rec = (struct MapObject *)(g_4e30ec + j);
            uint32_t u_v1 = rec->embedded_sprite;
            if ((u_v1 & 0x40000000) != 0) {
                rec->embedded_sprite = u_v1 ^ 0x40000000;
            }
            i++;
            j += 0xd0;
        }
        return 1;
    }
    return 0;
}

/* 0x46b8d0 */
uint32_t Counter4e3ab8_IncrementMod29_46b8d0(void)
{
    AM_TRACE(0x46b8d0);
    return Counter4e3ab8_IncrementMod29();
}

/* 0x46b8e0 */
uint32_t Cheat_Aeroballistic_46b8e0(void)
{
    AM_TRACE(0x46b8e0);
    return Army0_SetBytes42dTo42fTo3_448f60();
}

/* 0x46b8f0 */
uint32_t Cheat_Invulnerable_46b8f0(void)
{
    AM_TRACE(0x46b8f0);
    uint8_t cl = g_invulnerable;
    uint8_t al = (cl == 0);
    g_invulnerable = al;
    return al;
}

/* 0x46b910 */
uint32_t Cheat_Paralysis_46b910(void)
{
    AM_TRACE(0x46b910);
    uint8_t cl = g_cheatParalysis;
    uint8_t al = (cl == 0);
    g_cheatParalysis = al;
    return (uint32_t)al;
}

/* 0x46b930 */
uint32_t Flag4e3abc_Toggle(void)
{
    AM_TRACE(0x46b930);
    uint32_t val = g_4e3abc;
    uint32_t result = (val == 0);
    g_4e3abc = result;
    return result;
}

/* 0x46b950 */
uint32_t Cheat_Pyromancer_46b950(void)
{
    AM_TRACE(0x46b950);
    uint32_t ecx = g_4e3abc;
    uint32_t eax = 0;
    if (ecx == 0) {
        eax = 1;
    }
    g_4e3ab8 = 5;
    g_4e3abc = eax;
    return eax;
}

/* 0x46b970 */
uint32_t Cheat_Telekinetic_46b970(void)
{
    struct Point16 point;
    struct Obj4490d0 *obj;
    uint32_t packed_point;
    int32_t cell;
    uint32_t result;

    AM_TRACE(0x46b970);
    point.x = (uint16_t)g_4fe3e8_x;
    point.y = (uint16_t)g_4fe3ec_y;
    ((struct Point16 *)(&point))->Vec2s16_AddOffsetFrom4e2de8();

    cell = ((int16_t)point.y >> 4) * g_4e368c +
           ((int16_t)point.x >> 4);
    result = ((struct ObjUntyped *)(cell))->Map_IsCellAtLeast0fOrVehicleBlocked();
    if (result != 0U)
        return result;

    obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    packed_point = (uint16_t)point.x | ((uint32_t)(uint16_t)point.y << 16);
    return Cheat_Telekinetic_SetViewportCenter_448a90(obj, packed_point, (uint16_t)point.y);
}

/* 0x46b9e0 */
uint32_t Obj4490d0_SetField0x280Shorts0xc0xeToFFFF_46b9e0(void)
{
    AM_TRACE(0x46b9e0);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    struct Obj4490d0 *ptr = (struct Obj4490d0 *)obj->weapon_slots[1];
    if (ptr != 0) {
        ptr->field_0x00c = 0xffff;
        ptr->field_0x000 = 0xffff;
    }
    return 0;
}

/* 0x46ba10 */
uint32_t Cheat_Kahuna_46ba10(void)
{
    AM_TRACE(0x46ba10);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    uint8_t al = g_4e2e30;
    uint8_t dl = g_invulnerable;
    g_4e3ab8 = 5;
    uint8_t cl = (al == 0);
    g_4e2e30 = cl;
    uint8_t al2 = (dl == 0);
    g_invulnerable = al2;
    g_4e2e80 = cl;
    uint32_t edx = g_4e3abc;
    uint8_t cl2 = (edx == 0);
    g_flipAllahMode = cl;
    g_4e3abc = cl2;
    if (cl) {
        return 0;
    }
    return 0;
}
