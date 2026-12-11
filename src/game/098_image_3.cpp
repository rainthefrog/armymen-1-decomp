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

#include "hybrid/098_image_3.h"

/* 0x44bf10 */
uint32_t AM_FASTCALL LoadObject_Bmp(void *arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6)
{
    AM_TRACE(0x44bf10);
    uint32_t result;
    char local_buf[20];

    if (g_4bcd04 != 0) {
        result = (unsigned int)(Objects_AcquireByKey(arg_2, arg_3, arg_4));
        *(uint32_t *)arg_1 = result;
        return result;
    }

    void *mem = (void *)lib_malloc(0x48);
    *(void **)arg_1 = mem;

    for (int i = 0; i < 0x12; i++) {
        ((uint32_t *)mem)[i] = 0;
    }

    lib_sprintf(local_buf, s_4be590, arg_3, arg_2, arg_1);
    Image_Load((struct Image *)(arg_4), (const char *)(arg_5), arg_6);

    return 0;
}

/* 0x44bf90 */
uint32_t AM_FASTCALL Sha_LoadObject(void *arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6)
{
    struct Image **slot = (struct Image **)arg_1;
    struct Image *obj;
    char name[0x14];

    AM_TRACE(0x44bf90);
    if (g_4bcd04 != 0) {
        obj = (struct Image *)(uintptr_t)Objects_AcquireByKey(arg_2, arg_3, arg_4);
        *slot = obj;
        if (obj == NULL)
            return 0;
        obj->remap_table = (const uint8_t *)(uintptr_t)arg_6;
        return (uint32_t)(uintptr_t)obj;
    }
    obj = (struct Image *)(uintptr_t)lib_malloc(sizeof(struct Image));
    *slot = obj;
    memset(obj, 0, sizeof(struct Image));
    lib_sprintf(name, s_4be5a0, (const char *)(uintptr_t)arg_5, arg_3, arg_4);
    return Image_ZeroAndLoadRunLengthMask_444660(*slot, name, (const uint8_t *)(uintptr_t)arg_6);
}

/* 0x44c020 */
uint32_t ObjUntyped::ImagePtr_ReleaseAndClear_44c020(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x44c020);
    void *esi = arg_1;
    uint32_t *ecx = (uint32_t *)esi;

    if (*ecx != 0) {
        if (g_4bcd04 != 0) {
            ((struct Image *)(*ecx))->ObjSlots_DecrementRef();
            *ecx = 0;
            return 0;
        }
        ((struct Image *)(esi))->Image_Release();
        lib_free((void *)*ecx);
        *ecx = 0;
    }
    return 0;
}

/* 0x44c060 */
uint32_t Table697608_AllocAndInitEntries(void)
{
    AM_TRACE(0x44c060);
    uint32_t ebx = 0;
    uint32_t ebp = 0xffffffff;
    uint32_t esi = (uint32_t)a_697608;
    uint32_t edi;

    g_6975fc = 0;
    g_6975f8 = 0;

    do {
        uint16_t *ptr = (uint16_t *)(esi - 4);
        ptr[0] = (uint16_t)ebx;
        ptr[1] = (uint16_t)ebp;
        ptr[2] = (uint16_t)ebp;

        uint32_t mem = lib_malloc(0x40);
        *(uint32_t *)(esi - 8) = mem;

        edi = mem;
        {
            uint32_t *dst = (uint32_t *)edi;
            int i;
            for (i = 0; i < 0x10; i++) {
                dst[i] = 0;
            }
        }

        *(uint32_t *)mem = 0xfffffffe;

        CreateObject(0x60, 0x60, (struct ObjE4 *)((void *)mem), 0);

        esi += 12;
        ebx++;
    } while (esi < (uint32_t)a_698d78);

    return 0;
}

/* 0x44c0d0 */
void List6975f8_FreeAll(void)
{
    AM_TRACE(0x44c0d0);

    struct IndexLinkNode *rec = g_697600_recs;
    int32_t edi = -1;

    do {
        if (rec->obj_e4_ptr != NULL) {
            ((struct ObjUntyped *)((uint32_t)(uintptr_t)rec->obj_e4_ptr))->ObjE4_ClearBit0ChainThenReleaseEntryArray();
            lib_free(rec->obj_e4_ptr);
            rec->obj_e4_ptr = NULL;
        }
        rec->next_index = (int16_t)edi;
        rec->previous_index = (int16_t)edi;
        rec++;
    } while ((void *)rec < a_698d70);

    g_6975fc = 0;
    g_6975f8 = 0;
}

/* 0x44c120 */
struct IndexLinkNode * List6975f8_AppendNode(void)
{
    int32_t n;

    AM_TRACE(0x44c120);
    if (g_6975f8 > 0x1c2)
        List6975f8_FreeNodesOutsideRect4e2fd4();
    n = ++g_6975f8;
    g_697600_recs[n].index = (int16_t)n;
    g_697600_recs[n].previous_index = (int16_t)g_6975fc;
    g_697600_recs[n].next_index = -1;
    g_697600_recs[g_6975fc].next_index = (int16_t)n;
    g_6975fc = n;
    return &g_697600_recs[n];
}

/* 0x44c180 */
int32_t ObjUntyped::List6975f8_RemoveNode(void)
{
    void * self_ = (void *)this;
    struct IndexLinkNode *node = (struct IndexLinkNode *)self_;
    struct IndexLinkNode *last;
    struct ObjE4 *object;
    void *saved_object;
    int32_t next_index;
    int32_t node_index;
    int32_t replacement_index;

    AM_TRACE(0x44c180);
    saved_object = node->obj_e4_ptr;
    object = (struct ObjE4 *)saved_object;
    if ((object->flags_linked_0x2 & 1u) != 0) {
        object->flags_linked_0x2 &= ~1u;
        ObjE4_ForceRelinkGridCells_42d4e0(saved_object, 0);
    }

    next_index = (int32_t)node->next_index;
    g_697600_recs[(int32_t)node->previous_index].next_index =
        (int16_t)node->next_index;
    if (node->next_index > 0) {
        g_697600_recs[(int32_t)node->next_index].previous_index =
            node->previous_index;
    }

    node_index = (int32_t)node->index;
    if (g_6975fc == node_index) {
        g_6975fc = (int32_t)node->previous_index;
    }

    last = &g_697600_recs[g_6975f8];
    if (node_index != g_6975f8) {
        replacement_index = (int32_t)last->previous_index;
        g_697600_recs[replacement_index].next_index = (int16_t)node_index;
        if (last->next_index > 0) {
            g_697600_recs[(int32_t)last->next_index].previous_index =
                (int16_t)node_index;
        }
        if (next_index == (int32_t)last->index) {
            next_index = node_index;
        }

        node->obj_e4_ptr = last->obj_e4_ptr;
        node->index = last->index;
        node->previous_index = last->previous_index;
        node->next_index = last->next_index;
        node->unknown_0x00a[0] = last->unknown_0x00a[0];
        node->unknown_0x00a[1] = last->unknown_0x00a[1];
        last->obj_e4_ptr = saved_object;
        node->index = (int16_t)node_index;

        if (g_6975fc == g_6975f8) {
            g_6975fc = node_index;
        }
    }

    last->next_index = -1;
    last->previous_index = -1;
    g_6975f8--;
    return next_index;
}

/* 0x44c290 */
int32_t List6975f8_FreeNodesOutsideRect4e2fd4(void)
{
    AM_TRACE(0x44c290);

    if (g_6975f8 <= 0x1c2) {
        return g_6975f8;
    }

    {
        struct tagRECT loc_0c;
        int32_t remaining = 0x32;
        int32_t index = (int16_t)g_697608;
        int32_t result;

        for (;;) {
            struct IndexLinkNode *rec = &g_697600_recs[index];
            struct ObjE4 *obj = (struct ObjE4 *)(rec->obj_e4_ptr);

            result = (int32_t)Rect_Intersect(
                &g_4e2fd4_viewport,
                (const struct tagRECT *)&obj->rect_left,
                &loc_0c);
            if (result != 0) {
                index = rec->next_index;
                if (index <= 0) {
                    break;
                }
                continue;
            } else {
                result = ((struct ObjUntyped *)(rec))->List6975f8_RemoveNode();
                --remaining;
                if (remaining <= 0) {
                    break;
                }
                index = rec->next_index;
                if (result > 0) {
                    continue;
                }
                break;
            }
        }

        if (remaining > 0) {
            index = (int16_t)g_697608;
            do {
                result = ((struct ObjUntyped *)(&g_697600_recs[index]))->List6975f8_RemoveNode();
                --remaining;
            } while (remaining != 0);
        }

        return result;
    }
}

/* 0x44c320 */
void InitObjectSlots(void)
{
    AM_TRACE(0x44c320);

    struct SlotPoolEntry *rec = (struct SlotPoolEntry *)a_698d90;
    uint32_t slot = 0;

    g_slotPoolFreeHead = 0;
    g_698d88 = 0;

    do {
        struct ObjE4 *obj;

        rec->slot_index = (int16_t)slot;
        rec->field_0x006 = (int16_t)0xffff;
        rec->field_0x008 = (int16_t)0xffff;

        obj = (struct ObjE4 *)(uintptr_t)lib_malloc(0x40);
        rec->field_0x000 = obj;

        memset(obj, 0, 0x40);
        obj->flags_linked_0x2 = 0xfffffffe;

        CreateObject(0x80, 0x80, obj, 0);

        rec++;
        slot++;
    } while ((uintptr_t)&rec->field_0x008 < (uintptr_t)a_699248);
}

/* 0x44c390 */
uint32_t List698d88_FreeAll(void)
{
    AM_TRACE(0x44c390);

    struct SlotPoolEntry *entries = (struct SlotPoolEntry *)(uintptr_t)a_698d90;
    size_t count = ((uintptr_t)a_699240 - (uintptr_t)a_698d90) / sizeof(struct SlotPoolEntry);
    uint32_t result = 0;

    for (size_t i = 0; i < count; i++) {
        struct ObjE4 *object = entries[i].field_0x000;
        if (object != NULL) {
            ((struct ObjUntyped *)((uint32_t)(uintptr_t)object))->ObjE4_ClearBit0ChainThenReleaseEntryArray();
            result = lib_free(entries[i].field_0x000);
            entries[i].field_0x000 = NULL;
        }
        entries[i].field_0x008 = -1;
        entries[i].field_0x006 = -1;
    }

    g_slotPoolFreeHead = 0;
    g_698d88 = 0;
    return result;
}

/* 0x44c3e0 */
uint32_t Pool698d88_AllocEntry(void)
{
    struct SlotPoolEntry *table = (struct SlotPoolEntry *)a_698d90;
    uint32_t index;
    uint32_t previous;

    AM_TRACE(0x44c3e0);
    if ((int32_t)g_698d88 > 0x5a)
        Pool698d88_FreeEntriesOutsideRect4e2fd4();

    index = g_698d88 + 1U;
    g_698d88 = index;
    table[index].slot_index = (int16_t)index;
    table[index].field_0x006 = (int16_t)g_slotPoolFreeHead;
    table[index].field_0x008 = -1;

    previous = g_slotPoolFreeHead;
    table[previous].field_0x008 = (int16_t)index;
    g_slotPoolFreeHead = index;
    return (uint32_t)&table[index];
}

