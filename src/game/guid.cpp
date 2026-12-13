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

/* 0x432200 */
uint32_t AM_FASTCALL Guid_FormatWideString(int32_t guid, void *wide_string)
{
    uint16_t *output_cursor = (uint16_t *)wide_string;
    const uint8_t *byte_order = (const uint8_t *)g_guidByteOrder;
    const uint16_t *hex_digits = (const uint16_t *)g_wideHexDigits;
    int order_index = 0;

    output_cursor[0] = 0x7b;
    output_cursor += 1;

    do {
        if (byte_order[order_index] == 0x2d) {
            output_cursor[0] = 0x2d;
            output_cursor += 1;
        } else {
            uint8_t byte_index = byte_order[order_index];
            uint8_t upper_nibble = ((const uint8_t *)guid)[byte_index] >> 4;
            output_cursor[0] = hex_digits[upper_nibble];
            uint8_t lower_nibble = ((const uint8_t *)guid)[byte_index] & 0xf;
            output_cursor[1] = hex_digits[lower_nibble];
            output_cursor += 2;
        }
        order_index++;
    } while (order_index < 0x14);

    output_cursor[0] = 0x7d;
    output_cursor[1] = 0;

    return 0x26;
}

/* 0x432270 */
uint32_t AM_FASTCALL Guid_CompareEquality(void *first_guid, void *second_guid)
{
    int * first_words = (int *)(first_guid);
    int * second_words = (int *)(second_guid);
    if (*first_words != *second_words) {
        return 0;
    }
    if (first_words[1] != second_words[1]) {
        return 0;
    }
    if (first_words[2] != second_words[2]) {
        return 0;
    }
    if (first_words[3] != second_words[3]) {
        return 0;
    }
    return 1;
}

/* 0x4322a0 */
int32_t ObjUntyped::Hex_DecodeDigit(void)
{
    char * digit_cursor = (char *)this;
    char hex_digit;
    int digit_value;

    hex_digit = *digit_cursor;
    if (hex_digit > 0x2f && hex_digit < 0x3a) {
        digit_value = (int)hex_digit;
        digit_value -= 0x30;
        return digit_value;
    }
    if (hex_digit > 0x60 && hex_digit < 0x67) {
        digit_value = (int)hex_digit;
        digit_value -= 0x57;
        return digit_value;
    }
    if (hex_digit > 0x40 && hex_digit < 0x47) {
        digit_value = (int)hex_digit;
        digit_value -= 0x37;
        return digit_value;
    }
    digit_value = 0;
    return digit_value;
}

/* 0x4322e0 */
void AM_FASTCALL Hex_ParseBytes(uint8_t *output_bytes, char **string_cursor, int32_t byte_count, int32_t reverse_order)
{

    for (int32_t i = 0; i < byte_count; i++) {
        if (**string_cursor == '-') {
            (*string_cursor)++;
        }

        uint8_t lower_nibble = (uint8_t)((struct ObjUntyped *)(*string_cursor + 1))->Hex_DecodeDigit();
        uint8_t upper_nibble = (uint8_t)((struct ObjUntyped *)(*string_cursor))->Hex_DecodeDigit();
        uint8_t decoded_byte = (uint8_t)(lower_nibble + (uint8_t)(upper_nibble << 4));

        if (reverse_order == 1) {
            output_bytes[byte_count - i - 1] = decoded_byte;
        } else {
            output_bytes[i] = decoded_byte;
        }

        *string_cursor += 2;
    }
}

/* 0x432360 */
uint32_t AM_FASTCALL Guid_ParseWideString(uint32_t wide_string, void *output_guid)
{
    char narrow_buffer;
    char closing_brace;
    void *guid_bytes = output_guid;

    Text_ConvertWideToMultibyte(&narrow_buffer, (void *)(wide_string), 0x40);
    if (narrow_buffer != 0x7b) {
        return 0x80004005;
    }

    Hex_ParseBytes((unsigned char *)(4), (char ** )(1), 0, 0);
    Hex_ParseBytes((unsigned char *)(2), (char ** )(1), 0, 0);
    Hex_ParseBytes((unsigned char *)(2), (char ** )(1), 0, 0);
    Hex_ParseBytes((unsigned char *)(8), 0, 0, 0);

    if (closing_brace != 0x7d) {
        ((int32_t *)guid_bytes)[0] = 0;
        ((int32_t *)guid_bytes)[1] = 0;
        ((int32_t *)guid_bytes)[2] = 0;
        ((int32_t *)guid_bytes)[3] = 0;
        return 0x80004005;
    }

    return 0;
}

/* 0x432410 */
uint32_t AM_FASTCALL Text_ConvertWideToMultibyte(char *output_string, void *wide_string, int32_t output_capacity)
{
    return imp_WideCharToMultiByte(0, 0, (const unsigned short *)(wide_string), -1, output_string, output_capacity, g_conversionFallback, &output_capacity);
}

/* 0x432430 */
uint32_t AM_FASTCALL Text_ConvertMultibyteToWide(void *wide_string, char *input_string, int32_t output_capacity)
{
    return imp_MultiByteToWideChar(0, 0, input_string, -1, (unsigned short *)(wide_string), output_capacity);
}
