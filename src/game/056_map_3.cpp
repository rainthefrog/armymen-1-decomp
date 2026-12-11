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

#include "hybrid/056_map_3.h"

/* 0x429550 */
uint32_t thunk_DebugBreak(void)
{
    AM_TRACE(0x429550);
    imp_DebugBreak();
    return 0;
}

/* 0x429560 */
uint32_t Reset_429560(void)
{
    AM_TRACE(0x429560);
    g_507f64 = 0;
    g_507f30 = 0;
    g_507f28 = 0;
    g_507f2c = 0;
    g_507f34 = 0;
    g_game->has_capture_game_entry = 0;
    g_game->draw_unoccupied_slot_icons = 0;
    g_aiGuru = 0;
    g_507f3c = 0;
    g_507f00 = g_4e3aa4;
    g_507f4c = 0;
    g_507f40 = 0;
    g_507f44 = 0;
    g_507f48 = 0;
    return 0;
}

/* 0x4295c0 */
uint32_t ReturnConst_0_4295c0(void)
{
    AM_TRACE(0x4295c0);
    return 0;
}

/* 0x4295d0 */
uint32_t GameState_IfSubState1Every0x4a_4295d0(void)
{
    AM_TRACE(0x4295d0);

    int32_t sub_state = ((struct Game *)(g_game))->GameState_GetSubState();
    if (sub_state != 1) {
        return 0;
    }

    uint32_t time_a = g_game->time_ms_a;
    if ((int32_t)(time_a - g_507f18) < 0x4b) {
        return 0;
    }

    g_507f18 = time_a;

    uint32_t var1 = ReturnConst_0_4295c0();

    Army_ResetField0x0ec_429640(0, var1);
    Army_ResetField0x0ec_429640(1, 1);
    Army_ResetField0x0ec_429640(2, 1);
    Army_ResetField0x0ec_429640(3, 1);

    return 0;
}

/* 0x429640 */
uint32_t AM_FASTCALL Army_ResetField0x0ec_429640(uint32_t army_index, int32_t force_update)
{
    AM_TRACE(0x429640);
    struct Army *army = Army_Get((int32_t)army_index);

    for (int32_t i = 0; i < (int8_t)army->deploy_count; ++i) {
        struct Vehicle *vehicle = army->vehicles[i];

        if ((vehicle->field_0x068 != 1 && vehicle->field_0x068 != 2) ||
            vehicle->field_0x01c == 0)
            continue;

        if (vehicle->field_0x0ec != 0 && vehicle->field_0x0e4 == 0 &&
            vehicle->requested_speed == 0) {
            vehicle->field_0x0ec = 0;
            vehicle->collision_mode = 0;
        }

        if (force_update != 0 || vehicle->field_0x0e4 != 0 || vehicle->collision_mode != 0)
            ((struct ObjUntyped *)((int32_t)(uintptr_t)vehicle))->Obj_AllocField0xe0IfNeededAndCall4300c0_4296f0();
    }

    struct Obj4490d0 *object = ((struct ObjUntyped *)((int32_t)army_index))->Army_GetObj4490d0();
    if (object != NULL && object->field_0x26c != 0)
        return ((struct ObjUntyped *)((int32_t)(uintptr_t)object))->Forward_Obj4490d0_UpdateTargetAngle_IfWordField0x1cNonzero_429740();

    return (uint32_t)(uintptr_t)object;
}

/* 0x4296f0 */
uint32_t ObjUntyped::Obj_AllocField0xe0IfNeededAndCall4300c0_4296f0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4296f0);
    struct Vehicle *self = (struct Vehicle *)(uintptr_t)arg_1;

    if (self->field_0x01c == 0) {
        return 0;
    }
    if ((self->field_0x0e4 != 0 || self->collision_mode != 0) &&
        self->vehicle_router == NULL) {
        ((struct ObjUntyped *)(self))->Obj_AllocField0xe0Rec1e4AndInit_430040();
    }
    if (self->vehicle_router != NULL) {
        return ((struct Vehicle *)(self))->Obj416430_AimTrace_4300c0();
    }
    return 0;
}

/* 0x429740 */
uint32_t ObjUntyped::Forward_Obj4490d0_UpdateTargetAngle_IfWordField0x1cNonzero_429740(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x429740);
    struct Obj4490d0 *self = (struct Obj4490d0 *)(uintptr_t)(uint32_t)arg_1;
    if (self->field_0x01c == 0)
        return (uint32_t)arg_1;
    return ((struct Obj4490d0 *)(self))->Obj4490d0_UpdateTargetAngle_430b80();
}

/* 0x429750 */
uint32_t ObjUntyped::Map_ZeroIfAny3x3BlockPasses_429750(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x429750);
    uint32_t esi = arg_1;
    uint32_t eax;

    eax = ((struct ObjUntyped *)(arg_1))->Map_AnyCellIn3x3BlockPasses();
    if (eax == 0) {
        eax = ((struct ObjUntyped *)(arg_1))->Grid_CellIndexToCenterXY();
        eax = ((struct ObjUntyped *)(arg_1))->Grid_ChainHitsAtPoint_42fce0();
        eax = ~-(eax != 0);
        eax = eax & esi;
        return eax;
    }
    return 0;
}

/* 0x429790 */
uint32_t ObjUntyped::Map_AnyCellIn3x3BlockPasses(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x429790);
    uint32_t esi = arg_1;
    uint32_t eax;

    eax = ((struct ObjUntyped *)(esi))->Map_IsCellAtLeast0fOrVehicleBlocked();
    if (eax == 0) {
        eax = ((struct ObjUntyped *)(esi - 1))->Map_IsCellAtLeast0fOrVehicleBlocked();
        if (eax == 0) {
            eax = ((struct ObjUntyped *)(esi + 1))->Map_IsCellAtLeast0fOrVehicleBlocked();
            if (eax == 0) {
                eax = ((struct ObjUntyped *)(esi - g_4e368c))->Map_IsCellAtLeast0fOrVehicleBlocked();
                if (eax == 0) {
                    eax = ((struct ObjUntyped *)(esi + g_4e368c))->Map_IsCellAtLeast0fOrVehicleBlocked();
                    if (eax == 0) {
                        eax = ((struct ObjUntyped *)(esi - g_4e368c - 1))->Map_IsCellAtLeast0fOrVehicleBlocked();
                        if (eax == 0) {
                            eax = ((struct ObjUntyped *)(esi + g_4e368c + 1))->Map_IsCellAtLeast0fOrVehicleBlocked();
                            if (eax != 0) {
                                eax = -eax;
                                eax = eax ^ 0xffffffff;
                                eax = eax + 1;
                            }
                        } else {
                            eax = 1;
                        }
                    } else {
                        eax = 1;
                    }
                } else {
                    eax = 1;
                }
            } else {
                eax = 1;
            }
        } else {
            eax = 1;
        }
    } else {
        eax = 1;
    }

    return eax;
}

#define REC_PTR(g) (*(struct MapObject **)&(g))

