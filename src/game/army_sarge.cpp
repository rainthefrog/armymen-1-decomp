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
#include "army.h"

/* 0x4468c0 */
uint32_t ObjUntyped::Army_InitSarge(void)
{
    int32_t army_index = (int32_t)this;
    struct Sarge *obj = NULL;
    uint32_t army_type;

    if (army_index != -1 && g_armies[army_index].active != 0) {
        obj = &Army_Get(army_index)->sarge;
    }

    memset(obj, 0, 0xc2 * sizeof(uint32_t));
    Object_SetPackedId(obj, (uint32_t)army_index, 5, 0, 0);

    army_type = ((struct ObjUntyped *)((uint32_t)army_index))->Army_GetSlotMapping();
    if ((army_type & 0xffff) == 0) {
        Object_SetName((int32_t)(uintptr_t)obj, (char *)g_greenSargeName);
        obj->idle_action = 0xc;
        return 0;
    }

    army_type = ((struct ObjUntyped *)((uint32_t)army_index))->Army_GetSlotMapping();
    if ((army_type & 0xffff) == 1) {
        Object_SetName((int32_t)(uintptr_t)obj, (char *)g_tanSargeName);
        obj->idle_action = 0xc;
        return 0;
    }

    army_type = ((struct ObjUntyped *)((uint32_t)army_index))->Army_GetSlotMapping();
    if ((army_type & 0xffff) == 2) {
        Object_SetName((int32_t)(uintptr_t)obj, (char *)g_blueSargeName);
        obj->idle_action = 0xc;
        return 0;
    }

    army_type = ((struct ObjUntyped *)((uint32_t)army_index))->Army_GetSlotMapping();
    if ((army_type & 0xffff) == 3) {
        Object_SetName((int32_t)(uintptr_t)obj, (char *)g_graySargeName);
    }
    obj->idle_action = 0xc;
    return 0;
}

/* 0x4469b0 */
uint32_t AM_FASTCALL Map_IsCellInBoundsAndClear(int32_t cell_x, int32_t cell_y)
{
    int x;
    x = cell_x;
    int y;
    y = cell_y;
    uint16_t map_width;
    uint16_t map_height;

    if (x < 0) goto	L_false;
    if (y < 0) goto	L_false;

    map_width = g_mapCellWidth;
    if (x >= map_width) goto	L_false;

    map_height = g_mapCellHeight;
    if (y >= map_height) goto	L_false;

    if (((struct ObjUntyped *)(x + y * map_width))->Map_IsCellBlocked() == 0) {
        return 1;
    }

L_false:
    return 0;
}

/* 0x4469f0 */
uint32_t ObjUntyped::Map_GetClearNeighborMask(void)
{
    uint32_t cell_index = (uint32_t)this;
    uint16_t map_width = g_mapCellWidth;
    uint32_t row_index = cell_index / map_width;
    uint32_t column_index = cell_index % map_width;
    int32_t cell_x = (int32_t)column_index;
    int32_t cell_y = (int32_t)row_index;
    int32_t previous_row = cell_y - 1;
    int32_t next_row = cell_y + 1;
    uint32_t neighbour_mask = 0;

    if (Map_IsCellInBoundsAndClear(cell_x, previous_row))
        neighbour_mask |= 0x01;
    if (Map_IsCellInBoundsAndClear(cell_x - 1, previous_row))
        neighbour_mask |= 0x02;
    if (Map_IsCellInBoundsAndClear(cell_x - 1, cell_y))
        neighbour_mask |= 0x04;
    if (Map_IsCellInBoundsAndClear(cell_x - 1, next_row))
        neighbour_mask |= 0x08;
    if (Map_IsCellInBoundsAndClear(cell_x, next_row))
        neighbour_mask |= 0x10;
    ++cell_x;
    if (Map_IsCellInBoundsAndClear(cell_x, next_row))
        neighbour_mask |= 0x20;
    if (Map_IsCellInBoundsAndClear(cell_x, cell_y))
        neighbour_mask |= 0x40;
    if (Map_IsCellInBoundsAndClear(cell_x, previous_row))
        neighbour_mask |= 0x80;

    return neighbour_mask;
}

/* 0x446ad0 */
uint32_t AM_FASTCALL Map_IsPointBlockedForUnit(struct Sarge *unit, struct Sarge *ignored_object, uint32_t packed_point)
{
    int16_t *point_coords = (int16_t *)&packed_point;
    int32_t cell_index;
    int32_t cell_weight;
    int32_t object_type;
    uint8_t cell_flags;

    if (Rect_ContainsPoint(&g_movementBounds, &packed_point) == 0) {
        return 1;
    }

    cell_index = (int32_t)(point_coords[1] >> 4) * (int32_t)g_mapCellWidth + (int32_t)(point_coords[0] >> 4);

    if (unit->alternate_action_mode != 0) {
        return ((struct ObjUntyped *)(cell_index))->Map_IsCellBlocked();
    }

    cell_flags = ((uint8_t *)(uintptr_t)g_mapCellFlags)[cell_index];
    cell_weight = ((uint32_t)cell_flags >> 2) & 0x10;

    if ((uint32_t)(uintptr_t)ignored_object == 0xffffffffu) {
        ignored_object = (struct Sarge *)(uintptr_t)((struct ObjUntyped *)(point_coords))->Grid_CollectPointHits();
    }

    while (ignored_object != NULL) {
        object_type = (int32_t)OBJID_TYPE((uint32_t)ignored_object->object_id);
        switch (object_type) {
        case OBJ_TYPE_VEHICLE:
        case OBJ_TYPE_10:
            cell_weight += 0x10;
            break;
        case OBJ_TYPE_7:
        case OBJ_TYPE_8:
        case OBJ_TYPE_9:
            cell_weight += ignored_object->hit_weight;
            break;
        default:
            break;
        }
        ignored_object = (struct Sarge *)(uintptr_t)ignored_object->next_hit;
    }

    return (uint32_t)(cell_weight >= 0xf);
}

/* 0x446bb0 */
uint32_t ObjUntyped::Map_DrawBlockedPixels(void)
{
    uint32_t saved_ecx = (uint32_t)this;

    (void)saved_ecx;
    if (Surface_TryLockBack() == 0) {
        return 0;
    }

    const RECT *viewport = &g_viewportBounds;
    int32_t map_width = (int32_t)((uint32_t)viewport->right - (uint32_t)viewport->left);
    g_backColorIndex = 0xff;
    for (int32_t x = 0; x < map_width; ++x) {
        for (int32_t y = 0;
             y < (int32_t)((uint32_t)viewport->bottom - (uint32_t)viewport->top);
             ++y) {
            struct Point16 point = {(uint16_t)x, (uint16_t)y};
            ((struct Point16 *)(&point))->Point_AddViewportOrigin();

            struct Sarge *obj = NULL;
            if (g_armies[0].active != 0) {
                obj = &Army_Get(0)->sarge;
            }

            uint32_t point_xy = (uint32_t)(uint16_t)point.x |
                                ((uint32_t)(uint16_t)point.y << 16);
            if (Map_IsPointBlockedForUnit(obj, (struct Sarge *)(intptr_t)-1,
                                                point_xy) != 0) {
                Surface_PlotBackIndex(x, y);
            }
        }
        map_width = (int32_t)((uint32_t)viewport->right - (uint32_t)viewport->left);
    }
    return Surface_UnlockBackIfLocked();
}

static int32_t alternate_direction(int32_t i, int32_t base)
{
    int32_t step = (i & 1) ? 15 - (i >> 1) : (i >> 1) + 1;
    int32_t v = (step << 4) + base;
    int32_t s = v >> 31;
    return ((((v ^ s) - s) & 0xff) ^ s) - s;
}

/* 0x446c70 */
uint32_t AM_FASTCALL Sarge_UpdateMovement(struct Sarge *sarge, uint32_t unused_edx)
{
    struct ActionState * obj;
    obj = sarge->action_state;
    uint32_t r;
    r = 0;
    int32_t state, a, b, c;
    uint32_t p, local;
    int32_t i;

    if (obj == NULL)
        return Object_SetPositionAndNotifyCellChange((uint32_t)(uintptr_t)sarge, (uint32_t)(uintptr_t)&sarge->position);

    if (sarge->countdown_ms > 0) {
        int32_t t;
        t = sarge->countdown_ms - (int32_t)g_game->frame_delta_ms;
        sarge->countdown_ms = t;
        if (t < 0)
            sarge->countdown_ms = 0;
    }

    state = sarge->action;
    int busy;
    busy = 0;
    if (state >= 15) {
        if (state <= 17) {
            if (ActionState_HasCompletedSequence(state, obj) != 0)
                busy = 1;
        } else if (state == 20) {
            busy = 1;
        }
    }

    if (busy) {
        if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1((int32_t)sarge->object_id) - 1))->Army_IsLocallyControlled() == 0)
            return r;
        return ((struct Sarge *)(sarge))->Object_ReleaseKilledUnit();
    }

    state = sarge->action;
    if (state == 22) {
        if (sarge->vehicle != NULL) {
            Object_SetPositionAndNotifyCellChange((uint32_t)(uintptr_t)sarge, (uint32_t)(uintptr_t)&sarge->vehicle->packed_point);
            ((struct ActionState *)(sarge->action_state))->SetSpritePosition(sarge->position);
            Sarge_UpdateVehicleAudio();
        } else {
            Object_SetPositionAndNotifyCellChange((uint32_t)(uintptr_t)sarge, (uint32_t)(uintptr_t)&sarge->position);
        }
        return ActionState_SetAction(sarge->action, sarge->idle_action, sarge->move_heading, 1, (struct ActionState *)((int32_t)(intptr_t)obj));
    }

    int move;
    move = 1;
    int32_t m_state, m_x, m_dir;
    if (state >= 15 && state <= 17) {
        m_state = state; m_x = sarge->idle_action; m_dir = sarge->move_heading;
    } else if (sarge->alternate_action_mode != 0) {
        uint32_t v;
        v = ActionState_ProjectPosition(sarge->action, 12, sarge->move_heading, 0, obj);
        int16_t di;
        di = (int16_t)v;
        int16_t bp;
        bp = (int16_t)(v >> 16);
        if (Army_FindItemAtCell((uint32_t)(int32_t)(di >> 4), (uint32_t)(int32_t)(bp >> 4)) != 0) {
            if ((uint16_t)di != sarge->point_x || (uint16_t)bp != sarge->position_y)
                sarge->action = 19;
        }
        if (((struct ObjUntyped *)((int32_t)(int16_t)(bp >> 4) * (int32_t)g_mapCellWidth + (int32_t)(int16_t)(di >> 4)))->Map_IsCellBlocked() != 0)
            sarge->action = 19;
        m_state = sarge->action; m_x = 12; m_dir = sarge->move_heading;
    } else {
        uint32_t e;
        e = Map_IsPointBlockedForUnit(sarge, (struct Sarge *)((void *)-1), sarge->position);
        int done;
        done = 0;
        move = 1;
        if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1((int32_t)sarge->object_id) - 1))->Army_IsLocallyControlled() != 0 &&
            sarge->heading != sarge->move_heading) {
            p = ActionState_ProjectPosition(sarge->action, sarge->idle_action, sarge->heading, 1, obj);
            if (Map_IsPointBlockedForUnit((struct Sarge *)((int32_t)(intptr_t)sarge), (struct Sarge *)((void *)-1), p) == 0) {
                p = ActionState_ProjectPosition(sarge->action, sarge->idle_action, sarge->heading, 0, obj);
                if (Map_IsPointBlockedForUnit((struct Sarge *)((int32_t)(intptr_t)sarge), (struct Sarge *)((void *)-1), p) == 0) {
                    sarge->move_heading = sarge->heading;
                    done = 1;
                }
            }
        }
        if (!done) {
            int jump_to_82;
            jump_to_82 = 0;
            if (g_movementOverride != 0 || e != 0) {
                local = ActionState_ProjectPosition(sarge->action, sarge->idle_action, sarge->move_heading, 1, obj);
                if (Rect_ContainsPoint(&g_movementBounds, &local) != 0)
                    jump_to_82 = 1;
            }
            if (!jump_to_82) {
                p = ActionState_ProjectPosition(sarge->action, sarge->idle_action, sarge->move_heading, 0, obj);
                if (Map_IsPointBlockedForUnit((struct Sarge *)((int32_t)(intptr_t)sarge), (struct Sarge *)((void *)-1), p) != 0) {
                    b = sarge->idle_action;
                    a = sarge->action;
                    c = sarge->move_heading;
                    sarge->action = 19;
                    ActionState_SetAction(19, b, c, 1, (struct ActionState *)((int32_t)(intptr_t)obj));
                    int direction_found;
                    direction_found = 0;
                    int32_t dir;
                    dir = 0;
                    for (i = 0; i < 4; i++) {
                        dir = alternate_direction(i, c);
                        p = ActionState_ProjectPosition(a, b, dir, 1, obj);
                        if (Map_IsPointBlockedForUnit((struct Sarge *)((int32_t)(intptr_t)sarge), (struct Sarge *)((void *)-1), p) == 0) {
                            p = ActionState_ProjectPosition(a, b, dir, 0, obj);
                            if (Map_IsPointBlockedForUnit((struct Sarge *)((int32_t)(intptr_t)sarge), (struct Sarge *)((void *)-1), p) == 0) {
                                direction_found = 1;
                                break;
                            }
                        }
                    }
                    if (direction_found) {
                        sarge->move_heading = dir;
                        sarge->action = a;
                        sarge->idle_action = b;
                        ActionState_SetAction(a, b, dir, 1, (struct ActionState *)((int32_t)(intptr_t)obj));
                    }
                    move = 0;
                    goto	tail;
                }
                p = ActionState_ProjectPosition(sarge->action, sarge->idle_action, sarge->move_heading, 1, obj);
                if (Map_IsPointBlockedForUnit((struct Sarge *)((int32_t)(intptr_t)sarge), (struct Sarge *)((void *)-1), p) != 0) {
                    int32_t dir;
                    dir = 0;
                    int direction_found;
                    direction_found = 0;
                    for (i = 0; i < 4; i++) {
                        dir = alternate_direction(i, sarge->move_heading);
                        p = ActionState_ProjectPosition(sarge->action, sarge->idle_action, dir, 1, obj);
                        if (Map_IsPointBlockedForUnit((struct Sarge *)((int32_t)(intptr_t)sarge), (struct Sarge *)((void *)-1), p) == 0) {
                            direction_found = 1;
                            break;
                        }
                    }
                    if (direction_found) {
                        p = ActionState_ProjectPosition(sarge->action, sarge->idle_action, dir, 0, obj);
                        Map_IsPointBlockedForUnit((struct Sarge *)((int32_t)(intptr_t)sarge), (struct Sarge *)((void *)-1), p);
                        sarge->move_heading = dir;
                    }
                }
            }
        }
        ActionState_SetAction(sarge->action, sarge->idle_action, sarge->move_heading, 1, (struct ActionState *)((int32_t)(intptr_t)obj));
        move = 0;
        goto	tail;
    }
    if (move)
        ActionState_SetAction(m_state, m_x, m_dir, 1, (struct ActionState *)((int32_t)(intptr_t)obj));

