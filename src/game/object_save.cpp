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

/* 0x46b5c0 */
uint32_t ObjUntyped::Object_WriteSaveChunks(void)
{
    uint32_t save_stream = (uint32_t)this;
    int32_t object_count = g_mapObjectCountRaw;
    if (object_count <= 0) {
        return 0;
    }
    uint32_t object_chunk_tag = 0x534a424f;
    int32_t object_record_size = 0x1c;

    for (int32_t i = 0; i < object_count; i++) {
        struct MapObject *rec = &g_mapObjects[i];
        if (rec->pickup_flags & 0x40) {
            struct SavedObjectRecord out;
            int32_t health = (int32_t)rec->hit_points;
            out.object_id = rec->object_id;
            out.hit_points = (uint16_t)health;
            out.unknown_0x006 = (uint16_t)(health >> 16);
            out.animation_state = (uint32_t)(uint8_t)rec->animation_frame;
            out.object_flags = rec->pickup_flags;
            out.relink_flags = rec->carry_flags;
            out.packed_position = rec->packed_position;
            out.placed_position = rec->placed_position;
            out.saved_object_byte = (uint8_t)rec->army_index;
            out.ammo_count = (rec->weapon != NULL) ? (uint16_t)rec->weapon->use_count : 0;
            lib_fwrite((unsigned int)(&object_chunk_tag), 4, 1, save_stream);
            lib_fwrite((unsigned int)(&object_record_size), 4, 1, save_stream);
            lib_fwrite((unsigned int)(&out), 0x1c, 1, save_stream);
        }
    }

    return 0;
}

/* 0x46b6c0 */
uint32_t ObjUntyped::Object_LoadSaveChunks(void)
{
    int32_t save_stream = (int32_t)this;
    struct FileStream *file = (struct FileStream *)(uintptr_t)(uint32_t)save_stream;
    struct SavedObjectRecord record;
    uint32_t object_record_size;
    uint32_t chunk_read_status = (uint32_t)File_FindChunk((struct FileStream *)((int32_t)(uintptr_t)file), 0x534a424f);

    if (chunk_read_status != 0U) {
        uint32_t scan_stopped = 0U;

        while (((uint8_t)file->stream_flags & 0x10U) == 0U) {
            chunk_read_status = File_ReadExact((uint32_t)(uintptr_t)&object_record_size, 1U, 4U,
                                      (uint32_t)(uintptr_t)file,
                                      (uint32_t)(uintptr_t)g_objectSource, 0xa9U);
            if (object_record_size == 0U) {
                scan_stopped = 1U;
            } else {
                chunk_read_status = File_ReadExact((uint32_t)(uintptr_t)&record, 1U, object_record_size,
                                          (uint32_t)(uintptr_t)file,
                                          (uint32_t)(uintptr_t)g_objectSource, 0xadU);
                ((struct SavedObjectRecord *)(&record))->Object_ApplySaveRecord();
                chunk_read_status = (uint32_t)File_FindChunk((struct FileStream *)((int32_t)(uintptr_t)file), 0x534a424f);
                if (chunk_read_status == 0U)
                    scan_stopped = 1U;
            }
            if (scan_stopped != 0U)
                break;
        }
    }
    return chunk_read_status;
}

/* 0x46b750 */
uint32_t SavedObjectRecord::Object_ApplySaveRecord(void)
{
    struct SavedObjectRecord * save_record = this;
    struct Sarge *army;
    struct Trooper *obj;
    struct AiKeyEntry *rec;
    uint32_t army_address;

    army = ((struct ObjUntyped *)(0))->Army_GetSarge();
    army_address = (uint32_t)(uintptr_t)army;
    obj = (struct Trooper *)((struct ObjUntyped *)((int32_t)save_record->object_id))->ObjectId_Find();
    if (obj == NULL) {
        return army_address;
    }
    obj->unused_070 = save_record->object_flags;
    obj->record_flags = save_record->relink_flags;
    rec = ObjectDefinition_FindByKey(obj->type, obj->record_subtype,
                    (int32_t)save_record->animation_state);
    MapObject_SetAnimationFrame((struct MapObject *)((int32_t)(uintptr_t)obj), (struct AiKeyEntry *)((uint32_t)(uintptr_t)rec), save_record->animation_state);
    if (obj->weapon != NULL) {
        obj->weapon->use_count = (int16_t)save_record->ammo_count;
    }
    obj->hit_points = (int16_t)save_record->hit_points;
    obj->packed_position = save_record->packed_position;
    obj->record_parameter = (int32_t)save_record->placed_position;
    obj->unused_074 = save_record->saved_object_byte;
    Object_SetPositionAndCell((struct ObjectHeader *)obj, (short *)(&obj->packed_position));
    ((struct ObjectHeader *)((struct ObjectHeader *)obj))->Object_SavePositionAndCell();
    if ((save_record->object_flags & 0x20U) == 0U) {
        Sprite_ActivateChain((struct Sprite *)&obj->combat_phase, 0);
        Sprite_ForceRelinkCells((void *)&obj->combat_phase, 1);
        return army_address;
    }
    if ((save_record->object_flags & 4U) != 0U || (save_record->relink_flags & 0x40U) == 0U) {
        Sprite_DeactivateChain((struct Sprite *)&obj->combat_phase, 0);
        Sprite_ForceRelinkCells((void *)&obj->combat_phase, 1);
        return army_address;
    }
    if (Trooper_CheckTargetWithDelay((struct Trooper *)((int32_t)(uintptr_t)obj), (struct Sarge *)((int32_t)army_address)) == 0U) {
        return army_address;
    }
    Sarge_PickUpItemAndNotify(army, (struct MapObject *)obj, 1);
    return army_address;
}
