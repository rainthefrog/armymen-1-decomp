#include <windows.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "obj431e70.h"

#include "hybrid/141_net_6.h"

/* 0x46c2d0 */
uint32_t Records6a99c0_AppendZeroed(void)
{
  AM_TRACE(0x46c2d0);
  uint32_t capacity = g_6a99bc;
  uint32_t count = g_6a99b8;

  if ((int32_t)count >= (int32_t)capacity) {
    uint32_t new_capacity = capacity + 10;
    uint32_t *new_table = (uint32_t *)(uintptr_t)lib_malloc(new_capacity * sizeof(*new_table));
    uint32_t *old_table = (uint32_t *)(uintptr_t)g_recordPtrArray;
    memset(new_table, 0, new_capacity * sizeof(*new_table));
    if (old_table != NULL)
      memcpy(new_table, old_table, count * sizeof(*new_table));
    lib_free(old_table);
    g_recordPtrArray = (uint32_t)(uintptr_t)new_table;
    g_6a99bc = new_capacity;
  }

  uint32_t *table = (uint32_t *)(uintptr_t)g_recordPtrArray;
  void *record = (void *)(uintptr_t)lib_malloc(0xf4);
  table[count] = (uint32_t)(uintptr_t)record;
  memset(record, 0, 0xf4);
  g_6a99b8 = count + 1;
  return table[count];
}

/* 0x46c390 */
struct Obj46c390 * ObjUntyped::Table6a99c0_FindByLeadingDword(void)
{
    int32_t id = (int32_t)this;
    AM_TRACE(0x46c390);

    int32_t count = (int32_t)g_6a99b8;
    if (count <= 0) {
        return 0;
    }

    struct Obj46c390 **entries =
        (struct Obj46c390 **)(uintptr_t)g_recordPtrArray;
    for (int32_t i = 0; i < count; i++) {
        if (entries[i]->object_id == (uint32_t)id) {
            return entries[i];
        }
    }

    return 0;
}

/* 0x46c3d0 */
uint32_t ObjUntyped::Records6a99c0_AppendAndInitFromObj_46c3d0(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x46c3d0);
    struct Vehicle *obj = (struct Vehicle *)arg_1;
    struct MapObjectWithMask *entry = (struct MapObjectWithMask *)(uintptr_t)Records6a99c0_AppendZeroed();
    struct MapObject *rec = &entry->object_record;
    struct ObjE4 *part = (struct ObjE4 *)&rec->embedded_sprite;
    int16_t *point = &rec->field_0x08c;
    int32_t army;
    uint32_t index;

    rec->field_0x068 = 100;
    rec->field_0x06a = (int16_t)((((int32_t)obj->packed_type_flags >> 16) & 0x3f) - 1);
    army = (int8_t)((((int32_t)obj->packed_type_flags >> 26) & 7) - 1);
    rec->army_list_class = 9;
    rec->field_0x074 = (int8_t)army;
    rec->field_0x070 |= 2;
    rec->angle = obj->sprite->dir_index;
    rec->sprite_image = obj->sprite->current_image;
    rec->placed_position = obj->sprite->packed_point;
    {
        uint32_t value = obj->sprite->field_0x008;
        rec->object_layer = 0;
        rec->field_0x084 = value;
    }
    rec->field_0x0b8 = 0xa28;
    {
        int16_t quarter = (int16_t)((int16_t)obj->max_health >> 2);
        rec->field_0x073 = 4;
        rec->field_0x01c = quarter;
        rec->max_health = quarter;
    }
    rec->cell_value_4e3564 = 3;
    *(volatile uint8_t *)&rec->field_0x06f = 0x10;

    index = (&g_6a99c8)[army];
    (&g_6a99c8)[army] = index + 1;

    ObjHead_449bd0(rec, (uint32_t)army, (uint8_t)rec->army_list_class,
                   (uint32_t)(int32_t)rec->field_0x068, index);
    ObjHead_449bf0((struct ObjHead *)rec, point);
    ((struct ObjHead *)((struct ObjHead *)rec))->ObjHead_449c80();

    {
        const uint32_t *src = (const uint32_t *)&obj->footprint_mask;
        uint32_t *dst = (uint32_t *)&entry->field_0x0d0;
        volatile size_t count = sizeof(entry->field_0x0d0) / sizeof(uint32_t);
        for (size_t i = 0; i < count; i++)
            dst[i] = src[i];
    }

    rec->embedded_sprite = 0x80000001u;
    ObjE4_SetField0C_414810(part, (int32_t)(uintptr_t)rec);

    CreateObject(rec->sprite_image->image_width, rec->sprite_image->image_height, part,
                 rec->object_layer);

    return RecArray699248_AddType5Rec(point, rec->object_id);
}

