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

#include "hybrid/082_slot.h"

/* 0x43e5f0 */
uint32_t AM_FASTCALL Point16_AddScaledUnitVector64(int32_t arg_1, int32_t arg_2, uint32_t arg_3)
{
    double dist;
    volatile uint16_t dx;
    volatile uint16_t dy;
    uint16_t x;
    uint16_t y;

    AM_TRACE(0x43e5f0);

    dist = (double)arg_2;
    dx = (uint16_t)(int64_t)(g_4ea778_dir_dx[arg_1] * dist);
    dy = (uint16_t)(int64_t)(g_4e9f78_dir_dy[arg_1] * dist);
    x = (uint16_t)((arg_3 & 0xffffU) + dx);
    y = (uint16_t)((arg_3 >> 16) + dy);

    return ((uint32_t)y << 16) | (uint32_t)x;
}

/* 0x43e630 */
uint32_t Globals6969e0_Init(void)
{
    AM_TRACE(0x43e630);
    g_6969f0 = 2;
    g_6969e0 = 0;
    g_6969f4 = 0;
    return 0;
}

/* 0x43e650 */
uint32_t Global6969e0_Zero_43e650(void)
{
    AM_TRACE(0x43e650);
    g_6969e0 = 0;
    return 0;
}

/* 0x43e660 */
uint32_t ObjUntyped::Globals6969e0_SetIfArgBelow2_43e660(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x43e660);

    if (arg_1 < 2) {
        g_6969f0 = (uint32_t)arg_1;
        g_triangleWavePercent = 0;
        g_6969e0 = g_game->time_ms_a - 0x1f4U;
    }

    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    int32_t mode = *(int32_t *)obj->current_weapon;
    uint32_t result = (uint32_t)mode - 2U;

    if (result != 0) {
        g_6969f4 = 0;
        result -= 3U;
        if (result != 0)
            return result;
    }

    g_6969f4 = (uint32_t)mode;
    return result;
}

/* 0x43e6c0 */
uint32_t Globals6969e0_Clear(void)
{
    AM_TRACE(0x43e6c0);
    g_6969e0 = 0;
    g_6969f4 = 0;
    g_triangleWavePercent = 0;
    g_6969e4 = 0;
    return 0;
}

/* 0x43e6e0 */
uint32_t Anim_TriangleWavePercent(void)
{
    uint32_t start;
    uint32_t phase;
    int32_t val;

    AM_TRACE(0x43e6e0);
    start = g_6969e0;
    if (start == 0)
        return g_triangleWavePercent;

    phase = ((uint32_t)g_game->time_ms_a - start) % 2000u;
    if ((int32_t)phase < 1000)
        val = ((int32_t)phase * 100) / 1000;
    else
        val = ((2000 - (int32_t)phase) * 100) / 1000;

    g_triangleWavePercent = (uint32_t)val;
    return (uint32_t)val;
}

/* 0x43e760 */
uint32_t Anim_StopTriangleWave_43e760(void)
{
    AM_TRACE(0x43e760);
    Anim_TriangleWavePercent();
    g_6969e4 = 0x7d0;
    g_6969e0 = 0x0;
    return 0;
}

/* 0x43e780 */
uint32_t Anim_TriangleWavePercentGuarded_43e780(void)
{
    AM_TRACE(0x43e780);
    if (g_6969e0 != 0) {
        return Anim_TriangleWavePercent();
    }
    return 0;
}

/* 0x43e790 */
uint32_t ObjUntyped::Obj_GetSlotIndexByKindAndType_43e790(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x43e790);
    if (arg_1 == NULL) {
        return 0;
    }
    uint32_t val = *(uint32_t *)arg_1;
    uint32_t type = (val >> 0x16) & 0xf;
    if (type != 2 && type != 3) {
        return 0;
    }
    uint32_t subtype = (val >> 0x10) & 0x3f;
    if (type == 3) {
        switch (subtype) {
        case 2:
            return 6;
        case 3:
            return 8;
        case 4:
            return 7;
        case 5:
            return 9;
        default:
            return 0;
        }
    }
    switch (subtype) {
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 6:
        return 5;
    default:
        return 1;
    }
}

/* 0x43e840 */
int32_t ObjUntyped::ArmyItems_Collect_43e840(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x43e840);
    int32_t loc_408;
    int32_t loc_400[256];

    loc_408 = 0;
    int32_t ebp;
    ebp = 0;

    do {
        int32_t eax;
        eax = Army_CollectItemIds_41b700(0, loc_408, loc_400);
        if (eax <= 0) {
            goto	skip_first_loop;
        }
        int32_t ebx;
        ebx = eax;
        int32_t esi;
        esi = arg_1 + ebp * 4;
        int32_t * edi;
        edi = (int32_t *)loc_400;

        do {
            struct Obj4490d0 * eax2;
            eax2 = (struct Obj4490d0 *)((struct ObjUntyped *)((uint32_t)*edi))->Army_GetRecordById();
            if (eax2 != 0 && eax2->action != 0) {
                *(int32_t *)esi = (int32_t)eax2;
                ebp++;
                esi += 4;
            }
            edi++;
            ebx--;
        } while (ebx != 0);

    skip_first_loop:
        loc_408++;
    } while (loc_408 < 8);

    loc_408 = 1;
    int32_t ebp2;
    ebp2 = ebp;

    do {
        int32_t eax;
        eax = Army_CollectItemsMatchingIdField(0, loc_408, loc_400);
        if (eax <= 0) {
            goto	skip_second_loop;
        }
        int32_t ebx;
        ebx = eax;
        int32_t esi;
        esi = arg_1 + ebp2 * 4;
        int32_t * edi;
        edi = (int32_t *)loc_400;

        ebp2 += eax;

        do {
            struct Obj4490d0 * eax2;
            eax2 = (struct Obj4490d0 *)((struct ObjUntyped *)((uint32_t)*edi))->Army_GetItemById();
            *(int32_t *)esi = (int32_t)eax2;
            esi += 4;
            edi++;
            ebx--;
        } while (ebx != 0);

    skip_second_loop:
        loc_408++;
    } while (loc_408 <= 4);

    return ebp2;
}

/* 0x43e900 */
uint32_t AM_FASTCALL DeployUnit_MapCheck_43e900(struct ObjHead *arg_1, void *arg_2)
{
    int32_t x;
    int32_t y;
    int32_t cell;
    uint32_t object_id;
    uint32_t kind;

    AM_TRACE(0x43e900);

    struct SoundPlayRecord *point = (struct SoundPlayRecord *)arg_2;

    x = (int32_t)point->field_0x000[0] >> 4;
    y = (int32_t)point->field_0x000[1] >> 4;

    if (x < 0x12)
        return 0;
    if (x >= (int32_t)((uint16_t)g_4e368c - 0x12))
        return 0;
    if (y < 0x12)
        return 0;
    if (y >= (int32_t)((uint16_t)g_4e2ef0 - 0x12))
        return 0;

    object_id = arg_1->field_0x000;
    kind = (object_id >> 0x16) & 0xf;

    if (kind == 2) {
        cell = y * (int32_t)(uint16_t)g_4e368c + x;
        if (((struct ObjUntyped *)(cell))->Map_IsCellAtLeast0fOrVehicleBlocked() != 0)
            return 0;

        {
            uint32_t row_offset = (uint32_t)y << (g_4e2fa4 & 0x1f);
            uint8_t map_value = *((uint8_t *)g_4e355c_cells + row_offset +
                                  (uint32_t)x);
            int32_t terrain = (int32_t)(map_value & 7) - 1;
            uint32_t current = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_GetArray218Entry_426f60(0);

            if ((uint32_t)terrain != current && terrain != g_4e2e10)
                return 0;
        }
        return 1;
    }

    if (kind != 3)
        return 1;

    {
        int32_t index = (int32_t)((object_id >> 0x10) & 0x3f) - 1;

        if (ItemFootprint_AllCellsPassMapCheck(arg_2, 0x21, index) == 0)
            return 0;

        return Table4eb2a8_HasArmyEntry_4175f0(arg_2, 0x21, index) > 0 ? 0 : 1;
    }
}

/* 0x43ea30 */
uint32_t AM_FASTCALL DeployUnitAndSend_43ea30(void *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x43ea30);
    void *esi = arg_1;
    uint32_t edi = arg_2;
    uint32_t eax = DeployUnit_MapCheck_43e900((struct ObjHead *)(esi), (void *)edi);
    if (eax == 0) {
        return 0xffffffff;
    }
    eax = *(uint32_t *)esi;
    eax = eax >> 0x16;
    eax = eax & 0xf;
    eax = eax - 1;
    eax = eax - 1;
    if (eax == 0) {
        DeployUnitAndSendMsg_41b050((struct ArmyItem *)(esi), (unsigned int *)((void *)edi), 0, 2);
        return 1;
    }
    eax = eax - 1;
    if (eax == 0) {
        DeployUnit_AndSendNetMsg(edi, (unsigned int)(esi), 0x21);
        return 1;
    }
    return 0xffffffff;
}

/* 0x43ea90 */
uint32_t Set_g_696eb4_43ea90(void)
{
    AM_TRACE(0x43ea90);
    g_696eb4 = 0x1;
    return 0;
}

