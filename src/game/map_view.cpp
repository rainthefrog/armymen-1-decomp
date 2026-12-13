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

/* 0x4385b0 */
uint32_t MapView_FormatBitmapPath(void)
{
    lib_sprintf(a_691938, g_bitmapPathFormat, g_stringSlotEnd);
    return (uint32_t)a_691938;
}

/* 0x4385d0 */
struct MapView * MapView_Create(void)
{

    g_markerReserve = 0;

    struct MapView *obj = (struct MapView *)lib_malloc(sizeof(struct MapView));
    if (obj == NULL) {
        return NULL;
    }

    memset(obj, 0, sizeof(struct MapView));

    for (int32_t i = 0; i < 4; i++) {
        for (int32_t j = 0; j < 8; j++) {
            int32_t item_count = Army_CountSlotItems((uint32_t)i, j);
            obj->marker_count = (int32_t)((uint32_t)obj->marker_count + (uint32_t)item_count);
        }
        if (((struct ObjUntyped *)(i))->Army_GetSarge() != NULL) {
            obj->marker_count = (int32_t)((uint32_t)obj->marker_count + 1u);
        }
        struct Army *army = Army_Get(i);
        int32_t vehicle_count = (int8_t)army->vehicle_count;
        obj->marker_count = (int32_t)((uint32_t)obj->marker_count + (uint32_t)vehicle_count);
    }

    for (int32_t i = 0; i < g_mapObjectCount; i++) {
        uint8_t map_flags = g_mapObjects[i].pickup_flags;
        if ((map_flags & 0xc) == 0x8) {
            obj->marker_count = (int32_t)((uint32_t)obj->marker_count + 1u);
        }
    }

    g_markerReserve = 10;
    obj->marker_count = (int32_t)((uint32_t)obj->marker_count + 10u);

    struct MapMarker *entries = (struct MapMarker *)lib_malloc(
        (uint32_t)obj->marker_count * sizeof(struct MapMarker));
    obj->markers = entries;
    if (entries == NULL) {
        lib_free(obj);
        return NULL;
    }

    memset(entries, 0, (uint32_t)obj->marker_count * sizeof(struct MapMarker));

    int32_t marker_index = 0;
    for (int32_t i = 0; i < 4; i++) {
        struct Army *army = Army_Get(i);
        for (struct ArmyItem *item = army->items_begin; (uintptr_t)item < (uintptr_t)army->items_end; item++) {
            struct MapMarker *e = &obj->markers[marker_index++];
            e->object = item;
            e->object_type = 2;
            e->army_slot = (int8_t)(i + 1);
            e->blink_deadline = 0;
            e->blink_phase = 0;
        }

        for (int32_t k = 0; k < (int8_t)army->vehicle_count; k++) {
            struct MapMarker *e = &obj->markers[marker_index++];
            e->object = army->vehicles[k];
            e->object_type = 3;
            e->army_slot = (int8_t)(i + 1);
            e->blink_deadline = 0;
            e->blink_phase = 0;
        }

        if (((struct ObjUntyped *)(i))->Army_GetSarge() != NULL) {
            struct Sarge *region = ((struct ObjUntyped *)(i))->Army_GetSarge();
            struct MapMarker *e = &obj->markers[marker_index++];
            e->object = region;
            e->object_type = 1;
            e->army_slot = (int8_t)(i + 1);
            e->blink_deadline = 0;
            e->blink_phase = 0;
        }

        for (int32_t k = 0; k < g_mapObjectCount; k++) {
            struct MapObject *rec = &g_mapObjects[k];
            int32_t army_index = (int32_t)((rec->object_id >> 26) & 7) - 1;
            if (army_index == i && (rec->pickup_flags & 0xc) == 0x8) {
                struct MapMarker *e = &obj->markers[marker_index++];
                e->object = rec;
                e->object_type = 4;
                e->army_slot = (int8_t)(i + 1);
                e->blink_deadline = 0;
                e->blink_phase = 0;
            }
        }
    }

    for (int32_t k = 0; k < g_mapObjectCount; k++) {
        struct MapObject *rec = &g_mapObjects[k];
        int32_t army_index = (int32_t)((rec->object_id >> 26) & 7) - 1;
        if (army_index == -1 && (rec->pickup_flags & 0xc) == 0x8) {
            struct MapMarker *e = &obj->markers[marker_index++];
            e->object = rec;
            e->object_type = 4;
            e->army_slot = 1;
            e->blink_deadline = 0;
            e->blink_phase = 0;
        }
    }