#ifdef _MSC_VER
#pragma optimize("g", off)
#endif
/* 0x429880 */
void PlayState_RunNessieTempleScriptedEventsPerFrame_429880(void)
{
    AM_TRACE(0x429880);
    struct Obj4490d0 *obj;
    struct HDC__ *hdc;
    uint32_t frame, next_tick;
    union {
        uint32_t packed;
        POINTS coords;
        int16_t xy[2];
        struct Point16 words;
    } from, to;
    int32_t i, dist, elapsed;

    if (((struct Game *)(g_game))->GameState_GetSubState() != 1)
        return;

    frame = g_507f64;
    g_507f64 = frame + 1;
    if (frame == 0) {
        g_507f14 = 0;
        g_507f10 = 0;
        g_507f0c = 0;
        g_507f08 = 0;
        g_507f34 = 0;
        g_game->has_capture_game_entry = 0;
        g_aiGuru = 0;
        g_507f28 = 0;
        g_507f20 = 0;
        g_507f24 = 0;
        g_507f2c = 0;
        g_507f30 = 0;
        g_507f3c = 0;
        g_507f00 = g_4e3aa4;
        g_507f4c = 0;
        g_507f40 = 0;
        g_507f44 = 0;
        g_507f48 = 0;
        return;
    }

    if (frame + 1 == 30) {
        if (g_game->boot_camp_active != 0) {
            for (i = 0; i < g_4e30e8_count; i++) {
                struct MapObject *rec = &g_4e30ec_recs[i];
                if (rec->field_0x06a == 0x18b && rec->field_0x068 == 0x17) {
                    REC_PTR(g_507f20) = rec;
                    rec->embedded_sprite |= 0x40000000u;
                }
            }
        }
        {
            int32_t n = g_4e30e8_count;
            struct MapObject *rec = g_4e30ec_recs;
            for (; n > 0; n--, rec++) {
                const char *name = rec->string;
                const char *expected = s_4b436c;
                if (name == NULL)
                    continue;
                while (*name == *expected && *name != '\0') {
                    name++;
                    expected++;
                }
                if (*name == *expected) {
                    REC_PTR(g_507f3c) = rec;
                    g_507f00 = rec->packed_coordinates;
                }
            }
        }
        if (REC_PTR(g_507f3c) != NULL) {
            REC_PTR(g_507f3c)->embedded_sprite |= 0x40000000u;
            for (i = 0; i < g_4e30e8_count; i++) {
                char *name = g_4e30ec_recs[i].string;
                if (name != NULL && name[0] == 'x' && name[1] == 'Z')
                    g_4e30ec_recs[i].embedded_sprite |= 0x40000000u;
            }
        }
        if (((struct ObjUntyped *)(s_4b4364))->Table69a540_ContainsString() != 0) {
            int32_t n = g_4e30e8_count;
            if (n > 0) {
                struct MapObject *rec = g_4e30ec_recs;
                for (; n != 0; n--, rec++) {
                    if (rec->field_0x06a == 0x18c && rec->field_0x068 == 0x17)
                        REC_PTR(g_507f24) = rec;
                }
            }
        }
        g_game->has_capture_game_entry = ((struct ObjUntyped *)(s_4b4354))->Table69a540_ContainsString();
        if (g_game->net_role == 1 && g_game->has_capture_game_entry != 0) {
            int32_t n = g_4e30e8_count;
            if (n > 0) {
                struct MapObject *rec = g_4e30ec_recs;
                for (; n != 0; n--, rec++) {
                    if (rec->field_0x068 == 25 && rec->weapon != NULL) {
                        if (rec->weapon->kind == 16)
                            REC_PTR(g_507f08) = rec;
                        if (rec->weapon->kind == 17)
                            REC_PTR(g_507f0c) = rec;
                        if (rec->weapon->kind == 18)
                            REC_PTR(g_507f10) = rec;
                        if (rec->weapon->kind == 19)
                            REC_PTR(g_507f14) = rec;
                    }
                }
            }
        }
        if (((struct ObjUntyped *)(s_4b4348))->Table69a540_ContainsString() != 0) {
            int32_t n = g_4e30e8_count;
            if (n > 0) {
                struct MapObject *rec = g_4e30ec_recs;
                for (; n != 0; n--, rec++) {
                    if (rec->field_0x06a == 0x18c && rec->field_0x068 == 0x17)
                        REC_PTR(g_aiGuru) = rec;
                }
            }
        }
    }

    obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();

    if (REC_PTR(g_507f20) != NULL && (REC_PTR(g_507f20)->embedded_sprite & 0x40000000u) != 0
        && Map_ApproxDistanceCells(obj->field_0x00c, REC_PTR(g_507f20)->cell) < 20) {
        REC_PTR(g_507f20)->embedded_sprite &= ~0x40000000u;
        ObjE4_ForceRelinkGridCells_42d4e0(&REC_PTR(g_507f20)->embedded_sprite, 1);
    }

    if (REC_PTR(g_507f24) != NULL) {
        dist = Map_ApproxDistanceCells(obj->field_0x00c, REC_PTR(g_507f24)->cell);
        if (obj->xy[1] > 0xe74
            && (int16_t)obj->field_0x01c <= (int16_t)((int16_t)obj->field_0x01e >> 1)
            && dist < 15) {
            int32_t now = (int32_t)g_game->time_ms_a;
            if (now > (int32_t)g_507f2c) {
                g_507f2c = (uint32_t)now + 30000u;
                if ((int32_t)lib_rand() % 4 == 2 || g_flipAllahMode == 2) {
                    int32_t ev = (int32_t)((struct ObjUntyped *)((void *)s_4b433c))->ValidateEventName();
                    if (ev > 0)
                        Event_DispatchOrQueue(8, ev, 0, 0, 1);
                    obj->field_0x01c = (uint16_t)(obj->field_0x01e + 40);
                    g_507f2c = 0x7fffffff;
                }
            }
        }
    }

    if (REC_PTR(g_aiGuru) != NULL
        && Map_ApproxDistanceCells(obj->field_0x00c, REC_PTR(g_aiGuru)->cell) < 15) {
        uint32_t now = g_game->time_ms_a;
        if (now > g_507f28) {
            g_507f28 = now + 6000;
            if ((int32_t)lib_rand() % 50 == 10 || g_flipAllahMode == 2) {
                int32_t ev = (int32_t)((struct ObjUntyped *)((void *)s_4b4330))->ValidateEventName();
                if (ev > 0)
                    Event_DispatchOrQueue(8, ev, 0, 0, 1);
                g_507f28 = 0x7fffffff;
            }
        }
    }

    if (REC_PTR(g_507f3c) != NULL && g_507f4c == 0
        && (REC_PTR(g_507f3c)->embedded_sprite & 0x40000000u) != 0
        && Map_ApproxDistanceCells(obj->field_0x00c, REC_PTR(g_507f3c)->cell) < 10)
        g_507f4c = 1;

    if (g_507f4c != 0 && Map_ApproxDistanceCells(obj->field_0x00c, REC_PTR(g_507f3c)->cell) > 40) {
        g_507f4c = 0;
        REC_PTR(g_507f3c)->embedded_sprite &= ~0x40000000u;
        ObjE4_ForceRelinkGridCells_42d4e0(&REC_PTR(g_507f3c)->embedded_sprite, 1);
        for (i = 0; i < g_4e30e8_count; i++) {
            char *name = g_4e30ec_recs[i].string;
            if (name != NULL && name[0] == 'x' && name[1] == 'Z') {
                g_4e30ec_recs[i].embedded_sprite &= ~0x40000000u;
                ObjE4_ForceRelinkGridCells_42d4e0(&g_4e30ec_recs[i].embedded_sprite, 1);
            }
        }
    }

    next_tick = g_507f40;
    if (next_tick != 0 && g_game->last_tick_ms > next_tick && obj != NULL
        && (int16_t)obj->field_0x01c > 1) {
        obj->field_0x01c--;
        g_507f40 += 1000;
        Obj_PlaySoundWithZeroArg_434b90(obj->field_0x004_low, obj->point_y,
                  0x87, 0, 0x45, 0, 0, 1, obj->field_0x000, 0xffffffffu);
        next_tick = g_507f40;
    }

    if (g_507f44 != 0 && g_507f48 < g_game->last_tick_ms) {
        int16_t *pos = obj->xy;
        uint16_t *x = (uint16_t *)a_507f00;
        g_507f48 += 33;
        if ((int16_t)*x < pos[0])
            *x += (uint16_t)((int32_t)lib_rand() % 7);
        if ((int16_t)*x > pos[0])
            *x -= (uint16_t)((int32_t)lib_rand() % 7);
        if ((int16_t)g_507f02 < pos[1])
            g_507f02 += (uint16_t)((int32_t)lib_rand() % 7);
        if ((int16_t)g_507f02 > pos[1])
            g_507f02 -= (uint16_t)((int32_t)lib_rand() % 7);
        if ((int32_t)lib_rand() % 8 == 0)
            Obj_PlaySoundWithZeroArg_434b90(g_507f00 + 2, (uint16_t)(g_507f02 - 2),
                      0x87, 0, 0x45, 0, 0, 1, obj->field_0x000, 0xffffffffu);
        Obj_PlaySoundWithZeroArg_434b90(g_507f00, g_507f02,
                  0x86, 0, 0x45, 0, 0, 1, obj->field_0x000, 0xffffffffu);
        if (Math_ApproxDistanceShortPoints(pos, a_507f00) < 5) {
            g_507f44 = 0;
            g_507f40 = g_game->last_tick_ms + 1000;
        }
        next_tick = g_507f40;
    }

    if (g_507f44 == 0 && next_tick == 0 && REC_PTR(g_507f3c) != NULL
        && REC_PTR(g_507f3c)->field_0x01c == 0) {
        g_507f44 = 2;
        g_507f48 = g_game->last_tick_ms + 800;
        Obj_PlaySoundWithZeroArg_434b90(g_507f00 + 2, (uint16_t)(g_507f02 - 2),
                  0x89, 0, 0x45, 0, 0, 1, obj->field_0x000, 0xffffffffu);
    }

    if (g_game->has_capture_game_entry != 0) {
        uint32_t now = g_game->time_ms_a;
        if (now - g_507f34 > 5000) {
            g_507f34 = now;
            ((struct ObjUntyped *)((int32_t)g_507f08))->Rec4e30ec_FindPosition_42a1c0();
            ((struct ObjUntyped *)((int32_t)g_507f0c))->Rec4e30ec_FindPosition_42a1c0();
            ((struct ObjUntyped *)((int32_t)g_507f10))->Rec4e30ec_FindPosition_42a1c0();
        }
    }

    {
        int32_t now = (int32_t)g_game->time_ms_a;
        elapsed = (int32_t)((uint32_t)now - g_507f30);
        if (g_flipAllahMode != 2)
            elapsed /= 60;
        if (elapsed > 1000 && g_game->net_role == 0) {
            g_507f30 = (uint32_t)now;
            if ((int32_t)lib_rand() % 90 == 20) {
                g_6101b0 = 10;
                g_6101ac = 1;
                Obj4490d0_FindCellInRings_431c00(obj, obj->field_0x000);
                if (g_6101ac == 1) {
                    g_6101ac = 0;
                    g_6101b0 = 0;
                } else {
                    g_507f30 = 0x0fffffff;
                    Obj696eac_AddWrappedText((char *)(uintptr_t)g_4bd618, 0);
                }
            }
        }
    }

    hdc = Surface4e2e4c_GetDCReturnSelfOrNull_406620();
    if (hdc == NULL)
        return;
    if (g_507f5c != 0) {
        ((struct Obj4490d0 *)((struct Obj4490d0 *)(uintptr_t)g_507f50))->Map_FindCell_41d350();
        g_507f5c = 0;
    }
    if (g_507f58 != 0) {
        ((struct ArmyItem *)((struct ArmyItem *)(uintptr_t)g_507f50))->Obj_SetSlotMaxGlobalsAndFindCells_41d3a0();
        g_507f58 = 0;
    }
    Map60c2e4_SetIfBuffersAllocated();
    if (g_507f1c != 0) {
        struct Obj4490d0 *o = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
        from.packed = o->field_0x004;
        to.packed = Point16_AddScaledUnitVector64(o->field_0x008_low, (int32_t)g_4bdf20, from.packed);
        if (Rect_ClipLineSegmentToRect4e2de8(&from.coords, &to.coords) != 0)
            Gdi_DrawLineWithPen(hdc, &from.coords, &to.coords, 0xffffff, 1);
    }
    if (g_4e2e38 != 0) {
        int32_t dx, dy;

        from.words.x = (uint16_t)g_mouseX;
        from.words.y = (uint16_t)g_mouseY;
        ((struct Point16 *)(&from.words))->Vec2s16_AddOffsetFrom4e2de8();
        for (dx = -32; dx <= 32; dx++) {
            for (dy = -32; dy <= 32; dy++) {
                to.xy[0] = (int16_t)(from.words.x + dx);
                to.xy[1] = (int16_t)(from.words.y + dy);
                if (((struct ObjUntyped *)(to.xy))->Grid_CollectHitsAtPoint() != 0)
                    DrawBoxAtPoint_43b270(to.packed);
            }
        }
    }
    ((struct ObjUntyped *)(hdc))->DDraw_ReleaseBackSurfaceDC_406640();
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

/* 0x42a1c0 */
uint32_t ObjUntyped::Rec4e30ec_FindPosition_42a1c0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x42a1c0);
    struct MapObject *rec = (struct MapObject *)(uintptr_t)arg_1;

    if (rec == NULL || (rec->field_0x070 & 0x20) != 0)
        return 0;
    if (((struct ObjUntyped *)(rec->cell))->Map_AnyCellIn3x3BlockPasses() == 0)
        return 0;

    uint32_t cell = Map_FindFirstCellInExpandingSquareRings(
        0, rec->cell, 25, &ObjUntyped::Map_ZeroIfAny3x3BlockPasses_429750);
    if (cell == 0)
        return 0;

    ((struct MapObject *)(rec))->Rec4e30ec_ClearPosAndGridMask_40e560();
    uint32_t packed = ((struct ObjUntyped *)(cell))->Grid_CellIndexToCenterXY();
    int16_t pos[2] = { (int16_t)packed, (int16_t)(packed >> 16) };
    Rec4e30ec_SetPosition(rec, pos);
    return ((struct ObjUntyped *)(rec))->Net_AppendMsgType0x14Array218Entry_437640();
}

