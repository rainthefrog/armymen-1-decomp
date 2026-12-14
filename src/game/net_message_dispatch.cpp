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

/* 0x438120 */
uint32_t AM_FASTCALL Net_QueueSoundMessage(uint32_t position_x, uint32_t position_y, uint32_t explosion_sequence, uint32_t defer_sound, uint32_t sound_id)
{

    uint16_t v_si = (uint16_t)(position_x & 0xffff);
    uint16_t v_di = (uint16_t)(position_y & 0xffff);
    uint8_t v_cl = (uint8_t)(explosion_sequence & 0xff);
    uint8_t v_al = (uint8_t)(defer_sound & 0xff);
    uint32_t packed_sound_id = sound_id;

    ObjectId_Pack(0, 3, 6, 0);

    struct Message425330 msg;
    msg.length = 0x18;
    msg.object_id = 0xa;
    msg.object_id = (msg.object_id << 16) | v_di;
    msg.object_id = (msg.object_id & 0xffff0000) | v_si;
    ((uint8_t *)&msg)[29] = v_cl;
    ((uint8_t *)&msg)[28] = v_al;
    ((int32_t *)&msg)[3] = packed_sound_id;

    ((struct Message425330 *)(&msg))->Net_AppendBatchMessage();

    return 0;
}

/* 0x438180 */
uint32_t ObjectMessage::Object_PlayMessageSound(void)
{
    struct ObjectMessage * sound_message = this;
    return (uint32_t)Explosion_StartWithSfx(
        ((uint32_t)(uintptr_t)sound_message & 0xFFFF0000u) | sound_message->payload.k4.position_x,
        sound_message->payload.k4.position_y,
        sound_message->payload.k4.explosion_sequence,
        0,
        0,
        0,
        0,
        0,
        sound_message->payload.k4.defer_sound,
        0,
        (int32_t)sound_message->payload.k4.sound_id);
}

/* 0x4381b0 */
uint32_t ObjectMessage::Net_DispatchSoundMessage(void)
{
    struct ObjectMessage * object_message = this;
    uint32_t army_index;
    uint32_t kind_index;
    uint32_t object_index;
    uint32_t sound_type;
    uint32_t dispatch_result;

    dispatch_result = ObjectId_Unpack(object_message->object_id, &army_index, &kind_index, &sound_type, &object_index);
    if (sound_type == 6)
        dispatch_result = ((struct ObjectMessage *)(object_message))->Object_PlayMessageSound();
    return dispatch_result;
}

/* 0x4381f0 */
uint32_t NetMessage_ReturnZero(void)
{
    return 0;
}

/* 0x438200 */
uint32_t NetMessage_Nop1(void)
{
    return 0;
}

