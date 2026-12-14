#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x451450 */
uint32_t ObjUntyped::Font_CreateGdiFonts(void)
{
    void * device_context = (void *)this;
    char face_name[32];
    struct {
        int32_t pixel_height;
        int32_t font_width;
        int32_t escapement;
        int32_t orientation;
        int32_t weight;
        uint8_t italic;
        uint8_t underline;
        uint8_t strikeout;
        uint8_t charset;
        uint8_t output_precision;
        uint8_t clip_precision;
        uint8_t quality;
        uint8_t pitch_and_family;
        char descriptor_face_name[32];
    } log_font;

    imp_LoadStringA((void *)(g_moduleHandle), 0xef14, face_name, 0x20);

    if (!g_italicDialogFont) {
        memset(&log_font, 0, sizeof(log_font));

        int32_t scaled_height = imp_MulDiv(0xb, imp_GetDeviceCaps((HDC)device_context, LOGPIXELSY), 0x48);
        log_font.pixel_height = -scaled_height;

        uint32_t face_name_length = 0xffffffff;
        char *face_name_end = face_name;
        while (*face_name_end && face_name_length) {
            ++face_name_end;
            --face_name_length;
        }
        face_name_length = ~face_name_length;

        log_font.weight = 0x1f4;
        log_font.italic = 1;

        char *copy_source = face_name_end - face_name_length;
        char *copy_target = log_font.descriptor_face_name;
        uint32_t copy_words = face_name_length >> 2;
        while (copy_words--) {
            *(int32_t *)copy_target = *(int32_t *)copy_source;
            copy_source += 4;
            copy_target += 4;
        }
        uint32_t trailing_bytes = face_name_length & 3;
        while (trailing_bytes--) {
            *copy_target++ = *copy_source++;
        }

        g_italicDialogFont = (unsigned int)(imp_CreateFontIndirectA((const struct tagLOGFONTA *)(&log_font)));
    }

    if (!g_dialogFont) {
        memset(&log_font, 0, sizeof(log_font));

        int32_t scaled_height = imp_MulDiv(0xb, imp_GetDeviceCaps((HDC)device_context, LOGPIXELSY), 0x48);
        log_font.pixel_height = -scaled_height;

        uint32_t face_name_length = 0xffffffff;
        char *face_name_end = face_name;
        while (*face_name_end && face_name_length) {
            ++face_name_end;
            --face_name_length;
        }
        face_name_length = ~face_name_length;

        log_font.weight = 0x1f4;

        char *copy_source = face_name_end - face_name_length;
        char *copy_target = log_font.descriptor_face_name;
        uint32_t copy_words = face_name_length >> 2;
        while (copy_words--) {
            *(int32_t *)copy_target = *(int32_t *)copy_source;
            copy_source += 4;
            copy_target += 4;
        }
        uint32_t trailing_bytes = face_name_length & 3;
        while (trailing_bytes--) {
            *copy_target++ = *copy_source++;
        }

        g_dialogFont = (unsigned int)(imp_CreateFontIndirectA((const struct tagLOGFONTA *)(&log_font)));
    }

    {
        memset(&log_font, 0, sizeof(log_font));

        int32_t scaled_height = imp_MulDiv(8, imp_GetDeviceCaps((HDC)device_context, LOGPIXELSY), 0x48);
        log_font.pixel_height = -scaled_height;

        uint32_t face_name_length = 0xffffffff;
        char *face_name_end = face_name;
        while (*face_name_end && face_name_length) {
            ++face_name_end;
            --face_name_length;
        }
        face_name_length = ~face_name_length;

        log_font.weight = 0x1f4;

        char *copy_source = face_name_end - face_name_length;
        char *copy_target = log_font.descriptor_face_name;
        uint32_t copy_words = face_name_length >> 2;
        while (copy_words--) {
            *(int32_t *)copy_target = *(int32_t *)copy_source;
            copy_source += 4;
            copy_target += 4;
        }
        uint32_t trailing_bytes = face_name_length & 3;
        while (trailing_bytes--) {
            *copy_target++ = *copy_source++;
        }

        g_smallFont = (unsigned int)(imp_CreateFontIndirectA((const struct tagLOGFONTA *)(&log_font)));
    }

    return 0;
}

/* 0x4515c0 */
uint32_t Font_DeleteGdiFonts(void)
{
    if (g_italicDialogFont != 0) {
        imp_DeleteObject((void *)g_italicDialogFont);
    }
    if (g_dialogFont != 0) {
        imp_DeleteObject((void *)g_dialogFont);
    }
    if (g_smallFont != 0) {
        imp_DeleteObject((void *)g_smallFont);
    }
    return 0;
}
