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

#include "hybrid/083_text.h"

/* 0x441300 */
uint32_t AM_FASTCALL Obj696eac_AddWrappedText(char *text, uint32_t value)
{
    AM_TRACE(0x441300);
    struct Dashboard *obj = g_dashboard;
    if (obj == NULL || text == NULL)
        return (uint32_t)(uintptr_t)obj;

    size_t allocation_size = strlen(text) + 1;
    char *copy = (char *)(uintptr_t)lib_malloc(allocation_size);
    if (copy == NULL)
        return 0;

    memcpy(copy, text, strlen(text) + 1);
    struct DashboardEntry *entry = g_dashboard->entries[0x34 / 4];
    if (entry == NULL)
        return lib_free(copy);

    struct Obj696eacTextData *data = (struct Obj696eacTextData *)entry->widget_data;
    char *line = copy;
    int prefix = (int8_t)*copy;
    int has_prefix = prefix > 0 && prefix < ' ';
    if (has_prefix)
        ++line;

    int written = 0;
    while (*line != '\0') {
        if (written == data->field_0x003)
            return 0;

        char *next = line;
        if ((int32_t)Font_MeasureString(line, 0, NULL) > (int32_t)g_textWrapWidth) {
            char probe[60];
            size_t length = strlen(line);
            if (length > sizeof(probe) - 1)
                length = sizeof(probe) - 1;

            memcpy(probe, line, length);
            probe[length] = '\0';
            while ((int32_t)Font_MeasureString(probe, 0, NULL) > (int32_t)g_textWrapWidth)
                probe[--length] = '\0';

            size_t split = length;
            while (split > 0 && line[split] != ' ')
                --split;
            if (split == 0)
                split = length;

            line[split] = '\0';
            next = line + split + 1;
        }

        char *dest = data->text_table[written];
        if (has_prefix)
            lib_sprintf(dest, s_4bcc34, (int8_t)*copy, line);
        else
            lib_sprintf(dest, s_4b2840, line);

        dest = data->text_table[written];
        struct Obj696eacTextBuffer *buffer =
            CONTAINING_RECORD(dest, struct Obj696eacTextBuffer, text);
        buffer->field_0x000 = value;
        ++written;

        if (next == line)
            *line = '\0';
        line = next;
    }

    int count = data->field_0x003;
    if (count > 0) {
        char *saved[0xc8 / sizeof(char *)];
        memcpy(saved, data->text_table, count * sizeof(*saved));
        for (int i = 0; i < count; ++i) {
            data->text_table[i] = saved[(i + written) % count];
            count = data->field_0x003;
        }
    }
    return lib_free(copy);
}

/* 0x4415a0 */
uint32_t AM_FASTCALL Gfx_DrawWrappedText(void *rect, char *text)
{
    AM_TRACE(0x4415a0);
    const RECT *area = (const RECT *)rect;
    char line[260];
    int16_t size[4];
    int16_t x, y;
    int32_t width;
    int32_t len;
    int32_t result;
    int8_t lastSpace;
    int drew;
    int done;

    if (area == NULL || text == NULL)
        return 0;

    x = (int16_t)area->left;
    y = (int16_t)((int16_t)area->top + 0x28);
    width = area->right - area->left;
    SetTextColours_413e00(0xff, 0);
    done = 0;

    do {
        lastSpace = -1;
        len = 0;
        drew = 0;
        do {
            char c = *text;
            line[len] = c;
            line[len + 1] = 0;

            if (c == 0) {
                line[len] = 0;
                size[0] = 0;
                size[1] = 0;
                result = Gfx_MeasureText(line, size, 5);
                if (result != 0)
                    return result;
                if (size[2] > width) {
                    if (lastSpace >= 0)
                        line[lastSpace] = 0;
                    text += lastSpace - len;
                    len = lastSpace + 1;
                    Gfx_DrawText(g_primarySurface, g_4e2dd8_rect->left + x,
                                 g_4e2dd8_rect->top + y, line, 5, 0);
                    y = (int16_t)(y + size[3] + 8);
                    Gfx_DrawText(g_primarySurface, g_4e2dd8_rect->left + x,
                                 g_4e2dd8_rect->top + y, line + len, 5, 0);
                    y = (int16_t)(y + size[3] + 8);
                } else {
                    len++;
                    lastSpace = 0;
                    text++;
                    line[len] = 0;
                    Gfx_DrawText(g_primarySurface, g_4e2dd8_rect->left + x,
                                 g_4e2dd8_rect->top + y, line, 5, 0);
                    y = (int16_t)(y + size[3] + 8);
                }
                drew = 1;
                done = 1;
            } else if (c == '\n' || c == ' ') {
                size[0] = 0;
                size[1] = 0;
                result = Gfx_MeasureText(line, size, 5);
                if (result != 0)
                    return result;
                if (size[2] > width) {
                    if (lastSpace >= 0) {
                        text += lastSpace - len;
                        len = lastSpace + 1;
                        line[lastSpace] = 0;
                    }
                    Gfx_DrawText(g_primarySurface, g_4e2dd8_rect->left + x,
                                 g_4e2dd8_rect->top + y, line, 5, 0);
                    drew = 1;
                    y = (int16_t)(y + size[3] + 8);
                } else {
                    line[len] = ' ';
                    lastSpace = (int8_t)len;
                    len++;
                    text++;
                    line[len] = 0;
                }
            } else if (len < 0x40) {
                len++;
                text++;
                line[len] = 0;
            } else {
                if (lastSpace != -1) {
                    text += lastSpace - len;
                    len = lastSpace + 1;
                    line[lastSpace] = 0;
                    line[len] = *text;
                    len++;
                    line[len] = 0;
                } else {
                    lastSpace = 0;
                    while (len != 0 && lastSpace == 0) {
                        len--;
                        if (len != 0) {
                            text--;
                            line[len] = 0;
                            result = Gfx_MeasureText(line, size, 5);
                            if (result != 0)
                                return result;
                            if (size[2] < width)
                                lastSpace = (int8_t)len;
                        }
                    }
                }
                result = Gfx_MeasureText(line, size, 5);
                if (result != 0)
                    return result;
                Gfx_DrawText(g_primarySurface, g_4e2dd8_rect->left + x,
                             g_4e2dd8_rect->top + y, line, 5, 0);
                drew = 1;
                y = (int16_t)(y + size[3] + 8);
            }
        } while (!drew);
    } while (!done);

    return done;
}