/* 0x44c440 */
int32_t SlotPoolEntry::Pool698d88_RemoveEntry(void)
{
    struct SlotPoolEntry * entry = this;
    AM_TRACE(0x44c440);
    volatile struct SlotPoolEntry *slot = entry;
    volatile struct SlotPoolEntry *table = (volatile struct SlotPoolEntry *)(a_698d90);
    struct ObjE4 *object = slot->field_0x000;
    uint32_t flags = object->flags_linked_0x2;
    if (flags & 1u) {
        object->flags_linked_0x2 = flags & ~1u;
        ObjE4_ForceRelinkGridCells_42d4e0(object, 0);
    }

    int32_t next = slot->field_0x008;
    table[slot->field_0x006].field_0x008 = (int16_t)next;
    int16_t link = slot->field_0x008;
    if (link > 0)
        table[link].field_0x006 = slot->field_0x006;

    if (g_slotPoolFreeHead == (uint32_t)(int32_t)slot->slot_index)
        g_slotPoolFreeHead = (uint32_t)(int32_t)slot->field_0x006;

    int16_t index = slot->slot_index;
    uint32_t last_index = g_698d88;
    volatile struct SlotPoolEntry *last =
        (volatile struct SlotPoolEntry *)((uintptr_t)table + last_index * 12u);
    if ((uint32_t)(int32_t)index != last_index) {
        table[last->field_0x006].field_0x008 = index;
        link = last->field_0x008;
        if (link > 0)
            table[link].field_0x006 = slot->slot_index;

        int16_t moved_index = last->slot_index;
        index = slot->slot_index;
        if (next == moved_index)
            next = index;

        slot->field_0x000 = last->field_0x000;
        slot->field_0x004_word = last->field_0x004_word;
        slot->field_0x008_word = last->field_0x008_word;
        last->field_0x000 = object;
        slot->slot_index = index;

        if (g_slotPoolFreeHead == g_698d88)
            g_slotPoolFreeHead = (uint32_t)(int32_t)index;
    }

    last->field_0x008 = -1;
    last->field_0x006 = -1;
    --g_698d88;
    return next;
}

/* 0x44c550 */
int32_t Pool698d88_FreeEntriesOutsideRect4e2fd4(void)
{
    AM_TRACE(0x44c550);
    struct SlotPoolEntry *table = (struct SlotPoolEntry *)a_698d90;
    struct SlotPoolEntry *entry;
    RECT out;
    int32_t ebx;
    int32_t idx;
    int32_t ret;

    ret = (int32_t)g_698d88;
    if (ret > 0x5a) {
        idx = (int32_t)(int16_t)g_698d98;
        ebx = 10;
        for (;;) {
            entry = &table[idx];
            ret = (int32_t)Rect_Intersect(&g_4e2fd4_viewport,
                                     (const struct tagRECT *)&entry->field_0x000->rect_left,
                                     &out);
            if (ret == 0) {
                ret = ((struct SlotPoolEntry *)(entry))->Pool698d88_RemoveEntry();
                ebx--;
                if (ebx <= 0)
                    break;
            } else {
                ret = (int32_t)entry->field_0x008;
            }
            if (ret <= 0)
                break;
            idx = ret;
        }

        ret = (int32_t)(int16_t)g_698d98;
        if (ebx > 0) {
            do {
                ret = ((struct SlotPoolEntry *)(&table[ret]))->Pool698d88_RemoveEntry();
                ebx--;
            } while (ebx != 0);
        }
    }
    return ret;
}

/* 0x44c5e0 */
uint32_t AM_FASTCALL ObjSlotList_InitAllocEntries(void *arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6)
{
    AM_TRACE(0x44c5e0);

    void *ebx = arg_1;
    int32_t esi = arg_2;
    uint32_t malloc_result;
    int32_t ebp = 0;
    void *edi;

    ((int32_t *)ebx)[2] = esi;
    ((int32_t *)ebx)[3] = (int32_t)arg_3;
    ((int32_t *)ebx)[1] = 0;
    ((int32_t *)ebx)[0] = 0;

    malloc_result = lib_malloc((uint32_t)(esi * 0x34));
    ((void **)ebx)[4] = (void *)malloc_result;

    if (esi > 0) {
        uint32_t i = 0;
        do {
            uint8_t *slot = (uint8_t *)(uintptr_t)malloc_result + i;
            *(int16_t *)(slot + 0x2c) = (int16_t)ebp;
            *(int16_t *)(slot + 0x30) = (int16_t)0xffff;
            *(int16_t *)(slot + 0x2e) = (int16_t)0xffff;

            edi = (void *)lib_malloc(0x40);
            *(uint32_t *)(slot + 0x20) = (uint32_t)(uintptr_t)edi;

            {
                uint32_t *p = (uint32_t *)edi;
                int32_t j;
                for (j = 0x10; j > 0; j--) {
                    *p++ = 0;
                }
            }

            ((uint32_t *)edi)[0] = 0xfffffffe;

            CreateObject((int32_t)arg_4, (int32_t)arg_5, (struct ObjE4 *)edi, arg_6);

            ebp++;
            i += 0x34;
        } while (ebp < esi);
    }

    return malloc_result;
}

/* 0x44c690 */
void NodePool::LinkedRecArray_FreeAll(void)
{
    struct NodePool * pool = this;
    int32_t i;

    AM_TRACE(0x44c690);
    if (pool->pool_array == NULL) {
        return;
    }

    for (i = 0; i < pool->capacity; i++) {
        if (pool->pool_array[i].sprite != NULL) {
            ((struct ObjUntyped *)((uint32_t)(uintptr_t)pool->pool_array[i].sprite))->ObjE4_ClearBit0ChainThenReleaseEntryArray();
            lib_free(pool->pool_array[i].sprite);
            pool->pool_array[i].sprite = NULL;
        }
        pool->pool_array[i].next_index = -1;
        pool->pool_array[i].prev_index = -1;
    }

    lib_free(pool->pool_array);
    pool->pool_array = NULL;
    pool->tail_active_slot_index = 0;
    pool->last_slot_index = 0;
    pool->compaction_headroom = 0;
    pool->capacity = 0;
}

/* 0x44c710 */
struct PoolNode * NodePool::LinkedRecArray_AppendRecord(void)
{
    struct NodePool * pool = this;
    int32_t idx;

    AM_TRACE(0x44c710);

    if (pool->last_slot_index > (int32_t)((uint32_t)pool->capacity - (uint32_t)pool->compaction_headroom)) {
        ((struct NodePool *)(pool))->LinkedRecArray_FreeRecordsOutsideRect4e2fd4();
    }

    idx = (int32_t)((uint32_t)pool->last_slot_index + 1U);
    pool->last_slot_index = idx;

    pool->pool_array[idx].slot_index = (int16_t)idx;
    pool->pool_array[idx].prev_index = (int16_t)pool->tail_active_slot_index;
    pool->pool_array[idx].next_index = -1;
    pool->pool_array[pool->tail_active_slot_index].next_index = (int16_t)idx;
    pool->tail_active_slot_index = idx;

    return &pool->pool_array[idx];
}

/* 0x44c780 */
int32_t AM_FASTCALL LinkedRecArray_RemoveRecord(struct NodePool *pool, struct PoolNode *entry)
{
    volatile struct ObjE4 *image;
    volatile struct PoolNode *slot;
    volatile int32_t old_next;
    volatile int32_t entry_index;
    volatile int16_t entry_slot;
    volatile int16_t slot_prev;
    volatile int16_t slot_next;
    volatile struct NodePool *vpool = pool;
    volatile struct PoolNode *ventry = entry;

    AM_TRACE(0x44c780);

    image = ventry->sprite;
    if ((image->flags_linked_0x2 & 1) != 0) {
        image->flags_linked_0x2 &= ~1u;
        ObjE4_ForceRelinkGridCells_42d4e0((void *)(image), 0);
    }

    old_next = ventry->next_index;
    vpool->pool_array[ventry->prev_index].next_index = ventry->next_index;
    if (ventry->next_index > 0)
        vpool->pool_array[ventry->next_index].prev_index = ventry->prev_index;

    if (vpool->tail_active_slot_index == ventry->slot_index)
        vpool->tail_active_slot_index = ventry->prev_index;

    entry_slot = ventry->slot_index;
    entry_index = vpool->last_slot_index;
    slot = &vpool->pool_array[entry_index];
    if ((int32_t)entry_slot != entry_index) {
        slot_prev = slot->prev_index;
        vpool->pool_array[slot_prev].next_index = entry_slot;
        slot_next = slot->next_index;
        if (slot_next > 0)
            vpool->pool_array[slot_next].prev_index = entry_slot;

        if (old_next == slot->slot_index)
            old_next = entry_slot;

        {
#ifdef _MSC_VER
            struct PoolNode saved = *(struct PoolNode *)slot;
            *(struct PoolNode *)ventry = saved;
#else
            struct PoolNode saved = *slot;
            *ventry = saved;
#endif
            slot->sprite = (struct ObjE4 *volatile )(image);
            ventry->slot_index = entry_slot;
        }

        if (vpool->tail_active_slot_index == vpool->last_slot_index)
            vpool->tail_active_slot_index = entry_slot;
    }

    slot->next_index = -1;
    slot->prev_index = -1;
    vpool->last_slot_index--;
    return old_next;
}

/* 0x44c890 */
void NodePool::LinkedRecArray_FreeRecordsOutsideRect4e2fd4(void)
{
    struct NodePool * pool = this;
    int32_t count;
    int32_t idx;

    AM_TRACE(0x44c890);

    count = pool->compaction_headroom;
    if (pool->last_slot_index <= (int32_t)((uint32_t)pool->capacity - (uint32_t)count)) {
        return;
    }

    idx = pool->pool_array[0].next_index;
    do {
        struct tagRECT overlap;
        if (Rect_Intersect(&g_4e2fd4_viewport,
                      (const struct tagRECT *)&pool->pool_array[idx].sprite->rect_left,
                      &overlap) == 0) {
            idx = LinkedRecArray_RemoveRecord(pool, &pool->pool_array[idx]);
            count--;
            if (count <= 0) {
                break;
            }
        } else {
            idx = pool->pool_array[idx].next_index;
        }
    } while (idx > 0);

    if (count > 0) {
        idx = pool->pool_array[0].next_index;
        do {
            idx = LinkedRecArray_RemoveRecord(pool, &pool->pool_array[idx]);
            count--;
        } while (count != 0);
    }
}

