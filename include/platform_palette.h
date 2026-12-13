#ifndef AM_PLATFORM_PALETTE_H
#define AM_PLATFORM_PALETTE_H
#include <string.h>

static inline void platform_palette_zero_unloaded(struct IndexedBitmapHeader *bmi)
{
    unsigned long n = bmi->header.biClrUsed;
    if (n < 256)
        memset(&bmi->palette[n], 0, (256 - n) * sizeof bmi->palette[0]);
}
#endif
