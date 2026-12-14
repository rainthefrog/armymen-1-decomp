#include <windows.h>
#include <math.h>
#include <ddraw.h>
#include <string.h>
#include "am.h"
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x427fd0 */
AM_EXTERN_C_BEGIN

#define AM_NEW_OBJECT(T) (new T)

struct CSpriteCatalog * CSpriteCatalog_CreateObject(void)
{

    return AM_NEW_OBJECT(CSpriteCatalog);
}

/* 0x428030 */
uint32_t CSpriteCatalog_GetRuntimeClass(void)
{
    return (uint32_t)g_spriteCatalogRuntimeClass;
}

const void *CSpriteCatalog::GetRuntimeClass()
{
    return g_spriteCatalogRuntimeClass;
}

/* 0x428040 */
uint32_t CSpriteCatalog_ForwardClassRegistration(void)
{
    return CSpriteCatalog_RegisterClass();
}

/* 0x428050 */
uint32_t CSpriteCatalog_RegisterClass(void)
{
    return lib_AfxClassInit((uint32_t)g_spriteCatalogClassRegistration);
}

/* 0x428060 */
uint32_t AM_STDCALL CSpriteCatalog_ReadObject(uint32_t archive, void *catalog_out)
{
    uint32_t catalog = ((struct ObjUntyped *)(archive))->lib_CArchive_ReadObject((int32_t)(uintptr_t)g_spriteCatalogRuntimeClass);
    *(uint32_t *)catalog_out = catalog;
    return archive;
}

/* 0x428080 */
CSpriteCatalog::CSpriteCatalog()
{

    struct CSpriteCatalog *self = AM_THIS;
    ((struct ObjUntyped *)(&self->name))->CString_Construct();
    ((struct ObjUntyped *)(&self->objects))->lib_CObArray_CObArray();
    self->objects.vtable = (const struct CObArrayVtable *)g_catalogObjectArrayVtable;
    self->entries = NULL;
    self->objects_size = 0;
    self->entry_count = 0;
    self->slot_table = NULL;
    self->flags = 0;
    self->unused_dword = 0;
}

/* 0x428100 */
CSpriteCatalog::~CSpriteCatalog()
{
    CSpriteCatalog_Destroy();
}

/* 0x428120 */
uint32_t ObjUntyped::CatalogObjectArray_DeleteScalar(uint8_t delete_flags)
{
    uint32_t array_object = (uint32_t)this;
    uint32_t array = array_object;
    ((struct CObArray *)((struct CObArray *)(uintptr_t)array))->CatalogObjectArray_ForwardDestruction();
    if (delete_flags & 0x1) {
        lib_operator_delete(array);
    }
    return array;
}

/* 0x428140 */
void CObArray::CatalogObjectArray_ForwardDestruction(void)
{
    struct CObArray * array = this;
    ((struct CObArray *)(array))->Destruct();
}

/* 0x428150 */
void CSpriteCatalog::CSpriteCatalog_Destroy(void)
{
    struct CSpriteCatalog *self = AM_THIS;
    int32_t sequence_index;

    sequence_index = 0;
    if ((int32_t)((uint32_t)self->objects.size - 1u) >= 0) {
        do {
            CObjectBase *sequence = (CObjectBase *)self->objects.data[sequence_index];
            if (sequence != NULL) {
                AM_DELETE_OBJECT(sequence);
            }
            sequence_index++;
        } while (sequence_index <= (int32_t)((uint32_t)self->objects.size - 1u));
    }

    if (self->entries != NULL) {
        ((struct ObjUntyped *)((int32_t)self))->CSpriteCatalog_ReleaseImages();
        lib_operator_delete((uint32_t)self->entries);
    }

    if (self->slot_table != NULL) {
        self->CSpriteCatalog_ReleaseSlots();
        self->slot_table = NULL;
    }

    ((struct CObArray *)(&self->objects))->Destruct();
    ((struct ObjUntyped *)(&self->name))->CString_Destruct();

}

/* 0x428200 */
uint32_t CSpriteCatalog::SpriteCatalog_ClearSequences(void)
{
    struct CSpriteCatalog *self = AM_THIS;
    int32_t sequence_index;

    sequence_index = 0;
    if ((int32_t)((uint32_t)self->objects.size - 1u) >= 0) {
        do {
            CObjectBase *sequence = (CObjectBase *)self->objects.data[sequence_index];
            if (sequence != NULL) {
                AM_DELETE_OBJECT(sequence);
            }
            sequence_index++;
        } while (sequence_index <= (int32_t)((uint32_t)self->objects.size - 1u));
    }
    return ((struct ObjUntyped *)((int32_t)(uintptr_t)&self->objects))->lib_CObArray_SetSize(0, -1);
}

