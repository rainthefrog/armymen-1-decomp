#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

/* 0x4688a0 */
void ObjUntyped::Audio_StartOrStopSwitch(void)
{
    int32_t selector = (int32_t)this;
    switch (selector) {
    case 2:
        ((struct ObjUntyped *)(1))->Audio_SetProgressSoundStopped();
        ((struct ObjUntyped *)(0))->Audio_ToggleCampaignSound();
        break;
    case 3:
        ((struct ObjUntyped *)(1))->Audio_ToggleCampaignSound();
        ((struct ObjUntyped *)(0))->Audio_ToggleFixedSound();
        break;
    case 7:
    case 9:
        ((struct ObjUntyped *)(0))->Audio_ToggleFixedSound();
        break;
    default:
        break;
    }
}

/* 0x468910 */
uint32_t ObjUntyped::Voice_Init(void)
{
    uint32_t count = (uint32_t)this;

    g_voiceChannelCapacity = count;
    g_voiceChannelPeak = 0;
    g_voiceChannelCount = 0;
    g_unusedVoiceWord2 = 0;
    g_voiceNextSerial = 0x320;
    g_voiceTextCount = 0;
    g_unusedVoiceWord1 = 0;
    g_unusedVoiceWord3 = 0;
    g_voiceReady = 0;
    g_voiceTextsLoaded = 0;

    uint32_t allocation = lib_malloc(count * (uint32_t)sizeof(struct VoiceChannel));
    g_voiceChannels = allocation;
    if (allocation == 0) {
        return 1;
    }

    struct VoiceChannel *entry = (struct VoiceChannel *)(uintptr_t)allocation;
    for (uint32_t i = 0; i < g_voiceChannelCapacity; ++i, ++entry) {
        entry->busy = 0;
        entry->sound_id = -1;
        entry->serial = UINT32_MAX;
        entry->handle = -1;
        entry->flags = 0;
        entry->format = NULL;
        entry->data_offset = 0;
        entry->read_offset = 0;
        entry->data_size = 0;
        entry->timer_id = 0;
        entry->buffer_bytes = 0;
        entry->segment_bytes = 0;
        entry->write_offset = 0;
        entry->last_play_cursor = 0;
        entry->bytes_played = 0;
        entry->tail_bytes = 0;
        entry->chain_next = -1;
    }

    g_voiceIndex = 0;
    g_voiceArchiveFile = 0;
    Voice_LoadTexts();
    return 0;
}

/* 0x4689e0 */
void Voice_Shutdown(void)
{
    struct VoiceChannel *entry;
    uint32_t i;

    g_unusedVoiceWord1 = 0;
    g_unusedVoiceWord3 = 0;

    if (g_voiceChannels != 0xffffffffu) {
        entry = (struct VoiceChannel *)(uintptr_t)g_voiceChannels;
        for (i = 0; i < g_voiceChannelCapacity; i++, entry++) {
            if (entry->serial != 0xffffffffu) {
                ((struct ObjUntyped *)(entry->handle))->Voice_Free();
                ((struct ObjUntyped *)(entry->handle))->Audio_RemoveActiveSound();
            }
        }
        if (g_voiceChannels != 0) {
            lib_free((void *)(uintptr_t)g_voiceChannels);
            g_voiceChannels = 0xffffffffu;
        }
    }

    if (g_voiceIndex != 0) {
        lib_free((void *)(uintptr_t)g_voiceIndex);
        g_voiceIndex = 0;
    }
    if (g_voiceArchiveFile != 0) {
        lib_fclose((int32_t)g_voiceArchiveFile);
        g_voiceArchiveFile = 0;
    }
    g_voiceReady = 0;
}

/* 0x468a90 */
uint32_t ObjUntyped::Voice_OpenArchive(void)
{
    uint32_t archive_path = (uint32_t)this;
    uint32_t esi = 0xffffffff;
    uint32_t file;
    uint32_t buffer;
    uint32_t bytes_read;

    if (g_voiceArchiveFile == 0) {
        file = lib_fopen(archive_path, (uint32_t)(uintptr_t)s_rb);
        g_voiceArchiveFile = file;
        if (file != 0) {
            if (g_voiceIndex != 0) {
                lib_free((void *)(uintptr_t)g_voiceIndex);
                g_voiceIndex = 0;
            }
            buffer = lib_malloc(0x810);
            g_voiceIndex = buffer;
            if (buffer != 0) {
                bytes_read = lib_fread(buffer, 0x810, 1, g_voiceArchiveFile);
                if (bytes_read != 1) {
                    if (g_voiceArchiveFile != 0) {
                        lib_fclose((int32_t)g_voiceArchiveFile);
                    }
                    g_voiceArchiveFile = 0;
                }
                esi = Archive_FindOrAdd(g_voiceArchiveFile, (void *)(uintptr_t)archive_path);
            }
        }
    }
    return esi;
}

/* 0x468b40 */
uint32_t Voice_GetIndexCount(void)
{
    struct FirstFileBlock *obj;

    obj = (struct FirstFileBlock *)(uintptr_t)g_voiceIndex;
    if (obj != NULL) {
        return obj->entry_count;
    }
    return 0;
}

#define VOICE_CREATE_CHANNEL_BUFFER_FLAGS 0x100e0
#define VOICE_CREATE_CHANNEL_DESC_SIZE 0x14

