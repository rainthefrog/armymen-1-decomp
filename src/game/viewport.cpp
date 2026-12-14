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

/* 0x40dcb0 */
uint32_t AM_FASTCALL Short_ClampInPlace(void *point_component, int32_t minimum, int32_t maximum)
{
    int16_t *component_ptr = (int16_t *)point_component;
    int32_t lower_bound = minimum;
    int32_t upper_bound = maximum;

    if ((int32_t)*component_ptr < lower_bound) {
        *component_ptr = (int16_t)lower_bound;
    }
    if (upper_bound < (int32_t)*component_ptr) {
        *component_ptr = (int16_t)upper_bound;
    }
    return 0;
}

/* 0x40dcd0 */
void Viewport_UpdateRectFromCenter(void)
{
    uint32_t packed_center = g_packedViewportCenter;
    int32_t viewport_width = (int16_t)g_viewportWidth, h = (int16_t)g_viewportHeight;
    int16_t origin_x = (int16_t)(packed_center - (uint32_t)(viewport_width / 2));
    g_viewportX = (uint16_t)origin_x;
    int16_t origin_y = (int16_t)(g_viewportCenterY - (uint16_t)(h / 2));
    g_viewportY = (uint16_t)origin_y;
    int32_t tile_y = (int32_t)origin_y >> 4;
    if ((int16_t)g_viewportTileY != tile_y) {
        g_viewportRedrawState = 2;
        g_viewportTileY = (uint16_t)tile_y;
    }
    int32_t tile_x = (int32_t)origin_x >> 4;
    if ((int16_t)g_viewportTileX != tile_x) {
        g_viewportRedrawState = 2;
        g_viewportTileX = (uint16_t)tile_x;
    }
    uint32_t packed_size = (uint32_t)g_viewportWidth | ((uint32_t)g_viewportHeight << 16);
    g_viewportLeft = (uint32_t)(int32_t)origin_x;
    g_viewportTop = (uint32_t)(int32_t)origin_y;
    g_viewportRight = (uint32_t)((int32_t)origin_x + viewport_width);
    g_committedViewportCenter = packed_center;
    g_viewportBottom = (uint32_t)((int32_t)origin_y + h);
    g_drawViewOrigin = (uint32_t)g_viewportX | ((uint32_t)g_viewportY << 16);
    g_drawViewWidth = packed_size;
}

/* 0x40dda0 */
uint64_t Viewport_GetOriginAndSize(void)
{
    uint32_t packed_origin;
    uint32_t packed_size;

    packed_origin = (uint32_t)g_viewportX | ((uint32_t)g_viewportY << 16);
    packed_size = (uint32_t)g_viewportWidth | ((uint32_t)g_viewportHeight << 16);
    return ((uint64_t)packed_size << 32) | (uint64_t)packed_origin;
}

#define FALLOFF_NEAR   1.0f

#define FALLOFF_SCALE  0.001953125

/* 0x40ddb0 */
void AM_FASTCALL Viewport_AddShakeByDistance(const int16_t *source_point, int32_t shake_strength)
{
    int32_t capped_strength = shake_strength > 10 ? 10 : shake_strength;
    int32_t center_x = (int16_t)(((int16_t)g_viewportWidth >> 1) + g_viewportLeft);
    int32_t center_y = (int16_t)(((int16_t)g_viewportHeight >> 1) + g_viewportTop);
    int32_t distance_x = source_point[0] - center_x, dy = source_point[1] - center_y;
    if (distance_x < 0) distance_x = -distance_x;
    if (dy < 0) dy = -dy;
    int32_t shorter_axis = distance_x > dy ? dy : distance_x;
    int32_t distance = distance_x - (shorter_axis >> 1) + dy;
    if (distance >= 0x340)
        return;
    long double f = FALLOFF_NEAR;
    if (distance > 0x140)
        f = (long double)(0x340 - distance) * FALLOFF_SCALE;
    int32_t strength_index = (int32_t)((long double)capped_strength * f);
    if (strength_index < 1)
        return;
    const struct ViewportShakeEntry *shake_entry = &g_shakeStrengthTable[strength_index];
    Viewport_MergeShake(shake_entry->duration, (uint32_t)shake_entry->velocity_x, (uint32_t)shake_entry->velocity_y, shake_entry->amplitude);
}