/* 0x428240 */
uint32_t CSpriteCatalog::SpriteCatalog_SetFlags(uint32_t new_flags)
{
    struct CSpriteCatalog *catalog = AM_THIS;
    catalog->flags = new_flags;
    return new_flags;
}

/* 0x428250 */
void CSpriteCatalog::Serialize(struct CArchive *archive)
{
    struct CSpriteCatalog *self_ = AM_THIS;

    struct CArchive *ar2;
    uint32_t format_tag;
    uint32_t trailer;
    uint32_t flags;

    if (archive->cursor + 4 > archive->buffer_end) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)archive))->lib_CArchive_FillBuffer((uint32_t)(archive->cursor - archive->buffer_end) + 4);
    }
    archive->cursor += 4;

    ar2 = (struct CArchive *)(uintptr_t)lib_operator_CArchive_CString((uint32_t)(uintptr_t)archive,
                                                                      &self_->name);

    if (ar2->cursor + 4 > ar2->buffer_end) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)ar2))->lib_CArchive_FillBuffer((uint32_t)(ar2->cursor - ar2->buffer_end) + 4);
    }
    self_->objects_size = *(int32_t *)ar2->cursor;
    ar2->cursor += 4;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)&self_->objects))->lib_CObArray_SetSize(self_->objects_size, -1);
    (self_->objects.*self_->objects.vtable->slot_0x08)(archive);

    ((struct ObjUntyped *)((int32_t)(uintptr_t)archive))->lib_CArchive_Read((int32_t)(uintptr_t)&format_tag, 4);
    if (crt_strncmp((const char *)&format_tag, g_axrTag, 4) == 0) {
        flags = self_->flags | 0x8000;
        self_->flags = flags;
        if ((flags & 0x80) == 0) {
            flags = (flags & ~0xffu) | ((flags & 0x7f) | 0x08);
        } else {
            flags = (flags & ~0xffu) | ((flags & 0xff) | 0x10);
        }
        self_->flags = flags;
    }

    ((struct ObjUntyped *)((int32_t)(uintptr_t)archive))->lib_CArchive_Read((int32_t)(uintptr_t)&trailer, 4);

    self_->CSpriteCatalog_ReadImages(archive);
}

/* 0x428330 */
uint32_t ObjUntyped::DwordTable_InitIdentity(void *source)
{
    void * destination = (void *)this;
    uint32_t *destination_dwords = (uint32_t *)destination;
    const uint32_t *source_dwords = (const uint32_t *)source;
    int index;

    for (index = 0; index < 10; index++) {
        destination_dwords[index] = source_dwords[index];
    }

    struct Record428330 {
        uint32_t header_dwords[10];
        uint16_t identity_words[0x100];
    };
    struct Record428330 *rec = (struct Record428330 *)(void *)destination_dwords;
    for (index = 0; index < 0x100; index++) {
        rec->identity_words[index] = (uint16_t)index;
    }

    return 0;
}

