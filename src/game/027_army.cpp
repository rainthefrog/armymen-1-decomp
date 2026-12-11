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

#include "hybrid/027_army.h"

/* 0x4162d0 */
uint32_t AM_FASTCALL Map_AreAllMaskCellsInBoundsAndEmpty(uint32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x4162d0);

    struct Mask16 *mask = (struct Mask16 *)(uintptr_t)arg_2;
    uint32_t ebx = 0;
    uint16_t *ptr = &mask->row_bits[0];

    do {
        uint32_t edi = 0;
        uint32_t esi = 0xf;

        do {
            uint32_t mask_val = 1u << esi;
            if (*ptr & mask_val) {
                if (!Map_IsCellInBoundsAndEmpty((int32_t)edi + mask->x_offset,
                               (int32_t)ebx + mask->y_offset,
                               arg_1)) {
                    return 0;
                }
            }
            edi++;
            esi--;
        } while (esi != 0xffffffff);

        ptr++;
        ebx++;
    } while (ebx < 0x10);

    return 1;
}

/* 0x416350 */
uint32_t AM_FASTCALL Map_IsCellInBoundsAndEmpty(int32_t arg_1, int32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x416350);
    int32_t ecx;
    ecx = arg_1;
    int32_t edx;
    edx = arg_2;
    uint32_t eax;
    uint32_t esi;

    if (ecx < 0) goto	L_fail;
    if (edx < 0) goto	L_fail;

    eax = (uint32_t)g_4e368c;
    if (ecx >= (int32_t)eax) goto	L_fail;

    esi = (uint32_t)g_4e2ef0;
    if (edx >= (int32_t)esi) goto	L_fail;

    esi = (uint32_t)edx * eax;
    esi += (uint32_t)ecx;
    eax = g_4e3554;
    if ((int8_t)(*(uint8_t *)(esi + eax)) >= 0x0f) goto	L_fail;

    eax = Army_FindItemAtCell(ecx, edx);
    if (eax != 0) goto	L_fail;

    return 1;

L_fail:
    return 0;
}

/* 0x4163a0 */
void ObjUntyped::Grid507f78_DecrementByMask16(void)
{
    const struct Mask16 * m = (const struct Mask16 *)this;
    AM_TRACE(0x4163a0);
    for (int32_t r = 0; r < 16; r++) {
        int32_t y = r + m->y_offset;
        if (y < 0 || y >= (int32_t)g_4e2ef0)
            continue;
        for (int32_t c = 0; c < 16; c++) {
            int32_t x = m->x_offset + c;
            if (x < 0 || x >= (int32_t)g_4e368c)
                continue;
            if (m->row_bits[r] & (1u << (15 - c)))
                g_507f78[y * g_4e2f9c + x]--;
        }
    }
}

/* 0x416430 */
void Vehicle::Obj416430_DecrementMask16_416430(void)
{
    struct Vehicle * obj = this;
    AM_TRACE(0x416430);
    ((struct ObjUntyped *)(&obj->footprint_mask))->Grid507f78_DecrementByMask16();
}

/* 0x416440 */
void Vehicle::Grid507f78_IncrementByMask16(void)
{
    struct Vehicle * obj = this;
    AM_TRACE(0x416440);
    const struct Mask16 *m = &obj->footprint_mask;
    for (int32_t r = 0; r < 16; r++) {
        int32_t y = r + m->y_offset;
        if (y < 0 || y >= (int32_t)g_4e2ef0)
            continue;
        for (int32_t c = 0; c < 16; c++) {
            int32_t x = m->x_offset + c;
            if (x < 0 || x >= (int32_t)g_4e368c)
                continue;
            if (m->row_bits[r] & (1u << (15 - c)))
                g_507f78[y * g_4e2f9c + x]++;
        }
    }
}

/* 0x4164e0 */
uint32_t Vehicle::Obj_RunAndClearIfField148Eq2(void)
{
    struct Vehicle * obj = this;
    AM_TRACE(0x4164e0);

    if (obj->field_0x148 != 2)
        return 0;

    ((struct Vehicle *)(obj))->Obj416430_DecrementMask16_416430();
    obj->field_0x148 = 0;
    return 2;
}

/* 0x416510 */
void AM_FASTCALL Obj_IncrementGridMaskAndSetField148(struct Vehicle *obj, int32_t flag)
{
    AM_TRACE(0x416510);

    if (flag != 0) {
        ((struct Vehicle *)(obj))->Grid507f78_IncrementByMask16();
        obj->field_0x148 = 2;
    }
}

/* 0x416530 */
uint32_t AM_FASTCALL Map_CountMaskCellsAndBlocked(uint32_t arg_1, int32_t arg_2, void *arg_3, void *arg_4)
{
    AM_TRACE(0x416530);
    struct Mask16 *mask = (struct Mask16 *)(uintptr_t)arg_2;
    uint32_t *out1 = (uint32_t *)arg_3;
    uint32_t *out2 = (uint32_t *)arg_4;
    int32_t row = 0;
    int32_t col;
    uint32_t eax = 0;

    *out1 = 0;
    *out2 = 0;
    do {
        col = 0;
        for (int32_t bit = 0xf; bit >= 0; bit--) {
            eax = 1u << bit;
            if ((mask->row_bits[row] & eax) != 0) {
                *out1 += 1;
                eax = Map_IsCellInBoundsAndEmpty(col + (int32_t)mask->x_offset,
                                row + (int32_t)mask->y_offset,
                                arg_1);
                if (eax == 0) {
                    *out2 += 1;
                    eax = (uint32_t)(uintptr_t)arg_4;
                }
            }
            col++;
        }
        row++;
    } while (row < 0x10);
    return eax;
}

/* 0x4165d0 */
void AM_FASTCALL Mask16_CountSetBitsAndFailedCellTests(uint32_t n, const struct Mask16 *m, int32_t *count, int32_t *blocked)
{
    AM_TRACE(0x4165d0);
    *count = 0;
    *blocked = 0;
    for (int32_t r = 0; r < 16; r++) {
        for (int32_t c = 0; c < 16; c++) {
            if (!(m->row_bits[r] & (1u << (15 - c))))
                continue;
            (*count)++;
            if (Map_IsCellInBoundsAndByteBelow0f(m->x_offset + c, m->y_offset + r, n) == 0)
                (*blocked)++;
        }
    }
}

/* 0x416670 */
uint32_t AM_FASTCALL Map_IsCellInBoundsAndByteBelow0f(int32_t arg_1, int32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x416670);
    int32_t ecx;
    ecx = arg_1;
    int32_t edx;
    edx = arg_2;
    uint16_t ax;
    uint16_t si;
    uint32_t result;

    if (ecx < 0) {
        result = 0;
        goto	done;
    }

    if (edx < 0) {
        result = 0;
        goto	done;
    }

    ax = g_4e368c;
    if (ecx >= (int32_t)ax) {
        result = 0;
        goto	done;
    }

    si = g_4e2ef0;
    if (edx >= (int32_t)si) {
        result = 0;
        goto	done;
    }

    edx = edx * (int32_t)ax + ecx;
    result = g_4e3554;
    if (((int8_t)((uint8_t *)result)[edx]) >= 0x0f) {
        result = 0;
        goto	done;
    }

    result = 1;

