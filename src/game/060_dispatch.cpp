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
#include "obj431e70.h"

#include "hybrid/060_dispatch.h"

/* 0x4315f0 */
uint32_t AM_FASTCALL Rec4e30ec_SetField76_4315f0(struct MapObject *rec, struct AiKeyEntry *def, int32_t state)
{
    struct CellMask810 mask;
    struct ObjE4Image * img;
    img = NULL;
    struct ObjE4 * part;
    part = (struct ObjE4 *)&rec->embedded_sprite;
    uint32_t r;
    uint8_t flags;

    AM_TRACE(0x4315f0);
    if ((uint32_t)(uint8_t)rec->animation_state == (uint32_t)state) {
        return (uint8_t)rec->animation_state;
    }
    if (g_4bcd04 != 0) {
        img = (struct ObjE4Image *)Objects_AcquireByKey((uint32_t)(int32_t)rec->field_0x068,
                                             (uint32_t)(int32_t)rec->field_0x06a, (uint32_t)state);
        if (img == NULL) {
            ObjE4_BuildCellMaskAndApplyToGrids_40d3a0((int32_t)rec, NULL);
            goto	reset;
        }
        ObjE4_BuildCellMaskAndApplyToGrids_40d3a0((int32_t)rec, &mask);
        ((struct Image *)((struct Image *)rec->sprite_image))->ObjSlots_DecrementRef();
        rec->sprite_image = NULL;
    } else {
        struct ObjectAnimation * desc;
        desc = &g_4e3124_groups[rec->field_0x068][rec->frame_index];
        if (state >= (int32_t)desc->image_count) {
            ObjE4_BuildCellMaskAndApplyToGrids_40d3a0((int32_t)rec, NULL);
            goto	reset;
        }
        ObjE4_BuildCellMaskAndApplyToGrids_40d3a0((int32_t)rec, &mask);
        if (def != NULL) {
            img = &desc->images[state];
        }
    }
    if (def == NULL) {
        goto	reset;
    }
    ObjE4_42d530(part, (int32_t)def->layer, img);
    rec->field_0x06f = def->cell_4e3554_increment;
    if (def->cell_update_steps > 0 && def->field_0x00a == 0) {
        r = Rec4e30ec_UpdateCells_40ce70(rec, &mask, (uint32_t)(int32_t)def->cell_update_steps);
    } else {
        r = Rec4e30ec_UpdateCells_40ce70(rec, NULL, 0);
    }
    rec->animation_state = (int8_t)state;
    rec->field_0x01c = def->field_0x00a;
    rec->field_0x073 = def->height;
    rec->cell_value_4e3564 = def->cell_value_4e3564;
    rec->field_0x078 = def->field_0x00f;
    flags = (uint8_t)(rec->field_0x070 | 0x40);
    rec->damage_reduction = def->damage_reduction;
    rec->field_0x070 = flags;
    return (r & 0xffff0000u) | ((uint32_t)(uint16_t)def->field_0x00a & 0xff00u) | flags;

reset:
    ObjE4_ClearBit0Chain_4147c0(part, 0);
    rec->field_0x070 |= 0x64;
    return ObjE4_ForceRelinkGridCells_42d4e0(part, 0);
}

/* 0x431740 */
uint32_t fn_431740(void)
{
    AM_TRACE(0x431740);
    return 0;
}

