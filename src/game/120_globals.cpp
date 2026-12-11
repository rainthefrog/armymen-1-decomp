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

#include "hybrid/120_globals.h"

/* 0x461bd0 */
uint32_t LoadObjects_Misc_airs(void)
{
    AM_TRACE(0x461bd0);

    char local_buf[80];

    Globals6a564c_ClearSeven();
    if (g_4bcd04 == 0) {
        lib_sprintf(local_buf, s_4be5f0, a_4e2f59);
    } else {
        lib_sprintf(local_buf, s_4d0fcc, a_4e2f59);
    }
    ((struct ObjUntyped *)((int32_t)(uintptr_t)local_buf))->DriveManager_ChdirDotThenPath();

    Sha_LoadObject(a_6a563c, 0x19b, 1, 2, (unsigned int)(s_4d0fc4), g_defaultRemapTable);
    Sha_LoadObject(a_6a5638, 0x19b, 2, 2, (unsigned int)(s_4d0fc4), g_defaultRemapTable);

    ((struct Image *)(uintptr_t)g_airImage)->field_0x028 = 0;
    ((struct Image *)(uintptr_t)g_airImage)->field_0x02a = 0;
    ((struct Image *)(uintptr_t)g_6a5638)->field_0x028 = 0;
    ((struct Image *)(uintptr_t)g_6a5638)->field_0x02a = 0;

    uint32_t right = (uint32_t)((struct Image *)(uintptr_t)g_airImage)->source_rect.right;
    g_6a5658 = right * 2 + 0x280;
    return right;
}

/* 0x461c90 */
uint32_t Globals6a564c_ClearSeven(void)
{
    AM_TRACE(0x461c90);
    g_6a5650 = 0;
    g_6a565c = 0;
    g_6a5654 = 0;
    g_6a5668 = 0;
    g_6a566c = 0;
    g_queuedEventCount = 0;
    g_6a5664 = 0;
    return 0;
}

/* 0x461cc0 */
uint32_t Globals6a5638_ReleaseImagesAndReset(void)
{
    AM_TRACE(0x461cc0);
    if (g_airImage != 0) {
        ((struct ObjUntyped *)(a_6a563c))->ImagePtr_ReleaseAndClear_44c020();
    }
    if (g_6a5638 != 0) {
        ((struct ObjUntyped *)(a_6a5638))->ImagePtr_ReleaseAndClear_44c020();
    }
    return Globals6a564c_ClearSeven();
}

/* 0x461cf0 */
uint32_t AM_STDCALL StartPara_461cf0(uint32_t arg_1)
{
    AM_TRACE(0x461cf0);
    if ((int32_t)g_6a5668 <= 0) {
        int16_t si = (int16_t)(arg_1 & 0xffff);
        int32_t ecx = (int32_t)g_4d0f98;
        int32_t edx = ecx >> 1;
        int32_t left = si - edx;
        int16_t di = (int16_t)(arg_1 >> 16);
        struct tagRECT loc_10, out;
        loc_10.left = left;
        loc_10.right = left + ecx;
        loc_10.top = di - (int32_t)g_4d0f9c;
        loc_10.bottom = di;
        if (Rect_Intersect((const struct tagRECT *)(a_4e2fd4), (const struct tagRECT *)&loc_10, &out) != 0) {
            LoadObjects_Misc_para();
            g_6a5648 = arg_1;
            g_6a5668 = 1;
        }
    }
    return 0;
}

