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

/* 0x4519f0 */
int32_t ObjUntyped::Number_ParseNonnegativeInteger(void)
{
    uint32_t text = (uint32_t)this;
    int32_t integer = lib_atoi(text);
    if (integer < 0) {
        integer = 0;
    }
    return integer;
}

/* 0x451a00 */
int32_t ObjUntyped::Number_ParseTenths(void)
{
    char * decimal_text = (char *)this;

    char *number_text = decimal_text;

    if (number_text == NULL) {
        return 0;
    }

    if (number_text[0] == '-') {
        int32_t integer_part = ((struct ObjUntyped *)(number_text + 1))->Number_ParseTenths();
        return -integer_part;
    }

    char *scan_end = number_text;
    uint32_t scan_budget = 0xffffffff;

    while (scan_budget != 0) {
        if (*scan_end == 0) {
            scan_budget--;
            break;
        }
        scan_end++;
        scan_budget--;
    }

    scan_budget = ~scan_budget;
    scan_budget--;

    uint32_t scan_limit = scan_budget;

    if (scan_limit <= 0) {
        uint32_t integer_part = lib_atoi((uint32_t)number_text);
        int32_t tenths = (int32_t)(integer_part * 5) * 2;
        return tenths;
    }

    uint32_t dot_index = 0;
    while (dot_index < scan_limit) {
        if (number_text[dot_index] == '.') {
            int32_t scaled_integer = 0;

            if (dot_index > 0) {
                number_text[dot_index] = 0;
                uint32_t whole_number = lib_atoi((uint32_t)number_text);
                scaled_integer = (int32_t)(whole_number * 5) * 2;
            }

            uint32_t fraction_limit = scan_limit - 1;

            if (dot_index < fraction_limit) {
                int32_t fraction_char = (int8_t)number_text[dot_index + 1];
                scaled_integer = scaled_integer + fraction_char - 0x30;
            }

            return scaled_integer;
        }
        dot_index++;
    }

    uint32_t integer_part = lib_atoi((uint32_t)number_text);
    int32_t tenths = (int32_t)(integer_part * 5) * 2;
    return tenths;
}
