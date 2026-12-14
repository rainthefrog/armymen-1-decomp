#include <windows.h>
#include <math.h>
#include <stddef.h>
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

/* 0x45fe20 */
uint32_t ObjUntyped::Player_HandleNameKey(void)
{
    char character = (char)this;
    struct Control *obj = g_activeControl;
    if (obj == NULL)
        return 0;

    switch (character) {
    case '"': case '#': case '*': case '.': case '/': case ':': case ';': case '<': case '>': case '?': case '\\': case '|':
        return 0;
    }

    char *name_text = obj->text;
    int32_t text_length = (int32_t)strlen(name_text);

    if (character != '\b' && character != '\r' && (character < ' ' || character > '~'))
        return 0;

    obj->key_accepted = 1;

    if (character == '\b') {
        if (text_length - 1 != 0)
            text_length = text_length - 1;
        name_text[text_length - 1] = '_';
        name_text[text_length] = '\0';
    } else if (character == '\r') {
        int32_t cursor_index = (int32_t)strlen(name_text) - 1;
        if (cursor_index != 0)
            name_text[cursor_index] = '\0';
        if (cursor_index <= 0) {
            strcpy(name_text, g_defaultPlayerName);
            const char *cursor_text = g_nameEntryCursorText;
            size_t name_length = strlen(name_text);
            memcpy(&name_text[name_length], cursor_text, strlen(cursor_text) + 1);
            obj->needs_redraw = 1;
        } else {
            if (crt_strncmp(name_text, g_defaultPlayerName, g_defaultPlayerNameLength) == 0) {
                ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Player_EndNameEntry();
                if (g_activeControl != NULL)
                    Control_SetState(g_activeControl, 1);
                g_activeControl = NULL;
                return 1;
            }
            if (((struct ObjUntyped *)((uint32_t)(uintptr_t)name_text))->Player_HasName() != 0) {
                strcpy(name_text, g_duplicateNameText);
                obj->needs_redraw = 1;
            } else {
                int32_t player_row = obj->selection_key;
                ((struct ObjUntyped *)((uint32_t)player_row))->Player_SetSelectedIndex();
                strcpy(g_playerName, name_text);
                strcpy(g_playerNames[player_row], g_playerName);
                Stats_UpdatePlayer(player_row, 1, 1);
                if (obj->text_handler != 0)
                    (((struct ObjUntyped *)(obj))->*am_pmf_at((const void *)((uintptr_t)obj->text_handler), (void (ObjUntyped::**)(void))0))();
                ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Player_EndNameEntry();
                obj->linked_control = obj;
                ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Player_CommitName();
                Screen_Invalidate();
            }
        }
    } else if (text_length < 0x10) {
        if (Text_GetPrimaryWidth(name_text, obj->font_index) < obj->text_width_limit) {
            name_text[text_length - 1] = character;
            name_text[text_length] = '_';
            name_text[text_length + 1] = '\0';
        }
    }

    obj->needs_redraw = 1;
    return 1;
}

/* 0x460140 */
uint32_t ObjUntyped::Player_EndNameEntry(void)
{
    int32_t control = (int32_t)this;
    struct Control *obj = (struct Control *)(uintptr_t)control;

    if (obj->input_mode == 0) {
        return 0;
    }

    obj->input_mode = 0;
    ((struct CMainFrame *)(g_mainFrame))->CMainFrame_SetCharCallback(0);
    obj->linked_control = obj;

    if (crt_strncmp(obj->text, g_defaultPlayerName, g_defaultPlayerNameLength) != 0) {
        const char *text_cursor = obj->text;
        const char *cursor_character_pointer = (const char *)g_nameEntryCursorText;
        int32_t cursor_matches = 1;
        for (;;) {
            uint8_t character = (uint8_t)*text_cursor;
            if (character != (uint8_t)*cursor_character_pointer) {
                cursor_matches = 0;
                break;
            }
            if (character == 0) {
                break;
            }
            text_cursor++;
            cursor_character_pointer++;
        }

        if (!cursor_matches) {
            return Screen_Invalidate();
        }

        uint32_t name_size = 0;
        while (g_defaultPlayerName[name_size] != '\0') {
            name_size++;
        }
        name_size++;

        uint32_t byte_index;
        for (byte_index = 0; byte_index < name_size; byte_index++) {
            obj->text[byte_index] = g_defaultPlayerName[byte_index];
        }
    }

    Control_SetState(obj, 0);
    return Screen_Invalidate();
}

