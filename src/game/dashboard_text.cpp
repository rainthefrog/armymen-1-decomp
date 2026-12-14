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

/* 0x441300 */
uint32_t AM_FASTCALL Dashboard_AppendWrappedText(char *input_text, uint32_t line_metadata)
{
    struct Dashboard *obj = g_dashboard;
    if (obj == NULL || input_text == NULL)
        return (uint32_t)(uintptr_t)obj;

    size_t allocation_bytes = strlen(input_text) + 1;
    char *text_copy = (char *)(uintptr_t)lib_malloc(allocation_bytes);
    if (text_copy == NULL)
        return 0;

    memcpy(text_copy, input_text, strlen(input_text) + 1);
    struct DashboardEntry *entry = g_dashboard->entries[0x34 / 4];
    if (entry == NULL)
        return lib_free(text_copy);

    struct TextWidget *data = (struct TextWidget *)entry->widget;
    char *line_start = text_copy;
    int colour_prefix = (int8_t)*text_copy;
    int has_colour_prefix = colour_prefix > 0 && colour_prefix < ' ';
    if (has_colour_prefix)
        ++line_start;

    int lines_written = 0;
    while (*line_start != '\0') {
        if (lines_written == data->line_capacity)
            return 0;

        char *next_line = line_start;
        if ((int32_t)Font_MeasureText(line_start, 0, NULL) > (int32_t)g_textWrapWidth) {
            char fit_probe[60];
            size_t probe_length = strlen(line_start);
            if (probe_length > sizeof(fit_probe) - 1)
                probe_length = sizeof(fit_probe) - 1;

            memcpy(fit_probe, line_start, probe_length);
            fit_probe[probe_length] = '\0';
            while ((int32_t)Font_MeasureText(fit_probe, 0, NULL) > (int32_t)g_textWrapWidth)
                fit_probe[--probe_length] = '\0';

            size_t split_index = probe_length;
            while (split_index > 0 && line_start[split_index] != ' ')
                --split_index;
            if (split_index == 0)
                split_index = probe_length;

            line_start[split_index] = '\0';
            next_line = line_start + split_index + 1;
        }

        char *line_buffer = data->line_buffers[lines_written];
        if (has_colour_prefix)
            lib_sprintf(line_buffer, g_prefixedTextFormat, (int8_t)*text_copy, line_start);
        else
            lib_sprintf(line_buffer, g_stringFormat, line_start);

        line_buffer = data->line_buffers[lines_written];
        struct TextLineBuffer *buffer =
            CONTAINING_RECORD(line_buffer, struct TextLineBuffer, text);
        buffer->unused_000 = line_metadata;
        ++lines_written;

        if (next_line == line_start)
            *line_start = '\0';
        line_start = next_line;
    }

    int count = data->line_capacity;
    if (count > 0) {
        char *saved_line_buffers[0xc8 / sizeof(char *)];
        memcpy(saved_line_buffers, data->line_buffers, count * sizeof(*saved_line_buffers));
        for (int i = 0; i < count; ++i) {
            data->line_buffers[i] = saved_line_buffers[(i + lines_written) % count];
            count = data->line_capacity;
        }
    }
    return lib_free(text_copy);
}