/* 0x428360 */
uint32_t CSpriteCatalog::CSpriteCatalog_ReadImages(struct CArchive *archive)
{
    struct CSpriteCatalog *self = AM_THIS;
    BITMAPFILEHEADER bitmap_header;
    struct ConvertedBitmap rec;
    struct IndexedBitmapHeader *info;
    uint32_t palette_count;

    uint32_t cursor_address = (uint32_t)(uintptr_t)archive->cursor;
    uint32_t buffer_end = (uint32_t)(uintptr_t)archive->buffer_end;
    if (cursor_address + 4u > buffer_end) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)archive))->lib_CArchive_FillBuffer(cursor_address + 4u - buffer_end);
    }
    int32_t image_count;
    memcpy(&image_count, archive->cursor, sizeof image_count);
    self->entry_count = image_count;
    archive->cursor = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)archive->cursor + 4u);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)archive))->lib_CArchive_Read((int32_t)(uintptr_t)&bitmap_header, sizeof bitmap_header);

    info = (struct IndexedBitmapHeader *)(uintptr_t)lib_operator_new(sizeof *info);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)archive))->lib_CArchive_Read((int32_t)(uintptr_t)&info->header, sizeof info->header);
    if (info->header.biClrUsed == 0) {
        info->header.biClrUsed = 256;
    }
    palette_count = info->header.biClrUsed;
    memset(info->palette, 0, sizeof info->palette);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)archive))->lib_CArchive_Read((int32_t)(uintptr_t)info->palette, palette_count * sizeof info->palette[0]);

    g_catalogEntryBytes += (uint32_t)self->entry_count * sizeof *self->entries;
    self->entries = (struct CSpriteCatalogEntry *)(uintptr_t)lib_operator_new(
        (uint32_t)self->entry_count * sizeof *self->entries);

    for (int32_t entry_index = 0; entry_index < self->entry_count; ++entry_index) {
        rec.format_flags = self->flags;
        ((struct ObjUntyped *)((int32_t)(uintptr_t)archive))->lib_CArchive_Read((int32_t)(uintptr_t)&info->header, sizeof info->header);
        uint32_t block_size = info->header.biSizeImage;
        void *pixels = (void *)(uintptr_t)lib_operator_new(block_size);
        ((struct ObjUntyped *)((int32_t)(uintptr_t)archive))->lib_CArchive_Read((int32_t)(uintptr_t)pixels, block_size);

        int32_t image_size = Image_InitFromDib(
            &self->entries[entry_index].image, (uint32_t)(uintptr_t)info,
            (uint32_t)(uintptr_t)pixels, &rec, (uint32_t)(uintptr_t)g_reservedIndexRemap);

        ((uint8_t *)&self->entries[entry_index].image.flags)[0] |= 0x80;
        if ((self->flags & 0x400) != 0) {
            ((uint8_t *)&self->entries[entry_index].image.flags)[1] |= 1;
        }
        if ((self->flags & 0x200) != 0) {
            ((struct ObjUntyped *)((int32_t)(uintptr_t)archive))->lib_CArchive_Read((int32_t)(uintptr_t)&block_size, sizeof block_size);
            if ((int32_t)block_size > 0) {
                void *image_extension = (void *)(uintptr_t)lib_malloc(block_size);
                self->entries[entry_index].image.shadow_runs = image_extension;
                if (image_extension != NULL) {
                    ((struct ObjUntyped *)((int32_t)(uintptr_t)archive))->lib_CArchive_Read((int32_t)(uintptr_t)image_extension, block_size);
                    g_catalogImageBytes += block_size;
                }
            }
        }

        g_catalogImageBytes += (uint32_t)image_size;
        lib_operator_delete((uint32_t)(uintptr_t)pixels);
    }
    lib_operator_delete((uint32_t)(uintptr_t)info);
    return 1;
}

/* 0x428550 */
uint32_t ObjUntyped::CSpriteCatalog_ReleaseImages(void)
{
    int32_t catalog = (int32_t)this;
    int32_t *catalog_words = (int32_t *)catalog;
    int32_t image_count = catalog_words[1];
    int32_t image_index = 0;
    int32_t entry_offset = 0;

    if (image_count > 0) {
        do {
            int32_t image = catalog_words[2] + entry_offset;
            ((struct Image *)((struct Image *)image))->Release();
            image_index++;
            entry_offset += 0x48;
        } while (image_index < image_count);
    }

    return 0;
}

