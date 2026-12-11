#include <windows.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <dsound.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/018_audio_2.h"

struct Audio_ChannelRecord {
    int32_t field_0x00;
    int32_t field_0x04;
    int32_t field_0x08;
};

struct Audio_SecondaryRecord {
    int32_t field_0x00;
    int32_t field_0x04;
    uint16_t field_0x08;
    uint16_t field_0x0a;
    uint8_t padding[36];
};

/* 0x40ff70 */
int32_t AM_FASTCALL Audio_Init(uint32_t hwnd, uint32_t channels)
{
    AM_TRACE(0x40ff70);

    g_4e3aec = channels;
    g_audioChannelCount = 0x10;
    g_4e3af8 = 0;
    g_stringTableHead = (uint32_t)-1;
    g_audioWaveCount = 0;
    g_4e3ae0 = 0;

    int32_t result = (int32_t)imp_DirectSoundCreate(
        NULL, (LPDIRECTSOUND *)&g_4e3af4_dsound, NULL);
    if (result != 0) {
        Obj4e3af4_ReleaseAndClear();
        return result;
    }

    result = (int32_t)IDirectSound_SetCooperativeLevel(
        g_4e3af4_dsound, (HWND)(uintptr_t)hwnd, 1);
    if (result != 0)
        return result;

    struct Audio_ChannelRecord *channel_records =
        (struct Audio_ChannelRecord *)(uintptr_t)lib_malloc(g_audioChannelCount * 12);
    g_stringTableHead = (uint32_t)(uintptr_t)channel_records;
    if (channel_records == NULL) {
        g_stringTableHead = (uint32_t)-1;
        return result;
    }

    for (uint32_t i = 0; i < g_audioChannelCount; ++i) {
        channel_records[i].field_0x00 = -1;
        channel_records[i].field_0x04 = 0;
        channel_records[i].field_0x08 = 0;
    }

    struct Audio_SecondaryRecord *secondary_records =
        (struct Audio_SecondaryRecord *)(uintptr_t)lib_malloc(channels * 48);
    g_waveTable = (uint32_t)(uintptr_t)secondary_records;
    if (secondary_records == NULL) {
        g_stringTableHead = (uint32_t)-1;
        return result;
    }

    for (uint32_t i = 0; i < channels; ++i) {
        secondary_records[i].field_0x00 = -1;
        secondary_records[i].field_0x04 = -1;
        secondary_records[i].field_0x08 = 0;
        secondary_records[i].field_0x0a = 0;
    }

    g_audioInitialized = 1;
    return 0;
}

/* 0x410090 */
uint32_t Tables4e3ae4_FreeAndCloseFiles(void)
{
    struct SoundRecord *records;
    struct Rec4e3afc *files;
    uint32_t i;

    AM_TRACE(0x410090);

    if (g_waveTable != 0) {
        records = (struct SoundRecord *)(uintptr_t)g_waveTable;
        for (i = 0; i < g_4e3aec; ++i, ++records) {
            if (records->field_0x000 != -1) {
                if ((records->field_0x008 & 0x10) != 0) {
                    if (records->field_0x010 != 0) {
                        lib_free((void *)(uintptr_t)records->field_0x010);
                        records->field_0x010 = 0;
                    }
                    if (records->field_0x018 != 0) {
                        lib_free((void *)(uintptr_t)records->field_0x018);
                        records->field_0x018 = 0;
                    }
                } else if (records->field_0x00c != 0) {
                    lib_free((void *)(uintptr_t)records->field_0x00c);
                    records->field_0x00c = 0;
                }
            }
        }
        lib_free((void *)(uintptr_t)g_waveTable);
        g_waveTable = 0;
    }

    if (g_stringTableHead != (uint32_t)-1) {
        files = (struct Rec4e3afc *)(uintptr_t)g_stringTableHead;
        for (i = 0; i < g_4e3ae0; ++i, ++files) {
            if (files->file_handle != 0) {
                if (files->buffer != 0) {
                    lib_free((void *)(uintptr_t)files->buffer);
                    files->buffer = 0;
                }
                lib_fclose((int32_t)files->file_handle);
                files->file_handle = 0;
            }
        }
        if (g_stringTableHead != (uint32_t)-1)
            lib_free((void *)(uintptr_t)g_stringTableHead);
        g_stringTableHead = (uint32_t)-1;
    }

    return Obj4e3af4_ReleaseAndClear();
}

/* 0x410190 */
uint32_t AM_FASTCALL Audio_LoadWave(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, void *arg_4)
{
    AM_TRACE(0x410190);
    struct SoundRecord *rec;
    uint32_t index;
    index = 0xffffffff;
    uint32_t * offset;
    offset = (uint32_t *)arg_4;
    struct _iobuf *fp;
    const char *text;
    uint16_t flags;
    flags = (uint16_t)arg_2;

    if (Table4e3ae4_FindEntryByKey0_Status((int32_t)arg_1, &rec) == 1) {
        index = (uint32_t)rec->slot_index;
        rec->refcount++;
        return index;
    }
    rec = (struct SoundRecord *)(intptr_t)((struct ObjUntyped *)(&index))->Table4e3ae4_FindFreeSlot();
    if (rec == (struct SoundRecord *)(intptr_t)-1) {
        return 0xffffffff;
    }
    fp = (struct _iobuf *)(intptr_t)((struct ObjUntyped *)((int32_t)arg_3))->StringTable4e3afc_GetTagById();
    text = (const char *)(intptr_t)((struct ObjUntyped *)((int32_t)arg_3))->StringTable4e3afc_GetStringById();
    rec->field_0x000 = (int32_t)arg_1;
    rec->slot_index = (int32_t)index;
    rec->field_0x008 = flags;

    if ((flags & 0x10) == 0x10) {
        char * name;
        name = (char *)(uintptr_t)(arg_1 & 0xffff);
        uint32_t len;
        HRSRC res;
        void *data;

        rec->field_0x00c = arg_1;
        len = (uint32_t)strlen(name);
        rec->field_0x010 = (int32_t)lib_malloc(len + 1);
        if (rec->field_0x010 == 0) {
            goto	fail;
        }
        lib_crt_strncpy((char *)(intptr_t)rec->field_0x010, name, len);
        res = imp_FindResourceA(NULL, (const char *)(intptr_t)rec->field_0x010, (const char *)10  );
        rec->resource_size = (int32_t)imp_SizeofResource(NULL, res);
        if (rec->resource_size != 0) {
            rec->field_0x018 = lib_malloc((uint32_t)rec->resource_size);
            if (rec->field_0x018 == 0) {
                goto	fail;
            }
        }
        data = imp_GlobalLock((HGLOBAL)res);
        if (data != NULL) {
            memcpy((void *)(uintptr_t)rec->field_0x018, data, (uint32_t)rec->resource_size);
        }
        imp_GlobalUnlock((HGLOBAL)res);
    } else {
        if (CheckFmtChunk(fp, *offset, &rec->wave_format) != 0) {
            goto	fail;
        }
        if (Audio_FindDataChunk((int32_t)(intptr_t)fp, *offset, 0, &rec->field_0x018) != 0) {
            goto	fail;
        }
        rec->field_0x010 = (int32_t)(intptr_t)fp;
        *offset = lib_ftell((uint32_t)(uintptr_t)fp);
        rec->resource_size = (int32_t)*offset;
        if (text == NULL) {
            rec->field_0x00c = 0;
        } else {
            rec->field_0x00c = lib_malloc((uint32_t)strlen(text) + 1);
            if (rec->field_0x00c == 0) {
                goto	fail;
            }
            strcpy((char *)(uintptr_t)rec->field_0x00c, text);
        }
    }
    g_audioWaveCount++;
    rec->refcount++;
    return (uint32_t)rec->slot_index;

fail:
    index = 0xffffffff;
    rec->field_0x000 = -1;
    rec->slot_index = -1;
    rec->field_0x008 = 0;
    rec->refcount = 0;
    return index;
}

/* 0x4103f0 */
uint32_t ObjUntyped::Table4e3ae4_ReleaseRef(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4103f0);
    if (g_waveTable == 0) {
        return 0;
    }

    struct SoundRecord *rec;
    uint32_t index;
    uint32_t status = Table4e3ae4_FindEntryById(arg_1, &rec, &index);
    if (status == 2) {
        return 2;
    }

    if (rec->refcount == 1) {
        if ((rec->field_0x008 & 0x10) != 0) {
            if (rec->field_0x010 != 0) {
                lib_free((void *)(uintptr_t)rec->field_0x010);
                rec->field_0x010 = 0;
            }
            if (rec->field_0x018 != 0) {
                lib_free((void *)(uintptr_t)rec->field_0x018);
                rec->field_0x018 = 0;
            }
        } else {
            if (rec->field_0x00c != 0) {
                lib_free((void *)(uintptr_t)rec->field_0x00c);
                rec->field_0x00c = 0;
            }
        }
    }

    rec->refcount--;
    if (rec->refcount == 0) {
        rec->field_0x000 = -1;
        rec->slot_index = -1;
        rec->field_0x008 = 0;
    }

    return (uint32_t)(uintptr_t)rec;
}

