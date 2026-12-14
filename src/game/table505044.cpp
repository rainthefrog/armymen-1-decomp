#include "game.h"
#include "globals.h"

/* 0x445c50 */
int32_t ObjUntyped::Weapon_GetMinRange(void)
{
    int32_t weapon_type = (int32_t)this;
    return g_weaponTypes[weapon_type].min_range;
}

/* 0x445c60 */
int32_t ObjUntyped::Weapon_GetMaxRange(void)
{
    int32_t weapon_type = (int32_t)this;
    return g_weaponTypes[weapon_type].max_range;
}
