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

#include "hybrid/101_misc_451450.h"

/* 0x451450 */
uint32_t ObjUntyped::InitFont(void)
{
    void * arg_1 = (void *)this;
    AM_TRACE(0x451450);
    char loc_5c[32];
    struct {
        int32_t lfHeight;
        int32_t lfWidth;
        int32_t lfEscapement;
        int32_t lfOrientation;
        int32_t lfWeight;
        uint8_t lfItalic;
        uint8_t lfUnderline;
        uint8_t lfStrikeOut;
        uint8_t lfCharSet;
        uint8_t lfOutPrecision;
        uint8_t lfClipPrecision;
        uint8_t lfQuality;
        uint8_t lfPitchAndFamily;
        char lfFaceName[32];
    } loc_3c;

    imp_LoadStringA((void *)(g_moduleInstance), 0xef14, loc_5c, 0x20);

    if (!g_italicDialogFont) {
        memset(&loc_3c, 0, sizeof(loc_3c));

        int32_t height = imp_MulDiv(0xb, imp_GetDeviceCaps((HDC)arg_1, 0x5a), 0x48);
        loc_3c.lfHeight = -height;

        uint32_t len = 0xffffffff;
        char *p = loc_5c;
        while (*p && len) {
            ++p;
            --len;
        }
        len = ~len;

        loc_3c.lfWeight = 0x1f4;
        loc_3c.lfItalic = 1;

        char *src = p - len;
        char *dst = loc_3c.lfFaceName;
        uint32_t q = len >> 2;
        while (q--) {
            *(int32_t *)dst = *(int32_t *)src;
            src += 4;
            dst += 4;
        }
        uint32_t r = len & 3;
        while (r--) {
            *dst++ = *src++;
        }

        g_italicDialogFont = (unsigned int)(imp_CreateFontIndirectA((const struct tagLOGFONTA *)(&loc_3c)));
    }

    if (!g_dialogFont) {
        memset(&loc_3c, 0, sizeof(loc_3c));

        int32_t height = imp_MulDiv(0xb, imp_GetDeviceCaps((HDC)arg_1, 0x5a), 0x48);
        loc_3c.lfHeight = -height;

        uint32_t len = 0xffffffff;
        char *p = loc_5c;
        while (*p && len) {
            ++p;
            --len;
        }
        len = ~len;

        loc_3c.lfWeight = 0x1f4;

        char *src = p - len;
        char *dst = loc_3c.lfFaceName;
        uint32_t q = len >> 2;
        while (q--) {
            *(int32_t *)dst = *(int32_t *)src;
            src += 4;
            dst += 4;
        }
        uint32_t r = len & 3;
        while (r--) {
            *dst++ = *src++;
        }

        g_dialogFont = (unsigned int)(imp_CreateFontIndirectA((const struct tagLOGFONTA *)(&loc_3c)));
    }

    {
        memset(&loc_3c, 0, sizeof(loc_3c));

        int32_t height = imp_MulDiv(8, imp_GetDeviceCaps((HDC)arg_1, 0x5a), 0x48);
        loc_3c.lfHeight = -height;

        uint32_t len = 0xffffffff;
        char *p = loc_5c;
        while (*p && len) {
            ++p;
            --len;
        }
        len = ~len;

        loc_3c.lfWeight = 0x1f4;

        char *src = p - len;
        char *dst = loc_3c.lfFaceName;
        uint32_t q = len >> 2;
        while (q--) {
            *(int32_t *)dst = *(int32_t *)src;
            src += 4;
            dst += 4;
        }
        uint32_t r = len & 3;
        while (r--) {
            *dst++ = *src++;
        }

        g_fontHandle = (unsigned int)(imp_CreateFontIndirectA((const struct tagLOGFONTA *)(&loc_3c)));
    }

    return 0;
}

/* 0x4515c0 */
uint32_t GdiObjects_DeleteGlobals(void)
{
    AM_TRACE(0x4515c0);
    if (g_italicDialogFont != 0) {
        imp_DeleteObject((void *)g_italicDialogFont);
    }
    if (g_dialogFont != 0) {
        imp_DeleteObject((void *)g_dialogFont);
    }
    if (g_fontHandle != 0) {
        imp_DeleteObject((void *)g_fontHandle);
    }
    return 0;
}
