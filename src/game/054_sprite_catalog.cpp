#include <windows.h>
#include <math.h>
#include <ddraw.h>
#include <string.h>
#include "am.h"
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/054_sprite_catalog.h"

/* 0x427fd0 */
AM_EXTERN_C_BEGIN

#define AM_NEW_OBJECT(T) (new T)

struct CSpriteCatalog * CSpriteCatalog_CreateObject(void)
{
    AM_TRACE(0x427fd0);

    return AM_NEW_OBJECT(CSpriteCatalog);
}

/* 0x428030 */
uint32_t CSpriteCatalog_GetRuntimeClass(void)
{
    AM_TRACE(0x428030);
    return (uint32_t)a_4b4290;
}

const void *CSpriteCatalog::GetRuntimeClass()
{
    return a_4b4290;
}

/* 0x428040 */
uint32_t CSpriteCatalog_RegisterClass_428040(void)
{
    AM_TRACE(0x428040);
    return CSpriteCatalog_RegisterClass();
}

/* 0x428050 */
uint32_t CSpriteCatalog_RegisterClass(void)
{
    AM_TRACE(0x428050);
    return lib_AfxClassInit((uint32_t)a_507ee8);
}

/* 0x428060 */
uint32_t AM_STDCALL CSpriteCatalog_ArchiveReadPtr(uint32_t arg_1, void *arg_2)
{
    AM_TRACE(0x428060);
    uint32_t result = ((struct ObjUntyped *)(arg_1))->lib_CArchive_ReadObject((int32_t)(uintptr_t)a_4b4290);
    *(uint32_t *)arg_2 = result;
    return arg_1;
}

/* 0x428080 */
CSpriteCatalog::CSpriteCatalog()
{
    AM_TRACE(0x428080);

    struct CSpriteCatalog *self = AM_THIS;
    ((struct ObjUntyped *)(&self->name))->CString_Construct();
    ((struct ObjUntyped *)(&self->objects))->lib_CObArray_CObArray();
    self->objects.vtable = (const struct CObArrayVtable *)a_4a0c08;
    self->entries = NULL;
    self->objects_size = 0;
    self->entry_count = 0;
    self->slot_table = NULL;
    self->flags = 0;
    self->field_0x030 = 0;
}

/* 0x428100 */
CSpriteCatalog::~CSpriteCatalog()
{
    AM_TRACE(0x428100);
    CSpriteCatalog_428150();
}

/* 0x428120 */
uint32_t ObjUntyped::Obj4a0c08_ScalarDeletingDestructor(uint8_t arg_2)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x428120);
    uint32_t esi = arg_1;
    ((struct CObArray *)((struct CObArray *)(uintptr_t)esi))->thunk_CObArray_Destructor_428140();
    if (arg_2 & 0x1) {
        lib_operator_delete(esi);
    }
    return esi;
}

/* 0x428140 */
void CObArray::thunk_CObArray_Destructor_428140(void)
{
    struct CObArray * array = this;
    AM_TRACE(0x428140);
    ((struct CObArray *)(array))->CObArray_Destruct();
}

/* 0x428150 */
void CSpriteCatalog::CSpriteCatalog_428150(void)
{
    struct CSpriteCatalog *self = AM_THIS;
    int32_t i;

    AM_TRACE(0x428150);

    i = 0;
    if ((int32_t)((uint32_t)self->objects.size - 1u) >= 0) {
        do {
            CObjectBase *obj = (CObjectBase *)self->objects.data[i];
            if (obj != NULL) {
                AM_DELETE_OBJECT(obj);
            }
            i++;
        } while (i <= (int32_t)((uint32_t)self->objects.size - 1u));
    }

    if (self->entries != NULL) {
        ((struct ObjUntyped *)((int32_t)self))->CSpriteCatalog_ReleaseImages();
        lib_operator_delete((uint32_t)self->entries);
    }

    if (self->slot_table != NULL) {
        self->CSpriteCatalog_428900();
        self->slot_table = NULL;
    }

    ((struct CObArray *)(&self->objects))->CObArray_Destruct();
    ((struct ObjUntyped *)(&self->name))->CString_Destruct();

}