/* 0x468b50 */
int32_t AM_FASTCALL Voice_CreateChannel(uint32_t wave_data, int32_t sound_id, uint32_t table_key, uint32_t flags)
{
    int32_t result;
    result = -1;
    struct VoiceChannel * slot;
    slot = 0;
    IDirectSound *ds;
    int32_t key;
    struct AudioWave *rec;
    uint32_t index;
    DSBUFFERDESC desc;
    LPVOID ptr1;
    DWORD bytes1;
    LPVOID ptr2;
    DWORD bytes2;
    uint32_t sixth;

    if (g_voiceReady == 0 || sound_id == -1) {
        return -1;
    }
    if (g_voiceChannelCount == g_voiceChannelCapacity) {
        goto	done;
    }
    ds = (IDirectSound *)Audio_GetDirectSound();
    if (ds == 0) {
        goto	done;
    }
    key = (int32_t)Voice_GetIndexOffset(sound_id, (int32_t)table_key);
    if (key == -1) {
        goto	done;
    }
    result = (int32_t)Wave_Load((uint32_t)sound_id, flags, wave_data, &key);
    if (result == -1) {
        goto	fail;
    }
    slot = (struct VoiceChannel *)Voice_FindFree();
    if (slot == (struct VoiceChannel *)-1) {
        goto	fail;
    }
    if (Wave_FindBySlot(result, &rec, &index) == 2 || rec == (struct AudioWave *)-1) {
        goto	fail;
    }
    slot->sound_id = sound_id;
    slot->serial = g_voiceNextSerial;
    g_voiceNextSerial++;
    slot->handle = result;
    slot->flags = (uint16_t)flags;
    slot->data_offset = rec->data_offset;
    slot->read_offset = rec->data_offset;
    slot->data_size = (int32_t)rec->data_size;
    slot->format = &rec->format;
    sixth = rec->format.nAvgBytesPerSec * 120 / 100 / 6;
    slot->segment_bytes = (int32_t)sixth;
    slot->buffer_bytes = sixth * 6;
    desc.dwSize = VOICE_CREATE_CHANNEL_DESC_SIZE;
    desc.dwFlags = VOICE_CREATE_CHANNEL_BUFFER_FLAGS;
    desc.dwBufferBytes = slot->buffer_bytes;
    desc.dwReserved = 0;
    desc.lpwfxFormat = slot->format;
    if (IDirectSound_CreateSoundBuffer(ds, &desc, &slot->buffer, 0) != 0) {
        goto	fail;
    }
    slot->flags &= 0xffbf;
    slot->tail_bytes = 0;
    slot->write_offset = 0;
    slot->last_play_cursor = 0;
    slot->bytes_played = 0;
    if (IDirectSoundBuffer_Lock(slot->buffer, 0, slot->buffer_bytes, &ptr1, &bytes1, &ptr2,
                                &bytes2, 0) != 0) {
        goto	fail;
    }
    if (bytes1 != 0 && Voice_ReadFromStart((struct VoiceChannel *)((int32_t)slot), (void *)((int32_t)ptr1), bytes1) != 0) {
        IDirectSoundBuffer_Unlock(slot->buffer, ptr1, bytes1, ptr2, 0);
        goto	fail;
    }
    if (IDirectSoundBuffer_Unlock(slot->buffer, ptr1, bytes1, ptr2, 0) != 0) {
        goto	fail;
    }
    slot->flags &= 0x7fff;
    g_voiceChannelCount++;
    if (g_voiceChannelPeak < g_voiceChannelCount) {
        g_voiceChannelPeak = g_voiceChannelCount;
    }
    goto	done;

fail:
    if (slot == 0) {
        return result;
    }
    if (slot != (struct VoiceChannel *)-1) {
        slot->serial = (uint32_t)-1;
        slot->handle = -1;
        slot->flags = 0;
        slot->format = 0;
        if (slot->buffer != 0 && IDirectSoundBuffer_Release(slot->buffer) != 0) {
            goto	done;
        }
    }
    if (result != -1) {
        ((struct ObjUntyped *)((uint32_t)result))->Wave_Release();
    }
    slot = 0;
done:
    if (slot != 0) {
        result = slot->handle;
    }
    return result;
}

/* 0x468dc0 */
uint32_t Voice_ReturnOne1(void)
{
    return 1;
}

/* 0x468dd0 */
uint32_t Voice_ReturnOne2(void)
{
    return 1;
}

/* 0x468de0 */
int32_t ObjUntyped::Voice_PrimeBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    struct VoiceChannel *rec;
    struct AudioWave *entry;
    uint32_t index;
    LPVOID audio_ptr1;
    DWORD audio_bytes1;
    LPVOID audio_ptr2;
    DWORD audio_bytes2;
    HRESULT result;

    if (g_voiceReady == 0 || sound_id == -1) {
        return 0;
    }

    rec = (struct VoiceChannel *)((struct ObjUntyped *)(sound_id))->Voice_FindBySoundId();
    if (rec == (struct VoiceChannel *)(uintptr_t)-1) {
        return 1;
    }

    if ((rec->flags & 0x2000) == 0x2000) {
        return 0;
    }

    if (Wave_FindBySlot(rec->handle, &entry, &index) == 2) {
        return 1;
    }
    if (entry == (struct AudioWave *)(uintptr_t)-1) {
        return 1;
    }

    rec->flags &= 0xffbf;
    rec->tail_bytes = 0;
    rec->write_offset = 0;
    rec->last_play_cursor = 0;
    rec->bytes_played = 0;

    result = IDirectSoundBuffer_Lock(
        rec->buffer,
        0,
        rec->buffer_bytes,
        &audio_ptr1,
        &audio_bytes1,
        &audio_ptr2,
        &audio_bytes2,
        0
    );
    if (result != 0) {
        return (int32_t)result;
    }

    rec->read_offset = rec->data_offset;

    if (audio_bytes1 != 0 && Voice_ReadFromStart(rec, audio_ptr1, audio_bytes1) != 0) {
        return (int32_t)IDirectSoundBuffer_Unlock(
            rec->buffer,
            audio_ptr1,
            audio_bytes1,
            audio_ptr2,
            0
        );
    }

    result = IDirectSoundBuffer_Unlock(
        rec->buffer,
        audio_ptr1,
        audio_bytes1,
        audio_ptr2,
        0
    );
    if (result != 0) {
        return (int32_t)result;
    }

    rec->flags = (uint16_t)((rec->flags & 0x5fff) | 0x2000);
    return 0;
}

/* 0x468f10 */
int32_t ObjUntyped::Voice_Prime(void)
{
    int32_t event_id = (int32_t)this;
    int32_t rec_addr;
    struct VoiceChannel *rec;
    struct AudioWave *entry;
    uint32_t idx;
    LPVOID pvAudioPtr1;
    DWORD dwAudioBytes1;
    LPVOID pvAudioPtr2;
    DWORD dwAudioBytes2;
    HRESULT hr;

    if (g_voiceReady == 0 || event_id == -1) {
        return 0;
    }

    rec_addr = ((struct ObjUntyped *)(event_id))->Voice_Find();
    if (rec_addr == -1) {
        return 1;
    }

    rec = (struct VoiceChannel *)rec_addr;
    if ((rec->flags & 0x2000) == 0x2000) {
        return 0;
    }

    if (Wave_FindBySlot(event_id, &entry, &idx) == 2) {
        return 1;
    }
    if ((int32_t)entry == -1) {
        return 1;
    }

    rec->flags &= 0xffbf;
    rec->tail_bytes = 0;
    rec->write_offset = 0;
    rec->last_play_cursor = 0;
    rec->bytes_played = 0;

    hr = IDirectSoundBuffer_Lock(
        rec->buffer,
        0,
        rec->buffer_bytes,
        &pvAudioPtr1,
        &dwAudioBytes1,
        &pvAudioPtr2,
        &dwAudioBytes2,
        0
    );
    if (hr != 0) {
        return (int32_t)hr;
    }

    rec->read_offset = rec->data_offset;

    if (dwAudioBytes1 != 0) {
        if (Voice_ReadFromStart((struct VoiceChannel *)((int32_t)rec), (void *)((int32_t)pvAudioPtr1), dwAudioBytes1) != 0) {
            return (int32_t)IDirectSoundBuffer_Unlock(
                rec->buffer,
                pvAudioPtr1,
                dwAudioBytes1,
                pvAudioPtr2,
                0
            );
        }
    }

    hr = IDirectSoundBuffer_Unlock(
        rec->buffer,
        pvAudioPtr1,
        dwAudioBytes1,
        pvAudioPtr2,
        0
    );
    if (hr != 0) {
        return (int32_t)hr;
    }

    rec->flags = (uint16_t)((rec->flags & 0x5fff) | 0x2000);
    return 0;
}