/* 0x42a220 */
uint32_t fn_42a220(void)
{
    AM_TRACE(0x42a220);
    return 0;
}

/* 0x42a230 */
uint32_t ObjUntyped::Map_IsCellAtLeast0fOrVehicleBlocked(void)
{
    int32_t self_ = (int32_t)this;
    AM_TRACE(0x42a230);
    if ((int8_t)(*(uint8_t *)(self_ + g_4e3554)) < 0xf) {
        return (uint8_t)(*(uint8_t *)(self_ + g_507f78)) != 0;
    }
    return 1;
}

/* 0x42a260 */
uint32_t ObjUntyped::Grid_CellBlockedTest_42a260(void)
{
    uint32_t cell = (uint32_t)this;
    AM_TRACE(0x42a260);

    uint32_t width = (uint32_t)g_4e368c;
    uint32_t col = cell % width;
    if ((int32_t)col < 5 || (int32_t)col >= (int32_t)(width - 5)) {
        return 1;
    }

    uint32_t row = cell / width;
    uint32_t height = (uint32_t)g_4e2ef0;
    if ((int32_t)row < 5 || (int32_t)row >= (int32_t)(height - 5)) {
        return 1;
    }

    if (g_608444 == 0 && g_60844c == 0 && ((struct ObjUntyped *)(cell))->Grid_IsIndexInEdgeMargin() != 0) {
        return 1;
    }

    uint8_t mask = (uint8_t)g_608438;
    if ((g_608424_cells[cell] & mask) != 0) {
        return 1;
    }

    if (g_507f78[cell] != 0) {
        return 1;
    }

    if (g_4e3554_cells[cell] < 15) {
        return 0;
    }

    return ((g_608434_cells[cell] & mask) == 0) ? 1u : 0u;
}

/* 0x42a300 */
int32_t AM_FASTCALL Map_CellCrossProduct(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x42a300);
    uint32_t divisor = g_4e368c;
    uint32_t param_1_quotient = arg_1 / divisor;
    uint32_t param_1_remainder = arg_1 % divisor;
    uint32_t first_product =
        (arg_2 % divisor - param_1_remainder) *
        (arg_3 / divisor - param_1_quotient);
    uint32_t second_product =
        (arg_3 % divisor - param_1_remainder) *
        (arg_2 / divisor - param_1_quotient);

    return (int32_t)(first_product - second_product);
}

/* 0x42a360 */
uint32_t AM_FASTCALL Map_TraceCellLine_42a360(uint32_t from, uint32_t to, uint32_t *path)
{
    AM_TRACE(0x42a360);
    int32_t x0 = from % g_4e368c;
    int32_t y0 = from / g_4e368c;
    int32_t dx = (int32_t)(to % g_4e368c) - x0;
    int32_t dy = (int32_t)(to / g_4e368c) - y0;
    int32_t adx = dx < 0 ? (int32_t)(0u - (uint32_t)dx) : dx;
    int32_t ady = dy < 0 ? (int32_t)(0u - (uint32_t)dy) : dy;
    int32_t count = 1;
    uint32_t *last = &path[1];
    int32_t acc = 0;
    int32_t x = x0;
    int32_t y = y0;
    int32_t n;

    *last = from;

    if (adx >= ady) {
        int32_t sx = dx <= 0 ? -1 : 1;
        for (n = adx; n >= 1; n--) {
            int32_t row;
            uint32_t tile;
            acc += dy;
            x += sx;
            row = acc / adx + y0;
            tile = g_4e368c * row + x;
            if (((struct ObjUntyped *)(tile))->Map_IsCellAtLeast0fOrVehicleBlocked() && ((struct ObjUntyped *)(*last))->Map_IsCellAtLeast0fOrVehicleBlocked()) {
                uint32_t prev = *last;
                int32_t ddx = x - (int32_t)(prev % g_4e368c);
                int32_t ddy = row - (int32_t)(prev / g_4e368c);
                if (ddx != 0 && ddy != 0) {
                    uint32_t side = tile - ddx;
                    if (((struct ObjUntyped *)(side))->Map_IsCellAtLeast0fOrVehicleBlocked())
                        side = tile - g_4e368c * ddy;
                    if (!((struct ObjUntyped *)(side))->Map_IsCellAtLeast0fOrVehicleBlocked()) {
                        count++;
                        *++last = side;
                    }
                }
            }
            count++;
            *++last = tile;
        }
    } else {
        int32_t sy = dy <= 0 ? -1 : 1;
        for (n = ady; n >= 1; n--) {
            int32_t col;
            uint32_t tile;
            acc += dx;
            y += sy;
            col = acc / ady + x0;
            tile = g_4e368c * y + col;
            if (((struct ObjUntyped *)(tile))->Map_IsCellAtLeast0fOrVehicleBlocked() && ((struct ObjUntyped *)(*last))->Map_IsCellAtLeast0fOrVehicleBlocked()) {
                uint32_t prev = *last;
                int32_t ddx = col - (int32_t)(prev % g_4e368c);
                int32_t ddy = y - (int32_t)(prev / g_4e368c);
                if (ddx != 0 && ddy != 0) {
                    uint32_t side = tile - ddx;
                    if (((struct ObjUntyped *)(side))->Map_IsCellAtLeast0fOrVehicleBlocked())
                        side = tile - g_4e368c * ddy;
                    if (!((struct ObjUntyped *)(side))->Map_IsCellAtLeast0fOrVehicleBlocked()) {
                        count++;
                        *++last = side;
                    }
                }
            }
            count++;
            *++last = tile;
        }
    }

    if (path[count] != to)
        count = 0;
    if (count >= 50000)
        count = 0;
    path[0] = count;
    return count;
}

/* 0x42a650 */
uint32_t AM_FASTCALL Grid_TraceLineCells(uint32_t start, uint32_t target, uint32_t *output)
{
    AM_TRACE(0x42a650);
    const volatile uint16_t *const map_width = &g_4e368c;
    const uint32_t width = *map_width;
    uint32_t column = start % width;
    uint32_t row = start / width;
    const uint32_t dx = target % width - column;
    const uint32_t dy = target / width - row;
    const int32_t columns = (int32_t)((int32_t)dx < 0 ? -dx : dx);
    const int32_t rows = (int32_t)((int32_t)dy < 0 ? -dy : dy);
    uint32_t count = 1;
    uint32_t error = 0;

    output[1] = start;
    if (columns >= rows) {
        const uint32_t step = (int32_t)dx > 0 ? 1u : -1u;

        for (int32_t remaining = columns; remaining > 0; --remaining) {
            error += dy;
            column += step;
            output[++count] = (row + (uint32_t)((int32_t)error / columns))
                            * *map_width + column;
        }
    } else {
        const uint32_t step = (int32_t)dy > 0 ? 1u : -1u;

        for (int32_t remaining = rows; remaining > 0; --remaining) {
            error += dx;
            row += step;
            output[++count] = row * *map_width + column
                            + (uint32_t)((int32_t)error / rows);
        }
    }

    if (output[count] != target || (int32_t)count >= 50000) {
        count = 0;
    }
    output[0] = count;
    return count;
}

/* 0x42a7d0 */
uint32_t ObjUntyped::Grid_IsIndexInEdgeMargin(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x42a7d0);
    uint32_t eax;
    eax = arg_1;
    uint32_t esi;
    esi = g_4e368c;
    uint32_t edi;
    uint32_t ecx;

    if (esi == 0) {
        return 1;
    }

    edi = eax % esi;
    eax = eax / esi;

    if (edi < 0xe) {
        goto	skip_check;
    }
    if (esi - 0xe <= edi) {
        goto	skip_check;
    }
    if (eax < 0xe) {
        goto	skip_check;
    }
    ecx = g_4e2ef0;
    ecx = ecx - 0xe;
    if (eax >= ecx) {
        goto	skip_check;
    }

    return 0;

skip_check:
    return 1;
}

/* 0x42a820 */
uint32_t ObjUntyped::Map_SetBitsFromStepCounts_42a820(void)
{
    int32_t arg_1 = (int32_t)this;
    struct Fn42a820Offsets {
        int32_t values[32];
    };
    uint32_t eax;
    int32_t edi = arg_1;

    AM_TRACE(0x42a820);
    eax = g_4b437c;
    if (eax != 0) {
        return eax;
    }

    eax = g_cellDirectionBits;
    if ((g_608434_cells[edi] & 1) != 0) {
        return eax;
    }

    eax = ((struct ObjUntyped *)(edi))->Map_SetBitsFromEightDirectionStepCounts();

    {
        const struct Fn42a820Offsets *offsets =
            (const struct Fn42a820Offsets *)a_608380;
        uint32_t i;
        for (i = 24; i < 32; ++i) {
            eax = ((struct ObjUntyped *)(edi + offsets->values[i]))->Map_SetBitsFromEightDirectionStepCounts();
        }
        for (i = 0; i < 16; ++i) {
            eax = ((struct ObjUntyped *)(edi + offsets->values[i]))->Map_SetBitsFromEightDirectionStepCounts();
        }
    }

    return eax;
}