/* 0x428200 */
uint32_t CSpriteCatalog::Obj_DeleteAllInObArray1c(void)
{
    struct CSpriteCatalog *self = AM_THIS;
    int32_t i;

    AM_TRACE(0x428200);
    i = 0;
    if ((int32_t)((uint32_t)self->objects.size - 1u) >= 0) {
        do {
            CObjectBase *obj = (CObjectBase *)self->objects.data[i];
            if (obj != NULL) {
                AM_DELETE_OBJECT(obj);
            }
            i++;
        } while (i <= (int32_t)((uint32_t)self->objects.size - 1u));
    }
    return ((struct ObjUntyped *)((int32_t)(uintptr_t)&self->objects))->lib_CObArray_SetSize(0, -1);
}

/* 0x428240 */
uint32_t CSpriteCatalog::SpriteCatalog_SetFlags(uint32_t new_flags)
{
    struct CSpriteCatalog *catalog = AM_THIS;
    AM_TRACE(0x428240);
    catalog->flags = new_flags;
    return new_flags;
}

/* 0x428250 */
void CSpriteCatalog::Serialize(struct CArchive *ar)
{
    struct CSpriteCatalog *self_ = AM_THIS;
    AM_TRACE(0x428250);

    struct CArchive *ar2;
    uint32_t tag;
    uint32_t tail;
    uint32_t flags;

    if (ar->cursor + 4 > ar->end) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)ar))->lib_CArchive_FillBuffer((uint32_t)(ar->cursor - ar->end) + 4);
    }
    ar->cursor += 4;

    ar2 = (struct CArchive *)(uintptr_t)lib_operator_CArchive_CString((uint32_t)(uintptr_t)ar,
                                                                      &self_->name);

    if (ar2->cursor + 4 > ar2->end) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)ar2))->lib_CArchive_FillBuffer((uint32_t)(ar2->cursor - ar2->end) + 4);
    }
    self_->objects_size = *(int32_t *)ar2->cursor;
    ar2->cursor += 4;

    ((struct ObjUntyped *)((int32_t)(uintptr_t)&self_->objects))->lib_CObArray_SetSize(self_->objects_size, -1);
    (self_->objects.*self_->objects.vtable->slot_0x08)(ar);

    ((struct ObjUntyped *)((int32_t)(uintptr_t)ar))->lib_CArchive_Read((int32_t)(uintptr_t)&tag, 4);
    if (crt_strncmp((const char *)&tag, s_4b42b8, 4) == 0) {
        flags = self_->flags | 0x8000;
        self_->flags = flags;
        if ((flags & 0x80) == 0) {
            flags = (flags & ~0xffu) | ((flags & 0x7f) | 0x08);
        } else {
            flags = (flags & ~0xffu) | ((flags & 0xff) | 0x10);
        }
        self_->flags = flags;
    }

    ((struct ObjUntyped *)((int32_t)(uintptr_t)ar))->lib_CArchive_Read((int32_t)(uintptr_t)&tail, 4);

    self_->CSpriteCatalog_428360(ar);
}

/* 0x428330 */
uint32_t ObjUntyped::fn_428330(void *arg_2)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x428330);
    uint32_t *dst = (uint32_t *)arg_1;
    const uint32_t *src = (const uint32_t *)arg_2;
    int i;

    for (i = 0; i < 10; i++) {
        dst[i] = src[i];
    }

    struct Rec428330 {
        uint32_t field_0x000[10];
        uint16_t field_0x028[0x100];
    };
    struct Rec428330 *rec = (struct Rec428330 *)(void *)dst;
    for (i = 0; i < 0x100; i++) {
        rec->field_0x028[i] = (uint16_t)i;
    }

    return 0;
}

