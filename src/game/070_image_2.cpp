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

#include "hybrid/070_image_2.h"

/* 0x4385b0 */
uint32_t Palette_FormatBmpName(void)
{
    AM_TRACE(0x4385b0);
    lib_sprintf(a_691938, s_4b286c, a_4e2f38);
    return (uint32_t)a_691938;
}

/* 0x4385d0 */
struct MapView * Obj4385d0_AllocBuildEntryList(void)
{
    AM_TRACE(0x4385d0);

    g_691928 = 0;

    struct MapView *obj = (struct MapView *)lib_malloc(sizeof(struct MapView));
    if (obj == NULL) {
        return NULL;
    }

    memset(obj, 0, sizeof(struct MapView));

    for (int32_t i = 0; i < 4; i++) {
        for (int32_t j = 0; j < 8; j++) {
            int32_t entry_count = Army_GetEntryCountByIndex_41b840((uint32_t)i, j);
            obj->entry_count = (int32_t)((uint32_t)obj->entry_count + (uint32_t)entry_count);
        }
        if (((struct ObjUntyped *)(i))->Army_GetObj4490d0() != NULL) {
            obj->entry_count = (int32_t)((uint32_t)obj->entry_count + 1u);
        }
        struct Army *army = Army_Get(i);
        int32_t vehicle_count = (int8_t)army->deploy_count;
        obj->entry_count = (int32_t)((uint32_t)obj->entry_count + (uint32_t)vehicle_count);
    }

    for (int32_t i = 0; i < g_4e30e8_count; i++) {
        uint8_t flags = g_4e30ec_recs[i].field_0x070;
        if ((flags & 0xc) == 0x8) {
            obj->entry_count = (int32_t)((uint32_t)obj->entry_count + 1u);
        }
    }

    g_691928 = 10;
    obj->entry_count = (int32_t)((uint32_t)obj->entry_count + 10u);

    struct ArmyObjectEntry *entries = (struct ArmyObjectEntry *)lib_malloc(
        (uint32_t)obj->entry_count * sizeof(struct ArmyObjectEntry));
    obj->entry_list = entries;
    if (entries == NULL) {
        lib_free(obj);
        return NULL;
    }

    memset(entries, 0, (uint32_t)obj->entry_count * sizeof(struct ArmyObjectEntry));

    int32_t count = 0;
    for (int32_t i = 0; i < 4; i++) {
        struct Army *army = Army_Get(i);
        for (struct ArmyItem *item = army->items_begin; (uintptr_t)item < (uintptr_t)army->items_end; item++) {
            struct ArmyObjectEntry *e = &obj->entry_list[count++];
            e->object = item;
            e->dispatch_kind = 2;
            e->army_selector = (int8_t)(i + 1);
            e->field_0x00c = 0;
            e->field_0x010 = 0;
        }

        for (int32_t k = 0; k < (int8_t)army->deploy_count; k++) {
            struct ArmyObjectEntry *e = &obj->entry_list[count++];
            e->object = army->vehicles[k];
            e->dispatch_kind = 3;
            e->army_selector = (int8_t)(i + 1);
            e->field_0x00c = 0;
            e->field_0x010 = 0;
        }

        if (((struct ObjUntyped *)(i))->Army_GetObj4490d0() != NULL) {
            struct Obj4490d0 *region = ((struct ObjUntyped *)(i))->Army_GetObj4490d0();
            struct ArmyObjectEntry *e = &obj->entry_list[count++];
            e->object = region;
            e->dispatch_kind = 1;
            e->army_selector = (int8_t)(i + 1);
            e->field_0x00c = 0;
            e->field_0x010 = 0;
        }

        for (int32_t k = 0; k < g_4e30e8_count; k++) {
            struct MapObject *rec = &g_4e30ec_recs[k];
            int32_t owner = (int32_t)((rec->object_id >> 26) & 7) - 1;
            if (owner == i && (rec->field_0x070 & 0xc) == 0x8) {
                struct ArmyObjectEntry *e = &obj->entry_list[count++];
                e->object = rec;
                e->dispatch_kind = 4;
                e->army_selector = (int8_t)(i + 1);
                e->field_0x00c = 0;
                e->field_0x010 = 0;
            }
        }
    }

