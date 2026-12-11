#include <windows.h>
#include <math.h>
#include <dsound.h>
#include "game.h"
#include "globals.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "globals_auto.h"
#include "imports_auto.h"
#include "imports.h"
#include "input.h"

#include "hybrid/017_file.h"

/* 0x40f1c0 */
uint32_t ObjUntyped::Table4e3ad0_AllocAndInitEntries(void)
{
    uint32_t count = (uint32_t)this;
    AM_TRACE(0x40f1c0);
    struct SoundEntry *rec;
    uint32_t i;

    g_fileTableEntryCount = count;
    g_4e3adc = 0;
    g_4e3ac0 = 0;
    g_4e3acc = 0x13880;
    g_4e3ac8 = 0;

    rec = (struct SoundEntry *)(uintptr_t)lib_malloc(count * (uint32_t)sizeof(*rec));
    g_4e3ad0_recs = rec;
    if (rec == 0)
        return 1;

    for (i = 0; i < g_fileTableEntryCount; ++i, ++rec) {
        rec->busy_lock_flag = 0;
        rec->id = -1;
        rec->field_0x014 = -1;
        rec->field_0x004 = -1;
        rec->field_0x008 = 0;
        rec->field_0x020 = 0;
        rec->field_0x024 = 0;
        rec->owned_heap_buffer = 0;
        rec->field_0x018 = 0;
    }

    g_keyValueBuffer = 0;
    g_4e3ad8 = 0;
    return 0;
}

/* 0x40f250 */
void Table4e3ad0_FreeAllAndCloseFile(void)
{
    AM_TRACE(0x40f250);

    if (g_4e3ac8 == 0) {
        return;
    }

    struct SoundEntry *rec = g_4e3ad0_recs;
    if (rec != (struct SoundEntry *)(intptr_t)-1) {
        uint32_t i = 0;
        if (g_fileTableEntryCount != 0) {
            do {
                if (rec->field_0x014 != -1) {
                    ((struct ObjUntyped *)(rec->id))->Table4e3ad0_FreeEntryById();
                }
                rec++;
                i++;
            } while (i < g_fileTableEntryCount);
        }
        if (g_keyValueBuffer != 0) {
            lib_free((void *)(uintptr_t)g_keyValueBuffer);
            g_keyValueBuffer = 0;
        }
    }

    lib_free(g_4e3ad0_recs);
    g_4e3ad0_recs = (struct SoundEntry *)(intptr_t)-1;

    uint32_t f = g_4e3ad8;
    if (f != 0) {
        lib_fclose((int32_t)f);
        g_4e3ad8 = 0;
    }

    g_4e3ac8 = 0;
}

/* 0x40f2f0 */
uint32_t ObjUntyped::File_OpenAndReadBlock810(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x40f2f0);
    uint32_t esi = arg_1;
    uint32_t edi = 0xffffffff;
    uint32_t eax;

    eax = lib_fopen(esi, (unsigned int)(a_4abaf8));
    g_4e3ad8 = eax;
    if (eax != 0) {
        eax = lib_malloc(0x810);
        g_keyValueBuffer = eax;
        if (eax != 0) {
            eax = lib_fread(g_keyValueBuffer, 0x810, 1, g_4e3ad8);
            if (eax == 1) {
                eax = StringTable4e3afc_FindOrAddByTagAndText(g_4e3ad8, (void *)(esi));
                edi = eax;
            } else {
                if (g_4e3ad8 != 0) {
                    lib_fclose(g_4e3ad8);
                }
                g_4e3ad8 = 0;
                return 0xffffffff;
            }
        }
    }

    return edi;
}

/* 0x40f380 */
uint32_t Buf4e3ad4_GetDword4(void)
{
    struct KeyValueBuffer *obj;

    AM_TRACE(0x40f380);

    obj = (struct KeyValueBuffer *)(uintptr_t)g_keyValueBuffer;
    if (obj != NULL) {
        return obj->field_0x004;
    }
    return 0;
}