/* 0x461d70 */
void TimedOverlays6a5650_DrawAndAdvance(void)
{
    AM_TRACE(0x461d70);

    if ((int32_t)g_6a5650 > 0) {
        int32_t elapsed = (int32_t)g_6a5650;
        int32_t distance = (int32_t)g_6a5658;
        int32_t duration = (int32_t)g_4d0f90;
        int32_t base_y = (int32_t)g_4d0f80;
        double scale = AM_AT(double, (uintptr_t)&g_4d0f88);
        int32_t quotient = (int32_t)((uint32_t)distance * elapsed) / duration;
        int32_t x = (int32_t)((uint32_t)quotient + g_4d0f7c);
        long double dist_scaled = (long double)distance * scale;
        long double ratio = dist_scaled * elapsed / duration;
        long double position = base_y - ratio;
        int32_t y = 0;
        if (position >= -9223372036854775808.0L && position < 9223372036854775808.0L)
            y = (int32_t)(int64_t)position;
        uint32_t sprite = g_6a5638;
        uint32_t other = g_airImage;
        if (g_6a5660 == 0)
            sprite = other;
        Obj413050_Draw((struct Image *)(uintptr_t)sprite, x, y);

        g_6a5650 += g_game->frame_delta_ms;
        if ((int32_t)g_6a5650 >= (int32_t)g_4d0f90)
            g_6a5650 = 0;
    }

    if ((int32_t)g_6a5668 > 0) {
        int32_t elapsed = (int32_t)g_6a5668;
        int32_t halfway = (int32_t)g_4d0f94 >> 1;
        int32_t x = (int32_t)((uint32_t)(int16_t)g_6a5648 - g_4e2fd4_viewport.left);
        uint32_t y = (uint32_t)(int16_t)g_6a564a - g_4d0fa0 - g_viewportOriginY;
        if (elapsed < halfway)
            y -= 114;
        else
            elapsed = (int32_t)((uint32_t)elapsed - halfway);

        int32_t index = (int32_t)((uint32_t)elapsed * g_4be4f8) / halfway;
        struct Image **sprites = (struct Image **)(uintptr_t)g_4be4fc;
        Obj413050_Draw(sprites[index], x, (int32_t)y);

        g_6a5668 += g_game->frame_delta_ms;
        if ((int32_t)g_6a5668 >= (int32_t)g_4d0f94) {
            ImagePtrArray4be4fc_ReleaseAllAndFree();
            g_6a5668 = 0;
        }
    }

    if ((int32_t)g_6a566c > 0) {
        g_6a566c += g_game->frame_delta_ms;
        if ((int32_t)g_6a566c >= (int32_t)g_4d0f94) {
            if (((struct ObjUntyped *)((int32_t)g_6a5634))->Army_IsOccupied_41ac10())
                Army_DeployUnitAndRand_462030();
            g_6a565c = 0;
        }
    }

    if ((int32_t)g_6a5654 > 0) {
        g_6a5654 += g_game->frame_delta_ms;
        if (g_6a5634 == 0) {
            int32_t x = (int16_t)g_6a5640;
            int32_t y = (int16_t)g_6a5642;
            int32_t left = x - 480;
            int32_t top = y - 480;
            int32_t right = (int32_t)(g_4e2fcc - 1u);
            int32_t bottom = (int32_t)(g_4e2fd0 - 1u);
            if (left < 0)
                left = 0;
            if (top < 0)
                top = 0;
            if (right > x + 480)
                right = x + 480;
            if (bottom > y + 480)
                bottom = y + 480;

            uint32_t first = (uint16_t)left | ((uint32_t)(uint16_t)top << 16);
            uint32_t last = (uint16_t)right | ((uint32_t)(uint16_t)bottom << 16);
            ((struct ObjUntyped *)(0))->Army_StoreGameField_462500(first, last);
        }

        if ((int32_t)g_6a5654 >= (int32_t)g_4d0f90) {
            g_6a5654 = 0;
            if (((struct ObjUntyped *)((int32_t)g_6a5634))->Army_IsOccupied_41ac10())
                TimedOverlay_RunAirSupportEffectByMode_4620a0();
            else
                g_6a565c = 0;
        }
    }

    if (g_queuedEventCount != 0 && g_6a565c == 0)
        Queue6a564c_DispatchFirstAndShift();
}

