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
#include "army.h"

#include "hybrid/093_army_8.h"

/* 0x4468c0 */
uint32_t ObjUntyped::Army_InitSargeObject(void)
{
    int32_t army_index = (int32_t)this;
    struct Obj4490d0 *obj = NULL;
    uint32_t army_type;

    AM_TRACE(0x4468c0);
    if (army_index != -1 && g_armies[army_index].active != 0) {
        obj = &Army_Get(army_index)->sarge_obj;
    }

    memset(obj, 0, 0xc2 * sizeof(uint32_t));
    ObjHead_449bd0(obj, (uint32_t)army_index, 5, 0, 0);

    army_type = ((struct ObjUntyped *)((uint32_t)army_index))->Obj4b4188_GetArray218Entry_418bb0();
    if ((army_type & 0xffff) == 0) {
        Obj5c_SetStringTruncatedAtCtrl((int32_t)(uintptr_t)obj, (char *)s_4bdf10);
        obj->field_0x06c = 0xc;
        return 0;
    }

    army_type = ((struct ObjUntyped *)((uint32_t)army_index))->Obj4b4188_GetArray218Entry_418bb0();
    if ((army_type & 0xffff) == 1) {
        Obj5c_SetStringTruncatedAtCtrl((int32_t)(uintptr_t)obj, (char *)s_4bdf04);
        obj->field_0x06c = 0xc;
        return 0;
    }

    army_type = ((struct ObjUntyped *)((uint32_t)army_index))->Obj4b4188_GetArray218Entry_418bb0();
    if ((army_type & 0xffff) == 2) {
        Obj5c_SetStringTruncatedAtCtrl((int32_t)(uintptr_t)obj, (char *)s_4bdef8);
        obj->field_0x06c = 0xc;
        return 0;
    }

    army_type = ((struct ObjUntyped *)((uint32_t)army_index))->Obj4b4188_GetArray218Entry_418bb0();
    if ((army_type & 0xffff) == 3) {
        Obj5c_SetStringTruncatedAtCtrl((int32_t)(uintptr_t)obj, (char *)s_4bdeec);
    }
    obj->field_0x06c = 0xc;
    return 0;
}

/* 0x4469b0 */
uint32_t AM_FASTCALL Map_IsCellXYInBoundsAndNotBlocked_4469b0(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x4469b0);
    int esi;
    esi = arg_1;
    int edx;
    edx = arg_2;
    uint16_t ax;
    uint16_t cx;

    if (esi < 0) goto	L_false;
    if (edx < 0) goto	L_false;

    ax = g_4e368c;
    if (esi >= ax) goto	L_false;

    cx = g_4e2ef0;
    if (edx >= cx) goto	L_false;

    if (((struct ObjUntyped *)(esi + edx * ax))->Map_IsCellAtLeast0fOrVehicleBlocked() == 0) {
        return 1;
    }

L_false:
    return 0;
}

/* 0x4469f0 */
uint32_t ObjUntyped::fn_4469f0(void)
{
    uint32_t this_arg = (uint32_t)this;
    AM_TRACE(0x4469f0);
    uint16_t divisor = g_4e368c;
    uint32_t quotient = this_arg / divisor;
    uint32_t remainder = this_arg % divisor;
    int32_t x = (int32_t)remainder;
    int32_t y = (int32_t)quotient;
    int32_t y_minus_one = y - 1;
    int32_t y_plus_one = y + 1;
    uint32_t result = 0;

    if (Map_IsCellXYInBoundsAndNotBlocked_4469b0(x, y_minus_one))
        result |= 0x01;
    if (Map_IsCellXYInBoundsAndNotBlocked_4469b0(x - 1, y_minus_one))
        result |= 0x02;
    if (Map_IsCellXYInBoundsAndNotBlocked_4469b0(x - 1, y))
        result |= 0x04;
    if (Map_IsCellXYInBoundsAndNotBlocked_4469b0(x - 1, y_plus_one))
        result |= 0x08;
    if (Map_IsCellXYInBoundsAndNotBlocked_4469b0(x, y_plus_one))
        result |= 0x10;
    ++x;
    if (Map_IsCellXYInBoundsAndNotBlocked_4469b0(x, y_plus_one))
        result |= 0x20;
    if (Map_IsCellXYInBoundsAndNotBlocked_4469b0(x, y))
        result |= 0x40;
    if (Map_IsCellXYInBoundsAndNotBlocked_4469b0(x, y_minus_one))
        result |= 0x80;

    return result;
}

/* 0x446ad0 */
uint32_t AM_FASTCALL Map_PointWeightAtLeast0f_446ad0(struct Obj4490d0 *obj, struct Obj4490d0 *chain, uint32_t point_xy)
{
    AM_TRACE(0x446ad0);
    int16_t *point = (int16_t *)&point_xy;
    int32_t cell;
    int32_t weight;
    int32_t kind;
    uint8_t flags;

    if (Rect_ContainsPoint16(&g_4e3014, &point_xy) == 0) {
        return 1;
    }

    cell = (int32_t)(point[1] >> 4) * (int32_t)g_4e368c + (int32_t)(point[0] >> 4);

    if (obj->field_0x26c != 0) {
        return ((struct ObjUntyped *)(cell))->Map_IsCellAtLeast0fOrVehicleBlocked();
    }

    flags = ((uint8_t *)(uintptr_t)g_mapCellFlags)[cell];
    weight = ((uint32_t)flags >> 2) & 0x10;

    if ((uint32_t)(uintptr_t)chain == 0xffffffffu) {
        chain = (struct Obj4490d0 *)(uintptr_t)((struct ObjUntyped *)(point))->Grid_CollectHitsAtPoint();
    }

    while (chain != NULL) {
        kind = (int32_t)(((uint32_t)chain->field_0x000 >> 0x16) & 0xf);
        switch (kind) {
        case 3:
        case 10:
            weight += 0x10;
            break;
        case 7:
        case 8:
        case 9:
            weight += chain->field_0x06f;
            break;
        default:
            break;
        }
        chain = (struct Obj4490d0 *)(uintptr_t)chain->field_0x060;
    }

    return (uint32_t)(weight >= 0xf);
}

/* 0x446bb0 */
uint32_t ObjUntyped::Map_DrawPixelsWeightAtLeast0f_446bb0(void)
{
    uint32_t saved_ecx = (uint32_t)this;
    AM_TRACE(0x446bb0);

    (void)saved_ecx;
    if (DDraw_LockBackSurfaceIfUnlocked() == 0) {
        return 0;
    }

    const RECT *viewport = &g_4e2fd4_viewport;
    int32_t width = (int32_t)((uint32_t)viewport->right - (uint32_t)viewport->left);
    g_4e2db8 = 0xff;
    for (int32_t x = 0; x < width; ++x) {
        for (int32_t y = 0;
             y < (int32_t)((uint32_t)viewport->bottom - (uint32_t)viewport->top);
             ++y) {
            struct Point16 point = {(uint16_t)x, (uint16_t)y};
            ((struct Point16 *)(&point))->Vec2s16_AddOffsetFrom4e2de8();

            struct Obj4490d0 *obj = NULL;
            if (g_armies[0].active != 0) {
                obj = &Army_Get(0)->sarge_obj;
            }

            uint32_t point_xy = (uint32_t)(uint16_t)point.x |
                                ((uint32_t)(uint16_t)point.y << 16);
            if (Map_PointWeightAtLeast0f_446ad0(obj, (struct Obj4490d0 *)(intptr_t)-1,
                                                point_xy) != 0) {
                Gfx_PutPixelCurrentColor(x, y);
            }
        }
        width = (int32_t)((uint32_t)viewport->right - (uint32_t)viewport->left);
    }
    return DDraw_UnlockBackSurfaceIfLocked();
}

static int32_t alt_dir(int32_t i, int32_t base)
{
    int32_t step = (i & 1) ? 15 - (i >> 1) : (i >> 1) + 1;
    int32_t v = (step << 4) + base;
    int32_t s = v >> 31;
    return ((((v ^ s) - s) & 0xff) ^ s) - s;
}