/* 0x43eaa0 */
void LoadObjects_Cursors(void)
{
    AM_TRACE(0x43eaa0);
    int i, j;

    if (g_696ed0 != 0)
        return;

    memset(g_696a08_slots, 0, 0x26 * sizeof(uint32_t));

    if (g_4bcd04 != 0) {
        for (i = 0; i < 11; i++) {
            char digits[4];

        lib_crt_strncpy(digits, (char *)&g_4b8bc0_names[i][5], 3);
            digits[3] = '\0';
            g_696a08_slots[i] = (unsigned int)(Objects_AcquireByKey(200, lib_atoi((uint32_t)digits), 1));
        }
        if (g_game->net_role != 0) {
            {
                uint32_t *base = &g_696a34_slots[0][0];
                uint32_t *end = &g_696a34_slots[1][0];
                int row = 1;

                for (; base < end; base++, row++) {
                    uint32_t *slot = base;

                    for (j = 1; j <= 3; j++) {
                        int16_t colour = (int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0();

                        *slot = (unsigned int)(Objects_AcquireByKey(colour + 201, row, j));
                        slot += 9;
                    }
                }
            }
        }
    } else {
        const char *colours[4];

        colours[0] = s_4bcc10;
        colours[1] = (const char *)a_4bcc0c;
        colours[2] = s_4bcc04;
        colours[3] = s_4bcbfc;

        ((struct ObjUntyped *)((int32_t)s_4bcc18))->DriveManager_ChdirDotThenPath();
        for (i = 0; i < 10; i++) {
            struct Image *image = (struct Image *)lib_malloc(sizeof(struct Image));

            g_696a08_slots[i] = (uint32_t)image;
      Image_Load(image, g_4b8bc0_names[i], 0);
        }
        if (g_game->net_role != 0) {
            char path[80];

            lib_sprintf(path, s_4bcbf4, s_4bcc18, colours[(int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0()]);
            ((struct ObjUntyped *)((int32_t)path))->DriveManager_ChdirDotThenPath();
      {
        uint32_t *slot = &g_696a34_slots[0][0];

        for (i = 0; i < 27; i++, slot++) {
          struct Image *image = (struct Image *)lib_malloc(sizeof(struct Image));

          *slot = (uint32_t)image;
          Image_Load(image, g_4b8bec_names[i], 0);
        }
            }
        }
    }

    g_selectedSlotImage = g_696a08_slots[0];
    g_696ed0 = 1;
}

/* 0x43ec40 */
uint32_t ObjSlots_FreeAll_43ec40(void)
{
    uint32_t *slot;

    AM_TRACE(0x43ec40);
    if (g_696ed0 != 0) {
        slot = g_696a08_slots;
        do {
            if (*slot != 0) {
                struct Image *object =
                    (struct Image *)(uintptr_t)*slot;
                if (g_4bcd04 == 0) {
                    if (object->source_surface != NULL)
                        ((struct Image *)(object))->Image_Release();
                    lib_free(object);
                } else {
                    ((struct Image *)((int32_t)(uintptr_t)object))->ObjSlots_DecrementRef();
                }
                *slot = 0;
            }
            ++slot;
        } while (slot < (uint32_t *)a_696aa0);
        g_696ed0 = 0;
    }
    return 0;
}

/* 0x43eca0 */
uint32_t fn_43eca0(void)
{
    AM_TRACE(0x43eca0);
    g_4b8aa0 = 1;
    return 0;
}

/* 0x43ecb0 */
uint32_t fn_43ecb0(void)
{
    AM_TRACE(0x43ecb0);
    g_4b8aa0 = 0;
    return 0;
}

/* 0x43ecc0 */
uint32_t AM_FASTCALL Image_ClipCenteredAtPointAndRemap(const uint16_t *image, uint32_t remap, int32_t x, int32_t y)
{
    AM_TRACE(0x43ecc0);
    uint32_t result = 0;
    RECT viewport = { 0, 0, 0x27f, 0x1df };
    RECT bounds;
    RECT clipped;

    if (image != NULL) {
        int32_t width = (int32_t)image[0];
        int32_t height = (int32_t)image[1];

        bounds.left = x - (width >> 1);
        bounds.top = y - (height >> 1);
        bounds.right = bounds.left + width;
        bounds.bottom = bounds.top + height;

        result = Rect_Intersect(&viewport, &bounds, &clipped);
        if (result != 0) {
            uint32_t draw_x = (uint32_t)clipped.left;
            uint32_t draw_y = (uint32_t)clipped.top;
            int32_t width_visible = clipped.right - clipped.left;
            int32_t height_visible = clipped.bottom - clipped.top;

            clipped.right = clipped.left - bounds.left + width_visible;
            clipped.left -= bounds.left;
            clipped.bottom = clipped.top - bounds.top + height_visible;
            clipped.top -= bounds.top;

            result = DDraw_RemapBackBufferRect_4066c0(draw_x, draw_y, (const uint8_t *)image,
                               (struct ObjE4 *)&clipped, remap);
        }
    }

    return result;
}

/* 0x43ed90 */
uint32_t Cursor_SelectSlotAndDrawImage_43ed90(void)
{
    AM_TRACE(0x43ed90);

    if (g_696ed0 == 0) {
        goto	end;
    }

    if (g_4b8aa0 == 0) {
        goto	end;
    }

    if (g_4b8a88 == 2) {
        uint16_t stack_buf[2];
        stack_buf[1] = (uint16_t)g_4fe3ec_y;
        stack_buf[0] = (uint16_t)g_4fe3e8_x;
        ((struct Point16 *)(stack_buf))->Vec2s16_AddOffsetFrom4e2de8();

        int32_t sel;
        sel = 0;
        int do_sel;
        do_sel = 0;
        int32_t cur;
        cur = (int32_t)g_696ec8;
        if ((int32_t)g_4fe3ec_y > 0x17c) {
            if (cur < 0xb || cur > 0x13) {
                sel = (int32_t)g_selectedSlotIndex + 0xb;
                do_sel = 1;
            }
        } else {
            uint32_t ret;
            ret = DeployUnit_MapCheck_43e900((struct ObjHead *)(uintptr_t)g_6968b8, stack_buf);
            if (ret != 0) {
                if (cur < 0x1d || cur > 0x25) {
                    sel = (int32_t)g_selectedSlotIndex + 0x1d;
                    do_sel = 1;
                }
            } else {
                if (cur < 0x14 || cur > 0x1c) {
                    sel = (int32_t)g_selectedSlotIndex + 0x14;
                    do_sel = 1;
                }
            }
        }
        if (do_sel) {
            ObjSlots_SelectSlot_43f610(sel, g_selectedSlotIndex);
        }
    }

    if (g_4b8a88 == 0) {
        goto	call_4490d0;
    }

    if ((int32_t)g_697530 > 0) {
        goto	call_4490d0;
    }

    if (g_selectedSlotImage != 0) {
        Obj413050_Draw((struct Image *)g_selectedSlotImage,
                  (int32_t)g_4fe3e8_x, (int32_t)g_4fe3ec_y);
    }
    goto	end;

call_4490d0:
    struct Obj4490d0 * obj;
    obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();

    if ((int16_t)obj->field_0x01c <= 0) {
        goto	end;
    }

    struct Vehicle * inner;
    inner = obj->vehicle;
    if (inner != NULL) {
        void * v_20;
        v_20 = inner->weapon;
        if (v_20 == NULL) {
            goto	end;
        }
        if (*(uint32_t *)v_20 == 0) {
            goto	end;
        }
        Obj413050_Draw((struct Image *)((void **)a_696a28)[g_cursorColor],
                  (int32_t)(int16_t)g_6968d4, (int32_t)(int16_t)g_6968d6);
        goto	end;
    }

    void * v_obj_020;
    v_obj_020 = obj->current_weapon;
    if (v_obj_020 == NULL) {
        goto	end;
    }
    if (*(uint32_t *)v_obj_020 == 0) {
        goto	end;
    }
    Obj413050_Draw((struct Image *)((void **)a_696a28)[g_cursorColor],
              (int32_t)(int16_t)g_6968d4, (int32_t)(int16_t)g_6968d6);
    goto	end;

end:
    return 0;
}

/* 0x43eef0 */
int32_t ObjUntyped::Obj_Table50504cToTable50504eTriangleWaveMix_43eef0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x43eef0);
    struct NetConnection *self = (struct NetConnection *)arg_1;
    int32_t result = 0x5f;
    int32_t kind;
    int32_t index;
    int32_t span;

    if (self->field_0x2d0 != 0) {
        return result;
    }
    if (g_6969e0 == 0) {
        if ((int32_t)g_6969e4 > 0) {
            g_6969e4 = (uint32_t)((int32_t)g_6969e4 - (int32_t)g_game->frame_delta_ms);
        } else {
            g_6969e4 = 0;
            g_triangleWavePercent = (int32_t)g_triangleWavePercent > 2 ? g_triangleWavePercent - 2 : 0;
        }
    }

    kind = *(int32_t *)(uintptr_t)self->field_0x020;
    if (kind == 2 || kind == 5) {
        index = kind;
        result = ((struct ObjUntyped *)(index))->Table50504c_GetShort_445c50();
        span = ((struct ObjUntyped *)(*(int32_t *)(uintptr_t)self->field_0x020))->Table50504e_GetShortByIndex_445c60() - result;
        result += span * (int32_t)Anim_TriangleWavePercent() / 100;
        return result;
    }
    if ((int32_t)g_6969f4 <= 0) {
        return result;
    }
    index = (int32_t)g_6969f4;
    result = ((struct ObjUntyped *)(index))->Table50504c_GetShort_445c50();
    span = ((struct ObjUntyped *)((int32_t)g_6969f4))->Table50504e_GetShortByIndex_445c60() - result;
    result += span * (int32_t)Anim_TriangleWavePercent() / 100;
    if ((int32_t)g_triangleWavePercent > 2) {
        return result;
    }
    g_6969f4 = 0;
    return result;
}

/* 0x43eff0 */
uint32_t Point6968d4_StoreClippedProjectedPoint(void)
{
    AM_TRACE(0x43eff0);
    struct Obj4490d0 *obj;
    struct Vehicle *inner;
    int16_t pos[2];
    int32_t angle;
    int32_t x0, y0;
    double scale, t;
    int16_t x, y;

    if (g_armies[0].active == 0)
        return 0;
    if (g_4b8a88 != 0 && (int32_t)g_697530 <= 0)
        return 0;
    obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (obj == NULL)
        return 0;

    inner = obj->vehicle;
    if (inner != NULL) {
        Obj_GetPointFromTableEntryPlusPos((struct Vehicle *)((int32_t)(uintptr_t)inner), pos);
        angle = inner->turret_facing_angle;
    } else {
        pos[0] = obj->xy[0];
        pos[1] = obj->xy[1];
        pos[0] += (int16_t)g_4b8c58;
        switch (((struct ObjHead *)((struct ObjHead *)obj))->ObjHead_449e90()) {
        case 4: pos[1] -= (int16_t)g_4b8c60; break;
        case 6: pos[1] -= (int16_t)g_4b8c64; break;
        case 8: pos[1] -= (int16_t)g_4b8c68; break;
        default: break;
        }
        angle = obj->aim_angle;
    }
    ((struct ObjUntyped *)(pos))->Point_SubtractGlobalOrigin4e2de8();

    scale = (double)(int32_t)g_6969f8;
    x0 = pos[0];
    y0 = pos[1];
    x = (int16_t)(int64_t)(g_4ea778_dir_dx[angle] * scale + x0);
    y = (int16_t)(int64_t)(g_4e9f78_dir_dy[angle] * scale + y0);

    if (x > 0x280) {
        t = (double)(0x280 - x0) / (double)(x - x0);
        x = 0x280;
        y = (int16_t)(int64_t)((double)(y - y0) * t + y0);
    } else if (x < 0) {
        t = (double)x0 / (double)(x0 - x);
        x = 0;
        y = (int16_t)(int64_t)(y0 - (double)(y0 - y) * t);
    }

    if (y > 0x177) {
        t = (double)(0x177 - y0) / (double)(y - y0);
        y = 0x177;
        x = (int16_t)(int64_t)((double)(x - x0) * t + x0);
    } else if (y < 0) {
        t = (double)y0 / (double)(y0 - y);
        y = 0;
        x = (int16_t)(int64_t)(x0 - (double)(x0 - x) * t);
    }

    g_6968d4 = (uint16_t)x;
    g_6968d6 = (uint16_t)y;
    return 0;
}

