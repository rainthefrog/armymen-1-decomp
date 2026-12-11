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
#include "army.h"

#include "hybrid/023_math.h"

#if defined(_MSC_VER)
#include <math.h>

#define x87_asin asin
#define x87_sin sin
#define x87_cos cos
#define __builtin_fabsl fabs
#else
#define X87_OP __attribute__((noinline, optimize("unsafe-math-optimizations", "no-math-errno")))

/* 0x413e70 */
static X87_OP long double x87_asin(long double x)
{
    if (!(x >= -1.0L && x <= 1.0L))
        return 0.0L;
    return __builtin_asinl(x);
}

static X87_OP long double x87_sin(long double x)
{
    return __builtin_sinl(x);
}

static X87_OP long double x87_cos(long double x)
{
    return __builtin_cosl(x);
}

#endif

/* 0x413e70 */
void Math_InitSinCosTables64(void)
{
    AM_TRACE(0x413e70);
    const int32_t points[9][2] = {
        {0, -512},    {-119, -498}, {-223, -461}, {-313, -406}, {-389, -334},
        {-445, -253}, {-483, -172}, {-504, -89},  {-512, 0},
    };
    const double unit = 1.0 / 512.0;
    const double pi = 3.1415926535;
    double *dx = (double *)a_4ea778;
    double *dy = (double *)a_4e9f78;
    int32_t *nearest = (int32_t *)a_4eaf78;
    double angle = 0.0;
    long double step = 0.0;
    int i, n;

    for (i = 0; i < 64; i++) {
        if (i % 8 == 0) {
            int k = i / 8;
            double x = (double)((long double)points[k][0] * unit);
            double y = (double)((long double)points[k][1] * unit);
            double next;

            dx[i] = x;
            dy[i] = y;
            angle = (double)(pi - x87_asin(-(long double)y));
            next = points[k + 1][1];
            step = (pi - x87_asin(-((long double)next * unit)) - angle) * 0.125L;
        } else {
            angle = (double)(step + angle);
            dx[i] = (double)x87_cos(angle);
            dy[i] = (double)-x87_sin(angle);
        }
    }

    dx[64] = -1.0;
    dy[64] = 0.0;
    for (i = 0; i < 63; i++) {
        dx[65 + i] = dx[63 - i];
        dy[65 + i] = -dy[63 - i];
    }

    dx[128] = 0.0;
    dy[128] = 1.0;
    for (i = 0; i < 63; i++) {
        dy[129 + i] = dy[127 - i];
        dx[129 + i] = -dx[127 - i];
    }

    dx[192] = -dx[64];
    dy[192] = dy[64];
    for (i = 0; i < 63; i++) {
        dx[193 + i] = dx[191 - i];
        dy[193 + i] = -dy[191 - i];
    }

    for (n = -100; n <= 100; n++) {
        long double target = (long double)n * 0.01;
        double best = 1.0;
        int32_t index = 0;

        for (i = 0; i <= 128; i++) {
            long double d = __builtin_fabsl(dy[i] - target);

            if (!(d >= best)) {
                best = (double)d;
                index = i;
            }
        }
        nearest[n + 100] = index;
    }
}

/* 0x414160 */
int32_t ObjUntyped::Math_Mod256_414160(void)
{
    int32_t v = (int32_t)this;
    AM_TRACE(0x414160);
    if (v >= 0x100)
        v -= (int32_t)(((uint32_t)v >> 8) << 8);
    if (v < 0)
        v += (int32_t)((((uint32_t)(0xff - v)) >> 8) << 8);
    return v;
}

/* 0x414190 */
int32_t AM_FASTCALL Math_AddThenMaskMagnitude0xff(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x414190);
    int32_t sum = arg_1 + arg_2;
    int32_t sign = sum >> 31;
    int32_t result = (sum ^ sign) - sign;
    result = result & 0xff;
    result = (result ^ sign) - sign;
    return result;
}

/* 0x4141b0 */
int32_t AM_FASTCALL Math_SubtractMod256(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x4141b0);
    int32_t eax = arg_1 - arg_2 + 0x100;
    int32_t edx = eax >> 31;
    eax = (eax ^ edx) - edx;
    eax = eax & 0xff;
    eax = (eax ^ edx) - edx;
    return eax;
}

/* 0x4141d0 */
uint32_t SpriteCatalog_LoadInvisibleAxcOnce(void)
{
    AM_TRACE(0x4141d0);
    if (g_4eb2a0 == 0) {
        ((struct ObjUntyped *)((int32_t)s_4b28e0))->DriveManager_ChdirDotThenPath();
        g_4eb2a0 = LoadAxsFile((char *)(s_4b28d0), 0);
        if (g_4eb2a0 != 0) {
            return CSpriteCatalog_SetupSlotsFromTable_Forward_4293f0(g_4eb2a0, (uint32_t)a_4b28c8);
        }
    }
    return 0;
}

/* 0x414210 */
uint32_t Global4eb2a0_ReleaseAndClear(void)
{
    AM_TRACE(0x414210);
    if (g_4eb2a0 != 0) {
        ((struct CSpriteCatalog *)((void *)g_4eb2a0))->SpriteCatalog_Release();
    }
    g_4eb2a0 = 0;
    return 0;
}

#define DIR_TWO_PI      6.283185307

#define DIR_HALF_PI     1.57079632675

#define DIR_INV_TWO_PI  0.15915494309644432

#define DIR_STEPS       256.0