/* 0x469040 */
uint32_t ObjUntyped::Voice_Start(void)
{
    int32_t event_id = (int32_t)this;
    int32_t rec_addr;
    struct VoiceChannel *rec;
    int32_t entry_addr;
    uint32_t idx;
    struct AudioWave *entry;
    IDirectSoundBuffer *buf;
    const IDirectSoundBufferVtbl *vtable;
    int32_t level;
    MMRESULT timer_id;

    if (g_voiceReady == 0 || event_id == -1)
        return 0;

    rec_addr = ((struct ObjUntyped *)(event_id))->Voice_Find();
    if (rec_addr == -1)
        return 1;
    rec = (struct VoiceChannel *)rec_addr;

    if (Wave_FindBySlot(event_id, (struct AudioWave ** )(&entry_addr), &idx) == 2 || entry_addr == -1)
        return 1;
    entry = (struct AudioWave *)entry_addr;

    if (entry->file == 0) {
        rec->flags = 0;
        return 1;
    }

    if ((rec->flags & 0x100) == 0x100) {
        if (((struct ObjUntyped *)(event_id))->Voice_Stop() != 0) {
            rec->flags = 0;
            return 1;
        }
        if (((struct ObjUntyped *)(event_id))->Voice_Prime() != 0) {
            rec->flags = 0;
            return 1;
        }
    }

    buf = rec->buffer;
    if (buf == NULL || entry->file == 0) {
        rec->flags &= 0xeeff;
        return 1;
    }

    vtable = buf->lpVtbl;
    vtable->SetCurrentPosition(buf, 0);
    level = (g_voiceStartAudible != 0) ? (int32_t)((struct ObjUntyped *)(AUDIO_CATEGORY_VOICE))->Audio_GetCategoryVolume() : 0;
    Audio_SetChannelVolumePercent(rec->handle, level, 0);
    vtable->Play(buf, 0, 0, DSBPLAY_LOOPING);

    timer_id = imp_timeSetEvent(0x32, 10, (LPTIMECALLBACK)(void *)Voice_TimerCallback, 0, TIME_PERIODIC);
    if (timer_id == 0)
        return 1;

    rec->timer_id = timer_id;
    rec->flags = (uint16_t)((rec->flags & 0xdfff) | 0x1100);
    return 0;
}

/* 0x4691b0 */
uint32_t AM_FASTCALL Voice_SetFlagByEntry(int32_t sound_id, int32_t flag)
{
    int32_t record_addr;
    struct VoiceChannel *record;
    uint32_t result = 1;

    if (g_voiceReady == 0 || sound_id == -1)
        return 0;

    record_addr = ((struct ObjUntyped *)(sound_id))->Voice_FindBySoundId();
    if (record_addr == -1)
        return result;

    record = (struct VoiceChannel *)(uintptr_t)(uint32_t)record_addr;
    if (flag == WM_MOUSEMOVE) {
        record->flags = (uint16_t)((record->flags & 0xfbffU) | 0x0200U);
        result = 0;
    } else if (flag == WM_USER) {
        record->flags = (uint16_t)((record->flags & 0xfdffU) | 0x0400U);
        result = 0;
    }

    return result;
}

/* 0x469220 */
uint32_t AM_FASTCALL Timer_SetEventFlag(int32_t event_id, int32_t flag)
{

    uint32_t ret_val = 1;
    struct VoiceChannel *rec;
    uint16_t flags;

    if (g_voiceReady == 0) {
        return 0;
    }

    if (event_id == -1) {
        return 0;
    }

    rec = (struct VoiceChannel *)((struct ObjUntyped *)(event_id))->Voice_Find();

    if ((int32_t)rec == -1) {
        return 1;
    }

    if (flag == WM_MOUSEMOVE) {
        flags = rec->flags;
        flags = (uint16_t)(flags & 0xfbff) | 0x200;
        rec->flags = flags;
        ret_val = 0;
    } else if (flag == WM_USER) {
        flags = rec->flags;
        flags = (uint16_t)(flags & 0xfdff) | 0x400;
        rec->flags = flags;
        ret_val = 0;
    }

    return ret_val;
}

/* 0x469290 */
uint32_t ObjUntyped::Voice_StopBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    int32_t record_addr;
    struct VoiceChannel *record;

    if (g_voiceReady == 0 || sound_id == -1) {
        return 0;
    }

    record_addr = ((struct ObjUntyped *)(sound_id))->Voice_FindBySoundId();
    if (record_addr == -1) {
        return 0;
    }

    record = (struct VoiceChannel *)(uintptr_t)(uint32_t)record_addr;

    if (record->timer_id != 0) {
        imp_timeKillEvent(record->timer_id);
    }
    record->timer_id = 0;

    if ((record->flags & 0x1000U) != 0) {
        record->flags = (uint16_t)(record->flags & 0xefffU);
    }

    if ((record->flags & 0x0100U) != 0) {
        record->flags = (uint16_t)(record->flags & 0xfeffU);
        if (((struct ObjUntyped *)(record->buffer))->DSBuffer_StopIfNonNull() != 0) {
            return 1;
        }
    }

    return 0;
}

/* 0x469320 */
uint32_t ObjUntyped::Voice_Stop(void)
{
    int32_t handle = (int32_t)this;

    if (g_voiceReady != 0 && handle != -1) {
        int32_t res = ((struct ObjUntyped *)(handle))->Voice_Find();
        if (res != -1) {
            struct VoiceChannel *sv = (struct VoiceChannel *)res;
            if (sv->timer_id != 0) {
                imp_timeKillEvent(sv->timer_id);
            }
            sv->timer_id = 0;

            if ((sv->flags & 0x1000) == 0x1000) {
                sv->flags &= 0xefff;
            }

            if ((sv->flags & 0x100) == 0x100) {
                struct IDirectSoundBuffer *buf = sv->buffer;
                sv->flags &= 0xfeff;
                if (((struct ObjUntyped *)(buf))->DSBuffer_StopIfNonNull() != 0) {
                    return 1;
                }
            }
        }
    }

    return 0;
}