    if (marker_index < obj->marker_count) {
        obj->marker_count = marker_index;
    }

    UINT (WINAPI * const nearest_palette_index)(HPALETTE, COLORREF) = imp_GetNearestPaletteIndex;
    for (int32_t i = 0; i < 5; i++) {
        uint32_t color_index = 0;
        if (i > 0) {
            color_index = ((struct NetConnection *)(g_netConnection))->Net_GetSlotArmy(i - 1) + 1u;
        }
        const struct MarkerRgb *channels = &g_markerRgbTable[color_index];
        uint8_t green = channels->green;
        uint8_t red = channels->red;
        uint8_t blue = channels->blue;
        COLORREF color = RGB(red, green, blue);
        g_armyPaletteIndices[i] = (uint8_t)nearest_palette_index(g_currentGdiPalette, color);
    }

    return obj;
}

/* 0x438960 */
uint32_t MapView::MapView_LoadImage(void)
{
    struct MapView * view = this;

    if (view == NULL) {
        return (uint32_t)-1;
    }

    if (view->image_state != 0) {
        return 0;
    }

    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b49bc))->DriveManager_ChdirDotThenPath();

    uint32_t bitmap_path = MapView_FormatBitmapPath();
    if (bitmap_path == 0) {
        return (uint32_t)-1;
    }

    if (Image_LoadBitmap(&view->image, (const char *)(bitmap_path), 0x41) == 0) {
        return (uint32_t)-1;
    }

    int32_t width = view->image_width;
    int32_t height = view->image_height;

    view->scale_x = (float)width / (float)(int32_t)(g_viewportRightBound - g_viewportLeftBound);
    view->scale_y = (float)height / (float)(int32_t)(g_viewportBottomBound - g_viewportTopBound);

    view->origin_x = (int16_t)((int32_t)(g_mapViewLeft + g_mapViewRight) / 2 - width / 2);
    view->origin_y = (int16_t)((int32_t)(g_mapViewBottom + g_mapViewTop) / 2 - height / 2);

    if ((int32_t)view->origin_x < (int32_t)g_mapViewLeft) {
        ((struct Image *)(&view->image))->Image_Release();
        return (uint32_t)-1;
    }

    if ((int32_t)view->origin_y >= (int32_t)g_mapViewTop) {
        view->image_state = 1;
        return 0;
    }

    ((struct Image *)(&view->image))->Image_Release();
    return (uint32_t)-1;
}

/* 0x438a90 */
uint32_t MapView::MapView_ReleaseImage(void)
{
    struct MapView * view = this;
    if (view == NULL) {
        return UINT32_MAX;
    }
    if (view->image_state != 0) {
        ((struct Image *)(&view->image))->Image_Release();
        view->image_state = 0;
    }
    return 0;
}

/* 0x438ac0 */
uint32_t ObjUntyped::MapView_Destroy(void)
{
    void * view = (void *)this;
    if (view == 0) {
        return 0xffffffff;
    }
    if (*(uint32_t *)view != 0) {
        ((struct MapView *)(view))->MapView_ReleaseImage();
    }
    if (((uint32_t *)view)[0x16] != 0) {
        lib_free((void *)((uint32_t *)view)[0x16]);
    }
    ((uint32_t *)view)[0x16] = 0;
    lib_free(view);
    return 0;
}

/* 0x438b00 */
uint32_t ObjUntyped::BackSurface_FillBlackRect(void)
{
    uint32_t rect = (uint32_t)this;
    DDBLTFX effects;

    effects.dwSize = sizeof(effects);
    effects.dwFillColor = 0;

    return (uint32_t)IDirectDrawSurface_Blt(
        g_backSurface, (LPRECT)(uintptr_t)rect, NULL, NULL, 0x01000400, &effects);
}