/* 0x40de80 */
uint32_t AM_FASTCALL Viewport_MergeShake(int32_t duration, uint32_t velocity_x, uint32_t velocity_y, int32_t amplitude)
{
    uint32_t current_duration = g_shakeRemainingDuration;
    g_shakeOffsetX = 0;
    g_shakeOffsetY = 0;
    if (duration > (int32_t)current_duration) {
        g_shakeRemainingDuration = (uint32_t)duration;
    }

    uint32_t x_sign_mask = (uint32_t)-(int32_t)(velocity_x >> 31);
    uint32_t x_magnitude = (velocity_x ^ x_sign_mask) - x_sign_mask;
    uint32_t current_velocity_x = g_shakeVelocityX;
    uint32_t current_x_sign = (uint32_t)-(int32_t)(current_velocity_x >> 31);
    uint32_t current_x_magnitude = (current_velocity_x ^ current_x_sign) - current_x_sign;
    if ((int32_t)x_magnitude > (int32_t)current_x_magnitude) {
        g_shakeVelocityX = velocity_x;
    }

    uint32_t y_sign_mask = (uint32_t)-(int32_t)(velocity_y >> 31);
    uint32_t y_magnitude = (velocity_y ^ y_sign_mask) - y_sign_mask;
    uint32_t current_velocity_y = g_shakeVelocityY;
    uint32_t current_y_sign = (uint32_t)-(int32_t)(current_velocity_y >> 31);
    uint32_t current_y_magnitude = (current_velocity_y ^ current_y_sign) - current_y_sign;
    if ((int32_t)y_magnitude > (int32_t)current_y_magnitude) {
        g_shakeVelocityY = velocity_y;
    }

    if (amplitude > (int32_t)g_shakeAmplitude) {
        g_shakeAmplitude = (uint32_t)amplitude;
    }
    return (uint32_t)amplitude;
}

#define F_3038 (*(float *)&g_shakeOffsetX)
#define F_3040 (*(float *)&g_shakeOffsetY)

/* 0x40df00 */
uint32_t Viewport_ApplyShake(void)
{
    int32_t frame_delta = (int32_t)g_game->frame_delta_ms;
    int32_t remaining_duration = (int32_t)g_shakeRemainingDuration - frame_delta;
    int32_t limit, d;
    double shake_offset;
    int32_t pixel_offset;

    g_shakeRemainingDuration = (uint32_t)remaining_duration;
    if (remaining_duration <= 0) {
        g_shakeRemainingDuration = 0;
        g_shakeVelocityX = 0;
        g_shakeVelocityY = 0;
        g_shakeAmplitude = 0;
        F_3038 = 0;
        F_3040 = 0;
        return 0;
    }
    if (remaining_duration > 0x400)
        limit = (int32_t)g_shakeAmplitude;
    else
        limit = (remaining_duration * (int32_t)g_shakeAmplitude) >> 10;

    d = (int32_t)g_shakeVelocityX;
    shake_offset = (double)(frame_delta * d) * 0.001 + (double)F_3038;
    F_3038 = (float)shake_offset;
    if (shake_offset > (double)limit) {
        F_3038 = (float)limit;
        g_shakeVelocityX = (uint32_t)-d;
    } else if ((double)-limit > (double)F_3038) {
        F_3038 = -(float)limit;
        g_shakeVelocityX = (uint32_t)-d;
    }
    pixel_offset = (int32_t)(int64_t)F_3038;
    g_viewportBounds.left += pixel_offset;
    g_viewportRight += pixel_offset;

    d = (int32_t)g_shakeVelocityY;
    shake_offset = (double)(frame_delta * d) * 0.001 + (double)F_3040;
    F_3040 = (float)shake_offset;
    if (shake_offset > (double)limit) {
        F_3040 = (float)limit;
        g_shakeVelocityY = (uint32_t)-d;
    } else if ((double)-limit > (double)F_3040) {
        F_3040 = -(float)limit;
        g_shakeVelocityY = (uint32_t)-d;
    }
    pixel_offset = (int32_t)(int64_t)F_3040;
    g_viewportTop += pixel_offset;
    g_viewportBottom += pixel_offset;
    return (uint32_t)pixel_offset;
}

/* 0x40e090 */
uint32_t Viewport_RestoreCommittedCenter(void)
{
    g_packedViewportCenter = g_committedViewportCenter;
    return g_packedViewportCenter;
}

/* 0x40e0a0 */
void AM_FASTCALL Vector_ClampLength(int16_t *x_component, int16_t *y_component)
{
    int32_t delta_x = *x_component, vy = *y_component;
    int32_t length_squared = delta_x * delta_x + vy * vy;
    if (length_squared <= 0x400)
        return;
    long double len = sqrtl((long double)length_squared);
    *x_component = (int16_t)(int32_t)((long double)(delta_x << 5) / len);
    *y_component = (int16_t)(int32_t)((long double)((int32_t)*y_component << 5) / len);
}