/* 0x4693b0 */
uint32_t ObjUntyped::Voice_StopAndClearLoopBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    uint32_t eax;
    eax = g_voiceReady;
    uint32_t edi;
    edi = 0;
    uint32_t esi;
    esi = 0;

    if (eax == 0) {
        goto	end;
    }

    if (sound_id == 0xffffffff) {
        goto	end;
    }

    esi = ((struct ObjUntyped *)(sound_id))->Voice_FindBySoundId();

    if (esi == 0xffffffff) {
        goto	end;
    }

    struct NetConnection * obj;
    obj = (struct NetConnection *)esi;

    eax = obj->session_slot_count;

    if (eax != 0) {
        imp_timeKillEvent(eax);
    }

    obj->session_slot_count = 0;

    uint16_t ax;
    ax = obj->header_height_word;

    if ((ax & 0x1000) == 0x1000) {
        ax = ax & 0xefff;
        obj->header_height_word = ax;
    }

    if ((ax & 0x100) == 0x100) {
        ax = ax & 0xfeff;
        obj->header_height_word = ax;

        eax = ((struct ObjUntyped *)(obj))->DSBuffer_StopIfNonNull();

        if (eax != 0) {
            goto	end;
        }
    }

    uint16_t cx;
    cx = obj->header_height_word;
    uint32_t edx;
    edx = 1;

    if ((cx & 0x800) == 0x800) {
        edx = 0x801;
    }

    eax = ~edx & cx;
    obj->header_height_word = (uint16_t)eax;

end:
    eax = edi;
    return eax;
}

/* 0x469470 */
int32_t ObjUntyped::Voice_FreeBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    struct VoiceChannel *record;
    struct IDirectSoundBuffer *buffer;
    int32_t record_addr;
    uint32_t result;
    result = 0;

    if (g_voiceReady == 0 || sound_id == -1)
        return 0;

    record_addr = ((struct ObjUntyped *)(sound_id))->Voice_FindBySoundId();
    if (record_addr == -1)
        return 0;
    record = (struct VoiceChannel *)(uintptr_t)(uint32_t)record_addr;

    buffer = record->buffer;
    record->busy = 1;
    if (buffer != NULL) {
        result = buffer->lpVtbl->Release(buffer);
        if (result != 0)
            goto	finish;
        record->buffer = NULL;
    }

    ((struct ObjUntyped *)(record->handle))->Wave_Release();
    record->sound_id = -1;
    record->handle = -1;
    record->flags = 0;
    record->format = NULL;
    record->data_offset = 0;
    record->read_offset = 0;
    record->data_size = 0;
    record->timer_id = 0;
    record->buffer_bytes = 0;
    record->segment_bytes = 0;
    record->write_offset = 0;
    record->last_play_cursor = 0;
    record->bytes_played = 0;
    record->tail_bytes = 0;
    record->chain_next = -1;
    g_voiceChannelCount--;
    result = 0;

finish:
    record->busy = 0;
    return (int32_t)result;
}

/* 0x469510 */
int32_t ObjUntyped::Voice_Free(void)
{
    int32_t event_id = (int32_t)this;
    struct VoiceChannel *record;
    int32_t record_addr;
    uint32_t timer_id;
    uint32_t result;
    result = 1;

    if (g_voiceReady == 0 || event_id == -1)
        return 0;

    record_addr = ((struct ObjUntyped *)(event_id))->Voice_Find();
    if (record_addr == -1)
        return 0;
    record = (struct VoiceChannel *)(uintptr_t)(uint32_t)record_addr;

    timer_id = record->timer_id;
    record->busy = 1;
    if (timer_id != 0)
        imp_timeKillEvent(timer_id);
    record->timer_id = 0;

    if ((record->flags & 0x1000U) != 0) {
        record->flags = (uint16_t)(record->flags & 0xefffU);
    }

    if ((record->flags & 0x100U) != 0) {
        record->flags = (uint16_t)(record->flags & 0xfeffU);
        if (((struct ObjUntyped *)(record->buffer))->DSBuffer_StopIfNonNull() != 0)
            goto	finish;
    }

    if (record->buffer != NULL) {
        result = record->buffer->lpVtbl->Release(record->buffer);
        if (result != 0)
            goto	finish;
        record->buffer = NULL;
    }

    record->sound_id = -1;
    record->handle = -1;
    record->flags = 0;
    record->format = NULL;
    record->data_offset = 0;
    record->read_offset = 0;
    record->data_size = 0;
    record->timer_id = 0;
    record->buffer_bytes = 0;
    record->segment_bytes = 0;
    record->write_offset = 0;
    record->last_play_cursor = 0;
    record->bytes_played = 0;
    record->tail_bytes = 0;
    record->chain_next = -1;
    g_voiceChannelCount--;
    result = 0;

finish:
    record->busy = 0;
    return (int32_t)result;
}

/* 0x469610 */
uint32_t ObjUntyped::Voice_CloseArchive(void)
{
    uint32_t archive_id = (uint32_t)this;
    if (g_voiceReady != 0) {
        ((struct ObjUntyped *)(archive_id))->Archive_Close();
        g_voiceArchiveFile = 0;
    }
    return 0;
}

/* 0x469630 */
int32_t ObjUntyped::Voice_GetFrequencyBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    int32_t eax;
    unsigned long slot;
    int32_t ecx = sound_id;

    eax = g_voiceReady;
    if (eax == 0) {
        return 0;
    }
    if (ecx == -1) {
        return 0;
    }
    eax = ((struct ObjUntyped *)(ecx))->Voice_FindBySoundId();
    if (eax == -1) {
        return 0;
    }
    eax = DSBuffer_GetFrequency((struct IDirectSoundBuffer *)(*(int32_t **)(eax + 0x18)), &slot);
    if (eax != 0) {
        return 0;
    }
    return (int32_t)slot;
}

/* 0x469670 */
uint32_t AM_FASTCALL Voice_SetFrequencyBySoundId(int32_t sound_id, uint32_t frequency)
{
    uint32_t eax = g_voiceReady;
    uint32_t esi = 1;
    uint32_t edi = frequency;

    if (eax == 0) {
        return 0;
    }

    if (sound_id == -1) {
        return 0;
    }

    eax = ((struct ObjUntyped *)(sound_id))->Voice_FindBySoundId();
    if (eax == -1) {
        return 1;
    }

    eax = DSBuffer_SetFrequency((struct IDirectSoundBuffer *)((void *)((struct NetConnection *)eax)->receive_ring_index), edi);
    if (eax != 0) {
        return 1;
    }

    return 0;
}

/* 0x4696b0 */
int32_t ObjUntyped::Voice_GetVolumeBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    int32_t record_addr;
    struct VoiceChannel *record;
    long volume = (long)sound_id;

    if (g_voiceReady == 0 || sound_id == -1) {
        return 0;
    }

    record_addr = ((struct ObjUntyped *)(sound_id))->Voice_FindBySoundId();
    if (record_addr == -1) {
        return 0;
    }

    record = (struct VoiceChannel *)(uintptr_t)(uint32_t)record_addr;
    if (DSBuffer_GetVolume(record->buffer, &volume) != 0) {
        return 0;
    }

    return (int32_t)volume;
}