/* 0x438b40 */
uint32_t MapView::MapView_Draw(void)
{
    struct MapView * view = this;
    typedef AM_THISCALL long double (*CoordinateTransform)(struct MapView *, float);
    uint32_t tick = imp_GetTickCount();

    if (!view || view->image_state != 2)
        return UINT32_MAX;
    Image_BlitToBack(&view->image, view->origin_x, view->origin_y);
    if (!Surface_TryLockBack())
        return UINT32_MAX;

    g_backColorIndex = 0xff;
    for (int32_t i = 0; i < view->marker_count; ++i) {
        struct MapMarker *entry = &view->markers[i];
        if (!entry->object || !entry->object_type)
            continue;
        int32_t phase = (int8_t)entry->blink_phase;
        if (entry->blink_deadline < tick) {
            int32_t army_delay = phase ? entry->army_slot * 50 - 50 : 0;
            entry->blink_deadline = ((const uint32_t *)a_4b4900)[phase] + army_delay + tick;
            view->markers[i].blink_phase = phase == 0;
        }
        if (!phase)
            continue;
        entry = &view->markers[i];
        if (!entry->visible)
            continue;
        g_backColorIndex = g_armyPaletteIndices[entry->army_slot];
        entry = &view->markers[i];
        struct MarkerObject *source = (struct MarkerObject *)(entry->object);
        int32_t flag = (source->visibility_flags & 0x10) ||
            (entry->object_type == 4 &&
             (((struct MapObject *)source)->pickup_flags & 8));
        MapView_DrawMarker((struct MapView *)((int32_t)(uintptr_t)view), i, flag);
    }

    int16_t left = (int16_t)(int64_t)(((struct ObjUntyped *)(view))->*am_pmf_at((const void *)((uintptr_t)am_fnaddr_of(&MapView::MapView_ProjectX)), (long double (ObjUntyped::**)(float))0))((float)(int16_t)g_viewportX);
    int16_t top = (int16_t)(int64_t)(((struct ObjUntyped *)(view))->*am_pmf_at((const void *)((uintptr_t)am_fnaddr_of(&MapView::MapView_ProjectY)), (long double (ObjUntyped::**)(float))0))((float)(int16_t)g_viewportY);
    int16_t right = (int16_t)(int64_t)((long double)(int16_t)g_viewportWidth *
        view->scale_x + left);
    int16_t bottom = (int16_t)(int64_t)((long double)(int16_t)g_viewportHeight *
        view->scale_y + top);
    g_backColorIndex = 0xff;
    Surface_DrawBackOutline(left, top, right, bottom);
    Surface_UnlockBackIfLocked();
    return 0;
}

/* 0x438d30 */
void AM_FASTCALL MapView_DrawMarker(struct MapView *view, int32_t marker_index, int32_t large_marker)
{
    struct MapMarker *entry = &view->markers[marker_index];
    int32_t x = (int16_t)entry->screen_x;
    int32_t y = (int16_t)entry->screen_y;

    if (large_marker != 0) {
        Surface_PlotBackIndex(x, y);
        Surface_PlotBackIndex(x + 1, y);
        Surface_PlotBackIndex(x + 2, y);
        Surface_PlotBackIndex(x + 1, y + 1);
        Surface_PlotBackIndex(x + 2, y + 1);
        Surface_PlotBackIndex(x, y + 1);
    } else if (g_game != NULL) {
        if (entry->army_slot == 1) {
            Surface_PlotBackIndex(x, y);
            Surface_PlotBackIndex(x + 1, y);
        } else {
            Surface_PlotBackIndex(x, y);
            Surface_PlotBackIndex(x + 1, y);
            Surface_PlotBackIndex(x + 1, y + 1);
            Surface_PlotBackIndex(x, y + 1);
        }
    } else {
        switch (entry->army_slot) {
        case 2:
            Surface_PlotBackIndex(x, y);
            Surface_PlotBackIndex(x + 1, y);
            break;
        case 3:
            Surface_PlotBackIndex(x, y);
            Surface_PlotBackIndex(x + 1, y);
            Surface_PlotBackIndex(x + 2, y);
            Surface_PlotBackIndex(x + 1, y + 1);
            Surface_PlotBackIndex(x + 2, y + 1);
            Surface_PlotBackIndex(x, y + 1);
            break;
        case 4:
            Surface_PlotBackIndex(x, y);
            Surface_PlotBackIndex(x, y - 1);
            Surface_PlotBackIndex(x, y + 1);
            break;
        default:
            Surface_PlotBackIndex(x, y);
            Surface_PlotBackIndex(x + 1, y);
            Surface_PlotBackIndex(x + 1, y + 1);
            Surface_PlotBackIndex(x, y + 1);
            break;
        }
    }

    if (g_overlayVisible == 0 || ((struct Game *)(g_game))->Game_GetSubstate() != 1 || !g_overlayMarkerGate || !g_overlayMarkersToggle)
        return;

    struct ObjectHeader *head = (struct ObjectHeader *)(view->markers[marker_index].object);
    int32_t marker_size = large_marker != 0 ? 9 : 5;
    int32_t center_offset = 1 - (marker_size >> 1);
    int32_t scaled_y = head->y * 360;
    int32_t scaled_x = head->x * 360;
    int32_t top = ((scaled_y + ((scaled_y >> 31) & 0xfff)) >> 12) + 12 + center_offset;
    int32_t left = ((scaled_x + ((scaled_x >> 31) & 0xfff)) >> 12) + 170 + center_offset;
    int32_t i, j;

    for (i = marker_size - 1; i >= 0; i--)
        for (j = marker_size - 1; j >= 0; j--)
            Surface_PlotBackIndex(left + i, top + j);

    g_backColorIndex = 0;

    for (j = marker_size; j >= 0; j--) {
        Surface_PlotBackIndex(left, top + j);
        Surface_PlotBackIndex(left + marker_size + 1, top + j);
    }
    for (i = marker_size; i >= 0; i--) {
        Surface_PlotBackIndex(left + i, top);
        Surface_PlotBackIndex(left + i, top + marker_size + 1);
    }
}

