#ifndef OBJ431E70_H
#define OBJ431E70_H
#include <stdint.h>
struct ThresholdObject {
    uint32_t object_id;
    uint16_t position_x;
    uint16_t position_y;
    uint8_t unknown_0x008[0x14];
    int16_t hit_points;
    int16_t max_hit_points;
    uint8_t unknown_0x020[0x59];
    int8_t damage_threshold;
    uint8_t unknown_0x07a[0xa];
    uint32_t hit_effect_argument;
};
#endif