/* 0x431750 */
uint32_t AM_FASTCALL Obj4490d0_DecrementField1c_431750(int32_t arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4, int32_t arg_5, uint32_t arg_6)
{
    struct Obj4490d0 *self = (struct Obj4490d0 *)(uintptr_t)(uint32_t)arg_1;
    int32_t count = (int16_t)self->field_0x01c;
    uint32_t refreshed;
    uint32_t value;
    int32_t effect;

    AM_TRACE(0x431750);
    if (self->field_0x01c == 0)
        return 0;

    refreshed = Obj_Dispatch44f080_Type4_IfArgsMatch(self, count, 0, count);
    if (arg_2 < count) {
        if (self->field_0x06a == 11) {
            self->field_0x01c = (uint16_t)(refreshed - (uint32_t)arg_2);
        } else {
            Rec4e30ec_SubField1cSetField76_431aa0(self, arg_2, arg_3, arg_4, (uint32_t)arg_5);
        }
        return 0;
    }

    effect = 20;
    if (self->field_0x06a == 11) {
        effect = (int16_t)g_50515c;
        if ((int8_t)self->field_0x074_b0 >= 0) {
            struct Obj4490d0 *entry = ((struct ObjUntyped *)((int32_t)self->field_0x01c))->Army_GetObj4490d0();
            if (entry != NULL) {
                value = entry->field_0x000;
                ((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->Obj_SendMsgType7ThenCall4463b0_446390();
                Obj_PlaySoundWithZeroArg_434b90(((uint32_t)arg_1 & 0xffff0000U) | self->field_0x08c_low,
                           (uint32_t)self->field_0x08e, 0x8b, 0, 0x45,
                           (arg_5 != 0) ? (uint32_t)effect : 0, 0, 0, value, 0x3eb);
                ((struct SightedObject *)((struct SightedObject *)self))->Obj_Dispatch44f080_Type3();
                return 0;
            }
        }
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)self))->Obj_SendMsgType7ThenCall4463b0_446390();
        value = arg_6;
    } else {
        Rec4e30ec_SubField1cSetField76_431aa0(self, arg_2, arg_3, arg_4, (uint32_t)arg_5);
        value = arg_6;
    }

    Obj_PlaySoundWithZeroArg_434b90(((uint32_t)arg_1 & 0xffff0000U) | self->field_0x08c_low,
               (uint32_t)self->field_0x08e, 0x8b, 0, 0x45,
               (arg_5 != 0) ? (uint32_t)effect : 0, 0, 0, value, 0x3eb);
    ((struct SightedObject *)((struct SightedObject *)self))->Obj_Dispatch44f080_Type3();
    return 0;
}

/* 0x431850 */
uint32_t AM_STDCALL Nop_Ret16_431850(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
    AM_TRACE(0x431850);
    return 0x10;
}

/* 0x431860 */
uint32_t AM_FASTCALL Obj_DecrementField1CClampedAndDispatch_431860(struct SightedObject *self, int32_t arg_2)
{
    AM_TRACE(0x431860);
    int32_t val_1c = (int16_t)self->hit_points;
    if (val_1c == 0) {
        return 0;
    }

    int32_t new_1c = (int32_t)((uint32_t)val_1c - (uint32_t)arg_2);
    if (new_1c < 0) {
        new_1c = 0;
    }
    int32_t divisor = (int16_t)self->divisor;
    self->hit_points = (uint16_t)new_1c;

    int32_t old_quot = (val_1c * 100) / divisor;
    int32_t new_quot = (int32_t)((uint32_t)new_1c * 100u) / divisor;

    self->flags_damaged_0x40 |= 0x40;

    Obj4589d0_RunActionOnDamageCrossing_458a80((struct StateAnimator *)(self->field_0x0c4), old_quot, new_quot);
    uint32_t result = Obj_Dispatch44f080_Type4_IfArgsMatch(self, old_quot, new_quot, divisor);
    if (new_quot == 0) {
        result = ((struct SightedObject *)(self))->Obj_Dispatch44f080_Type3();
    }
    return result;
}