/* 0x461fd0 */
uint32_t Queue6a564c_DispatchFirstAndShift(void)
{
    uint32_t *queue;
    uint32_t count;

    AM_TRACE(0x461fd0);
    if (g_queuedEventCount == 0)
        return 0;

    DispatchEvent_4622d0(g_6a54d0, g_6a54d4, g_6a54cc);
    count = g_queuedEventCount;
    if ((int32_t)count >= 2) {
        queue = (uint32_t *)a_6a54d8;
        do {
            queue[-2] = queue[1];
            queue[-3] = queue[0];
            queue[-1] = queue[2];
            queue += 3;
            count--;
        } while (count - 1 != 0);
    }

    g_queuedEventCount = count - 1;
    return count - 1;
}

/* 0x462030 */
int32_t Army_DeployUnitAndRand_462030(void)
{
    AM_TRACE(0x462030);
    uint32_t var_ecx;
    struct Obj6a5050 *var_obj;
    int32_t var_field_0x0dc;
    struct Trooper *var_field_0x0b4;
    uint32_t var_rand;

    g_6a566c = 0;
    var_ecx = g_6a5634;
    var_obj = (struct Obj6a5050 *)((struct ObjUntyped *)(var_ecx))->Army_FindFirstItem_41b800();
    if (var_obj == NULL) {
        return 0;
    }
    DeployUnitAndSendMsg_41b050((struct ArmyItem *)((uint32_t)var_obj), (unsigned int *)(a_6a5640), 0, 2);
    var_field_0x0dc = var_obj->field_0x00c;
    var_field_0x0b4 = (struct Trooper *)(var_obj->field_0x004);
    if (var_field_0x0dc < 0) {
        return 0;
    }
    var_rand = lib_rand();
    if ((int32_t)(var_rand % 0x19) != 0xd) {
        return 0;
    }
    Obj43b480_SubtractField1cAndHandleZero_43c350((struct Trooper *)((uint32_t)var_field_0x0b4), (int)(var_field_0x0b4->position), 0, 6, (uint32_t)var_field_0x0b4);
    return 0;
}

/* 0x4620a0 */
uint32_t TimedOverlay_RunAirSupportEffectByMode_4620a0(void)
{
    AM_TRACE(0x4620a0);
    uint32_t mode = g_6a5644;

    if (mode == 0) {
        uint32_t result;
        int i;

        for (i = 0; i < 17; ++i) {
            int32_t dx = 0;
            int32_t dy = 0;
            struct Obj4490d0 *obj;
            uint32_t owner;
            int32_t variation;
            uint32_t index;
            uint32_t sequence;
            uint32_t x;
            uint32_t y;

            if (i < 16) {
                dx = (int32_t)lib_rand() % 150;
                dx += (int32_t)lib_rand() % 150 - 150;
                dy = (int32_t)lib_rand() % 150;
                dy += (int32_t)lib_rand() % 150 - 150;
            }
            obj = ((struct ObjUntyped *)((int32_t)g_6a5634))->Army_GetObj4490d0();
            owner = obj->field_0x000;
            variation = (int32_t)lib_rand() % 10;
            index = lib_rand() % 7u;
            x = g_6a5640 + (uint32_t)dx;
            sequence = ((const uint32_t *)a_4d0fa8)[index];
            y = (sequence & 0xffff0000u) | (uint16_t)(g_6a5642 + dy);
            result = (uint32_t)Obj_PlaySound_434be0(x, y, sequence, 0, 0x45, 0x14, 0,
                                           1, variation, owner, 0x3ec);
        }
        g_6a565c = 0;
        return result;
    }

    if (mode == 1) {
        uint32_t timer = g_6a5664;
        g_6a565c = 0;
        if ((int32_t)timer <= 0)
            g_6a5664 = g_4d0f78;
        return timer;
    }

    if (mode == 2) {
        uint32_t position;
        struct Obj4490d0 *obj;
        uint32_t result;

        StartPara_461cf0(g_6a5640);
        position = g_6a5640;
        obj = ((struct ObjUntyped *)((int32_t)g_6a5634))->Army_GetObj4490d0();
        result = Net_AppendMsg_Type1a(obj, 3, position);
        g_6a566c = 1;
        return result;
    }

    return mode - 2u;
}

