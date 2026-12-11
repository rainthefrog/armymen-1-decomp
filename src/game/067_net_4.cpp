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

#include "hybrid/067_net_4.h"

/* 0x436ee0 */
uint32_t AM_FASTCALL Obj_SetField0x84_436ee0(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x436ee0);
    ((struct Game *)arg_1)->has_capture_game_entry = arg_2;
    return 0;
}

/* 0x436ef0 */
void AM_FASTCALL EncodeDeltaBytes_436ef0(struct Msg425330 *msg, struct Trooper *unit)
{
    uint8_t *start;
    uint8_t *out;
    uint8_t flags;
    int changed = 0;
    int32_t dx;
    int32_t dy;
    int32_t limit;

    AM_TRACE(0x436ef0);
    start = (uint8_t *)msg + msg->msg_len;
    out = start;
    flags = (uint8_t)unit->object_id & 7;

    dx = (int32_t)unit->position[0] - (int32_t)unit->last_sent_position[0];
    dy = (int32_t)unit->position[1] - (int32_t)unit->last_sent_position[1];
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    limit = g_4b48c8_thresholds[g_obj_4b4188->slot_count];
    if (dx > limit || dy > limit) {
        flags |= 0x80;
        changed = 1;
        *++out = (uint8_t)(unit->position[0] >> 8);
        *++out = (uint8_t)unit->position[0];
        *++out = (uint8_t)(unit->position[1] >> 8);
        *++out = (uint8_t)unit->position[1];
        unit->field_0x2dc_packed = unit->field_0x004_packed;
        g_69190c++;
    }

    if (((uint16_t)unit->prev_direction ^ (uint16_t)unit->direction) & 0xfff0) {
        flags |= 0x40;
        changed = 1;
        *++out = (uint8_t)unit->direction;
        unit->prev_direction = unit->direction;
        g_691910++;
    }

    if (((unit->aim_range ^ unit->last_sent_aim_range) & 0xfff0) != 0
        || unit->last_sent_aim_elevation != unit->aim_elevation
        || unit->last_sent_aim_direction != unit->aim_direction
        || unit->fire_action_choice != unit->last_sent_fire_action_choice) {
        flags |= 0x08;
        changed = 1;
        *++out = (uint8_t)(((int32_t)unit->aim_range + 0xf) >> 4);
        *++out = unit->aim_elevation;
        *++out = unit->aim_direction;
        *++out = (uint8_t)unit->fire_action_choice;
        unit->last_sent_aim_elevation = unit->aim_elevation;
        unit->last_sent_aim_range = unit->aim_range;
        unit->last_sent_aim_direction = unit->aim_direction;
        unit->last_sent_fire_action_choice = unit->fire_action_choice;
        g_691914++;
    }

    if (unit->field_0x09c != unit->field_0x078) {
        flags |= 0x20;
        changed = 1;
        *++out = (uint8_t)unit->field_0x078;
        g_691918++;
    }

    if (out != start) {
        *start = flags;
        msg->msg_len = (uint16_t)(msg->msg_len + (out - start) + 1);
    }
    if (changed) {
        g_691908++;
    }
}

/* 0x4370c0 */
uint32_t AM_FASTCALL ArmyItem_4370c0(struct ArmyItem *arg_1, uint32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x4370c0);
    struct Msg425330 msg;
    msg.msg_len = 0x18;
    msg.msg_len = 0xd;
    msg.object_id = arg_1->unit_type;
    if (arg_2 == 0) {
        msg.object_id = arg_1->unit_type;
    } else {
        msg.object_id = arg_1->unit_type & 0xe3ffffff;
    }
    msg.object_id |= arg_3 << 24;
    msg.msg_len = arg_1->position;
    msg.msg_len = (uint8_t)arg_1->field_0x008;
    ((struct Msg425330 *)(&msg))->Net_AppendMsgToSendBuffer();
    return 0;
}

