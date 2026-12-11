#include <windows.h>
#include <math.h>
#include <string.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

#include "hybrid/133_voice.h"

/* 0x4688a0 */
void ObjUntyped::Audio_StartOrStopSwitch_4688a0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4688a0);
    switch (arg_1) {
    case 2:
        ((struct ObjUntyped *)(1))->Audio_StartOrStopSoundOfTable4fe4c0Entry();
        ((struct ObjUntyped *)(0))->Audio_StartOrStopEntryOfTable4fe4c0();
        break;
    case 3:
        ((struct ObjUntyped *)(1))->Audio_StartOrStopEntryOfTable4fe4c0();
        ((struct ObjUntyped *)(0))->Audio_StartOrStopFixedSound();
        break;
    case 7:
    case 9:
        ((struct ObjUntyped *)(0))->Audio_StartOrStopFixedSound();
        break;
    default:
        break;
    }
}

/* 0x468910 */
uint32_t ObjUntyped::Voice_Init(void)
{
    uint32_t count = (uint32_t)this;
    AM_TRACE(0x468910);

    g_voiceEntryCount = count;
    g_6a5b9c = 0;
    g_voiceBufferCount = 0;
    g_6a63c0 = 0;
    g_6a5ba0 = 0x320;
    g_voiceTableCount = 0;
    g_6a5b88 = 0;
    g_6a63c4 = 0;
    g_6a5bac = 0;
    g_6a63bc = 0;

    uint32_t allocation = lib_malloc(count * (uint32_t)sizeof(struct SoundVoice));
    g_6a5ba8 = allocation;
    if (allocation == 0) {
        return 1;
    }

    struct SoundVoice *entry = (struct SoundVoice *)(uintptr_t)allocation;
    for (uint32_t i = 0; i < g_voiceEntryCount; ++i, ++entry) {
        entry->release_in_progress = 0;
        entry->field_0x000 = -1;
        entry->timer_id = UINT32_MAX;
        entry->sound_id = -1;
        entry->field_0x008 = 0;
        entry->wave_format = NULL;
        entry->buffer_offset = 0;
        entry->file_offset = 0;
        entry->data_start_offset = 0;
        entry->field_0x02c = 0;
        entry->buffer_byte_size = 0;
        entry->buffer_sixth_bytes = 0;
        entry->write_cursor = 0;
        entry->previous_play_cursor = 0;
        entry->bytes_played = 0;
        entry->real_bytes_remaining = 0;
        entry->lookup_key = -1;
    }

    g_firstFileBlock = 0;
    g_voiceFileHandle = 0;
    Voice_Load();
    return 0;
}

/* 0x4689e0 */
void Timer_ReleaseAllEntriesAndFreeTables(void)
{
    struct SoundVoice *entry;
    uint32_t i;

    AM_TRACE(0x4689e0);
    g_6a5b88 = 0;
    g_6a63c4 = 0;

    if (g_6a5ba8 != 0xffffffffu) {
        entry = (struct SoundVoice *)(uintptr_t)g_6a5ba8;
        for (i = 0; i < g_voiceEntryCount; i++, entry++) {
            if (entry->timer_id != 0xffffffffu) {
                ((struct ObjUntyped *)(entry->sound_id))->Timer_KillEventById();
                ((struct ObjUntyped *)(entry->sound_id))->Table4d8108_ClearEntryById();
            }
        }
        if (g_6a5ba8 != 0) {
            lib_free((void *)(uintptr_t)g_6a5ba8);
            g_6a5ba8 = 0xffffffffu;
        }
    }

    if (g_firstFileBlock != 0) {
        lib_free((void *)(uintptr_t)g_firstFileBlock);
        g_firstFileBlock = 0;
    }
    if (g_voiceFileHandle != 0) {
        lib_fclose((int32_t)g_voiceFileHandle);
        g_voiceFileHandle = 0;
    }
    g_6a5bac = 0;
}

/* 0x468a90 */
uint32_t ObjUntyped::File_OpenAndReadFirstBlock_468a90(void)
{
    uint32_t arg_1 = (uint32_t)this;
    uint32_t esi = 0xffffffff;
    uint32_t file;
    uint32_t buffer;
    uint32_t bytes_read;

    AM_TRACE(0x468a90);

    if (g_voiceFileHandle == 0) {
        file = lib_fopen(arg_1, (uint32_t)(uintptr_t)a_4abaf8);
        g_voiceFileHandle = file;
        if (file != 0) {
            if (g_firstFileBlock != 0) {
                lib_free((void *)(uintptr_t)g_firstFileBlock);
                g_firstFileBlock = 0;
            }
            buffer = lib_malloc(0x810);
            g_firstFileBlock = buffer;
            if (buffer != 0) {
                bytes_read = lib_fread(buffer, 0x810, 1, g_voiceFileHandle);
                if (bytes_read != 1) {
                    if (g_voiceFileHandle != 0) {
                        lib_fclose((int32_t)g_voiceFileHandle);
                    }
                    g_voiceFileHandle = 0;
                }
                esi = StringTable4e3afc_FindOrAddByTagAndText(g_voiceFileHandle, (void *)(uintptr_t)arg_1);
            }
        }
    }
    return esi;
}

/* 0x468b40 */
uint32_t fn_468b40(void)
{
    struct FirstFileBlock *obj;

    AM_TRACE(0x468b40);

    obj = (struct FirstFileBlock *)(uintptr_t)g_firstFileBlock;
    if (obj != NULL) {
        return obj->entry_count;
    }
    return 0;
}

#define FN_468B50_BUFFER_FLAGS 0x100e0
#define FN_468B50_DESC_SIZE 0x14

