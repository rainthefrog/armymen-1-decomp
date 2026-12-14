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

/* 0x44bf10 */
uint32_t AM_FASTCALL Image_LoadBitmapByName(void *image_slot, uint32_t object_type, uint32_t object_subtype, uint32_t frame_index, uint32_t file_name, uint32_t remap_table)
{
    uint32_t result;
    char buf[20];

    if (g_useImageCache != 0) {
        result = (unsigned int)(ObjectArchive_AcquireImage(object_type, object_subtype, frame_index));
        *(uint32_t *)image_slot = result;
        return result;
    }

    void *mem = (void *)lib_malloc(0x48);
    *(void **)image_slot = mem;

    for (int i = 0; i < 0x12; i++) {
        ((uint32_t *)mem)[i] = 0;
    }

    lib_sprintf(buf, g_bitmapFilenameFormat, object_subtype, object_type, image_slot);
    Image_LoadBitmap((struct Image *)(frame_index), (const char *)(file_name), remap_table);

    return 0;
}

/* 0x44bf90 */
uint32_t AM_FASTCALL Image_LoadMaskByName(void *image_slot, uint32_t object_type, uint32_t object_subtype, uint32_t frame_index, uint32_t name_text, uint32_t remap_table)
{
    struct Image **slot = (struct Image **)image_slot;
    struct Image *obj;
    char name[0x14];

    if (g_useImageCache != 0) {
        obj = (struct Image *)(uintptr_t)ObjectArchive_AcquireImage(object_type, object_subtype, frame_index);
        *slot = obj;
        if (obj == NULL)
            return 0;
        obj->remap_table = (const uint8_t *)(uintptr_t)remap_table;
        return (uint32_t)(uintptr_t)obj;
    }
    obj = (struct Image *)(uintptr_t)lib_malloc(sizeof(struct Image));
    *slot = obj;
    memset(obj, 0, sizeof(struct Image));
    lib_sprintf(name, g_maskFilenameFormat, (const char *)(uintptr_t)name_text, object_subtype, frame_index);
    return Image_InitFromShadow(*slot, name, (const uint8_t *)(uintptr_t)remap_table);
}

/* 0x44c020 */
uint32_t ObjUntyped::Image_ReleaseSlot(void)
{
    void * image_slot = (void *)this;
    void *esi = image_slot;
    uint32_t *ecx = (uint32_t *)esi;

    if (*ecx != 0) {
        if (g_useImageCache != 0) {
            ((struct Image *)(*ecx))->ObjectArchive_ReleaseImage();
            *ecx = 0;
            return 0;
        }
        ((struct Image *)(esi))->Release();
        lib_free((void *)*ecx);
        *ecx = 0;
    }
    return 0;
}

/* 0x44c060 */
uint32_t SpritePool_Init(void)
{
    uint32_t ebx = 0;
    uint32_t ebp = 0xffffffff;
    uint32_t esi = (uint32_t)g_spritePoolHeadIndexAddress;
    uint32_t edi;

    g_spritePoolTailIndex = 0;
    g_spritePoolLastIndex = 0;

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

        Sprite_AllocateCellLinks(0x60, 0x60, (struct Sprite *)((void *)mem), 0);

        esi += 12;
        ebx++;
    } while (esi < (uint32_t)g_spritePoolHeadIndexLimit);

    return 0;
}

/* 0x44c0d0 */
void SpritePool_Free(void)
{

    struct SpriteSlot *rec = g_spriteSlots;
    int32_t edi = -1;

    do {
        if (rec->sprite != NULL) {
            ((struct ObjUntyped *)((uint32_t)(uintptr_t)rec->sprite))->Sprite_ReleaseChainHead();
            lib_free(rec->sprite);
            rec->sprite = NULL;
        }
        rec->next_index = (int16_t)edi;
        rec->previous_index = (int16_t)edi;
        rec++;
    } while ((void *)rec < g_flashEffectPool);

    g_spritePoolTailIndex = 0;
    g_spritePoolLastIndex = 0;
}

/* 0x44c120 */
struct SpriteSlot * SpritePool_Append(void)
{
    int32_t n;

    if (g_spritePoolLastIndex > 0x1c2)
        SpritePool_Compact();
    n = ++g_spritePoolLastIndex;
    g_spriteSlots[n].slot_index = (int16_t)n;
    g_spriteSlots[n].previous_index = (int16_t)g_spritePoolTailIndex;
    g_spriteSlots[n].next_index = -1;
    g_spriteSlots[g_spritePoolTailIndex].next_index = (int16_t)n;
    g_spritePoolTailIndex = n;
    return &g_spriteSlots[n];
}

/* 0x44c180 */
int32_t ObjUntyped::SpritePool_Remove(void)
{
    void * self_ = (void *)this;
    struct SpriteSlot *node = (struct SpriteSlot *)self_;
    struct SpriteSlot *last;
    struct Sprite *object;
    void *saved_object;
    int32_t next_index;
    int32_t node_index;
    int32_t replacement_index;

    saved_object = node->sprite;
    object = (struct Sprite *)saved_object;
    if ((object->flags & 1u) != 0) {
        object->flags &= ~1u;
        Sprite_ForceRelinkCells(saved_object, 0);
    }

    next_index = (int32_t)node->next_index;
    g_spriteSlots[(int32_t)node->previous_index].next_index =
        (int16_t)node->next_index;
    if (node->next_index > 0) {
        g_spriteSlots[(int32_t)node->next_index].previous_index =
            node->previous_index;
    }

    node_index = (int32_t)node->slot_index;
    if (g_spritePoolTailIndex == node_index) {
        g_spritePoolTailIndex = (int32_t)node->previous_index;
    }

    last = &g_spriteSlots[g_spritePoolLastIndex];
    if (node_index != g_spritePoolLastIndex) {
        replacement_index = (int32_t)last->previous_index;
        g_spriteSlots[replacement_index].next_index = (int16_t)node_index;
        if (last->next_index > 0) {
            g_spriteSlots[(int32_t)last->next_index].previous_index =
                (int16_t)node_index;
        }
        if (next_index == (int32_t)last->slot_index) {
            next_index = node_index;
        }

        node->sprite = last->sprite;
        node->slot_index = last->slot_index;
        node->previous_index = last->previous_index;
        node->next_index = last->next_index;
        node->copied_bytes[0] = last->copied_bytes[0];
        node->copied_bytes[1] = last->copied_bytes[1];
        last->sprite = saved_object;
        node->slot_index = (int16_t)node_index;

        if (g_spritePoolTailIndex == g_spritePoolLastIndex) {
            g_spritePoolTailIndex = node_index;
        }
    }

    last->next_index = -1;
    last->previous_index = -1;
    g_spritePoolLastIndex--;
    return next_index;
}

/* 0x44c290 */
int32_t SpritePool_Compact(void)
{

    if (g_spritePoolLastIndex <= 0x1c2) {
        return g_spritePoolLastIndex;
    }

    {
        struct tagRECT clip_rect;
        int32_t remaining = 0x32;
        int32_t index = (int16_t)g_spritePoolHeadIndex;
        int32_t result;

        for (;;) {
            struct SpriteSlot *rec = &g_spriteSlots[index];
            struct Sprite *obj = (struct Sprite *)(rec->sprite);

            result = (int32_t)Rect_Intersect(
                &g_viewportBounds,
                (const struct tagRECT *)&obj->rect_left,
                &clip_rect);
            if (result != 0) {
                index = rec->next_index;
                if (index <= 0) {
                    break;
                }
                continue;
            } else {
                result = ((struct ObjUntyped *)(rec))->SpritePool_Remove();
                --remaining;
                if (remaining <= 0) {
                    break;
                }
                index = result;
                if (result > 0) {
                    continue;
                }
                break;
            }
        }

        result = (int16_t)g_spritePoolHeadIndex;
        if (remaining > 0) {
            do {
                result = ((struct ObjUntyped *)(&g_spriteSlots[result]))->SpritePool_Remove();
                --remaining;
            } while (remaining != 0);
        }

        return result;
    }
}

/* 0x44c320 */
void RemainsPool_Init(void)
{

    struct RemainsSlot *rec = (struct RemainsSlot *)g_remainsSlots;
    uint32_t slot = 0;

    g_remainsPoolTailIndex = 0;
    g_remainsPoolLastIndex = 0;

    do {
        struct Sprite *obj;

        rec->slot_index = (int16_t)slot;
        rec->previous_index = (int16_t)0xffff;
        rec->next_index = (int16_t)0xffff;

        obj = (struct Sprite *)(uintptr_t)lib_malloc(0x40);
        rec->sprite = obj;

        memset(obj, 0, 0x40);
        obj->flags = 0xfffffffe;

        Sprite_AllocateCellLinks(0x80, 0x80, obj, 0);

        rec++;
        slot++;
    } while ((uintptr_t)&rec->next_index < (uintptr_t)g_debrisEffectPool);
}

/* 0x44c390 */
uint32_t RemainsPool_Free(void)
{

    struct RemainsSlot *entries = (struct RemainsSlot *)(uintptr_t)g_remainsSlots;
    size_t count = REMAINS_SLOT_COUNT;
    uint32_t result = 0;

    for (size_t i = 0; i < count; i++) {
        struct Sprite *object = entries[i].sprite;
        if (object != NULL) {
            ((struct ObjUntyped *)((uint32_t)(uintptr_t)object))->Sprite_ReleaseChainHead();
            result = lib_free(entries[i].sprite);
            entries[i].sprite = NULL;
        }
        entries[i].next_index = -1;
        entries[i].previous_index = -1;
    }

    g_remainsPoolTailIndex = 0;
    g_remainsPoolLastIndex = 0;
    return result;
}

