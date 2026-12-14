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
#include "army.h"

#include <math.h>

#define x87_asin asin
#define x87_sin sin
#define x87_cos cos
#define __builtin_fabsl fabs

/* 0x413e70 */
void Math_BuildDirectionTables(void)
{
    const int32_t points[9][2] = {
        {0, -512},    {-119, -498}, {-223, -461}, {-313, -406}, {-389, -334},
        {-445, -253}, {-483, -172}, {-504, -89},  {-512, 0},
    };
    const double component_scale = 1.0 / 512.0;
    const double half_turn_radians = 3.1415926535;
    double *direction_x = (double *)g_directionXStorage;
    double *direction_y = (double *)g_directionYStorage;
    int32_t *angle_by_y = (int32_t *)g_angleByYPercent;
    double interpolated_angle = 0.0;
    long double step = 0.0;
    int i, n;

    for (i = 0; i < 64; i++) {
        if (i % 8 == 0) {
            int anchor_index = i / 8;
            double anchor_x = (double)((long double)points[anchor_index][0] * component_scale);
            double anchor_y = (double)((long double)points[anchor_index][1] * component_scale);
            double next_y;

            direction_x[i] = anchor_x;
            direction_y[i] = anchor_y;
            interpolated_angle = (double)(half_turn_radians - x87_asin(-(long double)anchor_y));
            next_y = points[anchor_index + 1][1];
            step = (half_turn_radians - x87_asin(-((long double)next_y * component_scale)) - interpolated_angle) * 0.125L;
        } else {
            interpolated_angle = (double)(step + interpolated_angle);
            direction_x[i] = (double)x87_cos(interpolated_angle);
            direction_y[i] = (double)-x87_sin(interpolated_angle);
        }
    }

    direction_x[64] = -1.0;
    direction_y[64] = 0.0;
    for (i = 0; i < 63; i++) {
        direction_x[65 + i] = direction_x[63 - i];
        direction_y[65 + i] = -direction_y[63 - i];
    }

    direction_x[128] = 0.0;
    direction_y[128] = 1.0;
    for (i = 0; i < 63; i++) {
        direction_y[129 + i] = direction_y[127 - i];
        direction_x[129 + i] = -direction_x[127 - i];
    }

    direction_x[192] = -direction_x[64];
    direction_y[192] = direction_y[64];
    for (i = 0; i < 63; i++) {
        direction_x[193 + i] = direction_x[191 - i];
        direction_y[193 + i] = -direction_y[191 - i];
    }

    for (n = -100; n <= 100; n++) {
        long double target = (long double)n * 0.01;
        double nearest_error = 1.0;
        int32_t nearest_angle = 0;

        for (i = 0; i <= 128; i++) {
            long double d = __builtin_fabsl(direction_y[i] - target);

            if (!(d >= nearest_error)) {
                nearest_error = (double)d;
                nearest_angle = i;
            }
        }
        angle_by_y[n + 100] = nearest_angle;
    }
}

/* 0x414160 */
int32_t ObjUntyped::Math_WrapAngle(void)
{
    int32_t angle = (int32_t)this;
    if (angle >= 0x100)
        angle -= (int32_t)(((uint32_t)angle >> 8) << 8);
    if (angle < 0)
        angle += (int32_t)((((uint32_t)(0xff - angle)) >> 8) << 8);
    return angle;
}

/* 0x414190 */
int32_t AM_FASTCALL Math_AddSignedRemainder(int32_t left_addend, int32_t right_addend)
{
    int32_t signed_sum = left_addend + right_addend;
    int32_t sign_mask = signed_sum >> 31;
    int32_t signed_remainder = (signed_sum ^ sign_mask) - sign_mask;
    signed_remainder = signed_remainder & 0xff;
    signed_remainder = (signed_remainder ^ sign_mask) - sign_mask;
    return signed_remainder;
}

/* 0x4141b0 */
int32_t AM_FASTCALL Math_SubtractWrappedAngles(int32_t left_angle, int32_t right_angle)
{
    int32_t angle_difference = left_angle - right_angle + 0x100;
    int32_t sign_mask = angle_difference >> 31;
    angle_difference = (angle_difference ^ sign_mask) - sign_mask;
    angle_difference = angle_difference & 0xff;
    angle_difference = (angle_difference ^ sign_mask) - sign_mask;
    return angle_difference;
}

/* 0x4141d0 */
uint32_t SpriteCatalog_LoadInvisibleCatalog(void)
{
    if (g_invisibleCatalog == 0) {
        ((struct ObjUntyped *)((int32_t)g_flashAssetPath))->DriveManager_ChdirDotThenPath();
        g_invisibleCatalog = SpriteCatalog_LoadFile((char *)(g_invisibleCatalogFilename), 0);
        if (g_invisibleCatalog != 0) {
            return CSpriteCatalog_ForwardSlotBuild(g_invisibleCatalog, (uint32_t)g_invisibleCatalogSlots);
        }
    }
    return 0;
}

/* 0x414210 */
uint32_t SpriteCatalog_ReleaseInvisibleCatalog(void)
{
    if (g_invisibleCatalog != 0) {
        ((struct CSpriteCatalog *)((void *)g_invisibleCatalog))->SpriteCatalog_Release();
    }
    g_invisibleCatalog = 0;
    return 0;
}

#define DIR_TWO_PI      6.283185307

#define DIR_HALF_PI     1.57079632675