/* 0x428360 */
uint32_t CSpriteCatalog::CSpriteCatalog_428360(struct CArchive *ar)
{
    struct CSpriteCatalog *self = AM_THIS;
    AM_TRACE(0x428360);
    BITMAPFILEHEADER file_header;
    struct DibImage rec;
    struct BitmapInfo256 *info;
    uint32_t colors;

    uint32_t cursor = (uint32_t)(uintptr_t)ar->cursor;
    uint32_t end = (uint32_t)(uintptr_t)ar->end;
    if (cursor + 4u > end) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)ar))->lib_CArchive_FillBuffer(cursor + 4u - end);
    }
    int32_t entry_count;
    memcpy(&entry_count, ar->cursor, sizeof entry_count);
    self->entry_count = entry_count;
    ar->cursor = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)ar->cursor + 4u);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)ar))->lib_CArchive_Read((int32_t)(uintptr_t)&file_header, sizeof file_header);

    info = (struct BitmapInfo256 *)(uintptr_t)lib_operator_new(sizeof *info);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)ar))->lib_CArchive_Read((int32_t)(uintptr_t)&info->header, sizeof info->header);
    if (info->header.biClrUsed == 0) {
        info->header.biClrUsed = 256;
    }
    colors = info->header.biClrUsed;
    memset(info->palette, 0, sizeof info->palette);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)ar))->lib_CArchive_Read((int32_t)(uintptr_t)info->palette, colors * sizeof info->palette[0]);

    g_507eec += (uint32_t)self->entry_count * sizeof *self->entries;
    self->entries = (struct CSpriteCatalogEntry *)(uintptr_t)lib_operator_new(
        (uint32_t)self->entry_count * sizeof *self->entries);

    for (int32_t entry_index = 0; entry_index < self->entry_count; ++entry_index) {
        rec.flags = self->flags;
        ((struct ObjUntyped *)((int32_t)(uintptr_t)ar))->lib_CArchive_Read((int32_t)(uintptr_t)&info->header, sizeof info->header);
        uint32_t size = info->header.biSizeImage;
        void *pixels = (void *)(uintptr_t)lib_operator_new(size);
        ((struct ObjUntyped *)((int32_t)(uintptr_t)ar))->lib_CArchive_Read((int32_t)(uintptr_t)pixels, size);

        int32_t image_size = Image_InitFromBitmap_412e30(
            &self->entries[entry_index].image, (uint32_t)(uintptr_t)info,
            (uint32_t)(uintptr_t)pixels, &rec, (uint32_t)(uintptr_t)g_697000_table);

        ((uint8_t *)&self->entries[entry_index].image.flags)[0] |= 0x80;
        if ((self->flags & 0x400) != 0) {
            ((uint8_t *)&self->entries[entry_index].image.flags)[1] |= 1;
        }
        if ((self->flags & 0x200) != 0) {
            ((struct ObjUntyped *)((int32_t)(uintptr_t)ar))->lib_CArchive_Read((int32_t)(uintptr_t)&size, sizeof size);
            if ((int32_t)size > 0) {
                void *extra = (void *)(uintptr_t)lib_malloc(size);
                self->entries[entry_index].image.field_0x030 = extra;
                if (extra != NULL) {
                    ((struct ObjUntyped *)((int32_t)(uintptr_t)ar))->lib_CArchive_Read((int32_t)(uintptr_t)extra, size);
                    g_507ef0 += size;
                }
            }
        }

        g_507ef0 += (uint32_t)image_size;
        lib_operator_delete((uint32_t)(uintptr_t)pixels);
    }
    lib_operator_delete((uint32_t)(uintptr_t)info);
    return 1;
}

/* 0x428550 */
uint32_t ObjUntyped::CSpriteCatalog_ReleaseImages(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x428550);
    int32_t *esi = (int32_t *)arg_1;
    int32_t count = esi[1];
    int32_t edi = 0;
    int32_t ebx = 0;

    if (count > 0) {
        do {
            int32_t ecx = esi[2] + ebx;
            ((struct Image *)((struct Image *)ecx))->Image_Release();
            edi++;
            ebx += 0x48;
        } while (edi < count);
    }

    return 0;
}

