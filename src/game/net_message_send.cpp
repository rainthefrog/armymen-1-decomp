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

/* 0x436ee0 */
uint32_t AM_FASTCALL Game_SetCaptureGameEntry(int32_t game, uint32_t entry_present)
{
    ((struct Game *)game)->has_capture_game_entry = entry_present;
    return 0;
}

/* 0x436ef0 */
void AM_FASTCALL Net_EncodeTrooperDelta(struct Message425330 *message, struct Trooper *trooper)
{
    uint8_t *entry_start;
    uint8_t *write_cursor;
    uint8_t delta_flags;
    int has_delta = 0;
    int32_t delta_x;
    int32_t delta_y;
    int32_t position_limit;

    entry_start = (uint8_t *)message + message->length;
    write_cursor = entry_start;
    delta_flags = (uint8_t)trooper->object_id & 7;

    delta_x = (int32_t)trooper->position[0] - (int32_t)trooper->last_sent_position[0];
    delta_y = (int32_t)trooper->position[1] - (int32_t)trooper->last_sent_position[1];
    if (delta_x < 0) delta_x = -delta_x;
    if (delta_y < 0) delta_y = -delta_y;
    position_limit = g_positionDeltaLimits[g_netConnection->slot_count];
    if (delta_x > position_limit || delta_y > position_limit) {
        delta_flags |= 0x80;
        has_delta = 1;
        *++write_cursor = (uint8_t)(trooper->position[0] >> 8);
        *++write_cursor = (uint8_t)trooper->position[0];
        *++write_cursor = (uint8_t)(trooper->position[1] >> 8);
        *++write_cursor = (uint8_t)trooper->position[1];
        trooper->sent_packed_position = trooper->packed_position;
        g_positionDeltaCount++;
    }

    if (((uint16_t)trooper->last_sent_direction ^ (uint16_t)trooper->direction) & 0xfff0) {
        delta_flags |= 0x40;
        has_delta = 1;
        *++write_cursor = (uint8_t)trooper->direction;
        trooper->last_sent_direction = trooper->direction;
        g_directionDeltaCount++;
    }

    if (((trooper->aim_range ^ trooper->last_sent_aim_range) & 0xfff0) != 0
        || trooper->last_sent_aim_elevation != trooper->aim_elevation
        || trooper->last_sent_aim_direction != trooper->aim_direction
        || trooper->fire_action != trooper->sent_fire_action) {
        delta_flags |= 0x08;
        has_delta = 1;
        *++write_cursor = (uint8_t)(((int32_t)trooper->aim_range + 0xf) >> 4);
        *++write_cursor = trooper->aim_elevation;
        *++write_cursor = trooper->aim_direction;
        *++write_cursor = (uint8_t)trooper->fire_action;
        trooper->last_sent_aim_elevation = trooper->aim_elevation;
        trooper->last_sent_aim_range = trooper->aim_range;
        trooper->last_sent_aim_direction = trooper->aim_direction;
        trooper->sent_fire_action = trooper->fire_action;
        g_aimDeltaCount++;
    }

    if (trooper->previous_stored_action != trooper->held_mode) {
        delta_flags |= 0x20;
        has_delta = 1;
        *++write_cursor = (uint8_t)trooper->held_mode;
        g_actionDeltaCount++;
    }

    if (write_cursor != entry_start) {
        *entry_start = delta_flags;
        message->length = (uint16_t)(message->length + (write_cursor - entry_start) + 1);
    }
    if (has_delta) {
        g_trooperDeltaCount++;
    }
}

struct Message425330Length18 {
    struct Message425330 hdr;
    uint32_t target_id;
    uint32_t argument;
    uint32_t position;
    uint8_t field_0x008;
    uint8_t unknown_0x15[3];
};