/* 0x446c70 */
uint32_t AM_FASTCALL Obj4490d0_StepMoveWithBlockedDirSearch_446c70(struct Obj4490d0 *self_, uint32_t unused_edx)
{
    AM_TRACE(0x446c70);
    struct ActionState * obj;
    obj = self_->field_0x268;
    uint32_t r;
    r = 0;
    int32_t state, a, b, c;
    uint32_t p, local;
    int32_t i;

    if (obj == NULL)
        return ObjHead_SetPositionAndNotifyCellChange((uint32_t)(uintptr_t)self_, (uint32_t)(uintptr_t)&self_->field_0x004);

    if (self_->countdown_ms > 0) {
        int32_t t;
        t = self_->countdown_ms - (int32_t)g_game->frame_delta_ms;
        self_->countdown_ms = t;
        if (t < 0)
            self_->countdown_ms = 0;
    }

    state = self_->action;
    int busy;
    busy = 0;
    if (state >= 15) {
        if (state <= 17) {
            if (Obj4395b0_Code14OrSeq_439f40(state, obj) != 0)
                busy = 1;
        } else if (state == 20) {
            busy = 1;
        }
    }

    if (busy) {
        if (((struct ObjUntyped *)((((int32_t)self_->field_0x000 >> 26) & 7) - 1))->Army_IsOccupied_41ac10() == 0)
            return r;
        return ((struct Obj4490d0 *)(self_))->Obj4490d0_ReleaseAndNotify_448590();
    }

    state = self_->action;
    if (state == 22) {
        if (self_->vehicle != NULL) {
            ObjHead_SetPositionAndNotifyCellChange((uint32_t)(uintptr_t)self_, (uint32_t)(uintptr_t)&self_->vehicle->packed_point);
            ((struct ActionState *)(self_->field_0x268))->Obj4395b0_SetPointAndDir_4396c0(self_->field_0x004);
            Obj4490d0_ControlLoopedAudioIfField2D0_418ac0();
        } else {
            ObjHead_SetPositionAndNotifyCellChange((uint32_t)(uintptr_t)self_, (uint32_t)(uintptr_t)&self_->field_0x004);
        }
        return Obj4395b0_SetAction_439c50(self_->action, self_->field_0x06c, self_->field_0x074, 1, (struct ActionState *)((int32_t)(intptr_t)obj));
    }

    int move;
    move = 1;
    int32_t m_state, m_x, m_dir;
    if (state >= 15 && state <= 17) {
        m_state = state; m_x = self_->field_0x06c; m_dir = self_->field_0x074;
    } else if (self_->field_0x26c != 0) {
        uint32_t v;
        v = Obj43b480_ComputeAndStorePos_439fa0(self_->action, 12, self_->field_0x074, 0, obj);
        int16_t di;
        di = (int16_t)v;
        int16_t bp;
        bp = (int16_t)(v >> 16);
        if (Army_FindItemAtCell((uint32_t)(int32_t)(di >> 4), (uint32_t)(int32_t)(bp >> 4)) != 0) {
            if ((uint16_t)di != self_->field_0x004_low || (uint16_t)bp != self_->point_y)
                self_->action = 19;
        }
        if (((struct ObjUntyped *)((int32_t)(int16_t)(bp >> 4) * (int32_t)g_4e368c + (int32_t)(int16_t)(di >> 4)))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0)
            self_->action = 19;
        m_state = self_->action; m_x = 12; m_dir = self_->field_0x074;
    } else {
        uint32_t e;
        e = Map_PointWeightAtLeast0f_446ad0(self_, (struct Obj4490d0 *)((void *)-1), self_->field_0x004);
        int done;
        done = 0;
        move = 1;
        if (((struct ObjUntyped *)((((int32_t)self_->field_0x000 >> 26) & 7) - 1))->Army_IsOccupied_41ac10() != 0 &&
            self_->heading != self_->field_0x074) {
            p = Obj43b480_ComputeAndStorePos_439fa0(self_->action, self_->field_0x06c, self_->heading, 1, obj);
            if (Map_PointWeightAtLeast0f_446ad0((struct Obj4490d0 *)((int32_t)(intptr_t)self_), (struct Obj4490d0 *)((void *)-1), p) == 0) {
                p = Obj43b480_ComputeAndStorePos_439fa0(self_->action, self_->field_0x06c, self_->heading, 0, obj);
                if (Map_PointWeightAtLeast0f_446ad0((struct Obj4490d0 *)((int32_t)(intptr_t)self_), (struct Obj4490d0 *)((void *)-1), p) == 0) {
                    self_->field_0x074 = self_->heading;
                    done = 1;
                }
            }
        }
        if (!done) {
            int jump_to_82;
            jump_to_82 = 0;
            if (g_4f73d0 != 0 || e != 0) {
                local = Obj43b480_ComputeAndStorePos_439fa0(self_->action, self_->field_0x06c, self_->field_0x074, 1, obj);
                if (Rect_ContainsPoint16(&g_4e3014, &local) != 0)
                    jump_to_82 = 1;
            }
            if (!jump_to_82) {
                p = Obj43b480_ComputeAndStorePos_439fa0(self_->action, self_->field_0x06c, self_->field_0x074, 0, obj);
                if (Map_PointWeightAtLeast0f_446ad0((struct Obj4490d0 *)((int32_t)(intptr_t)self_), (struct Obj4490d0 *)((void *)-1), p) != 0) {
                    b = self_->field_0x06c;
                    a = self_->action;
                    c = self_->field_0x074;
                    self_->action = 19;
                    Obj4395b0_SetAction_439c50(19, b, c, 1, (struct ActionState *)((int32_t)(intptr_t)obj));
                    int found;
                    found = 0;
                    int32_t dir;
                    dir = 0;
                    for (i = 0; i < 4; i++) {
                        dir = alt_dir(i, c);
                        p = Obj43b480_ComputeAndStorePos_439fa0(a, b, dir, 1, obj);
                        if (Map_PointWeightAtLeast0f_446ad0((struct Obj4490d0 *)((int32_t)(intptr_t)self_), (struct Obj4490d0 *)((void *)-1), p) == 0) {
                            p = Obj43b480_ComputeAndStorePos_439fa0(a, b, dir, 0, obj);
                            if (Map_PointWeightAtLeast0f_446ad0((struct Obj4490d0 *)((int32_t)(intptr_t)self_), (struct Obj4490d0 *)((void *)-1), p) == 0) {
                                found = 1;
                                break;
                            }
                        }
                    }
                    if (found) {
                        self_->field_0x074 = dir;
                        self_->action = a;
                        self_->field_0x06c = b;
                        Obj4395b0_SetAction_439c50(a, b, dir, 1, (struct ActionState *)((int32_t)(intptr_t)obj));
                    }
                    move = 0;
                    goto	tail;
                }
                p = Obj43b480_ComputeAndStorePos_439fa0(self_->action, self_->field_0x06c, self_->field_0x074, 1, obj);
                if (Map_PointWeightAtLeast0f_446ad0((struct Obj4490d0 *)((int32_t)(intptr_t)self_), (struct Obj4490d0 *)((void *)-1), p) != 0) {
                    int32_t dir;
                    dir = 0;
                    int found;
                    found = 0;
                    for (i = 0; i < 4; i++) {
                        dir = alt_dir(i, self_->field_0x074);
                        p = Obj43b480_ComputeAndStorePos_439fa0(self_->action, self_->field_0x06c, dir, 1, obj);
                        if (Map_PointWeightAtLeast0f_446ad0((struct Obj4490d0 *)((int32_t)(intptr_t)self_), (struct Obj4490d0 *)((void *)-1), p) == 0) {
                            found = 1;
                            break;
                        }
                    }
                    if (found) {
                        p = Obj43b480_ComputeAndStorePos_439fa0(self_->action, self_->field_0x06c, dir, 0, obj);
                        Map_PointWeightAtLeast0f_446ad0((struct Obj4490d0 *)((int32_t)(intptr_t)self_), (struct Obj4490d0 *)((void *)-1), p);
                        self_->field_0x074 = dir;
                    }
                }
            }
        }
        Obj4395b0_SetAction_439c50(self_->action, self_->field_0x06c, self_->field_0x074, 1, (struct ActionState *)((int32_t)(intptr_t)obj));
        move = 0;
        goto	tail;
    }
    if (move)
        Obj4395b0_SetAction_439c50(m_state, m_x, m_dir, 1, (struct ActionState *)((int32_t)(intptr_t)obj));

tail:
    self_->field_0x084 = self_->field_0x07c;
    self_->field_0x080 = self_->last_action;
    local = ((struct ActionState *)(obj))->Obj_GetPtr1cField10_43a2e0();
    ObjHead_SetPositionAndNotifyCellChange((uint32_t)(uintptr_t)self_, (uint32_t)(uintptr_t)&local);
    self_->last_action = self_->action;
    self_->field_0x07c = self_->field_0x074;
    self_->field_0x008_low = (uint16_t)obj->last_direction;
    if (self_->field_0x290 != NULL) {
        const int32_t *kind = (const int32_t *)self_->weapon_slots[2];
        if (*kind >= 15 && *kind <= 19)
            ObjHead_SetPositionAndNotifyCellChange((uint32_t)(uintptr_t)self_->field_0x290, (uint32_t)(uintptr_t)&self_->field_0x004);
    }
    if (((struct ObjUntyped *)(self_->field_0x00c))->Map_IsCellAtLeast0fOrVehicleBlocked() == 0)
        self_->last_unblocked_pos = self_->field_0x004;
    if (Obj_WasSightedByArmyIndexRecently_449b10(0, self_) == 0)
        self_->flags_unsighted_0x4 |= 4;
    else
        self_->flags_unsighted_0x4 &= 0xfb;
    if (((struct ObjUntyped *)((((int32_t)self_->field_0x000 >> 26) & 7) - 1))->Army_IsOccupied_41ac10() != 0)
        Net_AppendMsgType0x14IfFieldsChanged_44b0e0(self_, 0);
    if (self_->heading_changed != 0)
        self_->aim_angle = (int16_t)self_->field_0x008_low;
    ((struct Weapon *)(self_->current_weapon))->Obj_AddGlobal4b3f70Field4c_ToField8();
    if (self_->field_0x26c != 0)
        ((struct Obj4490d0 *)((int32_t)(intptr_t)self_))->SetPaddedRectFromPoint_40e400();
    return r;
}

/* 0x447180 */
uint32_t AM_FASTCALL Field88PlusMinus8Mod256And0xF8_447180(struct Obj4490d0 *obj, uint32_t step)
{
    AM_TRACE(0x447180);
    int32_t value = obj->heading;

    if (step == 1) {
        value += 8;
    } else if (step == 2) {
        value -= 8;
    }

    uint32_t raw = (uint32_t)((struct ObjUntyped *)(value))->Math_Mod256_414160();
    uint32_t result = (raw & 0xffffff00U) | (raw & 0xf8U);
    obj->heading_changed = 1;
    obj->field_0x074 = (int32_t)result;
    obj->heading = (int32_t)result;
    return result;
}

/* 0x4471c0 */
int32_t AM_FASTCALL Obj4490d0_TurnHeadingByMouseOrStep_4471c0(struct Obj4490d0 *obj, int32_t mode)
{
    uint16_t v;
    int32_t r;

    AM_TRACE(0x4471c0);
    if (obj->heading_changed != 0) {
        obj->heading_changed = 0;
        v = (uint16_t)((uint16_t)(obj->heading << 8) + 8);
        g_69753c = v;
    } else {
        v = g_69753c;
    }
    if (g_mouse_dx != 0) {
        v -= (uint16_t)(int64_t)(g_mouse_dx * g_4bddd4);
        g_69753c = v;
    } else {
        uint32_t step;
#ifdef _MSC_VER
        if (g_697538 != 0)
            step = g_game->frame_delta_ms * g_4bdde4 / 1000;
        else
            step = g_game->frame_delta_ms * g_4bdde0 / 1000;
#else
        step = g_game->frame_delta_ms * (g_697538 != 0 ? g_4bdde4 : g_4bdde0) / 1000;
#endif
        if (mode == 1) {
            v += (uint16_t)step;
            g_69753c = v;
        } else if (mode == 2) {
            v -= (uint16_t)step;
            g_69753c = v;
        }
    }
    obj->aim_angle = (int16_t)(((int32_t)g_69753c + 8) >> 8);
    r = obj->aim_angle;
    obj->heading = r;
    obj->field_0x074 = r;
    return r;
}

/* 0x447290 */
uint32_t Obj4490d0::Obj_SetField68From6a547cBits_447290(void)
{
    struct Obj4490d0 * self = this;
    AM_TRACE(0x447290);

    int32_t state = ((struct ObjUntyped *)(self->field_0x268))->Obj4395b0_GetTable4b83b0Entry8_43a140();
    uint32_t flags = (uint32_t)g_controlInputBits;

    if (state == 0xc) {
        if ((flags & 0x200U) != 0) {
            if ((flags & 0x4U) != 0) {
                ArmySub124_UpdateFields6c70ByTable4b83b0Entry8_4473a0();
            }
            return 0;
        }
        if ((flags & 0x2U) != 0) {
            if ((flags & 0x100U) != 0 ||
                (((struct Weapon *)self->current_weapon)->kind == 3 &&
                 (flags & 0x1U) != 0)) {
                self->action = 1;
            } else {
                self->action = 0;
            }
            return 0;
        }
        if ((flags & 0x4U) != 0) {
            if (((struct Weapon *)self->current_weapon)->kind == 0x14) {
                self->action = 0xc;
            } else {
                self->action = 2;
            }
            return 0;
        }
        if ((flags & 0x1U) != 0) {
            self->action = 4;
            return 0;
        }
        self->action = self->field_0x06c;
        return 0;
    }

    if ((flags & 0x200U) != 0) {
        return 0;
    }
    if ((flags & 0x6U) == 0) {
        if ((flags & 0x1U) == 0) {
            self->action = self->field_0x06c;
        }
        return 0;
    }
    if (((struct Weapon *)self->current_weapon)->kind == 5 &&
        (flags & 0x1U) != 0) {
        return 0;
    }
    if (state == 0xb) {
        self->field_0x06c = 0xc;
        self->field_0x070 = 1;
        self->action = 0xc;
        return 1;
    }
    if (state == 0xd) {
        self->field_0x06c = 0xb;
        self->field_0x070 = 1;
        self->action = 0xb;
        return 1;
    }
    return 0;
}

/* 0x4473a0 */
uint32_t ArmySub124_UpdateFields6c70ByTable4b83b0Entry8_4473a0(void)
{
    AM_TRACE(0x4473a0);
    uint32_t eax = g_armies[0].active;
    struct Obj4490d0 *obj = NULL;

    if (eax != 0) {
        struct Army *army = Army_Get(0);
        eax = (uint32_t)(uintptr_t)army;
        obj = &army->sarge_obj;
    }

    struct ActionState *entry = obj->field_0x268;
    if (entry != NULL) {
        uint32_t result = (uint32_t)((struct ObjUntyped *)(entry))->Obj4395b0_GetTable4b83b0Entry8_43a140();
        result -= 0xb;
        if (result == 0) {
            obj->field_0x06c = 0xd;
            obj->field_0x070 = 1;
            return 0;
        }
        result--;
        if (result == 0) {
            obj->field_0x06c = 0xb;
            obj->field_0x070 = 1;
            return 0;
        }
        return result;
    }

    return eax;
}

/* 0x447400 */
uint32_t Army_SetFields6cAnd70IfField2d0Zero_447400(void)
{
    AM_TRACE(0x447400);
    struct Obj4490d0 *volatile base = NULL;

    if (g_armies[0].active != 0) {
        base = &Army_Get(0)->sarge_obj;
    }

    struct Obj4490d0 *obj = base;
    if (obj->vehicle == NULL) {
        obj->field_0x06c = 14;
        obj->field_0x070 = 1;
    }

    return (uint32_t)(uintptr_t)obj;
}