/* 0x414230 */
uint32_t AM_FASTCALL Math_AngleBetweenShortPoints(const int16_t *from, const int16_t *to)
{
    AM_TRACE(0x414230);
    int32_t dx = to[0] - from[0];
    int32_t dy = to[1] - from[1];
    if (dx == 0 && dy == 0)
        return 0xffff;
    long double a = atan2l((long double)-dy, (long double)dx);
    if (a < 0.0L)
        a -= -DIR_TWO_PI;
    a -= DIR_HALF_PI;
    if (a < 0.0L)
        a -= -DIR_TWO_PI;
    a = a * DIR_INV_TWO_PI * DIR_STEPS - -0.5;
    if (!(a < DIR_STEPS))
        a = 0.0L;
    return (uint32_t)(int32_t)a;
}

/* 0x4142d0 */
void ObjE4::ObjE4_4142d0(void)
{
    struct ObjE4 * obj = this;
    const struct ObjE4SeqTable *table;
    const struct ObjE4Seq *seq;
    const struct ObjE4Frame *frame;
    const struct ObjE4Image *img;
    uint16_t pivot_x, pivot_y;

    AM_TRACE(0x4142d0);

    table = (const struct ObjE4SeqTable *)obj->seq_table;
    seq = table->sequence_entries->anim_seq;
    if (seq == NULL)
        return;

    frame = seq->frames;
    img = &seq->images[frame->image_index];
    pivot_x = (uint16_t)frame->x_pivot;
    pivot_y = (uint16_t)frame->y_pivot;

    obj->pivot_to_left = (int16_t)(pivot_x - (uint16_t)img->source_rect_left);
    obj->pivot_to_right = (int16_t)((uint16_t)img->image_width - pivot_x);
    obj->pivot_to_top = (int16_t)(pivot_y - (uint16_t)img->source_rect_top);
    obj->pivot_to_bottom = (int16_t)((uint16_t)img->image_height - pivot_y);
}

/* 0x414340 */
void AM_FASTCALL ObjE4_Init_414340(struct ObjE4 *obj, int32_t x, int32_t y, int16_t *header, int32_t start, int32_t row, int32_t mode)
{
    AM_TRACE(0x414340);
    obj->target_dir_index = (int16_t)row;
    obj->dir_index = (int16_t)row;
    obj->seq_table = header;
    obj->frame_index = 0;
    obj->frame_elapsed_ms = 0;
    ObjE4_SelectEntryById_414440(obj, (uint16_t)start);
    ObjE4_SetFieldDC_414990(obj, mode, 0);
    int32_t old = (int32_t)((uint16_t)obj->x | ((uint32_t)(uint16_t)obj->y << 16));
    obj->x = (int16_t)x;
    obj->previous_point = old;
    obj->y = (int16_t)y;
}

/* 0x4143b0 */
uint32_t AM_FASTCALL ObjE4_SetField80_4143b0(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x4143b0);
    struct NetConnection *obj = (struct NetConnection *)arg_1;
    obj->field_0x080 = arg_2;
    return 0;
}

/* 0x4143c0 */
uint32_t AM_FASTCALL Obj_SetField98PlusThousand_4143c0(struct Obj4490d0 *obj, uint32_t tag)
{
    AM_TRACE(0x4143c0);
    uint16_t old = obj->field_0x098_low;
    obj->field_0x09e = old;
    obj->field_0x098_low = (uint16_t)(tag + 0x3e8);
    return old;
}

/* 0x4143e0 */
uint32_t AM_FASTCALL ObjE4_SetField18KeepPrevInField1A_4143e0(struct ObjE4 *arg_1, uint32_t arg_2, uint16_t arg_3)
{
    AM_TRACE(0x4143e0);
    uint16_t previous = (uint16_t)arg_1->height;
    arg_1->height = (int16_t)arg_2;
    arg_1->previous_height = (int16_t)previous;
    arg_1->height_velocity = (int16_t)arg_3;
    return 0;
}

/* 0x414400 */
uint32_t AM_FASTCALL ObjE4_SetPointAndDir_414400(struct ObjE4 *obj, uint32_t x, uint16_t y, uint32_t facing)
{
    AM_TRACE(0x414400);

    int16_t cur;
    if (facing == 0xffffffffu) {
        cur = obj->dir_index;
    } else {
        cur = (int16_t)facing;
        obj->dir_index = cur;
    }
    obj->target_dir_index = cur;

    uint32_t prev_pos = obj->packed_point;
    obj->x = (int16_t)x;
    obj->y = (int16_t)y;
    obj->previous_point = (int32_t)prev_pos;

    return ObjE4_ForceRelinkGridCells_42d4e0(obj, 0);
}