/* 0x438fa0 */
uint32_t MapView::MapView_BlitToPrimary(void)
{
    struct MapView * view = this;

    Image_BlitToPrimary(&view->image, view->origin_x, view->origin_y);

    return 0;
}

/* 0x438fc0 */
long double MapView::MapView_ProjectX(float map_x)
{
    struct MapView * view = this;
    long double result = ((long double)map_x - (long double)(int32_t)g_viewportLeftBound) *
                         (long double)view->scale_x +
                         (long double)view->origin_x;
    volatile int32_t image_origin_x = (int32_t)view->origin_x;
    return result + (long double)image_origin_x * 0.0L;
}

/* 0x438ff0 */
long double MapView::MapView_ProjectY(float map_y)
{
    struct MapView * view = this;
    return ((long double)map_y - (long double)(int32_t)g_viewportTopBound) * (long double)view->scale_y
        + (long double)view->origin_y;
}

/* 0x439020 */
long double MapView::MapView_UnprojectX(float screen_x)
{
    struct MapView * view = this;
  return ((long double)screen_x - (long double)(int32_t)view->origin_x) /
         (long double)view->scale_x + (long double)(int32_t)g_viewportLeftBound;
}

/* 0x439050 */
long double MapView::MapView_UnprojectY(float screen_y)
{
    struct MapView * view = this;
    return ((long double)screen_y - (long double)(int32_t)view->origin_y) /
           (long double)view->scale_y + (long double)(int32_t)g_viewportTopBound;
}

typedef AM_THISCALL long double (*CoordinateTransform)(struct MapView *, float);

static uint16_t project_coordinate(struct MapView *collection, int16_t coordinate,
                                   CoordinateTransform transform)
{
    return (uint16_t)(int64_t)(((struct ObjUntyped *)(collection))->*am_pmf_at((const void *)(transform), (long double (ObjUntyped::**)(float))0))((float)coordinate);
}