done:
    return result;
}

/* 0x4166c0 */
uint32_t fn_4166c0(void)
{
    AM_TRACE(0x4166c0);
    return 0;
}

/* 0x4166d0 */
uint32_t AM_FASTCALL ItemMask_CopyClearingBitsOfOther(struct Mask16 *base_mask, struct Mask16 *source_mask, struct Mask16 *dest_mask)
{
    AM_TRACE(0x4166d0);
    *dest_mask = *source_mask;

    int32_t xdiff = (int32_t)source_mask->x_offset -
                    (int32_t)base_mask->x_offset;
    int32_t abs_xdiff = xdiff < 0 ? -xdiff : xdiff;
    if (abs_xdiff > 15)
        return 0;

    int32_t ydiff = (int32_t)source_mask->y_offset -
                    (int32_t)base_mask->y_offset;
    int32_t src_col = xdiff < 0 ? -xdiff : 0;
    int32_t col_count = xdiff > 0 ? 16 - xdiff : 16;
    int32_t dst_row = ydiff < 0 ? -ydiff : 0;
    int32_t row_count = ydiff > 0 ? 16 - ydiff : 16;

    if (dst_row >= row_count)
        return 0;

    row_count -= dst_row;
    for (int32_t row = 0; row < row_count; row++) {
        uint16_t *dst = &dest_mask->row_bits[dst_row + row];
        const uint16_t src = base_mask->row_bits[ydiff + dst_row + row];

        if (src_col < col_count) {
            int32_t bit = 15 - src_col;
            int32_t count = col_count - src_col;
            for (int32_t i = 0; i < count; i++, bit--) {
                int32_t src_bit = bit + (int32_t)base_mask->x_offset -
                                  (int32_t)source_mask->x_offset;
                if (src & (uint16_t)(1u << (src_bit & 0x1f)))
                    *dst &= (uint16_t)~(1u << (bit & 0x1f));
            }
        }
    }

    return 0;
}

/* 0x4167f0 */
uint32_t AM_FASTCALL ItemMask_TestCell(int32_t x, int32_t y, const struct Mask16 *m)
{
    AM_TRACE(0x4167f0);
    int32_t mx = m->x_offset;
    if (x < mx || x > mx + 15)
        return 0;
    int32_t my = m->y_offset;
    if (y < my || y > my + 15)
        return 0;
    return (m->row_bits[y - my] & (1u << (mx - x + 15))) != 0;
}

/* 0x416860 */
int32_t AM_FASTCALL Army_FindItemAtCell(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x416860);

    for (int32_t army_index = 0; army_index < 4; army_index++) {
        struct Army *army = Army_Get(army_index);

        if ((int8_t)army->deploy_count <= 0) {
            continue;
        }

        int32_t item_index = 0;
        do {
            struct Vehicle *obj = army->vehicles[item_index];

            if (obj->field_0x068 == 1 && obj->cell != 0 &&
                ItemMask_TestCell((int32_t)arg_1, (int32_t)arg_2,
                                  &obj->footprint_mask) != 0) {
                return (int32_t)(uintptr_t)obj;
            }

            item_index++;
        } while (item_index < (int32_t)(int8_t)army->deploy_count);
    }

    return 0;
}

/* 0x4168e0 */
uint32_t Vehicles_Init(void)
{
    AM_TRACE(0x4168e0);
    char path[0x20];
    char name[0x40];
    int32_t files;
    int32_t done;
    int32_t index;
    int32_t i;
    int32_t j;
    int32_t obj;

    if (g_vehiclesInitialized != 0) {
        return 1;
    }
    lib_sprintf(path, s_4b2c90, (const char *)g_obj_4e2f59);
    ((struct ObjUntyped *)((int32_t)(uintptr_t)path))->DriveManager_ChdirDotThenPath();

    files = 0;
    done = 0x2ee0;
    for (index = 1; index <= 4; index++) {
        int32_t sum = 0;
        int32_t progress;

        for (i = 0; i < 4; i++) {
            sum += g_4f7808_slots[i].field_0x00c[index];
        }
        if (sum == 0) {
            continue;
        }

        progress = done;
        files += 2;
        done += 0xbe;
        for (j = 0; j < 2; j++) {
            Globals507eec_Clear();
            lib_sprintf(name, s_4b2c88, (const char *)(uintptr_t)((struct ObjUntyped *)(index))->Vehicle_GetTypeName(), g_4b2b68_names[j]);
            obj = LoadAxsFile(name, 0x480);
            if (obj != 0) {
                CSpriteCatalog_SetupSlotsFromTable_Forward_4293f0((uint32_t)obj, (uint32_t)(uintptr_t)g_4b2abc_tables[index - 1]);
                g_4f72d8_objs[index][j] = obj;
            }
            Progress_DrawBar_441990(progress, 0x4e20);
            progress += 0x5f;
        }
        ((struct ObjUntyped *)(index))->Vehicle_GetTypeName();
        ((struct Rec429400Table *)(g_4b2abc_tables[index - 1]))->Table429400_ResolveMissingValuesFromSource(NULL);

        progress = done;
        files += 2;
        done += 0xbe;
        for (j = 0; j < 2; j++) {
            Globals507eec_Clear();
            lib_sprintf(name, s_4b2c88, (const char *)(uintptr_t)((struct ObjUntyped *)(index))->Vehicle_GetTypeName(), g_4b2b70_names[j]);
            obj = LoadAxsFile(name, 0x480);
            if (obj != 0) {
                CSpriteCatalog_SetupSlotsFromTable_Forward_4293f0((uint32_t)obj, (uint32_t)(uintptr_t)g_4b2ad4_tables[index - 1]);
                g_4f72a8_objs[index][j] = obj;
            }
            Progress_DrawBar_441990(progress, 0x4e20);
            progress += 0x5f;
        }
        ((struct ObjUntyped *)(index))->Vehicle_GetTypeName();
        ((struct Rec429400Table *)(g_4b2ad4_tables[index - 1]))->Table429400_ResolveMissingValuesFromSource(NULL);
    }

    done = files * 0x5f + 0x2ee0;
    for (i = 0; i < 2; i++) {
        uint32_t flags = 0x80;

        if (crt_strncmp(crt_strupr(g_4b2b78_names[i]), s_4b2c80, 4) == 0) {
            flags = 0;
        }
        obj = LoadAxsFile(g_4b2b78_names[i], flags);
        if (obj != 0) {
            CSpriteCatalog_SetupSlotsFromTable_Forward_4293f0((uint32_t)obj, (uint32_t)(uintptr_t)&g_4b2b18_table);
            g_4f7308_table[i] = (void *)(uintptr_t)obj;
        }
        Progress_DrawBar_441990(done, 0x4e20);
        done += 0x5f;
    }
    ((struct Rec429400Table *)(&g_4b2b18_table))->Table429400_ResolveMissingValuesFromSource(NULL);
    g_vehiclesInitialized = 1;
    Table4eb2a8_Build_415f40();
    return g_vehiclesInitialized;
}

