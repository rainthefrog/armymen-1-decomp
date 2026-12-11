#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/095_obj_head.h"

/* 0x449a90 */
uint32_t AM_FASTCALL Obj_StoreGameField44AndField4ByIndex_449a90(int32_t index, struct Obj4490d0 *obj)
{
    AM_TRACE(0x449a90);
    obj->sighted_time_ms_by_army[index] = (int32_t)g_game->time_ms_a;
    obj->sighted_pos_by_army[index] = obj->field_0x004;
    return obj->field_0x004;
}

/* 0x449ab0 */
uint32_t AM_FASTCALL Obj_HasIndexEntry_449ab0(int32_t index, struct Obj4490d0 *obj)
{
    AM_TRACE(0x449ab0);
    int32_t entry = obj->sighted_time_ms_by_army[index];
    if (entry == -1)
        return 0;
    int32_t bits = (int32_t)obj->field_0x000;
    if (((bits >> 26) & 7) - 1 == index)
        return 1;
    switch (((bits >> 22) & 15) - 1) {
    case 1: case 2: case 5:
        return (uint32_t)(g_game->time_ms_a - (uint32_t)entry) < g_4bdf2c;
    default:
        return 1;
    }
}

/* 0x449b10 */
uint32_t AM_FASTCALL Obj_WasSightedByArmyIndexRecently_449b10(uint32_t index, void *object)
{
    AM_TRACE(0x449b10);
    struct Obj4490d0 *obj = (struct Obj4490d0 *)object;
    uint8_t mode = g_flipAllahMode;
    uint32_t slot;

    if (mode == 1 || g_6a5664 != 0)
        return 1;

    slot = ((uint32_t)((int32_t)obj->field_0x000 >> 26) & 7u) - 1u;
    if (slot == index) {
        if (mode == 0)
            return 1;
        if (mode == 2)
            index = index == 0;
    } else if (mode == 2) {
        return 1;
    }

    int32_t timestamp = obj->sighted_time_ms_by_army[index];
    if (timestamp == -1)
        return 0;

    uint32_t type = ((uint32_t)((int32_t)obj->field_0x000 >> 22) & 0xfu) - 1u;
    if (type == 1 || type == 5 || type == 2)
        return (uint32_t)(g_game->time_ms_a - (uint32_t)timestamp) < g_4bdf2c;
    return 1;
}

/* 0x449bd0 */
uint32_t AM_FASTCALL ObjHead_449bd0(void *arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5)
{
    AM_TRACE(0x449bd0);
    uint32_t result = ObjId_Pack(arg_2, arg_3, arg_4, arg_5);
    *(uint32_t *)arg_1 = result;
    return result;
}

/* 0x449bf0 */
uint32_t AM_FASTCALL ObjHead_449bf0(struct ObjHead *self, int16_t *pos)
{
    AM_TRACE(0x449bf0);

    self->x_coord = pos[0];
    self->y = pos[1];

    int32_t cell = (int32_t)(int16_t)(pos[1] >> 4) * (int32_t)(uint32_t)g_4e368c
                 + (int32_t)(int16_t)(pos[0] >> 4);
    self->field_0x00c = cell;

    uint32_t eax = g_6975d4;
    if (eax == 0 || cell == 0) {
        return eax;
    }

    eax = ((struct ObjUntyped *)(cell))->Map_IsCellAtLeast0fOrVehicleBlocked();
    if (eax == 0) {
        return 0;
    }

    int32_t id = (int32_t)self->field_0x000;
    int32_t kind = (id >> 22) & 0xf;
    int32_t kind_m1 = kind - 1;
    if (kind_m1 == 1 || kind_m1 == 4 || kind_m1 == 2) {
        int32_t army = ((id >> 26) & 7) - 1;
        return ((struct ObjUntyped *)(army))->Army_IsOccupied_41ac10();
    }

    return (uint32_t)kind_m1;
}

/* 0x449c80 */
uint32_t ObjHead::ObjHead_449c80(void)
{
    struct ObjHead * arg_1 = this;
    AM_TRACE(0x449c80);
    uint32_t field_0x00c = arg_1->field_0x00c;
    uint32_t field_0x004 = arg_1->field_0x004;
    uint16_t field_0x008 = arg_1->field_0x008;

    arg_1->stored_cell = field_0x00c;
    arg_1->stored_pos = field_0x004;
    arg_1->field_0x014 = field_0x008;

    if (g_6975d4 != 0 && field_0x00c != 0) {
        uint32_t result = ((struct ObjUntyped *)(field_0x00c))->Map_IsCellAtLeast0fOrVehicleBlocked();
        if (result != 0) {
            uint32_t val = arg_1->field_0x00c;
            uint32_t shifted = val >> 0x16;
            uint32_t masked = (shifted & 0xf) - 1;

            if (masked == 1 || masked == 4) {
            } else if (masked == 2) {
            } else {
                return 0;
            }

            uint32_t val2 = arg_1->field_0x00c;
            uint32_t shifted2 = val2 >> 0x1a;
            uint32_t masked2 = (shifted2 & 0x7) - 1;
            ((struct ObjUntyped *)(masked2))->Army_IsOccupied_41ac10();
        }
    }
    return 0;
}