/* 0x44c920 */
uint32_t LoadObjects_BmpRowTable(void)
{
    uint32_t ret;
    int32_t row_idx;
    volatile struct BmpRowTableEntry *row;

    AM_TRACE(0x44c920);

    ret = (uint32_t)g_4bcd04;
    if (ret == 0U) {
        ret = ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4be5b0))->DriveManager_ChdirDotThenPath();
    }

    row = (volatile struct BmpRowTableEntry *)g_4be058_table;
    for (row_idx = 0; row_idx < 10; row_idx++, row++) {
        if (row->image_array == NULL) {
            uint32_t alloc_bytes = (uint32_t)row->image_count << 2;
            struct ObjE4Image **slots =
                (struct ObjE4Image **)(uintptr_t)lib_malloc(alloc_bytes);
            row->image_array = slots;
            memset(slots, 0, (uint32_t)row->image_count << 2);

            int32_t i = 0;
            if (row->image_count > 0) {
                do {
                    int32_t next_i = i + 1;
                    LoadObject_Bmp(&row->image_array[i], 0x19aU, row->file_name_prefix,
                              (uint32_t)next_i, (uint32_t)(uintptr_t)row,
                              0x480U);
                    i = next_i;
                } while (i < row->image_count);
            }
            ret = (uint32_t)i;
        }
    }

    return ret;
}

/* 0x44c9b0 */
uint32_t ImagePtrTable4be068_ReleaseAllAndFree(void)
{
    struct ImageSequence *table;
    int32_t i;

    AM_TRACE(0x44c9b0);
    table = (struct ImageSequence *)a_4be064;
    do {
        if (table->field_0x004 != NULL) {
            for (i = 0; i < table->field_0x000; i++) {
                ((struct ObjUntyped *)((void *)&table->field_0x004[i]))->ImagePtr_ReleaseAndClear_44c020();
            }
        }
        lib_free(table->field_0x004);
        table->field_0x004 = NULL;
        table++;
    } while ((uintptr_t)&table->field_0x004 < (uintptr_t)a_4be1a8);

    return 0;
}

/* 0x44ca00 */
int32_t AM_FASTCALL RecType0_Update(uint32_t index, struct PoolNode *effect, struct NodePool *owner)
{
    AM_TRACE(0x44ca00);
    (void)index;

    struct ObjE4 *sprite = effect->sprite;
    effect->elapsed_ms += g_game->frame_delta_ms;
    if (effect->elapsed_ms > effect->duration_ms) {
        if (effect->expiry_threshold != 0) {
            const struct ImageSequence *tab = &((const struct ImageSequence *)a_4be064)[effect->table_index];
            effect->stage_index++;
            if ((int32_t)effect->stage_index >= tab->field_0x000) {
                effect->stage_index = 0;
            }
            sprite->current_image = tab->field_0x004[effect->stage_index];
        }
        sprite->x = (int16_t)(sprite->x + effect->horizontal_sprite_step);
        sprite->y = (int16_t)(sprite->y + effect->vertical_sprite_step);
        sprite->height = (int16_t)(sprite->height + (uint16_t)effect->expiry_threshold);

        int16_t point[2];
        point[0] = sprite->x;
        point[1] = (int16_t)(sprite->y - sprite->height);
        if (Rect_ContainsPoint16(&g_4e3024, point) == 0) {
            return LinkedRecArray_RemoveRecord(owner, effect);
        }

        if (sprite->height > 0) {
            effect->expiry_threshold--;
        } else {
            int16_t y = sprite->y;
            int16_t x = sprite->x;
            sprite->height = 0;
            const uint8_t *grid = (const uint8_t *)(uintptr_t)g_mapCellFlags;
            if ((grid[((int32_t)(y >> 4) << (g_4e2fa4 & 31)) + (x >> 4)] & 1U) != 0U) {
                Obj_PlaySoundWithZeroArg_434b90((uint32_t)(uint16_t)x, (uint32_t)(uint16_t)y, 0x93U,
                          (uint32_t)(uintptr_t)a_4b4868, 0x45U, 0U, 0U, 0U, 0U, 0x3f1U);
                return LinkedRecArray_RemoveRecord(owner, effect);
            }
            int32_t bounce = (int32_t)effect->expiry_threshold;
            if (bounce >= -4) {
                struct ObjE4 *src = effect->sprite;
                struct ObjE4 *obj = (struct ObjE4 *)List6975f8_AppendNode()->obj_e4_ptr;
                obj->flags_linked_0x2 = 0x80000001U;
                obj->current_image = src->current_image;
                obj->x = src->x;
                obj->y = src->y;
                obj->field_0x008 = src->field_0x008;
                obj->field_0x03c = 0xdac;
                ObjE4_ForceRelinkGridCells_42d4e0(obj, 0U);
                return LinkedRecArray_RemoveRecord(owner, effect);
            }
            effect->expiry_threshold = (uint32_t)((bounce < 0 ? -bounce : bounce) - 3);
        }
        effect->elapsed_ms = 0;
    }
    ((struct ObjE4 *)(sprite))->ObjE4_ClampXYToRegionWithMargin32();
    ObjE4_ForceRelinkGridCells_42d4e0(sprite, 0U);
    return effect->next_index;
}

struct Rec44cba0Direction {
    uint32_t *field_0x000;
    uint16_t field_0x004;
    uint8_t unknown_0x006[2];
    uint16_t field_0x008;
    uint8_t unknown_0x00a[2];
    uint16_t field_0x00c;
    uint8_t unknown_0x00e[0x12];
};

struct Point44cba0 {
    uint16_t field_0x000;
    uint16_t field_0x002;
};

/* 0x44cba0 */
uint32_t AM_FASTCALL Rect_AppendRandomizedRecord_44cba0(void *arg_1, uint32_t arg_2, int32_t arg_3, int32_t arg_4, int32_t arg_5)
{
    const struct Point44cba0 *point = (const struct Point44cba0 *)arg_1;
    const struct Rec44cba0Direction *direction =
        (const struct Rec44cba0Direction *)a_4be068;
    struct PoolNode *record;
    struct ObjE4 *sprite;
    int32_t half;
    int32_t random_value;
    uint32_t result;

    AM_TRACE(0x44cba0);
    if (Rect_ContainsPoint16((void *)&g_4e3024, arg_1) == 0)
        return 0;

    record = ((struct NodePool *)((struct NodePool *)a_699248))->LinkedRecArray_AppendRecord();
    record->field_0x000 = 0;
    record->table_index = (uint32_t)arg_3;
    record->stage_index = 0;
    record->elapsed_ms = 0;

    half = arg_4 >> 1;
    if (arg_5 < 0) {
        random_value = (int32_t)lib_rand();
        record->field_0x014_dword = random_value % arg_4 - half;
        random_value = (int32_t)lib_rand();
        record->field_0x018_dword = random_value % arg_4 - half;
    } else {
        record->field_0x014_dword =
            (int32_t)(int64_t)(g_4ea778_dir_dx[arg_5] * (double)arg_4);
        record->field_0x018_dword =
            (int32_t)(int64_t)(g_4e9f78_dir_dy[arg_5] * (double)arg_4);
    }

    random_value = (int32_t)lib_rand();
    record->expiry_threshold = random_value % half + half;
    random_value = (int32_t)lib_rand();
    record->owner_id = 0;
    record->duration_ms = (uint32_t)(random_value % 75 + 25);

    sprite = record->sprite;
    sprite->flags_linked_0x2 = 0x80000001U;
    sprite->current_image = (struct ObjE4Image *)(uintptr_t)
        *direction[arg_3].field_0x000;
    sprite->x = (int16_t)(direction[arg_3].field_0x004 +
                                    point->field_0x000);
    sprite->y = (int16_t)(direction[arg_3].field_0x008 +
                                    point->field_0x002);
    sprite->field_0x03c = 0;
    sprite->height = (int16_t)direction[arg_3].field_0x00c;
    sprite->field_0x008 = arg_2;

    result = (uint32_t)arg_3 << 5;
    result = (result & 0xffff0000U) | direction[arg_3].field_0x00c;
    return result;
}

/* 0x44ccb0 */
int32_t ObjUntyped::Rect_AppendRandomizedRecords_44ccb0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    struct ActionState *obj = (struct ActionState *)(uintptr_t)arg_1;
    struct ObjE4 *sprite = obj->sprite;
    int32_t result;
    int32_t i;
    int32_t random_value;
    int32_t count;

    AM_TRACE(0x44ccb0);
    for (i = 0; i < 6; i++)
        result = (int32_t)Rect_AppendRandomizedRecord_44cba0(&sprite->x,
                                    sprite->field_0x008, i, 9, -1);

    random_value = (int32_t)lib_rand();
    count = random_value % 5 + 6;
    result = random_value / 5;
    if (count > 0) {
        i = count;
        do {
            random_value = (int32_t)lib_rand();
            result = (int32_t)Rect_AppendRandomizedRecord_44cba0(&sprite->x,
                                        sprite->field_0x008,
                                        random_value % 3 + 7, 9, -1);
            i--;
            if (i == 0)
                break;
        } while (1);
    }
    return result;
}

/* 0x44cd10 */
uint32_t ImageLists4be1a8_LoadAllBmps(void)
{
    AM_TRACE(0x44cd10);

    if (g_4bcd04 == 0) {
        ((struct ObjUntyped *)(s_4be5b0))->DriveManager_ChdirDotThenPath();
    }

    for (struct BmpRowTableEntry *row = &g_4be058_table[10];
         row < &g_4be058_table[23];
         row++) {
        if (row->image_array == NULL) {
            uint32_t count = (uint32_t)row->image_count;
            row->image_array = (struct ObjE4Image **)lib_malloc(count * 4);
            memset(row->image_array, 0, count * 4);

            if (row->image_count > 0) {
                for (uint32_t i = 0; i < count; i++) {
                    LoadObject_Bmp(&row->image_array[i], 0x19a,
                              row->file_name_prefix, i + 1, (uint32_t)row, 0x480);
                }
            }
        }
    }

    return 0;
}

/* 0x44cda0 */
uint32_t ImageLists4be1a8_ReleaseAndFreeAll(void)
{
    AM_TRACE(0x44cda0);
    struct ImageSequence *table = (struct ImageSequence *)(a_4be1a4);
    uint32_t result;

    do {
        if (table->field_0x004 != NULL) {
            for (int32_t i = 0; i < table->field_0x000; ++i) {
                ((struct ObjUntyped *)(&table->field_0x004[i]))->ImagePtr_ReleaseAndClear_44c020();
            }
        }
        result = lib_free(table->field_0x004);
        table->field_0x004 = NULL;
        ++table;
    } while ((uintptr_t)&table->field_0x004 < (uintptr_t)a_4be348);

    return result;
}