/* 0x44c3e0 */
uint32_t RemainsPool_Append(void)
{
    struct RemainsSlot *table = (struct RemainsSlot *)g_remainsSlots;
    uint32_t index;
    uint32_t previous;

    if ((int32_t)g_remainsPoolLastIndex > 0x5a)
        RemainsPool_Compact();

    index = g_remainsPoolLastIndex + 1U;
    g_remainsPoolLastIndex = index;
    table[index].slot_index = (int16_t)index;
    table[index].previous_index = (int16_t)g_remainsPoolTailIndex;
    table[index].next_index = -1;

    previous = g_remainsPoolTailIndex;
    table[previous].next_index = (int16_t)index;
    g_remainsPoolTailIndex = index;
    return (uint32_t)&table[index];
}

/* 0x44c440 */
int32_t RemainsSlot::RemainsPool_Remove(void)
{
    struct RemainsSlot * entry = this;
    volatile struct RemainsSlot *slot = entry;
    volatile struct RemainsSlot *table = (volatile struct RemainsSlot *)(g_remainsSlots);
    struct Sprite *object = slot->sprite;
    uint32_t flags = object->flags;
    if (flags & 1u) {
        object->flags = flags & ~1u;
        Sprite_ForceRelinkCells(object, 0);
    }

    int32_t next = slot->next_index;
    table[slot->previous_index].next_index = (int16_t)next;
    int16_t link = slot->next_index;
    if (link > 0)
        table[link].previous_index = slot->previous_index;

    if (g_remainsPoolTailIndex == (uint32_t)(int32_t)slot->slot_index)
        g_remainsPoolTailIndex = (uint32_t)(int32_t)slot->previous_index;

    int16_t index = slot->slot_index;
    uint32_t last_index = g_remainsPoolLastIndex;
    volatile struct RemainsSlot *last =
        (volatile struct RemainsSlot *)((uintptr_t)table + last_index * 12u);
    if ((uint32_t)(int32_t)index != last_index) {
        table[last->previous_index].next_index = index;
        link = last->next_index;
        if (link > 0)
            table[link].previous_index = slot->slot_index;

        int16_t moved_index = last->slot_index;
        index = slot->slot_index;
        if (next == moved_index)
            next = index;

        slot->sprite = last->sprite;
        slot->index_pair = last->index_pair;
        slot->next_index_dword = last->next_index_dword;
        last->sprite = object;
        slot->slot_index = index;

        if (g_remainsPoolTailIndex == g_remainsPoolLastIndex)
            g_remainsPoolTailIndex = (uint32_t)(int32_t)index;
    }

    last->next_index = -1;
    last->previous_index = -1;
    --g_remainsPoolLastIndex;
    return next;
}

/* 0x44c550 */
int32_t RemainsPool_Compact(void)
{
    struct RemainsSlot *table = (struct RemainsSlot *)g_remainsSlots;
    struct RemainsSlot *entry;
    RECT out;
    int32_t ebx;
    int32_t idx;
    int32_t ret;

    ret = (int32_t)g_remainsPoolLastIndex;
    if (ret > 0x5a) {
        idx = (int32_t)(int16_t)g_remainsPoolHeadIndex;
        ebx = 10;
        for (;;) {
            entry = &table[idx];
            ret = (int32_t)Rect_Intersect(&g_viewportBounds,
                                     (const struct tagRECT *)&entry->sprite->rect_left,
                                     &out);
            if (ret == 0) {
                ret = ((struct RemainsSlot *)(entry))->RemainsPool_Remove();
                ebx--;
                if (ebx <= 0)
                    break;
            } else {
                ret = (int32_t)entry->next_index;
            }
            if (ret <= 0)
                break;
            idx = ret;
        }

        ret = (int32_t)(int16_t)g_remainsPoolHeadIndex;
        if (ebx > 0) {
            do {
                ret = ((struct RemainsSlot *)(&table[ret]))->RemainsPool_Remove();
                ebx--;
            } while (ebx != 0);
        }
    }
    return ret;
}

/* 0x44c5e0 */
uint32_t AM_FASTCALL EffectPool_Init(void *pool, int32_t slot_count, uint32_t active_limit, uint32_t sprite_width, uint32_t sprite_height, uint32_t grid_type)
{

    void *ebx = pool;
    int32_t esi = slot_count;
    uint32_t malloc_result;
    int32_t ebp = 0;
    void *edi;

    ((int32_t *)ebx)[2] = esi;
    ((int32_t *)ebx)[3] = (int32_t)active_limit;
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

            Sprite_AllocateCellLinks((int32_t)sprite_width, (int32_t)sprite_height, (struct Sprite *)edi, grid_type);

            ebp++;
            i += 0x34;
        } while (ebp < esi);
    }

    return malloc_result;
}

/* 0x44c690 */
void EffectPool::Free(void)
{
    struct EffectPool * pool = this;
    int32_t i;

    if (pool->slots == NULL) {
        return;
    }

    for (i = 0; i < pool->capacity; i++) {
        if (pool->slots[i].sprite != NULL) {
            ((struct ObjUntyped *)((uint32_t)(uintptr_t)pool->slots[i].sprite))->Sprite_ReleaseChainHead();
            lib_free(pool->slots[i].sprite);
            pool->slots[i].sprite = NULL;
        }
        pool->slots[i].next_index = -1;
        pool->slots[i].previous_index = -1;
    }

    lib_free(pool->slots);
    pool->slots = NULL;
    pool->tail_index = 0;
    pool->last_slot_index = 0;
    pool->compaction_headroom = 0;
    pool->capacity = 0;
}

/* 0x44c710 */
struct EffectSlot * EffectPool::Append(void)
{
    struct EffectPool * pool = this;
    int32_t idx;

    if (pool->last_slot_index > (int32_t)((uint32_t)pool->capacity - (uint32_t)pool->compaction_headroom)) {
        ((struct EffectPool *)(pool))->Compact();
    }

    idx = (int32_t)((uint32_t)pool->last_slot_index + 1U);
    pool->last_slot_index = idx;

    pool->slots[idx].slot_index = (int16_t)idx;
    pool->slots[idx].previous_index = (int16_t)pool->tail_index;
    pool->slots[idx].next_index = -1;
    pool->slots[pool->tail_index].next_index = (int16_t)idx;
    pool->tail_index = idx;

    return &pool->slots[idx];
}

/* 0x44c780 */
int32_t AM_FASTCALL EffectPool_Remove(struct EffectPool *pool, struct EffectSlot *entry)
{
    volatile struct Sprite *image;
    volatile struct EffectSlot *slot;
    volatile int32_t old_next;
    volatile int32_t entry_index;
    volatile int16_t entry_slot;
    volatile int16_t slot_prev;
    volatile int16_t slot_next;
    volatile struct EffectPool *vpool = pool;
    volatile struct EffectSlot *ventry = entry;

    image = ventry->sprite;
    if ((image->flags & 1) != 0) {
        image->flags &= ~1u;
        Sprite_ForceRelinkCells((void *)(image), 0);
    }

    old_next = ventry->next_index;
    vpool->slots[ventry->previous_index].next_index = ventry->next_index;
    if (ventry->next_index > 0)
        vpool->slots[ventry->next_index].previous_index = ventry->previous_index;

    if (vpool->tail_index == ventry->slot_index)
        vpool->tail_index = ventry->previous_index;

    entry_slot = ventry->slot_index;
    entry_index = vpool->last_slot_index;
    slot = &vpool->slots[entry_index];
    if ((int32_t)entry_slot != entry_index) {
        slot_prev = slot->previous_index;
        vpool->slots[slot_prev].next_index = entry_slot;
        slot_next = slot->next_index;
        if (slot_next > 0)
            vpool->slots[slot_next].previous_index = entry_slot;

        if (old_next == slot->slot_index)
            old_next = entry_slot;

        {
            struct EffectSlot saved = *(struct EffectSlot *)slot;
            *(struct EffectSlot *)ventry = saved;
            slot->sprite = (struct Sprite *volatile )(image);
            ventry->slot_index = entry_slot;
        }

        if (vpool->tail_index == vpool->last_slot_index)
            vpool->tail_index = entry_slot;
    }

    slot->next_index = -1;
    slot->previous_index = -1;
    vpool->last_slot_index--;
    return old_next;
}

/* 0x44c890 */
void EffectPool::Compact(void)
{
    struct EffectPool * pool = this;
    int32_t count;
    int32_t idx;

    count = pool->compaction_headroom;
    if (pool->last_slot_index <= (int32_t)((uint32_t)pool->capacity - (uint32_t)count)) {
        return;
    }

    idx = pool->slots[0].next_index;
    do {
        struct tagRECT overlap;
        if (Rect_Intersect(&g_viewportBounds,
                      (const struct tagRECT *)&pool->slots[idx].sprite->rect_left,
                      &overlap) == 0) {
            idx = EffectPool_Remove(pool, &pool->slots[idx]);
            count--;
            if (count <= 0) {
                break;
            }
        } else {
            idx = pool->slots[idx].next_index;
        }
    } while (idx > 0);

    if (count > 0) {
        idx = pool->slots[0].next_index;
        do {
            idx = EffectPool_Remove(pool, &pool->slots[idx]);
            count--;
        } while (count != 0);
    }
}