/* 0x4696f0 */
uint32_t AM_FASTCALL Voice_SetVolume(int32_t event_id, uint32_t volume)
{
    struct VoiceChannel *record;
    int32_t record_addr;

    if (g_voiceReady == 0)
        return 0;
    if (event_id == -1)
        return 0;

    record_addr = ((struct ObjUntyped *)(event_id))->Voice_Find();
    if (record_addr == -1)
        return 1;

    record = (struct VoiceChannel *)(uintptr_t)(uint32_t)record_addr;
    if (DSBuffer_SetVolume(record->buffer, (long)volume) == 0)
        return 0;
    return 1;
}

/* 0x469730 */
int32_t ObjUntyped::Voice_GetPanBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    int32_t eax;
    int32_t ecx = sound_id;
    long pan;

    eax = g_voiceReady;
    if (eax == 0) {
        return 0;
    }
    if (ecx == -1) {
        return 0;
    }
    eax = ((struct ObjUntyped *)(ecx))->Voice_FindBySoundId();
    if (eax == -1) {
        return 0;
    }
    eax = DSBuffer_GetPan((struct IDirectSoundBuffer *)((struct NetConnection *)eax)->receive_ring_index, &pan);
    if (eax == 0) {
        return pan;
    }
    return 0;
}

/* 0x469770 */
uint32_t AM_FASTCALL Voice_SetPanBySoundId(int32_t sound_id, uint32_t pan)
{
    uint32_t eax = g_voiceReady;
    uint32_t esi = 1;
    uint32_t edi = pan;

    if (eax == 0) {
        return 0;
    }

    if (sound_id == -1) {
        return 0;
    }

    eax = ((struct ObjUntyped *)(sound_id))->Voice_FindBySoundId();
    if (eax == -1) {
        return 1;
    }

    eax = DSBuffer_SetPan((struct IDirectSoundBuffer *)((void *)((struct NetConnection *)(eax))->receive_ring_index), edi);
    if (eax != 0) {
        return 1;
    }

    return 0;
}

/* 0x4697b0 */
void AM_STDCALL Voice_TimerCallback(uint32_t timer_id, uint32_t message, uint32_t user_data, uint32_t reserved1, uint32_t reserved2)
{
    int32_t rec_addr;
    struct VoiceChannel *rec;

    (void)message;
    (void)user_data;
    (void)reserved1;
    (void)reserved2;

    if (g_voiceReady == 0 || g_voiceChannelCount == 0 || timer_id == 0)
        return;

    rec_addr = ((struct ObjUntyped *)((int32_t)timer_id))->Voice_FindByTimer();
    if (rec_addr == -1)
        return;

    rec = (struct VoiceChannel *)(uintptr_t)rec_addr;
    if ((rec->flags & 0x0080u) != 0)
        return;

    if (rec->busy == 0) {
        if (rec->sound_id != -1) {
            rec->flags |= 0x0080u;
            return;
        }
        if (rec->timer_id != 0)
            imp_timeKillEvent(rec->timer_id);
        rec->flags |= 0x8000u;
        rec->timer_id = 0;
    }

    rec->flags &= 0xff7fu;
}

static void fill_silence(const struct VoiceChannel *sound, void *ptr, DWORD bytes)
{
    uint16_t bits = sound->format->wBitsPerSample;
    if (bits == 8) {
        memset(ptr, 0x80, bytes);
    } else if (bits == 16) {
        memset(ptr, 0, bytes);
    }
}

/* 0x469820 */
void VoiceChannel::Voice_Refill(void)
{
    struct VoiceChannel * sound = this;
    IDirectSoundBuffer *buffer;
    DWORD play_cursor;
    DWORD driver_write_cursor;
    DWORD previous_cursor;
    DWORD advanced;
    DWORD write_cursor;
    void *first_region;
    void *second_region;
    DWORD first_size;
    DWORD second_size;
    struct VoiceChannel *next;

    buffer = sound->buffer;
    if (buffer == NULL) {
        goto	finish;
    }

    IDirectSoundBuffer_GetCurrentPosition(buffer, &play_cursor, &driver_write_cursor);

    previous_cursor = sound->last_play_cursor;
    if (play_cursor < previous_cursor) {
        advanced = sound->buffer_bytes - previous_cursor + play_cursor;
    } else {
        advanced = play_cursor - previous_cursor;
    }
    sound->last_play_cursor = play_cursor;
    sound->bytes_played += advanced;

    write_cursor = sound->write_offset;
    if (write_cursor == play_cursor) {
        goto	finish;
    }

    if ((sound->flags & 0x40U) == 0x40U) {
        if (sound->tail_bytes == 0) {
            if ((sound->flags & 0x8000U) == 0x8000U) {
                goto	finish;
            }
            if (((struct ObjUntyped *)(sound->handle))->Voice_Stop() != 0) {
                sound->flags = 0;
                goto	finish;
            }
            if ((sound->flags & 0x800U) == 0x800U &&
                (sound->flags & 0x4000U) != 0x4000U) {
                if (((struct ObjUntyped *)(sound->handle))->Voice_Prime() != 0) {
                    sound->flags = 0;
                } else if (((struct ObjUntyped *)(sound->handle))->Voice_Start() != 0) {
                    sound->flags = 0;
                } else {
                    sound->flags &= 0xdfffU;
                }
                goto	finish;
            }
            sound->flags |= 0x8000U;
            if (sound->chain_next == -1) {
                goto	finish;
            }
            next = (struct VoiceChannel *)(uintptr_t)(uint32_t)((struct ObjUntyped *)(sound->chain_next))->Voice_FindBySoundId();
            if (((struct ObjUntyped *)(next->handle))->Voice_Prime() != 0) {
                next->flags = 0;
            } else if (((struct ObjUntyped *)(next->handle))->Voice_Start() != 0) {
                next->flags = 0;
            } else {
                next->flags &= 0xdfffU;
            }
            goto	finish;
        }

        if (advanced > sound->tail_bytes) {
            sound->tail_bytes = 0;
        } else {
            sound->tail_bytes -= advanced;
        }
        if (IDirectSoundBuffer_Lock(buffer, write_cursor, advanced, &first_region, &first_size,
                                    &second_region, &second_size, 0) != DS_OK) {
            goto	finish;
        }
        fill_silence(sound, first_region, first_size);
        if (first_size != 0 && second_size != 0) {
            fill_silence(sound, second_region, second_size);
        }
        if (IDirectSoundBuffer_Unlock(buffer, first_region, first_size,
                                      second_region, second_size) != DS_OK) {
            goto	finish;
        }
    } else {
        if (IDirectSoundBuffer_Lock(buffer, write_cursor, advanced, &first_region, &first_size,
                                    &second_region, &second_size, 0) != DS_OK) {
            goto	finish;
        }
        if (first_size != 0) {
            if ((sound->flags & 0x8000U) != 0x8000U) {
                Voice_ReadNext(sound, first_region, first_size, play_cursor);
            } else {
                fill_silence(sound, first_region, first_size);
            }
        }
        if (second_size != 0) {
            if ((sound->flags & 0x8000U) != 0x8000U) {
                Voice_ReadNext(sound, second_region, second_size, play_cursor);
            } else {
                fill_silence(sound, second_region, second_size);
            }
        }
        IDirectSoundBuffer_Unlock(buffer, first_region, first_size,
                                  second_region, second_size);
    }

    sound->write_offset += advanced;
    if (sound->write_offset >= sound->buffer_bytes) {
        sound->write_offset -= sound->buffer_bytes;
    }

finish:
    sound->flags &= 0xff7fU;
    if ((sound->flags & 0x8000U) == 0x8000U) {
        Audio_SetChannelVolumePercent(sound->handle, 0, 0);
    }
}