/* 0x4104b0 */
uint32_t Obj4e3af4_ReleaseAndClear(void)
{
    AM_TRACE(0x4104b0);

    if (g_dsound != 0) {
        uint32_t result = ((uint32_t (AM_STDCALL *)(void *))(*(void ***)g_dsound)[2])((void *)g_dsound);
        if (result == 0) {
            g_dsound = 0;
        }
        return result;
    }
    return 0;
}

/* 0x4104d0 */
uint32_t Audio_GetGlobalPtr4e3af4_4104d0(void)
{
    AM_TRACE(0x4104d0);
    return *(uint32_t *)a_4e3af4;
}

/* 0x4104e0 */
long AM_FASTCALL DSBuffer_GetFrequency(struct IDirectSoundBuffer *buf, unsigned long *frequency)
{
    AM_TRACE(0x4104e0);
    return IDirectSoundBuffer_GetFrequency(buf, frequency);
}

/* 0x4104f0 */
long AM_FASTCALL DSBuffer_SetFrequency(struct IDirectSoundBuffer *buf, unsigned long frequency)
{
    AM_TRACE(0x4104f0);
    return IDirectSoundBuffer_SetFrequency(buf, frequency);
}

/* 0x410500 */
long AM_FASTCALL DSBuffer_GetVolume(struct IDirectSoundBuffer *buf, long *volume)
{
    AM_TRACE(0x410500);
    return IDirectSoundBuffer_GetVolume(buf, volume);
}

/* 0x410510 */
long AM_FASTCALL DSBuffer_SetVolume(struct IDirectSoundBuffer *buf, long volume)
{
    AM_TRACE(0x410510);
    return IDirectSoundBuffer_SetVolume(buf, volume);
}

/* 0x410520 */
long AM_FASTCALL DSBuffer_GetPan(struct IDirectSoundBuffer *buf, long *pan)
{
    AM_TRACE(0x410520);
    return IDirectSoundBuffer_GetPan(buf, pan);
}

/* 0x410530 */
long AM_FASTCALL DSBuffer_SetPan(struct IDirectSoundBuffer *buf, long pan)
{
    AM_TRACE(0x410530);
    return IDirectSoundBuffer_SetPan(buf, pan);
}

/* 0x410540 */
int32_t ObjUntyped::DSBuffer_StopIfNonNull(void)
{
    struct IDirectSoundBuffer * buf = (struct IDirectSoundBuffer *)this;
    AM_TRACE(0x410540);
    if (buf == NULL)
        return 1;
    IDirectSoundBuffer_Stop(buf);
    return 0;
}