tail:
    sarge->previous_movement_flags = sarge->placement_word;
    sarge->prior_action = sarge->last_action;
    local = ((struct ActionState *)(obj))->GetSpritePosition();
    Object_SetPositionAndNotifyCellChange((uint32_t)(uintptr_t)sarge, (uint32_t)(uintptr_t)&local);
    sarge->last_action = sarge->action;
    sarge->placement_word = sarge->move_heading;
    sarge->direction = (uint16_t)obj->last_direction;
    if (sarge->position_link != NULL) {
        const int32_t *type = (const int32_t *)sarge->weapon_slots[2];
        if (*type >= 15 && *type <= 19)
            Object_SetPositionAndNotifyCellChange((uint32_t)(uintptr_t)sarge->position_link, (uint32_t)(uintptr_t)&sarge->position);
    }
    if (((struct ObjUntyped *)(sarge->cell))->Map_IsCellBlocked() == 0)
        sarge->last_clear_position = sarge->position;
    if (Object_IsVisibleToArmy(0, sarge) == 0)
        sarge->visibility_flags |= 4;
    else
        sarge->visibility_flags &= 0xfb;
    if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1((int32_t)sarge->object_id) - 1))->Army_IsLocallyControlled() != 0)
        Net_QueueArmyObjectUpdate(sarge, 0);
    if (sarge->heading_changed != 0)
        sarge->aim_angle = (int16_t)sarge->direction;
    ((struct Weapon *)(sarge->current_weapon))->AdvanceReload();
    if (sarge->alternate_action_mode != 0)
        ((struct Sarge *)((int32_t)(intptr_t)sarge))->Unit_SetPaddedViewRect();
    return r;
}

/* 0x447180 */
uint32_t AM_FASTCALL Sarge_GetSteppedHeading(struct Sarge *sarge, uint32_t turn_step)
{
    int32_t value = sarge->heading;

    if (turn_step == 1) {
        value += 8;
    } else if (turn_step == 2) {
        value -= 8;
    }

    uint32_t wrapped_heading = (uint32_t)((struct ObjUntyped *)(value))->Math_WrapAngle();
    uint32_t stepped_heading = (wrapped_heading & 0xffffff00U) | (wrapped_heading & 0xf8U);
    sarge->heading_changed = 1;
    sarge->move_heading = (int32_t)stepped_heading;
    sarge->heading = (int32_t)stepped_heading;
    return stepped_heading;
}

/* 0x4471c0 */
int32_t AM_FASTCALL Sarge_TurnFromInput(struct Sarge *sarge, int32_t turn_mode)
{
    uint16_t v;
    int32_t turn_result;

    if (sarge->heading_changed != 0) {
        sarge->heading_changed = 0;
        v = (uint16_t)((uint16_t)(sarge->heading << 8) + 8);
        g_aimAccumulator = v;
    } else {
        v = g_aimAccumulator;
    }
    if (g_mouseDeltaX != 0) {
        v -= (uint16_t)(int64_t)(g_mouseDeltaX * g_mouseTurnScale);
        g_aimAccumulator = v;
    } else {
        uint32_t turn_step;
        if (g_fireInputHeld != 0)
            turn_step = g_game->frame_delta_ms * g_alternateTurnRate / 1000;
        else
            turn_step = g_game->frame_delta_ms * g_turnRate / 1000;
        if (turn_mode == 1) {
            v += (uint16_t)turn_step;
            g_aimAccumulator = v;
        } else if (turn_mode == 2) {
            v -= (uint16_t)turn_step;
            g_aimAccumulator = v;
        }
    }
    sarge->aim_angle = (int16_t)(((int32_t)g_aimAccumulator + 8) >> 8);
    turn_result = sarge->aim_angle;
    sarge->heading = turn_result;
    sarge->move_heading = turn_result;
    return turn_result;
}

/* 0x447290 */
uint32_t Sarge::SelectActionFromInput(void)
{
    struct Sarge * sarge = this;

    int32_t action_code = ((struct ObjUntyped *)(sarge->action_state))->ActionState_GetSequenceAction();
    uint32_t input_bits = (uint32_t)g_controlInputBits;

    if (action_code == 0xc) {
        if ((input_bits & 0x200U) != 0) {
            if ((input_bits & 0x4U) != 0) {
                Sarge_SwapIdleActionBySequenceAction();
            }
            return 0;
        }
        if ((input_bits & 0x2U) != 0) {
            if ((input_bits & 0x100U) != 0 ||
                (((struct Weapon *)sarge->current_weapon)->type == 3 &&
                 (input_bits & 0x1U) != 0)) {
                sarge->action = 1;
            } else {
                sarge->action = 0;
            }
            return 0;
        }
        if ((input_bits & 0x4U) != 0) {
            if (((struct Weapon *)sarge->current_weapon)->type == 0x14) {
                sarge->action = 0xc;
            } else {
                sarge->action = 2;
            }
            return 0;
        }
        if ((input_bits & 0x1U) != 0) {
            sarge->action = 4;
            return 0;
        }
        sarge->action = sarge->idle_action;
        return 0;
    }

    if ((input_bits & 0x200U) != 0) {
        return 0;
    }
    if ((input_bits & 0x6U) == 0) {
        if ((input_bits & 0x1U) == 0) {
            sarge->action = sarge->idle_action;
        }
        return 0;
    }
    if (((struct Weapon *)sarge->current_weapon)->type == 5 &&
        (input_bits & 0x1U) != 0) {
        return 0;
    }
    if (action_code == 0xb) {
        sarge->idle_action = 0xc;
        sarge->action_pending = 1;
        sarge->action = 0xc;
        return 1;
    }
    if (action_code == 0xd) {
        sarge->idle_action = 0xb;
        sarge->action_pending = 1;
        sarge->action = 0xb;
        return 1;
    }
    return 0;
}

/* 0x4473a0 */
uint32_t Sarge_SwapIdleActionBySequenceAction(void)
{
    uint32_t eax = g_armies[0].active;
    struct Sarge *obj = NULL;

    if (eax != 0) {
        struct Army *army = Army_Get(0);
        eax = (uint32_t)(uintptr_t)army;
        obj = &army->sarge;
    }

    struct ActionState *entry = obj->action_state;
    if (entry != NULL) {
        uint32_t action_delta = (uint32_t)((struct ObjUntyped *)(entry))->ActionState_GetSequenceAction();
        action_delta -= 0xb;
        if (action_delta == 0) {
            obj->idle_action = 0xd;
            obj->action_pending = 1;
            return 0;
        }
        action_delta--;
        if (action_delta == 0) {
            obj->idle_action = 0xb;
            obj->action_pending = 1;
            return 0;
        }
        return action_delta;
    }

    return eax;
}

/* 0x447400 */
uint32_t Army_SetFields6cAnd70IfField2d0Zero(void)
{
    struct Sarge *volatile base = NULL;

    if (g_armies[0].active != 0) {
        base = &Army_Get(0)->sarge;
    }

    struct Sarge *obj = base;
    if (obj->vehicle == NULL) {
        obj->idle_action = 14;
        obj->action_pending = 1;
    }

    return (uint32_t)(uintptr_t)obj;
}

/* 0x447440 */
uint32_t ArmySub124_Init6c70IfField2d0Zero(void)
{

    struct Sarge *volatile base = NULL;
    if (g_armies[0].active != 0) {
        base = &Army_Get(0)->sarge;
    }

    struct Sarge *obj = base;
    if (obj->vehicle == NULL) {
        obj->idle_action = 0xc;
        obj->action_pending = 1;
    }

    return (uint32_t)(uintptr_t)obj;
}

