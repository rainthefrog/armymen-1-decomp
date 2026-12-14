#include <windows.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "obj431e70.h"

/* 0x46c2d0 */
uint32_t MaskedObjects_AppendRecord(void)
{
  uint32_t record_capacity = g_maskedObjectCapacity;
  uint32_t record_count = g_maskedObjectCount;

  if ((int32_t)record_count >= (int32_t)record_capacity) {
    uint32_t grown_capacity = record_capacity + 10;
    uint32_t *grown_table = (uint32_t *)(uintptr_t)lib_malloc(grown_capacity * sizeof(*grown_table));
    uint32_t *previous_table = (uint32_t *)(uintptr_t)g_maskedObjects;
    memset(grown_table, 0, grown_capacity * sizeof(*grown_table));
    if (previous_table != NULL)
      memcpy(grown_table, previous_table, record_count * sizeof(*grown_table));
    lib_free(previous_table);
    g_maskedObjects = (uint32_t)(uintptr_t)grown_table;
    g_maskedObjectCapacity = grown_capacity;
  }

  uint32_t *record_table = (uint32_t *)(uintptr_t)g_maskedObjects;
  void *new_record = (void *)(uintptr_t)lib_malloc(0xf4);
  record_table[record_count] = (uint32_t)(uintptr_t)new_record;
  memset(new_record, 0, 0xf4);
  g_maskedObjectCount = record_count + 1;
  return record_table[record_count];
}

/* 0x46c390 */
struct DamageableObject * ObjUntyped::MaskedObjects_FindById(void)
{
    int32_t id = (int32_t)this;

    int32_t record_count = (int32_t)g_maskedObjectCount;
    if (record_count <= 0) {
        return 0;
    }

    struct DamageableObject **entries =
        (struct DamageableObject **)(uintptr_t)g_maskedObjects;
    for (int32_t i = 0; i < record_count; i++) {
        if (entries[i]->object_id == (uint32_t)id) {
            return entries[i];
        }
    }

    return 0;
}

/* 0x46c3d0 */
uint32_t ObjUntyped::MaskedObjects_AppendFromVehicle(void)
{
    void * vehicle = (void *)this;
    struct Vehicle *obj = (struct Vehicle *)vehicle;
    struct MaskedMapObject *entry = (struct MaskedMapObject *)(uintptr_t)MaskedObjects_AppendRecord();
    struct MapObject *rec = &entry->object_record;
    struct Sprite *part = (struct Sprite *)&rec->embedded_sprite;
    int16_t *position_words = &rec->position_x;
    int32_t army;
    uint32_t object_index;

    rec->type = 100;
    rec->subtype = (int16_t)(OBJID_SUBTYPE((int32_t)obj->object_id) - 1);
    army = (int8_t)(OBJID_ARMY_PLUS1((int32_t)obj->object_id) - 1);
    rec->army_list_class = 9;
    rec->army_index = (int8_t)army;
    rec->pickup_flags |= 2;
    rec->angle = obj->sprites->direction_index;
    rec->image = obj->sprites->current_image;
    rec->placed_position = obj->sprites->packed_point;
    {
        uint32_t value = obj->sprites->draw_or_sound_word;
        rec->layer = 0;
        rec->sprite_word = value;
    }
    rec->record_key = 0xa28;
    {
        int16_t quarter_health = (int16_t)((int16_t)obj->max_hit_points >> 2);
        rec->relative_height = 4;
        rec->hit_points = quarter_health;
        rec->max_hit_points = quarter_health;
    }
    rec->cell_trace_value = 3;
    *(volatile uint8_t *)&rec->cell_increment = 0x10;

    object_index = (&g_maskedObjectArmyCounts)[army];
    (&g_maskedObjectArmyCounts)[army] = object_index + 1;

    Object_SetPackedId(rec, (uint32_t)army, (uint8_t)rec->army_list_class,
                   (uint32_t)(int32_t)rec->type, object_index);
    Object_SetPositionAndCell((struct ObjectHeader *)rec, position_words);
    ((struct ObjectHeader *)((struct ObjectHeader *)rec))->Object_SavePositionAndCell();

    {
        const uint32_t *source_mask = (const uint32_t *)&obj->footprint_mask;
        uint32_t *record_mask = (uint32_t *)&entry->footprint_mask;
        volatile size_t mask_word_count = sizeof(entry->footprint_mask) / sizeof(uint32_t);
        for (size_t i = 0; i < mask_word_count; i++)
            record_mask[i] = source_mask[i];
    }

    rec->embedded_sprite = 0x80000001u;
    Sprite_SetLookupId(part, (int32_t)(uintptr_t)rec);

    Sprite_AllocateCellLinks(rec->image->width, rec->image->height, part,
                 rec->layer);

    return Effect_SpawnSmokeEmitter(position_words, rec->object_id);
}

