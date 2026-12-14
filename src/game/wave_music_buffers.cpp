#include <windows.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <dsound.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

struct Audio_ChannelRecord {
    int32_t id;
    int32_t file;
    int32_t path;
};

struct Audio_SecondaryRecord {
    int32_t sound_id;
    int32_t slot;
    uint16_t flags;
    uint16_t refcount;
    uint8_t padding[36];
};

/* 0x40ff70 */
int32_t AM_FASTCALL Audio_InitDirectSound(uint32_t hwnd, uint32_t channels)
{

    g_waveCapacity = channels;
    g_archiveCapacity = 0x10;
    g_archiveNextId = 0;
    g_archives = (uint32_t)-1;
    g_waveCount = 0;
    g_archiveCount = 0;

    int32_t result = (int32_t)imp_DirectSoundCreate(
        NULL, (LPDIRECTSOUND *)&g_directSound_typed, NULL);
    if (result != 0) {
        Audio_ReleaseDirectSound();
        return result;
    }

    result = (int32_t)IDirectSound_SetCooperativeLevel(
        g_directSound_typed, (HWND)(uintptr_t)hwnd, 1);
    if (result != 0)
        return result;

    struct Audio_ChannelRecord *channel_records =
        (struct Audio_ChannelRecord *)(uintptr_t)lib_malloc(g_archiveCapacity * 12);
    g_archives = (uint32_t)(uintptr_t)channel_records;
    if (channel_records == NULL) {
        g_archives = (uint32_t)-1;
        return result;
    }

    for (uint32_t i = 0; i < g_archiveCapacity; ++i) {
        channel_records[i].id = -1;
        channel_records[i].file = 0;
        channel_records[i].path = 0;
    }

    struct Audio_SecondaryRecord *secondary_records =
        (struct Audio_SecondaryRecord *)(uintptr_t)lib_malloc(channels * 48);
    g_waves = (uint32_t)(uintptr_t)secondary_records;
    if (secondary_records == NULL) {
        g_archives = (uint32_t)-1;
        return result;
    }

    for (uint32_t i = 0; i < channels; ++i) {
        secondary_records[i].sound_id = -1;
        secondary_records[i].slot = -1;
        secondary_records[i].flags = 0;
        secondary_records[i].refcount = 0;
    }

    g_directSoundReady = 1;
    return 0;
}

/* 0x410090 */
uint32_t Audio_FreeWavesAndArchives(void)
{
    struct AudioWave *records;
    struct AudioArchive *files;
    uint32_t i;

    if (g_waves != 0) {
        records = (struct AudioWave *)(uintptr_t)g_waves;
        for (i = 0; i < g_waveCapacity; ++i, ++records) {
            if (records->sound_id != -1) {
                if ((records->flags & 0x10) != 0) {
                    if (records->file != 0) {
                        lib_free((void *)(uintptr_t)records->file);
                        records->file = 0;
                    }
                    if (records->data_size != 0) {
                        lib_free((void *)(uintptr_t)records->data_size);
                        records->data_size = 0;
                    }
                } else if (records->archive_path != 0) {
                    lib_free((void *)(uintptr_t)records->archive_path);
                    records->archive_path = 0;
                }
            }
        }
        lib_free((void *)(uintptr_t)g_waves);
        g_waves = 0;
    }

    if (g_archives != (uint32_t)-1) {
        files = (struct AudioArchive *)(uintptr_t)g_archives;
        for (i = 0; i < g_archiveCount; ++i, ++files) {
            if (files->file != 0) {
                if (files->path != 0) {
                    lib_free((void *)(uintptr_t)files->path);
                    files->path = 0;
                }
                lib_fclose((int32_t)files->file);
                files->file = 0;
            }
        }
        if (g_archives != (uint32_t)-1)
            lib_free((void *)(uintptr_t)g_archives);
        g_archives = (uint32_t)-1;
    }

    return Audio_ReleaseDirectSound();
}

/* 0x410190 */
uint32_t AM_FASTCALL Wave_Load(uint32_t sound_id, uint32_t requested_flags, uint32_t archive_id, void *file_offset)
{
    struct AudioWave *rec;
    uint32_t index;
    index = 0xffffffff;
    uint32_t * offset;
    offset = (uint32_t *)file_offset;
    struct _iobuf *fp;
    const char *text;
    uint16_t flags;
    flags = (uint16_t)requested_flags;

    if (Wave_FindBySoundId((int32_t)sound_id, &rec) == 1) {
        index = (uint32_t)rec->slot;
        rec->refcount++;
        return index;
    }
    rec = (struct AudioWave *)(intptr_t)((struct ObjUntyped *)(&index))->Wave_FindFree();
    if (rec == (struct AudioWave *)(intptr_t)-1) {
        return 0xffffffff;
    }
    fp = (struct _iobuf *)(intptr_t)((struct ObjUntyped *)((int32_t)archive_id))->Archive_GetFile();
    text = (const char *)(intptr_t)((struct ObjUntyped *)((int32_t)archive_id))->Archive_GetPath();
    rec->sound_id = (int32_t)sound_id;
    rec->slot = (int32_t)index;
    rec->flags = flags;

    if ((flags & 0x10) == 0x10) {
        char * name;
        name = (char *)(uintptr_t)(sound_id & 0xffff);
        uint32_t len;
        HRSRC res;
        void *data;

        rec->archive_path = sound_id;
        len = (uint32_t)strlen(name);
        rec->file = (int32_t)lib_malloc(len + 1);
        if (rec->file == 0) {
            goto	fail;
        }
        lib_crt_strncpy((char *)(intptr_t)rec->file, name, len);
        res = imp_FindResourceA(NULL, (const char *)(intptr_t)rec->file, (const char *)10  );
        rec->data_offset = (int32_t)imp_SizeofResource(NULL, res);
        if (rec->data_offset != 0) {
            rec->data_size = lib_malloc((uint32_t)rec->data_offset);
            if (rec->data_size == 0) {
                goto	fail;
            }
        }
        data = imp_GlobalLock((HGLOBAL)res);
        if (data != NULL) {
            memcpy((void *)(uintptr_t)rec->data_size, data, (uint32_t)rec->data_offset);
        }
        imp_GlobalUnlock((HGLOBAL)res);
    } else {
        if (Wave_ReadFormat(fp, *offset, &rec->format) != 0) {
            goto	fail;
        }
        if (Wave_FindData((int32_t)(intptr_t)fp, *offset, 0, &rec->data_size) != 0) {
            goto	fail;
        }
        rec->file = (int32_t)(intptr_t)fp;
        *offset = lib_ftell((uint32_t)(uintptr_t)fp);
        rec->data_offset = (int32_t)*offset;
        if (text == NULL) {
            rec->archive_path = 0;
        } else {
            rec->archive_path = lib_malloc((uint32_t)strlen(text) + 1);
            if (rec->archive_path == 0) {
                goto	fail;
            }
            strcpy((char *)(uintptr_t)rec->archive_path, text);
        }
    }
    g_waveCount++;
    rec->refcount++;
    return (uint32_t)rec->slot;

fail:
    index = 0xffffffff;
    rec->sound_id = -1;
    rec->slot = -1;
    rec->flags = 0;
    rec->refcount = 0;
    return index;
}

/* 0x4103f0 */
uint32_t ObjUntyped::Wave_Release(void)
{
    int32_t wave_slot = (int32_t)this;
    if (g_waves == 0) {
        return 0;
    }

    struct AudioWave *rec;
    uint32_t index;
    uint32_t status = Wave_FindBySlot(wave_slot, &rec, &index);
    if (status == 2) {
        return 2;
    }

    if (rec->refcount == 1) {
        if ((rec->flags & 0x10) != 0) {
            if (rec->file != 0) {
                lib_free((void *)(uintptr_t)rec->file);
                rec->file = 0;
            }
            if (rec->data_size != 0) {
                lib_free((void *)(uintptr_t)rec->data_size);
                rec->data_size = 0;
            }
        } else {
            if (rec->archive_path != 0) {
                lib_free((void *)(uintptr_t)rec->archive_path);
                rec->archive_path = 0;
            }
        }
    }

    rec->refcount--;
    if (rec->refcount == 0) {
        rec->sound_id = -1;
        rec->slot = -1;
        rec->flags = 0;
    }

    return (uint32_t)(uintptr_t)rec;
}

/* 0x4104b0 */
uint32_t Audio_ReleaseDirectSound(void)
{

    if (g_directSound != 0) {
        uint32_t result = ((uint32_t (AM_STDCALL *)(void *))(*(void ***)g_directSound)[2])((void *)g_directSound);
        if (result == 0) {
            g_directSound = 0;
        }
        return result;
    }
    return 0;
}

/* 0x4104d0 */
uint32_t Audio_GetDirectSound(void)
{
    return *(uint32_t *)g_directSoundAddress;
}

/* 0x4104e0 */
long AM_FASTCALL DSBuffer_GetFrequency(struct IDirectSoundBuffer *buf, unsigned long *frequency)
{
    return IDirectSoundBuffer_GetFrequency(buf, frequency);
}

