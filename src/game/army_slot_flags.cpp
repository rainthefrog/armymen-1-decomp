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

/* 0x449a40 */
uint32_t ObjUntyped::Army_SetSlotFlag(void)
{
    uint32_t slot_key = (uint32_t)this;
    uint32_t slot_index = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(slot_key);
    *(uint8_t *)((char *)g_armySlotFlags + slot_index) = 0x1;
    return slot_index;
}

/* 0x449a60 */
uint32_t ObjUntyped::Army_ClearSlotFlag(void)
{
    uint32_t slot_key = (uint32_t)this;
    uint32_t slot_index = ((struct NetConnection *)(g_netConnection))->Net_FindArmySlot(slot_key);
    ((uint8_t *)g_armySlotFlags)[slot_index] = 0;
    return slot_index;
}

/* 0x449a80 */
uint32_t ReturnConst_5(void)
{
    return 5;
}