/* 0x462220 */
uint32_t ObjUntyped::Table4e31ec_HasEntryNearPoint(uint32_t arg_2)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x462220);

    int32_t count = (int32_t)(int16_t)g_4e31a2;
    if (count <= 0) {
        return 0;
    }

    int32_t x = (int32_t)(int16_t)(arg_2 & 0xffffu);
    int32_t y = (int32_t)(int16_t)(arg_2 >> 16);
    int32_t min_x = x - 0x1e0;
    int32_t max_x = x + 0x1e0;
    int32_t min_y = y - 0x1e0;
    int32_t max_y = y + 0x1e0;

    struct MapObject *rec = (struct MapObject *)(uintptr_t)g_4e31ec;
    for (int32_t i = 0; i < count; i++, rec++) {
        int32_t rx = (int32_t)rec->point_x;
        int32_t ry = (int32_t)rec->point_y;
        if (rx > min_x && rx < max_x && ry > min_y && ry < max_y) {
            int32_t army = (int32_t)((rec->object_id >> 26) & 7u) - 1;
            if (army != arg_1 && rec->field_0x01c > 0) {
                return 1;
            }
        }
    }

    return 0;
}

/* 0x4622d0 */
void AM_FASTCALL DispatchEvent_4622d0(int32_t kind, uint32_t id, uint32_t arg)
{
    AM_TRACE(0x4622d0);
    if (kind == 3) {
        StartPara_461cf0(arg);
        return;
    }

    if (kind == 2 && ((struct ObjUntyped *)(g_6a5634))->Army_IsOccupied_41ac10() != 0) {
        if (((struct ObjUntyped *)(g_6a5634))->Army_FindFirstItem_41b800() == 0)
            return;

        int32_t cell = ((int16_t)(arg >> 16) >> 4) * g_4e368c
                     + ((int16_t)arg >> 4);
#ifdef _MSC_VER
        int32_t found = Map_FindFirstCellInExpandingSquareRings(0, cell, 25, &ObjUntyped::Map_FindCell_Callback_NoChainHit_41adb0);
#else
        int32_t found = Map_FindFirstCellInExpandingSquareRings(0, cell, 25, (void *)0x41adb0);
#endif
        if (found == 0) {
            Obj696eac_AddWrappedTextForKey(0x1006, 100);
            return;
        }
        arg = ((struct ObjUntyped *)(found))->Grid_CellIndexToCenterXY();
    }

    g_6a5644 = kind;
    g_6a565c = 1;
    g_6a5640 = arg;
    g_6a5634 = id;
    g_6a5654 = 1;
    g_6a5650 = 1;

    int32_t roll = (int32_t)lib_rand() % 100;
    g_6a5660 = g_flipAllahMode == 2 || roll == 69;

    Audio_PlayBufferScaledByCategory1(0x40f, (int32_t)(intptr_t)((struct ObjUntyped *)(0))->Army_GetObj4490d0());
    if (((struct ObjUntyped *)(g_6a5634))->Army_IsOccupied_41ac10() != 0)
        Net_AppendMsg_Type1a(((struct ObjUntyped *)(g_6a5634))->Army_GetObj4490d0(), kind, arg);

    Armies_SetField2b4OnItemsNearPoint(g_6a5640);
}

/* 0x462410 */
uint32_t AM_FASTCALL Army_ConsumeKindCounterAndQueueEvent(int32_t arg_1, uint32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x462410);
    struct Army *army;

    if (arg_1 != 1 && ((struct ObjUntyped *)(arg_2))->Table4e31ec_HasEntryNearPoint(arg_3) != 0)
        return (uint32_t)-2;

    army = Army_Get(arg_2);
    switch (arg_1) {
    case 0:
        if (army->limit_level_state2 == 0)
            return (uint32_t)-1;
        ((struct ObjUntyped *)(arg_2))->Army_DecrementField_42d();
        break;
    case 1:
        if (army->limit_level_state4 == 0)
            return (uint32_t)-1;
        ((struct ObjUntyped *)(arg_2))->Army_DecrementField_42f();
        break;
    case 2:
        if (army->limit_level_state3 == 0)
            return (uint32_t)-1;
        ((struct ObjUntyped *)(arg_2))->Army_DecrementCounter_42e();
        break;
    }

    if (g_6a565c != 0) {
        struct QueuedEvent *entry;
        if ((int32_t)g_queuedEventCount > 30)
            return (uint32_t)-1;
        g_queuedEventCount++;
        entry = &((struct QueuedEvent *)a_6a54c0)[g_queuedEventCount];
        entry->arg = arg_3;
        entry->kind = arg_1;
        entry->id = arg_2;
        return 1;
    }

    DispatchEvent_4622d0(arg_1, arg_2, arg_3);
    return 1;
}

