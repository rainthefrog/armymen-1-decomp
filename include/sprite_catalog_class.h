#pragma once
#ifdef __cplusplus
#include "am.h"
#include <stdint.h>

extern "C++" {

struct CObjectBase {
    virtual const void *GetRuntimeClass() { return 0; }
    virtual ~CObjectBase() {}
    virtual void Serialize(struct CArchive *ar) { (void)ar; }
    virtual void Slot3() {}
    virtual void Slot4(uint32_t arg) { (void)arg; }
};

#define AM_DELETE_OBJECT(obj) delete (obj)

struct CSpriteCatalog : public CObjectBase {
    int32_t entry_count;
    struct CSpriteCatalogEntry *entries;
    struct CatalogSlotTable *slot_table;
    uint32_t flags;
    struct CString name;
    int32_t objects_size;
    struct CObArray objects;
    uint32_t field_0x030;

    CSpriteCatalog();
    virtual const void *GetRuntimeClass();
    virtual ~CSpriteCatalog();
    virtual void Serialize(struct CArchive *ar);

    void CSpriteCatalog_428150();
    uint32_t Obj_DeleteAllInObArray1c();
    uint32_t SpriteCatalog_SetFlags(uint32_t new_flags);
    uint32_t CSpriteCatalog_428360(struct CArchive *ar);
    uint32_t CSpriteCatalog_SetupSlotsFromTable_428580(struct CatalogSlotTable *table);
    void CSpriteCatalog_428900();
    void SpriteCatalog_Release();
};

struct CSpriteSequence : public CObjectBase {
    struct CString field_0x004;
    uint32_t slot_key;
    uint32_t frame_index;
    uint32_t frames_per_second;
    uint32_t field_0x014;
    int32_t entry_count;
    int32_t entry_count_multiplier;
    uint32_t version;
    const struct CSpriteSequenceMemberVtable *member_vtable;
    union {
        int32_t field_0x028;
        uint32_t *element_buffer;
    };
    int32_t element_count;
    int32_t element_capacity;
    int32_t growth;
    struct CPtrArray pairs;
    struct CPtrArray points;
    struct CPtrArray field_0x060;
    uint32_t field_0x074;

    CSpriteSequence();
    virtual const void *GetRuntimeClass();
    virtual ~CSpriteSequence();
    virtual void Serialize(struct CArchive *archive);

    void CSpriteSequence_428b20();
};

}
#endif
