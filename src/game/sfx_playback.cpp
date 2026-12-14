#include <windows.h>
#include <math.h>
#include <dsound.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

/* 0x40f1c0 */
uint32_t ObjUntyped::Sfx_Init(void)
{
    uint32_t count = (uint32_t)this;
    struct SfxChannel *rec;
    uint32_t i;

    g_sfxChannelCapacity = count;
    g_sfxChannelPeak = 0;
    g_sfxChannelCount = 0;
    g_sfxNextHandle = 0x13880;
    g_sfxReady = 0;

    rec = (struct SfxChannel *)(uintptr_t)lib_malloc(count * (uint32_t)sizeof(*rec));
    g_sfxChannels = rec;
    if (rec == 0)
        return 1;

    for (i = 0; i < g_sfxChannelCapacity; ++i, ++rec) {
        rec->busy = 0;
        rec->sound_id = -1;
        rec->wave_slot = -1;
        rec->handle = -1;
        rec->flags = 0;
        rec->buffer_bytes = 0;
        rec->unused_0x24 = 0;
        rec->owned_heap_buffer = 0;
        rec->buffer = 0;
    }

    g_sfxIndex = 0;
    g_sfxArchiveFile = 0;
    return 0;
}

/* 0x40f250 */
void Sfx_Shutdown(void)
{

    if (g_sfxReady == 0) {
        return;
    }

    struct SfxChannel *rec = g_sfxChannels;
    if (rec != (struct SfxChannel *)(intptr_t)-1) {
        uint32_t i = 0;
        if (g_sfxChannelCapacity != 0) {
            do {
                if (rec->wave_slot != -1) {
                    ((struct ObjUntyped *)(rec->sound_id))->Sfx_FreeBySoundId();
                }
                rec++;
                i++;
            } while (i < g_sfxChannelCapacity);
        }
        if (g_sfxIndex != 0) {
            lib_free((void *)(uintptr_t)g_sfxIndex);
            g_sfxIndex = 0;
        }
    }

    lib_free(g_sfxChannels);
    g_sfxChannels = (struct SfxChannel *)(intptr_t)-1;

    uint32_t f = g_sfxArchiveFile;
    if (f != 0) {
        lib_fclose((int32_t)f);
        g_sfxArchiveFile = 0;
    }

    g_sfxReady = 0;
}

/* 0x40f2f0 */
uint32_t ObjUntyped::Sfx_OpenArchive(void)
{
    uint32_t archive_path = (uint32_t)this;
    uint32_t esi = archive_path;
    uint32_t edi = 0xffffffff;
    uint32_t eax;

    eax = lib_fopen(esi, (unsigned int)(s_rb));
    g_sfxArchiveFile = eax;
    if (eax != 0) {
        eax = lib_malloc(0x810);
        g_sfxIndex = eax;
        if (eax != 0) {
            eax = lib_fread(g_sfxIndex, 0x810, 1, g_sfxArchiveFile);
            if (eax == 1) {
                eax = Archive_FindOrAdd(g_sfxArchiveFile, (void *)(esi));
                edi = eax;
            } else {
                if (g_sfxArchiveFile != 0) {
                    lib_fclose(g_sfxArchiveFile);
                }
                g_sfxArchiveFile = 0;
                return 0xffffffff;
            }
        }
    }

    return edi;
}

/* 0x40f380 */
uint32_t Sfx_GetIndexCount(void)
{
    struct KeyValueBuffer *obj;

    obj = (struct KeyValueBuffer *)(uintptr_t)g_sfxIndex;
    if (obj != NULL) {
        return obj->entry_count;
    }
    return 0;
}

