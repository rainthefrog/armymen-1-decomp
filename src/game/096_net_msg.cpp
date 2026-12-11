#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

#include "hybrid/096_net_msg.h"

/* 0x44b0e0 */
AM_FASTCALL void Net_AppendMsgType0x14IfFieldsChanged_44b0e0(struct Obj4490d0 *obj, int32_t force)
{
    AM_TRACE(0x44b0e0);
    struct ObjectMsg msg;

    if (force == 0 &&
        obj->field_0x018 == obj->field_0x00c &&
        obj->field_0x014 == (uint16_t)obj->field_0x008_low &&
        obj->field_0x080 == obj->last_action &&
        obj->field_0x084 == obj->field_0x07c)
        return;

    if (obj->field_0x01c == 0)
        return;

    msg.length = 0x14;
    msg.msg_type = 0x16;
    msg.target_object_id = obj->field_0x000;
    msg.u.k6_16.field_0x008 = (uint32_t)obj->field_0x010;
    msg.u.k6_16.fire_angle_div16 = (uint8_t)((obj->field_0x028_low + 15u) >> 4);
    msg.u.k6_16.fire_range = obj->field_0x025;
    msg.u.k6_16.weapon_type = obj->weapon_kind;
    msg.u.k6_16.army_index = obj->field_0x074_b0;
    msg.u.k6_16.action = (uint8_t)obj->field_0x068_low;
    msg.u.k6_16.field_0x011 = (uint8_t)obj->current_weapon_index;
    msg.u.k6_16.health = obj->field_0x01c;
    Net_AppendMsgToSendBuffer((struct Msg425330 *)&msg);
}

/* 0x44b190 */
AM_FASTCALL uint32_t Net_AppendMsgType0x14_44b190(struct Obj46c390 *arg_1, uint32_t arg_2, uint32_t arg_3,
                               const struct Pair434450 *arg_4, uint32_t arg_5)
{
    struct {
        struct Msg425330 hdr;
        uint32_t field_0x008;
        uint16_t field_0x00c;
        uint16_t field_0x00e;
        uint16_t field_0x010;
        uint8_t field_0x012;
    } msg;
    uint32_t result;

    AM_TRACE(0x44b190);
    msg.hdr.msg_len = 0x14;
    msg.hdr.subtype = 1;
    msg.hdr.object_id = arg_1->object_id;
    msg.field_0x00c = arg_4->point_x;
    msg.field_0x00e = arg_4->point_y;
    msg.field_0x010 = (uint16_t)arg_2;
    msg.field_0x012 = (uint8_t)arg_3;
    result = Obj4b4188_RemapIdPlayerBitsViaArray218(arg_5);
    msg.field_0x008 = result;
    Net_AppendMsgToSendBuffer(&msg.hdr);
    return result;
}

/* 0x44b1f0 */
AM_FASTCALL void Obj4490d0_SendMsg18_44b1f0(struct Obj4490d0 *obj, struct Vehicle *other, uint32_t action)
{
    AM_TRACE(0x44b1f0);
    struct ObjectMsg msg;
    uint32_t linked_id = (other != NULL) ? (other->packed_type_flags & 0xe3ffffffu) : action;

    msg.length = 0x18;
    msg.msg_type = 0x17;
    msg.target_object_id = obj->field_0x000;
    msg.u.k6_c17.id = linked_id;
    msg.u.k6_c17.action = action;
    msg.u.k6_c17.field_0x010 = obj->field_0x004;
    msg.u.k6_c17.field_0x014 = obj->field_0x008_b0;

    Net_AppendMsgToSendBuffer((struct Msg425330 *)&msg);
}

/* 0x44b250 */
AM_FASTCALL uint32_t Net_SendMsgType0x19(uint32_t arg_1, void * arg_2, uint32_t arg_3, uint32_t arg_4)
{
    AM_TRACE(0x44b250);
    struct Msg425330 msg;
    uint32_t v1;

    msg.msg_len = 0x1c;
    msg.object_id = arg_1;
    msg.object_id = Obj4b4188_RemapIdPlayerBitsViaArray218(*(uint32_t *)arg_2);

    msg.msg_len = 0x19;
    msg.object_id = arg_3;
    msg.object_id = arg_4;
    msg.object_id = ((struct NetConnection *)arg_2)->field_0x004;
    msg.object_id = ((struct NetConnection *)arg_2)->field_0x020;

    msg.object_id = ((struct NetConnection *)arg_2)->field_0x02c;

    Net_AppendMsgToSendBuffer(&msg);

    return msg.object_id;
}

/* 0x44b2b0 */
AM_FASTCALL void Net_SendMsg14(struct Obj4490d0 *obj, uint32_t arg)
{
    struct Msg425330Len14 msg;
    int32_t result;

    AM_TRACE(0x44b2b0);

    result = (int32_t)(int16_t)Obj4b4188_GetArray218Entry_418bb0(arg);
    msg.hdr.msg_len = 0x14;
    msg.hdr.subtype = 0x14;
    msg.hdr.object_id = obj->field_0x000;
    msg.override_point = result;
    msg.input_word = obj->field_0x004;
    msg.field_0x010 = obj->action;
    Net_AppendMsgToSendBuffer(&msg.hdr);
}