/* 0x44c920 */
uint32_t Image_LoadDebrisSequences(void)
{
    uint32_t ret;
    int32_t row_idx;
    volatile struct BitmapSequence *row;

    ret = (uint32_t)g_useImageCache;
    if (ret == 0U) {
        ret = ((struct ObjUntyped *)((int32_t)(uintptr_t)g_debrisAssetPath))->DriveManager_ChdirDotThenPath();
    }

    row = (volatile struct BitmapSequence *)g_debrisBitmapSequences;
    for (row_idx = 0; row_idx < 10; row_idx++, row++) {
        if (row->frame_images == NULL) {
            uint32_t alloc_bytes = (uint32_t)row->frame_count << 2;
            struct ObjectSpriteImage **slots =
                (struct ObjectSpriteImage **)(uintptr_t)lib_malloc(alloc_bytes);
            row->frame_images = slots;
            memset(slots, 0, (uint32_t)row->frame_count << 2);

            int32_t i = 0;
            if (row->frame_count > 0) {
                do {
                    int32_t next_i = i + 1;
                    Image_LoadBitmapByName(&row->frame_images[i], 0x19aU, row->filename_prefix,
                              (uint32_t)next_i, (uint32_t)(uintptr_t)row,
                              0x480U);
                    i = next_i;
                } while (i < row->frame_count);
            }
            ret = (uint32_t)i;
        }
    }

    return ret;
}

/* 0x44c9b0 */
uint32_t Image_FreeDebrisSequences(void)
{
    struct ImageSequence *table;
    int32_t i;

    table = (struct ImageSequence *)g_debrisSequences;
    do {
        if (table->frame_images != NULL) {
            for (i = 0; i < table->frame_count; i++) {
                ((struct ObjUntyped *)((void *)&table->frame_images[i]))->Image_ReleaseSlot();
            }
        }
        lib_free(table->frame_images);
        table->frame_images = NULL;
        table++;
    } while ((uintptr_t)&table->frame_images < (uintptr_t)g_wreckSequenceImages);

    return 0;
}

/* 0x44ca00 */
int32_t AM_FASTCALL RecordType0_Update(uint32_t index, struct EffectSlot *effect, struct EffectPool *owner)
{
    (void)index;

    struct Sprite *sprite = effect->sprite;
    effect->elapsed_ms += g_game->frame_delta_ms;
    if (effect->elapsed_ms > effect->step_counter) {
        if (effect->expiry_threshold != 0) {
            const struct ImageSequence *tab = &((const struct ImageSequence *)g_debrisSequences)[effect->image_set];
            effect->frame_index++;
            if ((int32_t)effect->frame_index >= tab->frame_count) {
                effect->frame_index = 0;
            }
            sprite->current_image = tab->frame_images[effect->frame_index];
        }
        sprite->x = (int16_t)(sprite->x + effect->x_step);
        sprite->y = (int16_t)(sprite->y + effect->y_step);
        sprite->height = (int16_t)(sprite->height + (uint16_t)effect->expiry_threshold);

        int16_t point[2];
        point[0] = sprite->x;
        point[1] = (int16_t)(sprite->y - sprite->height);
        if (Rect_ContainsPoint(&g_effectBounds, point) == 0) {
            return EffectPool_Remove(owner, effect);
        }

        if (sprite->height > 0) {
            effect->expiry_threshold--;
        } else {
            int16_t y = sprite->y;
            int16_t x = sprite->x;
            sprite->height = 0;
            const uint8_t *grid = (const uint8_t *)(uintptr_t)g_mapCellFlags;
            if ((grid[((int32_t)(y >> 4) << (g_mapCellWidthShift & 31)) + (x >> 4)] & 1U) != 0U) {
                Explosion_StartAtShortPoint((uint32_t)(uint16_t)x, (uint32_t)(uint16_t)y, 0x93U,
                          (uint32_t)(uintptr_t)g_impactAreaBounds, 0x45U, 0U, 0U, 0U, 0U, 0x3f1U);
                return EffectPool_Remove(owner, effect);
            }
            int32_t bounce = (int32_t)effect->expiry_threshold;
            if (bounce >= -4) {
                struct Sprite *src = effect->sprite;
                struct Sprite *obj = (struct Sprite *)SpritePool_Append()->sprite;
                obj->flags = 0x80000001U;
                obj->current_image = src->current_image;
                obj->x = src->x;
                obj->y = src->y;
                obj->draw_or_sound_word = src->draw_or_sound_word;
                obj->draw_order = 0xdac;
                Sprite_ForceRelinkCells(obj, 0U);
                return EffectPool_Remove(owner, effect);
            }
            effect->expiry_threshold = (uint32_t)((bounce < 0 ? -bounce : bounce) - 3);
        }
        effect->elapsed_ms = 0;
    }
    ((struct Sprite *)(sprite))->ClampPosition();
    Sprite_ForceRelinkCells(sprite, 0U);
    return effect->next_index;
}

struct Record44cba0Direction {
    uint32_t *image_pointer;
    uint16_t x_offset;
    uint8_t unknown_0x006[2];
    uint16_t y_offset;
    uint8_t unknown_0x00a[2];
    uint16_t height;
    uint8_t unknown_0x00e[0x12];
};

struct Point44cba0 {
    uint16_t x;
    uint16_t y;
};

/* 0x44cba0 */
uint32_t AM_FASTCALL Effect_SpawnDebris(void *position, uint32_t draw_or_sound_word, int32_t image_set, int32_t spread, int32_t angle)
{
    const struct Point44cba0 *point = (const struct Point44cba0 *)position;
    const struct Record44cba0Direction *direction =
        (const struct Record44cba0Direction *)g_debrisSequenceImages;
    struct EffectSlot *record;
    struct Sprite *sprite;
    int32_t half;
    int32_t random_value;
    uint32_t result;

    if (Rect_ContainsPoint((void *)&g_effectBounds, position) == 0)
        return 0;

    record = ((struct EffectPool *)((struct EffectPool *)g_debrisEffectPool))->Append();
    record->type = 0;
    record->image_set = (uint32_t)image_set;
    record->frame_index = 0;
    record->elapsed_ms = 0;

    half = spread >> 1;
    if (angle < 0) {
        random_value = (int32_t)lib_rand();
        record->x_step_word = random_value % spread - half;
        random_value = (int32_t)lib_rand();
        record->y_step_word = random_value % spread - half;
    } else {
        record->x_step_word =
            (int32_t)(int64_t)(g_directionX[angle] * (double)spread);
        record->y_step_word =
            (int32_t)(int64_t)(g_directionY[angle] * (double)spread);
    }

    random_value = (int32_t)lib_rand();
    record->expiry_threshold = random_value % half + half;
    random_value = (int32_t)lib_rand();
    record->owner_id = 0;
    record->step_counter = (uint32_t)(random_value % 75 + 25);

    sprite = record->sprite;
    sprite->flags = 0x80000001U;
    sprite->current_image = (struct ObjectSpriteImage *)(uintptr_t)
        *direction[image_set].image_pointer;
    sprite->x = (int16_t)(direction[image_set].x_offset +
                                    point->x);
    sprite->y = (int16_t)(direction[image_set].y_offset +
                                    point->y);
    sprite->draw_order = 0;
    sprite->height = (int16_t)direction[image_set].height;
    sprite->draw_or_sound_word = draw_or_sound_word;

    result = (uint32_t)image_set << 5;
    result = (result & 0xffff0000U) | direction[image_set].height;
    return result;
}

/* 0x44ccb0 */
int32_t ObjUntyped::Effect_SpawnDebrisBurst(void)
{
    uint32_t action_state = (uint32_t)this;
    struct ActionState *obj = (struct ActionState *)(uintptr_t)action_state;
    struct Sprite *sprite = obj->sprite;
    int32_t result;
    int32_t i;
    int32_t random_value;
    int32_t count;

    for (i = 0; i < 6; i++)
        result = (int32_t)Effect_SpawnDebris(&sprite->x,
                                    sprite->draw_or_sound_word, i, 9, -1);

    random_value = (int32_t)lib_rand();
    count = random_value % 5 + 6;
    result = random_value / 5;
    if (count > 0) {
        i = count;
        do {
            random_value = (int32_t)lib_rand();
            result = (int32_t)Effect_SpawnDebris(&sprite->x,
                                        sprite->draw_or_sound_word,
                                        random_value % 3 + 7, 9, -1);
            i--;
            if (i == 0)
                break;
        } while (1);
    }
    return result;
}

/* 0x44cd10 */
uint32_t Image_LoadWreckSequences(void)
{

    if (g_useImageCache == 0) {
        ((struct ObjUntyped *)(g_debrisAssetPath))->DriveManager_ChdirDotThenPath();
    }

    for (struct BitmapSequence *row = &g_debrisBitmapSequences[10];
         row < &g_debrisBitmapSequences[23];
         row++) {
        if (row->frame_images == NULL) {
            uint32_t count = (uint32_t)row->frame_count;
            row->frame_images = (struct ObjectSpriteImage **)lib_malloc(count * 4);
            memset(row->frame_images, 0, count * 4);

            if (row->frame_count > 0) {
                for (uint32_t i = 0; i < count; i++) {
                    Image_LoadBitmapByName(&row->frame_images[i], 0x19a,
                              row->filename_prefix, i + 1, (uint32_t)row, 0x480);
                }
            }
        }
    }

    return 0;
}

/* 0x44cda0 */
uint32_t Image_FreeWreckSequences(void)
{
    struct ImageSequence *table = (struct ImageSequence *)(g_wreckSequences);
    uint32_t result;

    do {
        if (table->frame_images != NULL) {
            for (int32_t i = 0; i < table->frame_count; ++i) {
                ((struct ObjUntyped *)(&table->frame_images[i]))->Image_ReleaseSlot();
            }
        }
        result = lib_free(table->frame_images);
        table->frame_images = NULL;
        ++table;
    } while ((uintptr_t)&table->frame_images < (uintptr_t)g_flashDirectionImages);

    return result;
}