/* 0x46c500 */
uint32_t Obj4490d0::Obj_ClearFlag0Field7c_46c500(void)
{
    struct Obj4490d0 * arg_1 = this;
    AM_TRACE(0x46c500);

    if (arg_1 != NULL) {
        Pool698d88_AllocEntryInitAndAppendRandomRecords_44d090((int32_t)arg_1->field_0x06a, &arg_1->field_0x08c,
                  (uint32_t)arg_1->field_0x084, (int32_t)arg_1->field_0x008_low);

        arg_1->field_0x07c = (int32_t)((uint32_t)arg_1->field_0x07c & 0xfffffffeu);

        ObjE4_ForceRelinkGridCells_42d4e0(&arg_1->field_0x07c, 1);

        ((struct ObjUntyped *)((const struct Mask16 *)&arg_1->mask))->Grid507f78_DecrementByMask16();
    }
    return 0;
}

/* 0x46c550 */
uint32_t Array6a99c0_FreeUnflaggedEntries(void)
{
    uint32_t count;
    uint32_t i;
    uint32_t offset;
    struct MapObject **records;

    AM_TRACE(0x46c550);

    count = g_6a99b8;
    i = 0;
    if ((int32_t)count <= 0) {
        return 0;
    }

    offset = 0x3fffffffU;
    records = (struct MapObject **)(uintptr_t)g_recordPtrArray;
    while (i < count) {
        struct MapObject *record = records[i];
        struct ObjE4 *obj = (struct ObjE4 *)&record->embedded_sprite;

        if ((*(uint8_t *)&obj->flags_linked_0x2 & 1U) != 0U) {
            i += 1U;
            offset += 0x3fffffffU;
        } else {
            ((struct ObjE4 *)(obj))->Obj_ReleaseEntryArrayAndFree_42d420();
            lib_free(record);
            if ((int32_t)i < (int32_t)(count - 1U)) {
                lib_memmove(&records[i], &records[i + 1U],
                            (count + offset) << 2);
            }
            count -= 1U;
            g_6a99b8 = count;
        }
    }

    return 0;
}

/* 0x46c5e0 */
uint32_t Array6a99c0_FreeAllElements(void)
{
    uint32_t i;
    uint32_t *table;

    AM_TRACE(0x46c5e0);
    i = g_6a99b8 - 1;
    table = (uint32_t *)(uintptr_t)g_recordPtrArray;
    while ((int32_t)i >= 0) {
        uint32_t entry = table[i];
        ((struct ObjUntyped *)(entry + 0x7c))->ObjE4_ClearBit0ChainThenReleaseEntryArray();
        lib_free((void *)(uintptr_t)entry);
        i -= 1;
    }
    lib_free((void *)(uintptr_t)g_recordPtrArray);
    g_6a99c8 = 0;
    g_6a99b8 = 0;
    g_6a99cc = 0;
    g_6a99bc = 0;
    g_6a99d0 = 0;
    g_recordPtrArray = 0;
    g_6a99d4 = 0;
    return 0;
}

/* 0x46c660 */
uint32_t ObjectMsg::Net_DispatchMessageType6ToObject(void)
{
    struct ObjectMsg * arg_1 = this;
    AM_TRACE(0x46c660);
    struct Obj46c390 *obj;
    uint32_t result;

    result = (uint32_t)((struct ObjUntyped *)(arg_1->target_object_id))->Table6a99c0_FindByLeadingDword();
    if (result != 0 && arg_1->msg_type == 6) {
        obj = (struct Obj46c390 *)result;
        return ObjKind_Dispatch3Args_431f60(
            (struct ObjHead *)obj,
            arg_1->u.obj_c6.damage,
            arg_1->u.obj_c6.field_0x00e,
            &arg_1->u.obj_c6.position,
            0);
    }
    return result;
}

struct MsgType6 {
    struct Msg425330 hdr;
    uint32_t field_0x008;
    uint16_t field_0x00c;
    uint8_t field_0x00e;
    uint8_t unknown_0x00f[5];
};
AM_FIELD_AT(struct MsgType6, field_0x008, 0x8);
AM_FIELD_AT(struct MsgType6, field_0x00c, 0xc);
AM_FIELD_AT(struct MsgType6, field_0x00e, 0xe);
AM_STATIC_ASSERT(sizeof(struct MsgType6) == 0x14, "type 6 message size");

/* 0x46c690 */
uint32_t AM_FASTCALL Net_QueueMessageType6(void *arg_1, uint32_t arg_2, uint32_t arg_3, void *arg_4)
{
    AM_TRACE(0x46c690);
    const struct Obj431e70 *obj = (const struct Obj431e70 *)(arg_1);
    const uint32_t *value = (const unsigned int *)(arg_4);
    struct MsgType6 msg;
    msg.hdr.object_id = obj->object_id;
    msg.field_0x00c = (uint16_t)arg_2;
    msg.field_0x00e = (uint8_t)arg_3;
    msg.hdr.msg_len = sizeof(msg);
    msg.hdr.subtype = 6;
    msg.field_0x008 = *value;
    ((struct Msg425330 *)(&msg.hdr))->Net_AppendMsgToSendBuffer();
    return 0;
}
