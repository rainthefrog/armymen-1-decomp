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

#include "hybrid/053_misc_427d40.h"

/* 0x427d40 */
int32_t Vehicle::Obj416430_GetField0xbe_427d40(void)
{
    struct Vehicle * self_ = this;
    AM_TRACE(0x427d40);
    return (int16_t)self_->forward_speed_limit;
}

/* 0x427d50 */
uint32_t Vehicle::CalcAngleDeltaFlags_427d50(uint32_t arg_2)
{
    struct Vehicle * self = this;
    AM_TRACE(0x427d50);
    union {
        uint32_t packed;
        int16_t point[2];
    } destination;
    int16_t angle;
    int32_t delta;
    uint32_t flags = 0;

    destination.packed = arg_2;
    angle = (int16_t)Math_AngleBetweenShortPoints(self->coordinates, destination.point);
    if (angle == (int16_t)-1) {
        delta = 0;
    } else {
        delta = (int32_t)self->angle - (int32_t)angle;
    }
    if (delta == 1 || delta == -1)
        return 0;

    if (delta < 8 && delta > -8)
        flags = 0x400;
    if (delta > 0) {
        if (delta <= 128)
            flags |= 2;
        if (delta >= 128)
            flags |= 1;
    } else if (delta < 0) {
        if (delta >= -128)
            flags |= 1;
        if (delta <= -128)
            flags |= 2;
    }
    return flags;
}

/* 0x427dd0 */
uint32_t Vehicle::Obj_TargetAimTurn_427dd0(uint32_t target)
{
    struct Vehicle * self = this;
    AM_TRACE(0x427dd0);
    union {
        uint32_t packed;
        int16_t xy[2];
    } to;
    int16_t from[2];
    int32_t angle, distance;
    int32_t turn = 0;
    int32_t narrow;

    to.packed = target;
    if (to.xy[0] == 0)
        return 0;
    Obj_GetPointFromTableEntryPlusPos((struct Vehicle *)((int32_t)(intptr_t)self), from);
    angle = (int16_t)Math_AngleBetweenShortPoints(from, to.xy);
    distance = Math_ApproxDistanceShortPoints(from, to.xy);
    if (angle != -1) {
        turn = (angle - self->turret_facing_angle + 0x100) % 256;
        if (turn > 128)
            turn -= 256;
    }
    if (turn == 0)
        return 0;
    if (turn == 1)
        return 7;
    if (turn == -1)
        return 8;
    if (distance < 300 && turn > 0 && turn < 50)
        return 7;
    if (distance < 300 && turn > -50 && turn < 0)
        return 8;
    if (distance < 100 && turn > 0 && turn < 100)
        return 7;
    if (distance < 100 && turn > -100 && turn < 0)
        return 8;
    narrow = turn < 8 && turn > -8;
    if (turn > 0)
        return narrow ? 5 : 1;
    return narrow ? 6 : 2;
}

/* 0x427f30 */
uint32_t ObjUntyped::Army_GetRecordField74ById(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x427f30);
    uint32_t esi;
    esi = 0;
    uint32_t eax;
    eax = (uint32_t)((struct ObjUntyped *)(arg_1))->Army_GetRecordById();
    if (eax == 0) {
        goto	loc_427f3f;
    }
    esi = ((struct NetConnection *)eax)->field_0x074;
loc_427f3f:
    eax = esi;
    return eax;
}

/* 0x427f50 */
uint32_t AM_FASTCALL Obj_AdjustFieldBc_427f50(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x427f50);
    return Obj_AdjustFieldBcByCodeAfter0x3cTicks_415a80(arg_1, arg_2);
}

/* 0x427f60 */
uint32_t AM_FASTCALL Forward_Obj_UpdateSpeedWordB8ByMode_427f60(struct Vehicle *self, int32_t mode)
{
    AM_TRACE(0x427f60);
    return Obj_UpdateSpeedWordB8ByMode(self, mode);
}

/* 0x427f70 */
uint32_t AM_FASTCALL Call415840WithShortAt8_427f70(struct Vehicle *self, uint32_t action)
{
    AM_TRACE(0x427f70);
    return Obj416430_TurnTurretByMouseOrCommand_415840(self, action, (int32_t)self->angle);
}

/* 0x427f80 */
uint32_t ObjUntyped::a_5042c4_Get_427f80(void)
{
    int32_t index = (int32_t)this;
    AM_TRACE(0x427f80);
    return ((uint32_t *)a_5042c4)[index];
}

/* 0x427f90 */
uint32_t ObjUntyped::Item_FormatName(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x427f90);
    uint32_t var_0x84;
    uint32_t var_ecx;
    void * ptr_50431c;

    var_0x84 = ((struct Game *)arg_1)->has_capture_game_entry;
    var_ecx = ((struct Game *)arg_1)->state;
    var_ecx = var_ecx >> 0x10;
    var_ecx = var_ecx & 0x3f;
    var_ecx = var_ecx << 0x6;
    ptr_50431c = (void *)((uint32_t)a_50431c + var_ecx);
    lib_sprintf((char *)a_507e20, s_4b4288, ptr_50431c, var_0x84);
    return (uint32_t)a_507e20;
}
