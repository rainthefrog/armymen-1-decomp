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
#include "platform_audio.h"

/* 0x4348a0 */
uint32_t Explosion_LoadCatalog(void)
{

    if (g_explosionCatalogLoaded != 0) {
        return 0;
    }

    ((struct ObjUntyped *)((int32_t)g_explosionCatalogDirectory))->DriveManager_ChdirDotThenPath();
    SpriteCatalog_ResetByteCounts();

    g_explosionCatalog = SpriteCatalog_LoadFile((char *)g_explosionCatalogFilename, 0);

    if (g_explosionCatalog == 0) {
        return 0xffffffff;
    }

    CSpriteCatalog_ForwardSlotBuild(g_explosionCatalog, (uint32_t)g_explosionSequences);
    ((struct SlotTable *)(g_explosionSequences))->BorrowMissingPayloads(0);

    g_explosionCatalogLoaded = 1;

    return 0;
}

/* 0x434900 */
uint32_t Explosion_ReleaseCatalog(void)
{
    if (g_explosionCatalogLoaded != 0) {
        ((struct CSpriteCatalog *)((void *)g_explosionCatalog))->SpriteCatalog_Release();
        g_explosionCatalogLoaded = 0;
    }
    return 0;
}

/* 0x434930 */
void Explosion_CreateSpritePool(void)
{
    g_nextExplosionSlot = 0;
    {
        uint8_t *sound_slot = (uint8_t *)g_firstExplosionSoundSlot;
        uint8_t *sound_slots_end = (uint8_t *)g_explosionSoundSlotsEnd;
        do {
            Sprite_CreateObject(0xff, 0xff, (struct Sprite *)(sound_slot - 0xe0), 3);
            *(uint32_t *)sound_slot = 0xffffffff;
            sound_slot += 0xe4;
        } while ((int32_t)sound_slot < (int32_t)sound_slots_end);
    }
}

/* 0x434970 */
uint32_t Explosion_FreeSpritePoolBuffers(void)
{
    void **damage_record_slot = (void **)g_firstDeferredDamageSlot;
    do {
        ((struct ObjUntyped *)((uint32_t)(damage_record_slot - 0x78 / sizeof(void *))))->Sprite_ReleaseChainHead();
        if (*damage_record_slot != 0) {
            lib_free(*damage_record_slot);
        }
        damage_record_slot += 0xe4 / sizeof(void *);
    } while (damage_record_slot < (void **)g_deferredDamageSlotsEnd);
    return 0;
}

/* 0x4349a0 */
uint32_t Explosion_Nop(void)
{
    return 0;
}

/* 0x4349b0 */
uint32_t AM_FASTCALL Explosion_StartNextSprite(uint32_t sequence_id, uint32_t position_x_low, int32_t position_y, int32_t sprite_delay)
{

    uint32_t sprite_slot = g_nextExplosionSlot;
    uint32_t position_x = (sequence_id & 0xffff0000u) | (uint16_t)position_x_low;
    struct Sprite *obj;

    g_nextExplosionSlot = (uint32_t)((int32_t)(sprite_slot + 1) % 400);
    Explosion_Nop();
    obj = &g_explosionSprites[sprite_slot];
    Sprite_InitSequenceAndPosition(obj, (int32_t)position_x, position_y, (int16_t *)g_explosionSequences, (int32_t)sequence_id, 0, 0);
    Sprite_ActivateChain(obj, 0);
    if (sprite_delay != 0)
        Object_SetBiasedTag((struct Sarge *)((int32_t)obj), (uint32_t)sprite_delay);
    ((struct Sprite *)(obj))->ClampPosition();
    return Sprite_AdvancePosition(obj, 0, 0);
}

/* 0x434a40 */
uint32_t Noop(void)
{
    return 0;
}

/* 0x434a50 */
uint32_t Explosion_UpdateActiveSprites(void)
{

    Noop();

    struct Sprite *esi = g_explosionSprites;
    struct Sprite *end = (struct Sprite *)(g_explosionSpritesEnd);

    do {
        if (esi->flags & 1) {
            ((struct Sprite *)(esi))->AdvanceChainFrames();
            ((struct Sprite *)(esi))->ClampPosition();
            Sprite_AdvancePosition(esi, 0, 0);
        }
        esi++;
    } while ((int32_t)esi < (int32_t)end);

    return Noop();
}

/* 0x434a90 */
uint32_t Sprite::Explosion_ApplyDeferredDamage(void)
{
    struct Sprite * explosion_sprite = this;
    struct DeferredAreaDamage *record;

    record = explosion_sprite->deferred_damage;
    if (record == NULL)
        return UINT32_MAX;

    Grid_ApplyAreaDamage(record->point[0], record->point[1],
              (const int16_t *)(uintptr_t)record->area_bounds,
              record->damage_type, record->damage_scale,
              (struct GridObject *)(uintptr_t)record->excluded_object,
              record->explosion_sequence,
              record->sound_id);
    lib_free(record);
    explosion_sprite->deferred_damage = NULL;
    ((struct Sprite *)(explosion_sprite))->ClearFrameCallback();
    return 0;
}

/* 0x434af0 */
void AM_FASTCALL Grid_ApplyAreaDamage(int16_t center_x, int16_t center_y, const int16_t *area_bounds, int32_t damage_type, int32_t damage_scale, struct GridObject *excluded_object, uint32_t unknown_unused_argument, uint32_t source_id)
{
    const int16_t *relative_bounds;
    int32_t area_rect[4];
    uint32_t impact_point;
    struct GridObject *obj;

    (void)unknown_unused_argument;
    relative_bounds = (area_bounds != NULL) ? area_bounds : (const int16_t *)g_defaultAreaBounds;
    impact_point = ((uint32_t)(uint16_t)center_y << 16) | (uint32_t)(uint16_t)center_x;
    area_rect[0] = (int32_t)relative_bounds[2] + (int32_t)center_x;
    area_rect[1] = (int32_t)relative_bounds[3] + (int32_t)center_y;
    area_rect[2] = (int32_t)relative_bounds[0] + area_rect[0];
    area_rect[3] = (int32_t)relative_bounds[1] + area_rect[1];

    obj = (struct GridObject *)(uintptr_t)((struct ObjUntyped *)((uint32_t)(uintptr_t)area_rect))->Grid_CollectAllRectOverlaps();
    while (obj != NULL) {
        struct GridObject *next = obj->next_hit;
        if (obj != excluded_object) {
            int32_t overlap_damage = ((int32_t)obj->overlap_scale * damage_scale) >> 8;
            Object_DispatchDamageByType(&obj->first_hit, overlap_damage, damage_type, &impact_point, source_id);
        }
        obj = next;
    }
}

/* 0x434b90 */
uint32_t AM_FASTCALL Explosion_StartAtShortPoint(uint32_t position_x, uint32_t position_y, uint32_t explosion_sequence, uint32_t area_bounds, uint32_t damage_type, uint32_t damage_scale, uint32_t excluded_object, uint32_t send_message, uint32_t source_id, uint32_t sound_id)
{
    return (uint32_t)Explosion_StartWithSfx((uint16_t)position_x, (uint16_t)position_y, explosion_sequence, area_bounds, damage_type, (int32_t)damage_scale, excluded_object,
                               (int32_t)send_message, 0, source_id, (int32_t)sound_id);
}