/* 0x449cf0 */
uint32_t ObjUntyped::ObjHead_ClearFields10_12_14_18_449cf0(void)
{
    int32_t arg_1 = (int32_t)this;
    struct Obj4490d0 *obj = (struct Obj4490d0 *)(uintptr_t)arg_1;

    AM_TRACE(0x449cf0);
    obj->field_0x018 = 0;
    obj->field_0x010_low = 0;
    obj->field_0x012 = 0;
    obj->field_0x014 = 0;
    return 0;
}

static uint32_t rect_centre(int32_t x0, int32_t y0, int32_t x1, int32_t y1)
{
    uint16_t x = (uint16_t)((uint16_t)((x1 - x0) >> 1) + (uint16_t)x0);
    uint16_t y = (uint16_t)((uint16_t)((y1 - y0) >> 1) + (uint16_t)y0);
    return (uint32_t)x | ((uint32_t)y << 16);
}

/* 0x449d10 */
int32_t ObjHead::ObjHead_449d10(void)
{
    struct ObjHead * obj = this;
    AM_TRACE(0x449d10);
    struct ObjE4 *s = NULL;
    switch (OBJID_KIND(obj->field_0x000)) {
    case 3:
        s = ((struct ArmyItem *)obj)->field_0x09c;
        break;
    case 5:
        s = ((struct Trooper *)obj)->field_0x26c->sprite;
        break;
    case 6:
        s = ((struct Obj4490d0 *)obj)->field_0x268->sprite;
        break;
    case 7: case 8: case 9: {
        struct MapObject *r = (struct MapObject *)obj;
        return (int32_t)rect_centre(r->x, r->y, r->rect_x1, r->rect_y1);
    }
    case 10: {
        struct Obj46c390 *r = (struct Obj46c390 *)obj;
        return (int32_t)rect_centre(r->field_0x098, r->field_0x09c, r->field_0x0a0, r->field_0x0a4);
    }
    }
    if (s == NULL)
        return (int32_t)obj->field_0x004;
    return (int32_t)rect_centre(s->rect_left, s->field_0x020, s->field_0x024, s->bottom);
}

/* 0x449db0 */
uint32_t ObjHead::Obj_GetHighNibbleX4_From4e355c(void)
{
    struct ObjHead * obj = this;
    uint32_t r = 0;
    AM_TRACE(0x449db0);
    switch (OBJID_KIND((int32_t)obj->field_0x000)) {
    case 3:
        if (((struct ArmyItem *)obj)->field_0x09c != NULL) {
            struct ObjE4 *s = ((struct ArmyItem *)obj)->field_0x09c;
            return (g_4e355c_cells[(int16_t)(s->y >> 4) * g_4e368c + (int16_t)(s->x >> 4)] & 0xf0) >> 2;
        }
        return (g_4e355c_cells[obj->field_0x00c] & 0xf0) >> 2;
    case 5:
        if (((struct Trooper *)obj)->field_0x26c != NULL)
            return (g_4e355c_cells[obj->field_0x00c] & 0xf0) >> 2;
        break;
    case 6:
        if (((struct Obj4490d0 *)obj)->field_0x268 != NULL)
            return (g_4e355c_cells[obj->field_0x00c] & 0xf0) >> 2;
        break;
    case 7: case 8: case 9: case 10:
        r = (g_4e355c_cells[obj->field_0x00c] & 0xf0) >> 2;
    }
    return r;
}

/* 0x449e90 */
uint32_t ObjHead::ObjHead_449e90(void)
{
    struct ObjHead * arg_1 = this;
    int32_t id;
    int32_t kind;
    const struct ActionState *sub;

    AM_TRACE(0x449e90);
    if (arg_1 == NULL) {
        return 0U;
    }
    id = arg_1->field_0x000;
    kind = (id >> 22) & 0xf;
    switch (kind) {
    case 3:
        return (uint32_t)(int32_t)g_4b2c1e_by_type[(id >> 16) & 0x3f];
    case 5:
        sub = ((const struct Trooper *)arg_1)->field_0x26c;
        if (sub == NULL) {
            return 0U;
        }
        {
            int32_t code = ((struct ObjUntyped *)(sub))->Obj4395b0_GetTable4b83b0Entry8_43a140();
            return ((struct ObjUntyped *)(code))->Code_Map0B0C0D();
        }
    case 6:
        sub = ((const struct Obj4490d0 *)arg_1)->field_0x268;
        if (sub == NULL) {
            return 0U;
        }
        {
            int32_t code = ((struct ObjUntyped *)(sub))->Obj4395b0_GetTable4b83b0Entry8_43a140();
            return ((struct ObjUntyped *)(code))->Code_Map0B0C0D();
        }
    case 7:
    case 8:
    case 9:
        return (uint32_t)((const struct MapObject *)arg_1)->field_0x073;
    case 10:
        return (uint32_t)((const struct Obj46c390 *)arg_1)->map_cell_bits;
    default:
        return 0U;
    }
}