/* 0x416b80 */
void Ptrs4f72b0_ReleaseAll(void)
{
    AM_TRACE(0x416b80);
    if (g_vehiclesInitialized == 0)
        return;
    for (int group = 0; group < 4; group++) {
        for (int k = 0; k < 2; k++) {
            ((struct CSpriteCatalog *)(g_4f72e0_table[group * 2 + k]))->SpriteCatalog_Release();
            g_4f72e0_table[group * 2 + k] = NULL;
        }
        for (int k = 0; k < 2; k++) {
            ((struct CSpriteCatalog *)(g_4f72b0_table[group * 2 + k]))->SpriteCatalog_Release();
            g_4f72b0_table[group * 2 + k] = NULL;
        }
    }
    for (int k = 0; k < 2; k++) {
        ((struct CSpriteCatalog *)(g_4f7308_table[k]))->SpriteCatalog_Release();
        g_4f7308_table[k] = NULL;
    }
    g_vehiclesInitialized = 0;
}

/* 0x416c00 */
uint32_t AM_FASTCALL Obj_GetPointFromTableEntryPlusPos(struct Vehicle *self, int16_t *out)
{
    AM_TRACE(0x416c00);

    struct ObjE4 *sprite = self->sprite;
    if (self->use_second_sprite != 0) {
        sprite += 1;
    }

    struct ObjE4Frame *frame = &sprite->frame_array[sprite->frame_index];
    out[0] = (int16_t)(frame->x_offset + sprite->x);
    out[1] = (int16_t)(frame->y_offset + sprite->y);

    return (uint32_t)sprite;
}

/* 0x416c60 */
uint32_t Vehicle::Obj_FireWeapon_416c60(void)
{
    struct Vehicle * self_ = this;
    AM_TRACE(0x416c60);

    struct Weapon *weapon = self_->weapon;
    if (weapon == NULL || weapon->kind == 0) {
        return 0;
    }

    if (((struct ObjUntyped *)((((int32_t)self_->packed_type_flags >> 26) & 7) - 1))->Army_IsOccupied_41ac10() != 0) {
        if (((struct Weapon *)(weapon))->Weapon_IntervalElapsed_446120() == 0 || weapon->count == 0) {
            return 0;
        }
        if (weapon->count > 0) {
            weapon->count--;
        }
        ((struct ObjE4 *)((struct ObjE4 *)weapon))->Obj_ClearWeaponElapsedMs_446110();
        ((struct ObjUntyped *)(self_))->NetMsg_SendSubtype2();
    }

    ((struct ObjUntyped *)((uint32_t)self_))->Obj_Call449a90ForSlots0To3();

    uint32_t point = (uint32_t)self_;
    Obj_GetPointFromTableEntryPlusPos(self_, (int16_t *)&point);
    ((struct Vehicle *)(self_))->Obj_StoreFireRangeAndAngle_416d10(point);

    uint32_t id = self_->packed_type_flags;
    uint32_t arg7 = ((struct ObjHead *)((struct ObjHead *)self_))->Obj_GetHighNibbleX4_From4e355c();
    int32_t angle = (int16_t)self_->fire_angle;
    uint32_t range = self_->fire_range;
    uint32_t height = ((struct ObjHead *)((struct ObjHead *)self_))->Obj_GetHighNibbleX4_From4e355c() + 8;

    Obj_FireWeaponDispatch_445c70((((int32_t)self_->packed_type_flags >> 26) & 7) - 1, weapon,
              (const struct tagPOINTS *)&point, height, range, angle, arg7, id);

    return 0;
}

/* 0x416d10 */
uint32_t Vehicle::Obj_StoreFireRangeAndAngle_416d10(uint32_t point)
{
    struct Vehicle * self_ = this;
    AM_TRACE(0x416d10);
    uint64_t res = GetFireRangeAndAngle_445fe0(self_->weapon, &point, (int32_t)self_->turret_facing_angle, NULL);
    self_->fire_range = (uint8_t)res;
    self_->fire_angle = (uint16_t)(res >> 32);
    return (uint32_t)res;
}

/* 0x416d40 */
uint32_t AM_FASTCALL Army_AddDeployUnit_416d40(uint32_t army_index, int32_t type)
{
    AM_TRACE(0x416d40);

    struct Army *army = Army_Get(army_index);
    if (army->deploy_count == 50)
        return 1;

    uint32_t failed = 1;
    struct Vehicle *obj = (struct Vehicle *)(uintptr_t)lib_malloc(0x160);
    if (obj != NULL) {
        memset(obj, 0, 0x160);
        obj->field_0x068 = 0;
        obj->looped_audio_handle = -1;
        ObjHead_449bd0(obj, army_index, 2, type, (int8_t)army->deploy_count);
        ((struct Vehicle *)(obj))->DeployUnit_Init_4173d0();
        army->vehicles[(int8_t)army->deploy_count] = obj;
        army->deploy_count++;

        obj->sprite = (struct ObjE4 *)(uintptr_t)lib_malloc(0x1c8);
        if (obj->sprite != NULL) {
            ObjE4_ClearAndCreateObject_4146f0(0xff, 0xff, &obj->sprite[0], 1);
            obj->sprite[0].time_ms = 5000;
            ObjE4_ClearAndCreateObject_4146f0(0xff, 0xff, &obj->sprite[1], 1);
            obj->sprite[1].time_ms = 5000;
            if (type != 4) {
                ObjE4_LinkChildAndSetFlag2(&obj->sprite[0], &obj->sprite[1]);
                obj->use_second_sprite = 1;
            }
            uint32_t value0 = ((struct ObjUntyped *)(army_index))->Table4f75e8_GetEntry_418ba0();
            ObjE4_SetField8_4154b0(&obj->sprite[0], value0);
            uint32_t value1 = ((struct ObjUntyped *)(army_index))->Table4f75e8_GetEntry_418ba0();
            ObjE4_SetField8_4154b0(&obj->sprite[1], value1);
            ObjE4_SetField0C_414810(&obj->sprite[0], (int32_t)(intptr_t)obj);
            failed = 0;
        }
    }
    return failed;
}