/* 0x4318d0 */
uint32_t AM_FASTCALL Rec4e30ec_SubtractField1cAndMsg_4318d0(struct MapObject *rec, int32_t amount, int32_t kind, uint32_t *point, int32_t arg3, int32_t arg4)
{
    int32_t old;
    int32_t left;
    int32_t index;
    int32_t r;
    uint32_t table_value;
    struct AiKeyEntry *cur;
    struct AiKeyEntry *prev;
    AM_TRACE(0x4318d0);
    (void)arg3;
    (void)arg4;

    if (rec->field_0x068 == 0x17 && rec->field_0x06a == 0x18b && g_game->boot_camp_active != 0)
        amount = 1;
    old = rec->field_0x01c;
    left = old - amount;
    if (left < 0)
        left = 0;

    if (kind >= 3 && kind <= 4) {
        if (point != NULL && (uint16_t)*point != 0) {
            r = (int32_t)lib_rand();
            table_value = ((const uint32_t *)a_4b4550)[r % 3];
            Obj_PlaySoundWithZeroArg_434b90((uint16_t)*point, (table_value & 0xffff0000u) | (*point >> 16), table_value,
                      0, 0x40, 0, (uint32_t)(uintptr_t)rec, 0, 0, 0x3f2);
        } else if (kind == 6) {
            r = (int32_t)lib_rand();
            table_value = ((const uint32_t *)a_4b4560)[r % 3];
            Obj_PlaySoundWithZeroArg_434b90((uint16_t)*point, (table_value & 0xffff0000u) | (*point >> 16), table_value,
                      0, 0, 0, 0, 0, 0, 0x3f0);
        }
    }

    if (left == old)
        return Rec4e30ec_PlayBufferByTable4b45b0Entry_432180((int32_t)(intptr_t)rec, kind, 2);

    Obj_Dispatch44f080_Type4_IfArgsMatch(rec, rec->field_0x01c, left, old);
    index = (uint8_t)rec->animation_state + 1;
    cur = Tables4ff2c4_4feaf8_FindRecordByKey(rec->field_0x068, rec->field_0x06a, index);
    prev = cur;
    while (cur != NULL && left <= cur->field_0x00a) {
        prev = cur;
        cur = (struct AiKeyEntry *)(uintptr_t)((struct ObjUntyped *)(cur))->Next_421460();
        index++;
    }
    if (prev != cur) {
        index--;
        cur = prev;
    } else if (left > 0) {
        index = (uint8_t)rec->animation_state;
    }

    rec->field_0x01c = (int16_t)left;
    rec->field_0x070 |= 0x40;

    if (cur == NULL || left > cur->field_0x00a) {
        if (left != 0)
            return Rec4e30ec_PlayBufferByTable4b45b0Entry_432180((int32_t)(intptr_t)rec, kind, 1);
    } else if (left != 0) {
        return Rec4e30ec_SetField76_4315f0((struct MapObject *)((int32_t)(intptr_t)rec), (struct AiKeyEntry *)((int32_t)(intptr_t)cur), (uint32_t)index);
    }
    ((struct SightedObject *)((struct SightedObject *)rec))->Obj_Dispatch44f080_Type3();
    ((struct MapObject *)(rec))->Rec4e30ec_ApplyDamageToSelectorGroup_432100();
    Rec4e30ec_PlayBufferByTable4b45b0Entry_432180((int32_t)(intptr_t)rec, kind, 0);
    return Rec4e30ec_SetField76_4315f0((struct MapObject *)((int32_t)(intptr_t)rec), (struct AiKeyEntry *)((int32_t)(intptr_t)cur), (uint32_t)index);
}

/* 0x431aa0 */
uint32_t AM_FASTCALL Rec4e30ec_SubField1cSetField76_431aa0(struct Obj4490d0 *obj, int32_t delta, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5)
{
    AM_TRACE(0x431aa0);
    (void)arg_3;
    (void)arg_4;
    (void)arg_5;

    int32_t old_val = (int16_t)obj->field_0x01c;
    int32_t diff = (int32_t)((uint32_t)old_val - (uint32_t)delta);
    int32_t new_val = (diff < 0) ? 0 : diff;

    if (old_val == new_val) {
        return (uint32_t)old_val;
    }

    uint32_t idx = (uint32_t)obj->field_0x076 + 1;
    struct AiKeyEntry *rec = Tables4ff2c4_4feaf8_FindRecordByKey(obj->field_0x068_low, obj->field_0x06a, (int32_t)idx);
    struct AiKeyEntry *prev = rec;

    while (rec != NULL && new_val <= rec->field_0x00a) {
        prev = rec;
        rec = (struct AiKeyEntry *)((struct ObjUntyped *)(rec))->Next_421460();
        idx++;
    }

    if (rec != prev) {
        rec = prev;
        idx--;
    }

    uint32_t ret = (uint32_t)rec;
    if (rec != NULL && new_val <= rec->field_0x00a) {
        ret = Rec4e30ec_SetField76_4315f0((struct MapObject *)((int32_t)obj), (struct AiKeyEntry *)((int32_t)rec), idx);
    } else if (new_val == 0) {
        ret = Rec4e30ec_SetField76_4315f0((struct MapObject *)((int32_t)obj), 0, idx);
    }

    uint8_t flags = (uint8_t)(obj->field_0x070_b0 | 0x40);
    obj->field_0x01c = (uint16_t)new_val;
    obj->field_0x070_b0 = flags;

    return (ret & ~0xffu) | flags;
}

