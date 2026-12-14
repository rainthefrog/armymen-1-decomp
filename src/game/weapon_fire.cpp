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

/* 0x445a50 */
uint32_t AM_FASTCALL Audio_PlayImpactEffects(uint32_t ecx_arg, int32_t edx_arg, uint32_t type, int16_t *pos, struct ImpactEffectSpec *rec, uint32_t arg4)
{
    uint32_t result;
    uint32_t r;
    int32_t dx, dy, i;

    switch (type) {
    case 3:
    case 4:
        if (rec == NULL)
            rec = (struct ImpactEffectSpec *)g_defaultImpactEffectSpecs + 1;
        edx_arg >>= 1;
        break;
    case 6:
        if (rec == NULL) {
            rec = (struct ImpactEffectSpec *)g_defaultImpactEffectSpecs + 0;
            edx_arg = 0;
        }
        break;
    case 0x41:
        if (rec == NULL)
            rec = (struct ImpactEffectSpec *)g_defaultImpactEffectSpecs + 2;
        break;
    case 0x42:
        if (rec == NULL)
            rec = (struct ImpactEffectSpec *)g_defaultImpactEffectSpecs + 3;
        break;
    case 0x45:
        edx_arg >>= 1;
        break;
    }
    result = (uint32_t)rec;
    if (rec != NULL && rec->enabled != 0)
        result = Explosion_StartAtShortPoint((uint16_t)pos[0], (uint16_t)pos[1], rec->effect_selector, rec->effect_argument,
                           type | 0x40, (uint32_t)edx_arg, ecx_arg, 1, arg4, rec->entry_count);
    if (type != 0x42)
        return result;

    for (i = 4; i != 0; i--) {
        dx = (int32_t)((lib_rand() & g_impactScatterMask) * 2 - g_impactScatterMask);
        dy = (int32_t)((lib_rand() & g_impactScatterMask) * 2 - g_impactScatterMask);
        Explosion_StartWithSfx((uint16_t)(dx + pos[0]), (uint16_t)(dy + pos[1]), 0x81, 0, 0x45, 0, 0, 1,
                  (int32_t)(lib_rand() & 7), arg4, 0x3ea);
    }
    for (i = 3; i != 0; i--) {
        r = lib_rand() & g_impactScatterMask;
        dx = (int32_t)(r + (lib_rand() & g_impactScatterMask) - g_impactScatterMask);
        r = lib_rand() & g_impactScatterMask;
        dy = (int32_t)(r + (lib_rand() & g_impactScatterMask) - g_impactScatterMask);
        Explosion_StartWithSfx((uint16_t)(dx + pos[0]), (uint16_t)(dy + pos[1]), 0x88, 0, 0x45, 0, 0, 1,
                  (int32_t)(lib_rand() & 0xe), arg4, -1);
    }
    return 0;
}

