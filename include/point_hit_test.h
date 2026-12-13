#ifndef AM_POINT_HIT_TEST_H
#define AM_POINT_HIT_TEST_H

#include <stdint.h>

struct LongOffsetSprite {
    uint16_t right;
    uint16_t bottom;
    uint32_t row_offsets[];
};

#endif