/* 0x40f390 */
int32_t AM_FASTCALL Sfx_CreateChannel(uint32_t archive_id, int32_t sound_id, uint32_t index_delta, uint32_t flags)
{
    struct SfxChannel * slot;
    slot = 0;
    struct AudioWave *wave;
    int32_t index;
    index = -1;
    IDirectSound *sound;
    struct {
        DWORD dwSize;
        DWORD dwFlags;
        DWORD dwBufferBytes;
        DWORD dwReserved;
        LPWAVEFORMATEX lpwfxFormat;
    } desc;
    void *audio;
    DWORD audio_bytes;
    uint32_t handle;
    uint32_t position;

    if (g_sfxReady == 0 || sound_id == -1 || g_sfxChannelCount == g_sfxChannelCapacity)
        goto	done;
    sound = (IDirectSound *)(uintptr_t)Audio_GetDirectSound();
    if (sound == 0)
        goto	done;
    handle = Sfx_GetIndexOffset(sound_id, index_delta);
    if (handle == 0xffffffff)
        goto	done;

    index = Wave_Load(sound_id, flags, archive_id, &handle);
    if (index == -1)
        goto	fail;
    slot = (struct SfxChannel *)(uintptr_t)Sfx_FindFree();
    if (slot == (struct SfxChannel *)(uintptr_t)-1)
        goto	fail;

    if (Wave_FindBySlot(index, &wave, &position) == 2) {
        index = -1;
        goto	done;
    }

    slot->sound_id = sound_id;
    slot->handle = g_sfxNextHandle;
    g_sfxNextHandle++;
    slot->wave_slot = index;
    slot->flags = (uint16_t)flags;
    slot->buffer_bytes = wave->data_size;

    desc.dwSize = sizeof(desc);
    desc.dwFlags = 0xe2;
    desc.dwBufferBytes = slot->buffer_bytes;
    desc.dwReserved = 0;
    desc.lpwfxFormat = &wave->format;

    if (IDirectSound_CreateSoundBuffer(sound, (LPCDSBUFFERDESC)&desc, &slot->buffer, NULL) != 0)
        goto	done;
    if (IDirectSoundBuffer_Lock(slot->buffer, 0, slot->buffer_bytes, &audio, &audio_bytes,
                                NULL, NULL, 0) != 0)
        goto	done;
    if (lib_fseek(wave->file, wave->data_offset, 0) != 0)
        goto	done;
    if (lib_fread((uint32_t)(uintptr_t)audio, 1, audio_bytes, wave->file) != audio_bytes)
        goto	done;
    if (IDirectSoundBuffer_Unlock(slot->buffer, audio, audio_bytes, NULL, 0) != 0)
        goto	fail;

    g_sfxChannelCount++;
    if (g_sfxChannelPeak < g_sfxChannelCount)
        g_sfxChannelPeak = g_sfxChannelCount;
    goto	done;

fail:
    if (slot == 0)
        return index;
    if (slot != (struct SfxChannel *)(uintptr_t)-1) {
        slot->wave_slot = -1;
        slot->handle = -1;
        slot->flags = 0;
        slot->buffer_bytes = 0;
        if (slot->buffer != 0 && IDirectSoundBuffer_Release(slot->buffer) != 0)
            goto	done;
    }
    if (index != -1)
        ((struct ObjUntyped *)(index))->Wave_Release();
    slot = 0;

done:
    if (slot != 0)
        index = slot->handle;
    return index;
}

/* 0x40f5b0 */
uint32_t Sfx_ReturnOne1(void)
{
    return 1;
}

/* 0x40f5c0 */
uint32_t Sfx_ReturnOne2(void)
{
    return 1;
}

/* 0x40f5d0 */
uint32_t ObjUntyped::Sfx_PlayBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    int32_t rec_addr;
    struct SfxChannel *rec;
    IDirectSoundBuffer *buf;
    const IDirectSoundBufferVtbl *vtable;
    int32_t level = 0;
    DWORD play_flags;

    if (g_sfxReady == 0 || sound_id == -1) {
        return 0;
    }

    rec_addr = ((struct ObjUntyped *)(sound_id))->Sfx_FindBySoundId();
    if (rec_addr == -1) {
        return 1;
    }

    rec = (struct SfxChannel *)(uintptr_t)rec_addr;
    buf = rec->buffer;
    vtable = buf->lpVtbl;
    vtable->SetCurrentPosition(buf, 0);

    if (g_sfxStartAudible != 0) {
        level = (int32_t)((struct ObjUntyped *)(AUDIO_CATEGORY_SFX))->Audio_GetCategoryVolume();
    }

    Audio_SetChannelVolumePercent(rec->handle, level, 0);

    play_flags = ((rec->flags & 0x0800u) == 0x0800u) ? 1u : 0u;
    vtable->Play(buf, 0, 0, play_flags);

    rec->flags |= 0x0100u;
    return 0;
}