    for (int32_t k = 0; k < g_4e30e8_count; k++) {
        struct MapObject *rec = &g_4e30ec_recs[k];
        int32_t owner = (int32_t)((rec->object_id >> 26) & 7) - 1;
        if (owner == -1 && (rec->field_0x070 & 0xc) == 0x8) {
            struct ArmyObjectEntry *e = &obj->entry_list[count++];
            e->object = rec;
            e->dispatch_kind = 4;
            e->army_selector = 1;
            e->field_0x00c = 0;
            e->field_0x010 = 0;
        }
    }

    if (count < obj->entry_count) {
        obj->entry_count = count;
    }

    UINT (WINAPI * const nearest_palette_index)(HPALETTE, COLORREF) = imp_GetNearestPaletteIndex;
    for (int32_t i = 0; i < 5; i++) {
        uint32_t idx = 0;
        if (i > 0) {
            idx = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_GetArray218Entry(i - 1) + 1u;
        }
        const struct Rec4b4908 *c = &g_4b4908_colors[idx];
        uint8_t green = c->green;
        uint8_t red = c->red;
        uint8_t blue = c->blue;
        COLORREF color = RGB(red, green, blue);
        g_69192c_palette[i] = (uint8_t)nearest_palette_index(g_4e2db0_hpalette, color);
    }

    return obj;
}

/* 0x438960 */
uint32_t MapView::Image_LoadCentered(void)
{
    struct MapView * obj = this;
    AM_TRACE(0x438960);

    if (obj == NULL) {
        return (uint32_t)-1;
    }

    if (obj->image_loaded != 0) {
        return 0;
    }

    ((struct ObjUntyped *)((int32_t)(uintptr_t)s_4b49bc))->DriveManager_ChdirDotThenPath();

    uint32_t bmp_name = Palette_FormatBmpName();
    if (bmp_name == 0) {
        return (uint32_t)-1;
    }

    if (Image_Load(&obj->image, (const char *)(bmp_name), 0x41) == 0) {
        return (uint32_t)-1;
    }

    int32_t size_x = obj->image_width;
    int32_t size_y = obj->image_height;

    obj->scale = (float)size_x / (float)(int32_t)(g_4e2ffc - g_4e2ff4);
    obj->y_scale = (float)size_y / (float)(int32_t)(g_4e3000 - g_4e2ff8);

    obj->center_x = (int16_t)((int32_t)(g_4b48f0 + g_4b48f8) / 2 - size_x / 2);
    obj->center_y = (int16_t)((int32_t)(g_4b48fc + g_4b48f4) / 2 - size_y / 2);

    if ((int32_t)obj->center_x < (int32_t)g_4b48f0) {
        ((struct Image *)(&obj->image))->Image_Release();
        return (uint32_t)-1;
    }

    if ((int32_t)obj->center_y >= (int32_t)g_4b48f4) {
        obj->image_loaded = 1;
        return 0;
    }

    ((struct Image *)(&obj->image))->Image_Release();
    return (uint32_t)-1;
}

/* 0x438a90 */
uint32_t MapView::Obj691960_ReleaseImage_438a90(void)
{
    struct MapView * obj = this;
    AM_TRACE(0x438a90);
    if (obj == NULL) {
        return UINT32_MAX;
    }
    if (obj->image_loaded != 0) {
        ((struct Image *)(&obj->image))->Image_Release();
        obj->image_loaded = 0;
    }
    return 0;
}