/* 0x44cdf0 */
int32_t AM_FASTCALL RecordType1_Update(uint32_t index, struct EffectSlot *effect, struct EffectPool *owner)
{
    (void)index;

    struct Sprite *sprite = effect->sprite;
    effect->elapsed_ms += g_game->frame_delta_ms;
    if (effect->elapsed_ms > effect->step_counter) {
        if (effect->expiry_threshold != 0) {
            const struct ImageSequence *tab = &((const struct ImageSequence *)g_wreckSequences)[effect->image_set];
            effect->frame_index++;
            if ((int32_t)effect->frame_index >= tab->frame_count) {
                effect->frame_index = 0;
            }
            sprite->current_image = tab->frame_images[effect->frame_index];
        }
        sprite->x = (int16_t)(sprite->x + effect->x_step);
        sprite->y = (int16_t)(sprite->y + effect->y_step);
        sprite->height = (int16_t)(sprite->height + (uint16_t)effect->expiry_threshold);

        int16_t point[2];
        point[0] = sprite->x;
        point[1] = (int16_t)(sprite->y - sprite->height);
        if (Rect_ContainsPoint(&g_effectBounds, point) == 0) {
            return EffectPool_Remove(owner, effect);
        }

        if (sprite->height > 0) {
            effect->expiry_threshold--;
        } else {
            int16_t y = sprite->y;
            int16_t x = sprite->x;
            sprite->height = 0;
            const uint8_t *grid = (const uint8_t *)(uintptr_t)g_mapCellFlags;
            if ((grid[((int32_t)(y >> 4) << (g_mapCellWidthShift & 31)) + (x >> 4)] & 1U) != 0U) {
                Explosion_StartAtShortPoint((uint32_t)(uint16_t)x, (uint32_t)(uint16_t)y, 0x93U,
                          (uint32_t)(uintptr_t)g_impactAreaBounds, 0x45U, 0U, 0U, 0U, 0U, 0x3f1U);
                return EffectPool_Remove(owner, effect);
            }
            int32_t bounce = (int32_t)effect->expiry_threshold;
            if (bounce >= -4) {
                struct Sprite *src = effect->sprite;
                struct Sprite *obj = (struct Sprite *)SpritePool_Append()->sprite;
                obj->flags = 0x80000001U;
                obj->current_image = src->current_image;
                obj->x = src->x;
                obj->y = src->y;
                obj->rect_left = 0;
                obj->rect_right = 0;
                obj->rect_top = 0;
                obj->rect_bottom = 0;
                obj->draw_or_sound_word = src->draw_or_sound_word;
                obj->draw_order = 0xdac;
                Sprite_ForceRelinkCells(src, 0U);
                Sprite_ForceRelinkCells(obj, 0U);
                return EffectPool_Remove(owner, effect);
            }
            effect->expiry_threshold = (uint32_t)((bounce < 0 ? -bounce : bounce) - 3);
        }
        effect->elapsed_ms = 0;
    }
    ((struct Sprite *)(sprite))->ClampPosition();
    Sprite_ForceRelinkCells(sprite, 0U);
    return effect->next_index;
}

struct Point44cfa0 {
    uint16_t x;
    uint16_t y;
};

struct Data44cfa0 {
    uint32_t image_pointer;
    uint16_t x_offset;
    uint8_t unknown_0x006[2];
    uint16_t y_offset;
    uint8_t unknown_0x00a[2];
    uint16_t height;
    uint8_t unknown_0x00e[0x12];
};

/* 0x44cfa0 */
uint32_t AM_FASTCALL Effect_SpawnWreckDebris(void *position, uint32_t draw_or_sound_word, int32_t image_set, int32_t spread)
{
    struct EffectSlot *record;
    struct Sprite *sprite;
    struct Point44cfa0 *point;
    struct Data44cfa0 *data;
    int32_t half_bound;
    uint32_t index_offset;
    uint32_t result;

    if (Rect_ContainsPoint((void *)g_effectBoundsAddress, position) == 0)
        return 0;

    record = (struct EffectSlot *)(uintptr_t)((struct EffectPool *)((struct EffectPool *)g_debrisEffectPool))->Append();
    record->type = 1;
    record->image_set = (uint32_t)image_set;
    record->frame_index = 0;
    record->elapsed_ms = 0;

    half_bound = spread >> 1;
    record->x_step_word = (uint32_t)(lib_rand() % spread - half_bound);
    record->y_step_word = (uint32_t)(lib_rand() % spread - half_bound);
    record->expiry_threshold = (uint32_t)(lib_rand() % half_bound + half_bound);
    record->step_counter = lib_rand() % 75 + 25;
    record->owner_id = 0;

    sprite = record->sprite;
    point = (struct Point44cfa0 *)position;
    data = (struct Data44cfa0 *)g_wreckSequenceImages;
    sprite->flags = 0x80000001U;
    index_offset = (uint32_t)image_set << 5;
    sprite->current_image = (struct ObjectSpriteImage *)(uintptr_t)*(uint32_t *)(uintptr_t)data[image_set].image_pointer;
    sprite->x = (int16_t)(data[image_set].x_offset + point->x);
    sprite->y = (int16_t)(data[image_set].y_offset + point->y);
    sprite->height = data[image_set].height;
    sprite->draw_order = 0;
    sprite->draw_or_sound_word = draw_or_sound_word;

    result = index_offset;
    result = (result & 0xffff0000U) | data[image_set].height;
    return result;
}

/* 0x44d090 */
uint32_t AM_FASTCALL Effect_SpawnWreck(int32_t wreck_type, void *origin_point, uint32_t draw_or_sound_word, int32_t angle)
{
    struct Data44d090 {
        uint32_t variant_tables[8];
    };
    struct Sarge *obj;
    const POINTS *point = (const POINTS *)origin_point;
    struct Data44d090 *data = (struct Data44d090 *)g_wreckSequenceImages;
    int32_t group;
    int32_t variant;
    int32_t i;

    if (wreck_type == 1) {
        group = 1;
    } else if (wreck_type == 2) {
        group = 2;
    } else {
        group = 0;
    }

    i = angle >> 3;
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

    obj = *(struct Sarge **)(uintptr_t)RemainsPool_Append();
    obj->object_id = 0x80000001U;
    obj->position = ((uint32_t *)(uintptr_t)data[group].variant_tables[0])[variant];
    obj->stored_position_x = (uint16_t)point->x;
    obj->stored_position_y = (uint16_t)point->y;
    obj->next_node = (int32_t)draw_or_sound_word;
    obj->third_sighting_slot_low = 0xdac;
    Sprite_ForceRelinkCells(obj, (uint32_t)(uintptr_t)origin_point);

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
            Effect_SpawnWreckDebris(origin_point, draw_or_sound_word, i, 0xb);
            --count;
        }
    }

    return 0;
}

/* 0x44d1c0 */
uint32_t AM_FASTCALL Effect_SpawnWreckDebrisPair(int32_t wreck_type, uint32_t position, uint32_t draw_or_sound_word)
{

    if (wreck_type - 1 != 0)
        goto	done;

    Effect_SpawnWreckDebris((void *)position, draw_or_sound_word, 9, 11);
    Effect_SpawnWreckDebris((void *)position, draw_or_sound_word, 9, 9);

done:
    return 0;
}

/* 0x44d1f0 */
int32_t AM_FASTCALL Effect_SpawnRandomDebris(uint32_t origin_point, uint32_t draw_or_sound_word, uint32_t unknown_unused_argument)
{
    static const int32_t counts[10] = {1, 1, 1, 1, 1, 1, 2, 2, 2, 3};
    int32_t random_value = (int32_t)lib_rand();
    int32_t count = counts[random_value % 10];
    int32_t result = random_value;
    void *context = (void *)(uintptr_t)origin_point;

    (void)unknown_unused_argument;
    while (count > 0) {
        random_value = (int32_t)lib_rand();
        result = (int32_t)Effect_SpawnDebris(context, draw_or_sound_word,
                                    random_value % 3 + 7, 11, -1);
        --count;
    }
    return result;
}

/* 0x44d280 */
void AM_FASTCALL Effect_SpawnDirectionalDebris(void *position, int32_t direction_angle, uint32_t draw_or_sound_word)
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

    octant = (direction_angle + 16) >> 5;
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
                Effect_SpawnDebris(position, draw_or_sound_word, i, 7, angle);
            }
        }
    }
}

/* 0x44d4c0 */
uint32_t ObjUntyped::SpritePool_CopySprite(void)
{
    int32_t source_item = (int32_t)this;
    struct ArmyItem *src = (struct ArmyItem *)(intptr_t)source_item;
    struct Sprite *obj = (struct Sprite *)(SpritePool_Append()->sprite);
    obj->flags = 0x80000001;
    obj->current_image = (struct ObjectSpriteImage *)(intptr_t)src->position;
    obj->packed_point = (uint32_t)src->sprite_point;
    obj->draw_or_sound_word = (uint32_t)src->direction_storage;
    obj->draw_order = 0x9c4;
    return Sprite_ForceRelinkCells(obj, 0);
}

/* 0x44d500 */
uint32_t ObjUntyped::RemainsPool_CopySprite(void)
{
    int32_t source_sprite = (int32_t)this;
    struct Sprite *src = (struct Sprite *)(intptr_t)source_sprite;
    uint32_t alloc_ret = RemainsPool_Append();
    struct Sprite *obj = *(struct Sprite **)alloc_ret;
    obj->flags = 0x80000001;
    obj->current_image = src->current_image;
    obj->packed_point = src->packed_point;
    obj->draw_or_sound_word = src->draw_or_sound_word;
    obj->draw_order = 0x9c4;
    return Sprite_ForceRelinkCells(obj, 0);
}