/* 0x431b30 */
uint32_t ObjUntyped::Grid_ProcessHits_431b30(void)
{
    uint32_t self_ = (uint32_t)this;
    AM_TRACE(0x431b30);

    int16_t loc_0[2];

    uint32_t cell_result;
    cell_result = ((struct ObjUntyped *)(self_))->Grid_CellIndexToCenterXY();

    loc_0[0] = (int16_t)cell_result;
    loc_0[1] = (int16_t)(cell_result >> 16);

    struct Obj4490d0 * esi;
    esi = (struct Obj4490d0 *)((struct ObjUntyped *)(loc_0))->Grid_CollectHitsAtPoint();

    if (esi == NULL) {
        return 0;
    }

    do {
        uint32_t val;
        val = esi->field_0x000;
        uint32_t extracted;
        extracted = (val >> 0x16) & 0xf;
        if (extracted != 9) {
            goto	next_node;
        }

        if (esi->field_0x068_low != 2) {
            goto	next_node;
        }

        if (esi->field_0x01c == 0) {
            goto	next_node;
        }

        if (esi->field_0x025 >= 3) {
            goto	next_node;
        }

        uint32_t arg1;
        arg1 = (uint32_t)esi->field_0x08c;
        uint32_t arg2;
        arg2 = (uint32_t)esi->field_0x080;

        uint16_t upper;
        upper = (uint16_t)(arg1 >> 16);
        upper++;
        arg1 = (arg1 & 0xFFFF) | ((uint32_t)upper << 16);

        esi->field_0x025 = 3;

        struct SubStruct {
            uint32_t field_0x20;
            uint32_t field_0x24;
        } *sub;

        sub = (struct SubStruct *)(void *)arg2;
        Point_AppendRecordIfInRect_44e2c0((void *)arg1, g_6101b4, sub->field_0x20, sub->field_0x24);

        if ((int16_t)esi->field_0x01c > 15) {
            esi->field_0x01c = 15;
        }

        g_6101ac--;
        if (g_6101ac <= 0) {
            return 1;
        }

        g_6101b0--;
        if (g_6101b0 <= 0) {
            return 1;
        }

    next_node:
        esi = (struct Obj4490d0 *)(uintptr_t)esi->field_0x060;
    } while (esi != NULL);

    return 0;
}

/* 0x431c00 */
uint32_t AM_FASTCALL Obj4490d0_FindCellInRings_431c00(struct Obj4490d0 *arg_1, uint32_t arg_2)
{
    uint32_t eax;

    AM_TRACE(0x431c00);
    eax = g_6101ac;
    g_6101b4 = arg_2;
    if (eax == 0) {
        int32_t random_value = (int32_t)lib_rand();

        if (random_value % 300 == 99 || g_flipAllahMode == 2) {
            g_6101b0 = 0;
            eax = 0xb4;
            g_6101ac = eax;
        } else {
            eax = 0;
            g_6101ac = eax;
        }
    }
    if ((int32_t)eax > 0) {
        if ((int32_t)g_6101b0 <= 0)
            g_6101b0 = 3;
#ifdef _MSC_VER
        eax = (uint32_t)Map_FindFirstCellInExpandingSquareRings(0, (uint32_t)arg_1->field_0x00c,
                                  10, &ObjUntyped::Grid_ProcessHits_431b30);
#else
        eax = (uint32_t)Map_FindFirstCellInExpandingSquareRings(0, (uint32_t)arg_1->field_0x00c,
                                  10, &ObjUntyped::Grid_ProcessHits_431b30);
#endif
    }
    return eax;
}