/* 0x4104f0 */
long AM_FASTCALL DSBuffer_SetFrequency(struct IDirectSoundBuffer *buf, unsigned long frequency)
{
    return IDirectSoundBuffer_SetFrequency(buf, frequency);
}

/* 0x410500 */
long AM_FASTCALL DSBuffer_GetVolume(struct IDirectSoundBuffer *buf, long *volume)
{
    return IDirectSoundBuffer_GetVolume(buf, volume);
}

/* 0x410510 */
long AM_FASTCALL DSBuffer_SetVolume(struct IDirectSoundBuffer *buf, long volume)
{
    return IDirectSoundBuffer_SetVolume(buf, volume);
}

/* 0x410520 */
long AM_FASTCALL DSBuffer_GetPan(struct IDirectSoundBuffer *buf, long *pan)
{
    return IDirectSoundBuffer_GetPan(buf, pan);
}

/* 0x410530 */
long AM_FASTCALL DSBuffer_SetPan(struct IDirectSoundBuffer *buf, long pan)
{
    return IDirectSoundBuffer_SetPan(buf, pan);
}

/* 0x410540 */
int32_t ObjUntyped::DSBuffer_StopIfNonNull(void)
{
    struct IDirectSoundBuffer * buf = (struct IDirectSoundBuffer *)this;
    if (buf == NULL)
        return 1;
    IDirectSoundBuffer_Stop(buf);
    return 0;
}

/* 0x410560 */
uint32_t FileStream::Wave_CheckRiffHeader(void)
{
    struct FileStream * stream = this;
    uint32_t result = 1;
    uint64_t header;
    int found;

    if (lib_fseek((uint32_t)(uintptr_t)stream, 0, 0) != 0)
        return result;

    found = 0;
    while ((stream->stream_flags & CRT_IOEOF) == 0) {
        if (lib_fread((uint32_t)(uintptr_t)&header, 8, 1,
                      (uint32_t)(uintptr_t)stream) != 1)
            return result;

        if (crt_strncmp(g_riffTag, (const char *)&header, 4) == 0)
            found = 1;

        if (lib_fseek((uint32_t)(uintptr_t)stream,
                      (uint32_t)(header >> 32), 1) != 0)
            return result;
        if (found)
            break;
    }

    if (!found)
        return result;

    found = 0;
    while ((stream->stream_flags & CRT_IOEOF) == 0) {
        if (lib_fread((uint32_t)(uintptr_t)&header, 8, 1,
                      (uint32_t)(uintptr_t)stream) != 1)
            return result;

        if (crt_strncmp(g_waveFormTag, (const char *)&header, 4) == 0)
            found = 1;

        if (lib_fseek((uint32_t)(uintptr_t)stream,
                      (uint32_t)(header >> 32), 1) != 0)
            return result;
        if (found)
            break;
    }

    if (!found)
        return result;

    lib_ftell((uint32_t)(uintptr_t)stream);
    return 0;
}

/* 0x410650 */
uint32_t AM_FASTCALL Wave_ReadFormat(FILE *fp, uint32_t offset, WAVEFORMATEX *out)
{

    if (lib_fseek((uint32_t)(uintptr_t)fp, offset, 0) != 0) {
        return 1;
    }

    int found = 0;
    struct {
        char id[4];
        uint32_t size;
    } chunk;

    while ((fp->_flag & 0x10) == 0) {
        if (lib_fread((uint32_t)(uintptr_t)&chunk, 8, 1, (uint32_t)(uintptr_t)fp) != 1) {
            return 1;
        }
        if (crt_strncmp(g_fmtChunkTag, chunk.id, 4) == 0) {
            found = 1;
            break;
        }
        if (lib_fseek((uint32_t)(uintptr_t)fp, chunk.size, 1) != 0) {
            return 1;
        }
    }

    if (!found) {
        return 1;
    }

    out->wFormatTag = 0;
    out->nChannels = 0;
    out->nSamplesPerSec = 0;
    out->nAvgBytesPerSec = 0;
    out->nBlockAlign = 0;
    out->wBitsPerSample = 0;
    out->cbSize = 0;

    if (lib_fread((uint32_t)(uintptr_t)out, chunk.size, 1, (uint32_t)(uintptr_t)fp) != 1) {
        return 1;
    }

    return 0;
}

/* 0x410710 */
uint32_t AM_FASTCALL Wave_FindData(int32_t stream_handle, uint32_t start_offset, uint32_t unused_arg, void *out_size)
{

    uint32_t chunk[2];
    uint32_t found = 0;
    struct ObjAudioStream *stream = (struct ObjAudioStream *)(uintptr_t)stream_handle;

    if (stream_handle == 0) {
        return 1;
    }
    if (lib_fseek((uint32_t)stream_handle, start_offset, 0) != 0) {
        return 1;
    }

    while ((stream->flags_00c & 0x10) == 0) {
        if (lib_fread((uint32_t)(uintptr_t)chunk, 8, 1, (uint32_t)stream_handle) != 1) {
            return 1;
        }
        if (crt_strncmp(g_dataChunkTag, (const char *)chunk, 4) == 0) {
            found = 1;
        } else if (lib_fseek((uint32_t)stream_handle, chunk[1], 1) != 0) {
            return 1;
        }
        if (found) {
            break;
        }
    }

    if (!found) {
        return 1;
    }
    *(uint32_t *)out_size = chunk[1];
    return 0;
}

/* 0x4107b0 */
uint32_t AM_FASTCALL Wave_FindBySlot(int32_t wave_slot, struct AudioWave **wave_out, uint32_t *index_out)
{

    uint32_t esi_val;
    uint32_t ebx_val;
    uint32_t edi_val;
    struct AudioWave *entry;
    uint32_t *count = &g_waveCapacity;

    if (wave_slot == -1) {
        return 2;
    }

    esi_val = g_waves;
    *wave_out = (struct AudioWave *)esi_val;

    if (esi_val == 0 || esi_val == 0xFFFFFFFF) {
        *wave_out = (struct AudioWave *)0xFFFFFFFF;
        return 2;
    }

    ebx_val = g_waveCapacity;
    edi_val = 0;

    if (ebx_val > 0) {
        do {
            entry = *wave_out;
            esi_val = (uint32_t)entry;
            if (entry->slot == wave_slot) {
                break;
            }
            esi_val += 0x30;
            edi_val++;
            *wave_out = (struct AudioWave *)esi_val;
            ebx_val = *count;
        } while (edi_val < ebx_val);
    }

    if (edi_val != ebx_val) {
        entry = *wave_out;
        uint32_t result = (entry->slot == wave_slot) ? 1 : 0;
        *index_out = edi_val;
        return result;
    }

    *wave_out = (struct AudioWave *)0xFFFFFFFF;
    *index_out = edi_val;
    return 2;
}

/* 0x410840 */
uint32_t ObjUntyped::Wave_SlotLoaded(void)
{
    uint32_t wave_slot = (uint32_t)this;

    uint8_t buf[56];
    uint32_t var1 = Wave_FindBySlot(wave_slot, (struct AudioWave ** )(&buf[4]), (unsigned int *)(&buf[8]));

    return (var1 == 1);
}

/* 0x410870 */
uint32_t AM_FASTCALL Wave_FindBySoundId(int32_t sound_id, void *wave_out)
{
    uint32_t esi;
    esi = g_waves;
    uint32_t ebx;
    uint32_t edi;
    uint32_t eax;

    if (esi == 0) {
        goto	skip_loop;
    }

    ebx = g_waveCapacity;
    edi = 0;

    if (ebx == 0) {
        goto	check_found;
    }

    do {
        if (*(int32_t *)esi == sound_id) {
            goto	check_found;
        }
        edi++;
        esi += 0x30;
    } while (edi < ebx);

check_found:
    if (edi == ebx) {
        goto	skip_loop;
    }

    if (*(int32_t *)esi == sound_id) {
        eax = 1;
    } else {
        eax = 0;
    }

    *(void **)wave_out = (void *)esi;
    return eax;

skip_loop:
    *(void **)wave_out = (void *)0xffffffff;
    return 2;
}

/* 0x4108c0 */
int32_t ObjUntyped::Wave_FindFree(void)
{
    void * self_ = (void *)this;
    uint32_t count;
    uint32_t index;
    uint32_t record;

    count = g_waveCount;
    if (count >= g_waveCapacity) {
        *(uint32_t *)self_ = UINT32_MAX;
        return -1;
    }

    record = g_waves;
    index = 0;
    while (index < g_waveCapacity && AM_AT(uint32_t, record + 4) != UINT32_MAX) {
        record += 0x30;
        ++index;
    }

    if (index >= g_waveCapacity) {
        *(uint32_t *)self_ = UINT32_MAX;
        return -1;
    }

    *(uint32_t *)self_ = index;
    return (int32_t)record;
}

