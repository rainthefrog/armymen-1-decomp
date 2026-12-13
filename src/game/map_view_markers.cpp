#include <windows.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

/* 0x439470 */
uint32_t ObjUntyped::MapView_ClearArmyMarkers(void)
{
    int32_t arg_1 = (int32_t)this;
    struct MapView *collection = g_mapView;
    if (collection == NULL)
        return 0;

    int32_t count = collection->marker_count;
    for (int32_t i = 0; i < count; ++i) {
        struct MapMarker *entry = &collection->markers[i];
        void *object = entry->object;
        if (entry->object_type != 0 && object != NULL &&
            ((entry->object_type == 4 &&
              ((struct MapObject *)object)->army_index == arg_1) ||
             entry->army_slot - 1 == arg_1)) {
            entry->visible = 0;
            entry->object = NULL;
            collection = g_mapView;
        }
        count = collection->marker_count;
    }
    return (uint32_t)count;
}

/* 0x4394e0 */
uint32_t ObjUntyped::MapView_AddObjectMarker(void)
{
    void * map_object = (void *)this;
    struct ObjectHeader *object = (struct ObjectHeader *)map_object;
    int32_t kind = ((int32_t)object->field_0x000 >> 22) & 0xf;
    if (kind == 6 || kind == 2 || kind == 3)
        return (uint32_t)(kind - 1);
    if ((int32_t)g_markerReserve <= 0)
        return g_markerReserve;

    struct MapView *collection = g_mapView;
    int32_t count = collection->marker_count;
    for (int32_t i = 0; i < count; ++i) {
        struct MapMarker *used = &collection->markers[i];
        if (used->object_type != 0 && used->object == map_object)
            return (uint32_t)count;
    }

    collection->marker_count = count + 1;
    g_markerReserve = g_markerReserve - 1;
    struct MapMarker *entry = &g_mapView->markers[count];
    uint32_t army = (uint32_t)(((int32_t)object->field_0x000 >> 26) & 7) - 1;
    entry->object = map_object;
    entry->object_type = 4;
    army = (army & 0xffffff00u) | (uint8_t)(army + 1);
    entry->blink_deadline = 0;
    entry->army_slot = (int8_t)army;
    return army;
}

/* 0x439570 */
uint32_t Overlay_DrawAndProcessCue(void)
{
    if (g_overlayVisible != 0) {
        Image_BlitToBack((struct Image *)(a_505c70), 0xa0, 0);
        if (g_outcomeTextPending != 0 && g_game->network_role == 0) {
            Record4fe4c0_AddTextAndStartOrStopSound_420e70();
        }
        g_outcomeTextPending = 0;
    }
    return 0;
}