/* 0x447480 */
uint32_t Sarge::SelectAlternateAction(void)
{
    struct Sarge * sarge = this;
    struct ActionState *obj_268 = sarge->action_state;
    ((struct ObjUntyped *)(obj_268))->ActionState_GetSequenceAction();
    uint32_t input_bits = g_controlInputBits;
    if (!((input_bits >> 8) & 2)) {
        return input_bits;
    }
    if (input_bits & 2) {
        sarge->action = 10;
        return input_bits;
    }
    if (input_bits & 0x20) {
        sarge->action = 9;
        return input_bits;
    }
    if (input_bits & 0x10) {
        sarge->action = 8;
    }
    return input_bits;
}

/* 0x4474c0 */
static struct Weapon *type_of(struct Sarge *o)
{
    return (struct Weapon *)o->current_weapon;
}

/* 0x4474c0 */
uint32_t Sarge_ApplyInput(void)
{
    struct Sarge *obj;
    int32_t cur;
    int32_t sel;
    uint32_t r = 0;

    if ((g_sargeInputCacheReady & 1U) == 0U) {
        g_sargeInputCacheReady |= 1U;
        if (g_armies[0].active == 0U) {
            g_sargeInputObject = NULL;
        } else {
            g_sargeInputObject = &Army_Get(0)->sarge;
        }
    }
    if (g_game->substate != PLAY_SUB_STATE) {
        g_mouseDeltaX = 0;
        g_mouseDeltaY = 0;
        g_mouseFireDown = 0;
        g_mouseAlternateDown = 0;
    }
    obj = g_sargeInputObject;
    cur = ((struct ObjUntyped *)(obj->action_state))->ActionState_GetSequenceAction();
    obj = g_sargeInputObject;
    if (type_of(obj)->type == 0x14 && obj->idle_action == 0xd) {
        obj->idle_action = 0xb;
    }
    obj = g_sargeInputObject;
    if (cur == obj->idle_action) {
        obj->action_pending = 0;
    } else if (obj->action_pending != 0) {
        obj->action = obj->idle_action;
        return r;
    } else {
        obj->idle_action = cur;
    }

    if (g_controlInputBits & 1) {
        g_fireInputHeld = 1;
        g_fireInputHoldMs = 0x12c;
    } else if (g_fireInputHeld != 0) {
        int32_t t = (int32_t)g_fireInputHoldMs - (int32_t)g_game->frame_delta_ms;
        g_fireInputHoldMs = (uint32_t)t;
        if (t <= 0) {
            g_fireInputHeld = 0;
            g_fireInputHoldMs = 0;
        }
    }

    obj = g_sargeInputObject;
    sel = obj->action_state->action;
    switch ((uint32_t)sel <= 0x13u ? sel : -1) {
    case 0: case 1: case 2: case 3:
        Range_ResetSweep();
        r = ((struct Sarge *)(g_sargeInputObject))->SelectActionFromInput();
        if (r != 0) {
            return r;
        }
        ((struct Sarge *)(g_sargeInputObject))->SelectAlternateAction();
        if (g_controlInputBits & 1) {
            obj = g_sargeInputObject;
            switch (type_of(obj)->type) {
            case 2:
                ((struct ObjUntyped *)(0))->Range_BeginSweep();
                obj = g_sargeInputObject;
                obj->action = 4;
                break;
            case 4: case 9:
                obj->action = 4;
                break;
            case 3: case 10: case 20:
                obj->action = 7;
                g_sargeInputObject->pending_action = sel;
                break;
            default:
                obj->action = 0xb;
                break;
            }
        }
        break;
    case 11: case 12: case 13: case 14: case 19:
        r = ((struct Sarge *)(obj))->SelectActionFromInput();
        if (r != 0) {
            return r;
        }
        ((struct Sarge *)(g_sargeInputObject))->SelectAlternateAction();
        if (g_controlInputBits & 1) {
            obj = g_sargeInputObject;
            if (type_of(obj)->requires_aim != 0) {
                g_fireLatch = 1;
                obj->heading_changed = 0;
                obj->action = 4;
                g_sargeInputObject->pending_action = sel;
                obj = g_sargeInputObject;
                if (type_of(obj)->type == 2) {
                    obj->action = 4;
                    ((struct ObjUntyped *)(0))->Range_BeginSweep();
                } else if (type_of(obj)->type == 5) {
                    ((struct ObjUntyped *)(1))->Range_BeginSweep();
                }
            } else if (((struct Weapon *)((int32_t)(uintptr_t)obj->current_weapon))->IsReloaded() != 0) {
                ((struct Sarge *)(g_sargeInputObject))->Object_UseWeapon();
                ((struct Sprite *)((struct Sprite *)g_sargeInputObject->current_weapon))->Weapon_ResetReload();
                obj = g_sargeInputObject;
                if (type_of(obj)->type == 0x17) {
                    obj->action = 0xb;
                }
            }
        }
        break;
    case 4:
        r = ((struct Sarge *)(obj))->SelectActionFromInput();
        if (r != 0) {
            return r;
        }
        ((struct Sarge *)(g_sargeInputObject))->SelectAlternateAction();
        if (g_controlInputBits & 1) {
            g_fireLatch = 1;
            obj = g_sargeInputObject;
            if (((struct Weapon *)(obj->current_weapon))->Value_IsNotOneOf_1_3_7_8_10() != 0) {
                obj->action = 4;
            } else {
                obj->action = 7;
            }
            g_sargeInputObject->pending_action = 4;
        } else {
            g_sargeInputObject->action = 7;
            if (g_fireLatch != 0) {
                int32_t k = type_of(g_sargeInputObject)->type;
                if (k == 2 || k == 5) {
                    uint32_t v = Range_StopSweep();
                    Weapon_SetRangePercent((int32_t)(uintptr_t)g_sargeInputObject->current_weapon, v & 0xff);
                } else {
                    Weapon_SetRangePercent((int32_t)(uintptr_t)g_sargeInputObject->current_weapon, 0x64);
                }
            }
        }
        break;
    case 7:
        if (g_fireLatch != 0) {
            obj->action = 7;
        } else {
            Range_StopSweep();
            g_sargeInputObject->action = g_sargeInputObject->pending_action;
            ((struct Sarge *)(g_sargeInputObject))->SelectActionFromInput();
            ((struct Sarge *)(g_sargeInputObject))->SelectAlternateAction();
        }
        break;
    case 8: case 9: case 10:
        obj->action = obj->idle_action;
        ((struct Sarge *)(g_sargeInputObject))->SelectAlternateAction();
        break;
    default:
        break;
    }

    if (g_mouseDeltaX == 0 && (g_mouseDeltaY == 0 || g_mouseDeltaRotate != 0)) {
        if (g_controlInputBits & 0x200) {
            return r;
        }
        if (g_controlInputBits & 0x10) {
            g_sargeInputObject->turn_elapsed_ms = 0;
            return Sarge_TurnFromInput(g_sargeInputObject, 1);
        }
        if (g_controlInputBits & 0x20) {
            g_sargeInputObject->turn_elapsed_ms = 0;
            return Sarge_TurnFromInput(g_sargeInputObject, 2);
        }
        return r;
    }
    obj = g_sargeInputObject;
    if (obj->turn_elapsed_ms < (int32_t)g_mouseTurnIntervalMs) {
        return r;
    }
    obj->turn_elapsed_ms = 0;
    return Sarge_TurnFromInput(g_sargeInputObject, 1);
}

/* 0x447940 */
void Sarge_SyncAction(void)
{
    struct Sarge *obj;

    if ((g_sargeActionCacheReady & 1U) == 0U) {
        g_sargeActionCacheReady |= 1U;
        if (g_armies[0].active == 0U) {
            g_sargeActionObject = 0U;
        } else {
            g_sargeActionObject = (uint32_t)(uintptr_t)&Army_Get(0)->sarge;
        }
    }
    obj = (struct Sarge *)(uintptr_t)g_sargeActionObject;
    if (obj->action_state != NULL) {
        int32_t cur = ((struct ObjUntyped *)(obj->action_state))->ActionState_GetSequenceAction();
        if (cur == obj->idle_action || obj->action_pending == 0) {
            obj->action_pending = 0;
            return;
        }
        obj->action = obj->idle_action;
    }
}

/* 0x4479b0 */
uint32_t Sarge_UpdateFrame(void)
{
    struct Sarge *obj;
    uint32_t r;

    if ((g_sargeFrameCacheReady & 1U) == 0U) {
        g_sargeFrameCacheReady |= 1U;
        g_sargeFrameObject = (uint32_t)(uintptr_t)&g_armies[g_sargeFrameArmy].sarge;
    }
    r = MapAI_ReturnZero();
    if (r != 0) {
        return r;
    }
    obj = (struct Sarge *)(uintptr_t)g_sargeFrameObject;
    if (obj->alternate_action_mode != 0) {
        return (uint32_t)(uintptr_t)obj;
    }
    if (g_sargeControlMode == 1 || g_sargeControlMode == 2) {
        Sarge_SyncAction();
        return 0;
    }
    if (obj->hit_points == 0) {
        return (uint32_t)(uintptr_t)obj;
    }
    obj->turn_elapsed_ms += g_game->frame_delta_ms;
    if (g_mouseFireDown != 0) {
        g_controlInputBits |= 1;
    }
    if (g_mouseAlternateDown != 0 && g_rightMouseMoves != 0) {
        g_controlInputBits |= 2;
    }
    obj = (struct Sarge *)(uintptr_t)g_sargeFrameObject;
    if (obj->vehicle != NULL) {
        return ((struct Vehicle *)(obj->vehicle))->ApplyDrivingInput();
    }
    return Sarge_ApplyInput();
}

#include <math.h>
#define X87_OP
static long double x87_tan(long double x)
{
    return tan((double)x);
}

static long double x87_atan2(long double y, long double x)
{
    return atan2((double)y, (double)x);
}

static long double x87_cos(long double x)
{
    return cos((double)x);
}

static long double x87_sin(long double x)
{
    return sin((double)x);
}

/* 0x447a80 */
uint32_t AM_FASTCALL Object_ComputeFirePoint(struct Sarge *obj, struct tagPOINTS *out)
{
    out->x = obj->point_x;
    out->y = obj->position_y;

    if (obj->action_state == NULL || obj->current_weapon == NULL)
        return 0;

    if (obj->current_weapon->type != 11) {
        struct Sprite *sprite = obj->action_state->sprite;
        struct AnimationFrame *frame = &sprite->frames[sprite->frame_index];
        out->x = (int16_t)((uint16_t)out->x + (uint16_t)frame->x_offset);
        out->y = (int16_t)((uint16_t)out->y + (uint16_t)frame->y_offset);
        return 0;
    }

    {
        long double degrees = (long double)obj->direction *
            AM_AT(double, (uintptr_t)&g_directionScale) *
            AM_AT(double, (uintptr_t)&g_degreeScale) -
            AM_AT(double, (uintptr_t)&g_degreeOffset);
        long double radians = degrees * AM_AT(double, (uintptr_t)&g_radianScaleNumerator) *
            AM_AT(double, (uintptr_t)&g_radianScaleReciprocal);
        long double direction;

        if (degrees <= AM_AT(double, (uintptr_t)&g_directionQuadrantStart) ||
            degrees > AM_AT(double, (uintptr_t)&g_directionQuadrantEnd))
            direction = x87_atan2(x87_tan(radians),
                                  AM_AT(double, (uintptr_t)&g_directionPositiveAxis));
        else
            direction = x87_atan2(-x87_tan(radians),
                                  AM_AT(double, (uintptr_t)&g_directionNegativeAxis));

        out->x = (uint16_t)(int64_t)(x87_cos(direction) *
            AM_AT(double, (uintptr_t)&g_firePointXRadius) +
            (long double)(int16_t)obj->position);
        out->y = (uint16_t)(int64_t)(x87_sin(direction) *
            AM_AT(double, (uintptr_t)&g_firePointYRadius) +
            (long double)(int16_t)obj->position_y);
    }
    return 0;
}