/* 0x43f210 */
uint32_t AM_FASTCALL MousePoint_AddDeltaClamped(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x43f210);
    uint32_t v1 = g_mouseX;
    int16_t cx = (int16_t)(arg_1 & 0xffff);
    int16_t dx = (int16_t)(arg_2 & 0xffff);
    v1 += cx;
    g_mouseX = v1;
    uint32_t v2 = g_mouseY;
    v2 += dx;
    g_mouseY = v2;
    if ((int32_t)v1 > 0x274) {
        g_mouseX = 0x274;
    }
    if ((int32_t)v1 < 8) {
        g_mouseX = 8;
    }
    if ((int32_t)v2 > 0x160) {
        g_mouseY = v2 - dx;
    }
    if ((int32_t)v2 < 8) {
        g_mouseY = 8;
    }
    return 0;
}

/* 0x43f270 */
void AM_FASTCALL MousePoint_ClampDelta_43f270(int16_t arg_1, int16_t arg_2)
{
    int16_t rem_x = arg_1;
    int16_t rem_y = arg_2;
    int16_t got_x;
    int16_t got_y;
    int32_t cur_x;
    int32_t cur_y;

    AM_TRACE(0x43f270);
    cur_x = g_4fe3e8_x;
    if (rem_x > 0 && cur_x < 0x134) {
        int16_t diff = (int16_t)(0x134 - cur_x);
        if (rem_x <= diff) {
            cur_x += (int32_t)rem_x;
            rem_x = 0;
        } else {
            cur_x += (int32_t)diff;
            rem_x = (int16_t)(rem_x - diff);
        }
        g_4fe3e8_x = cur_x;
    }
    if (rem_x < 0 && cur_x > 0x134) {
        int16_t diff = (int16_t)(0x134 - cur_x);
        if (rem_x >= diff) {
            cur_x += (int32_t)rem_x;
            rem_x = 0;
        } else {
            cur_x += (int32_t)diff;
            rem_x = (int16_t)(rem_x - diff);
        }
        g_4fe3e8_x = cur_x;
    }

    cur_y = g_4fe3ec_y;
    if (rem_y > 0 && cur_y < 0xb0) {
        int16_t diff = (int16_t)(0xb0 - cur_y);
        if (rem_y <= diff) {
            cur_y += (int32_t)rem_y;
            rem_y = 0;
        } else {
            cur_y += (int32_t)diff;
            rem_y = (int16_t)(rem_y - diff);
        }
        g_4fe3ec_y = cur_y;
    }
    if (rem_y < 0 && cur_y > 0xb0) {
        int16_t diff = (int16_t)(0xb0 - cur_y);
        if (rem_y >= diff) {
            cur_y += (int32_t)rem_y;
            rem_y = 0;
        } else {
            cur_y += (int32_t)diff;
            rem_y = (int16_t)(rem_y - diff);
        }
        g_4fe3ec_y = cur_y;
    }

    got_x = rem_x;
    got_y = rem_y;
    MousePoint_Delta_40e1e0((uint32_t)(uint16_t)rem_x, (uint32_t)(uint16_t)rem_y, &got_x, &got_y);
    if (rem_x != got_x || rem_y != got_y) {
        MousePoint_AddDeltaClamped((uint32_t)(uint16_t)(rem_x - got_x), (uint32_t)(uint16_t)(rem_y - got_y));
    }
}

/* 0x43f3e0 */
uint32_t ObjUntyped::Viewport_SetCenterFromObj_UpdateRect2E0_43f3e0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x43f3e0);
    struct NetConnection *obj = (struct NetConnection *)arg_1;
    uint32_t ecx = obj->field_0x268;
    struct Obj4490d0 *subobj = (struct Obj4490d0 *)ecx;
    ecx = subobj->field_0x01c;
    Viewport_SetCenterFromObj_40e520((void *)(ecx), 1, 0, 0);
    return ((struct Obj4490d0 *)(arg_1))->Obj_UpdateRect2E0FromViewport_4498f0();
}

/* 0x43f410 */
int32_t AM_FASTCALL Math_CircularAbsDiff256(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x43f410);
    int32_t diff = arg_2 - arg_1;
    int32_t sign = diff >> 31;
    int32_t abs_diff = (diff ^ sign) - sign;
    if (abs_diff <= 0x7f) {
        return abs_diff;
    }
    int32_t result = 0x100 - abs_diff;
    return result;
}

/* 0x43f430 */
void PlayState_Scroll_43f430(void)
{
    AM_TRACE(0x43f430);
    int32_t scroll_x = 0;
    int32_t scroll_y = 0;

    switch ((int8_t)g_4b8a88 + 1) {
    case 1: {
        struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
        int32_t r = ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Obj_Table50504cToTable50504eTriangleWaveMix_43eef0();
        int32_t flag = 0;
        int32_t value = 0;
        struct ObjE4 *sprite;

        g_6969f8 = (uint32_t)r;
        if (obj->vehicle != NULL) {
            struct Vehicle *unit = obj->vehicle;
            double scale;

            sprite = unit->sprite;
            if (unit->use_second_sprite != 0) {
                sprite = sprite + 1;
                scale = (double)(64 - Math_CircularAbsDiff256(unit->turret_facing_angle, unit->angle)) *
                        AM_AT(double, (uintptr_t)&g_4a0d18);
            } else {
                scale = AM_AT(double, (uintptr_t)&g_4a0d20);
            }
            value = (int32_t)(int64_t)((double)unit->current_speed * scale);
        } else {
            if (obj->field_0x268 == NULL)
                return;
            sprite = obj->field_0x268->sprite;
            if (obj->flags_unsighted_0x4 & 8)
                flag = 1;
            if (obj->current_weapon->kind == 5 || g_6969f4 == 5)
                value = r;
        }

        if (g_696eb4 != 0) {
            Viewport_SetCenterFromObj_40e520(sprite, 1, flag, value);
            g_696eb4 = 0;
        } else {
            ObjE4_40e4e0(sprite, 1, flag, value);
        }
        Point6968d4_StoreClippedProjectedPoint();
        ((struct Obj4490d0 *)((int32_t)(uintptr_t)obj))->Obj_UpdateRect2E0FromViewport_4498f0();
        return;
    }
    case 2:
    case 3:
        if (g_696ebc != 0) {
            uint32_t delta = g_game->frame_delta_ms;
            if (delta < g_696ebc)
                g_696ebc -= delta;
            else
                Globals696eb4_ResetIfSubState1();
        }
        if (g_696eb4 != 0) {
            struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
            Viewport_SetCenterClamped(obj->xy[0], (int16_t)obj->point_y);
            g_696eb4 = 0;
            return;
        }
        if ((g_controlInputBits & 0x02) != 0 || g_4fe454 != 0)
            scroll_y = -12;
        if ((g_controlInputBits & 0x04) != 0 || g_4fe458 != 0)
            scroll_y = 12;
        if ((g_controlInputBits & 0x20) != 0 || g_4fe450 != 0)
            scroll_x = 12;
        if ((g_controlInputBits & 0x10) != 0 || g_4fe44c != 0)
            scroll_x = -12;
        MousePoint_ClampDelta_43f270((int16_t)scroll_x, (int16_t)scroll_y);
        return;
    default:
        return;
    }
}

/* 0x43f610 */
uint32_t AM_FASTCALL ObjSlots_SelectSlot_43f610(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x43f610);
    g_696ec8 = arg_1;
    g_selectedSlotImage = ((uint32_t *)a_696a08)[arg_1];
    return g_selectedSlotImage;
}

/* 0x43f630 */
uint32_t Globals696eb4_ResetIfSubState1(void)
{
    AM_TRACE(0x43f630);
    int sub_state = ((struct Game *)(g_game))->GameState_GetSubState();
    if (sub_state == 1) {
        g_4b8a88 = 0;
        ObjSlots_SelectSlot_43f610(0, 0);
        g_696ebc = 0;
        g_696eb4 = 1;
        g_696ecc = 0;
    }
    return 0;
}

/* 0x43f670 */
uint32_t ObjSlots_MoveG6968b8ToFirstFreeSlotAndSelectSlot0_43f670(void)
{
    AM_TRACE(0x43f670);
    if (g_4b8a88 != 2) {
        return 0;
    }
    {
        int32_t idx = 0;
        uint32_t *p = (uint32_t *)a_696aa8;
        while (1) {
            if (*p == 0) {
                g_6968b8 = 0;
                p[idx] = g_6968b8;
                break;
            }
            p++;
            idx++;
            if ((int32_t)p >= (int32_t)a_696ad0) {
                break;
            }
        }
    }
    g_4b8a88 = 1;
    ObjSlots_SelectSlot_43f610(0, 0);
    return 0;
}

/* 0x43f6c0 */
uint32_t ObjUntyped::Control_Scroll_Toggle_43f6c0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x43f6c0);
    uint8_t al = g_4b8a88;
    int32_t esi = arg_1;

    if (al != 0) {
        if (al == 2) {
            ObjSlots_MoveG6968b8ToFirstFreeSlotAndSelectSlot0_43f670();
            return 0;
        }
        Globals696eb4_ResetIfSubState1();
        return 0;
    }

    ObjSlots_SelectSlot_43f610(1, 0);
    g_4b8a88 = 1;

    if (esi != 0 && g_69195c != 0) {
        MousePoint_CopyTo_g_4e3050_40e090();
        int16_t *obj = (int16_t *)(uintptr_t)g_69195c;
        Viewport_SetCenterClamped((int32_t)obj[2], (int32_t)obj[3]);
    }

    g_696ecc = 1;
    g_mouseX = 0x134;
    g_mouseY = 0xb0;

    return 0;
}

