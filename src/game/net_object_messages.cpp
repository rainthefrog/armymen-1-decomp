#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

/* 0x44b0e0 */
void AM_FASTCALL Net_QueueArmyObjectUpdate(struct Sarge *object, int32_t force_update)
{
    struct ObjectMessage msg;

    if (force_update == 0 &&
        object->previous_cell == object->cell &&
        object->stored_facing_angle == (uint16_t)object->direction &&
        object->prior_action == object->last_action &&
        object->previous_movement_flags == object->placement_word)
        return;

    if (object->hit_points == 0)
        return;

    msg.length = 0x14;
    msg.message_code = 0x16;
    msg.object_id = object->field_0x000;
    msg.payload.k6_16.position = (uint32_t)object->update_position;
    msg.payload.k6_16.fire_angle_div16 = (uint8_t)((object->aim_range_low + 15u) >> 4);
    msg.payload.k6_16.fire_range = object->fire_angle;
    msg.payload.k6_16.weapon_type = object->weapon_type;
    msg.payload.k6_16.direction = object->army_index;
    msg.payload.k6_16.action = (uint8_t)object->type;
    msg.payload.k6_16.weapon_index = (uint8_t)object->weapon_slot;
    msg.payload.k6_16.health = object->hit_points;
    ((struct Message425330 *)((struct Message425330 *)&msg))->Net_AppendBatchMessage();
}

/* 0x44b190 */
uint32_t AM_FASTCALL Net_QueueArmyObjectDamage(struct DamageableObject *object, uint32_t damage, uint32_t damage_type, const struct PositionPair *position, uint32_t attacker_id)
{
    struct {
        struct Message425330 hdr;
        uint32_t attacker_id_word;
        uint16_t field_0x00c;
        uint16_t field_0x00e;
        uint16_t damage_word;
        uint8_t damage_type_byte;
    } msg;
    uint32_t mapped_attacker_id;

    msg.hdr.length = 0x14;
    msg.hdr.message_code = 1;
    msg.hdr.object_id = object->object_id;
    msg.field_0x00c = position->position_x;
    msg.field_0x00e = position->position_y;
    msg.damage_word = (uint16_t)damage;
    msg.damage_type_byte = (uint8_t)damage_type;
    mapped_attacker_id = Net_MapObjectIdToSession(attacker_id);
    msg.attacker_id_word = mapped_attacker_id;
    ((struct Message425330 *)(&msg.hdr))->Net_AppendBatchMessage();
    return mapped_attacker_id;
}

/* 0x44b1f0 */
void AM_FASTCALL Net_QueueArmyObjectAction(struct Sarge *object, struct Vehicle *vehicle, uint32_t action)
{
    struct ObjectMessage msg;
    uint32_t linked_id = (vehicle != NULL) ? (vehicle->object_id & 0xe3ffffffu) : action;

    msg.length = 0x18;
    msg.message_code = 0x17;
    msg.object_id = object->field_0x000;
    msg.payload.k6_c17.linked_object_id = linked_id;
    msg.payload.k6_c17.action = action;
    msg.payload.k6_c17.position = object->position;
    msg.payload.k6_c17.direction = object->field_0x008_b0;

    ((struct Message425330 *)((struct Message425330 *)&msg))->Net_AppendBatchMessage();
}

struct Message425330Length1c {
    struct Message425330 hdr;
    uint32_t owner_id;
    uint32_t object_field_0x004;
    uint32_t argument1;
    int32_t weapon_count;
    uint32_t argument2;
};

/* 0x44b250 */
uint32_t AM_FASTCALL Net_QueueArmyObjectRecord(uint32_t target, void *arg_2, uint32_t mode, uint32_t category)
{
    struct Message425330Length1c msg;
    struct Sarge *obj = (struct Sarge *)(uintptr_t)target;
    struct MapObject *item = (struct MapObject *)arg_2;

    msg.hdr.length = 0x1c;
    msg.hdr.object_id = obj->field_0x000;
    msg.hdr.message_code = 0x19;
    msg.owner_id = Net_MapObjectIdToSession(item->object_id);
    msg.object_field_0x004 = item->packed_position;
    msg.argument1 = mode;
    msg.argument2 = category;
    msg.weapon_count = item->weapon->use_count;

    ((struct Message425330 *)((struct Message425330 *)&msg))->Net_AppendBatchMessage();

    return 0;
}

/* 0x44b2b0 */
void AM_FASTCALL Net_QueueArmyObjectKill(struct Sarge *object, uint32_t killer_slot)
{
    struct ObjectMessagePointPayload msg;
    int32_t killer_army;

    killer_army = (int32_t)(int16_t)((struct ObjUntyped *)(killer_slot))->Obj4b4188_GetArray218Entry_418bb0();
    msg.header.length = 0x14;
    msg.header.message_code = 0x14;
    msg.header.object_id = object->field_0x000;
    msg.override_point = killer_army;
    msg.position_x_word = object->position;
    msg.speed_word = object->action;
    ((struct Message425330 *)(&msg.header))->Net_AppendBatchMessage();
}