/* 0x416ea0 */
uint32_t ObjUntyped::Obj_FreeOwnedBlocksAndSelf(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x416ea0);
    ((struct Vehicle *)(arg_1))->Obj_RunAndClearIfField148Eq2();
    ((struct ObjUntyped *)(arg_1))->Game_FreeString();
    if (((struct Obj4490d0 *)arg_1)->field_0x0e0 != 0) {
        lib_free((void *)((struct Obj4490d0 *)arg_1)->field_0x0e0);
        ((struct Obj4490d0 *)arg_1)->field_0x0e0 = 0;
    }
    if (((struct Obj4490d0 *)arg_1)->released_object != 0) {
        Nop_41d340();
        ((struct ObjUntyped *)((void *)((struct Obj4490d0 *)arg_1)->released_object))->Obj_Unlink_423540();
        ((struct Obj4490d0 *)arg_1)->released_object = 0;
        Nop_41d340();
    }
    if (((struct Obj4490d0 *)arg_1)->field_0x09c != 0) {
        if (((struct Obj4490d0 *)arg_1)->field_0x09c + 0xe4 != 0) {
            ((struct ObjUntyped *)((uint32_t)((struct Obj4490d0 *)arg_1)->field_0x09c + 0xe4))->ObjE4_ClearBit0ChainThenReleaseEntryArray();
        }
        if (((struct Obj4490d0 *)arg_1)->field_0x09c != 0) {
            ((struct ObjUntyped *)((uint32_t)((struct Obj4490d0 *)arg_1)->field_0x09c))->ObjE4_ClearBit0ChainThenReleaseEntryArray();
        }
        lib_free((void *)((struct Obj4490d0 *)arg_1)->field_0x09c);
        ((struct Obj4490d0 *)arg_1)->field_0x09c = 0;
    }
    lib_free((void *)arg_1);
    return 0;
}

/* 0x416f40 */
void Vehicle::Obj_ClearAndDeploy_416f40(void)
{
    struct Vehicle * self = this;
    AM_TRACE(0x416f40);
    struct ObjE4 *sprite = self->sprite;

    self->field_0x068 = 0;
    self->field_0x01c = 0;
    ((struct Vehicle *)(self))->Obj_RunAndClearIfField148Eq2();

    int32_t army_index = (((int32_t)self->packed_type_flags >> 26) & 7) - 1;
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(army_index))->Army_GetObj4490d0();
    if (obj->vehicle == self) {
        ((struct Obj4490d0 *)(obj))->Obj4490d0_UnlinkAndPlaceAtNearbyCell();
    }

    self->requested_speed = 0;
    sprite->speed = 0;
    if (self->target_node != NULL) {
        Nop_41d340();
        ((struct ObjUntyped *)(self->target_node))->Obj_Unlink_423540();
        self->target_node = NULL;
        Nop_41d340();
    }

    ObjE4_ClearBit0Chain_4147c0(self->sprite, 1);
    Obj_SetPosNotifyCell_44b080((uint32_t)(uintptr_t)self, (uint32_t)(uintptr_t)a_4e3aa4);
    ((struct Vehicle *)(self))->DeployUnit_Init_4173d0();
}

/* 0x416fd0 */
uint32_t AM_FASTCALL Army_ClaimFreeItemAndDeploy(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
    AM_TRACE(0x416fd0);
    uint32_t result;
    result = Army_ClaimFreeItem(arg_1, arg_2);
    if (result != 0) {
        return DeployUnit_AndSendNetMsg(result, arg_3, arg_4);
    }
    return result;
}

/* 0x416ff0 */
uint32_t ObjUntyped::Map_CellIndexIfCheck41adf0AndBit8Set_416ff0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x416ff0);
    uint32_t result = ((struct ObjUntyped *)(arg_1))->Map_CellOrZeroIfBlockedOrKind3HitAt_41adf0();
    if (result != 0) {
        uint32_t val = ((struct ObjUntyped *)(arg_1))->Map_CellIndexIfTable608434Bit8Set_430010();
        int32_t is_neg = -(int32_t)(val != 0);
        return (uint32_t)((int32_t)arg_1 & is_neg);
    }
    return 0;
}

/* 0x417010 */
uint32_t AM_FASTCALL DeployUnit_417010(struct Vehicle *obj, int16_t *point, int16_t angle)
{
    AM_TRACE(0x417010);
    int32_t type0 = (int32_t)((obj->packed_type_flags >> 16) & 0x3f) - 1;
    if (((obj->packed_type_flags >> 26) & 7) != 1 && g_game->net_role == 0)
        obj->collision_mode = 1;
    ((struct Vehicle *)(obj))->DeployUnit_Init_4173d0();

    uint32_t cell = (int16_t)(point[1] >> 4) * (int32_t)g_4e368c + (int16_t)(point[0] >> 4);
    if (((struct ObjUntyped *)(cell))->Map_CellOrZeroIfBlockedOrKind3HitAt_41adf0() == 0 || ((struct ObjUntyped *)(cell))->Map_CellIndexIfTable608434Bit8Set_430010() == 0) {
        int32_t y = point[1];
        int32_t x = point[0];
        fn_423710_log(s_4b2cd4, ((struct ArmyItem *)((struct ArmyItem *)obj))->FormatUnitString(), x, y);
        cell = Map_FindFirstCellInExpandingSquareRings((uintptr_t)obj, cell, 100, &ObjUntyped::Map_CellIndexIfCheck41adf0AndBit8Set_416ff0);
        point[0] = (int16_t)((cell % g_4e368c) << 4);
        uint32_t row = (cell / g_4e368c) << 4;
        point[1] = (int16_t)row;
        if (point[0] == 0)
            return row;
    }

    Obj_SetPosNotifyCell_44b080((uintptr_t)obj, (uintptr_t)point);
    obj->field_0x068 = 1;
    obj->angle = angle;
    obj->angle_delta = 0;
    obj->field_0x134 = 0;
    ObjE4_Init_414340(obj->sprite, (uint16_t)obj->coordinates[0], (uint16_t)obj->coordinates[1],
              ((int16_t **)a_4b2ab8)[type0], 0x51, angle, -128);
    ((struct ObjE4 *)(obj->sprite))->ObjE4_4142d0();
    ObjE4_SetFlag1Chain_414770(obj->sprite, 0);
    if (obj->use_second_sprite != 0) {
        obj->turret_facing_angle = obj->angle;
        ObjE4_Init_414340(&obj->sprite[1], (uint16_t)obj->coordinates[0], (uint16_t)obj->coordinates[1],
                  ((int16_t **)a_4b2ad0)[type0], 0x51, obj->angle, -128);
        ObjE4_SetFlag1Chain_414770(&obj->sprite[1], 0);
    }
    obj->requested_speed = 0;
    ObjE4_SetFieldDC_414990(obj->sprite, -128, 0);
    Obj_AdvancePositionByVelocity(obj->sprite, 0, 0);
    if (obj->coordinates[0] != obj->sprite->x ||
        obj->coordinates[1] != obj->sprite->y)
        fn_423710_log(s_4b2ca0, ((struct ArmyItem *)((struct ArmyItem *)obj))->FormatUnitString());
    Obj_SetWord0COfPtr20_4466b0((int32_t)(uintptr_t)obj,
              (uint32_t)(int32_t)g_504b5c_recs[type0].field_0x000);
    Node691968_CreateForOwner(((obj->packed_type_flags >> 26) & 7) - 1, 2, (struct Node691968Owner *)obj, 0);
    int32_t facing = obj->angle;
    int32_t kind = (int32_t)((obj->packed_type_flags >> 16) & 0x3f) - 1;
    uint32_t position = obj->packed_point;
    Army_BuildItemFootprintMask(facing, kind, position, &obj->footprint_mask);
    obj->pending_event_id = -2;

    int32_t direction = (((facing + 4) % 256) >> 3) & 0x1f;
    int32_t quarter_x = (position >> 2) & 3;
    int32_t quarter_y = (position >> 18) & 3;
    uint8_t span = g_4eb2a8_spans[((kind * 32 + direction) * 4 + quarter_x) * 4 + quarter_y][15];
    uint32_t end = span & 0xf;
    if (span == 0x40)
        return span;
    return (uint32_t)(span >> 4) > end ? end : 0;
}