/* 0x44cdf0 */
int32_t AM_FASTCALL RecType1_Update(uint32_t index, struct PoolNode *effect, struct NodePool *owner)
{
    AM_TRACE(0x44cdf0);
    (void)index;

    struct ObjE4 *sprite = effect->sprite;
    effect->elapsed_ms += g_game->frame_delta_ms;
    if (effect->elapsed_ms > effect->duration_ms) {
        if (effect->expiry_threshold != 0) {
            const struct ImageSequence *tab = &((const struct ImageSequence *)a_4be1a4)[effect->table_index];
            effect->stage_index++;
            if ((int32_t)effect->stage_index >= tab->field_0x000) {
                effect->stage_index = 0;
            }
            sprite->current_image = tab->field_0x004[effect->stage_index];
        }
        sprite->x = (int16_t)(sprite->x + effect->horizontal_sprite_step);
        sprite->y = (int16_t)(sprite->y + effect->vertical_sprite_step);
        sprite->height = (int16_t)(sprite->height + (uint16_t)effect->expiry_threshold);

        int16_t point[2];
        point[0] = sprite->x;
        point[1] = (int16_t)(sprite->y - sprite->height);
        if (Rect_ContainsPoint16(&g_4e3024, point) == 0) {
            return LinkedRecArray_RemoveRecord(owner, effect);
        }

        if (sprite->height > 0) {
            effect->expiry_threshold--;
        } else {
            int16_t y = sprite->y;
            int16_t x = sprite->x;
            sprite->height = 0;
            const uint8_t *grid = (const uint8_t *)(uintptr_t)g_mapCellFlags;
            if ((grid[((int32_t)(y >> 4) << (g_4e2fa4 & 31)) + (x >> 4)] & 1U) != 0U) {
                Obj_PlaySoundWithZeroArg_434b90((uint32_t)(uint16_t)x, (uint32_t)(uint16_t)y, 0x93U,
                          (uint32_t)(uintptr_t)a_4b4868, 0x45U, 0U, 0U, 0U, 0U, 0x3f1U);
                return LinkedRecArray_RemoveRecord(owner, effect);
            }
            int32_t bounce = (int32_t)effect->expiry_threshold;
            if (bounce >= -4) {
                struct ObjE4 *src = effect->sprite;
                struct ObjE4 *obj = (struct ObjE4 *)List6975f8_AppendNode()->obj_e4_ptr;
                obj->flags_linked_0x2 = 0x80000001U;
                obj->current_image = src->current_image;
                obj->x = src->x;
                obj->y = src->y;
                obj->rect_left = 0;
                obj->field_0x024 = 0;
                obj->field_0x020 = 0;
                obj->bottom = 0;
                obj->field_0x008 = src->field_0x008;
                obj->field_0x03c = 0xdac;
                ObjE4_ForceRelinkGridCells_42d4e0(src, 0U);
                ObjE4_ForceRelinkGridCells_42d4e0(obj, 0U);
                return LinkedRecArray_RemoveRecord(owner, effect);
            }
            effect->expiry_threshold = (uint32_t)((bounce < 0 ? -bounce : bounce) - 3);
        }
        effect->elapsed_ms = 0;
    }
    ((struct ObjE4 *)(sprite))->ObjE4_ClampXYToRegionWithMargin32();
    ObjE4_ForceRelinkGridCells_42d4e0(sprite, 0U);
    return effect->next_index;
}

struct Point44cfa0 {
    uint16_t field_0x000;
    uint16_t field_0x002;
};

struct Data44cfa0 {
    uint32_t field_0x000;
    uint16_t field_0x004;
    uint8_t unknown_0x006[2];
    uint16_t field_0x008;
    uint8_t unknown_0x00a[2];
    uint16_t field_0x00c;
    uint8_t unknown_0x00e[0x12];
};

/* 0x44cfa0 */
uint32_t AM_FASTCALL Rect_AppendRecordType1WithRandomFieldsIfContainsPoint_44cfa0(void *arg_1, uint32_t arg_2, int32_t arg_3, int32_t arg_4)
{
    struct PoolNode *record;
    struct ObjE4 *sprite;
    struct Point44cfa0 *point;
    struct Data44cfa0 *data;
    int32_t half_bound;
    uint32_t index_offset;
    uint32_t result;

    AM_TRACE(0x44cfa0);
    if (Rect_ContainsPoint16((void *)a_4e3024, arg_1) == 0)
        return 0;

    record = (struct PoolNode *)(uintptr_t)((struct NodePool *)((struct NodePool *)a_699248))->LinkedRecArray_AppendRecord();
    record->field_0x000 = 1;
    record->table_index = (uint32_t)arg_3;
    record->stage_index = 0;
    record->elapsed_ms = 0;

    half_bound = arg_4 >> 1;
    record->field_0x014_dword = (uint32_t)(lib_rand() % arg_4 - half_bound);
    record->field_0x018_dword = (uint32_t)(lib_rand() % arg_4 - half_bound);
    record->expiry_threshold = (uint32_t)(lib_rand() % half_bound + half_bound);
    record->duration_ms = lib_rand() % 75 + 25;
    record->owner_id = 0;

    sprite = record->sprite;
    point = (struct Point44cfa0 *)arg_1;
    data = (struct Data44cfa0 *)a_4be1a8;
    sprite->flags_linked_0x2 = 0x80000001U;
    index_offset = (uint32_t)arg_3 << 5;
    sprite->current_image = (struct ObjE4Image *)(uintptr_t)*(uint32_t *)(uintptr_t)data[arg_3].field_0x000;
    sprite->x = (int16_t)(data[arg_3].field_0x004 + point->field_0x000);
    sprite->y = (int16_t)(data[arg_3].field_0x008 + point->field_0x002);
    sprite->height = data[arg_3].field_0x00c;
    sprite->field_0x03c = 0;
    sprite->field_0x008 = arg_2;

    result = index_offset;
    result = (result & 0xffff0000U) | data[arg_3].field_0x00c;
    return result;
}

/* 0x44d090 */
uint32_t AM_FASTCALL Pool698d88_AllocEntryInitAndAppendRandomRecords_44d090(int32_t arg_1, void *arg_2, uint32_t arg_3, int32_t arg_4)
{
    struct Data44d090 {
        uint32_t field_0x000[8];
    };
    struct Obj4490d0 *obj;
    const POINTS *point = (const POINTS *)arg_2;
    struct Data44d090 *data = (struct Data44d090 *)a_4be1a8;
    int32_t group;
    int32_t variant;
    int32_t i;

    AM_TRACE(0x44d090);

    if (arg_1 == 1) {
        group = 1;
    } else if (arg_1 == 2) {
        group = 2;
    } else {
        group = 0;
    }

    i = arg_4 >> 3;
    if ((uint32_t)i > 0x1fU)
        variant = 3;
    else if (i == 0 || i == 16 || i == 31)
        variant = 0;
    else if ((i >= 1 && i <= 5) || (i >= 17 && i <= 21))
        variant = 1;
    else if ((i >= 6 && i <= 8) || (i >= 22 && i <= 24))
        variant = 2;
    else
        variant = 3;

    obj = *(struct Obj4490d0 **)(uintptr_t)Pool698d88_AllocEntry();
    obj->field_0x000 = 0x80000001U;
    obj->field_0x004 = ((uint32_t *)(uintptr_t)data[group].field_0x000[0])[variant];
    obj->field_0x010_low = (uint16_t)point->x;
    obj->field_0x012 = (uint16_t)point->y;
    obj->next_node = (int32_t)arg_3;
    obj->field_0x03c_low = 0xdac;
    ObjE4_ForceRelinkGridCells_42d4e0(obj, (uint32_t)(uintptr_t)arg_2);

    for (i = 3; i < 13; ++i) {
        int32_t count;

        if (i == 9) {
            count = 0;
        } else {
            uint32_t random_value = lib_rand();
            int32_t sign = (int32_t)random_value >> 31;
            uint32_t magnitude = (random_value ^ (uint32_t)sign) -
                                 (uint32_t)sign;
            int32_t parity = (int32_t)(magnitude & 1U);

            if (sign != 0) {
                parity = -parity;
            }
            count = parity + ((i <= 9) ? 2 : 3);
        }

        while (count > 0) {
            Rect_AppendRecordType1WithRandomFieldsIfContainsPoint_44cfa0(arg_2, arg_3, i, 0xb);
            --count;
        }
    }

    return 0;
}

/* 0x44d1c0 */
uint32_t AM_FASTCALL Rect_AppendRandomFields_44d1c0(int32_t arg_1, uint32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x44d1c0);

    if (arg_1 - 1 != 0)
        goto	done;

    Rect_AppendRecordType1WithRandomFieldsIfContainsPoint_44cfa0((void *)arg_2, arg_3, 9, 11);
    Rect_AppendRecordType1WithRandomFieldsIfContainsPoint_44cfa0((void *)arg_2, arg_3, 9, 9);

done:
    return 0;
}

/* 0x44d1f0 */
int32_t AM_FASTCALL Rand_Call44cba0RandomTimes(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x44d1f0);
    static const int32_t counts[10] = {1, 1, 1, 1, 1, 1, 2, 2, 2, 3};
    int32_t random_value = (int32_t)lib_rand();
    int32_t count = counts[random_value % 10];
    int32_t result = random_value;
    void *context = (void *)(uintptr_t)arg_1;

    (void)arg_3;
    while (count > 0) {
        random_value = (int32_t)lib_rand();
        result = (int32_t)Rect_AppendRandomizedRecord_44cba0(context, arg_2,
                                    random_value % 3 + 7, 11, -1);
        --count;
    }
    return result;
}

/* 0x44d280 */
void AM_FASTCALL Rect_AppendRandomizedOctant_44d280(void *arg_1, int32_t arg_2, uint32_t arg_3)
{
    static const int32_t offsets[7] = {
        64, -64, -1, 0, -100, -154, -1
    };
    static const int32_t mask[8][7] = {
        { 1, 1, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 1, 1, 0 },
        { 0, 1, 0, 1, 1, 0, 0 },
        { 0, 1, 0, 1, 1, 1, 0 },
        { 0, 0, 0, 1, 0, 0, 0 },
        { 0, 0, 0, 1, 1, 1, 0 },
        { 1, 0, 0, 0, 1, 1, 0 },
        { 1, 1, 0, 0, 1, 1, 0 }
    };
    int32_t octant;
    int32_t i;

    AM_TRACE(0x44d280);
    octant = (arg_2 + 16) >> 5;
    if (octant >= 0 && octant < 8) {
        for (i = 0; i < 7; i++) {
            if (mask[octant][i] != 0) {
                int32_t angle;
                if (offsets[i] == -1) {
                    angle = -1;
                } else {
                    angle = offsets[i] + octant;
                    if (angle < 0) {
                        angle += 256;
                    } else if (angle >= 256) {
                        angle -= 256;
                    }
                }
                Rect_AppendRandomizedRecord_44cba0(arg_1, arg_3, i, 7, angle);
            }
        }
    }
}