/* 0x40f390 */
int32_t AM_FASTCALL Audio_CreateSoundBufferFromWave(uint32_t arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4)
{
    AM_TRACE(0x40f390);
    struct SoundEntry * slot;
    slot = 0;
    struct SoundRecord *wave;
    int32_t index;
    index = -1;
    IDirectSound *sound;
#ifdef _MSC_VER
    struct {
        DWORD dwSize;
        DWORD dwFlags;
        DWORD dwBufferBytes;
        DWORD dwReserved;
        LPWAVEFORMATEX lpwfxFormat;
    } desc;
#else
    DSBUFFERDESC1 desc;
#endif
    void *audio;
    DWORD audio_bytes;
    uint32_t handle;
    uint32_t position;

    if (g_4e3ac8 == 0 || arg_2 == -1 || g_4e3ac0 == g_fileTableEntryCount)
        goto	done;
    sound = (IDirectSound *)(uintptr_t)Audio_GetGlobalPtr4e3af4_4104d0();
    if (sound == 0)
        goto	done;
    handle = Buf4e3ad4_GetValueByKeyAndOffset(arg_2, arg_3);
    if (handle == 0xffffffff)
        goto	done;

    index = Audio_LoadWave(arg_2, arg_4, arg_1, &handle);
    if (index == -1)
        goto	fail;
    slot = (struct SoundEntry *)(uintptr_t)Table4e3ad0_FindFreeEntry();
    if (slot == (struct SoundEntry *)(uintptr_t)-1)
        goto	fail;

    if (Table4e3ae4_FindEntryById(index, &wave, &position) == 2) {
        index = -1;
        goto	done;
    }

    slot->id = arg_2;
    slot->field_0x004 = g_4e3acc;
    g_4e3acc++;
    slot->field_0x014 = index;
    slot->field_0x008 = (uint16_t)arg_4;
    slot->field_0x020 = wave->field_0x018;

    desc.dwSize = sizeof(desc);
    desc.dwFlags = 0xe2;
    desc.dwBufferBytes = slot->field_0x020;
    desc.dwReserved = 0;
    desc.lpwfxFormat = &wave->wave_format;

    if (IDirectSound_CreateSoundBuffer(sound, (LPCDSBUFFERDESC)&desc, &slot->field_0x018, NULL) != 0)
        goto	done;
    if (IDirectSoundBuffer_Lock(slot->field_0x018, 0, slot->field_0x020, &audio, &audio_bytes,
                                NULL, NULL, 0) != 0)
        goto	done;
    if (lib_fseek(wave->field_0x010, wave->resource_size, 0) != 0)
        goto	done;
    if (lib_fread((uint32_t)(uintptr_t)audio, 1, audio_bytes, wave->field_0x010) != audio_bytes)
        goto	done;
    if (IDirectSoundBuffer_Unlock(slot->field_0x018, audio, audio_bytes, NULL, 0) != 0)
        goto	fail;

    g_4e3ac0++;
    if (g_4e3adc < g_4e3ac0)
        g_4e3adc = g_4e3ac0;
    goto	done;

fail:
    if (slot == 0)
        return index;
    if (slot != (struct SoundEntry *)(uintptr_t)-1) {
        slot->field_0x014 = -1;
        slot->field_0x004 = -1;
        slot->field_0x008 = 0;
        slot->field_0x020 = 0;
        if (slot->field_0x018 != 0 && IDirectSoundBuffer_Release(slot->field_0x018) != 0)
            goto	done;
    }
    if (index != -1)
        ((struct ObjUntyped *)(index))->Table4e3ae4_ReleaseRef();
    slot = 0;

done:
    if (slot != 0)
        index = slot->field_0x004;
    return index;
}

/* 0x40f5b0 */
uint32_t fn_40f5b0(void)
{
    AM_TRACE(0x40f5b0);
    return 1;
}

/* 0x40f5c0 */
uint32_t fn_40f5c0(void)
{
    AM_TRACE(0x40f5c0);
    return 1;
}

/* 0x40f5d0 */
uint32_t ObjUntyped::Table4e3ad0_PlayEntry(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t rec_addr;
    struct SoundEntry *rec;
    IDirectSoundBuffer *buf;
    const IDirectSoundBufferVtbl *vtable;
    int32_t level = 0;
    DWORD play_flags;

    AM_TRACE(0x40f5d0);

    if (g_4e3ac8 == 0 || arg_1 == -1) {
        return 0;
    }

    rec_addr = ((struct ObjUntyped *)(arg_1))->Table4e3ad0_FindEntryByKey0();
    if (rec_addr == -1) {
        return 1;
    }

    rec = (struct SoundEntry *)(uintptr_t)rec_addr;
    buf = rec->field_0x018;
    vtable = buf->lpVtbl;
    vtable->SetCurrentPosition(buf, 0);

    if (g_4b280c != 0) {
        level = (int32_t)((struct ObjUntyped *)(1))->Audio_GetCategoryVolume();
    }

    Audio_SetVolumeFromPercent(rec->field_0x004, level, 0);

    play_flags = ((rec->field_0x008 & 0x0800u) == 0x0800u) ? 1u : 0u;
    vtable->Play(buf, 0, 0, play_flags);

    rec->field_0x008 |= 0x0100u;
    return 0;
}

