#include <windows.h>
#include <math.h>
#include <stddef.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/116_text_4.h"

/* 0x45fe20 */
uint32_t ObjUntyped::Obj6a5050_HandleKeyChar(void)
{
    char key = (char)this;
    AM_TRACE(0x45fe20);
    struct Obj6a5050 *obj = g_6a5050;
    if (obj == NULL)
        return 0;

    switch (key) {
    case '"': case '#': case '*': case '.': case '/': case ':': case ';': case '<': case '>': case '?': case '\\': case '|':
        return 0;
    }

    char *text = obj->field_0x044;
    int32_t len = (int32_t)strlen(text);

    if (key != '\b' && key != '\r' && (key < ' ' || key > '~'))
        return 0;

    obj->key_accepted = 1;

    if (key == '\b') {
        if (len - 1 != 0)
            len = len - 1;
        text[len - 1] = '_';
        text[len] = '\0';
    } else if (key == '\r') {
        int32_t end = (int32_t)strlen(text) - 1;
        if (end != 0)
            text[end] = '\0';
        if (end <= 0) {
            strcpy(text, s_4bd368);
            const char *cursor = a_4cff88;
            size_t used = strlen(text);
            memcpy(&text[used], cursor, strlen(cursor) + 1);
            obj->needs_redraw = 1;
        } else {
            if (crt_strncmp(text, s_4bd368, g_6a5038) == 0) {
                ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Obj6a5050_RestoreDefaultName();
                if (g_6a5050 != NULL)
                    Obj6a5050_SetState(g_6a5050, 1);
                g_6a5050 = NULL;
                return 1;
            }
            if (((struct ObjUntyped *)((uint32_t)(uintptr_t)text))->Table6a63e8_ContainsStringIgnoreCase() != 0) {
                strcpy(text, s_4cff80);
                obj->needs_redraw = 1;
            } else {
                int32_t row = obj->field_0x038;
                ((struct ObjUntyped *)((uint32_t)row))->g_6a6488_Set_46a7d0();
                strcpy(g_playerName, text);
                strcpy(g_playerNames[row], g_playerName);
                UpdatePlayerStats(row, 1, 1);
                if (obj->handler_event3 != 0)
                    (((struct ObjUntyped *)(obj))->*am_pmf_at((const void *)((uintptr_t)obj->handler_event3), (void (ObjUntyped::**)(void))0))();
                ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Obj6a5050_RestoreDefaultName();
                obj->field_0x334 = obj;
                ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Player_StoreNameRowAndUpdateStats();
                Obj6a5944_SetFlagsOnAllGroupsAndItems();
            }
        }
    } else if (len < 0x10) {
        if (Gfx_TextWidth(text, obj->field_0x00c) < obj->text_width) {
            text[len - 1] = key;
            text[len] = '_';
            text[len + 1] = '\0';
        }
    }

    obj->needs_redraw = 1;
    return 1;
}

/* 0x460140 */
uint32_t ObjUntyped::Obj6a5050_RestoreDefaultName(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x460140);
    struct Obj6a5050 *obj = (struct Obj6a5050 *)(uintptr_t)arg_1;

    if (obj->field_0x328 == 0) {
        return 0;
    }

    obj->field_0x328 = 0;
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4089c0(0);
    obj->field_0x334 = obj;

    if (crt_strncmp(obj->field_0x044, s_4bd368, g_6a5038) != 0) {
        const char *dst = obj->field_0x044;
        const char *src = (const char *)a_4cff88;
        int32_t equal = 1;
        for (;;) {
            uint8_t c = (uint8_t)*dst;
            if (c != (uint8_t)*src) {
                equal = 0;
                break;
            }
            if (c == 0) {
                break;
            }
            dst++;
            src++;
        }

        if (!equal) {
            return Obj6a5944_SetFlagsOnAllGroupsAndItems();
        }

        uint32_t count = 0;
        while (s_4bd368[count] != '\0') {
            count++;
        }
        count++;

        uint32_t i;
        for (i = 0; i < count; i++) {
            obj->field_0x044[i] = s_4bd368[i];
        }
    }

    Obj6a5050_SetState(obj, 0);
    return Obj6a5944_SetFlagsOnAllGroupsAndItems();
}