/* 0x428580 */
uint32_t CSpriteCatalog::CSpriteCatalog_SetupSlotsFromTable_428580(struct CatalogSlotTable *table)
{
    struct CSpriteCatalog *self = AM_THIS;
    AM_TRACE(0x428580);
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
        uint16_t frames = (uint16_t)seq->entry_count;
        for (j = 0; j < slot_count; j++) {
            struct CatalogSlot *slot = &slots[j];
            if (slot->key != key)
                continue;
            if (slot->field_0x004_data == 0) {
                struct CatalogSlotData *data;
                g_507ef4 += sizeof(struct CatalogSlotData);
                slot->field_0x004_data =
                    (struct CatalogSlotData *)lib_operator_new(sizeof(struct CatalogSlotData));
                slot->not_owned = 0;
                data = slot->field_0x004_data;
                memset(data, 0, sizeof(struct CatalogSlotData));
                slot->field_0x004_data->records_per_frame = frames;
                slot->field_0x004_data->field_0x006 = 0xffff;
            }
            slot->field_0x004_data->sequence_count++;
        }
    }

    memset(delays, 0xff, sizeof(delays));

    seq_count = self->objects.size;
    for (k = 0; k < seq_count; k++) {
        struct CSpriteSequence *seq = (struct CSpriteSequence *)self->objects.data[k];
        int16_t frame = (int16_t)seq->frame_index;
        int32_t nrec = seq->entry_count;
        int32_t dirs = seq->entry_count_multiplier;
        uint32_t v14 = seq->field_0x014;
        int16_t key = (int16_t)seq->slot_key;
        int32_t delay = 1000 / (int32_t)seq->frames_per_second;

        if (key == 1) {
            v14 = 0;
            delay = 0;
        }
        for (j = 0; j < slot_count; j++) {
            struct CatalogSlot *slot = &slots[j];
            struct CatalogSlotRec *rec;
            int32_t count;
            int32_t *pdelay;

            if (slot->key != (uint16_t)key || slot->field_0x004_data == 0)
                continue;
            count = slot->field_0x004_data->sequence_count;
            frame = (int16_t)(frame / (32 / count));
            pdelay = &delays[key];
            if (frame == 0) {
                slot->field_0x004_data->field_0x006 = (uint16_t)v14;
                slot->field_0x004_data->field_0x012 =
                    (uint16_t)((struct CSpriteSequence *)self->objects.data[k])->version;
                *pdelay = delay;
            } else if (*pdelay == -1) {
                *pdelay = delay;
            }

            if (slot->field_0x004_data->records == 0) {
                uint32_t size;
                slot->field_0x004_data->step_256_div_count = (uint16_t)(0x100 / count);
                size = (uint32_t)count * (uint32_t)nrec * sizeof(struct CatalogSlotRec);
                slot->field_0x004_data->records = (struct CatalogSlotRec *)lib_operator_new(size);
                g_507ef8 += size;
                memset(slot->field_0x004_data->records, 0, size);
                slot->field_0x004_data->entries = self->entries;
                slot->field_0x004_data->last_entry_index = (uint16_t)((uint16_t)self->entry_count - 1);
            }

            rec = &slot->field_0x004_data->records[frame * nrec];
            if (nrec > 0) {
                uint16_t value = (uint16_t)*pdelay;
                int32_t offset = 0;
                for (i = 0; i < nrec; i++, rec++) {
                    POINT *pt;
                    rec->delay_ms = value;
                    pt = (POINT *)((struct CSpriteSequence *)self->objects.data[k])->points.data[i];
                    rec->x = (int16_t)pt->x;
                    rec->y = (int16_t)pt->y;
                    if (rec->x > 192 || rec->x < -192)
                        rec->x = 0;
                    if (rec->y > 192 || rec->y < -192)
                        rec->y = 0;
                    if (dirs > 0) {
                        POINT *other = (POINT *)
                            ((struct CSpriteSequence *)self->objects.data[k])->field_0x060.data[offset];
                        rec->delta_x = (uint16_t)((uint16_t)other->x - (uint16_t)pt->x);
                        rec->delta_y = (uint16_t)((uint16_t)other->y - (uint16_t)pt->y);
                    } else {
                        rec->delta_x = 0;
                        rec->delta_y = 0;
                    }
                    rec->field_0x002 = (uint16_t)
                        ((struct CSpriteSequence *)self->objects.data[k])->element_buffer[i];
                    offset += dirs;
                }
            }
        }
    }
    return self->Obj_DeleteAllInObArray1c();
}

/* 0x428900 */
void CSpriteCatalog::CSpriteCatalog_428900(void)
{
    struct CSpriteCatalog *arg_1 = AM_THIS;
    struct CatalogSlotTable *table;
    struct CatalogSlot *slot;
    int32_t n;

    AM_TRACE(0x428900);
    table = arg_1->slot_table;
    n = table->count;
    slot = table->slots;
    if (n <= 0) {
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
    } while (--n != 0);
}

/* 0x428950 */
uint32_t Globals507eec_Clear(void)
{
    AM_TRACE(0x428950);
    g_507eec = 0;
    g_507ef0 = 0;
    g_507ef4 = 0;
    g_507ef8 = 0;
    return 0;
}

/* 0x428970 */
struct CSpriteSequence * CSpriteSequence_CreateObject(void)
{
    AM_TRACE(0x428970);
    return AM_NEW_OBJECT(CSpriteSequence);
}