/* 0x44d4c0 */
uint32_t ObjUntyped::List6975f8_AppendNodeFromFields4_8_10Set80000001_44d4c0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x44d4c0);
    struct ArmyItem *src = (struct ArmyItem *)(intptr_t)arg_1;
    struct ObjE4 *obj = (struct ObjE4 *)(List6975f8_AppendNode()->obj_e4_ptr);
    obj->flags_linked_0x2 = 0x80000001;
    obj->current_image = (struct ObjE4Image *)(intptr_t)src->position;
    obj->packed_point = (uint32_t)src->field_0x010;
    obj->field_0x008 = (uint32_t)src->field_0x008;
    obj->field_0x03c = 0x9c4;
    return ObjE4_ForceRelinkGridCells_42d4e0(obj, 0);
}

/* 0x44d500 */
uint32_t ObjUntyped::Pool698d88_AllocAndFillEntry_44d500(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x44d500);
    struct ObjE4 *src = (struct ObjE4 *)(intptr_t)arg_1;
    uint32_t alloc_ret = Pool698d88_AllocEntry();
    struct ObjE4 *obj = *(struct ObjE4 **)alloc_ret;
    obj->flags_linked_0x2 = 0x80000001;
    obj->current_image = src->current_image;
    obj->packed_point = src->packed_point;
    obj->field_0x008 = src->field_0x008;
    obj->field_0x03c = 0x9c4;
    return ObjE4_ForceRelinkGridCells_42d4e0(obj, 0);
}

/* 0x44d540 */
uint32_t Objects_LoadBmpFrameTables(void)
{
    volatile struct BmpFrameTableEntry *row;
    int32_t count;
    uint32_t bytes;
    int32_t i;

    AM_TRACE(0x44d540);
    if (g_4bcd04 == 0)
        ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b28e0))->DriveManager_ChdirDotThenPath();

    row = (volatile struct BmpFrameTableEntry *)(uintptr_t)g_4be338_table;
    for (i = 0; i < 4; i++, row++) {
        if (row->images != 0)
            continue;

        count = row->direction_count;
        bytes = (uint32_t)count * 4U;
        row->images = (struct ObjE4Image **)(uintptr_t)lib_malloc(bytes);
        memset((void *)(uintptr_t)row->images, 0, bytes);

        if (count > 0) {
            for (int32_t index = 1; index <= count; index++) {
                LoadObject_Bmp(&row->images[index - 1], 0x193U,
                          row->file_name_prefix, (uint32_t)index,
                          (uint32_t)(uintptr_t)row, 0x100U);
            }
        }
    }
    return 0;
}

/* 0x44d5d0 */
uint32_t ImageLists4be348_ReleaseAndFreeAll_44d5d0(void)
{
    AM_TRACE(0x44d5d0);
    int *ptr = (int *)a_4be348;
    int *end = (int *)a_4be3a8;

    do {
        if (*ptr != 0) {
            int count = *(ptr - 1);
            int i = 0;
            if (count > 0) {
                do {
                    ((struct ObjUntyped *)((void *)(*ptr + i * 4)))->ImagePtr_ReleaseAndClear_44c020();
                    i++;
                } while (i < count);
            }
            lib_free((void *)*ptr);
            *ptr = 0;
        }
        ptr += 6;
    } while ((int)ptr < (int)end);

    return 0;
}

/* 0x44d620 */
void AM_FASTCALL RecArray698d70_AddType2Rec(uint32_t x, uint32_t y, int32_t direction, int32_t slot_kind, uint32_t arg5)
{
    volatile struct ObjSlot *slot;
    const volatile struct BmpFrameTableEntry *row;
    volatile struct Rec44c5e0Child *child;
    struct ObjE4Image *image;
    int32_t count, step, index;

    AM_TRACE(0x44d620);
    slot = (struct ObjSlot *)(uintptr_t)((struct NodePool *)(a_698d70))->LinkedRecArray_AppendRecord();
    slot->table_index = (uint8_t)slot_kind;
    slot->field_0x028 = arg5;
    slot->slot_kind = 2;
    slot->field_0x008 = 0;
    slot->field_0x00c = 0;
    slot->field_0x014 = 0;
    slot->field_0x018 = 0;

    row = &g_4be338_table[slot_kind];
    count = row->direction_count;
    step = 0x100 / count;
    index = (int32_t)((uint32_t)direction + (step >> 1)) / step;
    if (index >= count)
        index -= count;
    slot->direction_index = index;
    slot->field_0x010 = row->field_0x014;

    child = slot->child;
    child->field_0x000 = 0x80000001;
    image = row->images[index];
    child->y = (int16_t)y;
    child->field_0x018 = 0;
    child->field_0x03c = 0;
    child->field_0x008 = 0;
    child->image = image;
    child->x = (int16_t)x;
}

/* 0x44d6d0 */
int32_t ObjUntyped::ObjId_GetPtrByKind3Or5Or6_44d6d0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x44d6d0);
    void *eax = ((struct ObjUntyped *)(arg_1))->ObjId_Lookup();
    if (eax == NULL) {
        return 0;
    }
    int32_t ecx = *(int32_t *)eax;
    ecx = (ecx >> 0x16) & 0xf;
    ecx--;
    ecx -= 2;
    if (ecx == 0) {
        struct Vehicle *obj = (struct Vehicle *)eax;
        uint8_t cl = obj->use_second_sprite;
        int32_t eax_val = (int32_t)(uintptr_t)obj->sprite;
        if (cl != 0) {
            eax_val += 0xe4;
        }
        return eax_val;
    }
    ecx -= 2;
    if (ecx == 0) {
        struct Trooper *obj = (struct Trooper *)eax;
        int32_t eax_val = (int)(obj->field_0x26c);
        if (eax_val == 0) {
            return 0;
        }
        struct ActionState *sub = (struct ActionState *)eax_val;
        return (int)(sub->sprite);
    }
    ecx--;
    if (ecx == 0) {
        struct Trooper *obj = (struct Trooper *)eax;
        int32_t eax_val = (int)(obj->field_0x268);
        if (eax_val == 0) {
            return 0;
        }
        struct ActionState *sub = (struct ActionState *)eax_val;
        return (int)(sub->sprite);
    }
    return 0;
}

/* 0x44d720 */
int32_t AM_FASTCALL RecType2_Update(uint32_t arg_1, struct PoolNode *arg_2, void *arg_3)
{
    struct ObjE4 *sprite;
    struct ObjE4 *owner;
    uint32_t elapsed;
    uint32_t duration;

    AM_TRACE(0x44d720);
    (void)arg_1;
    sprite = arg_2->sprite;
    owner = (struct ObjE4 *)(uintptr_t)((struct ObjUntyped *)(arg_2->owner_id))->ObjId_GetPtrByKind3Or5Or6_44d6d0();
    if (owner != NULL && (owner->flags_linked_0x2 & 1U) != 0U && owner->frame_array != NULL) {
        sprite->x = (int16_t)(owner->frame_array[owner->frame_index].x_offset +
                                        owner->x);
    }

    elapsed = arg_2->elapsed_ms + g_game->frame_delta_ms;
    duration = arg_2->duration_ms;
    arg_2->elapsed_ms = elapsed;
    if (elapsed <= duration) {
        ObjE4_ForceRelinkGridCells_42d4e0(sprite, 0U);
        return (int32_t)arg_2->next_index;
    }

    if (arg_2->table_index == 1U) {
        Obj_PlaySoundWithZeroArg_434b90(
            (uint32_t)(uint16_t)sprite->x,
            (uint32_t)(uint16_t)sprite->y,
            0x79U,
            (uint32_t)(uintptr_t)a_4b4868,
            0x45U,
            0U,
            0U,
            0U,
            0U,
            0xffffffffU);
    }
    return LinkedRecArray_RemoveRecord((struct NodePool *)(arg_3), arg_2);
}

/* 0x44d7c0 */
uint32_t LoadObjects_Flam(void)
{
    AM_TRACE(0x44d7c0);
    int32_t i;
    int32_t j;
    uint32_t rows;
    uint32_t total;
    struct ObjE4Image **cells;

    if (g_4bcd04 == 0)
        ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b28e0))->DriveManager_ChdirDotThenPath();

    total = (g_4be3a0 * g_flamGridColumns) << 2;
    g_flamImageGrid = lib_malloc(total);
    memset((void *)(uintptr_t)g_flamImageGrid, 0, total);

    i = 0;
    rows = g_4be3a0;
    while (i < (int32_t)rows) {
        j = 0;
        while (j < (int32_t)g_flamGridColumns) {
            cells = (struct ObjE4Image **)(uintptr_t)g_flamImageGrid;
            LoadObject_Bmp(&cells[(uint32_t)i * g_flamGridColumns + (uint32_t)j], 0x190U,
                           (uint32_t)(i + 1), (uint32_t)(j + 1),
                           (uint32_t)(uintptr_t)s_4be398, 0x100U);
            j++;
        }
        i++;
        rows = g_4be3a0;
    }
    return rows;
}

/* 0x44d880 */
uint32_t ImageGrid4be3a8_ReleaseAllAndFree(void)
{
    AM_TRACE(0x44d880);
    if (g_flamImageGrid != 0) {
        uint32_t i = 0;
        if ((int32_t)g_4be3a0 > 0) {
            do {
                uint32_t j = 0;
                if ((int32_t)g_flamGridColumns > 0) {
                    do {
                        uint32_t idx = g_flamImageGrid + (i * g_flamGridColumns + j) * 4;
                        ((struct ObjUntyped *)((void *)idx))->ImagePtr_ReleaseAndClear_44c020();
                        j++;
                    } while ((int32_t)j < (int32_t)g_flamGridColumns);
                }
                i++;
            } while ((int32_t)i < (int32_t)g_4be3a0);
        }
        lib_free((void *)g_flamImageGrid);
        g_flamImageGrid = 0;
    }
    return 0;
}

/* 0x44d8f0 */
uint32_t AM_FASTCALL RecArray698d70_AddType3Rec(uint32_t arg_1, uint32_t arg_2, int32_t arg_3, int32_t arg_4)
{
    AM_TRACE(0x44d8f0);
    struct PoolNode *rec = ((struct NodePool *)((struct NodePool *)a_698d70))->LinkedRecArray_AppendRecord();
    uint32_t *durations = (uint32_t *)a_4be3b0;
    struct ObjE4Image **images = (struct ObjE4Image **)(uintptr_t)g_flamImageGrid;
    struct ObjE4 *sprite;

    rec->field_0x000 = 3;
    rec->field_0x004_byte = 0;
    rec->stage_index = (uint32_t)arg_4;
    rec->elapsed_ms = 0;
    rec->field_0x014_dword = 0;
    rec->field_0x018_dword = 0;
    rec->owner_id = 0;
    rec->expiry_threshold = (uint32_t)arg_4;
    rec->duration_ms = durations[arg_4];

    sprite = rec->sprite;
    sprite->flags_linked_0x2 = 0x80000001u;
    sprite->x = (int16_t)arg_1;
    sprite->current_image = images[(uint32_t)arg_3 * g_flamGridColumns + (uint32_t)arg_4];
    sprite->y = (int16_t)arg_2;
    sprite->height = 0;
    sprite->field_0x008 = 0;
    sprite->field_0x03c = (uint16_t)(g_game->time_ms_a & 0x7fffu);

    return (uint32_t)(uintptr_t)sprite;
}

