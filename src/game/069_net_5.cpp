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

#include "hybrid/069_net_5.h"

/* 0x438120 */
uint32_t AM_FASTCALL Net_AppendMsgType0xa_438120(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5)
{
    AM_TRACE(0x438120);

    uint16_t v_si = (uint16_t)(arg_1 & 0xffff);
    uint16_t v_di = (uint16_t)(arg_2 & 0xffff);
    uint8_t v_cl = (uint8_t)(arg_3 & 0xff);
    uint8_t v_al = (uint8_t)(arg_4 & 0xff);
    uint32_t v_edx = arg_5;

    ObjId_Pack(0, 3, 6, 0);

    struct Msg425330 msg;
    msg.msg_len = 0x18;
    msg.object_id = 0xa;
    msg.object_id = (msg.object_id << 16) | v_di;
    msg.object_id = (msg.object_id & 0xffff0000) | v_si;
    ((uint8_t *)&msg)[29] = v_cl;
    ((uint8_t *)&msg)[28] = v_al;
    ((int32_t *)&msg)[3] = v_edx;

    ((struct Msg425330 *)(&msg))->Net_AppendMsgToSendBuffer();

    return 0;
}

/* 0x438180 */
uint32_t ObjectMsg::Obj_PlaySoundFromMsgFields_438180(void)
{
    struct ObjectMsg * msg = this;
    AM_TRACE(0x438180);
    return (uint32_t)Obj_PlaySound_434be0(
        ((uint32_t)(uintptr_t)msg & 0xFFFF0000u) | msg->u.k4.field_0x00c,
        msg->u.k4.field_0x00e,
        msg->u.k4.field_0x014,
        0,
        0,
        0,
        0,
        0,
        msg->u.k4.field_0x015,
        0,
        (int32_t)msg->u.k4.sound_id);
}

/* 0x4381b0 */
uint32_t ObjectMsg::Msg_PlaySoundFromFieldsIfValue6_4381b0(void)
{
    struct ObjectMsg * msg = this;
    uint32_t loc_0;
    uint32_t loc_4;
    uint32_t loc_8;
    uint32_t loc_c;
    uint32_t result;

    AM_TRACE(0x4381b0);
    result = PackedId_Unpack4Fields_427af0(msg->target_object_id, &loc_0, &loc_4, &loc_c, &loc_8);
    if (loc_c == 6)
        result = ((struct ObjectMsg *)(msg))->Obj_PlaySoundFromMsgFields_438180();
    return result;
}

/* 0x4381f0 */
uint32_t fn_4381f0(void)
{
    AM_TRACE(0x4381f0);
    return 0;
}

/* 0x438200 */
uint32_t fn_438200(void)
{
    AM_TRACE(0x438200);
    return 0;
}

/* 0x438210 */
uint32_t AM_FASTCALL Obj_SetPositionAndCreateNode691968(uint32_t unused_param, int32_t target_obj, void *src_pos)
{
    AM_TRACE(0x438210);
    struct Obj4490d0 *obj = (struct Obj4490d0 *)(uintptr_t)target_obj;
    struct Point16 *source = (struct Point16 *)(uintptr_t)src_pos;
    uint32_t result;
    int32_t index;

    (void)unused_param;
    obj->field_0x004_low = source->x;
    obj->point_y = source->y;
    obj->field_0x010_low = source->x;
    obj->field_0x012 = source->y;

    index = ((int32_t)obj->field_0x000 >> 0x1a) & 7;
    result = Node691968_CreateForOwner((uint32_t)(index - 1), 6,
        (struct Node691968Owner *)(uintptr_t)obj, 0x8000000);
    return result != 0 ? 1U : 0U;
}

