#include <windows.h>
#include <math.h>
#include <string.h>
#include "am.h"
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"
#include "audio_class.h"

/* 0x401740 */
AM_EXTERN_C_BEGIN

uint32_t Audio_LoadSettingsAndOpen(void)
{
    if (g_audioOpen == 0) {
        char value[8];
        uint32_t size;

        memset(g_openArchiveIds, 0xff, 0x40);
        g_audioOpen = 0;
        g_unusedAudioWord3 = 0;
        g_audioSettingA = 0;
        g_noHandleVolume = 0;
        g_audioSettingB = 0;
        g_unusedAudioWord2 = 0;
        g_unusedAudioWord1 = 0;
        g_sfxArchiveId = 0;
        g_musicArchiveId = 0;
        g_voiceArchiveId = 0;
        g_progressSoundIndex = 0;
        for (int i = 0; i < 0x800; i++) {
            struct ActiveSound *r = &g_activeSounds[i];

            r->sound_id = -1;
            r->handle = -1;
            r->play_flags = 0;
            r->buffer_volume = 0;
        }
        g_activeSoundCount = 0;
        g_activeSoundPeak = 0;

        g_game->sfx_enabled = 1;
        size = 7;
        if (((struct NetConnection *)(g_netConnection))->Registry_ReadValue((uint32_t)g_sfxRegistryKey, (uint32_t)value, (uint32_t)&size)) {
            if (crt_strncmp(value, g_registryOffPrefix, 3) == 0)
                g_game->sfx_enabled = 0;
            Audio_SetCategoryVolume(AUDIO_CATEGORY_SFX, lib_atoi((uint32_t)(value + 3)));
        }
        g_game->music_enabled = 1;
        size = 7;
        if (((struct NetConnection *)(g_netConnection))->Registry_ReadValue((uint32_t)g_musicRegistryKey, (uint32_t)value, (uint32_t)&size)) {
            if (crt_strncmp(value, g_registryOffPrefix, 3) == 0)
                g_game->music_enabled = 0;
            Audio_SetCategoryVolume(AUDIO_CATEGORY_MUSIC, lib_atoi((uint32_t)(value + 3)));
        }
        g_game->voice_enabled = 1;
        size = 7;
        if (((struct NetConnection *)(g_netConnection))->Registry_ReadValue((uint32_t)g_voiceRegistryKey, (uint32_t)value, (uint32_t)&size)) {
            if (crt_strncmp(value, g_registryOffPrefix, 3) == 0)
                g_game->voice_enabled = 0;
            Audio_SetCategoryVolume(AUDIO_CATEGORY_VOICE, lib_atoi((uint32_t)(value + 3)));
        }
        ((struct ObjUntyped *)((uint32_t)g_mainFrame->hwnd))->Audio_Open();
        Audio_SaveSettings();
    }
    return 0;
}

/* 0x401930 */
uint32_t Audio_SaveSettings(void)
{
    const char *s;
    uint32_t val;

    s = g_registryOffPrefix;
    if (g_game->sfx_enabled != 0) {
        s = g_registryOnValue;
    }
    val = ((struct ObjUntyped *)(AUDIO_CATEGORY_SFX))->Audio_GetCategoryVolume();
    lib_itoa(val, (uint32_t)(s + 3), 10);
    ((struct NetConnection *)(g_netConnection))->Registry_WriteSetting((unsigned int)(g_sfxRegistryKey), (unsigned int)(s), 7);

    s = g_registryOffPrefix;
    if (g_game->music_enabled != 0) {
        s = g_registryOnValue;
    }
    val = ((struct ObjUntyped *)(AUDIO_CATEGORY_MUSIC))->Audio_GetCategoryVolume();
    lib_itoa(val, (uint32_t)(s + 3), 10);
    ((struct NetConnection *)(g_netConnection))->Registry_WriteSetting((unsigned int)(g_musicRegistryKey), (unsigned int)(s), 7);

    s = g_registryOffPrefix;
    if (g_game->voice_enabled != 0) {
        s = g_registryOnValue;
    }
    val = ((struct ObjUntyped *)(AUDIO_CATEGORY_VOICE))->Audio_GetCategoryVolume();
    lib_itoa(val, (uint32_t)(s + 3), 10);
    ((struct NetConnection *)(g_netConnection))->Registry_WriteSetting((unsigned int)(g_voiceRegistryKey), (unsigned int)(s), 7);

    return 0;
}

/* 0x401a00 */
uint32_t Audio_Shutdown(void)
{
    if (g_audioOpen != 0) {
        return Audio_Close();
    }
    return Audio_FreeAll();
}

/* 0x401a20 */
uint32_t ObjUntyped::Audio_Open(void)
{
    uint32_t hwnd = (uint32_t)this;

    uint32_t failed = 1;

    if (g_audioOpen != 0) {
        failed = 0;
    } else {
        g_audioOpen = 1;

        if (imp_timeBeginPeriod(25) == 0 &&
            Audio_InitDirectSound(hwnd, 0x500) == 0 &&
            ((struct ObjUntyped *)(0x100))->Sfx_Init() == 0 &&
            ((struct ObjUntyped *)(0x100))->Music_Init() == 0 &&
            ((struct ObjUntyped *)(0x100))->Voice_Init() == 0) {
            ((struct ObjUntyped *)((int32_t)g_audioDirectory))->DriveManager_ChdirDotThenPath();
            strcpy((char *)g_archivePathBuffer, g_soundArchiveFilename);
            g_sfxArchiveId = Audio_OpenArchive((uint32_t)g_archivePathBuffer, 1);
            g_sfxReady = 1;
            if (g_sfxArchiveId == 0xffffffff)
                g_sfxReady = 0;

            ((struct ObjUntyped *)((int32_t)g_audioDirectory))->DriveManager_ChdirDotThenPath();
            strcpy((char *)g_archivePathBuffer, g_streamArchiveFilename);
            g_musicArchiveId = Audio_OpenArchive((uint32_t)g_archivePathBuffer, 10);
            g_musicReady = 1;
            if (g_musicArchiveId == 0xffffffff)
                g_musicReady = 0;

            ((struct ObjUntyped *)((int32_t)g_audioDirectory))->DriveManager_ChdirDotThenPath();
            strcpy((char *)g_archivePathBuffer, g_voiceArchiveFilename);
            g_voiceArchiveId = Audio_OpenArchive((uint32_t)g_archivePathBuffer, 6);
            g_voiceReady = 1;
            if (g_voiceArchiveId == 0xffffffff)
                g_voiceReady = 0;

            if (g_sfxReady != 0 && g_musicReady != 0 && g_voiceReady != 0)
                failed = 0;
        }

        if (failed)
            g_audioOpen = 0;
    }

    if (g_game->sfx_enabled != 0)
        Audio_UnmuteSfx();
    if (g_game->music_enabled != 0)
        Audio_UnmuteMusic();
    if (g_game->voice_enabled != 0)
        Audio_UnmuteVoice();

    return failed;
}

/* 0x401c00 */
uint32_t Audio_Close(void)
{
    Voice_FreeTexts();
    if (g_audioOpen != 0) {
        Audio_StopAndFreeAll();
        imp_timeEndPeriod(0x19);
        return Audio_FreeAll();
    }
    return 0;
}

/* 0x401c30 */
uint32_t Audio_FreeAll(void)
{
    uint32_t *entry = (uint32_t *)g_openArchiveIds;
    uint32_t *end = (uint32_t *)g_openArchiveIds + OPEN_ARCHIVE_ID_COUNT;

    while (entry < end) {
        if (*entry != UINT32_MAX) {
            ((struct ObjUntyped *)((int32_t)*entry))->Archive_Close();
            *entry = UINT32_MAX;
        }
        ++entry;
    }

    Voice_Shutdown();
    Music_Shutdown();
    Sfx_Shutdown();
    uint32_t result = Audio_FreeWavesAndArchives();
    g_audioOpen = 0;
    return result;
}