/* 0x449f20 */
int32_t ObjHead::Obj_GetKindValuePlusCellNibble_449f20(void)
{
    struct ObjHead * obj = this;
    int32_t r = 0;
    AM_TRACE(0x449f20);
    if (obj == NULL)
        return r;
    switch (OBJID_KIND((int32_t)obj->field_0x000)) {
    case 3: {
        struct ObjE4 *s = ((struct ArmyItem *)obj)->field_0x09c;
        int32_t cell = s == NULL ? obj->field_0x00c
                                 : (int16_t)(s->y >> 4) * g_4e368c + (int16_t)(s->x >> 4);
        return ((g_4e355c_cells[cell] & 0xf0) >> 2) + g_4b2c1e_by_type[((int32_t)obj->field_0x000 >> 16) & 0x3f];
    }
    case 5:
        if (((struct Trooper *)obj)->field_0x26c != NULL) {
            int32_t v = ((struct ObjUntyped *)(((struct Trooper *)obj)->field_0x26c))->Obj4395b0_GetTable4b83b0Entry8_43a140();
            return (int32_t)((struct ObjUntyped *)(v))->Code_Map0B0C0D()
                   + ((g_4e355c_cells[obj->field_0x00c] & 0xf0) >> 2);
        }
        break;
    case 6:
        if (((struct Obj4490d0 *)obj)->field_0x268 != NULL) {
            int32_t v = ((struct ObjUntyped *)(((struct Obj4490d0 *)obj)->field_0x268))->Obj4395b0_GetTable4b83b0Entry8_43a140();
            return (int32_t)((struct ObjUntyped *)(v))->Code_Map0B0C0D()
                   + ((g_4e355c_cells[obj->field_0x00c] & 0xf0) >> 2);
        }
        break;
    case 7: case 8: case 9:
        r = ((g_4e355c_cells[obj->field_0x00c] & 0xf0) >> 2) + ((struct MapObject *)obj)->field_0x073;
        break;
    case 10:
        r = ((g_4e355c_cells[obj->field_0x00c] & 0xf0) >> 2) + ((struct Obj46c390 *)obj)->map_cell_bits;
        break;
    }
    return r;
}

/* 0x44a030 */
uint32_t ArmyItem::FormatUnitString(void)
{
    struct ArmyItem * item = this;
    AM_TRACE(0x44a030);
    char name[100];
    char *out = (char *)a_697568;
    uint32_t packed_id;
    int32_t army;
    int32_t index;

    if (item == NULL) {
        lib_sprintf(out, (const char *)a_4be02c);
        return (uint32_t)(uintptr_t)out;
    }

    army = (int32_t)((item->unit_type >> 26) & 7) - 1;
    if (item->unit_name != NULL)
        lib_sprintf(name, s_4b2840, item->unit_name);
    else
        name[0] = 0;

    packed_id = item->unit_type;
    index = (int32_t)(packed_id & 0xffff) - 1;
    switch ((packed_id >> 22) & 0xf) {
    case 2:
        lib_sprintf(out, s_4bdf68, g_gameTimeSeconds, g_gameTimeMillisPart, index, army, name);
        break;
    case 3:
        switch ((packed_id >> 16) & 0x3f) {
        case 2:
            lib_sprintf(out, s_4be010, g_gameTimeSeconds, g_gameTimeMillisPart, index, army, name);
            break;
        case 3:
            lib_sprintf(out, s_4bdff4, g_gameTimeSeconds, g_gameTimeMillisPart, index, army, name);
            break;
        case 4:
            lib_sprintf(out, s_4bdfd4, g_gameTimeSeconds, g_gameTimeMillisPart, index, army, name);
            break;
        case 5:
            lib_sprintf(out, s_4bdfb8, g_gameTimeSeconds, g_gameTimeMillisPart, index, army, name);
            break;
        default:
            lib_sprintf(out, s_4bdf98, g_gameTimeSeconds, g_gameTimeMillisPart, index, army, name);
            break;
        }
        break;
    case 5: {
        const char *unit_name = item->field_0x094_item->unit_name;
        if (unit_name != NULL)
            lib_sprintf(name, s_4b2840, unit_name);
        else
            name[0] = 0;
        packed_id = item->unit_type;
        index = (int32_t)(packed_id & 0xffff) - 1;
        lib_sprintf(out, s_4bdf40, g_gameTimeSeconds, g_gameTimeMillisPart,
                    (int32_t)((packed_id - 1) & 0xf), index >> 4, army, name);
        break;
    }
    case 6:
        lib_sprintf(out, s_4bdf84, g_gameTimeSeconds, g_gameTimeMillisPart, army, name);
        break;
    default:
        lib_sprintf(out, s_4bdf30, g_gameTimeSeconds, g_gameTimeMillisPart, index, army);
        break;
    }
    return (uint32_t)(uintptr_t)out;
}

/* 0x44a2f0 */
uint32_t ObjUntyped::Obj_Call449a90ForSlots0To3(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x44a2f0);
    Obj_StoreGameField44AndField4ByIndex_449a90(0, (struct Obj4490d0 *)(arg_1));
    Obj_StoreGameField44AndField4ByIndex_449a90(1, (struct Obj4490d0 *)(arg_1));
    Obj_StoreGameField44AndField4ByIndex_449a90(2, (struct Obj4490d0 *)(arg_1));
    Obj_StoreGameField44AndField4ByIndex_449a90(3, (struct Obj4490d0 *)(arg_1));
    return 0;
}

/* 0x44a330 */
uint32_t Obj4490d0::ObjHead_MoveListNodeIfPosChanged(void)
{
    struct Obj4490d0 * self_ = this;
    AM_TRACE(0x44a330);

    uint32_t field_0x2c = (uint32_t)(uintptr_t)self_->released_object;
    if (field_0x2c == 0) {
        return field_0x2c;
    }

    uint32_t field_0x0c = self_->field_0x00c;
    uint32_t field_0x18 = self_->field_0x018;
    if (field_0x0c == field_0x18) {
        return field_0x2c;
    }

    uint32_t field_0x04 = self_->field_0x004;
    uint32_t field_0x10 = self_->field_0x010;

    uint32_t vtable = self_->field_0x000;
    uint32_t arg1 = ((int32_t)vtable >> 22) & 0xf;
    arg1--;

    return ListTable691a00_MoveNode(arg1, (int32_t)(uintptr_t)self_, (struct Obj4490d0 *)(field_0x10), field_0x04);
}