/* 0x44d540 */
uint32_t Image_LoadFlashDirections(void)
{
    volatile struct DirectionalBitmapSet *row;
    int32_t count;
    uint32_t bytes;
    int32_t i;

    if (g_useImageCache == 0)
        ((struct ObjUntyped *)((int32_t)(uintptr_t)g_flashAssetPath))->DriveManager_ChdirDotThenPath();

    row = (volatile struct DirectionalBitmapSet *)(uintptr_t)g_flashBitmapSets;
    for (i = 0; i < 4; i++, row++) {
        if (row->direction_images != 0)
            continue;

        count = row->direction_count;
        bytes = (uint32_t)count * 4U;
        row->direction_images = (struct ObjectSpriteImage **)(uintptr_t)lib_malloc(bytes);
        memset((void *)(uintptr_t)row->direction_images, 0, bytes);

        if (count > 0) {
            for (int32_t index = 1; index <= count; index++) {
                Image_LoadBitmapByName(&row->direction_images[index - 1], 0x193U,
                          row->filename_prefix, (uint32_t)index,
                          (uint32_t)(uintptr_t)row, 0x100U);
            }
        }
    }
    return 0;
}

/* 0x44d5d0 */
uint32_t Image_FreeFlashDirections(void)
{
    int *ptr = (int *)g_flashDirectionImages;
    int *end = (int *)g_flashDirectionImagesEnd;

    do {
        if (*ptr != 0) {
            int count = *(ptr - 1);
            int i = 0;
            if (count > 0) {
                do {
                    ((struct ObjUntyped *)((void *)(*ptr + i * 4)))->Image_ReleaseSlot();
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
void AM_FASTCALL Effect_SpawnFlash(uint32_t x, uint32_t y, int32_t direction, int32_t slot_type, uint32_t arg5)
{
    volatile struct FlashSlot *slot;
    const volatile struct DirectionalBitmapSet *row;
    volatile struct FlashSprite *child;
    struct ObjectSpriteImage *image;
    int32_t count, step, index;

    slot = (struct FlashSlot *)(uintptr_t)((struct EffectPool *)(g_flashEffectPool))->Append();
    slot->image_set = (uint8_t)slot_type;
    slot->owner_id = arg5;
    slot->type = 2;
    slot->frame_index = 0;
    slot->elapsed_ms = 0;
    slot->x_step_word = 0;
    slot->y_step_word = 0;

    row = &g_flashBitmapSets[slot_type];
    count = row->direction_count;
    step = 0x100 / count;
    index = (int32_t)((uint32_t)direction + (step >> 1)) / step;
    if (index >= count)
        index -= count;
    slot->direction_index = index;
    slot->step_counter = row->duration_ms;

    child = slot->sprite;
    child->flags = 0x80000001;
    image = row->direction_images[index];
    child->y = (int16_t)y;
    child->height = 0;
    child->draw_order = 0;
    child->remap_table = 0;
    child->current_image = image;
    child->x = (int16_t)x;
}

/* 0x44d6d0 */
int32_t ObjUntyped::Object_FindSprite(void)
{
    uint32_t object_id = (uint32_t)this;
    void *eax = ((struct ObjUntyped *)(object_id))->ObjectId_Find();
    if (eax == NULL) {
        return 0;
    }
    int32_t ecx = *(int32_t *)eax;
    ecx = (ecx >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK;
    ecx--;
    ecx -= 2;
    if (ecx == 0) {
        struct Vehicle *obj = (struct Vehicle *)eax;
        uint8_t cl = obj->use_second_sprite;
        int32_t eax_val = (int32_t)(uintptr_t)obj->sprites;
        if (cl != 0) {
            eax_val += 0xe4;
        }
        return eax_val;
    }
    ecx -= 2;
    if (ecx == 0) {
        struct Trooper *obj = (struct Trooper *)eax;
        int32_t eax_val = (int)(obj->action_state);
        if (eax_val == 0) {
            return 0;
        }
        struct ActionState *sub = (struct ActionState *)eax_val;
        return (int)(sub->sprite);
    }
    ecx--;
    if (ecx == 0) {
        struct Trooper *obj = (struct Trooper *)eax;
        int32_t eax_val = (int)(obj->weapon_action_state);
        if (eax_val == 0) {
            return 0;
        }
        struct ActionState *sub = (struct ActionState *)eax_val;
        return (int)(sub->sprite);
    }
    return 0;
}

/* 0x44d720 */
int32_t AM_FASTCALL RecordType2_Update(uint32_t slot_index, struct EffectSlot *entry, void *pool)
{
    struct Sprite *sprite;
    struct Sprite *owner;
    uint32_t elapsed;
    uint32_t duration;

    (void)slot_index;
    sprite = entry->sprite;
    owner = (struct Sprite *)(uintptr_t)((struct ObjUntyped *)(entry->owner_id))->Object_FindSprite();
    if (owner != NULL && (owner->flags & 1U) != 0U && owner->frames != NULL) {
        sprite->x = (int16_t)(owner->frames[owner->frame_index].x_offset +
                                        owner->x);
    }

    elapsed = entry->elapsed_ms + g_game->frame_delta_ms;
    duration = entry->step_counter;
    entry->elapsed_ms = elapsed;
    if (elapsed <= duration) {
        Sprite_ForceRelinkCells(sprite, 0U);
        return (int32_t)entry->next_index;
    }

    if (entry->image_set == 1U) {
        Explosion_StartAtShortPoint(
            (uint32_t)(uint16_t)sprite->x,
            (uint32_t)(uint16_t)sprite->y,
            0x79U,
            (uint32_t)(uintptr_t)g_impactAreaBounds,
            0x45U,
            0U,
            0U,
            0U,
            0U,
            0xffffffffU);
    }
    return EffectPool_Remove((struct EffectPool *)(pool), entry);
}

/* 0x44d7c0 */
uint32_t Image_LoadFlameGrid(void)
{
    int32_t i;
    int32_t j;
    uint32_t rows;
    uint32_t total;
    struct ObjectSpriteImage **cells;

    if (g_useImageCache == 0)
        ((struct ObjUntyped *)((int32_t)(uintptr_t)g_flashAssetPath))->DriveManager_ChdirDotThenPath();

    total = (g_flameGridRows * g_flameGridColumns) << 2;
    g_flameImageGrid = lib_malloc(total);
    memset((void *)(uintptr_t)g_flameImageGrid, 0, total);

    i = 0;
    rows = g_flameGridRows;
    while (i < (int32_t)rows) {
        j = 0;
        while (j < (int32_t)g_flameGridColumns) {
            cells = (struct ObjectSpriteImage **)(uintptr_t)g_flameImageGrid;
            Image_LoadBitmapByName(&cells[(uint32_t)i * g_flameGridColumns + (uint32_t)j], 0x190U,
                           (uint32_t)(i + 1), (uint32_t)(j + 1),
                           (uint32_t)(uintptr_t)g_flameFilenamePrefix, 0x100U);
            j++;
        }
        i++;
        rows = g_flameGridRows;
    }
    return rows;
}

/* 0x44d880 */
uint32_t Image_FreeFlameGrid(void)
{
    if (g_flameImageGrid != 0) {
        uint32_t i = 0;
        if ((int32_t)g_flameGridRows > 0) {
            do {
                uint32_t j = 0;
                if ((int32_t)g_flameGridColumns > 0) {
                    do {
                        uint32_t idx = g_flameImageGrid + (i * g_flameGridColumns + j) * 4;
                        ((struct ObjUntyped *)((void *)idx))->Image_ReleaseSlot();
                        j++;
                    } while ((int32_t)j < (int32_t)g_flameGridColumns);
                }
                i++;
            } while ((int32_t)i < (int32_t)g_flameGridRows);
        }
        lib_free((void *)g_flameImageGrid);
        g_flameImageGrid = 0;
    }
    return 0;
}

/* 0x44d8f0 */
uint32_t AM_FASTCALL Effect_SpawnFlame(uint32_t x, uint32_t y, int32_t image_row, int32_t frame_index)
{
    struct EffectSlot *rec = ((struct EffectPool *)((struct EffectPool *)g_flashEffectPool))->Append();
    uint32_t *durations = (uint32_t *)g_flameFrameDurationMs;
    struct ObjectSpriteImage **images = (struct ObjectSpriteImage **)(uintptr_t)g_flameImageGrid;
    struct Sprite *sprite;

    rec->type = 3;
    rec->image_set_byte = 0;
    rec->frame_index = (uint32_t)frame_index;
    rec->elapsed_ms = 0;
    rec->x_step_word = 0;
    rec->y_step_word = 0;
    rec->owner_id = 0;
    rec->expiry_threshold = (uint32_t)frame_index;
    rec->step_counter = durations[frame_index];

    sprite = rec->sprite;
    sprite->flags = 0x80000001u;
    sprite->x = (int16_t)x;
    sprite->current_image = images[(uint32_t)image_row * g_flameGridColumns + (uint32_t)frame_index];
    sprite->y = (int16_t)y;
    sprite->height = 0;
    sprite->draw_or_sound_word = 0;
    sprite->draw_order = (uint16_t)(g_game->simulation_time_ms & 0x7fffu);

    return (uint32_t)(uintptr_t)sprite;
}

/* 0x44d980 */
int32_t AM_FASTCALL RecordType3_Update(uint32_t slot_index, struct Sarge *entry, void *pool)
{
    (void)slot_index;

    if ((uint32_t)entry->cell != 0) {
        return EffectPool_Remove((struct EffectPool *)(pool), (struct EffectSlot *)(entry));
    }

    Sprite_ForceRelinkCells(entry->current_weapon, 0);
    entry->cell += (int32_t)g_game->frame_delta_ms;
    return (int32_t)(int16_t)entry->next_index;
}

/* 0x44d9c0 */
void Image_LoadScars(void)
{
    struct Image **scar_images;
    int32_t i;

    if (g_useImageCache == 0) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)g_flashAssetPath))->DriveManager_ChdirDotThenPath();
    }

    scar_images = (struct Image **)(uintptr_t)lib_malloc(3U * sizeof(struct Image *));
    g_scarMaskImages = scar_images;
    scar_images[0] = NULL;
    scar_images[1] = NULL;
    scar_images[2] = NULL;

    for (i = 0; i < 3; i++) {
        Image_LoadMaskByName(&g_scarMaskImages[i], 0x197U, 1U, (uint32_t)(i + 1),
                       (uint32_t)(uintptr_t)g_scarFilenamePrefix, (uint32_t)(uintptr_t)g_dimRemap);
    }
}

/* 0x44da20 */
uint32_t Image_FreeScars(void)
{
    if (g_scarImages != 0) {
        int i = 0;
        do {
            ((struct ObjUntyped *)((void *)(g_scarImages + i)))->Image_ReleaseSlot();
            i += 4;
        } while (i < 0xc);
        lib_free((void *)g_scarImages);
        g_scarImages = 0;
    }
    return 0;
}

/* 0x44da60 */
uint32_t AM_FASTCALL Effect_SpawnScar(uint32_t x, uint32_t y, int32_t idx)
{
    struct SpriteSlot *rec = SpritePool_Append();
    struct Sprite *obj = (struct Sprite *)rec->sprite;
    obj->flags = 0x80000001u;
    struct Image *img = g_scarMaskImages[idx];
    obj->x = (int16_t)x;
    obj->current_image = (struct ObjectSpriteImage *)img;
    obj->y = (int16_t)y;
    img = g_scarMaskImages[idx];
    obj->draw_order = 0x7d0;
    obj->draw_or_sound_word = (uint32_t)(uintptr_t)img->remap_table;
    return Sprite_ForceRelinkCells(obj, 0);
}

/* 0x44dab0 */
void Image_LoadOverlaySet(void)
{
    struct Image **frag_images;
    struct Image **flag_images;
    int32_t i;
    int32_t j;

    g_stripeMaskImages = (struct Image **)(uintptr_t)lib_malloc(2U * sizeof(struct Image *));
    if (g_useImageCache == 0) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)g_flashAssetPath))->DriveManager_ChdirDotThenPath();
    }

    Image_LoadMaskByName(&g_stripeMaskImages[0], 0x199U, 1U, 1U, (uint32_t)(uintptr_t)g_stripeFilenamePrefix,
                   (uint32_t)(uintptr_t)g_stripeRemapTable);
    Image_LoadMaskByName(&g_stripeMaskImages[1], 0x199U, 1U, 2U, (uint32_t)(uintptr_t)g_stripeFilenamePrefix,
                   (uint32_t)(uintptr_t)g_stripeRemapTable);

    if (g_game->network_role != 0) {
        frag_images = (struct Image **)(uintptr_t)lib_malloc(20U * sizeof(struct Image *));
        g_fragBitmapImages = frag_images;
        for (i = 0; i < 20; i++) {
            frag_images[i] = NULL;
        }
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 5; j++) {
                Image_LoadBitmapByName(&g_fragBitmapImages[i * 5 + j], 0x192U, (uint32_t)(i + 1),
                          (uint32_t)(j + 1), (uint32_t)(uintptr_t)g_fragFilenamePrefix, 0U);
            }
        }

        flag_images = (struct Image **)(uintptr_t)lib_malloc(4U * sizeof(struct Image *));
        g_flagBitmapImages = flag_images;
        flag_images[0] = NULL;
        flag_images[1] = NULL;
        flag_images[2] = NULL;
        flag_images[3] = NULL;
        for (i = 0; i < 4; i++) {
            Image_LoadBitmapByName(&g_flagBitmapImages[i], 0x19eU, (uint32_t)(i + 1), 1U,
                      (uint32_t)(uintptr_t)g_flagFilenamePrefix, 0U);
        }
    }
}

