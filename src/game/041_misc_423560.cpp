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
AM_THISCALL uint32_t Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull_423560(int32_t arg_1)
{
    AM_TRACE(0x423560);
    struct Game * const this = (struct Game *)arg_1;
    int32_t field_0x02c = this->sfx_enabled;
    if (field_0x02c != 0) {
        return GetDword10IfNonNull_43b000(field_0x02c);
    }
    return 0;
}

/* 0x423570 */
AM_THISCALL uint32_t Ai_ResetAndLoadDefaults(uint32_t arg_1)
{
    AM_TRACE(0x423570);
    Tables4fe600_4fe708_Clear();
    Ai_LoadDefault(0);
    Ai_LoadDefault(arg_1);
    return 0;
}

/* 0x423590 */
uint32_t Ai_ClearStateAndLoadDefault(void)
{
	AM_TRACE(0x423590);

	memset((void *)&g_4fe730, 0, 0x1b05 * sizeof(uint32_t));

	Ai_LoadDefault(0);

	return 0;
}

/* 0x4235b0 */
uint32_t Ai_FreeDataAfterEmptyCall43a3c0_4235b0(void)
{
    AM_TRACE(0x4235b0);
    Nop_43a3c0();
    return Ai_FreeData();
}