/* 0x43f740 */
uint32_t ObjSlots_SelectSlotByG6968b8KindAndTypeAndSetState2_43f740(void)
{
    AM_TRACE(0x43f740);
    uint64_t wide = (((struct ObjUntyped *)((void *)g_6968b8))->*am_pmf_at(am_fnaddr_of(&ObjUntyped::Obj_GetSlotIndexByKindAndType_43e790).v, (uint64_t (ObjUntyped::**)(void))0))();
    uint32_t slot = (uint32_t)wide;
    uint32_t arg_2 = (uint32_t)(wide >> 32);
    g_selectedSlotIndex = slot - 1;
    uint32_t result = ObjSlots_SelectSlot_43f610((int32_t)(g_selectedSlotIndex + 0xb), arg_2);
    g_4b8a88 = 2;
    return result;
}

/* 0x43f770 */
int32_t Obj4b4188_CountMatchingSlots1to3(void)
{
    AM_TRACE(0x43f770);
    int32_t esi = 1;
    int32_t edi = 1;

    do {
        int32_t eax = ((struct NetConnection *)(g_obj_4b4188))->NetConnection_GetSlotStatus_427410(esi);
        if (eax == 1) {
            edi++;
        }
        esi++;
    } while (esi < 4);

    if (g_game->net_role == 1 && edi < 2) {
        edi = 2;
    }

    return edi;
}

