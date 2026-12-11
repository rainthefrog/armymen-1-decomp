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

#include "hybrid/090_weapon.h"

/* 0x445a50 */
uint32_t AM_FASTCALL Sound_PlayByKindAtPoint_445a50(uint32_t ecx_arg, int32_t edx_arg, uint32_t kind, int16_t *pos, struct Rec445a50 *rec, uint32_t arg4)
{
    uint32_t result;
    uint32_t r;
    int32_t dx, dy, i;

    AM_TRACE(0x445a50);
    switch (kind) {
    case 3:
    case 4:
        if (rec == NULL)
            rec = (struct Rec445a50 *)a_4bd030;
        edx_arg >>= 1;
        break;
    case 6:
        if (rec == NULL) {
            rec = (struct Rec445a50 *)a_4bd020;
            edx_arg = 0;
        }
        break;
    case 0x41:
        if (rec == NULL)
            rec = (struct Rec445a50 *)a_4bd040;
        break;
    case 0x42:
        if (rec == NULL)
            rec = (struct Rec445a50 *)a_4bd050;
        break;
    case 0x45:
        edx_arg >>= 1;
        break;
    }
    result = (uint32_t)rec;
    if (rec != NULL && rec->field_0x000 != 0)
        result = Obj_PlaySoundWithZeroArg_434b90((uint16_t)pos[0], (uint16_t)pos[1], rec->field_0x004, rec->field_0x008,
                           kind | 0x40, (uint32_t)edx_arg, ecx_arg, 1, arg4, rec->entry_count);
    if (kind != 0x42)
        return result;

    for (i = 4; i != 0; i--) {
        dx = (int32_t)((lib_rand() & g_4bd060) * 2 - g_4bd060);
        dy = (int32_t)((lib_rand() & g_4bd060) * 2 - g_4bd060);
        Obj_PlaySound_434be0((uint16_t)(dx + pos[0]), (uint16_t)(dy + pos[1]), 0x81, 0, 0x45, 0, 0, 1,
                  (int32_t)(lib_rand() & 7), arg4, 0x3ea);
    }
    for (i = 3; i != 0; i--) {
        r = lib_rand() & g_4bd060;
        dx = (int32_t)(r + (lib_rand() & g_4bd060) - g_4bd060);
        r = lib_rand() & g_4bd060;
        dy = (int32_t)(r + (lib_rand() & g_4bd060) - g_4bd060);
        Obj_PlaySound_434be0((uint16_t)(dx + pos[0]), (uint16_t)(dy + pos[1]), 0x88, 0, 0x45, 0, 0, 1,
                  (int32_t)(lib_rand() & 0xe), arg4, -1);
    }
    return 0;
}