/* 0x447440 */
uint32_t ArmySub124_Init6c70IfField2d0Zero(void)
{
    AM_TRACE(0x447440);

    struct Obj4490d0 *volatile base = NULL;
    if (g_armies[0].active != 0) {
        base = &Army_Get(0)->sarge_obj;
    }

    struct Obj4490d0 *obj = base;
    if (obj->vehicle == NULL) {
        obj->field_0x06c = 0xc;
        obj->field_0x070 = 1;
    }

    return (uint32_t)(uintptr_t)obj;
}

/* 0x447480 */
uint32_t Obj4490d0::Obj_SetField68From6a547cBits_447480(void)
{
    struct Obj4490d0 * arg_1 = this;
    AM_TRACE(0x447480);
    struct ActionState *obj_268 = arg_1->field_0x268;
    ((struct ObjUntyped *)(obj_268))->Obj4395b0_GetTable4b83b0Entry8_43a140();
    uint32_t val = g_controlInputBits;
    if (!((val >> 8) & 2)) {
        return val;
    }
    if (val & 2) {
        arg_1->action = 10;
        return val;
    }
    if (val & 0x20) {
        arg_1->action = 9;
        return val;
    }
    if (val & 0x10) {
        arg_1->action = 8;
    }
    return val;
}

/* 0x4474c0 */
static struct Weapon *kind_of(struct Obj4490d0 *o)
{
    return (struct Weapon *)o->current_weapon;
}

/* 0x4474c0 */
uint32_t ArmySub124_UpdateSargeFromInputBits_4474c0(void)
{
    struct Obj4490d0 *obj;
    int32_t cur;
    int32_t sel;
    uint32_t r = 0;

    AM_TRACE(0x4474c0);
    if ((g_697518 & 1U) == 0U) {
        g_697518 |= 1U;
        if (g_armies[0].active == 0U) {
            g_obj_697520 = NULL;
        } else {
            g_obj_697520 = &Army_Get(0)->sarge_obj;
        }
    }
    if (g_game->sub_state != 1) {
        g_mouse_dx = 0;
        g_mouse_dy = 0;
        g_4fe464 = 0;
        g_4fe468 = 0;
    }
    obj = g_obj_697520;
    cur = ((struct ObjUntyped *)(obj->field_0x268))->Obj4395b0_GetTable4b83b0Entry8_43a140();
    obj = g_obj_697520;
    if (kind_of(obj)->kind == 0x14 && obj->field_0x06c == 0xd) {
        obj->field_0x06c = 0xb;
    }
    obj = g_obj_697520;
    if (cur == obj->field_0x06c) {
        obj->field_0x070 = 0;
    } else if (obj->field_0x070 != 0) {
        obj->action = obj->field_0x06c;
        return r;
    } else {
        obj->field_0x06c = cur;
    }

    if (g_controlInputBits & 1) {
        g_697538 = 1;
        g_4bddcc = 0x12c;
    } else if (g_697538 != 0) {
        int32_t t = (int32_t)g_4bddcc - (int32_t)g_game->frame_delta_ms;
        g_4bddcc = (uint32_t)t;
        if (t <= 0) {
            g_697538 = 0;
            g_4bddcc = 0;
        }
    }

    obj = g_obj_697520;
    sel = obj->field_0x268->action;
    switch ((uint32_t)sel <= 0x13u ? sel : -1) {
    case 0: case 1: case 2: case 3:
        Globals6969e0_Clear();
        r = ((struct Obj4490d0 *)(g_obj_697520))->Obj_SetField68From6a547cBits_447290();
        if (r != 0) {
            return r;
        }
        ((struct Obj4490d0 *)(g_obj_697520))->Obj_SetField68From6a547cBits_447480();
        if (g_controlInputBits & 1) {
            obj = g_obj_697520;
            switch (kind_of(obj)->kind) {
            case 2:
                ((struct ObjUntyped *)(0))->Globals6969e0_SetIfArgBelow2_43e660();
                obj = g_obj_697520;
                obj->action = 4;
                break;
            case 4: case 9:
                obj->action = 4;
                break;
            case 3: case 10: case 20:
                obj->action = 7;
                g_obj_697520->pending_action = sel;
                break;
            default:
                obj->action = 0xb;
                break;
            }
        }
        break;
    case 11: case 12: case 13: case 14: case 19:
        r = ((struct Obj4490d0 *)(obj))->Obj_SetField68From6a547cBits_447290();
        if (r != 0) {
            return r;
        }
        ((struct Obj4490d0 *)(g_obj_697520))->Obj_SetField68From6a547cBits_447480();
        if (g_controlInputBits & 1) {
            obj = g_obj_697520;
            if (kind_of(obj)->kind_flag != 0) {
                g_697540 = 1;
                obj->heading_changed = 0;
                obj->action = 4;
                g_obj_697520->pending_action = sel;
                obj = g_obj_697520;
                if (kind_of(obj)->kind == 2) {
                    obj->action = 4;
                    ((struct ObjUntyped *)(0))->Globals6969e0_SetIfArgBelow2_43e660();
                } else if (kind_of(obj)->kind == 5) {
                    ((struct ObjUntyped *)(1))->Globals6969e0_SetIfArgBelow2_43e660();
                }
            } else if (((struct Weapon *)((int32_t)(uintptr_t)obj->current_weapon))->Weapon_IntervalElapsed_446120() != 0) {
                ((struct Obj4490d0 *)(g_obj_697520))->Obj4490d0_FireOrUseCurrentWeapon_447c30();
                ((struct ObjE4 *)((struct ObjE4 *)g_obj_697520->current_weapon))->Obj_ClearWeaponElapsedMs_446110();
                obj = g_obj_697520;
                if (kind_of(obj)->kind == 0x17) {
                    obj->action = 0xb;
                }
            }
        }
        break;
    case 4:
        r = ((struct Obj4490d0 *)(obj))->Obj_SetField68From6a547cBits_447290();
        if (r != 0) {
            return r;
        }
        ((struct Obj4490d0 *)(g_obj_697520))->Obj_SetField68From6a547cBits_447480();
        if (g_controlInputBits & 1) {
            g_697540 = 1;
            obj = g_obj_697520;
            if (((struct Weapon *)(obj->current_weapon))->Value_IsNotOneOf_1_3_7_8_10() != 0) {
                obj->action = 4;
            } else {
                obj->action = 7;
            }
            g_obj_697520->pending_action = 4;
        } else {
            g_obj_697520->action = 7;
            if (g_697540 != 0) {
                int32_t k = kind_of(g_obj_697520)->kind;
                if (k == 2 || k == 5) {
                    uint32_t v = Anim_StopTriangleWave_43e760();
                    SetField19_4460e0((int32_t)(uintptr_t)g_obj_697520->current_weapon, v & 0xff);
                } else {
                    SetField19_4460e0((int32_t)(uintptr_t)g_obj_697520->current_weapon, 0x64);
                }
            }
        }
        break;
    case 7:
        if (g_697540 != 0) {
            obj->action = 7;
        } else {
            Anim_StopTriangleWave_43e760();
            g_obj_697520->action = g_obj_697520->pending_action;
            ((struct Obj4490d0 *)(g_obj_697520))->Obj_SetField68From6a547cBits_447290();
            ((struct Obj4490d0 *)(g_obj_697520))->Obj_SetField68From6a547cBits_447480();
        }
        break;
    case 8: case 9: case 10:
        obj->action = obj->field_0x06c;
        ((struct Obj4490d0 *)(g_obj_697520))->Obj_SetField68From6a547cBits_447480();
        break;
    default:
        break;
    }

    if (g_mouse_dx == 0 && (g_mouse_dy == 0 || g_4b8a94 != 0)) {
        if (g_controlInputBits & 0x200) {
            return r;
        }
        if (g_controlInputBits & 0x10) {
            g_obj_697520->timer_ms = 0;
            return Obj4490d0_TurnHeadingByMouseOrStep_4471c0(g_obj_697520, 1);
        }
        if (g_controlInputBits & 0x20) {
            g_obj_697520->timer_ms = 0;
            return Obj4490d0_TurnHeadingByMouseOrStep_4471c0(g_obj_697520, 2);
        }
        return r;
    }
    obj = g_obj_697520;
    if (obj->timer_ms < (int32_t)g_4bdddc) {
        return r;
    }
    obj->timer_ms = 0;
    return Obj4490d0_TurnHeadingByMouseOrStep_4471c0(g_obj_697520, 1);
}

/* 0x447940 */
void ArmySub124_SyncField68From6cOrClearField70_447940(void)
{
    struct Obj4490d0 *obj;

    AM_TRACE(0x447940);
    if ((g_697510 & 1U) == 0U) {
        g_697510 |= 1U;
        if (g_armies[0].active == 0U) {
            g_69751c = 0U;
        } else {
            g_69751c = (uint32_t)(uintptr_t)&Army_Get(0)->sarge_obj;
        }
    }
    obj = (struct Obj4490d0 *)(uintptr_t)g_69751c;
    if (obj->field_0x268 != NULL) {
        int32_t cur = ((struct ObjUntyped *)(obj->field_0x268))->Obj4395b0_GetTable4b83b0Entry8_43a140();
        if (cur == obj->field_0x06c || obj->field_0x070 == 0) {
            obj->field_0x070 = 0;
            return;
        }
        obj->action = obj->field_0x06c;
    }
}

/* 0x4479b0 */
uint32_t ArmySub124_RunFrameUpdate_4479b0(void)
{
    struct Obj4490d0 *obj;
    uint32_t r;

    AM_TRACE(0x4479b0);
    if ((g_697514 & 1U) == 0U) {
        g_697514 |= 1U;
        g_697524 = (uint32_t)(uintptr_t)&g_armies[g_697544].sarge_obj;
    }
    r = ReturnConst_0_4295c0();
    if (r != 0) {
        return r;
    }
    obj = (struct Obj4490d0 *)(uintptr_t)g_697524;
    if (obj->field_0x26c != 0) {
        return (uint32_t)(uintptr_t)obj;
    }
    if (g_4b8a88 == 1 || g_4b8a88 == 2) {
        ArmySub124_SyncField68From6cOrClearField70_447940();
        return 0;
    }
    if (obj->field_0x01c == 0) {
        return (uint32_t)(uintptr_t)obj;
    }
    obj->timer_ms += g_game->frame_delta_ms;
    if (g_4fe464 != 0) {
        g_controlInputBits |= 1;
    }
    if (g_4fe468 != 0 && g_mouseRight != 0) {
        g_controlInputBits |= 2;
    }
    obj = (struct Obj4490d0 *)(uintptr_t)g_697524;
    if (obj->vehicle != NULL) {
        return ((struct Vehicle *)(obj->vehicle))->Obj416430_ApplyDriveFireAndTurret_4182e0();
    }
    return ArmySub124_UpdateSargeFromInputBits_4474c0();
}

#ifdef _MSC_VER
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
#else
#define X87_OP __attribute__((noinline, optimize("unsafe-math-optimizations", "no-math-errno")))

static X87_OP long double x87_tan(long double x)
{
    return __builtin_tanl(x);
}

static X87_OP long double x87_atan2(long double y, long double x)
{
    return __builtin_atan2l(y, x);
}

static X87_OP long double x87_cos(long double x)
{
    return __builtin_cosl(x);
}

static X87_OP long double x87_sin(long double x)
{
    return __builtin_sinl(x);
}
#endif

