#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/137_object.h"

/* 0x46b5c0 */
uint32_t ObjUntyped::Save_WriteFlaggedObjectRecords(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x46b5c0);
    int32_t count = g_4e30e8;
    if (count <= 0) {
        return 0;
    }
    struct MapObject *recs = g_4e30ec_recs;
    int32_t rec_count = g_4e30e8_count;
    int32_t i = 0;
    int32_t rec_offset = 0;

    uint32_t header = 0x534a424f;
    int32_t record_size = 0x1c;

    for (i = 0; i < count; i++) {
        struct MapObject *rec = (struct MapObject *)((char *)recs + rec_offset);
        if (rec->field_0x070 & 0x40) {
            lib_fwrite((unsigned int)(&header), 4, 1, arg_1);
            lib_fwrite((unsigned int)(&record_size), 4, 1, arg_1);
            lib_fwrite((unsigned int)(rec), 0x1c, 1, arg_1);
        }
        rec_offset += 0xd0;
    }

    return 0;
}

/* 0x46b6c0 */
uint32_t ObjUntyped::Object_LoadAsf(void)
{
    int32_t self_ = (int32_t)this;
    AM_TRACE(0x46b6c0);
    struct CrtFile *file = (struct CrtFile *)(uintptr_t)(uint32_t)self_;
    struct AsfObjectRecord record;
    uint32_t record_size;
    uint32_t result = (uint32_t)File_FindChunk((struct CrtFile *)((int32_t)(uintptr_t)file), 0x534a424f);

    if (result != 0U) {
        uint32_t failed = 0U;

        while (((uint8_t)file->_flag & 0x10U) == 0U) {
            result = File_ReadChecked((uint32_t)(uintptr_t)&record_size, 1U, 4U,
                                      (uint32_t)(uintptr_t)file,
                                      (uint32_t)(uintptr_t)s_4d3b94, 0xa9U);
            if (record_size == 0U) {
                failed = 1U;
            } else {
                result = File_ReadChecked((uint32_t)(uintptr_t)&record, 1U, record_size,
                                          (uint32_t)(uintptr_t)file,
                                          (uint32_t)(uintptr_t)s_4d3b94, 0xadU);
                ((struct AsfObjectRecord *)(&record))->ObjAsf_ApplyRecordToObject();
                result = (uint32_t)File_FindChunk((struct CrtFile *)((int32_t)(uintptr_t)file), 0x534a424f);
                if (result == 0U)
                    failed = 1U;
            }
            if (failed != 0U)
                break;
        }
    }
    return result;
}

/* 0x46b750 */
uint32_t AsfObjectRecord::ObjAsf_ApplyRecordToObject(void)
{
    struct AsfObjectRecord * self = this;
    struct Obj4490d0 *army;
    struct Trooper *obj;
    struct AiKeyEntry *rec;
    uint32_t image_owner;

    AM_TRACE(0x46b750);
    army = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    image_owner = (uint32_t)(uintptr_t)army;
    obj = (struct Trooper *)((struct ObjUntyped *)((int32_t)self->id))->ObjId_Lookup();
    if (obj == NULL) {
        return image_owner;
    }
    obj->field_0x070_b0 = self->flags_0x20_0x4;
    obj->field_0x071 = self->flags_0x40;
    rec = Tables4ff2c4_4feaf8_FindRecordByKey(obj->field_0x068_low, obj->field_0x06a,
                    (int32_t)self->field_0x008);
    Rec4e30ec_SetField76_4315f0((struct MapObject *)((int32_t)(uintptr_t)obj), (struct AiKeyEntry *)((uint32_t)(uintptr_t)rec), self->field_0x008);
    if (obj->weapon != NULL) {
        obj->weapon->count = (int16_t)self->weapon_count;
    }
    obj->hit_points = (int16_t)self->field_0x004;
    obj->field_0x004_packed = self->pos;
    obj->field_0x08c = (int32_t)self->field_0x010;
    obj->field_0x074_b0 = self->field_0x018;
    ObjHead_449bf0((struct ObjHead *)obj, (short *)(&obj->field_0x004_packed));
    ((struct ObjHead *)((struct ObjHead *)obj))->ObjHead_449c80();
    if ((self->flags_0x20_0x4 & 0x20U) == 0U) {
        ObjE4_SetFlag1Chain_414770((struct ObjE4 *)&obj->field_0x07c, 0);
        ObjE4_ForceRelinkGridCells_42d4e0((void *)&obj->field_0x07c, 1);
        return image_owner;
    }
    if ((self->flags_0x20_0x4 & 4U) != 0U || (self->flags_0x40 & 0x40U) == 0U) {
        ObjE4_ClearBit0Chain_4147c0((struct ObjE4 *)&obj->field_0x07c, 0);
        ObjE4_ForceRelinkGridCells_42d4e0((void *)&obj->field_0x07c, 1);
        return image_owner;
    }
    if (Obj_RateLimitedTargetCheck_439700((struct Trooper *)((int32_t)(uintptr_t)obj), (struct Obj4490d0 *)((int32_t)image_owner)) == 0U) {
        return image_owner;
    }
    Obj4490d0_ApplyRecordAndSend_4495c0(army, (struct MapObject *)obj, 1);
    return image_owner;
}