/* 0x468b50 */
int32_t AM_FASTCALL Voice_CreateBufferFromWave(uint32_t wave_data, int32_t sound_id, uint32_t table_key, uint32_t flags)
{
    AM_TRACE(0x468b50);
    int32_t result;
    result = -1;
    struct SoundVoice * slot;
    slot = 0;
    IDirectSound *ds;
    int32_t key;
    struct SoundRecord *rec;
    uint32_t index;
    DSBUFFERDESC desc;
    LPVOID ptr1;
    DWORD bytes1;
    LPVOID ptr2;
    DWORD bytes2;
    uint32_t sixth;

    if (g_6a5bac == 0 || sound_id == -1) {
        return -1;
    }
    if (g_voiceBufferCount == g_voiceEntryCount) {
        goto	done;
    }
    ds = (IDirectSound *)Audio_GetGlobalPtr4e3af4_4104d0();
    if (ds == 0) {
        goto	done;
    }
    key = (int32_t)Table6a5b90_LookupValueByKeyOff_46a050(sound_id, (int32_t)table_key);
    if (key == -1) {
        goto	done;
    }
    result = (int32_t)Audio_LoadWave((uint32_t)sound_id, flags, wave_data, &key);
    if (result == -1) {
        goto	fail;
    }
    slot = (struct SoundVoice *)Timer_FindFreeEntry();
    if (slot == (struct SoundVoice *)-1) {
        goto	fail;
    }
    if (Table4e3ae4_FindEntryById(result, &rec, &index) == 2 || rec == (struct SoundRecord *)-1) {
        goto	fail;
    }
    slot->field_0x000 = sound_id;
    slot->timer_id = g_6a5ba0;
    g_6a5ba0++;
    slot->sound_id = result;
    slot->field_0x008 = (uint16_t)flags;
    slot->buffer_offset = rec->resource_size;
    slot->file_offset = rec->resource_size;
    slot->data_start_offset = (int32_t)rec->field_0x018;
    slot->wave_format = &rec->wave_format;
    sixth = rec->wave_format.nAvgBytesPerSec * 120 / 100 / 6;
    slot->buffer_sixth_bytes = (int32_t)sixth;
    slot->buffer_byte_size = sixth * 6;
    desc.dwSize = FN_468B50_DESC_SIZE;
    desc.dwFlags = FN_468B50_BUFFER_FLAGS;
    desc.dwBufferBytes = slot->buffer_byte_size;
    desc.dwReserved = 0;
    desc.lpwfxFormat = slot->wave_format;
    if (IDirectSound_CreateSoundBuffer(ds, &desc, &slot->field_0x018, 0) != 0) {
        goto	fail;
    }
    slot->field_0x008 &= 0xffbf;
    slot->real_bytes_remaining = 0;
    slot->write_cursor = 0;
    slot->previous_play_cursor = 0;
    slot->bytes_played = 0;
    if (IDirectSoundBuffer_Lock(slot->field_0x018, 0, slot->buffer_byte_size, &ptr1, &bytes1, &ptr2,
                                &bytes2, 0) != 0) {
        goto	fail;
    }
    if (bytes1 != 0 && Stream_ReadAtOffset((struct SoundVoice *)((int32_t)slot), (void *)((int32_t)ptr1), bytes1) != 0) {
        IDirectSoundBuffer_Unlock(slot->field_0x018, ptr1, bytes1, ptr2, 0);
        goto	fail;
    }
    if (IDirectSoundBuffer_Unlock(slot->field_0x018, ptr1, bytes1, ptr2, 0) != 0) {
        goto	fail;
    }
    slot->field_0x008 &= 0x7fff;
    g_voiceBufferCount++;
    if (g_6a5b9c < g_voiceBufferCount) {
        g_6a5b9c = g_voiceBufferCount;
    }
    goto	done;

fail:
    if (slot == 0) {
        return result;
    }
    if (slot != (struct SoundVoice *)-1) {
        slot->timer_id = (uint32_t)-1;
        slot->sound_id = -1;
        slot->field_0x008 = 0;
        slot->wave_format = 0;
        if (slot->field_0x018 != 0 && IDirectSoundBuffer_Release(slot->field_0x018) != 0) {
            goto	done;
        }
    }
    if (result != -1) {
        ((struct ObjUntyped *)((uint32_t)result))->Table4e3ae4_ReleaseRef();
    }
    slot = 0;
done:
    if (slot != 0) {
        result = slot->sound_id;
    }
    return result;
}

/* 0x468dc0 */
uint32_t fn_468dc0(void)
{
    AM_TRACE(0x468dc0);
    return 1;
}

/* 0x468dd0 */
uint32_t fn_468dd0(void)
{
    AM_TRACE(0x468dd0);
    return 1;
}

/* 0x468de0 */
int32_t ObjUntyped::Voice_FillBufferByEntryId(void)
{
    int32_t arg_1 = (int32_t)this;
    struct SoundVoice *rec;
    struct SoundRecord *entry;
    uint32_t index;
    LPVOID audio_ptr1;
    DWORD audio_bytes1;
    LPVOID audio_ptr2;
    DWORD audio_bytes2;
    HRESULT result;

    AM_TRACE(0x468de0);

    if (g_6a5bac == 0 || arg_1 == -1) {
        return 0;
    }

    rec = (struct SoundVoice *)((struct ObjUntyped *)(arg_1))->Timer_FindEntryById();
    if (rec == (struct SoundVoice *)(uintptr_t)-1) {
        return 1;
    }

    if ((rec->field_0x008 & 0x2000) == 0x2000) {
        return 0;
    }

    if (Table4e3ae4_FindEntryById(rec->sound_id, &entry, &index) == 2) {
        return 1;
    }
    if (entry == (struct SoundRecord *)(uintptr_t)-1) {
        return 1;
    }

    rec->field_0x008 &= 0xffbf;
    rec->real_bytes_remaining = 0;
    rec->write_cursor = 0;
    rec->previous_play_cursor = 0;
    rec->bytes_played = 0;

    result = IDirectSoundBuffer_Lock(
        rec->field_0x018,
        0,
        rec->buffer_byte_size,
        &audio_ptr1,
        &audio_bytes1,
        &audio_ptr2,
        &audio_bytes2,
        0
    );
    if (result != 0) {
        return (int32_t)result;
    }

    rec->file_offset = rec->buffer_offset;

    if (audio_bytes1 != 0 && Stream_ReadAtOffset(rec, audio_ptr1, audio_bytes1) != 0) {
        return (int32_t)IDirectSoundBuffer_Unlock(
            rec->field_0x018,
            audio_ptr1,
            audio_bytes1,
            audio_ptr2,
            0
        );
    }

    result = IDirectSoundBuffer_Unlock(
        rec->field_0x018,
        audio_ptr1,
        audio_bytes1,
        audio_ptr2,
        0
    );
    if (result != 0) {
        return (int32_t)result;
    }

    rec->field_0x008 = (uint16_t)((rec->field_0x008 & 0x5fff) | 0x2000);
    return 0;
}

/* 0x468f10 */
int32_t ObjUntyped::Voice_FillBufferFromStream(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t rec_addr;
    struct SoundVoice *rec;
    struct SoundRecord *entry;
    uint32_t idx;
    LPVOID pvAudioPtr1;
    DWORD dwAudioBytes1;
    LPVOID pvAudioPtr2;
    DWORD dwAudioBytes2;
    HRESULT hr;

    AM_TRACE(0x468f10);

    if (g_6a5bac == 0 || arg_1 == -1) {
        return 0;
    }

    rec_addr = ((struct ObjUntyped *)(arg_1))->Timer_FindEvent();
    if (rec_addr == -1) {
        return 1;
    }

    rec = (struct SoundVoice *)rec_addr;
    if ((rec->field_0x008 & 0x2000) == 0x2000) {
        return 0;
    }

    if (Table4e3ae4_FindEntryById(arg_1, &entry, &idx) == 2) {
        return 1;
    }
    if ((int32_t)entry == -1) {
        return 1;
    }

    rec->field_0x008 &= 0xffbf;
    rec->real_bytes_remaining = 0;
    rec->write_cursor = 0;
    rec->previous_play_cursor = 0;
    rec->bytes_played = 0;

    hr = IDirectSoundBuffer_Lock(
        rec->field_0x018,
        0,
        rec->buffer_byte_size,
        &pvAudioPtr1,
        &dwAudioBytes1,
        &pvAudioPtr2,
        &dwAudioBytes2,
        0
    );
    if (hr != 0) {
        return (int32_t)hr;
    }

    rec->file_offset = rec->buffer_offset;

    if (dwAudioBytes1 != 0) {
        if (Stream_ReadAtOffset((struct SoundVoice *)((int32_t)rec), (void *)((int32_t)pvAudioPtr1), dwAudioBytes1) != 0) {
            return (int32_t)IDirectSoundBuffer_Unlock(
                rec->field_0x018,
                pvAudioPtr1,
                dwAudioBytes1,
                pvAudioPtr2,
                0
            );
        }
    }

    hr = IDirectSoundBuffer_Unlock(
        rec->field_0x018,
        pvAudioPtr1,
        dwAudioBytes1,
        pvAudioPtr2,
        0
    );
    if (hr != 0) {
        return (int32_t)hr;
    }

    rec->field_0x008 = (uint16_t)((rec->field_0x008 & 0x5fff) | 0x2000);
    return 0;
}