/* 0x410560 */
uint32_t CrtFile::ValidateRiffWave(void)
{
    struct CrtFile * stream = this;
    AM_TRACE(0x410560);
    uint32_t result = 1;
    uint64_t header;
    int found;

    if (lib_fseek((uint32_t)(uintptr_t)stream, 0, 0) != 0)
        return result;

    found = 0;
    while ((stream->_flag & CRT_IOEOF) == 0) {
        if (lib_fread((uint32_t)(uintptr_t)&header, 8, 1,
                      (uint32_t)(uintptr_t)stream) != 1)
            return result;

        if (crt_strncmp(s_4b281c, (const char *)&header, 4) == 0)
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
    while ((stream->_flag & CRT_IOEOF) == 0) {
        if (lib_fread((uint32_t)(uintptr_t)&header, 8, 1,
                      (uint32_t)(uintptr_t)stream) != 1)
            return result;

        if (crt_strncmp(s_4b2814, (const char *)&header, 4) == 0)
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
uint32_t AM_FASTCALL CheckFmtChunk(FILE *fp, uint32_t offset, WAVEFORMATEX *out)
{
    AM_TRACE(0x410650);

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
        if (crt_strncmp(s_4b2824, chunk.id, 4) == 0) {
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
uint32_t AM_FASTCALL Audio_FindDataChunk(int32_t stream_handle, uint32_t start_offset, uint32_t unused_arg, void *out_size)
{
    AM_TRACE(0x410710);

    uint32_t chunk[2];
    uint32_t found = 0;
    struct ObjAudioStream *stream = (struct ObjAudioStream *)(uintptr_t)stream_handle;

    if (stream_handle == 0) {
        return 1;
    }
    if (lib_fseek((uint32_t)stream_handle, start_offset, 0) != 0) {
        return 1;
    }

    while ((stream->field_0x00c & 0x10) == 0) {
        if (lib_fread((uint32_t)(uintptr_t)chunk, 8, 1, (uint32_t)stream_handle) != 1) {
            return 1;
        }
        if (crt_strncmp(s_4b282c, (const char *)chunk, 4) == 0) {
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
uint32_t AM_FASTCALL Table4e3ae4_FindEntryById(int32_t arg_1, struct SoundRecord **arg_2, uint32_t *arg_3)
{
    AM_TRACE(0x4107b0);

    uint32_t esi_val;
    uint32_t ebx_val;
    uint32_t edi_val;
    struct SoundRecord *entry;
    uint32_t *count = &g_4e3aec;

    if (arg_1 == -1) {
        return 2;
    }

    esi_val = g_waveTable;
    *arg_2 = (struct SoundRecord *)esi_val;

    if (esi_val == 0 || esi_val == 0xFFFFFFFF) {
        *arg_2 = (struct SoundRecord *)0xFFFFFFFF;
        return 2;
    }

    ebx_val = g_4e3aec;
    edi_val = 0;

    if (ebx_val > 0) {
        do {
            entry = *arg_2;
            esi_val = (uint32_t)entry;
            if (entry->slot_index == arg_1) {
                break;
            }
            esi_val += 0x30;
            edi_val++;
            *arg_2 = (struct SoundRecord *)esi_val;
            ebx_val = *count;
        } while (edi_val < ebx_val);
    }

    if (edi_val != ebx_val) {
        entry = *arg_2;
        uint32_t result = (entry->slot_index == arg_1) ? 1 : 0;
        *arg_3 = edi_val;
        return result;
    }

    *arg_2 = (struct SoundRecord *)0xFFFFFFFF;
    *arg_3 = edi_val;
    return 2;
}

/* 0x410840 */
uint32_t ObjUntyped::Table4e3ae4_HasEntryById(void)
{
    uint32_t self_ = (uint32_t)this;
    AM_TRACE(0x410840);

    uint8_t buf[56];
    uint32_t var1 = Table4e3ae4_FindEntryById(self_, (struct SoundRecord ** )(&buf[4]), (unsigned int *)(&buf[8]));

    return (var1 == 1);
}

/* 0x410870 */
uint32_t AM_FASTCALL Table4e3ae4_FindEntryByKey0_Status(int32_t arg_1, void *arg_2)
{
    AM_TRACE(0x410870);
    uint32_t esi;
    esi = g_waveTable;
    uint32_t ebx;
    uint32_t edi;
    uint32_t eax;

    if (esi == 0) {
        goto	skip_loop;
    }

    ebx = g_4e3aec;
    edi = 0;

    if (ebx == 0) {
        goto	check_found;
    }

    do {
        if (*(int32_t *)esi == arg_1) {
            goto	check_found;
        }
        edi++;
        esi += 0x30;
    } while (edi < ebx);

check_found:
    if (edi == ebx) {
        goto	skip_loop;
    }

    if (*(int32_t *)esi == arg_1) {
        eax = 1;
    } else {
        eax = 0;
    }

    *(void **)arg_2 = (void *)esi;
    return eax;

skip_loop:
    *(void **)arg_2 = (void *)0xffffffff;
    return 2;
}

/* 0x4108c0 */
int32_t ObjUntyped::Table4e3ae4_FindFreeSlot(void)
{
    void * self_ = (void *)this;
    uint32_t count;
    uint32_t index;
    uint32_t record;

    AM_TRACE(0x4108c0);

    count = g_audioWaveCount;
    if (count >= g_4e3aec) {
        *(uint32_t *)self_ = UINT32_MAX;
        return -1;
    }

    record = g_waveTable;
    index = 0;
    while (index < g_4e3aec && AM_AT(uint32_t, record + 4) != UINT32_MAX) {
        record += 0x30;
        ++index;
    }

    if (index >= g_4e3aec) {
        *(uint32_t *)self_ = UINT32_MAX;
        return -1;
    }

    *(uint32_t *)self_ = index;
    return (int32_t)record;
}

/* 0x410910 */
uint32_t AM_FASTCALL StringTable4e3afc_FindOrAddByTagAndText(uint32_t arg_1, void *arg_2)
{
    AM_TRACE(0x410910);
    uint32_t * ebx;
    ebx = (uint32_t *)g_stringTableHead;
    uint32_t ebp;
    ebp = ebx[1];
    uint32_t edx;
    edx = g_audioChannelCount;
    uint32_t eax;
    eax = 0;
    uint32_t loc_14;
    loc_14 = 0xffffffff;

    if (ebp != arg_1) {
        while (1) {
            if (eax >= edx) goto	LAB_0041099b;
            uint32_t esi;
            esi = ebx[4];
            ebx += 3;
            eax++;
            if (esi == arg_1) break;
        }
    }

    if (eax < edx) {
        uint32_t * edi;
        edi = ebx;
        uint32_t esi;
        esi = ebx[2];
        if (esi != 0) {
            uint8_t * in_edx;
            in_edx = (uint8_t *)arg_2;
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
                loc_14 = *edi;
                goto	RETURN;
            }
        }
    }

LAB_0041099b:
    eax = 0;
    ebx = (uint32_t *)g_stringTableHead;
    ebp = ebx[1];
    while (ebp != 0) {
        if (eax >= edx) {
            loc_14 = 0xffffffff;
            goto	RETURN;
        }
        ebx += 3;
        eax++;
        ebp = ebx[1];
    }

    if (eax < edx) {
        ebx[1] = arg_1;
        uint32_t ecx;
        ecx = 0xffffffff;
        uint8_t * edi;
        edi = (uint8_t *)arg_2;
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
            src = (uint8_t *)arg_2;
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
        idx = g_4e3af8 & 0xffff;
        ebx[0] = idx;
        g_4e3af8 = (idx + 1) | (g_stringTableHead & 0xffff0000);
        loc_14 = idx;
    }

RETURN:
    return loc_14;
}

/* 0x410a30 */
int32_t ObjUntyped::StringTable4e3afc_GetTagById(void)
{
    int32_t self_ = (int32_t)this;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    AM_TRACE(0x410a30);

    if (g_audioInitialized == 0) {
        return 0;
    }

    edx = g_stringTableHead;
    esi = 0;
    edi = AM_AT(uint32_t, edx);
    if (edi == (uint32_t)self_) {
        if (esi < g_audioChannelCount) {
            return (int32_t)AM_AT(uint32_t, edx + 4);
        }
        return 0;
    }

    while (esi < g_audioChannelCount) {
        edi = AM_AT(uint32_t, edx + 12);
        edx += 12;
        ++esi;
        if (edi == (uint32_t)self_) {
            if (esi < g_audioChannelCount) {
                return (int32_t)AM_AT(uint32_t, edx + 4);
            }
            return 0;
        }
    }

    return 0;
}

/* 0x410a70 */
int32_t ObjUntyped::StringTable4e3afc_GetStringById(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x410a70);
    int32_t edx;
    edx = g_audioInitialized;
    int32_t eax;
    eax = 0;
    if (edx == 0) {
        return eax;
    }
    int32_t * ptr;
    ptr = (int32_t *)g_stringTableHead;
    int32_t esi;
    esi = 0;
    int32_t ebx;
    int32_t edi;

    edi = *ptr;
    if (edi == arg_1) {
        if (esi < g_audioChannelCount) {
            eax = ptr[2];
        }
        return eax;
    }
    while (esi < g_audioChannelCount) {
        ebx = ptr[3];
        ptr = ptr + 3;
        esi = esi + 1;
        if (ebx == arg_1) {
            goto	loc_410aa3;
        }
    }
loc_410aa3:
    if (esi < g_audioChannelCount) {
        eax = ptr[2];
    }
    return eax;
}

/* 0x410ab0 */
uint32_t ObjUntyped::Table4e3afc_ReleaseEntryFileAndBuffer(void)
{
    int32_t arg_1 = (int32_t)this;
    struct Rec4e3afc *rec;
    uint32_t i;

    AM_TRACE(0x410ab0);
    if (g_audioInitialized == 0 || g_stringTableHead == (uint32_t)-1)
        return 0;
    rec = (struct Rec4e3afc *)(uintptr_t)g_stringTableHead;
    i = 0;
    while (rec->key != (uint32_t)arg_1) {
        if (i >= g_audioChannelCount)
            return 0;
        rec++;
        i++;
    }
    if (i >= g_audioChannelCount)
        return 0;
    if (rec->file_handle != 0) {
        lib_fclose((int32_t)rec->file_handle);
        rec->file_handle = 0;
    }
    if (rec->buffer != 0) {
        lib_free((void *)(uintptr_t)rec->buffer);
        rec->buffer = 0;
    }
    return 0;
}

/* 0x410b20 */
uint32_t ObjUntyped::Table4e3b0c_AllocAndInitEntries(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x410b20);

    uint32_t size = arg_1 * sizeof(struct SoundBufferRecord);
    g_audioEntryCount = arg_1;
    g_4e3b18 = 0;
    g_audioBufferCount = 0;
    g_4e3b14 = 0;
    g_4e3b2c = 0x1f4;
    g_4e3b20 = 0;
    g_4e3b34 = 0;
    g_4e3b08 = 1;

    struct SoundBufferRecord *rec = (struct SoundBufferRecord *)(uintptr_t)lib_malloc(size);
    g_audioEntryTable = (uint32_t)(uintptr_t)rec;
    if (rec == NULL) {
        return 1;
    }

    for (uint32_t i = 0; i < g_audioEntryCount; i++) {
        rec->busy_flag = 0;
        rec->field_0x004 = -1;
        rec->field_0x008 = -1;
        rec->field_0x00c = -1;
        rec->field_0x010 = 0;
        rec->field_0x018 = NULL;
        rec->field_0x01c = 0;
        rec->field_0x020 = 0;
        rec->field_0x024 = 0;
        rec->field_0x028 = 0;
        rec->field_0x02c = 0;
        rec->field_0x030 = 0;
        rec->field_0x034 = 0;
        rec->field_0x038 = 0;
        rec->field_0x03c = 0;
        rec->field_0x040 = 0;
        rec->entry_id = -1;
        rec++;
    }

    g_4e3b04 = 0;
    g_audioFileHandle = 0;
    return 0;
}

/* 0x410be0 */
uint32_t TimerTable_FreeAll(void)
{
    struct SoundBufferRecord *rec;
    uint32_t i;
    uint32_t result = 0;

    AM_TRACE(0x410be0);
    g_4e3b20 = 0;
    g_4e3b34 = 0;

    if (g_audioEntryTable != 0xffffffffu) {
        rec = (struct SoundBufferRecord *)(uintptr_t)g_audioEntryTable;
        for (i = 0; i < g_audioEntryCount; i++) {
            if (rec->field_0x008 != -1) {
                ((struct ObjUntyped *)(rec->field_0x00c))->Timer_FreeEntryById();
                ((struct ObjUntyped *)(rec->field_0x00c))->Table4d8108_ClearEntryById();
            }
            rec++;
        }

        if (g_audioEntryTable != 0) {
            lib_free((void *)(uintptr_t)g_audioEntryTable);
            g_audioEntryTable = 0xffffffffu;
        }
    }

    if (g_4e3b04 != 0) {
        lib_free((void *)(uintptr_t)g_4e3b04);
        g_4e3b04 = 0;
    }

    if (g_audioFileHandle != 0) {
        result = lib_fclose((int32_t)g_audioFileHandle);
        g_audioFileHandle = 0;
    }

    g_4e3b08 = 0;
    return result;
}

/* 0x410c90 */
uint32_t ObjUntyped::File_OpenAndReadFirstBlock_410c90(void)
{
    const char * filename = (const char *)this;
    AM_TRACE(0x410c90);

    uint32_t result = 0xffffffff;

    if (g_audioFileHandle != 0) {
        return result;
    }

    g_audioFileHandle = lib_fopen((uint32_t)filename, (uint32_t)a_4abaf8);
    if (g_audioFileHandle == 0) {
        return result;
    }

    if (g_4e3b04 != 0) {
        lib_free((void *)g_4e3b04);
        g_4e3b04 = 0;
    }

    g_4e3b04 = lib_malloc(0x810);
    if (g_4e3b04 == 0) {
        return result;
    }

    if (lib_fread(g_4e3b04, 0x810, 1, g_audioFileHandle) != 1) {
        if (g_audioFileHandle != 0) {
            lib_fclose((int32_t)g_audioFileHandle);
        }
        g_audioFileHandle = 0;
    }

    result = StringTable4e3afc_FindOrAddByTagAndText(g_audioFileHandle, (void *)filename);
    return result;
}

/* 0x410d40 */
uint32_t Buf4e3b04_GetDword4(void)
{
    AM_TRACE(0x410d40);
    struct ObjE4 *obj = (struct ObjE4 *)(uintptr_t)g_4e3b04;
    if (obj != NULL) {
        return (unsigned int)(obj->current_image);
    }
    return 0;
}

#if defined(_MSC_VER)
typedef DSBUFFERDESC DSBUFFERDESC1;
typedef char fn_410d50_desc_size[sizeof(DSBUFFERDESC1) == 0x14 ? 1 : -1];
#endif

/* 0x410d50 */
int32_t AM_FASTCALL Audio_CreateStreamingBufferFromWave(uint32_t arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
    AM_TRACE(0x410d50);
    struct SoundBufferRecord * rec;
    rec = NULL;
    int32_t id;
    id = -1;
    struct IDirectSound *ds;
    uint32_t found;
    struct SoundRecord *wave;
    uint32_t wave_index;
    DSBUFFERDESC1 desc;
    void *ptr1;
    void *ptr2;
    DWORD bytes1;
    DWORD bytes2;
    uint32_t length;

    if (g_4e3b08 == 0 || arg_2 == -1)
        return -1;
    if (g_audioBufferCount == g_audioEntryCount)
        goto	done;
    ds = (struct IDirectSound *)(uintptr_t)Audio_GetGlobalPtr4e3af4_4104d0();
    if (ds == NULL)
        goto	done;
    found = Buf4e3b04_GetValueByKeyAndOffset(arg_2, arg_3);
    if (found == UINT32_MAX)
        goto	done;
    id = (int32_t)Audio_LoadWave((uint32_t)arg_2, arg_4, arg_1, &found);
    if (id == -1)
        goto	done;
    rec = (struct SoundBufferRecord *)(uintptr_t)(uint32_t)Table4e3b0c_FindFreeEntry();
    if (rec == (struct SoundBufferRecord *)(uintptr_t)UINT32_MAX)
        goto	fail;
    if (Table4e3ae4_FindEntryById(id, &wave, &wave_index) == 2 || wave == (struct SoundRecord *)(uintptr_t)UINT32_MAX)
        goto	fail;

    rec->field_0x004 = arg_2;
    rec->field_0x008 = g_4e3b2c;
    g_4e3b2c = g_4e3b2c + 1;
    rec->field_0x00c = id;
    rec->field_0x010 = (uint16_t)arg_4;
    rec->field_0x01c = wave->resource_size;
    rec->field_0x020 = wave->resource_size;
    rec->field_0x024 = wave->field_0x018;
    rec->field_0x018 = &wave->wave_format;
    length = (uint32_t)(wave->wave_format.nAvgBytesPerSec * 120u) / 100u / 6u;
    rec->field_0x030 = length;
    rec->field_0x02c = length * 6u;

    desc.dwSize = sizeof(desc);
    desc.dwFlags = 0x100e0;
    desc.dwBufferBytes = rec->field_0x02c;
    desc.dwReserved = 0;
    desc.lpwfxFormat = rec->field_0x018;
    if (IDirectSound_CreateSoundBuffer(ds, (LPCDSBUFFERDESC)&desc, &rec->field_0x014, NULL) != 0)
        goto	fail;

    rec->field_0x010 &= 0xffbf;
    rec->field_0x040 = 0;
    rec->field_0x034 = 0;
    rec->field_0x038 = 0;
    rec->field_0x03c = 0;
    if (IDirectSoundBuffer_Lock(rec->field_0x014, 0, rec->field_0x02c, &ptr1, &bytes1,
                                &ptr2, &bytes2, 0) != 0)
        goto	fail;
    if (bytes1 != 0 && Audio_ReadStreamFromDataStart_PadSilence(rec, ptr1, bytes1) != 0) {
        IDirectSoundBuffer_Unlock(rec->field_0x014, ptr1, bytes1, ptr2, 0);
        goto	fail;
    }
    if (IDirectSoundBuffer_Unlock(rec->field_0x014, ptr1, bytes1, ptr2, 0) != 0)
        goto	fail;
    rec->field_0x010 &= 0x7fff;
    g_audioBufferCount = g_audioBufferCount + 1;
    if (g_4e3b18 < g_audioBufferCount)
        g_4e3b18 = g_audioBufferCount;
    goto	done;

fail:
    if (rec == NULL)
        return id;
    if (rec != (struct SoundBufferRecord *)(uintptr_t)UINT32_MAX) {
        rec->field_0x008 = -1;
        rec->field_0x00c = -1;
        rec->field_0x010 = 0;
        rec->field_0x018 = NULL;
        if (rec->field_0x014 != NULL && IDirectSoundBuffer_Release(rec->field_0x014) != 0)
            goto	done;
    }
    if (id != -1)
        ((struct ObjUntyped *)((uint32_t)id))->Table4e3ae4_ReleaseRef();
    rec = NULL;
done:
    if (rec != NULL)
        id = rec->field_0x00c;
    return id;
}

/* 0x410fd0 */
uint32_t fn_410fd0(void)
{
    AM_TRACE(0x410fd0);
    return 1;
}

/* 0x410fe0 */
uint32_t fn_410fe0(void)
{
    AM_TRACE(0x410fe0);
    return 1;
}

/* 0x410ff0 */
int32_t ObjUntyped::Audio_LockBufferAndPadSilence(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t rec_addr;
    struct SoundBufferRecord *rec;
    struct SoundRecord *entry_addr;
    uint32_t entry_idx;
    IDirectSoundBuffer *buf;
    void *audio_ptr1;
    DWORD audio_bytes1;
    void *audio_ptr2;
    DWORD audio_bytes2;
    HRESULT hr;

    AM_TRACE(0x410ff0);
    if (g_4e3b08 == 0 || arg_1 == -1)
        return 0;

    rec_addr = ((struct ObjUntyped *)(arg_1))->Table4e3b0c_FindEntryByKey4();
    if (rec_addr == -1)
        return 1;
    rec = (struct SoundBufferRecord *)(uintptr_t)rec_addr;

    if ((rec->field_0x010 & 0x2000u) == 0x2000u)
        return 0;

    if (Table4e3ae4_FindEntryById(rec->field_0x00c, &entry_addr, &entry_idx) == 2u)
        return 1;
    if (entry_addr == (struct SoundRecord *)(uintptr_t)-1)
        return 1;

    buf = rec->field_0x014;
    rec->field_0x010 &= 0xffbfu;
    rec->field_0x040 = 0;
    rec->field_0x034 = 0;
    rec->field_0x038 = 0;
    rec->field_0x03c = 0;

    hr = IDirectSoundBuffer_Lock(buf, 0, rec->field_0x02c,
                                 &audio_ptr1, &audio_bytes1,
                                 &audio_ptr2, &audio_bytes2, 0);
    if (hr != DS_OK)
        return (int32_t)hr;

    rec->field_0x020 = rec->field_0x01c;

    if (audio_bytes1 != 0) {
        if (Audio_ReadStreamFromDataStart_PadSilence(rec, audio_ptr1, audio_bytes1) != 0) {
            return (int32_t)IDirectSoundBuffer_Unlock(rec->field_0x014,
                                                      audio_ptr1, audio_bytes1,
                                                      audio_ptr2, 0);
        }
    }

    hr = IDirectSoundBuffer_Unlock(rec->field_0x014,
                                   audio_ptr1, audio_bytes1,
                                   audio_ptr2, 0);
    if (hr != DS_OK)
        return (int32_t)hr;

    rec->field_0x010 = (uint16_t)((rec->field_0x010 & 0x5fffu) | 0x2000u);
    return 0;
}

/* 0x411120 */
int32_t ObjUntyped::Audio_ResetStreamAndFillBuffer(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t rec_addr;
    struct SoundBufferRecord *rec;
    struct SoundRecord *entry_ptr;
    uint32_t entry_idx;
    IDirectSoundBuffer *buf;
    void *audio_ptr1;
    DWORD audio_bytes1;
    void *audio_ptr2;
    DWORD audio_bytes2;
    HRESULT hr;

    AM_TRACE(0x411120);

    if (g_4e3b08 == 0 || arg_1 == -1) {
        return 0;
    }

    rec_addr = ((struct ObjUntyped *)(arg_1))->Table4e3b0c_FindEntryByKey0xc();
    if (rec_addr == -1) {
        return 1;
    }

    rec = (struct SoundBufferRecord *)(uintptr_t)rec_addr;
    if ((rec->field_0x010 & 0x2000u) == 0x2000u) {
        return 0;
    }

    if (Table4e3ae4_FindEntryById(arg_1, &entry_ptr, &entry_idx) == 2u) {
        return 1;
    }
    if (entry_ptr == (struct SoundRecord *)(intptr_t)-1) {
        return 1;
    }

    buf = rec->field_0x014;
    rec->field_0x010 &= 0xffbfu;
    rec->field_0x040 = 0;
    rec->field_0x034 = 0;
    rec->field_0x038 = 0;
    rec->field_0x03c = 0;

    hr = IDirectSoundBuffer_Lock(buf, 0, rec->field_0x02c,
                                 &audio_ptr1, &audio_bytes1,
                                 &audio_ptr2, &audio_bytes2, 0);
    if (hr != DS_OK) {
        return (int32_t)hr;
    }

    rec->field_0x020 = rec->field_0x01c;

    if (audio_bytes1 != 0) {
        if (Audio_ReadStreamFromDataStart_PadSilence(rec, audio_ptr1, (uint32_t)audio_bytes1) != 0) {
            return (int32_t)IDirectSoundBuffer_Unlock(rec->field_0x014,
                                                      audio_ptr1, audio_bytes1,
                                                      audio_ptr2, 0);
        }
    }

    hr = IDirectSoundBuffer_Unlock(rec->field_0x014,
                                   audio_ptr1, audio_bytes1,
                                   audio_ptr2, 0);
    if (hr != DS_OK) {
        return (int32_t)hr;
    }

    rec->field_0x010 = (uint16_t)((rec->field_0x010 & 0x5fffu) | 0x2000u);
    return 0;
}

/* 0x411250 */
uint32_t ObjUntyped::Audio_StartStreamingBuffer(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t rec_addr;
    struct SoundBufferRecord *rec;
    struct SoundRecord *entry;
    uint32_t idx;
    IDirectSoundBuffer *buf;
    uint32_t level;
    MMRESULT timer_id;

    AM_TRACE(0x411250);
    if (g_4e3b08 == 0 || arg_1 == -1)
        return 0;

    rec_addr = ((struct ObjUntyped *)(arg_1))->Table4e3b0c_FindEntryByKey0xc();
    if (rec_addr == -1)
        return 1;
    rec = (struct SoundBufferRecord *)(uintptr_t)rec_addr;

    if (Table4e3ae4_FindEntryById(arg_1, &entry, &idx) == 2 || entry == (struct SoundRecord *)(intptr_t)-1)
        return 1;

    if (entry->field_0x010 == 0) {
        rec->field_0x010 = 0;
        return 1;
    }

    if ((rec->field_0x010 & 0x100) == 0x100) {
        if (((struct ObjUntyped *)(arg_1))->Timer_KillEntryTimerById_411530() != 0) {
            rec->field_0x010 = 0;
            return 1;
        }
        if (((struct ObjUntyped *)(arg_1))->Audio_ResetStreamAndFillBuffer() != 0) {
            rec->field_0x010 = 0;
            return 1;
        }
    }

    buf = rec->field_0x014;
    if (buf == NULL || entry->field_0x010 == 0) {
        rec->field_0x010 &= 0xeeff;
        return 1;
    }

    IDirectSoundBuffer_SetCurrentPosition(buf, 0);
    level = (g_4e3b10 != 0) ? ((struct ObjUntyped *)(8))->Audio_GetCategoryVolume() : 0;
    Audio_SetVolumeFromPercent(rec->field_0x00c, level, 0);
    IDirectSoundBuffer_Play(buf, 0, 0, DSBPLAY_LOOPING);
    timer_id = imp_timeSetEvent(0x32, 10, (LPTIMECALLBACK)(void *)Table4e3b0c_TimeKillEventAndFlag80ByField28_4119c0, 0, TIME_PERIODIC);
    if (timer_id == 0)
        return 1;
    rec->field_0x028 = timer_id;
    rec->field_0x010 = (uint16_t)((rec->field_0x010 & 0xdfff) | 0x1100);
    return 0;
}

/* 0x4113c0 */
uint32_t AM_FASTCALL Table4e3b0c_SetFlag200Or400Key4_4113c0(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x4113c0);

    uint32_t obj_ptr = g_4e3b08;
    uint32_t ret_val = 1;
    uint32_t edi = arg_2;

    if (obj_ptr == 0) {
        return 0;
    }

    if (arg_1 == -1) {
        return 0;
    }

    struct ObjE4 *result = (struct ObjE4 *)(int32_t)((struct ObjUntyped *)(arg_1))->Table4e3b0c_FindEntryByKey4();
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
uint32_t AM_FASTCALL Table4e3b0c_SetFlag200Or400Key0xc_411430(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x411430);

    uint32_t esi;
    esi = 1;
    struct ObjE4 * obj;
    obj = (struct ObjE4 *)(uintptr_t)g_4e3b08;

    if (obj == NULL || arg_1 == -1) {
        goto	label_41148a;
    }

    obj = (struct ObjE4 *)(uintptr_t)((struct ObjUntyped *)(arg_1))->Table4e3b0c_FindEntryByKey0xc();
    if ((int32_t)obj == -1) {
        goto	label_41148c;
    }

    if (arg_2 == 0x200) {
        obj->x |= 0x0200;
        esi = 0;
        goto	label_41146e;
    }

    if (arg_2 != 0x400) {
        goto	label_41148c;
    }

    obj->x |= 0x0400;

label_41148a:
    esi = 0;

label_41148c:
    return (uint32_t)esi;

label_41146e:
    return 0;
}

/* 0x4114a0 */
uint32_t ObjUntyped::Timer_KillEntryTimerByKey4_4114a0(void)
{
    int32_t key = (int32_t)this;
    AM_TRACE(0x4114a0);
    uint32_t result = 1;

    if (g_4e3b08 == 0 || key == -1)
        return 0;

    int32_t record_addr = ((struct ObjUntyped *)(key))->Table4e3b0c_FindEntryByKey4();
    if (record_addr == -1)
        return 0;

    struct SoundBufferRecord *record =
        (struct SoundBufferRecord *)(uintptr_t)(uint32_t)record_addr;
    uint32_t timer_id = (uint32_t)record->field_0x028;
    if (timer_id != 0)
        imp_timeKillEvent(timer_id);

    record->field_0x028 = 0;
    uint16_t flags = record->field_0x010;
    if ((flags & 0x1000) == 0x1000) {
        flags = (uint16_t)(flags & 0xefff);
        record->field_0x010 = flags;
    }

    flags = record->field_0x010;
    if ((flags & 0x100) != 0x100)
        return 0;

    flags = (uint16_t)(flags & 0xfeff);
    record->field_0x010 = flags;
    if (((struct ObjUntyped *)(record->field_0x014))->DSBuffer_StopIfNonNull() != 0)
        return result;

    return 0;
}

/* 0x411530 */
uint32_t ObjUntyped::Timer_KillEntryTimerById_411530(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x411530);

    uint32_t eax = g_4e3b08;

    if (eax == 0) {
        return 0;
    }

    if (arg_1 == -1) {
        return 0;
    }

    int32_t esi = ((struct ObjUntyped *)(arg_1))->Table4e3b0c_FindEntryByKey0xc();

    if (esi == -1) {
        return 0;
    }

    struct NetConnection *obj = (struct NetConnection *)esi;

    uint32_t timer_id = obj->field_0x028;

    if (timer_id != 0) {
        imp_timeKillEvent(timer_id);
    }

    uint16_t ax = (uint16_t)obj->field_0x010;

    obj->field_0x028 = 0;

    if ((ax & 0x1000) == 0x1000) {
        ax = ax & 0xefff;
        obj->field_0x010 = ax;
    }

    ax = (uint16_t)obj->field_0x010;

    if ((ax & 0x100) != 0x100) {
        return 0;
    }

    ax = ax & 0xfeff;
    obj->field_0x010 = ax;

    uint32_t ret = ((struct ObjUntyped *)((struct IDirectSoundBuffer *)obj->field_0x014))->DSBuffer_StopIfNonNull();

    if (ret != 0) {
        return 1;
    }

    return 0;
}

/* 0x4115c0 */
uint32_t ObjUntyped::Timer_KillEvent_4115c0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4115c0);
    uint32_t eax;
    eax = g_4e3b08;
    uint32_t esi;
    esi = 0;
    uint32_t edi;
    edi = 0;

    if (eax == 0) {
        goto	end;
    }

    if (arg_1 == 0xffffffff) {
        goto	end;
    }

    esi = ((struct ObjUntyped *)(arg_1))->Table4e3b0c_FindEntryByKey4();

    if (esi == 0xffffffff) {
        goto	return_one;
    }

    struct NetConnection * obj;
    obj = (struct NetConnection *)esi;
    uint32_t timer_id;
    timer_id = obj->field_0x028;
    if (timer_id != 0) {
        imp_timeKillEvent(timer_id);
    }

    obj->field_0x028 = 0;

    uint16_t flags;
    flags = obj->field_0x010;

    if ((flags & 0x1000) == 0x1000) {
        flags = flags & 0xefff;
        obj->field_0x010 = flags;
    }

    if ((flags & 0x100) == 0x100) {
        flags = flags & 0xfeff;
        obj->field_0x010 = flags;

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

    obj->field_0x010 = (~result_val) & flags;

end:
    return edi;

return_one:
    return 1;
}

/* 0x411680 */
int32_t ObjUntyped::Table4e3b0c_ReleaseEntryByKey4(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x411680);

    int32_t rec_addr;
    struct SoundBufferRecord *rec;
    struct IDirectSoundBuffer *buffer;
    int32_t result;

    if (g_4e3b08 == 0 || arg_1 == -1)
        return 0;

    rec_addr = ((struct ObjUntyped *)(arg_1))->Table4e3b0c_FindEntryByKey4();
    if (rec_addr == -1)
        return 0;

    rec = (struct SoundBufferRecord *)(uintptr_t)(uint32_t)rec_addr;
    buffer = rec->field_0x014;
    rec->busy_flag = 1;

    result = 0;
    if (buffer != NULL) {
        result = buffer->lpVtbl->Release(buffer);
        if (result != 0)
            goto	finish;
        rec->field_0x014 = NULL;
    }

    ((struct ObjUntyped *)((uint32_t)rec->field_0x00c))->Table4e3ae4_ReleaseRef();
    rec->field_0x004 = -1;
    rec->field_0x00c = -1;
    rec->field_0x010 = 0;
    rec->field_0x018 = 0;
    rec->field_0x01c = 0;
    rec->field_0x020 = 0;
    rec->field_0x024 = 0;
    rec->field_0x028 = 0;
    rec->field_0x02c = 0;
    rec->field_0x030 = 0;
    rec->field_0x034 = 0;
    rec->field_0x038 = 0;
    rec->field_0x03c = 0;
    rec->field_0x040 = 0;
    rec->entry_id = -1;

    g_audioBufferCount -= 1;
    result = 0;

finish:
    rec->busy_flag = 0;
    return result;
}

/* 0x411720 */
int32_t ObjUntyped::Timer_FreeEntryById(void)
{
    int32_t id = (int32_t)this;
    AM_TRACE(0x411720);

    if (g_4e3b08 == 0 || id == -1) {
        return 0;
    }

    int32_t entry;
    entry = ((struct ObjUntyped *)(id))->Table4e3b0c_FindEntryByKey0xc();
    if (entry == -1) {
        return 0;
    }

    struct SoundBufferRecord * rec;
    rec = (struct SoundBufferRecord *)(uintptr_t)entry;
    UINT timer_id;
    timer_id = (UINT)rec->field_0x028;
    rec->busy_flag = 1;
    if (timer_id != 0) {
        imp_timeKillEvent(timer_id);
    }

    uint16_t flags;
    flags = rec->field_0x010;
    rec->field_0x028 = 0;
    if (flags & 0x1000) {
        rec->field_0x010 = flags & 0xefff;
    }

    int32_t result;
    result = 1;
    struct IDirectSoundBuffer *buffer;
    flags = rec->field_0x010;
    if (flags & 0x0100) {
        buffer = rec->field_0x014;
        rec->field_0x010 = flags & 0xfeff;
        if (((struct ObjUntyped *)(buffer))->DSBuffer_StopIfNonNull() != 0) {
            goto	done;
        }
    }

    buffer = rec->field_0x014;
    if (buffer != NULL) {
        result = (int32_t)IDirectSoundBuffer_Release(buffer);
        if (result != 0) {
            goto	done;
        }
        rec->field_0x014 = NULL;
    }

    ((struct ObjUntyped *)(rec->field_0x00c))->Table4e3ae4_ReleaseRef();
    rec->field_0x004 = -1;
    rec->field_0x00c = -1;
    rec->field_0x008 = -1;
    rec->field_0x010 = 0;
    rec->field_0x018 = NULL;
    rec->field_0x01c = 0;
    rec->field_0x020 = 0;
    rec->field_0x024 = 0;
    rec->field_0x028 = 0;
    rec->field_0x02c = 0;
    rec->field_0x030 = 0;
    rec->field_0x034 = 0;
    rec->field_0x038 = 0;
    rec->field_0x03c = 0;
    rec->field_0x040 = 0;
    rec->entry_id = -1;
    --g_audioBufferCount;
    result = 0;

done:
    rec->busy_flag = 0;
    return result;
}

/* 0x411820 */
uint32_t ObjUntyped::Table4e3afc_ReleaseEntryAndClear4e3b28_411820(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x411820);
    if (g_4e3b08 != 0) {
        ((struct ObjUntyped *)(arg_1))->Table4e3afc_ReleaseEntryFileAndBuffer();
        g_audioFileHandle = 0;
    }
    return 0;
}

