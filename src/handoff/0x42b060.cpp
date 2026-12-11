#include <windows.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"

/* 0x42b060 */
uint32_t fn_42b060(void)
{

    if (g_cellNeighbourFlags != 0) {
        lib_free((void *)g_cellNeighbourFlags);
        g_cellNeighbourFlags = 0;
    }
    if (g_507f78 != NULL) {
        lib_free(g_507f78);
        g_507f78 = NULL;
    }
    if (g_6083c4 != 0) {
        lib_free((void *)g_6083c4);
        g_6083c4 = 0;
    }
    uint32_t result = g_cellDirectionBits;
    if (result != 0) {
        result = lib_free((void *)g_cellDirectionBits);
        g_cellDirectionBits = 0;
    }
    return result;
}