/* 0x4289d0 */
uint32_t CSpriteSequence_GetRuntimeClass(void)
{
    AM_TRACE(0x4289d0);
    return (uint32_t)a_4b42c0;
}

const void *CSpriteSequence::GetRuntimeClass()
{
    return a_4b42c0;
}

/* 0x4289e0 */
uint32_t CSpriteSequence_RegisterClass_4289e0(void)
{
    AM_TRACE(0x4289e0);
    return CSpriteSequence_RegisterClass();
}

/* 0x4289f0 */
uint32_t CSpriteSequence_RegisterClass(void)
{
    AM_TRACE(0x4289f0);
    lib_AfxClassInit((uint32_t)a_4b42c0);
    return 0;
}

/* 0x428a00 */
uint32_t AM_STDCALL CSpriteSequence_ArchiveReadPtr(uint32_t arg_1, void *arg_2)
{
    AM_TRACE(0x428a00);
    uint32_t eax = ((struct ObjUntyped *)(arg_1))->lib_CArchive_ReadObject((int32_t)(uintptr_t)a_4b42c0);
    *(uint32_t *)arg_2 = eax;
    return arg_1;
}

/* 0x428a20 */
CSpriteSequence::CSpriteSequence()
{
    AM_TRACE(0x428a20);
    struct CSpriteSequence *seq = AM_THIS;
    ((struct ObjUntyped *)(&seq->field_0x004))->CString_Construct();
    seq->member_vtable = g_vtbl_4a0c50;
    seq->field_0x028 = 0;
    seq->growth = 0;
    seq->element_capacity = 0;
    seq->element_count = 0;
    ((struct ObjUntyped *)(&seq->pairs))->lib_CPtrArray_CPtrArray();
    seq->pairs.vtable = g_vtbl_4a0c38;
    ((struct ObjUntyped *)(&seq->points))->lib_CPtrArray_CPtrArray();
    seq->points.vtable = g_vtbl_4a0c38;
    ((struct ObjUntyped *)(&seq->field_0x060))->lib_CPtrArray_CPtrArray();
    seq->field_0x060.vtable = g_vtbl_4a0c38;
    seq->field_0x074 = 0;
}

/* 0x428ad0 */
CSpriteSequence::~CSpriteSequence()
{
    AM_TRACE(0x428ad0);
    CSpriteSequence_428b20();
}

/* 0x428af0 */
uint32_t thunk_CPtrArray_Destructor_428af0(void)
{
    AM_TRACE(0x428af0);
    return fn_48a0ad();
}

/* 0x428b00 */
uint32_t ObjUntyped::Obj4a0c38_ScalarDeletingDestructor(uint8_t arg_2)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x428b00);
    uint32_t esi = arg_1;
    uint32_t eax = thunk_CPtrArray_Destructor_428af0();
    if (arg_2 & 0x1) {
        lib_operator_delete(esi);
    }
    return esi;
}

/* 0x428b20 */
void CSpriteSequence::CSpriteSequence_428b20(void)
{
    struct CSpriteSequence *self = AM_THIS;
    AM_TRACE(0x428b20);
    int32_t i;

    i = 0;
    if (self->pairs.size - 1 >= 0) {
        do {
            lib_operator_delete((uint32_t)(uintptr_t)self->pairs.data[i]);
            i += 1;
        } while (i <= self->pairs.size - 1);
    }

    i = 0;
    if (self->points.size - 1 >= 0) {
        do {
            lib_operator_delete((uint32_t)(uintptr_t)self->points.data[i]);
            i += 1;
        } while (i <= self->points.size - 1);
    }

    i = 0;
    if (self->field_0x060.size - 1 >= 0) {
        do {
            lib_operator_delete((uint32_t)(uintptr_t)self->field_0x060.data[i]);
            i += 1;
        } while (i <= self->field_0x060.size - 1);
    }

    (((struct ObjUntyped *)(&self->field_0x060))->*am_pmf_at((const void *)(fn_48a0ad), (uint32_t (ObjUntyped::**)(void))0))();
    (((struct ObjUntyped *)(&self->points))->*am_pmf_at((const void *)(fn_48a0ad), (uint32_t (ObjUntyped::**)(void))0))();
    (((struct ObjUntyped *)(&self->pairs))->*am_pmf_at((const void *)(fn_48a0ad), (uint32_t (ObjUntyped::**)(void))0))();

    self->member_vtable = g_vtbl_4a0c50;
    if (self->field_0x028 != 0)
        lib_operator_delete((uint32_t)self->field_0x028);

    self->member_vtable = (const struct CSpriteSequenceMemberVtable *)(g_vtbl_4a1cc4);
    ((struct ObjUntyped *)(&self->field_0x004))->fn_48c6d3();
}

