#include "game.h"
#include "globals.h"

/* 0x445c50 */
int32_t ObjUntyped::Weapon_GetMinRange(void)
{
    int32_t weapon_kind = (int32_t)this;
    return g_weaponTypes[weapon_kind].min_range;
}

/* 0x445c60 */
int32_t ObjUntyped::Weapon_GetMaxRange(void)
{
    int32_t weapon_kind = (int32_t)this;
    return g_weaponTypes[weapon_kind].max_range;
}
