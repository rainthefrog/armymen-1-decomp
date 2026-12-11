#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/042_kind.h"

/* 0x4235c0 */
uint32_t ObjUntyped::fn_4235c0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4235c0);
    return 0;
}

/* 0x4235d0 */
void * ObjUntyped::fn_4235d0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4235d0);
    void * result;
    if ((-1 < arg_1) && (arg_1 < 8)) {
        result = (void *)(a_504344 + arg_1 * 0x40);
    } else {
        result = (void *)0;
    }
    return result;
}

/* 0x4235e0 */
void * ObjUntyped::fn_4235e0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4235e0);
    if (0 < arg_1 && arg_1 < 6) {
        return (void *)(a_504b44 + arg_1 * 0x28);
    }
    return (void *)0;
}

/* 0x4235f0 */
void * ObjUntyped::fn_4235f0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4235f0);
    if (0 < arg_1 && arg_1 < 6) {
        return (void *)(a_505044 + arg_1 * 0x18);
    }
    return (void *)0;
}

/* 0x423600 */
uint32_t AM_FASTCALL Table_GetEntryByKind_423600(uint32_t kind, uint32_t arg2)
{
	AM_TRACE(0x423600);

	uint32_t result = 0;

	if (kind == 0) {
		if ((int32_t)arg2 > -1 && (int32_t)arg2 < 8) {
			result = (arg2 << 6) + (uintptr_t)a_504344;
		}
		return result;
	}

	if (kind == 1) {
		if ((int32_t)arg2 > 0 && (int32_t)arg2 < 6) {
			return (uintptr_t)g_504b44_table + arg2 * 40;
		}
		return result;
	}

	if (kind == 3) {
		if ((int32_t)arg2 > 0 && (int32_t)arg2 < 6) {
			return (uintptr_t)g_505044 + arg2 * 24;
		}
	}

	return result;
}

/* 0x423650 */
uint32_t ObjUntyped::Table_GetRecordPtrKind2_423650(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x423650);
    return Table_GetRecordPtrByKindAndIndex(2, arg_1);
}

/* 0x423660 */
uint32_t ObjUntyped::Table_GetRecordPtrKind0_423660(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x423660);
    return Table_GetRecordPtrByKindAndIndex(0, arg_1);
}

/* 0x423670 */
uint32_t ObjUntyped::Table_GetRecordPtrKind1_423670(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x423670);
    return Table_GetRecordPtrByKindAndIndex(1, arg_1);
}

/* 0x423680 */
uint32_t AM_FASTCALL Table_GetRecordPtrByKindAndIndex(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x423680);
    uint32_t result = 0;
    if (arg_1 == 0) {
        if (arg_2 > -1 && arg_2 < 8) {
            result = (uint32_t)a_504356 + arg_2 * 0x40;
        }
    } else if (arg_1 == 1) {
        if (arg_2 > 0 && arg_2 < 6) {
            result = (uint32_t)a_504b64 + arg_2 * 0x28;
        }
    } else if (arg_1 == 2) {
        if (arg_2 > 0 && arg_2 < 3) {
            result = (uint32_t)a_4fe73e + arg_2 * 0x10;
        }
    }
    return result;
}