struct SpriteSequencePair {
    uint32_t field_0x000;
    uint32_t field_0x004;
};

static void read_sequence_dword(struct CArchive *archive, uint32_t *destination)
{
    uint32_t next = (uint32_t)(uintptr_t)archive->cursor + 4u;
    uint32_t end = (uint32_t)(uintptr_t)archive->end;
    if (next > end)
        ((struct ObjUntyped *)((int32_t)(uintptr_t)archive))->lib_CArchive_FillBuffer(next - end);

    memcpy(destination, archive->cursor, sizeof(*destination));
    archive->cursor += sizeof(*destination);
}

static struct SpriteSequencePair *read_sequence_pair(struct CArchive *archive)
{
    struct SpriteSequencePair *pair =
        (struct SpriteSequencePair *)(uintptr_t)lib_operator_new(sizeof(*pair));
    read_sequence_dword(archive, &pair->field_0x000);
    read_sequence_dword(archive, &pair->field_0x004);
    return pair;
}

/* 0x428c30 */
void CSpriteSequence::Serialize(struct CArchive *archive)
{
    struct CSpriteSequence *seq = AM_THIS;
    AM_TRACE(0x428c30);
    if (!(archive->mode & 1u))
        return;

    int32_t archive_address = (int32_t)(uintptr_t)archive;
    uint32_t version;
    ((struct CArchive *)(archive))->CArchive_ReadDword_429210(&version);
    struct CArchive *stream = (struct CArchive *)(uintptr_t)
        lib_operator_CArchive_CString((uint32_t)archive_address, &seq->field_0x004);
    read_sequence_dword(stream, &seq->slot_key);
    stream = ((struct CArchive *)(stream))->CArchive_ReadDword_429210(&seq->frame_index);
    stream = ((struct CArchive *)(stream))->CArchive_ReadDword_429210(&seq->frames_per_second);
    stream = ((struct CArchive *)(stream))->CArchive_ReadDword_429210(&seq->field_0x014);
    stream = ((struct CArchive *)(stream))->CArchive_ReadDword_429210((uint32_t *)&seq->entry_count);
    ((struct CArchive *)(stream))->CArchive_ReadDword_429210((uint32_t *)&seq->entry_count_multiplier);
    if (version == 3)
        ((struct CArchive *)(archive))->CArchive_ReadDword_429210(&seq->version);
    else
        seq->version = 0;

    int32_t count = seq->entry_count;
    uint32_t *data = (uint32_t *)(uintptr_t)(uint32_t)seq->field_0x028;
    if (count == 0) {
        if (data != NULL) {
            lib_operator_delete((uint32_t)(uintptr_t)data);
            seq->field_0x028 = 0;
        }
        seq->element_capacity = 0;
        seq->element_count = 0;
    } else if (data == NULL) {
        seq->field_0x028 = lib_operator_new((uint32_t)count * 4u);
        Mem_ZeroDwords((void *)(uintptr_t)(uint32_t)seq->field_0x028, count);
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
        int32_t capacity = (int32_t)((uint32_t)seq->element_capacity + (uint32_t)growth);
        if (capacity < count)
            capacity = count;

        int32_t allocation = lib_operator_new((uint32_t)capacity * 4u);
        uint32_t *new_data = (uint32_t *)(uintptr_t)(uint32_t)allocation;
        memcpy(new_data, (const void *)(uintptr_t)(uint32_t)seq->field_0x028,
               (uint32_t)seq->element_count * 4u);
        int32_t old_count = seq->element_count;
        Mem_ZeroDwords(new_data + old_count, (int32_t)((uint32_t)count - (uint32_t)old_count));
        lib_operator_delete((uint32_t)seq->field_0x028);
        seq->element_count = count;
        seq->field_0x028 = allocation;
        seq->element_capacity = capacity;
    } else {
        int32_t old_count = seq->element_count;
        if (count > old_count)
            Mem_ZeroDwords(data + old_count, (int32_t)((uint32_t)count - (uint32_t)old_count));
        seq->element_count = count;
    }

    ((struct ObjUntyped *)((int32_t)(uintptr_t)&seq->pairs))->lib_CPtrArray_SetSize(seq->entry_count, -1);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)&seq->points))->lib_CPtrArray_SetSize(seq->entry_count, -1);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)&seq->field_0x060))->lib_CPtrArray_SetSize((int32_t)((uint32_t)seq->entry_count_multiplier * (uint32_t)seq->entry_count), -1);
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
        seq->field_0x060.data[i] = pair;
    }
}