/* 0x447bb0 */
uint32_t ObjUntyped::Object_ClearFireLatch(void)
{
    const uint32_t * object_id_ptr = (const uint32_t *)this;
    int32_t idx = (int32_t)((*object_id_ptr >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U) - 1;
    uint32_t ret = ((struct ObjUntyped *)(idx))->Army_IsLocallyControlled();
    if (ret != 0) {
        g_fireLatch = 0;
    }
    return ret;
}

/* 0x447bd0 */
int32_t AM_FASTCALL Point_ComputeDirection(struct tagPOINTS *first_point, struct tagPOINTS *second_point, int32_t distance)
{
    int32_t diff_y;
    double scaled;
    int64_t converted;
    uint32_t table_addr;
    int32_t value;
    int32_t diff_x;

    POINTS *first = first_point;
    POINTS *second = second_point;

    diff_y = (int32_t)second->y - (int32_t)first->y;
    scaled = ((double)diff_y / (double)distance) * g_directionLookupScale;
    converted = (int64_t)scaled;

    table_addr = (uint32_t)(uintptr_t)g_shotDirectionTable - ((uint32_t)converted << 2);
    value = *(int32_t *)(uintptr_t)table_addr;
    diff_x = (int32_t)second->x - (int32_t)first->x;
    if (diff_x > 0 && value > 0)
        value = 0x100 - value;
    return value;
}

/* 0x447c30 */
void Sarge::Object_UseWeapon(void)
{
    struct Sarge * sarge = this;
    uint32_t fire_point;
    struct Weapon *weapon;

    if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1(sarge->object_id) - 1))->Army_IsLocallyControlled() != 0U) {
        g_fireLatch = 0U;
    }
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)sarge))->Object_StoreAllArmySightings();
    Object_ComputeFirePoint(sarge, (struct tagPOINTS *)&fire_point);

    weapon = sarge->current_weapon;
    if (weapon->type == 0x17) {
        int16_t max_hp;
        if ((int16_t)sarge->hit_points >= (int16_t)sarge->max_hit_points) {
            return;
        }
        if (OBJID_ARMY_PLUS1(sarge->object_id) == 1) {
            Audio_StartSoundAtPercent(0x1394, 100);
        }
        weapon = sarge->current_weapon;
        max_hp = (int16_t)sarge->max_hit_points;
        sarge->hit_points = (uint16_t)((int16_t)sarge->hit_points +
            (int16_t)(((int32_t)weapon->effect_percent * (int32_t)max_hp) / 100));
        if ((int16_t)sarge->hit_points > max_hp) {
            sarge->hit_points = (uint16_t)max_hp;
        }
    } else {
        uint32_t id = (uint32_t)sarge->object_id;
        if (weapon->type == 3) {
            uint32_t b2e8 = (uint32_t)sarge->fire_height;
            int32_t ac = (int32_t)sarge->action_state->sprite->speed;
            int32_t c6 = (int32_t)sarge->aim_angle;
            Weapon_DispatchFire(
                (uint32_t)(OBJID_ARMY_PLUS1(id) - 1),
                weapon,
                (const struct tagPOINTS *)&fire_point,
                0,
                (uint32_t)c6,
                (uint32_t)ac,
                b2e8,
                id);
        } else {
            int32_t w28 = (int32_t)(int16_t)sarge->aim_range;
            uint32_t b2e8 = (uint32_t)sarge->fire_height;
            uint32_t b25 = (uint32_t)sarge->fire_angle;
            int32_t elev = ((struct ObjectHeader *)((struct ObjectHeader *)sarge))->Object_GetHeight() + 1;
            Weapon_DispatchFire(
                (uint32_t)(OBJID_ARMY_PLUS1(sarge->object_id) - 1),
                sarge->current_weapon,
                (const struct tagPOINTS *)&fire_point,
                elev,
                b25,
                (uint32_t)w28,
                b2e8,
                id);
        }
    }

    sarge->weapon_type = 0U;
    if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1(sarge->object_id) - 1))->Army_IsLocallyControlled() != 0U) {
        weapon = sarge->current_weapon;
        if (weapon->use_count > 0) {
            weapon->use_count = (int16_t)(weapon->use_count - 1);
            weapon = sarge->current_weapon;
            if (weapon->use_count <= 0) {
                int32_t next_w = ((struct ObjUntyped *)(OBJID_ARMY_PLUS1(sarge->object_id) - 1))->Army_GetSargeWeaponIndex();
                Sarge_SendSlotItemMessage(sarge, next_w, sarge->position);
            }
        }
    }
}

/* 0x447d80 */
uint32_t Sarge::Object_StoreFireParameters(void)
{
    struct Sarge * self = this;

    struct Weapon *weapon = (struct Weapon *)self->current_weapon;
    uint64_t res = Weapon_ComputeFireAngleAndRange(
        weapon,
        &self->position,
        (int32_t)self->aim_angle,
        (struct ObjectHeader *)(uintptr_t)self->fire_target);

    self->fire_angle = (uint8_t)res;
    weapon = (struct Weapon *)self->current_weapon;
    self->aim_range_low = (uint16_t)(res >> 32);
    self->weapon_type = (uint8_t)weapon->type;

    uint32_t ret;
    switch (weapon->type) {
    case 3:
        ret = ((struct ObjectHeader *)((struct ObjectHeader *)self))->Object_GetTerrainHeight();
        ret = (ret & 0xFFFFFF00U) | ((ret + 5U) & 0xFFU);
        self->fire_height = (uint8_t)ret;
        return ret;
    case 4:
    case 9:
    case 10:
        ret = (uint32_t)Object_TraceFireHeight((uint32_t)(uintptr_t)self, 0U);
        self->fire_height = (uint8_t)ret;
        return ret;
    default:
        ret = ((struct ObjectHeader *)((struct ObjectHeader *)self))->Object_GetTerrainHeight();
        self->fire_height = (uint8_t)ret;
        return ret;
    }
}

/* 0x447e10 */
int32_t AM_FASTCALL Object_TraceFireHeight(uint32_t unit_address, uint32_t unused_edx)
{
    struct Sarge *unit = (struct Sarge *)(uintptr_t)unit_address;
    POINTS start;
    POINTS end;
    uint32_t cells[1000];
    (void)unused_edx;

    int32_t result = (int32_t)((struct ObjectHeader *)((struct ObjectHeader *)unit))->Object_GetTerrainHeight();
    double range = (int16_t)unit->aim_range_low;
    uint8_t direction = unit->fire_angle;

    end.x = (SHORT)((uint16_t)(int64_t)(g_directionX[direction] * range)
                    + unit->point_x);
    end.y = (SHORT)((uint16_t)(int64_t)(g_directionY[direction] * range)
                    + unit->position_y);
    start.x = unit->xy[0];
    start.y = unit->xy[1];
    if (Rect_ClipLine(&start, &end, g_fireTraceRect) == 0)
        return result;

    uint32_t target = (uint32_t)((end.y >> 4) * g_mapCellWidth + (end.x >> 4));
    int32_t count = (int32_t)Grid_TraceLineCells(unit->cell, target, cells);
    for (int32_t i = 0; i < count; i++) {
        uint32_t cell = cells[i];
        uint32_t width = g_mapCellWidth;
        g_stopAtFirstPointHit = 1;
        POINTS center = {
            (SHORT)((cell % width << 4) + 8),
            (SHORT)((cell / width << 4) + 8)
        };

        for (struct GridObject *hit = Grid_CollectCellPointHits(&center, &g_spriteGrids[1], NULL);
             hit != NULL; hit = hit->next_hit) {
            uint32_t id = hit->first_hit.object_id;
            uint32_t type = OBJID_TYPE(id);
            if (type != OBJ_TYPE_VEHICLE && (type < OBJ_TYPE_TROOPER || type > OBJ_TYPE_7))
                continue;

            int32_t army = (int32_t)OBJID_ARMY_PLUS1(id) - 1;
            if (army != 0 && Army_GetAffiliation(0, army) == 0) {
                int32_t height = (int32_t)(((struct ObjectHeader *)(&hit->first_hit))->Object_GetTerrainHeight() + 1u);
                int32_t limit = (int32_t)((uint32_t)((struct ObjectHeader *)((struct ObjectHeader *)unit))->Object_GetHeight() + 4u);
                g_stopAtFirstPointHit = 0;
                return height > limit ? limit : height;
            }
        }
    }
    g_stopAtFirstPointHit = 0;
    return result;
}

/* 0x447fc0 */
uint32_t AM_FASTCALL DamageableObject_ApplyDamage(struct DamageableObject *obj, int32_t amount, uint32_t cause, const int16_t *from, uint32_t source_id)
{
    int32_t type;
    int32_t old_hp;
    int32_t state;
    int32_t dir;
    uint32_t r;

    if (obj->damage_disabled != 0)
        return (uint32_t)obj->damage_disabled;
    if (obj->hit_points == 0)
        return 0;
    if (obj->action_state == NULL)
        return 0;

    switch (cause) {
    case 6:
        Audio_PlaySfxAtObject(0x3f6, (int32_t)(uintptr_t)obj);
        if (lib_rand() & 1)
            Effect_SpawnRandomDebris((uint32_t)(uintptr_t)from, obj->action_state->sprite->draw_or_sound_word, 0);
        break;
    case 3: case 4: case 7: case 0x41: case 0x42: case 0x45:
        if (((struct ObjUntyped *)(obj->hit_sfx_handle))->Sfx_IsPlaying() == 0)
            obj->hit_sfx_handle = (uint32_t)Audio_PlaySfxAtObject(0x3f5, (int32_t)(uintptr_t)obj);
        break;
    default:
        break;
    }

    if (((struct ObjUntyped *)(((int32_t)obj->object_id >> OBJID_ARMY_SHIFT & OBJID_ARMY_MASK) - 1))->Army_IsLocallyControlled() == 0)
        return Net_QueueArmyObjectDamage(obj, (uint32_t)amount, cause, (const struct PositionPair *)((void *)from), source_id);

    type = (int32_t)obj->object_id >> OBJID_ARMY_SHIFT & OBJID_ARMY_MASK;
    if (((const uint8_t *)g_armySlotFlagsByArmyPlusOne)[type] != 0)
        return (uint32_t)type;
    if (type == 1 && g_invulnerability != 0)
        return g_invulnerability;

    if (obj->action_state != NULL) {
        if (((struct ObjUntyped *)(obj->action_state))->ActionState_GetSequenceAction() == 0xd) {
            int32_t part = amount >> 3;
            if (part == 0 && Random_SampleIntegerRange(0, 7) == 1)
                part = amount;
            amount -= part;
        }
        if (((struct ObjUntyped *)((int32_t)(uintptr_t)obj->action_state))->ActionState_IsActionInRange() != 0) {
            switch (lib_rand() & 7) {
            case 0: amount <<= 1; break;
            case 3: case 4: amount -= amount >> 2; break;
            case 5: case 6: amount -= amount >> 1; break;
            case 7: amount >>= 2; break;
            default: break;
            }
        }
    }

    old_hp = obj->hit_points;
    if (old_hp < amount)
        amount = old_hp;
    obj->hit_points -= (int16_t)amount;
    r = Event_DispatchDamageChange(obj, old_hp, obj->hit_points, obj->max_hit_points);

    if (obj->hit_points != 0) {
        int32_t new_pct, old_pct;
        if (OBJID_ARMY_PLUS1((int32_t)obj->object_id) != 1)
            return (r & 0xffff0000u) | (uint16_t)obj->hit_points;
        new_pct = obj->hit_points * 100 / obj->max_hit_points;
        old_pct = old_hp * 100 / obj->max_hit_points;
        if (old_pct <= 35 || new_pct > 35 || new_pct <= 5)
            return (uint32_t)old_pct;
        obj->low_health_sfx = Audio_StartSoundAtPercent(0x1393, 100);
        return (uint32_t)obj->low_health_sfx;
    }

    if (obj->current_weapon != NULL && obj->current_weapon->type == 3) {
        switch (cause) {
        case 0: case 8:
            state = 0x11;
            break;
        case 3: case 4: case 7: case 0x41: case 0x42: case 0x45:
            state = 0xf;
            Explosion_StartAtShortPoint((uint16_t)obj->position[0], (uint16_t)obj->position[1], 0x8b,
                      (uint32_t)(uintptr_t)g_defaultAreaBounds, 0x45, (uint32_t)state, 0, 1,
                      source_id, 0x3ed);
            break;
        default:
            state = 0x10;
            break;
        }
    } else {
        switch (cause) {
        case 0: case 8:
            state = 0x11;
            break;
        case 7:
            state = 0xf;
            break;
        case 0x41: case 0x42: case 0x45:
            switch (lib_rand() & 3) {
            case 0: case 1: state = 0x14; break;
            case 2: state = 0xf; break;
            default: state = 0x10; break;
            }
            break;
        default:
            state = (lib_rand() & 1) ? 0x10 : 0x14;
            break;
        }
    }

    switch (state) {
    case 0xf: case 0x10: case 0x14:
        Audio_PlaySfxAtObject(((const int32_t *)g_actionSoundTable)[(int32_t)lib_rand() % 8], (int32_t)(uintptr_t)obj);
        break;
    case 0x11:
        Audio_PlaySfxAtObject(0x3f7, (int32_t)(uintptr_t)obj);
        break;
    default:
        break;
    }

    dir = (int16_t)Math_GetPointAngle(obj->position, from);
    if (dir == -1)
        dir = obj->direction;
    obj->death_action = state;
    obj->death_direction = dir;
    Object_RecordKill((struct Sarge *)(obj), ((int32_t)source_id >> OBJID_ARMY_SHIFT & OBJID_ARMY_MASK) - 1);
    type = OBJID_ARMY_PLUS1((int32_t)obj->object_id) - 1;
    if (type == 0)
        return Audio_SetChannelVolumePercent(obj->low_health_sfx, 0, 0);
    return (uint32_t)type;
}

