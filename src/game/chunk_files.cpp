#include <windows.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"

/* 0x432530 */
int32_t AM_FASTCALL File_FindChunkFromStart(struct FileStream *stream, uint32_t target_tag)
{
    int64_t stream_position = 0;
    uint32_t chunk_tag;
    int32_t chunk_size;
    int32_t scan_stopped = 0;
    int32_t chunk_found = 0;

    lib_fsetpos((uint32_t)stream, &stream_position);

    while (!scan_stopped) {
        if (!File_ReadExact((uint32_t)&chunk_tag, 1, 4, (uint32_t)stream, (uint32_t)g_fileReadSource, 0x197)) {
            scan_stopped = 1;
        } else if (chunk_tag == target_tag) {
            chunk_found = 1;
        } else {
            File_ReadExact((uint32_t)&chunk_size, 1, 4, (uint32_t)stream, (uint32_t)g_fileReadSource, 0x1a2);
            lib_fgetpos((uint32_t)stream, &stream_position);
            stream_position += (int64_t)chunk_size;
            lib_fsetpos((uint32_t)stream, &stream_position);
        }

        if (stream->stream_flags & CRT_IOEOF) {
            scan_stopped = 1;
        }
        if (chunk_found) {
            break;
        }
    }

    return chunk_found;
}

/* 0x432610 */
int32_t AM_FASTCALL File_FindChunk(struct FileStream *stream, int32_t target_tag)
{
    int32_t chunk_found = 0;
    int32_t scan_stopped = 0;
    int32_t chunk_tag;
    int32_t chunk_size;
    int64_t stream_position;
    uint32_t tag_read;

    while (scan_stopped == 0 && chunk_found == 0) {
        tag_read = File_ReadExact((uint32_t)(uintptr_t)&chunk_tag, 1, 4,
                              (uint32_t)(uintptr_t)stream, (uint32_t)(uintptr_t)g_fileReadSource, 0x1d8);
        scan_stopped = (tag_read == 0);
        if (chunk_tag == 0x46444f45) {
            scan_stopped = 1;
        }
        if (scan_stopped == 0) {
            if (chunk_tag == target_tag) {
                chunk_found = 1;
            } else {
                File_ReadExact((uint32_t)(uintptr_t)&chunk_size, 1, 4,
                                 (uint32_t)(uintptr_t)stream, (uint32_t)(uintptr_t)g_fileReadSource, 0x1e8);
                lib_fgetpos((uint32_t)(uintptr_t)stream, &stream_position);
                stream_position += (int64_t)chunk_size;
                lib_fsetpos((uint32_t)(uintptr_t)stream, &stream_position);
            }
            volatile int32_t flag = stream->stream_flags;
            if (flag & CRT_IOEOF) {
                scan_stopped = 1;
            }
        }
    }
    return chunk_found;
}

/* 0x4326e0 */
uint32_t AM_FASTCALL File_ReadClampedChunk(uint32_t stream, uint32_t chunk_buffer, uint32_t *read_limit)
{
    uint32_t chunk_size = stream;

    File_ReadExact((uint32_t)&chunk_size, 1, 4, stream, (uint32_t)g_fileReadSource, 0x216);
    if (chunk_size < *read_limit) {
        *read_limit = chunk_size;
    }
    File_ReadExact(chunk_buffer, 1, *read_limit, stream, (uint32_t)g_fileReadSource, 0x220);
    return 0;
}