/* 0x44a360 */
void AM_FASTCALL Obj_RecordSightingByArmy(struct Obj4490d0 *source, struct SightedObject *target)
{
    AM_TRACE(0x44a360);
    int32_t army;
    army = (int32_t)OBJID_ARMY_PLUS1(source->field_0x000) - 1;
    if (g_6975d0 != 0 && OBJID_ARMY_PLUS1(target->head.field_0x000) == 1
        && OBJID_KIND(target->head.field_0x000) == 6)
        return;
    if (target->sighting_time_ms[army + 1] == g_game->time_ms_a)
        return;

    uint32_t was_seen;
    was_seen = Obj_HasIndexEntry_449ab0(army, (struct Obj4490d0 *)target);
    uint32_t source_id;
    source_id = source->field_0x000;
    if (OBJID_KIND(source_id) == 6) {
        struct Weapon * entry;
        entry = source->current_weapon;
        if (OBJID_ARMY_PLUS1(source_id) == 1 && (g_controlInputBits & 1) != 0 && entry->kind == 5) {
            int32_t distance;
            distance = Math_ApproxDistanceShortPoints(&source->field_0x004, &target->head.field_0x004);
            int32_t range;
            range = (int32_t)(((struct ObjUntyped *)(source))->Obj_Kind2SlotsMaxOrTable50504eShort_427b50() + 48);
            if (distance < range)
                goto	seen;
        }
        if (Rect16_ContainsPoint16(source->rect, &target->head.field_0x004) == 0)
            return;
    } else if (((source_id >> 16) & 0x3f) == 11) {
        if (source->field_0x06a == 201) {
            if (OBJID_KIND(target->head.field_0x000) == 5) {
                struct Trooper * unit;
                unit = (struct Trooper *)target;
                if (unit->field_0x26c->sprite->flags_linked_0x2 & 0x40000000u)
                    return;
            }
            if (Map_AreCellsWithinLimits4bdf24(source->field_0x00c, target->head.field_0x00c) == 0)
                return;
        } else if (Map_AreCellsWithinLimits4bdf1c(source->field_0x00c, target->head.field_0x00c) == 0) {
            return;
        }
    } else if (ObjHead_44af10((struct ObjHead *)((intptr_t)source), target->head.field_0x00c) == 0) {
        return;
    }

seen:
    Obj_StoreGameField44AndField4ByIndex_449a90(army, (struct Obj4490d0 *)((intptr_t)target));
    if (was_seen == 0 && OBJID_ARMY_PLUS1(source->field_0x000) != OBJID_ARMY_PLUS1(target->head.field_0x000)
        && target->hit_points != 0)
        Event_DispatchOrQueue(5, target->event_id, source->field_0x000, 0, 0);
}

/* 0x44a4e0 */
uint32_t AM_FASTCALL Map_AreCellsWithinLimits4bdf1c(uint32_t cell_a, uint32_t cell_b)
{
    AM_TRACE(0x44a4e0);
    uint32_t width = g_4e368c;
    int32_t dx = (int32_t)(((cell_a % width) << 4) - ((cell_b % width) << 4));
    int32_t dy = (int32_t)(((cell_a / width) << 4) - ((cell_b / width) << 4));

    if (dx > (int32_t)g_4bdf1c || dx < (int32_t)(0u - g_4bdf1c))
        return 0;
    if (dy > (int32_t)g_4bdf20 || dy < (int32_t)(0u - g_4bdf20))
        return 0;
    return 1;
}

/* 0x44a550 */
uint32_t AM_FASTCALL Map_AreCellsWithinLimits4bdf24(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x44a550);
    uint32_t divisor = g_4e368c;
    int32_t dx = (int32_t)((arg_1 % divisor) << 4) - (int32_t)((arg_2 % divisor) << 4);
    int32_t dy = (int32_t)((arg_1 / divisor) << 4) - (int32_t)((arg_2 / divisor) << 4);

    if (dx > (int32_t)g_4bdf24 || dx < -(int32_t)g_4bdf24)
        return 0;
    if (dy > (int32_t)g_4bdf28 || dy < -(int32_t)g_4bdf28)
        return 0;
    return 1;
}

/* 0x44a5c0 */
uint32_t AM_FASTCALL ObjHead_SetPositionAndNotifyCellChange(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x44a5c0);
    uint32_t edi = arg_2;
    uint32_t esi = arg_1;
    uint32_t result1 = ((struct ObjHead *)(esi))->ObjHead_449c80();
    uint32_t result2 = ObjHead_449bf0((struct ObjHead *)(esi), (short *)(edi));
    uint32_t result3 = ((struct Obj4490d0 *)(esi))->ObjHead_MoveListNodeIfPosChanged();
    return result3;
}

#ifdef _MSC_VER
#define CALL_CELL_CB(fn, cell_idx) ((((struct ObjUntyped *)(uintptr_t)(cell_idx))->*(fn))())
#else
#define CALL_CELL_CB(fn, cell_idx) ((fn)(cell_idx))
#endif