#define OBJ_ARMY_OF(id) (((int32_t)(id) >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK)

/* 0x448440 */
uint32_t AM_FASTCALL Object_RecordKill(struct Sarge *obj, int32_t arg)
{
    uint32_t result;
    int32_t type;

    type = OBJ_ARMY_OF((obj)->object_id);
    obj->hit_points = 0;
    obj->map_object_index = 0;
    if (((struct ObjUntyped *)(type - 1))->Army_IsLocallyControlled() != 0) {
        Net_QueueArmyObjectKill((struct Sarge *)((uint32_t)(uintptr_t)obj), (uint32_t)arg);
        if (OBJ_ARMY_OF((obj)->object_id) == 1)
            g_sargeControlMode = 0;
    }
    if (arg >= 0) {
        g_armies[arg].kills_by_victim[OBJ_ARMY_OF((obj)->object_id) - 1]++;
        g_armies[OBJ_ARMY_OF((obj)->object_id) - 1].kills_by_attacker[arg]++;
        obj->killer_army = arg;
    } else {
        g_armies[OBJ_ARMY_OF((obj)->object_id) - 1].kills_by_attacker[OBJ_ARMY_OF((obj)->object_id) - 1]++;
        obj->killer_army = OBJ_ARMY_OF((obj)->object_id) - 1;
    }
    obj->vehicle = NULL;
    if (obj->action == 0x10 && ((struct ObjUntyped *)(obj->action_state))->ActionState_GetSequenceAction() == 0xc)
        Effect_SpawnDirectionalDebris(&obj->position, obj->move_heading, obj->action_state->sprite->draw_or_sound_word);
    Sarge_SendSlotItemMessage(obj, 2, obj->position);
    result = Sarge_SendSlotItemMessage(obj, 1, obj->position);
    if (obj->cell_node != NULL) {
        Armies_NopBracket();
        ((struct ObjUntyped *)(obj->cell_node))->NodeList_UnlinkOwner();
        obj->cell_node = NULL;
        result = Armies_NopBracket();
    }
    return result;
}

/* 0x448590 */
uint32_t Sarge::Object_ReleaseKilledUnit(void)
{
    struct Sarge * sarge = this;

    int32_t type_idx;
    uint32_t result;
    int32_t action;
    struct ActionState *action_state;

    type_idx = (int32_t)((uint32_t)sarge->object_id >> OBJID_ARMY_SHIFT);
    type_idx &= OBJID_ARMY_MASK;
    type_idx--;

    result = ((struct ObjUntyped *)(type_idx))->Army_IsLocallyControlled();
    if (result != 0) {
        ((struct ObjUntyped *)(sarge))->Net_QueueArmyObjectRelease();
    }

    action = sarge->action;
    action_state = sarge->action_state;

    sarge->vehicle = 0;

    if ((int32_t)action < 15 || (int32_t)action > 17 ||
        ActionState_HasCompletedSequence(action, action_state) == 0) {
        ((struct ObjUntyped *)((uint32_t)action_state))->Effect_SpawnDebrisBurst();
    } else {
        ((struct ObjUntyped *)((int32_t)action_state->sprite))->RemainsPool_CopySprite();
    }

    sarge->stored_position = sarge->position;
    Object_SetPositionAndNotifyScripts((uint32_t)sarge, (uint32_t)&g_emptyPosition);

    ((struct Sarge *)(sarge))->FreeActionState();

    type_idx = (int32_t)((uint32_t)sarge->object_id >> OBJID_ARMY_SHIFT);
    type_idx &= OBJID_ARMY_MASK;
    sarge->last_clear_position = g_emptyPosition;

    type_idx--;
    if (type_idx == 0) {
        g_sargeControlMode = 0;
    }

    ((struct SightedObject *)((struct SightedObject *)sarge))->Event_DispatchObjectRemoval();

    if (sarge->event_id != 0) {
        uint32_t released_object_id = sarge->object_id;
        int32_t var4;
        var4 = Event_PackItemAndArmy(
            (int32_t)sarge->event_id, (int32_t)sarge->killer_army);
        return Event_Post(17, (uint32_t)var4, released_object_id, 0, 0);
    }

    return 0;
}

/* 0x448650 */
void Sarge::FreeActionState(void)
{
    struct Sarge * sarge = this;
    if (sarge->action_state != NULL) {
        ((struct ActionState *)(sarge->action_state))->Free();
        sarge->action_state = NULL;
    }
    if (sarge->cell_node != NULL) {
        Armies_NopBracket();
        ((struct ObjUntyped *)(sarge->cell_node))->NodeList_UnlinkOwner();
        sarge->cell_node = NULL;
        Armies_NopBracket();
    }
    sarge->hit_points = 0;
}

/* 0x4486a0 */
uint32_t ObjUntyped::Army_DetachSargeAndFreeName(void)
{
    int32_t army_index = (int32_t)this;
    struct Sarge *obj = NULL;
    if (army_index != -1 && g_armies[army_index].active != 0) {
        obj = &Army_Get(army_index)->sarge;
    }

    int32_t owner_index = (int32_t)OBJID_ARMY_PLUS1((uint32_t)obj->object_id) - 1;
    if (((struct ObjUntyped *)(owner_index))->Army_IsLocallyControlled() != 0) {
        Net_QueueArmyObjectAction(obj, NULL, 3);
    }

    obj->vehicle = NULL;
    Object_SetPositionAndNotifyScripts((uint32_t)(uintptr_t)obj, (uint32_t)(uintptr_t)&g_emptyPosition);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Object_FreeName();
    ((struct Sarge *)(obj))->FreeActionState();
    return 0;
}

/* 0x448720 */
static int32_t div2_trunc(int32_t x)
{
    return (x + (x < 0)) >> 1;
}

/* 0x448720 */
void AM_FASTCALL Sarge_ScaleHealth(struct Sarge *sarge, int32_t scale_mode)
{
    uint8_t mission_index = (uint8_t)Progress_GetCurrentCampaignId();

    if (mission_index > 9) {
        if (scale_mode == 0)
            sarge->max_hit_points = (uint16_t)(sarge->max_hit_points * 3);
        sarge->hit_points = (uint16_t)(sarge->hit_points * 3);
    } else if (mission_index > 7) {
        if (scale_mode == 0)
            sarge->max_hit_points = (uint16_t)(div2_trunc(3 * (int16_t)sarge->max_hit_points)
                                          + (int16_t)sarge->max_hit_points);
        sarge->hit_points = (uint16_t)(div2_trunc(3 * (int16_t)sarge->hit_points)
                                      + (int16_t)sarge->hit_points);
    } else if (mission_index > 5) {
        if (scale_mode == 0)
            sarge->max_hit_points = (uint16_t)(sarge->max_hit_points << 1);
        sarge->hit_points = (uint16_t)(sarge->hit_points << 1);
    } else if (mission_index > 3) {
        if (scale_mode == 0)
            sarge->max_hit_points = (uint16_t)(div2_trunc((int16_t)sarge->max_hit_points)
                                          + (int16_t)sarge->max_hit_points);
        sarge->hit_points = (uint16_t)(div2_trunc((int16_t)sarge->hit_points)
                                      + (int16_t)sarge->hit_points);
    }

    if ((int16_t)sarge->hit_points >= (int16_t)sarge->max_hit_points)
        sarge->hit_points = sarge->max_hit_points;
}