/* 0x447a80 */
uint32_t AM_FASTCALL Obj_GetPointAdjustedByFrameOrHeading_447a80(struct Obj4490d0 *obj, struct tagPOINTS *out)
{
    AM_TRACE(0x447a80);
    out->x = obj->field_0x004_low;
    out->y = obj->point_y;

    if (obj->field_0x268 == NULL || obj->current_weapon == NULL)
        return 0;

    if (obj->current_weapon->kind != 11) {
        struct ObjE4 *sprite = obj->field_0x268->sprite;
        struct ObjE4Frame *frame = &sprite->frame_array[sprite->frame_index];
        out->x = (int16_t)((uint16_t)out->x + (uint16_t)frame->x_offset);
        out->y = (int16_t)((uint16_t)out->y + (uint16_t)frame->y_offset);
        return 0;
    }

    {
        long double degrees = (long double)obj->field_0x008_low *
            AM_AT(double, (uintptr_t)&g_4a0d48) *
            AM_AT(double, (uintptr_t)&g_4a0d50) -
            AM_AT(double, (uintptr_t)&g_4a0d58);
        long double radians = degrees * AM_AT(double, (uintptr_t)&g_4a0d60) *
            AM_AT(double, (uintptr_t)&g_4a0d68);
        long double direction;

        if (degrees <= AM_AT(double, (uintptr_t)&g_4a0d70) ||
            degrees > AM_AT(double, (uintptr_t)&g_4a0d78))
            direction = x87_atan2(x87_tan(radians),
                                  AM_AT(double, (uintptr_t)&g_4a0d80));
        else
            direction = x87_atan2(-x87_tan(radians),
                                  AM_AT(double, (uintptr_t)&g_4a0d88));

        out->x = (uint16_t)(int64_t)((long double)obj->field_0x004 *
            x87_cos(direction) * AM_AT(double, (uintptr_t)&g_4a0d90) +
            (long double)(int16_t)obj->field_0x004);
        out->y = (uint16_t)(int64_t)(x87_sin(direction) *
            AM_AT(double, (uintptr_t)&g_4a0d98) +
            (long double)(int16_t)obj->point_y);
    }
    return 0;
}

/* 0x447bb0 */
uint32_t ObjUntyped::ClearG697540IfArmyIsOccupied_447bb0(void)
{
    const uint32_t * arg_1 = (const uint32_t *)this;
    AM_TRACE(0x447bb0);
    int32_t idx = (int32_t)((*arg_1 >> 26) & 7u) - 1;
    uint32_t ret = ((struct ObjUntyped *)(idx))->Army_IsOccupied_41ac10();
    if (ret != 0) {
        g_697540 = 0;
    }
    return ret;
}

/* 0x447bd0 */
int32_t AM_FASTCALL fn_447bd0(struct tagPOINTS *arg_1, struct tagPOINTS *arg_2, int32_t arg_3)
{
    int32_t diff_y;
    double scaled;
    int64_t converted;
    uint32_t table_addr;
    int32_t value;
    int32_t diff_x;

    AM_TRACE(0x447bd0);
    POINTS *first = arg_1;
    POINTS *second = arg_2;

    diff_y = (int32_t)second->y - (int32_t)first->y;
    scaled = ((double)diff_y / (double)arg_3) * g_4a0da0;
    converted = (int64_t)scaled;

    table_addr = (uint32_t)(uintptr_t)a_4eb108 - ((uint32_t)converted << 2);
    value = *(int32_t *)(uintptr_t)table_addr;
    diff_x = (int32_t)second->x - (int32_t)first->x;
    if (diff_x > 0 && value > 0)
        value = 0x100 - value;
    return value;
}

/* 0x447c30 */
void Obj4490d0::Obj4490d0_FireOrUseCurrentWeapon_447c30(void)
{
    struct Obj4490d0 * arg_1 = this;
    uint32_t local_pos;
    struct Weapon *weapon;

    AM_TRACE(0x447c30);
    if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1(arg_1->field_0x000) - 1))->Army_IsOccupied_41ac10() != 0U) {
        g_697540 = 0U;
    }
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)arg_1))->Obj_Call449a90ForSlots0To3();
    Obj_GetPointAdjustedByFrameOrHeading_447a80(arg_1, (struct tagPOINTS *)&local_pos);

    weapon = arg_1->current_weapon;
    if (weapon->kind == 0x17) {
        int16_t max_hp;
        if ((int16_t)arg_1->field_0x01c >= (int16_t)arg_1->field_0x01e) {
            return;
        }
        if (OBJID_ARMY_PLUS1(arg_1->field_0x000) == 1) {
            Audio_StartSoundByIdWithPercentVolume(0x1394, 100);
        }
        weapon = arg_1->current_weapon;
        max_hp = (int16_t)arg_1->field_0x01e;
        arg_1->field_0x01c = (uint16_t)((int16_t)arg_1->field_0x01c +
            (int16_t)(((int32_t)weapon->effect_amount_percent * (int32_t)max_hp) / 100));
        if ((int16_t)arg_1->field_0x01c > max_hp) {
            arg_1->field_0x01c = (uint16_t)max_hp;
        }
    } else {
        uint32_t id = (uint32_t)arg_1->field_0x000;
        if (weapon->kind == 3) {
            uint32_t b2e8 = (uint32_t)arg_1->field_0x2e8;
            int32_t ac = (int32_t)arg_1->field_0x268->sprite->speed;
            int32_t c6 = (int32_t)arg_1->aim_angle;
            Obj_FireWeaponDispatch_445c70(
                (uint32_t)(OBJID_ARMY_PLUS1(id) - 1),
                weapon,
                (const struct tagPOINTS *)&local_pos,
                0,
                (uint32_t)c6,
                (uint32_t)ac,
                b2e8,
                id);
        } else {
            int32_t w28 = (int32_t)(int16_t)arg_1->fire_range;
            uint32_t b2e8 = (uint32_t)arg_1->field_0x2e8;
            uint32_t b25 = (uint32_t)arg_1->field_0x025;
            int32_t elev = ((struct ObjHead *)((struct ObjHead *)arg_1))->Obj_GetKindValuePlusCellNibble_449f20() + 1;
            Obj_FireWeaponDispatch_445c70(
                (uint32_t)(OBJID_ARMY_PLUS1(arg_1->field_0x000) - 1),
                arg_1->current_weapon,
                (const struct tagPOINTS *)&local_pos,
                elev,
                b25,
                (uint32_t)w28,
                b2e8,
                id);
        }
    }

    arg_1->weapon_kind = 0U;
    if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1(arg_1->field_0x000) - 1))->Army_IsOccupied_41ac10() != 0U) {
        weapon = arg_1->current_weapon;
        if (weapon->count > 0) {
            weapon->count = (int16_t)(weapon->count - 1);
            weapon = arg_1->current_weapon;
            if (weapon->count <= 0) {
                int32_t next_w = ((struct ObjUntyped *)(OBJID_ARMY_PLUS1(arg_1->field_0x000) - 1))->ArmySub124_GetField2c4ByArmyIndex();
                Army_SendMsgType0x19ForSlot_4496b0(arg_1, next_w, arg_1->field_0x004);
            }
        }
    }
}

/* 0x447d80 */
uint32_t Obj4490d0::Obj_StoreFireRangeAngleAndKind_447d80(void)
{
    struct Obj4490d0 * self = this;
    AM_TRACE(0x447d80);

    struct Weapon *weapon = (struct Weapon *)self->current_weapon;
    uint64_t res = GetFireRangeAndAngle_445fe0(
        weapon,
        &self->field_0x004,
        (int32_t)self->aim_angle,
        (struct ObjHead *)(uintptr_t)self->field_0x094);

    self->field_0x025 = (uint8_t)res;
    weapon = (struct Weapon *)self->current_weapon;
    self->field_0x028_low = (uint16_t)(res >> 32);
    self->weapon_kind = (uint8_t)weapon->kind;

    uint32_t ret;
    switch (weapon->kind) {
    case 3:
        ret = ((struct ObjHead *)((struct ObjHead *)self))->Obj_GetHighNibbleX4_From4e355c();
        ret = (ret & 0xFFFFFF00U) | ((ret + 5U) & 0xFFU);
        self->field_0x2e8 = (uint8_t)ret;
        return ret;
    case 4:
    case 9:
    case 10:
        ret = (uint32_t)Fire_TraceLine((uint32_t)(uintptr_t)self, 0U);
        self->field_0x2e8 = (uint8_t)ret;
        return ret;
    default:
        ret = ((struct ObjHead *)((struct ObjHead *)self))->Obj_GetHighNibbleX4_From4e355c();
        self->field_0x2e8 = (uint8_t)ret;
        return ret;
    }
}

/* 0x447e10 */
int32_t AM_FASTCALL Fire_TraceLine(uint32_t unit_address, uint32_t unused_edx)
{
    AM_TRACE(0x447e10);
    struct Obj4490d0 *unit = (struct Obj4490d0 *)(uintptr_t)unit_address;
    POINTS start;
    POINTS end;
    uint32_t cells[1000];
    (void)unused_edx;

    int32_t result = (int32_t)((struct ObjHead *)((struct ObjHead *)unit))->Obj_GetHighNibbleX4_From4e355c();
    double range = (int16_t)unit->field_0x028_low;
    uint8_t direction = unit->field_0x025;

    end.x = (SHORT)((uint16_t)(int64_t)(g_4ea778_dir_dx[direction] * range)
                    + unit->field_0x004_low);
    end.y = (SHORT)((uint16_t)(int64_t)(g_4e9f78_dir_dy[direction] * range)
                    + unit->point_y);
    start.x = unit->xy[0];
    start.y = unit->xy[1];
    if (Rect_ClipLineSegment(&start, &end, g_4e2ff4_rect) == 0)
        return result;

    uint32_t target = (uint32_t)((end.y >> 4) * g_4e368c + (end.x >> 4));
    int32_t count = (int32_t)Grid_TraceLineCells(unit->field_0x00c, target, cells);
    for (int32_t i = 0; i < count; i++) {
        uint32_t cell = cells[i];
        uint32_t width = g_4e368c;
        g_610188 = 1;
        POINTS center = {
            (SHORT)((cell % width << 4) + 8),
            (SHORT)((cell / width << 4) + 8)
        };

        for (struct Obj42ff20 *hit = Grid_ChainHitsInCellAtPoint(&center, &g_4e3568_grids[1], NULL);
             hit != NULL; hit = hit->field_0x060) {
            uint32_t id = hit->head.field_0x000;
            uint32_t kind = OBJID_KIND(id);
            if (kind != 3 && (kind < 5 || kind > 7))
                continue;

            int32_t army = (int32_t)((id >> 26) & 7) - 1;
            if (army != 0 && Army_GetDwordAt4f9194(0, army) == 0) {
                int32_t height = (int32_t)(((struct ObjHead *)(&hit->head))->Obj_GetHighNibbleX4_From4e355c() + 1u);
                int32_t limit = (int32_t)((uint32_t)((struct ObjHead *)((struct ObjHead *)unit))->Obj_GetKindValuePlusCellNibble_449f20() + 4u);
                g_610188 = 0;
                return height > limit ? limit : height;
            }
        }
    }
    g_610188 = 0;
    return result;
}