/* 0x4370c0 */
uint32_t AM_FASTCALL Net_QueueArmyItemLink(struct ArmyItem *item, uint32_t target_id_ptr, uint32_t link_argument)
{
    struct Message425330Length18 msg;
    msg.hdr.length = 0x18;
    msg.hdr.message_code = 0xd;
    msg.hdr.object_id = item->object_id;
    if (target_id_ptr != 0) {
        msg.target_id = *(uint32_t *)(uintptr_t)target_id_ptr & 0xe3ffffff;
    }
    msg.argument = link_argument;
    msg.position = (uint32_t)item->position;
    msg.field_0x008 = (uint8_t)item->direction_storage;
    ((struct Message425330 *)((struct Message425330 *)&msg))->Net_AppendBatchMessage();
    return 0;
}

/* 0x437110 */
void ArmyItem::Net_QueueArmyDeploy(void)
{
    struct ArmyItem * item = this;
    struct ObjectMessage msg;

    msg.length = 0x10;
    msg.message_code = 0xc;
    msg.object_id = item->object_id;
    msg.payload.k2_cc.x = item->position_x;
    msg.payload.k2_cc.y = item->position_y;
    msg.payload.k2_cc.angle = item->direction;

    ((struct Message425330 *)((struct Message425330 *)&msg))->Net_AppendBatchMessage();
}

/* 0x437150 */
uint32_t AM_FASTCALL Net_QueueTrooperDamage(struct Trooper *trooper, uint32_t damage, uint32_t damage_type, const int16_t *impact_position, uint32_t attacker_id)
{
    struct ObjectMessagePointPayload msg;

    msg.header.object_id = trooper->object_id;
    msg.sprite_angle = (uint8_t)damage_type;
    msg.override_speed = (uint16_t)damage;
    msg.header.length = 0x14;
    msg.header.message_code = 1;
    msg.position_x = (uint16_t)impact_position[0];
    msg.position_y = (uint16_t)impact_position[1];
    msg.override_point = (int32_t)Net_MapObjectIdToSession(attacker_id);
    ((struct Message425330 *)(&msg.header))->Net_AppendBatchMessage();
    return 0;
}

/* 0x4371b0 */
uint32_t ObjUntyped::Net_QueueTrooperSound(void)
{
    void * object_id_ptr = (void *)this;
    struct Message425330 msg;
    uint32_t eax = *(uint32_t *)object_id_ptr;
    msg.length = 0x8;
    msg.object_id = eax;
    ((struct Message425330 *)(&msg))->Net_AppendBatchMessage();
    return 0;
}

/* 0x4371e0 */
uint32_t ObjUntyped::Net_QueueTrooperRemoval(void)
{
    void * object_id_ptr = (void *)this;
    struct Message425330 msg;
    uint32_t eax = *(uint32_t *)object_id_ptr;
    msg.length = 0x8;
    msg.object_id = eax;
    ((struct Message425330 *)(&msg))->Net_AppendBatchMessage();
    return 0;
}

/* 0x437210 */
uint32_t ObjectMessage::Net_DispatchTrooperMessage(void)
{
    struct ObjectMessage * message = this;
    struct Trooper *obj;

    switch ((uint16_t)message->message_code) {
    case 1:
        if (((struct ObjUntyped *)((((int32_t)message->object_id >> 26) & 7) - 1))->Army_IsLocallyControlled() != 0) {
            union {
                uint16_t position_words[2];
                uint32_t impact_position;
            } point;
            point.position_words[0] = message->payload.unit.position_x;
            point.position_words[1] = message->payload.unit.field_0x00e;
            uint32_t source_id = Net_MapObjectIdToLocal(message->payload.unit.attacker_id);
            obj = ((struct ObjUntyped *)(message->object_id))->ArmyItem_FindTrooperById();
            if (obj != NULL) {
                Trooper_HandleDamage(obj, (int16_t)message->payload.unit.damage,
                                                        (int32_t)message->payload.unit.damage_type, &point.impact_position, source_id);
            }
        }
        return 0;
    case 0xf:
        obj = ((struct ObjUntyped *)(message->object_id))->ArmyItem_FindTrooperById();
        if (obj != NULL) {
            return ((struct Trooper *)(obj))->Trooper_PlayActionSound();
        }
        return 0;
    case 0x10:
        obj = ((struct ObjUntyped *)(message->object_id))->ArmyItem_FindTrooperById();
        if (obj != NULL) {
            ((struct Trooper *)(obj))->Trooper_Remove();
        }
        return 0;
    }
    return 0;
}