/* 0x44dbe0 */
uint32_t Image_FreeOverlaySet(void)
{
    if (g_stripeImages != 0) {
        uint32_t esi = 0;
        do {
            ((struct ObjUntyped *)((void *)(g_stripeImages + esi)))->Image_ReleaseSlot();
            esi += 4;
        } while (esi < 8);
        lib_free((void *)g_stripeImages);
        g_stripeImages = 0;
    }
    if (g_game->network_role != 0) {
        if (g_fragImages != 0) {
            uint32_t esi = 0;
            do {
                uint32_t edi = 5;
                do {
                    ((struct ObjUntyped *)((void *)(g_fragImages + esi)))->Image_ReleaseSlot();
                    esi += 4;
                    edi--;
                } while (edi != 0);
            } while (esi < 0x50);
            lib_free((void *)g_fragImages);
            g_fragImages = 0;
        }
        if (g_flagImages != 0) {
            uint32_t esi = 0;
            do {
                uint32_t edi = 1;
                do {
                    ((struct ObjUntyped *)((void *)(g_flagImages + esi)))->Image_ReleaseSlot();
                    esi += 4;
                    edi--;
                } while (edi != 0);
            } while (esi < 0x10);
            lib_free((void *)g_flagImages);
            g_flagImages = 0;
        }
    }
    return 0;
}

/* 0x44dcc0 */
void Image_LoadSmoke(void)
{
    struct ObjectSpriteImage **smoke_images;
    int32_t i;

    if (g_useImageCache == 0) {
        ((struct ObjUntyped *)((int32_t)(uintptr_t)g_flashAssetPath))->DriveManager_ChdirDotThenPath();
    }

    smoke_images = (struct ObjectSpriteImage **)(uintptr_t)lib_malloc(4U * sizeof(struct ObjectSpriteImage *));
    g_smokeMaskImages = smoke_images;
    smoke_images[0] = NULL;
    smoke_images[1] = NULL;
    smoke_images[2] = NULL;
    smoke_images[3] = NULL;

    for (i = 0; i < 4; i++) {
        Image_LoadMaskByName(&g_smokeMaskImages[i], 0x198U, 1U, (uint32_t)(i + 1),
                  (uint32_t)(uintptr_t)g_smokeFilenamePrefix, ((const uint32_t *)g_smokeRemapTableAddress)[i]);
    }
}

/* 0x44dd30 */
uint32_t Image_FreeSmoke(void)
{
    if (g_smokeImages != 0) {
        int i = 0;
        do {
            ((struct ObjUntyped *)((void *)(g_smokeImages + i)))->Image_ReleaseSlot();
            i += 4;
        } while (i < 0x10);
        lib_free((void *)g_smokeImages);
        g_smokeImages = 0;
    }
    return 0;
}

/* 0x44dd70 */
void Image_LoadFireGrid(void)
{
    uint32_t total_size;
    uint32_t *objects;
    uint32_t dwords;
    uint32_t remainder;
    uint32_t row;
    uint32_t column;

    if (g_useImageCache == 0) {
        char buf[20];

        lib_sprintf(buf, g_miscAssetPathFormat, g_objectArchiveDirectory);
        ((struct ObjUntyped *)((int32_t)(uintptr_t)buf))->DriveManager_ChdirDotThenPath();
    }

    total_size = (g_fireGridRows * g_fireGridColumns) << 2;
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

    if ((int32_t)g_fireGridRows > 0) {
        for (row = 0; (int32_t)row < (int32_t)g_fireGridRows; row++) {
            if ((int32_t)g_fireGridColumns > 0) {
                for (column = 0;
                     (int32_t)column < (int32_t)g_fireGridColumns;
                     column++) {
                    Image_LoadBitmapByName(&objects[row * g_fireGridColumns + column],
                              0x19d, row + 1, column + 1,
                              (uint32_t)(uintptr_t)g_fireFilenamePrefix, 0x100);
                }
            }
        }
    }
}