/* 0x411840 */
int32_t ObjUntyped::Table4e3b0c_GetEntryFrequencyByKey4(void)
{
    int32_t self_ = (int32_t)this;
    AM_TRACE(0x411840);
    int32_t loc_0;

    if (g_4e3b08 == 0) {
        return 0;
    }

    if (self_ == -1) {
        return 0;
    }

    int32_t rec = ((struct ObjUntyped *)(self_))->Table4e3b0c_FindEntryByKey4();
    if (rec == -1) {
        return 0;
    }

    struct SoundBufferRecord *rec_ptr = (struct SoundBufferRecord *)(uintptr_t)rec;
    struct IDirectSoundBuffer *buf = rec_ptr->field_0x014;
    long ret = DSBuffer_GetFrequency(buf, (unsigned long *)(&loc_0));

    if (ret == 0) {
        return loc_0;
    }
    return 0;
}

/* 0x411880 */
uint32_t AM_FASTCALL Table4e3b0c_SetEntryFrequencyByKey4(int32_t arg_1, uint32_t arg_2)
{
    int32_t found;
    struct SoundBufferRecord *rec;

    AM_TRACE(0x411880);
    if (g_4e3b08 == 0 || arg_1 == -1)
        return 0;
    found = ((struct ObjUntyped *)(arg_1))->Table4e3b0c_FindEntryByKey4();
    if (found == -1)
        return 1;
    rec = (struct SoundBufferRecord *)(uintptr_t)found;
    if (DSBuffer_SetFrequency(rec->field_0x014, arg_2) == 0)
        return 0;
    return 1;
}