/* 0x40e100 */
void AM_FASTCALL Viewport_AddClampedCenterDelta(int32_t requested_x, int32_t requested_y)
{
    int16_t delta_x = (int16_t)requested_x, vy = (int16_t)requested_y;
    Vector_ClampLength(&delta_x, &vy);
    g_viewportCenterPair[0] += delta_x;
    uint8_t bounds_mode = g_allahMode;
    g_viewportCenterPair[1] += vy;
    if (bounds_mode == 2) {
        int32_t half_width = (int16_t)g_viewportWidth >> 1;
        int32_t right_bound = (int32_t)g_mapWidth;
        int32_t bottom_bound = (int32_t)g_mapHeight - 0x10;
        Short_ClampInPlace(&g_viewportCenterPair[0], half_width + 0x10, right_bound - half_width - 0x11);
        int32_t half_height = (int16_t)g_viewportHeight >> 1;
        Short_ClampInPlace(&g_viewportCenterPair[1], half_height + 0x10, bottom_bound - half_height - 1);
    } else {
        int32_t half_width = (int16_t)g_viewportWidth >> 1;
        int32_t right_bound = (int32_t)g_viewportRightBound;
        int32_t left_bound = (int32_t)g_viewportLeftBound;
        Short_ClampInPlace(&g_viewportCenterPair[0], half_width + left_bound, right_bound - half_width - 1);
        int32_t half_height = (int16_t)g_viewportHeight >> 1;
        int32_t bottom_bound = (int32_t)g_viewportBottomBound;
        int32_t top_bound = (int32_t)g_viewportTopBound;
        Short_ClampInPlace(&g_viewportCenterPair[1], half_height + top_bound, bottom_bound - half_height - 1);
    }
}

/* 0x40e1e0 */
uint32_t AM_FASTCALL Viewport_ApplyAndGetCenterDelta(uint32_t delta_x, uint32_t delta_y, void *applied_x_ptr, void *applied_y_ptr)
{
    uint32_t previous_center = g_packedViewportCenter;
    uint16_t requested_y = (uint16_t)delta_y;
    uint16_t requested_x = (uint16_t)delta_x;

    Viewport_AddClampedCenterDelta(requested_x, requested_y);

    uint32_t updated_center = g_packedViewportCenter;
    ((uint16_t *)applied_x_ptr)[0] = (uint16_t)(updated_center - previous_center);

    uint16_t previous_y = (uint16_t)(previous_center >> 16);
    ((uint16_t *)applied_y_ptr)[0] = (uint16_t)(g_viewportCenterY - previous_y);

    return 0;
}

/* 0x40e230 */
uint32_t AM_FASTCALL Viewport_ApproachPoint(uint32_t point_x, uint32_t point_y)
{
    int32_t delta_x;
    int32_t delta_y;

    delta_x = (int32_t)(point_x - (uint32_t)(int32_t)(int16_t)g_committedViewportCenter);
    delta_y = (int32_t)(point_y - (uint32_t)(int32_t)(int16_t)g_committedViewportCenterY);

    if (delta_x < 0)
        delta_x = (delta_x - 8) / 10;
    else if (delta_x > 0)
        delta_x = (delta_x + 8) / 10;

    if (delta_y < 0)
        delta_y = (delta_y - 8) / 10;
    else if (delta_y > 0)
        delta_y = (delta_y + 8) / 10;

    Viewport_AddClampedCenterDelta(delta_x, delta_y);
    return 0;
}

/* 0x40e2b0 */
uint32_t AM_FASTCALL Viewport_ApplyCenterAndVerticalDelta(int16_t point_x, int16_t point_y)
{
    int32_t committed_center = g_committedViewportCenter;
    int16_t delta_y = point_y - g_committedViewportCenterY;
    int32_t center_argument = committed_center;
    Viewport_AddClampedCenterDelta(center_argument, delta_y);
    return 0;
}

/* 0x40e2d0 */
uint32_t AM_FASTCALL Viewport_SetClampedCenter(int32_t center_x, int32_t center_y)
{
    int32_t half_width = (int16_t)g_viewportWidth >> 1;
    g_viewportCenterPair[0] = (int16_t)center_x;
    g_viewportCenterPair[1] = (int16_t)center_y;
    Short_ClampInPlace(&g_viewportCenterPair[0], (int32_t)g_viewportLeftBound + half_width, (int32_t)g_viewportRightBound - half_width - 1);
    int32_t half_height = (int16_t)g_viewportHeight >> 1;
    return Short_ClampInPlace(&g_viewportCenterPair[1], (int32_t)g_viewportTopBound + half_height, (int32_t)g_viewportBottomBound - half_height - 1);
}