/* 0x42a880 */
uint32_t ObjUntyped::Map_SetBitsFromEightDirectionStepCounts(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x42a880);
    uint32_t eax = g_cellDirectionBits;
    uint32_t esi = (uint32_t)arg_1;
    uint8_t dl = 2;

    *(uint8_t *)(esi + eax) &= 0xfd;

    eax = ((struct ObjUntyped *)(arg_1))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970();
    if (eax != 0) {
        return 0;
    }

    int32_t l = ((struct ObjUntyped *)(arg_1))->Map_CountStepsLeftUntilCellTest();
    int32_t u = ((struct ObjUntyped *)(arg_1))->Map_CountStepsUpUntilCellTest();
    int32_t r = ((struct ObjUntyped *)(arg_1))->Map_CountStepsRightUntilCellTest();
    int32_t d = ((struct ObjUntyped *)(arg_1))->Map_CountStepsDownUntilCellTest();
    int32_t ul = ((struct ObjUntyped *)(arg_1))->Map_CountStepsUpLeftUntilCellTest();
    int32_t ur = ((struct ObjUntyped *)(arg_1))->Map_CountStepsUpRightUntilCellTest();
    int32_t dl2 = ((struct ObjUntyped *)(arg_1))->Map_CountStepsDownLeftUntilCellTest();
    int32_t dr = ((struct ObjUntyped *)(arg_1))->Map_CountStepsDownRightUntilCellTest();

    if (l >= 3 && r >= 3 && u >= 3 && d >= 3 && ul >= 3 && ur >= 3 && dl2 >= 3 && dr >= 3) {
        *(uint8_t *)(esi + g_cellDirectionBits) |= dl;
    }

    if (l >= 2 && r >= 2 && u >= 2 && d >= 2 && ul >= 2 && ur >= 2 && dl2 >= 2 && dr >= 2) {
        *(uint8_t *)(esi + g_cellDirectionBits) |= 8;
    }

    return 0;
}

/* 0x42a970 */
uint32_t ObjUntyped::Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970(void)
{
    int32_t cell = (int32_t)this;
    AM_TRACE(0x42a970);
    if (g_4e3554_cells[cell] < 15)
        return 0;
    return (g_608434_cells[cell] & 0xf0) == 0;
}

/* 0x42a990 */
int32_t ObjUntyped::Map_CountStepsLeftUntilCellTest(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x42a990);
    int32_t esi = (int32_t)arg_1 - 1;
    int32_t edi = 1;
    int32_t eax;

    eax = ((struct ObjUntyped *)(esi))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970();
    while (eax == 0) {
        edi++;
        esi--;
        eax = ((struct ObjUntyped *)(esi))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970();
    }
    return edi;
}

/* 0x42a9c0 */
int32_t ObjUntyped::Map_CountStepsRightUntilCellTest(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x42a9c0);
    int32_t esi;
    esi = (int32_t)arg_1;
    int32_t edi;
    edi = 1;
    int32_t eax;

    esi++;
    eax = ((struct ObjUntyped *)(esi))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970();
    if (eax != 0) {
        goto	loc_42a9e2;
    }

    edi++;
    esi++;
    eax = ((struct ObjUntyped *)(esi))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970();
    while (eax == 0) {
        edi++;
        esi++;
        eax = ((struct ObjUntyped *)(esi))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970();
    }

loc_42a9e2:
    return edi;
}

/* 0x42a9f0 */
int32_t ObjUntyped::Map_CountStepsDownUntilCellTest(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x42a9f0);
    int32_t result = 1;
    int32_t ecx = arg_1;
    uint16_t offset = g_4e368c;
    ecx += offset;
    while (((struct ObjUntyped *)(ecx))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970() == 0) {
        result++;
        offset = g_4e368c;
        ecx += offset;
    }
    return result;
}

/* 0x42aa30 */
int32_t ObjUntyped::Map_CountStepsUpUntilCellTest(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x42aa30);
    int32_t esi;
    int32_t edi = 1;
    uint16_t cx;

    esi = (int32_t)arg_1;
    cx = g_4e368c;
    esi = esi - (int32_t)cx;

    if (((struct ObjUntyped *)(esi))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970() != 0) {
        return 1;
    }

    while (1) {
        edi = edi + 1;
        cx = g_4e368c;
        esi = esi - (int32_t)cx;
        if (((struct ObjUntyped *)(esi))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970() != 0) {
            break;
        }
    }

    return edi;
}

/* 0x42aa70 */
int32_t ObjUntyped::Map_CountStepsUpLeftUntilCellTest(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x42aa70);
    int32_t esi = (int32_t)arg_1;
    int32_t ecx = -1;
    int32_t eax;
    int32_t edi = 1;

    eax = 0;
    ecx = ecx - (int32_t)g_4e368c;
    esi = esi + ecx;
    if (((struct ObjUntyped *)(esi))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970() != 0) {
        return edi;
    }

    do {
        edi = edi + 1;
        eax = -1;
        eax = eax - (int32_t)g_4e368c;
        esi = esi + eax;
    } while (((struct ObjUntyped *)(esi))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970() == 0);

    return edi;
}

/* 0x42aac0 */
int32_t ObjUntyped::Map_CountStepsUpRightUntilCellTest(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x42aac0);
    int32_t esi;
    esi = (int32_t)arg_1;
    int32_t edi;
    edi = 1;
    uint16_t ax;
    int32_t ecx;

    ecx = edi;
    ax = g_4e368c;
    ecx = ecx - (int32_t)ax;
    esi = esi + ecx;
    if (((struct ObjUntyped *)(esi))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970() != 0) {
        goto	loc_42ab00;
    }

    while (1) {
        int32_t edx;
        edx = 0;
        int32_t eax;
        eax = 1;
        ax = g_4e368c;
        edi = edi + 1;
        eax = eax - (int32_t)ax;
        esi = esi + eax;
        ecx = esi;
        if (((struct ObjUntyped *)(ecx))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970() != 0) {
            break;
        }
    }

loc_42ab00:
    return edi;
}

/* 0x42ab10 */
int32_t ObjUntyped::Map_CountStepsDownLeftUntilCellTest(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x42ab10);
    int32_t eax;
    eax = 0;
    int32_t esi;
    int32_t edi;
    edi = 1;
    int32_t ecx;
    uint16_t cx;

    cx = g_4e368c;
    eax = (int32_t)cx;
    esi = (int32_t)arg_1 + eax * 1 - 0x1;
    ecx = esi;
    eax = ((struct ObjUntyped *)(ecx))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970();
    if (eax != 0) {
        goto	loc_42ab47;
    }

    do {
        ecx = 0;
        edi = edi + 1;
        cx = g_4e368c;
        esi = esi + (int32_t)cx * 1 - 0x1;
        ecx = esi;
        eax = ((struct ObjUntyped *)(ecx))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970();
    } while (eax == 0);

loc_42ab47:
    eax = edi;
    return eax;
}

/* 0x42ab50 */
int32_t ObjUntyped::Map_CountStepsDownRightUntilCellTest(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x42ab50);
    int32_t eax;
    eax = 0;
    int32_t esi;
    int32_t edi;
    edi = 1;
    int32_t ecx;
    uint16_t cx;

    cx = g_4e368c;
    eax = (int32_t)cx;
    esi = (int32_t)arg_1 + eax + 1;
    ecx = esi;
    eax = ((struct ObjUntyped *)(ecx))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970();
    if (eax != 0) {
        goto	loc_42ab87;
    }

    do {
        ecx = 0;
        edi = edi + 1;
        cx = g_4e368c;
        esi = esi + (int32_t)cx + 1;
        ecx = esi;
        eax = ((struct ObjUntyped *)(ecx))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970();
    } while (eax == 0);

loc_42ab87:
    eax = edi;
    return eax;
}

/* 0x42ab90 */
uint32_t Map_AllocCellBuffers(void)
{
    AM_TRACE(0x42ab90);
    uint32_t t0;
    t0 = g_4e2f9c * g_4e2fa0;
    g_6083c8 = t0;
    if (t0 <= 0x10040) {
        goto	loc_42abb2;
    }
    thunk_DebugBreak();
loc_42abb2:
    if (g_cellBuffersAllocated == 0) {
        goto	loc_42abc0;
    }
    Map_ClearFlagsAndFreeBuffers();
loc_42abc0:
    Map_AllocFourZeroedCellBuffers();
    g_cellBuffersAllocated = 1;
    return 0;
}

/* 0x42abd0 */
uint32_t Map_AllocFourZeroedCellBuffers(void)
{
    AM_TRACE(0x42abd0);
    g_507f78 = (unsigned char *)(lib_malloc(g_6083c8));
    if (g_507f78 == 0) {
        thunk_DebugBreak();
        return 0;
    }
    g_cellNeighbourFlags = lib_malloc(g_6083c8);
    if (g_cellNeighbourFlags == 0) {
        thunk_DebugBreak();
        return 0;
    }
    g_6083c4 = lib_malloc(g_6083c8);
    if (g_6083c4 == 0) {
        thunk_DebugBreak();
        return 0;
    }
    g_cellDirectionBits = lib_malloc(g_6083c8);
    if (g_cellDirectionBits == 0) {
        thunk_DebugBreak();
        return 0;
    }
    {
        uint32_t i = 0;
        if (g_6083c8 != 0) {
            do {
                i++;
                *(uint8_t *)(i + g_507f78 - 1) = 0;
                *(uint8_t *)(i + g_cellNeighbourFlags - 1) = 0;
                *(uint8_t *)(i + g_6083c4 - 1) = 0;
                *(uint8_t *)(i + g_cellDirectionBits - 1) = 0;
            } while (i < g_6083c8);
        }
    }
    return 0;
}

/* 0x42aca0 */
uint32_t Map_InitCellGridState(void)
{
    AM_TRACE(0x42aca0);
    g_60c2e4 = 1;
    Map_InitNeighbourOffsetTables();
    Map_FillBorderMarginCellsWith7f();
    Map_MarkBorderBitsAndAdd0x0fToTable4e3554Neighbours_42ae70();
    g_4b437c = 0;
    return 0;
}