/* 0x469bd0 */
uint32_t AM_FASTCALL Voice_ReadFromStart(struct VoiceChannel *channel, void *buffer, uint32_t byte_count)
{
  uint32_t to_read;
  struct AudioWave *rec;
  uint32_t unused_out[2];
  uint32_t file_handle;
  uint32_t got;
  if (g_voiceReady == 0U || channel->handle == -1) {
    return 0U;
  }
  to_read = ((int32_t)byte_count > channel->data_size) ? (uint32_t)channel->data_size : byte_count;
  if (Wave_FindBySlot(channel->handle, &rec, unused_out) == 2U) {
    return 1U;
  }
  if (rec == (struct AudioWave *)(uintptr_t)0xffffffffU) {
    return 1U;
  }
  file_handle = (uint32_t)rec->file;
  if (lib_fseek(file_handle, (uint32_t)channel->data_offset, 0U) != 0U) {
    return 1U;
  }
  got = lib_fread((uint32_t)(uintptr_t)buffer, 1U, to_read, file_handle);
  if ((int32_t)got < (int32_t)byte_count) {
    if ((channel->flags & 0x800U) == 0x800U) {
      while (got < byte_count) {
        if (lib_fseek(file_handle, (uint32_t)channel->data_offset, 0U) != 0U) {
          return 1U;
        }
        got += lib_fread((uint32_t)(uintptr_t)((uint8_t *)buffer + got), 1U, to_read, file_handle);
      }
    } else {
      uint16_t bits = channel->format->wBitsPerSample;
      if (bits == 8U) {
        memset((uint8_t *)buffer + got, 0x80, byte_count - got);
      } else if (bits == 16U) {
        memset((uint8_t *)buffer + got, 0x00, byte_count - got);
      }
      channel->flags |= 0x40U;
      channel->tail_bytes = to_read;
    }
  }
  channel->read_offset = (int32_t)lib_ftell(file_handle);
  channel->write_offset += to_read;
  if (channel->write_offset >= channel->buffer_bytes) {
    channel->write_offset -= channel->buffer_bytes;
  }
  channel->flags |= 0x2000U;
  return 0U;
}

/* 0x469d50 */
uint32_t AM_FASTCALL Voice_ReadNext(struct VoiceChannel *channel, void *buffer, uint32_t byte_count, uint32_t play_cursor)
{
    int32_t avail;
    uint32_t to_read;
    struct AudioWave *rec;
    uint32_t unused_out[2];
    uint32_t file_handle;
    uint32_t got;

    if (g_voiceReady == 0U || channel->handle == -1) {
        return 0U;
    }
    avail = (channel->data_size - channel->read_offset) + channel->data_offset;
    to_read = ((int32_t)byte_count <= avail) ? byte_count : (uint32_t)avail;

    if (Wave_FindBySlot(channel->handle, &rec, unused_out) == 2U) {
        return 1U;
    }
    if (rec == (struct AudioWave *)(uintptr_t)0xffffffffU) {
        return 1U;
    }

    file_handle = (uint32_t)rec->file;
    if ((channel->flags & 0x40U) == 0U &&
        channel->read_offset >= channel->data_size + channel->data_offset) {
        uint16_t bits = channel->format->wBitsPerSample;
        if (bits == 8U) {
            memset(buffer, 0x80, byte_count);
        } else if (bits == 16U) {
            memset(buffer, 0x00, byte_count);
        }
        channel->flags |= 0x40U;
        if (channel->write_offset < play_cursor) {
            channel->tail_bytes = (channel->buffer_bytes - play_cursor) + channel->write_offset;
        } else {
            channel->tail_bytes = channel->write_offset - play_cursor;
        }
        return 0U;
    }

    if (lib_fseek(file_handle, (uint32_t)channel->read_offset, 0U) != 0U) {
        return 1U;
    }
    got = lib_fread((uint32_t)(uintptr_t)buffer, 1U, to_read, file_handle);
    if ((int32_t)got < (int32_t)byte_count) {
        if ((channel->flags & 0x800U) != 0U) {
            while (got < byte_count) {
                if (lib_fseek(file_handle, (uint32_t)channel->read_offset, 0U) != 0U) {
                    return 1U;
                }
                got += lib_fread((uint32_t)(uintptr_t)((uint8_t *)buffer + got), 1U, to_read, file_handle);
            }
        } else {
            uint16_t bits = channel->format->wBitsPerSample;
            if (bits == 8U) {
                memset((uint8_t *)buffer + got, 0x80, byte_count - got);
            } else if (bits == 16U) {
                memset((uint8_t *)buffer + got, 0x00, byte_count - got);
            }
            channel->flags |= 0x40U;
            if (channel->write_offset < play_cursor) {
                channel->tail_bytes = (channel->buffer_bytes - play_cursor) + channel->write_offset;
            } else {
                channel->tail_bytes = channel->write_offset - play_cursor;
            }
        }
    }
    channel->read_offset = (int32_t)lib_ftell(file_handle);
    return 0U;
}

/* 0x469f50 */
int32_t ObjUntyped::Voice_FindBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    int32_t result;
    result = -1;
    uint32_t eax;
    uint32_t esi;
    uint32_t edx;

    eax = g_voiceReady;
    if (eax == 0) goto	L_done;
    if (sound_id == -1) goto	L_done;
    eax = g_voiceChannels;
    if (eax == -1) goto	L_done;
    esi = g_voiceChannelCapacity;
    edx = 0;
    if (esi <= 0) goto	L_check_done;
    do {
        if (*(int32_t *)eax == sound_id) break;
        edx++;
        eax += 0x4c;
    } while (edx < esi);
L_check_done:
    if (edx != esi) goto	L_done;
    result = -1;
L_done:
    return result;
}

/* 0x469f90 */
int32_t ObjUntyped::Voice_Find(void)
{
    int32_t event_id = (int32_t)this;

    uint32_t edx;
    edx = g_voiceReady;
    uint32_t eax;
    eax = 0xffffffff;

    if (edx == 0)
        return -1;
    if (event_id == -1)
        return -1;

    eax = g_voiceChannels;
    if (eax == 0xffffffff)
        return -1;

    uint32_t esi;
    esi = g_voiceChannelCapacity;
    edx = 0;

    if (esi == 0)
        goto	L_check;

    do {
        if (((struct VoiceChannel *)eax)->handle == event_id)
            goto	L_check;
        edx++;
        eax += 0x4c;
    } while (edx < esi);

L_check:
    if (edx == esi)
        eax = 0xffffffff;

    return (int32_t)eax;
}