/* 0x40f650 */
uint32_t ObjUntyped::Table4e3ac8_RestartEntryPlayback(void)
{
    int32_t arg_1 = (int32_t)this;
    struct SoundEntry *record;
    struct IDirectSoundBuffer *buffer;
    uint32_t level;

    AM_TRACE(0x40f650);
    if (g_4e3ac8 == 0 || arg_1 == -1)
        return 0;

    record = (struct SoundEntry *)(uintptr_t)((struct ObjUntyped *)(arg_1))->Table4e3ac8_FindEntryByKey4();
    if ((int32_t)(uintptr_t)record == -1)
        return 1;

    buffer = record->field_0x018;
    IDirectSoundBuffer_SetCurrentPosition(buffer, 0);
    if (g_4b280c != 0)
        level = ((struct ObjUntyped *)(1))->Audio_GetCategoryVolume();
    else
        level = (uint32_t)arg_1;
    Audio_SetVolumeFromPercent(record->field_0x004, (int32_t)level, 0);
    IDirectSoundBuffer_Play(buffer, 0, 0, (record->field_0x008 & 0x800) != 0 ? 1 : 0);
    record->field_0x008 |= 0x100;
    return 0;
}

/* 0x40f6d0 */
uint32_t AM_FASTCALL Table4e3ac8_PlayEntryByField14(int32_t arg_1, uint32_t unused)
{
    struct SoundEntry *record;
    struct IDirectSoundBuffer *buffer;
    uint32_t level;

    (void)unused;
    AM_TRACE(0x40f6d0);
    if (g_4e3ac8 == 0 || arg_1 == -1)
        return 0;

    record = (struct SoundEntry *)(uintptr_t)((struct ObjUntyped *)(arg_1))->Table4e3ac8_FindEntryByField14();
    if ((int32_t)(uintptr_t)record == -1)
        return 1;

    buffer = record->field_0x018;
    IDirectSoundBuffer_SetCurrentPosition(buffer, 0);
    level = (g_4b280c != 0) ? ((struct ObjUntyped *)(1))->Audio_GetCategoryVolume() : (uint32_t)arg_1;
    Audio_SetVolumeFromPercent(record->field_0x004, (int32_t)level, 0);
    IDirectSoundBuffer_Play(buffer, 0, 0,
                            (record->field_0x008 & 0x0800u) != 0 ? 1u : 0u);
    record->field_0x008 |= 0x0100u;
    return 0;
}

/* 0x40f750 */
uint32_t AM_FASTCALL Table4e3ad0_SetEntryFlag200Or400_40f750(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x40f750);

    uint32_t eax;
    eax = g_4e3ac8;
    uint32_t esi;
    esi = 1;
    uint32_t edi;
    edi = arg_2;

    if (eax == 0) {
        goto	label_40f7aa;
    }

    if (arg_1 == -1) {
        goto	label_40f7aa;
    }

    eax = ((struct ObjUntyped *)(arg_1))->Table4e3ad0_FindEntryByKey0();
    if (eax == (uint32_t)(-1)) {
        goto	label_40f7ac;
    }

    if (edi == 0x200) {
        uint16_t cx;
        cx = *(uint16_t *)&((struct ObjE4 *)eax)->field_0x008;
        cx = (uint16_t)(cx & 0xfbff);
        cx |= 0x200;
        *(uint16_t *)&((struct ObjE4 *)eax)->field_0x008 = cx;
        esi = 0;
        goto	label_40f7ae;
    }

    if (edi != 0x400) {
        goto	label_40f7ac;
    }

    {
        uint16_t dx;
        dx = *(uint16_t *)&((struct ObjE4 *)eax)->field_0x008;
        dx = (uint16_t)(dx & 0xfdff);
        dx |= 0x400;
        *(uint16_t *)&((struct ObjE4 *)eax)->field_0x008 = dx;
    }

label_40f7aa:
    esi = 0;

label_40f7ac:
    eax = esi;

label_40f7ae:
    return eax;
}

