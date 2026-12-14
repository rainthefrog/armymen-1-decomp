#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"
#include "platform_audio.h"

/* 0x418420 */
uint32_t Sprite::RecordVehicleAndClear(void)
{
    struct Sprite * sprite = this;
    struct Vehicle *param = (struct Vehicle *)sprite->message_id;
    ((struct Vehicle *)(param))->ClearRegisteredFootprint();
    ((struct Sprite *)(sprite))->ClearFrameCallback();
    ((struct ObjUntyped *)(param))->MaskedObjects_AppendFromVehicle();
    Vehicle_RegisterFootprint(param, 1);
    param->deployment_state = 3;
    return 1;
}

/* 0x418460 */
int32_t AM_FASTCALL Vehicle_ApplyDamage(void *vehicle, int32_t damage, int32_t weapon_type, uint32_t impact_point, int32_t attacker_id)
{
    struct Vehicle *obj = (struct Vehicle *)vehicle;
    int32_t damage_amount = damage;
    int32_t army_index = (int32_t)OBJID_ARMY_PLUS1(obj->object_id) - 1;
    int32_t old_hp, keep;
    struct ArmyItem *other;

    if (obj->driver != NULL && g_invulnerability != 0 && army_index == 0)
        return (int16_t)obj->hit_points;
    old_hp = (int16_t)obj->hit_points;
    if (weapon_type == WEAPON_LARGE_CANNON) {
        Audio_PlaySfxAtObject(0x3fd, (int32_t)(uintptr_t)obj);
        Effect_SpawnRandomDebris(impact_point, ((struct ObjUntyped *)(army_index))->Army_GetSlotRemap(), 0);
    }
    if (((struct ObjUntyped *)(army_index))->Army_IsLocallyControlled() == 0) {
        Net_QueueVehicleDamage((const uint32_t *)obj, (uint32_t)damage_amount, (uint32_t)weapon_type,
                            (const struct PositionPair *)(uintptr_t)impact_point);
        return (int16_t)obj->hit_points;
    }
    other = (struct ArmyItem *)((struct ObjUntyped *)(attacker_id))->ObjectId_Find();
    if (other != NULL) {
        if (OBJID_TYPE(other->object_id) - 1 == OBJ_TYPE_TROOPER - 1)
            other = other->parent_unit;
        ArmyItem_ChooseDefenderTarget(other, (struct ArmyItem *)obj);
    }
    if (old_hp == 0)
        return 0;
    if ((int16_t)obj->hit_points <= damage_amount) {
        ((struct Vehicle *)(obj))->Destroy();
        if (OBJID_TYPE((uint32_t)attacker_id) - 1 == OBJ_TYPE_SARGE - 1)
            g_armies[(int32_t)OBJID_ARMY_PLUS1((uint32_t)attacker_id) - 1].trooper_kills++;
    } else {
        if (weapon_type == WEAPON_MEDIUM_MACHINE_GUN && damage_amount > 1) {
            keep = damage_amount;
            if ((lib_rand() & 0xff) < 0x60)
                keep = damage_amount - 1;
        } else {
            keep = obj->damage_reduction / 10;
            if (damage_amount > 1 && keep >= damage_amount)
                damage_amount = keep + 1;
        }
        if (keep < damage_amount)
            obj->hit_points = (uint16_t)(obj->hit_points + (keep - damage_amount));
    }
    Event_DispatchDamageChange(obj, old_hp, (int16_t)obj->hit_points, (int16_t)obj->max_hit_points);
    return (int16_t)obj->hit_points;
}