/* 0x431c80 */
uint32_t AM_FASTCALL Obj_ApplyDamage_431c80(int32_t arg_1, void *arg_2, int32_t kind, uint32_t point, int32_t arg3, int32_t arg4)
{
    struct MapObject *rec;
    struct MapObject *peer;
    Rec4e30ecHandler4b44d8 handler;
    int32_t amount;
    int32_t adjusted;
    int32_t idle;
    int32_t r;
    int16_t kind68;
    union {
        uint32_t raw;
        int16_t xy[2];
    } pt;
    uint32_t ret;

    AM_TRACE(0x431c80);
    rec = (struct MapObject *)(intptr_t)arg_1;
    amount = (int32_t)(intptr_t)arg_2;
    idle = rec->field_0x01c == 0;
    handler = g_4b44d8_handlers[rec->field_0x068];

    adjusted = amount;
    if ((int8_t)rec->damage_reduction < 0) {
        if (kind != 7) {
            ret = (uint32_t)(int32_t)(int8_t)rec->damage_reduction;
            adjusted += (int8_t)rec->damage_reduction;
        } else {
            ret = ((uint32_t)(int32_t)rec->field_0x068 & 0xffffff00u) | rec->damage_reduction;
        }
    } else {
        ret = (uint32_t)(int32_t)(int8_t)rec->damage_reduction;
        adjusted -= (int8_t)rec->damage_reduction;
    }
    if (adjusted <= 0)
        return ret;

    if (idle)
        return handler(rec, adjusted, kind, &point, arg3, arg4);

    if (rec->object != 0) {
        ret = Obj_DecrementField1CClampedAndDispatch_431860((struct SightedObject *)rec, adjusted);
    } else {
        ret = handler(rec, adjusted, kind, &point, arg3, arg4);
        if (kind != 8 && arg3 != 0) {
            peer = rec->next;
            if (peer != NULL && peer != rec) {
                do {
                    ret = Obj_ApplyDamage_431c80((int32_t)(intptr_t)peer, (void *)(intptr_t)amount, 8, g_4e3aa4,
                                    arg3, 0);
                    peer = peer->next;
                } while (peer != rec);
            }
        }
    }

    kind68 = rec->field_0x068;
    if (kind68 == 9) {
        if (rec->field_0x06a == 10) {
            ret = (uint32_t)(uintptr_t)g_game;
            if (g_game->net_role == 0 && rec->field_0x01c == 0) {
                r = (int32_t)lib_rand();
                ret = (uint32_t)(r / 20);
                if (r % 20 == 13) {
                    pt.raw = rec->placed_position;
                    pt.xy[1] = (int16_t)(pt.xy[1] - 4);
                    ret = Point_AppendRecordIfInRect_44e2c0(pt.xy, (uint32_t)arg4, rec->sprite_image->image_width,
                                    rec->sprite_image->image_height);
                }
            }
        }
    } else if (kind68 == 2 && kind == 7 && arg4 != 0 && rec->field_0x01c > 0) {
        ret = (ret & 0xffffff00u) | rec->hit_count;
        if (rec->hit_count <= 3) {
            rec->hit_count++;
            ret = (ret & 0xffffff00u) | rec->hit_count;
        }
        if (rec->hit_count == 3) {
            pt.raw = rec->placed_position;
            pt.xy[1] = (int16_t)(pt.xy[1] + 1);
            ret = Point_AppendRecordIfInRect_44e2c0(pt.xy, (uint32_t)arg4, rec->sprite_image->image_width,
                            rec->sprite_image->image_height);
        }
        ret = (ret & 0xffffff00u) | rec->hit_count;
        if (rec->hit_count != 5 && rec->field_0x01c < 7) {
            ret = (uint32_t)g_game->net_role;
            if (ret == 0) {
                ret = (uint32_t)RecArray699258_CountType7Records();
                if ((int32_t)ret < 25) {
                    ret = Obj4490d0_FindCellInRings_431c00((struct Obj4490d0 *)rec, (uint32_t)arg4);
                    rec->hit_count = 5;
                }
            }
        }
    }

    if (arg3 != 0)
        ret = Net_SendMsgType6(rec, (uint32_t)amount, (uint32_t)kind, point, arg4);
    return ret;
}