/* 0x4418a0 */
uint32_t ObjUntyped::Gfx_FillRectAndDrawWrappedText_4418a0(void)
{
    char * arg_1 = (char *)this;
    AM_TRACE(0x4418a0);
    if (arg_1 == 0) {
        return 0;
    }
    char *str = arg_1;
    uint32_t len = 0;
    while (str[len] != '\0') {
        len++;
    }
    if (len == 0) {
        return 0;
    }
    char *buf = (char *)lib_malloc(len);
    if (buf == 0) {
        return 0;
    }
    char *src = arg_1;
    char *dst = buf;
    uint32_t i = 0;
    while (src[i] != '\0') {
        i++;
    }
    uint32_t count = i;
    uint32_t j = 0;
    while (j < count / 4) {
        ((uint32_t *)dst)[j] = ((uint32_t *)src)[j];
        j++;
    }
    uint32_t rem = count % 4;
    j = 0;
    while (j < rem) {
        dst[count - rem + j] = src[count - rem + j];
        j++;
    }
    uint32_t val1 = g_4b8a98;
    uint32_t val2 = g_4b8a9c;
    uint32_t val3 = g_4b8a9a;
    uint32_t val4 = g_4b8a9e;
    uint32_t sum1 = val1 + val2;
    uint32_t sum2 = val3 + val4;
    g_6968d8 = ClearByteG6968e0ReturnAddr_443770(0xc0);
    ((struct ObjUntyped *)(&sum1))->DDraw_ColorFillRect_406410();
    Gfx_DrawWrappedText(buf, (char *)(&sum1));
    lib_free(buf);
    return 0;
}

/* 0x441990 */
uint32_t AM_FASTCALL Progress_DrawBar_441990(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x441990);
    float f_param1 = (float)arg_1;
    float f_param2 = (float)arg_2;
    float ratio = f_param1 / f_param2;
    uint32_t result = 0;

    if (ratio != 0.0f) {
        int32_t diff = g_4b8cc8 - g_4b8cc0;
        float product = (float)diff * ratio;

        if (product != 0.0f) {
            struct tagRECT rect;
            rect.left = g_4b8cc0;
            rect.top = g_4b8cc4;
            rect.right = (int32_t)product + g_4b8cc0;
            rect.bottom = g_4b8ccc;
            DDraw_BltColorFill(&rect, 0xff00);
        }
    }

    return result;
}

/* 0x441a30 */
uint32_t ObjUntyped::fn_441a30(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x441a30);
    struct Game *game = (struct Game *)arg_1;
    if (game->field_0x020 != 0) {
        struct NetConnection *obj = (struct NetConnection *)game->field_0x020;
        obj->field_0x014 = 0;
    }
    return 0;
}

/* 0x441a40 */
uint32_t Nop_441a40(void)
{
    AM_TRACE(0x441a40);
    return 0;
}

/* 0x441a50 */
uint32_t AM_FASTCALL Obj696eac_AddWrappedText0_441a50(char *text)
{
    AM_TRACE(0x441a50);
    return Obj696eac_AddWrappedText(text, 0);
}

/* 0x441a60 */
uint32_t ObjUntyped::Dashboard_Entry0Callback_441a60(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x441a60);
    if (arg_1 == 1) {
        ((struct ObjUntyped *)((uint32_t)arg_1))->Obj4b4188_StoreSlotAndSendPacket_425630();
    } else {
        struct DashboardEntry *entry = g_dashboard->entries[0];
        if (entry != NULL) {
            struct Obj696eacInitData02 *data = (struct Obj696eacInitData02 *)(entry->widget_data);
            data->hit_flag = 1;
        }
    }
    g_4fe464 = 0;
    g_game->input_delay = imp_GetTickCount() + 0xfa;
    ((struct ObjUntyped *)(0))->Audio_StartOrStopSoundOfTable4fe4c0Entry();
    return 0;
}

/* 0x441ab0 */
uint32_t fn_441ab0(void)
{
    AM_TRACE(0x441ab0);
    struct DashboardEntry *entry = g_dashboard->entries[0];
    if (entry != NULL) {
        struct Obj696eacInitData02 *data = (struct Obj696eacInitData02 *)(entry->widget_data);
        data->unknown_0x008 = 1;
    }
    return (uint32_t)(uintptr_t)entry;
}