/* 0x428580 */
uint32_t CSpriteCatalog::CSpriteCatalog_BuildSlots(struct CatalogSlotTable *table)
{
    struct CSpriteCatalog *self = AM_THIS;
    int32_t delays[150];
    int32_t slot_count = table->count;
    struct CatalogSlot *slots = table->slots;
    int32_t seq_count;
    int32_t k, j, i;

    self->slot_table = table;
    seq_count = self->objects.size;
    for (k = 0; k < seq_count; k++) {
        struct CSpriteSequence *seq = (struct CSpriteSequence *)self->objects.data[k];
        uint16_t key = (uint16_t)seq->slot_key;
        uint16_t record_count = (uint16_t)seq->entry_count;
        for (j = 0; j < slot_count; j++) {
            struct CatalogSlot *slot = &slots[j];
            if (slot->key != key)
                continue;
            if (slot->slot_data == 0) {
                struct CatalogSlotData *data;
                g_slotPayloadBytes += sizeof(struct CatalogSlotData);
                slot->slot_data =
                    (struct CatalogSlotData *)lib_operator_new(sizeof(struct CatalogSlotData));
                slot->not_owned = 0;
                data = slot->slot_data;
                memset(data, 0, sizeof(struct CatalogSlotData));
                slot->slot_data->records_per_frame = record_count;
                slot->slot_data->slot_value = 0xffff;
            }
            slot->slot_data->sequence_count++;
        }
    }

    memset(delays, 0xff, sizeof(delays));

    seq_count = self->objects.size;
    for (k = 0; k < seq_count; k++) {
        struct CSpriteSequence *seq = (struct CSpriteSequence *)self->objects.data[k];
        int16_t group_index = (int16_t)seq->frame_index;
        int32_t records_per_group = seq->entry_count;
        int32_t point_stride = seq->entry_count_multiplier;
        uint32_t v14 = seq->slot_value;
        int16_t key = (int16_t)seq->slot_key;
        int32_t delay = 1000 / (int32_t)seq->frames_per_second;

        if (key == 1) {
            v14 = 0;
            delay = 0;
        }
        for (j = 0; j < slot_count; j++) {
            struct CatalogSlot *slot = &slots[j];
            struct CatalogSlotRecord *rec;
            int32_t group_count;
            int32_t *delay_entry;

            if (slot->key != (uint16_t)key || slot->slot_data == 0)
                continue;
            group_count = slot->slot_data->sequence_count;
            group_index = (int16_t)(group_index / (32 / group_count));
            delay_entry = &delays[key];
            if (group_index == 0) {
                slot->slot_data->slot_value = (uint16_t)v14;
                slot->slot_data->version =
                    (uint16_t)((struct CSpriteSequence *)self->objects.data[k])->version;
                *delay_entry = delay;
            } else if (*delay_entry == -1) {
                *delay_entry = delay;
            }

            if (slot->slot_data->records == 0) {
                uint32_t record_bytes;
                slot->slot_data->step_256_div_count = (uint16_t)(0x100 / group_count);
                record_bytes = (uint32_t)group_count * (uint32_t)records_per_group * sizeof(struct CatalogSlotRecord);
                slot->slot_data->records = (struct CatalogSlotRecord *)lib_operator_new(record_bytes);
                g_slotRecordBytes += record_bytes;
                memset(slot->slot_data->records, 0, record_bytes);
                slot->slot_data->entries = self->entries;
                slot->slot_data->last_entry_index = (uint16_t)((uint16_t)self->entry_count - 1);
            }

            rec = &slot->slot_data->records[group_index * records_per_group];
            if (records_per_group > 0) {
                uint16_t record_delay = (uint16_t)*delay_entry;
                int32_t point_index = 0;
                for (i = 0; i < records_per_group; i++, rec++) {
                    POINT *point;
                    rec->delay_ms = record_delay;
                    point = (POINT *)((struct CSpriteSequence *)self->objects.data[k])->points.data[i];
                    rec->x = (int16_t)point->x;
                    rec->y = (int16_t)point->y;
                    if (rec->x > 192 || rec->x < -192)
                        rec->x = 0;
                    if (rec->y > 192 || rec->y < -192)
                        rec->y = 0;
                    if (point_stride > 0) {
                        POINT *other = (POINT *)
                            ((struct CSpriteSequence *)self->objects.data[k])->delta_points.data[point_index];
                        rec->delta_x = (uint16_t)((uint16_t)other->x - (uint16_t)point->x);
                        rec->delta_y = (uint16_t)((uint16_t)other->y - (uint16_t)point->y);
                    } else {
                        rec->delta_x = 0;
                        rec->delta_y = 0;
                    }
                    rec->element_value = (uint16_t)
                        ((struct CSpriteSequence *)self->objects.data[k])->element_buffer[i];
                    point_index += point_stride;
                }
            }
        }
    }
    return self->SpriteCatalog_ClearSequences();
}

/* 0x428900 */
void CSpriteCatalog::CSpriteCatalog_ReleaseSlots(void)
{
    struct CSpriteCatalog *self = AM_THIS;
    struct CatalogSlotTable *table;
    struct CatalogSlot *slot;
    int32_t remaining_slots;

    table = self->slot_table;
    remaining_slots = table->count;
    slot = table->slots;
    if (remaining_slots <= 0) {
        return;
    }
    do {
        if (slot->owned_object != NULL && slot->not_owned == 0) {
            if (slot->owned_object[2] != NULL) {
                lib_operator_delete((uint32_t)slot->owned_object[2]);
            }
            lib_operator_delete((uint32_t)slot->owned_object);
        }
        slot->owned_object = NULL;
        slot->not_owned = 0;
        slot++;
    } while (--remaining_slots != 0);
}

/* 0x428950 */
uint32_t SpriteCatalog_ResetByteCounts(void)
{
    g_catalogEntryBytes = 0;
    g_catalogImageBytes = 0;
    g_slotPayloadBytes = 0;
    g_slotRecordBytes = 0;
    return 0;
}