/* 0x40e330 */
uint32_t AM_FASTCALL Point_ProjectByHeading(void *source_point, int32_t reverse_heading, uint32_t heading, int32_t min_distance)
{

    int16_t *point_ptr = (int16_t *)source_point;

    if (reverse_heading != 0) {
        heading = (uint32_t)((struct ObjUntyped *)((int32_t)(heading + 0x80)))->Math_WrapAngle();
    }

    double heading_x = g_directionX[heading];
    double heading_y = g_directionY[heading];

    int16_t delta_x = (int16_t)(int64_t)(heading_x * 90.0);
    int16_t delta_y = (int16_t)(int64_t)(heading_y * 40.0);

    int16_t projected_point[2];
    projected_point[0] = (int16_t)(point_ptr[0] + delta_x);
    projected_point[1] = (int16_t)(point_ptr[1] + delta_y);

    if (Math_ApproximatePointDistance(source_point, projected_point) < min_distance) {
        double projection_distance = (double)min_distance;
        projected_point[0] = (int16_t)(int64_t)(heading_x * projection_distance + (double)point_ptr[0]);
        projected_point[1] = (int16_t)(int64_t)(heading_y * projection_distance + (double)point_ptr[1]);
    }

    return (uint32_t)(uint16_t)projected_point[0] | ((uint32_t)(uint16_t)projected_point[1] << 16);
}

/* 0x40e400 */
uint32_t Sarge::Unit_SetPaddedViewRect(void)
{
    struct Sarge * unit = this;
    struct ActionState *sprite = unit->action_state;
    if (sprite == NULL) {
        return 0;
    }
    struct Sprite *obj = sprite->sprite;

    uint32_t point = obj->packed_point;
    int16_t projected_point[2];
    projected_point[0] = (int16_t)(uint16_t)point;
    projected_point[1] = (int16_t)(uint16_t)(point >> 16);

    uint32_t projected_packed = Point_ProjectByHeading(projected_point, 0, (uint32_t)(int32_t)obj->direction_index, 0);
    projected_point[0] = (int16_t)(uint16_t)projected_packed;
    projected_point[1] = (int16_t)(uint16_t)(projected_packed >> 16);

    int32_t viewport_width = (int16_t)g_viewportWidth;
    int32_t viewport_height = (int16_t)g_viewportHeight;

    uint32_t half_width = (uint32_t)(viewport_width >> 1);
    Short_ClampInPlace(&projected_point[0], (int32_t)(g_viewportLeftBound + half_width), (int32_t)(g_viewportRightBound - half_width - 1));

    uint32_t half_height = (uint32_t)(viewport_height >> 1);
    Short_ClampInPlace(&projected_point[1], (int32_t)(g_viewportTopBound + half_height), (int32_t)(g_viewportBottomBound - half_height - 1));

    int32_t truncated_half_width = (viewport_width - (viewport_width >> 31)) >> 1;
    unit->view_rect[0] = (int16_t)(projected_point[0] - truncated_half_width - 0x20);
    int32_t truncated_half_height = (viewport_height - (viewport_height >> 31)) >> 1;
    unit->view_rect[1] = (int16_t)(projected_point[1] - truncated_half_height - 0x20);
    unit->view_rect[2] = (int16_t)(viewport_width + 0x40);
    unit->view_rect[3] = (int16_t)(viewport_height + 0x40);

    uint32_t packed_size = ((uint32_t)g_viewportWidth | ((uint32_t)g_viewportHeight << 16)) + 0x40;
    return packed_size;
}

/* 0x40e4e0 */
uint32_t AM_FASTCALL Viewport_ApproachSprite(struct Sprite *sprite, int32_t project_point, int32_t reverse_heading, int32_t min_distance)
{
    uint32_t packed_point = (uint16_t)sprite->x | ((uint32_t)(uint16_t)sprite->y << 16);

    if (project_point)
        packed_point = Point_ProjectByHeading(&packed_point, reverse_heading, (uint32_t)(int32_t)sprite->direction_index, min_distance);

    return Viewport_ApproachPoint((int16_t)packed_point, (int16_t)(packed_point >> 16));
}

/* 0x40e520 */
uint32_t AM_FASTCALL Viewport_CenterOnSprite(void *sprite_ptr, int32_t project_point, int32_t reverse_heading, int32_t min_distance)
{
    struct Sprite *obj = (struct Sprite *)(sprite_ptr);
    uint32_t packed_point = (uint32_t)(uint16_t)obj->x | ((uint32_t)(uint16_t)obj->y << 16);
    if (project_point)
        packed_point = Point_ProjectByHeading(&packed_point, reverse_heading, (uint32_t)(int32_t)obj->direction_index, min_distance);
    return Viewport_SetClampedCenter((int16_t)packed_point, (int16_t)(packed_point >> 16));
}
