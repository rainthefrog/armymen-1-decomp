#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x45da70 */
uint32_t Widget::Campaign_InitFiles(void)
{
    struct Widget * group = this;
    g_unused_6a4f60 = 0;
    g_unused_6a4f64 = 0;
    return (uint32_t)((struct Widget *)((uint32_t)group))->Campaign_LoadFiles();
}

/* 0x45da90 */
uint32_t Campaign_FreeFileNames(void)
{
    void **file_name_slot = (void **)a_6a4f60;
    do {
        if (*file_name_slot != 0) {
            lib_free(*file_name_slot);
            *file_name_slot = 0;
        }
        file_name_slot++;
    } while ((uint32_t)file_name_slot < (uint32_t)(a_6a4f60 + 8));
    return 0;
}

/* 0x45dac0 */
int32_t AM_FASTCALL Campaign_InitMissionControls(struct Widget *group, struct AiDefaultSubRecord *scenario)
{

    int16_t scheme_index = (int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0();
    struct ControlColorScheme *rec = g_colorSchemes[scheme_index];

    Widget_SetText(group, scenario->smack_file_name);

    uint32_t selection_key = (uint32_t)scenario->scenario_id << 16;
    struct tagPOINTS pos;
    pos.x = 0x28;
    pos.y = 0x2c;

    int32_t mission_index = 0;
    if (scenario->mission_count > 0) {
        void **child_slot = group->children;
        struct AiDefaultLeafRecord *leaf = scenario->missions;

        do {
            struct Control *obj = (struct Control *)*child_slot;
            uint32_t flags = leaf->mission_status;
            uint32_t state_colour;

            if ((flags & 5U) == 5U) {
                state_colour = 0x11U;
            } else if ((flags & 1U) == 1U) {
                if ((obj->flags & 2U) == 2U) {
                    state_colour = (uint32_t)rec->alternate_state_color;
                } else {
                    state_colour = (uint32_t)rec->alternate_text_color;
                }
            } else {
                state_colour = (uint32_t)rec->alternate_state_color;
            }

            Control_SetStateColor(obj, 0, state_colour);
            Control_Translate(obj, (const struct Bounds *)(&pos));
            Control_SetText(obj, leaf->mission_text);

            selection_key = (selection_key & 0xffff0000U) | (uint32_t)leaf->mission_id;
            Control_SetSelectionKey((struct Control *)((int32_t)(intptr_t)obj), selection_key);
            Control_SetEventHandler((void *)((int32_t)(intptr_t)obj), 2U, (uint32_t)(uintptr_t)am_fnaddr_of(&Control::Mission_StartSelectedMap));

            if (leaf->mission_status == 0U) {
                Control_SetFlagsOrReset(obj, 2U);
            } else {
                Control_ClearFlagsOrReset(obj, 7U);
            }

            obj->needs_redraw = 1;
            pos.y += 0x14;
            child_slot++;
            mission_index++;
            leaf++;
        } while (mission_index < scenario->mission_count);
    }

    return mission_index;
}

/* 0x45dc10 */
int32_t Widget::Campaign_LoadFiles(void)
{
    struct Widget * group = this;
    char file_pattern[0x40];
    WIN32_FIND_DATAA file_record;
    HANDLE search_handle;
    char **file_names = (char **)a_6a4f60;
    int32_t file_count = 0;

    Campaign_FreeFileNames();
    ((struct ObjUntyped *)((int32_t)(uintptr_t)g_campaignsDirectory))->DriveManager_ChdirDotThenPath();

    strcpy(file_pattern, s_4c827c);
    search_handle = imp_FindFirstFileA(file_pattern, &file_record);
    if (search_handle != INVALID_HANDLE_VALUE) {
        do {
            if (&file_names[file_count] >= (char **)a_6a4fdc)
                break;
            if (strlen(file_record.cFileName) != 0) {
                uint32_t name_storage = lib_malloc(strlen(file_record.cFileName) + 1);
                char *file_name = (char *)(uintptr_t)name_storage;
                if (file_name == NULL)
                    return 0;
                strcpy(file_name, file_record.cFileName);
                file_names[file_count] = file_name;
                file_count++;
                ((struct ObjUntyped *)(file_record.cFileName))->Keywords_LoadInput();
            }
        } while (imp_FindNextFileA(search_handle, &file_record));
    }
    imp_FindClose(search_handle);
    file_names[file_count] = NULL;

    if ((int32_t)g_campaignCount > 4)
        ((struct Widget *)((int32_t)(uintptr_t)group))->Widget_ClearConditionalChildFlags();
    ((struct Widget *)((uint32_t)(uintptr_t)group))->Campaign_InitControls((int32_t)g_campaignCount);
    return (int32_t)g_campaignCount;
}

/* 0x45dd60 */
uint32_t Widget::Campaign_InitControls(int32_t campaign_count)
{
    struct Widget * group = this;
    int16_t row_offset[2];
    int32_t campaign_index;

    row_offset[0] = 0;
    row_offset[1] = 0x46;

    for (campaign_index = 0; campaign_index < campaign_count; campaign_index++) {
        Campaign_InitControl(group, (struct CampaignDescriptor *)g_campaignRecords[campaign_index], row_offset, campaign_index);
        row_offset[1] += 0x28;
    }

    return 1;
}

/* 0x45ddb0 */
uint32_t AM_FASTCALL Campaign_InitControl(struct Widget *group, struct CampaignDescriptor *campaign, int16_t *row_offset, int32_t child_index)
{
    struct Control *obj = (struct Control *)group->children[child_index];
    int16_t child_offset[2];

    int16_t *offset_pair = (int16_t *)(uintptr_t)((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Obj6a5050_GetAddrOfField0x40_45e9f0();

    child_offset[0] = (int16_t)(offset_pair[0] + row_offset[0]);
    child_offset[1] = (int16_t)(offset_pair[1] + row_offset[1]);

    Control_SetOffset((int32_t)(uintptr_t)obj, child_offset);
    Control_SetText(obj, (char *)campaign->text);
    Control_SetSelectionKey((struct Control *)((int32_t)(uintptr_t)obj), campaign->selection_key);
    Control_SetEventHandler((struct Control *)obj, 2, (uint32_t)(uintptr_t)am_fnaddr_of(&Game::Campaign_SelectAndOpenMissions));

    if (campaign->enabled != 0) {
        Control_ClearFlagsOrReset(obj, 7);
    } else {
        Control_SetFlagsOrReset(obj, 2);
    }
    return 1;
}

/* 0x45de50 */
uint32_t Widget::Widget_ClearConditionalChildFlags(void)
{
    struct Widget * group = this;
  int32_t child_index = 0;

  if (group->child_count > 0) {
    do {
      struct Control *entry = (struct Control *)group->children[child_index];
      uint32_t child_flags = entry->flags;

      if ((child_flags & 0x200) == 0x200) {
        entry->flags = child_flags & 0xfffffffc;
      }
      child_index++;
    } while (child_index < group->child_count);
  }

  return (uint32_t)group->child_count;
}

/* 0x45de90 */
uint32_t Widget::Widget_SetConditionalChildFlags(void)
{
    struct Widget * group = this;

    int32_t count = group->child_count;

    if (count <= 0) {
        return (uint32_t)count;
    }

    void **child_slot = group->children;
    uint32_t child_index = 0;

    do {
        uint32_t *flags_address = (uint32_t *)*child_slot;
        uint32_t child_flags = *flags_address;
        if ((child_flags & 0x200) == 0x200) {
            *flags_address = child_flags | 1;
        }
        child_slot++;
        child_index++;
    } while (child_index < (uint32_t)count);

    return (uint32_t)count;
}

/* 0x45ded0 */
uint32_t AM_FASTCALL Widget_Translate(int32_t group_address, void *displacement, int32_t child_mode)
{
    struct Widget *group = (struct Widget *)group_address;
    const struct Bounds *delta = (const struct Bounds *)displacement;
    POINTS *position;

    position = (POINTS *)((struct ObjUntyped *)(group_address))->Widget_GetOrigin();
    position->x = (int16_t)(position->x + delta->x);
    position->y = (int16_t)(position->y + delta->y);

    position = (POINTS *)((struct ObjUntyped *)(group_address))->Widget_GetTextPosition();
    position->x = (int16_t)(position->x + delta->x);
    position->y = (int16_t)(position->y + delta->y);

    if (child_mode == 0) {
        return 0;
    }

    struct Bounds step;
    step.x = 0;
    step.y = 0;
    step.width = 0;
    step.height = 0;
    for (int32_t i = 0; i < group->child_count; i++) {
        switch (child_mode) {
        case 1:
            Control_Translate((struct Control *)group->children[i], delta);
            break;
        case 2:
            Control_Translate((struct Control *)group->children[i], &step);
            step.x = (int16_t)(step.x + delta->x);
            step.y = (int16_t)(step.y + delta->y);
            break;
        }
    }
    return (uint32_t)group->child_count;
}

/* 0x45df70 */
uint32_t Widget::Widget_RequestRedraw(void)
{
    struct Widget * group = this;
    int32_t child_index = 0;
    if (group->child_count > 0) {
        void **child_slot = group->children;
        do {
            ((struct Control *)*child_slot)->needs_redraw = 1;
            child_index++;
            child_slot++;
        } while (child_index < group->child_count);
    }
    group->needs_redraw = 1;
    return (uint32_t)child_index;
}

/* 0x45dfb0 */
uint32_t ObjUntyped::Obj45cc50_CallOnChildren_45dfb0(void)
{
    void * group_address = (void *)this;
    uint32_t *group_words = (uint32_t *)group_address;
    ((struct Widget *)(group_address))->Widget_GetBox();
    if ((group_words[0] & 0x8000000) != 0x8000000) {
        int32_t child_count = group_words[0x39];
        int32_t child_index = 0;
        uint32_t *child_slot = &group_words[0x3a];
        if (child_count > 0) {
            do {
                Obj_FirstDwordBit0();
                child_index++;
                child_slot++;
            } while (child_index < child_count);
        }
    }
    return 0;
}

/* 0x45e000 */
uint32_t Control_InitRegistry(void)
{

    {
        uint32_t *control_slot = (uint32_t *)a_6a5058;
        int remaining_slots = 0x100;
        while (remaining_slots > 0) {
            *control_slot = 0;
            control_slot++;
            remaining_slots--;
        }
    }

    {
        uint32_t *control_slot = (uint32_t *)a_6a5058;
        int remaining_slots = 0x100;
        while (remaining_slots > 0) {
            *control_slot = 0;
            control_slot++;
            remaining_slots--;
        }
    }

    {
        const char *default_name = s_4bd368;
        uint32_t remaining_bytes = 0xffffffff;
        const char *name_cursor = default_name;
        char character;
        do {
            if (remaining_bytes == 0) break;
            remaining_bytes--;
            character = *name_cursor;
            name_cursor++;
        } while (character != '\0');

        uint32_t name_length = ~remaining_bytes - 1;

        g_controlCount = 0;
        g_hoveredControl = 0;
        g_activeControl = 0;
        g_defaultPlayerNameLength = name_length;
    }

    SharedControl_CreateFirst();
    SharedControl_CreateSecond();
    SharedControl_CreateThird();
    SharedControl_CreateFifth();

    return 0;
}

/* 0x45e060 */
void Control_FreeRegistry(void)
{
    SharedControl_DestroyFifth();
    SharedControl_DestroyFourth();
    SharedControl_DestroyThird();
    SharedControl_DestroySecond();
    SharedControl_DestroyFirst();

    if (g_controlCount > 0) {
        int32_t control_index = 0;
        do {
            struct Control *entry = a_6a5058[control_index];
            if (entry != NULL) {
                if ((entry->flags & 0x800000u) == 0x800000u) {
                    if (entry->idle_image_name != 0) {
                        ((struct Image *)(&entry->idle_image))->Image_Release();
                    }
                    if (entry->hover_image_name != 0) {
                        ((struct Image *)(&entry->hover_image))->Image_Release();
                    }
                    if (entry->active_image_name != 0) {
                        ((struct Image *)(&entry->active_image))->Image_Release();
                    }
                    if (entry->alternate_image_name != 0) {
                        ((struct Image *)(&entry->alternate_image))->Image_Release();
                    }
                }
                lib_free(entry);
            }
            control_index++;
        } while (control_index < g_controlCount);
    }
}

/* 0x45e120 */
uint32_t SharedControl_DestroyAll(void)
{
    SharedControl_DestroyFifth();
    SharedControl_DestroyFourth();
    SharedControl_DestroyThird();
    SharedControl_DestroySecond();
    return SharedControl_DestroyFirst();
}

/* 0x45e140 */
uint32_t AM_FASTCALL Control_Create(uint32_t offset, uint32_t control_flags, void *parent_bounds)
{

    uint32_t screen_state = Screen_GetStateIndex();
    uint32_t path_index;
    if (screen_state < 5 || (screen_state > 6 && screen_state != 0x10)) {
        uint32_t player_slot = ((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0();
        path_index = (uint32_t)(int16_t)player_slot;
    } else {
        path_index = 4;
    }

    ((struct ObjUntyped *)((int32_t)((void **)a_4c8348)[path_index]))->DriveManager_ChdirDotThenPath();

    void *allocation = (void *)lib_malloc(0x338);
    uint32_t control_address = (uint32_t)allocation;
    if (allocation) {
        uint32_t *control_words = (uint32_t *)allocation;
        uint32_t word_index;
        for (word_index = 0; word_index < 0xce; word_index++) {
            control_words[word_index] = 0;
        }

        control_words[0] = control_flags;
        control_words[1] = 0;
        control_words[2] = 0;

        uint16_t *bounds_words = (uint16_t *)parent_bounds;
        ((uint16_t *)allocation)[0x2fc / 2] = bounds_words[0];
        ((uint16_t *)allocation)[0x2fe / 2] = bounds_words[1];
        ((uint16_t *)allocation)[0x300 / 2] = bounds_words[2];
        ((uint16_t *)allocation)[0x302 / 2] = bounds_words[3];

        control_words[0x3c / 4] = 1;

        Control_SetOffset((int32_t)allocation, (void *)offset);

        uint32_t is_shared = ((struct ObjUntyped *)(allocation))->Control_IsShared();
        if (is_shared == 0) {
            ((struct ObjUntyped *)((uint32_t)allocation))->Control_Register();
        }
    }
    return control_address;
}

/* 0x45e200 */
uint32_t Control::Control_ReleaseChild(void)
{
    struct Control * control = this;

    if (((struct ObjUntyped *)(control))->Control_IsShared() != 0) {
        control->offset_x = 0;
        control->offset_y = 0;
        return 0;
    }

    if (control == NULL) {
        return 0;
    }

    if ((control->flags & 0x800000u) != 0) {
        if (control->idle_image_name != 0) {
            ((struct Image *)(&control->idle_image))->Image_Release();
        }
        if (control->hover_image_name != 0) {
            ((struct Image *)(&control->hover_image))->Image_Release();
        }
        if (control->active_image_name != 0) {
            ((struct Image *)(&control->active_image))->Image_Release();
        }
        if (control->alternate_image_name != 0) {
            ((struct Image *)(&control->alternate_image))->Image_Release();
        }
    }

    ((struct Control *)((int32_t)(intptr_t)control))->Control_Unregister();
    lib_free(control);
    return 0;
}

/* 0x45e2a0 */
uint32_t Control::Control_Destroy(void)
{
    struct Control * control = this;

    if (control == NULL)
        return 0;

    if ((control->flags & 0x800000u) != 0) {
        if (control->idle_image_name != 0)
            ((struct Image *)(&control->idle_image))->Image_Release();
        if (control->hover_image_name != 0)
            ((struct Image *)(&control->hover_image))->Image_Release();
        if (control->active_image_name != 0)
            ((struct Image *)(&control->active_image))->Image_Release();
        if (control->alternate_image_name != 0)
            ((struct Image *)(&control->alternate_image))->Image_Release();
    }

    if (((struct ObjUntyped *)(control))->Control_IsShared() == 0)
        ((struct Control *)(control))->Control_Unregister();

    return lib_free(control);
}

/* 0x45e330 */
uint32_t Control_DestroyAll(void)
{
    while (1) {
        if (g_controlCount == 0) {
            break;
        }
        struct Control *ecx = g_playerList;
        if (ecx != 0) {
            ((struct Control *)(ecx))->Control_ReleaseChild();
        }
        if (g_controlCount == 0) {
            break;
        }
    }
    return 0;
}

/* 0x45e360 */
uint32_t Screen_ClearHoverAndActiveControls(void)
{
    g_hoveredControl = 0;
    g_activeControl = 0;
    return 0;
}

/* 0x45e370 */
uint32_t AM_FASTCALL Control_SetState(struct Control *control, uint32_t requested_state)
{
    if (requested_state == control->state && Screen_GetStateIndex() != 3)
        return 0;
    if (requested_state != control->state)
        control->previous_state = control->state;

    if (requested_state == 1) {
        struct Control * held;
        held = g_hoveredControl;
        if (held != NULL) {
            if (control != held && control != g_activeControl) {
                Control_SetState(held, 0);
                g_hoveredControl = control;
            }
        } else if (control != g_activeControl) {
            g_hoveredControl = control;
        }
        goto	store;
    }
    if (requested_state != 2) {
        if (requested_state == 0)
            control->flags &= ~0x800u;
        if (control == g_hoveredControl)
            g_hoveredControl = NULL;
        if (control == g_activeControl)
            g_activeControl = NULL;
        goto	store;
    }

    if (g_activeControl == control) {
        ((struct Control *)(NULL))->Player_ValidateEnteredName();
        return 0;
    }
    control->linked_control = g_activeControl;
    struct Control * prev;
    prev = g_activeControl;
    if (prev != NULL) {
        uint32_t control_flags;
        control_flags = prev->flags;
        if ((control_flags & 0x80000000u) == 0x80000000u) {
            if (((struct Control *)(control))->Player_ValidateEnteredName() != 0)
                return 0;
        } else if ((control_flags & 0x80000u) == 0x80000u) {
            memset(prev->text, 0, sizeof prev->text);
            ((struct ObjUntyped *)(g_activeControl))->Chat_EndTextEntry();
            goto	leave_prev;
        } else if ((control_flags & 0x8000u) == 0x8000u) {
            ((struct ObjUntyped *)(prev))->Input_EndBindingCapture();
            goto	leave_prev;
        }
    }

    uint32_t control_flags;
    control_flags = control->flags;
    if ((control_flags & 0x80000000u) == 0x80000000u) {
        int16_t scheme_index;
        scheme_index = (int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0();
        Control_SetBackgroundColorIndex(control, g_colorSchemes[scheme_index]->background_color_index);
        ((struct ObjUntyped *)(control->selection_key))->Player_SetSelectedIndex();
        int32_t player_row;
        player_row = control->selection_key;
        ((struct ObjUntyped *)(player_row))->Player_SetSelectedIndex();
        strcpy(g_playerName, control->text);
        strcpy(g_playerNames[player_row], g_playerName);
        Stats_UpdatePlayer(player_row, 1, 1);
        if (crt_strncmp(control->text, s_4bd368, g_defaultPlayerNameLength) == 0) {
            memset(control->text, 0, sizeof control->text);
            ((struct ObjUntyped *)(control))->Player_BeginNameEntry();
            requested_state = 3;
        }
    } else if ((control_flags & 0x80000u) == 0x80000u) {
        memset(control->text, 0, sizeof control->text);
        ((struct ObjUntyped *)(control))->Chat_BeginTextEntry();
        requested_state = 3;
    } else if ((control_flags & 0x8000u) == 0x8000u) {
        if (Screen_GetStateIndex() == 0x14)
            ((struct ObjUntyped *)(control))->Input_BeginJoystickBindingCapture();
        else
            ((struct ObjUntyped *)(control))->Input_BeginKeyboardBindingCapture();
        requested_state = 3;
    }
    g_activeControl = control;
    ((struct Control *)(control))->Screen_ResetOtherEntries();
    ((struct Control *)(control))->Screen_ResetOtherEntriesAndReturnGroup();
    if (g_hoveredControl != NULL) {
        if (g_hoveredControl != control)
            Control_SetState(g_hoveredControl, 0);
        g_hoveredControl = NULL;
    }
    Audio_PlaySound(0x419, 0x4001);

store:
    control->state = requested_state;
    control->needs_redraw = 1;
    Control_DispatchEvent(control, requested_state);
    return 0;

leave_prev:
    Screen_Invalidate();
    ((struct Control *)(control))->Screen_ResetOtherEntries();
    ((struct Control *)(control))->Screen_ResetOtherEntriesAndReturnGroup();
    return 0;
}

/* 0x45e640 */
uint32_t Control::Control_GetState(void)
{
    struct Control * control = this;
    return control->state;
}

/* 0x45e650 */
uint32_t AM_FASTCALL Control_SetFlagsOrReset(void *flags_address, uint32_t mask)
{
    if (mask != 0) {
        *(uint32_t *)flags_address = *(uint32_t *)flags_address | mask;
        return 0;
    }
    *(uint32_t *)flags_address = 0;
    return 0;
}

/* 0x45e670 */
uint32_t AM_FASTCALL Control_ClearFlagsOrReset(void *flags_address, uint32_t mask)
{
    if (mask != 0) {
        *(uint32_t *)flags_address = *(uint32_t *)flags_address & ~mask;
        return 0;
    }
    *(uint32_t *)flags_address = 0;
    return 0;
}

/* 0x45e690 */
uint32_t ObjUntyped::Control_GetFlags(void)
{
    void * flags_address = (void *)this;
    return *(uint32_t *)flags_address;
}

/* 0x45e6a0 */
uint32_t AM_FASTCALL Control_MatchFlags(void *flags_address, uint32_t mask)
{
    uint32_t flags_match = 0;
    uint32_t * flags_pointer = (uint32_t *)flags_address;
    if (mask == 0) {
        if (*flags_pointer == 0) {
            flags_match = 1;
        }
    } else {
        if ((*flags_pointer & mask) == mask) {
            flags_match = 1;
        }
    }
    return flags_match;
}

/* 0x45e6d0 */
uint32_t AM_FASTCALL Control_SetFontIndex(struct Control *control, uint32_t val)
{
    control->font_index = (int32_t)val;
    return 0;
}

/* 0x45e6e0 */
uint32_t ObjUntyped::fn_45e6e0(void)
{
    int32_t arg_1 = (int32_t)this;
    return ((struct NetConnection *)arg_1)->map_object_cell_alias;
}

/* 0x45e6f0 */
uint32_t AM_FASTCALL Control_SetText(void *control, char *text_source)
{
    struct Control *obj = (struct Control *)control;
    int16_t text_extent[4];
    const struct Bounds *state_bounds;
    uint32_t control_flags;
    int16_t x;

    if (text_source != 0) {
        if (((struct ObjUntyped *)((uint32_t)(uintptr_t)text_source))->Resource_IsIntegerId() != 0) {
            obj->idle_resource_id = (int32_t)(uintptr_t)text_source;
            if (imp_LoadStringA((HINSTANCE)(uintptr_t)g_moduleHandle,
                                (UINT)(uintptr_t)&obj->idle_image_name,
                                (LPSTR)obj->text, 0x40) == 0) {
                return 1;
            }
        } else {
            int32_t text_length = (int32_t)strlen(text_source);
            if (text_length > 0x40) {
                text_length = 0x40;
            }
            if (text_length != 0) {
                memcpy(obj->text, text_source, strlen(text_source) + 1);
            }
            obj->text[text_length] = 0;
        }
    } else {
        text_extent[0] = obj->idle_image_bounds.x;
        text_extent[1] = obj->idle_image_bounds.y;
        text_extent[2] = obj->idle_image_width;
        text_extent[3] = obj->idle_image_height;
        obj->text[0] = 0;
        if ((obj->flags & 0x800000) == 0x800000) {
            text_extent[0] = 0;
            text_extent[1] = 0;
            text_extent[2] = 0;
            text_extent[3] = 0;
        }
    }

    state_bounds = 0;
    if ((obj->flags & 0x800000) == 0x800000) {
        state_bounds = (const struct Bounds *)(uintptr_t)((struct Control *)(obj))->Control_GetStateBounds();
    }

    if (obj->text[0] != 0) {
        text_extent[0] = 0;
        text_extent[1] = 0;
        text_extent[3] = 0;
        if (Text_MeasureOnPrimary(obj->text, text_extent, obj->font_index) != 0) {
            return 1;
        }
    }

    control_flags = obj->flags;
    if ((control_flags & 0x4000000) == 0x4000000) {
        if ((control_flags & 0x800000) == 0x800000) {
            x = (int16_t)(((state_bounds->width - text_extent[2]) >> 1) + obj->box_x +
                          obj->offset_x + state_bounds->x);
        } else {
            obj->offset_x = 0;
            x = (int16_t)(((obj->box_width - text_extent[2]) >> 1) + obj->box_x);
        }
    } else {
        if ((control_flags & 0x800000) == 0x800000) {
            x = (int16_t)(((state_bounds->width - text_extent[2]) >> 1) + obj->box_x +
                          obj->offset_x + state_bounds->x);
        } else {
            x = (int16_t)(obj->box_x + obj->offset_x);
        }
    }
    obj->text_x = x;
    obj->text_y = (int16_t)(obj->box_y + obj->offset_y);
    if ((control_flags & 0x800000) == 0x800000) {
        obj->offset_y = 0;
    }
    obj->text_width = text_extent[2];
    obj->text_height = text_extent[3];
    obj->needs_redraw = 1;
    return 0;
}

/* 0x45e920 */
int32_t ObjUntyped::Control_GetText(void)
{
    int32_t control = (int32_t)this;
    return control + 0x44;
}

/* 0x45e930 */
uint32_t AM_FASTCALL Control_SetBackgroundColorIndex(struct Control *control, int32_t value)
{
    control->background_color_index = value;
    return 0;
}

/* 0x45e940 */
uint32_t Control::Control_GetBackgroundColorIndex(void)
{
    struct Control * control = this;
    return (uint32_t)control->background_color_index;
}

/* 0x45e950 */
uint32_t AM_FASTCALL Control_SetStateColor(struct Control *control, int32_t state_index, uint32_t colour_index)
{
    control->state_colors[state_index] = colour_index;
    return 0U;
}

/* 0x45e960 */
uint32_t AM_FASTCALL Control_GetStateColor(struct NetConnection *control, uint32_t state_index)
{
    return (uint32_t)control->field_0x014_by_index[state_index];
}

/* 0x45e970 */
uint32_t AM_FASTCALL Control_SetStateImage(uint32_t control, uint32_t state_index, uint32_t image_source)
{
    return Control_LoadStateImage((struct Control *)((void *)control), (char *)image_source, (unsigned int)((void *)state_index));
}

/* 0x45e980 */
int32_t AM_FASTCALL Control_GetStateImage(int32_t control, uint32_t state_index)
{
    if (state_index > 4U) {
        return control;
    }
    switch (state_index) {
        case 0:
            return control + 0x1cc;
        case 1:
            return control + 0x214;
        case 2:
        case 3:
            return control + 0x25c;
        case 4:
            return control + 0x2a4;
        default:
            return control;
    }
}

/* 0x45e9d0 */
uint32_t AM_FASTCALL Control_SetOffset(int32_t control, void *offset)
{
    struct Control *obj = (struct Control *)control;
    uint16_t *offset_pair = (uint16_t *)offset;
    obj->offset_x = offset_pair[0];
    obj->offset_y = offset_pair[1];
    return 0;
}

/* 0x45e9f0 */
int32_t ObjUntyped::Obj6a5050_GetAddrOfField0x40_45e9f0(void)
{
    int32_t control = (int32_t)this;
    return control + 0x40;
}

/* 0x45ea00 */
uint32_t AM_FASTCALL Control_SetStateBounds(struct Control *control, uint32_t state_index, struct Bounds *state_bounds)
{
    struct Bounds *dst;

    switch (state_index) {
    case 0:
    case 4:
        dst = &control->idle_image_bounds;
        break;
    case 1:
        dst = &control->hover_image_bounds;
        break;
    case 2:
    case 3:
        dst = &control->active_image_bounds;
        break;
    default:
        dst = state_bounds;
        break;
    }

    dst->x = state_bounds->x;
    dst->y = state_bounds->y;
    dst->width = state_bounds->width;
    dst->height = state_bounds->height;
    return 0;
}

/* 0x45ea70 */
int32_t Control::Control_GetStateBounds(void)
{
    struct Control * control = this;
    uint32_t state_index = control->state;
    if (state_index > 4) {
        return (int32_t)control;
    }
    switch (state_index) {
    case 0:
        return (int32_t)&control->idle_image_bounds;
    case 1:
        return (int32_t)&control->hover_image_bounds;
    case 2:
    case 3:
        return (int32_t)&control->active_image_bounds;
    case 4:
        return (int32_t)&control->idle_image_bounds;
    }
    return (int32_t)control;
}

/* 0x45eac0 */
uint32_t AM_FASTCALL Control_SetSelectionKey(struct Control *control, uint32_t arg_2)
{
    control->selection_key = (int32_t)arg_2;
    return 0;
}

/* 0x45ead0 */
uint32_t Control::Control_GetSelectionKey(void)
{
    struct Control * control = this;
    return (uint32_t)control->selection_key;
}

/* 0x45eae0 */
uint32_t AM_FASTCALL Control_SetEventHandler(void *control, uint32_t event_index, uint32_t event_handler)
{

    if (event_index > 3) {
        return 0;
    }

    switch (event_index) {
    case 0:
        ((struct NetConnection *)control)->reset_handler = event_handler;
        break;
    case 1:
        ((struct NetConnection *)control)->session_slot_count = event_handler;
        break;
    case 2:
        ((struct NetConnection *)control)->shadow_run_word = event_handler;
        break;
    case 3:
        ((struct NetConnection *)control)->unused_034 = event_handler;
        break;
    }

    return 0;
}

/* 0x45eb30 */
uint32_t AM_FASTCALL Control_DispatchEvent(struct Control *control, uint32_t event_index)
{
  if (event_index > 4) {
    return 0;
  }
  switch (event_index) {
  case 0:
    control->flags &= ~0x800u;
    if (control->reset_handler != 0) {
      return ((uint32_t (AM_FASTCALL *)(void *, uint32_t))(uintptr_t)control->reset_handler)(control, 0);
    }
    return 0;
  case 1:
    if (control->hover_handler != 0) {
      return ((uint32_t (AM_FASTCALL *)(void *, uint32_t))(uintptr_t)control->hover_handler)(control, 1);
    }
    return 0;
  case 2:
    if (control->activate_handler != 0 && (control->flags & 0x800) != 0x800) {
      return ((uint32_t (AM_FASTCALL *)(void *, uint32_t))control->activate_handler)(control, 0);
    }
    return 0;
  case 3:
    control->flags &= ~0x800u;
    if (control->text_handler != 0) {
      return ((uint32_t (AM_FASTCALL *)(void *, uint32_t))(uintptr_t)control->text_handler)(control, 3);
    }
    return 0;
  case 4:
    control->flags &= ~0x800u;
    return 0;
  default:
    return 0;
  }
}

enum { FLAG_BIT22 = 1 << 22 };

/* 0x45eba0 */
uint32_t AM_FASTCALL Control_LoadStateImage(struct Control *control, char *image_source, uint32_t state_index)
{

    const char **resource_slot = NULL;
    int32_t *idle_resource_slot = NULL;
    struct Image *image;
    struct Bounds *bounds;
    char *image_name;
    uint32_t load_flags;
    int32_t name_length;

    switch (state_index) {
    case 0:
        idle_resource_slot = &control->idle_resource_id;
        image = &control->idle_image;
        bounds = &control->idle_image_bounds;
        image_name = (char *)&control->idle_image_name;
        break;
    case 1:
        resource_slot = &control->hover_resource_id;
        image = &control->hover_image;
        bounds = &control->hover_image_bounds;
        image_name = (char *)&control->hover_image_name;
        break;
    case 2:
    case 3:
        resource_slot = &control->active_resource_id;
        image = &control->active_image;
        bounds = &control->active_image_bounds;
        image_name = (char *)&control->active_image_name;
        break;
    case 4:
        resource_slot = &control->alternate_resource_id;
        image = &control->alternate_image;
        bounds = &control->idle_image_bounds;
        image_name = (char *)&control->alternate_image_name;
        break;
    default:
        resource_slot = NULL;
        image = (struct Image *)state_index;
        bounds = NULL;
        image_name = (char *)state_index;
        break;
    }

    if (image_name != NULL && image_name[0] != 0) {
        ((struct Image *)(image))->Image_Release();
        image_name[0] = 0;
    }

    if (image_source != NULL) {
        name_length = (int32_t)strlen(image_source);
        if (name_length > 0x40)
            name_length = 0x40;
        if (name_length != 0)
            strcpy(image_name, image_source);
        image_name[name_length] = 0;
        load_flags = ((control->flags & FLAG_BIT22) != FLAG_BIT22) + 0x40;
        if (((struct ObjUntyped *)((uint32_t)image_source))->Resource_IsIntegerId() != 0) {
            image_name[name_length] = 0;
            if (idle_resource_slot != NULL)
                *idle_resource_slot = (int32_t)(uintptr_t)image_source;
            else
                *resource_slot = image_source;
            if (Image_LoadBitmap(image, (const char *)((uint32_t)image_source), load_flags) == 0)
                return 1;
            if (Image_GetBounds(image, bounds) != 0)
                return 1;
        } else {
            if (idle_resource_slot != NULL)
                *idle_resource_slot = 0;
            else
                *resource_slot = NULL;
            if (image_name[0] != 0) {
                if (Image_LoadBitmap(image, (const char *)((uint32_t)image_name), load_flags) == 0)
                    return 1;
                if (Image_GetBounds(image, bounds) != 0)
                    return 1;
            }
        }
    }

    control->needs_redraw = 1;
    return 0;
}

/* 0x45ed90 */
uint32_t AM_FASTCALL Control_ContainsPoint(struct Control *control, const struct tagPOINTS *point)
{
    uint32_t state_index = ((struct Control *)((int32_t)control))->Control_GetState();
    uint32_t control_flags = control->flags;
    const volatile struct Bounds *hit_bounds = NULL;
    struct Bounds translated;

    if (control_flags & 0x00800000) {
        switch (state_index) {
        case 0:
        case 4:
            hit_bounds = &control->idle_image_bounds;
            break;
        case 1:
            hit_bounds = &control->hover_image_bounds;
            break;
        case 2:
        case 3:
            hit_bounds = &control->active_image_bounds;
            break;
        }

        translated.x = (int16_t)(control->offset_x + control->box_x + hit_bounds->x);
        translated.y = (int16_t)(control->offset_y + control->box_y + hit_bounds->y);
        translated.width = hit_bounds->width;
        translated.height = hit_bounds->height;
        hit_bounds = &translated;
    }

    if (control_flags & 0x08000000) {
        if (control_flags & 0x00800000) {
            if (control->text_x < translated.x)
                translated.x = control->text_x;
            if (control->text_y < translated.y)
                translated.y = control->text_y;
            if (control->text_width > translated.width)
                translated.width = control->text_width;
            if (control->text_height > translated.height)
                translated.height = control->text_height;
        } else {
            hit_bounds = &control->text_bounds;
        }
    } else if (control_flags & (0x80000000u | 0x00080000)) {
        hit_bounds = &control->text_bounds;
    } else if (control_flags & 0x00008000) {
        hit_bounds = &control->container_bounds;
    }

    int16_t left = hit_bounds->x;
    int16_t top = hit_bounds->y;
    int16_t right = (int16_t)(left + hit_bounds->width);
    int16_t bottom = (int16_t)(top + hit_bounds->height);
    int16_t point_x = point->x;
    int16_t point_y = point->y;

    return point_x >= left && point_x < right && point_y >= top && point_y < bottom;
}

/* 0x45ef20 */
uint32_t AM_FASTCALL Control_ExcludesPoint(struct Control *control, const void *point)
{

    uint32_t state_index;
    const int16_t *hit_bounds;
    int16_t r_left, r_top, r_right, r_bottom;
    int16_t test_left, test_top;
    uint32_t point_inside;

    state_index = ((struct Control *)(control))->Control_GetState();

    if ((int32_t)state_index > 4) {
        hit_bounds = (const int16_t *)point;
    } else {
        switch (state_index) {
        case 0:
        case 4:
            hit_bounds = (const short *)(&control->idle_image_bounds);
            break;
        case 1:
            hit_bounds = (const short *)(&control->hover_image_bounds);
            break;
        case 2:
        case 3:
            hit_bounds = (const short *)(&control->active_image_bounds);
            break;
        default:
            hit_bounds = (const int16_t *)point;
            break;
        }
    }

    uint32_t control_flags = control->flags;

    if ((control_flags & 0x8000000u) == 0x8000000u) {
        hit_bounds = (const short *)(&control->text_bounds);
    }
    if ((control_flags & 0x80000000u) == 0x80000000u) {
        hit_bounds = (const short *)(&control->text_bounds);
    } else if ((control_flags & 0x80000u) == 0x80000u) {
        hit_bounds = (const short *)(&control->text_bounds);
    } else if ((control_flags & 0x8000u) == 0x8000u) {
        hit_bounds = (const short *)(&control->container_bounds);
    }

    r_left = hit_bounds[0];
    r_top = hit_bounds[1];
    r_right = hit_bounds[2];
    r_bottom = hit_bounds[3];

    test_left = ((const int16_t *)point)[0];
    test_top = ((const int16_t *)point)[1];

    r_left -= 8;
    r_top -= 8;
    r_right += r_left;
    r_bottom += r_top;

    point_inside = 1;
    if ((int16_t)test_left < (int16_t)r_left) {
        point_inside = 0;
    } else if ((int16_t)test_left >= (int16_t)r_right) {
        point_inside = 0;
    } else if ((int16_t)test_top < (int16_t)r_top) {
        point_inside = 0;
    } else if ((int16_t)test_top >= (int16_t)r_bottom) {
        point_inside = 0;
    }

    return !point_inside;
}

/* 0x45f020 */
void Control::Control_Redraw(void)
{
    struct Control * control = this;
    struct ControlColorScheme *rec;
    const uint32_t *colour_table = (const uint32_t *)a_4cf8e0;
    RECT redraw_rect;

    if (control->needs_redraw == 0 || (control->flags & 1) == 1)
        return;

    rec = g_colorSchemes[(int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0()];

    if ((control->flags & 0x800000) == 0x800000) {
        struct Image *image;
        const struct Bounds *image_bounds;

        switch (control->state) {
        case 0:
            image = &control->idle_image;
            image_bounds = &control->idle_image_bounds;
            break;
        case 1:
            image = &control->hover_image;
            image_bounds = &control->hover_image_bounds;
            break;
        case 2:
        case 3:
            image = &control->active_image;
            image_bounds = &control->active_image_bounds;
            break;
        case 4:
            image = &control->alternate_image;
            image_bounds = &control->idle_image_bounds;
            break;
        default:
            image = (struct Image *)rec;
            image_bounds = (const struct Bounds *)rec;
            break;
        }
        redraw_rect.left = control->offset_x + control->box_x + image_bounds->x;
        redraw_rect.top = image_bounds->y + control->offset_y + control->box_y;
        redraw_rect.right = image->source_rect.right + redraw_rect.left;
        redraw_rect.bottom = image->source_rect.bottom + redraw_rect.top;
        ((struct ObjUntyped *)((uint32_t)&redraw_rect))->Cursor_RestoreOverlappingBackground();
        if (image != 0)
            Image_BlitToPrimary(image, redraw_rect.left, redraw_rect.top);
    }

    if ((control->flags & 0x8000000) == 0x8000000) {
        uint32_t first, second;

        if (control->text[0] == 0) {
            control->needs_redraw = 0;
            return;
        }
        redraw_rect.left = control->text_x;
        redraw_rect.top = control->text_y;
        redraw_rect.right = control->text_width + control->text_x;
        redraw_rect.bottom = control->text_height + control->text_y;
        ((struct ObjUntyped *)((uint32_t)&redraw_rect))->Cursor_RestoreOverlappingBackground();
        first = colour_table[control->state_colors[control->state]];
        second = colour_table[control->background_color_index];
        ((struct ObjUntyped *)(1))->Text_SetTransparentBackground();
        if ((control->flags & 2) == 2) {
            first = colour_table[rec->alternate_state_color];
            second = 0;
        } else if (control->state != 1) {
            second = 0;
        }
        Text_SetColors(first, second);
        Text_DrawOnSurface(g_primarySurface, g_primaryRect->left + redraw_rect.left,
                     g_primaryRect->top + redraw_rect.top, control->text, control->font_index, 0);
    } else if ((control->flags & 0x80000000) == 0x80000000) {
        Control_DrawTextWithFill(control, control->flags & 0x8000000);
    } else if ((control->flags & 0x80000) == 0x80000) {
        Control_DrawTextWithFill(control, control->flags & 0x80000);
    } else if ((control->flags & 0x8000) == 0x8000) {
        ((struct Control *)((int32_t)control))->Control_DrawText();
    }
    control->needs_redraw = 0;
}

/* 0x45f280 */
void AM_FASTCALL Control_DrawTextWithFill(struct Control *control, uint32_t edx)
{
    struct ControlColorScheme *rec;
    const uint32_t *colour_table = (const uint32_t *)a_4cf8e0;
    uint32_t back, first;
    int32_t width, indent;
    RECT redraw_rect;

    (void)edx;
    rec = g_colorSchemes[(int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0()];
    back = colour_table[control->background_color_index];
    first = colour_table[control->state_colors[control->state]];

    if ((control->flags & 0x80000) != 0x80000) {
        redraw_rect.left = control->box_x + 22;
        redraw_rect.top = control->text_y - 2;
        redraw_rect.right = control->box_width + redraw_rect.left - 44;
        redraw_rect.bottom = redraw_rect.top + control->text_height + 2;
        ((struct ObjUntyped *)((uint32_t)&redraw_rect))->Cursor_RestoreOverlappingBackground();
        if (control->input_mode != 0 || (control->flags & 0x40000000) == 0x40000000)
            Surface_FillPrimaryRect(&redraw_rect, back);
    } else {
        redraw_rect.left = control->box_x;
        redraw_rect.top = control->text_y - 2;
        redraw_rect.right = control->box_width + redraw_rect.left;
        redraw_rect.bottom = redraw_rect.top + control->text_height + 2;
        ((struct ObjUntyped *)((uint32_t)&redraw_rect))->Cursor_RestoreOverlappingBackground();
        Surface_FillPrimaryRect(&redraw_rect, back);
    }

    width = control->text_width;
    if (control->text[0] != 0) {
        if ((control->flags & 0x4000000) == 0x4000000) {
            int16_t text_extent[4];

            text_extent[0] = 0;
            text_extent[1] = 0;
            if (Text_MeasureOnPrimary(control->text, text_extent, control->font_index) != 0)
                return;
            width = control->text_width;
            indent = (width - text_extent[2]) >> 1;
        } else {
            indent = 0;
        }
    } else if ((control->flags & 0x4000000) == 0x4000000) {
        indent = width >> 1;
    } else {
        indent = 0;
    }

    redraw_rect.left = control->text_x + indent;
    redraw_rect.top = control->text_y;
    redraw_rect.right = redraw_rect.left + width;
    redraw_rect.bottom = control->text_y + control->text_height;
    ((struct ObjUntyped *)(0))->Text_SetTransparentBackground();

    if ((control->flags & 2) == 2) {
        first = colour_table[rec->alternate_state_color];
        ((struct ObjUntyped *)(1))->Text_SetTransparentBackground();
        back = 0;
    } else if (control->state != 2 && control->state != 3) {
        ((struct ObjUntyped *)(1))->Text_SetTransparentBackground();
        back = 0;
    }
    Text_SetColors(first, back);

    if (control->text[0] != 0)
        Text_DrawOnSurface(g_primarySurface, g_primaryRect->left + redraw_rect.left,
                     g_primaryRect->top + redraw_rect.top, control->text, control->font_index, 0);
}

/* 0x45f480 */
uint32_t Control::Control_DrawText(void)
{
    struct Control * control = this;
    uint32_t *colour_table = (uint32_t *)a_4cf8e0;
    int32_t scheme_index = (int16_t)(uint16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0();
    uint32_t background_colour = colour_table[control->background_color_index];
    uint32_t text_colour = colour_table[control->state_colors[control->state]];
    struct ControlColorScheme *record = g_colorSchemes[scheme_index];
    int32_t redraw_rect[4];

    redraw_rect[0] = control->text_x;
    redraw_rect[1] = control->text_y;
    redraw_rect[2] = control->text_width + control->text_x;
    redraw_rect[3] = control->text_height + control->text_y;
    ((struct ObjUntyped *)((uint32_t)(uintptr_t)&redraw_rect[0]))->Cursor_RestoreOverlappingBackground();

    ((struct ObjUntyped *)(control->background_color_index ? 0 : 1))->Text_SetTransparentBackground();

    if ((control->flags & 2) == 2) {
        text_colour = colour_table[record->alternate_state_color];
        background_colour = 0;
    } else if (control->state != 1) {
        background_colour = 0;
    }
    Text_SetColors(text_colour, background_colour);

    if (control->text[0] != 0) {
        Text_DrawOnSurface(g_primarySurface,
                     (uint32_t)(g_primaryRect->left + redraw_rect[0]),
                     (int32_t)(g_primaryOriginY + redraw_rect[1]),
                     control->text,
                     control->font_index,
                     NULL);
    }
    return 0;
}

/* 0x45f570 */
uint32_t Control_DispatchResetToAll(void)
{
    int32_t control_count = g_controlCount;
    int32_t control_index = 0;

    if (control_count <= 0) {
        return 0;
    }

    struct Control **ptr = a_6a5058;

    do {
        struct Control *obj = *ptr;
        if (obj != NULL) {
            ((struct Control *)(obj))->Control_GetState();
            Control_DispatchEvent(obj, 0);
        }
        control_index++;
        ptr++;
    } while (control_index < control_count);

    return 0;
}

/* 0x45f5b0 */
uint32_t ObjUntyped::Control_DispatchStateEvent(void)
{
    uint32_t control = (uint32_t)this;
    uint32_t state_index = ((struct Control *)(control))->Control_GetState();
    uint32_t handler_result = Control_DispatchEvent((struct Control *)control, state_index);
    if (handler_result == 1) {
        return state_index;
    }
    return 0;
}

/* 0x45f5d0 */
uint32_t ObjUntyped::Control_NeedsRedraw(void)
{
    int32_t control = (int32_t)this;
    return ((struct Control *)control)->needs_redraw;
}

/* 0x45f5e0 */
struct Control * ObjUntyped::Control_FindAtPoint(void)
{
    const struct tagPOINTS * point = (const struct tagPOINTS *)this;
    int32_t control_found = 0;
    int32_t control_index = 0;

    while (control_index < g_controlCount) {
        struct Control *obj = a_6a5058[control_index];
        uint32_t control_flags = obj->flags;

        if (control_flags != 0 && (control_flags & 0xf) == 0 && Control_ContainsPoint(obj, point) != 0) {
            control_found = 1;
            break;
        }
        control_index++;
    }

    if (control_found) {
        return a_6a5058[control_index];
    }
    return NULL;
}

/* 0x45f650 */
uint32_t Control_ResetAll(void)
{
    int32_t control_count = g_controlCount;
    if (control_count <= 0) {
        return 0;
    }
    struct Control **ptr = (struct Control ** )(g_playerList);
    int32_t control_index = 0;
    do {
        Control_SetState(*ptr, 0);
        ptr++;
        control_index++;
    } while (control_index < control_count);
    return 0;
}

/* 0x45f680 */
uint32_t ObjUntyped::Control_ResetState(void)
{
    void * control = (void *)this;
    return Control_SetState((struct Control *)(control), 0);
}

/* 0x45f690 */
uint32_t ObjUntyped::Screen_ClearHoverOutsideControl(void)
{
    uint32_t point = (uint32_t)this;
    struct Control *obj = g_hoveredControl;
    if (obj != 0) {
        if (obj != g_activeControl) {
            uint32_t point_outside = Control_ExcludesPoint(obj, (void *)point);
            if (point_outside != 0) {
                Control_SetState(obj, 0);
                return 0;
            }
        }
    }
    return 0;
}

/* 0x45f6c0 */
uint32_t ObjUntyped::Control_Register(void)
{
    uint32_t control = (uint32_t)this;
    uint32_t *idx_ptr = (uint32_t *)a_6a5058;
    uint32_t *control_table = (uint32_t *)a_6a5058;
    uint32_t control_index = g_controlCount;
    control_table[control_index] = control;
    g_controlCount = control_index + 1;
    return 0;
}

/* 0x45f6e0 */
uint32_t Control::Control_Unregister(void)
{
    struct Control * control = this;

    int32_t control_count = g_controlCount;
    int32_t control_index = 0;
    struct Control **table = a_6a5058;

    while (control_index < control_count && table[control_index] != control) {
        ++control_index;
    }

    if (control_index < control_count) {
        --control_count;
        table[control_index] = NULL;
        for (; control_index < control_count; ++control_index) {
            table[control_index] = table[control_index + 1];
        }
        g_controlCount = control_count;
        table[control_count] = NULL;
    }

    return (uint32_t)(uintptr_t)&table[control_index];
}

/* 0x45f750 */
uint32_t ObjUntyped::Control_IsShared(void)
{
    void * flags_address = (void *)this;
    uint32_t is_shared = 0;
    uint32_t control_flags = *(uint32_t *)flags_address;
    uint8_t low_flags = (uint8_t)control_flags;

    if (((((low_flags & 0x10) == 0x10) || (low_flags & 0x20) == 0x20) ||
         (low_flags & 0x40) == 0x40) ||
        (((low_flags & 0x80) == 0x80) || ((control_flags & 0x100) == 0x100))) {
        is_shared = 1;
    }

    return is_shared;
}

/* 0x45f7a0 */
uint32_t ObjUntyped::SharedControl_GetIndex(void)
{
    uint32_t control_flags = (uint32_t)this;
    uint32_t shared_index = 0xffffffff;
    if ((control_flags & 0x10) == 0x10) {
        return 0;
    }
    if ((control_flags & 0x20) == 0x20) {
        return 1;
    }
    if ((control_flags & 0x40) == 0x40) {
        return 2;
    }
    if ((control_flags & 0x80) == 0x80) {
        return 3;
    }
    if ((control_flags & 0x100) == 0x100) {
        shared_index = 4;
    }
    return shared_index;
}

/* 0x45f800 */
uint32_t AM_FASTCALL Control_GetOrCreate(struct Dashboard *control_descriptor, void *parent_bounds)
{
  if (((struct ObjUntyped *)(control_descriptor))->Control_IsShared() != 0) {
    uint32_t shared_index = ((struct ObjUntyped *)(control_descriptor->entries[0]))->SharedControl_GetIndex();
    return ((uint32_t *)a_6a5458)[shared_index];
  }
  struct Control *esi = (struct Control *)(uintptr_t)Control_Create(
      (uint32_t)(uintptr_t)&control_descriptor->entries[8], (uint32_t)(uintptr_t)control_descriptor->entries[0], parent_bounds);
  if (esi == NULL)
    return 0;
  if ((esi->flags & 0x800000) == 0x800000)
    Control_InitStateImages((uint32_t)(uintptr_t)esi, (int32_t)(uintptr_t)control_descriptor);
  if ((esi->flags & 0x8000000) == 0x8000000)
    Control_InitStyledText((struct Control *)((uint32_t)(uintptr_t)esi), (struct Control *)((int32_t)(uintptr_t)control_descriptor));
  uint32_t control_flags = esi->flags;
  if ((control_flags & 0x80000000) == 0x80000000 || (control_flags & 0x80000) == 0x80000 || (control_flags & 0x8000) == 0x8000)
    Control_InitTextEntry(esi, (struct ControlDescriptor *)((int32_t)(uintptr_t)control_descriptor));
  Control_SetSelectionKey((struct Control *)((int32_t)(uintptr_t)esi), (uint32_t)(uintptr_t)control_descriptor->regions);
  Control_SetEventHandler((void *)((int32_t)(uintptr_t)esi), 2, (uint32_t)control_descriptor->region_count);
  return (uint32_t)(uintptr_t)esi;
}

/* 0x45f8d0 */
uint32_t AM_FASTCALL SharedControl_Create(int32_t control_descriptor, int32_t shared_index)
{

    struct Control *obj = (struct Control *)control_descriptor;
    uint32_t control_address = Control_Create((uint32_t)&obj->state_colors[3], obj->flags, a_4cf938);
    ((uint32_t *)a_6a5458)[shared_index] = control_address;

    struct ControlColorScheme *rec = g_colorSchemes[(int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0()];

    Control_SetFontIndex((struct Control *)((int32_t)control_address), obj->state);
    Control_SetBackgroundColorIndex((struct Control *)control_address, obj->previous_state);

    Control_SetStateColor((struct Control *)control_address, 0, rec->idle_text_color);
    Control_SetStateColor((struct Control *)control_address, 1, rec->hover_text_color);
    Control_SetStateColor((struct Control *)control_address, 2, rec->active_text_color);
    Control_SetStateColor((struct Control *)control_address, 3, rec->active_text_color);
    Control_SetStateColor((struct Control *)control_address, 4, rec->alternate_state_color);

    Control_SetStateBounds((struct Control *)((int32_t)control_address), 0, &obj->descriptor_bounds);
    Control_SetStateBounds((struct Control *)((int32_t)control_address), 1, &obj->descriptor_bounds);
    Control_SetStateBounds((struct Control *)((int32_t)control_address), 2, &obj->descriptor_bounds);

    return Control_SetText((void *)(uintptr_t)control_address, (char *)(uintptr_t)obj->reset_handler);
}

/* 0x45f9a0 */
uint32_t AM_FASTCALL Control_InitStyledText(struct Control *control, struct Control *control_descriptor)
{
    uint32_t scheme_index = Screen_GetStateIndex();
    if (scheme_index == 5 || scheme_index == 6) {
        scheme_index = 4;
    } else {
        scheme_index = (uint32_t)(int32_t)(int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0();
    }

    struct ControlColorScheme *rec = g_colorSchemes[scheme_index];

    Control_SetFontIndex((struct Control *)((int32_t)(uintptr_t)control), control_descriptor->state);
    Control_SetBackgroundColorIndex(control, (int32_t)control_descriptor->previous_state);

    Control_SetStateColor(control, 0, (uint32_t)rec->idle_text_color);
    Control_SetStateColor(control, 1, (uint32_t)rec->hover_text_color);
    Control_SetStateColor(control, 2, (uint32_t)rec->active_text_color);
    Control_SetStateColor(control, 3, (uint32_t)rec->active_text_color);
    Control_SetStateColor(control, 4, (uint32_t)rec->alternate_state_color);

    Control_SetStateBounds((struct Control *)((int32_t)(uintptr_t)control), 0, &control_descriptor->descriptor_bounds);
    Control_SetStateBounds((struct Control *)((int32_t)(uintptr_t)control), 1, &control_descriptor->descriptor_bounds);
    Control_SetStateBounds((struct Control *)((int32_t)(uintptr_t)control), 2, &control_descriptor->descriptor_bounds);

    return Control_SetText((void *)(uintptr_t)control, (char *)(uintptr_t)control_descriptor->reset_handler);
}

/* 0x45fa70 */
uint32_t AM_FASTCALL Control_InitStateImages(uint32_t control, uint32_t control_descriptor)
{
    Control_SetStateImage(control, 0, control_descriptor + 0x2c);
    Control_SetStateImage(control, 1, control_descriptor + 0x6d);
    Control_SetStateImage(control, 2, control_descriptor + 0xae);
    return Control_SetStateImage(control, 4, control_descriptor + 0xef);
}

/* 0x45fac0 */
uint32_t AM_FASTCALL Control_InitTextEntry(struct Control *control, struct ControlDescriptor *control_descriptor)
{

    struct ControlColorScheme *rec = g_colorSchemes[(int16_t)((struct ObjUntyped *)(0))->Obj4b4188_GetArray218Entry_418bb0()];

    Control_SetFontIndex((struct Control *)((int32_t)control), control_descriptor->font_index);
    Control_SetBackgroundColorIndex(control, control_descriptor->background_color_index);
    Control_SetStateColor(control, 0, rec->idle_text_color);
    Control_SetStateColor(control, 1, rec->hover_text_color);
    Control_SetStateColor(control, 2, rec->active_text_color);
    Control_SetStateColor(control, 3, rec->active_text_color);
    Control_SetStateColor(control, 4, rec->alternate_state_color);
    Control_SetStateBounds((struct Control *)((int32_t)control), 0, &control_descriptor->text_bounds);
    Control_SetStateBounds((struct Control *)((int32_t)control), 1, &control_descriptor->text_bounds);
    Control_SetStateBounds((struct Control *)((int32_t)control), 2, &control_descriptor->text_bounds);
    control->max_text_length = control_descriptor->max_text_length;
    Control_SetText(control, control_descriptor->text);

    if ((control->flags & 0x80000) == 0x80000) {
        if (control->max_text_length == 0 || control->max_text_length > 0x80) {
            control->max_text_length = 0x50;
        }
    } else {
        if (control->max_text_length == 0 || control->max_text_length > 0x11) {
            control->max_text_length = 0x11;
        }
    }

    int32_t text_length_limit = control->max_text_length;
    int16_t text_extent[4];
    char sample_text[0x84];

    memset(sample_text, 'W', (uint32_t)(text_length_limit - 1));
    sample_text[text_length_limit] = 0;
    text_extent[0] = 0;
    text_extent[1] = 0;

    int32_t measure_status = Text_MeasureOnPrimary(sample_text, text_extent, control->font_index);
    if (measure_status != 0) {
        return (uint32_t)measure_status;
    }

    if ((control->flags & 0x4000000) != 0x4000000) {
        int32_t box_midpoint = ((control->box_width - control->offset_x) >> 1) + control->offset_x;
        control->text_x = (int16_t)(box_midpoint + control->box_x - (text_extent[2] >> 1));
    } else {
        control->text_x = (int16_t)(control->box_x + control->offset_x);
    }
    control->text_y = (int16_t)(control->offset_y + control->box_y);
    control->text_width = text_extent[2];
    control->text_height = text_extent[3];
    control->text_handler = control_descriptor->handler_event3;

    return (uint16_t)control->text_y;
}

/* 0x45fc90 */
uint32_t ObjUntyped::Control_GetInputMode(void)
{
    int32_t control = (int32_t)this;
    return ((struct Control *)control)->input_mode;
}

/* 0x45fca0 */
uint32_t AM_FASTCALL Control_Translate(struct Control *control, const struct Bounds *displacement)
{
    if ((control->flags & 0x400) == 0x400) {
        if ((control->flags & 0x8000) == 0) {
            control->offset_x = (int16_t)(control->offset_x + displacement->x);
            control->offset_y = (int16_t)(control->offset_y + displacement->y);
        } else {
            control->box_x = (int16_t)(control->box_x + displacement->x);
            control->box_y = (int16_t)(control->box_y + displacement->y);
        }
        control->text_x = (int16_t)(control->text_x + displacement->x);
        control->text_y = (int16_t)(control->text_y + displacement->y);
        control->idle_image_bounds.x = (int16_t)(control->idle_image_bounds.x + displacement->x);
        control->idle_image_bounds.y = (int16_t)(control->idle_image_bounds.y + displacement->y);
        control->hover_image_bounds.x = (int16_t)(control->hover_image_bounds.x + displacement->x);
        control->hover_image_bounds.y = (int16_t)(control->hover_image_bounds.y + displacement->y);
        control->active_image_bounds.x = (int16_t)(control->active_image_bounds.x + displacement->x);
        control->active_image_bounds.y = (int16_t)(control->active_image_bounds.y + displacement->y);
    }
    return 0;
}

/* 0x45fd40 */
uint32_t SharedControl_CreateFirst(void)
{
    return SharedControl_Create((int32_t)a_4c8c20, 0);
}

/* 0x45fd50 */
uint32_t SharedControl_CreateSecond(void)
{
    return SharedControl_Create((int)(a_4c8d60), 1);
}

/* 0x45fd60 */
uint32_t SharedControl_CreateThird(void)
{
    return SharedControl_Create((int)(a_4c8ea0), 2);
}

/* 0x45fd70 */
uint32_t SharedControl_CreateFifth(void)
{
    return SharedControl_Create((int)(a_4c8fe0), 4);
}

/* 0x45fd80 */
uint32_t SharedControl_DestroyFirst(void)
{
    uint32_t destroy_status = ((struct Control *)((void *)g_ptr_6a5458))->Control_Destroy();
    g_ptr_6a5458 = 0;
    return destroy_status;
}

/* 0x45fda0 */
uint32_t SharedControl_DestroySecond(void)
{
    uint32_t destroy_status = ((struct Control *)((void *)g_ptr_6a545c))->Control_Destroy();
    g_ptr_6a545c = 0;
    return destroy_status;
}

/* 0x45fdc0 */
uint32_t SharedControl_DestroyThird(void)
{
    uint32_t destroy_status = ((struct Control *)((void *)g_ptr_6a5460))->Control_Destroy();
    g_ptr_6a5460 = 0;
    return destroy_status;
}

/* 0x45fde0 */
uint32_t SharedControl_DestroyFourth(void)
{
    uint32_t destroy_status = ((struct Control *)((void *)g_ptr_6a5464))->Control_Destroy();
    g_ptr_6a5464 = 0;
    return destroy_status;
}

/* 0x45fe00 */
uint32_t SharedControl_DestroyFifth(void)
{
    uint32_t destroy_status = ((struct Control *)((void *)g_ptr_6a5468))->Control_Destroy();
    g_ptr_6a5468 = 0;
    return destroy_status;
}