/* 0x414440 */
void AM_FASTCALL ObjE4_SelectEntryById_414440(struct ObjE4 *obj, uint16_t id)
{
    struct ObjE4SeqTable *table;
    struct ObjE4SeqEntry *entries;
    struct ObjE4Seq *seq;
    int16_t count, i;
    uint32_t slot;

    AM_TRACE(0x414440);

    if (id == 0) {
        ObjE4_ClearBit0Chain_4147c0(obj, 1);
        return;
    }

    table = (struct ObjE4SeqTable *)obj->seq_table;
    count = table->entry_count;
    entries = table->sequence_entries;
    for (i = 0; i < count; i++) {
        if ((uint16_t)entries[i].entry_id == id) {
            obj->sequence_id = (int16_t)id;
            seq = entries[i].anim_seq;
            obj->restart_sequence_id = entries[i].next_id;
            break;
        }
    }
    if (i >= count) {
        obj->sequence_id = entries[0].entry_id;
        obj->restart_sequence_id = entries[0].next_id;
        seq = entries[0].anim_seq;
    }
    if (seq == NULL)
        seq = (struct ObjE4Seq *)(uintptr_t)g_4b28bc;

    obj->current_sequence = seq;
    obj->image_records = seq->images;

    slot = ((uint32_t)(uint16_t)obj->dir_index + (uint32_t)(int32_t)(seq->direction_step / 2)) & 0xff;
    obj->dir_slot = (int16_t)((int32_t)slot / (int32_t)seq->direction_step);

    obj->frame_array = seq->frames + (int32_t)obj->dir_slot * seq->frame_count;
    obj->current_image = obj->image_records + obj->frame_array[obj->frame_index].image_index;

    switch ((int8_t)obj->mode) {
    case -128:
        obj->speed = obj->saved_speed;
        break;
    case -1:
        obj->speed = (int16_t)-seq->direction_speed;
        break;
    case 0:
        obj->speed = 0;
        break;
    case 1:
        obj->speed = seq->direction_speed;
        break;
    default:
        break;
    }

    if (obj->field_0x00c_unit != NULL) {
        obj->field_0x00c_unit->flags_0x4_image_bit30_0x8_seq63_64 &= 0xf7;
        if (id == 63 || id == 64)
            obj->field_0x00c_unit->flags_0x4_image_bit30_0x8_seq63_64 |= 8;
    }
}

/* 0x414650 */
uint32_t AM_FASTCALL fn_414650(struct ObjE4 *obj, int16_t arg_2, int16_t arg_3)
{
    AM_TRACE(0x414650);
    obj->x = (int16_t)((uint16_t)obj->x + (uint16_t)arg_2);
    obj->y = (int16_t)((uint16_t)obj->y + (uint16_t)arg_3);
    return (uint32_t)(uint16_t)arg_3;
}

/* 0x414660 */
uint32_t AM_FASTCALL Obj_SetReturnSeqQuotient_414660(struct ObjE4 *obj, int32_t frame)
{
    int32_t len, slot;

    AM_TRACE(0x414660);
    if (frame == -1) {
        obj->target_dir_index = obj->dir_index;
        return (uint16_t)obj->dir_index;
    }
    len = obj->current_sequence->direction_step;
    obj->target_dir_index = (int16_t)frame;
    slot = ((len / 2 + frame) & 0xff) / len;
    if (obj->dir_slot == slot)
        obj->dir_index = (int16_t)frame;
    return (uint32_t)slot;
}

/* 0x4146c0 */
void AM_FASTCALL ObjE4_SetFieldA0_4146c0(void *p, int32_t v)
{
    AM_TRACE(0x4146c0);
    struct ObjE4 *obj = (struct ObjE4 *)(p);
    if (v == -1) {
        obj->target_dir_index = obj->dir_index;
        return;
    }
    obj->flags_linked_0x2 |= 0x10000000u;
    obj->target_dir_index = (int16_t)v;
}

/* 0x4146f0 */
void AM_FASTCALL ObjE4_ClearAndCreateObject_4146f0(int32_t ecx, int32_t edx, struct ObjE4 *obj, uint32_t arg)
{
    AM_TRACE(0x4146f0);
    memset(obj, 0, sizeof *obj);
    obj->callback_frame = -3;
    obj->sound_id = -1;
    CreateObject(ecx, edx, obj, arg);
    obj->next = NULL;
    obj->field_0x0d8 = 0;
}

/* 0x414740 */
uint32_t AM_FASTCALL ObjE4_LinkChildAndSetFlag2(struct ObjE4 *ecx, struct ObjE4 *edx)
{
    AM_TRACE(0x414740);
    edx->flags_linked_0x2 |= 2;
    ecx->next = edx;
    edx->field_0x0d8 = (int32_t)(uintptr_t)ecx;
    if (ecx->field_0x0d8 != 0)
        edx->field_0x0d8 = ecx->field_0x0d8;
    return edx->flags_linked_0x2;
}

#define OBJE4_FLAG_1    0x00000001u

#define OBJE4_FLAG_LAST 0x80000000u

/* 0x414770 */
void AM_FASTCALL ObjE4_SetFlag1Chain_414770(struct ObjE4 *obj, int32_t all)
{
    AM_TRACE(0x414770);
    for (;;) {
        if (obj->flags_linked_0x2 & OBJE4_FLAG_LAST) {
            obj->flags_linked_0x2 |= OBJE4_FLAG_1;
            return;
        }
        if (!(obj->flags_linked_0x2 & OBJE4_FLAG_1)) {
            obj->flags_linked_0x2 |= OBJE4_FLAG_1;
            obj->frame_start_ms = (int32_t)g_game->time_ms_a;
        }
        if (!all || obj->next == NULL)
            return;
        obj = obj->next;
        all = 1;
    }
}

/* 0x4147c0 */
void AM_FASTCALL ObjE4_ClearBit0Chain_4147c0(struct ObjE4 *obj, int32_t all)
{
    AM_TRACE(0x4147c0);
    for (;;) {
        obj->flags_linked_0x2 &= ~OBJE4_FLAG_1;
        ObjE4_ForceRelinkGridCells_42d4e0(obj, 0);
        if ((obj->flags_linked_0x2 & OBJE4_FLAG_LAST) || !all || obj->next == NULL)
            return;
        obj = obj->next;
        all = 1;
    }
}