/* 0x469fd0 */
int32_t Voice_FindFree(void)
{
    struct VoiceChannel *rec;
    uint32_t index;
    uint32_t count;

    if (g_voiceReady == 0) {
        return -1;
    }
    if (g_voiceChannels == 0xffffffffu) {
        return -1;
    }

    rec = (struct VoiceChannel *)(uintptr_t)g_voiceChannels;
    count = g_voiceChannelCapacity;
    index = 0;

    if (count != 0) {
        do {
            if (rec->sound_id == -1) {
                break;
            }
            index++;
            rec++;
        } while (index < count);
    }

    if (index == count) {
        return -1;
    }

    return (int32_t)(uintptr_t)rec;
}

/* 0x46a010 */
int32_t ObjUntyped::Voice_FindByTimer(void)
{
    int32_t timer_id = (int32_t)this;
    struct VoiceChannel *rec;
    uint32_t index;
    uint32_t count;

    if (g_voiceReady == 0)
        return -1;
    if (timer_id == 0)
        return -1;
    if (g_voiceChannels == 0xffffffff)
        return -1;

    rec = (struct VoiceChannel *)(uintptr_t)g_voiceChannels;
    count = g_voiceChannelCapacity;
    index = 0;
    if (count != 0) {
        do {
            if (rec->timer_id == (uint32_t)timer_id)
                break;
            index++;
            rec++;
        } while (index < count);
    }

    if (index == count)
        return -1;
    return (int32_t)(uintptr_t)rec;
}

/* 0x46a050 */
uint32_t AM_FASTCALL Voice_GetIndexOffset(int32_t sound_id, int32_t index_delta)
{

    uint32_t *table = (uint32_t *)(uintptr_t)g_voiceReady;

    if (table == NULL) {
        return 0xffffffff;
    }

    if (sound_id == -1) {
        return 0xffffffff;
    }

    uint32_t *base = (uint32_t *)(uintptr_t)g_voiceIndex;
    uint32_t count = base[1];
    uint32_t index = 0;
    uint32_t *entry = &base[2];

    if (*entry != (uint32_t)sound_id) {
        while (index < count) {
            index++;
            entry += 2;
            if (*entry == (uint32_t)sound_id) {
                break;
            }
        }
    }

    if (base[index * 2 + 2] != (uint32_t)sound_id) {
        return 0xffffffff;
    }

    uint32_t result_idx = index + (uint32_t)index_delta;

    if (result_idx >= count) {
        return 0xffffffff;
    }

    return base[result_idx * 2 + 3];
}

/* 0x46a0a0 */
uint32_t ObjUntyped::Voice_HasTimer(void)
{
    int32_t timer_id = (int32_t)this;
    uint32_t edx;
    edx = g_voiceReady;
    uint32_t eax;
    eax = 0;
    uint32_t edi_saved;
    uint32_t esi_saved;

    esi_saved = 0;
    edi_saved = 0;

    if (edx == 0) {
        goto	end;
    }
    if (timer_id == 0) {
        goto	end;
    }

    {
        uint32_t edi;
        edi = g_voiceChannelCapacity;
        uint32_t esi;
        esi = g_voiceChannels;
        uint32_t edx;
        edx = 0;

        if (edi != 0) {
            esi += 0x2c;
            while (1) {
                if (*(uint32_t *)esi == timer_id) {
                    break;
                }
                edx++;
                esi += 0x4c;
                if (edx >= edi) {
                    goto	check_result;
                }
            }
        }

        check_result:
        if (edx < edi) {
            eax = 1;
        }
    }

end:
    return eax;
}

/* 0x46a0f0 */
uint32_t AM_FASTCALL Voice_SetChainNextBySoundId(int32_t sound_id, uint32_t next_sound_id)
{
    uint32_t v0 = g_voiceReady;
    if (v0 != 0 && sound_id != -1) {
        int32_t v1 = ((struct ObjUntyped *)(sound_id))->Voice_FindBySoundId();
        if (v1 != -1) {
            struct NetConnection *obj = (struct NetConnection *)v1;
            obj->unused_048 = next_sound_id;
        }
    }
    return 0;
}

/* 0x46a120 */
int32_t ObjUntyped::Voice_GetChainNextBySoundId(void)
{
    int32_t sound_id = (int32_t)this;
    int32_t esi = -1;
    if (g_voiceReady != 0 && sound_id != -1) {
        int32_t eax = ((struct ObjUntyped *)(sound_id))->Voice_FindBySoundId();
        if (eax != -1) {
            struct VoiceChannel *p = (struct VoiceChannel *)eax;
            if (p->chain_next != -1) {
                esi = p->chain_next;
            }
        }
    }
    return esi;
}

/* 0x46a150 */
uint32_t Voice_GetVolume(void)
{
    return g_voiceVolume;
}

/* 0x46a160 */
uint32_t ObjUntyped::Voice_SetCategoryVolume(void)
{
    uint32_t volume = (uint32_t)this;
    uint32_t eax;
    eax = g_voiceReady;
    uint32_t ebx;
    ebx = volume;
    uint32_t edi;
    edi = 0;
    uint32_t esi;

    g_voiceVolume = ebx;

    if (eax == 0) {
        goto	end;
    }

    eax = g_voiceChannels;
    if (eax == 0xffffffff) {
        goto	end;
    }

    uint32_t ecx;
    ecx = g_voiceChannelCapacity;
    if ((int32_t)ecx <= 0) {
        goto	end;
    }

    esi = eax + 4;

    do {
        uint32_t ptr;
        ptr = *(uint32_t *)esi;
        if (ptr != 0xffffffff) {
            Audio_SetChannelVolumePercent((int32_t)ptr, (int32_t)ebx, 0);
        }
        esi += 0x4c;
        edi++;
    } while ((int32_t)edi < (int32_t)ecx);

end:
    return 0;
}

/* 0x46a1b0 */
uint32_t Voice_GetSetting(void)
{
    return g_voiceSetting;
}

/* 0x46a1c0 */
uint32_t ObjUntyped::Voice_SetSetting(void)
{
    uint32_t value = (uint32_t)this;
    g_voiceSetting = value;
    return 0;
}

#define VOICE_TAG_CPRY 0x52595043u
#define VOICE_TAG_VTXT 0x54585456u