/* 0x43f7b0 */
uint32_t Obj696eac_SubmitTextEntry(void)
{
    AM_TRACE(0x43f7b0);
    struct Dashboard *obj = g_dashboard;
    if (obj->entry_text_length != 0) {
        obj->entry_text_length--;
        obj->entry_text[obj->entry_text_length] = 0;
        if (obj->entry_text[0] != 0) {
            char buf[32];
            int16_t k = (int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0();
            buf[0] = ((const char *)a_4b8c70)[k * 4];
            const char *text = (const char *)&obj->entry_text[0];
            uint32_t n = 0;
            do {
                buf[1 + n] = text[n];
            } while (text[n++] != 0);
            for (int32_t slot = 1; slot < 4; slot++)
                if ((1u << slot) & g_696ed4)
                    Net_SendStringPacketToTarget(buf, slot);
            Obj696eac_AddWrappedText0_441a50(buf);
            uint32_t len = obj->entry_text_length;
            for (uint32_t m = 0; m < len; m++)
                ((uint8_t *)&obj->entry_text[0])[m] = 0;
        }
    }
    obj->entry_text_length = 0;
    return (uint32_t)g_dashboard;
}

/* 0x43f8a0 */
uint32_t Obj696eac_ClearField180CallCMainFrame4089c0With0_43f8a0(void)
{
    AM_TRACE(0x43f8a0);
    if (g_dashboard->text_entry_active != 0) {
        g_dashboard->text_entry_active = 0;
        ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4089c0(0);
        g_4fe46c = g_696edc;
        g_696edc = 0;
        return 1;
    }
    return 0;
}

/* 0x43f8f0 */
uint32_t AM_STDCALL Obj696eac_BeginTextEntry(uint32_t arg_1)
{
    AM_TRACE(0x43f8f0);
    (void)arg_1;

    if (g_dashboard->text_entry_active == 0) {
        g_dashboard->text_entry_active = 1;
        ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4089c0((uint32_t)(uintptr_t)am_fnaddr_of(&ObjUntyped::Obj696eac_ProcessTextEntryChar_43f970));
        g_dashboard->entry_text_length = 0;
        g_dashboard->entry_text[g_dashboard->entry_text_length] = 0x5f;
        g_dashboard->entry_text_length = g_dashboard->entry_text_length + 1;
        g_696edc = (uint32_t)(uintptr_t)g_key_bindings;
        g_key_bindings = (struct KeyBinding **)a_6a54b8;
    }
    return (uint32_t)(uintptr_t)g_dashboard;
}

/* 0x43f970 */
uint32_t ObjUntyped::Obj696eac_ProcessTextEntryChar_43f970(void)
{
    char ch = (char)this;
    AM_TRACE(0x43f970);

    if (ch == 8) {
        g_dashboard->text_entry_edited = 1;
        int32_t count = g_dashboard->entry_text_length - 1;
        if (count > 0) {
            g_dashboard->entry_text_length = count;
            g_dashboard->entry_text[g_dashboard->entry_text_length] = 0;
            g_dashboard->entry_text[g_dashboard->entry_text_length - 1] = '_';
        }
        return 1;
    }
    if (ch == 13) {
        g_dashboard->text_entry_edited = 1;
        Obj696eac_SubmitTextEntry();
        Obj696eac_ToggleScrollAfterClear_440fc0();
        return 1;
    }
    if (ch == 27) {
        g_dashboard->text_entry_edited = 1;
        memset(g_dashboard->entry_text, 0, g_dashboard->entry_text_length);
        g_dashboard->entry_text_length = 0;
        Obj696eac_ToggleScrollAfterClear_440fc0();
        return 1;
    }
    if ((signed char)ch < 32) {
        return 0;
    }

    g_dashboard->text_entry_edited = 1;
    g_dashboard->entry_text[g_dashboard->entry_text_length - 1] = ch;
    if (Obj696eac_TextEntryExceedsLengthOrWidth_43fae0() != 0) {
        Obj696eac_SubmitTextEntry();
        g_dashboard->entry_text[g_dashboard->entry_text_length] = ch;
        g_dashboard->entry_text_length++;
    }
    g_dashboard->entry_text[g_dashboard->entry_text_length] = '_';
    g_dashboard->entry_text_length++;
    return 1;
}

/* 0x43fae0 */
uint32_t Obj696eac_TextEntryExceedsLengthOrWidth_43fae0(void)
{
    AM_TRACE(0x43fae0);
    struct Dashboard *v0 = g_dashboard;
    if (v0->entry_text_length < 0x1a) {
        char *v1 = (char *)(&v0->entry_text);
        int32_t v2 = Font_MeasureString(v1, 0, 0);
        uint32_t v3 = g_textWrapWidth;
        return v3 < (uint32_t)v2;
    }
    return 1;
}

typedef uint32_t (AM_FASTCALL *RegionCallback)(uint32_t, uint32_t);
typedef uint32_t (AM_FASTCALL *RegionTextCallback)(int32_t, uint32_t, void *);

/* 0x43fb20 */
uint32_t AM_FASTCALL Widget_HandleHitPartByKind_43fb20(struct HitRegion *region, uint32_t value, int32_t index)
{
    struct DashboardEntry *entry;

    AM_TRACE(0x43fb20);
    if (region == NULL)
        return 0;
    entry = region->widget;
    if (entry == NULL)
        return 0;

    switch (entry->kind) {
    case 0: {
        struct Obj696eacInitData02 *data = (struct Obj696eacInitData02 *)(entry->widget_data);
        RegionCallback callback;
        data->field_0x000 = 3;
        callback = (RegionCallback)data->callback;
        return callback ? callback(value, 0) : 0;
    }
    case 1: {
        struct Obj696eacInitData1 *data = (struct Obj696eacInitData1 *)(entry->widget_data);
        RegionCallback callback = (RegionCallback)data->callback;
        data->field_0x000 = 3;
        return callback ? callback(value, data->callback_arg) : (uint32_t)(uintptr_t)data;
    }
    case 2: {
        struct Obj696eacInitData02 *data = (struct Obj696eacInitData02 *)(entry->widget_data);
        RegionCallback callback;
        uint32_t selected = data->hit_flag == 0;
        data->hit_flag = (uint8_t)selected;
        callback = (RegionCallback)data->callback;
        return callback ? callback(selected, value) : 0;
    }
    case 3: {
        struct Obj696eacInitData3 *data = (struct Obj696eacInitData3 *)(entry->widget_data);
        RegionCallback callback;
        uint32_t selected = region->part_index;
        if (selected >= data->array_count)
            return (uint32_t)(uintptr_t)data;

        if (selected != data->selected_byte) {
            data->selected_byte = (uint8_t)selected;
        } else if (data->selector_byte == 2) {
            data->selected_byte = 0xFF;
            selected = UINT32_MAX;
        } else if (data->selector_byte != 1) {
            return (uint32_t)(uintptr_t)data;
        }

        callback = (RegionCallback)data->callback;
        return callback ? callback(selected, value) : 0;
    }
    case 4: {
        struct Obj696eacTextData *data = (struct Obj696eacTextData *)(entry->widget_data);
        uint32_t result = (uint32_t)(uintptr_t)data;
        switch (region->part_index) {
        case 0: {
            RegionTextCallback callback;
            int32_t selected;
            uint8_t mode;
            int update_selection = 0;

            if (index >= data->field_0x003)
                return result;
            selected = (int32_t)((uint32_t)index + data->first_visible_line);
            if (selected >= data->pointer_count)
                return result;

            mode = data->selection_mode;
            if (mode != 3) {
                if (selected != data->selected) {
                    update_selection = 1;
                } else if (mode == 2) {
                    selected = -1;
                    update_selection = 1;
                } else if (mode != 1) {
                    return result;
                }
            }

            callback = (RegionTextCallback)data->callback;
            if (update_selection)
                data->selected = (uint8_t)selected;
            return callback ? callback(selected, value, data->table_base) : result;
        }
        case 1:
            if (data->scroll_up_notify_ptr != NULL)
                *data->scroll_up_notify_ptr = 3;
            if (data->first_visible_line != 0)
                --data->first_visible_line;
            return result;
        case 2:
            if (data->scroll_down_notify_ptr != NULL)
                *data->scroll_down_notify_ptr = 3;
            if (data->first_visible_line + data->field_0x003 < data->pointer_count)
                ++data->first_visible_line;
            return result;
        default:
            return result;
        }
    }
    default:
        return (uint32_t)(uintptr_t)entry;
    }
}

typedef void (AM_FASTCALL *TextDrawnCallback)(struct Obj696eacTextData *);

/* 0x43fd40 */
void DashboardEntry::FlaggedEntry_BlitText_43fd40(void)
{
    struct DashboardEntry * entry = this;
    AM_TRACE(0x43fd40);
    if (entry->widget_data == NULL)
        return;
    switch (entry->kind) {
    case 0: {
        struct Obj696eacKind0Data *data = (struct Obj696eacKind0Data *)(entry->widget_data);
        if (data->flash_frames_left != 0) {
            if (data->flash_image != NULL)
                Obj_Blit_412f70((struct Image *)(data->flash_image), data->x, data->y);
            data->flash_frames_left--;
        } else if (data->lookup_result != NULL) {
            Obj_Blit_412f70((struct Image *)(data->lookup_result), data->x, data->y);
        }
        break;
    }
    case 1: {
        struct Obj696eacKind1Data *data = (struct Obj696eacKind1Data *)(entry->widget_data);
        uint32_t index = data->index;
        if (data->flash_frames_left != 0) {
            void *image = data->image_pointer_array[index];
            if (image != NULL)
                Obj_Blit_412f70((struct Image *)(image), data->x, data->y);
            data->flash_frames_left--;
        } else {
            void *image = data->field_0x010[index];
            if (image != NULL)
                Obj_Blit_412f70((struct Image *)(image), data->x, data->y);
        }
        break;
    }
    case 2: {
        struct Obj696eacKind2Data *data = (struct Obj696eacKind2Data *)(entry->widget_data);
        void *image = data->images[data->image_selector];
        if (image != NULL)
            Obj_Blit_412f70((struct Image *)(image), data->x, data->y);
        break;
    }
    case 3: {
        struct Obj696eacKind3Data *data = (struct Obj696eacKind3Data *)(entry->widget_data);
        for (int32_t i = 0; i < data->element_count; i++) {
            void *image = i == data->selected_index ? data->selected_images[i] : data->normal_images[i];
            if (image != NULL)
                Obj_Blit_412f70((struct Image *)(image), data->positions[i].x, data->positions[i].y);
        }
        break;
    }
    case 4: {
        struct Obj696eacTextData *data = (struct Obj696eacTextData *)(entry->widget_data);
        SetTextColours_413e00(0xff00, 0);
        for (int32_t i = 0; i < data->field_0x003; i++) {
            int32_t line = i + data->first_visible_line;
            if (line == data->selected && data->selection_mode != 3) {
                SetTextColours_413e00(0, 0xffffff);
                Text_DrawWrappedString(g_backSurface, data->x,
                          data->y + data->line_height * i,
                          data->text_table[i + data->first_visible_line], 0, NULL, 0xfa);
                SetTextColours_413e00(0xffffff, 0);
            } else {
                Text_DrawWrappedString(g_backSurface, data->x,
                          data->y + data->line_height * i,
                          data->text_table[line], 0, NULL, 0xfa);
            }
        }
        TextDrawnCallback callback = (TextDrawnCallback)data->drawn_callback;
        if (callback != NULL)
            callback(data);
        break;
    }
    case 5: {
        struct Obj696eacInitData5 *data = (struct Obj696eacInitData5 *)(entry->widget_data);
        SetTextColours_413e00(0xff00, 0);
        int32_t count = data->pointer_count < data->record_low_byte ? data->pointer_count : data->record_low_byte;
        for (int32_t i = 0; i < count; i++) {
            Text_DrawWrappedString(g_backSurface, data->x,
                      data->y + i * data->line_height,
                       (const char *)(data->lines[i]), 0, NULL, 0xfa);
        }
        break;
    }
    }
}

/* 0x43ffa0 */
uint32_t DashboardEntry::Obj696eacEntry_BltAndDraw_43ffa0(void)
{
    struct DashboardEntry * entry = this;
    AM_TRACE(0x43ffa0);
    if (entry == NULL || entry->widget_data == NULL ||
        (uint32_t)entry->kind > 5)
        return 0;

    switch (entry->kind) {
    case 0: {
        struct Obj696eacKind0Data *data = (struct Obj696eacKind0Data *)(entry->widget_data);
        if (data->flash_frames_left != 0) {
            if (data->flash_image != NULL)
                Obj413050_BltToPrimary((struct Image *)(data->flash_image), data->x, data->y);
            data->flash_frames_left--;
        } else if (data->lookup_result != NULL) {
            Obj413050_BltToPrimary((struct Image *)(data->lookup_result), data->x, data->y);
        }
        break;
    }
    case 1: {
        struct Obj696eacKind1Data *data = (struct Obj696eacKind1Data *)(entry->widget_data);
        void *image;
        if (data->flash_frames_left != 0) {
            image = data->image_pointer_array[data->index];
            if (image != NULL)
                Obj413050_BltToPrimary((struct Image *)(image), data->x, data->y);
            data->flash_frames_left--;
        } else {
            image = data->field_0x010[data->index];
            if (image != NULL)
                Obj413050_BltToPrimary((struct Image *)(image), data->x, data->y);
        }
        break;
    }
    case 2: {
        struct Obj696eacKind2Data *data = (struct Obj696eacKind2Data *)(entry->widget_data);
        void *image = data->images[data->image_selector];
        if (image != NULL)
            Obj413050_BltToPrimary((struct Image *)(image), data->x, data->y);
        break;
    }
    case 3: {
        struct Obj696eacKind3Data *data = (struct Obj696eacKind3Data *)(entry->widget_data);
        for (int32_t i = 0; i < data->element_count; ++i) {
            void *image = i == data->selected_index ? data->selected_images[i] : data->normal_images[i];
            if (image != NULL)
                Obj413050_BltToPrimary((struct Image *)(image), data->positions[i].x,
                          data->positions[i].y);
        }
        break;
    }
    case 4: {
        struct Obj696eacKind4Data *data = (struct Obj696eacKind4Data *)(entry->widget_data);
        SetTextColours_413e00(0xff00, 0);
        for (int32_t i = 0; i < data->row_count; ++i) {
            int32_t line = i + data->first_index_offset;
            if (line == data->threshold_row_index && data->kind_byte != 3) {
                SetTextColours_413e00(0, 0xffffff);
                Text_DrawWrappedString(g_primarySurface, data->x,
                          data->base_y + data->row_y_step * i,
                          data->row_texts[line], 0, NULL, 0xfa);
                SetTextColours_413e00(0xffffff, 0);
            } else {
                Text_DrawWrappedString(g_primarySurface, data->x,
                          data->base_y + data->row_y_step * i,
                          data->row_texts[line], 0, NULL, 0xfa);
            }
        }
        if (data->field_0x028 != NULL)
#ifdef _MSC_VER
            (data->*(data->field_0x028))();
#else
            (((struct Obj696eacKind4Data *)(data))->*(data->field_0x028))();
#endif
        break;
    }
    case 5: {
        struct Obj696eacKind5Data *data = (struct Obj696eacKind5Data *)(entry->widget_data);
        SetTextColours_413e00(0xff00, 0);
        int32_t count = data->first_row_count < data->second_row_count ?
            data->first_row_count : data->second_row_count;
        for (int32_t i = 0; i < count; ++i)
            Text_DrawWrappedString(g_primarySurface, data->x,
                      data->base_y + i * data->row_y_step,
                      data->text_array[i], 0, NULL, 0xfa);
        break;
    }
    }
    return 0;
}

/* 0x440210 */
uint32_t Dashboard::Obj696eac_BlitImageAndEachFlaggedEntry_440210(void)
{
    struct Dashboard * self_ = this;
    AM_TRACE(0x440210);

    if (self_ == NULL) {
        return 0;
    }

    int16_t ax = self_->image_y;
    int16_t dx = self_->image_x;
    void *ecx_val = self_->image;

    Obj_Blit_412f70((struct Image *)(ecx_val), (int32_t)dx, (int32_t)ax);

    struct DashboardEntry **esi = self_->entries;
    int32_t ebx = 0x4e;

    while (ebx != 0) {
        struct DashboardEntry *entry = *esi;
        if (entry != NULL) {
            if (self_->entry_enabled[(int32_t)entry->enabled_index] != 0) {
                ((struct DashboardEntry *)(entry))->FlaggedEntry_BlitText_43fd40();
            }
        }
        esi++;
        ebx--;
    }

    return 0;
}

/* 0x440260 */
uint32_t Dashboard::Obj696eac_BltAndDrawEnabledEntries(void)
{
    struct Dashboard * self_ = this;
    AM_TRACE(0x440260);
    if (self_ != NULL) {
        Obj413050_BltToPrimary((struct Image *)self_->image,
                  (int32_t)self_->image_x, (int32_t)self_->image_y);

        struct DashboardEntry **entries = self_->entries;
        for (int32_t i = 0; i < 0x4e; ++i) {
            struct DashboardEntry *entry = entries[i];
            if (entry != NULL && self_->entry_enabled[entry->enabled_index] != 0)
                ((struct DashboardEntry *)(entry))->Obj696eacEntry_BltAndDraw_43ffa0();
        }
    }
    return 0;
}

/* 0x4402b0 */
uint32_t Obj696eac_RefreshWidgets(void)
{
    AM_TRACE(0x4402b0);

    if (g_dashboard == NULL || g_armies[0].active == 0)
        return (uint32_t)(uintptr_t)g_dashboard;

    struct DashboardEntry *entry = g_dashboard->entries[16];
    if (entry != NULL) {
        struct Obj696eacInitData5 *data = (struct Obj696eacInitData5 *)entry->widget_data;
        if (g_69195c != 0) {
            uint32_t name = ((struct ArmyItem *)((struct ArmyItem *)(uintptr_t)g_69195c))->Item_GetName();
            lib_sprintf((char *)data->lines[0], s_4b2840, (const char *)(uintptr_t)name);
        } else {
            lib_sprintf((char *)data->lines[0], s_4bcc2c);
        }
    }

    entry = g_dashboard->entries[22];
    if (entry != NULL) {
        struct Obj696eacInitData5 *data = (struct Obj696eacInitData5 *)entry->widget_data;
        int32_t count1 = ((struct ObjUntyped *)(1))->Army0Obj_GetWeaponSlotWord0c();
        if (count1 > 0)
            lib_sprintf((char *)data->lines[0], (const char *)a_4b3e60, count1 % 100);
        else
            lib_sprintf((char *)data->lines[0], (const char *)a_696ee0);

        int32_t count2 = ((struct ObjUntyped *)(2))->Army0Obj_GetWeaponSlotWord0c();
        if (count2 > 0)
            lib_sprintf((char *)data->lines[1], (const char *)a_4b3e60, count2 % 100);
        else
            lib_sprintf((char *)data->lines[1], (const char *)a_696ee0);
    }

    entry = g_dashboard->entries[19];
    if (entry != NULL) {
        struct Obj696eacInitData1 *data = (struct Obj696eacInitData1 *)entry->widget_data;
        data->callback_arg = ((struct ObjUntyped *)(1))->Army0Obj_GetWeaponSlotFirstDword();
    }

    entry = g_dashboard->entries[20];
    if (entry != NULL) {
        struct Obj696eacInitData1 *data = (struct Obj696eacInitData1 *)entry->widget_data;
        data->callback_arg = ((struct ObjUntyped *)(2))->Army0Obj_GetWeaponSlotFirstDword();
    }

    int32_t selected = ((struct ObjUntyped *)(0))->ArmySub124_GetField2c4ByArmyIndex();
    uint32_t active = ArmySub124_IsSargeOrVehicleWeaponReady_448eb0();
    if (Army_GetId16To21Minus1_449010() != 0) {
        struct Vehicle *item = ((struct ObjUntyped *)(0))->Army_GetObj4490d0()->vehicle;
        if (item != NULL && item->weapon != NULL && item->weapon->kind == 0)
            selected = -1;
    }

    const uint32_t *p;
    int32_t i;

    i = 0;
    for (p = (const uint32_t *)a_4b8ae8; p < (const uint32_t *)a_4b8af4; ++p, ++i) {
        entry = g_dashboard->entries[*p];
        if (entry != NULL) {
            struct Obj696eacInitData1 *data = (struct Obj696eacInitData1 *)entry->widget_data;
            if (selected == i)
                data->callback_arg = active != 0 ? 2u : 1u;
            else
                data->callback_arg = 0u;
        }
    }

    const int32_t *thresholds = (const int32_t *)a_4b8af8;
    const uint32_t *meter0 = (const uint32_t *)a_4b8aa8;
    int32_t pct0 = Army0_GetCurPercentOfMax_448ee0();
    for (i = 0; i < 8; ++i) {
        entry = g_dashboard->entries[meter0[i]];
        if (entry != NULL) {
            struct Obj696eacInitData1 *data = (struct Obj696eacInitData1 *)entry->widget_data;
            *(uint8_t *)&data->field_0x00c = pct0 >= thresholds[i];
        }
    }

    const uint32_t *meter1 = (const uint32_t *)a_4b8ac8;
    int32_t pct1 = (int32_t)ArmySub124_GetCurPercentOfMax();
    for (i = 0; i < 8; ++i) {
        entry = g_dashboard->entries[meter1[i]];
        if (entry != NULL) {
            struct Obj696eacInitData1 *data = (struct Obj696eacInitData1 *)entry->widget_data;
            *(uint8_t *)&data->field_0x00c = pct1 >= thresholds[i];
        }
    }

    int32_t cnt0 = Army_GetField0x42e_448f80();
    i = 0;
    for (p = (const uint32_t *)a_4b8b48; p < (const uint32_t *)a_4b8b54; ++p, ++i) {
        entry = g_dashboard->entries[*p];
        if (entry != NULL) {
            struct Obj696eacInitData1 *data = (struct Obj696eacInitData1 *)entry->widget_data;
            *(uint8_t *)&data->field_0x00c = cnt0 > i;
        }
    }

    int32_t cnt1 = Army_GetField_42d();
    i = 0;
    for (p = (const uint32_t *)a_4b8b58; p < (const uint32_t *)a_4b8b64; ++p, ++i) {
        entry = g_dashboard->entries[*p];
        if (entry != NULL) {
            struct Obj696eacInitData1 *data = (struct Obj696eacInitData1 *)entry->widget_data;
            *(uint8_t *)&data->field_0x00c = cnt1 > i;
        }
    }

    int32_t cnt2 = Army0_GetField42f();
    i = 0;
    for (p = (const uint32_t *)a_4b8b68; p < (const uint32_t *)a_4b8b74; ++p, ++i) {
        entry = g_dashboard->entries[*p];
        if (entry != NULL) {
            struct Obj696eacInitData1 *data = (struct Obj696eacInitData1 *)entry->widget_data;
            *(uint8_t *)&data->field_0x00c = cnt2 > i;
        }
    }

    entry = g_dashboard->entries[21];
    if (entry != NULL) {
        struct Obj696eacInitData1 *data = (struct Obj696eacInitData1 *)entry->widget_data;
        data->callback_arg = Army_GetId16To21Minus1_449010();
    }

    entry = g_dashboard->entries[17];
    if (entry != NULL) {
        struct Obj696eacInitData1 *data = (struct Obj696eacInitData1 *)entry->widget_data;
        uint32_t state = 0;
        if (Army_GetId16To21Minus1_449010() != 0) {
            struct Vehicle *item = ((struct ObjUntyped *)(0))->Army_GetObj4490d0()->vehicle;
            if (item != NULL && item->weapon != NULL) {
                int32_t kind = item->weapon->kind;
                if (kind == 6)
                    state = 3;
                else if (kind == 7 || kind == 8)
                    state = 4;
            }
        } else {
            uint32_t kind = ((struct ObjUntyped *)(0))->Army0Obj_GetWeaponSlotFirstDword();
            if (kind != 0)
                state = kind == 10 ? 2 : 1;
        }
        data->callback_arg = state;
    }

    entry = g_dashboard->entries[18];
    if (entry != NULL) {
        struct Obj696eacInitData5 *data = (struct Obj696eacInitData5 *)entry->widget_data;
        struct Vehicle *item = ((struct ObjUntyped *)(0))->Army_GetObj4490d0()->vehicle;
        int32_t count = -1;
        if (item != NULL && item->weapon != NULL && item->weapon->kind != 0)
            count = ((struct ObjUntyped *)((int32_t)(uintptr_t)item))->Obj_GetWordField0xcOfField0x20_IfBothNonNull_4466c0();
        if (count >= 0)
            lib_sprintf((char *)data->lines[0], (const char *)a_4b3e60, count);
        else
            lib_sprintf((char *)data->lines[0], (const char *)a_696ee0);
    }

    const uint32_t *unit_entries = (const uint32_t *)a_4b8b78;
    void *const *units = (void *const *)a_696aa8;
    for (i = 0; i < 18; ++i) {
        entry = g_dashboard->entries[unit_entries[i]];
        if (entry != NULL) {
            void *unit = units[i];
            struct Obj696eacInitData1 *data = (struct Obj696eacInitData1 *)entry->widget_data;
            data->callback_arg = unit != NULL ? ((struct ObjUntyped *)(unit))->Obj_GetSlotIndexByKindAndType_43e790() : 0;
        }
    }

    i = 0;
    for (p = (const uint32_t *)a_4b8b18; p < (const uint32_t *)a_4b8b24; ++p, ++i) {
        entry = g_dashboard->entries[*p];
        if (entry != NULL) {
            const int32_t *flags = &g_obj_4b4188->field_0x2b0;
            struct Obj696eacInitData02 *data = (struct Obj696eacInitData02 *)entry->widget_data;
            data->field_0x000 = flags[i] != 0 ? 10 : 0;
        }
    }

    entry = g_dashboard->entries[77];
    if (entry == NULL)
        return 0;

    struct Obj696eacInitData1 *data = (struct Obj696eacInitData1 *)entry->widget_data;
    uint32_t result = Army0Obj_GetField298();
    data->callback_arg = result;
    if ((int32_t)result >= 30)
        data->callback_arg = 0;
    return result;
}

/* 0x440700 */
void AM_FASTCALL Obj696eac_ActivateRegionAtPoint(struct Dashboard *obj, const struct tagPOINT *point, uint32_t arg3)
{
    AM_TRACE(0x440700);
    int32_t count = obj->region_count;
    if (count <= 0)
        return;

    int32_t row = 0;
    struct HitRegion *regions = obj->regions;
    for (int32_t i = 0; i < count; ++i) {
        struct HitRegion *region = &regions[i];
        int32_t x = point->x;
        if (x < region->left || x >= region->right)
            continue;

        int32_t y = point->y;
        if (y < region->top || y >= region->bottom)
            continue;

        if (region->row_height != 0)
            row = (int32_t)((uint32_t)y - (uint32_t)region->top) / region->row_height;
        if (region->widget == NULL)
            return;
        if (obj->entry_enabled[region->widget->enabled_index] != 0) {
            Widget_HandleHitPartByKind_43fb20(region, arg3, row);
            return;
        }
    }
}

/* 0x4407b0 */
uint32_t AM_STDCALL Viewport_AddOffsetToPoint_4407b0(int16_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x4407b0);
    if (g_6a6588 == 0) {
        return 0;
    }
    if (arg_2 >= 0x180) {
        return 0;
    }
    {
        uint16_t ax = (uint16_t)arg_1 + g_4e2fb4;
        uint16_t dx = (uint16_t)arg_2 + g_4e2fb6;
        uint32_t combined = ((uint32_t)dx << 16) | ax;
        Nop_Ret4_42ca40(combined);
        return 1;
    }
}

