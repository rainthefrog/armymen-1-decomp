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

/* 0x427d40 */
int32_t Vehicle::GetForwardSpeedLimit(void)
{
    struct Vehicle * vehicle = this;
    return (int16_t)vehicle->forward_speed_limit;
}

/* 0x427d50 */
uint32_t Vehicle::GetSteeringFlags(uint32_t destination_point)
{
    struct Vehicle * vehicle = this;
    union {
        uint32_t packed_destination;
        int16_t destination_coordinates[2];
    } destination;
    int16_t destination_angle;
    int32_t angle_delta;
    uint32_t steering_flags = 0;

    destination.packed_destination = destination_point;
    destination_angle = (int16_t)Math_GetPointAngle(vehicle->position, destination.destination_coordinates);
    if (destination_angle == (int16_t)-1) {
        angle_delta = 0;
    } else {
        angle_delta = (int32_t)vehicle->direction - (int32_t)destination_angle;
    }
    if (angle_delta == 1 || angle_delta == -1)
        return 0;

    if (angle_delta < 8 && angle_delta > -8)
        steering_flags = 0x400;
    if (angle_delta > 0) {
        if (angle_delta <= 128)
            steering_flags |= 2;
        if (angle_delta >= 128)
            steering_flags |= 1;
    } else if (angle_delta < 0) {
        if (angle_delta >= -128)
            steering_flags |= 1;
        if (angle_delta <= -128)
            steering_flags |= 2;
    }
    return steering_flags;
}

/* 0x427dd0 */
uint32_t Vehicle::GetTurretTurnCommand(uint32_t target_point)
{
    struct Vehicle * vehicle = this;
    union {
        uint32_t packed_target;
        int16_t target_coordinates[2];
    } to;
    int16_t aim_origin[2];
    int32_t angle, distance;
    int32_t angle_delta = 0;
    int32_t small_turn;

    to.packed_target = target_point;
    if (to.target_coordinates[0] == 0)
        return 0;
    Vehicle_GetWeaponOrigin((struct Vehicle *)((int32_t)(intptr_t)vehicle), aim_origin);
    angle = (int16_t)Math_GetPointAngle(aim_origin, to.target_coordinates);
    distance = Math_ApproximatePointDistance(aim_origin, to.target_coordinates);
    if (angle != -1) {
        angle_delta = (angle - vehicle->turret_angle + 0x100) % 256;
        if (angle_delta > 128)
            angle_delta -= 256;
    }
    if (angle_delta == 0)
        return 0;
    if (angle_delta == 1)
        return 7;
    if (angle_delta == -1)
        return 8;
    if (distance < 300 && angle_delta > 0 && angle_delta < 50)
        return 7;
    if (distance < 300 && angle_delta > -50 && angle_delta < 0)
        return 8;
    if (distance < 100 && angle_delta > 0 && angle_delta < 100)
        return 7;
    if (distance < 100 && angle_delta > -100 && angle_delta < 0)
        return 8;
    small_turn = angle_delta < 8 && angle_delta > -8;
    if (angle_delta > 0)
        return small_turn ? 5 : 1;
    return small_turn ? 6 : 2;
}

/* 0x427f30 */
uint32_t ObjUntyped::Army_GetRecordField74ById(void)
{
    uint32_t record_id = (uint32_t)this;
    uint32_t lookup_payload;
    lookup_payload = 0;
    uint32_t record_or_result;
    record_or_result = (uint32_t)((struct ObjUntyped *)(record_id))->Army_FindItemById();
    if (record_or_result == 0) {
        goto	return_lookup_payload;
    }
    lookup_payload = ((struct NetConnection *)record_or_result)->record_lookup_payload;
return_lookup_payload:
    record_or_result = lookup_payload;
    return record_or_result;
}

/* 0x427f50 */
uint32_t AM_FASTCALL Vehicle_ForwardAngleAdjustment(int32_t vehicle_pointer, uint32_t turn_command)
{
    return Vehicle_AdjustAngleDelta(vehicle_pointer, turn_command);
}

/* 0x427f60 */
uint32_t AM_FASTCALL Vehicle_ForwardSpeedMode(struct Vehicle *vehicle, int32_t movement_mode)
{
    return Vehicle_ApplySpeedMode(vehicle, movement_mode);
}

/* 0x427f70 */
uint32_t AM_FASTCALL Vehicle_TurnTurretRelativeToBody(struct Vehicle *vehicle, uint32_t turn_command)
{
    return Vehicle_TurnTurret(vehicle, turn_command, (int32_t)vehicle->direction);
}

/* 0x427f80 */
uint32_t ObjUntyped::WeaponTypes_GetEntry(void)
{
    int32_t entry_index = (int32_t)this;
    return ((uint32_t *)g_targetAimAngleTable)[entry_index];
}

/* 0x427f90 */
uint32_t ObjUntyped::Item_FormatIndexedName(void)
{
    void * item_pointer = (void *)this;
    uint32_t name_suffix;
    uint32_t prefix_offset;
    void * name_prefix;

    name_suffix = ((struct Game *)item_pointer)->has_capture_game_entry;
    prefix_offset = ((struct Game *)item_pointer)->state;
    prefix_offset = prefix_offset >> 0x10;
    prefix_offset = prefix_offset & 0x3f;
    prefix_offset = prefix_offset << 0x6;
    name_prefix = (void *)((uint32_t)g_itemNamePrefixes + prefix_offset);
    lib_sprintf((char *)g_itemNameBuffer, g_indexedNameFormat, name_prefix, name_suffix);
    return (uint32_t)g_itemNameBuffer;
}