/* 0x40f7c0 */
uint32_t ObjUntyped::Table4e3ad0_StopEntryBuffer(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x40f7c0);
    uint32_t esi;
    uint32_t eax;

    eax = g_4e3ac8;
    if (eax == 0) {
        esi = 0;
        goto	L_done;
    }
    if (arg_1 == -1) {
        esi = 0;
        goto	L_done;
    }
    eax = ((struct ObjUntyped *)(arg_1))->Table4e3ad0_FindEntryByKey0();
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
uint32_t ObjUntyped::Audio_StopEntryByKey_40f7f0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x40f7f0);
    uint32_t result = 1;
    if (g_4e3ac8 == 0) {
        result = 0;
    } else if (arg_1 == -1) {
        result = 0;
    } else {
        int32_t tmp = ((struct ObjUntyped *)(arg_1))->Table4e3ac8_FindEntryByKey4();
        if (tmp == -1) {
            result = 0;
        } else {
            uint32_t tmp2 = ((struct ObjUntyped *)((void *)((struct NetConnection *)tmp)->field_0x018))->DSBuffer_StopIfNonNull();
            if (tmp2 == 0) {
                result = 0;
            }
        }
    }
    return result;
}

/* 0x40f820 */
uint32_t ObjUntyped::Table4e3ad0_ClearFlagsByKey_40f820(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t rec_addr;
    struct SoundEntry *rec;
    uint16_t flags;
    uint32_t mask;

    AM_TRACE(0x40f820);

    if (g_4e3ac8 == 0 || arg_1 == -1)
        return 0;

    rec_addr = ((struct ObjUntyped *)(arg_1))->Table4e3ad0_FindEntryByKey0();
    if (rec_addr == -1)
        return 1;

    rec = (struct SoundEntry *)(uintptr_t)rec_addr;
    if ((rec->field_0x008 & 0x0100u) == 0x0100u) {
        if (((struct ObjUntyped *)(rec->field_0x018))->DSBuffer_StopIfNonNull() != 0)
            return 1;
    }

    flags = rec->field_0x008;
    mask = 0x0001u;
    if ((flags & 0x0800u) == 0x0800u)
        mask = 0x0801u;
    rec->field_0x008 = (uint16_t)(flags & ~mask);
    return 0;
}

/* 0x40f890 */
int32_t ObjUntyped::Table4e3ad0_FreeEntryById(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t rec_addr;
    rec_addr = -1;
    struct SoundEntry * rec;
    rec = NULL;
    int32_t result;
    result = 0;

    AM_TRACE(0x40f890);

    if (g_4e3ac8 != 0 && arg_1 != -1) {
        rec_addr = ((struct ObjUntyped *)(arg_1))->Table4e3ad0_FindEntryByKey0();
        if (rec_addr != -1) {
            void *buf;

            rec = (struct SoundEntry *)(uintptr_t)rec_addr;
            buf = rec->owned_heap_buffer;
            rec->busy_lock_flag = 1;
            if (buf != NULL) {
                lib_free(buf);
            }
            if (rec->field_0x018 != NULL) {
                uint32_t refcnt;
                refcnt = IDirectSoundBuffer_Release(rec->field_0x018);
                if (refcnt != 0) {
                    result = (int32_t)refcnt;
                    goto	done;
                }
            }
            Table4d8108_ReleaseEntryByKey(rec->field_0x004, (uint32_t)rec->field_0x014);
            rec->id = -1;
            rec->field_0x014 = -1;
            rec->field_0x004 = -1;
            rec->field_0x008 = 0;
            rec->field_0x020 = 0;
            rec->field_0x024 = 0;
            rec->owned_heap_buffer = NULL;
            rec->field_0x018 = NULL;
            g_4e3ac0--;
        }
    }

done:
    if (rec_addr != -1) {
        rec->busy_lock_flag = 0;
    }

    return result;
}