/* 0x460200 */
uint32_t ObjUntyped::Player_BeginNameEntry(void)
{
    int32_t control = (int32_t)this;
    struct Control *self = (struct Control *)control;
    uint32_t v_eax = self->input_mode;
    if (v_eax != 0) {
        return 0;
    }
    int32_t text_length = (int32_t)strlen(self->text);
    if (text_length < 0x11) {
        self->text[text_length] = '_';
        self->text[text_length + 1] = '\0';
    }
    self->text_width_limit = 0xc8;
    self->input_mode = 1;
    union {
        uint32_t (ObjUntyped::*method)(void);
        uint32_t key_handler_address;
    } callback;
    callback.method = &ObjUntyped::Player_HandleNameKey;
    ((struct CMainFrame *)(g_mainFrame))->CMainFrame_SetCharCallback(callback.key_handler_address);
    g_activeControl = self;
    self->needs_redraw = 1;
    return 0;
}

/* 0x460260 */
uint32_t ObjUntyped::Screen_SetActiveControl(void)
{
    uint32_t control = (uint32_t)this;
    g_activeControl = (struct Control *)(control);
    return 0;
}

/* 0x460270 */
uint32_t Screen_GetActiveControl(void)
{
    return (unsigned int)(g_activeControl);
}

/* 0x460280 */
uint32_t ObjUntyped::Chat_HandleTextKey(void)
{
    uint32_t key_code = (uint32_t)this;
    struct Control *obj = (struct Control *)Screen_GetActiveControl();
    uint8_t character = (uint8_t)key_code;

    if (obj == NULL) {
        return 0;
    }

    if (character == 0x1b) {
        ((struct ObjUntyped *)(obj))->Chat_EndTextEntry();
        Screen_Invalidate();
        return 1;
    }

    uint8_t *chat_text = (uint8_t *)(obj->text);
    uint32_t text_length = 0;
    while (chat_text[text_length] != 0) {
        text_length++;
    }

    if (character != 0x8 && character != 0xd && character != 0x2e && (character < 0x20 || character > 0x7e || character == 0x23)) {
        return 0;
    }

    obj->text_x = 1;

    if (character == 0x8) {
        if (text_length != 0) {
            text_length--;
        }
        chat_text[text_length] = 0x5f;
        chat_text[text_length + 1] = 0x0;
        obj->needs_redraw = 1;
        return 1;
    }

    if (character == 0xd) {
        chat_text[text_length] = 0x0;
        if (chat_text[text_length + 1] != 0) {
            Chat_SendLine((int32_t)obj, 1);
        }
        chat_text[text_length + 1] = 0x0;
        obj->needs_redraw = 1;
        return 1;
    }

    if (text_length < 0x4f) {
        uint32_t measured_width = Text_GetPrimaryWidth((const char *)&chat_text[text_length], obj->font_index);
        if (measured_width < obj->text_width_limit) {
            chat_text[text_length] = character;
            chat_text[text_length + 1] = 0x5f;
            chat_text[text_length + 2] = 0x0;
            obj->needs_redraw = 1;
            return 1;
        }
    }

    chat_text[text_length] = character;
    Chat_SendLine((int32_t)obj, 0);
    chat_text[text_length + 1] = 0x0;
    obj->needs_redraw = 1;
    return 1;
}

/* 0x4603a0 */
uint32_t ObjUntyped::Chat_EndTextEntry(void)
{
    int32_t control = (int32_t)this;
    uint32_t reset_result;
    struct Control *obj = (struct Control *)control;
    if (obj->input_mode != 0) {
        obj->input_mode = 0;
        ((struct CMainFrame *)(g_mainFrame))->CMainFrame_SetCharCallback(0);
        if (obj->text != 0) {
            char *text_cursor = (char *)&obj->text;
            char *text_start = text_cursor;
            uint32_t text_length = 0xffffffff;
            char character = *text_cursor;
            while (text_length && character) {
                text_length--;
                text_cursor++;
                character = *text_cursor;
            }
            text_length = ~text_length;
            text_length--;
            if (text_length != 0) {
                *text_start = 0;
            }
        }
    }
    reset_result = (uint32_t)Control_SetState(g_activeControl, 0);
    g_activeControl = 0;
    return reset_result;
}