/* 0x4487e0 */
uint32_t AM_FASTCALL Sarge_Deploy(void *sarge, void *deploy_point, int16_t deploy_angle, int32_t named)
{
  struct Sarge *obj = (struct Sarge *)sarge;
  int16_t *point_coords = (int16_t *)deploy_point;
  int32_t army_index = (int32_t)OBJID_ARMY_PLUS1(obj->object_id) - 1;
  uint32_t packed_point;
  uint32_t cell_index;
  uint32_t cell_row;
  struct ActionState *made;

  if (army_index != 0 && g_game->network_role == 0)
    obj->alternate_action_mode = 1;

  cell_index = (uint32_t)(int32_t)(int16_t)(point_coords[1] >> 4) * (uint32_t)g_mapCellWidth
       + (uint32_t)(int32_t)(int16_t)(point_coords[0] >> 4);
  memcpy(&packed_point, point_coords, sizeof packed_point);
  if (Map_IsPointBlockedForUnit(obj, (struct Sarge *)-1, packed_point) != 0 && named == 0) {
    Indicator_Nop_log(g_illegalDeploymentFormat, (const char *)(uintptr_t)((struct ArmyItem *)((struct ArmyItem *)obj))->Object_FormatDescription(),
                  (int32_t)point_coords[0], (int32_t)point_coords[1]);
    cell_index = Map_FindCellInSquareRings((uintptr_t)obj, cell_index, 10, &ObjUntyped::Map_AcceptCellWithoutVehicle);
    point_coords[0] = (int16_t)(((cell_index % g_mapCellWidth) << 4) + 8);
    cell_row = ((cell_index / g_mapCellWidth) << 4) + 8;
    point_coords[1] = (int16_t)cell_row;
    if (point_coords[0] == 0)
      return cell_row;
  }

  obj->countdown_ms = 0x1388;
  ((struct Sarge *)(obj))->InitWeapons();
  obj->first_sighting_slot = -1;
  obj->second_sighting_slot = -1;
  obj->third_sighting_slot = -1;
  obj->fourth_sighting_slot = -1;
  uint16_t stamp = (uint16_t)g_deployStamp;
  obj->max_hit_points = stamp;
  obj->hit_points = stamp;
  Sarge_ScaleHealth(obj, 0);
  made = (struct ActionState *)(uintptr_t)((struct ObjUntyped *)((int32_t)obj->object_id))->ActionState_Create();
  obj->action_state = made;
  Sprite_SetLookupId(made->sprite, (int32_t)(uintptr_t)obj);
  memcpy(&packed_point, point_coords, sizeof packed_point);
  ((struct ActionState *)(made))->SetSpritePosition(packed_point);
  Object_SetPositionAndNotifyCellChange((uintptr_t)obj, (uintptr_t)point_coords);
  obj->move_heading = deploy_angle;
  obj->direction = (int16_t)obj->move_heading;
  obj->aim_angle = (int16_t)obj->move_heading;
  obj->prior_action = 12;
  obj->last_action = 12;
  obj->idle_action = 12;
  obj->action = 12;
  obj->action_pending = 1;
  obj->heading_changed = 1;
  obj->last_clear_position = obj->position;
  NodeList_LinkOwner((uint32_t)army_index, 5, (struct TargetOwner *)obj, 0);
  Object_StoreArmySighting((int32_t)OBJID_ARMY_PLUS1(obj->object_id) - 1, obj);
  Object_RecordSighting(obj, (struct SightedObject *)obj);
  obj->deploy_object_id = obj->object_id;
  obj->deployed_flag = 1;
  obj->deploy_reset_word = -1;
  obj->sound_handle = -1;
  obj->deploy_reset_code = -1;
  obj->pending_event_argument = -2;
  if (named != 0)
    return Sarge_EnterVehicle(obj, (struct Vehicle *)(uintptr_t)named);
  return 0;
}

/* 0x4489c0 */
void Sarge::InitWeapons(void)
{
    struct Sarge * sarge = this;
    struct Weapon *record;
    void *first;

    if (sarge->weapon_slots[0] == NULL) {
        record = Weapon_Init(&sarge->primary_weapon, (int32_t)g_primaryWeaponType, (int32_t)(int16_t)g_primaryWeaponCount);
        sarge->weapon_slots[0] = record;
        Sprite_SetCurrentImage((int32_t)(uintptr_t)record, (uint32_t)(uintptr_t)sarge);
    }

    first = sarge->weapon_slots[0];
    sarge->weapon_slots[1] = NULL;
    sarge->weapon_slots[2] = NULL;
    sarge->first_slot_item = NULL;
    sarge->position_link = NULL;
    sarge->current_weapon = (struct Weapon *)(first);
}

/* 0x448a20 */
uint32_t AM_FASTCALL Sarge_DeployAndCenterViewport(struct Sarge *sarge, uint32_t deploy_point, uint32_t deploy_angle)
{
    uint32_t deploy_result;
    int32_t army_state;

    deploy_result = Sarge_Deploy(sarge, (void *)(uintptr_t)deploy_point, deploy_angle, 0);
    army_state = (int32_t)((sarge->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U) - 1;
    deploy_result = ((struct ObjUntyped *)(army_state))->Army_IsLocallyControlled();
    if (deploy_result == 0)
        return deploy_result;

    Net_QueueArmyObjectAction(sarge, NULL, 2);
    army_state = (int32_t)((sarge->object_id >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK_U) - 1;
    if (army_state != 0)
        return deploy_result;

    return Viewport_SetClampedCenter((int32_t)sarge->xy[0],
                     (int32_t)sarge->xy[1]);
}

/* 0x448a70 */
uint32_t AM_FASTCALL Sarge_SetDeployPositionAndAngle(struct Sarge *sarge, uint32_t *deploy_point, uint16_t deploy_angle)
{
    uint32_t packed_position;

    packed_position = *deploy_point;
    sarge->deploy_position = (int32_t)packed_position;
    sarge->deploy_angle_low = deploy_angle;
    return packed_position;
}

/* 0x448a90 */
uint32_t AM_FASTCALL Sarge_TeleportAndCenterViewport(struct Sarge *sarge, uint32_t point_x, uint16_t point_y)
{
    struct ActionState *sub;
    int16_t target_point[2];

    target_point[0] = (int16_t)point_x;
    target_point[1] = (int16_t)point_y;
    sub = sarge->action_state;
    Object_SetPositionAndNotifyScripts((uint32_t)sarge, (uint32_t)target_point);
    Viewport_SetClampedCenter((int16_t)sarge->position, (int16_t)(sarge->position >> 16));
    return ((struct ActionState *)(sub))->SetSpritePosition((uint16_t)target_point[0] | ((uint32_t)(uint16_t)target_point[1] << 16));
}

/* 0x448ae0 */
uint32_t AM_FASTCALL Sarge_EnterVehicle(struct Sarge *sarge, struct Vehicle *other)
{

    if (sarge->hit_points != 0) {
        sarge->vehicle = other;
        other->driver = sarge;
        sarge->action = 0x16;

        if (sarge->cell_node != NULL) {
            Armies_NopBracket();
            ((struct ObjUntyped *)(sarge->cell_node))->NodeList_UnlinkOwner();
            sarge->cell_node = NULL;
            Armies_NopBracket();
        }

        if (((struct ObjUntyped *)((((int32_t)sarge->object_id) >> OBJID_ARMY_SHIFT & OBJID_ARMY_MASK) - 1))->Army_IsLocallyControlled() != 0) {
            Sarge_SelectWeapon(sarge, 0);
            Net_QueueArmyObjectAction(sarge, other, 1);
        }
    }

    return 0;
}

/* 0x448b50 */
void Sarge::ExitVehicle(void)
{
    struct Sarge * sarge = this;
    struct Vehicle *linked = sarge->vehicle;
    if (linked == NULL)
        return;

    ((struct Vehicle *)((intptr_t)linked))->ClearRegisteredFootprint();
    Vehicle_RegisterFootprint((struct Vehicle *)((intptr_t)linked), 1);
    uint32_t exit_cell = Map_FindCellInSquareRings((uintptr_t)sarge, sarge->cell, 8, am_fnaddr_of(&ObjUntyped::Map_GetClearVehicleExitCell));
    uint32_t map_width = g_mapCellWidth;
    uint32_t position = (uint16_t)((exit_cell % map_width) << 4)
        | ((uint32_t)(uint16_t)((exit_cell / map_width) << 4) << 16);
    ((struct ActionState *)(sarge->action_state))->SetSpritePosition(position);
    Object_SetPositionAndNotifyCellChange((uintptr_t)sarge, (uintptr_t)&position);

    sarge->last_clear_position = sarge->position;
    linked->driver = NULL;
    struct ActionState *sprite = sarge->action_state;
    sarge->vehicle = NULL;
    sarge->action = 0xc;
    if (sprite != NULL) {
        struct Sprite *image = sprite->sprite;
        image->flags = (image->flags & ~0x40000000u) | 0x01000001u;
    }

    NodeList_LinkOwner(OBJID_ARMY_PLUS1(sarge->object_id) - 1, 5, (struct TargetOwner *)((intptr_t)sarge), 0);
    if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1(sarge->object_id) - 1))->Army_IsLocallyControlled() == 0)
        return;

    struct Army *army = Army_Get(OBJID_ARMY_PLUS1(sarge->object_id) - 1);
    Net_QueueArmyObjectAction(sarge, NULL, 0);
    for (struct ArmyItem *item = army->items_begin; item < army->items_end; ++item) {
        if (item->vehicle == linked)
            ArmyItem_ExitVehicle((struct ArmyItem *)((intptr_t)item), 0, g_emptyPosition);
    }
}

/* 0x448c80 */
uint32_t ObjUntyped::Map_GetClearVehicleExitCell(void)
{
    uint32_t cell_index = (uint32_t)this;
    uint32_t potential_target_cell = cell_index;
    uint32_t eax;
    uint16_t map_width;
    uint16_t point_coord;
    struct Army *eax_army;
    uint32_t sarge_ptr;

    eax = ((struct ObjUntyped *)(potential_target_cell))->Map_IsCellBlocked();
    if (eax != 0) {
        return 0;
    }

    map_width = g_mapCellWidth;
    eax = potential_target_cell;
    {
        uint32_t edx = 0;
        eax = eax / map_width;
        point_coord = (uint16_t)(edx << 4);
    }
    eax = potential_target_cell;
    {
        uint32_t edx = 0;
        eax = eax / map_width;
        point_coord = (uint16_t)(eax << 4);
    }

    if (g_armies[0].active != 0) {
        eax = 0;
        eax_army = Army_Get(eax);
        sarge_ptr = (uint32_t)&eax_army->sarge;
    } else {
        sarge_ptr = 0;
    }

    uint32_t exit_cell = Map_IsPointBlockedForUnit((struct Sarge *)(sarge_ptr), (struct Sarge *)((uint32_t)-1), (uint32_t)point_coord | ((uint32_t)point_coord << 16));

    exit_cell = ~-(0 < exit_cell) & potential_target_cell;
    return exit_cell;
}

/* 0x448cf0 */
int32_t ObjUntyped::Sarge_GetWeaponSlotCount(void)
{
    int32_t weapon_slot = (int32_t)this;

    int32_t weapon_count = 0;
    int32_t sarge_ptr = (int32_t)g_armies[0].active;

    if (sarge_ptr != 0) {
        struct Army *army = Army_Get(0);
        sarge_ptr = (int32_t)&army->sarge;
    } else {
        sarge_ptr = 0;
    }

    if (sarge_ptr != 0) {
        struct Sarge **slot = (struct Sarge **)(sarge_ptr + weapon_slot * 4 + 0x27c);
        if (*slot != 0) {
            weapon_count = (int16_t)(*slot)->cell;
        }
    }

    return weapon_count;
}

/* 0x448d30 */
void AM_FASTCALL Sarge_SetWeaponSlotCount(int32_t weapon_slot, int16_t weapon_count)
{
    struct Sarge *obj;
    struct Weapon *entry;

    if (g_armies[0].active != 0) {
        obj = &Army_Get(0)->sarge;
    } else {
        obj = NULL;
    }

    entry = (struct Weapon *)obj->weapon_slots[weapon_slot];
    if (entry != NULL) {
        entry->use_count = weapon_count;
    }
}

/* 0x448d70 */
uint32_t ObjUntyped::Sarge_GetWeaponSlotType(void)
{
    int32_t weapon_slot = (int32_t)this;
    struct Sarge *obj;
    uint32_t *weapon;

    if (g_armies[0].active != 0) {
        obj = &Army_Get(0)->sarge;
    } else {
        obj = NULL;
    }

    weapon = (uint32_t *)obj->weapon_slots[weapon_slot];
    if (weapon != NULL) {
        return *weapon;
    }
    return 0;
}

/* 0x448da0 */
uint32_t Army_GetPrimary(void)
{
    if (g_armies[0].active != 0) {
        return (uint32_t)(uintptr_t)Army_Get(0);
    }
    return 0;
}