/* 0x438260 */
uint32_t ArmyItem::Obj_SetAngle8TowardLinkTargetIfInRange_438260(void)
{
    struct ArmyItem * self = this;
    AM_TRACE(0x438260);
    uint32_t result = 0;
    struct Game *game = (struct Game *)(uintptr_t)self->link_object;

    if ((game->flags & 0x08000000u) != 0 && ((struct ObjUntyped *)((int32_t)(uintptr_t)self))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull_423560() != 0) {
        int32_t limit = (int32_t)((struct ObjUntyped *)((void *)self))->Obj_Kind2SlotsMaxOrTable50504eShort_427b50();
        uint32_t game_limit = Obj_CallFn43b020OnField0x10IfNonNull_4232f0(game);
        if (limit < (int32_t)game_limit) {
            limit = (int32_t)game_limit;
        }
        int32_t object_limit = (int32_t)((struct Trooper *)((struct Trooper *)(uintptr_t)self->link_object))->Obj_ApproxDistanceShortPoints_43b060();
        if (object_limit < limit) {
            uint32_t local_from = (uint32_t)self->position;
            uint32_t local_to = Obj_GetField0x010OrG4e3aa4_43b0a0(
                (int32_t)(uintptr_t)self->link_object, local_from);
            uint32_t angle = Math_AngleBetweenShortPoints((const int16_t *)&local_from,
                                       (const int16_t *)&local_to);
            ArmyItem_SetWordField0x8_4382e0((struct ObjE4 *)(uintptr_t)self, (uint16_t)(int16_t)angle);
            result = 1;
        }
    }
    return result;
}

/* 0x4382e0 */
uint32_t AM_FASTCALL ArmyItem_SetWordField0x8_4382e0(struct ObjE4 *arg_1, uint16_t arg_2)
{
    AM_TRACE(0x4382e0);
    *(uint16_t *)&arg_1->field_0x008 = arg_2;
    return (uint32_t)(arg_1);
}

static uint32_t direction_index(int32_t dy, int32_t distance)
{
    const double *scale = (const double *)(uintptr_t)0x4a0d08;
    uint32_t index;
#if defined(_MSC_VER)
    double product;
    __asm {
        fild dy
        fidiv distance
        mov eax, scale
        fmul qword ptr [eax]
        fstp qword ptr product
    }
    index = (uint32_t)(int64_t)product;
#else
    __asm__ volatile (
        "fildl %[dy]\n\t"
        "fidivl %[distance]\n\t"
        "fmull %[scale]\n\t"
        "movl $0x471060, %%eax\n\t"
        "call *%%eax"
        : "=a" (index)
        : [dy] "m" (dy), [distance] "m" (distance), [scale] "m" (*scale)
        : "ecx", "edx", "st", "cc", "memory");
#endif
    return index;
}

/* 0x4382f0 */
uint32_t AM_FASTCALL Obj_ComputeRandomizedHeadingAndSendMsgType2_4382f0(struct MapObject *self, struct MapObject *target)
{
    AM_TRACE(0x4382f0);
    uint32_t result = ((struct ObjUntyped *)((int32_t)((self->object_id >> 26) & 7) - 1))->Army_IsOccupied_41ac10();
    if ((result && self->field_0x01c <= 0) || !target)
        return result;
    if (!self->weapon)
        return 0;

    int32_t dx = target->point_x - self->field_0x08c;
    int32_t dy = target->point_y - self->position_y;
    int32_t distance = Math_ApproxDistanceShortPoints(&self->field_0x08c, &target->point_x);
    int32_t maximum = ((struct ObjUntyped *)(self->weapon->kind))->Table50504e_GetShortByIndex_445c60();
    int32_t minimum = ((struct ObjUntyped *)(self->weapon->kind))->Table50504c_GetShort_445c50();
    if (distance < minimum || distance > maximum) {
        result = ((struct ObjUntyped *)((int32_t)((self->object_id >> 26) & 7) - 1))->Army_IsOccupied_41ac10();
        if (result)
            return result;
    }

    uint32_t index = direction_index(dy, distance);
    int32_t direction = AM_AT(int32_t, (uintptr_t)a_4eb108 - 4u * index);
    if (dx > 0 && direction > 0)
        direction = 256 - direction;
    direction = (int32_t)((uint32_t)direction + (int32_t)lib_rand() % 5 - 2u);
    if (direction > 255)
        direction -= 256;
    else if (direction < 0)
        direction += 256;

    int32_t spread = (int32_t)lib_rand() % 20 - 15;
    int16_t shot_distance = (int16_t)((uint32_t)distance + spread);
    POINTS offset = AM_AT(POINTS, (uintptr_t)a_4b48e0 + 4u * (direction >> 6));
    POINTS point = {
        (int16_t)((uint16_t)self->x + offset.x),
        (int16_t)((uint16_t)self->y + offset.y)
    };

    self->dx = shot_distance;
    self->direction = (uint8_t)direction;
    uint32_t id = self->object_id;
    struct Weapon *weapon = self->weapon;
    self->target = target;
    Obj_FireWeaponDispatch_445c70((int32_t)((id >> 26) & 7) - 1, weapon, &point,
              0x60, (uint8_t)direction, shot_distance, 0, id);

    ((struct ObjUntyped *)((uintptr_t)self))->Obj_Call449a90ForSlots0To3();
    result = ((struct ObjUntyped *)((int32_t)((self->object_id >> 26) & 7) - 1))->Army_IsOccupied_41ac10();
    return result ? ((struct MapObject *)(self))->Net_SendMsgType2() : result;
}