/* 0x447fc0 */
uint32_t AM_FASTCALL Obj46c390_ApplyDamage_447fc0(struct Obj46c390 *obj, int32_t amount, uint32_t cause, const int16_t *from, uint32_t source_id)
{
    AM_TRACE(0x447fc0);
    int32_t kind;
    int32_t old_hp;
    int32_t state;
    int32_t dir;
    uint32_t r;

    if (obj->field_0x2dc != 0)
        return (uint32_t)obj->field_0x2dc;
    if (obj->hit_points == 0)
        return 0;
    if (obj->obj_4395b0_ptr == NULL)
        return 0;

    switch (cause) {
    case 6:
        Audio_PlayBufferScaledByCategory1(0x3f6, (int32_t)(uintptr_t)obj);
        if (lib_rand() & 1)
            Rand_Call44cba0RandomTimes((uint32_t)(uintptr_t)from, obj->obj_4395b0_ptr->sprite->field_0x008, 0);
        break;
    case 3: case 4: case 7: case 0x41: case 0x42: case 0x45:
        if (((struct ObjUntyped *)(obj->hit_sound_handle))->Table4e3ac8_HasEntryFlag100_40fdd0() == 0)
            obj->hit_sound_handle = (uint32_t)Audio_PlayBufferScaledByCategory1(0x3f5, (int32_t)(uintptr_t)obj);
        break;
    default:
        break;
    }

    if (((struct ObjUntyped *)(((int32_t)obj->object_id >> 26 & 7) - 1))->Army_IsOccupied_41ac10() == 0)
        return Net_AppendMsgType0x14_44b190(obj, (uint32_t)amount, cause, (const struct Pair434450 *)((void *)from), source_id);

    kind = (int32_t)obj->object_id >> 26 & 7;
    if (((const uint8_t *)a_697527)[kind] != 0)
        return (uint32_t)kind;
    if (kind == 1 && g_invulnerable != 0)
        return g_invulnerable;

    if (obj->obj_4395b0_ptr != NULL) {
        if (((struct ObjUntyped *)(obj->obj_4395b0_ptr))->Obj4395b0_GetTable4b83b0Entry8_43a140() == 0xd) {
            int32_t part = amount >> 3;
            if (part == 0 && GetRandomInRange_432450(0, 7) == 1)
                part = amount;
            amount -= part;
        }
        if (((struct ObjUntyped *)((int32_t)(uintptr_t)obj->obj_4395b0_ptr))->Obj_IsField14In8To10_43a290() != 0) {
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
    r = Obj_Dispatch44f080_Type4_IfArgsMatch(obj, old_hp, obj->hit_points, obj->max_hit_points);

    if (obj->hit_points != 0) {
        int32_t new_pct, old_pct;
        if ((((int32_t)obj->object_id >> 26) & 7) != 1)
            return (r & 0xffff0000u) | (uint16_t)obj->hit_points;
        new_pct = obj->hit_points * 100 / obj->max_hit_points;
        old_pct = old_hp * 100 / obj->max_hit_points;
        if (old_pct <= 35 || new_pct > 35 || new_pct <= 5)
            return (uint32_t)old_pct;
        obj->low_health_sound_handle = Audio_StartSoundByIdWithPercentVolume(0x1393, 100);
        return (uint32_t)obj->low_health_sound_handle;
    }

    if (obj->field_0x020 != NULL && obj->field_0x020->kind == 3) {
        switch (cause) {
        case 0: case 8:
            state = 0x11;
            break;
        case 3: case 4: case 7: case 0x41: case 0x42: case 0x45:
            state = 0xf;
            Obj_PlaySoundWithZeroArg_434b90((uint16_t)obj->position[0], (uint16_t)obj->position[1], 0x8b,
                      (uint32_t)(uintptr_t)a_4b4878, 0x45, (uint32_t)state, 0, 1,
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
        Audio_PlayBufferScaledByCategory1(((const int32_t *)a_4bdde8)[(int32_t)lib_rand() % 8], (int32_t)(uintptr_t)obj);
        break;
    case 0x11:
        Audio_PlayBufferScaledByCategory1(0x3f7, (int32_t)(uintptr_t)obj);
        break;
    default:
        break;
    }

    dir = (int16_t)Math_AngleBetweenShortPoints(obj->position, from);
    if (dir == -1)
        dir = obj->direction;
    obj->death_state_code = state;
    obj->death_direction = dir;
    Obj_SetKilledAndCountKill_448440((struct Obj4490d0 *)(obj), ((int32_t)source_id >> 26 & 7) - 1);
    kind = (((int32_t)obj->object_id >> 26) & 7) - 1;
    if (kind == 0)
        return Audio_SetVolumeFromPercent(obj->low_health_sound_handle, 0, 0);
    return (uint32_t)kind;
}

#define OBJ_KIND(o) (((int32_t)(o)->field_0x000 >> 26) & 7)

/* 0x448440 */
uint32_t AM_FASTCALL Obj_SetKilledAndCountKill_448440(struct Obj4490d0 *obj, int32_t arg)
{
    uint32_t result;
    int32_t kind;

    AM_TRACE(0x448440);
    kind = OBJ_KIND(obj);
    obj->field_0x01c = 0;
    obj->rec4e30ec_index = 0;
    if (((struct ObjUntyped *)(kind - 1))->Army_IsOccupied_41ac10() != 0) {
        Net_SendMsg14((struct Obj4490d0 *)((uint32_t)(uintptr_t)obj), (uint32_t)arg);
        if (OBJ_KIND(obj) == 1)
            g_4b8a88 = 0;
    }
    if (arg >= 0) {
        g_armies[arg].kills_by_victim_army[OBJ_KIND(obj) - 1]++;
        g_armies[OBJ_KIND(obj) - 1].kill_count[arg]++;
        obj->killer_army = arg;
    } else {
        g_armies[OBJ_KIND(obj) - 1].kill_count[OBJ_KIND(obj) - 1]++;
        obj->killer_army = OBJ_KIND(obj) - 1;
    }
    obj->vehicle = NULL;
    if (obj->action == 0x10 && ((struct ObjUntyped *)(obj->field_0x268))->Obj4395b0_GetTable4b83b0Entry8_43a140() == 0xc)
        Rect_AppendRandomizedOctant_44d280(&obj->field_0x004, obj->field_0x074, obj->field_0x268->sprite->field_0x008);
    Army_SendMsgType0x19ForSlot_4496b0(obj, 2, obj->field_0x004);
    result = Army_SendMsgType0x19ForSlot_4496b0(obj, 1, obj->field_0x004);
    if (obj->released_object != NULL) {
        Nop_41d340();
        ((struct ObjUntyped *)(obj->released_object))->Obj_Unlink_423540();
        obj->released_object = NULL;
        result = Nop_41d340();
    }
    return result;
}

/* 0x448590 */
uint32_t Obj4490d0::Obj4490d0_ReleaseAndNotify_448590(void)
{
    struct Obj4490d0 * arg_1 = this;
    AM_TRACE(0x448590);

    int32_t type_idx;
    uint32_t result;
    int32_t field_0x068;
    struct ActionState *field_0x268;

    type_idx = (int32_t)((uint32_t)arg_1->field_0x000 >> 0x1a);
    type_idx &= 0x7;
    type_idx--;

    result = ((struct ObjUntyped *)(type_idx))->Army_IsOccupied_41ac10();
    if (result != 0) {
        ((struct ObjUntyped *)(arg_1))->Net_SendMsg15();
    }

    field_0x068 = arg_1->action;
    field_0x268 = arg_1->field_0x268;

    arg_1->vehicle = 0;

    if ((int32_t)field_0x068 < 15 || (int32_t)field_0x068 > 17 ||
        Obj4395b0_Code14OrSeq_439f40(field_0x068, field_0x268) == 0) {
        ((struct ObjUntyped *)((uint32_t)field_0x268))->Rect_AppendRandomizedRecords_44ccb0();
    } else {
        ((struct ObjUntyped *)((int32_t)field_0x268->sprite))->Pool698d88_AllocAndFillEntry_44d500();
    }

    arg_1->field_0x300 = arg_1->field_0x004;
    Obj_SetPosNotifyCell_44b080((uint32_t)arg_1, (uint32_t)&g_4e3aa4);

    ((struct Obj4490d0 *)(arg_1))->Obj_Free0x268And0x2c_ZeroShort1c_448650();

    type_idx = (int32_t)((uint32_t)arg_1->field_0x000 >> 0x1a);
    type_idx &= 0x7;
    arg_1->last_unblocked_pos = g_4e3aa4;

    type_idx--;
    if (type_idx == 0) {
        g_4b8a88 = 0;
    }

    ((struct SightedObject *)((struct SightedObject *)arg_1))->Obj_Dispatch44f080_Type3();

    if (arg_1->field_0x058 != 0) {
        uint32_t loc_10 = arg_1->field_0x000;
        int32_t var4;
        var4 = Obj4b4188_TableEntryPlusIndexTimes256(
            (int32_t)arg_1->field_0x058, (int32_t)arg_1->killer_army);
        Event_DispatchOrQueue(17, (uint32_t)var4, loc_10, 0, 0);
    }

    return 0;
}

/* 0x448650 */
void Obj4490d0::Obj_Free0x268And0x2c_ZeroShort1c_448650(void)
{
    struct Obj4490d0 * obj = this;
    AM_TRACE(0x448650);
    if (obj->field_0x268 != NULL) {
        ((struct ActionState *)(obj->field_0x268))->Obj4395b0_Free();
        obj->field_0x268 = NULL;
    }
    if (obj->released_object != NULL) {
        Nop_41d340();
        ((struct ObjUntyped *)(obj->released_object))->Obj_Unlink_423540();
        obj->released_object = NULL;
        Nop_41d340();
    }
    obj->field_0x01c = 0;
}

/* 0x4486a0 */
uint32_t ObjUntyped::Army_ClearField0x2d0AndFreeString_4486a0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4486a0);
    struct Obj4490d0 *obj = NULL;
    if (arg_1 != -1 && g_armies[arg_1].active != 0) {
        obj = &Army_Get(arg_1)->sarge_obj;
    }

    int32_t kind_index = (int32_t)(((uint32_t)obj->field_0x000 >> 26) & 7) - 1;
    if (((struct ObjUntyped *)(kind_index))->Army_IsOccupied_41ac10() != 0) {
        Obj4490d0_SendMsg18_44b1f0(obj, NULL, 3);
    }

    obj->vehicle = NULL;
    Obj_SetPosNotifyCell_44b080((uint32_t)(uintptr_t)obj, (uint32_t)(uintptr_t)&g_4e3aa4);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Game_FreeString();
    ((struct Obj4490d0 *)(obj))->Obj_Free0x268And0x2c_ZeroShort1c_448650();
    return 0;
}

/* 0x448720 */
static int32_t div2_trunc(int32_t x)
{
    return (x + (x < 0)) >> 1;
}

/* 0x448720 */
void AM_FASTCALL Obj4490d0_ScaleAndClamp_448720(struct Obj4490d0 *obj, int32_t a2)
{
    AM_TRACE(0x448720);
    uint8_t al = (uint8_t)List4fe4c0_ReadCurrentEntry_419120();

    if (al > 9) {
        if (a2 == 0)
            obj->field_0x01e = (uint16_t)(obj->field_0x01e * 3);
        obj->field_0x01c = (uint16_t)(obj->field_0x01c * 3);
    } else if (al > 7) {
        if (a2 == 0)
            obj->field_0x01e = (uint16_t)(div2_trunc(3 * (int16_t)obj->field_0x01e)
                                          + (int16_t)obj->field_0x01e);
        obj->field_0x01c = (uint16_t)(div2_trunc(3 * (int16_t)obj->field_0x01c)
                                      + (int16_t)obj->field_0x01c);
    } else if (al > 5) {
        if (a2 == 0)
            obj->field_0x01e = (uint16_t)(obj->field_0x01e << 1);
        obj->field_0x01c = (uint16_t)(obj->field_0x01c << 1);
    } else if (al > 3) {
        if (a2 == 0)
            obj->field_0x01e = (uint16_t)(div2_trunc((int16_t)obj->field_0x01e)
                                          + (int16_t)obj->field_0x01e);
        obj->field_0x01c = (uint16_t)(div2_trunc((int16_t)obj->field_0x01c)
                                      + (int16_t)obj->field_0x01c);
    }

    if ((int16_t)obj->field_0x01c >= (int16_t)obj->field_0x01e)
        obj->field_0x01c = obj->field_0x01e;
}

/* 0x4487e0 */
uint32_t AM_FASTCALL DeployUnit(void *unit, void *point, int16_t angle, int32_t named)
{
  AM_TRACE(0x4487e0);
  struct Obj4490d0 *obj = (struct Obj4490d0 *)unit;
  int16_t *xy = (int16_t *)point;
  int32_t army = (int32_t)((obj->field_0x000 >> 26) & 7) - 1;
  uint32_t packed;
  uint32_t cell;
  uint32_t row;
  struct ActionState *made;

  if (army != 0 && g_game->net_role == 0)
    obj->field_0x26c = 1;

  cell = (uint32_t)(int32_t)(int16_t)(xy[1] >> 4) * (uint32_t)g_4e368c
       + (uint32_t)(int32_t)(int16_t)(xy[0] >> 4);
  memcpy(&packed, xy, sizeof packed);
  if (Map_PointWeightAtLeast0f_446ad0(obj, (struct Obj4490d0 *)-1, packed) != 0 && named == 0) {
    fn_423710_log(s_4b2cd4, (const char *)(uintptr_t)((struct ArmyItem *)((struct ArmyItem *)obj))->FormatUnitString(),
                  (int32_t)xy[0], (int32_t)xy[1]);
    cell = Map_FindFirstCellInExpandingSquareRings((uintptr_t)obj, cell, 10, &ObjUntyped::Map_CellOrZeroIfBlockedOrKind3HitAt_41adf0);
    xy[0] = (int16_t)(((cell % g_4e368c) << 4) + 8);
    row = ((cell / g_4e368c) << 4) + 8;
    xy[1] = (int16_t)row;
    if (xy[0] == 0)
      return row;
  }

  obj->countdown_ms = 0x1388;
  ((struct Obj4490d0 *)(obj))->DeployUnit_Init();
  obj->field_0x034 = -1;
  obj->field_0x038 = -1;
  obj->field_0x03c = -1;
  obj->field_0x040 = -1;
  uint16_t stamp = (uint16_t)g_504c14;
  obj->field_0x01e = stamp;
  obj->field_0x01c = stamp;
  Obj4490d0_ScaleAndClamp_448720(obj, 0);
  made = (struct ActionState *)(uintptr_t)((struct ObjUntyped *)((int32_t)obj->field_0x000))->Obj4395b0_Create();
  obj->field_0x268 = made;
  ObjE4_SetField0C_414810(made->sprite, (int32_t)(uintptr_t)obj);
  memcpy(&packed, xy, sizeof packed);
  ((struct ActionState *)(made))->Obj4395b0_SetPointAndDir_4396c0(packed);
  ObjHead_SetPositionAndNotifyCellChange((uintptr_t)obj, (uintptr_t)xy);
  obj->field_0x074 = angle;
  obj->field_0x008_low = (int16_t)obj->field_0x074;
  obj->aim_angle = (int16_t)obj->field_0x074;
  obj->field_0x080 = 12;
  obj->last_action = 12;
  obj->field_0x06c = 12;
  obj->action = 12;
  obj->field_0x070 = 1;
  obj->heading_changed = 1;
  obj->last_unblocked_pos = obj->field_0x004;
  Node691968_CreateForOwner((uint32_t)army, 5, (struct Node691968Owner *)obj, 0);
  Obj_StoreGameField44AndField4ByIndex_449a90((int32_t)((obj->field_0x000 >> 26) & 7) - 1, obj);
  Obj_RecordSightingByArmy(obj, (struct SightedObject *)obj);
  obj->field_0x250 = obj->field_0x000;
  obj->field_0x098 = 1;
  obj->field_0x2ec = -1;
  obj->sound_handle = -1;
  obj->field_0x2f4 = -1;
  obj->field_0x2d4 = -2;
  if (named != 0)
    return Army_EnterVehicle(obj, (struct Vehicle *)(uintptr_t)named);
  return 0;
}

/* 0x4489c0 */
void Obj4490d0::DeployUnit_Init(void)
{
    struct Obj4490d0 * obj = this;
    AM_TRACE(0x4489c0);
    struct Weapon *record;
    void *first;

    if (obj->weapon_slots[0] == NULL) {
        record = Obj446190_Init_446190(&obj->weapon_record_0, (int32_t)g_504c0c, (int32_t)(int16_t)g_504c24);
        obj->weapon_slots[0] = record;
        ObjE4_SetCurrentImage_446700((int32_t)(uintptr_t)record, (uint32_t)(uintptr_t)obj);
    }

    first = obj->weapon_slots[0];
    obj->weapon_slots[1] = NULL;
    obj->weapon_slots[2] = NULL;
    obj->field_0x28c = NULL;
    obj->field_0x290 = NULL;
    obj->current_weapon = (struct Weapon *)(first);
}

/* 0x448a20 */
uint32_t AM_FASTCALL DeployUnit_NotifyAndCenterViewport(struct Obj4490d0 *self, uint32_t other, uint32_t deploy_data)
{
    AM_TRACE(0x448a20);
    uint32_t ret;
    int32_t state;

    ret = DeployUnit(self, (void *)(uintptr_t)other, deploy_data, 0);
    state = (int32_t)((self->field_0x000 >> 26) & 7u) - 1;
    ret = ((struct ObjUntyped *)(state))->Army_IsOccupied_41ac10();
    if (ret == 0)
        return ret;

    Obj4490d0_SendMsg18_44b1f0(self, NULL, 2);
    state = (int32_t)((self->field_0x000 >> 26) & 7u) - 1;
    if (state != 0)
        return ret;

    return Viewport_SetCenterClamped((int32_t)self->xy[0],
                     (int32_t)self->xy[1]);
}

/* 0x448a70 */
uint32_t AM_FASTCALL Obj_SetField2C8_448a70(struct Obj4490d0 *arg_1, uint32_t *arg_2, uint16_t arg_3)
{
    uint32_t value;

    AM_TRACE(0x448a70);
    value = *arg_2;
    arg_1->deploy_position = (int32_t)value;
    arg_1->field_0x2cc_low = arg_3;
    return value;
}

/* 0x448a90 */
uint32_t AM_FASTCALL Cheat_Telekinetic_SetViewportCenter_448a90(struct Obj4490d0 *obj, uint32_t x, uint16_t y)
{
    struct ActionState *sub;
    int16_t point[2];

    AM_TRACE(0x448a90);
    point[0] = (int16_t)x;
    point[1] = (int16_t)y;
    sub = obj->field_0x268;
    Obj_SetPosNotifyCell_44b080((uint32_t)obj, (uint32_t)point);
    Viewport_SetCenterClamped((int16_t)obj->field_0x004, (int16_t)(obj->field_0x004 >> 16));
    return ((struct ActionState *)(sub))->Obj4395b0_SetPointAndDir_4396c0((uint16_t)point[0] | ((uint32_t)(uint16_t)point[1] << 16));
}

/* 0x448ae0 */
uint32_t AM_FASTCALL Army_EnterVehicle(struct Obj4490d0 *obj, struct Vehicle *other)
{
    AM_TRACE(0x448ae0);

    if (obj->field_0x01c != 0) {
        obj->vehicle = other;
        other->reverse_link = obj;
        obj->action = 0x16;

        if (obj->released_object != NULL) {
            Nop_41d340();
            ((struct ObjUntyped *)(obj->released_object))->Obj_Unlink_423540();
            obj->released_object = NULL;
            Nop_41d340();
        }

        if (((struct ObjUntyped *)((((int32_t)obj->field_0x000) >> 26 & 7) - 1))->Army_IsOccupied_41ac10() != 0) {
            SetCurrentWeapon(obj, 0);
            Obj4490d0_SendMsg18_44b1f0(obj, other, 1);
        }
    }

    return 0;
}

/* 0x448b50 */
void Obj4490d0::Obj4490d0_UnlinkAndPlaceAtNearbyCell(void)
{
    struct Obj4490d0 * obj = this;
    AM_TRACE(0x448b50);
    struct Vehicle *linked = obj->vehicle;
    if (linked == NULL)
        return;

    ((struct Vehicle *)((intptr_t)linked))->Obj_RunAndClearIfField148Eq2();
    Obj_IncrementGridMaskAndSetField148((struct Vehicle *)((intptr_t)linked), 1);
    uint32_t cell = Map_FindFirstCellInExpandingSquareRings((uintptr_t)obj, obj->field_0x00c, 8, am_fnaddr_of(&ObjUntyped::Map_CellIfNotBlockedAndPointWeightBelow0f_448c80));
    uint32_t width = g_4e368c;
    uint32_t position = (uint16_t)((cell % width) << 4)
        | ((uint32_t)(uint16_t)((cell / width) << 4) << 16);
    ((struct ActionState *)(obj->field_0x268))->Obj4395b0_SetPointAndDir_4396c0(position);
    ObjHead_SetPositionAndNotifyCellChange((uintptr_t)obj, (uintptr_t)&position);

    obj->last_unblocked_pos = obj->field_0x004;
    linked->reverse_link = NULL;
    struct ActionState *sprite = obj->field_0x268;
    obj->vehicle = NULL;
    obj->action = 0xc;
    if (sprite != NULL) {
        struct ObjE4 *image = sprite->sprite;
        image->flags_linked_0x2 = (image->flags_linked_0x2 & ~0x40000000u) | 0x01000001u;
    }

    Node691968_CreateForOwner(OBJID_ARMY_PLUS1(obj->field_0x000) - 1, 5, (struct Node691968Owner *)((intptr_t)obj), 0);
    if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1(obj->field_0x000) - 1))->Army_IsOccupied_41ac10() == 0)
        return;

    struct Army *army = Army_Get(OBJID_ARMY_PLUS1(obj->field_0x000) - 1);
    Obj4490d0_SendMsg18_44b1f0(obj, NULL, 0);
    for (struct ArmyItem *item = army->items_begin; item < army->items_end; ++item) {
        if (item->field_0x0ac_link == linked)
            ArmyItem_41d8a0((struct ArmyItem *)((intptr_t)item), 0, g_4e3aa4);
    }
}