/* 0x410910 */
uint32_t AM_FASTCALL Archive_FindOrAdd(uint32_t file, void *path)
{
    uint32_t * ebx;
    ebx = (uint32_t *)g_archives;
    uint32_t ebp;
    ebp = ebx[1];
    uint32_t edx;
    edx = g_archiveCapacity;
    uint32_t eax;
    eax = 0;
    uint32_t archive_id;
    archive_id = 0xffffffff;

    if (ebp != file) {
        while (1) {
            if (eax >= edx) goto	LAB_0041099b;
            uint32_t esi;
            esi = ebx[4];
            ebx += 3;
            eax++;
            if (esi == file) break;
        }
    }

    if (eax < edx) {
        uint32_t * edi;
        edi = ebx;
        uint32_t esi;
        esi = ebx[2];
        if (esi != 0) {
            uint8_t * in_edx;
            in_edx = (uint8_t *)path;
            uint8_t * esi_ptr;
            esi_ptr = (uint8_t *)esi;
            while (1) {
                uint8_t dl;
                dl = *in_edx;
                uint8_t bl;
                bl = *esi_ptr;
                if (dl != bl) {
                    eax = -((dl < bl) - (bl < dl)) - 1;
                    break;
                }
                if (dl == 0) {
                    eax = 0;
                    break;
                }
                in_edx++;
                esi_ptr++;
                dl = *in_edx;
                bl = *esi_ptr;
                if (dl != bl) {
                    eax = -((dl < bl) - (bl < dl)) - 1;
                    break;
                }
                in_edx++;
                esi_ptr++;
            }
            if (eax == 0) {
                archive_id = *edi;
                goto	RETURN;
            }
        }
    }

LAB_0041099b:
    eax = 0;
    ebx = (uint32_t *)g_archives;
    ebp = ebx[1];
    while (ebp != 0) {
        if (eax >= edx) {
            archive_id = 0xffffffff;
            goto	RETURN;
        }
        ebx += 3;
        eax++;
        ebp = ebx[1];
    }

    if (eax < edx) {
        ebx[1] = file;
        uint32_t ecx;
        ecx = 0xffffffff;
        uint8_t * edi;
        edi = (uint8_t *)path;
        while (1) {
            if (ecx == 0) break;
            ecx--;
            if (*edi == 0) break;
            edi++;
        }
        uint32_t len;
        len = ~ecx;
        len--;
        void *mem;
        mem = (void *)(lib_malloc(len + 1));
        ebx[2] = (uint32_t)mem;
        if (mem != 0) {
            uint8_t * src;
            src = (uint8_t *)path;
            uint8_t * dst;
            dst = (uint8_t *)mem;
            uint32_t count;
            count = len;
            uint32_t dwords;
            dwords = count >> 2;
            uint32_t bytes;
            bytes = count & 3;
            uint32_t * src_d;
            src_d = (uint32_t *)src;
            uint32_t * dst_d;
            dst_d = (uint32_t *)dst;
            while (dwords--) {
                *dst_d++ = *src_d++;
            }
            src = (uint8_t *)src_d;
            dst = (uint8_t *)dst_d;
            while (bytes--) {
                *dst++ = *src++;
            }
            dst[0] = 0;
        }
        uint32_t idx;
        idx = g_archiveNextId & 0xffff;
        ebx[0] = idx;
        g_archiveNextId = (idx + 1) | (g_archives & 0xffff0000);
        archive_id = idx;
    }

RETURN:
    return archive_id;
}

/* 0x410a30 */
int32_t ObjUntyped::Archive_GetFile(void)
{
    int32_t archive_id = (int32_t)this;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    if (g_directSoundReady == 0) {
        return 0;
    }

    edx = g_archives;
    esi = 0;
    edi = AM_AT(uint32_t, edx);
    if (edi == (uint32_t)archive_id) {
        if (esi < g_archiveCapacity) {
            return (int32_t)AM_AT(uint32_t, edx + 4);
        }
        return 0;
    }

    while (esi < g_archiveCapacity) {
        edi = AM_AT(uint32_t, edx + 12);
        edx += 12;
        ++esi;
        if (edi == (uint32_t)archive_id) {
            if (esi < g_archiveCapacity) {
                return (int32_t)AM_AT(uint32_t, edx + 4);
            }
            return 0;
        }
    }

    return 0;
}

/* 0x410a70 */
int32_t ObjUntyped::Archive_GetPath(void)
{
    int32_t archive_id = (int32_t)this;
    int32_t edx;
    edx = g_directSoundReady;
    int32_t eax;
    eax = 0;
    if (edx == 0) {
        return eax;
    }
    int32_t * ptr;
    ptr = (int32_t *)g_archives;
    int32_t esi;
    esi = 0;
    int32_t ebx;
    int32_t edi;

    edi = *ptr;
    if (edi == archive_id) {
        if (esi < g_archiveCapacity) {
            eax = ptr[2];
        }
        return eax;
    }
    while (esi < g_archiveCapacity) {
        ebx = ptr[3];
        ptr = ptr + 3;
        esi = esi + 1;
        if (ebx == archive_id) {
            goto	found;
        }
    }
found:
    if (esi < g_archiveCapacity) {
        eax = ptr[2];
    }
    return eax;
}

/* 0x410ab0 */
uint32_t ObjUntyped::Archive_Close(void)
{
    int32_t archive_id = (int32_t)this;
    struct AudioArchive *rec;
    uint32_t i;

    if (g_directSoundReady == 0 || g_archives == (uint32_t)-1)
        return 0;
    rec = (struct AudioArchive *)(uintptr_t)g_archives;
    i = 0;
    while (rec->id != (uint32_t)archive_id) {
        if (i >= g_archiveCapacity)
            return 0;
        rec++;
        i++;
    }
    if (i >= g_archiveCapacity)
        return 0;
    if (rec->file != 0) {
        lib_fclose((int32_t)rec->file);
        rec->file = 0;
    }
    if (rec->path != 0) {
        lib_free((void *)(uintptr_t)rec->path);
        rec->path = 0;
    }
    return 0;
}

/* 0x410b20 */
uint32_t ObjUntyped::Music_Init(void)
{
    uint32_t channel_capacity = (uint32_t)this;

    uint32_t size = channel_capacity * sizeof(struct MusicChannel);
    g_musicChannelCapacity = channel_capacity;
    g_musicChannelPeak = 0;
    g_musicChannelCount = 0;
    g_unusedMusicWord1 = 0;
    g_musicNextSerial = 0x1f4;
    g_unusedMusicWord2 = 0;
    g_unusedMusicWord3 = 0;
    g_musicReady = 1;

    struct MusicChannel *rec = (struct MusicChannel *)(uintptr_t)lib_malloc(size);
    g_musicChannels = (uint32_t)(uintptr_t)rec;
    if (rec == NULL) {
        return 1;
    }

    for (uint32_t i = 0; i < g_musicChannelCapacity; i++) {
        rec->busy = 0;
        rec->sound_id = -1;
        rec->serial = -1;
        rec->handle = -1;
        rec->flags = 0;
        rec->format = NULL;
        rec->data_offset = 0;
        rec->read_offset = 0;
        rec->data_size = 0;
        rec->timer_id = 0;
        rec->buffer_bytes = 0;
        rec->segment_bytes = 0;
        rec->write_offset = 0;
        rec->last_play_cursor = 0;
        rec->bytes_played = 0;
        rec->tail_bytes = 0;
        rec->chain_next = -1;
        rec++;
    }

    g_musicIndex = 0;
    g_musicArchiveFile = 0;
    return 0;
}

/* 0x410be0 */
uint32_t Music_Shutdown(void)
{
    struct MusicChannel *rec;
    uint32_t i;
    uint32_t result = 0;

    g_unusedMusicWord2 = 0;
    g_unusedMusicWord3 = 0;

    if (g_musicChannels != 0xffffffffu) {
        rec = (struct MusicChannel *)(uintptr_t)g_musicChannels;
        for (i = 0; i < g_musicChannelCapacity; i++) {
            if (rec->serial != -1) {
                ((struct ObjUntyped *)(rec->handle))->Music_Free();
                ((struct ObjUntyped *)(rec->handle))->Audio_RemoveActiveSound();
            }
            rec++;
        }

        if (g_musicChannels != 0) {
            lib_free((void *)(uintptr_t)g_musicChannels);
            g_musicChannels = 0xffffffffu;
        }
    }

    if (g_musicIndex != 0) {
        lib_free((void *)(uintptr_t)g_musicIndex);
        g_musicIndex = 0;
    }

    if (g_musicArchiveFile != 0) {
        result = lib_fclose((int32_t)g_musicArchiveFile);
        g_musicArchiveFile = 0;
    }

    g_musicReady = 0;
    return result;
}

/* 0x410c90 */
uint32_t ObjUntyped::Music_OpenArchive(void)
{
    const char * filename = (const char *)this;

    uint32_t result = 0xffffffff;

    if (g_musicArchiveFile != 0) {
        return result;
    }

    g_musicArchiveFile = lib_fopen((uint32_t)filename, (uint32_t)s_rb);
    if (g_musicArchiveFile == 0) {
        return result;
    }

    if (g_musicIndex != 0) {
        lib_free((void *)g_musicIndex);
        g_musicIndex = 0;
    }

    g_musicIndex = lib_malloc(0x810);
    if (g_musicIndex == 0) {
        return result;
    }

    if (lib_fread(g_musicIndex, 0x810, 1, g_musicArchiveFile) != 1) {
        if (g_musicArchiveFile != 0) {
            lib_fclose((int32_t)g_musicArchiveFile);
        }
        g_musicArchiveFile = 0;
    }

    result = Archive_FindOrAdd(g_musicArchiveFile, (void *)filename);
    return result;
}