/* 0x40f650 */
uint32_t ObjUntyped::Sfx_Play(void)
{
    int32_t handle = (int32_t)this;
    struct SfxChannel *record;
    struct IDirectSoundBuffer *buffer;
    uint32_t level;

    if (g_sfxReady == 0 || handle == -1)
        return 0;

    record = (struct SfxChannel *)(uintptr_t)((struct ObjUntyped *)(handle))->Sfx_Find();
    if ((int32_t)(uintptr_t)record == -1)
        return 1;

    buffer = record->buffer;
    IDirectSoundBuffer_SetCurrentPosition(buffer, 0);
    if (g_sfxStartAudible != 0)
        level = ((struct ObjUntyped *)(AUDIO_CATEGORY_SFX))->Audio_GetCategoryVolume();
    else
        level = (uint32_t)handle;
    Audio_SetChannelVolumePercent(record->handle, (int32_t)level, 0);
    IDirectSoundBuffer_Play(buffer, 0, 0, (record->flags & 0x800) != 0 ? 1 : 0);
    record->flags |= 0x100;
    return 0;
}

/* 0x40f6d0 */
uint32_t AM_FASTCALL Sfx_PlayByWaveSlot(int32_t wave_slot, uint32_t unused)
{
    struct SfxChannel *record;
    struct IDirectSoundBuffer *buffer;
    uint32_t level;

    (void)unused;
    if (g_sfxReady == 0 || wave_slot == -1)
        return 0;

    record = (struct SfxChannel *)(uintptr_t)((struct ObjUntyped *)(wave_slot))->Sfx_FindByWaveSlot();
    if ((int32_t)(uintptr_t)record == -1)
        return 1;

    buffer = record->buffer;
    IDirectSoundBuffer_SetCurrentPosition(buffer, 0);
    level = (g_sfxStartAudible != 0) ? ((struct ObjUntyped *)(AUDIO_CATEGORY_SFX))->Audio_GetCategoryVolume() : (uint32_t)wave_slot;
    Audio_SetChannelVolumePercent(record->handle, (int32_t)level, 0);
    IDirectSoundBuffer_Play(buffer, 0, 0,
                            (record->flags & 0x0800u) != 0 ? 1u : 0u);
    record->flags |= 0x0100u;
    return 0;
}

/* 0x40f750 */
uint32_t AM_FASTCALL Sfx_SetFlagBySoundId(int32_t sound_id, int32_t flag)
{

    uint32_t eax;
    eax = g_sfxReady;
    uint32_t esi;
    esi = 1;
    uint32_t edi;
    edi = flag;

    if (eax == 0) {
        goto	succeed;
    }

    if (sound_id == -1) {
        goto	succeed;
    }

    eax = ((struct ObjUntyped *)(sound_id))->Sfx_FindBySoundId();
    if (eax == (uint32_t)(-1)) {
        goto	copy_status;
    }

    if (edi == 0x200) {
        uint16_t cx;
        cx = *(uint16_t *)&((struct Sprite *)eax)->draw_or_sound_word;
        cx = (uint16_t)(cx & 0xfbff);
        cx |= 0x200;
        *(uint16_t *)&((struct Sprite *)eax)->draw_or_sound_word = cx;
        esi = 0;
        goto	return_status;
    }

    if (edi != 0x400) {
        goto	copy_status;
    }

    {
        uint16_t dx;
        dx = *(uint16_t *)&((struct Sprite *)eax)->draw_or_sound_word;
        dx = (uint16_t)(dx & 0xfdff);
        dx |= 0x400;
        *(uint16_t *)&((struct Sprite *)eax)->draw_or_sound_word = dx;
    }

succeed:
    esi = 0;

copy_status:
    eax = esi;

return_status:
    return eax;
}