/* 0x434be0 */
int32_t AM_FASTCALL Explosion_StartWithSfx(uint32_t position_x, uint32_t position_y, uint32_t sequence, uint32_t arg4, uint32_t damage_type, int32_t arg6, uint32_t arg7, int32_t send_message, int32_t defer_sound, uint32_t source_id, int32_t sound)
{
    int16_t explosion_point[2];
    int32_t cell_x, cell_y, strength, index, level, handle, next;
    struct DeferredAreaDamage *record;

    explosion_point[0] = (int16_t)position_x;
    explosion_point[1] = (int16_t)position_y;
    cell_x = explosion_point[0] >> 4;
    cell_y = explosion_point[1] >> 4;
    if (cell_x < 7 || cell_x > g_mapCellWidth - 7 ||
        cell_y < 7 || cell_y > g_mapCellHeight - 7)
        return Audio_PlayOneShotSfxAtPoint(sound, (uintptr_t)explosion_point);

    switch (sequence) {
    case 0x81: strength = 3; break;
    case 0x82: case 0x8b: strength = 8; break;
    case 0x83: case 0x8c: strength = 10; break;
    case 0x8a: strength = 5; break;
    default: strength = 0; break;
    }
    if (strength != 0)
        Viewport_AddShakeByDistance(explosion_point, strength);

    Explosion_Nop();
    Sprite_InitSequenceAndPosition(&g_explosionSprites[g_nextExplosionSlot], (int16_t)position_x, (int16_t)position_y,
              (int16_t *)g_explosionSequences, sequence, 0, 0);
    if (send_message != 0)
        Net_QueueSoundMessage((int16_t)position_x, (int16_t)position_y, sequence, defer_sound, sound);

    index = g_nextExplosionSlot;
    g_explosionSprites[index].time_ms = g_game->simulation_time_ms & 0x7fff;
    g_explosionSprites[index].sound_handle = -1;
    if (g_explosionSoundCount != 6 && sound != -1) {
        level = ((struct ObjUntyped *)((uintptr_t)explosion_point))->Audio_DistanceVolumePercent();
        if (level != 0) {
            if (((struct ObjUntyped *)(sound))->Audio_FindActiveSoundBySoundId() == UINT32_MAX) {
                handle = Audio_CreateChannel(g_sfxArchiveId, sound, 0, 1);
                Audio_AddActiveSound(sound, handle, 1);
            } else {
                handle = Audio_CreateChannel(g_sfxArchiveId, sound, 0, 0x4001);
            }
            if (handle != -1) {
                g_explosionSprites[g_nextExplosionSlot].sound_handle = handle;
                if (defer_sound == 0)
                    ((struct ObjUntyped *)(handle))->Audio_StartChannel();
                Audio_SetChannelVolumePercent(handle, PLATFORM_AUDIO_SCALE(level, 1), 0);
                ++g_explosionSoundCount;
            }
        }
        index = g_nextExplosionSlot;
    }

    if (arg6 != 0) {
        record = (struct DeferredAreaDamage *)lib_malloc(sizeof(*record));
        record->point[0] = (int16_t)position_x;
        record->point[1] = (int16_t)position_y;
        record->damage_type = (int16_t)damage_type;
        record->area_bounds = arg4;
        record->damage_scale = arg6;
        record->excluded_object = arg7;
        record->explosion_sequence = sequence;
        record->sound_id = (int32_t)source_id;
        index = g_nextExplosionSlot;
        g_explosionSprites[index].deferred_damage = record;
        Sprite_SetFrameCallback(&g_explosionSprites[index],
                  (void (*)(struct Sprite *))(void *)am_fnaddr_of(&Sprite::Explosion_ApplyDeferredDamage), 3, sequence);
        index = g_nextExplosionSlot;
    }
    Sprite_ActivateChain(&g_explosionSprites[g_nextExplosionSlot], 0);
    if (defer_sound != 0)
        Object_SetBiasedTag((struct Sarge *)&g_explosionSprites[g_nextExplosionSlot], defer_sound);
    ((struct Sprite *)(&g_explosionSprites[g_nextExplosionSlot]))->ClampPosition();
    Sprite_AdvancePosition(&g_explosionSprites[g_nextExplosionSlot], 0, 0);

    next = (int32_t)(g_nextExplosionSlot + 1);
    g_nextExplosionSlot = next % 400;
    if (strength > 3)
        return Effect_SpawnScar((int16_t)position_x, (int16_t)position_y, (int32_t)lib_rand() % 3);
    return next / 400;
}

/* 0x4351e0 */
uint32_t AM_FASTCALL Projectile_AllocateSprite(struct Projectile *projectile, uint32_t army_index, uint32_t unused)
{
    (void)unused;
    uint32_t allocation_succeeded = 0;

    Army_Get((int32_t)army_index);
    struct Sprite *obj = (struct Sprite *)lib_malloc(0xe4);
    projectile->next_obj = obj;
    if (obj != NULL) {
        Sprite_CreateObject(10, 10, obj, 2);
        allocation_succeeded = 1;
    }
    return allocation_succeeded;
}

/* 0x435220 */
uint32_t ObjUntyped::Projectile_FreeSprite(void)
{
    int32_t projectile = (int32_t)this;
    struct Game *game = (struct Game *)projectile;
    if (game->network_role != 0) {
        ((struct ObjUntyped *)((uint32_t)game->network_role))->Sprite_ReleaseChainHead();
        lib_free((void *)game->network_role);
        game->network_role = 0;
    }
    return 0;
}