/* 0x448c80 */
uint32_t ObjUntyped::Map_CellIfNotBlockedAndPointWeightBelow0f_448c80(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x448c80);
    uint32_t esi = arg_1;
    uint32_t eax;
    uint16_t cx;
    uint16_t dx;
    struct Army *eax_army;
    uint32_t eax_addr;

    eax = ((struct ObjUntyped *)(esi))->Map_IsCellAtLeast0fOrVehicleBlocked();
    if (eax != 0) {
        return 0;
    }

    cx = g_4e368c;
    eax = esi;
    {
        uint32_t edx = 0;
        eax = eax / cx;
        dx = (uint16_t)(edx << 4);
    }
    eax = esi;
    {
        uint32_t edx = 0;
        eax = eax / cx;
        dx = (uint16_t)(eax << 4);
    }

    if (g_armies[0].active != 0) {
        eax = 0;
        eax_army = Army_Get(eax);
        eax_addr = (uint32_t)&eax_army->sarge_obj;
    } else {
        eax_addr = 0;
    }

    uint32_t result = Map_PointWeightAtLeast0f_446ad0((struct Obj4490d0 *)(eax_addr), (struct Obj4490d0 *)((uint32_t)-1), (uint32_t)dx | ((uint32_t)dx << 16));

    result = ~-(0 < result) & esi;
    return result;
}

/* 0x448cf0 */
int32_t ObjUntyped::Army0Obj_GetWeaponSlotWord0c(void)
{
    int32_t self_ = (int32_t)this;
    AM_TRACE(0x448cf0);

    int32_t result = 0;
    int32_t base = (int32_t)g_armies[0].active;

    if (base != 0) {
        struct Army *army = Army_Get(0);
        base = (int32_t)&army->sarge_obj;
    } else {
        base = 0;
    }

    if (base != 0) {
        struct Obj4490d0 **slot = (struct Obj4490d0 **)(base + self_ * 4 + 0x27c);
        if (*slot != 0) {
            result = (int16_t)(*slot)->field_0x00c;
        }
    }

    return result;
}

/* 0x448d30 */
void AM_FASTCALL Army_SetPtrTableEntryField0c_448d30(int32_t slot, int16_t count)
{
    struct Obj4490d0 *obj;
    struct Weapon *entry;

    AM_TRACE(0x448d30);

    if (g_armies[0].active != 0) {
        obj = &Army_Get(0)->sarge_obj;
    } else {
        obj = NULL;
    }

    entry = (struct Weapon *)obj->weapon_slots[slot];
    if (entry != NULL) {
        entry->count = count;
    }
}

/* 0x448d70 */
uint32_t ObjUntyped::Army0Obj_GetWeaponSlotFirstDword(void)
{
    int32_t slot = (int32_t)this;
    struct Obj4490d0 *obj;
    uint32_t *entry;

    AM_TRACE(0x448d70);

    if (g_armies[0].active != 0) {
        obj = &Army_Get(0)->sarge_obj;
    } else {
        obj = NULL;
    }

    entry = (uint32_t *)obj->weapon_slots[slot];
    if (entry != NULL) {
        return *entry;
    }
    return 0;
}

/* 0x448da0 */
uint32_t GetArmy0_448da0(void)
{
    AM_TRACE(0x448da0);
    if (g_armies[0].active != 0) {
        return (uint32_t)(uintptr_t)Army_Get(0);
    }
    return 0;
}