/* 0x410d40 */
uint32_t Music_GetIndexCount(void)
{
    struct Sprite *obj = (struct Sprite *)(uintptr_t)g_musicIndex;
    if (obj != NULL) {
        return (unsigned int)(obj->current_image);
    }
    return 0;
}

typedef DSBUFFERDESC DSBUFFERDESC1;
typedef char Music_CreateChannel_descriptor_size[sizeof(DSBUFFERDESC1) == 0x14 ? 1 : -1];

/* 0x410d50 */
int32_t AM_FASTCALL Music_CreateChannel(uint32_t archive_id, int32_t sound_id, uint32_t index_delta, uint32_t flags)
{
    struct MusicChannel * rec;
    rec = NULL;
    int32_t id;
    id = -1;
    struct IDirectSound *ds;
    uint32_t found;
    struct AudioWave *wave;
    uint32_t wave_index;
    DSBUFFERDESC1 desc;
    void *ptr1;
    void *ptr2;
    DWORD bytes1;
    DWORD bytes2;
    uint32_t length;

    if (g_musicReady == 0 || sound_id == -1)
        return -1;
    if (g_musicChannelCount == g_musicChannelCapacity)
        goto	done;
    ds = (struct IDirectSound *)(uintptr_t)Audio_GetDirectSound();
    if (ds == NULL)
        goto	done;
    found = Music_GetIndexOffset(sound_id, index_delta);
    if (found == UINT32_MAX)
        goto	done;
    id = (int32_t)Wave_Load((uint32_t)sound_id, flags, archive_id, &found);
    if (id == -1)
        goto	done;
    rec = (struct MusicChannel *)(uintptr_t)(uint32_t)Music_FindFree();
    if (rec == (struct MusicChannel *)(uintptr_t)UINT32_MAX)
        goto	fail;
    if (Wave_FindBySlot(id, &wave, &wave_index) == 2 || wave == (struct AudioWave *)(uintptr_t)UINT32_MAX)
        goto	fail;

    rec->sound_id = sound_id;
    rec->serial = g_musicNextSerial;
    g_musicNextSerial = g_musicNextSerial + 1;
    rec->handle = id;
    rec->flags = (uint16_t)flags;
    rec->data_offset = wave->data_offset;
    rec->read_offset = wave->data_offset;
    rec->data_size = wave->data_size;
    rec->format = &wave->format;
    length = (uint32_t)(wave->format.nAvgBytesPerSec * 120u) / 100u / 6u;
    rec->segment_bytes = length;
    rec->buffer_bytes = length * 6u;

    desc.dwSize = sizeof(desc);
    desc.dwFlags = 0x100e0;
    desc.dwBufferBytes = rec->buffer_bytes;
    desc.dwReserved = 0;
    desc.lpwfxFormat = rec->format;
    if (IDirectSound_CreateSoundBuffer(ds, (LPCDSBUFFERDESC)&desc, &rec->buffer, NULL) != 0)
        goto	fail;

    rec->flags &= 0xffbf;
    rec->tail_bytes = 0;
    rec->write_offset = 0;
    rec->last_play_cursor = 0;
    rec->bytes_played = 0;
    if (IDirectSoundBuffer_Lock(rec->buffer, 0, rec->buffer_bytes, &ptr1, &bytes1,
                                &ptr2, &bytes2, 0) != 0)
        goto	fail;
    if (bytes1 != 0 && Music_ReadFromStart(rec, ptr1, bytes1) != 0) {
        IDirectSoundBuffer_Unlock(rec->buffer, ptr1, bytes1, ptr2, 0);
        goto	fail;
    }
    if (IDirectSoundBuffer_Unlock(rec->buffer, ptr1, bytes1, ptr2, 0) != 0)
        goto	fail;
    rec->flags &= 0x7fff;
    g_musicChannelCount = g_musicChannelCount + 1;
    if (g_musicChannelPeak < g_musicChannelCount)
        g_musicChannelPeak = g_musicChannelCount;
    goto	done;

fail:
    if (rec == NULL)
        return id;
    if (rec != (struct MusicChannel *)(uintptr_t)UINT32_MAX) {
        rec->serial = -1;
        rec->handle = -1;
        rec->flags = 0;
        rec->format = NULL;
        if (rec->buffer != NULL && IDirectSoundBuffer_Release(rec->buffer) != 0)
            goto	done;
    }
    if (id != -1)
        ((struct ObjUntyped *)((uint32_t)id))->Wave_Release();
    rec = NULL;
done:
    if (rec != NULL)
        id = rec->handle;
    return id;
}

/* 0x410fd0 */
uint32_t Music_ReturnOne1(void)
{
    return 1;
}

/* 0x410fe0 */
uint32_t Music_ReturnOne2(void)
{
    return 1;
}

/* 0x410ff0 */
int32_t ObjUntyped::Music_PrimeBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    int32_t rec_addr;
    struct MusicChannel *rec;
    struct AudioWave *entry_addr;
    uint32_t entry_idx;
    IDirectSoundBuffer *buf;
    void *audio_ptr1;
    DWORD audio_bytes1;
    void *audio_ptr2;
    DWORD audio_bytes2;
    HRESULT hr;

    if (g_musicReady == 0 || sound_id == -1)
        return 0;

    rec_addr = ((struct ObjUntyped *)(sound_id))->Music_FindBySoundId();
    if (rec_addr == -1)
        return 1;
    rec = (struct MusicChannel *)(uintptr_t)rec_addr;

    if ((rec->flags & 0x2000u) == 0x2000u)
        return 0;

    if (Wave_FindBySlot(rec->handle, &entry_addr, &entry_idx) == 2u)
        return 1;
    if (entry_addr == (struct AudioWave *)(uintptr_t)-1)
        return 1;

    buf = rec->buffer;
    rec->flags &= 0xffbfu;
    rec->tail_bytes = 0;
    rec->write_offset = 0;
    rec->last_play_cursor = 0;
    rec->bytes_played = 0;

    hr = IDirectSoundBuffer_Lock(buf, 0, rec->buffer_bytes,
                                 &audio_ptr1, &audio_bytes1,
                                 &audio_ptr2, &audio_bytes2, 0);
    if (hr != DS_OK)
        return (int32_t)hr;

    rec->read_offset = rec->data_offset;

    if (audio_bytes1 != 0) {
        if (Music_ReadFromStart(rec, audio_ptr1, audio_bytes1) != 0) {
            return (int32_t)IDirectSoundBuffer_Unlock(rec->buffer,
                                                      audio_ptr1, audio_bytes1,
                                                      audio_ptr2, 0);
        }
    }

    hr = IDirectSoundBuffer_Unlock(rec->buffer,
                                   audio_ptr1, audio_bytes1,
                                   audio_ptr2, 0);
    if (hr != DS_OK)
        return (int32_t)hr;

    rec->flags = (uint16_t)((rec->flags & 0x5fffu) | 0x2000u);
    return 0;
}

/* 0x411120 */
int32_t ObjUntyped::Music_Prime(void)
{
    int32_t handle = (int32_t)this;
    int32_t rec_addr;
    struct MusicChannel *rec;
    struct AudioWave *entry_ptr;
    uint32_t entry_idx;
    IDirectSoundBuffer *buf;
    void *audio_ptr1;
    DWORD audio_bytes1;
    void *audio_ptr2;
    DWORD audio_bytes2;
    HRESULT hr;

    if (g_musicReady == 0 || handle == -1) {
        return 0;
    }

    rec_addr = ((struct ObjUntyped *)(handle))->Music_Find();
    if (rec_addr == -1) {
        return 1;
    }

    rec = (struct MusicChannel *)(uintptr_t)rec_addr;
    if ((rec->flags & 0x2000u) == 0x2000u) {
        return 0;
    }

    if (Wave_FindBySlot(handle, &entry_ptr, &entry_idx) == 2u) {
        return 1;
    }
    if (entry_ptr == (struct AudioWave *)(intptr_t)-1) {
        return 1;
    }

    buf = rec->buffer;
    rec->flags &= 0xffbfu;
    rec->tail_bytes = 0;
    rec->write_offset = 0;
    rec->last_play_cursor = 0;
    rec->bytes_played = 0;

    hr = IDirectSoundBuffer_Lock(buf, 0, rec->buffer_bytes,
                                 &audio_ptr1, &audio_bytes1,
                                 &audio_ptr2, &audio_bytes2, 0);
    if (hr != DS_OK) {
        return (int32_t)hr;
    }

    rec->read_offset = rec->data_offset;

    if (audio_bytes1 != 0) {
        if (Music_ReadFromStart(rec, audio_ptr1, (uint32_t)audio_bytes1) != 0) {
            return (int32_t)IDirectSoundBuffer_Unlock(rec->buffer,
                                                      audio_ptr1, audio_bytes1,
                                                      audio_ptr2, 0);
        }
    }

    hr = IDirectSoundBuffer_Unlock(rec->buffer,
                                   audio_ptr1, audio_bytes1,
                                   audio_ptr2, 0);
    if (hr != DS_OK) {
        return (int32_t)hr;
    }

    rec->flags = (uint16_t)((rec->flags & 0x5fffu) | 0x2000u);
    return 0;
}