/* 0x417250 */
void AM_FASTCALL Army_BuildItemFootprintMask(int32_t angle, int32_t kind, uint32_t pos, struct Mask16 *mask)
{
    AM_TRACE(0x417250);
    int16_t x = (int16_t)pos, y = (int16_t)(pos >> 16);
    int32_t qx = ((int8_t)x >> 2) & 3;
    int32_t qy = ((int8_t)y >> 2) & 3;
    int32_t b = (((angle + 4) % 256) >> 3) & 0x1f;
    mask->x_offset = (int16_t)((x >> 4) - 8);
    mask->y_offset = (int16_t)((y >> 4) - 8);
    memset(mask->row_bits, 0, sizeof mask->row_bits);
    const uint8_t *rec = g_4eb2a8_spans[((kind * 32 + b) * 4 + qx) * 4 + qy];
    for (int32_t r = 0; r < 16; r++) {
        int32_t v = rec[r];
        if (v == 0x40)
            continue;
        int32_t first = v >> 4, last = v & 0xf;
        if (first > last)
            continue;
        uint16_t bits = mask->row_bits[r];
        for (int32_t c = first; c <= last; c++)
            bits |= (uint16_t)(1u << (15 - c));
        mask->row_bits[r] = bits;
    }
}

/* 0x417330 */
uint32_t AM_FASTCALL ArmyItem_SetDword6cWord70_417330(struct ArmyItem *item, uint32_t *src, uint16_t value)
{
    AM_TRACE(0x417330);
    uint32_t loaded = *src;
    item->field_0x06c_dword = loaded;
    item->state_code = value;
    return loaded;
}

/* 0x417350 */
uint32_t AM_FASTCALL DeployUnit_AndSendNetMsg(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x417350);
    ((uint32_t (AM_FASTCALL *)(void *, void *, uint32_t))DeployUnit_417010)(
        (void *)(uintptr_t)arg_1, (void *)(uintptr_t)arg_2, arg_3);
    return ((struct ObjUntyped *)((void *)(uintptr_t)arg_1))->NetMsg_SendType10Subtype11();
}

/* 0x417370 */
int32_t AM_FASTCALL Army_ClaimFreeItem(uint32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x417370);
    struct Army *army = Army_Get(arg_1);
    int8_t count = (int8_t)army->deploy_count;
    if (count <= 0) {
        return 0;
    }
    for (int32_t i = 0; i < count; i++) {
        struct ArmyItem *item = army->items[i];
        if (item->unit_count == 0) {
            int32_t val = (int32_t)((item->unit_type >> 16) & 0x3f) - 1;
            if (val == arg_2) {
                if (item->allocated == 0) {
                    item->allocated = 1;
                    return (int32_t)item;
                }
            }
        }
    }
    return 0;
}

/* 0x4173d0 */
void Vehicle::DeployUnit_Init_4173d0(void)
{
    struct Vehicle * obj = this;
    AM_TRACE(0x4173d0);

    int32_t idx = (int32_t)(((obj->packed_type_flags >> 16) & 0x3fu) - 1u);
    const struct Rec504b44 *rec = &g_504b44_table[idx];

    uint16_t val_08 = rec->hit_points;
    obj->max_health = val_08;
    obj->field_0x01c = val_08;
    obj->forward_speed_limit = rec->forward_speed_limit;
    obj->reverse_speed_limit = rec->reverse_speed_limit;
    obj->acceleration_divisor = (int32_t)rec->accel_divisor;
    obj->mode_divisor = (int32_t)rec->mode_divisor;
    obj->deceleration_divisor = (int32_t)rec->alt_divisor;

    struct Weapon *sub = (struct Weapon *)obj->embedded_obj;
    obj->weapon = sub;

    int32_t kind = rec->kind;
    int32_t count = (int32_t)rec->count;
    if (kind != 0) {
        Obj446190_Init_446190(sub, kind, count);
        ObjE4_SetCurrentImage_446700((int32_t)(uintptr_t)obj->weapon, (uint32_t)(uintptr_t)obj);
    }

    obj->collision_damage = rec->field_0x024;
    obj->damage_resistance = rec->field_0x026;
    obj->type_table_entry = &g_4f7310_table[idx];
    obj->reverse_link = NULL;
}