/* 0x4372f0 */
uint32_t ObjectMessage::Net_DispatchArmyItemMessage(uint32_t a2)
{
    struct ObjectMessage * message = this;
    uint32_t dispatch_code;

    dispatch_code = 0;
    dispatch_code &= 0xFFFF;
    dispatch_code |= (uint32_t)(uint16_t)message->message_code;

    if (dispatch_code == 0) {
        return ((struct ObjectMessage *)(message))->Net_ApplyTrooperDeltas();
    }
    dispatch_code -= 0xc;
    if (dispatch_code == 0) {
        return ((struct ObjectMessage *)(message))->Net_ApplyArmyDeploy();
    }
    dispatch_code -= 1;
    if (dispatch_code != 0) {
        return dispatch_code;
    }
    return ((struct ObjectMessage *)(message))->Net_ApplyArmyItemLink();
}

/* 0x437320 */
uint32_t ObjectMessage::Net_ApplyArmyItemLink(void)
{
    struct ObjectMessage * message = this;
    struct ArmyItem *ebx;
    struct ArmyItem *edi;
    uint32_t eax;
    uint32_t length_word;

    ebx = ((struct ObjUntyped *)(message->object_id))->Army_FindItemById();
    if (ebx == NULL) {
        goto	end;
    }

    if (message->length == 0) {
        eax = message->payload.obj_c6.attacker_id;
        length_word = 0;
        ArmyItem_ExitVehicle((struct ArmyItem *)(eax), length_word, message->object_id);
        goto	end;
    }

    eax = ebx->object_id;
    eax = eax & 0x1c000000;
    length_word = message->length;
    length_word = length_word | eax;
    message->length = length_word;

    edi = ((struct ObjUntyped *)(ebx->object_id))->Army_GetItemById();
    if (edi == NULL) {
        goto	end;
    }

    if (edi->trooper_count == 0) {
        Vehicle_DeployAndNotify(message->object_id, (uint32_t)&message->payload.obj_c6.attacker_id, (uint32_t)edi);
    }

    ArmyItem_EnterVehicle((struct ArmyItem *)((int32_t)edi), (struct ArmyItem *)((int32_t)ebx));

end:
    return 0;
}

/* 0x437390 */
uint32_t ObjectMessage::Net_ApplyArmyDeploy(void)
{
    struct ObjectMessage * message = this;
    struct ArmyItem *item;

    item = ((struct ObjUntyped *)(message->object_id))->Army_FindItemById();
    if (item != NULL) {
        ArmyItem_Deploy(item, message->payload.k2_cc.angle,
                          message->payload.k2_cc.x, 2, 0);
    }
    return 0;
}

/* 0x4373c0 */
void ArmyItem::Net_QueueTrooperDeltas(void)
{
    struct ArmyItem * item = this;
    struct {
        struct Message425330 hdr;
        uint8_t delta_payload[0xc0];
    } msg;
    int32_t unit_index;

    if (((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(item->object_id) - 1))->Army_IsLocallyControlled() == 0) {
        return;
    }

    msg.hdr.length = 8;
    msg.hdr.message_code = 0;
    msg.hdr.object_id = item->object_id;

    for (unit_index = 0; unit_index <= item->last_trooper_index; unit_index++) {
        Net_EncodeTrooperDelta((struct Message425330 *)(&msg), item->troopers[unit_index]);
    }

    if (msg.hdr.length != 8) {
        ((struct Message425330 *)(&msg.hdr))->Net_AppendBatchMessage();
    }
}