/* 0x437110 */
void ArmyItem::Net_SendMsgType0xc(void)
{
    struct ArmyItem * item = this;
    AM_TRACE(0x437110);
    struct ObjectMsg msg;

    msg.length = 0x10;
    msg.msg_type = 0xc;
    msg.target_object_id = item->unit_type;
    msg.u.k2_cc.x = item->field_0x004_x;
    msg.u.k2_cc.y = item->position_y;
    msg.u.k2_cc.angle = item->field_0x008_low;

    ((struct Msg425330 *)((struct Msg425330 *)&msg))->Net_AppendMsgToSendBuffer();
}

/* 0x437150 */
uint32_t AM_FASTCALL Net_SendMsgType1(struct Trooper *arg_1, uint32_t arg_2, uint32_t arg_3, const int16_t *arg_4, uint32_t arg_5)
{
    AM_TRACE(0x437150);
    struct Msg425330Len14 msg;

    msg.hdr.object_id = arg_1->object_id;
    msg.sprite_angle = (uint8_t)arg_3;
    msg.override_speed = (uint16_t)arg_2;
    msg.hdr.msg_len = 0x14;
    msg.hdr.subtype = 1;
    msg.field_0x00c_word = (uint16_t)arg_4[0];
    msg.message_word = (uint16_t)arg_4[1];
    msg.override_point = (int32_t)Obj4b4188_RemapIdPlayerBitsViaArray218(arg_5);
    ((struct Msg425330 *)(&msg.hdr))->Net_AppendMsgToSendBuffer();
    return 0;
}

/* 0x4371b0 */
uint32_t ObjUntyped::Net_SendMsgType0xf(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x4371b0);
    struct Msg425330 msg;
    uint32_t eax = *(uint32_t *)arg_1;
    msg.msg_len = 0x8;
    msg.object_id = eax;
    ((struct Msg425330 *)(&msg))->Net_AppendMsgToSendBuffer();
    return 0;
}

/* 0x4371e0 */
uint32_t ObjUntyped::Net_SendMsgType0x10(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x4371e0);
    struct Msg425330 msg;
    uint32_t eax = *(uint32_t *)arg_1;
    msg.msg_len = 0x8;
    msg.object_id = eax;
    ((struct Msg425330 *)(&msg))->Net_AppendMsgToSendBuffer();
    return 0;
}

/* 0x437210 */
uint32_t ObjectMsg::Msg_HandleTypes1_0xF_0x10_437210(void)
{
    struct ObjectMsg * arg_1 = this;
    AM_TRACE(0x437210);
    uint16_t msg_type = arg_1->msg_type;
    uint32_t eax;

    eax = msg_type;
    eax--;
    if (eax == 0) {
        if (((struct ObjUntyped *)(arg_1))->Army_IsOccupied_41ac10() != 0) {
            uint32_t u_v2 = Obj4b4188_RemapIdPlayerBitsViaGetValue(arg_1->u.unit.attacker_id);
            struct Trooper *obj = ((struct ObjUntyped *)(0))->ObjId_FindInArmyItemSlots();
            if (obj != NULL) {
                Obj43b480_SubtractOrSendMsgType1_43c5a0(obj, arg_1->u.unit.damage_type, (int32_t)&arg_1->u.unit.field_0x00c, (unsigned int *)(u_v2), 0);
            }
        }
        return 0;
    }
    eax -= 0xe;
    if (eax == 0) {
        struct Trooper *obj = ((struct ObjUntyped *)(0))->ObjId_FindInArmyItemSlots();
        if (obj != NULL) {
            ((struct Trooper *)(obj))->Unit_PlayRandomSoundAndSendMsg();
        }
        return 0;
    }
    eax--;
    if (eax != 0) {
        return 0;
    }
    struct Trooper *obj = ((struct ObjUntyped *)(0))->ObjId_FindInArmyItemSlots();
    if (obj != NULL) {
        ((struct Trooper *)(obj))->Obj43b480_Remove_43d5a0();
    }
    return 0;
}