/* 0x40f7c0 */
uint32_t ObjUntyped::Sfx_StopBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    uint32_t esi;
    uint32_t eax;

    eax = g_sfxReady;
    if (eax == 0) {
        esi = 0;
        goto	L_done;
    }
    if (sound_id == -1) {
        esi = 0;
        goto	L_done;
    }
    eax = ((struct ObjUntyped *)(sound_id))->Sfx_FindBySoundId();
    if (eax == (uint32_t)(-1)) {
        esi = 0;
        goto	L_done;
    }
    esi = ((struct ObjUntyped *)(*(struct IDirectSoundBuffer **)(void *)eax))->DSBuffer_StopIfNonNull();
    if (esi == 0) {
        esi = 0;
        goto	L_done;
    }
    esi = 1;
L_done:
    return esi;
}

/* 0x40f7f0 */
uint32_t ObjUntyped::Sfx_Stop(void)
{
    int32_t handle = (int32_t)this;
    uint32_t result = 1;
    if (g_sfxReady == 0) {
        result = 0;
    } else if (handle == -1) {
        result = 0;
    } else {
        int32_t tmp = ((struct ObjUntyped *)(handle))->Sfx_Find();
        if (tmp == -1) {
            result = 0;
        } else {
            uint32_t tmp2 = ((struct ObjUntyped *)((void *)((struct NetConnection *)tmp)->receive_ring_index))->DSBuffer_StopIfNonNull();
            if (tmp2 == 0) {
                result = 0;
            }
        }
    }
    return result;
}

/* 0x40f820 */
uint32_t ObjUntyped::Sfx_StopAndClearLoopBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    int32_t rec_addr;
    struct SfxChannel *rec;
    uint16_t flags;
    uint32_t mask;

    if (g_sfxReady == 0 || sound_id == -1)
        return 0;

    rec_addr = ((struct ObjUntyped *)(sound_id))->Sfx_FindBySoundId();
    if (rec_addr == -1)
        return 1;

    rec = (struct SfxChannel *)(uintptr_t)rec_addr;
    if ((rec->flags & 0x0100u) == 0x0100u) {
        if (((struct ObjUntyped *)(rec->buffer))->DSBuffer_StopIfNonNull() != 0)
            return 1;
    }

    flags = rec->flags;
    mask = 0x0001u;
    if ((flags & 0x0800u) == 0x0800u)
        mask = 0x0801u;
    rec->flags = (uint16_t)(flags & ~mask);
    return 0;
}

/* 0x40f890 */
int32_t ObjUntyped::Sfx_FreeBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    int32_t rec_addr;
    rec_addr = -1;
    struct SfxChannel * rec;
    rec = NULL;
    int32_t result;
    result = 0;

    if (g_sfxReady != 0 && sound_id != -1) {
        rec_addr = ((struct ObjUntyped *)(sound_id))->Sfx_FindBySoundId();
        if (rec_addr != -1) {
            void *buf;

            rec = (struct SfxChannel *)(uintptr_t)rec_addr;
            buf = rec->owned_heap_buffer;
            rec->busy = 1;
            if (buf != NULL) {
                lib_free(buf);
            }
            if (rec->buffer != NULL) {
                uint32_t refcnt;
                refcnt = IDirectSoundBuffer_Release(rec->buffer);
                if (refcnt != 0) {
                    result = (int32_t)refcnt;
                    goto	done;
                }
            }
            Audio_RemoveActiveSoundAndWave(rec->handle, (uint32_t)rec->wave_slot);
            rec->sound_id = -1;
            rec->wave_slot = -1;
            rec->handle = -1;
            rec->flags = 0;
            rec->buffer_bytes = 0;
            rec->unused_0x24 = 0;
            rec->owned_heap_buffer = NULL;
            rec->buffer = NULL;
            g_sfxChannelCount--;
        }
    }

done:
    if (rec_addr != -1) {
        rec->busy = 0;
    }

    return result;
}