#define DIR_INV_TWO_PI  0.15915494309644432

#define DIR_STEPS       256.0

/* 0x414230 */
uint32_t AM_FASTCALL Math_GetPointAngle(const int16_t *source_point, const int16_t *target_point)
{
    int32_t x_delta = target_point[0] - source_point[0];
    int32_t y_delta = target_point[1] - source_point[1];
    if (x_delta == 0 && y_delta == 0)
        return 0xffff;
    long double a = atan2l((long double)-y_delta, (long double)x_delta);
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
void Sprite::ComputePivotExtents(void)
{
    struct Sprite * sprite = this;
    const struct AnimationSequenceTable *table;
    const struct AnimationSequence *first_sequence;
    const struct AnimationFrame *first_frame;
    const struct ObjectSpriteImage *frame_image;
    uint16_t pivot_x, pivot_y;

    table = (const struct AnimationSequenceTable *)sprite->sequence_table;
    first_sequence = table->entries->sequence;
    if (first_sequence == NULL)
        return;

    first_frame = first_sequence->frames;
    frame_image = &first_sequence->images[first_frame->image_index];
    pivot_x = (uint16_t)first_frame->x_pivot;
    pivot_y = (uint16_t)first_frame->y_pivot;

    sprite->pivot_to_left = (int16_t)(pivot_x - (uint16_t)frame_image->source_rect_left);
    sprite->pivot_to_right = (int16_t)((uint16_t)frame_image->width - pivot_x);
    sprite->pivot_to_top = (int16_t)(pivot_y - (uint16_t)frame_image->source_rect_top);
    sprite->pivot_to_bottom = (int16_t)((uint16_t)frame_image->height - pivot_y);
}

/* 0x414340 */
void AM_FASTCALL Sprite_InitSequenceAndPosition(struct Sprite *sprite, int32_t position_x, int32_t position_y, int16_t *header, int32_t initial_sequence_id, int32_t initial_angle, int32_t speed_mode)
{
    sprite->target_angle = (int16_t)initial_angle;
    sprite->direction_index = (int16_t)initial_angle;
    sprite->sequence_table = header;
    sprite->frame_index = 0;
    sprite->frame_elapsed_ms = 0;
    Sprite_SelectSequence(sprite, (uint16_t)initial_sequence_id);
    Sprite_SetSpeedMode(sprite, speed_mode, 0);
    int32_t old = (int32_t)((uint16_t)sprite->x | ((uint32_t)(uint16_t)sprite->y << 16));
    sprite->x = (int16_t)position_x;
    sprite->previous_point = old;
    sprite->y = (int16_t)position_y;
}

/* 0x4143b0 */
uint32_t AM_FASTCALL Sprite_SetAnimationTable(int32_t connection, uint32_t value)
{
    struct NetConnection *obj = (struct NetConnection *)connection;
    obj->stored_dword = value;
    return 0;
}

/* 0x4143c0 */
uint32_t AM_FASTCALL Object_SetBiasedTag(struct Sarge *object, uint32_t unbiased_tag)
{
    uint16_t previous_tag = object->biased_tag;
    object->previous_biased_tag = previous_tag;
    object->biased_tag = (uint16_t)(unbiased_tag + 0x3e8);
    return previous_tag;
}

/* 0x4143e0 */
uint32_t AM_FASTCALL Sprite_SetHeightAndVelocity(struct Sprite *sprite, uint32_t height, uint16_t height_velocity)
{
    uint16_t previous = (uint16_t)sprite->height;
    sprite->height = (int16_t)height;
    sprite->previous_height = (int16_t)previous;
    sprite->height_velocity = (int16_t)height_velocity;
    return 0;
}

/* 0x414400 */
uint32_t AM_FASTCALL Sprite_SetPositionAndAngle(struct Sprite *sprite, uint32_t position_x, uint16_t position_y, uint32_t requested_angle)
{

    int16_t effective_angle;
    if (requested_angle == 0xffffffffu) {
        effective_angle = sprite->direction_index;
    } else {
        effective_angle = (int16_t)requested_angle;
        sprite->direction_index = effective_angle;
    }
    sprite->target_angle = effective_angle;

    uint32_t prev_pos = sprite->packed_point;
    sprite->x = (int16_t)position_x;
    sprite->y = (int16_t)position_y;
    sprite->previous_point = (int32_t)prev_pos;

    return Sprite_ForceRelinkCells(sprite, 0);
}

/* 0x414440 */
void AM_FASTCALL Sprite_SelectSequence(struct Sprite *sprite, uint16_t id)
{
    struct AnimationSequenceTable *table;
    struct AnimationSequenceEntry *entries;
    struct AnimationSequence *seq;
    int16_t count, i;
    uint32_t rounded_angle;

    if (id == 0) {
        Sprite_DeactivateChain(sprite, 1);
        return;
    }

    table = (struct AnimationSequenceTable *)sprite->sequence_table;
    count = table->entry_count;
    entries = table->entries;
    for (i = 0; i < count; i++) {
        if ((uint16_t)entries[i].sequence_id == id) {
            sprite->sequence_id = (int16_t)id;
            seq = entries[i].sequence;
            sprite->next_sequence_id = entries[i].next_sequence_id;
            break;
        }
    }
    if (i >= count) {
        sprite->sequence_id = entries[0].sequence_id;
        sprite->next_sequence_id = entries[0].next_sequence_id;
        seq = entries[0].sequence;
    }
    if (seq == NULL)
        seq = (struct AnimationSequence *)(uintptr_t)g_fallbackSequence;

    sprite->current_sequence = seq;
    sprite->images = seq->images;

    rounded_angle = ((uint32_t)(uint16_t)sprite->direction_index + (uint32_t)(int32_t)(seq->angle_step / 2)) & 0xff;
    sprite->direction_slot = (int16_t)((int32_t)rounded_angle / (int32_t)seq->angle_step);

    sprite->frames = seq->frames + (int32_t)sprite->direction_slot * seq->frame_count;
    sprite->current_image = sprite->images + sprite->frames[sprite->frame_index].image_index;

    switch ((int8_t)sprite->speed_mode) {
    case -128:
        sprite->speed = sprite->saved_speed;
        break;
    case -1:
        sprite->speed = (int16_t)-seq->speed;
        break;
    case 0:
        sprite->speed = 0;
        break;
    case 1:
        sprite->speed = seq->speed;
        break;
    default:
        break;
    }

    if (sprite->unit != NULL) {
        sprite->unit->flags_0x4_image_bit30_0x8_seq63_64 &= 0xf7;
        if (id == 63 || id == 64)
            sprite->unit->flags_0x4_image_bit30_0x8_seq63_64 |= 8;
    }
}

/* 0x414650 */
uint32_t AM_FASTCALL Sprite_OffsetPosition(struct Sprite *sprite, int16_t x_offset, int16_t y_offset)
{
    sprite->x = (int16_t)((uint16_t)sprite->x + (uint16_t)x_offset);
    sprite->y = (int16_t)((uint16_t)sprite->y + (uint16_t)y_offset);
    return (uint32_t)(uint16_t)y_offset;
}

/* 0x414660 */
uint32_t AM_FASTCALL Sprite_SetTargetAngleAndGetSlot(struct Sprite *sprite, int32_t frame)
{
    int32_t len, slot;

    if (frame == -1) {
        sprite->target_angle = sprite->direction_index;
        return (uint16_t)sprite->direction_index;
    }
    len = sprite->current_sequence->angle_step;
    sprite->target_angle = (int16_t)frame;
    slot = ((len / 2 + frame) & 0xff) / len;
    if (sprite->direction_slot == slot)
        sprite->direction_index = (int16_t)frame;
    return (uint32_t)slot;
}

/* 0x4146c0 */
void AM_FASTCALL Sprite_QueueTargetAngle(void *sprite_pointer, int32_t v)
{
    struct Sprite *obj = (struct Sprite *)(sprite_pointer);
    if (v == -1) {
        obj->target_angle = obj->direction_index;
        return;
    }
    obj->flags |= 0x10000000u;
    obj->target_angle = (int16_t)v;
}

/* 0x4146f0 */
void AM_FASTCALL Sprite_CreateObject(int32_t ecx, int32_t edx, struct Sprite *sprite, uint32_t arg)
{
    memset(sprite, 0, sizeof *sprite);
    sprite->callback_frame = -3;
    sprite->sound_handle = -1;
    Sprite_AllocateCellLinks(ecx, edx, sprite, arg);
    sprite->next = NULL;
    sprite->chain_root = 0;
}

/* 0x414740 */
uint32_t AM_FASTCALL Sprite_LinkChild(struct Sprite *parent, struct Sprite *child)
{
    child->flags |= 2;
    parent->next = child;
    child->chain_root = (int32_t)(uintptr_t)parent;
    if (parent->chain_root != 0)
        child->chain_root = parent->chain_root;
    return child->flags;
}

#define OBJE4_FLAG_1    0x00000001u

#define OBJE4_FLAG_LAST 0x80000000u

/* 0x414770 */
void AM_FASTCALL Sprite_ActivateChain(struct Sprite *sprite, int32_t include_chain)
{
    for (;;) {
        if (sprite->flags & OBJE4_FLAG_LAST) {
            sprite->flags |= OBJE4_FLAG_1;
            return;
        }
        if (!(sprite->flags & OBJE4_FLAG_1)) {
            sprite->flags |= OBJE4_FLAG_1;
            sprite->frame_start_ms = (int32_t)g_game->simulation_time_ms;
        }
        if (!include_chain || sprite->next == NULL)
            return;
        sprite = sprite->next;
        include_chain = 1;
    }
}

/* 0x4147c0 */
void AM_FASTCALL Sprite_DeactivateChain(struct Sprite *sprite, int32_t include_chain)
{
    for (;;) {
        sprite->flags &= ~OBJE4_FLAG_1;
        Sprite_ForceRelinkCells(sprite, 0);
        if ((sprite->flags & OBJE4_FLAG_LAST) || !include_chain || sprite->next == NULL)
            return;
        sprite = sprite->next;
        include_chain = 1;
    }
}

/* 0x414810 */
void AM_FASTCALL Sprite_SetLookupId(void *sprite_pointer, int32_t lookup_id)
{
    struct Sprite *obj = (struct Sprite *)(sprite_pointer);
    obj->message_id = lookup_id;
}

/* 0x414820 */
uint32_t AM_FASTCALL Record_HasField0x0cEqual(int32_t record_pointer, int32_t expected_member)
{
    int *record_words = (int *)record_pointer;
    int member_to_match = expected_member;
    int matches = 0;
    if (record_words[3] == member_to_match) {
        matches = 1;
    }
    return (uint32_t)matches;
}

/* 0x414830 */
void AM_FASTCALL Sprite_SetFrameCallback(struct Sprite *obj, void (*callback)(struct Sprite *), uint32_t a, uint32_t b)
{
    *(void **)&obj->frame_callback = (void *)callback;
    obj->callback_frame = (int16_t)a;
    obj->callback_sequence_id = (int16_t)b;
}

/* 0x414860 */
uint32_t Sprite::ClearFrameCallback(void)
{
    struct Sprite * sprite = this;
    sprite->frame_callback = NULL;
    sprite->callback_frame = 0;
    sprite->callback_sequence_id = 0;
    return 0;
}

/* 0x414880 */
void AM_FASTCALL Sprite_SetNextSequenceAndAngle(struct Sprite *sprite, int32_t a, int32_t b)
{
    if (a != -1)
        sprite->next_sequence_id = (int16_t)a;
    if ((int16_t)b == -1) {
        sprite->target_angle = sprite->direction_index;
        return;
    }
    int32_t n = sprite->current_sequence->angle_step;
    sprite->target_angle = (int16_t)b;
    int32_t angle_slot = (int32_t)(((uint32_t)(n / 2) + (uint32_t)b) & 0xff) / n;
    if (sprite->direction_slot == angle_slot)
        sprite->direction_index = (int16_t)b;
}

/* 0x4148f0 */
void AM_FASTCALL Sprite_SetNextSequence(struct Sprite *sprite, int32_t v)
{
    if (v != -1)
        sprite->next_sequence_id = (int16_t)v;
}

/* 0x414900 */
void AM_FASTCALL Sprite_RestartSequence(struct Sprite *sprite, int32_t a, int32_t b)
{
    if (a == -2)
        return;
    sprite->next_sequence_id = (a == -1) ? sprite->sequence_id : (int16_t)a;
    if ((int16_t)b == -1) {
        sprite->target_angle = sprite->direction_index;
    } else {
        sprite->direction_index = (int16_t)b;
        sprite->target_angle = (int16_t)b;
    }
    sprite->frame_index = 0;
    sprite->frame_elapsed_ms = 0;
    Sprite_SelectSequence(sprite, (uint16_t)sprite->next_sequence_id);
}

/* 0x414970 */
uint32_t AM_FASTCALL Sarge_SetPairedByteAndWord(int32_t object_pointer, uint8_t paired_byte, uint16_t word_value)
{
    struct Sarge *obj = (struct Sarge *)object_pointer;
    obj->paired_byte = paired_byte;
    obj->returned_word = word_value;
    return word_value;
}

/* 0x414990 */
void AM_FASTCALL Sprite_SetSpeedMode(struct Sprite *sprite, int32_t mode, int32_t custom_speed)
{
    sprite->speed_mode = (uint8_t)mode;
    switch ((int16_t)mode) {
    case -128: sprite->speed = (int16_t)custom_speed; break;
    case -1:   sprite->speed = (int16_t)-sprite->current_sequence->speed; break;
    case 0:    sprite->speed = 0; break;
    case 1:    sprite->speed = sprite->current_sequence->speed; break;
    default:   break;
    }
    sprite->saved_speed = sprite->speed;
}

/* 0x414ac0 */
uint32_t Sprites_Nop(void)
{
    return 0;
}

#include <math.h>
#define __builtin_fabsf(value) fabs((double)(value))

/* 0x414ad0 */
uint32_t AM_FASTCALL Sprite_AdvancePosition(struct Sprite *sprite, int32_t use_move_stamp, int32_t reverse_angle)
{
    uint32_t elapsed_ms = g_game->frame_delta_ms;
    uint32_t relink_result;

    if (use_move_stamp != 0) {
        uint32_t stamp = sprite->move_stamp_ms;
        if (stamp != 0) {
            uint32_t current_time_ms = g_game->simulation_time_ms;
            if (stamp > current_time_ms - elapsed_ms && current_time_ms > stamp)
                elapsed_ms = current_time_ms - stamp;
            else
                elapsed_ms = 0;
        }
    }

    if (sprite->flags & 1) {
        if (!(sprite->flags & 2)) {
            int16_t move_angle = sprite->direction_index;
            int16_t move_speed;

            if (reverse_angle != 0)
                move_angle = (int16_t)((struct ObjUntyped *)(move_angle + 0x80))->Math_WrapAngle();

            move_speed = sprite->speed;
            if (move_speed != 0 && elapsed_ms != 0) {
                long double dist;
                int32_t whole_step;

                if (sprite->unit != 0 &&
                    OBJID_TYPE(sprite->unit->object_id) == OBJ_TYPE_VEHICLE) {
                    move_angle = (int16_t)((move_angle + 4) / 8 * 8);
                    if (move_angle >= 0x100)
                        move_angle = 0;
                }

                dist = (long double)elapsed_ms * move_speed * 0.001f;
                sprite->step_distance = (int16_t)(int64_t)dist;

                {
                    long double x = g_directionX[move_angle] * dist + sprite->x_fraction;
                    sprite->x_fraction = (float)x;
                    whole_step = (int32_t)(int64_t)x;
                }
                sprite->x += (int16_t)whole_step;
                sprite->step_x = (int16_t)whole_step;
                sprite->x_fraction = (float)((long double)sprite->x_fraction - whole_step);

                {
                    long double y = dist * g_directionY[move_angle] + sprite->y_fraction;
                    sprite->y_fraction = (float)y;
                    whole_step = (int32_t)(int64_t)y;
                }
                sprite->y += (int16_t)whole_step;
                sprite->step_y = (int16_t)whole_step;
                sprite->y_fraction = (float)((long double)sprite->y_fraction - whole_step);
            }

            if (sprite->height_velocity != 0 && elapsed_ms != 0) {
                long double z = (long double)elapsed_ms * sprite->height_velocity * 0.001f + sprite->height_fraction;
                int32_t whole_step = (int32_t)(int64_t)z;
                sprite->height += (int16_t)whole_step;
                sprite->height_fraction = (float)(z - whole_step);
            }

            ((struct Sprite *)(sprite))->ClampPosition();
        } else {
            struct Sprite *base = sprite->parent;
            struct AnimationFrame *frame = &base->frames[base->frame_index];
            int16_t dx = frame->x_offset;
            int16_t dy = frame->y_offset;
            sprite->x = (int16_t)(base->x + dx);
            sprite->y = (int16_t)(base->y + dy);
        }
    }

    if (!(__builtin_fabsf(sprite->x_fraction) >= 0.001))
        sprite->x_motion_state = 0;
    if (!(__builtin_fabsf(sprite->y_fraction) >= 0.001))
        sprite->y_motion_state = 0;

    relink_result = Sprite_ForceRelinkCells(sprite, 0);
    if (sprite->next != 0)
        relink_result = Sprite_AdvancePosition(sprite->next, use_move_stamp, 0);
    if (use_move_stamp != 0)
        sprite->move_stamp_ms = 0;
    return relink_result;
}

/* 0x414d20 */
uint32_t Sprite::UpdateChainFromRoot(void)
{
    struct Sprite * sprite = this;
    do {
        uint32_t sprite_flags = sprite->flags;
        if ((sprite_flags & 1U) != 0) {
            if ((sprite_flags & 2U) == 0) {
                ((struct Sprite *)(sprite))->ClampPosition();
            } else {
                struct Sprite *frame_obj =
                    (struct Sprite *)(uintptr_t)sprite->chain_root;
                struct AnimationFrame *frame =
                    &frame_obj->frames[frame_obj->frame_index];
                union {
                    struct {
                        uint16_t x;
                        uint16_t y;
                    } words;
                    uint32_t packed;
                } offset;
                offset.words.x = (uint16_t)frame->x_offset;
                offset.words.y = (uint16_t)frame->y_offset;
                sprite->x = (int16_t)(
                    (uint16_t)frame_obj->x + offset.words.x);
                sprite->y = (int16_t)(
                    (uint16_t)frame_obj->y + offset.words.y);
            }
        }
        Sprite_ForceRelinkCells(sprite, 0);
        sprite = sprite->next;
    } while (sprite != NULL);
    return 0;
}

/* 0x414d90 */
uint32_t AM_FASTCALL Sprite_AdvanceFrame(struct Sprite *sprite, int32_t requested_sequence_id, int16_t requested_angle, uint32_t unused)
{
    const struct AnimationSequenceTable *table;
    const struct AnimationSequenceEntry *sequence_entries;
    struct AnimationSequence *seq;
    struct AnimationFrame *frames;
    int32_t effective_sequence_id;
    int32_t count;
    int32_t entry_index;
    int16_t frame;
    int16_t angle_slot;
    uint32_t sequence_restarted = 0;

    (void)unused;
    effective_sequence_id = requested_sequence_id;
    if (requested_sequence_id == -1)
        effective_sequence_id = sprite->sequence_id;
    if (requested_angle == -1)
        requested_angle = sprite->direction_index;

    frames = sprite->frames;
    seq = sprite->current_sequence;
    sprite->step_timer_ms = frames->duration_ms;
    frame = sprite->frame_index;
    angle_slot = (int16_t)((((int32_t)seq->angle_step / 2 + (int32_t)requested_angle) & 0xff) /
                     (int32_t)seq->angle_step);
    if (sprite->direction_slot == angle_slot)
        sprite->direction_index = requested_angle;

    if (g_game->simulation_time_ms <
        (uint32_t)((int32_t)frames[frame].duration_ms + sprite->frame_start_ms))
        return 0;

    frame++;
    if (frame < seq->frame_count) {
        sprite->frame_index = frame;
    } else if (sprite->next_sequence_id != -2) {
        table = (const struct AnimationSequenceTable *)sprite->sequence_table;
        count = table->entry_count;
        sequence_entries = table->entries;
        for (entry_index = 0; entry_index < count; entry_index++) {
            if (sequence_entries[entry_index].sequence_id == effective_sequence_id) {
                seq = sequence_entries[entry_index].sequence;
                break;
            }
        }
        if (entry_index >= count)
            seq = sequence_entries[0].sequence;
        if (seq == NULL)
            seq = (struct AnimationSequence *)g_fallbackSequence;
        sprite->current_sequence = seq;
        sprite->frame_index = 0;
        sprite->frame_elapsed_ms = 0;
        sprite->speed = seq->speed;
        sprite->direction_index = requested_angle;
        sequence_restarted = 1;
        angle_slot = (int16_t)((((int32_t)seq->angle_step / 2 + (int32_t)requested_angle) & 0xff) /
                         (int32_t)seq->angle_step);
        sprite->direction_slot = angle_slot;
        frames = &seq->frames[(int32_t)seq->frame_count * (int32_t)angle_slot];
        sprite->frames = frames;
        sprite->step_timer_ms = frames->duration_ms;
    }

    if (sprite->speed == 0) {
        sprite->x_motion_state = 0;
        sprite->y_motion_state = 0;
    }
    return sequence_restarted;
}

#include <float.h>
#define __builtin_isfinite(value) _finite((double)(value))

/* 0x414f50 */
uint32_t AM_FASTCALL Sprite_ProjectPosition(struct Sprite *sprite, uint32_t requested_angle, int32_t move_speed)
{
    int16_t effective_angle = (int16_t)(uint16_t)requested_angle;
    if ((uint16_t)requested_angle == 0xffffu)
        effective_angle = sprite->direction_index;

    long double dist = (long double)(uint64_t)g_game->frame_delta_ms;
    dist = dist * (long double)move_speed;
    dist = dist * (long double)(*(float *)&g_millisecondsToSeconds);

    long double projected_x = (long double)g_directionX[effective_angle] * dist
                              + (long double)sprite->x_fraction;
    int16_t x = __builtin_isfinite(projected_x)
                    ? (int16_t)(int64_t)projected_x : 0;
    x = (int16_t)(x + sprite->x);
    long double projected_y = (long double)g_directionY[effective_angle] * dist
                              + (long double)sprite->y_fraction;
    int16_t y = __builtin_isfinite(projected_y)
                    ? (int16_t)(int64_t)projected_y : 0;
    y = (int16_t)(y + sprite->y);
    return (uint32_t)(uint16_t)x | ((uint32_t)(uint16_t)y << 16);
}

/* 0x414ff0 */
uint64_t AM_FASTCALL Sprite_ProjectSequenceDisplacement(struct Sprite *sprite, int32_t requested_sequence_id, int32_t requested_angle, int32_t projection_mode)
{

    struct Sprite copy;
    uint32_t elapsed_ms;
    int32_t projection_done = 0;
    int32_t step_count = 0;
    int32_t sequence_speed;
    float move_distance;
    uint32_t x_int, y_int;

    elapsed_ms = g_game->frame_delta_ms;
    copy = *sprite;
    while (!(fabs(copy.x_fraction) >= 1.0)) {
        if (fabs(copy.y_fraction) >= 1.0 || projection_done)
            break;
        Sprite_AdvanceFrame_original(&copy, requested_sequence_id, requested_angle, (uint32_t)projection_mode);
        if (projection_mode == 1) {
            elapsed_ms += (uint32_t)(((int32_t)copy.current_sequence->frame_count - (int32_t)copy.frame_index) *
                                (int32_t)copy.step_timer_ms);
            projection_done = 1;
        }
        sequence_speed = copy.current_sequence->speed;
        if (sequence_speed != 0) {
            move_distance = (float)((double)elapsed_ms * (double)sequence_speed * (double)0.001f);
            copy.x_fraction =
                (float)(g_directionX[copy.direction_index] * (double)move_distance + (double)copy.x_fraction);
            copy.y_fraction =
                (float)(g_directionY[copy.direction_index] * (double)move_distance + (double)copy.y_fraction);
        }
        if ((copy.x_fraction == 0.0f || copy.x_fraction != copy.x_fraction) &&
            (copy.y_fraction == 0.0f || copy.y_fraction != copy.y_fraction))
            projection_done = 1;
        copy.frame_start_ms = 0;
        step_count++;
        if (step_count > 8)
            projection_done = 1;
    }
    x_int = (uint32_t)(int64_t)copy.x_fraction;
    y_int = (uint32_t)(int64_t)copy.y_fraction;
    {
        union { uint64_t whole; uint32_t part[2]; } r;
        r.part[0] = x_int;
        r.part[1] = y_int;
        return r.whole;
    }
}

/* 0x4151a0 */
uint32_t Sprite::PositionChildren(void)
{
    struct Sprite * sprite = this;
    int32_t idx = sprite->frame_index;
    struct AnimationFrame *frame = &sprite->frames[idx];
    struct Sprite *child = sprite->next;
    int16_t ox = frame->x_offset;
    int16_t oy = frame->y_offset;
    uint32_t relink_result = (uint32_t)(idx * 3);

    while (child != NULL) {
        child->x = (int16_t)(ox + sprite->x);
        child->y = (int16_t)(oy + sprite->y);
        relink_result = Sprite_ForceRelinkCells(child, 0);
        child = child->next;
    }

    return relink_result;
}

/* 0x415200 */
void Sprite::AdvanceChainFrames(void)
{
    struct Sprite * sprite = this;
    do {
        uint32_t current_time_ms = g_game->simulation_time_ms;
        uint32_t sprite_flags = sprite->flags;
        if ((sprite_flags & OBJE4_FLAG_1) != 0) {
            int16_t state = sprite->sequence_id;
            if (state >= 1000) {
                if (state == 1000) {
                    Sprite_SelectSequence(sprite, (uint16_t)sprite->next_sequence_id);
                    if (sprite->sound_handle != -1)
                        ((struct ObjUntyped *)(sprite->sound_handle))->Audio_StartChannel();
                } else {
                    sprite->sequence_id = (int16_t)(state - 1);
                }
            } else {
                int16_t frame = sprite->frame_index;
                struct AnimationSequence *seq = sprite->current_sequence;
                struct AnimationFrame *frames = sprite->frames;
                sprite->previous_point = (int32_t)sprite->packed_point;
                sprite->previous_height = sprite->height;
                if ((sprite_flags & 0x10000000u) != 0) {
                    int16_t angle = sprite->target_angle;
                    int32_t n;
                    int16_t angle_slot;
                    sprite->flags = sprite_flags & ~0x10000000u;
                    sprite->direction_index = angle;
                    n = seq->angle_step;
                    angle_slot = (int16_t)((int32_t)(((uint32_t)(n / 2) + (uint32_t)(int32_t)angle) & 0xffu) / n);
                    sprite->direction_slot = angle_slot;
                    frames = seq->frames + (int32_t)seq->frame_count * (int32_t)angle_slot;
                    sprite->frames = frames;
                    sprite->current_image = &sprite->images[frames[frame].image_index];
                }
                if (current_time_ms >= (uint32_t)(int32_t)frames[frame].duration_ms + (uint32_t)sprite->frame_start_ms) {
                    if (sprite->frame_callback != NULL && sprite->callback_sequence_id == sprite->sequence_id &&
                        (sprite->callback_frame == frame || seq->callback_frame == frame))
                        (((struct Sprite *)(sprite))->*(sprite->frame_callback))();
                    frame = (int16_t)(frame + 1);
                    sprite->frame_start_ms = (int32_t)current_time_ms;
                    if (frame < seq->frame_count) {
                        sprite->frame_index = frame;
                        sprite->current_image = &sprite->images[frames[frame].image_index];
                    } else {
                        if (sprite->sound_handle != -1) {
                            sprite->sound_handle = -1;
                            g_explosionSoundCount--;
                        }
                        sprite->direction_index = sprite->target_angle;
                        if (sprite->next_sequence_id == -2) {
                            sprite->frame_elapsed_ms = (int16_t)(sprite->frame_elapsed_ms + (int16_t)g_game->frame_delta_ms);
                        } else {
                            sprite->frame_index = 0;
                            sprite->frame_elapsed_ms = 0;
                            Sprite_SelectSequence(sprite, (uint16_t)sprite->next_sequence_id);
                        }
                    }
                }
            }
            if (sprite->speed == 0) {
                sprite->x_motion_state = 0;
                sprite->y_motion_state = 0;
            }
        }
        sprite = sprite->next;
    } while (sprite != NULL);
}

/* 0x415400 */
uint32_t Sprite::DrawChain(void)
{
    struct Sprite * chain_head = this;
    struct Sprite *current = chain_head;

    while (current != NULL) {
        if ((current->flags & 1u) != 0u) {
            struct Image *obj = (struct Image *)current->current_image;
            int16_t draw_x = current->x;
            int16_t draw_y = current->y;
            struct AnimationFrame *frame;

            obj->remap_table = (const uint8_t *)(uintptr_t)current->draw_or_sound_word;
            if ((current->flags & 0x20000000u) == 0u) {
                draw_x = (int16_t)((uint16_t)draw_x - g_viewportX);
                draw_y = (int16_t)((uint16_t)draw_y - g_viewportY);
            }

            frame = &current->frames[(int32_t)current->frame_index];
            obj->hotspot_x = frame->x_pivot;
            obj->hotspot_y = frame->y_pivot;
            Image_DrawClipped(obj, (int32_t)draw_x, (int32_t)draw_y);
        }
        current = current->next;
    }
    return 0;
}

/* 0x4154b0 */
void AM_FASTCALL Sprite_SetDrawRemap(struct Sprite *sprite, uint32_t draw_remap)
{
    sprite->draw_or_sound_word = draw_remap;
}

/* 0x4154c0 */
uint32_t Sprite::DrawChainWithHeight(void)
{
    struct Sprite * sprite = this;
    uint32_t draw_result = sprite->flags;
    int32_t include_chain = (draw_result & 0x80000000U) == 0;

    while (sprite != NULL) {
        uint32_t sprite_flags = sprite->flags;

        if ((sprite_flags & 0x40000000U) == 0 && (sprite_flags & 1U) != 0) {
            struct Image *image = (struct Image *)(sprite->current_image);
            uint16_t position_x = (uint16_t)sprite->x;
            uint16_t position_y = (uint16_t)sprite->y;
            int16_t viewport_x = (int16_t)(position_x - g_viewportX);
            int16_t viewport_y = (int16_t)(position_y - g_viewportY);

            image->remap_table = (const uint8_t *)(uintptr_t)sprite->draw_or_sound_word;

            if (include_chain) {
                struct AnimationFrame *frame = &sprite->frames[sprite->frame_index];
                image->hotspot_x = frame->x_pivot;
                image->hotspot_y = frame->y_pivot;
            }

            Image_DrawClipped(image, (int32_t)viewport_x, (int32_t)viewport_y - (int32_t)sprite->height);
            draw_result = (draw_result & ~0xffU) | g_drawPositionMarker;
            if (g_drawPositionMarker != 0)
                draw_result = Surface_PlotClippedBackColor((const POINTS *)&sprite->x, 0xff00);
        }

        sprite = include_chain ? sprite->next : NULL;
    }

    return draw_result;
}

/* 0x4155b0 */
uint32_t ObjUntyped::Sprite_ReleaseChainHead(void)
{
    uint32_t chain_head = (uint32_t)this;
    struct Sprite *obj = (struct Sprite *)chain_head;
    Sprite_DeactivateChain(obj, 1);
    return ((struct Sprite *)(chain_head))->FreeCellLinks();
}

/* 0x4155d0 */
uint32_t Sprite::ClampPosition(void)
{
    struct Sprite * sprite = this;
    struct ObjectSpriteImage *img;
    int32_t inner_right_bound;
    int16_t inner_bottom_bound;
    int32_t position_changed;

    inner_right_bound = (int32_t)g_mapRightBound - 0x20;
    inner_bottom_bound = (int16_t)((uint16_t)g_mapBottomBound - 0x20U);
    img = sprite->current_image;
    position_changed = 0;

    if (img != NULL) {
        int32_t image_edge_x;
        image_edge_x = (int32_t)sprite->x - (int32_t)img->pivot_x;
        int32_t image_edge_y;
        image_edge_y = (int32_t)sprite->y - (int32_t)img->pivot_y;

        if (image_edge_x < 0x20) {
            sprite->x = 0;
            position_changed = 1;
        } else {
            image_edge_x += img->width;
            if (image_edge_x > (int32_t)(int16_t)inner_right_bound) {
                sprite->x = (int16_t)((uint16_t)inner_right_bound -
                    (uint16_t)img->width);
            } else {
                goto	check_y;
            }
            position_changed = 1;
        }

check_y:
        if (image_edge_y < 0x20) {
            sprite->y = 0;
        } else {
            image_edge_y += (int32_t)(int16_t)img->height;
            if (image_edge_y > (int32_t)inner_bottom_bound) {
                sprite->y = (int16_t)((uint16_t)inner_bottom_bound -
                    (uint16_t)img->height);
                position_changed = 1;
            } else {
                goto	done;
            }
        }
        position_changed = 1;
    } else {
        if (sprite->x < 0x20) {
            sprite->x = 0x20;
            position_changed = 1;
        }
        if (sprite->y < 0x20) {
            sprite->y = 0x20;
            position_changed = 1;
        }
        if (sprite->x > (int16_t)inner_right_bound) {
            sprite->x = (int16_t)inner_right_bound;
            position_changed = 1;
        }
        if (sprite->y > inner_bottom_bound) {
            sprite->y = inner_bottom_bound;
            position_changed = 1;
        }
    }

done:
    if (position_changed != 0) {
        uint32_t sprite_flags;
        sprite_flags = sprite->flags;
        if ((sprite_flags & 0x80000000U) != 0) {
            sprite->flags = sprite_flags & ~1U;
        } else if ((sprite_flags & 1U) != 0) {
            Sprite_RestartSequence(sprite, 0, -1);
        }
    }
    return 0;
}

/* 0x4156c0 */
uint32_t AM_FASTCALL Point_ConvertToClippedViewport(void *source_point, void *viewport_point)
{

    struct Point16 *src = (struct Point16 *)source_point;
    struct Point16 *dst = (struct Point16 *)viewport_point;

    dst->x = src->x - g_viewportX;
    dst->y = src->y - g_viewportY;

    return Point_MarkBeyondRectEdges(viewport_point, g_overlapSearchBounds);
}

/* 0x4156f0 */
int32_t AM_FASTCALL Sprite_GetSequenceFrameImage(struct Sprite *sprite, int32_t requested_sequence_id, int16_t requested_angle, int16_t requested_frame)
{
    const struct AnimationSequenceTable *table;
    const struct AnimationSequenceEntry *sequence_entries;
    const struct AnimationSequence *selected_sequence;
    const struct AnimationFrame *sequence_frames;
    int16_t count;
    int16_t entry_index;
    int32_t effective_sequence_id;
    int32_t angle_slot;
    int32_t directional_frame_index;

    if ((sprite->flags & 1) == 0 || requested_sequence_id == 0)
        return 0;

    effective_sequence_id = requested_sequence_id;
    if (effective_sequence_id == -1)
        effective_sequence_id = sprite->sequence_id;
    if (requested_angle == -1)
        requested_angle = sprite->direction_index;

    table = (const struct AnimationSequenceTable *)sprite->sequence_table;
    count = table->entry_count;
    sequence_entries = table->entries;
    entry_index = 0;
    selected_sequence = NULL;
    while (entry_index < count) {
        if (sequence_entries[entry_index].sequence_id == effective_sequence_id) {
            selected_sequence = sequence_entries[entry_index].sequence;
            break;
        }
        entry_index++;
    }
    if (entry_index >= count || selected_sequence == NULL)
        selected_sequence = (const struct AnimationSequence *)g_fallbackSequence;

    if (requested_angle == -3 || requested_angle == -2 || requested_angle == -1) {
        requested_frame = sprite->frame_index;
        sprite->frame_index = (int16_t)(requested_frame + 1);
    }

    angle_slot = ((int32_t)selected_sequence->angle_step -
                ((int32_t)selected_sequence->angle_step >> 31)) / 2;
    angle_slot += (int32_t)requested_angle;
    angle_slot = (angle_slot & 0xff) / (int32_t)selected_sequence->angle_step;
    directional_frame_index = (int32_t)selected_sequence->frame_count * angle_slot + (int32_t)requested_frame;
    sequence_frames = selected_sequence->frames;
    return (int32_t)((uintptr_t)selected_sequence->images +
                     (int32_t)sequence_frames[directional_frame_index].image_index * 72);
}
