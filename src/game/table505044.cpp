#include "game.h"
#include "globals.h"

/* 0x445c50 */
int32_t ObjUntyped::Table50504c_GetShort_445c50(void)
{
    int32_t index = (int32_t)this;
    AM_TRACE(0x445c50);
    return g_505044[index].min_range;
}

/* 0x445c60 */
int32_t ObjUntyped::Table50504e_GetShortByIndex_445c60(void)
{
    int32_t index = (int32_t)this;
    AM_TRACE(0x445c60);
    return g_505044[index].max_range;
}