/* 0x435250 */
uint32_t AM_FASTCALL Army_InitNextObjE4(int32_t army_idx, struct Weapon *weapon, int32_t x, int32_t y, int32_t height_override, uint32_t dir, int32_t range, uint8_t arg8, struct Vehicle *vehicle, uint32_t owner_id)
{

    struct Army *army = &g_armies[army_idx];
    uint32_t slot = army->next_projectile_slot;
    int32_t type = weapon->type;
    int32_t speed = (int32_t)weapon->speed;
    int32_t z_vel = (int32_t)weapon->height_velocity;

    int32_t height;
    uint32_t obj_type;
    int32_t sprite_start;
    int32_t shadow_start;
    uint32_t grid_type;

    switch (type) {
    case WEAPON_LIGHT_MACHINE_GUN:
    case WEAPON_RIFLE:
    case WEAPON_AUTO_RIFLE:
        obj_type = 4;
        sprite_start = 0x5b;
        shadow_start = 0x5d;
        height = 0;
        x += (int32_t)(int64_t)(g_directionX[dir] * -10.0);
        y += (int32_t)(int64_t)(g_directionY[dir] * -10.0);
        grid_type = 1;
        break;

    case WEAPON_GRENADE: {
        float f_range = (float)range;
        obj_type = 3;
        sprite_start = 0x5a;
        shadow_start = 0x5c;
        height = 8;
        int32_t r1 = ((struct ObjUntyped *)(type))->Weapon_GetMaxRange();
        int32_t base_speed = (int32_t)g_weaponType2BaseSpeed;
        speed = (int32_t)(int64_t)(((double)f_range / (double)r1) * (double)(speed - base_speed) + (double)base_speed);
        int32_t r2 = ((struct ObjUntyped *)(weapon->type))->Weapon_GetMaxRange();
        int32_t base_z = (int32_t)g_weaponType2BaseZVelocity;
        z_vel = (int32_t)(int64_t)(((double)f_range / (double)r2) * (double)(z_vel - base_z) + (double)base_z);
        range = 1000;
        grid_type = 2;
        break;
    }

    case WEAPON_BAZOOKA:
    case WEAPON_LARGE_CANNON:
        obj_type = 1;
        sprite_start = 0x5a;
        shadow_start = 0x5c;
        height = 8;
        grid_type = 1;
        break;

    case WEAPON_MORTAR: {
        float f_range = (float)range;
        obj_type = 3;
        sprite_start = 0x5a;
        shadow_start = 0x5c;
        height = 8;
        int32_t r1 = ((struct ObjUntyped *)(type))->Weapon_GetMaxRange();
        int32_t base_z = (int32_t)g_weaponType5BaseZVelocity;
        z_vel = (int32_t)(int64_t)(((double)f_range / (double)r1) * (double)(z_vel - base_z) + (double)base_z);
        int32_t r2 = ((struct ObjUntyped *)(weapon->type))->Weapon_GetMaxRange();
        int32_t base_speed = (int32_t)g_weaponType5BaseSpeed;
        speed = (int32_t)(int64_t)(((double)f_range / (double)r2) * (double)(speed - base_speed) + (double)base_speed);
        range = 1000;
        grid_type = 2;
        break;
    }

    case WEAPON_MEDIUM_MACHINE_GUN:
    case WEAPON_HEAVY_MACHINE_GUN:
        obj_type = 4;
        sprite_start = 0x5b;
        shadow_start = 0x5d;
        height = 6;
        x += (int32_t)(int64_t)(g_directionX[dir] * 10.0);
        y += (int32_t)(int64_t)(g_directionY[dir] * 10.0);
        grid_type = 1;
        break;

    case 21:
        obj_type = 4;
        sprite_start = 0x5b;
        shadow_start = 0x5d;
        height = 0x60;
        z_vel = (int32_t)(int64_t)((-1000.0 / (double)range) * 96.0);
        grid_type = 1;
        break;

    default:
        height = range;
        obj_type = 4;
        sprite_start = 0x5b;
        shadow_start = 0x5d;
        grid_type = 1;
        break;
    }

    if (height_override > 0) {
        height = height_override;
    }

    if (vehicle != NULL && vehicle->current_speed != 0) {
        int32_t diff = (int32_t)vehicle->direction - (int32_t)vehicle->turret_angle;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff < 0x30 || diff > 0xd0) {
            int32_t new_speed = speed + (int32_t)vehicle->current_speed;
            range = (new_speed * range) / speed;
            speed = new_speed;
        }
    }

    struct Projectile *rec = &army->projectiles[slot];
    struct Sprite *sprite = rec->next_obj;

    rec->owner_id = owner_id;
    rec->next_projectile_slot = -1;
    rec->sound_handle = -1;
    rec->weapon_type = (uint32_t)weapon->type;
    rec->launch_height = arg8;
    Object_SetPackedId(rec, (uint32_t)army_idx, 3, obj_type, slot);

    y += height;
    if (sprite->linked_grid_type != grid_type) {
        ((struct Sprite *)(sprite))->FreeCellLinks();
        Sprite_AllocateCellLinks(10, 10, sprite, grid_type);
    }

    Sprite_InitSequenceAndPosition(sprite, x, y, (int16_t *)g_vehicleTableAddress, sprite_start, (int32_t)dir, -128);
    Sprite_SetHeightAndVelocity(sprite, (uint32_t)height, (uint16_t)z_vel);
    sprite->launch_reset_word = 0;
    sprite->frame_elapsed_ms = 0;
    sprite->draw_order = 0;
    Sprite_SetSpeedMode(sprite, -128, speed);
    Sprite_ActivateChain(sprite, 0);
    Sprite_SetDrawRemap((struct Sprite *)(intptr_t)sprite, ((struct ObjUntyped *)(army_idx))->Army_GetSlotRemap());

    rec->travel_distance = 0;
    rec->max_range = range;

    struct Projectile *shadow_rec = &army->alternate_projectiles[slot];
    struct Sprite *shadow_sprite = shadow_rec->next_obj;

    shadow_rec->owner_id = owner_id;
    shadow_rec->weapon_type = (uint32_t)weapon->type;
    shadow_sprite->frame_elapsed_ms = 0;
    Object_SetPackedId(shadow_rec, (uint32_t)army_idx, 3, obj_type, slot);

    Sprite_InitSequenceAndPosition(shadow_sprite, x, y, (int16_t *)g_vehicleTableAddress, shadow_start, (int32_t)dir, -128);
    Sprite_SetHeightAndVelocity(shadow_sprite, 0, 0);
    Sprite_SetSpeedMode(shadow_sprite, -128, speed);
    Sprite_ActivateChain(shadow_sprite, 0);

    shadow_rec->travel_distance = 0;
    shadow_rec->max_range = range;

    army->next_projectile_slot++;
    if ((int32_t)army->next_projectile_slot >= 20) {
        army->next_projectile_slot = 0;
    }

    return (uint32_t)(uintptr_t)rec;
}

/* 0x435750 */
uint32_t AM_FASTCALL Army_LaunchFlameProjectile(int32_t army_index, struct Weapon *weapon, int16_t launch_x, int16_t launch_y, int32_t launch_direction, uint32_t speed_adjustment, int32_t arg7, uint32_t id)
{
    struct Army *a = &g_armies[army_index];
    int32_t projectile_slot = a->next_projectile_slot;
    struct Projectile *rec = &a->projectiles[projectile_slot];

    rec->owner_id = id;
    rec->next_projectile_slot = -1;
    rec->weapon_type = WEAPON_FLAME_THROWER;

    if (g_game->simulation_time_ms - weapon->last_fire_ms < 300 && weapon->last_projectile_slot >= 0) {
        struct Projectile *prev = &a->projectiles[weapon->last_projectile_slot];
        if ((prev->next_obj->flags & 1) && prev->weapon_type == WEAPON_FLAME_THROWER)
            prev->next_projectile_slot = (int16_t)projectile_slot;
    }
    weapon->last_projectile_slot = (int16_t)projectile_slot;
    weapon->last_fire_ms = g_game->simulation_time_ms;

    int32_t jittered_direction = launch_direction + (int32_t)(lib_rand() & 7) - 3;
    if (jittered_direction < 0)
        jittered_direction += 0x100;
    else if (jittered_direction > 0xff)
        jittered_direction -= 0x100;

    int32_t px = launch_x + (int32_t)(g_directionX[jittered_direction] * *(const double *)&g_flameLaunchOffset);
    int32_t py = launch_y + (int32_t)(g_directionY[jittered_direction] * *(const double *)&g_flameLaunchOffset);
    rec->position_x = (int16_t)px;
    rec->position_y = (int16_t)py;
    rec->launch_height = (uint8_t)(arg7 > 0 ? arg7 : 0);

    Object_SetPackedId(rec, army_index, 3, 5, a->next_projectile_slot);

    struct Sprite *sprite = rec->next_obj;
    if (sprite->linked_grid_type != 3) {
        ((struct Sprite *)(sprite))->FreeCellLinks();
        Sprite_AllocateCellLinks(0x40, 0x40, sprite, 3);
    }
    sprite->target_angle = (int16_t)jittered_direction;
    sprite->direction_index = (int16_t)jittered_direction;
    int16_t dir8 = (int16_t)(((jittered_direction + 0x10) >> 5) & 7);
    sprite->frame_index = 0;
    sprite->frame_elapsed_ms = 0;
    sprite->step_timer_ms = 0;
    sprite->direction_slot = dir8;
    sprite->images = 0;
    sprite->sequence_table = 0;
    sprite->current_sequence = 0;
    sprite->frames = 0;
    sprite->current_image = ((struct ObjectSpriteImage **)(uintptr_t)g_flameImageGrid)[(int32_t)g_flameGridColumns * dir8];
    sprite->speed_mode = 0x80;
    sprite->step_x = 0;
    sprite->step_y = 0;
    sprite->height = 0;
    sprite->x_motion_state = 0;
    int32_t speed_sign = (int32_t)speed_adjustment >> 31;
    sprite->speed = (int16_t)((speed_adjustment ^ (uint32_t)speed_sign) - (uint32_t)speed_sign + g_flameBaseSpeed);
    sprite->y_motion_state = 0;
    sprite->launch_reset_word = 0;
    sprite->packed_point = rec->packed_point;
    sprite->draw_order = 0x7fff;
    Sprite_ActivateChain(sprite, 0);

    rec->max_range = 300;
    rec->travel_distance = 0;
    if ((int32_t)++a->next_projectile_slot >= 20)
        a->next_projectile_slot = 0;
    return 0;
}