/* 0x460200 */
uint32_t ObjUntyped::Obj6a5050_BeginNameEntry(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x460200);
    struct Obj6a5050 *self = (struct Obj6a5050 *)arg_1;
    uint32_t v_eax = self->field_0x328;
    if (v_eax != 0) {
        return 0;
    }
    int32_t len = (int32_t)strlen(self->field_0x044);
    if (len < 0x11) {
        self->field_0x044[len] = '_';
        self->field_0x044[len + 1] = '\0';
    }
    self->text_width = 0xc8;
    self->field_0x328 = 1;
#ifdef _MSC_VER
    union {
        uint32_t (ObjUntyped::*method)(void);
        uint32_t address;
    } callback;
    callback.method = &ObjUntyped::Obj6a5050_HandleKeyChar;
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4089c0(callback.address);
#else
    ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4089c0((uint32_t)am_fnaddr_of(&ObjUntyped::Obj6a5050_HandleKeyChar));
#endif
    g_6a5050 = self;
    self->needs_redraw = 1;
    return 0;
}

/* 0x460260 */
uint32_t ObjUntyped::g_6a5050_Set_460260(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x460260);
    g_6a5050 = (struct Obj6a5050 *)(arg_1);
    return 0;
}

/* 0x460270 */
uint32_t G6a5050_Get_460270(void)
{
    AM_TRACE(0x460270);
    return (unsigned int)(g_6a5050);
}

/* 0x460280 */
uint32_t ObjUntyped::Obj6a5050_HandleTextEditKey(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x460280);
    struct Obj6a5050 *obj = (struct Obj6a5050 *)G6a5050_Get_460270();
    uint8_t bl = (uint8_t)arg_1;

    if (obj == NULL) {
        return 0;
    }

    if (bl == 0x1b) {
        ((struct ObjUntyped *)(obj))->Obj6a5050_EndTextEntry();
        Obj6a5944_SetFlagsOnAllGroupsAndItems();
        return 1;
    }

    uint8_t *text_ptr = (uint8_t *)(obj->field_0x044);
    uint32_t len = 0;
    while (text_ptr[len] != 0) {
        len++;
    }

    if (bl != 0x8 && bl != 0xd && bl != 0x2e && (bl < 0x20 || bl > 0x7e || bl == 0x23)) {
        return 0;
    }

    obj->left = 1;

    if (bl == 0x8) {
        if (len != 0) {
            len--;
        }
        text_ptr[len] = 0x5f;
        text_ptr[len + 1] = 0x0;
        obj->needs_redraw = 1;
        return 1;
    }

    if (bl == 0xd) {
        text_ptr[len] = 0x0;
        if (text_ptr[len + 1] != 0) {
            TextEdit_AppendLineToMsgRingAndSendPacket((int32_t)obj, 1);
        }
        text_ptr[len + 1] = 0x0;
        obj->needs_redraw = 1;
        return 1;
    }

    if (len < 0x4f) {
        uint32_t text_width = Gfx_TextWidth((const char *)&text_ptr[len], obj->field_0x00c);
        if (text_width < obj->text_width) {
            text_ptr[len] = bl;
            text_ptr[len + 1] = 0x5f;
            text_ptr[len + 2] = 0x0;
            obj->needs_redraw = 1;
            return 1;
        }
    }

    text_ptr[len] = bl;
    TextEdit_AppendLineToMsgRingAndSendPacket((int32_t)obj, 0);
    text_ptr[len + 1] = 0x0;
    obj->needs_redraw = 1;
    return 1;
}

