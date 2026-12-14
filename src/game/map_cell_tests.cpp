#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x429550 */
uint32_t Debug_Break(void)
{
    imp_DebugBreak();
    return 0;
}

/* 0x429560 */
uint32_t MapAI_ResetState(void)
{
    g_scriptedFrameCount = 0;
    g_lastScriptSearchTime = 0;
    g_nextNessieEventTime = 0;
    g_nextTempleEventTime = 0;
    g_lastCaptureRelocationTime = 0;
    g_game->has_capture_game_entry = 0;
    g_game->draw_unoccupied_slot_icons = 0;
    g_nessieTriggerObject = 0;
    g_aiGuruMapObject = 0;
    g_scriptSoundPosition = g_emptyPosition;
    g_revealAfterDeparture = 0;
    g_nextScriptDamageTime = 0;
    g_scriptSoundChaseState = 0;
    g_nextScriptSoundTime = 0;
    return 0;
}

/* 0x4295c0 */
uint32_t MapAI_ReturnZero(void)
{
    return 0;
}

/* 0x4295d0 */
uint32_t MapAI_UpdateArmies(void)
{

    int32_t sub_state = ((struct Game *)(g_game))->GetSubstate();
    if (sub_state != 1) {
        return 0;
    }

    uint32_t time_a = g_game->simulation_time_ms;
    if ((int32_t)(time_a - g_lastArmyUpdateTime) < 0x4b) {
        return 0;
    }

    g_lastArmyUpdateTime = time_a;

    uint32_t var1 = MapAI_ReturnZero();

    Army_UpdateVehicleAI(0, var1);
    Army_UpdateVehicleAI(1, 1);
    Army_UpdateVehicleAI(2, 1);
    Army_UpdateVehicleAI(3, 1);

    return 0;
}

/* 0x429640 */
uint32_t AM_FASTCALL Army_UpdateVehicleAI(uint32_t army_index, int32_t force_update)
{
    struct Army *army = Army_Get((int32_t)army_index);

    for (int32_t i = 0; i < (int8_t)army->vehicle_count; ++i) {
        struct Vehicle *vehicle = army->vehicles[i];

        if ((vehicle->deployment_state != 1 && vehicle->deployment_state != 2) ||
            vehicle->hit_points == 0)
            continue;

        if (vehicle->collision_reset_pending != 0 && vehicle->order_target == 0 &&
            vehicle->requested_speed == 0) {
            vehicle->collision_reset_pending = 0;
            vehicle->collision_mode = 0;
        }

        if (force_update != 0 || vehicle->order_target != 0 || vehicle->collision_mode != 0)
            ((struct ObjUntyped *)((int32_t)(uintptr_t)vehicle))->Vehicle_UpdateRouter();
    }

    struct Sarge *object = ((struct ObjUntyped *)((int32_t)army_index))->Army_GetSarge();
    if (object != NULL && object->alternate_action_mode != 0)
        return ((struct ObjUntyped *)((int32_t)(uintptr_t)object))->Sarge_UpdateAIIfAlive();

    return (uint32_t)(uintptr_t)object;
}

/* 0x4296f0 */
uint32_t ObjUntyped::Vehicle_UpdateRouter(void)
{
    int32_t vehicle = (int32_t)this;
    struct Vehicle *self = (struct Vehicle *)(uintptr_t)vehicle;

    if (self->hit_points == 0) {
        return 0;
    }
    if ((self->order_target != 0 || self->collision_mode != 0) &&
        self->router == NULL) {
        ((struct ObjUntyped *)(self))->Vehicle_AllocateRouter();
    }
    if (self->router != NULL) {
        return ((struct Vehicle *)(self))->UpdateAI();
    }
    return 0;
}

/* 0x429740 */
uint32_t ObjUntyped::Sarge_UpdateAIIfAlive(void)
{
    int32_t sarge = (int32_t)this;
    struct Sarge *self = (struct Sarge *)(uintptr_t)(uint32_t)sarge;
    if (self->hit_points == 0)
        return (uint32_t)sarge;
    return ((struct Sarge *)(self))->UpdateAI();
}

/* 0x429750 */
uint32_t ObjUntyped::Map_GetClearPlacementCell(void)
{
    uint32_t tile_idx = (uint32_t)this;
    uint32_t esi = tile_idx;
    uint32_t eax;

    eax = ((struct ObjUntyped *)(tile_idx))->Map_HasBlockedPlacementNeighbor();
    if (eax == 0) {
        eax = ((struct ObjUntyped *)(tile_idx))->Grid_GetCellCenter();
        eax = ((struct ObjUntyped *)(tile_idx))->Grid_HasPointHit();
        eax = ~-(eax != 0);
        eax = eax & esi;
        return eax;
    }
    return 0;
}