/* 0x4118c0 */
int32_t ObjUntyped::Table4e3b0c_IdIfFoundAndCall410500Zero_4118c0(void)
{
    int32_t id = (int32_t)this;
    int32_t found;
    struct SoundBufferRecord *rec;
    long volume;

    AM_TRACE(0x4118c0);
    if (g_4e3b08 == 0)
        return 0;
    if (id == -1)
        return 0;
    found = ((struct ObjUntyped *)(id))->Table4e3b0c_FindEntryByKey4();
    if (found == -1)
        return 0;
    rec = (struct SoundBufferRecord *)(uintptr_t)found;
    if (DSBuffer_GetVolume(rec->field_0x014, &volume) != 0)
        return 0;
    return volume;
}

/* 0x411900 */
uint32_t AM_FASTCALL Audio_SetBufferVolumeById(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x411900);
    uint32_t esi = 1;

    if (g_4e3b08 == 0 || arg_1 == -1) {
        return 0;
    }

    int32_t record_addr = ((struct ObjUntyped *)(arg_1))->Table4e3b0c_FindEntryByKey0xc();
    if (record_addr == -1) {
        return esi;
    }

    struct NetConnection *record = (struct NetConnection *)(uintptr_t)record_addr;
    if (DSBuffer_SetVolume((struct IDirectSoundBuffer *)record->field_0x014,
                  (long)arg_2) == 0) {
        return 0;
    }

    return esi;
}