/* 0x401c80 */
int32_t AM_FASTCALL Audio_OpenArchive(uint32_t archive_path, uint32_t flags)
{
    int32_t esi = -1;

    if (g_audioOpen == 0) {
        return -1;
    }

    uint8_t dl = (uint8_t)flags;
    if ((dl & 4) == 4) {
        esi = (int32_t)((struct ObjUntyped *)(archive_path))->Voice_OpenArchive();
    } else if ((dl & 8) == 8) {
        esi = (int32_t)((struct ObjUntyped *)((const char*)(archive_path)))->Music_OpenArchive();
    } else if ((dl & 1) == 1) {
        esi = (int32_t)((struct ObjUntyped *)(archive_path))->Sfx_OpenArchive();
    }

    if (esi != -1) {
        ((struct ObjUntyped *)(esi))->Audio_AddOpenArchive();
    }

    return esi;
}

/* 0x401cd0 */
uint32_t ObjUntyped::Audio_CloseArchive(void)
{
    int32_t archive_id = (int32_t)this;
    int32_t *esi = (int32_t *)g_openArchiveIds;
    int32_t edi = archive_id;

    do {
        if (*esi == edi) {
            ((struct ObjUntyped *)(edi))->Archive_Close();
            *esi = -1;
        }
        esi++;
    } while ((uint8_t *)esi < (uint8_t *)((uint32_t *)g_openArchiveIds + OPEN_ARCHIVE_ID_COUNT));

    return 0;
}

/* 0x401d00 */
int32_t AM_FASTCALL Audio_CreateChannel(uint32_t ecx, int32_t edx, uint32_t a, uint32_t flags)
{
    if (g_audioOpen == 0 || edx == -1)
        return -1;
    if ((flags & 4) == 4)
        return Voice_CreateChannel(ecx, edx, a, flags);
    if ((flags & 8) == 8)
        return Music_CreateChannel(ecx, edx, a, flags);
    return Sfx_CreateChannel(ecx, edx, a, flags);
}

/* 0x401d60 */
int32_t ObjUntyped::Audio_PrimeChain(void)
{
    int32_t handle = (int32_t)this;
    uint32_t result;
    struct ActiveSound *entry;

    if (g_audioOpen == 0)
        return 1;
    if (handle == -1)
        return 0;

    result = ((struct ObjUntyped *)(handle))->Audio_FindActiveSoundByHandle();
    if (result == UINT32_MAX)
        return 1;

    entry = (struct ActiveSound *)(uintptr_t)result;
    if (entry->play_flags_low & 1)
        return 1;

    do {
        int32_t filled;

        if (entry->play_flags_low & 4)
            filled = ((struct ObjUntyped *)(entry->sound_id))->Voice_PrimeBySoundId();
        else
            filled = ((struct ObjUntyped *)(entry->sound_id))->Music_PrimeBySoundId();
        if (filled != 0)
            return 1;

        if (entry->play_flags_low & 4)
            handle = ((struct ObjUntyped *)(entry->handle))->Voice_GetChainNextBySoundId();
        else
            handle = ((struct ObjUntyped *)(entry->handle))->Music_GetChainNextBySoundId();
    } while (handle != -1);

    return 0;
}

/* 0x401df0 */
uint32_t AM_FASTCALL Audio_PlaySound(int32_t sound_id, uint32_t flags)
{

    uint32_t eax = g_audioOpen;
    if (eax == 0) {
        return 1;
    }

    uint32_t esi = (uint32_t)sound_id;
    uint16_t bx = (uint16_t)flags;

    if (esi == 0xffffffff) {
        return 0;
    }

    uint32_t var1 = ((struct ObjUntyped *)(esi))->Audio_FindActiveSoundBySoundId();

    if (var1 != 0xffffffff) {
        struct Sprite *obj = (struct Sprite *)var1;
        uint32_t edi = (uint32_t)obj->current_image;

        if (bx == 0) {
            bx = (uint16_t)obj->draw_or_sound_word;
        }

        uint8_t bl = (uint8_t)bx;

        if ((bl & 4) == 4) {
            if (Audio_IsVoiceUnmuted() != 0) {
                return (uint32_t)((struct ObjUntyped *)(edi))->Voice_Start();
            }
        } else if ((bl & 8) == 8) {
            if (Audio_IsMusicStartAudible() != 0) {
                return (uint32_t)((struct ObjUntyped *)(edi))->Music_Start();
            }
        } else if ((bl & 1) == 1) {
            if (Audio_IsSfxStartAudible() != 0) {
                return (uint32_t)((struct ObjUntyped *)(edi))->Sfx_Play();
            }
        }

        return 0;
    } else {
        if (bx == 0) {
            return 0;
        }

        uint32_t combined = (esi & 0xffff0000) | bx;
        uint8_t bl = (uint8_t)bx;
        uint32_t edi;

        if ((bl & 1) == 1) {
            edi = Audio_CreateChannel(g_sfxArchiveId, esi, 0, combined);
        } else if ((bl & 4) == 4) {
            edi = Audio_CreateChannel(g_voiceArchiveId, esi, 0, combined);
        } else if ((bl & 8) == 8) {
            edi = Audio_CreateChannel(g_musicArchiveId, esi, 0, combined);
        } else {
            edi = combined;
        }

        if ((bx & 0x4000) != 0x4000) {
            Audio_AddActiveSound(esi, edi, combined);
        }

        if ((bl & 4) == 4) {
            if (Audio_IsVoiceUnmuted() != 0) {
                return (uint32_t)((struct ObjUntyped *)(edi))->Voice_Start();
            }
        } else if ((bl & 8) == 8) {
            if (Audio_IsMusicStartAudible() != 0) {
                return (uint32_t)((struct ObjUntyped *)(edi))->Music_Start();
            }
        } else if ((bl & 1) == 1) {
            if (Audio_IsSfxStartAudible() != 0) {
                return (uint32_t)((struct ObjUntyped *)(edi))->Sfx_Play();
            }
        }

        return 0;
    }
}

/* 0x401f40 */
uint32_t ObjUntyped::Audio_StartChannel(void)
{
    int32_t handle = (int32_t)this;

    uint32_t eax;
    eax = g_audioOpen;
    uint32_t esi;
    esi = 1;

    if (eax == 0) {
        goto	done;
    }

    if (handle == (int32_t)(uint32_t)-1) {
        esi = 0;
        goto	done;
    }

    struct Sprite * obj;
    obj = (struct Sprite *)((struct ObjUntyped *)(handle))->Audio_FindActiveSoundByHandle();
    if ((uint32_t)obj == (uint32_t)-1) {
        esi = 0;
        goto	done;
    }

    uint8_t al;
    al = (uint8_t)obj->draw_or_sound_word;
    esi = 0;

    if ((al & 4) == 4) {
        if (Audio_IsVoiceUnmuted() == 0) {
            goto	done;
        }
        eax = ((struct ObjUntyped *)((int32_t)obj->current_image))->Voice_Start();
        esi = eax;
        goto	done;
    }

    if ((al & 8) == 8) {
        if (Audio_IsMusicStartAudible() == 0) {
            goto	done;
        }
        eax = ((struct ObjUntyped *)((int32_t)obj->current_image))->Music_Start();
        esi = eax;
        goto	done;
    }

    if ((al & 1) == 1) {
        esi = 0;
        if (Audio_IsSfxStartAudible() == 0) {
            goto	done;
        }
        eax = ((struct ObjUntyped *)((int32_t)obj->current_image))->Sfx_Play();
        esi = eax;
        goto	done;
    }

done:
    return esi;
}