/* 0x44a5e0 */
uint32_t AM_FASTCALL Map_FindFirstCellInExpandingSquareRings(uint32_t arg_1, uint32_t cell, int32_t radius, CellCallback44a5e0 cb)
{
    uint32_t x, y, flag, res;
    int32_t r, xl, xr, yt, yb, cxl, cxr, cyt, cyb, i;

    AM_TRACE(0x44a5e0);
    g_69755c = arg_1;
    x = cell % g_4e368c;
    y = cell / g_4e368c;
    g_697548 = 1;
    if (((struct ObjUntyped *)(cell))->Grid_IsIndexInEdgeMargin() != 0) {
        g_697548 = 0;
        flag = 0;
    } else {
        flag = g_697548;
    }
    xr = (int32_t)(x + 1);
    yt = (int32_t)(y - 1);
    for (r = 1; r <= radius; r++, xr++, yt--) {
        xl = (int32_t)(x - y) + yt;
        yb = (int32_t)(y - x) + xr;
        cxl = xl;
        cxr = xr;
        cyt = yt;
        cyb = yb;
        if (flag == 0) {
            if (cxl < 5 || cxl >= (int32_t)g_4e368c - 5) cxl = 0;
            if (cxr < 5 || cxr >= (int32_t)g_4e368c - 5) cxr = 0;
            if (cyt < 5 || cyt >= (int32_t)g_4e2ef0 - 5) cyt = 0;
            if (cyb < 5 || cyb >= (int32_t)g_4e2ef0 - 5) cyb = 0;
        } else {
            if (cxl < 14 || cxl >= (int32_t)g_4e368c - 14) cxl = 0;
            if (cxr < 14 || cxr >= (int32_t)g_4e368c - 14) cxr = 0;
            if (cyt < 14 || cyt >= (int32_t)g_4e2ef0 - 14) cyt = 0;
            if (cyb < 14 || cyb >= (int32_t)g_4e2ef0 - 14) cyb = 0;
        }
        for (i = xl; i <= xr; i++) {
            if (flag != 0) {
                if (i < 14 || i >= (int32_t)g_4e368c - 14) continue;
            } else {
                if (i < 5 || i >= (int32_t)g_4e368c - 5) continue;
            }
            if (cyt != 0) {
                res = CALL_CELL_CB(cb, g_4e368c * (uint32_t)cyt + (uint32_t)i);
                if (res != 0) return res;
                flag = g_697548;
            }
            if (cyb != 0) {
                res = CALL_CELL_CB(cb, g_4e368c * (uint32_t)cyb + (uint32_t)i);
                if (res != 0) return res;
                flag = g_697548;
            }
        }
        for (i = yt + 1; i <= yb - 1; i++) {
            if (flag != 0) {
                if (i < 14 || i >= (int32_t)g_4e2ef0 - 14) continue;
            } else {
                if (i < 5 || i >= (int32_t)g_4e2ef0 - 5) continue;
            }
            if (cxl != 0) {
                res = CALL_CELL_CB(cb, g_4e368c * (uint32_t)i + (uint32_t)cxl);
                if (res != 0) return res;
                flag = g_697548;
            }
            if (cxr != 0) {
                res = CALL_CELL_CB(cb, g_4e368c * (uint32_t)i + (uint32_t)cxr);
                if (res != 0) return res;
                flag = g_697548;
            }
        }
    }
    return 0;
}

#ifdef _MSC_VER
#define CALL_CELL_CB(fn, cell_idx) ((((struct ObjUntyped *)(uintptr_t)(cell_idx))->*(fn))())
#pragma optimize("g", off)
#else
#define CALL_CELL_CB(fn, cell_idx) ((fn)(cell_idx))
#endif

