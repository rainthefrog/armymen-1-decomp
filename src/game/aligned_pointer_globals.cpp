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

/* 0x4037d0 */
uint32_t Remap_InitDefaultTable(void)
{
    return Remap_SetDefaultTable();
}

/* 0x4037e0 */
uint32_t Remap_SetDefaultTable(void)
{
    g_defaultRemapTable = (uint32_t)((uintptr_t)g_defaultRemapStorage & ~3);
    return 0;
}

/* 0x4037f0 */
uint32_t Remap_InitOverlayTable(void)
{
    return Remap_SetOverlayTable();
}

/* 0x403800 */
uint32_t Remap_SetOverlayTable(void)
{
    g_overlayRemapTable = (uint32_t)g_overlayRemapStorage & 0xFFFFFFFC;
    return 0;
}

/* 0x403810 */
uint32_t Memory_InitAlignedStorage(void)
{
    return Memory_SetAlignedStorage();
}

/* 0x403820 */
uint32_t Memory_SetAlignedStorage(void)
{
    g_alignedStoragePointer = (uint32_t)g_alignedStorageBase & 0xFFFFFFFC;
    return 0;
}

/* 0x403830 */
uint32_t Remap_InitCurrentTable(void)
{
    return Remap_ResetCurrentTable();
}

/* 0x403840 */
uint32_t Remap_ResetCurrentTable(void)
{
    g_currentRemapAddress = g_defaultRemapTable;
    return g_currentRemapAddress;
}