/* 0x401fe0 */
int32_t ObjUntyped::Audio_StopChannel(void)
{
    int32_t handle = (int32_t)this;
    int32_t result = 1;

    if (g_audioOpen == 0)
        return 1;
    if (handle == -1)
        return 0;

    struct ActiveSound *record =
        (struct ActiveSound *)(uintptr_t)((struct ObjUntyped *)(handle))->Audio_FindActiveSoundByHandle();
    if ((uintptr_t)record == UINT32_MAX)
        return 0;

    if ((record->play_flags & 1U) != 0) {
        result = (int32_t)((struct ObjUntyped *)(record->handle))->Sfx_Stop();
        if ((record->flags_high_byte_0x40 & 0x40U) != 0) {
            ((struct ObjUntyped *)(record->handle))->Sfx_Free();
            ((struct ObjUntyped *)(record->handle))->Audio_RemoveActiveSound();
        }
        return result;
    }

    result = 0;
    int32_t id = record->sound_id;
    while (id != -1) {
        uint32_t handled;
        if ((record->play_flags & 4U) != 0)
            handled = ((struct ObjUntyped *)(record->handle))->Voice_Stop();
        else
            handled = ((struct ObjUntyped *)(record->handle))->Music_Stop();

        if (handled != 0) {
            result = 1;
            break;
        }

        if ((record->play_flags & 4U) != 0)
            id = ((struct ObjUntyped *)(id))->Voice_GetChainNextBySoundId();
        else
            id = ((struct ObjUntyped *)(id))->Music_GetChainNextBySoundId();

        if ((record->play_flags & 0x4000U) != 0) {
            if ((record->play_flags & 4U) != 0)
                ((struct ObjUntyped *)(record->handle))->Voice_FreeAndRemove();
            else
                ((struct ObjUntyped *)(record->handle))->Music_FreeAndRemove();
        }

        uint32_t next = ((struct ObjUntyped *)(id))->Audio_FindActiveSoundBySoundId();
        if (next == UINT32_MAX)
            return 0;
        record = (struct ActiveSound *)(uintptr_t)next;
    }

    return result;
}

/* 0x4020e0 */
uint32_t ObjUntyped::Audio_StopSoundChain(void)
{
    int32_t sound_id = (int32_t)this;

    if (g_audioOpen == 0)
        return 1;
    if (sound_id == -1)
        return 0;

    struct ActiveSound *esi = (struct ActiveSound *)((struct ObjUntyped *)(sound_id))->Audio_FindActiveSoundBySoundId();
    if ((uint32_t)esi == 0xffffffff)
        return 0;

    if ((esi->play_flags_low & 1) == 1)
        return 1;

    int32_t edi = (int32_t)esi->sound_id;
    while (edi != -1) {
        uint32_t killed;
        if ((esi->play_flags_low & 4) == 4)
            killed = ((struct ObjUntyped *)((int32_t)esi->handle))->Voice_Stop();
        else
            killed = ((struct ObjUntyped *)((int32_t)esi->handle))->Music_Stop();
        if (killed != 0)
            return 1;

        if ((esi->play_flags_low & 4) == 4)
            edi = ((struct ObjUntyped *)(edi))->Voice_GetChainNextBySoundId();
        else
            edi = ((struct ObjUntyped *)(edi))->Music_GetChainNextBySoundId();

        if ((esi->play_flags & 0x4000) == 0x4000) {
            if ((esi->play_flags_low & 4) == 4)
                ((struct ObjUntyped *)((uint32_t)esi->handle))->Voice_FreeAndRemove();
            else
                ((struct ObjUntyped *)((uint32_t)esi->handle))->Music_FreeAndRemove();
        }

        if (edi == -1)
            break;
        esi = (struct ActiveSound *)((struct ObjUntyped *)(edi))->Audio_FindActiveSoundBySoundId();
        if ((uint32_t)esi == 0xffffffff)
            return 0;
    }
    return 1;
}

/* 0x4021c0 */
int32_t ObjUntyped::Audio_StopChannelAndClearLoop(void)
{
    int32_t handle = (int32_t)this;
    struct ActiveSound *record;
    int32_t id;
    int32_t next_id;
    uint32_t handled;

    if (g_audioOpen == 0)
        return 1;
    if (handle == -1)
        return 0;

    record = (struct ActiveSound *)(uintptr_t)((struct ObjUntyped *)(handle))->Audio_FindActiveSoundByHandle();
    if ((uintptr_t)record == UINT32_MAX)
        return 1;

    if ((record->play_flags_low & 1U) != 0) {
        if (((struct ObjUntyped *)(record->sound_id))->Sfx_StopAndClearLoopBySoundId() != 0)
            return 1;
        return 0;
    }

    id = record->sound_id;
    for (;;) {
        if (id == -1)
            return 1;

        if ((record->play_flags_low & 4U) != 0)
            handled = ((struct ObjUntyped *)(record->handle))->Voice_StopAndClearLoopBySoundId();
        else
            handled = ((struct ObjUntyped *)(record->handle))->Music_StopAndClearLoopBySoundId();

        if (handled != 0)
            return 1;

        if ((record->play_flags_low & 4U) != 0)
            next_id = ((struct ObjUntyped *)(id))->Voice_GetChainNextBySoundId();
        else
            next_id = ((struct ObjUntyped *)(id))->Music_GetChainNextBySoundId();

        record = (struct ActiveSound *)(uintptr_t)((struct ObjUntyped *)((uint32_t)next_id))->Audio_FindActiveSoundBySoundId();
        if ((uintptr_t)record == UINT32_MAX)
            return 0;
        id = next_id;
    }
}

/* 0x402270 */
int32_t ObjUntyped::Audio_ReleaseSound(void)
{
    int32_t sound_id = (int32_t)this;
    if (g_audioOpen == 0)
        return 1;
    if (sound_id == -1)
        return 0;

    uint32_t rec_addr = ((struct ObjUntyped *)((uint32_t)sound_id))->Audio_FindActiveSoundBySoundId();
    if (rec_addr == UINT32_MAX)
        return 0;

    struct ActiveSound *rec = (struct ActiveSound *)(uintptr_t)rec_addr;
    uint16_t flags = rec->play_flags;
    int32_t result = 1;

    if ((flags & 1u) == 1u) {
        result = ((struct ObjUntyped *)(rec->handle))->Sfx_Free();
    } else if ((flags & 4u) == 4u) {
        result = ((struct ObjUntyped *)(rec->handle))->Voice_Free();
    } else if ((flags & 8u) == 8u) {
        result = ((struct ObjUntyped *)(rec->handle))->Music_Free();
    }

    if (result != 0)
        return result;

    ((struct ObjUntyped *)(rec->handle))->Audio_RemoveActiveSound();
    return 0;
}

/* 0x4022e0 */
uint32_t Audio_GetSettingA(void)
{
    return g_audioSettingA;
}

/* 0x4022f0 */
uint32_t ObjUntyped::Audio_SetSettingA(void)
{
    uint32_t value = (uint32_t)this;
    g_audioSettingA = value;
    return 0;
}

/* 0x402300 */
uint32_t ObjUntyped::Audio_GetChannelVolume(void)
{
    int32_t handle = (int32_t)this;

    uint32_t eax;
    eax = g_audioOpen;
    uint32_t esi;
    esi = (uint32_t)handle;
    uint32_t edi;
    edi = 0;

    if (eax == 0) {
        goto	done;
    }

    if (esi == 0xffffffff) {
        goto	no_handle;
    }

    eax = ((struct ObjUntyped *)(esi))->Audio_FindActiveSoundByHandle();
    if (eax == 0xffffffff) {
        goto	done;
    }

    uint16_t al;
    al = (uint16_t)((struct Sprite *)eax)->draw_or_sound_word;

    if ((al & 4) == 4) {
        edi = ((struct ObjUntyped *)(esi))->Voice_GetVolumeBySoundId();
        return edi;
    }

    if ((al & 8) == 8) {
        edi = ((struct ObjUntyped *)(esi))->Music_GetVolumeBySoundId();
        return edi;
    }

    if ((al & 1) == 1) {
        edi = ((struct ObjUntyped *)(esi))->Sfx_GetVolumeBySoundId();
        return edi;
    }

done:
    return edi;

no_handle:
    edi = g_noHandleVolume;
    goto	done;
}

/* 0x402370 */
uint32_t AM_FASTCALL Audio_SetChannelVolume(int32_t handle, uint32_t volume, int32_t store_in_entry)
{
    uint32_t eax;
    eax = g_audioOpen;
    int32_t esi;
    esi = handle;
    uint32_t edi;
    edi = volume;

    if (eax == 0) {
        goto	label_df;
    }

    if (esi == -1) {
        g_noHandleVolume = edi;
        goto	label_df;
    }

    eax = ((struct ObjUntyped *)(esi))->Audio_FindActiveSoundByHandle();
    if (eax == 0xffffffff) {
        goto	label_df;
    }

    if (store_in_entry != 0) {
        ((struct Sarge *)eax)->cell = (int32_t)edi;
    }

    uint16_t ax;
    ax = ((struct Sarge *)eax)->direction;
    uint8_t al;
    al = (uint8_t)ax;
    uint8_t cl;
    cl = al & 0x4;
    if (cl == 0x4) {
        Voice_SetVolume(esi, edi);
        return 0;
    }

    al &= 0x8;
    if (al == 0x8) {
        Music_SetVolume(esi, edi);
        return 0;
    }

    Sfx_SetVolume(esi, edi);
    return 0;

label_df:
    return 0;
}