/* 0x431e70 */
uint32_t AM_FASTCALL Obj_SubtractFromField1cClamped_431e70(struct Obj431e70 *obj, int32_t amount, int32_t a, uint32_t *b, uint32_t c)
{
    AM_TRACE(0x431e70);
    int32_t cur = obj->remaining;
    int32_t d;
    int16_t left;

    if (cur <= 0) {
        return 0;
    }
    d = amount - obj->threshold;
    if (d <= 0) {
        return 0;
    }
    if (d >= cur) {
        d = cur;
    }
    left = (int16_t)(cur - d);
    obj->remaining = left;
    if (left <= 0) {
        if (((struct ObjUntyped *)((int32_t)(((int32_t)c >> 26) & 7) - 1))->Army_IsOccupied_41ac10() != 0) {
            Net_QueueMessageType6(obj, obj->field_0x01e + obj->threshold, (uint32_t)a, b);
        }
        Obj_PlaySoundWithZeroArg_434b90(obj->x, obj->position_y, 0x88, (uint32_t)a_4b4868, 0x45, 0, 0, 0, 0, 0x3f2);
        return ((struct Obj4490d0 *)((int32_t)obj))->Obj_ClearFlag0Field7c_46c500();
    }
    if (a == 4 || a == 6) {
        Rand_Call44cba0RandomTimes((uint32_t)b, obj->field_0x084, 0);
    }
    if (((struct ObjUntyped *)((int32_t)(((int32_t)c >> 26) & 7) - 1))->Army_IsOccupied_41ac10() != 0) {
        return Net_QueueMessageType6(obj, (uint32_t)amount, (uint32_t)a, b);
    }
    return 0;
}

/* 0x431f60 */
uint32_t AM_FASTCALL ObjKind_Dispatch3Args_431f60(struct ObjHead *obj, int32_t value, int32_t a, uint32_t *b, uint32_t c)
{
    AM_TRACE(0x431f60);
    uint32_t k = OBJID_KIND(obj->field_0x000) - 3;
    switch (k + 3) {
    case 3:
        return (uint32_t)Obj416430_Damage_418460(obj, value, a, (uint32_t)b, (int32_t)c);
    case 4:
        return 1;
    case 5:
        Obj43b480_SubtractOrSendMsgType1_43c5a0((struct Trooper *)obj, value, a, b, c);
        return 0;
    case 6:
        return Obj46c390_ApplyDamage_447fc0((struct Obj46c390 *)(obj), value, (uint32_t)a, (const short *)((int32_t)b), c);
    case 7: case 8: case 9:
        return Obj_ApplyDamage_431c80((int32_t)obj, (void *)value, a, *b, 1, (int32_t)c);
    case 10:
        return Obj_SubtractFromField1cClamped_431e70((struct Obj431e70 *)((int32_t)obj), value, a, (unsigned int *)((uint32_t)b), c);
    default:
        return k;
    }
}

/* 0x432010 */
uint32_t AM_FASTCALL LinkedRing_CheckFlags70_432010(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x432010);

    struct NetConnection *obj = (struct NetConnection *)arg_1;
    uint32_t next_ptr = (uint32_t)obj->field_0x0bc;

    if (next_ptr != 0) {
        struct NetConnection *current = obj;
        uint8_t flags = *(uint8_t *)&current->field_0x070;

        if ((flags | 4) != 0) {
            while (1) {
                current = (struct NetConnection *)next_ptr;
                if (current == obj) {
                    break;
                }
                flags = *(uint8_t *)&current->field_0x070;
                if ((flags | 4) == 0) {
                    return 0;
                }
                next_ptr = (uint32_t)current->field_0x0bc;
            }
        } else {
            return 0;
        }
    }

    uint8_t final_flags = *(uint8_t *)&obj->field_0x070;
    uint32_t result = -(0 < (final_flags | 4)) + 1;
    return result;
}