/* 0x439080 */
uint32_t MapView::MapView_UpdateMarkers(void)
{
    struct MapView * view = this;
    if (!view || view->image_state == 0)
        return UINT32_MAX;

    uint32_t sighting_slot;
    sighting_slot = g_allahMode == 2 && g_sightingCountdownMs == 0;

    for (int32_t i = 0; i < view->marker_count; ++i) {
        struct MapMarker * entry;
        entry = &view->markers[i];
        if (!entry->object_type || !entry->object)
            continue;

        if (entry->army_slot > 0 && !g_armies[entry->army_slot - 1].active) {
            entry->visible = 0;
            continue;
        }

        struct MarkerObject * source;
        source = (struct MarkerObject *)(uintptr_t)entry->object;
        struct ObjectHeader * position;
        position = &source->object_head;
        struct ArmyItem * item;
        item = (struct ArmyItem *)source;
        if (!((struct ObjUntyped *)((uint32_t)(uintptr_t)&source->object_head.position))->Grid_ContainsPointInInnerBounds()) {
            if ((source->visibility_flags & 0x10) ||
                (view->markers[i].object_type == 4 &&
                 (((struct MapObject *)source)->pickup_flags & 8))) {
                position = (struct ObjectHeader *)(uintptr_t)((struct ObjUntyped *)(source))->Object_GetAssociatedVehicle();
                entry->visible = position != NULL;
            } else {
                entry->visible = 0;
            }
        } else {
            switch (view->markers[i].object_type) {
            case 1: {
                struct Sarge * object;
                object = (struct Sarge *)source;
                entry->visible = (source->visibility_flags & 0x10) ||
                    g_allahMode == 1 || g_sightingCountdownMs != 0 ||
                    (object->sighting_times[sighting_slot] != -1 && Object_IsVisibleToArmy(sighting_slot, source));
                break;
            }
            case 2:
                if ((int32_t)item->deployment_state < 2 || item->hit_points == 0)
                    goto	inactive;
                if (source->visibility_flags & 0x10)
                    goto	notify;
                if (item->follow_target != 0)
                    goto	inactive;
                goto	check_slot;
            case 3:
                if ((int16_t)item->hit_points <= 0 ||
                    (item->trooper_count != 1 && item->trooper_count != 2) ||
                    (item->sprite->flags & 0x40000000))
                    goto	inactive;
                if (source->visibility_flags & 0x10)
                    goto	notify;
            check_slot:
                entry->visible = g_allahMode == 1 || g_sightingCountdownMs != 0 ||
                    (item->fire_time_by_army[sighting_slot] != -1 && Object_IsVisibleToArmy(sighting_slot, source));
                break;
            notify:
                Object_StoreArmySighting(0, (struct Sarge *)((int32_t)(uintptr_t)source));
                entry->visible = 1;
                break;
            inactive:
                entry->visible = 0;
                break;
            case 4: {
                struct MapObject * record;
                record = (struct MapObject *)source;
                uint8_t map_flags;
                map_flags = record->pickup_flags;
                if (map_flags & 4)
                    goto	inactive;
                if (map_flags & 0x20) {
                    position = (struct ObjectHeader *)(uintptr_t)((struct ObjUntyped *)(source))->Object_GetAssociatedVehicle();
                    entry->visible = position &&
                        ((source->visibility_flags & 0x10) || (record->pickup_flags & 8));
                } else {
                    entry->visible = (source->visibility_flags & 0x10) ||
                        (map_flags & 8) || g_allahMode == 1 || g_sightingCountdownMs != 0;
                }
                break;
            }
            }
        }

        if (entry->visible) {
            entry->screen_x = project_coordinate(view, position->xy[0],
                                                     (CoordinateTransform)(uintptr_t)am_fnaddr_of(&MapView::MapView_ProjectX));
            entry->screen_y = project_coordinate(view, position->xy[1],
                                                     (CoordinateTransform)(uintptr_t)am_fnaddr_of(&MapView::MapView_ProjectY));
        }
    }

    view->image_state = 2;
    return 1;
}

/* 0x4393f0 */
uint32_t AM_FASTCALL MapView_UnprojectPoint(struct MapView *view, void *screen_point, void *map_point)
{

    if (view == NULL) {
        return (uint32_t)-1;
    }

    if (view->image_state != 2) {
        return (uint32_t)-1;
    }

    int32_t *screen_coordinates = (int32_t *)screen_point;
    int16_t *map_coordinates = (int16_t *)map_point;

    float screen_x = (float)(int32_t)screen_coordinates[0];
    map_coordinates[0] = (int16_t)(int32_t)((struct MapView *)(view))->MapView_UnprojectX(screen_x);

    float screen_y = (float)(int32_t)screen_coordinates[1];
    map_coordinates[1] = (int16_t)(int32_t)((struct MapView *)(view))->MapView_UnprojectY(screen_y);

    int16_t map_x = map_coordinates[0];
    int16_t map_y = map_coordinates[1];

    if (map_x < 0) {
        return (uint32_t)-1;
    }

    if (map_y < 0) {
        return (uint32_t)-1;
    }

    if ((int32_t)map_x >= ((int32_t)g_footprintGridStride << 4)) {
        return (uint32_t)-1;
    }

    if ((int32_t)map_y >= ((int32_t)g_cellListStride << 4)) {
        return (uint32_t)-1;
    }

    return 0;
}
