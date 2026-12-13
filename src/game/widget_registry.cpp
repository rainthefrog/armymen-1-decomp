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

/* 0x45cbb0 */
uint32_t Widget_InitRegistry(void)
{

    uint32_t remaining_slots = 8;
    uint32_t *group_slot = &g_controlGroups;
    while (remaining_slots != 0) {
        *group_slot = 0;
        group_slot = group_slot + 1;
        remaining_slots = remaining_slots - 1;
    }

    g_controlGroupCount = 0;

    return Control_InitRegistry();
}

/* 0x45cbd0 */
void Widget_FreeRegistry(void)
{
    int32_t group_count;
    int32_t group_index;
    struct Widget **slot;
    struct Widget *group;

    Campaign_FreeFileNames();
    Control_FreeRegistry();

    group_count = (int32_t)g_controlGroupCount;
    if (group_count <= 0) {
        return;
    }

    slot = (struct Widget **)a_6a4e40;
    group_index = 0;
    do {
        group = slot[group_index];
        if (group != NULL) {
            if ((group->flags & 1U) != 0U) {
                ((struct Image *)(&group->image))->Image_Release();
            }
            lib_free(group);
            slot[group_index] = NULL;
        }
        group_index++;
    } while (group_index < (int32_t)g_controlGroupCount);
}

/* 0x45cc30 */
uint32_t ReturnConst_0_45cc30(void)
{
    return 0;
}

/* 0x45cc40 */
uint32_t Nop_45cc40(void)
{
    return 0;
}

/* 0x45cc50 */
struct Widget * AM_FASTCALL Widget_Create(uint32_t origin, uint32_t group_flags, uint16_t *placement)
{
    struct Widget *result;
    uint32_t screen_state;
    int32_t resource_path_index;

    ((struct ObjUntyped *)(0U))->Obj4b4188_GetArray218Entry_418bb0();
    screen_state = Screen_GetStateIndex();
    if ((int32_t)screen_state < 5) {
        resource_path_index = (int16_t)((struct ObjUntyped *)(0U))->Obj4b4188_GetArray218Entry_418bb0();
        ((struct ObjUntyped *)((int32_t)((uint32_t *)a_4c8348)[resource_path_index]))->DriveManager_ChdirDotThenPath();
    } else if ((int32_t)screen_state <= 6) {
        ((struct ObjUntyped *)((int32_t)g_alternateResourcePath))->DriveManager_ChdirDotThenPath();
    } else if (screen_state != 0x10U) {
        resource_path_index = (int16_t)((struct ObjUntyped *)(0U))->Obj4b4188_GetArray218Entry_418bb0();
        ((struct ObjUntyped *)((int32_t)((uint32_t *)a_4c8348)[resource_path_index]))->DriveManager_ChdirDotThenPath();
    }

    result = (struct Widget *)(uintptr_t)lib_malloc(0x10cU);
    if (result == NULL) {
        return NULL;
    }

    memset(result, 0, 0x10cU);
    result->flags = group_flags;
    result->placement_x = (int16_t)placement[0];
    result->placement_y = (int16_t)placement[1];
    result->unused_0a4 = placement[2];
    result->unused_0a6 = placement[3];
    result->needs_redraw = 1U;
    Widget_SetOrigin((struct Widget *)((int32_t)(uintptr_t)result), (void *)(uintptr_t)origin);
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)result))->Widget_Register();
    return result;
}

/* 0x45cd10 */
uint32_t Widget::Widget_Destroy(void)
{
    struct Widget * group = this;
    uint32_t release_status = 0;
    int32_t child_index;

    if (group != NULL && (group->flags & 1u) == 1u && group->image_name[0] != '\0') {
        ((struct Image *)(&group->image))->Image_Release();
    }

    for (child_index = 0; child_index < group->child_count; child_index++) {
        release_status = ((struct Control *)((struct Control *)group->children[child_index]))->Control_ReleaseChild();
        if (release_status != 0) {
            return release_status;
        }
        group->children[child_index] = NULL;
    }

    ((struct ObjUntyped *)((int32_t)group))->Widget_Unregister();
    lib_free(group);
    Screen_ClearHoverAndActiveControls();
    return release_status;
}

/* 0x45cd80 */
uint32_t Widget_DestroyAll(void)
{
    while (g_controlGroupCount != 0) {
        int32_t first_group = g_controlGroups;
        if (first_group != 0) {
            ((struct Widget *)(first_group))->Widget_Destroy();
            first_group = g_controlGroups;
        }
    }
    return 0;
}

/* 0x45cdb0 */
uint32_t AM_FASTCALL Widget_SetFlagsOrReset(void *flags_address, uint32_t mask)
{
    if (mask != 0) {
        *(uint32_t *)flags_address |= mask;
        return 0;
    }
    *(uint32_t *)flags_address = 0;
    return 0;
}

/* 0x45cdd0 */
uint32_t AM_FASTCALL Widget_ClearFlags(void *flags_address, uint32_t mask)
{
    if (mask != 0) {
        uint32_t *flags_pointer = (uint32_t *)flags_address;
        *flags_pointer &= ~mask;
    }
    return 0;
}

/* 0x45cde0 */
uint32_t ObjUntyped::Widget_GetFlags(void)
{
    void * flags_address = (void *)this;
    return *(uint32_t *)flags_address;
}

/* 0x45cdf0 */
uint32_t AM_FASTCALL Widget_MatchFlags(void *flags_address, uint32_t mask)
{
    uint32_t flags_match = 0;
    if (mask == 0) {
        if (*(uint32_t *)flags_address == 0) {
            flags_match = 1;
        }
    } else {
        if ((*(uint32_t *)flags_address & mask) == mask) {
            flags_match = 1;
        }
    }
    return flags_match;
}

/* 0x45ce10 */
uint32_t AM_FASTCALL Widget_SetOrigin(struct Widget *group, void *origin)
{
    const int16_t *origin_pair = (const int16_t *)origin;
    group->origin_x = origin_pair[0];
    group->origin_y = origin_pair[1];
    return 0;
}
