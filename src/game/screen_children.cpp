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

typedef void (AM_FASTCALL *Callback462680)(struct Screen **);

struct Record4d355c {
    Callback462680 enter_handler;
    uint8_t unknown_0x04[8];
    Callback462680 exit_handler;
    uint8_t unknown_0x10[4];
};

AM_FIELD_AT(struct Record4d355c, exit_handler, 0xc);
AM_STATIC_ASSERT(sizeof(struct Record4d355c) == 0x14, "ScreenHandlerRecord stride");

/* 0x462680 */
uint32_t ObjUntyped::Screen_ChangeState(void)
{
    int32_t next_state = (int32_t)this;
    struct Screen *volatile *slot = &g_screen;
    struct Screen *ctx = *slot;
    Callback462680 state_handler;

    if (ctx != NULL) {
        int32_t prior_state = ctx->state_index;
        uint32_t handler_address = (uint32_t)(uintptr_t)g_screenEnterHandlers + (uint32_t)prior_state * 0x14u;
        state_handler = AM_AT(struct Record4d355c, handler_address).exit_handler;
        if (state_handler != NULL) {
            state_handler(&g_screen);
            ctx = *slot;
        }
        if (ctx != NULL) {
            ctx->previous_state_index = (uint32_t)prior_state;
            ctx = *slot;
        }
    }

    if (next_state != -1) {
        uint32_t handler_address = (uint32_t)(uintptr_t)g_screenEnterHandlers + (uint32_t)next_state * 0x14u;
        state_handler = AM_AT(struct Record4d355c, handler_address).enter_handler;
        if (state_handler != NULL) {
            state_handler(&g_screen);
            ctx = *slot;
        }
    }

    if (ctx != NULL) {
        ctx->state_index = next_state;
    }
    return (uint32_t)(uintptr_t)ctx;
}

/* 0x4626e0 */
uint32_t Screen_GetStateIndex(void)
{
    uint32_t *screen = (uint32_t *)g_screen;
    uint32_t state_index = 0;
    if (screen != NULL) {
        state_index = screen[1];
    }
    return state_index;
}

/* 0x4626f0 */
struct Screen * AM_FASTCALL Screen_Create(uint32_t position, uint32_t screen_flags)
{
    struct Screen *ptr;
    uint16_t val = (uint16_t)screen_flags;

    ptr = (struct Screen *)lib_malloc(0x194);
    if (ptr) {
        memset(ptr, 0, 0x194);
        ptr->flags = val;
        Screen_SetPosition(ptr, (const struct tagPOINTS *)(uintptr_t)position);
        ptr->needs_redraw = 1;
        g_screen = ptr;
    }
    return g_screen;
}

/* 0x462740 */
int32_t ObjUntyped::Screen_DestroyChildrenAndFree(void)
{
    int32_t screen_address = (int32_t)this;
    int32_t *screen = (int *)(screen_address);
    if (screen == 0) {
        return 0;
    }
    int32_t *count_slot = screen + 0x1b;
    int32_t child_count = *count_slot;
    if (child_count > 0) {
        int32_t *child_slot = screen + 0x1c;
        int32_t child_index = 0;
        do {
            int32_t child = *child_slot;
            int32_t release_status = ((struct Widget *)((void *)child))->Destroy();
            if (release_status != 0) {
                return release_status;
            }
            *child_slot = 0;
            child_index++;
            child_slot++;
        } while (child_index < child_count);
    }
    lib_free((void *)screen);
    return 0;
}

/* 0x462780 */
uint32_t AM_FASTCALL Flags_AddMaskOrClear(void *flags, uint16_t mask)
{
    if (flags != NULL) {
        if (mask != 0) {
            *(uint16_t *)flags |= mask;
            return 0;
        }
        *(uint16_t *)flags = 0;
        return 0;
    }
    return 1;
}

/* 0x4627a0 */
uint16_t Screen::GetFlags(void)
{
    struct Screen * screen = this;
    if (screen == NULL)
        return 0;
    return screen->flags;
}