/* 0x411250 */
uint32_t ObjUntyped::Music_Start(void)
{
    int32_t handle = (int32_t)this;
    int32_t rec_addr;
    struct MusicChannel *rec;
    struct AudioWave *entry;
    uint32_t idx;
    IDirectSoundBuffer *buf;
    uint32_t level;
    MMRESULT timer_id;

    if (g_musicReady == 0 || handle == -1)
        return 0;

    rec_addr = ((struct ObjUntyped *)(handle))->Music_Find();
    if (rec_addr == -1)
        return 1;
    rec = (struct MusicChannel *)(uintptr_t)rec_addr;

    if (Wave_FindBySlot(handle, &entry, &idx) == 2 || entry == (struct AudioWave *)(intptr_t)-1)
        return 1;

    if (entry->file == 0) {
        rec->flags = 0;
        return 1;
    }

    if ((rec->flags & 0x100) == 0x100) {
        if (((struct ObjUntyped *)(handle))->Music_Stop() != 0) {
            rec->flags = 0;
            return 1;
        }
        if (((struct ObjUntyped *)(handle))->Music_Prime() != 0) {
            rec->flags = 0;
            return 1;
        }
    }

    buf = rec->buffer;
    if (buf == NULL || entry->file == 0) {
        rec->flags &= 0xeeff;
        return 1;
    }

    IDirectSoundBuffer_SetCurrentPosition(buf, 0);
    level = (g_musicStartAudible != 0) ? ((struct ObjUntyped *)(AUDIO_CATEGORY_MUSIC))->Audio_GetCategoryVolume() : 0;
    Audio_SetChannelVolumePercent(rec->handle, level, 0);
    IDirectSoundBuffer_Play(buf, 0, 0, DSBPLAY_LOOPING);
    timer_id = imp_timeSetEvent(0x32, 10, (LPTIMECALLBACK)(void *)Music_TimerCallback, 0, TIME_PERIODIC);
    if (timer_id == 0)
        return 1;
    rec->timer_id = timer_id;
    rec->flags = (uint16_t)((rec->flags & 0xdfff) | 0x1100);
    return 0;
}

/* 0x4113c0 */
uint32_t AM_FASTCALL Music_SetFlagByKey0x04(int32_t sound_id, int32_t flag)
{

    uint32_t obj_ptr = g_musicReady;
    uint32_t ret_val = 1;
    uint32_t edi = flag;

    if (obj_ptr == 0) {
        return 0;
    }

    if (sound_id == -1) {
        return 0;
    }

    struct Sprite *result = (struct Sprite *)(int32_t)((struct ObjUntyped *)(sound_id))->Music_FindBySoundId();
    if ((int32_t)result == -1) {
        return ret_val;
    }

    if (edi == 0x200) {
        int16_t val = result->x;
        val = (int16_t)((val & 0xfbff) | 0x0200);
        result->x = val;
        ret_val = 0;
        return ret_val;
    }

    if (edi != 0x400) {
        return ret_val;
    }

    {
        int16_t val = result->x;
        val = (int16_t)((val & 0xfdff) | 0x0400);
        result->x = val;
    }

    ret_val = 0;
    return ret_val;
}

/* 0x411430 */
uint32_t AM_FASTCALL Music_SetFlagByKey0x0c(int32_t handle, int32_t flag)
{

    uint32_t esi;
    esi = 1;
    struct Sprite * obj;
    obj = (struct Sprite *)(uintptr_t)g_musicReady;

    if (obj == NULL || handle == -1) {
        goto	succeed;
    }

    obj = (struct Sprite *)(uintptr_t)((struct ObjUntyped *)(handle))->Music_Find();
    if ((int32_t)obj == -1) {
        goto	return_status;
    }

    if (flag == WM_MOUSEMOVE) {
        obj->x |= 0x0200;
        esi = 0;
        goto	return_zero;
    }

    if (flag != WM_USER) {
        goto	return_status;
    }

    obj->x |= 0x0400;

succeed:
    esi = 0;

return_status:
    return (uint32_t)esi;

return_zero:
    return 0;
}

/* 0x4114a0 */
uint32_t ObjUntyped::Music_StopBySoundId(void)
{
    int32_t key = (int32_t)this;
    uint32_t result = 1;

    if (g_musicReady == 0 || key == -1)
        return 0;

    int32_t record_addr = ((struct ObjUntyped *)(key))->Music_FindBySoundId();
    if (record_addr == -1)
        return 0;

    struct MusicChannel *record =
        (struct MusicChannel *)(uintptr_t)(uint32_t)record_addr;
    uint32_t timer_id = (uint32_t)record->timer_id;
    if (timer_id != 0)
        imp_timeKillEvent(timer_id);

    record->timer_id = 0;
    uint16_t flags = record->flags;
    if ((flags & 0x1000) == 0x1000) {
        flags = (uint16_t)(flags & 0xefff);
        record->flags = flags;
    }

    flags = record->flags;
    if ((flags & 0x100) != 0x100)
        return 0;

    flags = (uint16_t)(flags & 0xfeff);
    record->flags = flags;
    if (((struct ObjUntyped *)(record->buffer))->DSBuffer_StopIfNonNull() != 0)
        return result;

    return 0;
}

/* 0x411530 */
uint32_t ObjUntyped::Music_Stop(void)
{
    int32_t handle = (int32_t)this;

    uint32_t eax = g_musicReady;

    if (eax == 0) {
        return 0;
    }

    if (handle == -1) {
        return 0;
    }

    int32_t esi = ((struct ObjUntyped *)(handle))->Music_Find();

    if (esi == -1) {
        return 0;
    }

    struct NetConnection *obj = (struct NetConnection *)esi;

    uint32_t timer_id = obj->reset_handler;

    if (timer_id != 0) {
        imp_timeKillEvent(timer_id);
    }

    uint16_t ax = (uint16_t)obj->linked_record;

    obj->reset_handler = 0;

    if ((ax & 0x1000) == 0x1000) {
        ax = ax & 0xefff;
        obj->linked_record = ax;
    }

    ax = (uint16_t)obj->linked_record;

    if ((ax & 0x100) != 0x100) {
        return 0;
    }

    ax = ax & 0xfeff;
    obj->linked_record = ax;

    uint32_t ret = ((struct ObjUntyped *)((struct IDirectSoundBuffer *)obj->send_ring_index))->DSBuffer_StopIfNonNull();

    if (ret != 0) {
        return 1;
    }

    return 0;
}

/* 0x4115c0 */
uint32_t ObjUntyped::Music_StopAndClearLoopBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    uint32_t eax;
    eax = g_musicReady;
    uint32_t esi;
    esi = 0;
    uint32_t edi;
    edi = 0;

    if (eax == 0) {
        goto	end;
    }

    if (sound_id == 0xffffffff) {
        goto	end;
    }

    esi = ((struct ObjUntyped *)(sound_id))->Music_FindBySoundId();

    if (esi == 0xffffffff) {
        goto	return_one;
    }

    struct NetConnection * obj;
    obj = (struct NetConnection *)esi;
    uint32_t timer_id;
    timer_id = obj->reset_handler;
    if (timer_id != 0) {
        imp_timeKillEvent(timer_id);
    }

    obj->reset_handler = 0;

    uint16_t flags;
    flags = obj->linked_record;

    if ((flags & 0x1000) == 0x1000) {
        flags = flags & 0xefff;
        obj->linked_record = flags;
    }

    if ((flags & 0x100) == 0x100) {
        flags = flags & 0xfeff;
        obj->linked_record = flags;

        uint32_t ret;
        ret = ((struct ObjUntyped *)(obj))->DSBuffer_StopIfNonNull();
        if (ret != 0) {
            goto	return_one;
        }
    }

    uint16_t result_val;
    result_val = 1;
    if ((flags & 0x800) == 0x800) {
        result_val = 0x801;
    }

    obj->linked_record = (~result_val) & flags;

end:
    return edi;

return_one:
    return 1;
}

/* 0x411680 */
int32_t ObjUntyped::Music_FreeBySoundId(void)
{
    int32_t sound_id = (int32_t)this;

    int32_t rec_addr;
    struct MusicChannel *rec;
    struct IDirectSoundBuffer *buffer;
    int32_t result;

    if (g_musicReady == 0 || sound_id == -1)
        return 0;

    rec_addr = ((struct ObjUntyped *)(sound_id))->Music_FindBySoundId();
    if (rec_addr == -1)
        return 0;

    rec = (struct MusicChannel *)(uintptr_t)(uint32_t)rec_addr;
    buffer = rec->buffer;
    rec->busy = 1;

    result = 0;
    if (buffer != NULL) {
        result = buffer->lpVtbl->Release(buffer);
        if (result != 0)
            goto	finish;
        rec->buffer = NULL;
    }

    ((struct ObjUntyped *)((uint32_t)rec->handle))->Wave_Release();
    rec->sound_id = -1;
    rec->handle = -1;
    rec->flags = 0;
    rec->format = 0;
    rec->data_offset = 0;
    rec->read_offset = 0;
    rec->data_size = 0;
    rec->timer_id = 0;
    rec->buffer_bytes = 0;
    rec->segment_bytes = 0;
    rec->write_offset = 0;
    rec->last_play_cursor = 0;
    rec->bytes_played = 0;
    rec->tail_bytes = 0;
    rec->chain_next = -1;

    g_musicChannelCount -= 1;
    result = 0;

finish:
    rec->busy = 0;
    return result;
}