/* 0x469040 */
uint32_t ObjUntyped::Timer_StartEventTimeSetEvent(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t rec_addr;
    struct SoundVoice *rec;
    int32_t entry_addr;
    uint32_t idx;
    struct SoundRecord *entry;
    IDirectSoundBuffer *buf;
    const IDirectSoundBufferVtbl *vtable;
    int32_t level;
    MMRESULT timer_id;

    AM_TRACE(0x469040);
    if (g_6a5bac == 0 || arg_1 == -1)
        return 0;

    rec_addr = ((struct ObjUntyped *)(arg_1))->Timer_FindEvent();
    if (rec_addr == -1)
        return 1;
    rec = (struct SoundVoice *)rec_addr;

    if (Table4e3ae4_FindEntryById(arg_1, (struct SoundRecord ** )(&entry_addr), &idx) == 2 || entry_addr == -1)
        return 1;
    entry = (struct SoundRecord *)entry_addr;

    if (entry->field_0x010 == 0) {
        rec->field_0x008 = 0;
        return 1;
    }

    if ((rec->field_0x008 & 0x100) == 0x100) {
        if (((struct ObjUntyped *)(arg_1))->Timer_KillEvent_469320() != 0) {
            rec->field_0x008 = 0;
            return 1;
        }
        if (((struct ObjUntyped *)(arg_1))->Voice_FillBufferFromStream() != 0) {
            rec->field_0x008 = 0;
            return 1;
        }
    }

    buf = rec->field_0x018;
    if (buf == NULL || entry->field_0x010 == 0) {
        rec->field_0x008 &= 0xeeff;
        return 1;
    }

    vtable = buf->lpVtbl;
    vtable->SetCurrentPosition(buf, 0);
    level = (g_6a63b8 != 0) ? (int32_t)((struct ObjUntyped *)(4))->Audio_GetCategoryVolume() : 0;
    Audio_SetVolumeFromPercent(rec->sound_id, level, 0);
    vtable->Play(buf, 0, 0, DSBPLAY_LOOPING);

    timer_id = imp_timeSetEvent(0x32, 10, (LPTIMECALLBACK)(void *)Rec6a5ba8_TimeSetEventCallback, 0, TIME_PERIODIC);
    if (timer_id == 0)
        return 1;

    rec->field_0x02c = timer_id;
    rec->field_0x008 = (uint16_t)((rec->field_0x008 & 0xdfff) | 0x1100);
    return 0;
}

/* 0x4691b0 */
uint32_t AM_FASTCALL Table6a5ba8_SetEntryFlag200Or400_4691b0(int32_t arg_1, int32_t arg_2)
{
    int32_t record_addr;
    struct SoundVoice *record;
    uint32_t result = 1;

    AM_TRACE(0x4691b0);
    if (g_6a5bac == 0 || arg_1 == -1)
        return 0;

    record_addr = ((struct ObjUntyped *)(arg_1))->Timer_FindEntryById();
    if (record_addr == -1)
        return result;

    record = (struct SoundVoice *)(uintptr_t)(uint32_t)record_addr;
    if (arg_2 == 0x200) {
        record->field_0x008 = (uint16_t)((record->field_0x008 & 0xfbffU) | 0x0200U);
        result = 0;
    } else if (arg_2 == 0x400) {
        record->field_0x008 = (uint16_t)((record->field_0x008 & 0xfdffU) | 0x0400U);
        result = 0;
    }

    return result;
}

/* 0x469220 */
uint32_t AM_FASTCALL Timer_SetEventFlag(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x469220);

    uint32_t ret_val = 1;
    struct SoundVoice *rec;
    uint16_t flags;

    if (g_6a5bac == 0) {
        return 0;
    }

    if (arg_1 == -1) {
        return 0;
    }

    rec = (struct SoundVoice *)((struct ObjUntyped *)(arg_1))->Timer_FindEvent();

    if ((int32_t)rec == -1) {
        return 1;
    }

    if (arg_2 == 0x200) {
        flags = rec->field_0x008;
        flags = (uint16_t)(flags & 0xfbff) | 0x200;
        rec->field_0x008 = flags;
        ret_val = 0;
    } else if (arg_2 == 0x400) {
        flags = rec->field_0x008;
        flags = (uint16_t)(flags & 0xfdff) | 0x400;
        rec->field_0x008 = flags;
        ret_val = 0;
    }

    return ret_val;
}

/* 0x469290 */
uint32_t ObjUntyped::Timer_KillMmEventAndClearFlags(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t record_addr;
    struct SoundVoice *record;

    AM_TRACE(0x469290);

    if (g_6a5bac == 0 || arg_1 == -1) {
        return 0;
    }

    record_addr = ((struct ObjUntyped *)(arg_1))->Timer_FindEntryById();
    if (record_addr == -1) {
        return 0;
    }

    record = (struct SoundVoice *)(uintptr_t)(uint32_t)record_addr;

    if (record->field_0x02c != 0) {
        imp_timeKillEvent(record->field_0x02c);
    }
    record->field_0x02c = 0;

    if ((record->field_0x008 & 0x1000U) != 0) {
        record->field_0x008 = (uint16_t)(record->field_0x008 & 0xefffU);
    }

    if ((record->field_0x008 & 0x0100U) != 0) {
        record->field_0x008 = (uint16_t)(record->field_0x008 & 0xfeffU);
        if (((struct ObjUntyped *)(record->field_0x018))->DSBuffer_StopIfNonNull() != 0) {
            return 1;
        }
    }

    return 0;
}

/* 0x469320 */
uint32_t ObjUntyped::Timer_KillEvent_469320(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x469320);

    if (g_6a5bac != 0 && arg_1 != -1) {
        int32_t res = ((struct ObjUntyped *)(arg_1))->Timer_FindEvent();
        if (res != -1) {
            struct SoundVoice *sv = (struct SoundVoice *)res;
            if (sv->field_0x02c != 0) {
                imp_timeKillEvent(sv->field_0x02c);
            }
            sv->field_0x02c = 0;

            if ((sv->field_0x008 & 0x1000) == 0x1000) {
                sv->field_0x008 &= 0xefff;
            }

            if ((sv->field_0x008 & 0x100) == 0x100) {
                struct IDirectSoundBuffer *buf = sv->field_0x018;
                sv->field_0x008 &= 0xfeff;
                if (((struct ObjUntyped *)(buf))->DSBuffer_StopIfNonNull() != 0) {
                    return 1;
                }
            }
        }
    }

    return 0;
}