/* 0x435990 */
uint32_t AM_FASTCALL Display_SetPixelInViewport(uint16_t position_x, uint16_t position_y)
{
    uint32_t pixel_point;

    pixel_point = (uint32_t)position_x | ((uint32_t)position_y << 16);
    if (Rect_ContainsPoint(&g_viewportBounds, &pixel_point) != 0) {
        return Surface_PlotPrimaryColorGdi(&pixel_point, 0x14fff2);
    }
    return 0;
}

/* 0x4359c0 */
uint32_t AM_FASTCALL Projectile_TestArmyFilter(void *object_head, int32_t weapon_type)
{
    uint32_t object_id;
    object_id = *(uint32_t *)object_head;
    uint32_t shifted_object_id;
    shifted_object_id = object_id >> OBJID_TYPE_SHIFT;
    uint32_t masked_id_bits;
    masked_id_bits = shifted_object_id & OBJID_TYPE_MASK;
    uint32_t decoded_id_index;
    decoded_id_index = masked_id_bits - 1;
    if (decoded_id_index == 4) {
        goto	check_param;
    }
    if (decoded_id_index != 5) {
        goto	default_ret;
    }
check_param:
    if (weapon_type == WEAPON_GRENADE) {
        goto	default_ret;
    }
    if (weapon_type <= 3) {
        goto	compute_result;
    }
    if (weapon_type > 6) {
        goto	default_ret;
    }
compute_result:
    shifted_object_id = object_id >> OBJID_ARMY_SHIFT;
    masked_id_bits = shifted_object_id & OBJID_ARMY_MASK;
    decoded_id_index = masked_id_bits - 1;
    if (decoded_id_index != g_updatingArmyIndex) {
        return 0;
    }
    return 1;
default_ret:
    return 1;
}

/* 0x435a10 */
uint32_t AM_FASTCALL Projectile_FindImpactAtPoint(struct tagPOINTS *sample_point, struct GridObject **hit_object)
{
    *hit_object = NULL;
    struct Projectile * source;
    source = g_currentProjectile;
    int32_t projectile_height;
    int32_t filter;

    switch (source->weapon_type) {
    case WEAPON_LIGHT_MACHINE_GUN:
    case WEAPON_BAZOOKA:
    case WEAPON_RIFLE:
    case WEAPON_AUTO_RIFLE: {
        struct Sprite * sprite;
        sprite = (struct Sprite *)(uintptr_t)g_currentProjectileSprite;
        projectile_height = (int32_t)(int64_t)((double)sprite->height - (double)sprite->height_fraction);
        filter = source->travel_distance;
        break;
    }
    default: {
        struct Sprite * sprite;
        sprite = (struct Sprite *)(uintptr_t)g_currentProjectileSprite;
        projectile_height = sprite->height;
        filter = 0;
        break;
    }
    }

    struct GridObject * potential_target;
    potential_target = (struct GridObject *)(uintptr_t)((struct ObjUntyped *)(&sample_point->x))->Grid_CollectPointHits();
    struct Projectile *other;
    for (; potential_target != NULL; potential_target = potential_target->next_hit) {
        source = g_currentProjectile;
        uint32_t can_hit;
        can_hit = Projectile_CanHitObject(potential_target, source, projectile_height, filter);
        other = (struct Projectile *)(uintptr_t)g_currentShadowProjectile;
        if (!can_hit)
            continue;

        uint32_t index;
        index = other->weapon_type;
        int32_t damage_type;
        damage_type = (int8_t)g_weaponDamageTypes[index];
        int32_t value;
        value = g_weaponTypes[index].damage_amount;
        uint32_t object_type;
        object_type = OBJID_TYPE(potential_target->first_hit.object_id);

        switch (object_type) {
        case OBJ_TYPE_TROOPER:
        case OBJ_TYPE_SARGE:
            if (g_enableProjectileDamage != 0) {
                source = g_currentProjectile;
                switch (source->weapon_type) {
                case WEAPON_LIGHT_MACHINE_GUN:
                case WEAPON_MEDIUM_MACHINE_GUN:
                case WEAPON_HEAVY_MACHINE_GUN:
                case WEAPON_RIFLE:
                case WEAPON_AUTO_RIFLE:
                case WEAPON_MINE_SWEEPER:
                    value = Damage_DoubleWithinDirectionBounds(value, other->next_obj->direction_index,
                                      (struct Sprite *)potential_target);
                    break;
                }
                source = g_currentProjectile;
                Object_DispatchDamageByType(&potential_target->first_hit, value, damage_type,
                                             (uint32_t *)sample_point, source->owner_id);
            }
            *hit_object = potential_target;
            goto	accepted;
        case OBJ_TYPE_VEHICLE:
        case OBJ_TYPE_7:
        case OBJ_TYPE_8:
        case OBJ_TYPE_9:
        case OBJ_TYPE_10:
            if (g_enableProjectileDamage != 0) {
                source = g_currentProjectile;
                Object_DispatchDamageByType(&potential_target->first_hit, value, damage_type,
                                             (uint32_t *)sample_point, source->owner_id);
            }
            *hit_object = potential_target;
            goto	accepted;
        case OBJ_TYPE_4:
        default:
            continue;
        }
    }

    {
        int32_t cell_index;
        cell_index = (sample_point->y >> 4) * (int32_t)g_mapCellWidth + (sample_point->x >> 4);
        int32_t cell_height;
        cell_height = (g_cellTerrainBytes[cell_index] >> 2) & 0x3c;
        source = g_currentProjectile;
        if (source->weapon_type == WEAPON_LARGE_CANNON)
            projectile_height = (int32_t)((uint32_t)projectile_height + 4u);
        if (cell_height < projectile_height)
            return 0;
    }

accepted:
    other = (struct Projectile *)(uintptr_t)g_currentShadowProjectile;
    Sprite_RestartSequence(other->next_obj, 0, 0);
    source = g_currentProjectile;
    Sprite_RestartSequence(source->next_obj, 0, 0);
    return 1;
}