/* 0x411940 */
int32_t ObjUntyped::Table4e3b0c_GetEntryPanByKey4(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t found;
    struct SoundBufferRecord *rec;
    long pan;

    AM_TRACE(0x411940);
    if (g_4e3b08 == 0)
        return 0;
    if (arg_1 == -1)
        return 0;
    found = ((struct ObjUntyped *)(arg_1))->Table4e3b0c_FindEntryByKey4();
    if (found == -1)
        return 0;
    rec = (struct SoundBufferRecord *)(uintptr_t)found;
    if (DSBuffer_GetPan(rec->field_0x014, &pan) != 0)
        return 0;
    return pan;
}

/* 0x411980 */
uint32_t AM_FASTCALL Table4e3b0c_SetEntryPanByKey4(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x411980);
    uint32_t eax = g_4e3b08;
    uint32_t esi = 1;
    uint32_t edi = arg_2;

    if (eax == 0) {
        return 0;
    }

    if (arg_1 == -1) {
        return 0;
    }

    eax = ((struct ObjUntyped *)(arg_1))->Table4e3b0c_FindEntryByKey4();
    if (eax == -1) {
        return 1;
    }

    struct NetConnection *obj = (struct NetConnection *)eax;
    eax = DSBuffer_SetPan((struct IDirectSoundBuffer *)(obj->field_0x014), edi);
    if (eax != 0) {
        return 1;
    }

    return 0;
}

/* 0x4119c0 */
uint32_t AM_STDCALL Table4e3b0c_TimeKillEventAndFlag80ByField28_4119c0(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5)
{
    uint32_t eax;
    struct NetConnection *obj;
    struct Obj4b4188TimerFlags {
        uint16_t word;
        uint8_t high_byte;
        uint8_t unused[2];
    } *timer_flags;
    uint16_t flags;

    AM_TRACE(0x4119c0);
    eax = g_4e3b08;
    if (eax == 0)
        return eax;

    eax = g_audioBufferCount + g_voiceBufferCount;
    if (eax == 0 || arg_1 == 0)
        return eax;

    eax = (uint32_t)((struct ObjUntyped *)(arg_1))->Table4e3b0c_FindEntryByField28();
    if (eax == UINT32_MAX)
        return eax;

    obj = (struct NetConnection *)(uintptr_t)eax;
    timer_flags = (struct Obj4b4188TimerFlags *)(void *)&obj->field_0x010;
    flags = timer_flags->word;
    eax = (eax & 0xffff0000u) | (uint32_t)flags;
    if ((flags & 0x80u) != 0)
        return eax;

    if (obj->field_0x000 == 0) {
        if (obj->field_0x004 != -1) {
            flags |= 0x80u;
            timer_flags->word = flags;
            return (eax & 0xffff0000u) | (uint32_t)flags;
        }

        eax = (uint32_t)obj->field_0x028;
        if (eax != 0)
            eax = (uint32_t)imp_timeKillEvent(eax);
        timer_flags->high_byte |= 0x80u;
        obj->field_0x028 = 0;
    }

    timer_flags->word &= (uint16_t)~0x80u;
    return eax;
}

/* 0x411a40 */
static void fill_silence(const struct SoundBufferRecord *rec, void *ptr, DWORD bytes)
{
    if (rec->field_0x018->wBitsPerSample == 8)
        memset(ptr, 0x80, bytes);
    else if (rec->field_0x018->wBitsPerSample == 16)
        memset(ptr, 0, bytes);
}