/* 0x40f920 */
int32_t ObjUntyped::Table4e3ac8_ReleaseEntry(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t record_address = -1;
    struct NetConnection *record;

    AM_TRACE(0x40f920);
    if (g_4e3ac8 != 0 && arg_1 != -1) {
        record_address = ((struct ObjUntyped *)(arg_1))->Table4e3ac8_FindEntryByKey4();
        if (record_address != -1) {
            record = (struct NetConnection *)(uintptr_t)(uint32_t)record_address;
            int32_t allocation = record->field_0x01c;
            record->field_0x010 = 1;

            if (allocation != 0)
                lib_free((void *)(uintptr_t)(uint32_t)allocation);

            if (record->field_0x018 != 0) {
                struct release_vtable {
                    void *slots[2];
                    AM_THISCALL uint32_t (*release)(void *, void *);
                } *vtable = *(struct release_vtable **)(uintptr_t)(uint32_t)record->field_0x018;
                uint32_t result = (((struct ObjUntyped *)(vtable))->*am_pmf_at((const void *)(vtable->release), (uint32_t (ObjUntyped::**)(void *))0))((void *)(uintptr_t)(uint32_t)record->field_0x018);
                if (result != 0) {
                    record->field_0x010 = 0;
                    return (int32_t)result;
                }
            }

            ((struct ObjUntyped *)((uint32_t)record->field_0x014))->Table4e3ae4_ReleaseRef();
            record->field_0x000 = -1;
            record->field_0x014 = -1;
            record->field_0x004 = -1;
            *(uint16_t *)(void *)&record->field_0x008 = 0;
            record->field_0x020 = 0;
            record->field_0x024 = 0;
            record->field_0x01c = 0;
            record->field_0x018 = 0;
            g_4e3ac0--;
        }
    }

    if (record_address != -1)
        ((struct NetConnection *)(uintptr_t)(uint32_t)record_address)->field_0x010 = 0;
    return 0;
}

/* 0x40f9b0 */
int32_t AM_FASTCALL Table4e3ac8_ReleaseEntryByField14(int32_t arg_1, uint32_t arg_2)
{
    int32_t rec_addr;
    rec_addr = -1;
    int32_t result;
    result = 0;
    struct SoundEntry *rec;
    void *buffer;

    (void)arg_2;
    AM_TRACE(0x40f9b0);

    if (g_4e3ac8 != 0 && arg_1 != -1) {
        rec_addr = ((struct ObjUntyped *)(arg_1))->Table4e3ac8_FindEntryByField14();
        if (rec_addr != -1) {
            rec = (struct SoundEntry *)(uintptr_t)(uint32_t)rec_addr;
            buffer = rec->owned_heap_buffer;
            rec->busy_lock_flag = 1;
            if (buffer != NULL)
                lib_free(buffer);
            if (rec->field_0x018 != NULL) {
                uint32_t release_result;
                release_result = IDirectSoundBuffer_Release(rec->field_0x018);
                if (release_result != 0) {
                    result = (int32_t)release_result;
                    goto	done;
                }
            }
            ((struct ObjUntyped *)(rec->field_0x004))->Table4e3ae4_ReleaseRef();
            rec->field_0x014 = -1;
            rec->field_0x004 = -1;
            rec->field_0x008 = 0;
            rec->field_0x020 = 0;
            rec->field_0x024 = 0;
            rec->owned_heap_buffer = NULL;
            rec->field_0x018 = NULL;
            g_4e3ac0--;
        }
    }

done:
    if (rec_addr != -1)
        rec->busy_lock_flag = 0;
    return result;
}

/* 0x40fa40 */
uint32_t ObjUntyped::Table4e3ac8_ReleaseFlaggedEntryByKey(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t loc_0 = arg_1;

    AM_TRACE(0x40fa40);
    if (g_4e3ac8 != 0 && arg_1 != -1) {
        int32_t record_address = ((struct ObjUntyped *)(arg_1))->Table4e3ac8_FindEntryByKey4();
        if (record_address != -1) {
            struct NetConnection *record = (struct NetConnection *)(uintptr_t)record_address;
            uint16_t flags = *(uint16_t *)(void *)&record->field_0x008;
            if ((flags & 0x4000U) == 0x4000U &&
                (flags & 0x0100U) == 0x0100U) {
                void *interface_object = (void *)(uintptr_t)record->field_0x018;
                struct submit_vtable {
                    void *slots[9];
                    AM_THISCALL uint32_t (*submit)(void *, void *, int32_t *);
                };
                struct submit_vtable *vtable =
                    *(struct submit_vtable **)interface_object;
                uint32_t result = (((struct ObjUntyped *)(vtable))->*am_pmf_at((const void *)(vtable->submit), (uint32_t (ObjUntyped::**)(void *, int32_t *))0))(interface_object, &loc_0);
                if (result == 0 && loc_0 != 1) {
                    ((struct ObjUntyped *)(arg_1))->Table4e3ac8_ReleaseEntry();
                    ((struct ObjUntyped *)(arg_1))->Table4d8108_ClearEntryById();
                }
            }
        }
    }
    return 0;
}