/* 0x445c70 */
void AM_FASTCALL Weapon_DispatchFire(int32_t army, struct Weapon *obj, const struct tagPOINTS *point, int32_t arg4, uint32_t arg5, int32_t arg6, uint32_t arg7, uint32_t id)
{
    uint32_t result = 0;
    int32_t type = obj->type;

    if ((uint32_t)(type - 1) <= 0x14u) {
        switch (type) {
        case WEAPON_LIGHT_MACHINE_GUN:
        case WEAPON_RIFLE:
        case WEAPON_AUTO_RIFLE:
        case WEAPON_MINE_SWEEPER:
            Effect_SpawnFlash(point->x, point->y, arg5, 0, id);
            result = Army_InitNextObjE4(army, obj, point->x, point->y, arg4, arg5, arg6, arg7, 0, id);
            break;
        case WEAPON_GRENADE:
            result = Army_InitNextObjE4(army, obj, point->x, point->y,
                               (int32_t)((uint32_t)arg4 + 4u),
                               arg5, arg6, arg7, 0, id);
            break;
        case WEAPON_FLAME_THROWER:
            Army_LaunchFlameProjectile(army, obj, point->x, point->y, arg5, arg6, arg7, id);
            break;
        case WEAPON_BAZOOKA:
            Explosion_StartAtShortPoint((uint16_t)point->x, (uint16_t)point->y, 0x79, (uintptr_t)g_impactAreaBounds,
                      0x45, 0, 0, 0, 0, -1);
            result = Army_InitNextObjE4(army, obj, point->x, point->y, arg4, arg5, arg6, arg7, 0, id);
            break;
        case WEAPON_MORTAR:
            Explosion_StartAtShortPoint((uint16_t)point->x, (uint16_t)point->y, 0x79, (uintptr_t)g_impactAreaBounds,
                      0x45, 0, 0, 0, 0, -1);
            result = Army_InitNextObjE4(army, obj, point->x, point->y,
                               (int32_t)((uint32_t)arg4 + 6u),
                               arg5, arg6, arg7, 0, id);
            break;
        case WEAPON_LARGE_CANNON:
            Effect_SpawnFlash(point->x, point->y, arg5, 1, id);
            result = Army_InitNextObjE4(army, obj, point->x, point->y, arg4, arg5, arg6, arg7, 0, id);
            break;
        case WEAPON_MEDIUM_MACHINE_GUN:
            Effect_SpawnFlash(point->x, point->y, arg5, 2, id);
            result = Army_InitNextObjE4(army, obj, point->x, point->y, arg4, arg5, arg6, arg7, 0, id);
            break;
        case WEAPON_HEAVY_MACHINE_GUN:
            Effect_SpawnFlash(point->x, point->y, arg5, 3, id);
            result = Army_InitNextObjE4(army, obj, point->x, point->y, arg4, arg5, arg6, arg7, 0, id);
            break;
        case 11:
            if (((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1(id) - 1))->Army_IsLocallyControlled() == 0)
                return;
            Weapon_PlaceMapObjectAtCellCenter(obj, army,
                      (uint32_t)(uint16_t)point->x | ((uint32_t)(uint16_t)point->y << 16));
            break;
        case 12:
            Weapon_PlaceMapObject(obj, point->x, point->y);
            break;
        default:
            break;
        }
    }

    Audio_PlaySfxAtObject(g_weaponSoundPairs[obj->type].primary_sfx_id, obj->audio_object);
    int32_t sound = g_weaponSoundPairs[obj->type].secondary_sfx_id;
    if (sound != -1) {
        int32_t handle = Audio_PlaySfxAtObject(sound, obj->audio_object);
        Game_SetCaptureGameEntry(result, handle);
    }
}

/* 0x445fe0 */
uint64_t AM_FASTCALL Weapon_ComputeFireAngleAndRange(struct Weapon *weapon, void *first_point, int32_t base_angle, struct ObjectHeader *target_object)
{
    int32_t type;
    int32_t range;
    int32_t angle;
    int32_t scaled;

    type = weapon->type;
    range = ((struct ObjUntyped *)(type))->Weapon_GetMaxRange();

    if (target_object != NULL) {
        if (Math_ApproximatePointDistance(first_point, &target_object->position) < range)
            range = Math_ApproximatePointDistance(first_point, &target_object->position);

        if (type == WEAPON_MORTAR || type == WEAPON_GRENADE) {
            if (range < ((struct ObjUntyped *)(type))->Weapon_GetMinRange()) {
                range = ((struct ObjUntyped *)(type))->Weapon_GetMinRange();
            } else if (range > ((struct ObjUntyped *)(type))->Weapon_GetMaxRange()) {
                range = ((struct ObjUntyped *)(type))->Weapon_GetMaxRange();
            }
            {
                float num = (float)(range - ((struct ObjUntyped *)(type))->Weapon_GetMinRange());
                int32_t max_r = ((struct ObjUntyped *)(type))->Weapon_GetMaxRange();
                int32_t min_r = ((struct ObjUntyped *)(type))->Weapon_GetMinRange();
                int32_t pct = (int32_t)(((double)num / (double)(max_r - min_r)) * 100.0);
                weapon->range_percent = (uint8_t)pct;
            }
            range = ((struct ObjUntyped *)(type))->Weapon_GetMaxRange();
        }
        angle = ((struct ObjUntyped *)(base_angle))->Math_WrapAngle();
    } else {
        angle = base_angle;
    }

    scaled = ((int32_t)(int8_t)weapon->range_percent * range) / 100;
    return ((uint64_t)(uint32_t)scaled << 32) | (uint32_t)angle;
}

/* 0x4460e0 */
uint32_t AM_FASTCALL Weapon_SetRangePercent(int32_t weapon, uint32_t range_percent)
{
    ((uint8_t *)weapon)[0x19] = (uint8_t)range_percent;
    return 0;
}

/* 0x4460f0 */
uint32_t Weapon::AdvanceReload(void)
{
    struct Weapon * obj = this;
    obj->reload_elapsed_ms += (int32_t)g_game->frame_delta_ms;
    return (uint32_t)obj->reload_elapsed_ms;
}

/* 0x446110 */
uint32_t Sprite::Weapon_ResetReload(void)
{
    struct Sprite * self_ = this;
    self_->draw_or_sound_word = 0;
    return 0;
}