/* 0x428970 */
struct CSpriteSequence * CSpriteSequence_CreateObject(void)
{
    return AM_NEW_OBJECT(CSpriteSequence);
}

/* 0x4289d0 */
uint32_t CSpriteSequence_GetRuntimeClass(void)
{
    return (uint32_t)g_spriteSequenceRuntimeClass;
}

const void *CSpriteSequence::GetRuntimeClass()
{
    return g_spriteSequenceRuntimeClass;
}

/* 0x4289e0 */
uint32_t CSpriteSequence_ForwardClassRegistration(void)
{
    return CSpriteSequence_RegisterClass();
}

/* 0x4289f0 */
uint32_t CSpriteSequence_RegisterClass(void)
{
    lib_AfxClassInit((uint32_t)g_spriteSequenceRuntimeClass);
    return 0;
}

/* 0x428a00 */
uint32_t AM_STDCALL CSpriteSequence_ReadObject(uint32_t archive, void *sequence_out)
{
    uint32_t sequence = ((struct ObjUntyped *)(archive))->lib_CArchive_ReadObject((int32_t)(uintptr_t)g_spriteSequenceRuntimeClass);
    *(uint32_t *)sequence_out = sequence;
    return archive;
}

/* 0x428a20 */
CSpriteSequence::CSpriteSequence()
{
    struct CSpriteSequence *seq = AM_THIS;
    ((struct ObjUntyped *)(&seq->archived_string))->CString_Construct();
    seq->member_vtable = g_dwordArrayVtable;
    seq->element_buffer_address = 0;
    seq->growth = 0;
    seq->element_capacity = 0;
    seq->element_count = 0;
    ((struct ObjUntyped *)(&seq->pairs))->lib_CPtrArray_CPtrArray();
    seq->pairs.vtable = g_sequencePointerArrayVtable;
    ((struct ObjUntyped *)(&seq->points))->lib_CPtrArray_CPtrArray();
    seq->points.vtable = g_sequencePointerArrayVtable;
    ((struct ObjUntyped *)(&seq->delta_points))->lib_CPtrArray_CPtrArray();
    seq->delta_points.vtable = g_sequencePointerArrayVtable;
    seq->unused_dword = 0;
}

/* 0x428ad0 */
CSpriteSequence::~CSpriteSequence()
{
    CSpriteSequence_Destroy();
}

/* 0x428af0 */
uint32_t SequencePointerArray_ForwardDestruction(void)
{
    return fn_48a0ad();
}

/* 0x428b00 */
uint32_t ObjUntyped::SequencePointerArray_DeleteScalar(uint8_t delete_flags)
{
    uint32_t array_object = (uint32_t)this;
    uint32_t array = array_object;
    uint32_t eax = SequencePointerArray_ForwardDestruction();
    if (delete_flags & 0x1) {
        lib_operator_delete(array);
    }
    return array;
}

/* 0x428b20 */
void CSpriteSequence::CSpriteSequence_Destroy(void)
{
    struct CSpriteSequence *self = AM_THIS;
    int32_t element_index;

    element_index = 0;
    if (self->pairs.size - 1 >= 0) {
        do {
            lib_operator_delete((uint32_t)(uintptr_t)self->pairs.data[element_index]);
            element_index += 1;
        } while (element_index <= self->pairs.size - 1);
    }

    element_index = 0;
    if (self->points.size - 1 >= 0) {
        do {
            lib_operator_delete((uint32_t)(uintptr_t)self->points.data[element_index]);
            element_index += 1;
        } while (element_index <= self->points.size - 1);
    }

    element_index = 0;
    if (self->delta_points.size - 1 >= 0) {
        do {
            lib_operator_delete((uint32_t)(uintptr_t)self->delta_points.data[element_index]);
            element_index += 1;
        } while (element_index <= self->delta_points.size - 1);
    }

    (((struct ObjUntyped *)(&self->delta_points))->*am_pmf_at((const void *)(fn_48a0ad), (uint32_t (ObjUntyped::**)(void))0))();
    (((struct ObjUntyped *)(&self->points))->*am_pmf_at((const void *)(fn_48a0ad), (uint32_t (ObjUntyped::**)(void))0))();
    (((struct ObjUntyped *)(&self->pairs))->*am_pmf_at((const void *)(fn_48a0ad), (uint32_t (ObjUntyped::**)(void))0))();

    self->member_vtable = g_dwordArrayVtable;
    if (self->element_buffer_address != 0)
        lib_operator_delete((uint32_t)self->element_buffer_address);

    self->member_vtable = (const struct CSpriteSequenceMemberVtable *)(g_objectVtable);
    ((struct ObjUntyped *)(&self->archived_string))->fn_48c6d3();
}