/* 0x4603a0 */
uint32_t ObjUntyped::Obj6a5050_EndTextEntry(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4603a0);
    struct Obj6a5050 *obj = (struct Obj6a5050 *)arg_1;
    if (obj->field_0x328 != 0) {
        obj->field_0x328 = 0;
        ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4089c0(0);
        if (obj->field_0x044 != 0) {
            char *ptr = (char *)&obj->field_0x044;
            char *end = ptr;
            uint32_t ecx = 0xffffffff;
            char al = *ptr;
            while (ecx && al) {
                ecx--;
                ptr++;
                al = *ptr;
            }
            ecx = ~ecx;
            ecx--;
            if (ecx != 0) {
                *end = 0;
            }
        }
    }
    Obj6a5050_SetState(g_6a5050, 0);
    g_6a5050 = 0;
    return 0;
}

/* 0x460400 */
uint32_t ObjUntyped::Obj6a5050_BeginNameEntryAppendCursor(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x460400);
    struct Obj6a5050 *self = (struct Obj6a5050 *)(uintptr_t)arg_1;
    uint32_t active = self->field_0x328;
    if (active != 0) {
        return active;
    }

    char *text = (char *)self + offsetof(struct Obj6a5050, field_0x044);
    size_t length = strlen(text);
    if (length < 0x4f) {
        text[length] = '_';
        text[length + 1] = '\0';
    }

    char label[0x50];
    const char *name = g_obj_4b4188->army_name_buffers[0];
    const char *suffix = (const char *)a_4cff8c;
    size_t name_length = strlen(name);
    memcpy(label, name, name_length + 1);
    memcpy(label + name_length, suffix, strlen(suffix) + 1);
    int32_t width = Gfx_TextWidth(label, self->field_0x00c);
    self->field_0x328 = 1;
    self->text_width = (int32_t)(0x20du - (uint32_t)width);
#ifdef _MSC_VER
    union {
        uint32_t (ObjUntyped::*method)(void);
        uint32_t address;
    } callback;
    callback.method = &ObjUntyped::Obj6a5050_HandleTextEditKey;
    return ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4089c0(callback.address);
#else
    return ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4089c0((uint32_t)(uintptr_t)am_fnaddr_of(&ObjUntyped::Obj6a5050_HandleTextEditKey));
#endif
}

/* 0x4604d0 */
uint32_t AM_FASTCALL TextEdit_AppendLineToMsgRingAndSendPacket(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x4604d0);
    uint32_t eax, ebx, ecx, edx, esi, edi, ebp;
    char local_buf[135];

    ebx = arg_1;
    edx = arg_2;

    eax = (uint32_t)g_obj_4b4188;
    eax = ((struct NetConnection *)((struct NetConnection *)eax))->Obj4b4188_GetArray218Entry_426f60(0);
    eax++;
    ecx = 0xffffffff;
    local_buf[0x14] = (char)eax;

    eax = (uint32_t)g_obj_4b4188;
    esi = (uint32_t)((struct NetConnection *)eax)->field_0x250;
    edi = (uint32_t)(local_buf + 0x15);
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
    edi = (uint32_t)(local_buf + 0x15);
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

    esi = (uint32_t)a_4cff8c;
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
    edi = (uint32_t)(local_buf + 0x15);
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
    edi = (uint32_t)(local_buf + 0x15);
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

    ecx = (uint32_t)(local_buf + 0x14);
    ((struct ObjUntyped *)((char *)ecx))->StrQueue6a570c_AppendLine();

    if (edx == 0) {
        ((struct Obj6a5050 *)ebx)->field_0x044[0] = '_';
        ((struct Obj6a5050 *)ebx)->x = 0;
    } else {
        ((struct ObjUntyped *)((struct Obj6a5050 *)ebx))->Obj6a5050_EndTextEntry();
    }

    ecx = (uint32_t)(local_buf + 0x14);
    ((struct ObjUntyped *)((char *)ecx))->Net_SendStringPacket();

    return 0;
}