/* 0x414810 */
void AM_FASTCALL ObjE4_SetField0C_414810(void *p, int32_t value)
{
    AM_TRACE(0x414810);
    struct ObjE4 *obj = (struct ObjE4 *)(p);
    obj->field_0x00c = value;
}

/* 0x414820 */
uint32_t AM_FASTCALL fn_414820(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x414820);
    int *esi = (int *)arg_1;
    int edx = arg_2;
    int eax = 0;
    if (esi[3] == edx) {
        eax = 1;
    }
    return (uint32_t)eax;
}

/* 0x414830 */
void AM_FASTCALL ObjE4_SetFrameCallback(struct ObjE4 *obj, AM_THISCALL void (*callback)(struct ObjE4 *), uint32_t a, uint32_t b)
{
    AM_TRACE(0x414830);
    *(void **)&obj->field_0x0d0 = (void *)callback;
    obj->callback_frame = (int16_t)a;
    obj->callback_sequence_id = (int16_t)b;
}

/* 0x414860 */
uint32_t ObjE4::ObjE4_ClearCC_D0_414860(void)
{
    struct ObjE4 * obj = this;
    AM_TRACE(0x414860);
    obj->field_0x0d0 = NULL;
    obj->callback_frame = 0;
    obj->callback_sequence_id = 0;
    return 0;
}

/* 0x414880 */
void AM_FASTCALL ObjE4_SetDirTarget_414880(struct ObjE4 *obj, int32_t a, int32_t b)
{
    AM_TRACE(0x414880);
    if (a != -1)
        obj->restart_sequence_id = (int16_t)a;
    if ((int16_t)b == -1) {
        obj->target_dir_index = obj->dir_index;
        return;
    }
    int32_t n = obj->current_sequence->direction_step;
    obj->target_dir_index = (int16_t)b;
    int32_t q = (int32_t)(((uint32_t)(n / 2) + (uint32_t)b) & 0xff) / n;
    if (obj->dir_slot == q)
        obj->dir_index = (int16_t)b;
}

/* 0x4148f0 */
void AM_FASTCALL Obj_SetField9eUnlessMinus1_4148f0(struct ObjE4 *obj, int32_t v)
{
    AM_TRACE(0x4148f0);
    if (v != -1)
        obj->restart_sequence_id = (int16_t)v;
}

/* 0x414900 */
void AM_FASTCALL ObjE4_SetField9E_414900(struct ObjE4 *obj, int32_t a, int32_t b)
{
    AM_TRACE(0x414900);
    if (a == -2)
        return;
    obj->restart_sequence_id = (a == -1) ? obj->sequence_id : (int16_t)a;
    if ((int16_t)b == -1) {
        obj->target_dir_index = obj->dir_index;
    } else {
        obj->dir_index = (int16_t)b;
        obj->target_dir_index = (int16_t)b;
    }
    obj->frame_index = 0;
    obj->frame_elapsed_ms = 0;
    ObjE4_SelectEntryById_414440(obj, (uint16_t)obj->restart_sequence_id);
}

/* 0x414970 */
uint32_t AM_FASTCALL fn_414970(int32_t arg_1, uint8_t arg_2, uint16_t arg_3)
{
    AM_TRACE(0x414970);
    struct Obj4490d0 *obj = (struct Obj4490d0 *)arg_1;
    obj->field_0x0dc_b0 = arg_2;
    obj->field_0x0a2 = arg_3;
    return arg_3;
}

/* 0x414990 */
void AM_FASTCALL ObjE4_SetFieldDC_414990(struct ObjE4 *obj, int32_t mode, int32_t value)
{
    AM_TRACE(0x414990);
    obj->mode = (uint8_t)mode;
    switch ((int16_t)mode) {
    case -128: obj->speed = (int16_t)value; break;
    case -1:   obj->speed = (int16_t)-obj->current_sequence->direction_speed; break;
    case 0:    obj->speed = 0; break;
    case 1:    obj->speed = obj->current_sequence->direction_speed; break;
    default:   break;
    }
    obj->saved_speed = obj->speed;
}

/* 0x414ac0 */
uint32_t fn_414ac0(void)
{
    AM_TRACE(0x414ac0);
    return 0;
}

#if defined(_MSC_VER)
#include <math.h>
#define __builtin_fabsf(value) fabs((double)(value))
#endif