/* 0x445c70 */
void AM_FASTCALL Obj_FireWeaponDispatch_445c70(int32_t army, struct Weapon *obj, const struct tagPOINTS *point, int32_t arg4, uint32_t arg5, int32_t arg6, uint32_t arg7, uint32_t id)
{
    AM_TRACE(0x445c70);
    uint32_t result = 0;
    int32_t kind = obj->kind;

    if ((uint32_t)(kind - 1) <= 0x14u) {
        switch (kind) {
        case 1:
        case 9:
        case 10:
        case 21:
            RecArray698d70_AddType2Rec(point->x, point->y, arg5, 0, id);
            result = Army_InitNextObjE4_435250(army, obj, point->x, point->y, arg4, arg5, arg6, arg7, 0, id);
            break;
        case 2:
            result = Army_InitNextObjE4_435250(army, obj, point->x, point->y,
                               (int32_t)((uint32_t)arg4 + 4u),
                               arg5, arg6, arg7, 0, id);
            break;
        case 3:
            Army_SetNextEntryAndAdvanceIndex_435750(army, obj, point->x, point->y, arg5, arg6, arg7, id);
            break;
        case 4:
            Obj_PlaySoundWithZeroArg_434b90((uint16_t)point->x, (uint16_t)point->y, 0x79, (uintptr_t)a_4b4868,
                      0x45, 0, 0, 0, 0, -1);
            result = Army_InitNextObjE4_435250(army, obj, point->x, point->y, arg4, arg5, arg6, arg7, 0, id);
            break;
        case 5:
            Obj_PlaySoundWithZeroArg_434b90((uint16_t)point->x, (uint16_t)point->y, 0x79, (uintptr_t)a_4b4868,
                      0x45, 0, 0, 0, 0, -1);
            result = Army_InitNextObjE4_435250(army, obj, point->x, point->y,
                               (int32_t)((uint32_t)arg4 + 6u),
                               arg5, arg6, arg7, 0, id);
            break;
        case 6:
            RecArray698d70_AddType2Rec(point->x, point->y, arg5, 1, id);
            result = Army_InitNextObjE4_435250(army, obj, point->x, point->y, arg4, arg5, arg6, arg7, 0, id);
            break;
        case 7:
            RecArray698d70_AddType2Rec(point->x, point->y, arg5, 2, id);
            result = Army_InitNextObjE4_435250(army, obj, point->x, point->y, arg4, arg5, arg6, arg7, 0, id);
            break;
        case 8:
            RecArray698d70_AddType2Rec(point->x, point->y, arg5, 3, id);
            result = Army_InitNextObjE4_435250(army, obj, point->x, point->y, arg4, arg5, arg6, arg7, 0, id);
            break;
        case 11:
            if (((struct ObjUntyped *)((int32_t)((id >> 26) & 7) - 1))->Army_IsOccupied_41ac10() == 0)
                return;
            Army_SnapPointIfOccupied_446600(obj, army,
                      (uint32_t)(uint16_t)point->x | ((uint32_t)(uint16_t)point->y << 16));
            break;
        case 12:
            Rec4e30ec_SetPosOfFirstFlag20RecAndDispatchOrQueue_4463e0(obj, point->x, point->y);
            break;
        default:
            break;
        }
    }

    Audio_PlayBufferScaledByCategory1(g_4bcd70[obj->kind].sound_id, obj->field_0x004);
    int32_t sound = g_4bcd70[obj->kind].field_0x004;
    if (sound != -1) {
        int32_t handle = Audio_PlayBufferScaledByCategory1(sound, obj->field_0x004);
        Obj_SetField0x84_436ee0(result, handle);
    }
}

/* 0x445fe0 */
uint64_t AM_FASTCALL GetFireRangeAndAngle_445fe0(struct Weapon *arg_1, void *arg_2, int32_t arg_3, struct ObjHead *arg_4)
{
    int32_t kind;
    int32_t range;
    int32_t angle;
    int32_t scaled;

    AM_TRACE(0x445fe0);
    kind = arg_1->kind;
    range = ((struct ObjUntyped *)(kind))->Table50504e_GetShortByIndex_445c60();

    if (arg_4 != NULL) {
        if (Math_ApproxDistanceShortPoints(arg_2, &arg_4->field_0x004) < range)
            range = Math_ApproxDistanceShortPoints(arg_2, &arg_4->field_0x004);

        if (kind == 5 || kind == 2) {
            if (range < ((struct ObjUntyped *)(kind))->Table50504c_GetShort_445c50()) {
                range = ((struct ObjUntyped *)(kind))->Table50504c_GetShort_445c50();
            } else if (range > ((struct ObjUntyped *)(kind))->Table50504e_GetShortByIndex_445c60()) {
                range = ((struct ObjUntyped *)(kind))->Table50504e_GetShortByIndex_445c60();
            }
            {
                float num = (float)(range - ((struct ObjUntyped *)(kind))->Table50504c_GetShort_445c50());
                int32_t max_r = ((struct ObjUntyped *)(kind))->Table50504e_GetShortByIndex_445c60();
                int32_t min_r = ((struct ObjUntyped *)(kind))->Table50504c_GetShort_445c50();
                int32_t pct = (int32_t)(((double)num / (double)(max_r - min_r)) * 100.0);
                arg_1->range_percent = (uint8_t)pct;
            }
            range = ((struct ObjUntyped *)(kind))->Table50504e_GetShortByIndex_445c60();
        }
        angle = ((struct ObjUntyped *)(arg_3))->Math_Mod256_414160();
    } else {
        angle = arg_3;
    }

    scaled = ((int32_t)(int8_t)arg_1->range_percent * range) / 100;
    return ((uint64_t)(uint32_t)scaled << 32) | (uint32_t)angle;
}