/* 0x4627b0 */
uint32_t AM_FASTCALL Flags_MatchMask(void *flags, uint16_t mask)
{
    uint32_t matches = 0;
    uint16_t test_mask = mask;
    void *flag_slot = flags;

    if (flag_slot == NULL) {
        return matches;
    }

    if (test_mask == 0) {
        if (*(uint16_t *)flag_slot == 0) {
            matches = 1;
        }
    } else {
        if ((*(uint16_t *)flag_slot & test_mask) == test_mask) {
            matches = 1;
        }
    }

    return matches;
}

/* 0x4627f0 */
uint32_t AM_FASTCALL Widget_SetImage(int32_t connection_address, uint32_t stored_word)
{
    if (connection_address != 0) {
        struct NetConnection *obj = (struct NetConnection *)connection_address;
        obj->map_object_cell_alias = stored_word;
        return 0;
    }
    return 1;
}

/* 0x462800 */
uint32_t NodeReference::GetNode(void)
{
    struct NodeReference * record = this;
    if (record == 0) {
        return 0;
    }
    return record->node;
}

/* 0x462810 */
uint32_t AM_FASTCALL Screen_LoadDescriptorImage(struct Screen *screen, uint32_t descriptor)
{
    if (screen == NULL) {
        return 1;
    }
    return Screen_LoadImage(screen, (char *)(descriptor + 0x14));
}

/* 0x462830 */
uint32_t ObjUntyped::Game_GetRuleChecksum(void)
{
    int32_t game = (int32_t)this;
    if (game == 0) {
        return 0;
    }
    return ((struct Game *)game)->rule_checksum;
}

/* 0x462840 */
uint32_t AM_FASTCALL Screen_CopyDescriptorBounds(struct Screen *screen, const struct ScreenDescriptor *descriptor)
{
    if (screen == NULL)
        return 1;
    screen->left = (int16_t)descriptor->bounds[0];
    screen->top = (int16_t)descriptor->bounds[1];
    screen->width = descriptor->bounds[2];
    screen->height = descriptor->bounds[3];
    return 0;
}

/* 0x462870 */
int32_t ObjUntyped::Screen_GetBoundsAddress(void)
{
    int32_t base_address = (int32_t)this;
    if (base_address == 0) {
        return 0;
    }
    return base_address + 100;
}

/* 0x462880 */
uint32_t AM_FASTCALL Screen_SetPosition(struct Screen *screen, const struct tagPOINTS *position)
{
    if (screen == NULL)
        return 1;
    if (position == NULL)
        return 1;
    screen->x = position->x;
    screen->y = position->y;
    return 0;
}

/* 0x4628b0 */
int32_t ObjUntyped::Screen_GetYAddress(void)
{
    int32_t base_address = (int32_t)this;
    if (base_address == 0) {
        return 0;
    }
    return base_address + 0x18;
}

/* 0x4628c0 */
uint32_t AM_FASTCALL Screen_LoadImage(struct Screen *screen, char *source_name)
{
    uint32_t found;

    if (screen == NULL)
        return 1;

    if (source_name == NULL) {
        found = ((struct ObjUntyped *)((uint32_t)(uintptr_t)&screen->left))->Screen_GetImageBounds();
        screen->image = found;
        if (found == 0)
            return 1;
    } else {
        char *name_buffer = &screen->image_name[0];

        if (name_buffer != NULL && name_buffer[0] != 0) {
            Screen_ReleaseImage();
            name_buffer[0] = 0;
        }

        uint32_t name_length = 0;
        while (source_name[name_length] != 0)
            name_length++;
        int32_t stored_length = (int32_t)name_length;
        if (stored_length > 0x40)
            stored_length = 0x40;

        if (stored_length != 0) {
            uint32_t copy_size = name_length + 1u;
            uint32_t copy_index;
            for (copy_index = 0; copy_index < (copy_size >> 2); copy_index++) {
                char copy_word[4];
                copy_word[0] = source_name[4 * copy_index + 0];
                copy_word[1] = source_name[4 * copy_index + 1];
                copy_word[2] = source_name[4 * copy_index + 2];
                copy_word[3] = source_name[4 * copy_index + 3];
                name_buffer[4 * copy_index + 0] = copy_word[0];
                name_buffer[4 * copy_index + 1] = copy_word[1];
                name_buffer[4 * copy_index + 2] = copy_word[2];
                name_buffer[4 * copy_index + 3] = copy_word[3];
            }
            for (copy_index = copy_size & ~3u; copy_index < copy_size; copy_index++)
                name_buffer[copy_index] = source_name[copy_index];
        }

        name_buffer[stored_length] = 0;

        found = Screen_LoadAndBlitImage(name_buffer, 1);
        screen->image = found;
        if (found != 0) {
            if (Image_GetBounds((const struct Image *)((int32_t)found), (struct Bounds *)(&screen->left)) != 0)
                return 1;
        }
    }

    screen->needs_redraw = 1;
    return 0;
}