struct SpriteSequencePair {
    uint32_t x;
    uint32_t y;
};

static void read_sequence_dword(struct CArchive *archive, uint32_t *destination)
{
    uint32_t next = (uint32_t)(uintptr_t)archive->cursor + 4u;
    uint32_t end = (uint32_t)(uintptr_t)archive->buffer_end;
    if (next > end)
        ((struct ObjUntyped *)((int32_t)(uintptr_t)archive))->lib_CArchive_FillBuffer(next - end);

    memcpy(destination, archive->cursor, sizeof(*destination));
    archive->cursor += sizeof(*destination);
}

static struct SpriteSequencePair *read_sequence_pair(struct CArchive *archive)
{
    struct SpriteSequencePair *pair =
        (struct SpriteSequencePair *)(uintptr_t)lib_operator_new(sizeof(*pair));
    read_sequence_dword(archive, &pair->x);
    read_sequence_dword(archive, &pair->y);
    return pair;
}

/* 0x428c30 */
void CSpriteSequence::Serialize(struct CArchive *archive)
{
    struct CSpriteSequence *seq = AM_THIS;
    if (!(archive->mode & 1u))
        return;

    int32_t archive_handle = (int32_t)(uintptr_t)archive;
    uint32_t format_version;
    ((struct CArchive *)(archive))->Archive_ReadDword(&format_version);
    struct CArchive *stream = (struct CArchive *)(uintptr_t)
        lib_operator_CArchive_CString((uint32_t)archive_handle, &seq->archived_string);
    read_sequence_dword(stream, &seq->slot_key);
    stream = ((struct CArchive *)(stream))->Archive_ReadDword(&seq->frame_index);
    stream = ((struct CArchive *)(stream))->Archive_ReadDword(&seq->frames_per_second);
    stream = ((struct CArchive *)(stream))->Archive_ReadDword(&seq->slot_value);
    stream = ((struct CArchive *)(stream))->Archive_ReadDword((uint32_t *)&seq->entry_count);
    ((struct CArchive *)(stream))->Archive_ReadDword((uint32_t *)&seq->entry_count_multiplier);
    if (format_version == 3)
        ((struct CArchive *)(archive))->Archive_ReadDword(&seq->version);
    else
        seq->version = 0;

    int32_t count = seq->entry_count;
    uint32_t *elements = (uint32_t *)(uintptr_t)(uint32_t)seq->element_buffer_address;
    if (count == 0) {
        if (elements != NULL) {
            lib_operator_delete((uint32_t)(uintptr_t)elements);
            seq->element_buffer_address = 0;
        }
        seq->element_capacity = 0;
        seq->element_count = 0;
    } else if (elements == NULL) {
        seq->element_buffer_address = lib_operator_new((uint32_t)count * 4u);
        Memory_ZeroDwords((void *)(uintptr_t)(uint32_t)seq->element_buffer_address, count);
        seq->element_capacity = count;
        seq->element_count = count;
    } else if (count > seq->element_capacity) {
        int32_t growth = seq->growth;
        if (growth == 0) {
            growth = seq->element_count / 8;
            if (growth < 4)
                growth = 4;
            else if (growth > 0x400)
                growth = 0x400;
        }
        int32_t new_capacity = (int32_t)((uint32_t)seq->element_capacity + (uint32_t)growth);
        if (new_capacity < count)
            new_capacity = count;

        int32_t allocation_handle = lib_operator_new((uint32_t)new_capacity * 4u);
        uint32_t *new_elements = (uint32_t *)(uintptr_t)(uint32_t)allocation_handle;
        memcpy(new_elements, (const void *)(uintptr_t)(uint32_t)seq->element_buffer_address,
               (uint32_t)seq->element_count * 4u);
        int32_t old_count = seq->element_count;
        Memory_ZeroDwords(new_elements + old_count, (int32_t)((uint32_t)count - (uint32_t)old_count));
        lib_operator_delete((uint32_t)seq->element_buffer_address);
        seq->element_count = count;
        seq->element_buffer_address = allocation_handle;
        seq->element_capacity = new_capacity;
    } else {
        int32_t old_count = seq->element_count;
        if (count > old_count)
            Memory_ZeroDwords(elements + old_count, (int32_t)((uint32_t)count - (uint32_t)old_count));
        seq->element_count = count;
    }

    ((struct ObjUntyped *)((int32_t)(uintptr_t)&seq->pairs))->lib_CPtrArray_SetSize(seq->entry_count, -1);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)&seq->points))->lib_CPtrArray_SetSize(seq->entry_count, -1);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)&seq->delta_points))->lib_CPtrArray_SetSize((int32_t)((uint32_t)seq->entry_count_multiplier * (uint32_t)seq->entry_count), -1);
    (((struct ObjUntyped *)(&seq->member_vtable))->*(seq->member_vtable->slot_2))(archive);

    for (int32_t i = 0; i < seq->entry_count; ++i) {
        struct SpriteSequencePair *pair = read_sequence_pair(archive);
        seq->pairs.data[i] = pair;
    }
    for (int32_t i = 0; i < seq->entry_count; ++i) {
        struct SpriteSequencePair *pair = read_sequence_pair(archive);
        seq->points.data[i] = pair;
    }
    for (int32_t i = 0;
         i < (int32_t)((uint32_t)seq->entry_count_multiplier * (uint32_t)seq->entry_count); ++i) {
        struct SpriteSequencePair *pair = read_sequence_pair(archive);
        seq->delta_points.data[i] = pair;
    }
}