/* 0x44a8c0 */
uint32_t AM_FASTCALL Map_FindFirstCellInRings_Margin14_44a8c0(uint32_t arg_1, uint32_t arg_2, int32_t arg_3, CellCallback44aca0 arg_4)
{
    uint16_t cur_w;
    uint32_t cell_x;
    uint32_t cell_y;
    uint32_t count;
    uint32_t min_y_u;
    uint32_t max_x_u;
    uint32_t dx_minus_dy;
    uint32_t dy_minus_dx;

    AM_TRACE(0x44a8c0);

    cur_w = g_4e368c;
    cell_x = arg_2 % (uint32_t)cur_w;
    g_69755c = arg_1;
    g_697554 = 0U;
    g_697558 = 0U;
    cell_y = arg_2 / (uint32_t)cur_w;

    count = (uint32_t)arg_3;
    if (count == 0U) {
        return 0U;
    }

    max_x_u = cell_x + count;
    min_y_u = cell_y - count;
    dx_minus_dy = cell_x - cell_y;
    dy_minus_dx = cell_y - cell_x;

    do {
        int32_t min_x = (int32_t)(dx_minus_dy + min_y_u);
        int32_t max_x = (int32_t)max_x_u;
        int32_t min_y = (int32_t)min_y_u;
        int32_t max_y = (int32_t)(dy_minus_dx + max_x_u);
        int32_t left_x = min_x;
        int32_t right_x = max_x;
        int32_t top_y = min_y;
        int32_t bot_y = max_y;

        if (min_x < 14 || min_x >= (int32_t)(uint32_t)cur_w - 14) {
            left_x = 0;
        }
        if (max_x < 14 || max_x >= (int32_t)(uint32_t)cur_w - 14) {
            right_x = 0;
        }
        if (min_y < 14 || min_y >= (int32_t)(uint32_t)g_4e2ef0 - 14) {
            top_y = 0;
        }
        if (max_y < 14 || max_y >= (int32_t)(uint32_t)g_4e2ef0 - 14) {
            bot_y = 0;
        }

        if (min_x <= max_x) {
            int32_t x = min_x;
            do {
                if (x >= 14 && x < (int32_t)(uint32_t)cur_w - 14) {
                    if (top_y != 0) {
                        uint32_t res = CALL_CELL_CB(arg_4, (uint32_t)top_y * (uint32_t)cur_w + (uint32_t)x);
                        if (res != 0U) {
                            return res;
                        }
                        cur_w = g_4e368c;
                    }
                    if (bot_y != 0) {
                        uint32_t res = CALL_CELL_CB(arg_4, (uint32_t)cur_w * (uint32_t)bot_y + (uint32_t)x);
                        if (res != 0U) {
                            return res;
                        }
                        cur_w = g_4e368c;
                    }
                }
                x = (int32_t)((uint32_t)x + 1U);
            } while (x <= max_x);
        }

        {
            int32_t y = (int32_t)(min_y_u + 1U);
            int32_t end_y = (int32_t)((uint32_t)max_y - 1U);
            if (y <= end_y) {
                do {
                    if (y >= 14 && y < (int32_t)(uint32_t)g_4e2ef0 - 14) {
                        if (left_x != 0) {
                            uint32_t res = CALL_CELL_CB(arg_4, (uint32_t)cur_w * (uint32_t)y + (uint32_t)left_x);
                            if (res != 0U) {
                                return res;
                            }
                            cur_w = g_4e368c;
                        }
                        if (right_x != 0) {
                            uint32_t res = CALL_CELL_CB(arg_4, (uint32_t)cur_w * (uint32_t)y + (uint32_t)right_x);
                            if (res != 0U) {
                                return res;
                            }
                            cur_w = g_4e368c;
                        }
                    }
                    y = (int32_t)((uint32_t)y + 1U);
                } while (y <= end_y);
            }
        }

        count--;
        max_x_u--;
        min_y_u++;
    } while (count != 0U);

    return 0U;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

/* 0x44aab0 */
uint32_t AM_FASTCALL fn_44aab0(uint32_t arg_1, uint32_t arg_2, int32_t arg_3, AM_THISCALL uint32_t (*arg_4)(uint32_t), int32_t arg_5, int32_t arg_6)
{
    uint32_t width;
    uint32_t height;
    uint32_t cell_x;
    uint32_t cell_y;
    int32_t min_x;
    int32_t max_x;
    int32_t min_y;
    int32_t max_y;
    int32_t left_x;
    int32_t right_x;
    int32_t top_y;
    int32_t bot_y;

    (void)AM_TRACE(0x44aab0);
    width = (uint32_t)g_4e368c;
    g_69755c = arg_1;
    cell_x = arg_2 % width;
    cell_y = arg_2 / width;

    min_x = (int32_t)(cell_x - (uint32_t)arg_3);
    max_x = (int32_t)(cell_x + (uint32_t)arg_3);
    min_y = (int32_t)(cell_y - (uint32_t)arg_3);
    max_y = (int32_t)(cell_y + (uint32_t)arg_3);

    left_x = min_x;
    if (min_x < 14 || min_x >= (int32_t)width - 14) {
        left_x = 0;
    }
    right_x = max_x;
    if (max_x < 14 || max_x >= (int32_t)width - 14) {
        right_x = 0;
    }

    height = (uint32_t)g_4e2ef0;
    top_y = min_y;
    if (min_y < 14 || min_y >= (int32_t)height - 14) {
        top_y = 0;
    }
    bot_y = max_y;
    if (max_y < 14 || max_y >= (int32_t)height - 14) {
        bot_y = 0;
    }

    if (arg_6 < 0 && top_y != 0) {
        if (min_x <= max_x) {
            int32_t x = min_x;
            do {
                if (x >= 14) {
                    uint32_t cur_w = (uint32_t)g_4e368c;
                    if (x < (int32_t)cur_w - 14) {
                        uint32_t res = (((struct ObjUntyped *)((uint32_t)top_y * cur_w + (uint32_t)x))->*am_pmf_at((const void *)(arg_4), (uint32_t (ObjUntyped::**)(void))0))();
                        if (res != 0U) {
                            return res;
                        }
                    }
                }
                x = (int32_t)((uint32_t)x + 1U);
            } while (x <= max_x);
        }
    }

    if (arg_6 > 0 && bot_y != 0) {
        if (min_x <= max_x) {
            int32_t x = min_x;
            do {
                if (x >= 14) {
                    uint32_t cur_w = (uint32_t)g_4e368c;
                    if (x < (int32_t)cur_w - 14) {
                        uint32_t res = (((struct ObjUntyped *)((uint32_t)bot_y * cur_w + (uint32_t)x))->*am_pmf_at((const void *)(arg_4), (uint32_t (ObjUntyped::**)(void))0))();
                        if (res != 0U) {
                            return res;
                        }
                    }
                }
                x = (int32_t)((uint32_t)x + 1U);
            } while (x <= max_x);
        }
    }

    if (arg_5 < 0 && left_x != 0) {
        if (min_y <= max_y) {
            int32_t y = min_y;
            do {
                if (y >= 14) {
                    uint32_t cur_h = (uint32_t)g_4e2ef0;
                    if (y < (int32_t)cur_h - 14) {
                        uint32_t cur_w = (uint32_t)g_4e368c;
                        uint32_t res = (((struct ObjUntyped *)(cur_w * (uint32_t)y + (uint32_t)left_x))->*am_pmf_at((const void *)(arg_4), (uint32_t (ObjUntyped::**)(void))0))();
                        if (res != 0U) {
                            return res;
                        }
                    }
                }
                y = (int32_t)((uint32_t)y + 1U);
            } while (y <= max_y);
        }
    }

    if (arg_5 > 0 && right_x != 0) {
        if (min_y <= max_y) {
            int32_t y = min_y;
            do {
                if (y >= 14) {
                    uint32_t cur_h = (uint32_t)g_4e2ef0;
                    if (y < (int32_t)cur_h - 14) {
                        uint32_t cur_w = (uint32_t)g_4e368c;
                        uint32_t res = (((struct ObjUntyped *)(cur_w * (uint32_t)y + (uint32_t)right_x))->*am_pmf_at((const void *)(arg_4), (uint32_t (ObjUntyped::**)(void))0))();
                        if (res != 0U) {
                            return res;
                        }
                    }
                }
                y = (int32_t)((uint32_t)y + 1U);
            } while (y <= max_y);
        }
    }

    return 0U;
}

/* 0x44aca0 */
uint32_t AM_FASTCALL Map_AddCellsToList_44aca0(void *unit, int32_t start_cell, int32_t ring_count, CellCallback44aca0 callback)
{
  AM_TRACE(0x44aca0);
  int32_t list[1000];
  int32_t *entry;
  int32_t count;
  int32_t index;
  int32_t cell;

  g_69755c = (uint32_t)(uintptr_t)unit;
  g_6975cc = *(uint32_t *)&callback;
  g_697560 = 0;

  ((uint16_t *)(uintptr_t)g_6968ac)[start_cell] = (uint16_t)start_cell;
  list[0] = 2;
  list[1] = start_cell;
  list[2] = 0;
  entry = &list[1];
  index = 1;

  do {
    cell = *entry;
    g_69754c = (uint32_t)cell;
    if (cell == 0) {
      if (ring_count - 1 <= 0)
        break;
      ring_count--;
      count = list[0];
      if (index < count) {
        count++;
        list[0] = count;
        list[count] = 0;
      }
    } else {
      count = list[0];
      if (count >= 0x3d4)
        break;
      if (Map_AddCellToList(cell + 1, list) != 0 ||
          Map_AddCellToList(cell - 1, list) != 0 ||
          Map_AddCellToList(cell + (int32_t)g_4e2fa0, list) != 0 ||
          Map_AddCellToList(cell - (int32_t)g_4e2fa0, list) != 0)
        break;
    }
    count = list[0];
    index++;
    entry++;
  } while (index <= count);

  count = list[0];
  while (count != 0) {
    cell = list[count];
    ((uint16_t *)(uintptr_t)g_6968ac)[cell] = 0;
    count--;
  }
  return g_697560;
}

/* 0x44add0 */
uint32_t AM_FASTCALL Map_AddCellToList(int32_t cell, int32_t *list)
{
    AM_TRACE(0x44add0);
    uint16_t *table;
    int32_t count;

    if (((uint16_t *)(uintptr_t)g_6968ac)[cell] != 0)
        return 0;
    if (((struct ObjUntyped *)((uint32_t)cell))->Grid_IsIndexInEdgeMargin() != 0)
        return 0;
    g_697560 = ((uint32_t (AM_FASTCALL *)(uint32_t))(uintptr_t)g_6975cc)((uint32_t)cell);
    if (((struct ObjUntyped *)(cell))->Map_IsCellAtLeast0fOrVehicleBlocked() == 0) {
        count = list[0] + 1;
        list[0] = count;
        list[count] = cell;
        table = (uint16_t *)(uintptr_t)g_6968ac;
        table[cell] = (uint16_t)g_69754c;
    }
    return g_697560;
}

/* 0x44ae40 */
uint32_t AM_FASTCALL Obj5c_SetStringTruncatedAtCtrl(int32_t ecx, char *edx)
{
  AM_TRACE(0x44ae40);
  struct MapObject *self = (struct MapObject *)(uintptr_t)ecx;
  char *src = edx;
  uint32_t length = 0;
  char *p;

  if (src != NULL && src[0] != '\0') {
    p = src + 1;
    while (*p != '\0') {
      if ((uint8_t)*p == '\n' || (uint8_t)*p == '\r' || (uint8_t)*p == '\t') {
        *p = '\0';
        break;
      }
      ++p;
    }
  }

  p = src;
  while (*p != '\0') {
    ++p;
    ++length;
  }
  ++length;

  if (self->string != NULL)
    lib_free(self->string);
  self->string = (char *)(uintptr_t)lib_malloc(length);
  memcpy(self->string, src, length);
  return length;
}

/* 0x44aed0 */
uint32_t ObjUntyped::Game_FreeString(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x44aed0);
    struct Game * const self_ = (struct Game *)arg_1;
    if (self_->string_5c.data != 0) {
        lib_free((void *)self_->string_5c.data);
    }
    self_->string_5c.data = 0;
    return 0;
}