/* 0x40f920 */
int32_t ObjUntyped::Sfx_Free(void)
{
    int32_t handle = (int32_t)this;
    int32_t record_address = -1;
    struct SfxChannel *record;

    if (g_sfxReady != 0 && handle != -1) {
        record_address = ((struct ObjUntyped *)(handle))->Sfx_Find();
        if (record_address != -1) {
            record = (struct SfxChannel *)(uintptr_t)(uint32_t)record_address;
            void *allocation = record->owned_heap_buffer;
            record->busy = 1;

            if (allocation != 0)
                lib_free(allocation);

            if (record->buffer != 0) {
                struct release_vtable {
                    void *slots[2];
                    uint32_t (*release)(void *, void *);
                } *vtable = *(struct release_vtable **)(uintptr_t)(uint32_t)record->buffer;
                uint32_t result = (((struct ObjUntyped *)(vtable))->*am_pmf_at((const void *)(vtable->release), (uint32_t (ObjUntyped::**)(void *))0))((void *)(uintptr_t)(uint32_t)record->buffer);
                if (result != 0) {
                    record->busy = 0;
                    return (int32_t)result;
                }
            }

            ((struct ObjUntyped *)((uint32_t)record->wave_slot))->Wave_Release();
            record->sound_id = -1;
            record->wave_slot = -1;
            record->handle = -1;
            record->flags = 0;
            record->buffer_bytes = 0;
            record->unused_0x24 = 0;
            record->owned_heap_buffer = 0;
            record->buffer = 0;
            g_sfxChannelCount--;
        }
    }

    if (record_address != -1)
        ((struct NetConnection *)(uintptr_t)(uint32_t)record_address)->linked_record = 0;
    return 0;
}

/* 0x40f9b0 */
int32_t AM_FASTCALL Sfx_FreeByWaveSlot(int32_t wave_slot, uint32_t unused_edx)
{
    int32_t rec_addr;
    rec_addr = -1;
    int32_t result;
    result = 0;
    struct SfxChannel *rec;
    void *buffer;

    (void)unused_edx;

    if (g_sfxReady != 0 && wave_slot != -1) {
        rec_addr = ((struct ObjUntyped *)(wave_slot))->Sfx_FindByWaveSlot();
        if (rec_addr != -1) {
            rec = (struct SfxChannel *)(uintptr_t)(uint32_t)rec_addr;
            buffer = rec->owned_heap_buffer;
            rec->busy = 1;
            if (buffer != NULL)
                lib_free(buffer);
            if (rec->buffer != NULL) {
                uint32_t release_result;
                release_result = IDirectSoundBuffer_Release(rec->buffer);
                if (release_result != 0) {
                    result = (int32_t)release_result;
                    goto	done;
                }
            }
            ((struct ObjUntyped *)(rec->handle))->Wave_Release();
            rec->wave_slot = -1;
            rec->handle = -1;
            rec->flags = 0;
            rec->buffer_bytes = 0;
            rec->unused_0x24 = 0;
            rec->owned_heap_buffer = NULL;
            rec->buffer = NULL;
            g_sfxChannelCount--;
        }
    }

done:
    if (rec_addr != -1)
        rec->busy = 0;
    return result;
}

/* 0x40fa40 */
uint32_t ObjUntyped::Sfx_FreeIfFinished(void)
{
    int32_t handle = (int32_t)this;
    int32_t buffer_status = handle;

    if (g_sfxReady != 0 && handle != -1) {
        int32_t record_address = ((struct ObjUntyped *)(handle))->Sfx_Find();
        if (record_address != -1) {
            struct NetConnection *record = (struct NetConnection *)(uintptr_t)record_address;
            uint16_t flags = *(uint16_t *)(void *)&record->header_height_word;
            if ((flags & 0x4000U) == 0x4000U &&
                (flags & 0x0100U) == 0x0100U) {
                void *interface_object = (void *)(uintptr_t)record->receive_ring_index;
                struct submit_vtable {
                    void *slots[9];
                    uint32_t (*submit)(void *, void *, int32_t *);
                };
                struct submit_vtable *vtable =
                    *(struct submit_vtable **)interface_object;
                uint32_t result = (((struct ObjUntyped *)(vtable))->*am_pmf_at((const void *)(vtable->submit), (uint32_t (ObjUntyped::**)(void *, int32_t *))0))(interface_object, &buffer_status);
                if (result == 0 && buffer_status != 1) {
                    ((struct ObjUntyped *)(handle))->Sfx_Free();
                    ((struct ObjUntyped *)(handle))->Audio_RemoveActiveSound();
                }
            }
        }
    }
    return 0;
}

