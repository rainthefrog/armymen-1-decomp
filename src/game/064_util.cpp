#include <windows.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"

#include "hybrid/064_util.h"

/* 0x432530 */
int32_t AM_FASTCALL File_ScanToDword(struct CrtFile *file, uint32_t target)
{
    AM_TRACE(0x432530);
    int64_t pos = 0;
    uint32_t tag;
    int32_t chunk_len;
    int32_t done = 0;
    int32_t found = 0;

    lib_fsetpos((uint32_t)file, &pos);

    while (!done) {
        if (!File_ReadChecked((uint32_t)&tag, 1, 4, (uint32_t)file, (uint32_t)s_4b46ec, 0x197)) {
            done = 1;
        } else if (tag == target) {
            found = 1;
        } else {
            File_ReadChecked((uint32_t)&chunk_len, 1, 4, (uint32_t)file, (uint32_t)s_4b46ec, 0x1a2);
            lib_fgetpos((uint32_t)file, &pos);
            pos += (int64_t)chunk_len;
            lib_fsetpos((uint32_t)file, &pos);
        }

        if (file->_flag & CRT_IOEOF) {
            done = 1;
        }
        if (found) {
            break;
        }
    }

    return found;
}

/* 0x432610 */
int32_t AM_FASTCALL File_FindChunk(struct CrtFile *f, int32_t tag)
{
    AM_TRACE(0x432610);
    int32_t found = 0;
    int32_t stop = 0;
    int32_t chunk_tag;
    int32_t chunk_size;
    int64_t pos;
    uint32_t ok;

    while (stop == 0 && found == 0) {
        ok = File_ReadChecked((uint32_t)(uintptr_t)&chunk_tag, 1, 4,
                              (uint32_t)(uintptr_t)f, (uint32_t)(uintptr_t)s_4b46ec, 0x1d8);
        stop = (ok == 0);
        if (chunk_tag == 0x46444f45) {
            stop = 1;
        }
        if (stop == 0) {
            if (chunk_tag == tag) {
                found = 1;
            } else {
                File_ReadChecked((uint32_t)(uintptr_t)&chunk_size, 1, 4,
                                 (uint32_t)(uintptr_t)f, (uint32_t)(uintptr_t)s_4b46ec, 0x1e8);
                lib_fgetpos((uint32_t)(uintptr_t)f, &pos);
                pos += (int64_t)chunk_size;
                lib_fsetpos((uint32_t)(uintptr_t)f, &pos);
            }
            volatile int32_t flag = f->_flag;
            if (flag & CRT_IOEOF) {
                stop = 1;
            }
        }
    }
    return found;
}

/* 0x4326e0 */
uint32_t AM_FASTCALL File_ReadClampedBlock(uint32_t stream, uint32_t dst, uint32_t *max_len)
{
    AM_TRACE(0x4326e0);
    uint32_t len = stream;

    File_ReadChecked((uint32_t)&len, 1, 4, stream, (uint32_t)s_4b46ec, 0x216);
    if (len < *max_len) {
        *max_len = len;
    }
    File_ReadChecked(dst, 1, *max_len, stream, (uint32_t)s_4b46ec, 0x220);
    return 0;
}