/* 0x462990 */
uint32_t Screen_RedrawActive(void)
{

    struct Screen * ctx;
    ctx = g_screen;
    if (ctx == NULL) {
        return 0;
    }

    uint32_t redraw_text;
    redraw_text = 0;

    ((struct Screen *)(ctx))->BlitImageOrFillRect();

    uint32_t state_index;
    state_index = Screen_GetStateIndex();
    if (state_index == 5) {
        uint32_t text_status;
        text_status = ((struct ObjUntyped *)((int32_t)ctx))->Lobby_ConsumeTextRedrawFlags();
        if (text_status != 0) {
            redraw_text = 1;
        }
    } else {
        state_index = Screen_GetStateIndex();
        if (state_index == 6) {
            uint32_t text_status;
            text_status = ((struct ObjUntyped *)((int32_t)ctx))->Lobby_ConsumeTextRedrawFlags();
            if (text_status != 0) {
                redraw_text = 1;
            }
        }
    }

    int32_t count;
    count = ctx->child_count;
    int32_t child_index;
    child_index = 0;
    struct Widget ** ptr;
    ptr = ctx->groups;
    while (child_index < count) {
        if (*ptr != NULL) {
            ((struct Widget *)(*ptr))->RedrawWithChildren();
        }
        child_index++;
        ptr++;
    }

    state_index = Screen_GetStateIndex();
    if (state_index == 5) {
        goto	L_check_local0;
    }
    state_index = Screen_GetStateIndex();
    if (state_index == 6) {
        goto	L_check_local0;
    }
    goto	L_post_state;

L_check_local0:
    if (redraw_text != 0) {
        ((struct ObjUntyped *)((uint32_t)ctx))->Lobby_DrawText();
    }

L_post_state:
    if (ctx->dialog_active == 0) {
        Cursor_EnsureBackgroundSaved();
    }

    ctx->needs_redraw = 0;

    if (g_outcomeTextPending != 0) {
        struct Game * g;
        g = g_game;
        int32_t single_player;
        single_player = (g->network_role == 0) ? 1 : 0;
        Voice_PresentSelectedLine(g->state_context, single_player);
    }

    g_outcomeTextPending = 0;
    return 0;
}

/* 0x4629a0 */
uint32_t Screen::Redraw(void)
{
    struct Screen * screen = this;

    if (!screen) {
        return 0;
    }

    ((struct Screen *)(screen))->BlitImageOrFillRect();

    int redraw_text = 0;
    if (Screen_GetStateIndex() == 5 || Screen_GetStateIndex() == 6) {
        redraw_text = ((struct ObjUntyped *)((int32_t)(intptr_t)screen))->Lobby_ConsumeTextRedrawFlags() != 0;
    }

    for (int32_t i = 0; i < screen->child_count; ++i) {
        struct Widget *entry = screen->groups[i];
        if (entry) {
            ((struct Widget *)(entry))->RedrawWithChildren();
        }
    }

    if ((Screen_GetStateIndex() == 5 || Screen_GetStateIndex() == 6) &&
        redraw_text) {
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)screen))->Lobby_DrawText();
    }

    if (screen->dialog_active == 0) {
        Cursor_EnsureBackgroundSaved();
    }

    screen->needs_redraw = 0;

    if (g_outcomeTextPending != 0) {
        struct Game *game = g_game;
        Voice_PresentSelectedLine(game->state_context, game->network_role == 0);
    }

    g_outcomeTextPending = 0;
    return 0;
}