/* 0x440800 */
uint32_t AM_STDCALL HandlerTable4d0090_LButtonDown_440800(uint32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x440800);
    struct Game * game;
    game = g_game;
    if (((struct Game *)(game))->Game_GetFlags() != 0) {
        goto	done;
    }
    if (Viewport_AddOffsetToPoint_4407b0((int16_t)arg_1, arg_2) != 0) {
        goto	done;
    }
    if (game->sub_state == 1 && g_4b8a88 == 0) {
        goto	done;
    }
    if (game->input_delay != 0) {
        goto	done;
    }
    Obj696eac_ToggleScrollAfterClear_440fc0();
    g_4fe464 = 0;
    if (g_dashboard == 0 || arg_2 < g_dashboard->hit_area_top_y) {
        ArmySub124_Init6c70IfField2d0Zero();
        ((struct ObjUntyped *)(1))->Control_FireDispatch_441000();
        goto	done;
    }
    {
        int32_t pt[2];
        int16_t cell[2];
        uint8_t mode;
        pt[0] = (int32_t)arg_1;
        pt[1] = arg_2;
        uint32_t hit;
        hit = Point_ConvertToShortsInMapBounds_4393f0(g_obj_691960, pt, cell);
        mode = g_4b8a88;
        if (hit == 0) {
            if (mode == 1 || mode == 2) {
                Viewport_SetCenterClamped((int32_t)cell[0], (int32_t)cell[1]);
            }
            goto	done;
        }
        if (mode == 2) {
            uint32_t * arr;
            arr = (uint32_t *)&g_armyItemSlots;
            int32_t count;
            count = 0;
            if (arr[0] != 0) {
                do { count++; } while (arr[count] != 0);
            }
            uint32_t v;
            v = g_6968b8;
            g_6968b8 = 0;
            arr[count] = v;
            ((struct ObjUntyped *)(1))->Control_Scroll_Toggle_43f6c0();
            goto	done;
        }
        int32_t args[2] = { (int32_t)arg_1, arg_2 };
        Obj696eac_ActivateRegionAtPoint(g_dashboard, (const struct tagPOINT *)args, 0);
    }