/* 0x40fab0 */
uint32_t Sfx_FreeFinished(void)
{

    if (g_sfxReady == 0) {
        return 0;
    }

    struct SfxChannel *recs = g_sfxChannels;
    if ((uintptr_t)recs == 0xffffffffu) {
        return 0xffffffffu;
    }

    if ((int32_t)g_sfxChannelCapacity <= 0) {
        return (uint32_t)(uintptr_t)recs;
    }

    int32_t i = 0;
    struct SfxChannel *rec = recs;
    uint32_t count;

    do {
        if (rec->handle != -1) {
            uint16_t flags = rec->flags;
            if ((flags & 0x4000u) == 0x4000u && (flags & 0x0100u) == 0x0100u) {
                DWORD status = 0;
                if (IDirectSoundBuffer_GetStatus(rec->buffer, &status) == DS_OK &&
                    status != DSBSTATUS_PLAYING) {
                    ((struct ObjUntyped *)(rec->handle))->Sfx_Free();
                    ((struct ObjUntyped *)(rec->handle))->Audio_RemoveActiveSound();
                }
            }
        }
        count = g_sfxChannelCapacity;
        rec++;
        i++;
    } while (i < (int32_t)count);

    return count;
}

/* 0x40fb40 */
uint32_t ObjUntyped::Sfx_CloseArchive(void)
{
    uint32_t archive_id = (uint32_t)this;
    if (g_sfxReady != 0) {
        ((struct ObjUntyped *)(archive_id))->Archive_Close();
        if (g_sfxIndex != 0) {
            lib_free((void *)g_sfxIndex);
            g_sfxIndex = 0;
        }
    }
    return 0;
}

/* 0x40fb70 */
int32_t ObjUntyped::Sfx_GetFrequencyBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    int32_t eax;
    unsigned long slot;

    eax = g_sfxReady;
    if (eax == 0) {
        return 0;
    }
    if (sound_id == -1) {
        return 0;
    }
    eax = ((struct ObjUntyped *)(sound_id))->Sfx_FindBySoundId();
    if (eax == -1) {
        return 0;
    }
    eax = DSBuffer_GetFrequency((struct IDirectSoundBuffer *)((void *)((struct NetConnection *)eax)->receive_ring_index), &slot);
    if (eax != 0) {
        return 0;
    }
    return (int32_t)slot;
}

/* 0x40fbb0 */
uint32_t AM_FASTCALL Sfx_SetFrequencyBySoundId(int32_t sound_id, uint32_t frequency)
{
    uint32_t eax = g_sfxReady;
    uint32_t esi = 1;
    uint32_t edi = frequency;

    if (eax == 0) {
        return 0;
    }

    if (sound_id == -1) {
        return 0;
    }

    eax = ((struct ObjUntyped *)(sound_id))->Sfx_FindBySoundId();
    if (eax == -1) {
        return 1;
    }

    eax = DSBuffer_SetFrequency((struct IDirectSoundBuffer *)((void *)((struct NetConnection *)(void *)eax)->receive_ring_index), edi);
    if (eax != 0) {
        return 1;
    }

    esi = 0;
    return esi;
}

/* 0x40fbf0 */
int32_t ObjUntyped::Sfx_GetVolumeBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    int32_t eax;
    long slot;
    int32_t ecx = sound_id;

    eax = g_sfxReady;
    if (eax == 0) {
        return 0;
    }
    if (ecx == -1) {
        return 0;
    }
    eax = ((struct ObjUntyped *)(ecx))->Sfx_FindBySoundId();
    if (eax == -1) {
        return 0;
    }
    eax = DSBuffer_GetVolume((struct IDirectSoundBuffer *)((void *)((struct NetConnection *)eax)->send_ring_index), &slot);
    if (eax != 0) {
        return 0;
    }
    return (int32_t)slot;
}