/* 0x462a70 */
uint32_t Screen::UpdateChildren(void)
{
    struct Screen * screen = this;
    uint32_t child_status = 0;
    int32_t child_index = 0;

    if (screen == 0)
        return 0;

    if (Screen_GetStateIndex() == 5) {
        g_campaignStartAllowed = ((struct NetConnection *)(g_netConnection))->Net_HaveAllPlayersAcknowledgedRule();
    }

    while (child_index < screen->child_count) {
        struct Widget *child = screen->groups[child_index];
        if (child != 0)
            child_status = ((struct Widget *)((int32_t)(intptr_t)child))->DispatchChildren();
        child_index++;
        if (child_status != 0)
            break;
    }

    return 0;
}

/* 0x462ac0 */
int32_t Screen_FindChildInputMode(void)
{
    int32_t *screen = (int32_t *)g_screen;
    if (screen != 0) {
        int32_t child_count = screen[0x6c / 4];
        int32_t child_index = 0;
        int32_t *child_slot = screen + 0x70 / 4;
        do {
            if (child_index >= child_count) {
                break;
            }
            int32_t input_status = ((struct ObjUntyped *)(*child_slot))->Widget_FindChildInputMode();
            child_index++;
            child_slot++;
            if (input_status == 0) {
                continue;
            }
            return input_status;
        } while (1);
    }
    return 0;
}

/* 0x462af0 */
int32_t Control::Player_ValidateEnteredName(void)
{
    struct Control * next_control = this;
    int32_t entry_status = 0;
    uint32_t state_index = Screen_GetStateIndex();
    struct Control *obj = (struct Control *)(uintptr_t)Screen_GetActiveControl();

    if (obj == NULL || state_index - 3u > 0x11u)
        return 0;

    switch (state_index) {
    case 3:
        if (Screen_FindChildInputMode() != 0) {
            char *entered_name = obj->text;
            size_t name_length = 0;
            while (entered_name[name_length] != '\0')
                name_length++;
            unsigned char *last = name_length != 0
                ? (unsigned char *)&entered_name[name_length - 1]
                : (unsigned char *)&obj->offset_y + 1;
            if (*last == '_') {
                *last = '\0';
                if (name_length != 0)
                    name_length--;
            }
            if (name_length == 0) {
                size_t copy_length = 0;
                while (g_defaultPlayerName[copy_length] != '\0')
                    copy_length++;
                for (size_t j = 0; j <= copy_length; j++)
                    entered_name[j] = g_defaultPlayerName[j];
                ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Player_EndNameEntry();
                if (g_activeControl != NULL)
                    g_activeControl->state = 1;
                g_activeControl = NULL;
                return 1;
            }
            if (crt_strncmp(entered_name, g_defaultPlayerName, g_defaultPlayerNameLength) == 0) {
                ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Player_EndNameEntry();
                if (g_activeControl != NULL)
                    Control_SetState(g_activeControl, 1);
                g_activeControl = NULL;
                return 1;
            }
            if (((struct ObjUntyped *)((uint32_t)(uintptr_t)entered_name))->Player_HasName() != 0) {
                size_t copy_length = 0;
                while (g_duplicateNameText[copy_length] != '\0')
                    copy_length++;
                for (size_t j = 0; j <= copy_length; j++)
                    entered_name[j] = g_duplicateNameText[j];
                obj->needs_redraw = 1;
            } else {
                entry_status = 1;
                ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Player_EndNameEntry();
            }
        } else if (next_control != NULL) {
            entry_status = 1;
        }
        if (next_control != NULL &&
            (next_control->activate_handler == Screen_IgnoreControlAction_address || next_control->activate_handler == Player_CancelNameEntry_address ||
             next_control->activate_handler == Screen_ReturnToSubstate_address))
            entry_status = 0;
        if (entry_status == 0 && next_control != NULL)
            return 0;
        {
            int32_t player_index = obj->selection_key;
            ((struct ObjUntyped *)((uint32_t)player_index))->Player_SetSelectedIndex();
            size_t copy_length = 0;
            while (obj->text[copy_length] != '\0')
                copy_length++;
            for (size_t j = 0; j <= copy_length; j++)
                g_playerName[j] = obj->text[j];
            char *player_name_slot = g_playerNames[player_index];
            copy_length = 0;
            while (g_playerName[copy_length] != '\0')
                copy_length++;
            for (size_t j = 0; j <= copy_length; j++)
                player_name_slot[j] = g_playerName[j];
            Stats_UpdatePlayer(player_index, 1, 1);
            if (obj->text_handler != 0)
                (((struct ObjUntyped *)(obj))->*am_pmf_at((const void *)((uintptr_t)obj->text_handler), (void (ObjUntyped::**)(void))0))();
            ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Player_EndNameEntry();
            obj->linked_control = obj;
            ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Player_CommitName();
            Screen_Invalidate();
        }
        break;
    case 5:
    case 6:
        if (Screen_FindChildInputMode() != 0) {
            ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Chat_EndTextEntry();
            Screen_Invalidate();
            entry_status = 1;
        }
        break;
    case 19:
    case 20:
        if (Screen_FindChildInputMode() != 0) {
            ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Input_EndBindingCapture();
            Screen_Invalidate();
            entry_status = 1;
        }
        break;
    }
    return entry_status;
}