/* 0x44b300 */
uint32_t ObjUntyped::Net_QueueArmyObjectRelease(void)
{
    void * object_id_ptr = (void *)this;
    struct Message425330 msg;
    msg.length = 0xc;
    msg.object_id = *(uint32_t *)object_id_ptr;
    msg.length = 0x15;
    ((struct Message425330 *)(&msg))->Net_AppendBatchMessage();
    return 0;
}

/* 0x44b330 */
uint32_t AM_FASTCALL Net_QueueArmyCounterEvent(void *object_id_ptr, uint32_t counter_kind, uint32_t arg_3)
{
    struct Message425330 msg;
    uint32_t eax = *(uint32_t *)object_id_ptr;
    uint8_t counter_kind_byte = (uint8_t)counter_kind;

    msg.length = 0x10;
    msg.object_id = eax;
    msg.length = 0x1a;
    msg.object_id = eax;
    msg.length = counter_kind_byte;

    ((struct Message425330 *)(&msg))->Net_AppendBatchMessage();

    return 0;
}

/* 0x44b370 */
uint32_t ObjectMessage::Net_ApplyArmyCounterEvent(void)
{
    struct ObjectMessage * message = this;
    uint32_t army_index = ((message->object_id >> 26) & 7u) - 1u;
    int32_t arg1 = (int32_t)message->payload.k6_1a.counter_type;
    uint32_t arg3 = message->payload.k6_1a.event_argument;
    return AirSupport_RequestEvent(arg1, army_index, arg3);
}

/* 0x44b390 */
uint32_t ObjectMessage::Net_DispatchArmyObjectMessage(void)
{
    struct ObjectMessage * message = this;
    uint32_t code = (uint16_t)message->message_code;
    switch (code) {
    case 1:
        return ((struct ObjectMessage *)(message))->Net_ApplyArmyObjectDamage();
    case 20:
        return ((struct ObjectMessage *)((int32_t)(intptr_t)message))->Net_ApplyArmyObjectKill();
    case 21:
        return ((struct ObjUntyped *)((uint32_t)(uintptr_t)message))->Net_ApplyArmyObjectRelease();
    case 22:
        return ((struct ObjectMessage *)((int32_t)(intptr_t)message))->Net_ApplyArmyObjectUpdate();
    case 23:
        return ((struct ObjUntyped *)((int32_t)(intptr_t)message))->Net_ApplyArmyObjectAction();
    case 25:
        return ((struct ObjectMessage *)((int32_t)(intptr_t)message))->Net_ApplyArmyObjectRecord();
    case 26:
        return ((struct ObjectMessage *)((int32_t)(intptr_t)message))->Net_ApplyArmyCounterEvent();
    default:
        return code - 1U;
    }
}

/* 0x44b410 */
uint32_t ObjectMessage::Net_ApplyArmyObjectUpdate(void)
{
    struct ObjectMessage * message = this;
    struct ArmyObjectUpdate *payload = &message->payload.k6_16;
    struct Sarge *obj = ((struct ObjUntyped *)(message->object_id))->Army_GetSargeByObjectId();
    uint32_t update_result;

    if (obj == NULL)
        return 0;

    update_result = (uint32_t)(uintptr_t)obj;
    if (obj->action_state != NULL)
        ((struct ActionState *)(obj->action_state))->ActionState_SetSpritePosition(payload->position);

    obj->move_heading = payload->direction;
    obj->heading = payload->direction;
    obj->action = payload->action;
    obj->hit_points = payload->health;
    obj->aim_range = (uint16_t)((uint16_t)payload->fire_angle_div16 << 4);
    obj->fire_angle = payload->fire_range;

    if (obj->weapon_type != 0) {
        uint32_t active_weapon_kind = (uint32_t)obj->weapon_type;
        if (obj->current_weapon != NULL &&
            (uint32_t)obj->current_weapon->type != active_weapon_kind)
            obj->weapon_type = 0;
    }

    if (obj->weapon_type != 0)
        return obj->weapon_type;

    obj->weapon_type = payload->weapon_type;
    update_result = payload->weapon_index;
    if ((int32_t)obj->weapon_slot != (int32_t)update_result) {
        struct Weapon *next = (struct Weapon *)obj->weapon_slots[update_result];
        update_result = (uint32_t)(uintptr_t)next;
        if (next != NULL && obj->action_state != NULL) {
            obj->weapon_slot = (int8_t)payload->weapon_index;
            obj->current_weapon = next;
            update_result = ((struct Trooper *)(obj))->Trooper_UpdateWeaponAnimationIndex();
        }
    }
    return update_result;
}