/* 0x448dc0 */
uint32_t Sarge::CycleWeapon(void)
{
    struct Sarge * sarge = this;

	int32_t index;
	uint32_t slot_selected;

	index = (int8_t)sarge->weapon_slot;

	do {
		index++;
		if (index >= 3) {
			index = 0;
		}
		slot_selected = Sarge_SelectWeapon(sarge, index);
	} while (slot_selected == 0);

	return slot_selected;
}

/* 0x448df0 */
uint32_t AM_FASTCALL Sarge_SelectWeapon(struct Sarge *sarge, int32_t index)
{
    void *weapon;

    if (sarge->weapon_slot == index)
        return 1;
    weapon = sarge->weapon_slots[index];
    if (weapon == NULL)
        return 0;
    sarge->weapon_slot = (int8_t)index;
    sarge->current_weapon = (struct Weapon *)(weapon);
    if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1(sarge->object_id) - 1))->Army_IsLocallyControlled() != 0 && sarge->hit_points != 0) {
        Net_QueueArmyObjectUpdate(sarge, 1);
        Audio_PlaySfxAtObject(0x410, (int32_t)sarge);
    }
    ((struct Trooper *)((int32_t)sarge))->UpdateWeaponAnimationIndex();
    return 1;
}

/* 0x448e60 */
int32_t ObjUntyped::Army_GetSargeWeaponIndex(void)
{
    int32_t army_index = (int32_t)this;

    struct Sarge * volatile obj = NULL;
    if (army_index != -1 && g_armies[army_index].active != 0) {
        obj = &Army_Get(army_index)->sarge;
    }
    return (int32_t)obj->weapon_slot;
}

/* 0x448eb0 */
uint32_t Sarge_IsWeaponReady(void)
{
    struct Sarge * volatile obj = NULL;
    struct Vehicle *linked;
    struct Weapon *weapon;

    if (g_armies[0].active != 0)
        obj = &Army_Get(0)->sarge;

    linked = obj->vehicle;
    if (linked != NULL)
        weapon = linked->weapon;
    else
        weapon = obj->current_weapon;

    return ((struct Weapon *)(weapon))->IsReloaded();
}

/* 0x448ee0 */
int32_t Sarge_GetHealthPercent(void)
{
    struct Sarge *obj = NULL;
    int32_t current_health;
    int32_t health_percent = 0;

    if (g_armies[0].active != 0)
        obj = &Army_Get(0)->sarge;

    current_health = (int16_t)obj->max_hit_points;
    if (current_health != 0) {
        int32_t max_health = (int16_t)obj->hit_points;
        health_percent = (current_health - max_health) * 100 / current_health;
    }
    return 100 - health_percent;
}

/* 0x448f30 */
uint32_t Sarge_GetVehicleHealthPercent(void)
{
    if (g_armies[0].active == 0) {
        return 0;
    }

    struct Sarge *obj = &Army_Get(0)->sarge;
    struct Vehicle *rec = obj->vehicle;
    if (rec == NULL) {
        return 0;
    }
    return (uint32_t)((struct Sarge *)((void *)rec))->Object_GetHealthPercent();
}

/* 0x448f60 */
uint32_t Army0_SetBytes42dTo42fTo3(void)
{
    struct Army * army = Army_Get(0);
    army->paradrop_count = 3;
    army->strike_count = 3;
    army->recon_count = 3;
    return (uint32_t)army;
}

/* 0x448f80 */
int32_t Army_GetField0x42e(void)
{
	struct Army *army = Army_Get(0);
	return army->paradrop_count;
}

/* 0x448f90 */
int32_t Army_GetField_42d(void)
{
    struct Army *army = Army_Get(0);
    return (int32_t)(uint8_t)(army->strike_count);
}

/* 0x448fa0 */
int32_t Army0_GetField42f(void)
{
    struct Army *army = Army_Get(0);
    return (int32_t)(uint8_t)army->recon_count;
}

/* 0x448fb0 */
int32_t ObjUntyped::Army_DecrementCounter_42e(void)
{
    uint32_t army_index = (uint32_t)this;
    struct Army *army = Army_Get(army_index);
    int8_t remaining_count = army->paradrop_count;
    remaining_count--;
    army->paradrop_count = remaining_count;
    return remaining_count;
}

/* 0x448fd0 */
int32_t ObjUntyped::Army_DecrementField_42d(void)
{
    uint32_t army_index = (uint32_t)this;
    struct Army *army = Army_Get(army_index);
    int8_t remaining_count = army->strike_count;
    remaining_count--;
    army->strike_count = remaining_count;
    return remaining_count;
}

/* 0x448ff0 */
int32_t ObjUntyped::Army_DecrementField_42f(void)
{
    uint32_t army_index = (uint32_t)this;
    struct Army *army = Army_Get(army_index);
    int8_t remaining_count = army->recon_count;
    remaining_count--;
    army->recon_count = remaining_count;
    return remaining_count;
}

/* 0x449010 */
int32_t Sarge_GetVehicleType(void)
{

    struct Sarge *volatile obj = NULL;
    if (g_armies[0].active != 0) {
        obj = &Army_Get(0)->sarge;
    }

    struct Vehicle *linked = obj->vehicle;
    if (linked == NULL) {
        return 0;
    }

    return (int32_t)OBJID_SUBTYPE(linked->object_id) - 1;
}

/* 0x449040 */
uint32_t Army0Obj_GetField298(void)
{
    if (g_armies[0].active == 0)
        return 0U;
    return Army_Get(0)->sarge.special_item_index;
}

/* 0x449070 */
uint32_t Sarge_GetPrimaryPosition(void)
{
    const struct Sarge *volatile obj;

    if (g_armies[0].active == 0U) {
        obj = NULL;
    } else {
        obj = &Army_Get(0)->sarge;
    }
    return obj->position;
}

/* 0x449090 */
uint32_t ObjUntyped::Army_GetSargePosition(void)
{
    int32_t army_index = (int32_t)this;
    if (army_index == -1) {
        return *(uint32_t *)(4);
    }
    if (!g_armies[army_index].active) {
        return *(uint32_t *)(4);
    }
    struct Army *army = Army_Get(army_index);
    return army->sarge_position;
}

/* 0x4490d0 */
struct Sarge * ObjUntyped::Army_GetSarge(void)
{
    int32_t army_index = (int32_t)this;
    if (army_index == -1) {
        return 0;
    }
    if (!g_armies[army_index].active) {
        return 0;
    }
    struct Army *army = Army_Get(army_index);
    return (struct Sarge *)&army->sarge;
}

/* 0x449100 */
struct Sarge * ObjUntyped::Army_GetSargeByObjectId(void)
{
    uint32_t object_id = (uint32_t)this;
    int army_index = (int)OBJID_ARMY_PLUS1(object_id) - 1;
    if (g_armies[army_index].active == 0)
        return NULL;
    struct Army *a = Army_Get(army_index);
    return a->sarge.object_id == object_id ? &a->sarge : NULL;
}

/* 0x449150 */
uint32_t ObjUntyped::Army_GetField3f4IfField1990Set(void)
{
    int32_t army_index = (int32_t)this;
    if (g_armies[army_index].active == 0) {
        return 0;
    }
    if (army_index == -1) {
        struct Sarge *obj = 0;
        return (unsigned int)(obj->vehicle);
    }
    struct Army *army = Army_Get(army_index);
    return (unsigned int)(army->sarge.vehicle);
}

/* 0x449190 */
void AM_FASTCALL Sarge_DropSlotItem(struct Sarge *sarge, int32_t item_slot, uint32_t drop_position)
{
    struct MapObject *item;
    int32_t event_id;

    item = (struct MapObject *)sarge->slot_items[item_slot];
    if (item == NULL) {
        return;
    }

    sarge->slot_items[item_slot] = NULL;
    sarge->weapon_slots[item_slot] = NULL;
    if (item_slot == 0) {
        sarge->slot_items[0] = NULL;
        sarge->weapon_slots[0] = &sarge->primary_weapon;
    }

    Sarge_SelectWeapon(sarge, 0);

    event_id = sarge->event_id;
    sarge->linked_item = (int32_t)(intptr_t)item;
    if (event_id != 0) {
        uint32_t obj_id = sarge->object_id;
        int32_t arg2 = Event_PackItemAndWeapon(event_id, item->weapon->type);
        Event_Post(10, (uint32_t)arg2, obj_id, 1, 0);
        if (item->script_item_number != 0) {
            uint32_t obj_id2 = sarge->object_id;
            int32_t arg2_b = Event_PackItemPair(sarge->event_id, (int32_t)item->script_item_number);
            Event_Post(10, (uint32_t)arg2_b, obj_id2, 1, 0);
        }
    }

    item->carry_flags &= (uint8_t)~0x40;
    if (item->weapon->use_count == 0) {
        item->pickup_flags |= 0x24;
        Object_SetPositionAndCell((struct ObjectHeader *)item, (short *)(g_emptyPositionAddress));
        return;
    }

    item->pickup_flags = (uint8_t)((item->pickup_flags & 0xdf) | 0x40);
    Object_SetPositionAndCell((struct ObjectHeader *)item, (short *)(&drop_position));
    Sprite_ActivateChain((struct Sprite *)&item->embedded_sprite, 0);
    item->position_x = 10;
    item->position_y = 10;
    Sprite_SetPositionAndAngle((struct Sprite *)((int32_t)(intptr_t)&item->embedded_sprite), drop_position, (uint16_t)(drop_position >> 16), 0);
    item->drop_time = g_game->simulation_time_ms;
}

/* 0x4492b0 */
uint32_t ObjUntyped::Item_GetSlotCategory(void)
{
    int32_t item_type = (int32_t)this;
    struct Sarge *obj = (struct Sarge *)item_type;
    uint32_t idx = (uint32_t)(*(int32_t *)(obj->current_weapon) - 10);
    if (idx > 0x2e)
        return 1;
    if ((idx >= 1 && idx <= 3) || (idx >= 5 && idx <= 10) || idx == 13)
        return 2;
    if (idx == 11)
        return 1;
    return 0;
}