/* 0x4174a0 */
uint32_t AM_FASTCALL ItemFootprint_AllCellsPassMapCheck(void *pos, int32_t angle, int32_t kind)
{
    AM_TRACE(0x4174a0);
    const struct SoundPlayRecord *point = (const struct SoundPlayRecord *)pos;
    int16_t x = point->field_0x000[0];
    int16_t y = point->field_0x000[1];
    int32_t qx = ((int8_t)x >> 2) & 3;
    int32_t qy = ((int8_t)y >> 2) & 3;
    int32_t dir = (((angle + 4) % 256) >> 3) & 0x1f;
    int16_t tx = (int16_t)(x >> 4);
    int16_t ty = (int16_t)(y >> 4);
    int32_t owner = (int32_t)((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_GetArray218Entry_426f60(0);
    const uint8_t *rec = g_4eb2a8_spans[((kind * 32 + dir) * 4 + qx) * 4 + qy];

    for (int32_t i = 0; i < 16; i++) {
        int32_t v = rec[i];
        if (v == 0x40)
            continue;
        int32_t first = v >> 4, last = v & 0xf;
        if (first > last)
            continue;
        for (int32_t j = first; j <= last; j++) {
            if (Map_IsCellInBoundsAndEmpty(j + tx - 8, i + ty - 8, (uint32_t)kind) == 0)
                return 0;
            int32_t offset = (int32_t)((uint32_t)(j + ty - 8) << (g_4e2fa4 & 0x1f)) + j + tx - 8;
            int32_t side = (g_4e355c_cells[offset] & 7) - 1;
            if (side != owner && side != g_4e2e10)
                return 0;
        }
    }
    return 1;
}

/* 0x4175f0 */
uint32_t AM_FASTCALL Table4eb2a8_HasArmyEntry_4175f0(void *arg_1, int32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x4175f0);
    struct SoundPlayRecord *point = (struct SoundPlayRecord *)arg_1;

    int32_t x_base = (int32_t)point->field_0x000[0] >> 4;
    int32_t y_base = (int32_t)point->field_0x000[1] >> 4;

    int32_t qx = ((int8_t)point->field_0x000[0] >> 2) & 3;
    int32_t qy = ((int8_t)point->field_0x000[1] >> 2) & 3;

    int32_t v = arg_2 + 4;
    int32_t sgn = v >> 31;
    int32_t t8 = ((((v ^ sgn) - sgn) & 0xff) ^ sgn) - sgn;
    int32_t t = (t8 >> 3) & 0x1f;

    uint32_t ebp = (arg_3 << 5) + (uint32_t)t;
    uint32_t row = ((ebp * 4) + (uint32_t)qx) * 4 + (uint32_t)qy;
    const uint8_t *cells = g_4eb2a8_spans[row];

    for (int32_t r = 0; r < 16; r++) {
        uint8_t span = cells[r];
        if (span == 0x40)
            continue;
        int32_t first = span >> 4;
        int32_t last = span & 0xf;
        if (first > last)
            continue;

        int32_t y = y_base + r - 8;
        int32_t x = x_base + first;
        for (int32_t c = first; c <= last; c++, x++) {
            if (Armies_FindEntryByLinearKey(x - 8, y) != 0)
                return 1;
            if (Army_FindByCellIndex(x - 8, y) != 0)
                return 1;
        }
    }
    return 0;
}

/* 0x4176f0 */
void Vehicle::Obj416430_UpdatePosition_4176f0(void)
{
    struct Vehicle * obj = this;
    AM_TRACE(0x4176f0);

    union {
        uint32_t packed;
        int16_t coord[2];
    } destination, proposed;
    struct ObjE4 *sprite;
    int32_t speed, magnitude = 0;
    int16_t turn = ((volatile struct Vehicle *)obj)->angle_delta;
    int override = 0;

    if (obj->field_0x068 != 1 && obj->field_0x068 != 2)
        return;

    sprite = obj->sprite;
    destination.packed = ((struct ObjUntyped *)(turn + sprite->dir_index))->Math_Mod256_414160();

    if (obj->signed_coords[0] != 0) {
        int32_t cell, terrain;

        obj->turret_facing_angle = obj->secondary_sprite_angle;
        ObjE4_SetFieldA0_4146c0(&sprite[1], obj->turret_facing_angle);
        speed = obj->override_speed;
        magnitude = speed < 0 ? -speed : speed;
        obj->current_speed = (int16_t)speed;

        cell = (obj->signed_coords[1] >> 4) * g_4e368c
             + (obj->signed_coords[0] >> 4);
        if (Map_ApproxDistanceCells(obj->cell, cell) < 2) {
            destination.packed = obj->override_point;
            obj->signed_coords[0] = 0;
        } else {
            terrain = Map_ApproxDistanceCells(obj->cell, cell);
            uint32_t now = g_game->time_ms_a;
            if (terrain < 4 || now > obj->next_override_time) {
                long double distance = terrain < 4 ? g_4a08d8 : g_4a08e0;
                obj->next_override_time = now + 30;
                int16_t angle = (int16_t)Math_AngleBetweenShortPoints(obj->coordinates,
                                                  obj->signed_coords);
                destination.coord[0] = (int16_t)(int64_t)(obj->coordinates[0]
                    - (long double)g_4ea778_dir_dx[angle] * distance);
                destination.coord[1] = (int16_t)(int64_t)(obj->coordinates[1]
                    - (long double)g_4e9f78_dir_dy[angle] * distance);
            } else {
                destination.packed = obj->packed_point;
            }
        }
        ObjE4_SetFieldA0_4146c0(sprite, obj->sprite_angle);
        override = 1;
    } else if (((struct ObjUntyped *)((int32_t)((obj->packed_type_flags >> 26) & 7) - 1))->Army_IsOccupied_41ac10() == 0) {
        speed = obj->current_speed;
        magnitude = speed < 0 ? -speed : speed;
        destination.packed = g_4e3aa4;
        int32_t limit = speed < 0 ? obj->reverse_speed_limit : obj->forward_speed_limit;
        uint32_t angle = (uint16_t)obj->sprite_angle;
        if (speed < 0)
            angle |= 0xffff0000u;
        proposed.packed = Obj_ComputeProjectedPosition(sprite, angle, limit);
        if (Rect_ContainsPoint16(a_4e3014, proposed.coord) == 0) {
            speed = 0;
            obj->requested_speed = 0;
        }
    } else {
        int linked = obj->reverse_link != NULL;
        int32_t limit;
        int32_t collision = 0, overlap = 0;
        struct Mask16 proposed_mask, difference_mask;

        obj->speed_word = obj->current_speed;
        if (linked || obj->collision_mode != 0) {
            speed = obj->requested_speed;
            magnitude = 0;
            if (speed != 0) {
                int32_t minimum = obj->collision_mode != 0 ? 10 : 30;
                magnitude = speed < 0 ? -speed : speed;
                if (magnitude > 800)
                    magnitude = 800;
                if (magnitude < minimum)
                    magnitude = minimum;
                if (speed < 0) {
                    speed = -magnitude;
                    turn = (int16_t)-turn;
                } else {
                    speed = magnitude;
                }
            }
            uint32_t kind = (obj->packed_type_flags >> 16) & 63;
            if (linked && (kind == 2 || kind == 5)) {
                turn = (int16_t)((2 * turn * magnitude) / obj->forward_speed_limit);
                if (turn < -8)
                    turn = -8;
                if (turn > 8)
                    turn = 8;
            }
        } else {
            speed = obj->current_speed;
            if (speed > 0)
                speed -= 2;
            else if (speed < 0)
                speed += 2;
            obj->current_speed = (int16_t)speed;
        }

        limit = speed < 0 ? obj->reverse_speed_limit : obj->forward_speed_limit;
        if (linked) {
            proposed.packed = Obj_ComputeProjectedPosition(sprite, destination.packed, limit);
            if (Rect_ContainsPoint16(a_4e3014, proposed.coord) == 0) {
                speed = 0;
                obj->requested_speed = 0;
            }
        }

        if (speed != 0 || turn != 0) {
            proposed.packed = Obj_ComputeProjectedPosition(sprite, destination.packed, speed);
            Obj_ComputeProjectedPosition(sprite, destination.packed, limit);
            Army_BuildItemFootprintMask(destination.packed, (int32_t)((obj->packed_type_flags >> 16) & 63) - 1,
                      proposed.packed, &proposed_mask);
            ItemMask_CopyClearingBitsOfOther(&obj->footprint_mask, &proposed_mask, &difference_mask);
            collision = Obj416430_CollectHits_417ef0(obj, &difference_mask, &overlap);

            if (obj->collision_mode != 0) {
                if (collision > 0 || ObjE4_CheckPositionLimits_42cab0(sprite, proposed.coord[0], proposed.coord[1]) == 0 ||
                    g_4e3554_cells[(proposed.coord[1] >> 4) * g_4e368c +
                                  (proposed.coord[0] >> 4)] >= 15) {
                    obj->requested_speed = 0;
                    speed = 0;
                    turn = 0;
                }
            } else {
                int32_t count, blocked;
                Mask16_CountSetBitsAndFailedCellTests(((obj->packed_type_flags >> 16) & 63) - 1, &proposed_mask,
                          &count, &blocked);

                int32_t next_collision = (int32_t)((uint32_t)collision + 1);
                if (blocked > next_collision)
                    collision = next_collision;
                if ((collision <= 1 && blocked < 4) || obj->saved_collision_count > blocked ||
                    g_4f73d0 != 0) {
                    if (overlap != 0)
                        obj->collision_counter = 0;
                    obj->saved_collision_count = (int16_t)blocked;
                } else {
                    int32_t ticks = (int32_t)++obj->collision_counter;
                    if (ticks >= 20) {
                        if (collision <= ticks / 20 && blocked <= 4)
                            obj->collision_counter = 0;
                        obj->saved_collision_count = (int16_t)blocked;
                    }
                    if (obj->collision_counter != 0) {
                        int32_t current = obj->sprite->speed;
                        int32_t threshold = current < 0 ? -obj->reverse_speed_limit : obj->forward_speed_limit;
                        if ((current < 0 ? -current : current) >= threshold) {
                            Audio_PlayBufferScaledByCategory1(0x3fc, (int32_t)(uintptr_t)obj);
                            Extents4e3034_UpdateMaxByDistance_40ddb0(proposed.coord, 3);
                        }
                        obj->requested_speed = 0;
                        speed = 0;
                        turn = 0;
                    }
                }
            }
        }

        if (turn != 0) {
            int32_t angle = ((struct ObjUntyped *)(sprite->dir_index + turn))->Math_Mod256_414160();
            ObjE4_SetFieldA0_4146c0(sprite, angle);
            Obj416430_UpdateAngle_417eb0(obj, turn);
        }
        obj->angle_delta = 0;
        obj->current_speed = (int16_t)speed;
        destination.packed = g_4e3aa4;
    }

    ObjE4_SetFieldDC_414990(sprite, -128, speed);
    if (obj->field_0x01c != 0) {
        int32_t sequence = 81;
        if (speed != 0)
            sequence = magnitude >= 150 ? 83 : 80;
        Obj_SetField9eUnlessMinus1_4148f0(sprite, sequence);
    }
    ((struct ObjE4 *)(sprite))->ObjChain_AdvanceAnimFrames_415200();

    if (destination.coord[0] == 0) {
        Obj_AdvancePositionByVelocity(sprite, 1, 0);
    } else {
        sprite->packed_point = destination.packed;
        ((struct ObjE4 *)(sprite))->ObjChain_PositionFromParentFrameOffset();
    }

    obj->angle = sprite->dir_index;
    if (override || speed != 0 || turn != 0) {
        ((struct Vehicle *)(obj))->Obj_RunAndClearIfField148Eq2();
    } else if (obj->field_0x068 == 1 && (int16_t)obj->field_0x148 < 2) {
        if (++obj->field_0x148 == 2)
            ((struct Vehicle *)(obj))->Grid507f78_IncrementByMask16();
    }

    Army_BuildItemFootprintMask(obj->angle, (int32_t)((obj->packed_type_flags >> 16) & 63) - 1,
              obj->packed_point, &obj->footprint_mask);
    if (((struct ObjUntyped *)((int32_t)((obj->packed_type_flags >> 26) & 7) - 1))->Army_IsOccupied_41ac10() != 0)
        ((struct ObjUntyped *)(obj))->NetMsg_SendSubtype0();

    obj->angle_word = obj->turret_facing_angle;
    ((struct Weapon *)(obj->weapon))->Obj_AddGlobal4b3f70Field4c_ToField8();
    if (Obj_WasSightedByArmyIndexRecently_449b10(0, obj) != 0)
        obj->flags_unsighted_by_army0_0x4 &= (uint8_t)~4u;
    else
        obj->flags_unsighted_by_army0_0x4 |= 4;

    sprite->flags_linked_0x2 &= ~0x40000000u;
    sprite[1].flags_linked_0x2 &= ~0x40000000u;
    if (obj->flags_unsighted_by_army0_0x4 & 4) {
        sprite->flags_linked_0x2 |= 0x40000000u;
        sprite[1].flags_linked_0x2 |= 0x40000000u;
    }
    ObjHead_SetPositionAndNotifyCellChange((uint32_t)(uintptr_t)obj, (uint32_t)(uintptr_t)&sprite->packed_point);
    obj->incremented_timer_ms += g_game->frame_delta_ms;
    obj->timer_ms += g_game->frame_delta_ms;
}

/* 0x417eb0 */
void AM_FASTCALL Obj416430_UpdateAngle_417eb0(struct Vehicle *obj, int32_t delta)
{
    int16_t cur_angle;
    struct ObjE4 *sprites;
    int16_t wrapped;

    AM_TRACE(0x417eb0);
    cur_angle = obj->turret_facing_angle;
    sprites = obj->sprite;
    wrapped = (int16_t)((struct ObjUntyped *)((int32_t)((uint32_t)delta + (uint32_t)(int32_t)cur_angle)))->Math_Mod256_414160();
    obj->turret_facing_angle = wrapped;
    ObjE4_SetFieldA0_4146c0(&sprites[1], (int32_t)wrapped);
}

/* 0x417ef0 */
int32_t AM_FASTCALL Obj416430_CollectHits_417ef0(struct Vehicle *obj, struct Mask16 *mask, int32_t *cells)
{
    AM_TRACE(0x417ef0);
    uint32_t id = obj->packed_type_flags;
    int32_t c4 = obj->field_0x0c4_s16;
    int32_t total = 0;
    int32_t bit0_cells = 0;
    uint32_t own_449db0 = ((struct ObjHead *)((struct ObjHead *)obj))->Obj_GetHighNibbleX4_From4e355c();
    int32_t speed;
    int32_t speed_limit;
    float ratio;
    int32_t row, col, bit;
    union {
        int16_t xy[2];
        uint32_t packed;
    } point;

    *cells = 0;
    if (((obj->packed_type_flags >> 16) & 0x3f) == 3) {
        int16_t s = obj->current_speed;
        if (s >= 0) {
            int32_t half = obj->forward_speed_limit >> 1;
            speed = half > s ? half : s;
        } else {
            int32_t a = -((int32_t)obj->reverse_speed_limit / 2);
            int32_t b = -(int32_t)s;
            speed = a > b ? a : b;
        }
    } else {
        speed = obj->current_speed < 0 ? -(int32_t)obj->current_speed : obj->current_speed;
    }
    speed_limit = obj->forward_speed_limit;
    ratio = (float)((double)speed / speed_limit);

    for (row = 0; row < 16; row++) {
        for (bit = 15, col = 0; bit >= 0; bit--, col++) {
            int32_t x = mask->x_offset + col;
            int32_t y = row + mask->y_offset;
            int32_t cell, count;
            const uint8_t *cell_flags;
            struct Obj42ff20 *o;
            if (x < (int32_t)g_4e3004 || y < (int32_t)g_4e3008
                || x > (int32_t)g_4e300c || y > (int32_t)g_4e3010)
                continue;
            if (((uint32_t)mask->row_bits[row] & (1u << bit)) == 0)
                continue;
            cell = (int32_t)((uint32_t)g_4e368c * (uint32_t)y + (uint32_t)x);
            ++*cells;
            point.xy[0] = (int16_t)(((uint16_t)(mask->x_offset + col) << 4) + 8);
            point.xy[1] = (int16_t)(((uint16_t)(mask->y_offset + row) << 4) + 8);
            count = 0;
            for (o = (struct Obj42ff20 *)(uintptr_t)((struct ObjUntyped *)(point.xy))->Grid_CollectHitsAtPoint(); o != NULL; o = o->field_0x060) {
                uint32_t oid = o->head.field_0x000;
                int hit = 0;
                switch (OBJID_KIND(oid)) {
                case 3:
                    if (oid != id) {
                        int32_t other = ((struct Vehicle *)o)->field_0x0c6_s16;
                        count += 3;
                        if (other - obj->field_0x0c6_s16 <= 10) {
                            int32_t d = c4 - other;
                            if (d < 0)
                                d = 0;
                            ObjKind_Dispatch3Args_431f60(&o->head, speed_limit != 0 ? (int32_t)(int64_t)((double)d * ratio) : 0, 0,
                                      &point.packed, id);
                            count += 2;
                        } else if (ratio > g_4a08e8_double) {
                            ObjKind_Dispatch3Args_431f60((struct ObjHead *)obj, 1, 0, &point.packed, oid);
                        }
                    }
                    break;
                case 5:
                case 6: {
                    uint32_t d = own_449db0 - ((struct ObjHead *)(&o->head))->Obj_GetHighNibbleX4_From4e355c();
                    if ((int32_t)((int32_t)d < 0 ? 0u - d : d) <= 4)
                        hit = 1;
                    break;
                }
                case 7:
                case 8:
                case 9: {
                    uint32_t sub = (oid >> 16) & 0x3f;
                    if (o->field_0x06f_s8 > 0 && obj->collision_mode == 0)
                        count++;
                    if (sub == 2 || sub == 6 || sub == 10)
                        hit = 1;
                    break;
                }
                case 10:
                    count++;
                    hit = 1;
                    break;
                default:
                    break;
                }
                if (hit)
                    ObjKind_Dispatch3Args_431f60(&o->head, speed_limit != 0 ? (int32_t)(int64_t)((double)c4 * ratio) : 0, 0,
                              &point.packed, id);
            }
            cell_flags = (const uint8_t *)(uintptr_t)g_mapCellFlags;
            if (count == 0 && g_4e3554_cells[cell] >= 15
                && (cell_flags[cell] & 0x40) != 0
                && obj->collision_mode == 0)
                count = 1;
            if ((cell_flags[cell] & 1) != 0 && obj->collision_mode == 0)
                bit0_cells++;
            total += count;
        }
    }
    if (bit0_cells != 0)
        bit0_cells = 1;
    return total - bit0_cells;
}

/* 0x418280 */
uint32_t AM_FASTCALL ArmyItem_AdvancePositionAndAnim_418280(struct ArmyItem *self, uint16_t x, uint16_t y)
{
    uint32_t position;
    struct ObjE4 *sprite;

    AM_TRACE(0x418280);

    position = (uint32_t)x | ((uint32_t)y << 16);
    sprite = self->field_0x09c;
    Obj_SetPosNotifyCell_44b080((uint32_t)self, (uint32_t)&position);
    ((struct ObjE4 *)(sprite))->ObjChain_AdvanceAnimFrames_415200();
    Obj_AdvancePositionByVelocity(sprite, 0, 0);
    sprite->x = self->field_0x004_x;
    sprite->y = self->position_y;
    return ((struct ObjE4 *)((int32_t)(uintptr_t)sprite))->ObjChain_PlaceChildrenAtOwnFrameOffset();
}

/* 0x4182e0 */
uint32_t Vehicle::Obj416430_ApplyDriveFireAndTurret_4182e0(void)
{
    struct Vehicle * self_ = this;
    AM_TRACE(0x4182e0);

    if (self_->field_0x01c == 0) {
        return 0;
    }

    if (self_->field_0x0e4 != 0) {
        return 0;
    }

    int32_t ramp_target;
    if (g_controlInputBits & 0x2) {
        ramp_target = 0x3e8;
    } else if (g_controlInputBits & 0x4) {
        ramp_target = -1000;
    } else {
        ramp_target = 0;
    }

    Obj_RampSpeedWordB8TowardTarget(self_, ramp_target);

    if ((g_controlInputBits & 0x200) == 0) {
        if (g_controlInputBits & 0x10) {
            Obj_AdjustFieldBcByCodeAfter0x3cTicks_415a80((int32_t)(uintptr_t)self_, 1);
        } else if (g_controlInputBits & 0x20) {
            Obj_AdjustFieldBcByCodeAfter0x3cTicks_415a80((int32_t)(uintptr_t)self_, 2);
        }
    }

    if (g_controlInputBits & 1) {
        if (((struct Weapon *)(self_->weapon))->Value_IsNotOneOf_1_3_7_8_10() != 0) {
            g_697540 = 1;
        } else {
            ((struct Vehicle *)(self_))->Obj_FireWeapon_416c60();
        }
    } else if (g_697540 != 0) {
        g_697540 = 0;
        ((struct Vehicle *)(self_))->Obj_FireWeapon_416c60();
    }

    if ((g_controlInputBits & 0x40) || g_mouse_dx > 0 || g_mouse_dy > 0) {
        return Obj416430_TurnTurretByMouseOrCommand_415840(self_, 5, self_->angle);
    }

    if ((g_controlInputBits & 0x80) || g_mouse_dx < 0 || g_mouse_dy < 0) {
        return Obj416430_TurnTurretByMouseOrCommand_415840(self_, 6, self_->angle);
    }

    g_4f73d4 = 0;
    return 0;
}

/* 0x4183e0 */
uint32_t AM_FASTCALL fn_4183e0(struct ObjE4 *obj, int32_t frame)
{
    AM_TRACE(0x4183e0);
    uint32_t val = *(uint32_t *)&obj->dir_slot;
    return Obj_SetReturnSeqQuotient_414660((struct ObjE4 *)(int32_t)val, frame);
}

/* 0x4183f0 */
int32_t Obj4490d0::Rec_GetCurPercentOfMax_4183f0(void)
{
    struct Obj4490d0 * self = this;
    AM_TRACE(0x4183f0);
    int32_t reduction = 0;
    int16_t current = (int16_t)self->field_0x01e;

    if (current != 0) {
        int16_t maximum = (int16_t)self->field_0x01c;
        reduction = ((int32_t)current - (int32_t)maximum) * 100 / current;
    }

    return 100 - reduction;
}