/* 0x42acd0 */
uint32_t Map_InitNeighbourOffsetTables(void)
{
    AM_TRACE(0x42acd0);
    uint32_t v0 = g_4e368c;
    g_6083f0 = v0;
    g_6083e0 = -v0;
    g_608400 = -v0;
    g_6083e4 = 1 - v0;
    g_608404 = 1 - v0;
    g_neighbourOffsetTable = -v0 * 2;
    g_6083a0 = v0 * 2;
    g_6083ec = v0 + 1;
    g_608384 = -v0 * 2 + 1;
    g_608388 = -v0 * 2 + 2;
    g_6083f8 = 0xffffffff;
    g_60838c = 2 - v0;
    g_608394 = v0 + 2;
    g_608398 = (v0 + 1) * 2;
    g_60839c = v0 * 2 + 1;
    g_6083a4 = v0 * 2 - 1;
    g_6083a8 = v0 * 2 - 2;
    g_6083ac = v0 - 2;
    g_6083fc = -1 - v0;
    g_608418 = 0xffffffff;
    g_60840c = v0 + 1;
    g_60841c = -1 - v0;
    g_6083b4 = -2 - v0;
    g_6083bc = -v0 * 2 - 1;
    g_6083f4 = v0 - 1;
    g_608414 = v0 - 1;
    g_6083e8 = 1;
    g_608408 = 1;
    g_608410 = v0;
    g_608420 = 0;
    g_608390 = 2;
    g_6083b0 = 0xfffffffe;
    g_6083b8 = (-1 - v0) * 2;
    return 0;
}

/* 0x42ae10 */
uint32_t Map_FillBorderMarginCellsWith7f(void)
{
    AM_TRACE(0x42ae10);
    uint32_t count = g_6083c8;
    if (count == 0) {
        return 0;
    }
    uint32_t i = 0;
    do {
        uint16_t mod = g_4e368c;
        uint32_t remainder = i % mod;
        uint32_t quotient = i / mod;
        if ((remainder < 5) || ((int32_t)(mod - 5) <= (int32_t)remainder) ||
            (quotient < 5) || ((int32_t)(g_4e2ef0 - 5) <= (int32_t)quotient)) {
            *(uint8_t *)(i + g_4e3554) = 0x7f;
        }
        ++i;
    } while (i < count);
    return 0;
}

/* 0x42ae70 */
uint32_t Map_MarkBorderBitsAndAdd0x0fToTable4e3554Neighbours_42ae70(void)
{
    uint32_t count;
    uint32_t cell;

    AM_TRACE(0x42ae70);

    count = g_6083c8;
    g_608438 = 0xf0;

    cell = 0;
    if (count != 0) {
        do {
            uint32_t width = (uint32_t)g_4e368c;
            uint32_t col = cell % width;
            uint32_t row = cell / width;
            if ((int32_t)col >= 5 && (int32_t)col < (int32_t)(width - 5U) &&
                (int32_t)row >= 5 && (int32_t)row < (int32_t)((uint32_t)g_4e2ef0 - 5U)) {
                ((struct ObjUntyped *)((int32_t)cell))->Map_IsCellAtLeast0fOrVehicleBlocked();
                count = g_6083c8;
            }
            cell++;
        } while (cell < count);
    }

    cell = 0;
    if (count != 0) {
        do {
            uint32_t width = (uint32_t)g_4e368c;
            uint32_t col = cell % width;
            uint32_t row = cell / width;
            if ((int32_t)col < 5 || (int32_t)col >= (int32_t)(width - 5U) ||
                (int32_t)row < 5 || (int32_t)row >= (int32_t)((uint32_t)g_4e2ef0 - 5U)) {
                uint8_t *flags = (uint8_t *)(uintptr_t)g_cellDirectionBits;
                flags[cell] |= 1U;
            } else if (((struct ObjUntyped *)((int32_t)cell))->Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970() == 0U) {
                ((struct ObjUntyped *)((int32_t)cell))->Map_SetBitsFromEightDirectionStepCounts();
                if ((((uint8_t *)(uintptr_t)g_mapCellFlags)[cell] & 1U) != 0U &&
                    ((struct ObjUntyped *)((int32_t)cell))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0U) {
                    uint8_t *cells;
                    uint32_t w;

                    cells = (uint8_t *)(uintptr_t)g_4e3554;
                    w = (uint32_t)g_4e368c;
                    cells[cell - w] += 0x0fU;

                    cells = (uint8_t *)(uintptr_t)g_4e3554;
                    w = (uint32_t)g_4e368c;
                    cells[cell - w - 1U] += 0x0fU;

                    cells = (uint8_t *)(uintptr_t)g_4e3554;
                    w = (uint32_t)g_4e368c;
                    cells[cell - w + 1U] += 0x0fU;

                    cells = (uint8_t *)(uintptr_t)g_4e3554;
                    cells[cell - 1U] += 0x0fU;

                    cells = (uint8_t *)(uintptr_t)g_4e3554;
                    cells[cell + 1U] += 0x0fU;

                    cells = (uint8_t *)(uintptr_t)g_4e3554;
                    w = (uint32_t)g_4e368c;
                    cells[cell + w] += 0x0fU;

                    cells = (uint8_t *)(uintptr_t)g_4e3554;
                    w = (uint32_t)g_4e368c;
                    cells[cell + w - 1U] += 0x0fU;

                    cells = (uint8_t *)(uintptr_t)g_4e3554;
                    w = (uint32_t)g_4e368c;
                    cells[cell + w + 1U] += 0x0fU;
                }
            }
            count = g_6083c8;
            cell++;
        } while (cell < count);
    }

    return count;
}

/* 0x42b040 */
uint32_t Map_ClearFlagsAndFreeBuffers(void)
{
    AM_TRACE(0x42b040);
    g_cellBuffersAllocated = 0;
    g_4b437c = 1;
    return fn_42b060();
}

typedef uint32_t (AM_FASTCALL *CellTestFn42b0d0)(uint32_t cell);

/* 0x42b0d0 */
void AM_FASTCALL Path_BuildPoints_42b0d0(uint32_t id, uint32_t flags, uint32_t from, uint32_t to, struct PathResult *result, uint32_t arg4)
{
    AM_TRACE(0x42b0d0);

    uint32_t buffer[0x30d48 / sizeof(uint32_t)];
    uint32_t goal_pos;
    goal_pos = to;

    Set6083d0AndMask608438ByFlags_42c370(flags, (int32_t)id);
    result->point_count = 0;
    int32_t width;
    width = g_4e368c;
    g_60844c = 0;
    int32_t start;
    start = ((int16_t)(from >> 16) >> 4) * width + ((int16_t)from >> 4);
    int32_t goal;
    goal = ((int16_t)(to >> 16) >> 4) * width + ((int16_t)to >> 4);
    g_608444 = 0;

    if (((struct ObjUntyped *)(start))->Grid_IsIndexInEdgeMargin() != 0)
        g_60844c = 1;
    if (((struct ObjUntyped *)(goal))->Grid_IsIndexInEdgeMargin() != 0)
        g_608444 = 1;

    g_608440 = (uint8_t)(~flags & 1);
    if ((flags & 1) != 0 && (g_608434_cells[start] & 8) == 0)
        g_60c2ec = 1;

    if (Map_AreCellsAdjacent(start, goal) != 0) {
        result->point_count = 2;
        result->from = from;
        result->to = to;
        goto	done;
    }

    g_6083cc = (uint32_t)(uintptr_t)((struct ObjUntyped *)((int32_t)id))->ObjId_Lookup();
    if (g_4e3554_cells[start] >= 15 && (g_608434_cells[start] & (uint8_t)g_608438) == 0)
        goto	done;

    if (((CellTestFn42b0d0)(uintptr_t)g_cellTestFn)(goal) != 0) {
        uint32_t object;
        object = g_6083cc;
        if (object == 0)
            goto	done;

        goal = (int32_t)Map_FindFirstCellInExpandingSquareRings(object, goal, 10, &ObjUntyped::Grid_ReturnSelfIfUnblocked_42b710);
        if (goal == 0)
            goto	done;
        goal_pos = ((struct ObjUntyped *)(goal))->Grid_CellIndexToCenterXY();
    }

    if (Map_TraceCellPath_42b2a0(start, goal, buffer, flags) != 0) {
        Map_FindCellChain_42b970(start, goal, flags, buffer);
        Path_FillCellCenterPoints_42b600(buffer, result, (int32_t)arg4, from, goal_pos, flags);
    }

done:
    g_60c2ec = 0;
    g_60844c = 0;
    g_608444 = 0;
}

/* 0x42b2a0 */
int32_t AM_FASTCALL Map_TraceCellPath_42b2a0(uint32_t start, uint32_t end, uint32_t *output, uint32_t flags)
{
    AM_TRACE(0x42b2a0);
    struct LineBuf {
        int32_t count;
        uint32_t cells[0xc351];
    } line, sub_line;
    uint32_t count;
    uint32_t *write;
    uint32_t index;
    uint32_t limit;
    uint32_t callback_result;
    uint32_t callback_index;
    uint32_t *callback_write;

    Map_TraceCellLine(start, end, (struct PathLine *)&line);
    count = (uint32_t)line.count;
    if ((int32_t)count >= 1) {
        for (index = 0; index < count; ++index)
            AM_AT(uint8_t, line.cells[index] + g_6083c4) |= 1;
    }

    write = output;
    write[1] = line.cells[0];
    callback_write = write + 1;
    callback_index = 2;
    limit = count;
    if ((int32_t)count > 2) {
        do {
            if ((flags & 4) != 0)
                *++callback_write = line.cells[callback_index - 1];
            typedef uint32_t (AM_FASTCALL *CellTest)(uint32_t);
            callback_result = (*(CellTest const volatile *)(void *)&g_cellTestFn)(
                line.cells[callback_index - 1]);
            if (callback_result != 0) {
                callback_write = (uint32_t *)(uintptr_t)Map_BestCellPath_42b3c0(
                    (uint32_t *)&line, &sub_line.count, (int32_t)callback_index, end,
                    callback_write, (uint8_t)flags);
                callback_index = (uint32_t)sub_line.count;
            }
            ++callback_index;
        } while ((int32_t)callback_index < (int32_t)limit);
        count = limit;
    }

    if (*callback_write != end)
        *++callback_write = end;
    if ((int32_t)callback_index >= 0x7530)
        output[0] = 0;
    else
        output[0] = (uint32_t)(callback_write - output);

    if ((int32_t)count >= 1) {
        for (index = 0; index < count; ++index)
            AM_AT(uint8_t, line.cells[index] + g_6083c4) &= 0xfe;
    }
    return (int32_t)output[0];
}