/* 0x40fab0 */
uint32_t Table4e3ac8_ReleaseAllFlaggedEntries(void)
{
    AM_TRACE(0x40fab0);

    if (g_4e3ac8 == 0) {
        return 0;
    }

    struct SoundEntry *recs = g_4e3ad0_recs;
    if ((uintptr_t)recs == 0xffffffffu) {
        return 0xffffffffu;
    }

    if ((int32_t)g_fileTableEntryCount <= 0) {
        return (uint32_t)(uintptr_t)recs;
    }

    int32_t i = 0;
    struct SoundEntry *rec = recs;
    uint32_t count;

    do {
        if (rec->field_0x004 != -1) {
            uint16_t flags = rec->field_0x008;
            if ((flags & 0x4000u) == 0x4000u && (flags & 0x0100u) == 0x0100u) {
                DWORD status = 0;
                if (IDirectSoundBuffer_GetStatus(rec->field_0x018, &status) == DS_OK &&
                    status != DSBSTATUS_PLAYING) {
                    ((struct ObjUntyped *)(rec->field_0x004))->Table4e3ac8_ReleaseEntry();
                    ((struct ObjUntyped *)(rec->field_0x004))->Table4d8108_ClearEntryById();
                }
            }
        }
        count = g_fileTableEntryCount;
        rec++;
        i++;
    } while (i < (int32_t)count);

    return count;
}

/* 0x40fb40 */
uint32_t ObjUntyped::Table4e3ac8_ReleaseFileTableAndBuffer(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x40fb40);
    if (g_4e3ac8 != 0) {
        ((struct ObjUntyped *)(arg_1))->Table4e3afc_ReleaseEntryFileAndBuffer();
        if (g_keyValueBuffer != 0) {
            lib_free((void *)g_keyValueBuffer);
            g_keyValueBuffer = 0;
        }
    }
    return 0;
}

/* 0x40fb70 */
int32_t ObjUntyped::Table4e3ad0_GetEntryFrequency(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x40fb70);
    int32_t eax;

    eax = g_4e3ac8;
    if (eax == 0) {
        return 0;
    }
    if (arg_1 == -1) {
        return 0;
    }
    eax = ((struct ObjUntyped *)(arg_1))->Table4e3ad0_FindEntryByKey0();
    if (eax == -1) {
        return 0;
    }
    eax = DSBuffer_GetFrequency((struct IDirectSoundBuffer *)((void *)((struct NetConnection *)eax)->field_0x018), (unsigned long *)((uint32_t)arg_1));
    if (eax != 0) {
        return 0;
    }
    return arg_1;
}

/* 0x40fbb0 */
uint32_t AM_FASTCALL Table4e3ad0_SetEntryFrequency(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x40fbb0);
    uint32_t eax = g_4e3ac8;
    uint32_t esi = 1;
    uint32_t edi = arg_2;

    if (eax == 0) {
        return 0;
    }

    if (arg_1 == -1) {
        return 0;
    }

    eax = ((struct ObjUntyped *)(arg_1))->Table4e3ad0_FindEntryByKey0();
    if (eax == -1) {
        return 1;
    }

    eax = DSBuffer_SetFrequency((struct IDirectSoundBuffer *)((void *)((struct NetConnection *)(void *)eax)->field_0x018), edi);
    if (eax != 0) {
        return 1;
    }

    esi = 0;
    return esi;
}

/* 0x40fbf0 */
int32_t ObjUntyped::Table4e3ad0_IdIfFoundAndCall410500Zero_40fbf0(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x40fbf0);
    int32_t eax;
    int32_t ecx = arg_1;

    eax = g_4e3ac8;
    if (eax == 0) {
        return 0;
    }
    if (ecx == -1) {
        return 0;
    }
    eax = ((struct ObjUntyped *)(ecx))->Table4e3ad0_FindEntryByKey0();
    if (eax == -1) {
        return 0;
    }
    DSBuffer_GetVolume((struct IDirectSoundBuffer *)((void *)((struct NetConnection *)eax)->field_0x014), (long *)((uint32_t)ecx));
    if (eax == 0) {
        return ecx;
    }
    return 0;
}