/* 0x44b300 */
AM_THISCALL uint32_t Net_SendMsg15(void * arg_1)
{
    AM_TRACE(0x44b300);
    struct Msg425330 msg;
    msg.msg_len = 0xc;
    msg.object_id = *(uint32_t *)arg_1;
    msg.msg_len = 0x15;
    Net_AppendMsgToSendBuffer(&msg);
    return 0;
}

/* 0x44b330 */
AM_FASTCALL uint32_t Net_AppendMsg_Type1a(void * arg_1, uint32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x44b330);
    struct Msg425330 msg;
    uint32_t eax = *(uint32_t *)arg_1;
    uint8_t dl = (uint8_t)arg_2;

    msg.msg_len = 0x10;
    msg.object_id = eax;
    msg.msg_len = 0x1a;
    msg.object_id = eax;
    msg.msg_len = dl;

    Net_AppendMsgToSendBuffer(&msg);

    return 0;
}

/* 0x44b370 */
AM_THISCALL uint32_t NetMsg_HandleConsumeKindCounter(struct ObjectMsg *msg)
{
    AM_TRACE(0x44b370);
    uint32_t army = ((msg->target_object_id >> 26) & 7u) - 1u;
    int32_t arg1 = (int32_t)msg->u.k6_1a.counter_kind;
    uint32_t arg3 = msg->u.k6_1a.field_0x00a;
    return Army_ConsumeKindCounterAndQueueEvent(arg1, army, arg3);
}

/* 0x44b390 */
AM_THISCALL uint32_t NetMsg_DispatchByType(struct ObjectMsg *msg)
{
    AM_TRACE(0x44b390);
    uint32_t code = (uint16_t)msg->msg_type;
    switch (code) {
    case 1:
        return NetMsg_RecvType1_44b4e0(msg);
    case 20:
        return NetMsg_RecvType14h_44b6d0((int32_t)(intptr_t)msg);
    case 21:
        return NetMsg_ForwardToArmyObj((uint32_t)(uintptr_t)msg);
    case 22:
        return NetMsg_UpdateArmyObj_44b410((int32_t)(intptr_t)msg);
    case 23:
        return Army_DispatchItemByKind((int32_t)(intptr_t)msg);
    case 25:
        return NetMsg_ApplyObjectRecord((int32_t)(intptr_t)msg);
    case 26:
        return NetMsg_HandleConsumeKindCounter((int32_t)(intptr_t)msg);
    default:
        return code - 1U;
    }
}

/* 0x44b410 */
AM_THISCALL uint32_t NetMsg_UpdateArmyObj_44b410(struct ObjectMsg *msg)
{
    AM_TRACE(0x44b410);
    struct Msg4346e0_k6_16 *payload = &msg->u.k6_16;
    struct Obj4490d0 *obj = ObjId_GetArmyObj4490d0(msg->target_object_id);
    uint32_t result;

    if (obj == NULL)
        return 0;

    result = (uint32_t)(uintptr_t)obj;
    if (obj->field_0x268 != NULL)
        Obj4395b0_SetPointAndDir_4396c0(obj->field_0x268, payload->field_0x008);

    obj->field_0x074 = payload->army_index;
    obj->heading = payload->army_index;
    obj->action = payload->action;
    obj->field_0x01c = payload->health;
    obj->fire_range = (uint16_t)((uint16_t)payload->fire_angle_div16 << 4);
    obj->field_0x025 = payload->fire_range;

    if (obj->weapon_kind != 0) {
        uint32_t weapon_kind = (uint32_t)obj->weapon_kind;
        if (obj->current_weapon != NULL &&
            (uint32_t)obj->current_weapon->kind != weapon_kind)
            obj->weapon_kind = 0;
    }

    if (obj->weapon_kind != 0)
        return obj->weapon_kind;

    obj->weapon_kind = payload->weapon_type;
    result = payload->field_0x011;
    if ((int32_t)obj->current_weapon_index != (int32_t)result) {
        struct Weapon *next = (struct Weapon *)obj->weapon_slots[result];
        result = (uint32_t)(uintptr_t)next;
        if (next != NULL && obj->field_0x268 != NULL) {
            obj->current_weapon_index = (int8_t)payload->field_0x011;
            obj->current_weapon = next;
            result = SetCurrentWeaponIndex_449950(obj);
        }
    }
    return result;
}