/* 0x44d980 */
int32_t AM_FASTCALL RecType3_Update(uint32_t arg_1, struct Obj4490d0 *arg_2, void *arg_3)
{
    AM_TRACE(0x44d980);
    (void)arg_1;

    if ((uint32_t)arg_2->field_0x00c != 0) {
        return LinkedRecArray_RemoveRecord((struct NodePool *)(arg_3), (struct PoolNode *)(arg_2));
    }

    ObjE4_ForceRelinkGridCells_42d4e0(arg_2->current_weapon, 0);
    arg_2->field_0x00c += (int32_t)g_game->frame_delta_ms;
    return (int32_t)(int16_t)arg_2->field_0x030;
}

/* 0x44d9c0 */
void Scar_Init(void)
{
    struct Image **scar_images;
    int32_t i;

    AM_TRACE(0x44d9c0);

    if (g_4bcd04 == 0) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b28e0))->DriveManager_ChdirDotThenPath();
    }

    scar_images = (struct Image **)(uintptr_t)lib_malloc(3U * sizeof(struct Image *));
    g_6975f4_images = scar_images;
    scar_images[0] = NULL;
    scar_images[1] = NULL;
    scar_images[2] = NULL;

    for (i = 0; i < 3; i++) {
        Sha_LoadObject(&g_6975f4_images[i], 0x197U, 1U, (uint32_t)(i + 1),
                       (uint32_t)(uintptr_t)s_4be5c8, (uint32_t)(uintptr_t)g_4e221c_table);
    }
}

/* 0x44da20 */
uint32_t Array6975f4_ReleaseImagePtrsAndFree(void)
{
    AM_TRACE(0x44da20);
    if (g_scarImages != 0) {
        int i = 0;
        do {
            ((struct ObjUntyped *)((void *)(g_scarImages + i)))->ImagePtr_ReleaseAndClear_44c020();
            i += 4;
        } while (i < 0xc);
        lib_free((void *)g_scarImages);
        g_scarImages = 0;
    }
    return 0;
}

/* 0x44da60 */
uint32_t AM_FASTCALL List6975f8_FillNodeFromTable6975f4_44da60(uint32_t x, uint32_t y, int32_t idx)
{
    AM_TRACE(0x44da60);
    struct IndexLinkNode *rec = List6975f8_AppendNode();
    struct ObjE4 *obj = (struct ObjE4 *)rec->obj_e4_ptr;
    obj->flags_linked_0x2 = 0x80000001u;
    struct Image *img = g_6975f4_images[idx];
    obj->x = (int16_t)x;
    obj->current_image = (struct ObjE4Image *)img;
    obj->y = (int16_t)y;
    img = g_6975f4_images[idx];
    obj->field_0x03c = 0x7d0;
    obj->field_0x008 = (uint32_t)(uintptr_t)img->remap_table;
    return ObjE4_ForceRelinkGridCells_42d4e0(obj, 0);
}

/* 0x44dab0 */
void LoadStrpFragFlagObjects(void)
{
    struct Image **frag_images;
    struct Image **flag_images;
    int32_t i;
    int32_t j;

    AM_TRACE(0x44dab0);

    g_6975ec_images = (struct Image **)(uintptr_t)lib_malloc(2U * sizeof(struct Image *));
    if (g_4bcd04 == 0) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b28e0))->DriveManager_ChdirDotThenPath();
    }

    Sha_LoadObject(&g_6975ec_images[0], 0x199U, 1U, 1U, (uint32_t)(uintptr_t)s_4be5e0,
                   (uint32_t)(uintptr_t)g_4e2da8_table);
    Sha_LoadObject(&g_6975ec_images[1], 0x199U, 1U, 2U, (uint32_t)(uintptr_t)s_4be5e0,
                   (uint32_t)(uintptr_t)g_4e2da8_table);

    if (g_game->net_role != 0) {
        frag_images = (struct Image **)(uintptr_t)lib_malloc(20U * sizeof(struct Image *));
        g_6975f0_images = frag_images;
        for (i = 0; i < 20; i++) {
            frag_images[i] = NULL;
        }
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 5; j++) {
                LoadObject_Bmp(&g_6975f0_images[i * 5 + j], 0x192U, (uint32_t)(i + 1),
                          (uint32_t)(j + 1), (uint32_t)(uintptr_t)s_4be5d8, 0U);
            }
        }

        flag_images = (struct Image **)(uintptr_t)lib_malloc(4U * sizeof(struct Image *));
        g_699240_images = flag_images;
        flag_images[0] = NULL;
        flag_images[1] = NULL;
        flag_images[2] = NULL;
        flag_images[3] = NULL;
        for (i = 0; i < 4; i++) {
            LoadObject_Bmp(&g_699240_images[i], 0x19eU, (uint32_t)(i + 1), 1U,
                      (uint32_t)(uintptr_t)s_4be5d0, 0U);
        }
    }
}

/* 0x44dbe0 */
uint32_t ImageTables6975ec_ReleaseAndFreeAll(void)
{
    AM_TRACE(0x44dbe0);
    if (g_6975ec != 0) {
        uint32_t esi = 0;
        do {
            ((struct ObjUntyped *)((void *)(g_6975ec + esi)))->ImagePtr_ReleaseAndClear_44c020();
            esi += 4;
        } while (esi < 8);
        lib_free((void *)g_6975ec);
        g_6975ec = 0;
    }
    if (g_game->net_role != 0) {
        if (g_6975f0 != 0) {
            uint32_t esi = 0;
            do {
                uint32_t edi = 5;
                do {
                    ((struct ObjUntyped *)((void *)(g_6975f0 + esi)))->ImagePtr_ReleaseAndClear_44c020();
                    esi += 4;
                    edi--;
                } while (edi != 0);
            } while (esi < 0x50);
            lib_free((void *)g_6975f0);
            g_6975f0 = 0;
        }
        if (g_699240 != 0) {
            uint32_t esi = 0;
            do {
                uint32_t edi = 1;
                do {
                    ((struct ObjUntyped *)((void *)(g_699240 + esi)))->ImagePtr_ReleaseAndClear_44c020();
                    esi += 4;
                    edi--;
                } while (edi != 0);
            } while (esi < 0x10);
            lib_free((void *)g_699240);
            g_699240 = 0;
        }
    }
    return 0;
}

/* 0x44dcc0 */
void Smoke_Init(void)
{
    struct ObjE4Image **smoke_images;
    int32_t i;

    AM_TRACE(0x44dcc0);

    if (g_4bcd04 == 0) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b28e0))->DriveManager_ChdirDotThenPath();
    }

    smoke_images = (struct ObjE4Image **)(uintptr_t)lib_malloc(4U * sizeof(struct ObjE4Image *));
    g_6975e8_images = smoke_images;
    smoke_images[0] = NULL;
    smoke_images[1] = NULL;
    smoke_images[2] = NULL;
    smoke_images[3] = NULL;

    for (i = 0; i < 4; i++) {
        Sha_LoadObject(&g_6975e8_images[i], 0x198U, 1U, (uint32_t)(i + 1),
                  (uint32_t)(uintptr_t)s_4be5e8, ((const uint32_t *)a_4e2448)[i]);
    }
}

/* 0x44dd30 */
uint32_t ImagePtrArray6975e8_ReleaseAllAndFree(void)
{
    AM_TRACE(0x44dd30);
    if (g_smokeImages != 0) {
        int i = 0;
        do {
            ((struct ObjUntyped *)((void *)(g_smokeImages + i)))->ImagePtr_ReleaseAndClear_44c020();
            i += 4;
        } while (i < 0x10);
        lib_free((void *)g_smokeImages);
        g_smokeImages = 0;
    }
    return 0;
}

/* 0x44dd70 */
void LoadObjects_Misc_fire(void)
{
    uint32_t total_size;
    uint32_t *objects;
    uint32_t dwords;
    uint32_t remainder;
    uint32_t row;
    uint32_t column;

    AM_TRACE(0x44dd70);

    if (g_4bcd04 == 0) {
        char local_buf[20];

        lib_sprintf(local_buf, s_4be5f0, g_obj_4e2f59);
        ((struct ObjUntyped *)((int32_t)(uintptr_t)local_buf))->DriveManager_ChdirDotThenPath();
    }

    total_size = (g_fireCount * g_4be50c) << 2;
    objects = (uint32_t *)(uintptr_t)lib_malloc(total_size);
    g_fireImageGrid = (uint32_t)(uintptr_t)objects;

    dwords = total_size >> 2;
    for (row = 0; row < dwords; row++) {
        objects[row] = 0;
    }
    remainder = total_size & 3;
    for (row = 0; row < remainder; row++) {
        ((uint8_t *)objects)[dwords * 4 + row] = 0;
    }

    if ((int32_t)g_fireCount > 0) {
        for (row = 0; (int32_t)row < (int32_t)g_fireCount; row++) {
            if ((int32_t)g_4be50c > 0) {
                for (column = 0;
                     (int32_t)column < (int32_t)g_4be50c;
                     column++) {
                    LoadObject_Bmp(&objects[row * g_4be50c + column],
                              0x19d, row + 1, column + 1,
                              (uint32_t)(uintptr_t)s_4b8550, 0x100);
                }
            }
        }
    }
}

/* 0x44de50 */
uint32_t ImageGrid4be518_ReleaseAllAndFree_44de50(void)
{
    AM_TRACE(0x44de50);
    uint32_t base_ptr = g_fireImageGrid;
    if (base_ptr == 0) {
        return 0;
    }
    uint32_t count_y = g_fireCount;
    if ((int32_t)count_y > 0) {
        uint32_t count_x = g_4be50c;
        uint32_t i = 0;
        if ((int32_t)count_x > 0) {
            do {
                uint32_t j = 0;
                do {
                    uint32_t index = i * count_x + j;
                    uint32_t offset = base_ptr + index * 4;
                    ((struct ObjUntyped *)((void *)offset))->ImagePtr_ReleaseAndClear_44c020();
                    j++;
                } while ((int32_t)j < (int32_t)count_x);
                i++;
            } while ((int32_t)i < (int32_t)count_y);
        }
    }
    lib_free((void *)base_ptr);
    g_fireImageGrid = 0;
    return 0;
}

struct Point44dec0 {
    int16_t field_0x000;
    int16_t field_0x002;
};