/* 0x40fc30 */
uint32_t AM_FASTCALL SoundRec4e3ad0_SetVolumeById(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x40fc30);
    uint32_t eax;
    eax = g_4e3ac8;
    uint32_t esi;
    esi = 1;
    uint32_t edi;
    edi = arg_2;

    if (eax == 0) {
        esi = 0;
        goto	done;
    }

    if (arg_1 == -1) {
        esi = 0;
        goto	done;
    }

    eax = ((struct ObjUntyped *)(arg_1))->Table4e3ac8_FindEntryByKey4();
    if (eax == -1) {
        goto	done;
    }

    eax = DSBuffer_SetVolume((struct IDirectSoundBuffer *)((void *)((struct Obj4490d0 *)(void *)eax)->field_0x018), edi);
    if (eax == 0) {
        esi = 0;
    }

done:
    return esi;
}

/* 0x40fc70 */
int32_t ObjUntyped::Table4e3ad0_GetEntryPan(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x40fc70);
    int32_t eax;

    eax = g_4e3ac8;
    if (eax == 0) {
        return 0;
    }
    if (arg_1 == -1) {
        return 0;
    }
    eax = ((struct ObjUntyped *)(arg_1))->Table4e3ad0_FindEntryByKey0();
    if (eax == -1) {
        return 0;
    }
    eax = DSBuffer_GetPan((struct IDirectSoundBuffer *)((void *)((struct NetConnection *)eax)->field_0x018), (long *)((uint32_t)arg_1));
    if (eax != 0) {
        return 0;
    }
    return arg_1;
}

/* 0x40fcb0 */
uint32_t AM_FASTCALL Table4e3ad0_SetEntryPan(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x40fcb0);
    uint32_t eax = g_4e3ac8;
    uint32_t esi = 1;
    uint32_t edi = arg_2;

    if (eax == 0) {
        return 0;
    }

    if (arg_1 == -1) {
        return 0;
    }

    eax = ((struct ObjUntyped *)(arg_1))->Table4e3ad0_FindEntryByKey0();
    if (eax == -1) {
        return 1;
    }

    eax = DSBuffer_SetPan((struct IDirectSoundBuffer *)((void *)((struct NetConnection *)(void *)eax)->field_0x018), edi);
    if (eax != 0) {
        return 1;
    }

    return 0;
}

/* 0x40fcf0 */
int32_t ObjUntyped::Table4e3ad0_FindEntryByKey0(void)
{
    int32_t id = (int32_t)this;
    AM_TRACE(0x40fcf0);
    if (g_4e3ac8 != 0 && id != -1) {
        struct SoundEntry *rec = g_4e3ad0_recs;
        uint32_t i = 0;
        while (i < g_fileTableEntryCount && rec->id != id) {
            i++;
            rec++;
        }
        if (i < g_fileTableEntryCount)
            return (int32_t)(uintptr_t)rec;
    }
    return -1;
}

/* 0x40fd30 */
int32_t ObjUntyped::Table4e3ac8_FindEntryByKey4(void)
{
    int32_t arg_1 = (int32_t)this;
    uint32_t count;
    uint32_t index = 0;
    struct SoundEntry *record;

    AM_TRACE(0x40fd30);
    if (g_4e3ac8 == 0 || arg_1 == -1)
        return -1;

    count = g_fileTableEntryCount;
    record = (struct SoundEntry *)(uintptr_t)g_fileTableEntries;
    while (index < count && record->field_0x004 != (uint32_t)arg_1) {
        ++index;
        ++record;
    }

    if (index < count)
        return (int32_t)(uintptr_t)record;
    return -1;
}

