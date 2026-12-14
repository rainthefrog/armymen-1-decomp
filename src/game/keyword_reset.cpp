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

/* 0x423560 */
uint32_t ObjUntyped::Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull(void)
{
    int32_t receiver = (int32_t)this;
    struct Game * const self_ = (struct Game *)receiver;
    int32_t link_address = self_->sfx_enabled;
    if (link_address != 0) {
        return ((struct ObjUntyped *)(link_address))->GetDword10IfNonNull();
    }
    return 0;
}

/* 0x423570 */
uint32_t ObjUntyped::Keywords_ResetAndLoadDefaults(void)
{
    uint32_t drive_context = (uint32_t)this;
    Keywords_ClearDefinitions();
    ((struct ObjUntyped *)(0))->Keywords_LoadDefault();
    ((struct ObjUntyped *)(drive_context))->Keywords_LoadDefault();
    return 0;
}

/* 0x423590 */
uint32_t Keywords_ClearStorageAndLoadDefault(void)
{

	memset((void *)&g_keywordStorageFirstWord, 0, 0x1b05 * sizeof(uint32_t));

	((struct ObjUntyped *)(0))->Keywords_LoadDefault();

	return 0;
}

/* 0x4235b0 */
uint32_t Keywords_FreeCampaigns(void)
{
    ObjectCellGrid_Nop1();
    return Campaign_FreeRecords();
}