/* 0x438490 */
uint32_t fn_438490(void)
{
    AM_TRACE(0x438490);
    return 0;
}

/* 0x4384a0 */
uint32_t ObjUntyped::ObjId_FindRecord(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4384a0);
    uint32_t idx = arg_1 & 0xffff;
    struct MapObject *base = g_4e30ec_recs;
    struct MapObject *entry = &base[idx];
    if (entry->object_id == arg_1) {
        return (uint32_t)entry;
    }
    int32_t count = g_4e30e8_count;
    if (count <= 0) {
        return 0;
    }
    struct MapObject *p = base;
    int32_t i = 0;
    while (i < count) {
        if (p->object_id == arg_1) {
            return (uint32_t)&base[i];
        }
        p++;
        i++;
    }
    return 0;
}

/* 0x438500 */
uint32_t MapObject::Net_SendMsgType2(void)
{
    struct MapObject * self = this;
    struct {
        struct Msg425330 hdr;
        uint32_t field_0x008;
        uint32_t field_0x00c;
    } msg = {0};
    uint32_t result;

    AM_TRACE(0x438500);
    msg.hdr.msg_len = 0x10;
    msg.hdr.subtype = 0x2;
    msg.hdr.object_id = self->object_id;
    result = Obj4b4188_RemapIdPlayerBitsViaArray218(self->target->object_id);
    msg.field_0x008 = result;
    ((struct Msg425330 *)(&msg.hdr))->Net_AppendMsgToSendBuffer();
    return result;
}

/* 0x438550 */
uint32_t AM_FASTCALL ObjId_RemapIdFindRecord_438550(struct ObjectMsg *msg, struct MapObject *self)
{
    AM_TRACE(0x438550);
    uint32_t id = Obj4b4188_RemapIdPlayerBitsViaGetValue(msg->u.unit.attacker_id);
    uint32_t target = ((struct ObjUntyped *)(id))->ObjId_FindRecord();

    if (self != NULL && target != 0) {
        return Obj_ComputeRandomizedHeadingAndSendMsgType2_4382f0(self, (struct MapObject *)target);
    }

    return target;
}

/* 0x438580 */
uint32_t ObjUntyped::NetMsg_FindRecordAndDispatch_438580(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x438580);
    struct NetConnection * obj;
    obj = (struct NetConnection *)arg_1;
    uint32_t ecx;
    ecx = obj->field_0x004;
    uint32_t eax;
    eax = ((struct ObjUntyped *)(ecx))->ObjId_FindRecord();
    if (eax == 0) {
        goto	loc_4385ac;
    }
    uint16_t cx;
    cx = obj->field_0x000;
    if (cx == 0x2) {
        uint32_t edx;
        edx = eax;
        ObjId_RemapIdFindRecord_438550((struct ObjectMsg *)((int32_t)obj), (struct MapObject *)(edx));
    } else {
        ((struct ObjectMsg *)((int32_t)obj))->FindRecordThenDispatchOnShort2_4376d0();
    }
loc_4385ac:
    return 0;
}
