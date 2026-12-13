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

/* 0x418b10 */
uint32_t Palette_BuildNearestColorRemaps(void)
{
    struct PaletteRemapRecord *rec = &g_paletteRemapRecords;
    struct PaletteColor *entries = &g_paletteColors;
    uint32_t palette_index = 0;

    do {
        uint8_t *table = rec->remap_table;

        for (uint32_t i = 0; i < 0x100; i++) {
            table[i] = 0;
        }

        if (rec->entry_count != 0) {
            uint32_t entry_offset = 0;
            do {
                uint32_t colour_index = (uint32_t)rec->base_index + entry_offset;
                uint32_t colour = ((uint32_t)entries[colour_index].blue << 16)
                                | ((uint32_t)entries[colour_index].green << 8)
                                | (uint32_t)entries[colour_index].red;
                palette_index = Palette_MatchSurfaceColor(g_backSurface, colour);
                table[entry_offset + 1] = (uint8_t)palette_index;
                entry_offset++;
            } while (entry_offset < rec->entry_count);
        }

        palette_index = rec->entry_count;
        if (palette_index < 0xff) {
            do {
                table[palette_index + 1] = (uint8_t)palette_index;
                palette_index++;
            } while (palette_index < 0xff);
        }

        rec++;
    } while ((uint8_t *)&rec->entry_count < (uint8_t *)g_paletteRemapEnd);

    return palette_index;
}

/* 0x418ba0 */
uint32_t ObjUntyped::Army_GetSlotRemap(void)
{
    int32_t army_index = (int32_t)this;
    return (unsigned int)(((uint32_t **)g_armySlotRemaps)[army_index]);
}

/* 0x418bb0 */
uint32_t ObjUntyped::Obj4b4188_GetArray218Entry_418bb0(void)
{
    uint32_t army_index = (uint32_t)this;
    return ((struct NetConnection *)(g_netConnection))->Net_GetSlotArmy(army_index);
}

/* 0x418bc0 */
uint32_t Army_BuildSlotRemaps(void)
{

    uint32_t *slot_remaps = (uint32_t *)g_armySlotRemaps;
    const uint32_t *remap_table = (const uint32_t *)g_armyTypeRemaps;
    int32_t next_army_type = 0;
    int32_t army_index = 0;
    uint32_t remap = 0;

    for (army_index = 0; army_index < 4; army_index++) {
        int32_t army_type = (int32_t)((struct NetConnection *)(g_netConnection))->Net_GetSlotArmy(army_index);
        if (army_type == -1) {
            army_type = next_army_type;
            next_army_type++;
            uint32_t slot_key = ((struct NetConnection *)(g_netConnection))->Net_GetSlotPlayerId(army_index);
            ((struct NetConnection *)(g_netConnection))->Net_SwapSlotArmies(slot_key, army_type);
        } else if (army_type == next_army_type) {
            next_army_type++;
        }
        remap = remap_table[army_type * 2];
        slot_remaps[army_index] = remap;
    }

    return remap;
}

/* 0x418c20 */
int32_t Army_LoadUnitAssets(void)
{
    if (g_unitAssetsLoaded == 0) {
        Palette_BuildNearestColorRemaps();
        if (Sprites_InitUnitCatalogs() == 0) {
            Progress_DrawBar(0x2ee0, 0x4e20);
            if (Vehicle_LoadSprites() != 0) {
                Progress_DrawBar(0x332c, 0x4e20);
                if (Grid_AllocateCellBuffer() != 0) {
                    Progress_DrawBar(0x3908, 0x4e20);
                    g_unitAssetsLoaded = 1;
                }
            }
        }
    }
    return g_unitAssetsLoaded;
}

/* 0x418c90 */
uint32_t Army_ReleaseUnitAssets(void)
{
    Sprites_ReleaseUnitCatalogs();
    Vehicle_ReleaseSprites();
    g_unitAssetsLoaded = 0;
    return 0;
}