/* 0x437440 */
uint32_t ObjectMessage::Net_ApplyTrooperDeltas(void)
{
    struct ObjectMessage * message = this;
    struct ArmyItem *item;
    uint8_t *delta_cursor;
    uint8_t *message_end;
    uint32_t decode_result;

    item = ((struct ObjUntyped *)(message->object_id))->Army_FindItemById();
    decode_result = (uint32_t)(uintptr_t)item;
    if (item == 0)
        return decode_result;

    delta_cursor = (uint8_t *)&message->payload;
    message_end = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)message + message->length);
    while ((uintptr_t)delta_cursor < (uintptr_t)message_end) {
        decode_result = Net_DecodeTrooperDelta(delta_cursor, item);
        delta_cursor = (uint8_t *)(uintptr_t)decode_result;
    }

    return decode_result;
}

/* 0x437480 */
uint32_t AM_FASTCALL Net_DecodeTrooperDelta(void *delta_entry, struct ArmyItem *item)
{
    uint8_t *read_cursor = (uint8_t *)delta_entry;
    uint8_t delta_flags = read_cursor[0];
    struct Trooper *found = NULL;
    int32_t unit_index;

    if (item->last_trooper_index >= 0) {
        for (unit_index = 0; unit_index <= item->last_trooper_index; ++unit_index) {
            struct Trooper *candidate = item->troopers[unit_index];
            if ((candidate->object_id & 7) == (delta_flags & 7)) {
                found = candidate;
                break;
            }
        }
    }

    if ((delta_flags & 0x80) != 0) {
        uint16_t position_x;
        uint16_t position_y;

        ++read_cursor;
        position_x = (uint16_t)(((uint16_t)read_cursor[0] << 8) | read_cursor[1]);
        read_cursor += 2;
        position_y = (uint16_t)(((uint16_t)read_cursor[0] << 8) | read_cursor[1]);
        ++read_cursor;

        if (found != NULL)
            ((struct ActionState *)(found->action_state))->ActionState_SetSpritePosition(((uint32_t)position_y << 16) | (uint32_t)position_x);
    }

    if ((delta_flags & 0x40) != 0) {
        uint8_t value;

        ++read_cursor;
        value = read_cursor[0];
        if (found != NULL) {
            found->direction = (int16_t)value;
            found->heading = (int32_t)(int16_t)value;
        }
    }

    if ((delta_flags & 0x10) != 0)
        ++read_cursor;

    if ((delta_flags & 8) != 0) {
        uint8_t scaled_aim_range;
        uint8_t b1;
        uint8_t b2;
        uint8_t b3;

        ++read_cursor;
        scaled_aim_range = read_cursor[0];
        b1 = read_cursor[1];
        b2 = read_cursor[2];
        b3 = read_cursor[3];
        read_cursor += 3;
        if (found != NULL) {
            found->aim_range = (uint16_t)((uint16_t)scaled_aim_range << 4);
            found->aim_elevation = b1;
            found->aim_direction = b2;
            found->fire_action = b3;
        }
    }

    if ((delta_flags & 0x20) != 0) {
        ++read_cursor;
        if (found != NULL)
            found->action = read_cursor[0];
    }

    return (uint32_t)(uintptr_t)(read_cursor + 1);
}

/* 0x4375a0 */
uint32_t AM_FASTCALL Net_QueueMapObjectDamage(void *object_id_ptr, uint32_t arg_2, uint32_t copied_word, uint32_t arg_4, int32_t attacker_id)
{
    struct Message425330 msg;
    uint32_t eax = *(uint32_t *)object_id_ptr;
    uint8_t attacker_low_byte = (uint8_t)attacker_id;
    uint32_t payload_word = copied_word;

    msg.length = 0x14;
    msg.length = 0x6;
    msg.object_id = eax;
    msg.length = payload_word;
    msg.length = attacker_low_byte;

    if (attacker_id == 0) {
        msg.length = 0;
        ((struct Message425330 *)(&msg))->Net_AppendBatchMessage();
    } else {
        uint32_t ecx = (unsigned int)(g_netConnection);
        uint32_t mapped_attacker_id = Net_MapObjectIdToSession(attacker_id);
        msg.length = mapped_attacker_id;
        ((struct Message425330 *)(&msg))->Net_AppendBatchMessage();
    }

    return 0xc;
}