/* 0x435c80 */
uint32_t AM_FASTCALL Projectile_CanHitObject(struct GridObject *grid_object, struct Projectile *projectile, uint32_t impact_height, int32_t travel_distance)
{

    uint32_t object_id = grid_object->first_hit.object_id;
    if (object_id == projectile->owner_id) {
        return 0;
    }

    uint32_t object_type = (object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;
    switch (object_type) {
    case OBJ_TYPE_VEHICLE:
        if (grid_object->hit_points == 0) {
            return 0;
        }
        return Object_IsHeightAtLeast((uint32_t)grid_object, impact_height);

    case OBJ_TYPE_4:
        return 0;

    case OBJ_TYPE_TROOPER:
        if (grid_object->hit_points == 0) {
            return 0;
        }
        if (projectile->weapon_type != WEAPON_FLAME_THROWER &&
            OBJID_ARMY_PLUS1(object_id) == OBJID_ARMY_PLUS1(projectile->object_id)) {
            return 0;
        }
        if (travel_distance != 0 && travel_distance < 0x30) {
            return 1;
        }
        return (int32_t)impact_height <= ((struct ObjectHeader *)(&grid_object->first_hit))->Object_GetHeight() + 2;

    case OBJ_TYPE_SARGE:
        if (grid_object->hit_points == 0) {
            return 0;
        }
        if (projectile->weapon_type != WEAPON_FLAME_THROWER &&
            OBJID_ARMY_PLUS1(object_id) == OBJID_ARMY_PLUS1(projectile->object_id)) {
            return 0;
        }
        if (travel_distance != 0 && travel_distance < 0x30) {
            return 1;
        }
        return (int32_t)impact_height <= ((struct ObjectHeader *)(&grid_object->first_hit))->Object_GetHeight();

    case OBJ_TYPE_7:
    case OBJ_TYPE_8:
    case OBJ_TYPE_9:
    case OBJ_TYPE_10:
        if (LinkedRing_CheckFlags70((int32_t)grid_object, (uint32_t)projectile) != 0) {
            return 0;
        }
        if (grid_object->height_gate == 0 && (uint32_t)grid_object->height != impact_height) {
            return 0;
        }
        return GridObject_TestHitThreshold(grid_object, (int16_t)impact_height);

    default:
        return 0;
    }
}

/* 0x435dc0 */
int32_t ObjUntyped::Grid_GetHeightAtPoint(void)
{
    int16_t * sample_point = (int16_t *)this;
    int16_t cell_y = (int16_t)(sample_point[1] >> 4);
    uint32_t cell_index = (uint32_t)(int32_t)cell_y * (uint32_t)g_mapCellWidth
                          + (uint32_t)(int32_t)(int16_t)(sample_point[0] >> 4);
    uint8_t terrain_byte = g_cellTerrainBytes[cell_index];
    int32_t terrain_height = (int32_t)(((uint32_t)terrain_byte & 0xf0) >> 2);

    int32_t max_object_height = 0;
    struct GridObject *node = (struct GridObject *)((struct ObjUntyped *)(sample_point))->Grid_CollectPointHits();
    while (node != NULL) {
        int32_t object_height = (int32_t)((struct ObjectHeader *)(&node->first_hit))->Object_GetRelativeHeight();
        if (object_height > max_object_height) {
            max_object_height = object_height;
        }
        node = node->next_hit;
    }
    return max_object_height + terrain_height;
}

#define __builtin_fabsl(x) fabs((double)(x))

#define SOURCE  ((struct Projectile *)(uintptr_t)g_currentProjectileAddress)
#define DRIVER  ((struct Projectile *)(uintptr_t)g_currentShadowProjectile)
#define LEAD    ((struct Sprite *)(uintptr_t)g_currentShadowSprite)
#define SPRITE  ((struct Sprite *)(uintptr_t)g_currentProjectileSprite)
#define OBJID_SUBTYPE_OF(id) (((id) >> OBJID_SUBTYPE_SHIFT) & OBJID_SUBTYPE_MASK)

typedef uint32_t (AM_FASTCALL *Place4366e0)(struct Sarge *, int32_t, int32_t, int32_t, int32_t);
#define PLACE(rec, px, py, h, h2) \
    (((Place4366e0)Projectile_SetImpactPointAndPlaySfx)((struct Sarge *)(rec), (px), (py), (h), (h2)))

typedef int32_t (AM_FASTCALL *InRect404d90)(void *, void *);
#define IN_RECT(rect, pt) (((InRect404d90)Rect_ContainsPoint)((rect), (pt)))

#pragma optimize("g", off)
/* 0x435e20 */
uint32_t Projectile_AdvanceAndCollide(void)
{
    uint32_t delta;
    delta = g_game->frame_delta_ms;
    struct Projectile * driver;
    driver = DRIVER;
    struct Projectile * source;
    source = SOURCE;
    struct Sprite *lead, *sprite;
    int32_t impact_found;
    impact_found = 0;
    int32_t projectile_height;
    float dist;

    g_frameDeltaMs = delta;
    g_currentShadowSprite = (uint32_t)(uintptr_t)driver->next_obj;
    g_currentProjectileSprite = (uint32_t)(uintptr_t)source->next_obj;
    lead = LEAD;
    sprite = SPRITE;
    if (lead->speed == 0 || delta == 0)
        return delta;

    if (OBJID_SUBTYPE_OF((source)->object_id) == 2) {
        Explosion_StartAtShortPoint((uint16_t)sprite->x,
                  (uint16_t)(sprite->y - sprite->height),
                  0x79, (uint32_t)(uintptr_t)g_impactAreaBounds,   0x45, 0, 0, 0, 0, (uint32_t)-1);
        lead = LEAD;
        sprite = SPRITE;
        source = SOURCE;
        delta = g_frameDeltaMs;
    }

    dist = (float)((long double)lead->speed * (int32_t)delta * 0.001f);

    switch (source->weapon_type) {
    case WEAPON_LIGHT_MACHINE_GUN:
    case WEAPON_RIFLE:
    case WEAPON_AUTO_RIFLE:
        if (sprite->height > 0) {
            long double range = source->travel_distance;
            if ((long double)dist + range > 48.0f) {
                sprite->height_fraction = (float)((long double)(sprite->height - source->launch_height)
                                                    * range / source->max_range);
                sprite = SPRITE;
                source = SOURCE;
            }
        }
        projectile_height = (int32_t)(int64_t)((long double)sprite->height - sprite->height_fraction);
        delta = g_frameDeltaMs;
        break;
    case WEAPON_BAZOOKA:
        if (sprite->height > 0) {
            sprite->height_fraction = (float)((long double)(sprite->height - source->launch_height)
                                                * source->travel_distance / source->max_range);
            sprite = SPRITE;
            source = SOURCE;
        }
        projectile_height = (int32_t)(int64_t)((long double)sprite->height - sprite->height_fraction);
        delta = g_frameDeltaMs;
        break;
    default:
        projectile_height = sprite->height;
        break;
    }

    if (sprite->height_velocity != 0 && delta != 0) {
        int32_t whole_height_delta;
        sprite->height_fraction = (float)((long double)delta * sprite->height_velocity * 0.001f
                                            + sprite->height_fraction);
        sprite = SPRITE;
        whole_height_delta = (int32_t)(int64_t)sprite->height_fraction;
        sprite->height_fraction = (float)((long double)sprite->height_fraction - whole_height_delta);
        SPRITE->height += (int16_t)whole_height_delta;
        if (SPRITE->height <= 0) {
            SPRITE->height = 0;
            SPRITE->height_velocity = 0;
        } else {
            uint32_t velocity_drop;
            velocity_drop = (g_frameDeltaMs * g_projectileGravity) / 1000u;
            SPRITE->height_velocity -= (int16_t)velocity_drop;
            if (SPRITE->height_velocity == 0)
                SPRITE->height_velocity = -1;
        }
        projectile_height = SPRITE->height;
    } else if (sprite->height > 0) {
        source->travel_distance += (int32_t)(int64_t)dist;
        projectile_height = (int32_t)(int64_t)((long double)SPRITE->height - SPRITE->height_fraction);
    }

    lead = LEAD;
    int32_t trace_x;
    trace_x = lead->x;
    int32_t trace_y;
    trace_y = lead->y;
    lead->x_fraction = (float)((long double)g_directionX[lead->direction_index] * dist
                                      + lead->x_fraction);
    lead = LEAD;
    lead->y_fraction = (float)((long double)g_directionY[lead->direction_index] * dist
                                      + lead->y_fraction);
    lead = LEAD;
    int32_t whole_step_x;
    whole_step_x = (int32_t)(int64_t)lead->x_fraction;
    int32_t whole_step_y;
    whole_step_y = (int32_t)(int64_t)lead->y_fraction;
    float step_x_float;
    step_x_float = (float)whole_step_x;
    float step_y_float;
    step_y_float = (float)whole_step_y;
    lead->step_x = (int16_t)whole_step_x;
    LEAD->step_y = (int16_t)whole_step_y;
    LEAD->x_fraction = (float)((long double)LEAD->x_fraction - step_x_float);
    LEAD->y_fraction = (float)((long double)LEAD->y_fraction - step_y_float);

    int32_t next_x;
    next_x = trace_x + (int16_t)whole_step_x;
    int32_t next_y;
    next_y = trace_y + (int16_t)whole_step_y;
    POINTS sample_point;
    struct GridObject *hit;
    sample_point.x = (int16_t)next_x;
    sample_point.y = (int16_t)next_y;

    if (!IN_RECT(g_innerBounds, &sample_point)) {
        if (!IN_RECT(g_effectBoundsAddress, &sample_point)) {
            PLACE(SOURCE, SOURCE->position_x, SOURCE->position_y, projectile_height, 0);
            impact_found = 1;
            goto	check_range;
        }
        if (LEAD->speed > 0 && (SOURCE->weapon_type == WEAPON_GRENADE || SOURCE->weapon_type == WEAPON_MORTAR))
            LEAD->speed = 25;
    }

    sample_point.y = (int16_t)(next_y - projectile_height);
    if ((int16_t)(next_y - projectile_height) <= (int32_t)g_projectileTopBound)
        SPRITE->height = (int16_t)(next_y - (int32_t)g_projectileTopBound - 1);

    int32_t trace_height_offset;
    trace_height_offset = OBJID_SUBTYPE_OF((SOURCE)->object_id) == 2 ? -(int32_t)SPRITE->height : 0;

    if (!(__builtin_fabsl(step_x_float) < __builtin_fabsl(step_y_float))) {
        long double slope = (long double)step_y_float / __builtin_fabsl(step_x_float);
        float minor_axis_step;
        minor_axis_step = (float)(slope + slope);
        float minor_axis_position;
        minor_axis_position = (float)trace_y;
        if (step_x_float > 0.0f) {
            while (trace_x < next_x) {
                trace_x += 2;
                if (trace_x < next_x) {
                    long double sum = (long double)minor_axis_position + minor_axis_step;
                    minor_axis_position = (float)sum;
                    trace_y = (int32_t)(int64_t)sum;
                } else {
                    trace_x = next_x;
                    trace_y = next_y;
                }
                sample_point.x = (int16_t)trace_x;
                sample_point.y = (int16_t)(trace_height_offset + trace_y);
                if (Projectile_FindImpactAtPoint(&sample_point, &hit))
                    goto	struck;
            }
        } else if (step_x_float < 0.0f) {
            while (trace_x > next_x) {
                trace_x -= 2;
                if (trace_x > next_x) {
                    long double sum = (long double)minor_axis_position + minor_axis_step;
                    minor_axis_position = (float)sum;
                    trace_y = (int32_t)(int64_t)sum;
                } else {
                    trace_x = next_x;
                    trace_y = next_y;
                }
                sample_point.x = (int16_t)trace_x;
                sample_point.y = (int16_t)(trace_height_offset + trace_y);
                if (Projectile_FindImpactAtPoint(&sample_point, &hit))
                    goto	struck;
            }
        }
    } else {
        long double slope = (long double)step_x_float / __builtin_fabsl(step_y_float);
        float minor_axis_step;
        minor_axis_step = (float)(slope + slope);
        float minor_axis_position;
        minor_axis_position = (float)trace_x;
        if (step_y_float > 0.0f) {
            while (trace_y < next_y) {
                trace_y += 2;
                if (trace_y < next_y) {
                    long double sum = (long double)minor_axis_position + minor_axis_step;
                    minor_axis_position = (float)sum;
                    trace_x = (int32_t)(int64_t)sum;
                } else {
                    trace_x = next_x;
                    trace_y = next_y;
                }
                sample_point.x = (int16_t)trace_x;
                sample_point.y = (int16_t)(trace_height_offset + trace_y);
                if (Projectile_FindImpactAtPoint(&sample_point, &hit))
                    goto	struck;
            }
        } else if (step_y_float < 0.0f) {
            while (trace_y > next_y) {
                trace_y -= 2;
                if (trace_y > next_y) {
                    long double sum = (long double)minor_axis_position + minor_axis_step;
                    minor_axis_position = (float)sum;
                    trace_x = (int32_t)(int64_t)sum;
                } else {
                    trace_x = next_x;
                    trace_y = next_y;
                }
                sample_point.x = (int16_t)trace_x;
                sample_point.y = (int16_t)(trace_height_offset + trace_y);
                if (Projectile_FindImpactAtPoint(&sample_point, &hit))
                    goto	struck;
            }
        }
    }
    goto	move;

struck:
    PLACE(DRIVER, trace_x, trace_y, projectile_height, (int32_t)(uintptr_t)hit);
    impact_found = 1;

move:
    ((struct Sprite *)(LEAD))->AdvanceChainFrames();
    ((struct Sprite *)(SPRITE))->AdvanceChainFrames();
    {
        int16_t sprite_step_distance;
        sprite_step_distance = (int16_t)(int64_t)dist;
        LEAD->step_distance = sprite_step_distance;
        SPRITE->step_distance = sprite_step_distance;
    }
    LEAD->x = (int16_t)next_x;
    LEAD->y = (int16_t)next_y;
    SPRITE->packed_point = LEAD->packed_point;
    if (OBJID_SUBTYPE_OF((SOURCE)->object_id) == 2 || OBJID_SUBTYPE_OF((SOURCE)->object_id) == 4) {
        int32_t ground_height;
        ground_height = ((struct ObjUntyped *)(&LEAD->packed_point))->Grid_GetHeightAtPoint();
        LEAD->height = (int16_t)ground_height;
    }
    if (!(__builtin_fabsl(LEAD->x_fraction) >= 0.001))
        LEAD->x_motion_state = 0;
    if (!(__builtin_fabsl(LEAD->y_fraction) >= 0.001))
        LEAD->y_motion_state = 0;
    SOURCE->previous_point = SOURCE->packed_point;
    SOURCE->packed_point = SPRITE->packed_point;
    SOURCE->direction = (uint16_t)SPRITE->direction_index;
    DRIVER->previous_point = DRIVER->packed_point;
    DRIVER->packed_point = LEAD->packed_point;
    DRIVER->direction = (uint16_t)LEAD->direction_index;
    DRIVER->travel_distance += (int32_t)(int64_t)dist;

check_range:
    {
        int32_t range;
        range = ((struct ObjUntyped *)((int32_t)SOURCE->weapon_type))->Weapon_GetMaxRange();
        if (!impact_found && DRIVER->travel_distance <= range
            && (LEAD->speed != 0 || SPRITE->height_velocity != 0)) {
            Sprite_ForceRelinkCells(LEAD, 0);
            return Sprite_ForceRelinkCells(SPRITE, 0);
        }
    }
    if (!impact_found)
        PLACE(SOURCE, SOURCE->position_x, SOURCE->position_y, projectile_height, 0);
    Sprite_RestartSequence(LEAD, 0, (uint16_t)LEAD->direction_index);
    Sprite_RestartSequence(SPRITE, 0, (uint16_t)SPRITE->direction_index);
    ((struct ObjUntyped *)(SOURCE->sound_handle))->Audio_StopChannel();
    Sprite_ForceRelinkCells(LEAD, 0);
    return Sprite_ForceRelinkCells(SPRITE, 0);
}
#pragma optimize("", on)

/* 0x4366e0 */
uint32_t AM_FASTCALL Projectile_SetImpactPointAndPlaySfx(struct Sarge *projectile, uint16_t impact_x, uint16_t impact_y, int16_t impact_height, int32_t hit_object)
{
    struct ProjectileImpactPoint *rec = (struct ProjectileImpactPoint *)(uintptr_t)projectile->action;
    rec->impact_x = impact_x;
    rec->impact_y = impact_y;

    uint32_t impact_point = (uint32_t)impact_x | ((uint32_t)impact_y << 16);
    projectile->position = impact_point;

    uint32_t weapon_type = (uint32_t)projectile->placement_word;
    int32_t damage_type = (int8_t)g_weaponDamageTypes[weapon_type];
    int32_t table = g_weaponTypes[weapon_type].damage_amount;

    if (g_enableProjectileDamage == 0) {
        return (uint32_t)(uintptr_t)projectile;
    }

    uint32_t effect_point = impact_point;

    if (hit_object == 0) {
        uint16_t point_y = (uint16_t)(effect_point >> 16);
        uint16_t point_x = (uint16_t)effect_point;
        int32_t cell_row_offset = (int32_t)(int16_t)((int16_t)point_y >> 4) * (int32_t)(uint16_t)g_mapCellWidth;
        int32_t cell_column = (int32_t)(int16_t)((int16_t)point_x >> 4);
        const uint8_t *cell_flags = (const uint8_t *)(uintptr_t)((uint32_t)g_mapCellFlags + (uint32_t)cell_row_offset + (uint32_t)cell_column);

        if ((*cell_flags & 1) != 0) {
            return Explosion_StartAtShortPoint(impact_point, (uint32_t)point_y, 0x92, (uint32_t)(uintptr_t)g_impactAreaBounds,
                             (uint32_t)damage_type, (uint32_t)table, 0, 1, (uint32_t)projectile->last_action,
                             0x3f1);
        }
    }

    uint16_t effect_y = (uint16_t)((effect_point >> 16) - (uint16_t)impact_height);
    effect_point = (effect_point & 0xffffu) | ((uint32_t)effect_y << 16);
    return Audio_PlayImpactEffects(0, table, (uint32_t)damage_type, (int16_t *)&effect_point, 0,
                     (uint32_t)projectile->last_action);
}

/* 0x4367c0 */
uint32_t AM_FASTCALL Projectile_CheckFlameHits(int16_t *sample_point, int32_t launch_height)
{

    struct Sprite *sprite = g_currentProjectile->next_obj;
    if (sprite->step_timer_ms < 0x20) {
        return 0;
    }
    sprite->step_timer_ms = (int16_t)(sprite->step_timer_ms - 0x20);

    uint32_t idx = g_currentProjectile->weapon_type;
    int32_t damage_type = (int8_t)g_weaponDamageTypes[idx];
    int32_t dmg = g_weaponTypes[idx].damage_amount;
    uint32_t blocking_hit = 0;

    struct GridObject *obj = (struct GridObject *)(uintptr_t)((struct ObjUntyped *)(sample_point))->Grid_CollectPointHits();
    while (obj != NULL) {
        if (Projectile_CanHitObject(obj, g_currentProjectile, 0, 0) != 0) {
            if (g_enableProjectileDamage != 0) {
                Object_DispatchDamageByType(&obj->first_hit, dmg, damage_type, (uint32_t *)sample_point, g_currentProjectile->owner_id);
            }
            uint32_t object_type = OBJID_TYPE(obj->first_hit.object_id);
            if (object_type == OBJ_TYPE_VEHICLE || (object_type >= OBJ_TYPE_7 && object_type <= OBJ_TYPE_10)) {
                if (((struct ObjectHeader *)(&obj->first_hit))->Object_GetHeight() >= launch_height) {
                    blocking_hit = 1;
                }
            }
        }
        obj = obj->next_hit;
    }

    int32_t cell = (int32_t)(int16_t)(sample_point[1] >> 4) * (int32_t)(uint16_t)g_mapCellWidth
                 + (int32_t)(int16_t)(sample_point[0] >> 4);
    int32_t terrain_height = (int32_t)((g_cellTerrainBytes[cell] & 0xf0u) >> 2);
    if (launch_height < terrain_height) {
        blocking_hit = 1;
    }

    return blocking_hit;
}

/* 0x4368f0 */
uint32_t Projectile_AdvanceFlameSprite(void)
{

    struct Game *game = g_game;
    uint32_t delta = game->frame_delta_ms;
    g_frameDeltaMs = delta;

    struct Projectile *rec = g_currentProjectile;
    struct Sprite *sprite = rec->next_obj;
    int16_t previous_speed = sprite->speed;
    if (previous_speed == 0 || delta == 0)
        return (uint32_t)(uintptr_t)game;

    sprite->frame_elapsed_ms += (int16_t)game->frame_delta_ms;
    sprite->step_timer_ms += (int16_t)g_game->frame_delta_ms;
    int16_t frame = sprite->frame_index;
    int32_t frame_duration_ms = ((const int32_t *)g_flameFrameDurationMs)[frame];
    if (sprite->frame_elapsed_ms > frame_duration_ms) {
        sprite->frame_elapsed_ms -= (int16_t)frame_duration_ms;
        frame = ++sprite->frame_index;
        if (frame >= (int32_t)g_flameGridColumns) {
            sprite->flags = 0;
            return Sprite_ForceRelinkCells(sprite, 0);
        }
        sprite->speed = (int16_t)(previous_speed + ((const int32_t *)g_flameFrameSpeedDeltas)[frame]);
        int32_t image_index = (int32_t)(sprite->direction_slot * g_flameGridColumns + frame);
        sprite->current_image = ((struct ObjectSpriteImage **)(uintptr_t)g_flameImageGrid)[image_index];
    }

    union {
        uint32_t scale_bits;
        float seconds_scale;
    } scale = { g_msToSeconds };
    int16_t travel_direction = sprite->direction_index;
    float distance = (float)((long double)g_frameDeltaMs * sprite->speed * scale.seconds_scale);
    long double x = (long double)g_directionX[travel_direction] * distance + sprite->x_fraction;
    int32_t whole_step_x = (int32_t)(int64_t)x;
    sprite->x_fraction = (float)(x - whole_step_x);
    long double y = (long double)g_directionY[travel_direction] * distance + sprite->y_fraction;
    int32_t whole_step_y = (int32_t)(int64_t)y;
    sprite->y_fraction = (float)(y - whole_step_y);

    POINTS point = {
        (int16_t)(sprite->x + (int16_t)whole_step_x),
        (int16_t)(sprite->y + (int16_t)whole_step_y)
    };
    if (Rect_ContainsPoint(g_effectBoundsAddress, &point) == 0) {
        sprite->flags = 0;
        return Sprite_ForceRelinkCells(sprite, 0);
    }

    sprite->x = point.x;
    sprite->y = point.y;
    sprite->step_x = (int16_t)whole_step_x;
    sprite->step_y = (int16_t)whole_step_y;
    int32_t whole_step_distance = (int32_t)(int64_t)distance;
    sprite->step_distance = (int16_t)whole_step_distance;

    rec = g_currentProjectile;
    rec->previous_point = rec->packed_point;
    rec->packed_point = sprite->packed_point;
    rec->direction = sprite->direction_index;
    rec->travel_distance = (int32_t)((uint32_t)rec->travel_distance + whole_step_distance);

    struct Sprite *target = NULL;
    if (rec->next_projectile_slot >= 0) {
        struct Army *army = (struct Army *)(uintptr_t)g_updatingArmy;
        target = army->projectiles[rec->next_projectile_slot].next_obj;
    }

    int32_t trail_delta_x = 0;
    int32_t trail_delta_y = 0;
    int32_t trail_distance_squared = 0;
    if (rec->next_projectile_slot >= 0 && (target->flags & 1)) {
        trail_delta_x = target->x - sprite->x;
        trail_delta_y = target->y - sprite->y;
        trail_distance_squared = (int32_t)((uint32_t)trail_delta_x * trail_delta_x + (uint32_t)trail_delta_y * trail_delta_y);
    } else if (rec->next_projectile_slot >= 0 || rec->travel_distance > 10) {
        int32_t trail_range = rec->travel_distance;
        if (trail_range >= (int32_t)g_maxFlameTrailRange)
            trail_range = (int32_t)g_maxFlameTrailRange;
        travel_direction = sprite->direction_index;
        trail_delta_x = (int32_t)(0u - (uint32_t)(int64_t)((long double)g_directionX[travel_direction] * trail_range));
        trail_delta_y = (int32_t)(0u - (uint32_t)(int64_t)((long double)g_directionY[travel_direction] * trail_range));
        trail_distance_squared = (int32_t)((uint32_t)trail_range * trail_range);
    }

    uint32_t hit_count = 0;
    if (trail_distance_squared > 25) {
        if (trail_distance_squared < 100) {
            point.x = (int16_t)(sprite->x + (trail_delta_x >> 1));
            point.y = (int16_t)(sprite->y + (trail_delta_y >> 1));
            Effect_SpawnFlame(point.x, point.y, sprite->direction_slot, sprite->frame_index);
            hit_count = Projectile_CheckFlameHits(&point.x, g_currentProjectile->launch_height);
        } else if (trail_distance_squared < 400) {
            int32_t trail_quarter_x = trail_delta_x >> 2;
            int32_t trail_quarter_y = trail_delta_y >> 2;
            point.x = (int16_t)(sprite->x + trail_quarter_x);
            point.y = (int16_t)(sprite->y + trail_quarter_y);
            Effect_SpawnFlame(point.x, point.y, sprite->direction_slot, sprite->frame_index);
            hit_count = Projectile_CheckFlameHits(&point.x, g_currentProjectile->launch_height);

            point.x = (int16_t)(sprite->x + trail_quarter_x * 2);
            point.y = (int16_t)(sprite->y + trail_quarter_y * 2);
            Effect_SpawnFlame(point.x, point.y, sprite->direction_slot, sprite->frame_index);
            hit_count += Projectile_CheckFlameHits(&point.x, g_currentProjectile->launch_height);
        } else {
            int32_t trail_quarter_x = trail_delta_x >> 2;
            int32_t trail_quarter_y = trail_delta_y >> 2;
            point.x = (int16_t)(sprite->x + trail_quarter_x);
            point.y = (int16_t)(sprite->y + trail_quarter_y);
            Effect_SpawnFlame(point.x, point.y, sprite->direction_slot, sprite->frame_index);
            hit_count = Projectile_CheckFlameHits(&point.x, g_currentProjectile->launch_height);

            point.x = (int16_t)(sprite->x + (trail_delta_x >> 1));
            point.y = (int16_t)(sprite->y + (trail_delta_y >> 1));
            Effect_SpawnFlame(point.x, point.y, sprite->direction_slot, sprite->frame_index);
            hit_count += Projectile_CheckFlameHits(&point.x, g_currentProjectile->launch_height);

            point.x = (int16_t)(sprite->x + (uint32_t)trail_delta_x - trail_quarter_x);
            point.y = (int16_t)(sprite->y + (uint32_t)trail_delta_y - trail_quarter_y);
            Effect_SpawnFlame(point.x, point.y, sprite->direction_slot, sprite->frame_index);
        }
    }

    hit_count += Projectile_CheckFlameHits(&sprite->x, g_currentProjectile->launch_height);
    rec = g_currentProjectile;
    if (hit_count != 0) {
        int32_t impact_stop_range = (int32_t)((uint32_t)rec->max_range - 16);
        if (rec->travel_distance < impact_stop_range) {
            rec->travel_distance = impact_stop_range;
            sprite->speed = 30;
            sprite->frame_index = (int16_t)(g_flameGridColumns - 3);
            sprite->frame_elapsed_ms = 0;
            int32_t image_index = (int32_t)(sprite->direction_slot * g_flameGridColumns + sprite->frame_index);
            sprite->current_image = ((struct ObjectSpriteImage **)(uintptr_t)g_flameImageGrid)[image_index];
        }
    }
    if (rec->travel_distance > rec->max_range)
        sprite->flags = 0;

    return Sprite_ForceRelinkCells(sprite, 0);
}

/* 0x436e50 */
uint32_t ObjUntyped::Army_UpdateProjectiles(void)
{
    int32_t army_index = (int32_t)this;
    g_updatingArmyIndex = army_index;
    uint32_t army_active;
    army_active = ((struct ObjUntyped *)(army_index))->Army_IsLocallyControlled();
    g_enableProjectileDamage = army_active;
    uint32_t army_address;
    army_address = army_index + army_index * 2;
    army_address = army_address << 3;
    army_address = army_address - army_index;
    uint32_t null_shadow;
    null_shadow = 0;
    army_address = army_address + army_address * 8;
    army_address = army_index + army_address * 4;
    army_address = army_address * 8 + (uint32_t)g_armies;
    g_updatingArmy = army_address;
    uint32_t projectile_offset;
    projectile_offset = 0;
    do {
        uint32_t projectile_address;
        projectile_address = army_address + projectile_offset + 0x434;
        g_currentProjectileAddress = projectile_address;
        struct Projectile * rec;
        rec = (struct Projectile *)projectile_address;
        uint32_t sprite_address;
        sprite_address = (uint32_t)rec->next_obj;
        if ((*(uint8_t *)sprite_address & 1) == 0) {
            goto	loop_continue;
        }
        uint32_t projectile_subtype_index;
        projectile_subtype_index = *(uint32_t *)projectile_address;
        projectile_subtype_index = projectile_subtype_index >> 0x10;
        projectile_subtype_index = projectile_subtype_index & 0x3f;
        projectile_subtype_index--;
        if (projectile_subtype_index == 5) {
            g_currentShadowProjectile = null_shadow;
            Projectile_AdvanceFlameSprite();
        } else {
            g_currentShadowProjectile = army_address + projectile_offset + 0xed4;
            Projectile_AdvanceAndCollide();
        }
    loop_continue:
        projectile_offset += 0x88;
    } while (projectile_offset < 0xaa0);
    return army_active;
}