/* 0x4372f0 */
uint32_t ObjectMsg::Deploy_4372f0(uint32_t a2)
{
    struct ObjectMsg * self_ = this;
    AM_TRACE(0x4372f0);
    uint32_t eax;

    eax = 0;
    eax &= 0xFFFF;
    eax |= (uint32_t)(uint16_t)self_->msg_type;

    if (eax == 0) {
        return ((struct ObjectMsg *)(self_))->Army_ForEachEntryInSizedBlock_437440();
    }
    eax -= 0xc;
    if (eax == 0) {
        return ((struct ObjectMsg *)(self_))->Obj437390_DeployRecordById();
    }
    eax -= 1;
    if (eax != 0) {
        return eax;
    }
    return ((struct ObjectMsg *)(self_))->ArmyItem_DeployUnit_437320();
}

/* 0x437320 */
uint32_t ObjectMsg::ArmyItem_DeployUnit_437320(void)
{
    struct ObjectMsg * arg_1 = this;
    AM_TRACE(0x437320);
    struct ArmyItem *ebx;
    struct ArmyItem *edi;
    uint32_t eax;
    uint32_t ecx;

    ebx = ((struct ObjUntyped *)(arg_1->target_object_id))->Army_GetRecordById();
    if (ebx == NULL) {
        goto	end;
    }

    if (arg_1->length == 0) {
        eax = arg_1->u.obj_c6.attacker_id;
        ecx = 0;
        ArmyItem_41d8a0((struct ArmyItem *)(eax), ecx, arg_1->target_object_id);
        goto	end;
    }

    eax = ebx->unit_type;
    eax = eax & 0x1c000000;
    ecx = arg_1->length;
    ecx = ecx | eax;
    arg_1->length = ecx;

    edi = ((struct ObjUntyped *)(ebx->unit_type))->Army_GetItemById();
    if (edi == NULL) {
        goto	end;
    }

    if (edi->unit_count == 0) {
        DeployUnit_AndSendNetMsg(arg_1->target_object_id, (uint32_t)&arg_1->u.obj_c6.attacker_id, (uint32_t)edi);
    }

    ArmyItem_41d800((struct ArmyItem *)((int32_t)edi), (struct ArmyItem *)((int32_t)ebx));

end:
    return 0;
}

/* 0x437390 */
uint32_t ObjectMsg::Obj437390_DeployRecordById(void)
{
    struct ObjectMsg * self_ = this;
    struct ArmyItem *item;

    AM_TRACE(0x437390);
    item = ((struct ObjUntyped *)(self_->target_object_id))->Army_GetRecordById();
    if (item != NULL) {
        DeployUnit_41ae60(item, self_->u.k2_cc.angle,
                          self_->u.k2_cc.x, 2, 0);
    }
    return 0;
}

/* 0x4373c0 */
void ArmyItem::ArmyItem_4373c0(void)
{
    struct ArmyItem * item = this;
    struct {
        struct Msg425330 hdr;
        uint8_t payload[0xc0];
    } msg;
    int32_t i;

    AM_TRACE(0x4373c0);
    if (((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(item->unit_type) - 1))->Army_IsOccupied_41ac10() == 0) {
        return;
    }

    msg.hdr.msg_len = 8;
    msg.hdr.subtype = 0;
    msg.hdr.object_id = item->unit_type;

    for (i = 0; i <= item->last_used_index; i++) {
        EncodeDeltaBytes_436ef0((struct Msg425330 *)(&msg), item->unit_slots[i]);
    }

    if (msg.hdr.msg_len != 8) {
        ((struct Msg425330 *)(&msg.hdr))->Net_AppendMsgToSendBuffer();
    }
}

/* 0x437440 */
uint32_t ObjectMsg::Army_ForEachEntryInSizedBlock_437440(void)
{
    struct ObjectMsg * msg = this;
    struct ArmyItem *item;
    uint8_t *cursor;
    uint8_t *end;
    uint32_t result;

    AM_TRACE(0x437440);

    item = ((struct ObjUntyped *)(msg->target_object_id))->Army_GetRecordById();
    result = (uint32_t)(uintptr_t)item;
    if (item == 0)
        return result;

    cursor = (uint8_t *)&msg->u;
    end = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)msg + msg->length);
    while ((uintptr_t)cursor < (uintptr_t)end) {
        result = Army_ParseFlaggedEntry_437480(cursor, item);
        cursor = (uint8_t *)(uintptr_t)result;
    }

    return result;
}