/* 0x460400 */
uint32_t ObjUntyped::Chat_BeginTextEntry(void)
{
    int32_t control = (int32_t)this;
    struct Control *self = (struct Control *)(uintptr_t)control;
    uint32_t active = self->input_mode;
    if (active != 0) {
        return active;
    }

    char *chat_text = (char *)self + offsetof(struct Control, text);
    size_t text_length = strlen(chat_text);
    if (text_length < 0x4f) {
        chat_text[text_length] = '_';
        chat_text[text_length + 1] = '\0';
    }

    char sender_label[0x50];
    const char *player_name = g_netConnection->player_names[0];
    const char *name_separator = (const char *)g_chatNameSeparator;
    size_t name_length = strlen(player_name);
    memcpy(sender_label, player_name, name_length + 1);
    memcpy(sender_label + name_length, name_separator, strlen(name_separator) + 1);
    int32_t label_width = Text_GetPrimaryWidth(sender_label, self->font_index);
    self->input_mode = 1;
    self->text_width_limit = (int32_t)(0x20du - (uint32_t)label_width);
    union {
        uint32_t (ObjUntyped::*method)(void);
        uint32_t key_handler_address;
    } callback;
    callback.method = &ObjUntyped::Chat_HandleTextKey;
    return ((struct CMainFrame *)(g_mainFrame))->CMainFrame_SetCharCallback(callback.key_handler_address);
}

/* 0x4604d0 */
uint32_t AM_FASTCALL Chat_SendLine(int32_t control, int32_t end_entry)
{
    uint32_t eax, ebx, ecx, edx, esi, edi, ebp;
    char chat_packet[135];

    ebx = control;
    edx = end_entry;

    eax = (uint32_t)g_netConnection;
    eax = ((struct NetConnection *)((struct NetConnection *)eax))->Net_ReadSlotArmy(0);
    eax++;
    ecx = 0xffffffff;
    chat_packet[0x14] = (char)eax;

    eax = (uint32_t)g_netConnection;
    esi = (uint32_t)((struct NetConnection *)eax)->local_army_name;
    edi = (uint32_t)(chat_packet + 0x15);
    ecx = 0xffffffff;
    while (ecx) {
        if (*(char *)esi == 0) break;
        ecx--;
        esi++;
    }
    if (ecx) {
        ecx--;
    }
    ecx = ~ecx;
    esi = esi - ecx;
    eax = ecx;
    edi = (uint32_t)(chat_packet + 0x15);
    ecx >>= 2;
    while (ecx--) {
        *(uint32_t *)edi = *(uint32_t *)esi;
        esi += 4;
        edi += 4;
    }
    ecx = eax;
    ecx &= 3;
    while (ecx--) {
        *(char *)edi = *(char *)esi;
        esi++;
        edi++;
    }

    esi = (uint32_t)g_chatNameSeparator;
    ecx = 0xffffffff;
    while (ecx) {
        if (*(char *)esi == 0) break;
        ecx--;
        esi++;
    }
    if (ecx) {
        ecx--;
    }
    ecx = ~ecx;
    esi = esi - ecx;
    ebp = ecx;
    edi = (uint32_t)(chat_packet + 0x15);
    ecx = 0xffffffff;
    while (ecx) {
        if (*(char *)edi == 0) break;
        ecx--;
        edi++;
    }
    if (ecx) {
        ecx--;
    }
    ecx = ebp;
    edi--;
    ecx >>= 2;
    while (ecx--) {
        *(uint32_t *)edi = *(uint32_t *)esi;
        esi += 4;
        edi += 4;
    }
    ecx = ebp;
    ebp = ebx + 0x44;
    ecx &= 3;
    while (ecx--) {
        *(char *)edi = *(char *)esi;
        esi++;
        edi++;
    }

    esi = ebp;
    ecx = 0xffffffff;
    while (ecx) {
        if (*(char *)esi == 0) break;
        ecx--;
        esi++;
    }
    if (ecx) {
        ecx--;
    }
    ecx = ~ecx;
    esi = esi - ecx;
    edi = (uint32_t)(chat_packet + 0x15);
    ebp = ecx;
    ecx = 0xffffffff;
    while (ecx) {
        if (*(char *)edi == 0) break;
        ecx--;
        edi++;
    }
    if (ecx) {
        ecx--;
    }
    ecx = ebp;
    edi--;
    ecx >>= 2;
    while (ecx--) {
        *(uint32_t *)edi = *(uint32_t *)esi;
        esi += 4;
        edi += 4;
    }
    ecx = ebp;
    ecx &= 3;
    while (ecx--) {
        *(char *)edi = *(char *)esi;
        esi++;
        edi++;
    }

    ecx = (uint32_t)(chat_packet + 0x14);
    ((struct ObjUntyped *)((char *)ecx))->Lobby_AppendChatLine();

    if (edx == 0) {
        ((struct Control *)ebx)->text[0] = '_';
        ((struct Control *)ebx)->offset_x = 0;
    } else {
        ((struct ObjUntyped *)((struct Control *)ebx))->Chat_EndTextEntry();
    }

    ecx = (uint32_t)(chat_packet + 0x14);
    return (uint32_t)((struct ObjUntyped *)((char *)ecx))->Net_BroadcastChatText();

}