/* 0x432050 */
int32_t AM_FASTCALL Obj_DoubleValueIfInAngleRange_432050(int32_t value, int32_t bound, struct ObjE4 *obj)
{
    AM_TRACE(0x432050);

    int32_t direction = (int32_t)((obj->flags_linked_0x2 >> 0x16) & 0xfU) - 1;
    if (direction < 6)
    {
        int32_t angle = (int16_t)obj->field_0x008;
        int32_t sign;
        int32_t lower;
        int32_t upper;

        sign = (angle + 0xc0) < 0 ? -1 : 0;
        upper = (int32_t)(((uint32_t)(sign == 0 ? angle + 0xc0 : -(angle + 0xc0))) & 0xffU);
        upper = sign == 0 ? upper : -upper;

        sign = (angle + 0x40) < 0 ? -1 : 0;
        lower = (int32_t)(((uint32_t)(sign == 0 ? angle + 0x40 : -(angle + 0x40))) & 0xffU);
        lower = sign == 0 ? lower : -lower;

        if (bound > lower && bound < upper)
            value += value;
    }
    return value;
}

/* 0x4320b0 */
uint32_t AM_FASTCALL Obj_Dispatch44f080_Type4_IfArgsMatch(void *arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4)
{
    AM_TRACE(0x4320b0);
    uint32_t field_0x58 = *(uint32_t *)((uint8_t *)arg_1 + 0x58);
    if (field_0x58 != 0 && arg_3 != arg_2 && arg_2 == arg_4) {
        uint32_t field_0x0 = *(uint32_t *)arg_1;
        return Event_DispatchOrQueue(4, field_0x58, field_0x0, 0, 0);
    }
    return field_0x58;
}

/* 0x4320e0 */
uint32_t SightedObject::Obj_Dispatch44f080_Type3(void)
{
    struct SightedObject * self = this;
    AM_TRACE(0x4320e0);
    return Event_DispatchOrQueue(3, self->event_id, self->head.field_0x000, 0, 0);
}

/* 0x432100 */
void MapObject::Rec4e30ec_ApplyDamageToSelectorGroup_432100(void)
{
    struct MapObject * rec = this;
    uint8_t selector;
    int32_t group, i;
    int16_t count;
    struct MapObject *entry;
    uint32_t point;

    AM_TRACE(0x432100);
    selector = rec->traversal_peer_select;
    if ((selector & 0x80) == 0)
        return;
    selector &= 0x7f;

    group = rec->field_0x068;
    count = g_4e318c_counts[group];
    if (count == 0)
        return;
    entry = g_4e31c0_groups[group];
    if (count < 0)
        return;

    i = 0;
    do {
        if ((entry->traversal_peer_select & 0x7f) == selector && entry->field_0x01c > 0) {
            point = (uint16_t)entry->point_x |
                    ((uint32_t)(uint16_t)entry->point_y << 16);
            Obj_ApplyDamage_431c80((intptr_t)entry, (void *)5000, 8, point, 0, 0);
        }
        ++entry;
        ++i;
    } while (i < g_4e318c_counts[group]);
}

/* 0x432180 */
uint32_t AM_FASTCALL Rec4e30ec_PlayBufferByTable4b45b0Entry_432180(int32_t rec, int32_t a2, int32_t event)
{
    AM_TRACE(0x432180);
    struct MapObject *r = (struct MapObject *)rec;
    const struct KindSoundPair *table = (const struct KindSoundPair *)a_4b45b0;
    uint8_t selector = r->traversal_peer_select;
    int32_t id;

    if (selector != 0 && (selector & 0x80) == 0)
        return selector;
    if (r->field_0x071 & 0x80)
        return selector;

    switch (event) {
    case 0:
        id = table[r->field_0x068].sound_id_event_0;
        if (id == 0)
            return (uint32_t)(int32_t)r->field_0x068;
        return Audio_PlayBufferScaledByCategory1(id, rec);
    case 1:
        if (a2 != 6)
            return 0;
        id = table[r->field_0x068].sound_id_event_1;
        if (id == 0)
            return (uint32_t)(r->field_0x068 * 3);
        return Audio_PlayBufferScaledByCategory1(id, rec);
    case 2:
        if (a2 != 6 || r->field_0x068 != 0)
            return 0;
        return Audio_PlayBufferScaledByCategory1(0x3ee, rec);
    default:
        return (uint32_t)event - 2;
    }
}