/* 0x44b4e0 */
AM_THISCALL uint32_t NetMsg_RecvType1_44b4e0(struct ObjectMsg *msg)
{
    AM_TRACE(0x44b4e0);
    int32_t army_index = (int32_t)OBJID_ARMY_PLUS1(msg->target_object_id) - 1;
    if (Army_IsOccupied_41ac10(army_index) == 0)
        return 0;

    const struct ObjectMsgK6Damage *payload = &msg->u.k6_c1;
    uint32_t position = (uint32_t)payload->high_position_word << 16 | payload->low_position_word;
    uint32_t attacker_id = Obj4b4188_RemapIdPlayerBitsViaGetValue(payload->id);
    struct Obj4490d0 *target = ObjId_GetArmyObj4490d0(msg->target_object_id);
    if (target == NULL)
        return 0;

    return Obj46c390_ApplyDamage_447fc0((struct Obj46c390 *)target, payload->damage, payload->damage_type,
                     (const short *)&position, attacker_id);
}

/* 0x44b550 */
AM_THISCALL uint32_t Army_DispatchItemByKind(int32_t arg_1)
{
    AM_TRACE(0x44b550);
    struct ObjectMsg *msg = (struct ObjectMsg *)(intptr_t)arg_1;
    struct Obj4490d0 *obj = ObjId_GetArmyObj4490d0(msg->target_object_id);

    if (obj == NULL) {
        return 0;
    }

    struct DispatchItemByKindMsg *payload = &msg->u.k6_c17;
    uint32_t action = payload->action;
    switch (action) {
    case 1: {
        uint32_t id = payload->id | (obj->field_0x000 & 0x1c000000);
        payload->id = id;
        struct ArmyItem *item = Army_GetItemById(id);
        if (item == NULL) {
            return 0;
        }
        if (item->unit_count == 0) {
            DeployUnit_AndSendNetMsg(
                (uint32_t)(uintptr_t)item,
                (uint32_t)(uintptr_t)&payload->field_0x010,
                payload->field_0x014);
        }
        return Army_EnterVehicle(obj, (struct Vehicle *)item);
    }
    case 2:
        return DeployUnit(obj, &payload->field_0x010, 0, 0);
    case 3:
        return Army_ClearField0x2d0AndFreeString_4486a0((int32_t)((obj->field_0x000 >> 26) & 7) - 1);
    case 0:
        Obj4490d0_UnlinkAndPlaceAtNearbyCell(obj);
        return 0;
    default:
        return action;
    }
}

/* 0x44b5f0 */
AM_THISCALL uint32_t NetMsg_ApplyObjectRecord(struct ObjectMsg *msg)
{
    AM_TRACE(0x44b5f0);
    uint32_t mode = msg->u.k6_c17.field_0x010;
    if (g_obj_4b4188->is_host == 0 && (mode == 0 || mode == 1))
        return mode;

    struct Obj4490d0 *target = ObjId_GetArmyObj4490d0(msg->target_object_id);
    if (target == NULL)
        return 0;

    uint32_t resolved_id = Obj4b4188_RemapIdPlayerBitsViaGetValue(msg->u.k6_c17.id);
    struct Obj4490d0 *object = (struct Obj4490d0 *)ObjId_Lookup((int32_t)resolved_id);
    if (object == NULL)
        return 0;

    ObjHead_449bf0((struct ObjHead *)object, (short *)(&msg->u.k6_c17.action));
    object->current_weapon->count = (int16_t)msg->u.k6_c17.message_word;
    uint32_t category = Obj_ClassifyTypeToCategory((int32_t)(intptr_t)object);

    switch (mode) {
    case 1:
        Net_SendMsgType0x19((unsigned int)(target), object, 3, category);
        Obj_RemoveFromSlotAndDrop_449190(target, (int32_t)category, msg->u.k6_c17.action);
        return 0;
    case 2:
        Obj4490d0_ApplyRecord_449330(target, (struct MapObject *)object, 0);
        return 0;
    case 3:
        Obj_RemoveFromSlotAndDrop_449190(target, (int32_t)category, msg->u.k6_c17.action);
        return 0;
    default:
        return category;
    }
}

/* 0x44b6d0 */
AM_THISCALL uint32_t NetMsg_RecvType14h_44b6d0(struct ObjectMsg *msg)
{
    AM_TRACE(0x44b6d0);
    struct Obj4490d0 *target = ObjId_GetArmyObj4490d0(msg->target_object_id);
    if (target == NULL)
        return 0;

    uint32_t army_index = Obj4b4188_FindIndexInArray218(g_obj_4b4188, msg->u.k6_14.field_0x008);
    if (target->field_0x268 != NULL)
        Obj4395b0_SetPointAndDir_4396c0(target->field_0x268, msg->u.k6_14.field_0x00c);

    target->action = (int32_t)msg->u.k6_14.field_0x010;
    return Obj_SetKilledAndCountKill_448440(target, (int32_t)army_index);
}

/* 0x44b720 */
AM_THISCALL uint32_t NetMsg_ForwardToArmyObj(uint32_t arg_1)
{
    AM_TRACE(0x44b720);
    struct Obj4490d0 *obj = ObjId_GetArmyObj4490d0(arg_1);
    if (obj != NULL) {
        return Obj4490d0_ReleaseAndNotify_448590(obj);
    }
    return 0;
}