/* 0x437480 */
uint32_t AM_FASTCALL Army_ParseFlaggedEntry_437480(void *data, struct ArmyItem *item)
{
    uint8_t *p = (uint8_t *)data;
    uint8_t flags = p[0];
    struct Trooper *found = NULL;
    int32_t i;

    AM_TRACE(0x437480);

    if (item->last_used_index >= 0) {
        for (i = 0; i <= item->last_used_index; ++i) {
            struct Trooper *candidate = item->unit_slots[i];
            if ((candidate->object_id & 7) == (flags & 7)) {
                found = candidate;
                break;
            }
        }
    }

    if ((flags & 0x80) != 0) {
        uint16_t x;
        uint16_t y;

        ++p;
        x = (uint16_t)(((uint16_t)p[0] << 8) | p[1]);
        p += 2;
        y = (uint16_t)(((uint16_t)p[0] << 8) | p[1]);
        ++p;

        if (found != NULL)
            ((struct ActionState *)(found->field_0x26c))->Obj4395b0_SetPointAndDir_4396c0(((uint32_t)y << 16) | (uint32_t)x);
    }

    if ((flags & 0x40) != 0) {
        uint8_t value;

        ++p;
        value = p[0];
        if (found != NULL) {
            found->direction = (int16_t)value;
            found->heading_wrapped_256 = (int32_t)(int16_t)value;
        }
    }

    if ((flags & 0x10) != 0)
        ++p;

    if ((flags & 8) != 0) {
        uint8_t b0;
        uint8_t b1;
        uint8_t b2;
        uint8_t b3;

        ++p;
        b0 = p[0];
        b1 = p[1];
        b2 = p[2];
        b3 = p[3];
        p += 3;
        if (found != NULL) {
            found->aim_range = (uint16_t)((uint16_t)b0 << 4);
            found->aim_elevation = b1;
            found->aim_direction = b2;
            found->fire_action_choice = b3;
        }
    }

    if ((flags & 0x20) != 0) {
        ++p;
        if (found != NULL)
            found->action_id = p[0];
    }

    return (uint32_t)(uintptr_t)(p + 1);
}

/* 0x4375a0 */
uint32_t AM_FASTCALL Net_SendMsgType6(void *arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, int32_t arg_5)
{
    AM_TRACE(0x4375a0);
    struct Msg425330 msg;
    uint32_t eax = *(uint32_t *)arg_1;
    uint8_t cl = (uint8_t)arg_5;
    uint32_t edx = arg_3;

    msg.msg_len = 0x14;
    msg.msg_len = 0x6;
    msg.object_id = eax;
    msg.msg_len = edx;
    msg.msg_len = cl;

    if (arg_5 == 0) {
        msg.msg_len = 0;
        ((struct Msg425330 *)(&msg))->Net_AppendMsgToSendBuffer();
    } else {
        uint32_t ecx = (unsigned int)(g_obj_4b4188);
        uint32_t ret = Obj4b4188_RemapIdPlayerBitsViaArray218(arg_5);
        msg.msg_len = ret;
        ((struct Msg425330 *)(&msg))->Net_AppendMsgToSendBuffer();
    }

    return 0xc;
}

/* 0x437610 */
uint32_t ObjUntyped::Net_SendMsgType7(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x437610);
    struct Msg425330 msg;
    msg.msg_len = 0x14;
    msg.object_id = *(uint32_t *)arg_1;
    msg.msg_len = 0x7;
    ((struct Msg425330 *)(&msg))->Net_AppendMsgToSendBuffer();
    return 0;
}