/* 0x40fc30 */
uint32_t AM_FASTCALL Sfx_SetVolume(int32_t handle, uint32_t volume)
{
    uint32_t eax;
    eax = g_sfxReady;
    uint32_t esi;
    esi = 1;
    uint32_t edi;
    edi = volume;

    if (eax == 0) {
        esi = 0;
        goto	done;
    }

    if (handle == -1) {
        esi = 0;
        goto	done;
    }

    eax = ((struct ObjUntyped *)(handle))->Sfx_Find();
    if (eax == -1) {
        goto	done;
    }

    eax = DSBuffer_SetVolume((struct IDirectSoundBuffer *)((void *)((struct Sarge *)(void *)eax)->previous_cell), edi);
    if (eax == 0) {
        esi = 0;
    }

done:
    return esi;
}

/* 0x40fc70 */
int32_t ObjUntyped::Sfx_GetPanBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    int32_t eax;
    long slot;

    eax = g_sfxReady;
    if (eax == 0) {
        return 0;
    }
    if (sound_id == -1) {
        return 0;
    }
    eax = ((struct ObjUntyped *)(sound_id))->Sfx_FindBySoundId();
    if (eax == -1) {
        return 0;
    }
    eax = DSBuffer_GetPan((struct IDirectSoundBuffer *)((void *)((struct NetConnection *)eax)->receive_ring_index), &slot);
    if (eax != 0) {
        return 0;
    }
    return (int32_t)slot;
}

/* 0x40fcb0 */
uint32_t AM_FASTCALL Sfx_SetPanBySoundId(int32_t sound_id, uint32_t pan)
{
    uint32_t eax = g_sfxReady;
    uint32_t esi = 1;
    uint32_t edi = pan;

    if (eax == 0) {
        return 0;
    }

    if (sound_id == -1) {
        return 0;
    }

    eax = ((struct ObjUntyped *)(sound_id))->Sfx_FindBySoundId();
    if (eax == -1) {
        return 1;
    }

    eax = DSBuffer_SetPan((struct IDirectSoundBuffer *)((void *)((struct NetConnection *)(void *)eax)->receive_ring_index), edi);
    if (eax != 0) {
        return 1;
    }

    return 0;
}

/* 0x40fcf0 */
int32_t ObjUntyped::Sfx_FindBySoundId(void)
{
    int32_t id = (int32_t)this;
    if (g_sfxReady != 0 && id != -1) {
        struct SfxChannel *rec = g_sfxChannels;
        uint32_t i = 0;
        while (i < g_sfxChannelCapacity && rec->sound_id != id) {
            i++;
            rec++;
        }
        if (i < g_sfxChannelCapacity)
            return (int32_t)(uintptr_t)rec;
    }
    return -1;
}

/* 0x40fd30 */
int32_t ObjUntyped::Sfx_Find(void)
{
    int32_t handle = (int32_t)this;
    uint32_t count;
    uint32_t index = 0;
    struct SfxChannel *record;

    if (g_sfxReady == 0 || handle == -1)
        return -1;

    count = g_sfxChannelCapacity;
    record = (struct SfxChannel *)(uintptr_t)g_fileTableEntries;
    while (index < count && record->handle != (uint32_t)handle) {
        ++index;
        ++record;
    }

    if (index < count)
        return (int32_t)(uintptr_t)record;
    return -1;
}

/* 0x40fd70 */
int32_t ObjUntyped::Sfx_FindByWaveSlot(void)
{
    int32_t id = (int32_t)this;
    if (g_sfxReady != 0 && id != -1) {
        struct SfxChannel *rec = g_sfxChannels;
        uint32_t count = g_sfxChannelCapacity;
        uint32_t i = 0;
        while (i < count && rec->wave_slot != id) {
            i++;
            rec++;
        }
        if (i < count) {
            return (int32_t)(uintptr_t)rec;
        }
    }
    return -1;
}

/* 0x40fdb0 */
uint32_t ObjUntyped::Sfx_HasWave(void)
{
    uint32_t handle = (uint32_t)this;
    int32_t result = ((struct ObjUntyped *)(handle))->Sfx_Find();
    if (result == -1) {
        return 0;
    }
    uint32_t ecx = ((struct NetConnection *)result)->send_ring_index;
    return ((struct ObjUntyped *)(ecx))->Wave_SlotLoaded();
}