/* 0x438ac0 */
uint32_t ObjUntyped::Obj691960_ReleaseImageAndFree(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x438ac0);
    if (arg_1 == 0) {
        return 0xffffffff;
    }
    if (*(uint32_t *)arg_1 != 0) {
        ((struct MapView *)(arg_1))->Obj691960_ReleaseImage_438a90();
    }
    if (((uint32_t *)arg_1)[0x16] != 0) {
        lib_free((void *)((uint32_t *)arg_1)[0x16]);
    }
    ((uint32_t *)arg_1)[0x16] = 0;
    lib_free(arg_1);
    return 0;
}

/* 0x438b00 */
uint32_t ObjUntyped::BackSurface_FillRect_438b00(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x438b00);
    DDBLTFX effects;

    effects.dwSize = sizeof(effects);
    effects.dwFillColor = 0;

    return (uint32_t)IDirectDrawSurface_Blt(
        g_backSurface, (LPRECT)(uintptr_t)arg_1, NULL, NULL, 0x01000400, &effects);
}

/* 0x438b40 */
uint32_t MapView::Obj_PlotTimedRecordsOnLockedBackSurface(void)
{
    struct MapView * collection = this;
    AM_TRACE(0x438b40);
    typedef AM_THISCALL long double (*CoordinateTransform)(struct MapView *, float);
    uint32_t now = imp_GetTickCount();

    if (!collection || collection->image_loaded != 2)
        return UINT32_MAX;
    Obj_Blit_412f70(&collection->image, collection->center_x, collection->center_y);
    if (!DDraw_LockBackSurfaceIfUnlocked())
        return UINT32_MAX;

    g_4e2db8 = 0xff;
    for (int32_t i = 0; i < collection->entry_count; ++i) {
        struct ArmyObjectEntry *entry = &collection->entry_list[i];
        if (!entry->object || !entry->dispatch_kind)
            continue;
        int32_t phase = (int8_t)entry->field_0x010;
        if (entry->field_0x00c < now) {
            int32_t delta = phase ? entry->army_selector * 50 - 50 : 0;
            entry->field_0x00c = ((const uint32_t *)a_4b4900)[phase] + delta + now;
            collection->entry_list[i].field_0x010 = phase == 0;
        }
        if (!phase)
            continue;
        entry = &collection->entry_list[i];
        if (!entry->active_byte)
            continue;
        g_4e2db8 = g_69192c_palette[entry->army_selector];
        entry = &collection->entry_list[i];
        struct Obj439080EntryObject *source = (struct Obj439080EntryObject *)(entry->object);
        int32_t flag = (source->flags_force_active_0x10 & 0x10) ||
            (entry->dispatch_kind == 4 &&
             (((struct MapObject *)source)->field_0x070 & 8));
        Gfx_PlotRecordPixelPattern((struct MapView *)((int32_t)(uintptr_t)collection), i, flag);
    }

    int16_t left = (int16_t)(int64_t)(((struct ObjUntyped *)(collection))->*am_pmf_at((const void *)((uintptr_t)am_fnaddr_of(&MapView::Obj_ShortField5cPlusScaledOffsetFromGlobal4e2ff4_438fc0)), (long double (ObjUntyped::**)(float))0))((float)(int16_t)g_4e2fb4);
    int16_t top = (int16_t)(int64_t)(((struct ObjUntyped *)(collection))->*am_pmf_at((const void *)((uintptr_t)am_fnaddr_of(&MapView::Obj_ShortField5ePlusScaledOffsetFromGlobal4e2ff8_438ff0)), (long double (ObjUntyped::**)(float))0))((float)(int16_t)g_4e2fb6);
    int16_t right = (int16_t)(int64_t)((long double)(int16_t)g_viewportWidth *
        collection->scale + left);
    int16_t bottom = (int16_t)(int64_t)((long double)(int16_t)g_4e2fba *
        collection->y_scale + top);
    g_4e2db8 = 0xff;
    Gfx_DrawBackSurfaceRectOutline_405980(left, top, right, bottom);
    DDraw_UnlockBackSurfaceIfLocked();
    return 0;
}