/* 0x46a1d0 */
void Voice_LoadTexts(void)
{
    uint32_t length;
    uint32_t size;
    uint32_t chunk_length;
    uint32_t tag;
    uint32_t number;
    char skip[260];
    char *text;
    int done;

    ((struct ObjUntyped *)((int32_t)g_audioDirectory))->DriveManager_ChdirDotThenPath();
    g_voiceTextFile = lib_fopen((uint32_t)g_voiceTableFilename, (uint32_t)s_rb);
    if (g_voiceTextFile == 0) {
        return;
    }
    g_voiceTextsLoaded = 1;
    File_ReadExact((uint32_t)&tag, 1, 4, g_voiceTextFile, (uint32_t)g_voiceSource, 0xdcd);
    if (tag == VOICE_TAG_CPRY) {
        File_ReadExact((uint32_t)&length, 1, 4, g_voiceTextFile, (uint32_t)g_voiceSource, 0xdd8);
        File_ReadExact((uint32_t)skip, 1, length, g_voiceTextFile, (uint32_t)g_voiceSource, 0xdde);
        if (File_FindChunkFromStart((struct FileStream *)((int32_t)g_voiceTextFile), VOICE_TAG_VTXT) != 0) {
            done = 0;
            do {
                File_ReadExact((uint32_t)&chunk_length, 1, 4, g_voiceTextFile, (uint32_t)g_voiceSource, 0xdeb);
                File_ReadExact((uint32_t)&number, 1, 4, g_voiceTextFile, (uint32_t)g_voiceSource, 0xdf1);
                File_ReadExact((uint32_t)&length, 1, 4, g_voiceTextFile, (uint32_t)g_voiceSource, 0xdf7);
                size = length + 1;
                text = (char *)lib_malloc(size);
                File_ReadExact((uint32_t)text, 1, length, g_voiceTextFile, (uint32_t)g_voiceSource, 0xe01);
                text[length] = 0;
                g_voiceTexts[g_voiceTextCount].lookup_id = number;
                g_voiceTexts[g_voiceTextCount].text = text;
                g_voiceTextCount++;
                if (File_FindChunk((struct FileStream *)((int32_t)g_voiceTextFile), VOICE_TAG_VTXT) == 0) {
                    done = 1;
                }
            } while (!done);
        }
    }
    if (g_voiceTextFile != 0) {
        lib_fclose((int32_t)g_voiceTextFile);
        g_voiceTextFile = 0;
    }
}

/* 0x46a3a0 */
uint32_t Voice_FreeTexts(void)
{
    uint32_t eax;
    uint32_t edi;
    uint32_t esi;
    uint32_t ebx;

    eax = g_voiceTextsLoaded;
    if (eax == 0) {
        return 0;
    }

    eax = g_voiceTextCount;
    edi = 0;
    if ((int32_t)eax <= 0) {
        return 0;
    }

    esi = (uint32_t)g_voiceTextStrings;
    ebx = 0xffffffff;

    do {
        lib_free((void *)*(uint32_t *)esi);
        eax = g_voiceTextCount;
        *(uint32_t *)esi = 0;
        edi++;
        esi += 8;
        *(uint32_t *)(g_voiceTextsAddress + eax * 8) = ebx;
    } while ((int32_t)edi < (int32_t)eax);

    return 0;
}

/* 0x46a3f0 */
uint32_t ObjUntyped::Voice_FindText(void)
{
    int32_t key = (int32_t)this;
    int32_t idx;
    int found;

    if (g_voiceTextsLoaded == 0) {
        return 0;
    }

    idx = 0;
    found = 0;
    while (idx < (int32_t)g_voiceTextCount) {
        if (g_voiceTexts[idx].lookup_id == (uint32_t)key) {
            found = 1;
            break;
        }
        idx++;
    }

    if (found != 0) {
        return (uint32_t)g_voiceTexts[idx].text;
    }
    return 0;
}

/* 0x46a440 */
uint32_t AM_FASTCALL Voice_CreateChannel_Thunk(uint32_t wave_data, uint32_t sound_id, uint32_t table_key, uint32_t flags)
{
    return Voice_CreateChannel(wave_data, sound_id, table_key, flags);
}

/* 0x46a460 */
uint32_t ObjUntyped::Voice_FreeAndRemove(void)
{
    uint32_t handle = (uint32_t)this;
    int32_t esi = (int32_t)handle;
    int32_t eax;

    eax = ((struct ObjUntyped *)(esi))->Voice_Free();
    eax = ((struct ObjUntyped *)(esi))->Audio_RemoveActiveSound();
    return (uint32_t)eax;
}

/* 0x46a480 */
uint32_t ObjUntyped::Voice_Service(void)
{
    int32_t handle = (int32_t)this;
    uint32_t edi;
    edi = (uint32_t)handle;
    uint16_t ax;
    uint32_t esi;
    uint32_t ecx;
    int32_t eax;

    if (edi == 0xffffffff) {
        goto	end;
    }

    ax = ((struct ObjUntyped *)(edi))->Voice_GetFlags();
    esi = (uint32_t)ax;

    if ((esi & 0x80) != 0x80) {
        goto	check_4000;
    }

    ecx = esi & 0x8000;
    if (ecx != 0x8000) {
        ecx = edi;
        eax = ((struct ObjUntyped *)(ecx))->Voice_Find();
        if (eax == 0) {
            goto	check_4000;
        }
        ecx = eax;
        ((struct VoiceChannel *)(ecx))->Voice_Refill();
    }

check_4000:
    ecx = esi & 0x4000;
    if (ecx != 0x4000) {
        goto	end;
    }

    ecx = esi & 0x8000;
    if (ecx != 0x8000) {
        goto	end;
    }

    ecx = edi;
    ((struct ObjUntyped *)(ecx))->Voice_FreeAndRemove();

end:
    return 0;
}

/* 0x46a4f0 */
void Voice_ServiceAll(void)
{
    struct VoiceChannel *rec;
    uint32_t i;

    if (g_voiceChannels == 0xffffffffu)
        return;

    rec = (struct VoiceChannel *)(uintptr_t)g_voiceChannels;
    for (i = 0; i < g_voiceChannelCapacity; i++, rec++) {
        int32_t sound_id = rec->handle;
        if (sound_id != -1) {
            uint16_t flags = (uint16_t)((struct ObjUntyped *)((uint32_t)sound_id))->Voice_GetFlags();
            if ((flags & 0x0080u) != 0 && (flags & 0x8000u) == 0) {
                ((struct VoiceChannel *)((int32_t)(uintptr_t)rec))->Voice_Refill();
            }
            if ((flags & 0x4000u) != 0 && (flags & 0x8000u) != 0) {
                ((struct ObjUntyped *)((uint32_t)sound_id))->Voice_FreeAndRemove();
            }
        }
    }
}

/* 0x46a580 */
uint16_t ObjUntyped::Voice_GetFlags(void)
{
    int32_t event_id = (int32_t)this;
    int32_t rec_addr;
    struct VoiceChannel *rec;

    rec_addr = ((struct ObjUntyped *)(event_id))->Voice_Find();
    if (rec_addr == -1) {
        return 0;
    }
    rec = (struct VoiceChannel *)(uintptr_t)rec_addr;
    return rec->flags;
}