/* 0x4460e0 */
uint32_t AM_FASTCALL SetField19_4460e0(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x4460e0);
    ((uint8_t *)arg_1)[0x19] = (uint8_t)arg_2;
    return 0;
}

/* 0x4460f0 */
uint32_t Weapon::Obj_AddGlobal4b3f70Field4c_ToField8(void)
{
    struct Weapon * obj = this;
    AM_TRACE(0x4460f0);
    obj->reload_elapsed_ms += (int32_t)g_game->frame_delta_ms;
    return (uint32_t)obj->reload_elapsed_ms;
}

/* 0x446110 */
uint32_t ObjE4::Obj_ClearWeaponElapsedMs_446110(void)
{
    struct ObjE4 * self_ = this;
    AM_TRACE(0x446110);
    self_->field_0x008 = 0;
    return 0;
}

/* 0x446120 */
uint32_t Weapon::Weapon_IntervalElapsed_446120(void)
{
    struct Weapon * weapon = this;
    AM_TRACE(0x446120);
    int32_t eax;
    int32_t esi;

    if (weapon == NULL) {
        return 0;
    }
    eax = weapon->reload_ms;
    esi = weapon->reload_elapsed_ms;
    return esi >= eax ? 1U : 0U;
}

/* 0x446140 */
uint32_t Weapon::Value_IsNotOneOf_1_3_7_8_10(void)
{
    struct Weapon * obj = this;
    AM_TRACE(0x446140);
    switch (obj->kind) {
    case 1:
    case 3:
    case 7:
    case 8:
    case 10:
        return 0;
    default:
        return 1;
    }
}

/* 0x446190 */
struct Weapon * AM_FASTCALL Obj446190_Init_446190(struct Weapon *obj, int32_t kind, int32_t count)
{
    AM_TRACE(0x446190);
    if (obj == NULL)
        obj = (struct Weapon *)lib_malloc(0x28);
    const struct WeaponTypeRecord *rec = &g_505044[kind];
    if (count == 0)
        count = 3;
    obj->kind_flag = 0;
    switch ((uint32_t)kind - 2u) {
    case 3 - 2:
        count = (int32_t)((uint32_t)count * 6u);
        obj->kind_flag = 1;
        break;
    case 2 - 2: case 4 - 2: case 5 - 2: case 11 - 2: case 12 - 2:
        obj->kind_flag = 1;
        break;
    case 9 - 2: case 10 - 2: case 20 - 2:
        obj->kind_flag = 1;
        count = -1;
        break;
    case 14 - 2: case 15 - 2: case 16 - 2: case 17 - 2:
    case 18 - 2: case 19 - 2: case 22 - 2:
        count = -1;
        break;
    default:
        break;
    }
    if (count > 99)
        count = 99;
    obj->kind = kind;
    obj->count = (int16_t)count;
    obj->field_0x00e = (int16_t)count;
    obj->reload_ms = rec->reload_ms;
    obj->effect_amount_percent = rec->effect_amount_percent;
    obj->speed = rec->speed;
    obj->height_velocity = rec->height_velocity;
    obj->field_0x018 = g_4b4570_bytes[kind];
    obj->rec_indices = NULL;
    obj->reload_elapsed_ms = obj->reload_ms;
    obj->range_percent = 100;
    if (kind == 0x19) {
        g_4b2d10_sum = (int32_t)((uint32_t)g_4b2d10_sum + (uint32_t)count);
        return obj;
    }
    if (kind != 11 && kind != 12)
        return obj;
    if (obj->count == 0)
        return obj;
    int16_t *indices = (int16_t *)lib_malloc((uint32_t)(obj->count * 2));
    uint32_t bytes = (uint32_t)(obj->count * 2);
    obj->rec_indices = indices;
    memset(indices, 0, bytes);
    int32_t n = 0;
    for (int32_t i = 0; i < g_4e30e8_count; i++) {
        struct MapObject *r = &g_4e30ec_recs[i];
        if (r->field_0x068 != 9 || r->field_0x06a != kind || !(r->field_0x070 & 0x20) ||
            r->weapon != NULL)
            continue;
        obj->rec_indices[n++] = (int16_t)i;
        g_4e30ec_recs[i].weapon = obj;
        if (n >= obj->count)
            break;
    }
    return obj;
}