/* 0x4415a0 */
uint32_t AM_FASTCALL Graphics_DrawWrappedText(void *rect, char *input_text)
{
    const RECT *wrap_rect = (const RECT *)rect;
    char line_buffer[260];
    int16_t line_measurement[4];
    int16_t x, y;
    int32_t wrap_width;
    int32_t line_length;
    int32_t measure_status;
    int8_t split_index;
    int line_drawn;
    int text_done;

    if (wrap_rect == NULL || input_text == NULL)
        return 0;

    x = (int16_t)wrap_rect->left;
    y = (int16_t)((int16_t)wrap_rect->top + 0x28);
    wrap_width = wrap_rect->right - wrap_rect->left;
    Text_SetColors(0xff, 0);
    text_done = 0;

    do {
        split_index = -1;
        line_length = 0;
        line_drawn = 0;
        do {
            char character = *input_text;
            line_buffer[line_length] = character;
            line_buffer[line_length + 1] = 0;

            if (character == 0) {
                line_buffer[line_length] = 0;
                line_measurement[0] = 0;
                line_measurement[1] = 0;
                measure_status = Text_MeasureOnPrimary(line_buffer, line_measurement, 5);
                if (measure_status != 0)
                    return measure_status;
                if (line_measurement[2] > wrap_width) {
                    if (split_index >= 0)
                        line_buffer[split_index] = 0;
                    input_text += split_index - line_length;
                    line_length = split_index + 1;
                    Text_DrawOnSurface(g_primarySurface, g_primaryRect->left + x,
                                 g_primaryRect->top + y, line_buffer, 5, 0);
                    y = (int16_t)(y + line_measurement[3] + 8);
                    Text_DrawOnSurface(g_primarySurface, g_primaryRect->left + x,
                                 g_primaryRect->top + y, line_buffer + line_length, 5, 0);
                    y = (int16_t)(y + line_measurement[3] + 8);
                } else {
                    line_length++;
                    split_index = 0;
                    input_text++;
                    line_buffer[line_length] = 0;
                    Text_DrawOnSurface(g_primarySurface, g_primaryRect->left + x,
                                 g_primaryRect->top + y, line_buffer, 5, 0);
                    y = (int16_t)(y + line_measurement[3] + 8);
                }
                line_drawn = 1;
                text_done = 1;
            } else if (character == '\n' || character == ' ') {
                line_measurement[0] = 0;
                line_measurement[1] = 0;
                measure_status = Text_MeasureOnPrimary(line_buffer, line_measurement, 5);
                if (measure_status != 0)
                    return measure_status;
                if (line_measurement[2] > wrap_width) {
                    if (split_index >= 0) {
                        input_text += split_index - line_length;
                        line_length = split_index + 1;
                        line_buffer[split_index] = 0;
                    }
                    Text_DrawOnSurface(g_primarySurface, g_primaryRect->left + x,
                                 g_primaryRect->top + y, line_buffer, 5, 0);
                    line_drawn = 1;
                    y = (int16_t)(y + line_measurement[3] + 8);
                } else {
                    line_buffer[line_length] = ' ';
                    split_index = (int8_t)line_length;
                    line_length++;
                    input_text++;
                    line_buffer[line_length] = 0;
                }
            } else if (line_length < 0x40) {
                line_length++;
                input_text++;
                line_buffer[line_length] = 0;
            } else {
                if (split_index != -1) {
                    input_text += split_index - line_length;
                    line_length = split_index + 1;
                    line_buffer[split_index] = 0;
                    line_buffer[line_length] = *input_text;
                    line_length++;
                    line_buffer[line_length] = 0;
                } else {
                    split_index = 0;
                    while (line_length != 0 && split_index == 0) {
                        line_length--;
                        if (line_length != 0) {
                            input_text--;
                            line_buffer[line_length] = 0;
                            measure_status = Text_MeasureOnPrimary(line_buffer, line_measurement, 5);
                            if (measure_status != 0)
                                return measure_status;
                            if (line_measurement[2] < wrap_width)
                                split_index = (int8_t)line_length;
                        }
                    }
                }
                measure_status = Text_MeasureOnPrimary(line_buffer, line_measurement, 5);
                if (measure_status != 0)
                    return measure_status;
                Text_DrawOnSurface(g_primarySurface, g_primaryRect->left + x,
                             g_primaryRect->top + y, line_buffer, 5, 0);
                line_drawn = 1;
                y = (int16_t)(y + line_measurement[3] + 8);
            }
        } while (!line_drawn);
    } while (!text_done);

    return text_done;
}