typedef AM_THISCALL uint32_t (*CellTestFn_42b3c0)(uint32_t cell);

/* 0x42b3c0 */
uint32_t AM_FASTCALL Map_BestCellPath_42b3c0(uint32_t *path, int32_t *cells, int32_t idx, uint32_t target, uint32_t *out, uint8_t flags)
{
    uint32_t *out_start = out;
    const uint8_t *cell_flags;
    int32_t count;
    int32_t last;
    int32_t best = 0;
    int32_t best_score = 999999;
    int32_t i;
    int32_t j;
    uint32_t cell;
    uint32_t k;
    uint32_t path_count;

    AM_TRACE(0x42b3c0);
    Map_FindCellList_42b750(path[idx - 1], path[idx], cells);
    count = cells[0];
    cells[0] = 30000;
    last = count - 1;
    cell_flags = (const uint8_t *)g_6083c4;
    for (i = last; i > 1; i--) {
        if (cell_flags[(uint32_t)cells[i]] & 1) {
            int32_t score = Map_ApproxDistanceCells((uint32_t)cells[i], target);
            if (score < best_score) {
                best_score = score;
                best = i;
            }
        }
    }
    if (best <= 1)
        return (uint32_t)out;

    if (best < (count >> 1)) {
        for (i = 1; i < best; i++) {
            cell = (uint32_t)cells[i];
            if ((((struct ObjUntyped *)(cell))->*am_pmf_at((const void *)(g_cellTestFn), (uint32_t (ObjUntyped::**)(void))0))() != 0)
                break;
            if (flags & 4)
                *++out = cell;
        }
        if (i < best) {
            out = out_start;
            for (j = last; j > best; j--) {
                cell = (uint32_t)cells[j];
                if ((((struct ObjUntyped *)(cell))->*am_pmf_at((const void *)(g_cellTestFn), (uint32_t (ObjUntyped::**)(void))0))() != 0)
                    break;
                if (flags & 4)
                    *++out = cell;
            }
            if (j > best)
                return (uint32_t)out_start;
        }
    } else {
        for (j = last; j > best; j--) {
            cell = (uint32_t)cells[j];
            if ((((struct ObjUntyped *)(cell))->*am_pmf_at((const void *)(g_cellTestFn), (uint32_t (ObjUntyped::**)(void))0))() != 0)
                break;
            if (flags & 4)
                *++out = cell;
        }
        if (j > best) {
            out = out_start;
            for (i = 1; i < best; i++) {
                cell = (uint32_t)cells[i];
                if ((((struct ObjUntyped *)(cell))->*am_pmf_at((const void *)(g_cellTestFn), (uint32_t (ObjUntyped::**)(void))0))() != 0)
                    break;
                if (flags & 4)
                    *++out = cell;
            }
            if (i < best)
                return (uint32_t)out_start;
        }
    }

    cell = (uint32_t)cells[best];
    if (flags & 4)
        *++out = cell;
    path_count = path[0];
    for (k = 1; k <= path_count; k++) {
        if (path[k] == cell)
            break;
    }
    if ((int32_t)k <= idx)
        return (uint32_t)out_start;
    cells[0] = (int32_t)k;
    if (path[k] != cell)
        path[0] = 0;
    return (uint32_t)out;
}

/* 0x42b600 */
void AM_FASTCALL Path_FillCellCenterPoints_42b600(void *arg_1, void *arg_2, int32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6)
{
    AM_TRACE(0x42b600);

    uint32_t *src = (uint32_t *)arg_1;
    uint32_t *dst = (uint32_t *)arg_2;

    RemoveEqualStepRun_42b670(arg_6, src);
    dst[1] = arg_4;

    int32_t count = (int32_t)src[0];
    if (count >= arg_3) {
        count = arg_3;
    }

    if (count > 2) {
        for (int32_t i = 2; i < count; i++) {
            dst[i] = ((struct ObjUntyped *)(src[i]))->Grid_CellIndexToCenterXY();
        }
    }

    dst[count] = arg_5;
    *(uint16_t *)dst = (uint16_t)count;
}

/* 0x42b670 */
void __fastcall RemoveEqualStepRun_42b670(uint32_t flags, void *path_buf)
{
    int32_t *path = (int32_t *)path_buf;
    int32_t count;

    AM_TRACE(0x42b670);

    if ((flags & 0x40u) == 0u || (flags & 0x04u) != 0u) {
        return;
    }

    count = path[0];
    if (count > 1) {
        int32_t i = 3;

        do {
            uint32_t delta = (uint32_t)path[i - 1] - (uint32_t)path[i - 2];
            int32_t j = i;

            while (j < count && (uint32_t)path[j + 1] - (uint32_t)path[j] == delta) {
                j = (int32_t)((uint32_t)j + 1u);
            }

            if (j > i) {
                uint32_t copy_bytes = (((uint32_t)j << 0x1eu) - (uint32_t)j + (uint32_t)count) * 4u + 4u;

                lib_memmove(&path[i - 1], &path[j], copy_bytes);
                count = (int32_t)((uint32_t)count + ((uint32_t)i - (uint32_t)j) - 1u);
            }

            i = (int32_t)((uint32_t)i + 1u);
        } while ((int32_t)((uint32_t)i - 2u) < count);
    }

    path[0] = count;
}

/* 0x42b710 */
uint32_t ObjUntyped::Grid_ReturnSelfIfUnblocked_42b710(void)
{
    uint32_t self_ = (uint32_t)this;
    AM_TRACE(0x42b710);
    uint32_t var1;

    var1 = (((struct ObjUntyped *)(self_))->*am_pmf_at((const void *)(g_cellTestFn), (uint32_t (ObjUntyped::**)(void))0))();
    return (var1 == 0) ? self_ : 0;
}

/* 0x42b730 */
uint32_t Map60c2e4_SetIfBuffersAllocated(void)
{
    AM_TRACE(0x42b730);
    if (g_60c2e4 != 1) {
        if (g_cellBuffersAllocated != 0) {
            g_60c2e4 = 1;
        }
    }
    return 1;
}

/* 0x42b750 */
void AM_FASTCALL Map_FindCellList_42b750(uint32_t start_cell, uint32_t blocked_cell, int32_t *out)
{
    uint32_t *dir_offsets = &g_6083e0;
    const int32_t *next_dir_table = (const int32_t *)a_4b4390;
    int32_t *ptr = out;
    uint32_t cur_cell = start_cell;
    uint32_t diff = blocked_cell - start_cell;
    uint32_t steps_left = 0xc332u;
    int32_t dir = 0;

    AM_TRACE(0x42b750);

    *ptr = 0;

    while (dir < 8 && dir_offsets[dir] != diff) {
        dir++;
    }

    for (;;) {
        uint32_t next_cell;
        uint32_t width;
        uint32_t step;
        uint32_t neg_width;

        steps_left--;
        if (steps_left == 0u) {
            ptr = out;
            *ptr = 0;
            break;
        }

        dir = (int32_t)((uint32_t)dir + 1u);
        if (dir > 14) {
            out[0] = 0;
            return;
        }

        next_cell = dir_offsets[dir] + cur_cell;
        if (((struct ObjUntyped *)(next_cell))->Map_IsCellInBorderOrRejectedByCallback() == 0u) {
            continue;
        }

        width = g_4e368c;
        step = next_cell - cur_cell;
        neg_width = 0u - width;
        if (step == neg_width + 1u || step == neg_width - 1u ||
            step == width - 1u || step == width + 1u) {
            uint32_t corner_cell = dir_offsets[dir + 1] + cur_cell;
            if (((struct ObjUntyped *)(corner_cell))->Map_IsCellInBorderOrRejectedByCallback() != 0u) {
                ptr++;
                *ptr = (int32_t)corner_cell;
                if ((int32_t)corner_cell == out[2] && ptr[-1] == out[1] && ptr != out + 2) {
                    break;
                }
            }
        }

        if ((uint32_t)*ptr != next_cell) {
            ptr++;
            *ptr = (int32_t)next_cell;
            if ((int32_t)next_cell == out[2] && ptr[-1] == out[1] && ptr != out + 2) {
                break;
            }
        }

        cur_cell = next_cell;
        dir = next_dir_table[dir];
    }

    out[0] = (int32_t)(ptr - out) - 2;
}

typedef AM_THISCALL uint32_t (*CellTestFn)(uint32_t cell);

/* 0x42b890 */
uint32_t ObjUntyped::Map_IsCellInBorderOrRejectedByCallback(void)
{
    uint32_t arg_1 = (uint32_t)this;
    uint32_t map_width;
    uint32_t column;
    uint32_t row;
    uint32_t edge;

    AM_TRACE(0x42b890);
    map_width = g_4e368c;
    column = arg_1 % map_width;
    edge = 0;
    if ((int32_t)column < 5 || (int32_t)column >= (int32_t)(map_width - 5))
        edge = 1;

    row = arg_1 / map_width;
    if ((int32_t)row < 5 || (int32_t)row >= (int32_t)g_4e2ef0 - 5)
        return 1;
    if ((((struct ObjUntyped *)(arg_1))->*am_pmf_at((const void *)(g_cellTestFn), (uint32_t (ObjUntyped::**)(void))0))() == 0)
        return 1;
    return edge;
}

/* 0x42b8f0 */
uint32_t ObjUntyped::Set_g_60c2e0_Clear_g_60c2e4_ThenForward_Map60c2e4_SetIfBuffersAllocated_WithEcx0_42b8f0(void)
{
    uint32_t val = (uint32_t)this;
    AM_TRACE(0x42b8f0);

    g_60c2e0 = val;
    g_60c2e4 = 0;
    return Map60c2e4_SetIfBuffersAllocated();
}

/* 0x42b910 */
int32_t AM_FASTCALL Map_ApproxDistanceCells(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x42b910);
    uint16_t divisor = g_4e368c;
    uint32_t ecx = arg_1;
    uint32_t edx = arg_2;
    uint32_t quotient_ecx;
    uint32_t remainder_ecx;
    uint32_t quotient_edx;
    uint32_t remainder_edx;
    int32_t diff_quotient;
    int32_t diff_remainder;

    quotient_ecx = ecx / divisor;
    remainder_ecx = ecx % divisor;

    quotient_edx = edx / divisor;
    remainder_edx = edx % divisor;

    diff_remainder = (int32_t)remainder_ecx - (int32_t)remainder_edx;
    diff_quotient = (int32_t)quotient_ecx - (int32_t)quotient_edx;

    if (diff_remainder < 0) {
        diff_remainder = -diff_remainder;
    }
    if (diff_quotient < 0) {
        diff_quotient = -diff_quotient;
    }

    if (diff_remainder <= diff_quotient) {
        return diff_quotient - (diff_remainder >> 1) + diff_remainder;
    } else {
        return diff_quotient - (diff_quotient >> 1) + diff_remainder;
    }
}