/* 0x40fdd0 */
uint32_t ObjUntyped::Sfx_IsPlaying(void)
{
    uint32_t handle = (uint32_t)this;

    int32_t result = ((struct ObjUntyped *)((int32_t)handle))->Sfx_Find();
    if (result == -1) {
        return 0;
    }

    struct SfxChannel *record = (struct SfxChannel *)(uintptr_t)result;
    if (!((struct ObjUntyped *)((uint32_t)record->wave_slot))->Wave_SlotLoaded()) {
        return 0;
    }

    uint16_t flags = *(const volatile uint16_t *)&record->flags;
    if (!(flags & 0x100u)) {
        return 0;
    }

    DWORD status = handle;
    return IDirectSoundBuffer_GetStatus(record->buffer, &status) == DS_OK &&
           status == DSBSTATUS_PLAYING;
}

/* 0x40fe20 */
int32_t Sfx_FindFree(void)
{
    struct SfxChannel *rec;
    uint32_t count;
    uint32_t i;

    if (g_sfxReady == 0)
        return -1;

    count = g_sfxChannelCapacity;
    rec = g_sfxChannels;
    i = 0;
    while (i < count && rec->handle != -1) {
        i++;
        rec++;
    }
    if (i == count)
        return -1;
    return (int32_t)(uintptr_t)rec;
}

/* 0x40fe60 */
uint32_t AM_FASTCALL Sfx_GetIndexOffset(int32_t sound_id, int32_t index_delta)
{
    uint32_t eax;
    eax = g_sfxReady;
    if (eax == 0) {
        return 0;
    }
    if (sound_id == -1) {
        return 0;
    }
    int32_t * ebp;
    ebp = (int32_t *)g_sfxIndex;
    eax = 0xffffffff;
    int32_t esi;
    esi = 0;
    int32_t ebx;
    ebx = ebp[1];
    int32_t * edi;
    edi = &ebp[2];
    if (ebp[2] == sound_id) {
        goto	check_final;
    }
    while (1) {
        if ((uint32_t)esi >= (uint32_t)ebx) {
            goto	check_final;
        }
        edi += 2;
        esi++;
        if (*edi == sound_id) {
            break;
        }
    }
check_final:
    if (ebp[2 + esi * 2] == sound_id) {
        int32_t ecx;
        ecx = esi + index_delta;
        if ((uint32_t)ecx < (uint32_t)ebx) {
            eax = ebp[3 + ecx * 2];
        }
    }
    return eax;
}

/* 0x40fec0 */
uint32_t ObjUntyped::Sfx_SetStartAudible(void)
{
    uint32_t audible = (uint32_t)this;
    g_sfxStartAudible = audible;
    return audible;
}

/* 0x40fed0 */
uint32_t Sfx_IsStartAudible(void)
{
    return g_sfxStartAudible;
}

/* 0x40fee0 */
uint32_t Sfx_ToggleStartAudible(void)
{
    g_sfxStartAudible ^= 1;
    return 0;
}

/* 0x40fef0 */
uint32_t Sfx_GetVolume(void)
{
    return g_sfxVolume;
}

/* 0x40ff00 */
uint32_t ObjUntyped::Sfx_SetCategoryVolume(void)
{
    uint32_t volume = (uint32_t)this;
    uint32_t eax;
    eax = g_sfxReady;
    uint32_t ebx;
    ebx = volume;
    uint32_t edi;
    uint32_t esi;

    g_sfxVolume = ebx;

    if (eax == 0) {
        goto	end;
    }

    eax = g_fileTableEntries;
    if (eax == 0xffffffff) {
        goto	end;
    }

    esi = eax + 4;
    eax = g_sfxChannelCapacity;
    if ((int32_t)eax <= 0) {
        goto	end;
    }

    for (edi = 0; edi < eax; edi++) {
        uint32_t val;
        val = *(uint32_t *)esi;
        if (val != 0xffffffff) {
            Audio_SetChannelVolumePercent((int32_t)val, (int32_t)ebx, 0);
        }
        esi += 0x28;
    }

end:
    return 0;
}

/* 0x40ff50 */
uint32_t Sfx_GetChannels(void)
{
    uint32_t v0;
    uint32_t v1;
    v0 = g_sfxReady;
    if (v0 == 0) {
        goto	done;
    }
    v1 = g_fileTableEntries;
    done:;
    return v1;
}