/* 0x4693b0 */
uint32_t ObjUntyped::Timer_KillEntryTimerById_4693b0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4693b0);
    uint32_t eax;
    eax = g_6a5bac;
    uint32_t edi;
    edi = 0;
    uint32_t esi;
    esi = 0;

    if (eax == 0) {
        goto	end;
    }

    if (arg_1 == 0xffffffff) {
        goto	end;
    }

    esi = ((struct ObjUntyped *)(arg_1))->Timer_FindEntryById();

    if (esi == 0xffffffff) {
        goto	end;
    }

    struct NetConnection * obj;
    obj = (struct NetConnection *)esi;

    eax = obj->field_0x02c;

    if (eax != 0) {
        imp_timeKillEvent(eax);
    }

    obj->field_0x02c = 0;

    uint16_t ax;
    ax = obj->field_0x008;

    if ((ax & 0x1000) == 0x1000) {
        ax = ax & 0xefff;
        obj->field_0x008 = ax;
    }

    if ((ax & 0x100) == 0x100) {
        ax = ax & 0xfeff;
        obj->field_0x008 = ax;

        eax = ((struct ObjUntyped *)(obj))->DSBuffer_StopIfNonNull();

        if (eax != 0) {
            goto	end;
        }
    }

    uint16_t cx;
    cx = obj->field_0x008;
    uint32_t edx;
    edx = 1;

    if ((cx & 0x800) == 0x800) {
        edx = 0x801;
    }

    eax = ~edx & cx;
    obj->field_0x008 = (uint16_t)eax;

end:
    eax = edi;
    return eax;
}

/* 0x469470 */
int32_t ObjUntyped::Voice_ReleaseEntryById(void)
{
    int32_t arg_1 = (int32_t)this;
    struct SoundVoice *record;
    struct IDirectSoundBuffer *buffer;
    int32_t record_addr;
    uint32_t result;
    result = 0;

    AM_TRACE(0x469470);
    if (g_6a5bac == 0 || arg_1 == -1)
        return 0;

    record_addr = ((struct ObjUntyped *)(arg_1))->Timer_FindEntryById();
    if (record_addr == -1)
        return 0;
    record = (struct SoundVoice *)(uintptr_t)(uint32_t)record_addr;

    buffer = record->field_0x018;
    record->release_in_progress = 1;
    if (buffer != NULL) {
        result = buffer->lpVtbl->Release(buffer);
        if (result != 0)
            goto	finish;
        record->field_0x018 = NULL;
    }

    ((struct ObjUntyped *)(record->sound_id))->Table4e3ae4_ReleaseRef();
    record->field_0x000 = -1;
    record->sound_id = -1;
    record->field_0x008 = 0;
    record->wave_format = NULL;
    record->buffer_offset = 0;
    record->file_offset = 0;
    record->data_start_offset = 0;
    record->field_0x02c = 0;
    record->buffer_byte_size = 0;
    record->buffer_sixth_bytes = 0;
    record->write_cursor = 0;
    record->previous_play_cursor = 0;
    record->bytes_played = 0;
    record->real_bytes_remaining = 0;
    record->lookup_key = -1;
    g_voiceBufferCount--;
    result = 0;

finish:
    record->release_in_progress = 0;
    return (int32_t)result;
}

/* 0x469510 */
int32_t ObjUntyped::Timer_KillEventById(void)
{
    int32_t arg_1 = (int32_t)this;
    struct SoundVoice *record;
    int32_t record_addr;
    uint32_t timer_id;
    uint32_t result;
    result = 1;

    AM_TRACE(0x469510);
    if (g_6a5bac == 0 || arg_1 == -1)
        return 0;

    record_addr = ((struct ObjUntyped *)(arg_1))->Timer_FindEvent();
    if (record_addr == -1)
        return 0;
    record = (struct SoundVoice *)(uintptr_t)(uint32_t)record_addr;

    timer_id = record->field_0x02c;
    record->release_in_progress = 1;
    if (timer_id != 0)
        imp_timeKillEvent(timer_id);
    record->field_0x02c = 0;

    if ((record->field_0x008 & 0x1000U) != 0) {
        record->field_0x008 = (uint16_t)(record->field_0x008 & 0xefffU);
    }

    if ((record->field_0x008 & 0x100U) != 0) {
        record->field_0x008 = (uint16_t)(record->field_0x008 & 0xfeffU);
        if (((struct ObjUntyped *)(record->field_0x018))->DSBuffer_StopIfNonNull() != 0)
            goto	finish;
    }

    if (record->field_0x018 != NULL) {
        result = record->field_0x018->lpVtbl->Release(record->field_0x018);
        if (result != 0)
            goto	finish;
        record->field_0x018 = NULL;
    }

    record->field_0x000 = -1;
    record->sound_id = -1;
    record->field_0x008 = 0;
    record->wave_format = NULL;
    record->buffer_offset = 0;
    record->file_offset = 0;
    record->data_start_offset = 0;
    record->field_0x02c = 0;
    record->buffer_byte_size = 0;
    record->buffer_sixth_bytes = 0;
    record->write_cursor = 0;
    record->previous_play_cursor = 0;
    record->bytes_played = 0;
    record->real_bytes_remaining = 0;
    record->lookup_key = -1;
    g_voiceBufferCount--;
    result = 0;

finish:
    record->release_in_progress = 0;
    return (int32_t)result;
}

/* 0x469610 */
uint32_t ObjUntyped::IfG6a5bacReleaseEntryFileAndBufferClearG6a5bb0_469610(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x469610);
    if (g_6a5bac != 0) {
        ((struct ObjUntyped *)(arg_1))->Table4e3afc_ReleaseEntryFileAndBuffer();
        g_voiceFileHandle = 0;
    }
    return 0;
}

/* 0x469630 */
int32_t ObjUntyped::Table6a5ba8_GetEntryFrequency(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x469630);
    int32_t eax;
    int32_t ecx = arg_1;

    eax = g_6a5bac;
    if (eax == 0) {
        return 0;
    }
    if (ecx == -1) {
        return 0;
    }
    eax = ((struct ObjUntyped *)(ecx))->Timer_FindEntryById();
    if (eax == -1) {
        return 0;
    }
    int32_t *loc_0 = &ecx;
    eax = DSBuffer_GetFrequency((struct IDirectSoundBuffer *)(*(int32_t **)(eax + 0x18)), (unsigned long *)(loc_0));
    if (eax != 0) {
        return 0;
    }
    return ecx;
}