/* 0x429790 */
uint32_t ObjUntyped::Map_HasBlockedPlacementNeighbor(void)
{
    uint32_t cell = (uint32_t)this;
    uint32_t esi = cell;
    uint32_t eax;

    eax = ((struct ObjUntyped *)(esi))->Map_IsCellBlocked();
    if (eax == 0) {
        eax = ((struct ObjUntyped *)(esi - 1))->Map_IsCellBlocked();
        if (eax == 0) {
            eax = ((struct ObjUntyped *)(esi + 1))->Map_IsCellBlocked();
            if (eax == 0) {
                eax = ((struct ObjUntyped *)(esi - g_mapCellWidth))->Map_IsCellBlocked();
                if (eax == 0) {
                    eax = ((struct ObjUntyped *)(esi + g_mapCellWidth))->Map_IsCellBlocked();
                    if (eax == 0) {
                        eax = ((struct ObjUntyped *)(esi - g_mapCellWidth - 1))->Map_IsCellBlocked();
                        if (eax == 0) {
                            eax = ((struct ObjUntyped *)(esi + g_mapCellWidth + 1))->Map_IsCellBlocked();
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

#pragma optimize("g", off)
/* 0x429880 */
void MapAI_UpdateScriptedEvents(void)
{
    struct Sarge *obj;
    struct HDC__ *hdc;
    uint32_t frame, next_tick;
    union {
        uint32_t packed;
        POINTS coords;
        int16_t xy[2];
        struct Point16 words;
    } from, to;
    int32_t i, dist, elapsed;

    if (((struct Game *)(g_game))->GetSubstate() != 1)
        return;

    frame = g_scriptedFrameCount;
    g_scriptedFrameCount = frame + 1;
    if (frame == 0) {
        g_captureWeaponFourth = 0;
        g_captureWeaponThird = 0;
        g_captureWeaponSecond = 0;
        g_captureWeaponFirst = 0;
        g_lastCaptureRelocationTime = 0;
        g_game->has_capture_game_entry = 0;
        g_nessieTriggerObject = 0;
        g_nextNessieEventTime = 0;
        g_bootCampRevealObject = 0;
        g_templeTriggerObject = 0;
        g_nextTempleEventTime = 0;
        g_lastScriptSearchTime = 0;
        g_aiGuruMapObject = 0;
        g_scriptSoundPosition = g_emptyPosition;
        g_revealAfterDeparture = 0;
        g_nextScriptDamageTime = 0;
        g_scriptSoundChaseState = 0;
        g_nextScriptSoundTime = 0;
        return;
    }

    if (frame + 1 == 30) {
        if (g_game->boot_camp_active != 0) {
            for (i = 0; i < g_mapObjectCount; i++) {
                struct MapObject *rec = &g_mapObjects[i];
                if (rec->subtype == 0x18b && rec->type == 0x17) {
                    REC_PTR(g_bootCampRevealObject) = rec;
                    rec->embedded_sprite |= 0x40000000u;
                }
            }
        }
        {
            int32_t n = g_mapObjectCount;
            struct MapObject *rec = g_mapObjects;
            for (; n > 0; n--, rec++) {
                const char *name = rec->name;
                const char *expected = g_aiGuruObjectName;
                if (name == NULL)
                    continue;
                while (*name == *expected && *name != '\0') {
                    name++;
                    expected++;
                }
                if (*name == *expected) {
                    REC_PTR(g_aiGuruMapObject) = rec;
                    g_scriptSoundPosition = rec->packed_position;
                }
            }
        }
        if (REC_PTR(g_aiGuruMapObject) != NULL) {
            REC_PTR(g_aiGuruMapObject)->embedded_sprite |= 0x40000000u;
            for (i = 0; i < g_mapObjectCount; i++) {
                char *name = g_mapObjects[i].name;
                if (name != NULL && name[0] == 'x' && name[1] == 'Z')
                    g_mapObjects[i].embedded_sprite |= 0x40000000u;
            }
        }
        if (((struct ObjUntyped *)(g_bayouMissionKey))->Event_HasControlName() != 0) {
            int32_t n = g_mapObjectCount;
            if (n > 0) {
                struct MapObject *rec = g_mapObjects;
                for (; n != 0; n--, rec++) {
                    if (rec->subtype == 0x18c && rec->type == 0x17)
                        REC_PTR(g_templeTriggerObject) = rec;
                }
            }
        }
        g_game->has_capture_game_entry = ((struct ObjUntyped *)(g_captureGameKey))->Event_HasControlName();
        if (g_game->network_role == 1 && g_game->has_capture_game_entry != 0) {
            int32_t n = g_mapObjectCount;
            if (n > 0) {
                struct MapObject *rec = g_mapObjects;
                for (; n != 0; n--, rec++) {
                    if (rec->type == 25 && rec->weapon != NULL) {
                        if (rec->weapon->type == 16)
                            REC_PTR(g_captureWeaponFirst) = rec;
                        if (rec->weapon->type == 17)
                            REC_PTR(g_captureWeaponSecond) = rec;
                        if (rec->weapon->type == 18)
                            REC_PTR(g_captureWeaponThird) = rec;
                        if (rec->weapon->type == 19)
                            REC_PTR(g_captureWeaponFourth) = rec;
                    }
                }
            }
        }
        if (((struct ObjUntyped *)(g_nessieTestKey))->Event_HasControlName() != 0) {
            int32_t n = g_mapObjectCount;
            if (n > 0) {
                struct MapObject *rec = g_mapObjects;
                for (; n != 0; n--, rec++) {
                    if (rec->subtype == 0x18c && rec->type == 0x17)
                        REC_PTR(g_nessieTriggerObject) = rec;
                }
            }
        }
    }

    obj = ((struct ObjUntyped *)(0))->Army_GetSarge();

    if (REC_PTR(g_bootCampRevealObject) != NULL && (REC_PTR(g_bootCampRevealObject)->embedded_sprite & 0x40000000u) != 0
        && Map_ApproximateCellDistance(obj->cell, REC_PTR(g_bootCampRevealObject)->cell_index) < 20) {
        REC_PTR(g_bootCampRevealObject)->embedded_sprite &= ~0x40000000u;
        Sprite_ForceRelinkCells(&REC_PTR(g_bootCampRevealObject)->embedded_sprite, 1);
    }

    if (REC_PTR(g_templeTriggerObject) != NULL) {
        dist = Map_ApproximateCellDistance(obj->cell, REC_PTR(g_templeTriggerObject)->cell_index);
        if (obj->xy[1] > 0xe74
            && (int16_t)obj->hit_points <= (int16_t)((int16_t)obj->max_hit_points >> 1)
            && dist < 15) {
            int32_t now = (int32_t)g_game->simulation_time_ms;
            if (now > (int32_t)g_nextTempleEventTime) {
                g_nextTempleEventTime = (uint32_t)now + 30000u;
                if ((int32_t)lib_rand() % 4 == 2 || g_allahMode == 2) {
                    int32_t ev = (int32_t)((struct ObjUntyped *)((void *)g_templeUpEvent))->Event_RegisterControlName();
                    if (ev > 0)
                        Event_Post(8, ev, 0, 0, 1);
                    obj->hit_points = (uint16_t)(obj->max_hit_points + 40);
                    g_nextTempleEventTime = 0x7fffffff;
                }
            }
        }
    }

    if (REC_PTR(g_nessieTriggerObject) != NULL
        && Map_ApproximateCellDistance(obj->cell, REC_PTR(g_nessieTriggerObject)->cell_index) < 15) {
        uint32_t now = g_game->simulation_time_ms;
        if (now > g_nextNessieEventTime) {
            g_nextNessieEventTime = now + 6000;
            if ((int32_t)lib_rand() % 50 == 10 || g_allahMode == 2) {
                int32_t ev = (int32_t)((struct ObjUntyped *)((void *)g_nessieUpEvent))->Event_RegisterControlName();
                if (ev > 0)
                    Event_Post(8, ev, 0, 0, 1);
                g_nextNessieEventTime = 0x7fffffff;
            }
        }
    }

    if (REC_PTR(g_aiGuruMapObject) != NULL && g_revealAfterDeparture == 0
        && (REC_PTR(g_aiGuruMapObject)->embedded_sprite & 0x40000000u) != 0
        && Map_ApproximateCellDistance(obj->cell, REC_PTR(g_aiGuruMapObject)->cell_index) < 10)
        g_revealAfterDeparture = 1;

    if (g_revealAfterDeparture != 0 && Map_ApproximateCellDistance(obj->cell, REC_PTR(g_aiGuruMapObject)->cell_index) > 40) {
        g_revealAfterDeparture = 0;
        REC_PTR(g_aiGuruMapObject)->embedded_sprite &= ~0x40000000u;
        Sprite_ForceRelinkCells(&REC_PTR(g_aiGuruMapObject)->embedded_sprite, 1);
        for (i = 0; i < g_mapObjectCount; i++) {
            char *name = g_mapObjects[i].name;
            if (name != NULL && name[0] == 'x' && name[1] == 'Z') {
                g_mapObjects[i].embedded_sprite &= ~0x40000000u;
                Sprite_ForceRelinkCells(&g_mapObjects[i].embedded_sprite, 1);
            }
        }
    }

    next_tick = g_nextScriptDamageTime;
    if (next_tick != 0 && g_game->last_tick_ms > next_tick && obj != NULL
        && (int16_t)obj->hit_points > 1) {
        obj->hit_points--;
        g_nextScriptDamageTime += 1000;
        Explosion_StartAtShortPoint(obj->point_x, obj->position_y,
                  0x87, 0, 0x45, 0, 0, 1, obj->object_id, 0xffffffffu);
        next_tick = g_nextScriptDamageTime;
    }

    if (g_scriptSoundChaseState != 0 && g_nextScriptSoundTime < g_game->last_tick_ms) {
        int16_t *pos = obj->xy;
        uint16_t *x = (uint16_t *)g_scriptSoundPositionAddress;
        g_nextScriptSoundTime += 33;
        if ((int16_t)*x < pos[0])
            *x += (uint16_t)((int32_t)lib_rand() % 7);
        if ((int16_t)*x > pos[0])
            *x -= (uint16_t)((int32_t)lib_rand() % 7);
        if ((int16_t)g_scriptSoundY < pos[1])
            g_scriptSoundY += (uint16_t)((int32_t)lib_rand() % 7);
        if ((int16_t)g_scriptSoundY > pos[1])
            g_scriptSoundY -= (uint16_t)((int32_t)lib_rand() % 7);
        if ((int32_t)lib_rand() % 8 == 0)
            Explosion_StartAtShortPoint(g_scriptSoundPosition + 2, (uint16_t)(g_scriptSoundY - 2),
                      0x87, 0, 0x45, 0, 0, 1, obj->object_id, 0xffffffffu);
        Explosion_StartAtShortPoint(g_scriptSoundPosition, g_scriptSoundY,
                  0x86, 0, 0x45, 0, 0, 1, obj->object_id, 0xffffffffu);
        if (Math_ApproximatePointDistance(pos, g_scriptSoundPositionAddress) < 5) {
            g_scriptSoundChaseState = 0;
            g_nextScriptDamageTime = g_game->last_tick_ms + 1000;
        }
        next_tick = g_nextScriptDamageTime;
    }

    if (g_scriptSoundChaseState == 0 && next_tick == 0 && REC_PTR(g_aiGuruMapObject) != NULL
        && REC_PTR(g_aiGuruMapObject)->hit_points == 0) {
        g_scriptSoundChaseState = 2;
        g_nextScriptSoundTime = g_game->last_tick_ms + 800;
        Explosion_StartAtShortPoint(g_scriptSoundPosition + 2, (uint16_t)(g_scriptSoundY - 2),
                  0x89, 0, 0x45, 0, 0, 1, obj->object_id, 0xffffffffu);
    }

    if (g_game->has_capture_game_entry != 0) {
        uint32_t now = g_game->simulation_time_ms;
        if (now - g_lastCaptureRelocationTime > 5000) {
            g_lastCaptureRelocationTime = now;
            ((struct ObjUntyped *)((int32_t)g_captureWeaponFirst))->MapObject_RelocateToClearCell();
            ((struct ObjUntyped *)((int32_t)g_captureWeaponSecond))->MapObject_RelocateToClearCell();
            ((struct ObjUntyped *)((int32_t)g_captureWeaponThird))->MapObject_RelocateToClearCell();
        }
    }

    {
        int32_t now = (int32_t)g_game->simulation_time_ms;
        elapsed = (int32_t)((uint32_t)now - g_lastScriptSearchTime);
        if (g_allahMode != 2)
            elapsed /= 60;
        if (elapsed > 1000 && g_game->network_role == 0) {
            g_lastScriptSearchTime = (uint32_t)now;
            if ((int32_t)lib_rand() % 90 == 20) {
                g_damageEffectBatchBudget = 10;
                g_damageEffectBudget = 1;
                Grid_SearchNearbyDamageEffects(obj, obj->object_id);
                if (g_damageEffectBudget == 1) {
                    g_damageEffectBudget = 0;
                    g_damageEffectBatchBudget = 0;
                } else {
                    g_lastScriptSearchTime = 0x0fffffff;
                    Dashboard_AppendWrappedText((char *)(uintptr_t)g_scriptedMessageText, 0);
                }
            }
        }
    }

    hdc = Surface_GetBackDc();
    if (hdc == NULL)
        return;
    if (g_pendingSargeSearch != 0) {
        ((struct Sarge *)((struct Sarge *)(uintptr_t)g_debugSearchObject))->Map_VisitCellsNearObject();
        g_pendingSargeSearch = 0;
    }
    if (g_pendingArmyItemSearch != 0) {
        ((struct ArmyItem *)((struct ArmyItem *)(uintptr_t)g_debugSearchObject))->Map_VisitCellsInWeaponRange();
        g_pendingArmyItemSearch = 0;
    }
    Map_EnableCellSearch();
    if (g_drawHeadingDebug != 0) {
        struct Sarge *o = ((struct ObjUntyped *)(0))->Army_GetSarge();
        from.packed = o->position;
        to.packed = Point_OffsetByHeadingScaled(o->direction, (int32_t)g_maxRowSeparation, from.packed);
        if (Viewport_ClipLine(&from.coords, &to.coords) != 0)
            Gdi_DrawLine(hdc, &from.coords, &to.coords, 0xffffff, 1);
    }
    if (g_drawPointHitDebug != 0) {
        int32_t dx, dy;

        from.words.x = (uint16_t)g_cursorMessageX;
        from.words.y = (uint16_t)g_cursorMessageY;
        ((struct Point16 *)(&from.words))->Point_AddViewportOrigin();
        for (dx = -32; dx <= 32; dx++) {
            for (dy = -32; dy <= 32; dy++) {
                to.xy[0] = (int16_t)(from.words.x + dx);
                to.xy[1] = (int16_t)(from.words.y + dy);
                if (((struct ObjUntyped *)(to.xy))->Grid_CollectPointHits() != 0)
                    Map_DrawMarkerAtPackedPoint(to.packed);
            }
        }
    }
    ((struct ObjUntyped *)(hdc))->Surface_ReleaseBackDc();
}
#pragma optimize("", on)

/* 0x42a1c0 */
uint32_t ObjUntyped::MapObject_RelocateToClearCell(void)
{
    int32_t map_object = (int32_t)this;
    struct MapObject *rec = (struct MapObject *)(uintptr_t)map_object;

    if (rec == NULL || (rec->pickup_flags & 0x20) != 0)
        return 0;
    if (((struct ObjUntyped *)(rec->cell_index))->Map_HasBlockedPlacementNeighbor() == 0)
        return 0;

    uint32_t cell = Map_FindCellInSquareRings(
        0, rec->cell_index, 25, &ObjUntyped::Map_GetClearPlacementCell);
    if (cell == 0)
        return 0;

    ((struct MapObject *)(rec))->ClearPositionAndGrid();
    uint32_t packed = ((struct ObjUntyped *)(cell))->Grid_GetCellCenter();
    int16_t pos[2] = { (int16_t)packed, (int16_t)(packed >> 16) };
    MapObject_SetPosition(rec, pos);
    return ((struct ObjUntyped *)(rec))->Net_QueueMapObjectPosition();
}

/* 0x42a220 */
uint32_t Map_Nop(void)
{
    return 0;
}

/* 0x42a230 */
uint32_t ObjUntyped::Map_IsCellBlocked(void)
{
    int32_t self_ = (int32_t)this;
    if ((int8_t)(*(uint8_t *)(self_ + g_terrainBlockCellAddress)) < 0xf) {
        return (uint8_t)(*(uint8_t *)(self_ + g_vehicleBlockCells)) != 0;
    }
    return 1;
}

/* 0x42a260 */
uint32_t ObjUntyped::Path_IsCellBlocked(void)
{
    uint32_t cell = (uint32_t)this;

    uint32_t width = (uint32_t)g_mapCellWidth;
    uint32_t col = cell % width;
    if ((int32_t)col < 5 || (int32_t)col >= (int32_t)(width - 5)) {
        return 1;
    }

    uint32_t row = cell / width;
    uint32_t height = (uint32_t)g_mapCellHeight;
    if ((int32_t)row < 5 || (int32_t)row >= (int32_t)(height - 5)) {
        return 1;
    }

    if (g_ignoreStartMargin == 0 && g_ignoreGoalMargin == 0 && ((struct ObjUntyped *)(cell))->Grid_IsCellInEdgeMargin() != 0) {
        return 1;
    }

    uint8_t mask = (uint8_t)g_pathCellFlagMask;
    if ((g_neighborSlotMaskCells[cell] & mask) != 0) {
        return 1;
    }

    if (g_vehicleBlockCells[cell] != 0) {
        return 1;
    }

    if (g_terrainBlockCells[cell] < 15) {
        return 0;
    }

    return ((g_directionFlagCells[cell] & mask) == 0) ? 1u : 0u;
}

/* 0x42a300 */
int32_t AM_FASTCALL Map_CrossCellVectors(uint32_t origin_cell, uint32_t first_cell, uint32_t second_cell)
{
    uint32_t divisor = g_mapCellWidth;
    uint32_t param_1_quotient = origin_cell / divisor;
    uint32_t param_1_remainder = origin_cell % divisor;
    uint32_t first_product =
        (first_cell % divisor - param_1_remainder) *
        (second_cell / divisor - param_1_quotient);
    uint32_t second_product =
        (second_cell % divisor - param_1_remainder) *
        (first_cell / divisor - param_1_quotient);

    return (int32_t)(first_product - second_product);
}

/* 0x42a360 */
uint32_t AM_FASTCALL Map_TraceCellsWithDetours(uint32_t from, uint32_t to, uint32_t *path)
{
    int32_t x0 = from % g_mapCellWidth;
    int32_t y0 = from / g_mapCellWidth;
    int32_t dx = (int32_t)(to % g_mapCellWidth) - x0;
    int32_t dy = (int32_t)(to / g_mapCellWidth) - y0;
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
            tile = g_mapCellWidth * row + x;
            if (((struct ObjUntyped *)(tile))->Map_IsCellBlocked() && ((struct ObjUntyped *)(*last))->Map_IsCellBlocked()) {
                uint32_t prev = *last;
                int32_t ddx = x - (int32_t)(prev % g_mapCellWidth);
                int32_t ddy = row - (int32_t)(prev / g_mapCellWidth);
                if (ddx != 0 && ddy != 0) {
                    uint32_t side = tile - ddx;
                    if (((struct ObjUntyped *)(side))->Map_IsCellBlocked())
                        side = tile - g_mapCellWidth * ddy;
                    if (!((struct ObjUntyped *)(side))->Map_IsCellBlocked()) {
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
            tile = g_mapCellWidth * y + col;
            if (((struct ObjUntyped *)(tile))->Map_IsCellBlocked() && ((struct ObjUntyped *)(*last))->Map_IsCellBlocked()) {
                uint32_t prev = *last;
                int32_t ddx = col - (int32_t)(prev % g_mapCellWidth);
                int32_t ddy = y - (int32_t)(prev / g_mapCellWidth);
                if (ddx != 0 && ddy != 0) {
                    uint32_t side = tile - ddx;
                    if (((struct ObjUntyped *)(side))->Map_IsCellBlocked())
                        side = tile - g_mapCellWidth * ddy;
                    if (!((struct ObjUntyped *)(side))->Map_IsCellBlocked()) {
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
    const volatile uint16_t *const map_width = &g_mapCellWidth;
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
uint32_t ObjUntyped::Grid_IsCellInEdgeMargin(void)
{
    uint32_t cell = (uint32_t)this;
    uint32_t eax;
    eax = cell;
    uint32_t esi;
    esi = g_mapCellWidth;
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
    ecx = g_mapCellHeight;
    ecx = ecx - 0xe;
    if (eax >= ecx) {
        goto	skip_check;
    }

    return 0;

skip_check:
    return 1;
}

/* 0x42a820 */
uint32_t ObjUntyped::Map_SetCardinalClearanceBits(void)
{
    int32_t cell = (int32_t)this;
    struct Fn42a820Offsets {
        int32_t values[32];
    };
    uint32_t eax;
    int32_t edi = cell;

    eax = g_skipClearanceUpdate;
    if (eax != 0) {
        return eax;
    }

    eax = g_cellDirectionFlags;
    if ((g_directionFlagCells[edi] & 1) != 0) {
        return eax;
    }

    eax = ((struct ObjUntyped *)(edi))->Map_SetClearanceBits();

    {
        const struct Fn42a820Offsets *offsets =
            (const struct Fn42a820Offsets *)g_outerNeighborOffsets;
        uint32_t i;
        for (i = 24; i < 32; ++i) {
            eax = ((struct ObjUntyped *)(edi + offsets->values[i]))->Map_SetClearanceBits();
        }
        for (i = 0; i < 16; ++i) {
            eax = ((struct ObjUntyped *)(edi + offsets->values[i]))->Map_SetClearanceBits();
        }
    }

    return eax;
}

/* 0x42a880 */
uint32_t ObjUntyped::Map_SetClearanceBits(void)
{
    int32_t cell = (int32_t)this;
    uint32_t eax = g_cellDirectionFlags;
    uint32_t esi = (uint32_t)cell;
    uint8_t dl = 2;

    *(uint8_t *)(esi + eax) &= 0xfd;

    eax = ((struct ObjUntyped *)(cell))->Map_IsTerrainBlockedWithoutFlags();
    if (eax != 0) {
        return 0;
    }

    int32_t l = ((struct ObjUntyped *)(cell))->Map_CountLeftSteps();
    int32_t u = ((struct ObjUntyped *)(cell))->Map_CountUpSteps();
    int32_t r = ((struct ObjUntyped *)(cell))->Map_CountRightSteps();
    int32_t d = ((struct ObjUntyped *)(cell))->Map_CountDownSteps();
    int32_t ul = ((struct ObjUntyped *)(cell))->Map_CountUpLeftSteps();
    int32_t ur = ((struct ObjUntyped *)(cell))->Map_CountUpRightSteps();
    int32_t dl2 = ((struct ObjUntyped *)(cell))->Map_CountDownLeftSteps();
    int32_t dr = ((struct ObjUntyped *)(cell))->Map_CountDownRightSteps();

    if (l >= 3 && r >= 3 && u >= 3 && d >= 3 && ul >= 3 && ur >= 3 && dl2 >= 3 && dr >= 3) {
        *(uint8_t *)(esi + g_cellDirectionFlags) |= dl;
    }

    if (l >= 2 && r >= 2 && u >= 2 && d >= 2 && ul >= 2 && ur >= 2 && dl2 >= 2 && dr >= 2) {
        *(uint8_t *)(esi + g_cellDirectionFlags) |= 8;
    }

    return 0;
}

/* 0x42a970 */
uint32_t ObjUntyped::Map_IsTerrainBlockedWithoutFlags(void)
{
    int32_t cell = (int32_t)this;
    if (g_terrainBlockCells[cell] < 15)
        return 0;
    return (g_directionFlagCells[cell] & 0xf0) == 0;
}

/* 0x42a990 */
int32_t ObjUntyped::Map_CountLeftSteps(void)
{
    uint32_t cell = (uint32_t)this;
    int32_t esi = (int32_t)cell - 1;
    int32_t edi = 1;
    int32_t eax;

    eax = ((struct ObjUntyped *)(esi))->Map_IsTerrainBlockedWithoutFlags();
    while (eax == 0) {
        edi++;
        esi--;
        eax = ((struct ObjUntyped *)(esi))->Map_IsTerrainBlockedWithoutFlags();
    }
    return edi;
}

/* 0x42a9c0 */
int32_t ObjUntyped::Map_CountRightSteps(void)
{
    uint32_t cell = (uint32_t)this;
    int32_t esi;
    esi = (int32_t)cell;
    int32_t edi;
    edi = 1;
    int32_t eax;

    esi++;
    eax = ((struct ObjUntyped *)(esi))->Map_IsTerrainBlockedWithoutFlags();
    if (eax != 0) {
        goto	done;
    }

    edi++;
    esi++;
    eax = ((struct ObjUntyped *)(esi))->Map_IsTerrainBlockedWithoutFlags();
    while (eax == 0) {
        edi++;
        esi++;
        eax = ((struct ObjUntyped *)(esi))->Map_IsTerrainBlockedWithoutFlags();
    }

done:
    return edi;
}

/* 0x42a9f0 */
int32_t ObjUntyped::Map_CountDownSteps(void)
{
    uint32_t cell = (uint32_t)this;
    int32_t result = 1;
    int32_t ecx = cell;
    uint16_t offset = g_mapCellWidth;
    ecx += offset;
    while (((struct ObjUntyped *)(ecx))->Map_IsTerrainBlockedWithoutFlags() == 0) {
        result++;
        offset = g_mapCellWidth;
        ecx += offset;
    }
    return result;
}

/* 0x42aa30 */
int32_t ObjUntyped::Map_CountUpSteps(void)
{
    uint32_t cell = (uint32_t)this;
    int32_t esi;
    int32_t edi = 1;
    uint16_t cx;

    esi = (int32_t)cell;
    cx = g_mapCellWidth;
    esi = esi - (int32_t)cx;

    if (((struct ObjUntyped *)(esi))->Map_IsTerrainBlockedWithoutFlags() != 0) {
        return 1;
    }

    while (1) {
        edi = edi + 1;
        cx = g_mapCellWidth;
        esi = esi - (int32_t)cx;
        if (((struct ObjUntyped *)(esi))->Map_IsTerrainBlockedWithoutFlags() != 0) {
            break;
        }
    }

    return edi;
}

/* 0x42aa70 */
int32_t ObjUntyped::Map_CountUpLeftSteps(void)
{
    uint32_t cell = (uint32_t)this;
    int32_t esi = (int32_t)cell;
    int32_t ecx = -1;
    int32_t eax;
    int32_t edi = 1;

    eax = 0;
    ecx = ecx - (int32_t)g_mapCellWidth;
    esi = esi + ecx;
    if (((struct ObjUntyped *)(esi))->Map_IsTerrainBlockedWithoutFlags() != 0) {
        return edi;
    }

    do {
        edi = edi + 1;
        eax = -1;
        eax = eax - (int32_t)g_mapCellWidth;
        esi = esi + eax;
    } while (((struct ObjUntyped *)(esi))->Map_IsTerrainBlockedWithoutFlags() == 0);

    return edi;
}

/* 0x42aac0 */
int32_t ObjUntyped::Map_CountUpRightSteps(void)
{
    uint32_t cell = (uint32_t)this;
    int32_t esi;
    esi = (int32_t)cell;
    int32_t edi;
    edi = 1;
    uint16_t ax;
    int32_t ecx;

    ecx = edi;
    ax = g_mapCellWidth;
    ecx = ecx - (int32_t)ax;
    esi = esi + ecx;
    if (((struct ObjUntyped *)(esi))->Map_IsTerrainBlockedWithoutFlags() != 0) {
        goto	done;
    }

    while (1) {
        int32_t edx;
        edx = 0;
        int32_t eax;
        eax = 1;
        ax = g_mapCellWidth;
        edi = edi + 1;
        eax = eax - (int32_t)ax;
        esi = esi + eax;
        ecx = esi;
        if (((struct ObjUntyped *)(ecx))->Map_IsTerrainBlockedWithoutFlags() != 0) {
            break;
        }
    }

done:
    return edi;
}

/* 0x42ab10 */
int32_t ObjUntyped::Map_CountDownLeftSteps(void)
{
    uint32_t cell = (uint32_t)this;
    int32_t eax;
    eax = 0;
    int32_t esi;
    int32_t edi;
    edi = 1;
    int32_t ecx;
    uint16_t cx;

    cx = g_mapCellWidth;
    eax = (int32_t)cx;
    esi = (int32_t)cell + eax * 1 - 0x1;
    ecx = esi;
    eax = ((struct ObjUntyped *)(ecx))->Map_IsTerrainBlockedWithoutFlags();
    if (eax != 0) {
        goto	done;
    }

    do {
        ecx = 0;
        edi = edi + 1;
        cx = g_mapCellWidth;
        esi = esi + (int32_t)cx * 1 - 0x1;
        ecx = esi;
        eax = ((struct ObjUntyped *)(ecx))->Map_IsTerrainBlockedWithoutFlags();
    } while (eax == 0);

done:
    eax = edi;
    return eax;
}

/* 0x42ab50 */
int32_t ObjUntyped::Map_CountDownRightSteps(void)
{
    uint32_t cell = (uint32_t)this;
    int32_t eax;
    eax = 0;
    int32_t esi;
    int32_t edi;
    edi = 1;
    int32_t ecx;
    uint16_t cx;

    cx = g_mapCellWidth;
    eax = (int32_t)cx;
    esi = (int32_t)cell + eax + 1;
    ecx = esi;
    eax = ((struct ObjUntyped *)(ecx))->Map_IsTerrainBlockedWithoutFlags();
    if (eax != 0) {
        goto	done;
    }

    do {
        ecx = 0;
        edi = edi + 1;
        cx = g_mapCellWidth;
        esi = esi + (int32_t)cx + 1;
        ecx = esi;
        eax = ((struct ObjUntyped *)(ecx))->Map_IsTerrainBlockedWithoutFlags();
    } while (eax == 0);

done:
    eax = edi;
    return eax;
}

/* 0x42ab90 */
uint32_t Map_AllocateCellBuffers(void)
{
    uint32_t result;
    uint32_t t0;
    t0 = g_footprintGridStride * g_cellListStride;
    g_mapCellCount = t0;
    if (t0 <= 0x10040) {
        goto	check_buffers_allocated;
    }
    Debug_Break();
check_buffers_allocated:
    if (g_cellBuffersAllocated == 0) {
        goto	allocate_buffers;
    }
    Map_FreeCellBuffers();
allocate_buffers:
    result = (uint32_t)Map_AllocateZeroedCellBuffers();
    g_cellBuffersAllocated = 1;
    return result;
}

/* 0x42abd0 */
uint32_t Map_AllocateZeroedCellBuffers(void)
{
    g_vehicleBlockCells = (unsigned char *)(lib_malloc(g_mapCellCount));
    if (g_vehicleBlockCells == 0) {
        Debug_Break();
        return 0;
    }
    g_neighborSlotMasks = lib_malloc(g_mapCellCount);
    if (g_neighborSlotMasks == 0) {
        Debug_Break();
        return 0;
    }
    g_pathLineFlags = lib_malloc(g_mapCellCount);
    if (g_pathLineFlags == 0) {
        Debug_Break();
        return 0;
    }
    g_cellDirectionFlags = lib_malloc(g_mapCellCount);
    if (g_cellDirectionFlags == 0) {
        Debug_Break();
        return 0;
    }
    {
        uint32_t i = 0;
        if (g_mapCellCount != 0) {
            do {
                i++;
                *(uint8_t *)(i + g_vehicleBlockCells - 1) = 0;
                *(uint8_t *)(i + g_neighborSlotMasks - 1) = 0;
                *(uint8_t *)(i + g_pathLineFlags - 1) = 0;
                *(uint8_t *)(i + g_cellDirectionFlags - 1) = 0;
            } while (i < g_mapCellCount);
        }
    }
    return 0;
}

/* 0x42aca0 */
uint32_t Map_InitCellGrid(void)
{
    uint32_t result;
    g_mapBufferFlag = 1;
    Map_InitNeighborOffsets();
    Map_FillBorderCells();
    result = (uint32_t)Map_MarkBlockedBorders();
    g_skipClearanceUpdate = 0;
    return result;
}

/* 0x42acd0 */
uint32_t Map_InitNeighborOffsets(void)
{
    uint32_t v0 = g_mapCellWidth;
    g_boundarySouthOffset = v0;
    g_boundaryNorthOffset = -v0;
    g_neighborNorthOffset = -v0;
    g_boundaryNorthEastOffset = 1 - v0;
    g_neighborNorthEastOffset = 1 - v0;
    g_outerNeighborNorthOffset = -v0 * 2;
    g_outerNeighborSouthSouthOffset = v0 * 2;
    g_boundarySouthEastOffset = v0 + 1;
    g_outerNeighborNorthNorthEastOffset = -v0 * 2 + 1;
    g_outerNeighborNorthEastEastOffset = -v0 * 2 + 2;
    g_boundaryWestOffset = 0xffffffff;
    g_outerNeighborEastEastNorthOffset = 2 - v0;
    g_outerNeighborEastEastSouthOffset = v0 + 2;
    g_outerNeighborSouthEastEastOffset = (v0 + 1) * 2;
    g_outerNeighborSouthSouthEastOffset = v0 * 2 + 1;
    g_outerNeighborSouthSouthWestOffset = v0 * 2 - 1;
    g_outerNeighborSouthWestWestOffset = v0 * 2 - 2;
    g_outerNeighborWestWestSouthOffset = v0 - 2;
    g_boundaryNorthWestOffset = -1 - v0;
    g_neighborWestOffset = 0xffffffff;
    g_neighborSouthEastOffset = v0 + 1;
    g_neighborNorthWestOffset = -1 - v0;
    g_outerNeighborWestWestNorthOffset = -2 - v0;
    g_outerNeighborNorthNorthWestOffset = -v0 * 2 - 1;
    g_boundarySouthWestOffset = v0 - 1;
    g_neighborSouthWestOffset = v0 - 1;
    g_boundaryEastOffset = 1;
    g_neighborEastOffset = 1;
    g_neighborSouthOffset = v0;
    g_centerCellOffset = 0;
    g_outerNeighborEastEastOffset = 2;
    g_outerNeighborWestWestOffset = 0xfffffffe;
    g_outerNeighborNorthWestWestOffset = (-1 - v0) * 2;
    return 0;
}

/* 0x42ae10 */
uint32_t Map_FillBorderCells(void)
{
    uint32_t count = g_mapCellCount;
    if (count == 0) {
        return 0;
    }
    uint32_t i = 0;
    do {
        uint16_t mod = g_mapCellWidth;
        uint32_t remainder = i % mod;
        uint32_t quotient = i / mod;
        if ((remainder < 5) || ((int32_t)(mod - 5) <= (int32_t)remainder) ||
            (quotient < 5) || ((int32_t)(g_mapCellHeight - 5) <= (int32_t)quotient)) {
            *(uint8_t *)(i + g_terrainBlockCellAddress) = 0x7f;
        }
        ++i;
    } while (i < count);
    return 0;
}

/* 0x42ae70 */
uint32_t Map_MarkBlockedBorders(void)
{
    uint32_t count;
    uint32_t cell;

    count = g_mapCellCount;
    g_pathCellFlagMask = 0xf0;

    cell = 0;
    if (count != 0) {
        do {
            uint32_t width = (uint32_t)g_mapCellWidth;
            uint32_t col = cell % width;
            uint32_t row = cell / width;
            if ((int32_t)col >= 5 && (int32_t)col < (int32_t)(width - 5U) &&
                (int32_t)row >= 5 && (int32_t)row < (int32_t)((uint32_t)g_mapCellHeight - 5U)) {
                ((struct ObjUntyped *)((int32_t)cell))->Map_IsCellBlocked();
                count = g_mapCellCount;
            }
            cell++;
        } while (cell < count);
    }

    cell = 0;
    if (count != 0) {
        do {
            uint32_t width = (uint32_t)g_mapCellWidth;
            uint32_t col = cell % width;
            uint32_t row = cell / width;
            if ((int32_t)col < 5 || (int32_t)col >= (int32_t)(width - 5U) ||
                (int32_t)row < 5 || (int32_t)row >= (int32_t)((uint32_t)g_mapCellHeight - 5U)) {
                uint8_t *flags = (uint8_t *)(uintptr_t)g_cellDirectionFlags;
                flags[cell] |= 1U;
            } else if (((struct ObjUntyped *)((int32_t)cell))->Map_IsTerrainBlockedWithoutFlags() == 0U) {
                ((struct ObjUntyped *)((int32_t)cell))->Map_SetClearanceBits();
                if ((((uint8_t *)(uintptr_t)g_mapCellFlags)[cell] & 1U) != 0U &&
                    ((struct ObjUntyped *)((int32_t)cell))->Map_IsCellBlocked() != 0U) {
                    uint8_t *cells;
                    uint32_t w;

                    cells = (uint8_t *)(uintptr_t)g_terrainBlockCellAddress;
                    w = (uint32_t)g_mapCellWidth;
                    cells[cell - w] += 0x0fU;

                    cells = (uint8_t *)(uintptr_t)g_terrainBlockCellAddress;
                    w = (uint32_t)g_mapCellWidth;
                    cells[cell - w - 1U] += 0x0fU;

                    cells = (uint8_t *)(uintptr_t)g_terrainBlockCellAddress;
                    w = (uint32_t)g_mapCellWidth;
                    cells[cell - w + 1U] += 0x0fU;

                    cells = (uint8_t *)(uintptr_t)g_terrainBlockCellAddress;
                    cells[cell - 1U] += 0x0fU;

                    cells = (uint8_t *)(uintptr_t)g_terrainBlockCellAddress;
                    cells[cell + 1U] += 0x0fU;

                    cells = (uint8_t *)(uintptr_t)g_terrainBlockCellAddress;
                    w = (uint32_t)g_mapCellWidth;
                    cells[cell + w] += 0x0fU;

                    cells = (uint8_t *)(uintptr_t)g_terrainBlockCellAddress;
                    w = (uint32_t)g_mapCellWidth;
                    cells[cell + w - 1U] += 0x0fU;

                    cells = (uint8_t *)(uintptr_t)g_terrainBlockCellAddress;
                    w = (uint32_t)g_mapCellWidth;
                    cells[cell + w + 1U] += 0x0fU;
                }
            }
            count = g_mapCellCount;
            cell++;
        } while (cell < count);
    }

    return count;
}

/* 0x42b040 */
uint32_t Map_FreeCellBuffers(void)
{
    g_cellBuffersAllocated = 0;
    g_skipClearanceUpdate = 1;
    return Map_FreeCellBuffersTail();
}

/* 0x42b060 */
uint32_t Map_FreeCellBuffersTail(void)
{
    if (g_neighborSlotMasks != 0) {
        lib_free((void *)g_neighborSlotMasks);
        g_neighborSlotMasks = 0;
    }
    if (g_vehicleBlockCells != NULL) {
        lib_free(g_vehicleBlockCells);
        g_vehicleBlockCells = NULL;
    }
    if (g_pathLineFlags != 0) {
        lib_free((void *)g_pathLineFlags);
        g_pathLineFlags = 0;
    }
    uint32_t result = g_cellDirectionFlags;
    if (result != 0) {
        result = lib_free((void *)g_cellDirectionFlags);
        g_cellDirectionFlags = 0;
    }
    return result;
}

typedef uint32_t (AM_FASTCALL *CellTestFn42b0d0)(uint32_t cell);

/* 0x42b0d0 */
void AM_FASTCALL Path_BuildWaypoints(uint32_t id, uint32_t flags, uint32_t from, uint32_t to, struct PathResult *result, uint32_t arg4)
{

    uint32_t buffer[0x30d48 / sizeof(uint32_t)];
    uint32_t goal_pos;
    goal_pos = to;

    Path_ConfigureCellTest(flags, (int32_t)id);
    result->point_count = 0;
    int32_t width;
    width = g_mapCellWidth;
    g_ignoreGoalMargin = 0;
    int32_t start;
    start = ((int16_t)(from >> 16) >> 4) * width + ((int16_t)from >> 4);
    int32_t goal;
    goal = ((int16_t)(to >> 16) >> 4) * width + ((int16_t)to >> 4);
    g_ignoreStartMargin = 0;

    if (((struct ObjUntyped *)(start))->Grid_IsCellInEdgeMargin() != 0)
        g_ignoreGoalMargin = 1;
    if (((struct ObjUntyped *)(goal))->Grid_IsCellInEdgeMargin() != 0)
        g_ignoreStartMargin = 1;

    g_pathSearchMode = (uint8_t)(~flags & 1);
    if ((flags & 1) != 0 && (g_directionFlagCells[start] & 8) == 0)
        g_pathMarginMode = 1;

    if (Map_AreCellsAdjacent(start, goal) != 0) {
        result->point_count = 2;
        result->start = from;
        result->destination = to;
        goto	done;
    }

    g_routingObject = (uint32_t)(uintptr_t)((struct ObjUntyped *)((int32_t)id))->ObjectId_Find();
    if (g_terrainBlockCells[start] >= 15 && (g_directionFlagCells[start] & (uint8_t)g_pathCellFlagMask) == 0)
        goto	done;

    if (((CellTestFn42b0d0)(uintptr_t)g_cellTestCallback)(goal) != 0) {
        uint32_t object;
        object = g_routingObject;
        if (object == 0)
            goto	done;

        goal = (int32_t)Map_FindCellInSquareRings(object, goal, 10, &ObjUntyped::Grid_GetUnblockedCell);
        if (goal == 0)
            goto	done;
        goal_pos = ((struct ObjUntyped *)(goal))->Grid_GetCellCenter();
    }

    if (Path_TraceCells(start, goal, buffer, flags) != 0) {
        Path_SearchCellChain(start, goal, flags, buffer);
        Path_WriteCellCenters(buffer, result, (int32_t)arg4, from, goal_pos, flags);
    }

done:
    g_pathMarginMode = 0;
    g_ignoreGoalMargin = 0;
    g_ignoreStartMargin = 0;
}

/* 0x42b2a0 */
int32_t AM_FASTCALL Path_TraceCells(uint32_t start, uint32_t end, uint32_t *output, uint32_t flags)
{
    struct LineBuffer {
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

    Map_TraceCellSupercover(start, end, (struct PathLine *)&line);
    count = (uint32_t)line.count;
    if ((int32_t)count >= 1) {
        for (index = 0; index < count; ++index)
            AM_AT(uint8_t, line.cells[index] + g_pathLineFlags) |= 1;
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
            callback_result = (*(CellTest const volatile *)(void *)&g_cellTestCallback)(
                line.cells[callback_index - 1]);
            if (callback_result != 0) {
                callback_write = (uint32_t *)(uintptr_t)Path_FindBestCells(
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
            AM_AT(uint8_t, line.cells[index] + g_pathLineFlags) &= 0xfe;
    }
    return (int32_t)output[0];
}

typedef uint32_t (*CellTestFunction)(uint32_t cell);

/* 0x42b3c0 */
uint32_t AM_FASTCALL Path_FindBestCells(uint32_t *path, int32_t *cells, int32_t idx, uint32_t target, uint32_t *out, uint8_t flags)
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

    Path_FindCellList(path[idx - 1], path[idx], cells);
    count = cells[0];
    cells[0] = 30000;
    last = count - 1;
    cell_flags = (const uint8_t *)g_pathLineFlags;
    for (i = last; i > 1; i--) {
        if (cell_flags[(uint32_t)cells[i]] & 1) {
            int32_t score = Map_ApproximateCellDistance((uint32_t)cells[i], target);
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
            if ((((struct ObjUntyped *)(cell))->*am_pmf_at((const void *)(g_cellTestCallback), (uint32_t (ObjUntyped::**)(void))0))() != 0)
                break;
            if (flags & 4)
                *++out = cell;
        }
        if (i < best) {
            out = out_start;
            for (j = last; j > best; j--) {
                cell = (uint32_t)cells[j];
                if ((((struct ObjUntyped *)(cell))->*am_pmf_at((const void *)(g_cellTestCallback), (uint32_t (ObjUntyped::**)(void))0))() != 0)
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
            if ((((struct ObjUntyped *)(cell))->*am_pmf_at((const void *)(g_cellTestCallback), (uint32_t (ObjUntyped::**)(void))0))() != 0)
                break;
            if (flags & 4)
                *++out = cell;
        }
        if (j > best) {
            out = out_start;
            for (i = 1; i < best; i++) {
                cell = (uint32_t)cells[i];
                if ((((struct ObjUntyped *)(cell))->*am_pmf_at((const void *)(g_cellTestCallback), (uint32_t (ObjUntyped::**)(void))0))() != 0)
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
void AM_FASTCALL Path_WriteCellCenters(void *path, void *centers_out, int32_t max_count, uint32_t start_point, uint32_t end_point, uint32_t flags)
{

    uint32_t *src = (uint32_t *)path;
    uint32_t *dst = (uint32_t *)centers_out;

    Path_RemoveRepeatedSteps(flags, src);
    dst[1] = start_point;

    int32_t count = (int32_t)src[0];
    if (count >= max_count) {
        count = max_count;
    }

    if (count > 2) {
        for (int32_t i = 2; i < count; i++) {
            dst[i] = ((struct ObjUntyped *)(src[i]))->Grid_GetCellCenter();
        }
    }

    dst[count] = end_point;
    *(uint16_t *)dst = (uint16_t)count;
}

/* 0x42b670 */
void __fastcall Path_RemoveRepeatedSteps(uint32_t flags, void *path_buf)
{
    int32_t *path = (int32_t *)path_buf;
    int32_t count;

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
uint32_t ObjUntyped::Grid_GetUnblockedCell(void)
{
    uint32_t self_ = (uint32_t)this;
    uint32_t var1;

    var1 = (((struct ObjUntyped *)(self_))->*am_pmf_at((const void *)(g_cellTestCallback), (uint32_t (ObjUntyped::**)(void))0))();
    return (var1 == 0) ? self_ : 0;
}

/* 0x42b730 */
uint32_t Map_EnableCellSearch(void)
{
    if (g_mapBufferFlag != 1) {
        if (g_cellBuffersAllocated != 0) {
            g_mapBufferFlag = 1;
        }
    }
    return 1;
}

/* 0x42b750 */
void AM_FASTCALL Path_FindCellList(uint32_t start_cell, uint32_t blocked_cell, int32_t *out)
{
    uint32_t *dir_offsets = &g_boundaryNorthOffset;
    const int32_t *next_dir_table = (const int32_t *)g_boundaryTurnTable;
    int32_t *ptr = out;
    uint32_t cur_cell = start_cell;
    uint32_t diff = blocked_cell - start_cell;
    uint32_t steps_left = 0xc332u;
    int32_t dir = 0;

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
        if (((struct ObjUntyped *)(next_cell))->Path_IsCellRejected() == 0u) {
            continue;
        }

        width = g_mapCellWidth;
        step = next_cell - cur_cell;
        neg_width = 0u - width;
        if (step == neg_width + 1u || step == neg_width - 1u ||
            step == width - 1u || step == width + 1u) {
            uint32_t corner_cell = dir_offsets[dir + 1] + cur_cell;
            if (((struct ObjUntyped *)(corner_cell))->Path_IsCellRejected() != 0u) {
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

typedef uint32_t (*CellTestFn)(uint32_t cell);

/* 0x42b890 */
uint32_t ObjUntyped::Path_IsCellRejected(void)
{
    uint32_t cell = (uint32_t)this;
    uint32_t map_width;
    uint32_t column;
    uint32_t row;
    uint32_t edge;

    map_width = g_mapCellWidth;
    column = cell % map_width;
    edge = 0;
    if ((int32_t)column < 5 || (int32_t)column >= (int32_t)(map_width - 5))
        edge = 1;

    row = cell / map_width;
    if ((int32_t)row < 5 || (int32_t)row >= (int32_t)g_mapCellHeight - 5)
        return 1;
    if ((((struct ObjUntyped *)(cell))->*am_pmf_at((const void *)(g_cellTestCallback), (uint32_t (ObjUntyped::**)(void))0))() == 0)
        return 1;
    return edge;
}

/* 0x42b8f0 */
uint32_t ObjUntyped::Map_SetDebugModeAndEnableCellSearch(void)
{
    uint32_t val = (uint32_t)this;

    g_mapDebugMode = val;
    g_mapBufferFlag = 0;
    return Map_EnableCellSearch();
}

/* 0x42b910 */
int32_t AM_FASTCALL Map_ApproximateCellDistance(uint32_t first_cell, uint32_t second_cell)
{
    uint16_t divisor = g_mapCellWidth;
    uint32_t ecx = first_cell;
    uint32_t edx = second_cell;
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
void AM_FASTCALL Path_SearchCellChain(uint32_t from, uint32_t to, uint32_t unused, uint32_t *out)
{
    struct PathSearchCell *const recs = (struct PathSearchCell *)g_pathSearchCells;
    uint32_t *const open = (uint32_t *)g_pathOpenBuckets;
    uint32_t width = g_mapCellWidth;
    uint32_t dx, dy, stamp;
    uint32_t *cur;
    uint32_t cell, prev, next;
    uint32_t *dst;

    (void)unused;
    g_currentPathBucket = (uint32_t)(uintptr_t)open;
    g_pathGoalCell = to;
    dx = from % width - to % width;
    dy = from / width - to / width;
    if ((int32_t)dx < 0)
        dx = 0u - dx;
    if ((int32_t)dy < 0)
        dy = 0u - dy;
    g_pathStartHeuristic = dy + dx;
    stamp = g_pathVisitStamp + 1;
    g_lowestPathBucket = 0xfa0;
    g_queuedNeighborCount = 0;
    g_highestPathBucket = 0;
    g_pathVisitStamp = stamp;
    recs[from].visit_stamp = stamp;
    recs[from].cost = 0;
    recs[from].bucket_next = 0;
    recs[from].parent_cell = 0;
    recs[from].bucket_index = (uint16_t)g_pathStartHeuristic;
    cur = (uint32_t *)(uintptr_t)g_currentPathBucket;
    *cur = from;
    cur = (uint32_t *)(uintptr_t)g_currentPathBucket;
    while ((uint32_t)(uintptr_t)cur <= g_pathBucketLimit) {
        g_pathCurrentCell = *cur;
        if (g_pathCurrentCell != 0) {
            Path_ExpandNeighbors();
            cur = (uint32_t *)(uintptr_t)g_currentPathBucket;
            if (recs[to].visit_stamp == g_pathVisitStamp)
                break;
        } else {
            cur++;
            g_currentPathBucket = (uint32_t)(uintptr_t)cur;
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
void Path_ExpandNeighbors(void)
{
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
    volatile uint32_t *const current_record = &g_currentPathSearchCell;
    volatile uint32_t *const neighbor = &g_pathNeighborCell;
    volatile struct PathSearchCell *record =
        (volatile struct PathSearchCell *)((uintptr_t)g_pathSearchCells + (g_pathCurrentCell << 4));
    *current_record = (uintptr_t)record;
    uint32_t link = record->bucket_next;
    uint32_t cost = record->cost;

    AM_AT(volatile uint32_t, g_currentPathBucket) = link;
    record = (volatile struct PathSearchCell *)(uintptr_t)*current_record;
    ((volatile struct PathSearchCell *)g_pathSearchCells)[link].bucket_previous = 0;
    record->bucket_next = 0;

    uint32_t cell = (*(volatile uint32_t *)am_addr_0x608428);
    record = (volatile struct PathSearchCell *)(uintptr_t)*current_record;
    *neighbor = cell;
    uint32_t delta = cell - record->parent_cell;
    uint32_t width = g_mapCellWidth;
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
    ((struct ObjUntyped *)(cost))->Path_QueueNeighbor();
    for (unsigned int i = 0; i < sizeof(steps[0]); ++i) {
        switch (steps[order][i]) {
        case LEFT:
            --*neighbor;
            break;
        case RIGHT:
            ++*neighbor;
            break;
        case UP:
            *neighbor -= g_mapCellWidth;
            break;
        case DOWN:
            *neighbor += g_mapCellWidth;
            break;
        }
        ((struct ObjUntyped *)(cost))->Path_QueueNeighbor();
    }
}

typedef uint32_t (*CellTestFn42c170)(uint32_t cell);

/* 0x42c170 */
void ObjUntyped::Path_QueueNeighbor(void)
{
    uint32_t cost = (uint32_t)this;
    struct PathSearchCell *records = (struct PathSearchCell *)g_pathSearchCells;
    uint32_t *buckets = (uint32_t *)g_pathOpenBuckets;
    struct PathSearchCell *rec;
    uint32_t record_cell;
    uint32_t cell;
    uint32_t width;
    int32_t dx, dy, h, bucket;
    uint8_t flags;
    uint32_t *head;

    if ((((struct ObjUntyped *)(g_pathNeighborCell))->*am_pmf_at((const void *)(g_cellTestCallback), (uint32_t (ObjUntyped::**)(void))0))() != 0)
        return;
    record_cell = g_pathNeighborCell;
    rec = &records[record_cell];
    if (rec->visit_stamp == g_pathVisitStamp)
        return;
    cell = record_cell;
    if (g_pathQueueDebug != 0) {
        ((struct ObjUntyped *)(cell))->Map_DrawCellMarker();
        cell = g_pathNeighborCell;
    }
    width = g_mapCellWidth;
    dx = (int32_t)(cell % width - g_pathGoalCell % width);
    dy = (int32_t)(cell / width - g_pathGoalCell / width);
    if (dx < 0)
        dx = -dx;
    if (dy < 0)
        dy = -dy;
    h = dy + dx;
    h += h >> 1;
    flags = g_directionFlagCells[cell];
    if ((flags & 2) == 0 && g_pathSearchMode == 0)
        h += 50;
    if ((flags & 8) == 0) {
        if (g_pathSearchMode == 0)
            h += 100;
        else
            h += 10;
    }
    if (g_pathMarginMode != 0 && (flags & 8) != 0)
        g_pathMarginMode = 0;
    rec->heuristic = (uint16_t)(h + 1);
    g_queuedNeighborCount++;
    rec->visit_stamp = g_pathVisitStamp;
    rec->parent_cell = (uint16_t)g_pathCurrentCell;
    rec->cost = (uint16_t)(cost + 1);
    if ((flags & 2) == 0 && g_pathSearchMode == 0)
        rec->cost = (uint16_t)(cost + 1 + 50);
    bucket = ((h - (int32_t)g_pathStartHeuristic + rec->cost) >> 2) + 3000;
    if (bucket > (int32_t)g_highestPathBucket)
        g_highestPathBucket = (uint32_t)bucket;
    if (bucket < (int32_t)g_lowestPathBucket)
        g_lowestPathBucket = (uint32_t)bucket;
    if (bucket > 4000)
        bucket = 4000;
    else if (bucket < 0)
        bucket = 0;
    rec->bucket_index = (uint16_t)bucket;
    head = &buckets[bucket];
    records[*head].bucket_previous = (uint16_t)g_pathNeighborCell;
    rec->bucket_next = (uint16_t)*head;
    rec->bucket_previous = 0;
    *head = g_pathNeighborCell;
    if ((uint32_t)(uintptr_t)head < g_currentPathBucket)
        g_currentPathBucket = (uint32_t)(uintptr_t)head;
}

/* 0x42c330 */
uint32_t AM_FASTCALL Map_SetCellDirectionBit(int32_t cell, int32_t direction)
{
    if (direction == -1) {
        *(uint8_t *)(cell + g_cellDirectionFlags) |= 0xf0;
    } else {
        uint8_t *addr = (uint8_t *)(cell + g_cellDirectionFlags);
        *addr |= (uint8_t)(0x10 << (direction & 0x1f));
    }
    return g_cellDirectionFlags;
}

/* 0x42c370 */
uint32_t AM_FASTCALL Path_ConfigureCellTest(uint32_t path_flags, int32_t object_id)
{
    g_cellTestCallback = (uint32_t)(uintptr_t)am_fnaddr_of(&ObjUntyped::Grid_IsCellInMargin);
    if ((path_flags & 0x1e00u) == 0)
        g_cellTestCallback = (uint32_t)(uintptr_t)am_fnaddr_of(&ObjUntyped::Path_IsCellBlocked);

    uint32_t selector = ((uint32_t)object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U;
    if (selector == 0) {
        g_pathCellFlagMask = 0xf0;
        return 0;
    }

    uint32_t mask = 0x10u << (selector - 1);
    g_pathCellFlagMask = mask;
    return mask;
}

/* 0x42c3f0 */
uint32_t ObjUntyped::Grid_IsCellInMargin(void)
{
    uint32_t cell = (uint32_t)this;
    uint32_t esi;
    esi = cell;
    uint32_t eax;
    uint32_t edx;
    uint8_t al;
    uint8_t cl;
    uint8_t dl;

    eax = esi;
    edx = 0;
    uint16_t cx;
    cx = g_mapCellWidth;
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
    cx2 = g_mapCellHeight;
    uint32_t max_quotient;
    max_quotient = (uint32_t)cx2 - 5U;
    if (eax >= max_quotient) goto	L_exit_true;

    al = g_ignoreStartMargin;
    if (al != 0) goto	skip_edge_margin_test;
    al = g_ignoreGoalMargin;
    if (al != 0) goto	skip_edge_margin_test;
    eax = ((struct ObjUntyped *)(esi))->Grid_IsCellInEdgeMargin();
    if (eax != 0) goto	L_exit_true;

skip_edge_margin_test:
    edx = g_neighborSlotMasks;
    al = g_pathCellFlagMask;
    if ((*(uint8_t *)(esi + edx) & al) != 0) goto	L_exit_true;

    edx = g_cellDirectionFlags;
    cl = *(uint8_t *)(esi + edx);
    if ((cl & 8) == 0) {
        dl = g_pathMarginMode;
        if (dl == 0) goto	L_exit_true;
    }

    edx = g_terrainBlockCellAddress;
    if ((*(uint8_t *)(esi + edx) & 0xf) < 0xf) {
        return 0;
    }
    eax = (cl & g_pathCellFlagMask) != 0;
    eax = -eax;
    eax = eax - (eax >> 31);
    return eax;

L_exit_true:
    return 1;
}

/* 0x42c4a0 */
int32_t AM_FASTCALL Map_TraceCellSupercover(uint32_t start, uint32_t end, struct PathLine *line)
{
    typedef uint32_t (AM_FASTCALL *CellTest)(uint32_t);
    CellTest const volatile *test = (CellTest const volatile *)(void *)&g_cellTestCallback;
    const volatile uint16_t *map_width = &g_mapCellWidth;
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
        Debug_Break();
    }
    line->count = (int32_t)count;
    return line->count;
}

/* 0x42c790 */
uint32_t AM_FASTCALL Map_SetNeighborSlotBits(int32_t cell, int32_t direction)
{
    if (direction != -1) {
        uint32_t mask = 0x10 << (direction & 0x1f);
        uint8_t *base = (uint8_t *)g_neighborSlotMasks;
        uint16_t offset = g_mapCellWidth;

        base[cell] |= mask;
        base[cell - 1] |= mask;
        base[cell + 1] |= mask;

        base[cell - offset] |= mask;
        base[cell + offset] |= mask;
        base[cell - offset - 1] |= mask;
        base[cell - offset + 1] |= mask;
        base[cell + offset - 1] |= mask;
        base[cell + offset + 1] |= mask;
    }
    return 0;
}

/* 0x42c880 */
uint32_t ObjUntyped::Map_RefreshNeighborSlotMasks(void)
{
    uint32_t cell = (uint32_t)this;
    uint32_t esi = cell;
    ((struct ObjUntyped *)(esi))->Map_RefreshCellSlotMask();
    ((struct ObjUntyped *)(esi - 1))->Map_RefreshCellSlotMask();
    ((struct ObjUntyped *)(esi + 1))->Map_RefreshCellSlotMask();
    ((struct ObjUntyped *)(esi - g_mapCellWidth))->Map_RefreshCellSlotMask();
    ((struct ObjUntyped *)(esi + g_mapCellWidth))->Map_RefreshCellSlotMask();
    ((struct ObjUntyped *)(esi - g_mapCellWidth - 1))->Map_RefreshCellSlotMask();
    ((struct ObjUntyped *)(esi - g_mapCellWidth + 1))->Map_RefreshCellSlotMask();
    ((struct ObjUntyped *)(esi + g_mapCellWidth - 1))->Map_RefreshCellSlotMask();
    return (uint32_t)((struct ObjUntyped *)(esi + g_mapCellWidth + 1))->Map_RefreshCellSlotMask();
}

/* 0x42c910 */
uint32_t ObjUntyped::Map_RefreshCellSlotMask(void)
{
    int32_t tile_idx = (int32_t)this;
    uint32_t v1 = ((struct ObjUntyped *)(tile_idx))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t v2 = ((struct ObjUntyped *)(tile_idx - 1))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t v3 = ((struct ObjUntyped *)(tile_idx + 1))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t v4 = ((struct ObjUntyped *)(tile_idx - g_mapCellWidth))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t v5 = ((struct ObjUntyped *)(tile_idx + g_mapCellWidth))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t v6 = ((struct ObjUntyped *)(tile_idx - g_mapCellWidth - 1))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t v7 = ((struct ObjUntyped *)(tile_idx - g_mapCellWidth + 1))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t v8 = ((struct ObjUntyped *)(g_mapCellWidth + tile_idx - 1))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t v9 = ((struct ObjUntyped *)(g_mapCellWidth + tile_idx + 1))->Grid_MaskOfSlotsWithMatchingObjectsAtCell();
    uint32_t result = v1 | v2 | v3 | v4 | v5 | v6 | v7 | v8 | v9;
    *(uint8_t *)(tile_idx + g_neighborSlotMasks) = (uint8_t)result;
    return result;
}

/* 0x42c9c0 */
uint32_t ObjUntyped::Grid_MaskOfSlotsWithMatchingObjectsAtCell(void)
{
    uint32_t tile_idx = (uint32_t)this;
    uint32_t result = 0;
    uint32_t cell_center = ((struct ObjUntyped *)(tile_idx))->Grid_GetCellCenter();
    struct Sarge *record =
        (struct Sarge *)(uintptr_t)((struct ObjUntyped *)((int16_t *)&cell_center))->Grid_CollectPointHits();

    while (record != 0) {
        if (((record->object_id >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK_U) == 9U &&
            record->type == 9 &&
            record->subtype == 11 &&
            record->army_index != 0xffU &&
            Point_AreEqual(cell_center, record->position) != 0) {
            result |= 0x10U << (record->army_index & 0x1fU);
        }
        record = (struct Sarge *)(uintptr_t)record->next_hit;
    }

    return result;
}

/* 0x42ca40 */
uint32_t AM_STDCALL Nop_Ret4(uint32_t unknown_returned_argument)
{
    return unknown_returned_argument;
}

/* 0x42ca50 */
uint32_t AM_FASTCALL Map_AreCellsAdjacent(uint32_t first_cell, uint32_t second_cell)
{
    uint16_t divisor = g_mapCellWidth;
    uint32_t ecx = first_cell;
    uint32_t edx = second_cell;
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
