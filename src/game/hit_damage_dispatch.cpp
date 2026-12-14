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
#include "obj431e70.h"

/* 0x4315f0 */
uint32_t AM_FASTCALL MapObject_SetAnimationFrame(struct MapObject *map_object, struct AiKeyEntry *frame_definition, int32_t state)
{
    struct CellMask mask;
    struct ObjectSpriteImage * img;
    img = NULL;
    struct Sprite * part;
    part = (struct Sprite *)&map_object->embedded_sprite;
    uint32_t cell_update_result;
    uint8_t placement_flags;

    if ((uint32_t)(uint8_t)map_object->animation_frame == (uint32_t)state) {
        return (uint8_t)map_object->animation_frame;
    }
    if (g_useImageCache != 0) {
        img = (struct ObjectSpriteImage *)ObjectArchive_AcquireImage((uint32_t)(int32_t)map_object->type,
                                             (uint32_t)(int32_t)map_object->subtype, (uint32_t)state);
        if (img == NULL) {
            MapObject_RemoveCellContributions((int32_t)map_object, NULL);
            goto	reset;
        }
        MapObject_RemoveCellContributions((int32_t)map_object, &mask);
        ((struct Image *)((struct Image *)map_object->image))->ObjectArchive_ReleaseImage();
        map_object->image = NULL;
    } else {
        struct ObjectAnimation * desc;
        desc = &g_objectAnimationGroups[map_object->type][map_object->animation_index];
        if (state >= (int32_t)desc->base_image_count) {
            MapObject_RemoveCellContributions((int32_t)map_object, NULL);
            goto	reset;
        }
        MapObject_RemoveCellContributions((int32_t)map_object, &mask);
        if (frame_definition != NULL) {
            img = &desc->images[state];
        }
    }
    if (frame_definition == NULL) {
        goto	reset;
    }
    Sprite_UpdateGridImage(part, (int32_t)frame_definition->layer, img);
    map_object->cell_increment = frame_definition->cell_increment;
    if (frame_definition->cell_update_steps > 0 && frame_definition->hit_points == 0) {
        cell_update_result = MapObject_UpdateCellGrids(map_object, &mask, (uint32_t)(int32_t)frame_definition->cell_update_steps);
    } else {
        cell_update_result = MapObject_UpdateCellGrids(map_object, NULL, 0);
    }
    map_object->animation_frame = (int8_t)state;
    map_object->hit_points = frame_definition->hit_points;
    map_object->relative_height = frame_definition->height;
    map_object->cell_trace_value = frame_definition->cell_trace_value;
    map_object->hit_threshold = frame_definition->hit_threshold;
    placement_flags = (uint8_t)(map_object->pickup_flags | 0x40);
    map_object->damage_reduction = frame_definition->damage_reduction;
    map_object->pickup_flags = placement_flags;
    return (cell_update_result & 0xffff0000u) | ((uint32_t)(uint16_t)frame_definition->hit_points & 0xff00u) | placement_flags;

reset:
    Sprite_DeactivateChain(part, 0);
    map_object->pickup_flags |= 0x64;
    return Sprite_ForceRelinkCells(part, 0);
}

/* 0x431740 */
uint32_t Hit_Nop(void)
{
    return 0;
}