/* 0x4023f0 */
uint32_t Audio_GetSettingB(void)
{
    return g_audioSettingB;
}

/* 0x402400 */
uint32_t ObjUntyped::Audio_SetSettingB(void)
{
    uint32_t value = (uint32_t)this;
    g_audioSettingB = value;
    return 0;
}

/* 0x402410 */
int32_t AM_FASTCALL Audio_CreateChain(uint32_t archive_id, void *sound_ids, uint32_t flags)
{

    int32_t esi = -1;
    int32_t prev = -1;
    if (g_audioOpen == 0)
        return -1;

    int32_t *edi = (int32_t *)sound_ids;
    int32_t count = 0;
    while (edi[count] != -1)
        count++;
    if (count == 0)
        return -1;
    edi = edi + count - 1;

    do {
        esi = Audio_CreateChannel(archive_id, *edi, 0, flags);
        if (esi == -1)
            return -1;
        Audio_SetChainNext((uint32_t)esi, (uint32_t)prev, (uint8_t)flags);
        edi--;
        prev = esi;
    } while (--count != 0);
    return esi;
}

/* 0x4024a0 */
uint32_t AM_FASTCALL Audio_SetChainNext(uint32_t sound_id, uint32_t next_sound_id, uint8_t flags)
{
    uint32_t esi = g_audioOpen;
    if (esi == 0) {
        return 1;
    }
    if ((flags & 4) == 4) {
        return Voice_SetChainNextBySoundId(sound_id, next_sound_id);
    } else {
        return Music_SetChainNextBySoundId(sound_id, next_sound_id);
    }
}

/* 0x4024d0 */
uint32_t AM_FASTCALL Audio_SetCategoryVolume(uint32_t category, uint32_t volume)
{
    uint16_t cx = (uint16_t)category;
    uint32_t val = cx;
    val--;
    if (val == 0) {
        uint32_t ecx = volume;
        return ((struct ObjUntyped *)(ecx))->Sfx_SetCategoryVolume();
    }
    val -= 3;
    if (val == 0) {
        uint32_t ecx = volume;
        return ((struct ObjUntyped *)(ecx))->Voice_SetCategoryVolume();
    }
    val -= 4;
    if (val != 0) {
        return 0;
    }
    uint32_t ecx = volume;
    return ((struct ObjUntyped *)(ecx))->Music_SetCategoryVolume();
}

/* 0x402510 */
uint32_t ObjUntyped::Audio_GetCategoryVolume(void)
{
    uint32_t type = (uint32_t)this;
    switch ((uint16_t)type) {
    case AUDIO_CATEGORY_SFX: return Sfx_GetVolume();
    case AUDIO_CATEGORY_VOICE: return Voice_GetVolume();
    case AUDIO_CATEGORY_MUSIC: return Music_GetVolume();
    default: return 0;
    }
}

/* 0x402550 */
uint32_t AM_FASTCALL Audio_RunTimerCallback(uint32_t timer_id, uint32_t unused_edx)
{
    uint32_t result = 0;
    if (g_audioOpen != 0) {
        if (((struct ObjUntyped *)(timer_id))->Music_HasTimer() != 0) {
            Music_TimerCallback(timer_id, 0, 0, 0, 0);
            result = 1;
        } else {
            if (((struct ObjUntyped *)(timer_id))->Voice_HasTimer() != 0) {
                Voice_TimerCallback(timer_id, 0, 0, 0, 0);
                result = 1;
            }
        }
    }
    return result;
}

/* 0x402620 */
void Audio_MuteVoice(void)
{
    if (g_audioOpen == 0)
        return;
    g_voiceUnmuted = 0;
    ((struct ObjUntyped *)(0))->Audio_SetVoiceStartAudible();
    for (uint32_t i = 0; i < g_activeSoundCount; i++) {
        struct ActiveSound *r = &g_activeSounds[i];
        if (r->handle != -1 && ((uint8_t)r->play_flags & 4) == 4)
            Audio_SetChannelVolumePercent(r->handle, 0, 0);
    }
}

/* 0x402680 */
uint32_t Audio_UnmuteVoice(void)
{
    uint32_t audio_open = g_audioOpen;
    if (audio_open != 0) {
        g_voiceUnmuted = 1;
        ((struct ObjUntyped *)(1))->Audio_SetVoiceStartAudible();
        uint32_t record_count = g_activeSoundCount;
        if (record_count != 0) {
            int32_t i = 0;
            struct ActiveSound *rec = g_activeSounds;
            do {
                if (rec->handle != 0xffffffff) {
                    if ((rec->play_flags & 4) == 4) {
                        Audio_SetChannelVolumePercent(rec->handle, ((struct ObjUntyped *)(AUDIO_CATEGORY_VOICE))->Audio_GetCategoryVolume(), 0);
                    }
                }
                i++;
                rec++;
            } while (i < record_count);
        }
    }
    return 0;
}

/* 0x4026e0 */
uint32_t Audio_IsVoiceUnmuted(void)
{
    return g_voiceUnmuted;
}

/* 0x4026f0 */
void Audio_MuteMusic(void)
{
    if (g_audioOpen == 0)
        return;
    g_musicUnmuted = 0;
    ((struct ObjUntyped *)(0))->Audio_SetMusicStartAudible();
    for (uint32_t i = 0; i < g_activeSoundCount; i++) {
        struct ActiveSound *r = &g_activeSounds[i];
        if (r->handle != -1 && ((uint8_t)r->play_flags & 8) == 8)
            Audio_SetChannelVolumePercent(r->handle, 0, 0);
    }
}

/* 0x402750 */
uint32_t Audio_UnmuteMusic(void)
{
    if (g_audioOpen == 0)
        return 0;
    g_musicUnmuted = 1;
    ((struct ObjUntyped *)(1))->Audio_SetMusicStartAudible();
    struct ActiveSound *rec = g_activeSounds;
    for (uint32_t i = 0; i < g_activeSoundCount; i++, rec++) {
        if (rec->handle != 0xffffffff && (rec->play_flags & 0x8) == 0x8)
            Audio_SetChannelVolumePercent(rec->handle, ((struct ObjUntyped *)(AUDIO_CATEGORY_MUSIC))->Audio_GetCategoryVolume(), 0);
    }
    return g_activeSoundCount;
}

/* 0x4027b0 */
uint32_t Audio_IsMusicStartAudible(void)
{
    return Audio_GetMusicStartAudible();
}

/* 0x4027c0 */
void Audio_MuteSfx(void)
{
    if (g_audioOpen == 0)
        return;
    g_sfxUnmuted = 0;
    ((struct ObjUntyped *)(0))->Sfx_SetStartAudible();
    for (uint32_t i = 0; i < g_activeSoundCount; i++) {
        const struct ActiveSound *r = &g_activeSounds[i];
        if (r->handle != -1 && ((uint8_t)r->play_flags & 1) == 1)
            Audio_SetChannelVolumePercent(r->handle, 0, 0);
    }
}

/* 0x402820 */
uint32_t Audio_UnmuteSfx(void)
{

    uint32_t enabled = g_audioOpen;
    if (enabled == 0)
        return enabled;

    g_sfxUnmuted = 1;
    ((struct ObjUntyped *)(1))->Sfx_SetStartAudible();

    uint32_t count = g_activeSoundCount;
    struct ActiveSound *record = g_activeSounds;
    for (int32_t index = 0; index < (int32_t)count; ++index, ++record) {
        if (record->handle != -1 && (record->play_flags_low & 1) != 0) {
            uint32_t volume = ((struct ObjUntyped *)(AUDIO_CATEGORY_SFX))->Audio_GetCategoryVolume();
            Audio_SetChannelVolumePercent(record->handle, (int32_t)volume, 0);
        }
        count = g_activeSoundCount;
    }
    return count;
}

/* 0x402890 */
uint32_t Audio_IsSfxStartAudible(void)
{
    return Sfx_IsStartAudible();
}