/* 0x438d30 */
void AM_FASTCALL Gfx_PlotRecordPixelPattern(struct MapView *collection, int32_t index, int32_t flag)
{
    AM_TRACE(0x438d30);
    struct ArmyObjectEntry *entry = &collection->entry_list[index];
    int32_t x = (int16_t)entry->converted_x;
    int32_t y = (int16_t)entry->converted_y;

    if (flag != 0) {
        Gfx_PutPixelCurrentColor(x, y);
        Gfx_PutPixelCurrentColor(x + 1, y);
        Gfx_PutPixelCurrentColor(x + 2, y);
        Gfx_PutPixelCurrentColor(x + 1, y + 1);
        Gfx_PutPixelCurrentColor(x + 2, y + 1);
        Gfx_PutPixelCurrentColor(x, y + 1);
    } else if (g_game != NULL) {
        if (entry->army_selector == 1) {
            Gfx_PutPixelCurrentColor(x, y);
            Gfx_PutPixelCurrentColor(x + 1, y);
        } else {
            Gfx_PutPixelCurrentColor(x, y);
            Gfx_PutPixelCurrentColor(x + 1, y);
            Gfx_PutPixelCurrentColor(x + 1, y + 1);
            Gfx_PutPixelCurrentColor(x, y + 1);
        }
    } else {
        switch (entry->army_selector) {
        case 2:
            Gfx_PutPixelCurrentColor(x, y);
            Gfx_PutPixelCurrentColor(x + 1, y);
            break;
        case 3:
            Gfx_PutPixelCurrentColor(x, y);
            Gfx_PutPixelCurrentColor(x + 1, y);
            Gfx_PutPixelCurrentColor(x + 2, y);
            Gfx_PutPixelCurrentColor(x + 1, y + 1);
            Gfx_PutPixelCurrentColor(x + 2, y + 1);
            Gfx_PutPixelCurrentColor(x, y + 1);
            break;
        case 4:
            Gfx_PutPixelCurrentColor(x, y);
            Gfx_PutPixelCurrentColor(x, y - 1);
            Gfx_PutPixelCurrentColor(x, y + 1);
            break;
        default:
            Gfx_PutPixelCurrentColor(x, y);
            Gfx_PutPixelCurrentColor(x + 1, y);
            Gfx_PutPixelCurrentColor(x + 1, y + 1);
            Gfx_PutPixelCurrentColor(x, y + 1);
            break;
        }
    }

    if (g_505d00 == 0 || ((struct Game *)(g_game))->GameState_GetSubState() != 1 || !g_696ea8 || !g_691958)
        return;

    struct ObjHead *head = (struct ObjHead *)(collection->entry_list[index].object);
    int32_t n = flag != 0 ? 9 : 5;
    int32_t half_off = 1 - (n >> 1);
    int32_t ty = head->y * 360;
    int32_t tx = head->x_coord * 360;
    int32_t top = ((ty + ((ty >> 31) & 0xfff)) >> 12) + 12 + half_off;
    int32_t left = ((tx + ((tx >> 31) & 0xfff)) >> 12) + 170 + half_off;
    int32_t i, j;

    for (i = n - 1; i >= 0; i--)
        for (j = n - 1; j >= 0; j--)
            Gfx_PutPixelCurrentColor(left + i, top + j);

    g_4e2db8 = 0;

    for (j = n; j >= 0; j--) {
        Gfx_PutPixelCurrentColor(left, top + j);
        Gfx_PutPixelCurrentColor(left + n + 1, top + j);
    }
    for (i = n; i >= 0; i--) {
        Gfx_PutPixelCurrentColor(left + i, top);
        Gfx_PutPixelCurrentColor(left + i, top + n + 1);
    }
}

/* 0x438fa0 */
uint32_t MapView::Obj_CallBltToPrimaryWithField5e_438fa0(void)
{
    struct MapView * self_ = this;
    AM_TRACE(0x438fa0);

    Obj413050_BltToPrimary(&self_->image, self_->center_x, self_->center_y);

    return 0;
}