/* 0x431750 */
uint32_t AM_FASTCALL MapObject_ApplyDamageAndNotify(int32_t map_object, int32_t damage_amount, uint32_t damage_type, uint32_t impact_point, int32_t enable_area_damage, uint32_t source_id)
{
    struct Sarge *self = (struct Sarge *)(uintptr_t)(uint32_t)map_object;
    int32_t count = (int16_t)self->hit_points;
    uint32_t damage_event_result;
    uint32_t effect_source_id;
    int32_t damage_scale;

    if (self->hit_points == 0)
        return 0;

    damage_event_result = Event_DispatchDamageChange(self, count, 0, count);
    if (damage_amount < count) {
        if (self->subtype == 11) {
            self->hit_points = (uint16_t)(damage_event_result - (uint32_t)damage_amount);
        } else {
            MapObject_UpdateDamageFrame(self, damage_amount, damage_type, impact_point, (uint32_t)enable_area_damage);
        }
        return 0;
    }

    damage_scale = 20;
    if (self->subtype == 11) {
        damage_scale = (int16_t)g_explosionDamageScale;
        if ((int8_t)self->army_index >= 0) {
            struct Sarge *entry = ((struct ObjUntyped *)((int32_t)self->hit_points))->Army_GetSarge();
            if (entry != NULL) {
                effect_source_id = entry->object_id;
                ((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->MapObject_NotifyRemoval();
                Explosion_StartAtShortPoint(((uint32_t)map_object & 0xffff0000U) | self->effect_x,
                           (uint32_t)self->effect_y, 0x8b, 0, 0x45,
                           (enable_area_damage != 0) ? (uint32_t)damage_scale : 0, 0, 0, effect_source_id, 0x3eb);
                ((struct SightedObject *)((struct SightedObject *)self))->Event_DispatchObjectRemoval();
                return 0;
            }
        }
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->MapObject_NotifyRemoval();
        effect_source_id = source_id;
    } else {
        MapObject_UpdateDamageFrame(self, damage_amount, damage_type, impact_point, (uint32_t)enable_area_damage);
        effect_source_id = source_id;
    }

    Explosion_StartAtShortPoint(((uint32_t)map_object & 0xffff0000U) | self->effect_x,
               (uint32_t)self->effect_y, 0x8b, 0, 0x45,
               (enable_area_damage != 0) ? (uint32_t)damage_scale : 0, 0, 0, effect_source_id, 0x3eb);
    ((struct SightedObject *)((struct SightedObject *)self))->Event_DispatchObjectRemoval();
    return 0;
}

/* 0x431850 */
uint32_t AM_STDCALL Nop_Ret16(uint32_t unknown_unused_argument_1, uint32_t unknown_unused_argument_2, uint32_t unknown_unused_argument_3, uint32_t unknown_unused_argument_4)
{
    return 0x10;
}

/* 0x431860 */
uint32_t AM_FASTCALL SightedObject_ApplyDamageAndNotify(struct SightedObject *sighted_object, int32_t damage_amount)
{
    int32_t old_hit_points = (int16_t)sighted_object->hit_points;
    if (old_hit_points == 0) {
        return 0;
    }

    int32_t new_hit_points = (int32_t)((uint32_t)old_hit_points - (uint32_t)damage_amount);
    if (new_hit_points < 0) {
        new_hit_points = 0;
    }
    int32_t divisor = (int16_t)sighted_object->max_hit_points;
    sighted_object->hit_points = (uint16_t)new_hit_points;

    int32_t old_health_percent = (old_hit_points * 100) / divisor;
    int32_t new_health_percent = (int32_t)((uint32_t)new_hit_points * 100u) / divisor;

    sighted_object->damage_flags |= 0x40;

    Animator_HandleDamageThresholds((struct ScriptAnimator *)(sighted_object->state_animator), old_health_percent, new_health_percent);
    uint32_t event_result = Event_DispatchDamageChange(sighted_object, old_health_percent, new_health_percent, divisor);
    if (new_health_percent == 0) {
        event_result = ((struct SightedObject *)(sighted_object))->Event_DispatchObjectRemoval();
    }
    return event_result;
}

/* 0x4318d0 */
uint32_t AM_FASTCALL MapObject_ApplyDamageAndSetFrame(struct MapObject *map_object, int32_t damage_amount, int32_t damage_type, uint32_t *impact_point, int32_t arg3, int32_t arg4)
{
    int32_t old_hit_points;
    int32_t new_hit_points;
    int32_t index;
    int32_t random_roll;
    uint32_t impact_sequence;
    struct AiKeyEntry *cur;
    struct AiKeyEntry *prev;
    (void)arg3;
    (void)arg4;

    if (map_object->type == 0x17 && map_object->subtype == 0x18b && g_game->boot_camp_active != 0)
        damage_amount = 1;
    old_hit_points = map_object->hit_points;
    new_hit_points = old_hit_points - damage_amount;
    if (new_hit_points < 0)
        new_hit_points = 0;

    if (damage_type >= 3 && damage_type <= 4) {
        if (impact_point != NULL && (uint16_t)*impact_point != 0) {
            random_roll = (int32_t)lib_rand();
            impact_sequence = ((const uint32_t *)g_impactSequences)[random_roll % 3];
            Explosion_StartAtShortPoint((uint16_t)*impact_point, (impact_sequence & 0xffff0000u) | (*impact_point >> 16), impact_sequence,
                      0, 0x40, 0, (uint32_t)(uintptr_t)map_object, 0, 0, 0x3f2);
        } else if (damage_type == 6) {
            random_roll = (int32_t)lib_rand();
            impact_sequence = ((const uint32_t *)g_impactSequencesDamageType6)[random_roll % 3];
            Explosion_StartAtShortPoint((uint16_t)*impact_point, (impact_sequence & 0xffff0000u) | (*impact_point >> 16), impact_sequence,
                      0, 0, 0, 0, 0, 0, 0x3f0);
        }
    }

    if (new_hit_points == old_hit_points)
        return MapObject_PlayDamageSfx((int32_t)(intptr_t)map_object, damage_type, 2);

    Event_DispatchDamageChange(map_object, map_object->hit_points, new_hit_points, old_hit_points);
    index = (uint8_t)map_object->animation_frame + 1;
    cur = ObjectDefinition_FindByKey(map_object->type, map_object->subtype, index);
    prev = cur;
    while (cur != NULL && new_hit_points <= cur->hit_points) {
        prev = cur;
        cur = (struct AiKeyEntry *)(uintptr_t)((struct ObjUntyped *)(cur))->ObjectDefinition_FindNextStage();
        index++;
    }
    if (prev != cur) {
        index--;
        cur = prev;
    } else if (new_hit_points > 0) {
        index = (uint8_t)map_object->animation_frame;
    }

    map_object->hit_points = (int16_t)new_hit_points;
    map_object->pickup_flags |= 0x40;

    if (cur == NULL || new_hit_points > cur->hit_points) {
        if (new_hit_points != 0)
            return MapObject_PlayDamageSfx((int32_t)(intptr_t)map_object, damage_type, 1);
    } else if (new_hit_points != 0) {
        return MapObject_SetAnimationFrame((struct MapObject *)((int32_t)(intptr_t)map_object), (struct AiKeyEntry *)((int32_t)(intptr_t)cur), (uint32_t)index);
    }
    ((struct SightedObject *)((struct SightedObject *)map_object))->Event_DispatchObjectRemoval();
    ((struct MapObject *)(map_object))->DamageSelectorGroup();
    MapObject_PlayDamageSfx((int32_t)(intptr_t)map_object, damage_type, 0);
    return MapObject_SetAnimationFrame((struct MapObject *)((int32_t)(intptr_t)map_object), (struct AiKeyEntry *)((int32_t)(intptr_t)cur), (uint32_t)index);
}

/* 0x431aa0 */
uint32_t AM_FASTCALL MapObject_UpdateDamageFrame(struct Sarge *map_object, int32_t damage_amount, uint32_t unknown_unused_argument_3, uint32_t unknown_unused_argument_4, uint32_t unknown_unused_argument_5)
{
    (void)unknown_unused_argument_3;
    (void)unknown_unused_argument_4;
    (void)unknown_unused_argument_5;

    int32_t old_hit_points = (int16_t)map_object->hit_points;
    int32_t unclamped_hit_points = (int32_t)((uint32_t)old_hit_points - (uint32_t)damage_amount);
    int32_t new_hit_points = (unclamped_hit_points < 0) ? 0 : unclamped_hit_points;

    if (old_hit_points == new_hit_points) {
        return (uint32_t)old_hit_points;
    }

    uint32_t idx = (uint32_t)map_object->animation_frame + 1;
    struct AiKeyEntry *rec = ObjectDefinition_FindByKey(map_object->type, map_object->subtype, (int32_t)idx);
    struct AiKeyEntry *prev = rec;

    while (rec != NULL && new_hit_points <= rec->hit_points) {
        prev = rec;
        rec = (struct AiKeyEntry *)((struct ObjUntyped *)(rec))->ObjectDefinition_FindNextStage();
        idx++;
    }

    if (rec != prev) {
        rec = prev;
        idx--;
    }

    uint32_t frame_update_result = (uint32_t)rec;
    if (rec != NULL && new_hit_points <= rec->hit_points) {
        frame_update_result = MapObject_SetAnimationFrame((struct MapObject *)((int32_t)map_object), (struct AiKeyEntry *)((int32_t)rec), idx);
    } else if (new_hit_points == 0) {
        frame_update_result = MapObject_SetAnimationFrame((struct MapObject *)((int32_t)map_object), 0, idx);
    }

    uint8_t placement_flags = (uint8_t)(map_object->pickup_flags | 0x40);
    map_object->hit_points = (uint16_t)new_hit_points;
    map_object->pickup_flags = placement_flags;

    return (frame_update_result & ~0xffu) | placement_flags;
}

/* 0x431b30 */
uint32_t ObjUntyped::Grid_ProcessCellDamageEffects(void)
{
    uint32_t cell_index = (uint32_t)this;

    int16_t cell_center[2];

    uint32_t packed_cell_center;
    packed_cell_center = ((struct ObjUntyped *)(cell_index))->Grid_GetCellCenter();

    cell_center[0] = (int16_t)packed_cell_center;
    cell_center[1] = (int16_t)(packed_cell_center >> 16);

    struct Sarge * esi;
    esi = (struct Sarge *)((struct ObjUntyped *)(cell_center))->Grid_CollectPointHits();

    if (esi == NULL) {
        return 0;
    }

    do {
        uint32_t object_id;
        object_id = esi->object_id;
        uint32_t object_type;
        object_type = (object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;
        if (object_type != OBJ_TYPE_9) {
            goto	next_node;
        }

        if (esi->type != 2) {
            goto	next_node;
        }

        if (esi->hit_points == 0) {
            goto	next_node;
        }

        if (esi->fire_angle >= 3) {
            goto	next_node;
        }

        uint32_t effect_point;
        effect_point = (uint32_t)esi->travel_target_mode;
        uint32_t effect_image;
        effect_image = (uint32_t)esi->prior_action;

        uint16_t point_y;
        point_y = (uint16_t)(effect_point >> 16);
        point_y++;
        effect_point = (effect_point & 0xFFFF) | ((uint32_t)point_y << 16);

        esi->fire_angle = 3;

        struct SubStruct {
            uint32_t effect_width;
            uint32_t effect_height;
        } *sub;

        sub = (struct SubStruct *)(void *)effect_image;
        Effect_SpawnFireEmitter((void *)effect_point, g_damageEffectSourceId, sub->effect_width, sub->effect_height);

        if ((int16_t)esi->hit_points > 15) {
            esi->hit_points = 15;
        }

        g_damageEffectBudget--;
        if (g_damageEffectBudget <= 0) {
            return 1;
        }

        g_damageEffectBatchBudget--;
        if (g_damageEffectBatchBudget <= 0) {
            return 1;
        }

    next_node:
        esi = (struct Sarge *)(uintptr_t)esi->next_hit;
    } while (esi != NULL);

    return 0;
}

/* 0x431c00 */
uint32_t AM_FASTCALL Grid_SearchNearbyDamageEffects(struct Sarge *map_object, uint32_t effect_source_id)
{
    uint32_t search_result;

    search_result = g_damageEffectBudget;
    g_damageEffectSourceId = effect_source_id;
    if (search_result == 0) {
        int32_t random_roll = (int32_t)lib_rand();

        if (random_roll % 300 == 99 || g_allahMode == 2) {
            g_damageEffectBatchBudget = 0;
            search_result = 0xb4;
            g_damageEffectBudget = search_result;
        } else {
            search_result = 0;
            g_damageEffectBudget = search_result;
        }
    }
    if ((int32_t)search_result > 0) {
        if ((int32_t)g_damageEffectBatchBudget <= 0)
            g_damageEffectBatchBudget = 3;
        search_result = (uint32_t)Map_FindCellInSquareRings(0, (uint32_t)map_object->cell,
                                  10, &ObjUntyped::Grid_ProcessCellDamageEffects);
    }
    return search_result;
}

/* 0x431c80 */
uint32_t AM_FASTCALL MapObject_DispatchAdjustedDamage(int32_t map_object, void *raw_damage, int32_t damage_type, uint32_t impact_point, int32_t send_damage_message, int32_t source_id)
{
    struct MapObject *rec;
    struct MapObject *peer;
    MapObjectDamageHandler damage_handler;
    int32_t damage_amount;
    int32_t adjusted_damage;
    int32_t has_no_health;
    int32_t random_roll;
    int16_t object_type;
    union {
        uint32_t packed_effect_point;
        int16_t effect_coordinates[2];
    } pt;
    uint32_t damage_result;

    rec = (struct MapObject *)(intptr_t)map_object;
    damage_amount = (int32_t)(intptr_t)raw_damage;
    has_no_health = rec->hit_points == 0;
    damage_handler = g_mapObjectDamageHandlers[rec->type];

    adjusted_damage = damage_amount;
    if ((int8_t)rec->damage_reduction < 0) {
        if (damage_type != 7) {
            damage_result = (uint32_t)(int32_t)(int8_t)rec->damage_reduction;
            adjusted_damage += (int8_t)rec->damage_reduction;
        } else {
            damage_result = ((uint32_t)(int32_t)rec->type & 0xffffff00u) | rec->damage_reduction;
        }
    } else {
        damage_result = (uint32_t)(int32_t)(int8_t)rec->damage_reduction;
        adjusted_damage -= (int8_t)rec->damage_reduction;
    }
    if (adjusted_damage <= 0)
        return damage_result;

    if (has_no_health)
        return damage_handler(rec, adjusted_damage, damage_type, &impact_point, send_damage_message, source_id);

    if (rec->object != 0) {
        damage_result = SightedObject_ApplyDamageAndNotify((struct SightedObject *)rec, adjusted_damage);
    } else {
        damage_result = damage_handler(rec, adjusted_damage, damage_type, &impact_point, send_damage_message, source_id);
        if (damage_type != 8 && send_damage_message != 0) {
            peer = rec->next_peer;
            if (peer != NULL && peer != rec) {
                do {
                    damage_result = MapObject_DispatchAdjustedDamage((int32_t)(intptr_t)peer, (void *)(intptr_t)damage_amount, 8, g_emptyPosition,
                                    send_damage_message, 0);
                    peer = peer->next_peer;
                } while (peer != rec);
            }
        }
    }

    object_type = rec->type;
    if (object_type == 9) {
        if (rec->subtype == 10) {
            damage_result = (uint32_t)(uintptr_t)g_game;
            if (g_game->network_role == 0 && rec->hit_points == 0) {
                random_roll = (int32_t)lib_rand();
                damage_result = (uint32_t)(random_roll / 20);
                if (random_roll % 20 == 13) {
                    pt.packed_effect_point = rec->placed_position;
                    pt.effect_coordinates[1] = (int16_t)(pt.effect_coordinates[1] - 4);
                    damage_result = Effect_SpawnFireEmitter(pt.effect_coordinates, (uint32_t)source_id, rec->image->width,
                                    rec->image->height);
                }
            }
        }
    } else if (object_type == 2 && damage_type == 7 && source_id != 0 && rec->hit_points > 0) {
        damage_result = (damage_result & 0xffffff00u) | rec->hit_count;
        if (rec->hit_count <= 3) {
            rec->hit_count++;
            damage_result = (damage_result & 0xffffff00u) | rec->hit_count;
        }
        if (rec->hit_count == 3) {
            pt.packed_effect_point = rec->placed_position;
            pt.effect_coordinates[1] = (int16_t)(pt.effect_coordinates[1] + 1);
            damage_result = Effect_SpawnFireEmitter(pt.effect_coordinates, (uint32_t)source_id, rec->image->width,
                            rec->image->height);
        }
        damage_result = (damage_result & 0xffffff00u) | rec->hit_count;
        if (rec->hit_count != 5 && rec->hit_points < 7) {
            damage_result = (uint32_t)g_game->network_role;
            if (damage_result == 0) {
                damage_result = (uint32_t)EffectPool_CountFireEmitters();
                if ((int32_t)damage_result < 25) {
                    damage_result = Grid_SearchNearbyDamageEffects((struct Sarge *)rec, (uint32_t)source_id);
                    rec->hit_count = 5;
                }
            }
        }
    }

    if (send_damage_message != 0)
        damage_result = Net_QueueMapObjectDamage(rec, (uint32_t)damage_amount, (uint32_t)damage_type, impact_point, source_id);
    return damage_result;
}

/* 0x431e70 */
uint32_t AM_FASTCALL ThresholdObject_ApplyDamage(struct ThresholdObject *threshold_object, int32_t damage_amount, int32_t damage_type, uint32_t *impact_point, uint32_t source_id)
{
    int32_t old_hit_points = threshold_object->hit_points;
    int32_t adjusted_damage;
    int16_t new_hit_points;

    if (old_hit_points <= 0) {
        return 0;
    }
    adjusted_damage = damage_amount - threshold_object->damage_threshold;
    if (adjusted_damage <= 0) {
        return 0;
    }
    if (adjusted_damage >= old_hit_points) {
        adjusted_damage = old_hit_points;
    }
    new_hit_points = (int16_t)(old_hit_points - adjusted_damage);
    threshold_object->hit_points = new_hit_points;
    if (new_hit_points <= 0) {
        if (((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1((int32_t)source_id) - 1))->Army_IsLocallyControlled() != 0) {
            Net_QueueDamageMessage(threshold_object, threshold_object->max_hit_points + threshold_object->damage_threshold, (uint32_t)damage_type, impact_point);
        }
        Explosion_StartAtShortPoint(threshold_object->position_x, threshold_object->position_y, 0x88, (uint32_t)g_impactAreaBounds, 0x45, 0, 0, 0, 0, 0x3f2);
        return ((struct Sarge *)((int32_t)threshold_object))->Object_RefreshGridFootprint();
    }
    if (damage_type == 4 || damage_type == 6) {
        Effect_SpawnRandomDebris((uint32_t)impact_point, threshold_object->hit_effect_argument, 0);
    }
    if (((struct ObjUntyped *)((int32_t)OBJID_ARMY_PLUS1((int32_t)source_id) - 1))->Army_IsLocallyControlled() != 0) {
        return Net_QueueDamageMessage(threshold_object, (uint32_t)damage_amount, (uint32_t)damage_type, impact_point);
    }
    return 0;
}

/* 0x431f60 */
uint32_t AM_FASTCALL Object_DispatchDamageByType(struct ObjectHeader *object_head, int32_t damage_amount, int32_t damage_type, uint32_t *impact_point, uint32_t source_id)
{
    uint32_t dispatch_index = OBJID_TYPE(object_head->object_id) - 3;
    switch (dispatch_index + 3) {
    case 3:
        return (uint32_t)Vehicle_ApplyDamage(object_head, damage_amount, damage_type, (uint32_t)impact_point, (int32_t)source_id);
    case 4:
        return 1;
    case 5:
        Trooper_HandleDamage((struct Trooper *)object_head, damage_amount, damage_type, impact_point, source_id);
        return 0;
    case 6:
        return DamageableObject_ApplyDamage((struct DamageableObject *)(object_head), damage_amount, (uint32_t)damage_type, (const short *)((int32_t)impact_point), source_id);
    case 7: case 8: case 9:
        return MapObject_DispatchAdjustedDamage((int32_t)object_head, (void *)damage_amount, damage_type, *impact_point, 1, (int32_t)source_id);
    case 10:
        return ThresholdObject_ApplyDamage((struct ThresholdObject *)((int32_t)object_head), damage_amount, damage_type, (unsigned int *)((uint32_t)impact_point), source_id);
    default:
        return dispatch_index;
    }
}

/* 0x432010 */
uint32_t AM_FASTCALL LinkedRing_CheckFlags70(int32_t ring_head, uint32_t unknown_unused_argument)
{

    struct NetConnection *obj = (struct NetConnection *)ring_head;
    uint32_t next_ptr = (uint32_t)obj->next_link;

    if (next_ptr != 0) {
        struct NetConnection *current = obj;
        uint8_t flags = *(uint8_t *)&current->link_flags;

        if ((flags | 4) != 0) {
            while (1) {
                current = (struct NetConnection *)next_ptr;
                if (current == obj) {
                    break;
                }
                flags = *(uint8_t *)&current->link_flags;
                if ((flags | 4) == 0) {
                    return 0;
                }
                next_ptr = (uint32_t)current->next_link;
            }
        } else {
            return 0;
        }
    }

    uint8_t head_flags = *(uint8_t *)&obj->link_flags;
    uint32_t ring_test_result = -(0 < (head_flags | 4)) + 1;
    return ring_test_result;
}

/* 0x432050 */
int32_t AM_FASTCALL Damage_DoubleWithinDirectionBounds(int32_t damage_amount, int32_t impact_direction, struct Sprite *grid_object)
{

    int32_t object_type_index = (int32_t)((grid_object->flags >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK_U) - 1;
    if (object_type_index < 6)
    {
        int32_t object_direction = (int16_t)grid_object->draw_or_sound_word;
        int32_t wrap_sign;
        int32_t lower_direction;
        int32_t upper_direction;

        wrap_sign = (object_direction + 0xc0) < 0 ? -1 : 0;
        upper_direction = (int32_t)(((uint32_t)(wrap_sign == 0 ? object_direction + 0xc0 : -(object_direction + 0xc0))) & 0xffU);
        upper_direction = wrap_sign == 0 ? upper_direction : -upper_direction;

        wrap_sign = (object_direction + 0x40) < 0 ? -1 : 0;
        lower_direction = (int32_t)(((uint32_t)(wrap_sign == 0 ? object_direction + 0x40 : -(object_direction + 0x40))) & 0xffU);
        lower_direction = wrap_sign == 0 ? lower_direction : -lower_direction;

        if (impact_direction > lower_direction && impact_direction < upper_direction)
            damage_amount += damage_amount;
    }
    return damage_amount;
}

/* 0x4320b0 */
uint32_t AM_FASTCALL Event_DispatchDamageChange(void *event_object, int32_t old_health, int32_t new_health, int32_t event_threshold)
{
    uint32_t event_id = *(uint32_t *)((uint8_t *)event_object + 0x58);
    if (event_id != 0 && new_health != old_health && old_health == event_threshold) {
        uint32_t object_id = *(uint32_t *)event_object;
        return Event_Post(4, event_id, object_id, 0, 0);
    }
    return event_id;
}

/* 0x4320e0 */
uint32_t SightedObject::Event_DispatchObjectRemoval(void)
{
    struct SightedObject * sighted_object = this;
    return Event_Post(3, sighted_object->event_id, sighted_object->header.object_id, 0, 0);
}

/* 0x432100 */
void MapObject::DamageSelectorGroup(void)
{
    struct MapObject * map_object = this;
    uint8_t selector;
    int32_t group, i;
    int16_t group_count;
    struct MapObject *entry;
    uint32_t impact_point;

    selector = map_object->peer_selector;
    if ((selector & 0x80) == 0)
        return;
    selector &= 0x7f;

    group = map_object->type;
    group_count = g_objectGroupCounts[group];
    if (group_count == 0)
        return;
    entry = g_objectGroups[group];
    if (group_count < 0)
        return;

    i = 0;
    do {
        if ((entry->peer_selector & 0x7f) == selector && entry->hit_points > 0) {
            impact_point = (uint16_t)entry->x |
                    ((uint32_t)(uint16_t)entry->y << 16);
            MapObject_DispatchAdjustedDamage((intptr_t)entry, (void *)5000, 8, impact_point, 0, 0);
        }
        ++entry;
        ++i;
    } while (i < g_objectGroupCounts[group]);
}

/* 0x432180 */
uint32_t AM_FASTCALL MapObject_PlayDamageSfx(int32_t map_object, int32_t damage_type, int32_t damage_event)
{
    struct MapObject *r = (struct MapObject *)map_object;
    const struct ObjectDamageSounds *damage_sounds = (const struct ObjectDamageSounds *)g_objectDamageSounds;
    uint8_t selector = r->peer_selector;
    int32_t sound_id;

    if (selector != 0 && (selector & 0x80) == 0)
        return selector;
    if (r->carry_flags & 0x80)
        return selector;

    switch (damage_event) {
    case 0:
        sound_id = damage_sounds[r->type].sound_id_event_0;
        if (sound_id == 0)
            return (uint32_t)(int32_t)r->type;
        return Audio_PlaySfxAtObject(sound_id, map_object);
    case 1:
        if (damage_type != 6)
            return 0;
        sound_id = damage_sounds[r->type].sound_id_event_1;
        if (sound_id == 0)
            return (uint32_t)(r->type * 3);
        return Audio_PlaySfxAtObject(sound_id, map_object);
    case 2:
        if (damage_type != 6 || r->type != 0)
            return 0;
        return Audio_PlaySfxAtObject(0x3ee, map_object);
    default:
        return (uint32_t)damage_event - 2;
    }
}