/* 0x462d90 */
int16_t * Screen::BlitImageOrFillRect(void)
{
    struct Screen * screen = this;

    if (screen == NULL) {
        return NULL;
    }

    uint16_t flags = screen->flags;
    int16_t *bounds = &screen->left;

    if ((flags & 1) == 1) {
        if (screen->needs_redraw != 0) {
            RECT draw_rect;
            draw_rect.left = (int32_t)screen->left;
            draw_rect.top = (int32_t)screen->top;
            draw_rect.right = (int32_t)(int16_t)screen->width + draw_rect.left;
            draw_rect.bottom = (int32_t)(int16_t)screen->height + draw_rect.top;
            ((struct ObjUntyped *)((uint32_t)(uintptr_t)&draw_rect))->Cursor_RestoreOverlappingBackground();
            Image_BlitToPrimary((struct Image *)(uintptr_t)screen->image, draw_rect.left, draw_rect.top);
        }
        return bounds;
    }

    if (screen->needs_redraw != 0 && (flags & 4) != 4 && screen->fill_color_index != 0) {
        RECT draw_rect;
        draw_rect.left = (int32_t)screen->left;
        draw_rect.top = (int32_t)screen->top;
        draw_rect.right = (int32_t)(int16_t)screen->width + draw_rect.left;
        draw_rect.bottom = (int32_t)(int16_t)screen->height + draw_rect.top;
        uint32_t color_idx = screen->fill_color_index;
        ((struct ObjUntyped *)((uint32_t)(uintptr_t)&draw_rect))->Cursor_RestoreOverlappingBackground();
        uint32_t fill_color = ((const uint32_t *)g_fillColors)[color_idx];
        Surface_FillPrimaryRect(&draw_rect, fill_color);
    }

    return bounds;
}

/* 0x462e60 */
uint32_t Screen::NeedsRedraw(void)
{
    struct Screen * screen = this;
    if (screen == NULL)
        return 0;
    return screen->needs_redraw;
}

/* 0x462e70 */
void AM_FASTCALL Screen_ApplyDescriptor(struct Screen *screen, const struct ScreenDescriptor *descriptor)
{
    uint16_t screen_flags = screen->flags;
    if (screen_flags & 1)
        Screen_LoadDescriptorImage(screen, (uintptr_t)descriptor);
    else if (screen_flags & 2)
        Screen_CopyDescriptorBounds((struct Screen *)((intptr_t)screen), (const struct ScreenDescriptor *)((intptr_t)descriptor));

    for (int32_t i = 0; i < descriptor->child_count; ++i) {
        uint16_t coords[4] = {
            screen->x + screen->left,
            screen->y + screen->top,
            screen->width,
            screen->height,
        };
        const struct GroupDescriptor *group_descriptor = descriptor->children[i];
        struct Widget *group = Widget_Create((uintptr_t)group_descriptor->group_properties,
                                            group_descriptor->group_flags, coords);
        Widget_InitChildren(group, (struct WidgetContentRecord *)((intptr_t)group_descriptor));
        Screen_AddChild(screen, (intptr_t)group);
    }
    screen->needs_redraw = 1;
}

/* 0x462f30 */
uint32_t AM_FASTCALL Screen_AddChild(struct Screen *screen, int32_t child)
{
    if (!screen) {
        return 1;
    }
    if (!child) {
        return 1;
    }
    screen->groups[screen->child_count] = (struct Widget *)child;
    screen->child_count = screen->child_count + 1;
    screen->needs_redraw = 1;
    ((struct Widget *)child)->needs_redraw = 1;
    return 0;
}
