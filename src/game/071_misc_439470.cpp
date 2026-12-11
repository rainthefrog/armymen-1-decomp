#include <windows.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

#include "hybrid/071_misc_439470.h"

/* 0x439470 */
uint32_t ObjUntyped::Obj691960_ClearEntriesForArmy(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x439470);
    struct MapView *collection = g_obj_691960;
    if (collection == NULL)
        return 0;

    int32_t count = collection->entry_count;
    for (int32_t i = 0; i < count; ++i) {
        struct ArmyObjectEntry *entry = &collection->entry_list[i];
        void *object = entry->object;
        if (entry->dispatch_kind != 0 && object != NULL &&
            ((entry->dispatch_kind == 4 &&
              ((struct MapObject *)object)->field_0x074 == arg_1) ||
             entry->army_selector - 1 == arg_1)) {
            entry->active_byte = 0;
            entry->object = NULL;
            collection = g_obj_691960;
        }
        count = collection->entry_count;
    }
    return (uint32_t)count;
}

/* 0x4394e0 */
uint32_t ObjUntyped::Obj691960_AddEntryIfAbsent(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x4394e0);
    struct ObjHead *object = (struct ObjHead *)arg_1;
    int32_t kind = ((int32_t)object->field_0x000 >> 22) & 0xf;
    if (kind == 6 || kind == 2 || kind == 3)
        return (uint32_t)(kind - 1);
    if ((int32_t)g_691928 <= 0)
        return g_691928;

    struct MapView *collection = g_obj_691960;
    int32_t count = collection->entry_count;
    for (int32_t i = 0; i < count; ++i) {
        struct ArmyObjectEntry *used = &collection->entry_list[i];
        if (used->dispatch_kind != 0 && used->object == arg_1)
            return (uint32_t)count;
    }

    collection->entry_count = count + 1;
    g_691928 = g_691928 - 1;
    struct ArmyObjectEntry *entry = &g_obj_691960->entry_list[count];
    uint32_t army = (uint32_t)(((int32_t)object->field_0x000 >> 26) & 7) - 1;
    entry->object = arg_1;
    entry->dispatch_kind = 4;
    army = (army & 0xffffff00u) | (uint8_t)(army + 1);
    entry->field_0x00c = 0;
    entry->army_selector = (int8_t)army;
    return army;
}

/* 0x439570 */
uint32_t BlitAndTextSound_439570(void)
{
    AM_TRACE(0x439570);
    if (g_505d00 != 0) {
        Obj_Blit_412f70((struct Image *)(a_505c70), 0xa0, 0);
        if (g_505d04 != 0 && g_game->net_role == 0) {
            Rec4fe4c0_AddTextAndStartOrStopSound_420e70();
        }
        g_505d04 = 0;
    }
    return 0;
}