/* 0x44dec0 */
void AM_FASTCALL RecArray698d70_AddType4Rec(void *arg_1, uint32_t arg_2)
{
    struct PoolNode *rec;
    struct ObjE4 *sprite;
    const struct Point44dec0 *point = (const struct Point44dec0 *)arg_1;

    AM_TRACE(0x44dec0);

    if (Rect_ContainsPoint16(a_4e3024, arg_1) == 0) {
        return;
    }

    rec = ((struct NodePool *)((struct NodePool *)a_698d70))->LinkedRecArray_AppendRecord();
    rec->field_0x000 = 4;
    rec->field_0x004_byte = 0;
    rec->stage_index = 0;
    rec->elapsed_ms = 0;
    rec->field_0x014_dword = g_4be530;
    rec->field_0x018_dword = g_4be534;
    rec->owner_id = 0;
    rec->duration_ms = 1;
    rec->expiry_threshold = g_4be51c;

    sprite = rec->sprite;
    sprite->flags_linked_0x2 = 0x80000001u;
    sprite->current_image = g_6975e8_images[0];
    sprite->x = point->field_0x000;
    sprite->y = point->field_0x002;
    sprite->height = (int16_t)arg_2;
    sprite->field_0x03c = 0x7ff0;
    sprite->field_0x008 = (uint32_t)(uintptr_t)g_4e2448_shades[0];
}

/* 0x44df50 */
int32_t AM_FASTCALL RecType4_Update(uint32_t index, struct PoolNode *effect, struct NodePool *owner)
{
    AM_TRACE(0x44df50);
    (void)index;

    struct ObjE4 *sprite = effect->sprite;
    if (effect->elapsed_ms > effect->expiry_threshold) {
        uint32_t count = ++effect->duration_ms;
        uint32_t stage = effect->stage_index;
        if (count > ((const uint32_t *)a_4be520)[stage]) {
            effect->stage_index = ++stage;
            if ((int32_t)stage >= 4) {
                return LinkedRecArray_RemoveRecord(owner, effect);
            }

            struct ObjE4Image *const *images = (struct ObjE4Image *const *)(uintptr_t)g_smokeImages;
            sprite->current_image = images[stage];
            sprite->field_0x008 = ((const uint32_t *)a_4e2448)[effect->stage_index];
            effect->duration_ms = 1;
        }

        sprite->height = (int16_t)(sprite->height + g_4be538);
        sprite->x = (int16_t)(sprite->x + effect->horizontal_sprite_step);
        sprite->y = (int16_t)(sprite->y + effect->vertical_sprite_step);
        effect->elapsed_ms = 0;
        if (Rect_ContainsPoint16(a_4e3024, &sprite->packed_point) == 0) {
            return LinkedRecArray_RemoveRecord(owner, effect);
        }
        ObjE4_ForceRelinkGridCells_42d4e0(sprite, 0);
    }

    uint32_t elapsed = effect->elapsed_ms + g_game->frame_delta_ms;
    int32_t next = effect->next_index;
    effect->elapsed_ms = elapsed;
    return next;
}

struct Point44e020 {
    uint16_t field_0x000;
    uint16_t field_0x002;
};

/* 0x44e020 */
uint32_t AM_FASTCALL RecArray699248_AddType5Rec(void *arg_1, uint32_t arg_2)
{
    struct PoolNode *rec;
    struct ObjE4 *sprite;
    const struct Point44e020 *point = (const struct Point44e020 *)arg_1;

    AM_TRACE(0x44e020);

    if (Rect_ContainsPoint16((void *)&g_4e3024, arg_1) == 0)
        return 0;

    rec = ((struct NodePool *)(a_699248))->LinkedRecArray_AppendRecord();
    rec->field_0x000 = 5;
    rec->table_index = 0;
    rec->stage_index = 0;
    rec->elapsed_ms = 0;
    rec->horizontal_sprite_step = 0;
    rec->vertical_sprite_step = 0;
    rec->owner_id = arg_2;
    rec->expiry_threshold = 0x251c;
    rec->duration_ms = 1;

    sprite = rec->sprite;
    sprite->flags_linked_0x2 = 0x80000000u;
    sprite->current_image = ((struct ObjE4Image **)(uintptr_t)g_smokeImages)[0];
    sprite->x = point->field_0x000;
    sprite->y = point->field_0x002;
    sprite->height = 0;
    sprite->field_0x008 = 0;
    sprite->field_0x03c = 0;

    return (uint32_t)(uintptr_t)sprite;
}

struct Point44e0a0 {
    int16_t x;
    int16_t y;
};

/* 0x44e0a0 */
int32_t AM_FASTCALL RecType5_Update(uint32_t arg_1, struct PoolNode *rec, void *pool)
{
    struct ObjE4 *sprite;
    (void)arg_1;

    AM_TRACE(0x44e0a0);

    sprite = rec->sprite;
    if (rec->elapsed_ms > rec->expiry_threshold) {
        return LinkedRecArray_RemoveRecord((struct NodePool *)(pool), rec);
    }

    if (rec->duration_ms > g_4be53c) {
        struct Point44e0a0 pt;
        int32_t r;

        pt.x = sprite->x;
        pt.y = sprite->y;
        r = (int32_t)lib_rand();
        pt.x = (int16_t)(pt.x + (int16_t)((r % 3) * 4 - 4));
        RecArray698d70_AddType4Rec(&pt, 15);
        rec->duration_ms -= g_4be53c;
    }

    rec->elapsed_ms += g_game->frame_delta_ms;
    rec->duration_ms += g_game->frame_delta_ms;
    return (int32_t)rec->next_index;
}

struct Point44e130 {
    uint16_t field_0x000;
    uint16_t field_0x002;
};

/* 0x44e130 */
uint32_t AM_FASTCALL Rect_AppendRecord6IfContainsPoint_44e130(void *point, int32_t slot_kind)
{
    const struct Point44e130 *coords = (const struct Point44e130 *)point;
    struct PoolNode *record;
    struct ObjE4 *sprite;

    AM_TRACE(0x44e130);
    if (Rect_ContainsPoint16(&g_4e3024, point) == 0) {
        return 0;
    }

    record = ((struct NodePool *)((struct NodePool *)a_699248))->LinkedRecArray_AppendRecord();
    record->field_0x000 = 6;
    record->field_0x004_byte = (uint8_t)slot_kind;
    record->stage_index = 0;
    record->elapsed_ms = 0;
    record->field_0x014_dword = 0;
    record->field_0x018_dword = 0;
    record->owner_id = 0;
    record->expiry_threshold = 0x7d0;
    record->duration_ms = 1;

    sprite = record->sprite;
    sprite->flags_linked_0x2 = 0x80000001u;
    sprite->current_image = (struct ObjE4Image *)((uint32_t *)(uintptr_t)g_fireImageGrid)[
        (uint32_t)slot_kind * g_4be50c];
    sprite->x = (int16_t)coords->field_0x000;
    sprite->y = (int16_t)coords->field_0x002;
    sprite->height = 0;
    sprite->field_0x008 = 0;
    sprite->field_0x03c = 0;
    return (uint32_t)(uintptr_t)sprite;
}

/* 0x44e1c0 */
int32_t AM_FASTCALL RecType6_Update(uint32_t arg_1, struct PoolNode *arg_2, void *arg_3)
{
    uint32_t frame_index;
    struct ObjE4 *sprite;

    AM_TRACE(0x44e1c0);
    (void)arg_1;
    sprite = arg_2->sprite;

    if (arg_2->elapsed_ms > arg_2->expiry_threshold) {
        return LinkedRecArray_RemoveRecord((struct NodePool *)(arg_3), arg_2);
    }

    if (arg_2->duration_ms > g_4be514) {
        if ((int32_t)arg_2->elapsed_ms <= (int32_t)(arg_2->expiry_threshold - 100U)) {
            arg_2->stage_index++;
            frame_index = (uint32_t)(uint8_t)arg_2->table_index * g_4be50c;
            if ((int32_t)arg_2->stage_index >= (int32_t)(g_4be50c - g_4be510)) {
                arg_2->stage_index = 0;
            }
            frame_index += arg_2->stage_index;
        } else {
            int32_t remaining = (int32_t)arg_2->elapsed_ms -
                                (int32_t)arg_2->expiry_threshold + 100;
            frame_index = (uint32_t)(remaining / (100 / (int32_t)g_4be510));
            if ((int32_t)frame_index >= (int32_t)(g_4be510 - 1U)) {
                frame_index = g_4be510 - 1U;
            }
            frame_index += (uint32_t)(uint8_t)arg_2->table_index * g_4be50c +
                           g_4be50c - g_4be510;
        }

        sprite->current_image = (struct ObjE4Image *)(((uint32_t *)(uintptr_t)g_fireImageGrid)[frame_index]);
        ObjE4_ForceRelinkGridCells_42d4e0(sprite, 0U);
        arg_2->duration_ms -= g_4be514;
    }

    arg_2->elapsed_ms += g_game->frame_delta_ms;
    arg_2->duration_ms += g_game->frame_delta_ms;
    return (int32_t)arg_2->next_index;
}

struct Point44e2c0 {
    uint16_t field_0x000;
    uint16_t field_0x002;
};

/* 0x44e2c0 */
uint32_t AM_FASTCALL Point_AppendRecordIfInRect_44e2c0(void *arg_1, uint32_t arg_2, int32_t arg_3, int32_t arg_4)
{
    const struct Point44e2c0 *point = (const struct Point44e2c0 *)arg_1;
    struct PoolNode *record;
    struct ObjE4 *sprite;

    AM_TRACE(0x44e2c0);
    if (Rect_ContainsPoint16((void *)&g_4e3024, arg_1) == 0)
        return 0;

    record = ((struct NodePool *)((struct NodePool *)a_699248))->LinkedRecArray_AppendRecord();
    record->field_0x000 = 7;
    record->table_index = 0;
    record->stage_index = 0;
    record->elapsed_ms = 0;
    record->horizontal_sprite_step = (arg_3 < 0x20) ? 0x20 : (uint32_t)arg_3;
    record->vertical_sprite_step = (arg_4 < 0x20) ? 0x20 : (uint32_t)arg_4;
    record->owner_id = arg_2;
    record->expiry_threshold = 0x2710;
    record->duration_ms = 1;

    sprite = record->sprite;
    sprite->flags_linked_0x2 = 0x80000000u;
    sprite->current_image = *(struct ObjE4Image **)(uintptr_t)g_fireImageGrid;
    sprite->x = point->field_0x000;
    sprite->y = point->field_0x002;
    sprite->height = 0;
    sprite->field_0x008 = 0;
    sprite->field_0x03c = 0;

    return Rect_AppendRecord6IfContainsPoint_44e130(arg_1, (int32_t)lib_rand() % 3);
}