/* 0x437610 */
uint32_t ObjUntyped::Net_QueueMapObjectClear(void)
{
    void * object_id_ptr = (void *)this;
    struct Message425330 msg;
    msg.length = 0x14;
    msg.object_id = *(uint32_t *)object_id_ptr;
    msg.length = 0x7;
    ((struct Message425330 *)(&msg))->Net_AppendBatchMessage();
    return 0;
}

/* 0x437640 */
uint32_t ObjUntyped::Net_QueueMapObjectPosition(void)
{
    void * object = (void *)this;
    struct NetConnection *obj = (struct NetConnection *)object;
    uint32_t arg0 = obj->leading_word;
    uint32_t position = obj->following_word;
    int8_t slot_index = obj->record_lookup_payload;

    struct Message425330 msg;
    msg.length = 0x14;
    msg.object_id = arg0;
    msg.object_id = position;
    msg.object_id = (uint32_t)slot_index;

    ((struct NetConnection *)(g_netConnection))->Net_GetSlotArmy(slot_index);

    ((struct Message425330 *)(&msg))->Net_AppendBatchMessage();

    return 0;
}

/* 0x437680 */
uint32_t AM_FASTCALL Net_ApplyMapObjectDamage(struct MapObject *object, struct ObjectMessage *message)
{
    struct MapObjectDamage *msg = &message->payload.obj_c6;
    uint32_t attacker;

    if (msg->attacker_id != 0) {
        attacker = Net_MapObjectIdToLocal(msg->attacker_id);
        return MapObject_DispatchAdjustedDamage((int32_t)object, (void *)(int32_t)msg->damage,
                         (int32_t)msg->damage_type, msg->position, 0,
                         attacker);
    }

    return MapObject_DispatchAdjustedDamage((int32_t)object, (void *)(int32_t)msg->damage,
                     (int32_t)msg->damage_type, msg->position, 0, 0);
}

/* 0x4376d0 */
uint32_t ObjectMessage::Net_DispatchMapObjectMessage(void)
{
    struct ObjectMessage * message = this;
    uint32_t target_object;
    uint16_t ax;

    target_object = ((struct ObjUntyped *)(message->object_id))->Map_FindObjectById();
    if (target_object == 0) {
        return 0;
    }
    ax = message->message_code;
    if (ax == 6) {
        Net_ApplyMapObjectDamage((struct MapObject *)(target_object), message);
        return 0;
    }
    if (ax == 7) {
        ((struct MapObject *)(0))->MapObject_ClearPosition();
        return 0;
    }
    if (ax == 0x1c) {
        Net_ApplyMapObjectPosition(0, 0);
    }
    return 0;
}

/* 0x437720 */
uint32_t MapObject::MapObject_ClearPosition(void)
{
    struct MapObject * object = this;
    if (object->type == 9 && object->subtype == 11)
        return ((struct ObjUntyped *)((int32_t)(uintptr_t)object))->MapObject_RemoveFromGrid();
    return ((struct ObjUntyped *)((int32_t)object->object_id))->Event_ClearMapObjectPosition();
}

/* 0x437740 */
uint32_t AM_FASTCALL Net_ApplyMapObjectPosition(struct MapObject *object, struct ObjectMessage *message)
{

    if (object->type != 9 || object->subtype != 11) {
        if (object != NULL && object->cell_index != 0) {
            ((struct MapObject *)(object))->MapObject_ClearPositionAndGrid();
            return MapObject_SetPosition(object, (short *)(&message->payload.obj_c6.position));
        }
        return 0;
    }

    uint32_t army_slot = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(message->payload.obj_c6.damage_type);
    if (((struct ObjUntyped *)(army_slot))->Army_IsLocallyControlled() != 0)
        return 0;

    return Object_SetPointAndCell((struct Sarge *)object, army_slot, message->payload.obj_c6.position);
}

/* 0x4377b0 */
uint32_t ObjUntyped::PathFollower_ResetPoint(void)
{
    int32_t path = (int32_t)this;
    ((struct PathFollower *)path)->current_waypoint = g_emptyPosition;
    return 0;
}