/* 0x4605b0 */
uint32_t ObjUntyped::Input_AssignKeyCode_4605b0(void)
{
    uint32_t key_code = (uint32_t)this;
    AM_TRACE(0x4605b0);
    uint8_t key = (uint8_t)key_code;
    struct ControlBindingRow *gameplay = (struct ControlBindingRow *)a_4d0380;
    struct ControlBindingRow *sarge = (struct ControlBindingRow *)a_4d0710;
    const char **key_names = (const char **)a_4cf940;
    struct Obj6a5050 *obj = (struct Obj6a5050 *)(uintptr_t)G6a5050_Get_460270();
    struct Obj45cc50 *label;
    struct Obj6a5050 *text;
    uint32_t row;
    int32_t is_sarge;
    uint32_t i;

    if (obj == 0) {
        return 0;
    }
    if (obj->field_0x328 == 3) {
        if (key == 1) {
            ((struct ObjUntyped *)(0xd))->AssignKey_4607e0();
        }
        return 0;
    }
    if (obj->field_0x328 != 2) {
        return 0;
    }
    row = (uint32_t)obj->field_0x038 & 0xff;
    is_sarge = obj->field_0x038 >= 0;

    if (key != 1) {
        for (i = 0; gameplay[i].field_0x000 != 0; i++) {
            if (i == row && !is_sarge) {
                continue;
            }
            if (gameplay[i].key_code == key || key_names[key] == 0) {
                Audio_StartOrCreateEntryById(0x3f0, 0x4001);
                return 0;
            }
            if (gameplay[i].active == key) {
                Audio_StartOrCreateEntryById(0x3f0, 0x4001);
                gameplay[i].active = 0;
                label = g_lobby->children[35 + i];
                text = (struct Obj6a5050 *)label->children[1];
                label->needs_redraw = 1;
                SetText_45e6f0(text, (char *)s_4cff90);
                text->needs_redraw = 1;
            }
        }
        for (i = 0; sarge[i].field_0x000 != 0; i++) {
            if (i == row && is_sarge) {
                continue;
            }
            if (sarge[i].key_code == key) {
                Audio_StartOrCreateEntryById(0x3f0, 0x4001);
                return 0;
            }
            if (sarge[i].active == key) {
                Audio_StartOrCreateEntryById(0x3f0, 0x4001);
                sarge[i].active = 0;
                label = g_lobby->children[3 + i];
                text = (struct Obj6a5050 *)label->children[1];
                label->needs_redraw = 1;
                SetText_45e6f0(text, (char *)s_4cff90);
                text->needs_redraw = 1;
            }
        }
        if (is_sarge) {
            sarge[row].active = key;
        } else {
            gameplay[row].active = key;
        }
    } else if (is_sarge) {
        key = sarge[row].active;
    } else {
        key = gameplay[row].active;
    }

    SetText_45e6f0(obj, (char *)(uintptr_t)((struct ObjUntyped *)(key))->Input_KeyName());
    obj->needs_redraw = 1;
    ((struct ObjUntyped *)((int32_t)(uintptr_t)obj))->Obj6a5050_Clear_4608f0();
    return 0;
}

