#ifndef OBJ431E70_H
#define OBJ431E70_H
#include <stdint.h>
struct Obj431e70 {
    uint32_t object_id;
    uint16_t x;
    uint16_t position_y;
    uint8_t unknown_0x008[0x14];
    int16_t remaining;
    int16_t field_0x01e;
    uint8_t unknown_0x020[0x59];
    int8_t threshold;
    uint8_t unknown_0x07a[0xa];
    uint32_t field_0x084;
};
#endif