/* 0x438fc0 */
long double MapView::Obj_ShortField5cPlusScaledOffsetFromGlobal4e2ff4_438fc0(float value)
{
    struct MapView * self_ = this;
    AM_TRACE(0x438fc0);
    long double result = ((long double)value - (long double)(int32_t)g_4e2ff4) *
                         (long double)self_->scale +
                         (long double)self_->center_x;
    volatile int32_t short_result = (int32_t)self_->center_x;
    return result + (long double)short_result * 0.0L;
}

/* 0x438ff0 */
long double MapView::Obj_ShortField5ePlusScaledOffsetFromGlobal4e2ff8_438ff0(float value)
{
    struct MapView * self_ = this;
    AM_TRACE(0x438ff0);
    return ((long double)value - (long double)(int32_t)g_4e2ff8) * (long double)self_->y_scale
        + (long double)self_->center_y;
}

/* 0x439020 */
long double MapView::FloatMinusS5cDivF4cPlusG4e2ff4_439020(float arg_2)
{
    struct MapView * arg_1 = this;
  AM_TRACE(0x439020);
  return ((long double)arg_2 - (long double)(int32_t)arg_1->center_x) /
         (long double)arg_1->scale + (long double)(int32_t)g_4e2ff4;
}

/* 0x439050 */
long double MapView::FloatMinusS5eDivF50PlusG4e2ff8_439050(float value)
{
    struct MapView * self_ = this;
    AM_TRACE(0x439050);
    return ((long double)value - (long double)(int32_t)self_->center_y) /
           (long double)self_->y_scale + (long double)(int32_t)g_4e2ff8;
}

typedef AM_THISCALL long double (*CoordinateTransform)(struct MapView *, float);

static uint16_t project_coordinate(struct MapView *collection, int16_t coordinate,
                                   CoordinateTransform transform)
{
    return (uint16_t)(int64_t)(((struct ObjUntyped *)(collection))->*am_pmf_at((const void *)(transform), (long double (ObjUntyped::**)(float))0))((float)coordinate);
}