/* 0x4185f0 */
uint32_t Vehicle::Destroy(void)
{
    struct Vehicle * self = this;
    int32_t army_plus_one = OBJID_ARMY_PLUS1(self->object_id);
    struct Sprite *sprites = self->sprites;
    self->deployment_state = 2;
    self->hit_points = 0;
    ++AM_AT(uint32_t, (uintptr_t)g_armySlotSecondStatTotalBase + army_plus_one * sizeof(struct Army));

    if (self->target_node != NULL) {
        Armies_NopBracket();
        ((struct ObjUntyped *)(self->target_node))->NodeList_UnlinkOwner();
        self->target_node = NULL;
        Armies_NopBracket();
    }

    self->requested_speed = 0;
    sprites[0].speed = 0;
    Sprite_SetNextSequence(&sprites[0], 0x55);
    Sprite_SetNextSequence(&sprites[1], 0);
    Sprite_SetFrameCallback(sprites, (void (*)(struct Sprite *))(void *)am_fnaddr_of(&Sprite::RecordVehicleAndClear), 0, 0x54);
    Effect_SpawnWreckDebrisPair((int32_t)OBJID_SUBTYPE(self->object_id) - 1,
              (uintptr_t)&sprites->packed_point, sprites->draw_or_sound_word);
    ((struct Vehicle *)(self))->ClearRegisteredFootprint();
    self->stored_position = self->packed_point;
    Object_SetPositionAndNotifyScripts((uintptr_t)self, (uintptr_t)g_emptyPositionAddress);

    if (((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(self->object_id) - 1))->Army_IsLocallyControlled()) {
        ((struct Vehicle *)(self))->Net_QueueVehicleUnlink();
        Vehicle_ControlLoopedAudio((intptr_t)self, 6);
    }

    struct Sarge *region = ((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(self->object_id) - 1))->Army_GetSarge();
    if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1(region->object_id) - 1))->Army_IsLocallyControlled()
        && region->vehicle == self) {
        ((struct Sarge *)(region))->ExitVehicle();
    }

    struct Army *army = Army_Get((int32_t)OBJID_ARMY_PLUS1(self->object_id) - 1);
    if (((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(self->object_id) - 1))->Army_IsLocallyControlled()) {
        for (struct ArmyItem *item = army->items_begin;
             (uintptr_t)item < (uintptr_t)army->items_end; ++item) {
            if (item->vehicle != self || item->deployment_state == 1)
                continue;

            item->vehicle = NULL;
            for (int32_t i = 0; i <= item->last_trooper_index; ++i) {
                struct Trooper *unit = item->troopers[i];
                Trooper_ApplyDamage(unit, (int32_t)unit->hit_points,
                          0, unit->packed_position, 0);
            }
        }
    }

    return ((struct SightedObject *)((struct SightedObject *)self))->Event_DispatchObjectRemoval();
}

/* 0x4187b0 */
uint32_t AM_FASTCALL Vehicle_ControlLoopedAudio(int32_t vehicle_ptr, int32_t audio_command)
{
    struct Vehicle *obj = (struct Vehicle *)(uintptr_t)vehicle_ptr;

    uint32_t vehicle_id = ((const volatile struct Vehicle *)obj)->object_id;

    switch (audio_command) {
    case 4: {
        int32_t volume_percent = obj->requested_speed * 100 / obj->forward_speed_limit;
        if (volume_percent < 0)
            volume_percent = -volume_percent;
        if (volume_percent < 20)
            volume_percent = 20;
        volume_percent = PLATFORM_AUDIO_SCALE(volume_percent, 1);

        int32_t handle = obj->sound_handle;
        if (handle != -1)
            return Audio_SetChannelVolumePercent(handle, volume_percent, 0);

        const int32_t *sound_ids = (const int *)(g_vehicleLoopedSoundIds);
        int32_t type_index = (int32_t)OBJID_SUBTYPE(vehicle_id) - 1;
        int32_t sound_id = sound_ids[type_index];
        uint32_t result = ((struct ObjUntyped *)(sound_id))->Audio_FindActiveSoundBySoundId();
        int missing = result == UINT32_MAX;
        handle = Audio_CreateChannel(g_sfxArchiveId, sound_id, 0, 0x801);
        result = (uint32_t)handle;
        if (missing)
            result = Audio_AddActiveSound(sound_id, handle, 1);

        obj->sound_handle = handle;
        if (handle == -1)
            return result;

        ((struct ObjUntyped *)(handle))->Audio_StartChannel();
        return Audio_SetChannelVolumePercent(handle, volume_percent, 0);
    }
    case 5:
        if (obj->sound_handle != -1)
            return Audio_SetChannelVolumePercent(obj->sound_handle, 0, 0);
        return 1;
    case 6:
        if (obj->sound_handle != -1) {
            ((struct ObjUntyped *)(obj->sound_handle))->Sfx_Free();
            uint32_t result = ((struct ObjUntyped *)(obj->sound_handle))->Audio_RemoveActiveSound();
            obj->sound_handle = -1;
            return result;
        }
        return 0;
    default:
        return (uint32_t)audio_command - 6u;
    }
}

