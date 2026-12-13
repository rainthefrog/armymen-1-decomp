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

/* 0x46b840 */
uint32_t Cheat_Succumb(void)
{
    return ((struct ObjUntyped *)(1))->Script_DispatchArmyVictory();
}

/* 0x46b850 */
uint32_t Game_FireArmyWinsEventIfSubstateOne(void)
{
    if (((struct Game *)(g_game))->Game_GetSubstate() != 1) {
        return 0;
    }
    return ((struct ObjUntyped *)(0))->Script_DispatchArmyVictory();
}

/* 0x46b870 */
uint32_t Cheat_CycleAllahMode(void)
{
    uint8_t allah_mode = g_allahMode;
    allah_mode++;
    if (allah_mode == 3) {
        allah_mode = 0;
    }
    g_allahMode = allah_mode;
    if (g_allahModeTextSelector == 5) {
        int32_t next_mode = allah_mode;
        next_mode++;
        int32_t mode_divisor = 3;
        int32_t label_index = 0;
        if (next_mode >= 0) {
            label_index = 0;
        } else {
            label_index = -1;
        }
        int32_t quotient = next_mode / mode_divisor;
        label_index = next_mode % mode_divisor;
        (void)quotient;
        lib_sprintf((char *)g_allahModeText, g_allahModeFormat, ((void **)g_allahModeLabels)[label_index]);
    }
    if (allah_mode == 1) {
        int32_t object_index = 0;
        int32_t object_offset = 0;
        while (object_index < g_mapObjectCountRaw) {
            struct MapObject *rec = (struct MapObject *)(g_mapObjectsAddress + object_offset);
            uint32_t object_flags = rec->embedded_sprite;
            if ((object_flags & 0x40000000) != 0) {
                rec->embedded_sprite = object_flags ^ 0x40000000;
            }
            object_index++;
            object_offset += 0xd0;
        }
        return 1;
    }
    return 0;
}

/* 0x46b8d0 */
uint32_t Cheat_AdvanceCounter(void)
{
    return Cheat_IncrementCounter();
}

/* 0x46b8e0 */
uint32_t Cheat_Aeroballistic(void)
{
    return Army0_SetBytes42dTo42fTo3();
}

/* 0x46b8f0 */
uint32_t Cheat_Invulnerable(void)
{
    uint8_t previous_invulnerability = g_invulnerability;
    uint8_t invulnerability_enabled = (previous_invulnerability == 0);
    g_invulnerability = invulnerability_enabled;
    return invulnerability_enabled;
}

/* 0x46b910 */
uint32_t Cheat_Paralysis(void)
{
    uint8_t previous_flag = g_cheatParalysis;
    uint8_t flag_enabled = (previous_flag == 0);
    g_cheatParalysis = flag_enabled;
    return (uint32_t)flag_enabled;
}

/* 0x46b930 */
uint32_t Cheat_ToggleFlag(void)
{
    uint32_t previous_flag = g_cheatFlag;
    uint32_t flag_enabled = (previous_flag == 0);
    g_cheatFlag = flag_enabled;
    return flag_enabled;
}

/* 0x46b950 */
uint32_t Cheat_Pyromancer(void)
{
    uint32_t previous_flag = g_cheatFlag;
    uint32_t flag_enabled = 0;
    if (previous_flag == 0) {
        flag_enabled = 1;
    }
    g_cheatCounter = 5;
    g_cheatFlag = flag_enabled;
    return flag_enabled;
}

/* 0x46b970 */
uint32_t Cheat_Telekinetic(void)
{
    struct Point16 point;
    struct Sarge *obj;
    uint32_t packed_cursor_point;
    int32_t cursor_cell;
    uint32_t cell_block;

    point.x = (uint16_t)g_cursorX;
    point.y = (uint16_t)g_cursorY;
    ((struct Point16 *)(&point))->Point_AddViewportOrigin();

    cursor_cell = ((int16_t)point.y >> 4) * g_mapCellWidth +
           ((int16_t)point.x >> 4);
    cell_block = ((struct ObjUntyped *)(cursor_cell))->Map_IsCellBlocked();
    if (cell_block != 0U)
        return cell_block;

    obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    packed_cursor_point = (uint16_t)point.x | ((uint32_t)(uint16_t)point.y << 16);
    return Sarge_TeleportAndCenterViewport(obj, packed_cursor_point, (uint16_t)point.y);
}

/* 0x46b9e0 */
uint32_t Obj4490d0_SetField0x280Shorts0xc0xeToFFFF_46b9e0(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    struct Weapon *ptr = (struct Weapon *)obj->weapon_slots[1];
    if (ptr != 0) {
        ptr->use_count = (int16_t)0xffff;
        ((struct Weapon *)obj->weapon_slots[1])->map_object_count = (int16_t)0xffff;
    }
    return 0;
}

/* 0x46ba10 */
uint32_t Cheat_Kahuna(void)
{
    struct Sarge *obj = ((struct ObjUntyped *)(0))->Army_GetSarge();
    uint8_t previous_pair_flag = g_cheatPairFlag;
    uint8_t previous_invulnerability = g_invulnerability;
    g_cheatCounter = 5;
    uint8_t pair_flag_enabled = (previous_pair_flag == 0);
    g_cheatPairFlag = pair_flag_enabled;
    uint8_t invulnerability_enabled = (previous_invulnerability == 0);
    g_invulnerability = invulnerability_enabled;
    g_cheatPairMode = pair_flag_enabled;
    uint32_t previous_cheat_flag = g_cheatFlag;
    uint8_t cheat_flag_enabled = (previous_cheat_flag == 0);
    g_allahMode = pair_flag_enabled;
    g_cheatFlag = cheat_flag_enabled;
    if (pair_flag_enabled) {
        for (int32_t i = 0; i < g_mapObjectCount; i++) {
            uint32_t object_flags = g_mapObjects[i].embedded_sprite;
            if (object_flags & 0x40000000u) {
                g_mapObjects[i].embedded_sprite = object_flags ^ 0x40000000u;
            }
        }
    }
    return 0;
}