/* 0x428fe0 */
void CSpriteSequenceMember::CSpriteSequenceMember_Destructor(void)
{
    struct CSpriteSequenceMember * self = this;
    AM_TRACE(0x428fe0);

    self->vtable = g_vtbl_4a0c50;
    if (self->data != NULL) {
        lib_operator_delete((uint32_t)self->data);
    }
    self->vtable = (const struct CSpriteSequenceMemberVtable *)g_vtbl_4a1cc4;
}

/* 0x429040 */
void CSpriteSequenceMember::DwordArray_Serialize(struct CArchive *ar)
{
    struct CSpriteSequenceMember * self = this;
    AM_TRACE(0x429040);

    if (!(ar->mode & 1)) {
        ((struct CArchive *)(ar))->lib_CArchive_WriteCount(self->size);
    } else {
        int32_t count = ((struct CArchive *)(ar))->lib_CArchive_ReadCount();
        if (count == 0) {
            if (self->data != NULL) {
                lib_operator_delete((uint32_t)self->data);
                self->data = NULL;
            }
            self->capacity = 0;
            self->size = 0;
        } else if (self->data == NULL) {
            self->data = (void *)lib_operator_new(count * 4);
            memset(self->data, 0, (uint32_t)count * 4);
            self->capacity = count;
            self->size = count;
        } else if (count <= self->capacity) {
            if (count > self->size) {
                uint32_t *elements = (unsigned int *)(self->data);
                memset(elements + self->size, 0, (uint32_t)(count - self->size) * 4);
            }
            self->size = count;
        } else {
            int32_t grow = self->grow_by;
            int32_t new_capacity;
            uint32_t *new_data;
            uint32_t *tail;
            if (grow == 0) {
                grow = self->size / 8;
                if (grow < 4) {
                    grow = 4;
                } else if (grow > 0x400) {
                    grow = 0x400;
                }
            }
            new_capacity = self->capacity + grow;
            if (count >= new_capacity) {
                new_capacity = count;
            }
            new_data = (uint32_t *)lib_operator_new(new_capacity * 4);
            memcpy(new_data, self->data, (uint32_t)self->size * 4);
            tail = new_data + self->size;
            memset(tail, 0, (uint32_t)(count - self->size) * 4);
            lib_operator_delete((uint32_t)self->data);
            self->data = new_data;
            self->size = count;
            self->capacity = new_capacity;
        }
    }

    if (!(ar->mode & 1)) {
        ((struct ObjUntyped *)((int32_t)ar))->lib_CArchive_Write((int32_t)self->data, self->size << 2);
    } else {
        ((struct ObjUntyped *)((int32_t)ar))->lib_CArchive_Read((int32_t)self->data, self->size * 4);
    }
}

/* 0x4291d0 */
uint32_t ObjUntyped::CSpriteSequenceMember_ScalarDeletingDestructor(uint8_t arg_2)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4291d0);
    ((struct CSpriteSequenceMember *)((struct CSpriteSequenceMember *)(uintptr_t)arg_1))->CSpriteSequenceMember_Destructor();
    if (arg_2 & 0x1) {
        lib_operator_delete(arg_1);
    }
    return arg_1;
}

/* 0x4291f0 */
uint32_t AM_STDCALL Mem_ZeroDwords(void *arg_1, int32_t arg_2)
{
    AM_TRACE(0x4291f0);
    uint32_t *edi = (uint32_t *)arg_1;
    uint32_t count = (uint32_t)arg_2;

    while (count != 0) {
        *edi = 0;
        edi = edi + 1;
        count = count - 1;
    }

    return 0;
}