/* 0x428fe0 */
void DwordArray::Destroy(void)
{
    struct DwordArray * array = this;

    array->vtable = g_dwordArrayVtable;
    if (array->elements != NULL) {
        lib_operator_delete((uint32_t)array->elements);
    }
    array->vtable = (const struct CSpriteSequenceMemberVtable *)g_objectVtable;
}

/* 0x429040 */
void DwordArray::Serialize(struct CArchive *archive)
{
    struct DwordArray * array = this;

    if (!(archive->mode & 1)) {
        ((struct CArchive *)(archive))->lib_CArchive_WriteCount(array->element_count);
    } else {
        int32_t count = ((struct CArchive *)(archive))->lib_CArchive_ReadCount();
        if (count == 0) {
            if (array->elements != NULL) {
                lib_operator_delete((uint32_t)array->elements);
                array->elements = NULL;
            }
            array->capacity = 0;
            array->element_count = 0;
        } else if (array->elements == NULL) {
            array->elements = (void *)lib_operator_new(count * 4);
            memset(array->elements, 0, (uint32_t)count * 4);
            array->capacity = count;
            array->element_count = count;
        } else if (count <= array->capacity) {
            if (count > array->element_count) {
                uint32_t *elements = (unsigned int *)(array->elements);
                memset(elements + array->element_count, 0, (uint32_t)(count - array->element_count) * 4);
            }
            array->element_count = count;
        } else {
            int32_t grow = array->growth;
            int32_t new_capacity;
            uint32_t *new_elements;
            uint32_t *tail;
            if (grow == 0) {
                grow = array->element_count / 8;
                if (grow < 4) {
                    grow = 4;
                } else if (grow > 0x400) {
                    grow = 0x400;
                }
            }
            new_capacity = array->capacity + grow;
            if (count >= new_capacity) {
                new_capacity = count;
            }
            new_elements = (uint32_t *)lib_operator_new(new_capacity * 4);
            memcpy(new_elements, array->elements, (uint32_t)array->element_count * 4);
            tail = new_elements + array->element_count;
            memset(tail, 0, (uint32_t)(count - array->element_count) * 4);
            lib_operator_delete((uint32_t)array->elements);
            array->elements = new_elements;
            array->element_count = count;
            array->capacity = new_capacity;
        }
    }

    if (!(archive->mode & 1)) {
        ((struct ObjUntyped *)((int32_t)archive))->lib_CArchive_Write((int32_t)array->elements, array->element_count << 2);
    } else {
        ((struct ObjUntyped *)((int32_t)archive))->lib_CArchive_Read((int32_t)array->elements, array->element_count * 4);
    }
}

/* 0x4291d0 */
uint32_t ObjUntyped::DwordArray_DeleteScalar(uint8_t delete_flags)
{
    uint32_t array = (uint32_t)this;
    ((struct DwordArray *)((struct DwordArray *)(uintptr_t)array))->Destroy();
    if (delete_flags & 0x1) {
        lib_operator_delete(array);
    }
    return array;
}

/* 0x4291f0 */
uint32_t AM_STDCALL Memory_ZeroDwords(void *destination, int32_t dword_count)
{
    uint32_t *cursor = (uint32_t *)destination;
    uint32_t remaining = (uint32_t)dword_count;

    while (remaining != 0) {
        *cursor = 0;
        cursor = cursor + 1;
        remaining = remaining - 1;
    }

    return 0;
}