/* 0x4188c0 */
struct ArmyItem * ObjUntyped::Army_GetItemById(void)
{
    uint32_t id = (uint32_t)this;
    int army_index = (int)OBJID_ARMY_PLUS1(id) - 1;
    if (g_armies[army_index].active != 0) {
        struct ArmyItem *item = Army_Get(army_index)->vehicle_items[(id & 0xffff) - 1];
        if (item->object_id == id)
            return item;
    }
    return NULL;
}

/* 0x418910 */
void Sarge_ToggleVehicle(void)
{

    struct Sarge *sarge = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (g_sargeControlMode != 0) {
        return;
    }

    struct Vehicle *vehicle = sarge->vehicle;
    if (vehicle != NULL) {
        if (vehicle->requested_speed == 0) {
            Vehicle_ControlLoopedAudio((int32_t)vehicle, 6);
            ((struct Sarge *)(sarge))->ExitVehicle();
        }
        return;
    }

    struct Army *army = Army_Get(0);
    struct Vehicle *best = NULL;
    int32_t nearest_distance = 0x2710;

    for (int32_t i = 0; i < (int8_t)army->vehicle_count; i++) {
        struct Vehicle *cand = army->vehicles[i];
        if (cand == NULL || cand->deployment_state != 1 || cand->collision_mode != 0) {
            continue;
        }

        uint32_t position = (uint32_t)((struct ObjectHeader *)((struct ObjectHeader *)cand))->Object_GetSpriteCenter();
        int16_t point_x = (int16_t)position;
        int16_t point_y = (int16_t)(position >> 16);
        int32_t cell_index = ((int32_t)point_y >> 4) * (int32_t)(uint32_t)g_mapCellWidth + ((int32_t)point_x >> 4);

        int32_t vehicle_distance = Map_ApproximateCellDistance((uint32_t)cell_index, (uint32_t)sarge->cell);
        if (vehicle_distance <= 6 && vehicle_distance < nearest_distance) {
            nearest_distance = vehicle_distance;
            best = cand;
        }
    }

    if (best != NULL) {
        Sarge_EnterVehicle((struct Sarge *)((int32_t)sarge), (struct Vehicle *)((int32_t)best));
    }
}

/* 0x418a20 */
int32_t AM_FASTCALL Army_CollectItemsByType(uint32_t army_index, int32_t vehicle_type, void *matches_out)
{
    struct Army *army = Army_Get(army_index);
    int8_t count = (int8_t)army->vehicle_count;
    int32_t match_count = 0;
    if (count <= 0) {
        return 0;
    }
    uint32_t *matches = (uint32_t *)matches_out;
    for (int32_t i = 0; i < count; i++) {
        struct ArmyItem *item = army->vehicle_items[i];
        if (item->trooper_count == 0) {
            uint32_t vehicle_id = item->object_id;
            int32_t type_index = (int32_t)OBJID_SUBTYPE(vehicle_id) - 1;
            if (type_index == vehicle_type) {
                *matches = vehicle_id;
                matches++;
                match_count++;
            }
        }
    }
    return match_count;
}

/* 0x418a80 */
uint32_t AM_FASTCALL Object_IsHeightAtLeast(uint32_t object, uint32_t min_weight)
{
    int32_t cell_weight = ((struct ObjectHeader *)((struct ObjectHeader *)(uintptr_t)object))->Object_GetHeight();
    return ((int32_t)(int16_t)min_weight <= cell_weight) ? 1u : 0u;
}

/* 0x418aa0 */
uint32_t Sarge_ReleaseVehicleAudio(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (obj->vehicle != NULL) {
        return Vehicle_ControlLoopedAudio((int32_t)(uintptr_t)obj->vehicle, 6);
    }
    return 0;
}

/* 0x418ac0 */
uint32_t Sarge_UpdateVehicleAudio(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    if (obj->vehicle != NULL) {
        return Vehicle_ControlLoopedAudio((int32_t)(uintptr_t)obj->vehicle, 4);
    }
    return 0;
}

/* 0x418ae0 */
void Army_ResetStorage(void)
{
    g_armyResetCounter = 0;
    g_scenarioGroups = 0;
    memset(g_armySlotStorage, 0, ARMY_SIZE * 4);
}

/* 0x418b00 */
uint32_t Army_FreeAll(void)
{
    Trooper_FreeSearchBuffers();
    return Armies_ReleaseRosters();
}