/* 0x4028a0 */
uint32_t ObjUntyped::Audio_AddOpenArchive(void)
{
    int32_t archive_id = (int32_t)this;

    uint32_t end_ptr;
    uint32_t cur_ptr;
    uint32_t slot;

    end_ptr = g_audioOpen;

    if (end_ptr == 0) {
        return 0;
    }

    if (archive_id == -1) {
        return 0;
    }

    slot = 0;

    cur_ptr = (uint32_t)g_openArchiveIds;

    for (slot = 0; slot < 16; slot++) {
        if (((uint32_t *)g_openArchiveIds)[slot] == 0xffffffff) {
            break;
        }
    }

    if (slot >= 0x10) {
        return 0;
    }

    ((uint32_t *)g_openArchiveIds)[slot] = (uint32_t)archive_id;

    return 0;
}

/* 0x4028e0 */
uint32_t ObjUntyped::Audio_CloseArchiveOnce(void)
{
    int32_t id = (int32_t)this;
    int32_t *table = (int32_t *)g_openArchiveIds;
    uint32_t i;

    if (g_audioOpen == 0 || id == -1)
        return g_audioOpen;

    for (i = 0; i < 16; i++) {
        if (table[i] == id)
            break;
    }
    if (i >= 16)
        return (uint32_t)&table[16];

    uint32_t result = ((struct ObjUntyped *)(table[i]))->Archive_Close();
    table[i] = -1;
    return result;
}

/* 0x402930 */
uint32_t AM_FASTCALL Audio_AddActiveSound(int32_t id, int32_t handle, uint32_t flags)
{
    if (g_audioOpen == 0)
        return 0;
    if (id == -1 || handle == -1)
        return g_audioOpen;
    uint32_t count = g_activeSoundCount;
    if (count >= 0x800)
        return count;
    struct ActiveSound *r = &g_activeSounds[count];
    r->sound_id = id;
    r->handle = handle;
    r->play_flags = (uint16_t)flags;
    int32_t res;
    if ((flags & 4) == 4)
        res = ((struct ObjUntyped *)(handle))->Voice_GetVolumeBySoundId();
    else if ((flags & 8) == 8)
        res = ((struct ObjUntyped *)(handle))->Music_GetVolumeBySoundId();
    else
        res = ((struct ObjUntyped *)(handle))->Sfx_GetVolumeBySoundId();
    g_activeSounds[g_activeSoundCount].buffer_volume = res;
    uint32_t type;
    if ((flags & 1) == 1)
        type = 1;
    else if ((flags & 8) == 8)
        type = 8;
    else if ((flags & 4) == 4)
        type = 4;
    else
        type = flags;
    switch (type & 0xffff) {
    case 1: Sfx_SetVolume(handle, (uint32_t)res); break;
    case 4: Voice_SetVolume(handle, (uint32_t)res); break;
    case 8: Music_SetVolume(handle, (uint32_t)res); break;
    }
    ((struct ObjUntyped *)(type))->Audio_GetCategoryVolume();
    uint32_t n = g_activeSoundCount + 1;
    g_activeSoundCount = n;
    if (g_activeSoundPeak < n)
        g_activeSoundPeak = n;
    return n;
}

/* 0x402a50 */
uint32_t ObjUntyped::Audio_FindActiveSoundByHandle(void)
{
    int32_t handle = (int32_t)this;
    uint32_t ecx;
    ecx = g_audioOpen;
    uint32_t esi;
    esi = (uint32_t)handle;
    uint32_t eax;
    eax = 0xffffffff;

    if (ecx == 0) {
        goto	end;
    }

    if (esi == 0xffffffff) {
        goto	end;
    }

    uint32_t * ptr;
    ptr = (uint32_t *)g_activeSoundHandles;
    uint32_t index;
    index = 0;

    if (*ptr != esi) {
        do {
            if (index >= g_activeSoundCount) {
                goto	fail;
            }
            ptr += 4;
            index++;
        } while (*ptr != esi);
    }

    if (index < g_activeSoundCount) {
        eax = (uint32_t)g_activeSoundsAddress + index * 0x10;
        goto	end;
    }

fail:
    eax = ((struct ObjUntyped *)(esi))->Voice_Find();
    if (eax == 0xffffffff) {
        eax = ((struct ObjUntyped *)(esi))->Music_Find();
        if (eax == 0xffffffff) {
            eax = ((struct ObjUntyped *)(esi))->Sfx_Find();
        }
    }

end:
    return eax;
}

/* 0x402ac0 */
uint32_t ObjUntyped::Audio_FindActiveSoundBySoundId(void)
{
    uint32_t sound_id = (uint32_t)this;
    uint32_t edx;
    edx = g_audioOpen;
    uint32_t eax;
    eax = 0xffffffff;
    uint32_t edi;
    uint32_t esi;
    uint32_t edi_saved;
    uint32_t esi_saved;

    esi_saved = 0;
    edi_saved = 0;

    if (edx == 0) {
        goto	end;
    }
    if (sound_id == 0xffffffff) {
        goto	end;
    }

    edi = g_activeSoundCount;
    edx = 0;
    if (edi == 0) {
        goto	check_thresholds;
    }

    esi = (uint32_t)g_activeSoundsAddress;
    while (1) {
        if (edx >= edi) {
            break;
        }
        if (*(uint32_t *)esi == sound_id) {
            break;
        }
        edx++;
        esi += 0x10;
    }

    if (edx >= edi) {
        goto	check_thresholds;
    }

    edx = edx << 4;
    edx = edx + (uint32_t)g_activeSoundsAddress;
    eax = edx;
    goto	end;

check_thresholds:
    if (sound_id < 0x1388) {
        if (sound_id < 0x7d0) {
            if (sound_id < 0x3e8) {
                goto	end;
            }
            return (uint32_t)((struct ObjUntyped *)(sound_id))->Sfx_FindBySoundId();
        }
        return (uint32_t)((struct ObjUntyped *)(sound_id))->Music_FindBySoundId();
    }
    return (uint32_t)((struct ObjUntyped *)(sound_id))->Voice_FindBySoundId();

end:
    return eax;
}

/* 0x402b40 */
uint32_t ObjUntyped::Audio_RemoveActiveSound(void)
{
    int32_t handle = (int32_t)this;
    uint32_t idx = 0;
    struct ActiveSound *base = g_activeSounds;

    if (handle != -1 && g_audioOpen != 0) {
        if (base[0].handle != handle) {
            while (1) {
                if (idx >= g_activeSoundCount) break;
                idx++;
                if (base[idx].handle == handle) break;
            }
        }
        if (base[idx].handle == -1) {
            return 1;
        }
        if (idx >= g_activeSoundCount) {
            return 1;
        }
        base[idx].sound_id = -1;
        base[idx].handle = -1;
        base[idx].play_flags = 0;
        base[idx].buffer_volume = 0;
    }
    return 0;
}

/* 0x402bc0 */
uint32_t AM_FASTCALL Audio_RemoveActiveSoundAndWave(int32_t handle, uint32_t wave_slot)
{

    if (handle == -1 || g_audioOpen == 0)
        return 0;

    uint32_t ebx = g_activeSoundCount;
    uint32_t esi = 0;

    if ((int32_t)g_firstActiveSoundHandle != handle) {
        while (esi < ebx) {
            esi++;
            if (*(int32_t *)(g_activeSoundHandles + (esi * 0x10)) == handle)
                break;
        }
    }

    if (*(uint32_t *)(g_activeSoundHandles + (esi * 0x10)) == 0xffffffff)
        return 1;
    if (esi >= ebx)
        return 1;

    *(uint32_t *)(g_activeSoundsAddress + (esi * 0x10)) = 0xffffffff;
    *(uint32_t *)(g_activeSoundHandles + (esi * 0x10)) = 0xffffffff;
    *(uint16_t *)(g_activeSoundPlayFlags + (esi * 0x10)) = 0;
    *(uint32_t *)(g_activeSoundBufferVolumes + (esi * 0x10)) = 0;

    ((struct ObjUntyped *)(wave_slot))->Wave_Release();
    return 0;
}