/* 0x446120 */
uint32_t Weapon::IsReloaded(void)
{
    struct Weapon * weapon = this;
    int32_t eax;
    int32_t esi;

    if (weapon == NULL) {
        return 0;
    }
    eax = weapon->reload_ms;
    esi = weapon->reload_elapsed_ms;
    return esi >= eax ? 1U : 0U;
}

/* 0x446140 */
uint32_t Weapon::Value_IsNotOneOf_1_3_7_8_10(void)
{
    struct Weapon * obj = this;
    switch (obj->type) {
    case 1:
    case 3:
    case 7:
    case 8:
    case 10:
        return 0;
    default:
        return 1;
    }
}

/* 0x446190 */
struct Weapon * AM_FASTCALL Weapon_Init(struct Weapon *obj, int32_t type, int32_t count)
{
    if (obj == NULL)
        obj = (struct Weapon *)lib_malloc(0x28);
    const struct WeaponTypeRecord *rec = &g_weaponTypes[type];
    if (count == 0)
        count = 3;
    obj->requires_aim = 0;
    switch ((uint32_t)type - 2u) {
    case 3 - 2:
        count = (int32_t)((uint32_t)count * 6u);
        obj->requires_aim = 1;
        break;
    case 2 - 2: case 4 - 2: case 5 - 2: case 11 - 2: case 12 - 2:
        obj->requires_aim = 1;
        break;
    case 9 - 2: case 10 - 2: case 20 - 2:
        obj->requires_aim = 1;
        count = -1;
        break;
    case 14 - 2: case 15 - 2: case 16 - 2: case 17 - 2:
    case 18 - 2: case 19 - 2: case 22 - 2:
        count = -1;
        break;
    default:
        break;
    }
    if (count > 99)
        count = 99;
    obj->type = type;
    obj->use_count = (int16_t)count;
    obj->map_object_count = (int16_t)count;
    obj->reload_ms = rec->reload_ms;
    obj->effect_percent = rec->damage_amount;
    obj->speed = rec->speed;
    obj->height_velocity = rec->height_velocity;
    obj->type_effect_byte = g_weaponDamageTypes[type];
    obj->map_object_indices = NULL;
    obj->reload_elapsed_ms = obj->reload_ms;
    obj->range_percent = 100;
    if (type == 0x19) {
        g_defaultParatrooperCount_typed = (int32_t)((uint32_t)g_defaultParatrooperCount_typed + (uint32_t)count);
        return obj;
    }
    if (type != 11 && type != 12)
        return obj;
    if (obj->use_count == 0)
        return obj;
    int16_t *indices = (int16_t *)lib_malloc((uint32_t)(obj->use_count * 2));
    uint32_t bytes = (uint32_t)(obj->use_count * 2);
    obj->map_object_indices = indices;
    memset(indices, 0, bytes);
    int32_t n = 0;
    for (int32_t i = 0; i < g_mapObjectCount; i++) {
        struct MapObject *r = &g_mapObjects[i];
        if (r->type != 9 || r->subtype != type || !(r->pickup_flags & 0x20) ||
            r->weapon != NULL)
            continue;
        obj->map_object_indices[n++] = (int16_t)i;
        g_mapObjects[i].weapon = obj;
        if (n >= obj->use_count)
            break;
    }
    return obj;
}

/* 0x446350 */
uint32_t ObjUntyped::Object_FreeWeapon(void)
{
    int32_t object = (int32_t)this;
    if (object != 0) {
        struct Sarge *obj = (struct Sarge *)object;
        if (obj->type == 0x19 || obj->unknown_0x06e == 0x6) {
            struct Weapon *blk = obj->current_weapon;
            if (blk != NULL) {
                if (blk->map_object_indices != NULL) {
                    lib_free(blk->map_object_indices);
                }
                lib_free(blk);
                obj->current_weapon = NULL;
            }
        }
    }
    return 0;
}

/* 0x446390 */
uint32_t ObjUntyped::MapObject_NotifyRemoval(void)
{
    uint32_t map_object = (uint32_t)this;
    uint32_t esi = map_object;
    uint32_t eax = ((struct ObjUntyped *)((void *)esi))->Net_QueueMapObjectClear();
    uint32_t result = ((struct ObjUntyped *)((int32_t)esi))->MapObject_RemoveFromGrid();
    return result;
}

/* 0x4463b0 */
uint32_t ObjUntyped::MapObject_RemoveFromGrid(void)
{
    int32_t map_object = (int32_t)this;
    struct MapObject *rec = (struct MapObject *)(uintptr_t)map_object;
    uint32_t edi = rec->cell_index;

    if (edi == 0) {
        return 0;
    }

    ((struct MapObject *)(rec))->ClearPositionAndGrid();
    rec->pickup_flags |= 0x64;
    return ((struct ObjUntyped *)(edi))->Map_RefreshNeighborSlotMasks();
}

