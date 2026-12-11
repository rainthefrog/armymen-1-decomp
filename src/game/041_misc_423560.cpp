#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/041_misc_423560.h"

/* 0x423560 */
uint32_t ObjUntyped::Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull_423560(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x423560);
    struct Game * const self_ = (struct Game *)arg_1;
    int32_t field_0x02c = self_->sfx_enabled;
    if (field_0x02c != 0) {
        return ((struct ObjUntyped *)(field_0x02c))->GetDword10IfNonNull_43b000();
    }
    return 0;
}

/* 0x423570 */
uint32_t ObjUntyped::Ai_ResetAndLoadDefaults(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x423570);
    Tables4fe600_4fe708_Clear();
    ((struct ObjUntyped *)(0))->Ai_LoadDefault();
    ((struct ObjUntyped *)(arg_1))->Ai_LoadDefault();
    return 0;
}

/* 0x423590 */
uint32_t Ai_ClearStateAndLoadDefault(void)
{
	AM_TRACE(0x423590);

	memset((void *)&g_4fe730, 0, 0x1b05 * sizeof(uint32_t));

	((struct ObjUntyped *)(0))->Ai_LoadDefault();

	return 0;
}

/* 0x4235b0 */
uint32_t Ai_FreeDataAfterEmptyCall43a3c0_4235b0(void)
{
    AM_TRACE(0x4235b0);
    Nop_43a3c0();
    return Ai_FreeData();
}