/* 0x402c40 */
uint32_t AM_FASTCALL Audio_OffsetChannelVolume(int32_t handle, uint32_t offset)
{

    uint32_t eax;
    eax = g_audioOpen;
    uint16_t bx;
    bx = (uint16_t)offset;
    uint32_t edi;
    edi = (uint32_t)handle;
    uint32_t ebp;
    ebp = 1;

    if (eax == 0) {
        goto	end;
    }

    if (edi == 0xffffffff) {
        goto	end;
    }

    struct ActiveSound * obj;
    obj = (struct ActiveSound *)((struct ObjUntyped *)(edi))->Audio_FindActiveSoundByHandle();
    uint16_t ax;
    ax = (uint16_t)obj->play_flags;
    uint8_t al;
    al = (uint8_t)ax;

    int32_t volume;

    if ((al & 0x4) == 0x4) {
        volume = ((struct ObjUntyped *)((int32_t)(obj->handle)))->Voice_GetVolumeBySoundId();
    } else if ((al & 0x8) == 0x8) {
        volume = ((struct ObjUntyped *)((int32_t)(obj->handle)))->Music_GetVolumeBySoundId();
    } else if ((al & 0x1) == 0x1) {
        volume = ((struct ObjUntyped *)((int32_t)(obj->handle)))->Sfx_GetVolumeBySoundId();
    } else {
        volume = handle;
    }

    int32_t ecx_signed;
    ecx_signed = (int32_t)(int16_t)bx;
    int32_t edx;
    edx = volume + ecx_signed;

    if (edx > 0) {
        edx = 0;
    }

    if (edx < -10000) {
        edx = -10000;
    }

    ax = (uint16_t)obj->play_flags;
    al = (uint8_t)ax;

    if ((al & 0x4) == 0x4) {
        uint32_t ret;
        ret = Voice_SetVolume(edi, (uint32_t)edx);
        if (ret != 0) {
            goto	end;
        }
        ebp = 0;
    } else if ((al & 0x8) == 0x8) {
        uint32_t ret;
        ret = Music_SetVolume(edi, (uint32_t)edx);
        if (ret != 0) {
            goto	end;
        }
        ebp = 0;
    } else if ((al & 0x1) == 0x1) {
        uint32_t ret;
        ret = Sfx_SetVolume(edi, (uint32_t)edx);
        if (ret != 0) {
            goto	end;
        }
        ebp = 0;
    } else {
        ebp = 0;
    }

end:
    return ebp;
}

/* 0x402d30 */
int32_t ObjUntyped::Audio_FindSoundIdByName(void)
{
    void * name = (void *)this;
    const uint8_t *input = (const uint8_t *)name;
    const uint8_t *table;
    int32_t result = -1;
    int32_t found;

    table = (const uint8_t *)g_sfxNames;
    for (;;) {
        found = *(const int32_t *)table;
        if (found == -1)
            break;

        const uint8_t *entry = table + 4;
        const uint8_t *name_cursor = input;
        for (;;) {
            uint8_t first = entry[0];
            if (first != name_cursor[0])
                break;
            if (first == 0) {
                result = found;
                return result;
            }

            uint8_t second = entry[1];
            if (second != name_cursor[1])
                break;
            entry += 2;
            name_cursor += 2;
            if (second == 0) {
                result = found;
                return result;
            }
        }
        table += 0x48;
    }

    table = (const uint8_t *)g_musicNames;
    for (;;) {
        found = *(const int32_t *)table;
        if (found == -1)
            break;

        const uint8_t *entry = table + 4;
        const uint8_t *name_cursor = input;
        for (;;) {
            uint8_t first = entry[0];
            if (first != name_cursor[0])
                break;
            if (first == 0) {
                result = found;
                return result;
            }

            uint8_t second = entry[1];
            if (second != name_cursor[1])
                break;
            entry += 2;
            name_cursor += 2;
            if (second == 0) {
                result = found;
                return result;
            }
        }
        table += 0x48;
    }

    table = (const uint8_t *)g_voiceNames;
    for (;;) {
        found = *(const int32_t *)table;
        if (found == -1)
            break;

        const uint8_t *entry = table + 4;
        const uint8_t *name_cursor = input;
        for (;;) {
            uint8_t first = entry[0];
            if (first != name_cursor[0])
                break;
            if (first == 0) {
                result = found;
                return result;
            }

            uint8_t second = entry[1];
            if (second != name_cursor[1])
                break;
            entry += 2;
            name_cursor += 2;
            if (second == 0) {
                result = found;
                return result;
            }
        }
        table += 0x48;
    }

    return result;
}

/* 0x402e60 */
void * ObjUntyped::Audio_GetSoundName(void)
{
    int32_t sound_id = (int32_t)this;
    uint32_t id = (uint32_t)sound_id;
    struct Image *entry;

    entry = (struct Image *)g_sfxNames;
    while ((uint32_t)(uintptr_t)entry->source_surface != UINT32_MAX) {
        if ((uint32_t)(uintptr_t)entry->source_surface == id)
            return &entry->mask_pixels;
        ++entry;
    }

    entry = (struct Image *)g_musicNames;
    while ((uint32_t)(uintptr_t)entry->source_surface != UINT32_MAX) {
        if ((uint32_t)(uintptr_t)entry->source_surface == id)
            return &entry->mask_pixels;
        ++entry;
    }

    entry = (struct Image *)g_voiceNames;
    while ((uint32_t)(uintptr_t)entry->source_surface != UINT32_MAX) {
        if ((uint32_t)(uintptr_t)entry->source_surface == id)
            return &entry->mask_pixels;
        ++entry;
    }

    return 0;
}

struct SoundName {
    int32_t sound_id;
    uint8_t name[0x44];
};

/* 0x402ee0 */
int32_t ObjUntyped::Audio_GetWaveSoundName(void)
{
    uint32_t key = (uint32_t)this;
    struct AudioWave *entry;
    uint32_t index;
    const struct SoundName *table;

    if (Wave_FindBySlot((int32_t)key, &entry, &index) != 2 &&
        entry != (struct AudioWave *)(uintptr_t)0xffffffffu) {
        table = (const struct SoundName *)g_sfxNames;
        for (;;) {
            if (table->sound_id == -1)
                break;
            if (table->sound_id == entry->sound_id)
                return (int32_t)&table->name;
            table++;
        }

        table = (const struct SoundName *)g_musicNames;
        for (;;) {
            if (table->sound_id == -1)
                break;
            if (table->sound_id == entry->sound_id)
                return (int32_t)&table->name;
            table++;
        }

        table = (const struct SoundName *)g_voiceNames;
        for (;;) {
            if (table->sound_id == -1)
                break;
            if (table->sound_id == entry->sound_id)
                return (int32_t)&table->name;
            table++;
        }
    }

    return 0;
}

/* 0x402f80 */
uint32_t AudioEntries_Nop(void)
{
    return 0;
}

/* 0x402f90 */
uint32_t AM_FASTCALL Audio_SetSfxVolumeAtPoint(int32_t first_point, uint32_t point)
{

    if (first_point == -1) {
        return 0;
    }

    uint32_t esi = ((struct ObjUntyped *)(AUDIO_CATEGORY_SFX))->Audio_GetCategoryVolume();

    int32_t eax_result = ((struct ObjUntyped *)(point))->Audio_DistanceVolumePercent();

    int32_t prod32 = (int32_t)((uint32_t)eax_result * (uint32_t)esi);
    int32_t edx = (int32_t)(((int64_t)prod32 * (int64_t)0x51eb851f) >> 32) >> 5;
    edx += (int32_t)((uint32_t)edx >> 31);

    return Audio_SetChannelVolumePercent(first_point, edx, 0);
}

/* 0x402fe0 */
uint32_t AM_FASTCALL Audio_StartSfxAtObject(int32_t id, uint32_t object)
{

    if (id != -1) {
        uint32_t category = ((struct ObjUntyped *)(AUDIO_CATEGORY_SFX))->Audio_GetCategoryVolume();
        uint32_t distance = ((struct ObjUntyped *)(object))->Audio_ObjectVolumePercent();
        int32_t product = (int32_t)((uint32_t)distance * (uint32_t)category);
        int64_t scaled_full = (int64_t)product * (int64_t)(int32_t)0x51eb851fU;
        int32_t scaled = (int32_t)(scaled_full >> 32) >> 5;

        scaled += (int32_t)((uint32_t)scaled >> 31);
        ((struct ObjUntyped *)(id))->Audio_StartChannel();
        return Audio_SetChannelVolumePercent(id, scaled, 0);
    }

    return 0;
}