/* 0x411720 */
int32_t ObjUntyped::Music_Free(void)
{
    int32_t id = (int32_t)this;

    if (g_musicReady == 0 || id == -1) {
        return 0;
    }

    int32_t entry;
    entry = ((struct ObjUntyped *)(id))->Music_Find();
    if (entry == -1) {
        return 0;
    }

    struct MusicChannel * rec;
    rec = (struct MusicChannel *)(uintptr_t)entry;
    UINT timer_id;
    timer_id = (UINT)rec->timer_id;
    rec->busy = 1;
    if (timer_id != 0) {
        imp_timeKillEvent(timer_id);
    }

    uint16_t flags;
    flags = rec->flags;
    rec->timer_id = 0;
    if (flags & 0x1000) {
        rec->flags = flags & 0xefff;
    }

    int32_t result;
    result = 1;
    struct IDirectSoundBuffer *buffer;
    flags = rec->flags;
    if (flags & 0x0100) {
        buffer = rec->buffer;
        rec->flags = flags & 0xfeff;
        if (((struct ObjUntyped *)(buffer))->DSBuffer_StopIfNonNull() != 0) {
            goto	done;
        }
    }

    buffer = rec->buffer;
    if (buffer != NULL) {
        result = (int32_t)IDirectSoundBuffer_Release(buffer);
        if (result != 0) {
            goto	done;
        }
        rec->buffer = NULL;
    }

    ((struct ObjUntyped *)(rec->handle))->Wave_Release();
    rec->sound_id = -1;
    rec->handle = -1;
    rec->serial = -1;
    rec->flags = 0;
    rec->format = NULL;
    rec->data_offset = 0;
    rec->read_offset = 0;
    rec->data_size = 0;
    rec->timer_id = 0;
    rec->buffer_bytes = 0;
    rec->segment_bytes = 0;
    rec->write_offset = 0;
    rec->last_play_cursor = 0;
    rec->bytes_played = 0;
    rec->tail_bytes = 0;
    rec->chain_next = -1;
    --g_musicChannelCount;
    result = 0;

done:
    rec->busy = 0;
    return result;
}

/* 0x411820 */
uint32_t ObjUntyped::Music_CloseArchive(void)
{
    uint32_t archive_id = (uint32_t)this;
    if (g_musicReady != 0) {
        ((struct ObjUntyped *)(archive_id))->Archive_Close();
        g_musicArchiveFile = 0;
    }
    return 0;
}

/* 0x411840 */
int32_t ObjUntyped::Music_GetFrequencyBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    int32_t frequency;

    if (g_musicReady == 0) {
        return 0;
    }

    if (sound_id == -1) {
        return 0;
    }

    int32_t rec = ((struct ObjUntyped *)(sound_id))->Music_FindBySoundId();
    if (rec == -1) {
        return 0;
    }

    struct MusicChannel *rec_ptr = (struct MusicChannel *)(uintptr_t)rec;
    struct IDirectSoundBuffer *buf = rec_ptr->buffer;
    long ret = DSBuffer_GetFrequency(buf, (unsigned long *)(&frequency));

    if (ret == 0) {
        return frequency;
    }
    return 0;
}

/* 0x411880 */
uint32_t AM_FASTCALL Music_SetFrequencyBySoundId(int32_t sound_id, uint32_t frequency)
{
    int32_t found;
    struct MusicChannel *rec;

    if (g_musicReady == 0 || sound_id == -1)
        return 0;
    found = ((struct ObjUntyped *)(sound_id))->Music_FindBySoundId();
    if (found == -1)
        return 1;
    rec = (struct MusicChannel *)(uintptr_t)found;
    if (DSBuffer_SetFrequency(rec->buffer, frequency) == 0)
        return 0;
    return 1;
}

/* 0x4118c0 */
int32_t ObjUntyped::Music_GetVolumeBySoundId(void)
{
    int32_t id = (int32_t)this;
    int32_t found;
    struct MusicChannel *rec;
    long volume;

    if (g_musicReady == 0)
        return 0;
    if (id == -1)
        return 0;
    found = ((struct ObjUntyped *)(id))->Music_FindBySoundId();
    if (found == -1)
        return 0;
    rec = (struct MusicChannel *)(uintptr_t)found;
    if (DSBuffer_GetVolume(rec->buffer, &volume) != 0)
        return 0;
    return volume;
}

/* 0x411900 */
uint32_t AM_FASTCALL Music_SetVolume(int32_t handle, uint32_t volume)
{
    uint32_t esi = 1;

    if (g_musicReady == 0 || handle == -1) {
        return 0;
    }

    int32_t record_addr = ((struct ObjUntyped *)(handle))->Music_Find();
    if (record_addr == -1) {
        return esi;
    }

    struct NetConnection *record = (struct NetConnection *)(uintptr_t)record_addr;
    if (DSBuffer_SetVolume((struct IDirectSoundBuffer *)record->send_ring_index,
                  (long)volume) == 0) {
        return 0;
    }

    return esi;
}

/* 0x411940 */
int32_t ObjUntyped::Music_GetPanBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    int32_t found;
    struct MusicChannel *rec;
    long pan;

    if (g_musicReady == 0)
        return 0;
    if (sound_id == -1)
        return 0;
    found = ((struct ObjUntyped *)(sound_id))->Music_FindBySoundId();
    if (found == -1)
        return 0;
    rec = (struct MusicChannel *)(uintptr_t)found;
    if (DSBuffer_GetPan(rec->buffer, &pan) != 0)
        return 0;
    return pan;
}

/* 0x411980 */
uint32_t AM_FASTCALL Music_SetPanBySoundId(int32_t sound_id, uint32_t pan)
{
    uint32_t eax = g_musicReady;
    uint32_t esi = 1;
    uint32_t edi = pan;

    if (eax == 0) {
        return 0;
    }

    if (sound_id == -1) {
        return 0;
    }

    eax = ((struct ObjUntyped *)(sound_id))->Music_FindBySoundId();
    if (eax == -1) {
        return 1;
    }

    struct NetConnection *obj = (struct NetConnection *)eax;
    eax = DSBuffer_SetPan((struct IDirectSoundBuffer *)(obj->send_ring_index), edi);
    if (eax != 0) {
        return 1;
    }

    return 0;
}

/* 0x4119c0 */
uint32_t AM_STDCALL Music_TimerCallback(int32_t timer_id, uint32_t message, uint32_t user_data, uint32_t reserved1, uint32_t reserved2)
{
    uint32_t eax;
    struct NetConnection *obj;
    struct MusicTimerFlags {
        uint16_t word;
        uint8_t high_byte;
        uint8_t unused[2];
    } *timer_flags;
    uint16_t flags;

    eax = g_musicReady;
    if (eax == 0)
        return eax;

    eax = g_musicChannelCount + g_voiceChannelCount;
    if (eax == 0 || timer_id == 0)
        return eax;

    eax = (uint32_t)((struct ObjUntyped *)(timer_id))->Music_FindByTimer();
    if (eax == UINT32_MAX)
        return eax;

    obj = (struct NetConnection *)(uintptr_t)eax;
    timer_flags = (struct MusicTimerFlags *)(void *)&obj->linked_record;
    flags = timer_flags->word;
    eax = (eax & 0xffff0000u) | (uint32_t)flags;
    if ((flags & 0x80u) != 0)
        return eax;

    if (obj->leading_word == 0) {
        if (obj->following_word != -1) {
            flags |= 0x80u;
            timer_flags->word = flags;
            return (eax & 0xffff0000u) | (uint32_t)flags;
        }

        eax = (uint32_t)obj->reset_handler;
        if (eax != 0)
            eax = (uint32_t)imp_timeKillEvent(eax);
        timer_flags->high_byte |= 0x80u;
        obj->reset_handler = 0;
    }

    timer_flags->word &= (uint16_t)~0x80u;
    return eax;
}

/* 0x411a40 */
static void fill_silence(const struct MusicChannel *rec, void *ptr, DWORD bytes)
{
    if (rec->format->wBitsPerSample == 8)
        memset(ptr, 0x80, bytes);
    else if (rec->format->wBitsPerSample == 16)
        memset(ptr, 0, bytes);
}