/* 0x42b970 */
void AM_FASTCALL Map_FindCellChain_42b970(uint32_t from, uint32_t to, uint32_t unused, uint32_t *out)
{
    AM_TRACE(0x42b970);
    struct Rec507f80 *const recs = (struct Rec507f80 *)a_507f80;
    uint32_t *const open = (uint32_t *)a_608458;
    uint32_t width = g_4e368c;
    uint32_t dx, dy, stamp;
    uint32_t *cur;
    uint32_t cell, prev, next;
    uint32_t *dst;

    (void)unused;
    g_6083dc = (uint32_t)(uintptr_t)open;
    g_60843c = to;
    dx = from % width - to % width;
    dy = from / width - to / width;
    if ((int32_t)dx < 0)
        dx = 0u - dx;
    if ((int32_t)dy < 0)
        dy = 0u - dy;
    g_6083d8 = dy + dx;
    stamp = g_cellVisitStamp + 1;
    g_608448 = 0xfa0;
    g_60842c = 0;
    g_608430 = 0;
    g_cellVisitStamp = stamp;
    recs[from].generation = stamp;
    recs[from].cost = 0;
    recs[from].bucket_next = 0;
    recs[from].parent_cell = 0;
    recs[from].bucket_index = (uint16_t)g_6083d8;
    cur = (uint32_t *)(uintptr_t)g_6083dc;
    *cur = from;
    cur = (uint32_t *)(uintptr_t)g_6083dc;
    while ((uint32_t)(uintptr_t)cur <= g_4b4378) {
        g_cellIndex = *cur;
        if (g_cellIndex != 0) {
            Map_UpdateCellNeighbors_42bb10();
            cur = (uint32_t *)(uintptr_t)g_6083dc;
            if (recs[to].generation == g_cellVisitStamp)
                break;
        } else {
            cur++;
            g_6083dc = (uint32_t)(uintptr_t)cur;
        }
    }
    int32_t cursor_bytes = (int32_t)((uintptr_t)cur - (uintptr_t)open);
    memset(cur, 0, (uint32_t)(0xfa1 - (cursor_bytes >> 2)) * 2);

    prev = 0;
    cell = to;
    while (cell != 0) {
        next = recs[cell].parent_cell;
        recs[cell].parent_cell = (uint16_t)prev;
        prev = cell;
        cell = next;
    }
    cell = (prev == from) ? from : 0;
    dst = out;
    while (cell != 0) {
        dst++;
        *dst = cell;
        cell = recs[cell].parent_cell;
    }
    *out = (uint32_t)(dst - out);
}

/* 0x42bb10 */
void Map_UpdateCellNeighbors_42bb10(void)
{
    AM_TRACE(0x42bb10);
    enum { LEFT, RIGHT, UP, DOWN };
    static const uint8_t steps[][7] = {
        {RIGHT, DOWN, DOWN, LEFT, LEFT, UP, UP},
        {LEFT, UP, UP, RIGHT, RIGHT, DOWN, DOWN},
        {UP, RIGHT, RIGHT, DOWN, DOWN, LEFT, LEFT},
        {DOWN, LEFT, LEFT, UP, UP, RIGHT, RIGHT},
        {DOWN, DOWN, LEFT, LEFT, UP, UP, RIGHT},
        {RIGHT, RIGHT, DOWN, DOWN, LEFT, LEFT, UP},
        {UP, UP, RIGHT, RIGHT, DOWN, DOWN, LEFT},
        {LEFT, LEFT, UP, UP, RIGHT, RIGHT, DOWN},
    };
    volatile uint32_t *const current_record = &g_608450;
    volatile uint32_t *const neighbor = &g_6083d4;
    volatile struct Rec507f80 *record =
        (volatile struct Rec507f80 *)((uintptr_t)a_507f80 + (g_cellIndex << 4));
    *current_record = (uintptr_t)record;
    uint32_t link = record->bucket_next;
    uint32_t cost = record->cost;

    AM_AT(volatile uint32_t, g_6083dc) = link;
    record = (volatile struct Rec507f80 *)(uintptr_t)*current_record;
    ((volatile struct Rec507f80 *)a_507f80)[link].bucket_prev = 0;
    record->bucket_next = 0;

    uint32_t cell = AM_AT(volatile uint32_t, 0x608428);
    record = (volatile struct Rec507f80 *)(uintptr_t)*current_record;
    *neighbor = cell;
    uint32_t delta = cell - record->parent_cell;
    uint32_t width = g_4e368c;
    unsigned int order;

    if (delta == -width) {
        order = 0;
    } else if (delta == width) {
        order = 1;
    } else if (delta == -1u) {
        order = 2;
    } else if (delta == 1u) {
        order = 3;
    } else if (delta == 1u - width) {
        order = 4;
    } else if (delta == -1u - width) {
        order = 5;
    } else if (delta == width - 1u) {
        order = 6;
    } else if (delta == width + 1u) {
        order = 7;
    } else {
        order = 0;
        delta = -width;
    }

    *neighbor = cell + delta;
    ((struct ObjUntyped *)(cost))->Map_WriteEntry507f80ForCell_42c170();
    for (unsigned int i = 0; i < sizeof(steps[0]); ++i) {
        switch (steps[order][i]) {
        case LEFT:
            --*neighbor;
            break;
        case RIGHT:
            ++*neighbor;
            break;
        case UP:
            *neighbor -= g_4e368c;
            break;
        case DOWN:
            *neighbor += g_4e368c;
            break;
        }
        ((struct ObjUntyped *)(cost))->Map_WriteEntry507f80ForCell_42c170();
    }
}

typedef AM_THISCALL uint32_t (*CellTestFn42c170)(uint32_t cell);

/* 0x42c170 */
void ObjUntyped::Map_WriteEntry507f80ForCell_42c170(void)
{
    uint32_t cost = (uint32_t)this;
    struct Rec507f80 *records = (struct Rec507f80 *)a_507f80;
    uint32_t *buckets = (uint32_t *)a_608458;
    struct Rec507f80 *rec;
    uint32_t record_cell;
    uint32_t cell;
    uint32_t width;
    int32_t dx, dy, h, bucket;
    uint8_t flags;
    uint32_t *head;

    AM_TRACE(0x42c170);
    if ((((struct ObjUntyped *)(g_6083d4))->*am_pmf_at((const void *)(g_cellTestFn), (uint32_t (ObjUntyped::**)(void))0))() != 0)
        return;
    record_cell = g_6083d4;
    rec = &records[record_cell];
    if (rec->generation == g_cellVisitStamp)
        return;
    cell = record_cell;
    if (g_608454 != 0) {
        ((struct ObjUntyped *)(cell))->Map_ColorFillSquareAtCell();
        cell = g_6083d4;
    }
    width = g_4e368c;
    dx = (int32_t)(cell % width - g_60843c % width);
    dy = (int32_t)(cell / width - g_60843c / width);
    if (dx < 0)
        dx = -dx;
    if (dy < 0)
        dy = -dy;
    h = dy + dx;
    h += h >> 1;
    flags = g_608434_cells[cell];
    if ((flags & 2) == 0 && g_608440 == 0)
        h += 50;
    if ((flags & 8) == 0) {
        if (g_608440 == 0)
            h += 100;
        else
            h += 10;
    }
    if (g_60c2ec != 0 && (flags & 8) != 0)
        g_60c2ec = 0;
    rec->heuristic = (uint16_t)(h + 1);
    g_60842c++;
    rec->generation = g_cellVisitStamp;
    rec->parent_cell = (uint16_t)g_cellIndex;
    rec->cost = (uint16_t)(cost + 1);
    if ((flags & 2) == 0 && g_608440 == 0)
        rec->cost = (uint16_t)(cost + 1 + 50);
    bucket = ((h - (int32_t)g_6083d8 + rec->cost) >> 2) + 3000;
    if (bucket > (int32_t)g_608430)
        g_608430 = (uint32_t)bucket;
    if (bucket < (int32_t)g_608448)
        g_608448 = (uint32_t)bucket;
    if (bucket > 4000)
        bucket = 4000;
    else if (bucket < 0)
        bucket = 0;
    rec->bucket_index = (uint16_t)bucket;
    head = &buckets[bucket];
    records[*head].bucket_prev = (uint16_t)g_6083d4;
    rec->bucket_next = (uint16_t)*head;
    rec->bucket_prev = 0;
    *head = g_6083d4;
    if ((uint32_t)(uintptr_t)head < g_6083dc)
        g_6083dc = (uint32_t)(uintptr_t)head;
}

/* 0x42c330 */
uint32_t AM_FASTCALL Grid608434_SetBit_42c330(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x42c330);
    if (arg_2 == -1) {
        *(uint8_t *)(arg_1 + g_cellDirectionBits) |= 0xf0;
    } else {
        uint8_t *addr = (uint8_t *)(arg_1 + g_cellDirectionBits);
        *addr |= (uint8_t)(0x10 << (arg_2 & 0x1f));
    }
    return g_cellDirectionBits;
}

/* 0x42c370 */
uint32_t AM_FASTCALL Set6083d0AndMask608438ByFlags_42c370(uint32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x42c370);
    g_cellTestFn = (uint32_t)(uintptr_t)am_fnaddr_of(&ObjUntyped::Grid_IsIndexInMargin_42c3f0);
    if ((arg_1 & 0x1e00u) == 0)
        g_cellTestFn = (uint32_t)(uintptr_t)am_fnaddr_of(&ObjUntyped::Grid_CellBlockedTest_42a260);

    uint32_t selector = ((uint32_t)arg_2 >> 26) & 7u;
    if (selector == 0) {
        g_608438 = 0xf0;
        return 0;
    }

    uint32_t mask = 0x10u << (selector - 1);
    g_608438 = mask;
    return mask;
}