/* 0x429210 */
struct CArchive * CArchive::CArchive_ReadDword_429210(uint32_t *out)
{
    struct CArchive * self = this;
    AM_TRACE(0x429210);
    if ((uintptr_t)self->cursor + 4 > (uintptr_t)self->end) {
        ((struct ObjUntyped *)((int32_t)self))->lib_CArchive_FillBuffer((uint32_t)((uintptr_t)self->cursor - (uintptr_t)self->end + 4));
    }
    *out = *(uint32_t *)self->cursor;
    self->cursor += 4;
    return self;
}

/* 0x429250 */
int32_t AM_FASTCALL LoadAxsFile(char *path, uint32_t flags)
{
    AM_TRACE(0x429250);
    struct CFile file;
    struct AFX_EXCEPTION_LINK exception_link;
    struct CArchive archive;
    char extension[4];
    struct CSpriteCatalog *catalog;
    uint32_t result = 0;
    uint32_t len;

    ((struct ObjUntyped *)(&file))->lib_CFile_ctor();
    if (((struct ObjUntyped *)(&file))->lib_CFile_Open_member(path, 0, NULL) == 0) {
        ((struct ObjUntyped *)(&file))->lib_CFile_dtor();
        return 0;
    }

    catalog = AM_NEW_OBJECT(CSpriteCatalog);
    result = (uint32_t)(uintptr_t)catalog;

    len = (uint32_t)strlen(path);
    memcpy(extension, path + len - 3, 4);
    crt_strupr(extension);
    if (strcmp(extension, (const char *)a_4b4304) == 0)
        flags |= 0x200;

    catalog->SpriteCatalog_SetFlags(flags);

    ((struct ObjUntyped *)(&exception_link))->lib_ExceptionLink_ctor();
    ((struct CArchive *)(&archive))->lib_CArchive_ctor(&file, 1, 0x1000, NULL);
    catalog->Serialize(&archive);
    ((struct CArchive *)(&archive))->lib_CArchive_dtor();
    lib_AfxTryCleanup();

    ((struct ObjUntyped *)(&file))->lib_CFile_dtor();
    return (int32_t)result;
}

/* 0x4293e0 */
void CSpriteCatalog::SpriteCatalog_Release(void)
{
    struct CSpriteCatalog *catalog = AM_THIS;
    AM_TRACE(0x4293e0);
    if (catalog != NULL) {
        AM_DELETE_OBJECT(catalog);
    }
}

/* 0x4293f0 */
uint32_t AM_FASTCALL CSpriteCatalog_SetupSlotsFromTable_Forward_4293f0(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x4293f0);
    return ((struct CSpriteCatalog *)(uintptr_t)arg_1)->CSpriteCatalog_SetupSlotsFromTable_428580((struct CatalogSlotTable *)((void *)arg_2));
}

/* 0x429400 */
uint32_t Rec429400Table::Table429400_ResolveMissingValuesFromSource(struct Rec429400Table *src)
{
    struct Rec429400Table * tbl = this;
    AM_TRACE(0x429400);

    uint32_t result = 1;
    int32_t i;

    if (tbl->count <= 0) {
        return result;
    }

    for (i = 0; i < tbl->count; i++) {
        struct Rec429400Entry *ent = &tbl->entries[i];

        if (ent->value == 0) {
            if (src != NULL && src->count > 0) {
                int32_t j;

                for (j = 0; j < src->count; j++) {
                    if (ent->key == src->entries[j].key) {
                        ent->value = src->entries[j].value;
                        ent->flag = 1;
                        break;
                    }
                }
            }

            if (ent->value == 0) {
                result = 0;
            }
        }
    }

    return result;
}

/* 0x4294c0 */
uint32_t ObjE4SeqTable::AnimSeq_DeleteAll(void)
{
    struct ObjE4SeqTable * table = this;
    AM_TRACE(0x4294c0);
    uint32_t result = 1;
    int32_t count = table->entry_count;
    struct ObjE4SeqEntry *entry = table->sequence_entries;

    for (int32_t i = 0; i < count; ++i, ++entry) {
        if (entry->anim_seq != NULL && entry->deleted == 0) {
            ShowError(s_4b4308);
            result = 0;
        }
        entry->anim_seq = NULL;
        entry->deleted = 0;
    }

    return result;
}

/* 0x429520 */
uint32_t thunk_AfxTryCleanup_429520(void)
{
    AM_TRACE(0x429520);
    return lib_AfxTryCleanup();
}

AM_EXTERN_C_END