/* 0x44de50 */
uint32_t Image_FreeFireGrid(void)
{
    uint32_t base_ptr = g_fireImageGrid;
    if (base_ptr == 0) {
        return 0;
    }
    uint32_t count_y = g_fireGridRows;
    if ((int32_t)count_y > 0) {
        uint32_t count_x = g_fireGridColumns;
        uint32_t i = 0;
        if ((int32_t)count_x > 0) {
            do {
                uint32_t j = 0;
                do {
                    uint32_t index = i * count_x + j;
                    uint32_t offset = base_ptr + index * 4;
                    ((struct ObjUntyped *)((void *)offset))->Image_ReleaseSlot();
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
    int16_t x;
    int16_t y;
};

/* 0x44dec0 */
void AM_FASTCALL Effect_SpawnSmoke(void *position, uint32_t height)
{
    struct EffectSlot *rec;
    struct Sprite *sprite;
    const struct Point44dec0 *point = (const struct Point44dec0 *)position;

    if (Rect_ContainsPoint(g_effectBoundsAddress, position) == 0) {
        return;
    }

    rec = ((struct EffectPool *)((struct EffectPool *)g_flashEffectPool))->Append();
    rec->type = 4;
    rec->image_set_byte = 0;
    rec->frame_index = 0;
    rec->elapsed_ms = 0;
    rec->x_step_word = g_smokeXStep;
    rec->y_step_word = g_smokeYStep;
    rec->owner_id = 0;
    rec->step_counter = 1;
    rec->expiry_threshold = g_smokeStepIntervalMs;

    sprite = rec->sprite;
    sprite->flags = 0x80000001u;
    sprite->current_image = g_smokeMaskImages[0];
    sprite->x = point->x;
    sprite->y = point->y;
    sprite->height = (int16_t)height;
    sprite->draw_order = 0x7ff0;
    sprite->draw_or_sound_word = (uint32_t)(uintptr_t)g_shadeRemaps[0];
}

/* 0x44df50 */
int32_t AM_FASTCALL RecordType4_Update(uint32_t index, struct EffectSlot *effect, struct EffectPool *owner)
{
    (void)index;

    struct Sprite *sprite = effect->sprite;
    if (effect->elapsed_ms > effect->expiry_threshold) {
        uint32_t count = ++effect->step_counter;
        uint32_t stage = effect->frame_index;
        if (count > ((const uint32_t *)g_smokeFrameStepCounts)[stage]) {
            effect->frame_index = ++stage;
            if ((int32_t)stage >= 4) {
                return EffectPool_Remove(owner, effect);
            }

            struct ObjectSpriteImage *const *images = (struct ObjectSpriteImage *const *)(uintptr_t)g_smokeImages;
            sprite->current_image = images[stage];
            sprite->draw_or_sound_word = ((const uint32_t *)g_smokeRemapTableAddress)[effect->frame_index];
            effect->step_counter = 1;
        }

        sprite->height = (int16_t)(sprite->height + g_smokeHeightStep);
        sprite->x = (int16_t)(sprite->x + effect->x_step);
        sprite->y = (int16_t)(sprite->y + effect->y_step);
        effect->elapsed_ms = 0;
        if (Rect_ContainsPoint(g_effectBoundsAddress, &sprite->packed_point) == 0) {
            return EffectPool_Remove(owner, effect);
        }
        Sprite_ForceRelinkCells(sprite, 0);
    }

    uint32_t elapsed = effect->elapsed_ms + g_game->frame_delta_ms;
    int32_t next = effect->next_index;
    effect->elapsed_ms = elapsed;
    return next;
}

struct Point44e020 {
    uint16_t x;
    uint16_t y;
};

/* 0x44e020 */
uint32_t AM_FASTCALL Effect_SpawnSmokeEmitter(void *position, uint32_t owner_id)
{
    struct EffectSlot *rec;
    struct Sprite *sprite;
    const struct Point44e020 *point = (const struct Point44e020 *)position;

    if (Rect_ContainsPoint((void *)&g_effectBounds, position) == 0)
        return 0;

    rec = ((struct EffectPool *)(g_debrisEffectPool))->Append();
    rec->type = 5;
    rec->image_set_byte = 0;
    rec->frame_index = 0;
    rec->elapsed_ms = 0;
    rec->x_step_word = 0;
    rec->y_step_word = 0;
    rec->owner_id = owner_id;
    rec->expiry_threshold = 0x251c;
    rec->step_counter = 1;

    sprite = rec->sprite;
    sprite->flags = 0x80000000u;
    sprite->current_image = ((struct ObjectSpriteImage **)(uintptr_t)g_smokeImages)[0];
    sprite->x = point->x;
    sprite->y = point->y;
    sprite->height = 0;
    sprite->draw_or_sound_word = 0;
    sprite->draw_order = 0;

    return (uint32_t)(uintptr_t)sprite;
}

struct Point44e0a0 {
    int16_t x;
    int16_t y;
};

/* 0x44e0a0 */
int32_t AM_FASTCALL RecordType5_Update(uint32_t slot_index, struct EffectSlot *rec, void *pool)
{
    struct Sprite *sprite;
    (void)slot_index;

    sprite = rec->sprite;
    if (rec->elapsed_ms > rec->expiry_threshold) {
        return EffectPool_Remove((struct EffectPool *)(pool), rec);
    }

    if (rec->step_counter > g_smokeSpawnIntervalMs) {
        struct Point44e0a0 pt;
        int32_t r;

        pt.x = sprite->x;
        pt.y = sprite->y;
        r = (int32_t)lib_rand();
        pt.x = (int16_t)(pt.x + (int16_t)((r % 3) * 4 - 4));
        Effect_SpawnSmoke(&pt, 15);
        rec->step_counter -= g_smokeSpawnIntervalMs;
    }

    rec->elapsed_ms += g_game->frame_delta_ms;
    rec->step_counter += g_game->frame_delta_ms;
    return (int32_t)rec->next_index;
}

struct Point44e130 {
    uint16_t x;
    uint16_t y;
};

/* 0x44e130 */
uint32_t AM_FASTCALL Effect_SpawnFire(void *point, int32_t slot_type)
{
    const struct Point44e130 *coords = (const struct Point44e130 *)point;
    struct EffectSlot *record;
    struct Sprite *sprite;

    if (Rect_ContainsPoint(&g_effectBounds, point) == 0) {
        return 0;
    }

    record = ((struct EffectPool *)((struct EffectPool *)g_debrisEffectPool))->Append();
    record->type = 6;
    record->image_set_byte = (uint8_t)slot_type;
    record->frame_index = 0;
    record->elapsed_ms = 0;
    record->x_step_word = 0;
    record->y_step_word = 0;
    record->owner_id = 0;
    record->expiry_threshold = 0x7d0;
    record->step_counter = 1;

    sprite = record->sprite;
    sprite->flags = 0x80000001u;
    sprite->current_image = (struct ObjectSpriteImage *)((uint32_t *)(uintptr_t)g_fireImageGrid)[
        (uint32_t)slot_type * g_fireGridColumns];
    sprite->x = (int16_t)coords->x;
    sprite->y = (int16_t)coords->y;
    sprite->height = 0;
    sprite->draw_or_sound_word = 0;
    sprite->draw_order = 0;
    return (uint32_t)(uintptr_t)sprite;
}

/* 0x44e1c0 */
int32_t AM_FASTCALL RecordType6_Update(uint32_t slot_index, struct EffectSlot *entry, void *pool)
{
    uint32_t frame_index;
    struct Sprite *sprite;

    (void)slot_index;
    sprite = entry->sprite;

    if (entry->elapsed_ms > entry->expiry_threshold) {
        return EffectPool_Remove((struct EffectPool *)(pool), entry);
    }

    if (entry->step_counter > g_fireFrameIntervalMs) {
        if ((int32_t)entry->elapsed_ms <= (int32_t)(entry->expiry_threshold - 100U)) {
            entry->frame_index++;
            frame_index = (uint32_t)(uint8_t)entry->image_set * g_fireGridColumns;
            if ((int32_t)entry->frame_index >= (int32_t)(g_fireGridColumns - g_fireExitFrameCount)) {
                entry->frame_index = 0;
            }
            frame_index += entry->frame_index;
        } else {
            int32_t remaining = (int32_t)entry->elapsed_ms -
                                (int32_t)entry->expiry_threshold + 100;
            frame_index = (uint32_t)(remaining / (100 / (int32_t)g_fireExitFrameCount));
            if ((int32_t)frame_index >= (int32_t)(g_fireExitFrameCount - 1U)) {
                frame_index = g_fireExitFrameCount - 1U;
            }
            frame_index += (uint32_t)(uint8_t)entry->image_set * g_fireGridColumns +
                           g_fireGridColumns - g_fireExitFrameCount;
        }

        sprite->current_image = (struct ObjectSpriteImage *)(((uint32_t *)(uintptr_t)g_fireImageGrid)[frame_index]);
        Sprite_ForceRelinkCells(sprite, 0U);
        entry->step_counter -= g_fireFrameIntervalMs;
    }

    entry->elapsed_ms += g_game->frame_delta_ms;
    entry->step_counter += g_game->frame_delta_ms;
    return (int32_t)entry->next_index;
}

struct Point44e2c0 {
    uint16_t x;
    uint16_t y;
};

/* 0x44e2c0 */
uint32_t AM_FASTCALL Effect_SpawnFireEmitter(void *origin_point, uint32_t owner_id, int32_t x_step, int32_t y_step)
{
    const struct Point44e2c0 *point = (const struct Point44e2c0 *)origin_point;
    struct EffectSlot *record;
    struct Sprite *sprite;

    if (Rect_ContainsPoint((void *)&g_effectBounds, origin_point) == 0)
        return 0;

    record = ((struct EffectPool *)((struct EffectPool *)g_debrisEffectPool))->Append();
    record->type = 7;
    record->image_set = 0;
    record->frame_index = 0;
    record->elapsed_ms = 0;
    record->x_step = (x_step < 0x20) ? 0x20 : (uint32_t)x_step;
    record->y_step = (y_step < 0x20) ? 0x20 : (uint32_t)y_step;
    record->owner_id = owner_id;
    record->expiry_threshold = 0x2710;
    record->step_counter = 1;

    sprite = record->sprite;
    sprite->flags = 0x80000000u;
    sprite->current_image = *(struct ObjectSpriteImage **)(uintptr_t)g_fireImageGrid;
    sprite->x = point->x;
    sprite->y = point->y;
    sprite->height = 0;
    sprite->draw_or_sound_word = 0;
    sprite->draw_order = 0;

    return Effect_SpawnFire(origin_point, (int32_t)lib_rand() % 3);
}

/* 0x44e370 */
int32_t AM_FASTCALL Effect_UpdateFireEmitter(uint32_t index, struct EffectSlot *effect, struct EffectPool *owner)
{
    (void)index;

    struct Sprite *sprite = effect->sprite;
    if (effect->elapsed_ms > effect->expiry_threshold) {
        return EffectPool_Remove(owner, effect);
    }

    if (effect->step_counter > 500U) {
        POINTS point = {sprite->x, sprite->y};
        int32_t variant = (int32_t)lib_rand() % 3;
        int32_t offset_y = (int32_t)lib_rand() % 16;
        int32_t offset_x = (int32_t)lib_rand() % 16 - 8;
        point.y = (int16_t)(point.y - offset_y);
        point.x = (int16_t)(point.x + variant * offset_x);
        Effect_SpawnFire(&point, variant);

        int32_t army = (int32_t)((effect->owner_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U) - 1;
        if (((struct ObjUntyped *)(army))->Army_IsLocallyControlled() != 0) {
            int32_t x = sprite->x;
            int32_t y = sprite->y;
            RECT bounds = {x - 40, y - 64, x + 40, y + 16};
            struct GridObject *target = (struct GridObject *)(uintptr_t)((struct ObjUntyped *)((uintptr_t)&bounds))->Grid_CollectAllRectOverlaps();

            if (target == NULL) {
                effect->elapsed_ms = effect->expiry_threshold;
            }
            while (target != NULL) {
                struct GridObject *next = target->next_hit;
                Object_DispatchDamageByType(&target->first_hit, 2, 7, &sprite->packed_point, effect->owner_id);
                target = next;
            }
        }
        effect->step_counter -= 300U;
    }

    uint32_t timer = effect->step_counter;
    effect->elapsed_ms += g_game->frame_delta_ms;
    effect->step_counter = timer + g_game->frame_delta_ms;
    return effect->next_index;
}

/* 0x44e4a0 */
uint32_t Image_LoadParachutes(void)
{
    char buf[20];

    if (g_parachuteImagesLoaded == 0) {
        uint32_t count = g_parachuteFrameCount;
        uint32_t *objects = (uint32_t *)(uintptr_t)lib_malloc(count * 4);
        g_parachuteImages = (uint32_t)(uintptr_t)objects;
        for (uint32_t i = 0; i < count; ++i) {
            objects[i] = 0;
        }

        if (g_useImageCache == 0) {
            lib_sprintf(buf + 4, g_miscAssetPathFormat, g_objectArchiveDirectory);
            ((struct ObjUntyped *)((int32_t)(uintptr_t)buf))->DriveManager_ChdirDotThenPath();
        }

        for (uint32_t i = 0; i < count; ++i) {
            Image_LoadBitmapByName(&objects[i], 0x19c, 1, i, (uint32_t)(uintptr_t)g_parachuteFilenamePrefix, 0x100);
        }
        g_parachuteImagesLoaded = 1;
    }
    return 0;
}

/* 0x44e550 */
uint32_t Image_FreeParachutes(void)
{
    if (g_parachuteImages != 0) {
        uint32_t esi = 0;
        if ((int32_t)g_parachuteFrameCount > 0) {
            do {
                ((struct ObjUntyped *)((void *)(uintptr_t)(g_parachuteImages + esi * 4)))->Image_ReleaseSlot();
                ++esi;
            } while (esi < g_parachuteFrameCount);
        }
        lib_free((void *)g_parachuteImages);
        g_parachuteImages = 0;
    }
    g_parachuteImagesLoaded = 0;
    return 0;
}

/* 0x44e5b0 */
uint32_t Army_DrawSlotIcons(void)
{

    int32_t i;

    if (g_game->network_role == 0)
        return 0;

    for (i = 0; i < 4; i++) {
        int32_t state;
        int32_t x, y;
        uint32_t index;

        if (g_armies[i].active == 0)
            continue;
        if (g_netConnection->player_ids[i] == 0 || g_netConnection->player_ids[i] == -1) {
            if (((struct Game *)(g_game))->GetSubstate() == 2)
                continue;
            if (g_game->draw_unoccupied_slot_icons == 0)
                continue;
        }

        state = 0;
        if (g_gameFlagMasksState1[i] & ((struct Game *)(g_game))->GetFlags())
            state = 1;
        else if (g_gameFlagMasks[i] & ((struct Game *)(g_game))->GetFlags())
            state = 2;
        else if (g_gameFlagMasksState4[i] & ((struct Game *)(g_game))->GetFlags())
            state = 4;
        else if (g_netConnection->player_ready[i] == 0 && ((struct Game *)(g_game))->GetSubstate() == 2)
            state = 3;

        if (g_mainFrame->gdi_active != 0) {
            y = g_armySlotPoints[i].y;
            x = g_armySlotPoints[i].x;
            index = ((struct NetConnection *)(g_netConnection))->Net_GetSlotArmy(i);
            Image_BlitToPrimary(g_fragBitmapImages[index * 5 + state], x, y);
        } else {
            y = g_armySlotPoints[i].y;
            x = g_armySlotPoints[i].x;
            index = ((struct NetConnection *)(g_netConnection))->Net_GetSlotArmy(i);
            Image_BlitToBack(g_fragBitmapImages[index * 5 + state], x, y);
        }

        if (state < 2) {
            char text[8];
            int32_t width;
            int32_t j;
            int32_t marks;

            lib_sprintf(text, (const char *)g_armyCountFormat, ((struct ObjUntyped *)(i))->Army_SumKillsOfOtherArmies() % 100);
            width = (int32_t)Font_MeasureText(text, 2, NULL);
            Text_DrawWrappedTextOnSurface(g_mainFrame->gdi_active != 0 ? g_primarySurface : g_backSurface,
                      g_armySlotPoints[i].x - width + 0x33, g_armySlotPoints[i].y + 0x15, text, 2, NULL, 0xfa);

            if (g_game->has_capture_game_entry == 0)
                continue;
            marks = 0;
            for (j = 0; j < 4; j++) {
                if (i != j && g_armies[j].active != 0 && Army_GetSlotPairCount(i, j) != 0) {
                    y = g_armyFlagOffsets[marks].y + g_armySlotPoints[i].y;
                    x = g_armySlotPoints[i].x + g_armyFlagOffsets[marks].x;
                    index = ((struct NetConnection *)(g_netConnection))->Net_GetSlotArmy(j);
                    Image_BlitToBack(g_flagBitmapImages[index], x, y);
                    marks++;
                }
            }
        }
    }
    return i;
}

/* 0x44e890 */
uint32_t Image_LoadEffectAssets(void)
{
    Image_LoadDebrisSequences();
    Image_LoadWreckSequences();
    Image_LoadFlashDirections();
    Image_LoadFlameGrid();
    Image_LoadScars();
    Image_LoadSmoke();
    Image_LoadFireGrid();
    Image_LoadOverlaySet();
    return 0;
}

/* 0x44e8c0 */
uint32_t Image_FreeEffectAssets(void)
{
    if (g_parachuteImagesLoaded != 0) {
        Image_FreeParachutes();
    }
    Image_FreeOverlaySet();
    Image_FreeFireGrid();
    Image_FreeSmoke();
    Image_FreeScars();
    Image_FreeFlameGrid();
    Image_FreeFlashDirections();
    Image_FreeWreckSequences();
    return Image_FreeDebrisSequences();
}

/* 0x44e900 */
void EffectPool::Update(void)
{
    struct EffectPool * pool = this;
    int32_t idx;

    idx = (int32_t)pool->slots[0].next_index;
    while (idx > 0) {
        struct EffectSlot *entry = &pool->slots[idx];
        if (entry->step_counter == 0U || entry->type > 7U) {
            idx = (int32_t)entry->next_index;
        } else {
            switch (entry->type) {
            case 0:
                idx = RecordType0_Update((uint32_t)idx, entry, pool);
                break;
            case 1:
                idx = RecordType1_Update((uint32_t)idx, entry, pool);
                break;
            case 2:
                idx = RecordType2_Update((uint32_t)idx, entry, pool);
                break;
            case 3:
                idx = RecordType3_Update((uint32_t)idx, (struct Sarge *)entry, pool);
                break;
            case 4:
                idx = RecordType4_Update((uint32_t)idx, entry, pool);
                break;
            case 5:
                idx = RecordType5_Update((uint32_t)idx, entry, pool);
                break;
            case 6:
                idx = RecordType6_Update((uint32_t)idx, entry, pool);
                break;
            case 7:
                idx = Effect_UpdateFireEmitter((uint32_t)idx, entry, pool);
                break;
            }
        }
    }
}

/* 0x44e9b0 */
uint32_t EffectPools_Init(void)
{
    SpritePool_Init();
    RemainsPool_Init();
    EffectPool_Init(g_debrisEffectPool, 0xc8, 0x28, 0x20, 0x20, 0x1);
    EffectPool_Init(g_flashEffectPool, 0x64, 0x19, 0x40, 0x40, 0x3);
    return 0;
}

/* 0x44e9f0 */
void EffectPools_Free(void)
{
    MaskedObjects_FreeAll();
    ((struct EffectPool *)(g_flashEffectPool))->Free();
    ((struct EffectPool *)(g_debrisEffectPool))->Free();
    RemainsPool_Free();
    SpritePool_Free();
}

/* 0x44ea20 */
uint32_t EffectPools_Update(void)
{
    ((struct EffectPool *)((int32_t)g_debrisEffectPool))->Update();
    ((struct EffectPool *)((int32_t)g_flashEffectPool))->Update();
    return MaskedObjects_PruneUnmarked();
}

/* 0x44ea40 */
int32_t EffectPool_CountFireEmitters(void)
{
    uint8_t *base;
    uint8_t *rec;
    int32_t idx;
    int32_t count = 0;

    base = (uint8_t *)(uintptr_t)g_debrisEffectSlots;
    idx = *(int16_t *)(base + 0x30);
    while (idx > 0) {
        rec = base + idx * 0x34;
        if (*(uint32_t *)(rec + 0x10) != 0 && *(int32_t *)rec == 7)
            count++;
        idx = *(int16_t *)(rec + 0x30);
    }
    return count;
}