/* 0x403030 */
int32_t AM_FASTCALL Audio_PlaySfxAtObject(int32_t id, int32_t b)
{
    int32_t h = -1;
    int32_t scale = (int32_t)((struct ObjUntyped *)(AUDIO_CATEGORY_SFX))->Audio_GetCategoryVolume();
    int32_t level = (int32_t)(((struct ObjUntyped *)(b))->Audio_ObjectVolumePercent() * (uint32_t)scale) / 100;
    if (level == 0)
        return -1;
    if ((int32_t)((struct ObjUntyped *)(id))->Audio_FindActiveSoundBySoundId() == -1) {
        h = Audio_CreateChannel(g_sfxArchiveId, id, 0, 1);
        Audio_AddActiveSound(id, h, 1);
    } else {
        h = Audio_CreateChannel(g_sfxArchiveId, id, 0, 0x4001);
    }
    if (h != -1) {
        ((struct ObjUntyped *)(h))->Audio_StartChannel();
        Audio_SetChannelVolumePercent(h, level, 0);
    }
    return h;
}

/* 0x4030d0 */
int32_t AM_FASTCALL Audio_PlayOneShotSfxAtPoint(uint32_t first_point, uint32_t point)
{

    uint32_t ebp;
    ebp = first_point;
    uint32_t edi;
    edi = point;
    int32_t esi;
    esi = -1;
    uint32_t ebx;

    ebx = ((struct ObjUntyped *)(AUDIO_CATEGORY_SFX))->Audio_GetCategoryVolume();
    edi = ((struct ObjUntyped *)(edi))->Audio_DistanceVolumePercent();

    int32_t prod32 = (int32_t)(edi * ebx);
    int32_t edx = (int32_t)(((int64_t)prod32 * (int64_t)0x51eb851f) >> 32) >> 5;
    edx += (int32_t)((uint32_t)edx >> 31);
    edi = (uint32_t)edx;

    if (edi == 0) {
        goto	L_done;
    }

    uint32_t ecx;
    ecx = g_sfxArchiveId;
    esi = Audio_CreateChannel(ecx, ebp, 0, 0x4001);
    if (esi == -1) {
        goto	L_done;
    }

    ecx = esi;
    ((struct ObjUntyped *)(ecx))->Audio_StartChannel();
    Audio_SetChannelVolumePercent(ecx, edi, 0);

L_done:
    return esi;
}

/* 0x403140 */
uint32_t AM_FASTCALL Audio_SetChannelVolumePercent(int32_t id, int32_t level, int32_t arg)
{
    if (id == -1)
        return 0;
    int32_t value;
    if (level == 0) {
        value = -10000;
    } else {
        value = (level - 100) * 18;
        if (value > 0)
            value = 0;
        if (value < -1800)
            value = -1800;
    }
    return Audio_SetChannelVolume(id, (uint32_t)value, arg);
}

/* 0x403190 */
int32_t ObjUntyped::Audio_DistanceVolumePercent(void)
{
    uint32_t first_point = (uint32_t)this;
    uint32_t v1 = Sarge_GetPrimaryPosition();
    int32_t v2 = Math_ApproximatePointDistance((void *)(first_point), &v1);
    int32_t v3 = v2 * 100 / 0x5dc;
    int32_t v4 = 100 - v3;
    if (v4 < 10) {
        v4 = 0;
    }
    if (v4 > 100) {
        v4 = 100;
    }
    return v4;
}

/* 0x4031e0 */
uint32_t ObjUntyped::Audio_ObjectVolumePercent(void)
{
    int32_t object = (int32_t)this;
    if (object == 0) {
        return 0x64;
    }
    return ((struct ObjUntyped *)(object + 4))->Audio_DistanceVolumePercent();
}

/* 0x403200 */
uint32_t AM_FASTCALL Audio_SilenceChannel(int32_t handle, int32_t percent, uint32_t store_in_entry)
{
    if (handle != -1) {
        return Audio_SetChannelVolumePercent(handle, percent, (int32_t)store_in_entry);
    }
    return 0;
}

/* 0x403220 */
uint32_t AM_FASTCALL Audio_SetVolumeFromPercentPassArgument(int32_t handle, int32_t percent, uint32_t store_in_entry)
{

    if (handle == -1) {
        return 0;
    }

    if (percent == 0) {
        Audio_SetChannelVolume(handle, (int32_t)0xffffd8f0, store_in_entry);
        return 0;
    }

    int32_t temp = (percent - 0x64) * 9;
    temp = temp * 2;

    if (temp > 0) {
        temp = 0;
    }

    if (temp >= (int32_t)0xfffff8f8) {
        Audio_SetChannelVolume(handle, temp, store_in_entry);
        return 0;
    }

    Audio_SetChannelVolume(handle, (int32_t)0xfffff8f8, store_in_entry);
    return 0;
}

/* 0x403270 */
uint32_t AM_FASTCALL Audio_StepChannelVolume(int32_t handle, uint32_t step_count)
{
    if (handle == -1) {
        return 0;
    }

    uint32_t eax = ((struct ObjUntyped *)(handle))->Audio_GetChannelVolume();
    uint32_t ecx = step_count + step_count * 8;
    int32_t edx = (int32_t)(eax + ecx * 2);
    if (edx > 0) {
        edx = 0;
    }
    if (edx < -1800) {
        edx = -1800;
    }
    return Audio_SetChannelVolume(handle, (uint32_t)edx, 0);
}

/* 0x4032b0 */
uint32_t ObjUntyped::Audio_PlayNewSoundFlags(uint32_t flags)
{
    int32_t sound_id = (int32_t)this;
    if (sound_id == -1) {
        return 0;
    }
    if ((flags & 0x4000) == 0x4000) {
        return Audio_PlayNewSound(sound_id, flags, 1);
    } else {
        return Audio_PlayNewSound(sound_id, flags, 0);
    }
}

/* 0x4032e0 */
uint32_t ObjUntyped::Audio_ReleaseSoundIfValid(void)
{
    int32_t sound_id = (int32_t)this;
    if (sound_id == -1) {
        return 0;
    }
    return ((struct ObjUntyped *)(sound_id))->Audio_ReleaseSound();
}

/* 0x4032f0 */
int32_t AM_FASTCALL Audio_PlayNewSound(int32_t id, uint32_t dx, int32_t loop)
{
    if (id == -1)
        return -1;
    uint8_t lo = (uint8_t)dx;
    if ((lo & 8) == 8 && g_musicReady == 0)
        return -1;
    if ((lo & 4) == 4 && g_voiceReady == 0)
        return -1;
    if ((lo & 1) == 1 && g_sfxReady == 0)
        return -1;
    uint32_t flags = ((uint32_t)id & 0xffff0000u) | (uint16_t)dx;
    flags |= 2;
    if (loop != 0)
        flags |= 0x4000;
    int32_t h;
    if ((flags & 4) == 4) {
        h = (int32_t)Voice_CreateChannel_Thunk(g_voiceArchiveId, (uint32_t)id, 0, flags);
        if (h == -1)
            return -1;
        Audio_AddActiveSound(id, h, flags);
        ((struct ObjUntyped *)(h))->Voice_Start();
    } else if ((flags & 8) == 8) {
        h = (int32_t)Music_CreateChannel_Thunk(g_musicArchiveId, (uint32_t)id, 0, flags);
        if (h == -1)
            return -1;
        Audio_AddActiveSound(id, h, flags);
        ((struct ObjUntyped *)(h))->Music_Start();
    } else if ((flags & 1) == 1) {
        h = Audio_CreateChannel(g_sfxArchiveId, id, 0, flags);
        if (h == -1)
            return -1;
        Audio_AddActiveSound(id, h, flags);
        ((struct ObjUntyped *)(h))->Sfx_Play();
    } else {
        return -1;
    }
    return h;
}