/* 0x462500 */
uint32_t ObjUntyped::Army_StoreGameField_462500(uint32_t arg_2, uint32_t arg_3)
{
    int32_t arg_1 = (int32_t)this;
    int32_t slot = 0;
    int32_t next;

    AM_TRACE(0x462500);
    for (;;) {
        if (slot != arg_1) {
            struct Army *army = Army_Get(slot);
            struct Obj4490d0 *obj = ((struct ObjUntyped *)(slot))->Army_GetObj4490d0();

            if (((struct ObjUntyped *)((const struct ObjHead *)obj))->ObjHead_4625f0(arg_2, arg_3) != 0U)
                Obj_StoreGameField44AndField4ByIndex_449a90(arg_1, obj);

            {
                int8_t count = (int8_t)army->deploy_count;
                int32_t i;
                for (i = 0; i < count; i++) {
                    struct ArmyItem *item = army->items[i];
                    if (((struct ObjUntyped *)((const struct ObjHead *)item))->ObjHead_4625f0(arg_2, arg_3) != 0U)
                        Obj_StoreGameField44AndField4ByIndex_449a90(arg_1, (struct Obj4490d0 *)item);
                }
            }

            {
                struct ArmyItem *item;
                for (item = army->items_begin; item < army->items_end; item++) {
                    if (((struct ObjUntyped *)((const struct ObjHead *)item))->ObjHead_4625f0(arg_2, arg_3) != 0U)
                        Obj_StoreGameField44AndField4ByIndex_449a90(arg_1, (struct Obj4490d0 *)item);
                }
            }
        }

        next = ((struct ObjUntyped *)(slot))->Army_FindNextWithFirstDwordSet();
        if (next >= 4)
            return (uint32_t)next;
        slot = next;
    }
}

/* 0x4625f0 */
uint32_t ObjUntyped::ObjHead_4625f0(uint32_t min_pos, uint32_t max_pos)
{
    const struct ObjHead * obj = (const struct ObjHead *)this;
    int16_t x;
    int16_t y;

    AM_TRACE(0x4625f0);
    x = obj->x_coord;
    if (x < (int16_t)(min_pos & 0xffffU)) {
        return 0U;
    }
    if (x > (int16_t)(max_pos & 0xffffU)) {
        return 0U;
    }
    y = obj->y;
    if (y < (int16_t)(min_pos >> 16)) {
        return 0U;
    }
    return (y <= (int16_t)(max_pos >> 16)) ? 1U : 0U;
}

/* 0x462630 */
uint32_t Player_ClearFlagBytesAndTable(void)
{
    AM_TRACE(0x462630);
    g_6a5948 = 2;
    *(uint8_t *)a_6a5920 = 0;
    *(uint8_t *)a_6a5948 = 0;
    *(uint8_t *)a_6a5a50 = 0;
    Player_ClearTableAndInit();
    return 0;
}

/* 0x462650 */
uint32_t FreeBuf6a5944AndReleaseGlobals(void)
{
    AM_TRACE(0x462650);
    PtrArray6a5a98_FreeAll();
    if (g_lobby != 0) {
        Arr6a4e40_FreeAll_45cbd0();
        lib_free((void *)g_lobby);
        g_lobby = 0;
    }
    Obj6a5458_ReleaseAllGlobals();
    return 0;
}