/* 0x446350 */
uint32_t ObjUntyped::Obj_FreeField20Block(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x446350);
    if (arg_1 != 0) {
        struct Obj4490d0 *obj = (struct Obj4490d0 *)arg_1;
        if (obj->field_0x068_low == 0x19 || obj->field_0x06c_b2 == 0x6) {
            struct Weapon *blk = obj->current_weapon;
            if (blk != NULL) {
                if (blk->rec_indices != NULL) {
                    lib_free(blk->rec_indices);
                }
                lib_free(blk);
                obj->current_weapon = NULL;
            }
        }
    }
    return 0;
}

/* 0x446390 */
uint32_t ObjUntyped::Obj_SendMsgType7ThenCall4463b0_446390(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x446390);
    uint32_t esi = arg_1;
    uint32_t eax = ((struct ObjUntyped *)((void *)esi))->Net_SendMsgType7();
    uint32_t result = ((struct ObjUntyped *)((int32_t)esi))->Rec4e30ec_ClearPosSetFlags64UpdateCell_4463b0();
    return result;
}

/* 0x4463b0 */
uint32_t ObjUntyped::Rec4e30ec_ClearPosSetFlags64UpdateCell_4463b0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4463b0);
    struct MapObject *rec = (struct MapObject *)(uintptr_t)arg_1;
    uint32_t edi = rec->cell;

    if (edi == 0) {
        return 0;
    }

    ((struct MapObject *)(rec))->Rec4e30ec_ClearPosAndGridMask_40e560();
    rec->field_0x070 |= 0x64;
    return ((struct ObjUntyped *)(edi))->Map608424_UpdateCellAndNeighbours();
}

/* 0x4463e0 */
uint32_t AM_FASTCALL Rec4e30ec_SetPosOfFirstFlag20RecAndDispatchOrQueue_4463e0(void *arg_1, int32_t arg_2, int32_t arg_3)
{
    AM_TRACE(0x4463e0);

    struct Weapon *obj = (struct Weapon *)arg_1;
    struct MapObject *recs = g_4e30ec_recs;

    if (!obj || arg_2 <= 0 || arg_3 <= 0 || obj->kind != 0xc) {
        return 0;
    }

    int16_t count = obj->field_0x00e;
    int32_t idx = 0;

    if (count > 0) {
        int16_t *arr = obj->rec_indices;
        while (idx < count) {
            int16_t val = arr[idx];
            int32_t offset = val * 0xd0;
            uint8_t flags = recs[offset].field_0x070;
            if ((flags & 0x20) && !(flags & 0x4)) {
                break;
            }
            idx++;
        }
    }

    if (idx >= count) {
        return 0;
    }

    int16_t val = obj->rec_indices[idx];
    int32_t offset = val * 0xd0;

    recs[offset].embedded_sprite |= 1;
    recs[offset].field_0x08c = (int16_t)arg_2;
    recs[offset].position_y = (int16_t)arg_3;
    recs[offset].weapon = 0;
    recs[offset].point_x = (int16_t)arg_2;
    recs[offset].point_y = (int16_t)arg_3;
    recs[offset].field_0x070 &= 0xdf;

    int32_t tmp = (arg_3 >> 4) * (int32_t)g_4e368c + (arg_2 >> 4);
    recs[offset].cell = tmp;

    ObjE4_ForceRelinkGridCells_42d4e0(&recs[offset].object_id, 0);

    ((struct StateAnimator *)(&recs[offset]))->Obj_SetField10FromField0Field8c_458b20();

    Event_DispatchOrQueue(recs[offset].object_id, recs[offset].field_0x068, 0, 0, 0);

    return 1;
}