/* 0x4605b0 */
uint32_t ObjUntyped::Input_AssignKeyboardBinding(void)
{
    uint32_t key_code = (uint32_t)this;
    uint8_t key_byte = (uint8_t)key_code;
    struct BindingPresetRow *gameplay = (struct BindingPresetRow *)g_gameplayBindingRows;
    struct BindingPresetRow *sarge = (struct BindingPresetRow *)g_sargeBindingRows;
    const char **key_name_table = (const char **)g_keyNames;
    struct Control *obj = (struct Control *)(uintptr_t)Screen_GetActiveControl();
    struct Widget *label;
    struct Control *text;
    uint32_t binding_row;
    int32_t sarge_binding;
    uint32_t binding_index;

    if (obj == 0) {
        return 0;
    }
    if (obj->input_mode == 3) {
        if (key_byte == 1) {
            ((struct ObjUntyped *)(0xd))->Input_AssignJoystickBinding();
        }
        return 0;
    }
    if (obj->input_mode != 2) {
        return 0;
    }
    binding_row = (uint32_t)obj->selection_key & 0xff;
    sarge_binding = obj->selection_key >= 0;

    if (key_byte != 1) {
        for (binding_index = 0; gameplay[binding_index].handler != 0; binding_index++) {
            if (binding_index == binding_row && !sarge_binding) {
                continue;
            }
            if (gameplay[binding_index].fixed_key == key_byte || key_name_table[key_byte] == 0) {
                Audio_PlaySound(0x3f0, 0x4001);
                return 0;
            }
            if (gameplay[binding_index].active_key == key_byte) {
                Audio_PlaySound(0x3f0, 0x4001);
                gameplay[binding_index].active_key = 0;
                label = g_screen->groups[35 + binding_index];
                text = (struct Control *)label->children[1];
                label->needs_redraw = 1;
                Control_SetText(text, (char *)g_undefinedKeyName);
                text->needs_redraw = 1;
            }
        }
        for (binding_index = 0; sarge[binding_index].handler != 0; binding_index++) {
            if (binding_index == binding_row && sarge_binding) {
                continue;
            }
            if (sarge[binding_index].fixed_key == key_byte) {
                Audio_PlaySound(0x3f0, 0x4001);
                return 0;
            }
            if (sarge[binding_index].active_key == key_byte) {
                Audio_PlaySound(0x3f0, 0x4001);
                sarge[binding_index].active_key = 0;
                label = g_screen->groups[3 + binding_index];
                text = (struct Control *)label->children[1];
                label->needs_redraw = 1;
                Control_SetText(text, (char *)g_undefinedKeyName);
                text->needs_redraw = 1;
            }
        }
        if (sarge_binding) {
            sarge[binding_row].active_key = key_byte;
        } else {
            gameplay[binding_row].active_key = key_byte;
        }
    } else if (sarge_binding) {
        key_byte = sarge[binding_row].active_key;
    } else {
        key_byte = gameplay[binding_row].active_key;
    }

    Control_SetText(obj, (char *)(uintptr_t)((struct ObjUntyped *)(key_byte))->Input_GetKeyName());
    obj->needs_redraw = 1;
    ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Input_EndBindingCapture();
    return 0;
}