/* 0x414ad0 */
uint32_t AM_FASTCALL Obj_AdvancePositionByVelocity(struct ObjE4 *obj, int32_t use_stamp, int32_t turn)
{
    AM_TRACE(0x414ad0);
    uint32_t elapsed = g_game->frame_delta_ms;
    uint32_t result;

    if (use_stamp != 0) {
        uint32_t stamp = obj->move_stamp_ms;
        if (stamp != 0) {
            uint32_t now = g_game->time_ms_a;
            if (stamp > now - elapsed && now > stamp)
                elapsed = now - stamp;
            else
                elapsed = 0;
        }
    }

    if (obj->flags_linked_0x2 & 1) {
        if (!(obj->flags_linked_0x2 & 2)) {
            int16_t dir = obj->dir_index;
            int16_t speed;

            if (turn != 0)
                dir = (int16_t)((struct ObjUntyped *)(dir + 0x80))->Math_Mod256_414160();

            speed = obj->speed;
            if (speed != 0 && elapsed != 0) {
                long double dist;
                int32_t step;

                if (obj->field_0x00c_unit != 0 &&
                    ((obj->field_0x00c_unit->object_id >> 22) & 0xf) == 3) {
                    dir = (int16_t)((dir + 4) / 8 * 8);
                    if (dir >= 0x100)
                        dir = 0;
                }

                dist = (long double)elapsed * speed * 0.001f;
                obj->move_distance = (int16_t)(int64_t)dist;

                {
                    long double x = g_4ea778_dir_dx[dir] * dist + obj->position_x;
                    obj->position_x = (float)x;
                    step = (int32_t)(int64_t)x;
                }
                obj->x += (int16_t)step;
                obj->upper_half = (int16_t)step;
                obj->position_x = (float)((long double)obj->position_x - step);

                {
                    long double y = dist * g_4e9f78_dir_dy[dir] + obj->y_fraction;
                    obj->y_fraction = (float)y;
                    step = (int32_t)(int64_t)y;
                }
                obj->y += (int16_t)step;
                obj->step_y = (int16_t)step;
                obj->y_fraction = (float)((long double)obj->y_fraction - step);
            }

            if (obj->height_velocity != 0 && elapsed != 0) {
                long double z = (long double)elapsed * obj->height_velocity * 0.001f + obj->height_fraction;
                int32_t step = (int32_t)(int64_t)z;
                obj->height += (int16_t)step;
                obj->height_fraction = (float)(z - step);
            }

            ((struct ObjE4 *)(obj))->ObjE4_ClampXYToRegionWithMargin32();
        } else {
            struct ObjE4 *base = obj->base_obj;
            struct ObjE4Frame *frame = &base->frame_array[base->frame_index];
            int16_t dx = frame->x_offset;
            int16_t dy = frame->y_offset;
            obj->x = (int16_t)(base->x + dx);
            obj->y = (int16_t)(base->y + dy);
        }
    }

    if (!(__builtin_fabsf(obj->position_x) >= 0.001))
        obj->field_0x0b8 = 0;
    if (!(__builtin_fabsf(obj->y_fraction) >= 0.001))
        obj->field_0x0bc = 0;

    result = ObjE4_ForceRelinkGridCells_42d4e0(obj, 0);
    if (obj->next != 0)
        result = Obj_AdvancePositionByVelocity(obj->next, use_stamp, 0);
    if (use_stamp != 0)
        obj->move_stamp_ms = 0;
    return result;
}

/* 0x414d20 */
uint32_t ObjE4::ObjChain_PositionFromParentFrameOffset(void)
{
    struct ObjE4 * obj = this;
    AM_TRACE(0x414d20);
    do {
        uint32_t flags = obj->flags_linked_0x2;
        if ((flags & 1U) != 0) {
            if ((flags & 2U) == 0) {
                ((struct ObjE4 *)(obj))->ObjE4_ClampXYToRegionWithMargin32();
            } else {
                struct ObjE4 *frame_obj =
                    (struct ObjE4 *)(uintptr_t)obj->field_0x0d8;
                struct ObjE4Frame *frame =
                    &frame_obj->frame_array[frame_obj->frame_index];
                union {
                    struct {
                        uint16_t x;
                        uint16_t y;
                    } words;
                    uint32_t packed;
                } offset;
                offset.words.x = (uint16_t)frame->x_offset;
                offset.words.y = (uint16_t)frame->y_offset;
                obj->x = (int16_t)(
                    (uint16_t)frame_obj->x + offset.words.x);
                obj->y = (int16_t)(
                    (uint16_t)frame_obj->y + offset.words.y);
            }
        }
        ObjE4_ForceRelinkGridCells_42d4e0(obj, 0);
        obj = obj->next;
    } while (obj != NULL);
    return 0;
}

/* 0x414d90 */
uint32_t AM_FASTCALL ObjE4_AdvanceFrame_414d90(struct ObjE4 *obj, int32_t sequence_id, int16_t row, uint32_t unused)
{
    const struct ObjE4SeqTable *table;
    const struct ObjE4SeqEntry *entries;
    struct ObjE4Seq *seq;
    struct ObjE4Frame *frames;
    int32_t lookup_id;
    int32_t count;
    int32_t index;
    int16_t frame;
    int16_t slot;
    uint32_t result = 0;

    AM_TRACE(0x414d90);
    (void)unused;
    lookup_id = sequence_id;
    if (sequence_id == -1)
        lookup_id = obj->sequence_id;
    if (row == -1)
        row = obj->dir_index;

    frames = obj->frame_array;
    seq = obj->current_sequence;
    obj->field_0x0b6 = frames->duration;
    frame = obj->frame_index;
    slot = (int16_t)((((int32_t)seq->direction_step / 2 + (int32_t)row) & 0xff) /
                     (int32_t)seq->direction_step);
    if (obj->dir_slot == slot)
        obj->dir_index = row;

    if (g_game->time_ms_a <
        (uint32_t)((int32_t)frames[frame].duration + obj->frame_start_ms))
        return 0;

    frame++;
    if (frame < seq->frame_count) {
        obj->frame_index = frame;
    } else if (obj->restart_sequence_id != -2) {
        table = (const struct ObjE4SeqTable *)obj->seq_table;
        count = table->entry_count;
        entries = table->sequence_entries;
        for (index = 0; index < count; index++) {
            if (entries[index].entry_id == lookup_id) {
                seq = entries[index].anim_seq;
                break;
            }
        }
        if (index >= count)
            seq = entries[0].anim_seq;
        if (seq == NULL)
            seq = (struct ObjE4Seq *)g_4b28bc;
        obj->current_sequence = seq;
        obj->frame_index = 0;
        obj->frame_elapsed_ms = 0;
        obj->speed = seq->direction_speed;
        obj->dir_index = row;
        result = 1;
        slot = (int16_t)((((int32_t)seq->direction_step / 2 + (int32_t)row) & 0xff) /
                         (int32_t)seq->direction_step);
        obj->dir_slot = slot;
        frames = &seq->frames[(int32_t)seq->frame_count * (int32_t)slot];
        obj->frame_array = frames;
        obj->field_0x0b6 = frames->duration;
    }

    if (obj->speed == 0) {
        obj->field_0x0b8 = 0;
        obj->field_0x0bc = 0;
    }
    return result;
}