done:
    return 0;
}

/* 0x440940 */
uint32_t Obj696eac_ActivateAtPoint_440940(void)
{
    AM_TRACE(0x440940);
    POINT point = { g_4fe3e8_x, g_4fe3ec_y };
    int32_t input[2] = { g_4fe3e8_x, g_4fe3ec_y };
    struct {
        int16_t x;
        int16_t y;
    } output;

    if (g_dashboard == NULL || g_4fe3ec_y < g_dashboard->hit_area_top_y) {
        ArmySub124_Init6c70IfField2d0Zero();
        return ((struct ObjUntyped *)(1))->Control_FireDispatch_441000();
    }

    uint32_t converted = Point_ConvertToShortsInMapBounds_4393f0(g_obj_691960, input, &output);
    uint8_t mode = g_4b8a88;
    if (converted != 0) {
        if (mode == 2) {
            uint32_t index = 0;
            if (g_armyItemSlots != 0) {
                uint32_t *entry = &g_armyItemSlots;
                do {
                    ++entry;
                    ++index;
                } while (*entry != 0);
            }
            g_6968b8 = 0;
            (&g_armyItemSlots)[index] = g_6968b8;
            return ((struct ObjUntyped *)(1))->Control_Scroll_Toggle_43f6c0();
        }
        Obj696eac_ActivateRegionAtPoint(g_dashboard, &point, 0);
        return 0;
    }

    if (mode == 1 || mode == 2)
        return Viewport_SetCenterClamped((int32_t)output.x, (int32_t)output.y);
    return 0;
}

/* 0x440a20 */
uint32_t AM_STDCALL HandlerTable4d0090_LButtonUp_Empty_440a20(uint32_t arg_1, uint32_t arg_2)
{
    return 0;
}

/* 0x440a30 */
uint32_t AttackNow_DispatchToSelectedRecord(void)
{
    AM_TRACE(0x440a30);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (obj != NULL) {
        if (obj->field_0x268 != NULL && obj->field_0x01c != 0 && g_69195c != 0) {
            Army_DispatchToItems_41b1a0((struct ArmyItem *)g_69195c, 2, *(uint32_t *)(g_69195c + 4), 0, 0);
        }
    }
    return 0;
}

/* 0x440a70 */
uint32_t DefendNow_DispatchToSelectedRecord(void)
{
    struct Obj4490d0 *obj;
    struct ArmyItem *item;
    uint32_t global;

    AM_TRACE(0x440a70);
    obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (obj->field_0x268 == NULL || obj->field_0x01c == 0)
        return (uint32_t)(uintptr_t)obj;

    global = g_69195c;
    if (global == 0)
        return (uint32_t)(uintptr_t)obj;

    item = (struct ArmyItem *)(uintptr_t)global;
    return Army_DispatchToItems_41b1a0((struct ArmyItem *)((int32_t)(uintptr_t)item), 1, (uint32_t)item->position, 0, 0);
}

/* 0x440ab0 */
uint32_t ObjUntyped::Input_DispatchShiftFlag_440ab0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x440ab0);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (obj != NULL && obj->field_0x268 != NULL && obj->field_0x01c != 0 && g_69195c != 0) {
        uint16_t lo = (uint16_t)g_mouseX;
        uint16_t hi = (uint16_t)g_mouseY;
        uint32_t combined = (hi << 16) | lo;
        ((struct Point16 *)((void *)combined))->Vec2s16_AddOffsetFrom4e2de8();
        int key_state = imp_GetKeyState(0x10);
        int is_negative = key_state < 0;
        Army_DispatchToItems_41b1a0((struct ArmyItem *)(combined), 0, is_negative, 0, 2);
    }
    return 0;
}

/* 0x440b20 */
uint32_t ObjUntyped::Input_DispatchShiftFlag_440b20(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x440b20);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (obj != NULL && obj->field_0x268 != NULL && obj->field_0x01c != 0 && g_69195c != 0) {
        uint16_t ax = (uint16_t)g_mouseX;
        uint16_t cx = (uint16_t)g_mouseY;
        uint32_t val = (cx << 16) | ax;
        ((struct Point16 *)((void *)val))->Vec2s16_AddOffsetFrom4e2de8();
        SHORT key_state = imp_GetKeyState(0x10);
        uint32_t edx = (key_state < 0) ? 1 : 0;
        Army_DispatchToItems_41b1a0((struct ArmyItem *)(val), 0, edx, 0, 1);
    }
    return 0;
}

/* 0x440b90 */
uint32_t Follow_OnKey(void)
{
    AM_TRACE(0x440b90);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (obj != NULL && obj->field_0x268 != 0 && obj->field_0x01c != 0 && g_69195c != 0) {
        int16_t key_state = (int16_t)imp_GetKeyState(0x10);
        Army_DispatchToItems_41b1a0((struct ArmyItem *)(uintptr_t)g_69195c, 3, *(uint32_t *)a_4e3aa4, 0, (key_state < 0) ? 1 : 0);
    }
    return 0;
}

/* 0x440be0 */
uint32_t ObjUntyped::Attack_RandText_440be0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x440be0);
    struct Obj4490d0 *obj;
    int32_t ptr;
    uint32_t rand_val;
    uint32_t abs_val;
    uint32_t bit;
    uint32_t table_entry;
    uint8_t flag;

    obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    ptr = (int)(obj->field_0x268);
    if (ptr == 0) {
        goto	loc_440c6c;
    }
    if (obj->field_0x01c == 0) {
        goto	loc_440c6c;
    }
    if (arg_1 != 0) {
        AttackNow_DispatchToSelectedRecord();
        return 0;
    }

    ptr = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_GetArray218Entry(0);
    rand_val = lib_rand();
    abs_val = rand_val;
    if ((int32_t)rand_val >= 0) {
        abs_val = rand_val;
    } else {
        abs_val = ~rand_val + 1;
    }
    bit = abs_val & 1;
    if (bit == 0) {
        table_entry = *(uint32_t *)(ptr * 4 + (uint32_t)a_4b8c90);
    } else {
        table_entry = *(uint32_t *)(ptr * 4 + (uint32_t)a_4b8c80);
    }
    Obj696eac_AddWrappedTextForKey(table_entry, 0x64);

    flag = g_4b8a88;
    if (flag == 0) {
        goto	loc_440c53;
    }
    if (flag == 1) {
        goto	loc_440c62;
    }
    return 0;

loc_440c53:
    Army_SetFields6cAnd70IfField2d0Zero_447400();
    ((struct ObjUntyped *)(1))->Control_Scroll_Toggle_43f6c0();

loc_440c62:
    ObjSlots_SelectSlot_43f610(2, 0);

loc_440c6c:
    return 0;
}

/* 0x440c70 */
uint32_t ObjUntyped::DefendNow_AddTextAndSelectSlot_440c70(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x440c70);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();

    if (obj->field_0x268 == NULL || obj->field_0x01c == 0)
        return (uint32_t)(uintptr_t)obj;

    if (arg_1 != 0)
        return DefendNow_DispatchToSelectedRecord();

    uint32_t index = ((struct NetConnection *)(g_obj_4b4188))->Obj4b4188_GetArray218Entry(0);
    const uint32_t *keys = (const unsigned int *)((lib_rand() & 1) ? a_4b8ca0 : a_4b8cb0);
    Obj696eac_AddWrappedTextForKey(keys[index], 100);

    int32_t state = (int8_t)g_4b8a88;
    if (state == 0) {
        Army_SetFields6cAnd70IfField2d0Zero_447400();
        ((struct ObjUntyped *)(1))->Control_Scroll_Toggle_43f6c0();
    } else if (state != 1) {
        return (uint32_t)(state - 1);
    }
    return ObjSlots_SelectSlot_43f610(3, 0);
}

/* 0x440d00 */
uint32_t Sarge_FollowIfActive_440d00(void)
{
    AM_TRACE(0x440d00);
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (obj->field_0x268 != 0 && obj->field_0x01c != 0) {
        int8_t val = (int8_t)g_4b8a88;
        if (val >= 0 && val <= 1) {
            return Follow_OnKey();
        }
    }
    return 0;
}

/* 0x440d30 */
uint32_t Army_AddTextSelectSlot_440d30(void)
{
    AM_TRACE(0x440d30);
    int esi;
    struct Obj4490d0 *eax_ptr;

    esi = Army_GetField0x42e_448f80();
    eax_ptr = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if (eax_ptr->field_0x268 != 0 && (int16_t)eax_ptr->field_0x01c != 0) {
        if (esi <= 0) {
            Obj696eac_AddWrappedTextForKey(0x1008, 0x64);
            return 0;
        }
        uint32_t rand_val = lib_rand();
        int32_t edx = (int32_t)(rand_val >> 31);
        rand_val ^= edx;
        rand_val -= edx;
        rand_val &= 1;
        rand_val ^= edx;
        rand_val -= edx;
        if (rand_val != 0) {
            Obj696eac_AddWrappedTextForKey(0xfa6, 0x64);
        } else {
            Obj696eac_AddWrappedTextForKey(0xfa7, 0x64);
        }
        int8_t val = (int8_t)g_4b8a88;
        if (val == 0) {
            Army_SetFields6cAnd70IfField2d0Zero_447400();
            ((struct ObjUntyped *)(0))->Control_Scroll_Toggle_43f6c0();
        } else if (val != 1) {
            return 0;
        }
        ObjSlots_SelectSlot_43f610(6, 0);
    }
    return 0;
}

/* 0x440dc0 */
uint32_t AirStrike_AirSupportCheck_440dc0(void)
{
    AM_TRACE(0x440dc0);

    int32_t field_0x42d = Army_GetField_42d();
    struct Obj4490d0 *obj = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    uint32_t key;
    int8_t mode;

    if (obj->field_0x268 == NULL || obj->field_0x01c == 0) {
        return (uint32_t)(uintptr_t)obj;
    }

    if (field_0x42d <= 0) {
        return Obj696eac_AddWrappedTextForKey(0x1008, 100);
    }

    key = (lib_rand() & 1) != 0 ? 0xfaa : 0xfab;
    Obj696eac_AddWrappedTextForKey(key, 100);

    mode = (int8_t)g_4b8a88;
    if (mode == 0) {
        Army_SetFields6cAnd70IfField2d0Zero_447400();
        ((struct ObjUntyped *)(0))->Control_Scroll_Toggle_43f6c0();
    } else if (mode != 1) {
        return (uint32_t)(mode - 1);
    }

    return ObjSlots_SelectSlot_43f610(5, 0);
}