/* 0x4607e0 */
uint32_t ObjUntyped::Input_AssignJoystickBinding(void)
{
    uint32_t button_code = (uint32_t)this;
    struct Control *obj = (struct Control *)Screen_GetActiveControl();
    if (obj == 0) {
        return 0;
    }

    uint32_t binding_row = obj->selection_key & 0xff;
    int32_t ecx = obj->input_mode;
    if (ecx != 3) {
        return 0;
    }

    char button_byte = (char)button_code;

    if (button_byte == '\r') {
        binding_row = binding_row * 3;
        button_byte = ((char *)g_joystickButtonBindings)[binding_row * 8];
        obj->needs_redraw = 1;
        Control_SetText(obj, (char *)(g_undefinedKeyName));
        ((struct ObjUntyped *)(obj))->Input_EndBindingCapture();
        return 1;
    }

    if (g_joystickBindings != 0) {
        int32_t label_offset = 0x7c;
        char *binding_slot = (char *)g_joystickButtonBindings;
        int32_t binding_index = 0;

        do {
            if (binding_index != binding_row && (int32_t)(uint8_t)*binding_slot == (int32_t)(uint8_t)button_byte) {
                Audio_PlaySound(0x4001, 0x3f0);
                struct Screen *ctx = g_screen;
                *binding_slot = 0;
                void *binding_label = *(void **)((char *)ctx + label_offset);
                int32_t *label_words = (int32_t *)binding_label;
                label_words[0x27] = 1;
                Control_SetText(binding_label, (char *)(g_undefinedKeyName));
                obj->needs_redraw = 1;
            }
            binding_slot += 0x18;
            label_offset += 4;
            binding_index++;
        } while (*(int32_t *)(binding_slot - 0x14) != 0);
    }

    ((char *)g_joystickButtonBindings)[binding_row * 8] = button_byte;

    ((struct ObjUntyped *)(binding_row))->Joystick_GetInputLabel();
    Control_SetText(obj, (char *)(g_undefinedKeyName));
    obj->needs_redraw = 1;
    ((struct ObjUntyped *)(obj))->Input_EndBindingCapture();

    return 1;
}

/* 0x4608f0 */
uint32_t ObjUntyped::Input_EndBindingCapture(void)
{
    int32_t control = (int32_t)this;
    int32_t *control_words = (int32_t *)control;
    int32_t input_mode = control_words[0x328 / 4];
    if (input_mode != 0) {
        control_words[0x328 / 4] = 0;
        ((struct CMainFrame *)(g_mainFrame))->CMainFrame_SetCharCallback(0);
        int32_t restore_colour = 1;
        Input_UpdateBindingLabelColor((struct Control *)(control), restore_colour);
    }
    int32_t active_control = (int)(g_activeControl);
    Control_SetState((struct Control *)((void *)active_control), 0);
    g_activeControl = 0;
    return (uint32_t)Screen_Invalidate();
}

/* 0x460940 */
uint32_t ObjUntyped::Input_BeginKeyboardBindingCapture(void)
{
    int32_t control = (int32_t)this;
    struct NetConnection *obj = (struct NetConnection *)control;
    if (obj->input_mode == 0) {
        obj->input_mode = 2;
        ((struct CMainFrame *)(g_mainFrame))->CMainFrame_SetCharCallback(0);
        Input_UpdateBindingLabelColor((struct Control *)(control), 0);
    }
    return 0;
}

/* 0x460970 */
uint32_t ObjUntyped::Input_BeginJoystickBindingCapture(void)
{
    int32_t control = (int32_t)this;
    struct NetConnection *self = (struct NetConnection *)control;
    if (self->input_mode == 0) {
        self->input_mode = 3;
        ((struct CMainFrame *)(g_mainFrame))->CMainFrame_SetCharCallback(0);
        Input_UpdateBindingLabelColor((struct Control *)(control), 0);
    }
    return 0;
}

/* 0x4609a0 */
uint32_t ObjUntyped::Input_GetKeyName(void)
{
    uint32_t key_code = (uint32_t)this;
    uint8_t key_byte = (uint8_t)key_code;
    const char *key_name = *(const char **)(g_keyNames + key_byte * 4);
    if (key_name == 0) {
        g_keyNameTerminator = 0;
        g_keyNameChar = key_byte;
        key_name = (const char *)g_keyNameBuffer;
    }
    if (*key_name == 0) {
        key_name = g_undefinedKeyName;
    }
    return (uint32_t)key_name;
}

/* 0x4609e0 */
uint32_t ObjUntyped::Chat_GetPrefixCode(void)
{
    int16_t lookup_index = (int16_t)this;

    int32_t signed_index = (int32_t)lookup_index;
    uint32_t lookup_result = (uint32_t)signed_index & 0xffffff00U;
    lookup_result |= ((uint8_t *)g_chatPrefixCodes)[signed_index * 4];
    return lookup_result;
}