#ifdef _MSC_VER
#include <float.h>
#define __builtin_isfinite(value) _finite((double)(value))
#endif

/* 0x414f50 */
uint32_t AM_FASTCALL Obj_ComputeProjectedPosition(struct ObjE4 *obj, uint32_t dir, int32_t speed)
{
    AM_TRACE(0x414f50);
    int16_t angle = (int16_t)(uint16_t)dir;
    if ((uint16_t)dir == 0xffffu)
        angle = obj->dir_index;

    long double dist = (long double)(uint64_t)g_game->frame_delta_ms;
    dist = dist * (long double)speed;
    dist = dist * (long double)(*(float *)&g_4a08b8);

    long double projected_x = (long double)g_4ea778_dir_dx[angle] * dist
                              + (long double)obj->position_x;
    int16_t x = __builtin_isfinite(projected_x)
                    ? (int16_t)(int64_t)projected_x : 0;
    x = (int16_t)(x + obj->x);
    long double projected_y = (long double)g_4e9f78_dir_dy[angle] * dist
                              + (long double)obj->y_fraction;
    int16_t y = __builtin_isfinite(projected_y)
                    ? (int16_t)(int64_t)projected_y : 0;
    y = (int16_t)(y + obj->y);
    return (uint32_t)(uint16_t)x | ((uint32_t)(uint16_t)y << 16);
}

#ifdef _MSC_VER
#undef __builtin_isfinite
#endif

/* 0x414ff0 */
uint64_t AM_FASTCALL ObjE4_AccumulateDirDelta_414ff0(struct ObjE4 *obj, int32_t sequence_id, int32_t row, int32_t mode)
{
    AM_TRACE(0x414ff0);

    struct ObjE4 copy;
    uint32_t delta;
    int32_t done = 0;
    int32_t steps = 0;
    int32_t speed;
    float scale;
    uint32_t x_int, y_int;

    delta = g_game->frame_delta_ms;
    copy = *obj;
    while (!(fabs(copy.position_x) >= 1.0)) {
        if (fabs(copy.y_fraction) >= 1.0 || done)
            break;
        fn_414d90_original(&copy, sequence_id, row, (uint32_t)mode);
        if (mode == 1) {
            delta += (uint32_t)(((int32_t)copy.current_sequence->frame_count - (int32_t)copy.frame_index) *
                                (int32_t)copy.field_0x0b6);
            done = 1;
        }
        speed = copy.current_sequence->direction_speed;
        if (speed != 0) {
            scale = (float)((double)delta * (double)speed * (double)0.001f);
            copy.position_x =
                (float)(g_4ea778_dir_dx[copy.dir_index] * (double)scale + (double)copy.position_x);
            copy.y_fraction =
                (float)(g_4e9f78_dir_dy[copy.dir_index] * (double)scale + (double)copy.y_fraction);
        }
        if ((copy.position_x == 0.0f || copy.position_x != copy.position_x) &&
            (copy.y_fraction == 0.0f || copy.y_fraction != copy.y_fraction))
            done = 1;
        copy.frame_start_ms = 0;
        steps++;
        if (steps > 8)
            done = 1;
    }
    x_int = (uint32_t)(int64_t)copy.position_x;
    y_int = (uint32_t)(int64_t)copy.y_fraction;
    {
        union { uint64_t whole; uint32_t part[2]; } r;
        r.part[0] = x_int;
        r.part[1] = y_int;
        return r.whole;
    }
}

/* 0x4151a0 */
uint32_t ObjE4::ObjChain_PlaceChildrenAtOwnFrameOffset(void)
{
    struct ObjE4 * obj = this;
    AM_TRACE(0x4151a0);
    int32_t idx = obj->frame_index;
    struct ObjE4Frame *frame = &obj->frame_array[idx];
    struct ObjE4 *child = obj->next;
    int16_t ox = frame->x_offset;
    int16_t oy = frame->y_offset;
    uint32_t result = (uint32_t)(idx * 3);

    while (child != NULL) {
        child->x = (int16_t)(ox + obj->x);
        child->y = (int16_t)(oy + obj->y);
        result = ObjE4_ForceRelinkGridCells_42d4e0(child, 0);
        child = child->next;
    }

    return result;
}