/* 0x448dc0 */
uint32_t Obj4490d0::Army_CycleWeaponSlotUntilSet(void)
{
    struct Obj4490d0 * self_ = this;
	AM_TRACE(0x448dc0);

	int32_t index;
	uint32_t result;

	index = (int8_t)self_->current_weapon_index;

	do {
		index++;
		if (index >= 3) {
			index = 0;
		}
		result = SetCurrentWeapon(self_, index);
	} while (result == 0);

	return result;
}

/* 0x448df0 */
uint32_t AM_FASTCALL SetCurrentWeapon(struct Obj4490d0 *obj, int32_t index)
{
    void *entry;

    AM_TRACE(0x448df0);
    if (obj->current_weapon_index == index)
        return 1;
    entry = obj->weapon_slots[index];
    if (entry == NULL)
        return 0;
    obj->current_weapon_index = (int8_t)index;
    obj->current_weapon = (struct Weapon *)(entry);
    if (((struct ObjUntyped *)(OBJID_ARMY_PLUS1(obj->field_0x000) - 1))->Army_IsOccupied_41ac10() != 0 && obj->field_0x01c != 0) {
        Net_AppendMsgType0x14IfFieldsChanged_44b0e0(obj, 1);
        Audio_PlayBufferScaledByCategory1(0x410, (int32_t)obj);
    }
    ((struct Trooper *)((int32_t)obj))->SetCurrentWeaponIndex_449950();
    return 1;
}

/* 0x448e60 */
int32_t ObjUntyped::ArmySub124_GetField2c4ByArmyIndex(void)
{
    int32_t army_index = (int32_t)this;
    AM_TRACE(0x448e60);

    struct Obj4490d0 * volatile obj = NULL;
    if (army_index != -1 && g_armies[army_index].active != 0) {
        obj = &Army_Get(army_index)->sarge_obj;
    }
    return (int32_t)obj->current_weapon_index;
}

/* 0x448eb0 */
uint32_t ArmySub124_IsSargeOrVehicleWeaponReady_448eb0(void)
{
    struct Obj4490d0 * volatile obj = NULL;
    struct Vehicle *linked;
    struct Weapon *weapon;

    AM_TRACE(0x448eb0);
    if (g_armies[0].active != 0)
        obj = &Army_Get(0)->sarge_obj;

    linked = obj->vehicle;
    if (linked != NULL)
        weapon = linked->weapon;
    else
        weapon = obj->current_weapon;

    return ((struct Weapon *)(weapon))->Weapon_IntervalElapsed_446120();
}

/* 0x448ee0 */
int32_t Army0_GetCurPercentOfMax_448ee0(void)
{
    struct Obj4490d0 *obj = NULL;
    int32_t count;
    int32_t quotient = 0;

    AM_TRACE(0x448ee0);
    if (g_armies[0].active != 0)
        obj = &Army_Get(0)->sarge_obj;

    count = (int16_t)obj->field_0x01e;
    if (count != 0) {
        int32_t maximum = (int16_t)obj->field_0x01c;
        quotient = (count - maximum) * 100 / count;
    }
    return 100 - quotient;
}

/* 0x448f30 */
uint32_t ArmySub124_GetCurPercentOfMax(void)
{
    AM_TRACE(0x448f30);
    if (g_armies[0].active == 0) {
        return 0;
    }

    struct Obj4490d0 *obj = &Army_Get(0)->sarge_obj;
    struct Vehicle *rec = obj->vehicle;
    if (rec == NULL) {
        return 0;
    }
    return (uint32_t)((struct Obj4490d0 *)((void *)rec))->Rec_GetCurPercentOfMax_4183f0();
}

/* 0x448f60 */
uint32_t Army0_SetBytes42dTo42fTo3_448f60(void)
{
    AM_TRACE(0x448f60);
    struct Army * army = Army_Get(0);
    army->limit_level_state3 = 3;
    army->limit_level_state2 = 3;
    army->limit_level_state4 = 3;
    return 0;
}

/* 0x448f80 */
int32_t Army_GetField0x42e_448f80(void)
{
	AM_TRACE(0x448f80);
	struct Army *army = Army_Get(0);
	return army->limit_level_state3;
}

/* 0x448f90 */
int32_t Army_GetField_42d(void)
{
    AM_TRACE(0x448f90);
    struct Army *army = Army_Get(0);
    return (int32_t)(uint8_t)(army->limit_level_state2);
}

/* 0x448fa0 */
int32_t Army0_GetField42f(void)
{
    AM_TRACE(0x448fa0);
    struct Army *army = Army_Get(0);
    return (int32_t)(uint8_t)army->limit_level_state4;
}

/* 0x448fb0 */
int32_t ObjUntyped::Army_DecrementCounter_42e(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x448fb0);
    struct Army *army = Army_Get(arg_1);
    int8_t val = army->limit_level_state3;
    val--;
    army->limit_level_state3 = val;
    return val;
}

/* 0x448fd0 */
int32_t ObjUntyped::Army_DecrementField_42d(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x448fd0);
    struct Army *army = Army_Get(arg_1);
    int8_t val = army->limit_level_state2;
    val--;
    army->limit_level_state2 = val;
    return val;
}

/* 0x448ff0 */
int32_t ObjUntyped::Army_DecrementField_42f(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x448ff0);
    struct Army *army = Army_Get(arg_1);
    int8_t val = army->limit_level_state4;
    val--;
    army->limit_level_state4 = val;
    return val;
}

/* 0x449010 */
int32_t Army_GetId16To21Minus1_449010(void)
{
    AM_TRACE(0x449010);

    struct Obj4490d0 *volatile obj = NULL;
    if (g_armies[0].active != 0) {
        obj = &Army_Get(0)->sarge_obj;
    }

    struct Vehicle *linked = obj->vehicle;
    if (linked == NULL) {
        return 0;
    }

    return (int32_t)((linked->packed_type_flags >> 16) & 0x3f) - 1;
}

/* 0x449040 */
uint32_t Army0Obj_GetField298(void)
{
    AM_TRACE(0x449040);
    if (g_armies[0].active == 0)
        return 0U;
    return Army_Get(0)->sarge_obj.field_0x298;
}

/* 0x449070 */
uint32_t Army0Obj_GetField4(void)
{
    const struct Obj4490d0 *volatile obj;

    AM_TRACE(0x449070);
    if (g_armies[0].active == 0U) {
        obj = NULL;
    } else {
        obj = &Army_Get(0)->sarge_obj;
    }
    return obj->field_0x004;
}

/* 0x449090 */
uint32_t ObjUntyped::Army_GetField128_449090(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x449090);
    if (arg_1 == -1) {
        return *(uint32_t *)(4);
    }
    if (!g_armies[arg_1].active) {
        return *(uint32_t *)(4);
    }
    struct Army *army = Army_Get(arg_1);
    return army->field_0x028;
}

/* 0x4490d0 */
struct Obj4490d0 * ObjUntyped::Army_GetObj4490d0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4490d0);
    if (arg_1 == -1) {
        return 0;
    }
    if (!g_armies[arg_1].active) {
        return 0;
    }
    struct Army *army = Army_Get(arg_1);
    return (struct Obj4490d0 *)&army->sarge_obj;
}

/* 0x449100 */
struct Obj4490d0 * ObjUntyped::ObjId_GetArmyObj4490d0(void)
{
    uint32_t id = (uint32_t)this;
    AM_TRACE(0x449100);
    int army = (int)OBJID_ARMY_PLUS1(id) - 1;
    if (g_armies[army].active == 0)
        return NULL;
    struct Army *a = Army_Get(army);
    return a->sarge_obj.field_0x000 == id ? &a->sarge_obj : NULL;
}

/* 0x449150 */
uint32_t ObjUntyped::Army_GetField3f4IfField1990Set_449150(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x449150);
    if (g_armies[arg_1].active == 0) {
        return 0;
    }
    if (arg_1 == -1) {
        struct Obj4490d0 *obj = 0;
        return (unsigned int)(obj->vehicle);
    }
    struct Army *army = Army_Get(arg_1);
    return (unsigned int)(army->sarge_obj.vehicle);
}

/* 0x449190 */
void AM_FASTCALL Obj_RemoveFromSlotAndDrop_449190(struct Obj4490d0 *obj, int32_t slot, uint32_t pos)
{
    struct MapObject *item;
    int32_t event_id;

    AM_TRACE(0x449190);

    item = (struct MapObject *)obj->slot_items[slot];
    if (item == NULL) {
        return;
    }

    obj->slot_items[slot] = NULL;
    obj->weapon_slots[slot] = NULL;
    if (slot == 0) {
        obj->slot_items[0] = NULL;
        obj->weapon_slots[0] = &obj->weapon_record_0;
    }

    SetCurrentWeapon(obj, 0);

    event_id = obj->field_0x058;
    obj->field_0x294 = (int32_t)(intptr_t)item;
    if (event_id != 0) {
        uint32_t obj_id = obj->field_0x000;
        int32_t arg2 = Pack_HighWordPlus0x80PlusLow_453980(event_id, item->weapon->kind);
        Event_DispatchOrQueue(10, (uint32_t)arg2, obj_id, 1, 0);
        if (item->item_number != 0) {
            uint32_t obj_id2 = obj->field_0x000;
            int32_t arg2_b = Dword_PackEcxHighEdxLow_453990(obj->field_0x058, (int32_t)item->item_number);
            Event_DispatchOrQueue(10, (uint32_t)arg2_b, obj_id2, 1, 0);
        }
    }

    item->field_0x071 &= (uint8_t)~0x40;
    if (item->weapon->count == 0) {
        item->field_0x070 |= 0x24;
        ObjHead_449bf0((struct ObjHead *)item, (short *)(a_4e3aa4));
        return;
    }

    item->field_0x070 = (uint8_t)((item->field_0x070 & 0xdf) | 0x40);
    ObjHead_449bf0((struct ObjHead *)item, (short *)(&pos));
    ObjE4_SetFlag1Chain_414770((struct ObjE4 *)&item->embedded_sprite, 0);
    item->field_0x08c = 10;
    item->position_y = 10;
    ObjE4_SetPointAndDir_414400((struct ObjE4 *)((int32_t)(intptr_t)&item->embedded_sprite), pos, (uint16_t)(pos >> 16), 0);
    item->drop_time_ms = g_game->time_ms_a;
}