/* 0x469670 */
uint32_t AM_FASTCALL Table6a5ba8_SetEntryFrequency(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x469670);
    uint32_t eax = g_6a5bac;
    uint32_t esi = 1;
    uint32_t edi = arg_2;

    if (eax == 0) {
        return 0;
    }

    if (arg_1 == -1) {
        return 0;
    }

    eax = ((struct ObjUntyped *)(arg_1))->Timer_FindEntryById();
    if (eax == -1) {
        return 1;
    }

    eax = DSBuffer_SetFrequency((struct IDirectSoundBuffer *)((void *)((struct NetConnection *)eax)->field_0x018), edi);
    if (eax != 0) {
        return 1;
    }

    return 0;
}

/* 0x4696b0 */
int32_t ObjUntyped::Table6a5ba8_GetEntryVolume_4696b0(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t record_addr;
    struct SoundVoice *record;
    long volume = (long)arg_1;

    AM_TRACE(0x4696b0);

    if (g_6a5bac == 0 || arg_1 == -1) {
        return 0;
    }

    record_addr = ((struct ObjUntyped *)(arg_1))->Timer_FindEntryById();
    if (record_addr == -1) {
        return 0;
    }

    record = (struct SoundVoice *)(uintptr_t)(uint32_t)record_addr;
    if (DSBuffer_GetVolume(record->field_0x018, &volume) != 0) {
        return 0;
    }

    return (int32_t)volume;
}

/* 0x4696f0 */
uint32_t AM_FASTCALL Timer_SetEventBufferVolume(int32_t event_id, uint32_t volume)
{
    struct SoundVoice *record;
    int32_t record_addr;

    AM_TRACE(0x4696f0);
    if (g_6a5bac == 0)
        return 0;
    if (event_id == -1)
        return 0;

    record_addr = ((struct ObjUntyped *)(event_id))->Timer_FindEvent();
    if (record_addr == -1)
        return 1;

    record = (struct SoundVoice *)(uintptr_t)(uint32_t)record_addr;
    if (DSBuffer_SetVolume(record->field_0x018, (long)volume) == 0)
        return 0;
    return 1;
}

/* 0x469730 */
int32_t ObjUntyped::Table6a5ba8_GetEntryPan(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x469730);
    int32_t eax;
    int32_t ecx = arg_1;
    int32_t loc_0;

    eax = g_6a5bac;
    if (eax == 0) {
        return 0;
    }
    if (ecx == -1) {
        return 0;
    }
    eax = ((struct ObjUntyped *)(ecx))->Timer_FindEntryById();
    if (eax == -1) {
        return 0;
    }
    loc_0 = ecx;
    eax = DSBuffer_GetPan((struct IDirectSoundBuffer *)((struct NetConnection *)eax)->field_0x018, (long *)(&loc_0));
    if (eax == 0) {
        return loc_0;
    }
    return 0;
}

/* 0x469770 */
uint32_t AM_FASTCALL Table6a5ba8_SetEntryPan(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x469770);
    uint32_t eax = g_6a5bac;
    uint32_t esi = 1;
    uint32_t edi = arg_2;

    if (eax == 0) {
        return 0;
    }

    if (arg_1 == -1) {
        return 0;
    }

    eax = ((struct ObjUntyped *)(arg_1))->Timer_FindEntryById();
    if (eax == -1) {
        return 1;
    }

    eax = DSBuffer_SetPan((struct IDirectSoundBuffer *)((void *)((struct NetConnection *)(eax))->field_0x018), edi);
    if (eax != 0) {
        return 1;
    }

    return 0;
}

/* 0x4697b0 */
void AM_STDCALL Rec6a5ba8_TimeSetEventCallback(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5)
{
    int32_t rec_addr;
    struct SoundVoice *rec;

    (void)arg_2;
    (void)arg_3;
    (void)arg_4;
    (void)arg_5;

    AM_TRACE(0x4697b0);
    if (g_6a5bac == 0 || g_voiceBufferCount == 0 || arg_1 == 0)
        return;

    rec_addr = ((struct ObjUntyped *)((int32_t)arg_1))->Timer_FindEntryByMmEventId();
    if (rec_addr == -1)
        return;

    rec = (struct SoundVoice *)(uintptr_t)rec_addr;
    if ((rec->field_0x008 & 0x0080u) != 0)
        return;

    if (rec->release_in_progress == 0) {
        if (rec->field_0x000 != -1) {
            rec->field_0x008 |= 0x0080u;
            return;
        }
        if (rec->field_0x02c != 0)
            imp_timeKillEvent(rec->field_0x02c);
        rec->field_0x008 |= 0x8000u;
        rec->field_0x02c = 0;
    }

    rec->field_0x008 &= 0xff7fu;
}

static void fill_silence(const struct SoundVoice *sound, void *ptr, DWORD bytes)
{
    uint16_t bits = sound->wave_format->wBitsPerSample;
    if (bits == 8) {
        memset(ptr, 0x80, bytes);
    } else if (bits == 16) {
        memset(ptr, 0, bytes);
    }
}

/* 0x469820 */
void SoundVoice::Voice_RefillBuffer(void)
{
    struct SoundVoice * sound = this;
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
    struct SoundVoice *next;

    AM_TRACE(0x469820);
    buffer = sound->field_0x018;
    if (buffer == NULL) {
        goto	finish;
    }

    IDirectSoundBuffer_GetCurrentPosition(buffer, &play_cursor, &driver_write_cursor);

    previous_cursor = sound->previous_play_cursor;
    if (play_cursor < previous_cursor) {
        advanced = sound->buffer_byte_size - previous_cursor + play_cursor;
    } else {
        advanced = play_cursor - previous_cursor;
    }
    sound->previous_play_cursor = play_cursor;
    sound->bytes_played += advanced;

    write_cursor = sound->write_cursor;
    if (write_cursor == play_cursor) {
        goto	finish;
    }

    if ((sound->field_0x008 & 0x40U) == 0x40U) {
        if (sound->real_bytes_remaining == 0) {
            if ((sound->field_0x008 & 0x8000U) == 0x8000U) {
                goto	finish;
            }
            if (((struct ObjUntyped *)(sound->sound_id))->Timer_KillEvent_469320() != 0) {
                sound->field_0x008 = 0;
                goto	finish;
            }
            if ((sound->field_0x008 & 0x800U) == 0x800U &&
                (sound->field_0x008 & 0x4000U) != 0x4000U) {
                if (((struct ObjUntyped *)(sound->sound_id))->Voice_FillBufferFromStream() != 0) {
                    sound->field_0x008 = 0;
                } else if (((struct ObjUntyped *)(sound->sound_id))->Timer_StartEventTimeSetEvent() != 0) {
                    sound->field_0x008 = 0;
                } else {
                    sound->field_0x008 &= 0xdfffU;
                }
                goto	finish;
            }
            sound->field_0x008 |= 0x8000U;
            if (sound->lookup_key == -1) {
                goto	finish;
            }
            next = (struct SoundVoice *)(uintptr_t)(uint32_t)((struct ObjUntyped *)(sound->lookup_key))->Timer_FindEntryById();
            if (((struct ObjUntyped *)(next->sound_id))->Voice_FillBufferFromStream() != 0) {
                next->field_0x008 = 0;
            } else if (((struct ObjUntyped *)(next->sound_id))->Timer_StartEventTimeSetEvent() != 0) {
                next->field_0x008 = 0;
            } else {
                next->field_0x008 &= 0xdfffU;
            }
            goto	finish;
        }

        if (advanced > sound->real_bytes_remaining) {
            sound->real_bytes_remaining = 0;
        } else {
            sound->real_bytes_remaining -= advanced;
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
            if ((sound->field_0x008 & 0x8000U) != 0x8000U) {
                Voice_ReadFileIntoBufferPadSilence(sound, first_region, first_size, play_cursor);
            } else {
                fill_silence(sound, first_region, first_size);
            }
        }
        if (second_size != 0) {
            if ((sound->field_0x008 & 0x8000U) != 0x8000U) {
                Voice_ReadFileIntoBufferPadSilence(sound, second_region, second_size, play_cursor);
            } else {
                fill_silence(sound, second_region, second_size);
            }
        }
        IDirectSoundBuffer_Unlock(buffer, first_region, first_size,
                                  second_region, second_size);
    }

    sound->write_cursor += advanced;
    if (sound->write_cursor >= sound->buffer_byte_size) {
        sound->write_cursor -= sound->buffer_byte_size;
    }

finish:
    sound->field_0x008 &= 0xff7fU;
    if ((sound->field_0x008 & 0x8000U) == 0x8000U) {
        Audio_SetVolumeFromPercent(sound->sound_id, 0, 0);
    }
}