/* 0x40fd70 */
int32_t ObjUntyped::Table4e3ac8_FindEntryByField14(void)
{
    int32_t id = (int32_t)this;
    AM_TRACE(0x40fd70);
    if (g_4e3ac8 != 0 && id != -1) {
        struct SoundEntry *rec = g_4e3ad0_recs;
        uint32_t count = g_fileTableEntryCount;
        uint32_t i = 0;
        while (i < count && rec->field_0x014 != id) {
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
uint32_t ObjUntyped::Table4e3ac8_EntrySoundIdIsRegistered(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x40fdb0);
    int32_t result = ((struct ObjUntyped *)(arg_1))->Table4e3ac8_FindEntryByKey4();
    if (result == -1) {
        return 0;
    }
    uint32_t ecx = ((struct NetConnection *)result)->field_0x014;
    return ((struct ObjUntyped *)(ecx))->Table4e3ae4_HasEntryById();
}

/* 0x40fdd0 */
uint32_t ObjUntyped::Table4e3ac8_HasEntryFlag100_40fdd0(void)
{
    uint32_t self_ = (uint32_t)this;
    AM_TRACE(0x40fdd0);

    int32_t result = ((struct ObjUntyped *)((int32_t)self_))->Table4e3ac8_FindEntryByKey4();
    if (result == -1) {
        return 0;
    }

    struct SoundEntry *record = (struct SoundEntry *)(uintptr_t)result;
    if (!((struct ObjUntyped *)((uint32_t)record->field_0x014))->Table4e3ae4_HasEntryById()) {
        return 0;
    }

    uint16_t flags = *(const volatile uint16_t *)&record->field_0x008;
    if (!(flags & 0x100u)) {
        return 0;
    }

    DWORD status = self_;
    return IDirectSoundBuffer_GetStatus(record->field_0x018, &status) == DS_OK &&
           status == DSBSTATUS_PLAYING;
}

/* 0x40fe20 */
int32_t Table4e3ad0_FindFreeEntry(void)
{
    struct SoundEntry *rec;
    uint32_t count;
    uint32_t i;

    AM_TRACE(0x40fe20);

    if (g_4e3ac8 == 0)
        return -1;

    count = g_fileTableEntryCount;
    rec = g_4e3ad0_recs;
    i = 0;
    while (i < count && rec->field_0x004 != -1) {
        i++;
        rec++;
    }
    if (i == count)
        return -1;
    return (int32_t)(uintptr_t)rec;
}

/* 0x40fe60 */
uint32_t AM_FASTCALL Buf4e3ad4_GetValueByKeyAndOffset(int32_t arg_1, int32_t arg_2)
{
    AM_TRACE(0x40fe60);
    uint32_t eax;
    eax = g_4e3ac8;
    if (eax == 0) {
        return 0;
    }
    if (arg_1 == -1) {
        return 0;
    }
    int32_t * ebp;
    ebp = (int32_t *)g_keyValueBuffer;
    eax = 0xffffffff;
    int32_t esi;
    esi = 0;
    int32_t ebx;
    ebx = ebp[1];
    int32_t * edi;
    edi = &ebp[2];
    if (ebp[2] == arg_1) {
        goto	check_final;
    }
    while (1) {
        if ((uint32_t)esi >= (uint32_t)ebx) {
            goto	check_final;
        }
        edi += 2;
        esi++;
        if (*edi == arg_1) {
            break;
        }
    }
check_final:
    if (ebp[2 + esi * 2] == arg_1) {
        int32_t ecx;
        ecx = esi + arg_2;
        if ((uint32_t)ecx < (uint32_t)ebx) {
            eax = ebp[3 + ecx * 2];
        }
    }
    return eax;
}

/* 0x40fec0 */
uint32_t ObjUntyped::g_4b280c_Set_40fec0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x40fec0);
    g_4b280c = arg_1;
    return arg_1;
}

/* 0x40fed0 */
uint32_t Get_g_4b280c_40fed0(void)
{
    AM_TRACE(0x40fed0);
    return g_4b280c;
}

/* 0x40fee0 */
uint32_t g_4b280c_Toggle_40fee0(void)
{
    AM_TRACE(0x40fee0);
    g_4b280c ^= 1;
    return 0;
}

/* 0x40fef0 */
uint32_t g_4b2810_Get(void)
{
    AM_TRACE(0x40fef0);
    return g_4b2810;
}

/* 0x40ff00 */
uint32_t ObjUntyped::Table4e3ad0_SetVolumeOnAllEntries(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x40ff00);
    uint32_t eax;
    eax = g_4e3ac8;
    uint32_t ebx;
    ebx = arg_1;
    uint32_t edi;
    uint32_t esi;

    g_4b2810 = ebx;

    if (eax == 0) {
        goto	end;
    }

    eax = g_fileTableEntries;
    if (eax == 0xffffffff) {
        goto	end;
    }

    esi = eax + 4;
    eax = g_fileTableEntryCount;
    if ((int32_t)eax <= 0) {
        goto	end;
    }

    for (edi = 0; edi < eax; edi++) {
        uint32_t val;
        val = *(uint32_t *)esi;
        if (val != 0xffffffff) {
            Audio_SetVolumeFromPercent((int32_t)val, (int32_t)ebx, 0);
        }
        esi += 0x28;
    }

end:
    return 0;
}

/* 0x40ff50 */
uint32_t Audio_GetEntryTable(void)
{
    uint32_t v0;
    uint32_t v1;
    v0 = g_4e3ac8;
    if (v0 == 0) {
        goto	l_40ff63;
    }
    v1 = g_fileTableEntries;
    l_40ff63:;
    return v1;
}