/* 0x438210 */
uint32_t AM_FASTCALL Object_PlaceAndRegister(uint32_t unused_param, int32_t placed_object, void *source_point)
{
    struct Sarge *obj = (struct Sarge *)(uintptr_t)placed_object;
    struct Point16 *source = (struct Point16 *)(uintptr_t)source_point;
    uint32_t node_result;
    int32_t owner_index;

    (void)unused_param;
    obj->point_x = source->x;
    obj->position_y = source->y;
    obj->stored_position_x = source->x;
    obj->stored_position_y = source->y;

    owner_index = ((int32_t)obj->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK;
    node_result = NodeList_LinkOwner((uint32_t)(owner_index - 1), 6,
        (struct TargetOwner *)(uintptr_t)obj, 0x8000000);
    return node_result != 0 ? 1U : 0U;
}

/* 0x438260 */
uint32_t ArmyItem::Object_AimAtLinkedTarget(void)
{
    struct ArmyItem * army_item = this;
    uint32_t aim_updated = 0;
    struct Game *game = (struct Game *)(uintptr_t)army_item->link_object;

    if ((game->flags & 0x08000000u) != 0 && ((struct ObjUntyped *)((int32_t)(uintptr_t)army_item))->Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull() != 0) {
        int32_t range_limit = (int32_t)((struct ObjUntyped *)((void *)army_item))->Object_GetWeaponRange();
        uint32_t linked_range = Game_GetFrameHandlerRange(game);
        if (range_limit < (int32_t)linked_range) {
            range_limit = (int32_t)linked_range;
        }
        int32_t object_limit = (int32_t)((struct Trooper *)((struct Trooper *)(uintptr_t)army_item->link_object))->Point_ApproximateDistance();
        if (object_limit < range_limit) {
            uint32_t source_point = (uint32_t)army_item->position;
            uint32_t target_position = TargetNode_GetTargetPosition(
                (int32_t)(uintptr_t)army_item->link_object, source_point);
            uint32_t angle = Math_GetPointAngle((const int16_t *)&source_point,
                                       (const int16_t *)&target_position);
            Object_StoreAimAngle((struct Sprite *)(uintptr_t)army_item, (uint16_t)(int16_t)angle);
            aim_updated = 1;
        }
    }
    return aim_updated;
}

/* 0x4382e0 */
uint32_t AM_FASTCALL Object_StoreAimAngle(struct Sprite *army_item, uint16_t aim_angle)
{
    *(uint16_t *)&army_item->draw_or_sound_word = aim_angle;
    return (uint32_t)(army_item);
}

static uint32_t direction_index(int32_t dy, int32_t distance)
{
    const double *scale = (const double *)(uintptr_t)am_addr_0x4a0d08;
    uint32_t index;
    double product;
    __asm {
        fild dy
        fidiv distance
        mov eax, scale
        fmul qword ptr [eax]
        fstp qword ptr product
    }
    index = (uint32_t)(int64_t)product;
    return index;
}

/* 0x4382f0 */
uint32_t AM_FASTCALL Object_FireAtTarget(struct MapObject *firing_object, struct MapObject *target_object)
{
    uint32_t army_occupied = ((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(firing_object->object_id) - 1))->Army_IsLocallyControlled();
    if ((army_occupied && firing_object->hit_points <= 0) || !target_object)
        return army_occupied;
    if (!firing_object->weapon)
        return 0;

    int32_t horizontal_delta = target_object->x - firing_object->position_x;
    int32_t vertical_delta = target_object->y - firing_object->position_y;
    int32_t target_distance = Math_ApproximatePointDistance(&firing_object->position_x, &target_object->x);
    int32_t max_range = ((struct ObjUntyped *)(firing_object->weapon->type))->Weapon_GetMaxRange();
    int32_t min_range = ((struct ObjUntyped *)(firing_object->weapon->type))->Weapon_GetMinRange();
    if (target_distance < min_range || target_distance > max_range) {
        army_occupied = ((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(firing_object->object_id) - 1))->Army_IsLocallyControlled();
        if (army_occupied)
            return army_occupied;
    }

    uint32_t index = direction_index(vertical_delta, target_distance);
    int32_t shot_direction = AM_AT(int32_t, (uintptr_t)g_shotDirectionTable - 4u * index);
    if (horizontal_delta > 0 && shot_direction > 0)
        shot_direction = 256 - shot_direction;
    shot_direction = (int32_t)((uint32_t)shot_direction + (int32_t)lib_rand() % 5 - 2u);
    if (shot_direction > 255)
        shot_direction -= 256;
    else if (shot_direction < 0)
        shot_direction += 256;

    int32_t distance_spread = (int32_t)lib_rand() % 20 - 15;
    int16_t firing_distance = (int16_t)((uint32_t)target_distance + distance_spread);
    POINTS origin_offset = AM_AT(POINTS, (uintptr_t)g_shotOriginOffsets + 4u * (shot_direction >> 6));
    POINTS point = {
        (int16_t)((uint16_t)firing_object->rect_left + origin_offset.x),
        (int16_t)((uint16_t)firing_object->rect_top + origin_offset.y)
    };

    firing_object->shot_distance = firing_distance;
    firing_object->direction = (uint8_t)shot_direction;
    uint32_t firing_object_id = firing_object->object_id;
    struct Weapon *weapon = firing_object->weapon;
    firing_object->target = target_object;
    Weapon_DispatchFire((int32_t)OBJID_ARMY_PLUS1(firing_object_id) - 1, weapon, &point,
              0x60, (uint8_t)shot_direction, firing_distance, 0, firing_object_id);

    ((struct ObjUntyped *)((uintptr_t)firing_object))->Object_StoreAllArmySightings();
    army_occupied = ((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(firing_object->object_id) - 1))->Army_IsLocallyControlled();
    return army_occupied ? ((struct MapObject *)(firing_object))->Net_QueueTargetMessage() : army_occupied;
}

/* 0x438490 */
uint32_t NetMessage_Nop2(void)
{
    return 0;
}

/* 0x4384a0 */
uint32_t ObjUntyped::Map_FindObjectById(void)
{
    uint32_t object_id = (uint32_t)this;
    uint32_t potential_target_index = object_id & 0xffff;
    struct MapObject *base = g_mapObjects;
    struct MapObject *entry = &base[potential_target_index];
    if (entry->object_id == object_id) {
        return (uint32_t)entry;
    }
    int32_t map_object_count = g_mapObjectCount;
    if (map_object_count <= 0) {
        return 0;
    }
    struct MapObject *p = base;
    int32_t scan_index = 0;
    while (scan_index < map_object_count) {
        if (p->object_id == object_id) {
            return (uint32_t)&base[scan_index];
        }
        p++;
        scan_index++;
    }
    return 0;
}

/* 0x438500 */
uint32_t MapObject::Net_QueueTargetMessage(void)
{
    struct MapObject * firing_object = this;
    struct {
        struct Message425330 hdr;
        uint32_t target_id;
        uint32_t padding_0x00c;
    } msg = {0};
    uint32_t mapped_target_id;

    msg.hdr.length = 0x10;
    msg.hdr.message_code = 0x2;
    msg.hdr.object_id = firing_object->object_id;
    mapped_target_id = Net_MapObjectIdToSession(firing_object->target->object_id);
    msg.target_id = mapped_target_id;
    ((struct Message425330 *)(&msg.hdr))->Net_AppendBatchMessage();
    return mapped_target_id;
}

/* 0x438550 */
uint32_t AM_FASTCALL Net_ApplyTargetMessage(struct ObjectMessage *target_message, struct MapObject *firing_object)
{
    uint32_t mapped_target_id = Net_MapObjectIdToLocal(target_message->payload.unit.attacker_id);
    uint32_t target_object = ((struct ObjUntyped *)(mapped_target_id))->Map_FindObjectById();

    if (firing_object != NULL && target_object != 0) {
        return Object_FireAtTarget(firing_object, (struct MapObject *)target_object);
    }

    return target_object;
}

/* 0x438580 */
uint32_t ObjUntyped::NetMessage_FindRecordAndDispatch(void)
{
    int32_t object_message = (int32_t)this;
    struct NetConnection * obj;
    obj = (struct NetConnection *)object_message;
    uint32_t object_id;
    object_id = obj->following_word;
    uint32_t map_object;
    map_object = ((struct ObjUntyped *)(object_id))->Map_FindObjectById();
    if (map_object == 0) {
        goto	done;
    }
    uint16_t message_subtype;
    message_subtype = obj->leading_word;
    if (message_subtype == 0x2) {
        uint32_t firing_object;
        firing_object = map_object;
        return (uint32_t)Net_ApplyTargetMessage((struct ObjectMessage *)((int32_t)obj), (struct MapObject *)(firing_object));
    } else {
        return (uint32_t)((struct ObjectMessage *)((int32_t)obj))->Net_DispatchMapObjectMessage();
    }
done:
    return 0;
}
