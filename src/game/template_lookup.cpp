#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x4235c0 */
uint32_t ObjUntyped::Template_FindByTypeAndIndex_Thunk(void)
{
    uint32_t unknown_unused_argument = (uint32_t)this;
    return 0;
}

/* 0x4235d0 */
void * ObjUntyped::Template_GetTrooperComposition(void)
{
    int32_t entry_index = (int32_t)this;
    void * entry;
    if ((-1 < entry_index) && (entry_index < 8)) {
        entry = (void *)(g_trooperCompositions + entry_index * 0x40);
    } else {
        entry = (void *)0;
    }
    return entry;
}

/* 0x4235e0 */
void * ObjUntyped::Template_GetVehicleEntry(void)
{
    int32_t entry_index = (int32_t)this;
    if (0 < entry_index && entry_index < 6) {
        return (void *)(g_vehicleTypeRecordsAddress + entry_index * 0x28);
    }
    return (void *)0;
}

/* 0x4235f0 */
void * ObjUntyped::Template_GetWeaponEntry(void)
{
    int32_t entry_index = (int32_t)this;
    if (0 < entry_index && entry_index < 6) {
        return (void *)(g_weaponTypesAddress + entry_index * 0x18);
    }
    return (void *)0;
}

/* 0x423600 */
uint32_t AM_FASTCALL Template_FindByTypeAndIndex(uint32_t type, uint32_t entry_index)
{

	uint32_t entry = 0;

	if (type == 0) {
		if ((int32_t)entry_index > -1 && (int32_t)entry_index < 8) {
			entry = (entry_index << 6) + (uintptr_t)g_trooperCompositions;
		}
		return entry;
	}

	if (type == 1) {
		if ((int32_t)entry_index > 0 && (int32_t)entry_index < 6) {
			return (uintptr_t)g_vehicleTypeRecords + entry_index * 40;
		}
		return entry;
	}

	if (type == 3) {
		if ((int32_t)entry_index > 0 && (int32_t)entry_index < 6) {
			return (uintptr_t)g_weaponTypes + entry_index * 24;
		}
	}

	return entry;
}

/* 0x423650 */
uint32_t ObjUntyped::Template_GetWeaponRecord(void)
{
    uint32_t entry_index = (uint32_t)this;
    return Template_GetByTypeAndIndex(2, entry_index);
}

/* 0x423660 */
uint32_t ObjUntyped::Template_GetTrooperCompositionRecord(void)
{
    uint32_t entry_index = (uint32_t)this;
    return Template_GetByTypeAndIndex(0, entry_index);
}

/* 0x423670 */
uint32_t ObjUntyped::Template_GetVehicleRecord(void)
{
    uint32_t entry_index = (uint32_t)this;
    return Template_GetByTypeAndIndex(1, entry_index);
}

/* 0x423680 */
uint32_t AM_FASTCALL Template_GetByTypeAndIndex(int32_t type, int32_t entry_index)
{
    uint32_t entry = 0;
    if (type == 0) {
        if (entry_index > -1 && entry_index < 8) {
            entry = (uint32_t)g_templateType0Records + entry_index * 0x40;
        }
    } else if (type == 1) {
        if (entry_index > 0 && entry_index < 6) {
            entry = (uint32_t)g_templateType1Records + entry_index * 0x28;
        }
    } else if (type == 2) {
        if (entry_index > 0 && entry_index < 3) {
            entry = (uint32_t)g_defaultTemplateRecord + entry_index * 0x10;
        }
    }
    return entry;
}