/* 0x4607e0 */
uint32_t ObjUntyped::AssignKey_4607e0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4607e0);
    struct Obj6a5050 *obj = (struct Obj6a5050 *)G6a5050_Get_460270();
    if (obj == 0) {
        return 0;
    }

    uint32_t eax = obj->field_0x038 & 0xff;
    int32_t ecx = obj->field_0x328;
    if (ecx != 3) {
        return 0;
    }

    char cl_val = (char)arg_1;

    if (cl_val == '\r') {
        eax = eax * 3;
        cl_val = ((char *)a_4d0a54)[eax * 8];
        obj->needs_redraw = 1;
        SetText_45e6f0(obj, (char *)(s_4cff90));
        ((struct ObjUntyped *)(obj))->Obj6a5050_Clear_4608f0();
        return 1;
    }

    if (g_joystickBindings != 0) {
        int32_t ebp = 0x7c;
        char *edi = (char *)a_4d0a54;
        int32_t esi = 0;

        do {
            if (esi != eax && (int32_t)(uint8_t)*edi == (int32_t)(uint8_t)cl_val) {
                Audio_StartOrCreateEntryById(0x4001, 0x3f0);
                struct Obj6a5944 *ctx = g_lobby;
                *edi = 0;
                void *entry = *(void **)((char *)ctx + ebp);
                int32_t *entry_i32 = (int32_t *)entry;
                entry_i32[0x27] = 1;
                SetText_45e6f0(entry, (char *)(s_4cff90));
                obj->needs_redraw = 1;
            }
            edi += 0x18;
            ebp += 4;
            esi++;
        } while (*(int32_t *)(edi - 0x14) != 0);
    }

    ((char *)a_4d0a54)[eax * 8] = cl_val;

    ((struct ObjUntyped *)(eax))->Input_JoystickButtonName();
    SetText_45e6f0(obj, (char *)(s_4cff90));
    obj->needs_redraw = 1;
    ((struct ObjUntyped *)(obj))->Obj6a5050_Clear_4608f0();

    return 1;
}

/* 0x4608f0 */
uint32_t ObjUntyped::Obj6a5050_Clear_4608f0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4608f0);
    int32_t *esi = (int32_t *)arg_1;
    int32_t field_0x328 = esi[0x328 / 4];
    if (field_0x328 != 0) {
        esi[0x328 / 4] = 0;
        ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4089c0(0);
        int32_t edx = 1;
        Obj6a5944_SetChildFromRec_45da00((struct Obj6a5050 *)(arg_1), edx);
    }
    int32_t ecx = (int)(g_6a5050);
    Obj6a5050_SetState((struct Obj6a5050 *)((void *)ecx), 0);
    g_6a5050 = 0;
    Obj6a5944_SetFlagsOnAllGroupsAndItems();
    return 0;
}

/* 0x460940 */
uint32_t ObjUntyped::Obj6a5050_EnterMode2IfIdle(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x460940);
    struct NetConnection *obj = (struct NetConnection *)arg_1;
    if (obj->field_0x328 == 0) {
        obj->field_0x328 = 2;
        ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4089c0(0);
        Obj6a5944_SetChildFromRec_45da00((struct Obj6a5050 *)(arg_1), 0);
    }
    return 0;
}

/* 0x460970 */
uint32_t ObjUntyped::Obj6a5050_EnterMode3IfIdle(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x460970);
    struct NetConnection *self = (struct NetConnection *)arg_1;
    if (self->field_0x328 == 0) {
        self->field_0x328 = 3;
        ((struct CMainFrame *)(g_main_wnd))->CMainFrame_4089c0(0);
        Obj6a5944_SetChildFromRec_45da00((struct Obj6a5050 *)(arg_1), 0);
    }
    return 0;
}

/* 0x4609a0 */
uint32_t ObjUntyped::Input_KeyName(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4609a0);
    uint8_t cl = (uint8_t)arg_1;
    const char *result = *(const char **)(a_4cf940 + cl * 4);
    if (result == 0) {
        g_6a5041 = 0;
        g_6a5040 = cl;
        result = (const char *)a_6a5040;
    }
    if (*result == 0) {
        result = s_4cff90;
    }
    return (uint32_t)result;
}

/* 0x4609e0 */
uint32_t ObjUntyped::fn_4609e0(void)
{
    int16_t arg_1 = (int16_t)this;
    AM_TRACE(0x4609e0);

    int32_t index = (int32_t)arg_1;
    uint32_t result = (uint32_t)index & 0xffffff00U;
    result |= ((uint8_t *)a_4b8c70)[index * 4];
    return result;
}