/* 0x411a40 */
uint32_t ObjUntyped::Music_Refill(void)
{
    int32_t channel = (int32_t)this;
    struct MusicChannel * rec;
    rec = (struct MusicChannel *)(uintptr_t)channel;
    IDirectSoundBuffer *buf;
    DWORD play;
    DWORD write;
    DWORD played;
    DWORD pos;
    void *ptr1;
    DWORD bytes1;
    void *ptr2;
    DWORD bytes2;
    struct MusicChannel *linked;

    buf = rec->buffer;
    if (buf == NULL)
        goto	done;
    IDirectSoundBuffer_GetCurrentPosition(buf, &play, &write);
    if (play < rec->last_play_cursor)
        played = rec->buffer_bytes + play - rec->last_play_cursor;
    else
        played = play - rec->last_play_cursor;
    rec->last_play_cursor = play;
    rec->bytes_played += played;
    pos = rec->write_offset;
    if (pos == play)
        goto	done;

    if ((rec->flags & 0x40) == 0x40) {
        if (rec->tail_bytes == 0) {
            if ((rec->flags & 0x8000) == 0x8000)
                goto	done;
            if (((struct ObjUntyped *)(rec->handle))->Music_Stop() != 0) {
                rec->flags = 0;
                goto	done;
            }
            if ((rec->flags & 0x800) == 0x800 && (rec->flags & 0x4000) != 0x4000) {
                if (((struct ObjUntyped *)(rec->handle))->Music_Prime() != 0)
                    rec->flags = 0;
                else if (((struct ObjUntyped *)(rec->handle))->Music_Start() != 0)
                    rec->flags = 0;
                else
                    rec->flags &= 0xdfff;
                goto	done;
            }
            rec->flags |= 0x8000;
            if (rec->chain_next == -1)
                goto	done;
            linked = (struct MusicChannel *)(uintptr_t)((struct ObjUntyped *)(rec->chain_next))->Music_FindBySoundId();
            if (((struct ObjUntyped *)(linked->handle))->Music_Prime() != 0)
                linked->flags = 0;
            else if (((struct ObjUntyped *)(linked->handle))->Music_Start() != 0)
                linked->flags = 0;
            else
                linked->flags &= 0xdfff;
            goto	done;
        }
        if (played > rec->tail_bytes)
            rec->tail_bytes = 0;
        else
            rec->tail_bytes -= played;
        if (IDirectSoundBuffer_Lock(buf, pos, played, &ptr1, &bytes1, &ptr2, &bytes2, 0) != DS_OK)
            goto	done;
        fill_silence(rec, ptr1, bytes1);
        if (bytes1 != 0 && bytes2 != 0)
            fill_silence(rec, ptr2, bytes2);
        if (IDirectSoundBuffer_Unlock(buf, ptr1, bytes1, ptr2, bytes2) != DS_OK)
            goto	done;
    } else {
        if (IDirectSoundBuffer_Lock(buf, pos, played, &ptr1, &bytes1, &ptr2, &bytes2, 0) != DS_OK)
            goto	done;
        if (bytes1 != 0) {
            if ((rec->flags & 0x8000) != 0x8000)
                Music_ReadNext((struct MusicChannel *)(channel), ptr1, bytes1, play);
            else
                fill_silence(rec, ptr1, bytes1);
        }
        if (bytes2 != 0) {
            if ((rec->flags & 0x8000) != 0x8000)
                Music_ReadNext((struct MusicChannel *)(channel), ptr2, bytes2, play);
            else
                fill_silence(rec, ptr2, bytes2);
        }
        IDirectSoundBuffer_Unlock(buf, ptr1, bytes1, ptr2, bytes2);
    }
    rec->write_offset += played;
    if (rec->write_offset >= rec->buffer_bytes)
        rec->write_offset -= rec->buffer_bytes;

done:
    rec->flags &= 0xff7f;
    if ((rec->flags & 0x8000) == 0x8000)
        Audio_SetChannelVolumePercent(rec->handle, 0, 0);
    return 0;
}

/* 0x411df0 */
uint32_t AM_FASTCALL Music_ReadFromStart(struct MusicChannel *rec, void *dest, uint32_t size)
{

    if (g_musicReady == 0 || rec->handle == -1)
        return 0;

    int32_t limit = rec->data_size;
    uint32_t chunk = (int32_t)size <= limit ? size : (uint32_t)limit;
    struct AudioWave *entry;
    uint32_t index;
    if (Wave_FindBySlot(rec->handle, &entry, &index) == 2
        || entry == (struct AudioWave *)-1)
        return 1;

    uint32_t file = (uint32_t)entry->file;
    uint8_t *out = (unsigned char *)(dest);
    if (lib_fseek(file, rec->data_offset, 0) != 0)
        return 1;

    uint32_t got = lib_fread((uint32_t)(uintptr_t)out, 1, chunk, file);
    if ((int32_t)got < (int32_t)size) {
        if (rec->flags & 0x800) {
            uint32_t left = size;
            do {
                out += got;
                left -= got;
                if (lib_fseek(file, rec->data_offset, 0) != 0)
                    return 1;
                got = lib_fread((uint32_t)(uintptr_t)out, 1, chunk, file);
            } while (got != 0 && got < left);
        } else {
            uint16_t bits = rec->format->wBitsPerSample;
            if (bits == 8)
                memset(out + got, 0x80, size - got);
            else if (bits == 16)
                memset(out + got, 0, size - got);
            rec->flags |= 0x40;
            rec->tail_bytes = chunk;
        }
    }

    rec->read_offset = lib_ftell(file);
    rec->write_offset += chunk;
    if (rec->write_offset >= rec->buffer_bytes)
        rec->write_offset -= rec->buffer_bytes;
    rec->flags |= 0x2000;
    return 0;
}

/* 0x411f90 */
uint32_t AM_FASTCALL Music_ReadNext(struct MusicChannel *rec, void *dest, uint32_t size, uint32_t mark)
{
    struct AudioWave *entry;
    uint32_t index;
    uint32_t file;
    uint32_t got;
    uint32_t left;
    uint8_t *out;
    int32_t chunk;

    if (g_musicReady == 0)
        return 0;
    if (rec->handle == -1)
        return 0;

    chunk = (int32_t)(rec->data_offset - rec->read_offset + rec->data_size);
    if ((int32_t)size <= chunk)
        chunk = (int32_t)size;

    if (Wave_FindBySlot(rec->handle, &entry, &index) == 2
        || entry == (struct AudioWave *)-1)
        return 1;
    file = (uint32_t)entry->file;
    out = (uint8_t *)dest;

    if ((rec->flags & 0x40) != 0x40
        && (int32_t)rec->read_offset >=
               (int32_t)(rec->data_offset + rec->data_size)) {
        if (rec->fmt->wBitsPerSample == 8)
            memset(out, 0x80, size);
        else if (rec->fmt->wBitsPerSample == 16)
            memset(out, 0, size);
        rec->flags |= 0x40;
        if (mark > rec->write_offset)
            rec->tail_bytes = rec->buffer_bytes - mark + rec->write_offset;
        else
            rec->tail_bytes = rec->write_offset - mark;
        return 0;
    }

    if (lib_fseek(file, rec->read_offset, 0) != 0)
        return 1;
    got = lib_fread((uint32_t)out, 1, (uint32_t)chunk, file);
    if ((int32_t)got < (int32_t)size) {
        if ((rec->flags & 0x800) == 0x800) {
            out += got;
            left = size - got;
            if (lib_fseek(file, rec->read_offset, 0) != 0)
                return 1;
            for (;;) {
                got = lib_fread((uint32_t)out, 1, (uint32_t)chunk, file);
                if (got == 0 || got >= left)
                    break;
                out += got;
                left -= got;
                if (lib_fseek(file, rec->read_offset, 0) != 0)
                    return 1;
            }
        } else {
            if (rec->fmt->wBitsPerSample == 8)
                memset(out + got, 0x80, size - got);
            else if (rec->fmt->wBitsPerSample == 16)
                memset(out + got, 0, size - got);
            rec->flags |= 0x40;
            if (mark > rec->write_offset)
                rec->tail_bytes = rec->buffer_bytes - mark + rec->write_offset;
            else
                rec->tail_bytes = rec->write_offset - mark;
        }
    }
    rec->read_offset = lib_ftell(file);
    return 0;
}

/* 0x4121a0 */
int32_t ObjUntyped::Music_FindBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    struct MusicChannel *rec;
    uint32_t index;
    uint32_t count;

    if (g_musicReady == 0)
        return -1;
    if (sound_id == -1)
        return -1;
    if (g_musicChannels == 0xffffffffu)
        return -1;

    rec = (struct MusicChannel *)(uintptr_t)g_musicChannels;
    count = g_musicChannelCapacity;
    index = 0;
    if (count != 0) {
        do {
            if (rec->sound_id == sound_id)
                break;
            index++;
            rec++;
        } while (index < count);
    }

    if (index == count)
        return -1;
    return (int32_t)(uintptr_t)rec;
}