/* 0x4463e0 */
uint32_t AM_FASTCALL Weapon_PlaceMapObject(void *weapon, int32_t position_x, int32_t position_y)
{

    struct Weapon *obj = (struct Weapon *)weapon;
    struct MapObject *recs = g_mapObjects;

    if (!obj || position_x <= 0 || position_y <= 0 || obj->type != 0xc) {
        return 0;
    }

    int16_t count = obj->map_object_count;
    int32_t idx = 0;

    if (count > 0) {
        int16_t *arr = obj->map_object_indices;
        while (idx < count) {
            uint8_t flags = recs[arr[idx]].pickup_flags;
            if ((flags & 0x20) && !(flags & 0x4)) {
                break;
            }
            idx++;
        }
    }

    if (idx >= count) {
        return 0;
    }

    struct MapObject *rec = &recs[obj->map_object_indices[idx]];

    rec->embedded_sprite |= 1;
    rec->position_x = (int16_t)position_x;
    rec->position_y = (int16_t)position_y;
    rec->weapon = 0;
    rec->x = (int16_t)position_x;
    rec->y = (int16_t)position_y;
    rec->pickup_flags &= 0xdf;

    rec->cell_index = (uint32_t)((position_y >> 4) * (int32_t)g_mapCellWidth + (position_x >> 4));

    Sprite_ForceRelinkCells(&rec->embedded_sprite, 1);

    ((struct ScriptAnimator *)(rec->animator))->Animator_CopyBasePosition();

    return Event_Post(0xb, rec->script_item_number, rec->object_id, 0, 0);
}

/* 0x446530 */
uint32_t AM_FASTCALL Object_SetPointAndCell(struct Sarge *obj, uint32_t a2, uint32_t a3)
{
    uint32_t flags_7c;
    uint8_t flags_70;
    uint32_t cell;
    int32_t x, y;

    flags_7c = obj->placement_word | 1;

    x = (int16_t)((int16_t)(uint16_t)a3 >> 4);
    y = (int16_t)((int16_t)(uint16_t)(a3 >> 16) >> 4);
    cell = (uint32_t)g_mapCellWidth * (uint32_t)y + (uint32_t)x;

    obj->travel_target_mode = a3;
    obj->position = a3;
    obj->placement_word = flags_7c;
    obj->current_weapon = NULL;
    obj->cell = cell;
    obj->army_index = (uint8_t)a2;
    obj->position_set_time_ms = g_game->simulation_time_ms;

    flags_70 = (uint8_t)((obj->pickup_flags & 0xdf) | 0x40);
    if (a2 == 0 || g_allahMode == 1) {
        flags_7c &= 0xbfffffff;
        flags_70 &= 0xef;
    } else {
        flags_7c |= 0x40000000;
        flags_70 |= 0x10;
    }
    obj->placement_word = flags_7c;
    obj->pickup_flags = flags_70;

    Sprite_ForceRelinkCells(&obj->placement_word, 1);
    return Map_SetNeighborSlotBits((int32_t)cell, (int32_t)a2);
}

/* 0x446600 */
uint32_t AM_FASTCALL Weapon_PlaceMapObjectAtCellCenter(struct Weapon *a1, uint32_t a2, uint32_t a3)
{
    int32_t count;
    int32_t i;
    int32_t index;
    struct MapObject *rec;
    uint32_t cell_arg;

    if (a1 == NULL)
        return 0;
    if ((int16_t)(uint16_t)a3 <= 0)
        return 0;
    if ((int16_t)(uint16_t)(a3 >> 16) <= 0)
        return 0;
    if (a1->type != 11)
        return 0;
    if (a1->map_object_indices == NULL)
        return 0;

    count = (int32_t)a1->map_object_count;
    for (i = 0; i < count; i++) {
        rec = &g_mapObjects[a1->map_object_indices[i]];
        if ((rec->pickup_flags & 0x20) != 0 && (rec->pickup_flags & 0x04) == 0)
            break;
    }
    if (i >= count)
        return 0;

    index = (int32_t)a1->map_object_indices[i];
    rec = &g_mapObjects[index];
    cell_arg = Point_SnapToCellCenter(a3);
    if (((struct ObjUntyped *)((int32_t)a2))->Army_IsLocallyControlled() != 0) {
        Object_SetPointAndCell((struct Sarge *)rec, a2, cell_arg);
        ((struct ObjUntyped *)(rec))->Net_QueueMapObjectPosition();
    }
    return 0;
}