/* 0x446530 */
uint32_t AM_FASTCALL SetPointAndCell_446530(struct Obj4490d0 *obj, uint32_t a2, uint32_t a3)
{
    uint32_t flags_7c;
    uint8_t flags_70;
    uint32_t cell;
    int32_t x, y;

    AM_TRACE(0x446530);

    flags_7c = obj->field_0x07c | 1;

    x = (int16_t)((int16_t)(uint16_t)a3 >> 4);
    y = (int16_t)((int16_t)(uint16_t)(a3 >> 16) >> 4);
    cell = (uint32_t)g_4e368c * (uint32_t)y + (uint32_t)x;

    obj->field_0x08c = a3;
    obj->field_0x004 = a3;
    obj->field_0x07c = flags_7c;
    obj->current_weapon = NULL;
    obj->field_0x00c = cell;
    obj->field_0x074_b0 = (uint8_t)a2;
    obj->position_set_time_ms = g_game->time_ms_a;

    flags_70 = (uint8_t)((obj->field_0x070_b0 & 0xdf) | 0x40);
    if (a2 == 0 || g_flipAllahMode == 1) {
        flags_7c &= 0xbfffffff;
        flags_70 &= 0xef;
    } else {
        flags_7c |= 0x40000000;
        flags_70 |= 0x10;
    }
    obj->field_0x07c = flags_7c;
    obj->field_0x070_b0 = flags_70;

    ObjE4_ForceRelinkGridCells_42d4e0(&obj->field_0x07c, 1);
    return Grid608424_OrBitIntoIndexAnd8Neighbours((int32_t)cell, (int32_t)a2);
}

/* 0x446600 */
uint32_t AM_FASTCALL Army_SnapPointIfOccupied_446600(struct Weapon *a1, uint32_t a2, uint32_t a3)
{
    int32_t count;
    int32_t i;
    int32_t index;
    struct MapObject *rec;
    uint32_t cell_arg;

    AM_TRACE(0x446600);

    if (a1 == NULL)
        return 0;
    if ((int16_t)(uint16_t)a3 <= 0)
        return 0;
    if ((int16_t)(uint16_t)(a3 >> 16) <= 0)
        return 0;
    if (a1->kind != 11)
        return 0;
    if (a1->rec_indices == NULL)
        return 0;

    count = (int32_t)a1->field_0x00e;
    for (i = 0; i < count; i++) {
        rec = &g_4e30ec_recs[a1->rec_indices[i]];
        if ((rec->field_0x070 & 0x20) != 0 && (rec->field_0x070 & 0x04) == 0)
            break;
    }
    if (i >= count)
        return 0;

    index = (int32_t)a1->rec_indices[i];
    rec = &g_4e30ec_recs[index];
    cell_arg = Point_SnapToCellCenter(a3);
    if (((struct ObjUntyped *)((int32_t)a2))->Army_IsOccupied_41ac10() != 0) {
        SetPointAndCell_446530((struct Obj4490d0 *)rec, a2, cell_arg);
        ((struct ObjUntyped *)(rec))->Net_AppendMsgType0x14Array218Entry_437640();
    }
    return 0;
}