/* 0x46c500 */
uint32_t Sarge::Object_RefreshGridFootprint(void)
{
    struct Sarge * army_object = this;

    if (army_object != NULL) {
        Effect_SpawnWreck((int32_t)army_object->subtype, &army_object->travel_target_mode,
                  (uint32_t)army_object->previous_movement_flags, (int32_t)army_object->direction);

        army_object->placement_word = (int32_t)((uint32_t)army_object->placement_word & 0xfffffffeu);

        Sprite_ForceRelinkCells(&army_object->placement_word, 1);

        ((struct ObjUntyped *)((const struct FootprintMask *)&army_object->footprint_mask))->Map_DecrementFootprintOccupancy();
    }
    return 0;
}

/* 0x46c550 */
uint32_t MaskedObjects_PruneUnmarked(void)
{
    uint32_t record_count;
    uint32_t record_index;
    uint32_t tail_adjustment;
    struct MapObject **records;

    record_count = g_maskedObjectCount;
    record_index = 0;
    if ((int32_t)record_count <= 0) {
        return 0;
    }

    tail_adjustment = 0x3fffffffU;
    records = (struct MapObject **)(uintptr_t)g_maskedObjects;
    while (record_index < record_count) {
        struct MapObject *record = records[record_index];
        struct Sprite *obj = (struct Sprite *)&record->embedded_sprite;

        if ((*(uint8_t *)&obj->flags & 1U) != 0U) {
            record_index += 1U;
            tail_adjustment += 0x3fffffffU;
        } else {
            ((struct Sprite *)(obj))->FreeCellLinks();
            lib_free(record);
            if ((int32_t)record_index < (int32_t)(record_count - 1U)) {
                lib_memmove(&records[record_index], &records[record_index + 1U],
                            (record_count + tail_adjustment) << 2);
            }
            record_count -= 1U;
            g_maskedObjectCount = record_count;
        }
    }

    return 0;
}

/* 0x46c5e0 */
uint32_t MaskedObjects_FreeAll(void)
{
    uint32_t record_index;
    uint32_t *record_table;

    record_index = g_maskedObjectCount - 1;
    record_table = (uint32_t *)(uintptr_t)g_maskedObjects;
    while ((int32_t)record_index >= 0) {
        uint32_t object_record = record_table[record_index];
        ((struct ObjUntyped *)(object_record + 0x7c))->Sprite_ReleaseChainHead();
        lib_free((void *)(uintptr_t)object_record);
        record_index -= 1;
    }
    lib_free((void *)(uintptr_t)g_maskedObjects);
    g_maskedObjectArmyCounts = 0;
    g_maskedObjectCount = 0;
    g_unknownMaskedObjectWord1 = 0;
    g_maskedObjectCapacity = 0;
    g_unknownMaskedObjectWord2 = 0;
    g_maskedObjects = 0;
    g_unknownMaskedObjectWord3 = 0;
    return 0;
}

/* 0x46c660 */
uint32_t ObjectMessage::Net_ApplyDamageMessage(void)
{
    struct ObjectMessage * damage_message = this;
    struct DamageableObject *obj;
    uint32_t target_object;

    target_object = (uint32_t)((struct ObjUntyped *)(damage_message->object_id))->MaskedObjects_FindById();
    if (target_object != 0 && damage_message->message_code == 6) {
        obj = (struct DamageableObject *)target_object;
        return Object_DispatchDamageByType(
            (struct ObjectHeader *)obj,
            damage_message->payload.obj_c6.damage,
            damage_message->payload.obj_c6.damage_type,
            &damage_message->payload.obj_c6.position,
            0);
    }
    return target_object;
}

struct MessageType6 {
    struct Message425330 hdr;
    uint32_t packed_position;
    uint16_t damage;
    uint8_t damage_type;
    uint8_t unknown_0x00f[5];
};
AM_FIELD_AT(struct MessageType6, packed_position, 0x8);
AM_FIELD_AT(struct MessageType6, damage, 0xc);
AM_FIELD_AT(struct MessageType6, damage_type, 0xe);
AM_STATIC_ASSERT(sizeof(struct MessageType6) == 0x14, "type 6 message size");

/* 0x46c690 */
uint32_t AM_FASTCALL Net_QueueDamageMessage(void *damaged_object, uint32_t damage, uint32_t damage_type, void *position_ptr)
{
    const struct ThresholdObject *object_record = (const struct ThresholdObject *)(damaged_object);
    const uint32_t *packed_position = (const unsigned int *)(position_ptr);
    struct MessageType6 msg;
    msg.hdr.object_id = object_record->object_id;
    msg.damage = (uint16_t)damage;
    msg.damage_type = (uint8_t)damage_type;
    msg.hdr.length = sizeof(msg);
    msg.hdr.message_code = 6;
    msg.packed_position = *packed_position;
    ((struct Message425330 *)(&msg.hdr))->Net_AppendBatchMessage();
    return 0;
}