/* 0x429210 */
struct CArchive * CArchive::Archive_ReadDword(uint32_t *destination)
{
    struct CArchive * archive = this;
    if ((uintptr_t)archive->cursor + 4 > (uintptr_t)archive->buffer_end) {
        ((struct ObjUntyped *)((int32_t)archive))->lib_CArchive_FillBuffer((uint32_t)((uintptr_t)archive->cursor - (uintptr_t)archive->buffer_end + 4));
    }
    *destination = *(uint32_t *)archive->cursor;
    archive->cursor += 4;
    return archive;
}

/* 0x429250 */
int32_t AM_FASTCALL SpriteCatalog_LoadFile(char *path, uint32_t flags)
{
    struct CFile file;
    struct AFX_EXCEPTION_LINK exception_link;
    struct CArchive archive;
    char extension[4];
    struct CSpriteCatalog *catalog;
    uint32_t catalog_result = 0;
    uint32_t path_length;

    ((struct ObjUntyped *)(&file))->lib_CFile_ctor();
    if (((struct ObjUntyped *)(&file))->lib_CFile_Open_member(path, 0, NULL) == 0) {
        ((struct ObjUntyped *)(&file))->lib_CFile_dtor();
        return 0;
    }

    catalog = AM_NEW_OBJECT(CSpriteCatalog);
    catalog_result = (uint32_t)(uintptr_t)catalog;

    path_length = (uint32_t)strlen(path);
    memcpy(extension, path + path_length - 3, 4);
    crt_strupr(extension);
    if (strcmp(extension, (const char *)g_axsExtension) == 0)
        flags |= 0x200;

    catalog->SpriteCatalog_SetFlags(flags);

    ((struct ObjUntyped *)(&exception_link))->lib_ExceptionLink_ctor();
    ((struct CArchive *)(&archive))->lib_CArchive_ctor(&file, 1, 0x1000, NULL);
    catalog->Serialize(&archive);
    ((struct CArchive *)(&archive))->lib_CArchive_dtor();
    lib_AfxTryCleanup();

    ((struct ObjUntyped *)(&file))->lib_CFile_dtor();
    return (int32_t)catalog_result;
}

/* 0x4293e0 */
void CSpriteCatalog::SpriteCatalog_Release(void)
{
    struct CSpriteCatalog *catalog = AM_THIS;
    if (catalog != NULL) {
        AM_DELETE_OBJECT(catalog);
    }
}

/* 0x4293f0 */
uint32_t AM_FASTCALL CSpriteCatalog_ForwardSlotBuild(uint32_t catalog, uint32_t slot_table)
{
    return ((struct CSpriteCatalog *)(uintptr_t)catalog)->CSpriteCatalog_BuildSlots((struct CatalogSlotTable *)((void *)slot_table));
}

/* 0x429400 */
uint32_t SlotTable::BorrowMissingPayloads(struct SlotTable *source_table)
{
    struct SlotTable * target_table = this;

    uint32_t complete = 1;
    int32_t target_index;

    if (target_table->slot_count <= 0) {
        return complete;
    }

    for (target_index = 0; target_index < target_table->slot_count; target_index++) {
        struct SlotEntry *ent = &target_table->slots[target_index];

        if (ent->slot_payload == 0) {
            if (source_table != NULL && source_table->slot_count > 0) {
                int32_t source_index;

                for (source_index = 0; source_index < source_table->slot_count; source_index++) {
                    if (ent->key == source_table->slots[source_index].key) {
                        ent->slot_payload = source_table->slots[source_index].slot_payload;
                        ent->borrowed = 1;
                        break;
                    }
                }
            }

            if (ent->slot_payload == 0) {
                complete = 0;
            }
        }
    }

    return complete;
}

/* 0x4294c0 */
uint32_t AnimationSequenceTable::SequenceTable_ClearEntries(void)
{
    struct AnimationSequenceTable * table = this;
    uint32_t all_deleted = 1;
    int32_t count = table->entry_count;
    struct AnimationSequenceEntry *entry = table->entries;

    for (int32_t i = 0; i < count; ++i, ++entry) {
        if (entry->sequence != NULL && entry->deleted == 0) {
            Dialog_ShowError(g_sequenceDeletionError);
            all_deleted = 0;
        }
        entry->sequence = NULL;
        entry->deleted = 0;
    }

    return all_deleted;
}

/* 0x429520 */
uint32_t thunk_AfxTryCleanup(void)
{
    return lib_AfxTryCleanup();
}

AM_EXTERN_C_END