/* 0x415200 */
void ObjE4::ObjChain_AdvanceAnimFrames_415200(void)
{
    struct ObjE4 * obj = this;
    AM_TRACE(0x415200);
    do {
        uint32_t now = g_game->time_ms_a;
        uint32_t flags = obj->flags_linked_0x2;
        if ((flags & OBJE4_FLAG_1) != 0) {
            int16_t state = obj->sequence_id;
            if (state >= 1000) {
                if (state == 1000) {
                    ObjE4_SelectEntryById_414440(obj, (uint16_t)obj->restart_sequence_id);
                    if (obj->sound_id != -1)
                        ((struct ObjUntyped *)(obj->sound_id))->Audio_StartEntryById();
                } else {
                    obj->sequence_id = (int16_t)(state - 1);
                }
            } else {
                int16_t frame = obj->frame_index;
                struct ObjE4Seq *seq = obj->current_sequence;
                struct ObjE4Frame *frames = obj->frame_array;
                obj->previous_point = (int32_t)obj->packed_point;
                obj->previous_height = obj->height;
                if ((flags & 0x10000000u) != 0) {
                    int16_t angle = obj->target_dir_index;
                    int32_t n;
                    int16_t row;
                    obj->flags_linked_0x2 = flags & ~0x10000000u;
                    obj->dir_index = angle;
                    n = seq->direction_step;
                    row = (int16_t)((int32_t)(((uint32_t)(n / 2) + (uint32_t)(int32_t)angle) & 0xffu) / n);
                    obj->dir_slot = row;
                    frames = seq->frames + (int32_t)seq->frame_count * (int32_t)row;
                    obj->frame_array = frames;
                    obj->current_image = &obj->image_records[frames[frame].image_index];
                }
                if (now >= (uint32_t)(int32_t)frames[frame].duration + (uint32_t)obj->frame_start_ms) {
                    if (obj->field_0x0d0 != NULL && obj->callback_sequence_id == obj->sequence_id &&
                        (obj->callback_frame == frame || seq->callback_frame == frame))
                        (((struct ObjE4 *)(obj))->*(obj->field_0x0d0))();
                    frame = (int16_t)(frame + 1);
                    obj->frame_start_ms = (int32_t)now;
                    if (frame < seq->frame_count) {
                        obj->frame_index = frame;
                        obj->current_image = &obj->image_records[frames[frame].image_index];
                    } else {
                        if (obj->sound_id != -1) {
                            obj->sound_id = -1;
                            g_6918e4--;
                        }
                        obj->dir_index = obj->target_dir_index;
                        if (obj->restart_sequence_id == -2) {
                            obj->frame_elapsed_ms = (int16_t)(obj->frame_elapsed_ms + (int16_t)g_game->frame_delta_ms);
                        } else {
                            obj->frame_index = 0;
                            obj->frame_elapsed_ms = 0;
                            ObjE4_SelectEntryById_414440(obj, (uint16_t)obj->restart_sequence_id);
                        }
                    }
                }
            }
            if (obj->speed == 0) {
                obj->field_0x0b8 = 0;
                obj->field_0x0bc = 0;
            }
        }
        obj = obj->next;
    } while (obj != NULL);
}

/* 0x415400 */
uint32_t ObjE4::Obj413050_DrawLinkedChain(void)
{
    struct ObjE4 * node = this;
    struct ObjE4 *current = node;

    AM_TRACE(0x415400);
    while (current != NULL) {
        if ((current->flags_linked_0x2 & 1u) != 0u) {
            struct Image *obj = (struct Image *)current->current_image;
            int16_t x = current->x;
            int16_t y = current->y;
            struct ObjE4Frame *frame;

            obj->remap_table = (const uint8_t *)(uintptr_t)current->field_0x008;
            if ((current->flags_linked_0x2 & 0x20000000u) == 0u) {
                x = (int16_t)((uint16_t)x - g_4e2fb4);
                y = (int16_t)((uint16_t)y - g_4e2fb6);
            }

            frame = &current->frame_array[(int32_t)current->frame_index];
            obj->field_0x028 = frame->x_pivot;
            obj->field_0x02a = frame->y_pivot;
            Obj413050_Draw(obj, (int32_t)x, (int32_t)y);
        }
        current = current->next;
    }
    return 0;
}

/* 0x4154b0 */
void AM_FASTCALL ObjE4_SetField8_4154b0(struct ObjE4 *obj, uint32_t value)
{
    AM_TRACE(0x4154b0);
    obj->field_0x008 = value;
}

/* 0x4154c0 */
uint32_t ObjE4::Obj413050_DrawLinkedList_4154c0(void)
{
    struct ObjE4 * obj = this;
    AM_TRACE(0x4154c0);
    uint32_t result = obj->flags_linked_0x2;
    int32_t follow = (result & 0x80000000U) == 0;

    while (obj != NULL) {
        uint32_t flags = obj->flags_linked_0x2;

        if ((flags & 0x40000000U) == 0 && (flags & 1U) != 0) {
            struct Image *image = (struct Image *)(obj->current_image);
            uint16_t packed_x = (uint16_t)obj->x;
            uint16_t packed_y = (uint16_t)obj->y;
            int16_t x = (int16_t)(packed_x - g_4e2fb4);
            int16_t y = (int16_t)(packed_y - g_4e2fb6);

            image->remap_table = (const uint8_t *)(uintptr_t)obj->field_0x008;

            if (follow) {
                struct ObjE4Frame *frame = &obj->frame_array[obj->frame_index];
                image->field_0x028 = frame->x_pivot;
                image->field_0x02a = frame->y_pivot;
            }

            Obj413050_Draw(image, (int32_t)x, (int32_t)y - (int32_t)obj->height);
            result = (result & ~0xffU) | g_4eb29c;
            if (g_4eb29c != 0)
                result = Gfx_PutPixelClipped((const POINTS *)&obj->x, 0xff00);
        }

        obj = follow ? obj->next : NULL;
    }

    return result;
}