/* 0x469bd0 */
uint32_t AM_FASTCALL Stream_ReadAtOffset(struct SoundVoice *arg_1, void *arg_2, uint32_t arg_3)
{
  uint32_t to_read;
  struct SoundRecord *rec;
  uint32_t unused_out[2];
  uint32_t file_handle;
  uint32_t got;
  AM_TRACE(0x469bd0);
  if (g_6a5bac == 0U || arg_1->sound_id == -1) {
    return 0U;
  }
  to_read = ((int32_t)arg_3 > arg_1->data_start_offset) ? (uint32_t)arg_1->data_start_offset : arg_3;
  if (Table4e3ae4_FindEntryById(arg_1->sound_id, &rec, unused_out) == 2U) {
    return 1U;
  }
  if (rec == (struct SoundRecord *)(uintptr_t)0xffffffffU) {
    return 1U;
  }
  file_handle = (uint32_t)rec->field_0x010;
  if (lib_fseek(file_handle, (uint32_t)arg_1->buffer_offset, 0U) != 0U) {
    return 1U;
  }
  got = lib_fread((uint32_t)(uintptr_t)arg_2, 1U, to_read, file_handle);
  if ((int32_t)got < (int32_t)arg_3) {
    if ((arg_1->field_0x008 & 0x800U) == 0x800U) {
      while (got < arg_3) {
        if (lib_fseek(file_handle, (uint32_t)arg_1->buffer_offset, 0U) != 0U) {
          return 1U;
        }
        got += lib_fread((uint32_t)(uintptr_t)((uint8_t *)arg_2 + got), 1U, to_read, file_handle);
      }
    } else {
      uint16_t bits = arg_1->wave_format->wBitsPerSample;
      if (bits == 8U) {
        memset((uint8_t *)arg_2 + got, 0x80, arg_3 - got);
      } else if (bits == 16U) {
        memset((uint8_t *)arg_2 + got, 0x00, arg_3 - got);
      }
      arg_1->field_0x008 |= 0x40U;
      arg_1->real_bytes_remaining = to_read;
    }
  }
  arg_1->file_offset = (int32_t)lib_ftell(file_handle);
  arg_1->write_cursor += to_read;
  if (arg_1->write_cursor >= arg_1->buffer_byte_size) {
    arg_1->write_cursor -= arg_1->buffer_byte_size;
  }
  arg_1->field_0x008 |= 0x2000U;
  return 0U;
}

/* 0x469d50 */
uint32_t AM_FASTCALL Voice_ReadFileIntoBufferPadSilence(struct SoundVoice *arg_1, void *arg_2, uint32_t arg_3, uint32_t arg_4)
{
    int32_t avail;
    uint32_t to_read;
    struct SoundRecord *rec;
    uint32_t unused_out[2];
    uint32_t file_handle;
    uint32_t got;

    AM_TRACE(0x469d50);
    if (g_6a5bac == 0U || arg_1->sound_id == -1) {
        return 0U;
    }
    avail = (arg_1->data_start_offset - arg_1->file_offset) + arg_1->buffer_offset;
    to_read = ((int32_t)arg_3 <= avail) ? arg_3 : (uint32_t)avail;

    if (Table4e3ae4_FindEntryById(arg_1->sound_id, &rec, unused_out) == 2U) {
        return 1U;
    }
    if (rec == (struct SoundRecord *)(uintptr_t)0xffffffffU) {
        return 1U;
    }

    file_handle = (uint32_t)rec->field_0x010;
    if ((arg_1->field_0x008 & 0x40U) == 0U &&
        arg_1->file_offset >= arg_1->data_start_offset + arg_1->buffer_offset) {
        uint16_t bits = arg_1->wave_format->wBitsPerSample;
        if (bits == 8U) {
            memset(arg_2, 0x80, arg_3);
        } else if (bits == 16U) {
            memset(arg_2, 0x00, arg_3);
        }
        arg_1->field_0x008 |= 0x40U;
        if (arg_1->write_cursor < arg_4) {
            arg_1->real_bytes_remaining = (arg_1->buffer_byte_size - arg_4) + arg_1->write_cursor;
        } else {
            arg_1->real_bytes_remaining = arg_1->write_cursor - arg_4;
        }
        return 0U;
    }

    if (lib_fseek(file_handle, (uint32_t)arg_1->file_offset, 0U) != 0U) {
        return 1U;
    }
    got = lib_fread((uint32_t)(uintptr_t)arg_2, 1U, to_read, file_handle);
    if ((int32_t)got < (int32_t)arg_3) {
        if ((arg_1->field_0x008 & 0x800U) != 0U) {
            while (got < arg_3) {
                if (lib_fseek(file_handle, (uint32_t)arg_1->file_offset, 0U) != 0U) {
                    return 1U;
                }
                got += lib_fread((uint32_t)(uintptr_t)((uint8_t *)arg_2 + got), 1U, to_read, file_handle);
            }
        } else {
            uint16_t bits = arg_1->wave_format->wBitsPerSample;
            if (bits == 8U) {
                memset((uint8_t *)arg_2 + got, 0x80, arg_3 - got);
            } else if (bits == 16U) {
                memset((uint8_t *)arg_2 + got, 0x00, arg_3 - got);
            }
            arg_1->field_0x008 |= 0x40U;
            if (arg_1->write_cursor < arg_4) {
                arg_1->real_bytes_remaining = (arg_1->buffer_byte_size - arg_4) + arg_1->write_cursor;
            } else {
                arg_1->real_bytes_remaining = arg_1->write_cursor - arg_4;
            }
        }
    }
    arg_1->file_offset = (int32_t)lib_ftell(file_handle);
    return 0U;
}