/* 0x403440 */
uint32_t ObjUntyped::Audio_StopAndFreeSound(void)
{
    int32_t sound_id = (int32_t)this;
    struct ActiveSound *record;
    uint32_t resource = UINT32_MAX;
    uint32_t result = 0;

    if (sound_id != -1) {
        for (;;) {
            result = ((struct ObjUntyped *)((uint32_t)sound_id))->Audio_FindActiveSoundBySoundId();
            record = (struct ActiveSound *)(uintptr_t)result;
            if (result == UINT32_MAX || record->handle == -1)
                break;

            if (resource == (uint32_t)record->handle) {
                result = (uint32_t)record->handle;
                break;
            }

            ((struct ObjUntyped *)(record->sound_id))->Audio_StopSoundChain();
            resource = (uint32_t)record->handle;
            if ((record->play_flags & 4U) != 0)
                ((struct ObjUntyped *)(record->handle))->Voice_FreeAndRemove();
            else if ((record->play_flags & 8U) != 0)
                ((struct ObjUntyped *)(record->handle))->Music_FreeAndRemove();
        }
    }

    return result;
}

/* 0x4034b0 */
void Audio_FreeTestAndStreamSounds(void)
{
    uint32_t i;

    if (g_audioOpen == 0)
        return;

    if (g_sfxTestHandle != 0) {
        uint32_t result = ((struct ObjUntyped *)(g_sfxTestHandle))->Audio_FindActiveSoundByHandle();
        if (result != UINT32_MAX) {
            struct ActiveSound *record = (struct ActiveSound *)(uintptr_t)result;
            ((struct ObjUntyped *)(record->handle))->Sfx_Free();
            ((struct ObjUntyped *)(record->handle))->Audio_RemoveActiveSound();
        }
    }
    if (g_musicTestHandle != 0) {
        uint32_t result = ((struct ObjUntyped *)(g_musicTestHandle))->Audio_FindActiveSoundByHandle();
        if (result != UINT32_MAX) {
            struct ActiveSound *record = (struct ActiveSound *)(uintptr_t)result;
            ((struct ObjUntyped *)(record->handle))->Music_Free();
            ((struct ObjUntyped *)(record->handle))->Audio_RemoveActiveSound();
        }
    }
    if (g_voiceTestHandle != 0) {
        uint32_t result = ((struct ObjUntyped *)(g_voiceTestHandle))->Audio_FindActiveSoundByHandle();
        if (result != UINT32_MAX) {
            struct ActiveSound *record = (struct ActiveSound *)(uintptr_t)result;
            ((struct ObjUntyped *)(record->handle))->Voice_Free();
            ((struct ObjUntyped *)(record->handle))->Audio_RemoveActiveSound();
        }
    }

    for (i = 0; i < g_activeSoundCount; ++i) {
        struct ActiveSound *record = &g_activeSounds[i];
        uint16_t flags;

        if (record->handle == -1)
            continue;
        flags = record->play_flags;
        if ((flags & 8) == 0 && (flags & 4) == 0)
            continue;

        ((struct ObjUntyped *)(record->sound_id))->Audio_StopSoundChain();
        if ((flags & 4) != 0)
            ((struct ObjUntyped *)(record->handle))->Voice_FreeAndRemove();
        else if ((flags & 8) != 0)
            ((struct ObjUntyped *)(record->handle))->Music_FreeAndRemove();

        record->sound_id = -1;
        record->handle = -1;
        record->play_flags = 0;
        record->buffer_volume = 0;
    }
}

/* 0x4035c0 */
void Audio_FreeTestSounds(void)
{
    if (g_audioOpen == 0) {
        return;
    }

    uint32_t id = g_sfxTestHandle;
    if (id != 0) {
        uint32_t raw = ((struct ObjUntyped *)((int32_t)id))->Audio_FindActiveSoundByHandle();
        if (raw != 0xffffffffu) {
            struct ActiveSound *rec = (struct ActiveSound *)(uintptr_t)raw;
            ((struct ObjUntyped *)(rec->handle))->Sfx_Free();
            ((struct ObjUntyped *)(rec->handle))->Audio_RemoveActiveSound();
        }
    }

    id = g_musicTestHandle;
    if (id != 0) {
        uint32_t raw = ((struct ObjUntyped *)((int32_t)id))->Audio_FindActiveSoundByHandle();
        if (raw != 0xffffffffu) {
            struct ActiveSound *rec = (struct ActiveSound *)(uintptr_t)raw;
            ((struct ObjUntyped *)(rec->handle))->Music_Free();
            ((struct ObjUntyped *)(rec->handle))->Audio_RemoveActiveSound();
        }
    }

    id = g_voiceTestHandle;
    if (id != 0) {
        uint32_t raw = ((struct ObjUntyped *)((int32_t)id))->Audio_FindActiveSoundByHandle();
        if (raw != 0xffffffffu) {
            struct ActiveSound *rec = (struct ActiveSound *)(uintptr_t)raw;
            ((struct ObjUntyped *)(rec->handle))->Voice_Free();
            ((struct ObjUntyped *)(rec->handle))->Audio_RemoveActiveSound();
        }
    }
}

/* 0x403640 */
void Audio_FreeFinishedSfx(void)
{
    if (g_audioOpen == 0)
        return;
    for (uint32_t i = 0; i < g_activeSoundCount; i++) {
        const struct ActiveSound *r = &g_activeSounds[i];
        if (((uint8_t)r->play_flags & 1) == 1)
            ((struct ObjUntyped *)(r->handle))->Sfx_FreeIfFinished();
    }
    Sfx_FreeFinished();
}

/* 0x403680 */
void Audio_ServiceStreams(void)
{
    if (g_audioOpen == 0)
        return;
    for (uint32_t i = 0; i < g_activeSoundCount; i++) {
        const struct ActiveSound *r = &g_activeSounds[i];
        uint16_t flags = r->play_flags;
        if (((uint8_t)flags & 8) == 8) {
            ((struct ObjUntyped *)(r->handle))->Music_Service();
        } else if (((uint8_t)flags & 4) == 4) {
            ((struct ObjUntyped *)(r->handle))->Voice_Service();
        }
    }
    Music_ServiceAll();
    Voice_ServiceAll();
}

/* 0x4036e0 */
uint32_t ObjUntyped::Audio_SetActiveSoundCount(void)
{
    uint32_t count = (uint32_t)this;
    g_activeSoundCount = count;
    return count;
}

/* 0x4036f0 */
uint32_t ObjUntyped::Audio_SetSoundTableIndex(void)
{
    uint32_t index = (uint32_t)this;
    g_progressSoundIndex = index;
    return 0;
}

/* 0x403700 */
uint32_t Audio_GetSoundTableIndex(void)
{
    return g_progressSoundIndex;
}

/* 0x403710 */
uint32_t ObjUntyped::Audio_CompactActiveSounds(void)
{
    uint32_t unused_ecx = (uint32_t)this;
    int32_t count = (int32_t)g_activeSoundCount;
    int32_t last = count - 1;
    int32_t i = 0;
    int32_t removed = 0;
    int32_t n;
    (void)unused_ecx;

    for (n = count; n > 0; n--) {
        struct ActiveSound *entry = &g_activeSounds[i];
        if (entry->handle != -1) {
            i++;
            continue;
        }
        int32_t clear = i;
        if (i < last) {
            int32_t k;
            for (k = i; k < last; k++) {
                g_activeSounds[k].sound_id = g_activeSounds[k + 1].sound_id;
                g_activeSounds[k].handle = g_activeSounds[k + 1].handle;
                g_activeSounds[k].play_flags = g_activeSounds[k + 1].play_flags;
                g_activeSounds[k].buffer_volume = g_activeSounds[k + 1].buffer_volume;
            }
            clear = last;
        }
        g_activeSounds[clear].sound_id = -1;
        g_activeSounds[clear].handle = -1;
        g_activeSounds[clear].play_flags = 0;
        g_activeSounds[clear].buffer_volume = 0;
        removed++;
    }
    g_activeSoundCount = g_activeSoundCount - (uint32_t)removed;
    return g_activeSoundCount;
}

/* 0x4037c0 */
uint32_t Audio_Update(void)
{
    Audio_ServiceStreams();
    Audio_FreeFinishedSfx();
    return ((struct ObjUntyped *)(0))->Audio_CompactActiveSounds();
}

AM_EXTERN_C_END