/* 0x4121e0 */
int32_t ObjUntyped::Music_Find(void)
{
    int32_t handle = (int32_t)this;
    int32_t eax;
    int32_t esi;
    uint32_t edx;

    eax = -1;
    edx = g_musicReady;
    if (edx == 0) {
        goto	L_done;
    }
    if (handle == -1) {
        goto	L_done;
    }
    eax = g_musicChannels;
    if (eax == -1) {
        goto	L_done;
    }
    esi = g_musicChannelCapacity;
    edx = 0;
    if (esi == 0) {
        goto	L_check_done;
    }
    do {
        if (((struct ArmyItem *)(eax))->cell == handle) {
            break;
        }
        edx++;
        eax += 0x48;
    } while (edx < esi);
L_check_done:
    if (esi <= edx) {
        eax = -1;
    }
L_done:
    return eax;
}

/* 0x412220 */
int32_t Music_FindFree(void)
{
    uint32_t result = UINT32_MAX;
    uint32_t index;
    uint32_t limit;

    if (g_musicReady != 0) {
        result = g_musicChannels;
        if (result != UINT32_MAX) {
            index = 0;
            limit = g_musicChannelCapacity;
            while (index < limit
                   && ((struct Sprite *)(uintptr_t)result)->draw_or_sound_word != UINT32_MAX) {
                ++index;
                result += 0x48;
            }
            if (index == limit)
                result = UINT32_MAX;
        }
    }
    return (int32_t)result;
}

/* 0x412260 */
int32_t ObjUntyped::Music_FindByTimer(void)
{
    int32_t timer_id = (int32_t)this;
    struct MusicChannel *rec;
    uint32_t index;
    uint32_t count;

    if (g_musicReady == 0)
        return -1;
    if (timer_id == 0)
        return -1;
    if (g_musicChannels == 0xffffffffu)
        return -1;

    rec = (struct MusicChannel *)(uintptr_t)g_musicChannels;
    count = g_musicChannelCapacity;
    index = 0;
    if (count != 0) {
        do {
            if (rec->timer_id == timer_id)
                break;
            index++;
            rec++;
        } while (index < count);
    }
    if (index == count)
        return -1;
    return (int32_t)(uintptr_t)rec;
}

/* 0x4122a0 */
uint32_t AM_FASTCALL Music_GetIndexOffset(int32_t sound_id, int32_t index_delta)
{
    struct AsdIndex *table;
    struct AsdIndexEntry *entry;
    uint32_t index;
    uint32_t count;
    uint32_t target;

    if (g_musicReady == 0 || sound_id == -1)
        return UINT32_MAX;

    table = (struct AsdIndex *)(uintptr_t)g_musicIndex;
    index = 0;
    count = table->count;
    entry = table->entries;
    if (entry->sound_id != (uint32_t)sound_id) {
        while (index < count) {
            ++index;
            ++entry;
            if (entry->sound_id == (uint32_t)sound_id)
                break;
        }
    }
    if (entry->sound_id != (uint32_t)sound_id)
        return UINT32_MAX;

    target = index + (uint32_t)index_delta;
    if (target > count)
        return UINT32_MAX;
    return table->entries[target].offset;
}

/* 0x4122f0 */
uint32_t ObjUntyped::Music_HasTimer(void)
{
    int32_t timer_id = (int32_t)this;
    uint32_t edx;
    edx = g_musicReady;
    uint32_t eax;
    eax = 0;
    uint32_t edi;
    uint32_t esi;

    if (edx == 0) {
        return eax;
    }

    if (timer_id == 0) {
        return eax;
    }

    edi = g_musicChannelCapacity;
    esi = g_musicChannels;
    edx = 0;

    if (edi <= 0) {
        goto	check_thresholds;
    }

    do {
        esi += 0x28;
        if (*(int32_t *)esi == timer_id) {
            break;
        }
        edx++;
        esi += 0x48;
    } while (edx < edi);

check_thresholds:
    if (edx >= edi) {
        return eax;
    }

    eax = 1;
    return eax;
}

/* 0x412340 */
uint32_t AM_FASTCALL Music_SetChainNextBySoundId(int32_t sound_id, uint32_t next_sound_id)
{
    if (g_musicReady != 0 && sound_id != -1) {
        int32_t result = ((struct ObjUntyped *)(sound_id))->Music_FindBySoundId();
        if (result != -1) {
            struct NetConnection *obj = (struct NetConnection *)result;
            obj->unused_044 = next_sound_id;
        }
    }
    return 0;
}

/* 0x412370 */
int32_t ObjUntyped::Music_GetChainNextBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    int32_t esi;
    esi = -1;
    int32_t eax;
    eax = g_musicReady;
    if (eax == 0) {
        goto	end;
    }
    if (sound_id == -1) {
        goto	end;
    }
    eax = ((struct ObjUntyped *)(sound_id))->Music_FindBySoundId();
    if (eax == -1) {
        goto	end;
    }
    eax = ((struct Sarge *)eax)->sighted_before;
    if (eax == -1) {
        goto	end;
    }
    esi = eax;
end:
    return esi;
}

/* 0x4123a0 */
uint32_t Get_g_4b2834_4123a0(void)
{
    return g_musicSetting;
}

/* 0x4123b0 */
uint32_t ObjUntyped::Music_SetSetting(void)
{
    uint32_t value = (uint32_t)this;
    g_musicSetting = value;
    return 0;
}

/* 0x4123c0 */
uint32_t Music_GetVolume(void)
{
    return g_musicVolume;
}

/* 0x4123d0 */
uint32_t ObjUntyped::Music_SetCategoryVolume(void)
{
    uint32_t level = (uint32_t)this;
    struct MusicChannel *rec;
    uint32_t eax;
    int32_t count;
    int32_t index;

    eax = g_musicReady;
    g_musicVolume = level;
    if (eax == 0)
        return eax;

    eax = g_musicChannels;
    if (eax == 0xffffffffu)
        return eax;

    count = (int32_t)g_musicChannelCapacity;
    if (count <= 0)
        return (uint32_t)count;

    rec = (struct MusicChannel *)(uintptr_t)eax;
    index = 0;
    do {
        if (rec->handle != -1)
            Audio_SetChannelVolumePercent(rec->handle, (int32_t)level, 0);
        rec++;
        index++;
        eax = g_musicChannelCapacity;
    } while (index < (int32_t)eax);

    return eax;
}

/* 0x412420 */
uint32_t AM_FASTCALL Music_CreateChannel_Thunk(uint32_t archive_id, uint32_t sound_id, uint32_t index_delta, uint32_t flags)
{
    return Music_CreateChannel(archive_id, sound_id, index_delta, flags);
}

/* 0x412440 */
uint32_t ObjUntyped::Music_FreeAndRemove(void)
{
    uint32_t handle = (uint32_t)this;
    uint32_t esi = handle;
    ((struct ObjUntyped *)(esi))->Music_Free();
    return ((struct ObjUntyped *)(esi))->Audio_RemoveActiveSound();
}

/* 0x412460 */
uint32_t ObjUntyped::Music_Service(void)
{
    int32_t handle = (int32_t)this;
    uint32_t edi;
    edi = (uint32_t)handle;
    uint16_t ax;
    uint32_t esi;

    if (edi == 0xffffffff) {
        goto	done;
    }

    ax = (uint16_t)((struct ObjUntyped *)(edi))->Music_GetFlags();
    esi = (uint32_t)ax;

    if ((esi & 0x80) == 0x80) {
        if ((esi & 0x8000) != 0x8000) {
            int32_t eax;
            eax = ((struct ObjUntyped *)(edi))->Music_Find();
            if (eax != 0) {
                ((struct ObjUntyped *)(eax))->Music_Refill();
            }
        }
    }

    if ((esi & 0x4000) == 0x4000) {
        if ((esi & 0x8000) == 0x8000) {
            ((struct ObjUntyped *)(edi))->Music_FreeAndRemove();
        }
    }

done:
    return 0;
}

/* 0x4124d0 */
uint32_t Music_ServiceAll(void)
{
    uint32_t ebx = g_musicChannels;
    uint32_t eax;
    uint16_t si;
    uint32_t ebp = 0;

    if (ebx == 0xffffffff) {
        return 0;
    }

    eax = g_musicChannelCapacity;
    if (eax == 0) {
        return 0;
    }

    do {
        uint32_t edi = ebx + 0xc;
        if (*(uint32_t *)edi != 0xffffffff) {
            uint32_t ecx = *(uint32_t *)edi;
            si = (uint16_t)((struct ObjUntyped *)(ecx))->Music_GetFlags();
            uint32_t esi = (uint32_t)si;

            if (((si & 0x80) == 0x80) && ((si & 0x8000) != 0x8000)) {
                ((struct ObjUntyped *)(ebx))->Music_Refill();
            }

            if (((si & 0x4000) == 0x4000) && ((si & 0x8000) == 0x8000)) {
                ((struct ObjUntyped *)(ecx))->Music_FreeAndRemove();
            }
        }
        ebx += 0x48;
        ebp++;
    } while (ebp < eax);

    return 0;
}

/* 0x412560 */
uint32_t ObjUntyped::Music_GetFlags(void)
{
    uint32_t handle = (uint32_t)this;
    int32_t result = ((struct ObjUntyped *)(handle))->Music_Find();
    if (result != -1) {
        return ((struct Sprite *)result)->x;
    }
    return 0;
}
