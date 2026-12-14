#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x446710 */
uint32_t ObjUntyped::Vehicle_GetTypeName(void)
{
    int32_t vehicle_type = (int32_t)this;
    return ((uint32_t *)g_vehicleTypeNames)[vehicle_type * 2];
}

/* 0x446720 */
void * ObjUntyped::Unit_GetTypeName(void)
{
    int32_t unit_type = (int32_t)this;
    if (unit_type < 8) {
        return ((void **)g_unitTypeNames)[unit_type];
    }
    return (void *)g_noUnitName;
}

/* 0x446740 */
uint32_t ObjUntyped::Trooper_GetTypeName(void)
{
    int32_t trooper_type = (int32_t)this;
    if (trooper_type < 8) {
        return *(uint32_t *)((char *)g_trooperTypeNames + trooper_type * 4);
    }
    return g_noTrooperName;
}

/* 0x446760 */
char * ObjUntyped::Weapon_GetTypeName(void)
{
    uint32_t weapon_type = (uint32_t)this;
    uint32_t type_index = weapon_type - 1;
    if (type_index > 0x14) {
        return (char *)(g_noWeaponName);
    }
    switch (type_index) {
    case WEAPON_LIGHT_MACHINE_GUN - 1:
        return (char *)(g_lightMachineGunName);
    case WEAPON_GRENADE - 1:
        return (char *)(g_grenadeName);
    case WEAPON_FLAME_THROWER - 1:
        return (char *)(g_flameThrowerName);
    case WEAPON_BAZOOKA - 1:
        return (char *)(g_bazookaName);
    case WEAPON_MORTAR - 1:
        return (char *)(g_mortarName);
    case WEAPON_LARGE_CANNON - 1:
        return (char *)(g_largeCannonName);
    case WEAPON_MEDIUM_MACHINE_GUN - 1:
        return (char *)(g_mediumMachineGunName);
    case WEAPON_HEAVY_MACHINE_GUN - 1:
        return (char *)(g_heavyMachineGunName);
    case WEAPON_RIFLE - 1:
        return (char *)(g_rifleName);
    case WEAPON_AUTO_RIFLE - 1:
        return (char *)(g_autoRifleName);
    case WEAPON_MINE - 1:
        return (char *)(g_mineName);
    case WEAPON_EXPLOSIVE - 1:
        return (char *)(g_explosiveName);
    case WEAPON_DETONATOR - 1:
        return (char *)(g_detonatorName);
    case WEAPON_MINE_SWEEPER - 1:
        return (char *)(g_mineSweeperName);
    case WEAPON_TOWER_RIFLE - 1:
        return (char *)(g_towerRifleName);
    default:
        return (char *)(g_noWeaponName);
    }
}

/* 0x446830 */
uint32_t ArmyItem::GetName(void)
{
    struct ArmyItem * army_item = this;
    if (army_item == NULL) {
        return (uint32_t)g_noItemName;
    }

    uint32_t packed = army_item->object_id;
    uint32_t kind_index = (((uint32_t)((int32_t)packed >> OBJID_TYPE_SHIFT)) & OBJID_TYPE_MASK) - 1;
    switch (kind_index) {
    case 0:
        return (uint32_t)g_nullItemName;
    case 1:
        return ((struct ObjUntyped *)(army_item))->Item_FormatIndexedName();
    case 2:
        return ((struct ObjUntyped *)((int32_t)(OBJID_SUBTYPE((int32_t)packed) - 1)))->Vehicle_GetTypeName();
    case 4:
        return ((struct ObjUntyped *)((int32_t)(OBJID_SUBTYPE((int32_t)packed) - 1)))->Trooper_GetTypeName();
    case 5:
        return (uint32_t)g_sargeName;
    case 6:
    case 7:
    case 8: {
        uint32_t type_index = (packed & OBJID_SUBTYPE_BITS) >> OBJID_SUBTYPE_SHIFT;
        return ((uint32_t *)g_itemTypeNames)[type_index];
    }
    case 3:
    default:
        return (uint32_t)g_unknownItemTypeName;
    }
}