/* 0x411a40 */
uint32_t ObjUntyped::Audio_UpdateStreamingBuffer(void)
{
    int32_t arg_1 = (int32_t)this;
    struct SoundBufferRecord * rec;
    rec = (struct SoundBufferRecord *)(uintptr_t)arg_1;
    IDirectSoundBuffer *buf;
    DWORD play;
    DWORD write;
    DWORD played;
    DWORD pos;
    void *ptr1;
    DWORD bytes1;
    void *ptr2;
    DWORD bytes2;
    struct SoundBufferRecord *linked;

    AM_TRACE(0x411a40);
    buf = rec->field_0x014;
    if (buf == NULL)
        goto	done;
    IDirectSoundBuffer_GetCurrentPosition(buf, &play, &write);
    if (play < rec->field_0x038)
        played = rec->field_0x02c + play - rec->field_0x038;
    else
        played = play - rec->field_0x038;
    rec->field_0x038 = play;
    rec->field_0x03c += played;
    pos = rec->field_0x034;
    if (pos == play)
        goto	done;

    if ((rec->field_0x010 & 0x40) == 0x40) {
        if (rec->field_0x040 == 0) {
            if ((rec->field_0x010 & 0x8000) == 0x8000)
                goto	done;
            if (((struct ObjUntyped *)(rec->field_0x00c))->Timer_KillEntryTimerById_411530() != 0) {
                rec->field_0x010 = 0;
                goto	done;
            }
            if ((rec->field_0x010 & 0x800) == 0x800 && (rec->field_0x010 & 0x4000) != 0x4000) {
                if (((struct ObjUntyped *)(rec->field_0x00c))->Audio_ResetStreamAndFillBuffer() != 0)
                    rec->field_0x010 = 0;
                else if (((struct ObjUntyped *)(rec->field_0x00c))->Audio_StartStreamingBuffer() != 0)
                    rec->field_0x010 = 0;
                else
                    rec->field_0x010 &= 0xdfff;
                goto	done;
            }
            rec->field_0x010 |= 0x8000;
            if (rec->entry_id == -1)
                goto	done;
            linked = (struct SoundBufferRecord *)(uintptr_t)((struct ObjUntyped *)(rec->entry_id))->Table4e3b0c_FindEntryByKey4();
            if (((struct ObjUntyped *)(linked->field_0x00c))->Audio_ResetStreamAndFillBuffer() != 0)
                linked->field_0x010 = 0;
            else if (((struct ObjUntyped *)(linked->field_0x00c))->Audio_StartStreamingBuffer() != 0)
                linked->field_0x010 = 0;
            else
                linked->field_0x010 &= 0xdfff;
            goto	done;
        }
        if (played > rec->field_0x040)
            rec->field_0x040 = 0;
        else
            rec->field_0x040 -= played;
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
            if ((rec->field_0x010 & 0x8000) != 0x8000)
                Audio_ReadStreamFromCurrentPos_PadSilence((struct SoundBufferRecord *)(arg_1), ptr1, bytes1, play);
            else
                fill_silence(rec, ptr1, bytes1);
        }
        if (bytes2 != 0) {
            if ((rec->field_0x010 & 0x8000) != 0x8000)
                Audio_ReadStreamFromCurrentPos_PadSilence((struct SoundBufferRecord *)(arg_1), ptr2, bytes2, play);
            else
                fill_silence(rec, ptr2, bytes2);
        }
        IDirectSoundBuffer_Unlock(buf, ptr1, bytes1, ptr2, bytes2);
    }
    rec->field_0x034 += played;
    if (rec->field_0x034 >= rec->field_0x02c)
        rec->field_0x034 -= rec->field_0x02c;

done:
    rec->field_0x010 &= 0xff7f;
    if ((rec->field_0x010 & 0x8000) == 0x8000)
        Audio_SetVolumeFromPercent(rec->field_0x00c, 0, 0);
    return 0;
}

/* 0x411df0 */
uint32_t AM_FASTCALL Audio_ReadStreamFromDataStart_PadSilence(struct SoundBufferRecord *rec, void *dest, uint32_t size)
{
    AM_TRACE(0x411df0);

    if (g_4e3b08 == 0 || rec->field_0x00c == -1)
        return 0;

    int32_t limit = rec->field_0x024;
    uint32_t chunk = (int32_t)size <= limit ? size : (uint32_t)limit;
    struct SoundRecord *entry;
    uint32_t index;
    if (Table4e3ae4_FindEntryById(rec->field_0x00c, &entry, &index) == 2
        || entry == (struct SoundRecord *)-1)
        return 1;

    uint32_t file = (uint32_t)entry->field_0x010;
    uint8_t *out = (unsigned char *)(dest);
    if (lib_fseek(file, rec->field_0x01c, 0) != 0)
        return 1;

    uint32_t got = lib_fread((uint32_t)(uintptr_t)out, 1, chunk, file);
    if ((int32_t)got < (int32_t)size) {
        if (rec->field_0x010 & 0x800) {
            uint32_t left = size;
            do {
                out += got;
                left -= got;
                if (lib_fseek(file, rec->field_0x01c, 0) != 0)
                    return 1;
                got = lib_fread((uint32_t)(uintptr_t)out, 1, chunk, file);
            } while (got != 0 && got < left);
        } else {
            uint16_t bits = rec->field_0x018->wBitsPerSample;
            if (bits == 8)
                memset(out + got, 0x80, size - got);
            else if (bits == 16)
                memset(out + got, 0, size - got);
            rec->field_0x010 |= 0x40;
            rec->field_0x040 = chunk;
        }
    }

    rec->field_0x020 = lib_ftell(file);
    rec->field_0x034 += chunk;
    if (rec->field_0x034 >= rec->field_0x02c)
        rec->field_0x034 -= rec->field_0x02c;
    rec->field_0x010 |= 0x2000;
    return 0;
}

/* 0x411f90 */
uint32_t AM_FASTCALL Audio_ReadStreamFromCurrentPos_PadSilence(struct SoundBufferRecord *rec, void *dest, uint32_t size, uint32_t mark)
{
    AM_TRACE(0x411f90);
    struct SoundRecord *entry;
    uint32_t index;
    uint32_t file;
    uint32_t got;
    uint32_t left;
    uint8_t *out;
    int32_t chunk;

    if (g_4e3b08 == 0)
        return 0;
    if (rec->field_0x00c == -1)
        return 0;

    chunk = (int32_t)(rec->field_0x01c - rec->field_0x020 + rec->field_0x024);
    if ((int32_t)size <= chunk)
        chunk = (int32_t)size;

    if (Table4e3ae4_FindEntryById(rec->field_0x00c, &entry, &index) == 2
        || entry == (struct SoundRecord *)-1)
        return 1;
    file = (uint32_t)entry->field_0x010;
    out = (uint8_t *)dest;

    if ((rec->field_0x010 & 0x40) != 0x40
        && (int32_t)rec->field_0x020 >=
               (int32_t)(rec->field_0x01c + rec->field_0x024)) {
        if (rec->fmt->wBitsPerSample == 8)
            memset(out, 0x80, size);
        else if (rec->fmt->wBitsPerSample == 16)
            memset(out, 0, size);
        rec->field_0x010 |= 0x40;
        if (mark > rec->field_0x034)
            rec->field_0x040 = rec->field_0x02c - mark + rec->field_0x034;
        else
            rec->field_0x040 = rec->field_0x034 - mark;
        return 0;
    }

    if (lib_fseek(file, rec->field_0x020, 0) != 0)
        return 1;
    got = lib_fread((uint32_t)out, 1, (uint32_t)chunk, file);
    if ((int32_t)got < (int32_t)size) {
        if ((rec->field_0x010 & 0x800) == 0x800) {
            out += got;
            left = size - got;
            if (lib_fseek(file, rec->field_0x020, 0) != 0)
                return 1;
            for (;;) {
                got = lib_fread((uint32_t)out, 1, (uint32_t)chunk, file);
                if (got == 0 || got >= left)
                    break;
                out += got;
                left -= got;
                if (lib_fseek(file, rec->field_0x020, 0) != 0)
                    return 1;
            }
        } else {
            if (rec->fmt->wBitsPerSample == 8)
                memset(out + got, 0x80, size - got);
            else if (rec->fmt->wBitsPerSample == 16)
                memset(out + got, 0, size - got);
            rec->field_0x010 |= 0x40;
            if (mark > rec->field_0x034)
                rec->field_0x040 = rec->field_0x02c - mark + rec->field_0x034;
            else
                rec->field_0x040 = rec->field_0x034 - mark;
        }
    }
    rec->field_0x020 = lib_ftell(file);
    return 0;
}