/* 0x44aef0 */
uint32_t ObjUntyped::CellCallback_GridAtLeast_44aef0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x44aef0);
    uint8_t *grid = (uint8_t *)(uintptr_t)g_cellMaxObjValueBytes;
    int32_t val = (int32_t)grid[arg_1];
    return (uint32_t)(val >= (int32_t)g_697550);
}

/* 0x44af10 */
uint32_t AM_FASTCALL ObjHead_44af10(struct ObjHead *arg_1, uint32_t arg_2)
{
    uint32_t width;
    int32_t dx;
    int32_t dy;
    int32_t lim_x;
    int32_t lim_y;
    uint32_t src_cell;

    AM_TRACE(0x44af10);
    width = (uint32_t)g_4e368c;
    dx = (int32_t)(int16_t)(arg_1->field_0x004 & 0xffffU) - (int32_t)((arg_2 % width) << 4);
    dy = (int32_t)(int16_t)(arg_1->field_0x004 >> 16) - (int32_t)((arg_2 / width) << 4);
    lim_x = (int32_t)g_4bdf1c;
    if (dx > lim_x || dx < -lim_x) {
        return 0U;
    }
    lim_y = (int32_t)g_4bdf20;
    if (dy > lim_y || dy < -lim_y) {
        return 0U;
    }
    src_cell = (uint32_t)arg_1->field_0x00c;
    g_697550 = (uint32_t)((struct ObjHead *)(arg_1))->ObjHead_40bd90();
    return (PairIndexedOffsetList_CallUntilNonzero(src_cell, arg_2, (void *)(uintptr_t)am_fnaddr_of(&ObjUntyped::CellCallback_GridAtLeast_44aef0)) == 0) ? 1U : 0U;
}