/* 0x4492b0 */
uint32_t ObjUntyped::Obj_ClassifyTypeToCategory(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4492b0);
    struct Obj4490d0 *obj = (struct Obj4490d0 *)arg_1;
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
void AM_FASTCALL Obj4490d0_ApplyRecord_449330(struct Obj4490d0 *arg_1, struct MapObject *arg_2, int32_t arg_3)
{
    uint32_t slot;
    int32_t kind;
    struct Weapon *item;
    struct Army *army;
    int16_t max;
    uint8_t v;

    AM_TRACE(0x449330);
    slot = ((struct ObjUntyped *)((int32_t)(intptr_t)arg_2))->Obj_ClassifyTypeToCategory();
    item = arg_2->weapon;
    kind = item->kind;
    if (kind >= 27 && kind <= 56) {
        arg_1->field_0x298 = kind - 26;
        arg_2->field_0x070 |= 0x04;
        if (arg_1->field_0x058 == 0)
            goto	done;
        Event_DispatchOrQueue(9, (uint32_t)Pack_HighWordPlus0x80PlusLow_453980(arg_1->field_0x058, arg_2->weapon->kind),
                  arg_1->field_0x000, 1, 0);
        if (arg_2->item_number == 0)
            goto	done;
        goto	second;
    }
    switch (kind) {
    case 14:
        arg_2->field_0x070 |= 0x04;
        break;
    case 22:
        if (OBJID_ARMY_PLUS1(arg_1->field_0x000) == 1)
            Audio_StartSoundByIdWithPercentVolume(0x1394, 100);
        max = (int16_t)arg_1->field_0x01e;
        arg_1->field_0x01c += (uint16_t)(int16_t)((int32_t)arg_2->weapon->effect_amount_percent * max / 100);
        if ((int16_t)arg_1->field_0x01c > max) {
            arg_1->field_0x01c = (uint16_t)max;
        }
        arg_2->field_0x070 |= 0x04;
        break;
    case 24:
        army = Army_Get((int32_t)OBJID_ARMY_PLUS1(arg_1->field_0x000) - 1);
        v = (uint8_t)(army->limit_level_state2 + (uint8_t)arg_2->weapon->count);
        army->limit_level_state2 = v;
        if ((int8_t)v > 3)
            army->limit_level_state2 = 3;
        arg_2->field_0x070 |= 0x04;
        break;
    case 25:
        army = Army_Get((int32_t)OBJID_ARMY_PLUS1(arg_1->field_0x000) - 1);
        v = (uint8_t)(army->limit_level_state3 + (uint8_t)arg_2->weapon->count);
        army->limit_level_state3 = v;
        if ((int8_t)v > 3)
            army->limit_level_state3 = 3;
        arg_2->field_0x070 |= 0x04;
        break;
    case 26:
        army = Army_Get((int32_t)OBJID_ARMY_PLUS1(arg_1->field_0x000) - 1);
        v = (uint8_t)(army->limit_level_state4 + (uint8_t)arg_2->weapon->count);
        army->limit_level_state4 = v;
        if ((int8_t)v > 3)
            army->limit_level_state4 = 3;
        arg_2->field_0x070 |= 0x04;
        break;
    default:
        arg_1->weapon_slots[slot] = item;
        arg_1->slot_items[slot] = (struct ObjHead *)arg_2;
        arg_2->field_0x071 |= 0x40;
        if ((int32_t)arg_1->current_weapon_index == (int32_t)slot)
            arg_1->current_weapon = (struct Weapon *)(arg_1->weapon_slots[slot]);
        ObjE4_SetCurrentImage_446700((int32_t)(intptr_t)arg_2->weapon, (uint32_t)(uintptr_t)arg_1);
        break;
    }
    if (arg_3 == 0 && OBJID_ARMY_PLUS1(arg_1->field_0x000) == 1)
        Obj696eac_AddWrappedTextForKey(g_4bde08_by_kind[arg_2->weapon->kind], 100);
    if (arg_1->field_0x058 == 0)
        goto	done;
    Event_DispatchOrQueue(9, (uint32_t)Pack_HighWordPlus0x80PlusLow_453980(arg_1->field_0x058, arg_2->weapon->kind),
              arg_1->field_0x000, 1, 0);
    if (arg_2->item_number == 0)
        goto	done;
second:
    Event_DispatchOrQueue(9, (uint32_t)Dword_PackEcxHighEdxLow_453990(arg_1->field_0x058, (int32_t)arg_2->item_number),
              arg_1->field_0x000, 1, 0);
done:
    ObjE4_ClearBit0Chain_4147c0((struct ObjE4 *)&arg_2->embedded_sprite, 0);
    arg_2->field_0x070 |= 0x60;
    if (arg_1->field_0x26c != 0 && slot == 1)
        SetCurrentWeapon(arg_1, 1);
}

/* 0x4495c0 */
void AM_FASTCALL Obj4490d0_ApplyRecordAndSend_4495c0(struct Obj4490d0 *arg_1, struct MapObject *arg_2, int32_t arg_3)
{
    uint32_t slot;
    int32_t kind;

    AM_TRACE(0x4495c0);
    slot = ((struct ObjUntyped *)((int32_t)(intptr_t)arg_2))->Obj_ClassifyTypeToCategory();
    if (slot == 2U && arg_1->field_0x26c != 0U) {
        if (OBJID_ARMY_PLUS1(arg_2->object_id) == OBJID_ARMY_PLUS1(arg_1->field_0x000)) {
            return;
        }
        kind = arg_2->weapon->kind;
        if (kind != 0x10 && kind != 0x11 && kind != 0x12 && kind != 0x13) {
            return;
        }
    }
    if ((slot != 0U || arg_2->weapon->kind == 10) &&
        arg_1->slot_items[slot] != NULL) {
        if (arg_3 == 0 && OBJID_ARMY_PLUS1(arg_1->field_0x000) == 1 &&
            ((struct ObjUntyped *)(arg_1->sound_handle))->Table4e3ac8_HasEntryFlag100_40fdd0() == 0U) {
            arg_1->sound_handle = (uint32_t)Audio_PlayBufferScaledByCategory1(0x41f, (int32_t)(intptr_t)arg_1);
        }
        return;
    }
    if (g_game->net_role == 0) {
        Obj4490d0_ApplyRecord_449330(arg_1, (struct MapObject *)((int32_t)(intptr_t)arg_2), arg_3);
    } else if (g_game->net_role == 1) {
        Obj4490d0_ApplyRecord_449330(arg_1, (struct MapObject *)((int32_t)(intptr_t)arg_2), arg_3);
        Net_SendMsgType0x19((uint32_t)(uintptr_t)arg_1, arg_2, 2U, slot);
    }
}

/* 0x4496b0 */
uint32_t AM_FASTCALL Army_SendMsgType0x19ForSlot_4496b0(struct Obj4490d0 *arg_1, int32_t arg_2, uint32_t arg_3)
{
    struct ObjHead *item;
    int32_t mode;
    int32_t army;

    AM_TRACE(0x4496b0);
    if (arg_2 == 0)
        return 0;

    item = arg_1->slot_items[arg_2];
    mode = g_game->net_role;

    if (mode == 0) {
        Obj_RemoveFromSlotAndDrop_449190(arg_1, arg_2, arg_3);
    } else if (mode == 1) {
        army = (((int32_t)arg_1->field_0x000 >> 26) & 7) - 1;
        if (((struct ObjUntyped *)(army))->Army_IsOccupied_41ac10() != 0 && item != NULL) {
            ObjHead_449bf0(item, (short *)(&arg_1->field_0x004));
            Net_SendMsgType0x19((uint32_t)arg_1, item, 3, (uint32_t)arg_2);
            Obj_RemoveFromSlotAndDrop_449190(arg_1, arg_2, arg_3);
        }
    } else if (mode == 2) {
        army = (((int32_t)arg_1->field_0x000 >> 26) & 7) - 1;
        if (((struct ObjUntyped *)(army))->Army_IsOccupied_41ac10() != 0 && item != NULL) {
            ObjHead_449bf0(item, (short *)(&arg_1->field_0x004));
            Net_SendMsgType0x19((uint32_t)arg_1, item, 1, (uint32_t)arg_2);
        }
    }
    return 0;
}

/* 0x449770 */
uint32_t ObjUntyped::Call_Obj_Free0x268And0x2c_ZeroShort1c_ThenGame_FreeString_449770(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x449770);
    uint32_t esi = arg_1;
    ((struct Obj4490d0 *)((struct Obj4490d0 *)esi))->Obj_Free0x268And0x2c_ZeroShort1c_448650();
    uint32_t ecx = esi;
    uint32_t result = ((struct ObjUntyped *)(ecx))->Game_FreeString();
    return result;
}

/* 0x449790 */
uint32_t AM_FASTCALL Table4b83b0Entry8OfField268_Code_Map0B0C0DAtLeastEdx_449790(const struct Trooper *obj, uint16_t arg_2)
{
    AM_TRACE(0x449790);
    uint32_t edx = ((uint32_t)obj & 0xffff0000u) | arg_2;
    int32_t value = ((struct ObjUntyped *)(obj->field_0x268))->Obj4395b0_GetTable4b83b0Entry8_43a140();
    return fn_43a270_edx((uint32_t)value, edx);
}

/* 0x4497b0 */
uint32_t Army0Obj_BlitImage6975ec0Clipped(void)
{
    AM_TRACE(0x4497b0);
    struct Obj4490d0 *obj = NULL;
    struct ObjE4 *e4;
    struct Image *img;
    RECT dst, out;
    int32_t x, y;

    if (g_armies[0].active != 0)
        obj = &Army_Get(0)->sarge_obj;

    if (obj->field_0x268 == NULL || obj->vehicle != NULL)
        return 0;
    if (obj->countdown_ms > 0 && (obj->countdown_ms & 0x200) > 0x100)
        return 0;

    e4 = obj->field_0x268->sprite;
    if (e4->current_image == NULL || e4->x == 0 || e4->y == 0)
        return 0;

    img = *g_6975ec_images;
    x = e4->x - (img->source_rect.right >> 1);
    y = e4->current_image->image_height - e4->current_image->hotspot_y + e4->y;
    dst.left = x;
    dst.top = y;
    dst.right = x + img->source_rect.right;
    dst.bottom = y + img->source_rect.bottom;

    if (Rect_Intersect(&g_4e2fd4_viewport, &dst, &out) != 0) {
        int32_t dx = out.left - g_4e2fd4_viewport.left;
        int32_t dy = out.top - g_4e2fd4_viewport.top;
        RECT src;
        src.left = out.left - x;
        src.top = out.top - y;
        src.right = (out.right - out.left) + src.left;
        src.bottom = (out.bottom - out.top) + src.top;
        DDraw_RemapBackBufferRect_4066c0(dx, dy, (const unsigned char *)((uint32_t)(uintptr_t)(*g_6975ec_images)->field_0x030), (struct ObjE4 *)(&src), (uint32_t)(uintptr_t)g_4e2da8_table);
    }
    return 0;
}

/* 0x4498f0 */
uint32_t Obj4490d0::Obj_UpdateRect2E0FromViewport_4498f0(void)
{
    struct Obj4490d0 * self = this;
    uint64_t rect;

    AM_TRACE(0x4498f0);
    Viewport_UpdateRectFromCenter();
    rect = Viewport_GetOriginAndSize_40dda0();
    self->field_0x2e0 = (int32_t)(uint32_t)rect;
    self->field_0x2e4 = (int32_t)(uint32_t)(rect >> 32);
    self->rect[0] = (int16_t)((uint16_t)self->rect[0] - 0x40);
    self->rect[1] = (int16_t)((uint16_t)self->rect[1] - 0x40);
    self->rect[2] = (int16_t)((uint16_t)self->rect[2] + 0x80);
    self->rect[3] = (int16_t)((uint16_t)self->rect[3] + 0x80);
    return 0x80;
}

/* 0x449940 */
uint32_t g_697540_IsNonZero(void)
{
    AM_TRACE(0x449940);
    uint32_t ecx = g_697540;
    uint32_t eax = 0;
    if (ecx != 0) {
        eax = 1;
    }
    return eax;
}

/* 0x449950 */
uint32_t Trooper::SetCurrentWeaponIndex_449950(void)
{
    struct Trooper * self = this;
  AM_TRACE(0x449950);
  uint32_t result = (uint32_t)(uintptr_t)self->weapon;
  if (self->weapon != NULL && self->field_0x268 != NULL) {
    result = ((struct ObjUntyped *)((uint32_t)self->weapon->kind))->WeaponType_GetIndex_449980();
    Obj4395b0_SetIndex_439660(self->field_0x268, (int32_t)result);
  }
  return result;
}

/* 0x449980 */
uint32_t ObjUntyped::WeaponType_GetIndex_449980(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x449980);
    switch (arg_1) {
    case 2:
        return 1;
    case 3:
        return 2;
    case 4:
        return 3;
    case 5:
        return 5;
    case 9:
    case 10:
        return 0;
    case 11:
    case 12:
        return 6;
    case 20:
        return 4;
    default:
        return 0;
    }
}

/* 0x449a00 */
int32_t AM_FASTCALL Army_FindByCellIndex(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x449a00);
    int32_t edi;
    edi = 0;
    uint16_t di;
    di = g_4e368c;
    int32_t esi;
    esi = 0;

    edi = arg_2;
    edi = edi * (int32_t)di;
    edi = edi + arg_1;

    while (1) {
        int32_t ecx;
        ecx = esi;
        struct Army * army;
        army = Army_Get(ecx);
        int32_t ecx_val;
        ecx_val = army->field_0x08c;
        struct Obj4490d0 * obj;
        obj = &army->sarge_obj;

        if (ecx_val == 0) {
            goto	loop_continue;
        }

        if (obj->field_0x00c == edi) {
            goto	found;
        }

loop_continue:
        esi++;
        if (esi < 4) {
            continue;
        }
        break;
    }

    int32_t eax;
    eax = 0;

found:
    return eax;
}
