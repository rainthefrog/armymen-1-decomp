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

#include "hybrid/110_misc_45cbb0.h"

/* 0x45cbb0 */
uint32_t Player_ClearTableAndInit(void)
{
    AM_TRACE(0x45cbb0);

    uint32_t i = 8;
    uint32_t *dst = &g_6a4e40;
    while (i != 0) {
        *dst = 0;
        dst = dst + 1;
        i = i - 1;
    }

    g_6a4fe0 = 0;

    return Player_Init();
}

/* 0x45cbd0 */
void Arr6a4e40_FreeAll_45cbd0(void)
{
    int32_t count;
    int32_t i;
    struct Obj45cc50 **slot;
    struct Obj45cc50 *group;

    AM_TRACE(0x45cbd0);

    Arr6a4f60_FreeAll_45da90();
    Arr6a5058_FreeAll_45e060();

    count = (int32_t)g_6a4fe0;
    if (count <= 0) {
        return;
    }

    slot = (struct Obj45cc50 **)a_6a4e40;
    i = 0;
    do {
        group = slot[i];
        if (group != NULL) {
            if ((group->field_0x000 & 1U) != 0U) {
                ((struct Image *)(&group->image))->Image_Release();
            }
            lib_free(group);
            slot[i] = NULL;
        }
        i++;
    } while (i < (int32_t)g_6a4fe0);
}

/* 0x45cc30 */
uint32_t fn_45cc30(void)
{
    AM_TRACE(0x45cc30);
    return 0;
}

/* 0x45cc40 */
uint32_t fn_45cc40(void)
{
    AM_TRACE(0x45cc40);
    return 0;
}

/* 0x45cc50 */
struct Obj45cc50 * AM_FASTCALL Obj45cc50_Create_45cc50(uint32_t arg_1, uint32_t arg_2, uint16_t *arg_3)
{
    struct Obj45cc50 *result;
    uint32_t mode;
    int32_t path_index;

    AM_TRACE(0x45cc50);
    ((struct ObjUntyped *)(0U))->Obj4b4188_GetArray218Entry_418bb0();
    mode = Obj6a5944_GetStateIndex();
    if ((int32_t)mode < 5) {
        path_index = (int16_t)((struct ObjUntyped *)(0U))->Obj4b4188_GetArray218Entry_418bb0();
        ((struct ObjUntyped *)((int32_t)((uint32_t *)a_4c8348)[path_index]))->DriveManager_ChdirDotThenPath();
    } else if ((int32_t)mode <= 6) {
        ((struct ObjUntyped *)((int32_t)g_4c8358))->DriveManager_ChdirDotThenPath();
    } else if (mode != 0x10U) {
        path_index = (int16_t)((struct ObjUntyped *)(0U))->Obj4b4188_GetArray218Entry_418bb0();
        ((struct ObjUntyped *)((int32_t)((uint32_t *)a_4c8348)[path_index]))->DriveManager_ChdirDotThenPath();
    }

    result = (struct Obj45cc50 *)(uintptr_t)lib_malloc(0x10cU);
    if (result == NULL) {
        return NULL;
    }

    memset(result, 0, 0x10cU);
    result->field_0x000 = arg_2;
    result->placement_x = (int16_t)arg_3[0];
    result->placement_y = (int16_t)arg_3[1];
    result->field_0x0a4 = arg_3[2];
    result->field_0x0a6 = arg_3[3];
    result->needs_redraw = 1U;
    Obj45cc50_StoreShortPairAtA8_45ce10((struct Obj45cc50 *)((int32_t)(uintptr_t)result), (void *)(uintptr_t)arg_1);
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)result))->Arr6a4e40_AppendEntry();
    return result;
}

/* 0x45cd10 */
uint32_t Obj45cc50::Obj45cd10_ReleaseImageAndChildrenThenFree(void)
{
    struct Obj45cc50 * obj = this;
    AM_TRACE(0x45cd10);
    uint32_t err = 0;
    int32_t i;

    if (obj != NULL && (obj->field_0x000 & 1u) == 1u && obj->name[0] != '\0') {
        ((struct Image *)(&obj->image))->Image_Release();
    }

    for (i = 0; i < obj->count; i++) {
        err = ((struct Obj6a5050 *)((struct Obj6a5050 *)obj->children[i]))->Obj45e200_ReleaseImagesAndFree();
        if (err != 0) {
            return err;
        }
        obj->children[i] = NULL;
    }

    ((struct ObjUntyped *)((int32_t)obj))->Arr6a4e40_RemoveEntry();
    lib_free(obj);
    Clear_g_6a5470_g_6a5050_AndReturn0_45e360();
    return err;
}

/* 0x45cd80 */
uint32_t Arr6a4e40_ReleaseAll(void)
{
    AM_TRACE(0x45cd80);
    while (g_6a4fe0 != 0) {
        int32_t ecx = g_6a4e40;
        if (ecx != 0) {
            ((struct Obj45cc50 *)(ecx))->Obj45cd10_ReleaseImageAndChildrenThenFree();
            ecx = g_6a4e40;
        }
    }
    return 0;
}

/* 0x45cdb0 */
uint32_t AM_FASTCALL Flags_OrMaskOrClear(void *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45cdb0);
    if (arg_2 != 0) {
        *(uint32_t *)arg_1 |= arg_2;
        return 0;
    }
    *(uint32_t *)arg_1 = 0;
    return 0;
}

/* 0x45cdd0 */
uint32_t AM_FASTCALL ClearBits_45cdd0(void *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45cdd0);
    if (arg_2 != 0) {
        uint32_t *ptr = (uint32_t *)arg_1;
        *ptr &= ~arg_2;
    }
    return 0;
}

/* 0x45cde0 */
uint32_t ObjUntyped::fn_45cde0(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x45cde0);
    return *(uint32_t *)arg_1;
}

/* 0x45cdf0 */
uint32_t AM_FASTCALL Flags_TestAllMaskBitsSet(void *arg_1, uint32_t arg_2)
{
    AM_TRACE(0x45cdf0);
    uint32_t result = 0;
    if (arg_2 == 0) {
        if (*(uint32_t *)arg_1 == 0) {
            result = 1;
        }
    } else {
        if ((*(uint32_t *)arg_1 & arg_2) == arg_2) {
            result = 1;
        }
    }
    return result;
}

/* 0x45ce10 */
uint32_t AM_FASTCALL Obj45cc50_StoreShortPairAtA8_45ce10(struct Obj45cc50 *arg_1, void *arg_2)
{
    AM_TRACE(0x45ce10);
    const int16_t *src = (const int16_t *)arg_2;
    arg_1->origin_x = src[0];
    arg_1->origin_y = src[1];
    return 0;
}