typedef AM_THISCALL int32_t (*fn_44af90_callback)(uint32_t);

/* 0x44af90 */
int32_t AM_FASTCALL PairIndexedOffsetList_CallUntilNonzero(uint32_t arg_1, uint32_t arg_2, void *callback_ptr)
{
    fn_44af90_callback callback = (fn_44af90_callback)callback_ptr;

    AM_TRACE(0x44af90);

    uint32_t low = arg_1;
    uint32_t high = arg_2;

    if (low == high) {
        return 0;
    }
    if (low > high) {
        uint32_t tmp = low;
        low = high;
        high = tmp;
    }

    uint32_t width = (uint32_t)g_4e368c;
    uint32_t low_quotient = low / width;
    uint32_t high_quotient = high / width;
    uint32_t high_remainder = high % width;
    uint32_t index = ((high_quotient - low_quotient) * (g_4b432c + 1U)) << 1;
    index -= low % width;
    index += g_4b432c + high_remainder;

    uint32_t offset = ((const uint32_t *)a_691a10)[index];
    const int16_t *entries = (const int16_t *)(uintptr_t)g_lineStepDeltaLists;
    int16_t step = entries[offset];

    if (step != 0) {
        const int16_t *next = entries + offset + 1;
        do {
            low += (uint32_t)step;
            int32_t result = (((struct ObjUntyped *)(low))->*am_pmf_at((const void *)(callback), (int32_t (ObjUntyped::**)(void))0))();
            if (result != 0) {
                return result;
            }
            step = *next++;
        } while (step != 0);
    }

    return 0;
}

/* 0x44b020 */
int32_t ObjUntyped::Obj_FindOwningArmyObj4490d0_44b020(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x44b020);
    struct ObjHead *object = (struct ObjHead *)(arg_1);
    uint32_t kind = OBJID_KIND(object->field_0x000);

    if (kind == 6) {
        return (int32_t)(uintptr_t)((struct Obj4490d0 *)arg_1)->vehicle;
    }
    if (kind == 2) {
        return (int32_t)((struct ArmyItem *)arg_1)->follow_target;
    }

    int32_t army_index = 0;
    do {
        struct Obj4490d0 *army_object = ((struct ObjUntyped *)(army_index))->Army_GetObj4490d0();
        if (army_object && (army_object->field_0x28c == arg_1 ||
                            army_object->field_0x290 == arg_1)) {
            return (int32_t)(uintptr_t)army_object;
        }
        army_index = ((struct ObjUntyped *)(army_index))->Army_FindNextWithFirstDwordSet();
    } while (army_index < 4);

    return 0;
}

/* 0x44b080 */
uint32_t AM_FASTCALL Obj_SetPosNotifyCell_44b080(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x44b080);
    uint32_t edi = arg_2;
    uint32_t esi = arg_1;
    uint32_t result1 = ObjHead_SetPositionAndNotifyCellChange(arg_1, arg_2);
    uint32_t result2 = ((struct ObjUntyped *)(esi))->Obj_UpdateScriptPadsOnCellChange_45b0b0();
    uint32_t result3 = ObjHead_SetPositionAndNotifyCellChange(esi, edi);
    return result3;
}

/* 0x44b0a0 */
int32_t ObjHead::ObjHead_44b0a0(void)
{
    struct ObjHead * arg_1 = this;
    int32_t v;
    AM_TRACE(0x44b0a0);
    switch ((int32_t)OBJID_KIND(arg_1->field_0x000) - 1) {
    case 1:
        memcpy(&v, ((struct ArmyItem *)arg_1)->position_bytes, sizeof v);
        return v;
    case 2:
        return (int32_t)((struct Vehicle *)arg_1)->stored_pos;
    case 5:
        return ((struct Obj4490d0 *)arg_1)->field_0x300;
    default:
        return (int32_t)arg_1->stored_pos;
    }
}