/* 0x449330 */
void AM_FASTCALL Sarge_PickUpItem(struct Sarge *sarge, struct MapObject *pickup_object, int32_t suppress_sound)
{
    uint32_t item_slot;
    int32_t weapon_type;
    struct Weapon *item;
    struct Army *army;
    int16_t max_count;
    uint8_t v;

    item_slot = ((struct ObjUntyped *)((int32_t)(intptr_t)pickup_object))->Item_GetSlotCategory();
    item = pickup_object->weapon;
    weapon_type = item->type;
    if (weapon_type >= 27 && weapon_type <= 56) {
        sarge->special_item_index = weapon_type - 26;
        pickup_object->pickup_flags |= 0x04;
        if (sarge->event_id == 0)
            goto	done;
        Event_Post(9, (uint32_t)Event_PackItemAndWeapon(sarge->event_id, pickup_object->weapon->type),
                  sarge->object_id, 1, 0);
        if (pickup_object->script_item_number == 0)
            goto	done;
        goto	second;
    }
    switch (weapon_type) {
    case 14:
        pickup_object->pickup_flags |= 0x04;
        break;
    case WEAPON_TOWER_RIFLE:
        if (OBJID_ARMY_PLUS1(sarge->object_id) == 1)
            Audio_StartSoundAtPercent(0x1394, 100);
        max_count = (int16_t)sarge->max_hit_points;
        sarge->hit_points += (uint16_t)(int16_t)((int32_t)pickup_object->weapon->effect_percent * max_count / 100);
        if ((int16_t)sarge->hit_points > max_count) {
            sarge->hit_points = (uint16_t)max_count;
        }
        pickup_object->pickup_flags |= 0x04;
        break;
    case 24:
        army = Army_Get((int32_t)OBJID_ARMY_PLUS1(sarge->object_id) - 1);
        v = (uint8_t)(army->strike_count + (uint8_t)pickup_object->weapon->use_count);
        army->strike_count = v;
        if ((int8_t)v > 3)
            army->strike_count = 3;
        pickup_object->pickup_flags |= 0x04;
        break;
    case 25:
        army = Army_Get((int32_t)OBJID_ARMY_PLUS1(sarge->object_id) - 1);
        v = (uint8_t)(army->paradrop_count + (uint8_t)pickup_object->weapon->use_count);
        army->paradrop_count = v;
        if ((int8_t)v > 3)
            army->paradrop_count = 3;
        pickup_object->pickup_flags |= 0x04;
        break;
    case 26:
        army = Army_Get((int32_t)OBJID_ARMY_PLUS1(sarge->object_id) - 1);
        v = (uint8_t)(army->recon_count + (uint8_t)pickup_object->weapon->use_count);
        army->recon_count = v;
        if ((int8_t)v > 3)
            army->recon_count = 3;
        pickup_object->pickup_flags |= 0x04;
        break;
    default:
        sarge->weapon_slots[item_slot] = item;
        sarge->slot_items[item_slot] = (struct ObjectHeader *)pickup_object;
        pickup_object->carry_flags |= 0x40;
        if ((int32_t)sarge->weapon_slot == (int32_t)item_slot)
            sarge->current_weapon = (struct Weapon *)(sarge->weapon_slots[item_slot]);
        Sprite_SetCurrentImage((int32_t)(intptr_t)pickup_object->weapon, (uint32_t)(uintptr_t)sarge);
        break;
    }
    if (suppress_sound == 0 && OBJID_ARMY_PLUS1(sarge->object_id) == 1)
        Audio_StartSoundWithText(g_weaponPickupSoundIds[pickup_object->weapon->type], 100);
    if (sarge->event_id == 0)
        goto	done;
    Event_Post(9, (uint32_t)Event_PackItemAndWeapon(sarge->event_id, pickup_object->weapon->type),
              sarge->object_id, 1, 0);
    if (pickup_object->script_item_number == 0)
        goto	done;
second:
    Event_Post(9, (uint32_t)Event_PackItemPair(sarge->event_id, (int32_t)pickup_object->script_item_number),
              sarge->object_id, 1, 0);
done:
    Sprite_DeactivateChain((struct Sprite *)&pickup_object->embedded_sprite, 0);
    pickup_object->pickup_flags |= 0x60;
    if (sarge->alternate_action_mode != 0 && item_slot == 1)
        Sarge_SelectWeapon(sarge, 1);
}

/* 0x4495c0 */
void AM_FASTCALL Sarge_PickUpItemAndNotify(struct Sarge *sarge, struct MapObject *pickup_object, int32_t suppress_sound)
{
    uint32_t item_slot;
    int32_t weapon_type;

    item_slot = ((struct ObjUntyped *)((int32_t)(intptr_t)pickup_object))->Item_GetSlotCategory();
    if (item_slot == 2U && sarge->alternate_action_mode != 0U) {
        if (OBJID_ARMY_PLUS1(pickup_object->object_id) == OBJID_ARMY_PLUS1(sarge->object_id)) {
            return;
        }
        weapon_type = pickup_object->weapon->type;
        if (weapon_type != 0x10 && weapon_type != 0x11 && weapon_type != 0x12 && weapon_type != 0x13) {
            return;
        }
    }
    if ((item_slot != 0U || pickup_object->weapon->type == 10) &&
        sarge->slot_items[item_slot] != NULL) {
        if (suppress_sound == 0 && OBJID_ARMY_PLUS1(sarge->object_id) == 1 &&
            ((struct ObjUntyped *)(sarge->sound_handle))->Sfx_IsPlaying() == 0U) {
            sarge->sound_handle = (uint32_t)Audio_PlaySfxAtObject(0x41f, (int32_t)(intptr_t)sarge);
        }
        return;
    }
    if (g_game->network_role == 0) {
        Sarge_PickUpItem(sarge, (struct MapObject *)((int32_t)(intptr_t)pickup_object), suppress_sound);
    } else if (g_game->network_role == 1) {
        Sarge_PickUpItem(sarge, (struct MapObject *)((int32_t)(intptr_t)pickup_object), suppress_sound);
        Net_QueueArmyObjectRecord((uint32_t)(uintptr_t)sarge, pickup_object, 2U, item_slot);
    }
}

/* 0x4496b0 */
uint32_t AM_FASTCALL Sarge_SendSlotItemMessage(struct Sarge *sarge, int32_t item_slot, uint32_t drop_position)
{
    struct ObjectHeader *item;
    int32_t message_action;
    int32_t army_index;

    if (item_slot == 0)
        return 0;

    item = sarge->slot_items[item_slot];
    message_action = g_game->network_role;

    if (message_action == 0) {
        Sarge_DropSlotItem(sarge, item_slot, drop_position);
    } else if (message_action == 1) {
        army_index = OBJID_ARMY_PLUS1((int32_t)sarge->object_id) - 1;
        if (((struct ObjUntyped *)(army_index))->Army_IsLocallyControlled() != 0 && item != NULL) {
            Object_SetPositionAndCell(item, (short *)(&sarge->position));
            Net_QueueArmyObjectRecord((uint32_t)sarge, item, 3, (uint32_t)item_slot);
            Sarge_DropSlotItem(sarge, item_slot, drop_position);
        }
    } else if (message_action == 2) {
        army_index = OBJID_ARMY_PLUS1((int32_t)sarge->object_id) - 1;
        if (((struct ObjUntyped *)(army_index))->Army_IsLocallyControlled() != 0 && item != NULL) {
            Object_SetPositionAndCell(item, (short *)(&sarge->position));
            Net_QueueArmyObjectRecord((uint32_t)sarge, item, 1, (uint32_t)item_slot);
        }
    }
    return 0;
}

/* 0x449770 */
uint32_t ObjUntyped::Sarge_Free(void)
{
    uint32_t sarge = (uint32_t)this;
    uint32_t sarge_ptr = sarge;
    ((struct Sarge *)((struct Sarge *)sarge_ptr))->FreeActionState();
    uint32_t name_owner = sarge_ptr;
    uint32_t free_result = ((struct ObjUntyped *)(name_owner))->Object_FreeName();
    return free_result;
}

/* 0x449790 */
uint32_t AM_FASTCALL Trooper_MapWeaponActionCode(const struct Trooper *trooper, uint16_t height)
{
    uint32_t edx = ((uint32_t)trooper & 0xffff0000u) | height;
    int32_t action_code = ((struct ObjUntyped *)(trooper->weapon_action_state))->ActionState_GetSequenceAction();
    return Action_TestHeightThreshold_edx((uint32_t)action_code, edx);
}

/* 0x4497b0 */
uint32_t Sarge_DrawClippedImage(void)
{
    struct Sarge *obj = NULL;
    struct Sprite *e4;
    struct Image *img;
    RECT dst, out;
    int32_t x, y;

    if (g_armies[0].active != 0)
        obj = &Army_Get(0)->sarge;

    if (obj->action_state == NULL || obj->vehicle != NULL)
        return 0;
    if (obj->countdown_ms > 0 && (obj->countdown_ms & 0x200) > 0x100)
        return 0;

    e4 = obj->action_state->sprite;
    if (e4->current_image == NULL || e4->x == 0 || e4->y == 0)
        return 0;

    img = *g_stripeMaskImages;
    x = e4->x - (img->source_rect.right >> 1);
    y = e4->current_image->height - e4->current_image->pivot_y + e4->y;
    dst.left = x;
    dst.top = y;
    dst.right = x + img->source_rect.right;
    dst.bottom = y + img->source_rect.bottom;

    if (Rect_Intersect(&g_viewportBounds, &dst, &out) != 0) {
        int32_t clip_offset_x = out.left - g_viewportBounds.left;
        int32_t clip_offset_y = out.top - g_viewportBounds.top;
        RECT src;
        src.left = out.left - x;
        src.top = out.top - y;
        src.right = (out.right - out.left) + src.left;
        src.bottom = (out.bottom - out.top) + src.top;
        Surface_RemapBackMask(clip_offset_x, clip_offset_y, (const unsigned char *)((uint32_t)(uintptr_t)(*g_stripeMaskImages)->shadow_runs), (struct Sprite *)(&src), (uint32_t)(uintptr_t)g_stripeRemapTable);
    }
    return 0;
}

/* 0x4498f0 */
uint32_t Sarge::StoreViewportRect(void)
{
    struct Sarge * sarge = this;
    uint64_t viewport_rect;

    Viewport_UpdateRectFromCenter();
    viewport_rect = Viewport_GetOriginAndSize();
    sarge->viewport_left = (int32_t)(uint32_t)viewport_rect;
    sarge->viewport_top = (int32_t)(uint32_t)(viewport_rect >> 32);
    sarge->view_rect[0] = (int16_t)((uint16_t)sarge->view_rect[0] - 0x40);
    sarge->view_rect[1] = (int16_t)((uint16_t)sarge->view_rect[1] - 0x40);
    sarge->view_rect[2] = (int16_t)((uint16_t)sarge->view_rect[2] + 0x80);
    sarge->view_rect[3] = (int16_t)((uint16_t)sarge->view_rect[3] + 0x80);
    return 0x80;
}

/* 0x449940 */
uint32_t IsNonZero_g_fireLatch(void)
{
    uint32_t control_flag = g_fireLatch;
    uint32_t is_enabled = 0;
    if (control_flag != 0) {
        is_enabled = 1;
    }
    return is_enabled;
}

/* 0x449950 */
uint32_t Trooper::UpdateWeaponAnimationIndex(void)
{
    struct Trooper * trooper = this;
  uint32_t animation_index = (uint32_t)(uintptr_t)trooper->weapon;
  if (trooper->weapon != NULL && trooper->weapon_action_state != NULL) {
    animation_index = ((struct ObjUntyped *)((uint32_t)trooper->weapon->type))->Weapon_GetAnimationIndex();
    ActionState_SetSpriteRow(trooper->weapon_action_state, (int32_t)animation_index);
  }
  return animation_index;
}

/* 0x449980 */
uint32_t ObjUntyped::Weapon_GetAnimationIndex(void)
{
    uint32_t weapon_type = (uint32_t)this;
    switch (weapon_type) {
    case WEAPON_GRENADE:
        return 1;
    case WEAPON_FLAME_THROWER:
        return 2;
    case WEAPON_BAZOOKA:
        return 3;
    case WEAPON_MORTAR:
        return 5;
    case WEAPON_RIFLE:
    case WEAPON_AUTO_RIFLE:
        return 0;
    case WEAPON_MINE:
    case WEAPON_EXPLOSIVE:
        return 6;
    case 20:
        return 4;
    default:
        return 0;
    }
}

/* 0x449a00 */
int32_t AM_FASTCALL Army_FindSargeAtCell(int32_t cell_x, int32_t cell_y)
{
    int32_t cell_index = (int32_t)g_mapCellWidth * cell_y + cell_x;

    for (int32_t i = 0; i < 4; i++) {
        struct Sarge *obj = &Army_Get(i)->sarge;
        if (obj->action_state != 0 && obj->cell == cell_index)
            return (int32_t)(intptr_t)obj;
    }
    return 0;
}