/* 0x44b4e0 */
uint32_t ObjectMessage::Net_ApplyArmyObjectDamage(void)
{
    struct ObjectMessage * message = this;
    int32_t target_army = (int32_t)OBJID_ARMY_PLUS1(message->object_id) - 1;
    if (((struct ObjUntyped *)(target_army))->Army_IsLocallyControlled() == 0)
        return 0;

    const struct ArmyObjectDamage *damage_payload = &message->payload.k6_c1;
    uint32_t impact_position = (uint32_t)damage_payload->position_y << 16 | damage_payload->position_x;
    uint32_t local_attacker_id = Net_MapObjectIdToLocal(damage_payload->attacker_id);
    struct Sarge *target = ((struct ObjUntyped *)(message->object_id))->Army_GetSargeByObjectId();
    if (target == NULL)
        return 0;

    return DamageableObject_ApplyDamage((struct DamageableObject *)target, damage_payload->damage, damage_payload->damage_type,
                     (const short *)&impact_position, local_attacker_id);
}

/* 0x44b550 */
uint32_t ObjUntyped::Net_ApplyArmyObjectAction(void)
{
    int32_t message_address = (int32_t)this;
    struct ObjectMessage *msg = (struct ObjectMessage *)(intptr_t)message_address;
    struct Sarge *obj = ((struct ObjUntyped *)(msg->object_id))->Army_GetSargeByObjectId();

    if (obj == NULL) {
        return 0;
    }

    struct ArmyObjectAction *payload = &msg->payload.k6_c17;
    uint32_t action_code = payload->action;
    switch (action_code) {
    case 1: {
        uint32_t vehicle_id = payload->linked_object_id | (obj->field_0x000 & 0x1c000000);
        payload->linked_object_id = vehicle_id;
        struct ArmyItem *item = ((struct ObjUntyped *)(vehicle_id))->Army_GetItemById();
        if (item == NULL) {
            return 0;
        }
        if (item->trooper_count == 0) {
            Vehicle_DeployAndNotify(
                (uint32_t)(uintptr_t)item,
                (uint32_t)(uintptr_t)&payload->position,
                payload->direction);
        }
        return Sarge_EnterVehicle(obj, (struct Vehicle *)item);
    }
    case 2:
        return Sarge_Deploy(obj, &payload->position, 0, 0);
    case 3:
        return ((struct ObjUntyped *)((int32_t)((obj->field_0x000 >> 26) & 7) - 1))->Army_DetachSargeAndFreeName();
    case 0:
        ((struct Sarge *)(obj))->Sarge_ExitVehicle();
        return 0;
    default:
        return action_code;
    }
}

/* 0x44b5f0 */
uint32_t ObjectMessage::Net_ApplyArmyObjectRecord(void)
{
    struct ObjectMessage * message = this;
    uint32_t record_mode = message->payload.k6_c17.position;
    if (g_netConnection->is_host == 0 && (record_mode == 0 || record_mode == 1))
        return record_mode;

    struct Sarge *target = ((struct ObjUntyped *)(message->object_id))->Army_GetSargeByObjectId();
    if (target == NULL)
        return 0;

    uint32_t local_object_id = Net_MapObjectIdToLocal(message->payload.k6_c17.linked_object_id);
    struct Sarge *object = (struct Sarge *)((struct ObjUntyped *)((int32_t)local_object_id))->ObjectId_Find();
    if (object == NULL)
        return 0;

    Object_SetPositionAndCell((struct ObjectHeader *)object, (short *)(&message->payload.k6_c17.action));
    object->current_weapon->use_count = (int16_t)message->payload.k6_c17.weapon_count;
    uint32_t weapon_category = ((struct ObjUntyped *)((int32_t)(intptr_t)object))->Item_GetSlotCategory();

    switch (record_mode) {
    case 1:
        Net_QueueArmyObjectRecord((unsigned int)(target), object, 3, weapon_category);
        Sarge_DropSlotItem(target, (int32_t)weapon_category, message->payload.k6_c17.action);
        return 0;
    case 2:
        Sarge_PickUpItem(target, (struct MapObject *)object, 0);
        return 0;
    case 3:
        Sarge_DropSlotItem(target, (int32_t)weapon_category, message->payload.k6_c17.action);
        return 0;
    default:
        return weapon_category;
    }
}

/* 0x44b6d0 */
uint32_t ObjectMessage::Net_ApplyArmyObjectKill(void)
{
    struct ObjectMessage * message = this;
    struct Sarge *target = ((struct ObjUntyped *)(message->object_id))->Army_GetSargeByObjectId();
    if (target == NULL)
        return 0;

    uint32_t killer_slot = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(message->payload.k6_14.killer_army);
    if (target->action_state != NULL)
        ((struct ActionState *)(target->action_state))->ActionState_SetSpritePosition(message->payload.k6_14.position);

    target->action = (int32_t)message->payload.k6_14.action;
    return Object_RecordKill(target, (int32_t)killer_slot);
}

/* 0x44b720 */
uint32_t ObjUntyped::Net_ApplyArmyObjectRelease(void)
{
    uint32_t object_id = (uint32_t)this;
    struct Sarge *obj = ((struct ObjUntyped *)(object_id))->Army_GetSargeByObjectId();
    if (obj != NULL) {
        return ((struct Sarge *)(obj))->Object_ReleaseKilledUnit();
    }
    return 0;
}