/* 0x4121a0 */
int32_t ObjUntyped::Table4e3b0c_FindEntryByKey4(void)
{
    int32_t arg_1 = (int32_t)this;
    struct SoundBufferRecord *rec;
    uint32_t index;
    uint32_t count;

    AM_TRACE(0x4121a0);
    if (g_4e3b08 == 0)
        return -1;
    if (arg_1 == -1)
        return -1;
    if (g_audioEntryTable == 0xffffffffu)
        return -1;

    rec = (struct SoundBufferRecord *)(uintptr_t)g_audioEntryTable;
    count = g_audioEntryCount;
    index = 0;
    if (count != 0) {
        do {
            if (rec->field_0x004 == arg_1)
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
int32_t ObjUntyped::Table4e3b0c_FindEntryByKey0xc(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4121e0);
    int32_t eax;
    int32_t esi;
    uint32_t edx;

    eax = -1;
    edx = g_4e3b08;
    if (edx == 0) {
        goto	L_done;
    }
    if (arg_1 == -1) {
        goto	L_done;
    }
    eax = g_audioEntryTable;
    if (eax == -1) {
        goto	L_done;
    }
    esi = g_audioEntryCount;
    edx = 0;
    if (esi == 0) {
        goto	L_check_done;
    }
    do {
        if (((struct ArmyItem *)(eax))->field_0x00c == arg_1) {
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
int32_t Table4e3b0c_FindFreeEntry(void)
{
    uint32_t result = UINT32_MAX;
    uint32_t index;
    uint32_t limit;

    AM_TRACE(0x412220);
    if (g_4e3b08 != 0) {
        result = g_audioEntryTable;
        if (result != UINT32_MAX) {
            index = 0;
            limit = g_audioEntryCount;
            while (index < limit
                   && ((struct ObjE4 *)(uintptr_t)result)->field_0x008 != UINT32_MAX) {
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
int32_t ObjUntyped::Table4e3b0c_FindEntryByField28(void)
{
    int32_t arg_1 = (int32_t)this;
    struct SoundBufferRecord *rec;
    uint32_t index;
    uint32_t count;

    AM_TRACE(0x412260);
    if (g_4e3b08 == 0)
        return -1;
    if (arg_1 == 0)
        return -1;
    if (g_audioEntryTable == 0xffffffffu)
        return -1;

    rec = (struct SoundBufferRecord *)(uintptr_t)g_audioEntryTable;
    count = g_audioEntryCount;
    index = 0;
    if (count != 0) {
        do {
            if (rec->field_0x028 == arg_1)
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
uint32_t AM_FASTCALL Buf4e3b04_GetValueByKeyAndOffset(int32_t arg_1, int32_t arg_2)
{
    struct Rec4122a0Table *table;
    struct KeyValuePair *entry;
    uint32_t index;
    uint32_t count;
    uint32_t target;

    AM_TRACE(0x4122a0);
    if (g_4e3b08 == 0 || arg_1 == -1)
        return UINT32_MAX;

    table = (struct Rec4122a0Table *)(uintptr_t)g_4e3b04;
    index = 0;
    count = table->count;
    entry = table->entries;
    if (entry->key != (uint32_t)arg_1) {
        while (index < count) {
            ++index;
            ++entry;
            if (entry->key == (uint32_t)arg_1)
                break;
        }
    }
    if (entry->key != (uint32_t)arg_1)
        return UINT32_MAX;

    target = index + (uint32_t)arg_2;
    if (target > count)
        return UINT32_MAX;
    return table->entries[target].value;
}

/* 0x4122f0 */
uint32_t ObjUntyped::Table4e3b0c_HasEntryWithField28(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4122f0);
    uint32_t edx;
    edx = g_4e3b08;
    uint32_t eax;
    eax = 0;
    uint32_t edi;
    uint32_t esi;

    if (edx == 0) {
        return eax;
    }

    if (arg_1 == 0) {
        return eax;
    }

    edi = g_audioEntryCount;
    esi = g_audioEntryTable;
    edx = 0;

    if (edi <= 0) {
        goto	check_thresholds;
    }

    do {
        esi += 0x28;
        if (*(int32_t *)esi == arg_1) {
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
uint32_t AM_FASTCALL Table4e3b0c_SetEntryField44ByKey4(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x412340);
    if (g_4e3b08 != 0 && arg_1 != -1) {
        int32_t result = ((struct ObjUntyped *)(arg_1))->Table4e3b0c_FindEntryByKey4();
        if (result != -1) {
            struct NetConnection *obj = (struct NetConnection *)result;
            obj->field_0x044 = arg_2;
        }
    }
    return 0;
}

/* 0x412370 */
int32_t ObjUntyped::Table4e3b08_GetEntryField44ById(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x412370);
    int32_t esi;
    esi = -1;
    int32_t eax;
    eax = g_4e3b08;
    if (eax == 0) {
        goto	end;
    }
    if (arg_1 == -1) {
        goto	end;
    }
    eax = ((struct ObjUntyped *)(arg_1))->Table4e3b0c_FindEntryByKey4();
    if (eax == -1) {
        goto	end;
    }
    eax = ((struct Obj4490d0 *)eax)->field_0x044;
    if (eax == -1) {
        goto	end;
    }
    esi = eax;
end:
    return esi;
}

/* 0x4123a0 */
uint32_t fn_4123a0(void)
{
    AM_TRACE(0x4123a0);
    return g_4b2834;
}

/* 0x4123b0 */
uint32_t ObjUntyped::g_4b2834_Set_4123b0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4123b0);
    g_4b2834 = arg_1;
    return 0;
}

/* 0x4123c0 */
uint32_t Audio_ReturnVolume_4123c0(void)
{
    AM_TRACE(0x4123c0);
    return g_4b2838;
}

/* 0x4123d0 */
uint32_t ObjUntyped::Table4e3b0c_SetVolumeOnAllEntries(void)
{
    uint32_t arg_1 = (uint32_t)this;
    struct SoundBufferRecord *rec;
    uint32_t eax;
    int32_t count;
    int32_t index;

    AM_TRACE(0x4123d0);
    eax = g_4e3b08;
    g_4b2838 = arg_1;
    if (eax == 0)
        return eax;

    eax = g_audioEntryTable;
    if (eax == 0xffffffffu)
        return eax;

    count = (int32_t)g_audioEntryCount;
    if (count <= 0)
        return (uint32_t)count;

    rec = (struct SoundBufferRecord *)(uintptr_t)eax;
    index = 0;
    do {
        if (rec->field_0x00c != -1)
            Audio_SetVolumeFromPercent(rec->field_0x00c, (int32_t)arg_1, 0);
        rec++;
        index++;
        eax = g_audioEntryCount;
    } while (index < (int32_t)eax);

    return eax;
}

/* 0x412420 */
uint32_t AM_FASTCALL Audio_CreateStreamingBufferFromWave_Forward_412420(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
    AM_TRACE(0x412420);
    return Audio_CreateStreamingBufferFromWave(arg_1, arg_2, arg_3, arg_4);
}

/* 0x412440 */
uint32_t ObjUntyped::Audio_FreeTimerAndClearEntryById(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x412440);
    uint32_t esi = arg_1;
    ((struct ObjUntyped *)(esi))->Timer_FreeEntryById();
    return ((struct ObjUntyped *)(esi))->Table4d8108_ClearEntryById();
}

/* 0x412460 */
uint32_t ObjUntyped::Audio_ServiceEntryByIdFlags(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x412460);
    uint32_t edi;
    edi = (uint32_t)arg_1;
    uint16_t ax;
    uint32_t esi;

    if (edi == 0xffffffff) {
        goto	label_4124c9;
    }

    ax = (uint16_t)((struct ObjUntyped *)(edi))->Table4e3b0c_GetWord10ByKey0xc();
    esi = (uint32_t)ax;

    if ((esi & 0x80) == 0x80) {
        if ((esi & 0x8000) != 0x8000) {
            int32_t eax;
            eax = ((struct ObjUntyped *)(edi))->Table4e3b0c_FindEntryByKey0xc();
            if (eax != 0) {
                ((struct ObjUntyped *)(eax))->Audio_UpdateStreamingBuffer();
            }
        }
    }

    if ((esi & 0x4000) == 0x4000) {
        if ((esi & 0x8000) == 0x8000) {
            ((struct ObjUntyped *)(edi))->Audio_FreeTimerAndClearEntryById();
        }
    }

label_4124c9:
    return 0;
}

/* 0x4124d0 */
uint32_t Audio_ServiceStreamingEntries(void)
{
    AM_TRACE(0x4124d0);
    uint32_t ebx = g_audioEntryTable;
    uint32_t eax;
    uint16_t si;
    uint32_t ebp = 0;

    if (ebx == 0xffffffff) {
        return 0;
    }

    eax = g_audioEntryCount;
    if (eax == 0) {
        return 0;
    }

    do {
        uint32_t edi = ebx + 0xc;
        if (*(uint32_t *)edi != 0xffffffff) {
            uint32_t ecx = *(uint32_t *)edi;
            si = (uint16_t)((struct ObjUntyped *)(ecx))->Table4e3b0c_GetWord10ByKey0xc();
            uint32_t esi = (uint32_t)si;

            if (((si & 0x80) == 0x80) && ((si & 0x8000) != 0x8000)) {
                ((struct ObjUntyped *)(ebx))->Audio_UpdateStreamingBuffer();
            }

            if (((si & 0x4000) == 0x4000) && ((si & 0x8000) == 0x8000)) {
                ((struct ObjUntyped *)(ecx))->Audio_FreeTimerAndClearEntryById();
            }
        }
        ebx += 0x48;
        ebp++;
    } while (ebp < eax);

    return 0;
}

/* 0x412560 */
uint32_t ObjUntyped::Table4e3b0c_GetWord10ByKey0xc(void)
{
    uint32_t self_ = (uint32_t)this;
    AM_TRACE(0x412560);
    int32_t result = ((struct ObjUntyped *)(self_))->Table4e3b0c_FindEntryByKey0xc();
    if (result != -1) {
        return ((struct ObjE4 *)result)->x;
    }
    return 0;
}