/* 0x42c3f0 */
uint32_t ObjUntyped::Grid_IsIndexInMargin_42c3f0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x42c3f0);
    uint32_t esi;
    esi = arg_1;
    uint32_t eax;
    uint32_t edx;
    uint8_t al;
    uint8_t cl;
    uint8_t dl;

    eax = esi;
    edx = 0;
    uint16_t cx;
    cx = g_4e368c;
    uint32_t divisor;
    divisor = (uint32_t)cx;
    eax = esi;
    edx = 0;
    if (divisor != 0) {
        uint32_t quotient;
        quotient = eax / divisor;
        edx = eax % divisor;
    }
    if (edx <= 5) goto	L_exit_true;

    if ((int32_t)edx >= (int32_t)(divisor - 5U)) goto	L_exit_true;

    eax = esi;
    edx = 0;
    divisor = (uint32_t)cx;
    if (divisor != 0) {
        eax = esi / divisor;
        edx = esi % divisor;
    }
    if (eax <= 5) goto	L_exit_true;

    uint16_t cx2;
    cx2 = g_4e2ef0;
    uint32_t max_quotient;
    max_quotient = (uint32_t)cx2 - 5U;
    if (eax >= max_quotient) goto	L_exit_true;

    al = g_608444;
    if (al != 0) goto	L_skip_42a7d0;
    al = g_60844c;
    if (al != 0) goto	L_skip_42a7d0;
    eax = ((struct ObjUntyped *)(esi))->Grid_IsIndexInEdgeMargin();
    if (eax != 0) goto	L_exit_true;

L_skip_42a7d0:
    edx = g_cellNeighbourFlags;
    al = g_608438;
    if ((*(uint8_t *)(esi + edx) & al) != 0) goto	L_exit_true;

    edx = g_cellDirectionBits;
    cl = *(uint8_t *)(esi + edx);
    if ((cl & 8) == 0) {
        dl = g_60c2ec;
        if (dl == 0) goto	L_exit_true;
    }

    edx = g_4e3554;
    if ((*(uint8_t *)(esi + edx) & 0xf) < 0xf) {
        return 0;
    }
    eax = (cl & g_608438) != 0;
    eax = -eax;
    eax = eax - (eax >> 31);
    return eax;

L_exit_true:
    return 1;
}

/* 0x42c4a0 */
int32_t AM_FASTCALL Map_TraceCellLine(uint32_t start, uint32_t end, struct PathLine *line)
{
    AM_TRACE(0x42c4a0);
    typedef uint32_t (AM_FASTCALL *CellTest)(uint32_t);
    CellTest const volatile *test = (CellTest const volatile *)(void *)&g_cellTestFn;
    const volatile uint16_t *map_width = &g_4e368c;
    uint32_t width = *map_width;
    uint32_t start_x = start % width;
    uint32_t start_y = start / width;
    uint32_t dx = end % width - start_x;
    uint32_t dy = end / width - start_y;
    int32_t abs_dx = (int32_t)((int32_t)dx < 0 ? -dx : dx);
    int32_t abs_dy = (int32_t)((int32_t)dy < 0 ? -dy : dy);
    int x_major = abs_dx >= abs_dy;
    int32_t steps = x_major ? abs_dx : abs_dy;
    uint32_t major = x_major ? start_x : start_y;
    uint32_t major_delta = x_major ? dx : dy;
    uint32_t minor_delta = x_major ? dy : dx;
    uint32_t step = (int32_t)major_delta > 0 ? 1u : -1u;
    uint32_t error = 0;
    uint32_t count = 1;
    line->cells[0] = start;

    for (int32_t remaining = steps; remaining > 0; --remaining) {
        error += minor_delta;
        major += step;
        uint32_t minor_offset = (uint32_t)((int32_t)error / steps);
        uint32_t x = x_major ? major : start_x + minor_offset;
        uint32_t y = x_major ? start_y + minor_offset : major;
        uint32_t cell = y * *map_width + x;

        if ((*test)(cell) && (*test)(line->cells[count - 1])) {
            uint32_t previous = line->cells[count - 1];
            width = *map_width;
            uint32_t column_delta = x - previous % width;
            uint32_t row_delta = y - previous / width;
            if (column_delta != 0 && row_delta != 0) {
                uint32_t corner = cell - column_delta;
                if ((*test)(corner)) {
                    corner = cell - row_delta * *map_width;
                }
                if (!(*test)(corner)) {
                    line->cells[count++] = corner;
                }
            }
        }
        line->cells[count++] = cell;
    }

    if (line->cells[count - 1] != end) {
        count = 0;
    }
    if ((int32_t)count >= 50000) {
        thunk_DebugBreak();
    }
    line->count = (int32_t)count;
    return line->count;
}

/* 0x42c790 */
uint32_t AM_FASTCALL Grid608424_OrBitIntoIndexAnd8Neighbours(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x42c790);
    if (arg_2 != -1) {
        uint32_t mask = 0x10 << (arg_2 & 0x1f);
        uint8_t *base = (uint8_t *)g_cellNeighbourFlags;
        uint16_t offset = g_4e368c;

        base[arg_1] |= mask;
        base[arg_1 - 1] |= mask;
        base[arg_1 + 1] |= mask;

        base[arg_1 - offset] |= mask;
        base[arg_1 + offset] |= mask;
        base[arg_1 - offset - 1] |= mask;
        base[arg_1 - offset + 1] |= mask;
        base[arg_1 + offset - 1] |= mask;
        base[arg_1 + offset + 1] |= mask;
    }
    return 0;
}

/* 0x42c880 */
uint32_t ObjUntyped::Map608424_UpdateCellAndNeighbours(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x42c880);
    uint32_t esi = arg_1;
    ((struct ObjUntyped *)(esi))->Map608424_SetCellToOrOfNineNeighbourhoodValues();
    ((struct ObjUntyped *)(esi - 1))->Map608424_SetCellToOrOfNineNeighbourhoodValues();
    ((struct ObjUntyped *)(esi + 1))->Map608424_SetCellToOrOfNineNeighbourhoodValues();
    ((struct ObjUntyped *)(esi - g_4e368c))->Map608424_SetCellToOrOfNineNeighbourhoodValues();
    ((struct ObjUntyped *)(esi + g_4e368c))->Map608424_SetCellToOrOfNineNeighbourhoodValues();
    ((struct ObjUntyped *)(esi - g_4e368c - 1))->Map608424_SetCellToOrOfNineNeighbourhoodValues();
    ((struct ObjUntyped *)(esi - g_4e368c + 1))->Map608424_SetCellToOrOfNineNeighbourhoodValues();
    ((struct ObjUntyped *)(esi + g_4e368c - 1))->Map608424_SetCellToOrOfNineNeighbourhoodValues();
    ((struct ObjUntyped *)(esi + g_4e368c + 1))->Map608424_SetCellToOrOfNineNeighbourhoodValues();
    return 0;
}

/* 0x42c910 */
uint32_t ObjUntyped::Map608424_SetCellToOrOfNineNeighbourhoodValues(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x42c910);
    uint32_t v1 = ((struct ObjUntyped *)(arg_1))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t v2 = ((struct ObjUntyped *)(arg_1 - 1))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t v3 = ((struct ObjUntyped *)(arg_1 + 1))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t v4 = ((struct ObjUntyped *)(arg_1 - g_4e368c))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t v5 = ((struct ObjUntyped *)(arg_1 + g_4e368c))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t v6 = ((struct ObjUntyped *)(arg_1 - g_4e368c - 1))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t v7 = ((struct ObjUntyped *)(arg_1 - g_4e368c + 1))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t v8 = ((struct ObjUntyped *)(g_4e368c + arg_1 - 1))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t v9 = ((struct ObjUntyped *)(g_4e368c + arg_1 + 1))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t result = v1 | v2 | v3 | v4 | v5 | v6 | v7 | v8 | v9;
    *(uint8_t *)(arg_1 + g_cellNeighbourFlags) = (uint8_t)result;
    return result;
}

/* 0x42c9c0 */
uint32_t ObjUntyped::Grid_MaskOfSlotsWithMatchingObjectsAtCell(void)
{
    uint32_t arg_1 = (uint32_t)this;
    uint32_t result = 0;
    uint32_t loc_0 = ((struct ObjUntyped *)(arg_1))->Grid_CellIndexToCenterXY();
    struct Obj4490d0 *record =
        (struct Obj4490d0 *)(uintptr_t)((struct ObjUntyped *)((int16_t *)&loc_0))->Grid_CollectHitsAtPoint();

    while (record != 0) {
        if (((record->field_0x000 >> 0x16) & 0xfU) == 9U &&
            record->field_0x068_low == 9 &&
            record->field_0x06a == 11 &&
            record->field_0x074_b0 != 0xffU &&
            Point16_AreEqual(loc_0, record->field_0x004) != 0) {
            result |= 0x10U << (record->field_0x074_b0 & 0x1fU);
        }
        record = (struct Obj4490d0 *)(uintptr_t)record->field_0x060;
    }

    return result;
}

/* 0x42ca40 */
uint32_t AM_STDCALL Nop_Ret4_42ca40(uint32_t arg_1)
{
    AM_TRACE(0x42ca40);
    return arg_1;
}

/* 0x42ca50 */
uint32_t AM_FASTCALL Map_AreCellsAdjacent(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x42ca50);
    uint16_t divisor = g_4e368c;
    uint32_t ecx = arg_1;
    uint32_t edx = arg_2;
    uint32_t quotient_ecx;
    uint32_t remainder_ecx;
    uint32_t quotient_edx;
    uint32_t remainder_edx;
    int32_t diff_quotient;
    int32_t diff_remainder;

    if (divisor == 0) {
        return 0;
    }

    quotient_ecx = ecx / divisor;
    remainder_ecx = ecx % divisor;

    quotient_edx = edx / divisor;
    remainder_edx = edx % divisor;

    diff_remainder = (int32_t)remainder_ecx - (int32_t)remainder_edx;
    diff_quotient = (int32_t)quotient_ecx - (int32_t)quotient_edx;

    if ((diff_remainder >= -1 && diff_remainder <= 1) &&
        (diff_quotient >= -1 && diff_quotient <= 1)) {
        return 1;
    }

    return 0;
}