/* 0x4155b0 */
uint32_t ObjUntyped::ObjE4_ClearBit0ChainThenReleaseEntryArray(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4155b0);
    struct ObjE4 *obj = (struct ObjE4 *)arg_1;
    ObjE4_ClearBit0Chain_4147c0(obj, 1);
    return ((struct ObjE4 *)(arg_1))->Obj_ReleaseEntryArrayAndFree_42d420();
}

/* 0x4155d0 */
uint32_t ObjE4::ObjE4_ClampXYToRegionWithMargin32(void)
{
    struct ObjE4 * obj = this;
    struct ObjE4Image *img;
    int32_t right_bound;
    int16_t bottom_bound;
    int32_t changed;

    AM_TRACE(0x4155d0);
    right_bound = (int32_t)g_4e2fc0 - 0x20;
    bottom_bound = (int16_t)((uint16_t)g_4e2fc2 - 0x20U);
    img = obj->current_image;
    changed = 0;

    if (img != NULL) {
        int32_t dx;
        dx = (int32_t)obj->x - (int32_t)img->hotspot_x;
        int32_t dy;
        dy = (int32_t)obj->y - (int32_t)img->hotspot_y;

        if (dx < 0x20) {
            obj->x = 0;
            changed = 1;
        } else {
            dx += img->image_width;
            if (dx > (int32_t)(int16_t)right_bound) {
                obj->x = (int16_t)((uint16_t)right_bound -
                    (uint16_t)img->image_width);
            } else {
                goto	check_y;
            }
            changed = 1;
        }

check_y:
        if (dy < 0x20) {
            obj->y = 0;
        } else {
            dy += (int32_t)(int16_t)img->image_height;
            if (dy > (int32_t)bottom_bound) {
                obj->y = (int16_t)((uint16_t)bottom_bound -
                    (uint16_t)img->image_height);
                changed = 1;
            } else {
                goto	done;
            }
        }
        changed = 1;
    } else {
        if (obj->x < 0x20) {
            obj->x = 0x20;
            changed = 1;
        }
        if (obj->y < 0x20) {
            obj->y = 0x20;
            changed = 1;
        }
        if (obj->x > (int16_t)right_bound) {
            obj->x = (int16_t)right_bound;
            changed = 1;
        }
        if (obj->y > bottom_bound) {
            obj->y = bottom_bound;
            changed = 1;
        }
    }

done:
    if (changed != 0) {
        uint32_t flags;
        flags = obj->flags_linked_0x2;
        if ((flags & 0x80000000U) != 0) {
            obj->flags_linked_0x2 = flags & ~1U;
        } else if ((flags & 1U) != 0) {
            ObjE4_SetField9E_414900(obj, 0, -1);
        }
    }
    return 0;
}

/* 0x4156c0 */
uint32_t AM_FASTCALL fn_4156c0(void *arg_1, void *arg_2)
{
    AM_TRACE(0x4156c0);

    struct Point16 *src = (struct Point16 *)arg_1;
    struct Point16 *dst = (struct Point16 *)arg_2;

    dst->x = src->x - g_4e2fb4;
    dst->y = src->y - g_4e2fb6;

    return Point16_SetXToMinus1IfOutsideRect(arg_2, a_4e2fc4);
}

/* 0x4156f0 */
int32_t AM_FASTCALL fn_4156f0(struct ObjE4 *obj, int32_t sequence_id, int16_t row, int16_t frame)
{
    const struct ObjE4SeqTable *table;
    const struct ObjE4SeqEntry *entries;
    const struct ObjE4Seq *seq;
    const struct ObjE4Frame *frames;
    int16_t count;
    int16_t index;
    int32_t lookup_id;
    int32_t quotient;
    int32_t frame_index;

    AM_TRACE(0x4156f0);
    if ((obj->flags_linked_0x2 & 1) == 0 || sequence_id == 0)
        return 0;

    lookup_id = sequence_id;
    if (lookup_id == -1)
        lookup_id = obj->sequence_id;
    if (row == -1)
        row = obj->dir_index;

    table = (const struct ObjE4SeqTable *)obj->seq_table;
    count = table->entry_count;
    entries = table->sequence_entries;
    index = 0;
    seq = NULL;
    while (index < count) {
        if (entries[index].entry_id == lookup_id) {
            seq = entries[index].anim_seq;
            break;
        }
        index++;
    }
    if (index >= count || seq == NULL)
        seq = (const struct ObjE4Seq *)g_4b28bc;

    if (row == -3 || row == -2 || row == -1) {
        frame = obj->frame_index;
        obj->frame_index = (int16_t)(frame + 1);
    }

    quotient = ((int32_t)seq->direction_step -
                ((int32_t)seq->direction_step >> 31)) / 2;
    quotient += (int32_t)row;
    quotient = (quotient & 0xff) / (int32_t)seq->direction_step;
    frame_index = (int32_t)seq->frame_count * quotient + (int32_t)frame;
    frames = seq->frames;
    return (int32_t)((uintptr_t)seq->images +
                     (int32_t)frames[frame_index].image_index * 72);
}