/* 0x469f50 */
int32_t ObjUntyped::Timer_FindEntryById(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x469f50);
    int32_t result;
    result = -1;
    uint32_t eax;
    uint32_t esi;
    uint32_t edx;

    eax = g_6a5bac;
    if (eax == 0) goto	L_done;
    if (arg_1 == -1) goto	L_done;
    eax = g_6a5ba8;
    if (eax == -1) goto	L_done;
    esi = g_voiceEntryCount;
    edx = 0;
    if (esi <= 0) goto	L_check_done;
    do {
        if (*(int32_t *)eax == arg_1) break;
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
int32_t ObjUntyped::Timer_FindEvent(void)
{
    int32_t event_id = (int32_t)this;
    AM_TRACE(0x469f90);

    uint32_t edx;
    edx = g_6a5bac;
    uint32_t eax;
    eax = 0xffffffff;

    if (edx == 0)
        return -1;
    if (event_id == -1)
        return -1;

    eax = g_6a5ba8;
    if (eax == 0xffffffff)
        return -1;

    uint32_t esi;
    esi = g_voiceEntryCount;
    edx = 0;

    if (esi == 0)
        goto	L_check;

    do {
        if (((struct SoundVoice *)eax)->sound_id == event_id)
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
int32_t Timer_FindFreeEntry(void)
{
    struct SoundVoice *rec;
    uint32_t index;
    uint32_t count;

    AM_TRACE(0x469fd0);

    if (g_6a5bac == 0) {
        return -1;
    }
    if (g_6a5ba8 == 0xffffffffu) {
        return -1;
    }

    rec = (struct SoundVoice *)(uintptr_t)g_6a5ba8;
    count = g_voiceEntryCount;
    index = 0;

    if (count != 0) {
        do {
            if (rec->field_0x000 == -1) {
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
int32_t ObjUntyped::Timer_FindEntryByMmEventId(void)
{
    int32_t arg_1 = (int32_t)this;
    struct SoundVoice *rec;
    uint32_t index;
    uint32_t count;

    AM_TRACE(0x46a010);
    if (g_6a5bac == 0)
        return -1;
    if (arg_1 == 0)
        return -1;
    if (g_6a5ba8 == 0xffffffff)
        return -1;

    rec = (struct SoundVoice *)(uintptr_t)g_6a5ba8;
    count = g_voiceEntryCount;
    index = 0;
    if (count != 0) {
        do {
            if (rec->field_0x02c == (uint32_t)arg_1)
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
uint32_t AM_FASTCALL Table6a5b90_LookupValueByKeyOff_46a050(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x46a050);

    uint32_t *table = (uint32_t *)(uintptr_t)g_6a5bac;

    if (table == NULL) {
        return 0xffffffff;
    }

    if (arg_1 == -1) {
        return 0xffffffff;
    }

    uint32_t *base = (uint32_t *)(uintptr_t)g_firstFileBlock;
    uint32_t count = base[1];
    uint32_t index = 0;
    uint32_t *entry = &base[2];

    if (*entry != (uint32_t)arg_1) {
        while (index < count) {
            index++;
            entry += 2;
            if (*entry == (uint32_t)arg_1) {
                break;
            }
        }
    }

    if (base[index * 2 + 2] != (uint32_t)arg_1) {
        return 0xffffffff;
    }

    uint32_t result_idx = index + (uint32_t)arg_2;

    if (result_idx >= count) {
        return 0xffffffff;
    }

    return base[result_idx * 2 + 3];
}

/* 0x46a0a0 */
uint32_t ObjUntyped::Timer_HasEntryWithMmEventId(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x46a0a0);
    uint32_t edx;
    edx = g_6a5bac;
    uint32_t eax;
    eax = 0;
    uint32_t edi_saved;
    uint32_t esi_saved;

    esi_saved = 0;
    edi_saved = 0;

    if (edx == 0) {
        goto	end;
    }
    if (arg_1 == 0) {
        goto	end;
    }

    {
        uint32_t edi;
        edi = g_voiceEntryCount;
        uint32_t esi;
        esi = g_6a5ba8;
        uint32_t edx;
        edx = 0;

        if (edi != 0) {
            esi += 0x2c;
            while (1) {
                if (*(uint32_t *)esi == arg_1) {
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
uint32_t AM_FASTCALL Timer_SetEntryField48ById(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x46a0f0);
    uint32_t v0 = g_6a5bac;
    if (v0 != 0 && arg_1 != -1) {
        int32_t v1 = ((struct ObjUntyped *)(arg_1))->Timer_FindEntryById();
        if (v1 != -1) {
            struct NetConnection *obj = (struct NetConnection *)v1;
            obj->field_0x048 = arg_2;
        }
    }
    return 0;
}

/* 0x46a120 */
int32_t ObjUntyped::Timer_GetEntryField48ById(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x46a120);
    int32_t esi = -1;
    if (g_6a5bac != 0 && arg_1 != -1) {
        int32_t eax = ((struct ObjUntyped *)(arg_1))->Timer_FindEntryById();
        if (eax != -1) {
            struct Obj4490d0 *p = (struct Obj4490d0 *)eax;
            if (p->field_0x048 != -1) {
                esi = p->field_0x048;
            }
        }
    }
    return esi;
}

/* 0x46a150 */
uint32_t Voice_GetVolume_46a150(void)
{
    AM_TRACE(0x46a150);
    return g_voiceVolume;
}

/* 0x46a160 */
uint32_t ObjUntyped::Voice_ApplyVolumeToAllEntries(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x46a160);
    uint32_t eax;
    eax = g_6a5bac;
    uint32_t ebx;
    ebx = arg_1;
    uint32_t edi;
    edi = 0;
    uint32_t esi;

    g_voiceVolume = ebx;

    if (eax == 0) {
        goto	end;
    }

    eax = g_6a5ba8;
    if (eax == 0xffffffff) {
        goto	end;
    }

    uint32_t ecx;
    ecx = g_voiceEntryCount;
    if ((int32_t)ecx <= 0) {
        goto	end;
    }

    esi = eax + 4;

    do {
        uint32_t ptr;
        ptr = *(uint32_t *)esi;
        if (ptr != 0xffffffff) {
            Audio_SetVolumeFromPercent((int32_t)ptr, (int32_t)ebx, 0);
        }
        esi += 0x4c;
        edi++;
    } while ((int32_t)edi < (int32_t)ecx);

end:
    return 0;
}

/* 0x46a1b0 */
uint32_t g_4d3b00_Get_46a1b0(void)
{
    AM_TRACE(0x46a1b0);
    return g_4d3b00;
}

/* 0x46a1c0 */
uint32_t ObjUntyped::fn_46a1c0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x46a1c0);
    g_4d3b00 = arg_1;
    return 0;
}

#define VOICE_TAG_CPRY 0x52595043u
#define VOICE_TAG_VTXT 0x54585456u

/* 0x46a1d0 */
void Voice_Load(void)
{
    AM_TRACE(0x46a1d0);
    uint32_t length;
    uint32_t size;
    uint32_t chunk_length;
    uint32_t tag;
    uint32_t number;
    char skip[260];
    char *text;
    int done;

    ((struct ObjUntyped *)((int32_t)s_4ab2a4))->DriveManager_ChdirDotThenPath();
    g_6a5b98 = lib_fopen((uint32_t)s_4d3b20, (uint32_t)a_4abaf8);
    if (g_6a5b98 == 0) {
        return;
    }
    g_6a63bc = 1;
    File_ReadChecked((uint32_t)&tag, 1, 4, g_6a5b98, (uint32_t)s_4d3b04, 0xdcd);
    if (tag == VOICE_TAG_CPRY) {
        File_ReadChecked((uint32_t)&length, 1, 4, g_6a5b98, (uint32_t)s_4d3b04, 0xdd8);
        File_ReadChecked((uint32_t)skip, 1, length, g_6a5b98, (uint32_t)s_4d3b04, 0xdde);
        if (File_ScanToDword((struct CrtFile *)((int32_t)g_6a5b98), VOICE_TAG_VTXT) != 0) {
            done = 0;
            do {
                File_ReadChecked((uint32_t)&chunk_length, 1, 4, g_6a5b98, (uint32_t)s_4d3b04, 0xdeb);
                File_ReadChecked((uint32_t)&number, 1, 4, g_6a5b98, (uint32_t)s_4d3b04, 0xdf1);
                File_ReadChecked((uint32_t)&length, 1, 4, g_6a5b98, (uint32_t)s_4d3b04, 0xdf7);
                size = length + 1;
                text = (char *)lib_malloc(size);
                File_ReadChecked((uint32_t)text, 1, length, g_6a5b98, (uint32_t)s_4d3b04, 0xe01);
                text[length] = 0;
                g_6a5bb8[g_voiceTableCount].lookup_id = number;
                g_6a5bb8[g_voiceTableCount].text = text;
                g_voiceTableCount++;
                if (File_FindChunk((struct CrtFile *)((int32_t)g_6a5b98), VOICE_TAG_VTXT) == 0) {
                    done = 1;
                }
            } while (!done);
        }
    }
    if (g_6a5b98 != 0) {
        lib_fclose((int32_t)g_6a5b98);
        g_6a5b98 = 0;
    }
}

/* 0x46a3a0 */
uint32_t Table6a5bb8_FreeBuffersAndInvalidate(void)
{
    AM_TRACE(0x46a3a0);
    uint32_t eax;
    uint32_t edi;
    uint32_t esi;
    uint32_t ebx;

    eax = g_6a63bc;
    if (eax == 0) {
        return 0;
    }

    eax = g_voiceTableCount;
    edi = 0;
    if ((int32_t)eax <= 0) {
        return 0;
    }

    esi = (uint32_t)a_6a5bbc;
    ebx = 0xffffffff;

    do {
        lib_free((void *)*(uint32_t *)esi);
        eax = g_voiceTableCount;
        *(uint32_t *)esi = 0;
        edi++;
        esi += 8;
        *(uint32_t *)(a_6a5bb8 + edi * 8) = ebx;
    } while ((int32_t)edi < (int32_t)eax);

    return 0;
}

/* 0x46a3f0 */
uint32_t ObjUntyped::Table6a5bb8_LookupValueByKey(void)
{
    int32_t key = (int32_t)this;
    AM_TRACE(0x46a3f0);
    int32_t idx;
    int found;

    if (g_6a63bc == 0) {
        return 0;
    }

    idx = 0;
    found = 0;
    while (idx < (int32_t)g_voiceTableCount) {
        if (g_6a5bb8[idx].lookup_id == (uint32_t)key) {
            found = 1;
            break;
        }
        idx++;
    }

    if (found != 0) {
        return (uint32_t)g_6a5bb8[idx].text;
    }
    return 0;
}

/* 0x46a440 */
uint32_t AM_FASTCALL Voice_CreateBufferFromWave_Forward_46a440(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
    AM_TRACE(0x46a440);
    return Voice_CreateBufferFromWave(arg_1, arg_2, arg_3, arg_4);
}

/* 0x46a460 */
uint32_t ObjUntyped::Timer_KillEventByIdAndCall402b40(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x46a460);
    int32_t esi = (int32_t)arg_1;
    int32_t eax;

    eax = ((struct ObjUntyped *)(esi))->Timer_KillEventById();
    eax = ((struct ObjUntyped *)(esi))->Table4d8108_ClearEntryById();
    return (uint32_t)eax;
}

/* 0x46a480 */
uint32_t ObjUntyped::Timer_ProcessEvent_46a480(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x46a480);
    uint32_t edi;
    edi = (uint32_t)arg_1;
    uint16_t ax;
    uint32_t esi;
    uint32_t ecx;
    int32_t eax;

    if (edi == 0xffffffff) {
        goto	end;
    }

    ax = ((struct ObjUntyped *)(edi))->Timer_GetEventFlags();
    esi = (uint32_t)ax;

    if ((esi & 0x80) != 0x80) {
        goto	check_4000;
    }

    ecx = esi & 0x8000;
    if (ecx != 0x8000) {
        ecx = edi;
        eax = ((struct ObjUntyped *)(ecx))->Timer_FindEvent();
        if (eax == 0) {
            goto	check_4000;
        }
        ecx = eax;
        ((struct SoundVoice *)(ecx))->Voice_RefillBuffer();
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
    ((struct ObjUntyped *)(ecx))->Timer_KillEventByIdAndCall402b40();

end:
    return 0;
}

/* 0x46a4f0 */
void Timer_ProcessEvents(void)
{
    struct SoundVoice *rec;
    uint32_t i;

    AM_TRACE(0x46a4f0);

    if (g_6a5ba8 == 0xffffffffu)
        return;

    rec = (struct SoundVoice *)(uintptr_t)g_6a5ba8;
    for (i = 0; i < g_voiceEntryCount; i++, rec++) {
        int32_t sound_id = rec->sound_id;
        if (sound_id != -1) {
            uint16_t flags = (uint16_t)((struct ObjUntyped *)((uint32_t)sound_id))->Timer_GetEventFlags();
            if ((flags & 0x0080u) != 0 && (flags & 0x8000u) == 0) {
                ((struct SoundVoice *)((int32_t)(uintptr_t)rec))->Voice_RefillBuffer();
            }
            if ((flags & 0x4000u) != 0 && (flags & 0x8000u) != 0) {
                ((struct ObjUntyped *)((uint32_t)sound_id))->Timer_KillEventByIdAndCall402b40();
            }
        }
    }
}

/* 0x46a580 */
uint16_t ObjUntyped::Timer_GetEventFlags(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t rec_addr;
    struct SoundVoice *rec;

    AM_TRACE(0x46a580);
    rec_addr = ((struct ObjUntyped *)(arg_1))->Timer_FindEvent();
    if (rec_addr == -1) {
        return 0;
    }
    rec = (struct SoundVoice *)(uintptr_t)rec_addr;
    return rec->field_0x008;
}