/* 0x4418a0 */
uint32_t ObjUntyped::Text_DrawTextWithBackground(void)
{
    char * input_text = (char *)this;
    if (input_text == 0) {
        return 0;
    }
    char *length_text = input_text;
    uint32_t text_length = 0;
    while (length_text[text_length] != '\0') {
        text_length++;
    }
    if (text_length == 0) {
        return 0;
    }
    char *text_copy = (char *)lib_malloc(text_length);
    if (text_copy == 0) {
        return 0;
    }
    char *copy_source = input_text;
    char *copy_target = text_copy;
    uint32_t length_index = 0;
    while (copy_source[length_index] != '\0') {
        length_index++;
    }
    uint32_t copy_length = length_index;
    uint32_t copy_index = 0;
    while (copy_index < copy_length / 4) {
        ((uint32_t *)copy_target)[copy_index] = ((uint32_t *)copy_source)[copy_index];
        copy_index++;
    }
    uint32_t trailing_bytes = copy_length % 4;
    copy_index = 0;
    while (copy_index < trailing_bytes) {
        copy_target[copy_length - trailing_bytes + copy_index] = copy_source[copy_length - trailing_bytes + copy_index];
        copy_index++;
    }
    uint32_t rect_left = g_textRectLeft;
    uint32_t rect_width = g_textRectWidth;
    uint32_t rect_top = g_textRectTop;
    uint32_t rect_height = g_textRectHeight;
    uint32_t rect_right = rect_left + rect_width;
    uint32_t rect_bottom = rect_top + rect_height;
    g_textSetupResult = Dashboard_ClearByteAndReturnItsAddress(0xc0);
    ((struct ObjUntyped *)(&rect_right))->Surface_ClearPrimaryRect();
    Graphics_DrawWrappedText(text_copy, (char *)(&rect_right));
    lib_free(text_copy);
    return 0;
}

/* 0x441990 */
uint32_t AM_FASTCALL Progress_DrawBar(int32_t completed, int32_t total)
{
    float completed_float = (float)completed;
    float total_float = (float)total;
    float progress_ratio = completed_float / total_float;
    uint32_t return_code = 0;

    if (progress_ratio != 0.0f) {
        int32_t bar_width = g_progressRight - g_progressLeft;
        float fill_width = (float)bar_width * progress_ratio;

        if (fill_width != 0.0f) {
            struct tagRECT rect;
            rect.left = g_progressLeft;
            rect.top = g_progressTop;
            rect.right = (int32_t)fill_width + g_progressLeft;
            rect.bottom = g_progressBottom;
            Surface_FillPrimaryRect(&rect, 0xff00);
        }
    }

    return return_code;
}

/* 0x441a30 */
uint32_t ObjUntyped::Game_ClearContextIndex(void)
{
    int32_t game_state = (int32_t)this;
    struct Game *game = (struct Game *)game_state;
    if (game->state_context != 0) {
        struct NetConnection *obj = (struct NetConnection *)game->state_context;
        obj->send_ring_index = 0;
    }
    return 0;
}

/* 0x441a40 */
uint32_t Text_ReturnZero(void)
{
    return 0;
}

/* 0x441a50 */
uint32_t AM_FASTCALL Dashboard_AppendText(char *input_text)
{
    return Dashboard_AppendWrappedText(input_text, 0);
}

/* 0x441a60 */
uint32_t ObjUntyped::Dashboard_HandleFirstEntry(void)
{
    int32_t action = (int32_t)this;
    if (action == 1) {
        ((struct ObjUntyped *)((uint32_t)action))->Net_BroadcastReadyState();
    } else {
        struct DashboardEntry *entry = g_dashboard->entries[0];
        if (entry != NULL) {
            struct ImageWidgetState *data = (struct ImageWidgetState *)(entry->widget);
            data->selected = 1;
        }
    }
    g_mouseFireDown = 0;
    g_game->input_delay = imp_GetTickCount() + 0xfa;
    ((struct ObjUntyped *)(0))->Audio_SetProgressSoundStopped();
    return 0;
}

/* 0x441ab0 */
uint32_t Dashboard_SetFirstEntryLatch(void)
{
    struct DashboardEntry *entry = g_dashboard->entries[0];
    if (entry != NULL) {
        struct ImageWidgetState *data = (struct ImageWidgetState *)(entry->widget);
        data->entry_latch = 1;
    }
    return (uint32_t)(uintptr_t)entry;
}
