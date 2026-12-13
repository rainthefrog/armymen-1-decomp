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
    uint32_t weapon_kind = (uint32_t)this;
    uint32_t kind_index = weapon_kind - 1;
    if (kind_index > 0x14) {
        return (char *)(g_noWeaponName);
    }
    switch (kind_index) {
    case 0:
        return (char *)(g_lightMachineGunName);
    case 1:
        return (char *)(g_grenadeName);
    case 2:
        return (char *)(g_flameThrowerName);
    case 3:
        return (char *)(g_bazookaName);
    case 4:
        return (char *)(g_mortarName);
    case 5:
        return (char *)(g_largeCannonName);
    case 6:
        return (char *)(g_mediumMachineGunName);
    case 7:
        return (char *)(g_heavyMachineGunName);
    case 8:
        return (char *)(g_rifleName);
    case 9:
        return (char *)(g_autoRifleName);
    case 0xa:
        return (char *)(g_mineName);
    case 0xb:
        return (char *)(g_explosiveName);
    case 0xc:
        return (char *)(g_detonatorName);
    case 0x14:
        return (char *)(g_mineSweeperName);
    case 0x15:
        return (char *)(g_towerRifleName);
    default:
        return (char *)(g_noWeaponName);
    }
}

/* 0x446830 */
uint32_t ArmyItem::ArmyItem_GetName(void)
{
    struct ArmyItem * army_item = this;
    if (army_item == NULL) {
        return (uint32_t)g_noItemName;
    }

    uint32_t packed = army_item->object_id;
    uint32_t kind_index = (((uint32_t)((int32_t)packed >> 0x16)) & 0xf) - 1;
    switch (kind_index) {
    case 0:
        return (uint32_t)g_nullItemName;
    case 1:
        return ((struct ObjUntyped *)(army_item))->Item_FormatIndexedName();
    case 2:
        return ((struct ObjUntyped *)((int32_t)((((int32_t)packed >> 0x10) & 0x3f) - 1)))->Vehicle_GetTypeName();
    case 4:
        return ((struct ObjUntyped *)((int32_t)((((int32_t)packed >> 0x10) & 0x3f) - 1)))->Trooper_GetTypeName();
    case 5:
        return (uint32_t)g_sargeName;
    case 6:
    case 7:
    case 8: {
        uint32_t type_index = (packed & 0x3f0000) >> 0x10;
        return ((uint32_t *)g_itemTypeNames)[type_index];
    }
    case 3:
    default:
        return (uint32_t)g_unknownItemTypeName;
    }
}