/* 0x440e50 */
uint32_t ObjUntyped::AirRecon_QueueEventAtCursor_440e50(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x440e50);
    int32_t esi;
    struct Obj4490d0 *eax_2;
    uint16_t v[2];
    uint32_t eax_3;
    uint32_t edx;

    esi = Army0_GetField42f();
    eax_2 = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    if ((eax_2->field_0x268 != 0) && (eax_2->field_0x01c != 0)) {
        if (esi > 0) {
            v[1] = g_4fe3ec_y;
            v[0] = g_4fe3e8_x;
            ((struct Point16 *)((struct Point16 *)v))->Vec2s16_AddOffsetFrom4e2de8();
            eax_3 = Army_ConsumeKindCounterAndQueueEvent(1, 0, *(uint32_t *)v);
            if (eax_3 == 0xfffffffe) {
                Obj696eac_AddWrappedTextForKey(0x1007, 0x64);
                return 0;
            }
            eax_3 = lib_rand();
            edx = eax_3 >> 31;
            eax_3 ^= edx;
            eax_3 -= edx;
            eax_3 &= 1;
            eax_3 ^= edx;
            eax_3 -= edx;
            if (eax_3 != 0) {
                Obj696eac_AddWrappedTextForKey(0xfa8, 0x64);
            } else {
                Obj696eac_AddWrappedTextForKey(0xfa9, 0x64);
            }
        } else {
            Obj696eac_AddWrappedTextForKey(0x1008, 0x64);
        }
    }
    return 0;
}

/* 0x440f10 */
uint32_t ArmySelection_SelectNextAndCenterViewport(void)
{
    uint32_t ret;

    AM_TRACE(0x440f10);
    ret = ArmySelection_SelectNextEligible();
    if (g_4b8a88 != 1U) {
        return ret;
    }
    if (g_69195c == 0U) {
        return 0U;
    }
    MousePoint_CopyTo_g_4e3050_40e090();
    {
        struct ArmyItem *item = (struct ArmyItem *)(uintptr_t)g_69195c;
        int32_t y = item->position_y;
        int32_t x = item->field_0x004_x;
        return Viewport_SetCenterClamped(x, y);
    }
}

/* 0x440f40 */
uint32_t Control_Scroll_Perform(void)
{
    AM_TRACE(0x440f40);
    struct Obj4490d0 *eax;
    int32_t ecx;
    uint8_t tmp;

    eax = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    ecx = (int)(eax->field_0x268);
    if (ecx == 0) {
        return 0;
    }
    if (eax->field_0x01c == 0) {
        return 0;
    }
    tmp = g_4b8a88;
    ecx = tmp;
    if (ecx == 0) {
        Army_SetFields6cAnd70IfField2d0Zero_447400();
        ((struct ObjUntyped *)(0))->Control_Scroll_Toggle_43f6c0();
        return 0;
    }
    ecx = ecx - 1;
    if (ecx != 0) {
        return 0;
    }
    ArmySub124_Init6c70IfField2d0Zero();
    ((struct ObjUntyped *)(0))->Control_Scroll_Toggle_43f6c0();
    return 0;
}

/* 0x440f80 */
uint32_t Control_ChatHandler(void)
{
    AM_TRACE(0x440f80);
    Army_SetFields6cAnd70IfField2d0Zero_447400();
    Obj696eac_BeginTextEntry(0);
    if (((struct Game *)(g_game))->GameState_GetSubState() == 1) {
        if (g_4b8a88 == 0) {
            g_696a00 = (int)g_4b8a88;
            ((struct ObjUntyped *)(1))->Control_Scroll_Toggle_43f6c0();
            g_4b8a88 = 1;
        }
    }
    return 0;
}

/* 0x440fc0 */
uint32_t Obj696eac_ToggleScrollAfterClear_440fc0(void)
{
    AM_TRACE(0x440fc0);
    uint32_t r = Obj696eac_ClearField180CallCMainFrame4089c0With0_43f8a0();
    if (r == 0) {
        return 0;
    }
    ArmySub124_Init6c70IfField2d0Zero();
    int sub_state = ((struct Game *)(g_game))->GameState_GetSubState();
    if (sub_state != 1) {
        return 0;
    }
    if (g_696a00 != 0) {
        return 0;
    }
    ((struct ObjUntyped *)(1))->Control_Scroll_Toggle_43f6c0();
    return 0;
}

/* 0x441000 */
uint32_t ObjUntyped::Control_FireDispatch_441000(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x441000);
    struct Obj4490d0 *army = ((struct ObjUntyped *)(0))->Army_GetObj4490d0();
    uint32_t result = (uint32_t)(uintptr_t)army;
    if (army->field_0x268 == NULL || army->field_0x01c == 0)
        return result;

    uint8_t mode = g_4b8a88;
    if (mode == 1) {
        uint32_t slot_index = g_696ec8 - 1u;
        switch (slot_index) {
        case 0:
            return arg_1 ? Globals696eb4_ResetIfSubState1() : slot_index;
        case 1:
            result = ((struct ObjUntyped *)((uint32_t)(uintptr_t)army->field_0x268))->Input_DispatchShiftFlag_440ab0();
            return arg_1 ? Globals696eb4_ResetIfSubState1() : result;
        case 2:
            result = ((struct ObjUntyped *)((uint32_t)(uintptr_t)army->field_0x268))->Input_DispatchShiftFlag_440b20();
            return arg_1 ? Globals696eb4_ResetIfSubState1() : result;
        case 4:
        case 5: {
            struct Point16 point = {
                (uint16_t)g_4fe3e8_x, (uint16_t)g_4fe3ec_y
            };
            ((struct Point16 *)(&point))->Vec2s16_AddOffsetFrom4e2de8();
            uint32_t packed_point = (uint16_t)point.x | ((uint32_t)(uint16_t)point.y << 16);
            result = Army_ConsumeKindCounterAndQueueEvent(slot_index == 4 ? 0 : 2, 0, packed_point);
            if ((int32_t)result > 0) {
                if (arg_1 == 0)
                    return ObjSlots_SelectSlot_43f610(1, 0);
                g_696ebc = slot_index == 4 ? 5000 : 7500;
                return ObjSlots_SelectSlot_43f610(10, 0);
            }
            if ((int32_t)result == -2)
                return Obj696eac_AddWrappedTextForKey(0x1007, 100);
            return result;
        }
        default:
            return slot_index;
        }
    }

    if (mode != 2)
        return (result & 0xffffff00u) | mode;

    struct Point16 point = {
        (uint16_t)g_4fe3e8_x, (uint16_t)g_4fe3ec_y
    };
    result = (result & 0xffff0000u) | (uint16_t)((struct Point16 *)(&point))->Vec2s16_AddOffsetFrom4e2de8();
    uint32_t unit = g_6968b8;
    if (unit == 0)
        return result;

    result = DeployUnitAndSend_43ea30((void *)(uintptr_t)unit, (uint32_t)(uintptr_t)&point);
    if ((int32_t)result < 0)
        return result;

    g_6968b8 = 0;
    return ((struct ObjUntyped *)(1))->Control_Scroll_Toggle_43f6c0();
}

/* 0x4411c0 */
uint32_t ObjUntyped::Dashboard_ActivateRegion_4411c0(uint32_t arg_2, int32_t arg_3)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4411c0);

    Obj696eac_ToggleScrollAfterClear_440fc0();

    uint32_t r;
    r = PlaySoundFromTable4b0238_40d550(arg_2, arg_3);
    if (r != 0) {
        return 0;
    }

    uint8_t dl;
    dl = g_4b8a88;
    if (dl == 0) {
        if (g_mouseRight == 0) {
            Army_CycleWeaponSlotIfNotLocked();
            return 0;
        }
    } else {
        struct Dashboard * obj;
        obj = g_dashboard;
        if (obj == NULL) {
            ((struct ObjUntyped *)(0))->Control_FireDispatch_441000();
            goto	set_flag;
        }
        if ((int32_t)arg_2 < (int32_t)obj->hit_area_top_y) {
            ((struct ObjUntyped *)(0))->Control_FireDispatch_441000();
            goto	set_flag;
        }
        if (dl != 2) {
            uint32_t loc_4;
            loc_4 = arg_2;
            int32_t loc_0;
            loc_0 = arg_3;
            int32_t cmp;
            cmp = (int32_t)Point_ConvertToShortsInMapBounds_4393f0(g_obj_691960, &loc_4, &loc_0);
            if (cmp < 0) {
                struct tagPOINT pt;
                pt.x = (LONG)arg_2;
                pt.y = (LONG)arg_3;
                Obj696eac_ActivateRegionAtPoint(g_dashboard, &pt, 0);
                g_4fe468 = 0;
                return 0;
            }
        }
    }

set_flag:
    g_4fe468 = 0;
    return 0;
}

/* 0x441290 */
uint32_t AM_STDCALL HandlerTable4d0090_RButtonUp_Empty_441290(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x441290);
    return 0x8;
}

/* 0x4412a0 */
uint32_t AM_FASTCALL Mem_AllocZeroedRowPointerTable(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x4412a0);
    uint32_t size = (arg_2 + 5) * arg_1;
    uint32_t ptr = lib_malloc(size);
    if (ptr == 0) {
        return 0;
    }
    uint32_t p = ptr;
    uint32_t count_dwords = size >> 2;
    while (count_dwords != 0) {
        *(uint32_t *)p = 0;
        p += 4;
        count_dwords--;
    }
    uint32_t count_bytes = size & 3;
    while (count_bytes != 0) {
        *(uint8_t *)p = 0;
        p++;
        count_bytes--;
    }
    uint32_t base = ptr + arg_1 * 4;
    if (arg_1 > 0) {
        uint32_t dst = ptr;
        int32_t idx = arg_1;
        do {
            *(uint32_t *)dst = base;
            base += arg_2 + 1;
            dst += 4;
            idx--;
        } while (idx != 0);
    }
    return ptr;
}