/* 0x44e370 */
int32_t AM_FASTCALL PoolNode_UpdateTimed_44e370(uint32_t index, struct PoolNode *effect, struct NodePool *owner)
{
    AM_TRACE(0x44e370);
    (void)index;

    struct ObjE4 *sprite = effect->sprite;
    if (effect->elapsed_ms > effect->expiry_threshold) {
        return LinkedRecArray_RemoveRecord(owner, effect);
    }

    if (effect->duration_ms > 500U) {
        POINTS point = {sprite->x, sprite->y};
        int32_t variant = (int32_t)lib_rand() % 3;
        int32_t offset_y = (int32_t)lib_rand() % 16;
        int32_t offset_x = (int32_t)lib_rand() % 16 - 8;
        point.y = (int16_t)(point.y - offset_y);
        point.x = (int16_t)(point.x + variant * offset_x);
        Rect_AppendRecord6IfContainsPoint_44e130(&point, variant);

        int32_t army = (int32_t)((effect->owner_id >> 26) & 7U) - 1;
        if (((struct ObjUntyped *)(army))->Army_IsOccupied_41ac10() != 0) {
            int32_t x = sprite->x;
            int32_t y = sprite->y;
            RECT bounds = {x - 40, y - 64, x + 40, y + 16};
            struct Obj42ff20 *target = (struct Obj42ff20 *)(uintptr_t)((struct ObjUntyped *)((uintptr_t)&bounds))->Grids_FindOverlapsInRectAllThree_42ff20();

            if (target == NULL) {
                effect->elapsed_ms = effect->expiry_threshold;
            }
            while (target != NULL) {
                struct Obj42ff20 *next = target->field_0x060;
                ObjKind_Dispatch3Args_431f60(&target->head, 2, 7, &sprite->packed_point, effect->owner_id);
                target = next;
            }
        }
        effect->duration_ms -= 300U;
    }

    uint32_t timer = effect->duration_ms;
    effect->elapsed_ms += g_game->frame_delta_ms;
    effect->duration_ms = timer + g_game->frame_delta_ms;
    return effect->next_index;
}

/* 0x44e4a0 */
uint32_t LoadObjects_Misc_para(void)
{
    AM_TRACE(0x44e4a0);
    char local_buf[20];

    if (g_69925c == 0) {
        uint32_t count = g_4be4f8;
        uint32_t *objects = (uint32_t *)(uintptr_t)lib_malloc(count * 4);
        g_4be4fc = (uint32_t)(uintptr_t)objects;
        for (uint32_t i = 0; i < count; ++i) {
            objects[i] = 0;
        }

        if (g_4bcd04 == 0) {
            lib_sprintf(local_buf + 4, s_4be5f0, g_obj_4e2f59);
            ((struct ObjUntyped *)((int32_t)(uintptr_t)local_buf))->DriveManager_ChdirDotThenPath();
        }

        for (uint32_t i = 0; i < count; ++i) {
            LoadObject_Bmp(&objects[i], 0x19c, 1, i, (uint32_t)(uintptr_t)s_4be604, 0x100);
        }
        g_69925c = 1;
    }
    return 0;
}

/* 0x44e550 */
uint32_t ImagePtrArray4be4fc_ReleaseAllAndFree(void)
{
    AM_TRACE(0x44e550);
    if (g_4be4fc != 0) {
        uint32_t esi = 0;
        if ((int32_t)g_4be4f8 > 0) {
            do {
                ((struct ObjUntyped *)((void *)g_4be4fc))->ImagePtr_ReleaseAndClear_44c020();
                ++esi;
            } while (esi < g_4be4f8);
        }
        lib_free((void *)g_4be4fc);
        g_4be4fc = 0;
    }
    g_69925c = 0;
    return 0;
}

/* 0x44e5b0 */
uint32_t Army_DrawSlotIconsAndNumbers(void)
{
    AM_TRACE(0x44e5b0);

    int32_t i;

    if (g_game->net_role == 0)
        return 0;

    for (i = 0; i < 4; i++) {
        int32_t state;
        int32_t x, y;
        uint32_t index;

        if (g_armies[i].active == 0)
            continue;
        if (g_obj_4b4188->player_id_by_army[i] == 0 || g_obj_4b4188->player_id_by_army[i] == -1) {
            if (((struct Game *)(g_game))->GameState_GetSubState() == 2)
                continue;
            if (g_game->draw_unoccupied_slot_icons == 0)
                continue;
        }

        state = 0;
        if (g_4be570_masks[i] & ((struct Game *)(g_game))->Game_GetFlags())
            state = 1;
        else if (g_4be560_masks[i] & ((struct Game *)(g_game))->Game_GetFlags())
            state = 2;
        else if (g_4be580_masks[i] & ((struct Game *)(g_game))->Game_GetFlags())
            state = 4;
        else if (g_obj_4b4188->army_ready_state[i] == 0 && ((struct Game *)(g_game))->GameState_GetSubState() == 2)
            state = 3;

        if (g_main_wnd->flipped_to_gdi != 0) {
            y = g_4be540_pos[i].y;
            x = g_4be540_pos[i].x;
            index = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_GetArray218Entry(i);
            Obj413050_BltToPrimary(g_6975f0_images[index * 5 + state], x, y);
        } else {
            y = g_4be540_pos[i].y;
            x = g_4be540_pos[i].x;
            index = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_GetArray218Entry(i);
            Obj_Blit_412f70(g_6975f0_images[index * 5 + state], x, y);
        }

        if (state < 2) {
            char text[8];
            int32_t width;
            int32_t j;
            int32_t marks;

            lib_sprintf(text, (const char *)a_4be60c, ((struct ObjUntyped *)(i))->Army_SumOtherSlotsTable4f91b4() % 100);
            width = (int32_t)Font_MeasureString(text, 2, NULL);
            Text_DrawWrappedString(g_main_wnd->flipped_to_gdi != 0 ? g_primarySurface : g_backSurface,
                      g_4be540_pos[i].x - width + 0x33, g_4be540_pos[i].y + 0x15, text, 2, NULL, 0xfa);

            if (g_game->has_capture_game_entry == 0)
                continue;
            marks = 0;
            for (j = 0; j < 4; j++) {
                if (i != j && g_armies[j].active != 0 && Army4f91c4_GetDwordArrayElement(i, j) != 0) {
                    y = g_4be550_offsets[marks].y + g_4be540_pos[i].y;
                    x = g_4be540_pos[i].x + g_4be550_offsets[marks].x;
                    index = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_GetArray218Entry(j);
                    Obj_Blit_412f70(g_699240_images[index], x, y);
                    marks++;
                }
            }
        }
    }
    return i;
}

/* 0x44e890 */
uint32_t LoadObjects_CallLoaderSequence(void)
{
    AM_TRACE(0x44e890);
    LoadObjects_BmpRowTable();
    ImageLists4be1a8_LoadAllBmps();
    Objects_LoadBmpFrameTables();
    LoadObjects_Flam();
    Scar_Init();
    Smoke_Init();
    LoadObjects_Misc_fire();
    LoadStrpFragFlagObjects();
    return 0;
}

/* 0x44e8c0 */
uint32_t ImageStores_ReleaseAndFreeAll(void)
{
    AM_TRACE(0x44e8c0);
    if (g_69925c != 0) {
        ImagePtrArray4be4fc_ReleaseAllAndFree();
    }
    ImageTables6975ec_ReleaseAndFreeAll();
    ImageGrid4be518_ReleaseAllAndFree_44de50();
    ImagePtrArray6975e8_ReleaseAllAndFree();
    Array6975f4_ReleaseImagePtrsAndFree();
    ImageGrid4be3a8_ReleaseAllAndFree();
    ImageLists4be348_ReleaseAndFreeAll_44d5d0();
    ImageLists4be1a8_ReleaseAndFreeAll();
    return ImagePtrTable4be068_ReleaseAllAndFree();
}

/* 0x44e900 */
void NodePool::RecArray_UpdateAllByType(void)
{
    struct NodePool * arg_1 = this;
    int32_t idx;

    AM_TRACE(0x44e900);
    idx = (int32_t)arg_1->pool_array[0].next_index;
    while (idx > 0) {
        struct PoolNode *entry = &arg_1->pool_array[idx];
        if (entry->duration_ms == 0U || entry->field_0x000 > 7U) {
            idx = (int32_t)entry->next_index;
        } else {
            switch (entry->field_0x000) {
            case 0:
                idx = RecType0_Update((uint32_t)idx, entry, arg_1);
                break;
            case 1:
                idx = RecType1_Update((uint32_t)idx, entry, arg_1);
                break;
            case 2:
                idx = RecType2_Update((uint32_t)idx, entry, arg_1);
                break;
            case 3:
                idx = RecType3_Update((uint32_t)idx, (struct Obj4490d0 *)entry, arg_1);
                break;
            case 4:
                idx = RecType4_Update((uint32_t)idx, entry, arg_1);
                break;
            case 5:
                idx = RecType5_Update((uint32_t)idx, entry, arg_1);
                break;
            case 6:
                idx = RecType6_Update((uint32_t)idx, entry, arg_1);
                break;
            case 7:
                idx = PoolNode_UpdateTimed_44e370((uint32_t)idx, entry, arg_1);
                break;
            }
        }
    }
}

/* 0x44e9b0 */
uint32_t Objects_InitSlotTablesAndTwoLists(void)
{
    AM_TRACE(0x44e9b0);
    Table697608_AllocAndInitEntries();
    InitObjectSlots();
    ObjSlotList_InitAllocEntries(a_699248, 0xc8, 0x28, 0x20, 0x20, 0x1);
    ObjSlotList_InitAllocEntries(a_698d70, 0x64, 0x19, 0x40, 0x40, 0x3);
    return 0;
}

/* 0x44e9f0 */
void RecArrays_FreeAllLists(void)
{
    AM_TRACE(0x44e9f0);
    Array6a99c0_FreeAllElements();
    ((struct NodePool *)(a_698d70))->LinkedRecArray_FreeAll();
    ((struct NodePool *)(a_699248))->LinkedRecArray_FreeAll();
    List698d88_FreeAll();
    List6975f8_FreeAll();
}

/* 0x44ea20 */
uint32_t RecArrays_UpdateBothAndFreeArray6a99c0Unflagged(void)
{
    AM_TRACE(0x44ea20);
    ((struct NodePool *)((int32_t)a_699248))->RecArray_UpdateAllByType();
    ((struct NodePool *)((int32_t)a_698d70))->RecArray_UpdateAllByType();
    return Array6a99c0_FreeUnflaggedEntries();
}

/* 0x44ea40 */
int32_t RecArray699258_CountType7Records(void)
{
    AM_TRACE(0x44ea40);
    int32_t *base = (int32_t *)g_699258;
    int32_t count = 0;
    int32_t ecx = base[0x30 / 4];
    if (ecx > 0) {
        do {
            int32_t esi = ecx + ecx * 2;
            ecx = ecx + esi * 4;
            int32_t *ptr = (int32_t *)(base[0x10 / 4] + ecx * 4);
            if (ptr != 0) {
                if (ptr[0] == 7) {
                    count++;
                }
            }
            ecx = base[0x30 / 4 + ecx];
        } while (ecx > 0);
    }
    return count;
}