/* 0x437640 */
uint32_t ObjUntyped::Net_AppendMsgType0x14Array218Entry_437640(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x437640);
    struct NetConnection *obj = (struct NetConnection *)arg_1;
    uint32_t arg0 = obj->field_0x000;
    uint32_t arg1 = obj->field_0x004;
    int8_t arg2 = obj->field_0x074;

    struct Msg425330 msg;
    msg.msg_len = 0x14;
    msg.object_id = arg0;
    msg.object_id = arg1;
    msg.object_id = (uint32_t)arg2;

    ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_GetArray218Entry(arg2);

    ((struct Msg425330 *)(&msg))->Net_AppendMsgToSendBuffer();

    return 0;
}

/* 0x437680 */
uint32_t AM_FASTCALL Rec4e30ec_ApplyDamageFromMsg_437680(struct MapObject *arg_1, struct ObjectMsg *arg_2)
{
    AM_TRACE(0x437680);
    struct ObjectMsgAttackDamage *msg = &arg_2->u.obj_c6;
    uint32_t attacker;

    if (msg->attacker_id != 0) {
        attacker = Obj4b4188_RemapIdPlayerBitsViaGetValue(msg->attacker_id);
        return Obj_ApplyDamage_431c80((int32_t)arg_1, (void *)(int32_t)msg->damage,
                         (int32_t)msg->field_0x00e, msg->position, 0,
                         attacker);
    }

    return Obj_ApplyDamage_431c80((int32_t)arg_1, (void *)(int32_t)msg->damage,
                     (int32_t)msg->field_0x00e, msg->position, 0, 0);
}

/* 0x4376d0 */
uint32_t ObjectMsg::FindRecordThenDispatchOnShort2_4376d0(void)
{
    struct ObjectMsg * arg_1 = this;
    AM_TRACE(0x4376d0);
    uint32_t eax;
    uint16_t ax;

    eax = ((struct ObjUntyped *)(arg_1->target_object_id))->ObjId_FindRecord();
    if (eax == 0) {
        return 0;
    }
    ax = arg_1->msg_type;
    if (ax == 6) {
        Rec4e30ec_ApplyDamageFromMsg_437680((struct MapObject *)(eax), arg_1);
        return 0;
    }
    if (ax == 7) {
        ((struct MapObject *)(0))->Rec4e30ec_IfF68Is9AndF6aIs11ClearPosElse41ef00_437720();
        return 0;
    }
    if (ax == 0x1c) {
        Rec4e30ec_SetPositionFromMsg_437740(0, 0);
    }
    return 0;
}

/* 0x437720 */
uint32_t MapObject::Rec4e30ec_IfF68Is9AndF6aIs11ClearPosElse41ef00_437720(void)
{
    struct MapObject * record = this;
    AM_TRACE(0x437720);
    if (record->field_0x068 == 9 && record->field_0x06a == 11)
        return ((struct ObjUntyped *)((int32_t)(uintptr_t)record))->Rec4e30ec_ClearPosSetFlags64UpdateCell_4463b0();
    return ((struct ObjUntyped *)((int32_t)record->object_id))->Event_ClearPosAndGridMaskOfObjId_41ef00();
}

/* 0x437740 */
uint32_t AM_FASTCALL Rec4e30ec_SetPositionFromMsg_437740(struct MapObject *obj, struct ObjectMsg *msg)
{
    AM_TRACE(0x437740);

    if (obj->field_0x068 != 9 || obj->field_0x06a != 11) {
        if (obj != NULL && obj->cell != 0) {
            ((struct MapObject *)(obj))->Rec4e30ec_ClearPosAndGridMask_40e560();
            return Rec4e30ec_SetPosition(obj, (short *)(&msg->u.obj_c6.position));
        }
        return 0;
    }

    uint32_t index = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_FindIndexInArray218(msg->u.obj_c6.field_0x00e);
    if (((struct ObjUntyped *)(index))->Army_IsOccupied_41ac10() != 0)
        return 0;

    return SetPointAndCell_446530((struct Obj4490d0 *)obj, index, msg->u.obj_c6.position);
}

/* 0x4377b0 */
uint32_t ObjUntyped::fn_4377b0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4377b0);
    ((struct PathFollower *)arg_1)->reset_point = g_4e3aa4;
    return 0;
}