/* 0x439080 */
uint32_t MapView::Obj691960_UpdateEntryFlags_439080(void)
{
    struct MapView * collection = this;
    AM_TRACE(0x439080);
    if (!collection || collection->image_loaded == 0)
        return UINT32_MAX;

    uint32_t slot;
    slot = g_flipAllahMode == 2 && g_6a5664 == 0;

    for (int32_t i = 0; i < collection->entry_count; ++i) {
        struct ArmyObjectEntry * entry;
        entry = &collection->entry_list[i];
        if (!entry->dispatch_kind || !entry->object)
            continue;

        if (entry->army_selector > 0 && !g_armies[entry->army_selector - 1].active) {
            entry->active_byte = 0;
            continue;
        }

        struct Obj439080EntryObject * source;
        source = (struct Obj439080EntryObject *)(uintptr_t)entry->object;
        struct ObjHead * position;
        position = &source->head;
        struct ArmyItem * item;
        item = (struct ArmyItem *)source;
        if (!((struct ObjUntyped *)((uint32_t)(uintptr_t)&source->head.field_0x004))->Forward_Rect_ContainsPoint16_WithG_4e2ff4_40e690()) {
            if ((source->flags_force_active_0x10 & 0x10) ||
                (collection->entry_list[i].dispatch_kind == 4 &&
                 (((struct MapObject *)source)->field_0x070 & 8))) {
                position = (struct ObjHead *)(uintptr_t)((struct ObjUntyped *)(source))->Obj_FindOwningArmyObj4490d0_44b020();
                entry->active_byte = position != NULL;
            } else {
                entry->active_byte = 0;
            }
        } else {
            switch (collection->entry_list[i].dispatch_kind) {
            case 1: {
                struct Obj4490d0 * object;
                object = (struct Obj4490d0 *)source;
                entry->active_byte = (source->flags_force_active_0x10 & 0x10) ||
                    g_flipAllahMode == 1 || g_6a5664 != 0 ||
                    (object->sighted_time_ms_by_army[slot] != -1 && Obj_WasSightedByArmyIndexRecently_449b10(slot, source));
                break;
            }
            case 2:
                if ((int32_t)item->field_0x070 < 2 || item->field_0x01c == 0)
                    goto	inactive;
                if (source->flags_force_active_0x10 & 0x10)
                    goto	notify;
                if (item->follow_target != 0)
                    goto	inactive;
                goto	check_slot;
            case 3:
                if ((int16_t)item->field_0x01c <= 0 ||
                    (item->unit_count != 1 && item->unit_count != 2) ||
                    (item->field_0x09c->flags_linked_0x2 & 0x40000000))
                    goto	inactive;
                if (source->flags_force_active_0x10 & 0x10)
                    goto	notify;
            check_slot:
                entry->active_byte = g_flipAllahMode == 1 || g_6a5664 != 0 ||
                    (item->field_0x034_by_index[slot] != -1 && Obj_WasSightedByArmyIndexRecently_449b10(slot, source));
                break;
            notify:
                Obj_StoreGameField44AndField4ByIndex_449a90(0, (struct Obj4490d0 *)((int32_t)(uintptr_t)source));
                entry->active_byte = 1;
                break;
            inactive:
                entry->active_byte = 0;
                break;
            case 4: {
                struct MapObject * record;
                record = (struct MapObject *)source;
                uint8_t flags;
                flags = record->field_0x070;
                if (flags & 4)
                    goto	inactive;
                if (flags & 0x20) {
                    position = (struct ObjHead *)(uintptr_t)((struct ObjUntyped *)(source))->Obj_FindOwningArmyObj4490d0_44b020();
                    entry->active_byte = position &&
                        ((source->flags_force_active_0x10 & 0x10) || (record->field_0x070 & 8));
                } else {
                    entry->active_byte = (source->flags_force_active_0x10 & 0x10) ||
                        (flags & 8) || g_flipAllahMode == 1 || g_6a5664 != 0;
                }
                break;
            }
            }
        }

        if (entry->active_byte) {
            entry->converted_x = project_coordinate(collection, position->field_0x004_xy[0],
                                                     (CoordinateTransform)(uintptr_t)am_fnaddr_of(&MapView::Obj_ShortField5cPlusScaledOffsetFromGlobal4e2ff4_438fc0));
            entry->converted_y = project_coordinate(collection, position->field_0x004_xy[1],
                                                     (CoordinateTransform)(uintptr_t)am_fnaddr_of(&MapView::Obj_ShortField5ePlusScaledOffsetFromGlobal4e2ff8_438ff0));
        }
    }

    collection->image_loaded = 2;
    return 1;
}

/* 0x4393f0 */
uint32_t AM_FASTCALL Point_ConvertToShortsInMapBounds_4393f0(struct MapView *param1, void *param2, void *param3)
{
    AM_TRACE(0x4393f0);

    if (param1 == NULL) {
        return (uint32_t)-1;
    }

    if (param1->image_loaded != 2) {
        return (uint32_t)-1;
    }

    int32_t *ebx = (int32_t *)param2;
    int16_t *edi = (int16_t *)param3;

    float val0 = (float)(int32_t)ebx[0];
    edi[0] = (int16_t)(int32_t)((struct MapView *)(param1))->FloatMinusS5cDivF4cPlusG4e2ff4_439020(val0);

    float val1 = (float)(int32_t)ebx[1];
    edi[1] = (int16_t)(int32_t)((struct MapView *)(param1))->FloatMinusS5eDivF50PlusG4e2ff8_439050(val1);

    int16_t di = edi[0];
    int16_t ax = edi[1];

    if (di < 0) {
        return (uint32_t)-1;
    }

    if (ax < 0) {
        return (uint32_t)-1;
    }

    if ((int32_t)di >= ((int32_t)g_4e2f9c << 4)) {
        return (uint32_t)-1;
    }

    if ((int32_t)ax >= ((int32_t)g_4e2fa0 << 4)) {
        return (uint32_t)-1;
    }

    return 0;
}
