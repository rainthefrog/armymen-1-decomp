#include <windows.h>
#include <math.h>
#include <string.h>
#include "am.h"
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"
#include "audio_class.h"

#include "hybrid/002_audio.h"

/* 0x401740 */
AM_EXTERN_C_BEGIN

uint32_t Audio_InitSettings(void)
{
    AM_TRACE(0x401740);
    if (g_audioOpen == 0) {
        char value[8];
        uint32_t size;

        memset(a_4e21c8, 0xff, 0x40);
        g_audioOpen = 0;
        g_4e2210 = 0;
        g_4e0108 = 0;
        g_4e220c = 0;
        g_4e2120 = 0;
        g_4e2138 = 0;
        g_4e2134 = 0;
        g_4e2130 = 0;
        g_4e211c = 0;
        g_4e2114 = 0;
        g_4e2118 = 0;
        for (int i = 0; i < 0x800; i++) {
            struct AudioEntry *r = &g_4d8108_table[i];

            r->field_0x000 = -1;
            r->field_0x004 = -1;
            r->field_0x008 = 0;
            r->sound_handle = 0;
        }
        g_4e2140 = 0;
        g_4e2128 = 0;

        g_game->sfx_enabled = 1;
        size = 7;
        if (((struct NetConnection *)(g_obj_4b4188))->CheckRegValue((uint32_t)s_4ab274, (uint32_t)value, (uint32_t)&size)) {
            if (crt_strncmp(value, s_4ab248, 3) == 0)
                g_game->sfx_enabled = 0;
            Audio_SetCategoryVolume(1, lib_atoi((uint32_t)(value + 3)));
        }
        g_game->music_enabled = 1;
        size = 7;
        if (((struct NetConnection *)(g_obj_4b4188))->CheckRegValue((uint32_t)s_4ab268, (uint32_t)value, (uint32_t)&size)) {
            if (crt_strncmp(value, s_4ab248, 3) == 0)
                g_game->music_enabled = 0;
            Audio_SetCategoryVolume(8, lib_atoi((uint32_t)(value + 3)));
        }
        g_game->voice_enabled = 1;
        size = 7;
        if (((struct NetConnection *)(g_obj_4b4188))->CheckRegValue((uint32_t)s_4ab25c, (uint32_t)value, (uint32_t)&size)) {
            if (crt_strncmp(value, s_4ab248, 3) == 0)
                g_game->voice_enabled = 0;
            Audio_SetCategoryVolume(4, lib_atoi((uint32_t)(value + 3)));
        }
        ((struct ObjUntyped *)((uint32_t)g_main_wnd->hwnd))->Audio_Open();
        Audio_SaveSettings();
    }
    return 0;
}

/* 0x401930 */
uint32_t Audio_SaveSettings(void)
{
    AM_TRACE(0x401930);
    const char *s;
    uint32_t val;

    s = s_4ab248;
    if (g_game->sfx_enabled != 0) {
        s = s_4ab240;
    }
    val = ((struct ObjUntyped *)(1))->Audio_GetCategoryVolume();
    lib_itoa(val, (uint32_t)(s + 3), 10);
    ((struct NetConnection *)(g_obj_4b4188))->RegSetValueExA_Succeeded_427860((unsigned int)(s_4ab274), (unsigned int)(s), 7);

    s = s_4ab248;
    if (g_game->music_enabled != 0) {
        s = s_4ab240;
    }
    val = ((struct ObjUntyped *)(8))->Audio_GetCategoryVolume();
    lib_itoa(val, (uint32_t)(s + 3), 10);
    ((struct NetConnection *)(g_obj_4b4188))->RegSetValueExA_Succeeded_427860((unsigned int)(s_4ab268), (unsigned int)(s), 7);

    s = s_4ab248;
    if (g_game->voice_enabled != 0) {
        s = s_4ab240;
    }
    val = ((struct ObjUntyped *)(4))->Audio_GetCategoryVolume();
    lib_itoa(val, (uint32_t)(s + 3), 10);
    ((struct NetConnection *)(g_obj_4b4188))->RegSetValueExA_Succeeded_427860((unsigned int)(s_4ab25c), (unsigned int)(s), 7);

    return 0;
}

/* 0x401a00 */
uint32_t Audio_CloseOrFreeTables(void)
{
    AM_TRACE(0x401a00);
    if (g_audioOpen != 0) {
        return Audio_Close();
    }
    return Audio_FreeAllTablesAndClearOpenFlag();
}

/* 0x401a20 */
uint32_t ObjUntyped::Audio_Open(void)
{
    uint32_t hwnd = (uint32_t)this;
    AM_TRACE(0x401a20);

    uint32_t failed = 1;

    if (g_audioOpen != 0) {
        failed = 0;
    } else {
        g_audioOpen = 1;

        if (imp_timeBeginPeriod(25) == 0 &&
            Audio_Init(hwnd, 0x500) == 0 &&
            ((struct ObjUntyped *)(0x100))->Table4e3ad0_AllocAndInitEntries() == 0 &&
            ((struct ObjUntyped *)(0x100))->Table4e3b0c_AllocAndInitEntries() == 0 &&
            ((struct ObjUntyped *)(0x100))->Voice_Init() == 0) {
            ((struct ObjUntyped *)((int32_t)s_4ab2a4))->DriveManager_ChdirDotThenPath();
            strcpy((char *)a_4e2148, s_4ab298);
            g_4e2130 = Audio_LoadByKindAndRegister((uint32_t)a_4e2148, 1);
            g_4e3ac8 = 1;
            if (g_4e2130 == 0xffffffff)
                g_4e3ac8 = 0;

            ((struct ObjUntyped *)((int32_t)s_4ab2a4))->DriveManager_ChdirDotThenPath();
            strcpy((char *)a_4e2148, s_4ab28c);
            g_4e211c = Audio_LoadByKindAndRegister((uint32_t)a_4e2148, 10);
            g_4e3b08 = 1;
            if (g_4e211c == 0xffffffff)
                g_4e3b08 = 0;

            ((struct ObjUntyped *)((int32_t)s_4ab2a4))->DriveManager_ChdirDotThenPath();
            strcpy((char *)a_4e2148, s_4ab280);
            g_4e2114 = Audio_LoadByKindAndRegister((uint32_t)a_4e2148, 6);
            g_6a5bac = 1;
            if (g_4e2114 == 0xffffffff)
                g_6a5bac = 0;

            if (g_4e3ac8 != 0 && g_4e3b08 != 0 && g_6a5bac != 0)
                failed = 0;
        }

        if (failed)
            g_audioOpen = 0;
    }

    if (g_game->sfx_enabled != 0)
        Table4d8108_RestoreFlag1EntriesVolume();
    if (g_game->music_enabled != 0)
        Table4d8108_RestoreFlag8EntriesVolume();
    if (g_game->voice_enabled != 0)
        Audio_ReapplyVolumeToFlaggedEntries();

    return failed;
}

/* 0x401c00 */
uint32_t Audio_Close(void)
{
    AM_TRACE(0x401c00);
    Table6a5bb8_FreeBuffersAndInvalidate();
    if (g_audioOpen != 0) {
        Table4d8108_StopAndReleaseEntriesByCategory();
        imp_timeEndPeriod(0x19);
        return Audio_FreeAllTablesAndClearOpenFlag();
    }
    return 0;
}

/* 0x401c30 */
uint32_t Audio_FreeAllTablesAndClearOpenFlag(void)
{
    uint32_t *entry = (uint32_t *)a_4e21c8;
    uint32_t *end = (uint32_t *)a_4e2208;

    AM_TRACE(0x401c30);

    while (entry < end) {
        if (*entry != UINT32_MAX) {
            ((struct ObjUntyped *)((int32_t)*entry))->Table4e3afc_ReleaseEntryFileAndBuffer();
            *entry = UINT32_MAX;
        }
        ++entry;
    }

    Timer_ReleaseAllEntriesAndFreeTables();
    TimerTable_FreeAll();
    Table4e3ad0_FreeAllAndCloseFile();
    uint32_t result = Tables4e3ae4_FreeAndCloseFiles();
    g_audioOpen = 0;
    return result;
}

/* 0x401c80 */
int32_t AM_FASTCALL Audio_LoadByKindAndRegister(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x401c80);
    int32_t esi = -1;

    if (g_audioOpen == 0) {
        return -1;
    }

    uint8_t dl = (uint8_t)arg_2;
    if ((dl & 4) == 4) {
        esi = (int32_t)((struct ObjUntyped *)(arg_1))->File_OpenAndReadFirstBlock_468a90();
    } else if ((dl & 8) == 8) {
        esi = (int32_t)((struct ObjUntyped *)((const char*)(arg_1)))->File_OpenAndReadFirstBlock_410c90();
    } else if ((dl & 1) == 1) {
        esi = (int32_t)((struct ObjUntyped *)(arg_1))->File_OpenAndReadBlock810();
    }

    if (esi != -1) {
        ((struct ObjUntyped *)(esi))->Audio_RegisterHandleInFreeSlot();
    }

    return esi;
}

/* 0x401cd0 */
uint32_t ObjUntyped::Table4e21c8_ReleaseAllEntriesMatchingId(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x401cd0);
    int32_t *esi = (int32_t *)a_4e21c8;
    int32_t edi = arg_1;

    do {
        if (*esi == edi) {
            ((struct ObjUntyped *)(edi))->Table4e3afc_ReleaseEntryFileAndBuffer();
            *esi = -1;
        }
        esi++;
    } while ((uint8_t *)esi < (uint8_t *)a_4e2208);

    return 0;
}

/* 0x401d00 */
int32_t AM_FASTCALL Audio_CreateBufferDispatchByFlags(uint32_t ecx, int32_t edx, uint32_t a, uint32_t flags)
{
    AM_TRACE(0x401d00);
    if (g_audioOpen == 0 || edx == -1)
        return -1;
    if ((flags & 4) == 4)
        return Voice_CreateBufferFromWave(ecx, edx, a, flags);
    if ((flags & 8) == 8)
        return Audio_CreateStreamingBufferFromWave(ecx, edx, a, flags);
    return Audio_CreateSoundBufferFromWave(ecx, edx, a, flags);
}

/* 0x401d60 */
int32_t ObjUntyped::Audio_FillBufferById_401d60(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x401d60);
    uint32_t result;
    struct AudioEntry *entry;

    if (g_audioOpen == 0)
        return 1;
    if (arg_1 == -1)
        return 0;

    result = ((struct ObjUntyped *)(arg_1))->Table4d8108_FindEntryById();
    if (result == UINT32_MAX)
        return 1;

    entry = (struct AudioEntry *)(uintptr_t)result;
    if (entry->field_0x008_low & 1)
        return 1;

    do {
        int32_t filled;

        if (entry->field_0x008_low & 4)
            filled = ((struct ObjUntyped *)(entry->field_0x000))->Voice_FillBufferByEntryId();
        else
            filled = ((struct ObjUntyped *)(entry->field_0x000))->Audio_LockBufferAndPadSilence();
        if (filled != 0)
            return 1;

        if (entry->field_0x008_low & 4)
            arg_1 = ((struct ObjUntyped *)(entry->field_0x004))->Timer_GetEntryField48ById();
        else
            arg_1 = ((struct ObjUntyped *)(entry->field_0x004))->Table4e3b08_GetEntryField44ById();
    } while (arg_1 != -1);

    return 0;
}

/* 0x401df0 */
uint32_t AM_FASTCALL Audio_StartOrCreateEntryById(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x401df0);

    uint32_t eax = g_audioOpen;
    if (eax == 0) {
        return 1;
    }

    uint32_t esi = (uint32_t)arg_1;
    uint16_t bx = (uint16_t)arg_2;

    if (esi == 0xffffffff) {
        return 0;
    }

    uint32_t var1 = ((struct ObjUntyped *)(esi))->Audio_FindEntryById();

    if (var1 != 0xffffffff) {
        struct ObjE4 *obj = (struct ObjE4 *)var1;
        uint32_t edi = (uint32_t)obj->current_image;

        if (bx == 0) {
            bx = (uint16_t)obj->field_0x008;
        }

        uint8_t bl = (uint8_t)bx;

        if ((bl & 4) == 4) {
            if (g_4ab258_Get_4026e0() != 0) {
                return (uint32_t)((struct ObjUntyped *)(edi))->Timer_StartEventTimeSetEvent();
            }
        } else if ((bl & 8) == 8) {
            if (Global4e3b10_Get_4027b0() != 0) {
                return (uint32_t)((struct ObjUntyped *)(edi))->Audio_StartStreamingBuffer();
            }
        } else if ((bl & 1) == 1) {
            if (g_4b280c_Get_402890() != 0) {
                return (uint32_t)((struct ObjUntyped *)(edi))->Table4e3ac8_RestartEntryPlayback();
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
            edi = Audio_CreateBufferDispatchByFlags(g_4e2130, esi, 0, combined);
        } else if ((bl & 4) == 4) {
            edi = Audio_CreateBufferDispatchByFlags(g_4e2114, esi, 0, combined);
        } else if ((bl & 8) == 8) {
            edi = Audio_CreateBufferDispatchByFlags(g_4e211c, esi, 0, combined);
        } else {
            edi = combined;
        }

        if ((bx & 0x4000) != 0x4000) {
            Audio_AddEntry(esi, edi, combined);
        }

        if ((bl & 4) == 4) {
            if (g_4ab258_Get_4026e0() != 0) {
                return (uint32_t)((struct ObjUntyped *)(edi))->Timer_StartEventTimeSetEvent();
            }
        } else if ((bl & 8) == 8) {
            if (Global4e3b10_Get_4027b0() != 0) {
                return (uint32_t)((struct ObjUntyped *)(edi))->Audio_StartStreamingBuffer();
            }
        } else if ((bl & 1) == 1) {
            if (g_4b280c_Get_402890() != 0) {
                return (uint32_t)((struct ObjUntyped *)(edi))->Table4e3ac8_RestartEntryPlayback();
            }
        }

        return 0;
    }
}

/* 0x401f40 */
uint32_t ObjUntyped::Audio_StartEntryById(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x401f40);

    uint32_t eax;
    eax = g_audioOpen;
    uint32_t esi;
    esi = 1;

    if (eax == 0) {
        goto	L_401fd4;
    }

    if (arg_1 == (int32_t)(uint32_t)-1) {
        esi = 0;
        goto	L_401fd4;
    }

    struct ObjE4 * obj;
    obj = (struct ObjE4 *)((struct ObjUntyped *)(arg_1))->Table4d8108_FindEntryById();
    if ((uint32_t)obj == (uint32_t)-1) {
        esi = 0;
        goto	L_401fd4;
    }

    uint8_t al;
    al = (uint8_t)obj->field_0x008;

    if ((al & 4) == 4) {
        if (g_4ab258_Get_4026e0() == 0) {
            goto	L_401fd4;
        }
        eax = ((struct ObjUntyped *)((int32_t)obj->current_image))->Timer_StartEventTimeSetEvent();
        esi = eax;
        goto	L_401fd4;
    }

    if ((al & 8) == 8) {
        if (Global4e3b10_Get_4027b0() == 0) {
            goto	L_401fd4;
        }
        eax = ((struct ObjUntyped *)((int32_t)obj->current_image))->Audio_StartStreamingBuffer();
        esi = eax;
        goto	L_401fd4;
    }

    if ((al & 1) == 1) {
        esi = 0;
        if (g_4b280c_Get_402890() == 0) {
            goto	L_401fd4;
        }
        eax = ((struct ObjUntyped *)((int32_t)obj->current_image))->Table4e3ac8_RestartEntryPlayback();
        esi = eax;
        goto	L_401fd4;
    }

L_401fd4:
    return esi;
}

/* 0x401fe0 */
int32_t ObjUntyped::StopEntryById_401fe0(void)
{
    int32_t arg_1 = (int32_t)this;
    int32_t result = 1;

    AM_TRACE(0x401fe0);

    if (g_audioOpen == 0 || arg_1 == -1)
        return 0;

    struct AudioEntry *record =
        (struct AudioEntry *)(uintptr_t)((struct ObjUntyped *)(arg_1))->Table4d8108_FindEntryById();
    if ((uintptr_t)record == UINT32_MAX)
        return 0;

    if ((record->field_0x008 & 1U) != 0) {
        result = (int32_t)((struct ObjUntyped *)(record->field_0x004))->Audio_StopEntryByKey_40f7f0();
        if ((record->flags_high_byte_0x40 & 0x40U) != 0) {
            ((struct ObjUntyped *)(record->field_0x004))->Table4e3ac8_ReleaseEntry();
            ((struct ObjUntyped *)(record->field_0x004))->Table4d8108_ClearEntryById();
        }
        return result != 0 ? result : 0;
    }

    result = 0;
    int32_t id = record->field_0x000;
    while (id != -1) {
        uint32_t handled;
        if ((record->field_0x008 & 4U) != 0)
            handled = ((struct ObjUntyped *)(record->field_0x004))->Timer_KillEvent_469320();
        else
            handled = ((struct ObjUntyped *)(record->field_0x004))->Timer_KillEntryTimerById_411530();

        if (handled != 0) {
            result = 1;
            break;
        }

        if ((record->field_0x008 & 4U) != 0)
            id = ((struct ObjUntyped *)(id))->Timer_GetEntryField48ById();
        else
            id = ((struct ObjUntyped *)(id))->Table4e3b08_GetEntryField44ById();

        if ((record->field_0x008 & 0x4000U) != 0) {
            if ((record->field_0x008 & 4U) != 0)
                ((struct ObjUntyped *)(record->field_0x004))->Timer_KillEventByIdAndCall402b40();
            else
                ((struct ObjUntyped *)(record->field_0x004))->Audio_FreeTimerAndClearEntryById();
        }

        uint32_t next = ((struct ObjUntyped *)(id))->Audio_FindEntryById();
        if (next == UINT32_MAX)
            return 0;
        record = (struct AudioEntry *)(uintptr_t)next;
    }

    return result;
}

/* 0x4020e0 */
uint32_t ObjUntyped::Audio_KillEntryTimerChainById(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4020e0);

    uint32_t result;
    result = 1;

    if (g_audioOpen != 0) {
        if (arg_1 == -1) {
            result = 0;
        } else {
            struct AudioEntry * esi;
            esi = (struct AudioEntry *)((struct ObjUntyped *)(arg_1))->Audio_FindEntryById();
            if ((uint32_t)esi == 0xffffffff) {
                result = 0;
            } else {
                uint8_t al;
                al = esi->field_0x008_low;
                if ((al & 1) == 1) {
                    result = 1;
                } else {
                    uint32_t edi;
                    edi = (uint32_t)esi->field_0x004;
                    if (edi == 0xffffffff) {
                        result = 1;
                    } else {
                        int32_t ebx;
                        ebx = 0;
                        while (1) {
                            uint8_t cl;
                            cl = esi->field_0x008_low;
                            if ((cl & 4) == 4) {
                                ebx = ((struct ObjUntyped *)((int32_t)esi->field_0x004))->Timer_KillEvent_469320();
                            } else {
                                ebx = ((struct ObjUntyped *)((int32_t)esi->field_0x004))->Timer_KillEntryTimerById_411530();
                            }
                            if (ebx != 0) {
                                break;
                            }

                            cl = esi->field_0x008_low;
                            if ((cl & 4) == 4) {
                                edi = ((struct ObjUntyped *)((int32_t)esi->field_0x000))->Timer_GetEntryField48ById();
                            } else {
                                edi = ((struct ObjUntyped *)((int32_t)esi->field_0x000))->Table4e3b08_GetEntryField44ById();
                            }

                            uint16_t ax;
                            ax = esi->field_0x008;
                            if ((ax & 0x4000) == 0x4000) {
                                if ((ax & 4) == 4) {
                                    ((struct ObjUntyped *)((uint32_t)esi->field_0x004))->Timer_KillEventByIdAndCall402b40();
                                } else {
                                    ((struct ObjUntyped *)((uint32_t)esi->field_0x004))->Audio_FreeTimerAndClearEntryById();
                                }
                            }

                            if (edi == 0xffffffff) {
                                result = 0;
                                goto	done;
                            }

                            struct AudioEntry * new_esi;
                            new_esi = (struct AudioEntry *)((struct ObjUntyped *)((int32_t)esi->field_0x000))->Audio_FindEntryById();
                            if ((uint32_t)new_esi == 0xffffffff) {
                                result = 0;
                                goto	done;
                            }
                            esi = new_esi;
                        }
                        result = 1;
                    }
                }
            }
        }
    }

done:
    return result;
}

/* 0x4021c0 */
int32_t ObjUntyped::Table4d8108_KillEntryById_4021c0(void)
{
    int32_t arg_1 = (int32_t)this;
    struct AudioEntry *record;
    int32_t id;
    int32_t next_id;
    uint32_t handled;

    AM_TRACE(0x4021c0);

    if (g_audioOpen == 0)
        return 1;
    if (arg_1 == -1)
        return 0;

    record = (struct AudioEntry *)(uintptr_t)((struct ObjUntyped *)(arg_1))->Table4d8108_FindEntryById();
    if ((uintptr_t)record == UINT32_MAX)
        return 1;

    if ((record->field_0x008_low & 1U) != 0) {
        if (((struct ObjUntyped *)(record->field_0x000))->Table4e3ad0_ClearFlagsByKey_40f820() != 0)
            return 1;
        return 0;
    }

    id = record->field_0x000;
    for (;;) {
        if (id == -1)
            return 1;

        if ((record->field_0x008_low & 4U) != 0)
            handled = ((struct ObjUntyped *)(record->field_0x004))->Timer_KillEntryTimerById_4693b0();
        else
            handled = ((struct ObjUntyped *)(record->field_0x004))->Timer_KillEvent_4115c0();

        if (handled != 0)
            return 1;

        if ((record->field_0x008_low & 4U) != 0)
            next_id = ((struct ObjUntyped *)(id))->Timer_GetEntryField48ById();
        else
            next_id = ((struct ObjUntyped *)(id))->Table4e3b08_GetEntryField44ById();

        record = (struct AudioEntry *)(uintptr_t)((struct ObjUntyped *)((uint32_t)next_id))->Audio_FindEntryById();
        if ((uintptr_t)record == UINT32_MAX)
            return 0;
        id = next_id;
    }
}

/* 0x402270 */
int32_t ObjUntyped::Rec4d8108_ReleaseById(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x402270);
    if (g_audioOpen == 0)
        return 1;
    if (arg_1 == -1)
        return 0;

    uint32_t rec_addr = ((struct ObjUntyped *)((uint32_t)arg_1))->Audio_FindEntryById();
    if (rec_addr == UINT32_MAX)
        return 0;

    struct AudioEntry *rec = (struct AudioEntry *)(uintptr_t)rec_addr;
    uint16_t flags = rec->field_0x008;
    int32_t result = 1;

    if ((flags & 1u) == 1u) {
        result = ((struct ObjUntyped *)(rec->field_0x004))->Table4e3ac8_ReleaseEntry();
    } else if ((flags & 4u) == 4u) {
        result = ((struct ObjUntyped *)(rec->field_0x004))->Timer_KillEventById();
    } else if ((flags & 8u) == 8u) {
        result = ((struct ObjUntyped *)(rec->field_0x004))->Timer_FreeEntryById();
    }

    if (result != 0)
        return result;

    ((struct ObjUntyped *)(rec->field_0x004))->Table4d8108_ClearEntryById();
    return 0;
}

/* 0x4022e0 */
uint32_t fn_4022e0(void)
{
    AM_TRACE(0x4022e0);
    return g_4e0108;
}

/* 0x4022f0 */
uint32_t ObjUntyped::fn_4022f0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4022f0);
    g_4e0108 = arg_1;
    return 0;
}

/* 0x402300 */
uint32_t ObjUntyped::Table4d8108_FindEntryByIdThenCallByTypeBit_402300(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x402300);

    uint32_t eax;
    eax = g_audioOpen;
    uint32_t esi;
    esi = (uint32_t)arg_1;
    uint32_t edi;
    edi = 0;

    if (eax == 0) {
        goto	label_402366;
    }

    if (esi == 0xffffffff) {
        goto	label_402360;
    }

    eax = ((struct ObjUntyped *)(esi))->Table4d8108_FindEntryById();
    if (eax == 0xffffffff) {
        goto	label_402366;
    }

    uint16_t al;
    al = (uint16_t)((struct ObjE4 *)eax)->field_0x008;

    if ((al & 4) == 4) {
        edi = ((struct ObjUntyped *)(esi))->Table6a5ba8_GetEntryVolume_4696b0();
        return edi;
    }

    if ((al & 8) == 8) {
        edi = ((struct ObjUntyped *)(esi))->Table4e3b0c_IdIfFoundAndCall410500Zero_4118c0();
        return edi;
    }

    if ((al & 1) == 1) {
        edi = ((struct ObjUntyped *)(esi))->Table4e3ad0_IdIfFoundAndCall410500Zero_40fbf0();
        return edi;
    }

label_402366:
    return edi;

label_402360:
    edi = g_4e220c;
    goto	label_402366;
}

/* 0x402370 */
uint32_t AM_FASTCALL Audio_SetEntryVolumeById(int32_t arg_1, uint32_t arg_2, int32_t arg_3)
{
    AM_TRACE(0x402370);
    uint32_t eax;
    eax = g_audioOpen;
    int32_t esi;
    esi = arg_1;
    uint32_t edi;
    edi = arg_2;

    if (eax == 0) {
        goto	label_df;
    }

    if (esi == -1) {
        g_4e220c = edi;
        goto	label_df;
    }

    eax = ((struct ObjUntyped *)(esi))->Table4d8108_FindEntryById();
    if (eax == 0xffffffff) {
        goto	label_df;
    }

    if (arg_3 != 0) {
        ((struct Obj4490d0 *)eax)->field_0x00c = (int32_t)edi;
    }

    uint16_t ax;
    ax = ((struct Obj4490d0 *)eax)->field_0x008_low;
    uint8_t al;
    al = (uint8_t)ax;
    uint8_t cl;
    cl = al & 0x4;
    if (cl == 0x4) {
        Timer_SetEventBufferVolume(esi, edi);
        return 0;
    }

    al &= 0x8;
    if (al == 0x8) {
        Audio_SetBufferVolumeById(esi, edi);
        return 0;
    }

    SoundRec4e3ad0_SetVolumeById(esi, edi);
    return 0;

label_df:
    return 0;
}

/* 0x4023f0 */
uint32_t Get_g_4e2120_4023f0(void)
{
    AM_TRACE(0x4023f0);
    return g_4e2120;
}

/* 0x402400 */
uint32_t ObjUntyped::Set_g_4e2120_AndReturn0_402400(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x402400);
    g_4e2120 = arg_1;
    return 0;
}

/* 0x402410 */
int32_t AM_FASTCALL Audio_CreateBuffersFromIdListReversed(uint32_t arg_1, void *arg_2, uint32_t arg_3)
{
    AM_TRACE(0x402410);

    int32_t esi;
    esi = -1;
    uint32_t ebx;
    ebx = 0;
    int32_t * edi;
    edi = (int32_t *)arg_2;
    int32_t local_0x10;
    local_0x10 = -1;

    if (g_audioOpen == 0) {
        goto	L_done;
    }

    int32_t eax;
    eax = *edi;

    if (eax == esi) {
        goto	L_after_scan;
    }

    while (eax != -1) {
        edi++;
        ebx++;
        eax = *edi;
    }

L_after_scan:
    edi--;
    ebx--;

    if (ebx == 0) {
        goto	L_done;
    }

    while (1) {
        uint32_t ebp;
        ebp = arg_3;

        int32_t edx_val;
        edx_val = *edi;

        esi = Audio_CreateBufferDispatchByFlags(arg_1, edx_val, ebp, 0);

        if (esi == -1) {
            goto	L_done;
        }

        SetEntryField44Or48ByFlag4_4024a0(esi, local_0x10, ebp);

        edi--;

        uint32_t ecx;
        ecx = ebx;
        ebx--;

        local_0x10 = esi;

        if (ecx != 0) {
            continue;
        }

        goto	L_return;
    }

L_done:
    ;

L_return:
    return esi;
}

/* 0x4024a0 */
uint32_t AM_FASTCALL SetEntryField44Or48ByFlag4_4024a0(uint32_t arg_1, uint32_t arg_2, uint8_t arg_3)
{
    AM_TRACE(0x4024a0);
    uint32_t esi = g_audioOpen;
    if (esi == 0) {
        return 1;
    }
    if ((arg_3 & 4) == 4) {
        return Timer_SetEntryField48ById(arg_1, arg_2);
    } else {
        return Table4e3b0c_SetEntryField44ByKey4(arg_1, arg_2);
    }
}

/* 0x4024d0 */
uint32_t AM_FASTCALL Audio_SetCategoryVolume(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x4024d0);
    uint16_t cx = (uint16_t)arg_1;
    uint32_t val = cx;
    val--;
    if (val == 0) {
        uint32_t ecx = arg_2;
        return ((struct ObjUntyped *)(ecx))->Table4e3ad0_SetVolumeOnAllEntries();
    }
    val -= 3;
    if (val == 0) {
        uint32_t ecx = arg_2;
        return ((struct ObjUntyped *)(ecx))->Voice_ApplyVolumeToAllEntries();
    }
    val -= 4;
    if (val != 0) {
        return 0;
    }
    uint32_t ecx = arg_2;
    return ((struct ObjUntyped *)(ecx))->Table4e3b0c_SetVolumeOnAllEntries();
}

/* 0x402510 */
uint32_t ObjUntyped::Audio_GetCategoryVolume(void)
{
    uint32_t kind = (uint32_t)this;
    AM_TRACE(0x402510);
    switch ((uint16_t)kind) {
    case 1: return g_4b2810_Get();
    case 4: return Voice_GetVolume_46a150();
    case 8: return Audio_ReturnVolume_4123c0();
    default: return 0;
    }
}

/* 0x402550 */
uint32_t AM_FASTCALL CallIfTableOrTimerHasEntry_402550(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x402550);
    uint32_t result = 0;
    if (g_audioOpen != 0) {
        if (((struct ObjUntyped *)(arg_1))->Table4e3b0c_HasEntryWithField28() != 0) {
            Table4e3b0c_TimeKillEventAndFlag80ByField28_4119c0(arg_1, 0, 0, 0, 0);
            result = 1;
        } else {
            if (((struct ObjUntyped *)(arg_1))->Timer_HasEntryWithMmEventId() != 0) {
                Rec6a5ba8_TimeSetEventCallback(arg_1, 0, 0, 0, 0);
                result = 1;
            }
        }
    }
    return result;
}

/* 0x402620 */
void Table4d8108_MuteFlag4Entries(void)
{
    AM_TRACE(0x402620);
    if (g_audioOpen == 0)
        return;
    g_4ab258 = 0;
    ((struct ObjUntyped *)(0))->g_6a63b8_Set_46a5a0();
    for (uint32_t i = 0; i < g_4e2140; i++) {
        struct AudioEntry *r = &g_4d8108_table[i];
        if (r->field_0x004 != -1 && ((uint8_t)r->field_0x008 & 4) == 4)
            Audio_SetVolumeFromPercent(r->field_0x004, 0, 0);
    }
}

/* 0x402680 */
uint32_t Audio_ReapplyVolumeToFlaggedEntries(void)
{
    AM_TRACE(0x402680);
    uint32_t g_4e2208_val = g_audioOpen;
    if (g_4e2208_val != 0) {
        g_4ab258 = 1;
        ((struct ObjUntyped *)(1))->g_6a63b8_Set_46a5a0();
        uint32_t record_count = g_4e2140;
        if (record_count != 0) {
            int32_t i = 0;
            struct AudioEntry *rec = g_4d8108_table;
            do {
                if (rec->field_0x004 != 0xffffffff) {
                    if ((rec->field_0x008 & 4) == 4) {
                        Audio_SetVolumeFromPercent(rec->field_0x004, ((struct ObjUntyped *)(4))->Audio_GetCategoryVolume(), 0);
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
uint32_t g_4ab258_Get_4026e0(void)
{
    AM_TRACE(0x4026e0);
    return g_4ab258;
}

/* 0x4026f0 */
void Table4d8108_MuteFlag8Entries(void)
{
    AM_TRACE(0x4026f0);
    if (g_audioOpen == 0)
        return;
    g_4ab254 = 0;
    ((struct ObjUntyped *)(0))->g_4e3b10_Set_412580();
    for (uint32_t i = 0; i < g_4e2140; i++) {
        struct AudioEntry *r = &g_4d8108_table[i];
        if (r->field_0x004 != -1 && ((uint8_t)r->field_0x008 & 8) == 8)
            Audio_SetVolumeFromPercent(r->field_0x004, 0, 0);
    }
}

/* 0x402750 */
uint32_t Table4d8108_RestoreFlag8EntriesVolume(void)
{
    AM_TRACE(0x402750);
    if (g_audioOpen == 0)
        return 0;
    g_4ab254 = 1;
    ((struct ObjUntyped *)(1))->g_4e3b10_Set_412580();
    struct AudioEntry *rec = g_4d8108_table;
    for (uint32_t i = 0; i < g_4e2140; i++, rec++) {
        if (rec->field_0x004 != 0xffffffff && (rec->field_0x008 & 0x8) == 0x8)
            Audio_SetVolumeFromPercent(rec->field_0x004, ((struct ObjUntyped *)(8))->Audio_GetCategoryVolume(), 0);
    }
    return g_4e2140;
}

/* 0x4027b0 */
uint32_t Global4e3b10_Get_4027b0(void)
{
    AM_TRACE(0x4027b0);
    return Global4e3b10_Get_412590();
}

/* 0x4027c0 */
void Table4d8108_MuteFlag1Entries(void)
{
    AM_TRACE(0x4027c0);
    if (g_audioOpen == 0)
        return;
    g_4ab250 = 0;
    ((struct ObjUntyped *)(0))->g_4b280c_Set_40fec0();
    for (uint32_t i = 0; i < g_4e2140; i++) {
        const struct AudioEntry *r = &g_4d8108_table[i];
        if (r->field_0x004 != -1 && ((uint8_t)r->field_0x008 & 1) == 1)
            Audio_SetVolumeFromPercent(r->field_0x004, 0, 0);
    }
}

/* 0x402820 */
uint32_t Table4d8108_RestoreFlag1EntriesVolume(void)
{
    AM_TRACE(0x402820);

    uint32_t enabled = g_audioOpen;
    if (enabled == 0)
        return enabled;

    g_4ab250 = 1;
    ((struct ObjUntyped *)(1))->g_4b280c_Set_40fec0();

    uint32_t count = g_4e2140;
    struct AudioEntry *record = g_4d8108_table;
    for (int32_t index = 0; index < (int32_t)count; ++index, ++record) {
        if (record->field_0x004 != -1 && (record->field_0x008_low & 1) != 0) {
            uint32_t volume = ((struct ObjUntyped *)(1))->Audio_GetCategoryVolume();
            Audio_SetVolumeFromPercent(record->field_0x004, (int32_t)volume, 0);
        }
        count = g_4e2140;
    }
    return count;
}

/* 0x402890 */
uint32_t g_4b280c_Get_402890(void)
{
    AM_TRACE(0x402890);
    return Get_g_4b280c_40fed0();
}

/* 0x4028a0 */
uint32_t ObjUntyped::Audio_RegisterHandleInFreeSlot(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4028a0);

    uint32_t end_ptr;
    uint32_t cur_ptr;
    uint32_t slot;

    end_ptr = g_audioOpen;

    if (end_ptr == 0) {
        return 0;
    }

    if (arg_1 == -1) {
        return 0;
    }

    slot = 0;

    cur_ptr = (uint32_t)a_4e21c8;

    for (slot = 0; slot < 16; slot++) {
        if (*(uint32_t *)cur_ptr == 0xffffffff) {
            break;
        }
        cur_ptr += 4;
        if (cur_ptr >= end_ptr) {
            break;
        }
    }

    if (slot >= 0x10) {
        return 0;
    }

    ((uint32_t *)a_4e21c8)[slot] = (uint32_t)arg_1;

    return 0;
}

/* 0x4028e0 */
uint32_t ObjUntyped::Table4e21c8_ReleaseFirstEntryMatchingId(void)
{
    int32_t id = (int32_t)this;
    AM_TRACE(0x4028e0);
    int32_t *table = (int32_t *)a_4e21c8;
    uint32_t i;

    if (g_audioOpen == 0 || id == -1)
        return g_audioOpen;

    for (i = 0; i < 16; i++) {
        if (table[i] == id)
            break;
    }
    if (i >= 16)
        return (uint32_t)&table[16];

    uint32_t result = ((struct ObjUntyped *)(table[i]))->Table4e3afc_ReleaseEntryFileAndBuffer();
    table[i] = -1;
    return result;
}

/* 0x402930 */
uint32_t AM_FASTCALL Audio_AddEntry(int32_t id, int32_t handle, uint32_t flags)
{
    AM_TRACE(0x402930);
    if (g_audioOpen == 0)
        return 0;
    if (id == -1 || handle == -1)
        return g_audioOpen;
    uint32_t count = g_4e2140;
    if (count >= 0x800)
        return count;
    struct AudioEntry *r = &g_4d8108_table[count];
    r->field_0x000 = id;
    r->field_0x004 = handle;
    r->field_0x008 = (uint16_t)flags;
    int32_t res;
    if ((flags & 4) == 4)
        res = ((struct ObjUntyped *)(handle))->Table6a5ba8_GetEntryVolume_4696b0();
    else if ((flags & 8) == 8)
        res = ((struct ObjUntyped *)(handle))->Table4e3b0c_IdIfFoundAndCall410500Zero_4118c0();
    else
        res = ((struct ObjUntyped *)(handle))->Table4e3ad0_IdIfFoundAndCall410500Zero_40fbf0();
    g_4d8108_table[g_4e2140].sound_handle = res;
    uint32_t kind;
    if ((flags & 1) == 1)
        kind = 1;
    else if ((flags & 8) == 8)
        kind = 8;
    else if ((flags & 4) == 4)
        kind = 4;
    else
        kind = flags;
    switch (kind & 0xffff) {
    case 1: SoundRec4e3ad0_SetVolumeById(handle, (uint32_t)res); break;
    case 4: Timer_SetEventBufferVolume(handle, (uint32_t)res); break;
    case 8: Audio_SetBufferVolumeById(handle, (uint32_t)res); break;
    }
    ((struct ObjUntyped *)(kind))->Audio_GetCategoryVolume();
    uint32_t n = g_4e2140 + 1;
    g_4e2140 = n;
    if (g_4e2128 < n)
        g_4e2128 = n;
    return n;
}

/* 0x402a50 */
uint32_t ObjUntyped::Table4d8108_FindEntryById(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x402a50);
    uint32_t ecx;
    ecx = g_audioOpen;
    uint32_t esi;
    esi = (uint32_t)arg_1;
    uint32_t eax;
    eax = 0xffffffff;

    if (ecx == 0) {
        goto	end;
    }

    if (esi == 0xffffffff) {
        goto	end;
    }

    uint32_t * ptr;
    ptr = (uint32_t *)a_4d810c;
    uint32_t index;
    index = 0;

    if (*ptr != esi) {
        do {
            if (index >= g_4e2140) {
                goto	fail;
            }
            ptr += 4;
            index++;
        } while (*ptr != esi);
    }

    if (index < g_4e2140) {
        eax = (uint32_t)a_4d8108 + index * 0x10;
        goto	end;
    }

fail:
    eax = ((struct ObjUntyped *)(esi))->Timer_FindEvent();
    if (eax == 0xffffffff) {
        eax = ((struct ObjUntyped *)(esi))->Table4e3b0c_FindEntryByKey0xc();
        if (eax == 0xffffffff) {
            eax = ((struct ObjUntyped *)(esi))->Table4e3ac8_FindEntryByKey4();
        }
    }

end:
    return eax;
}

/* 0x402ac0 */
uint32_t ObjUntyped::Audio_FindEntryById(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x402ac0);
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
    if (arg_1 == 0xffffffff) {
        goto	end;
    }

    edi = g_4e2140;
    edx = 0;
    if (edi == 0) {
        goto	check_thresholds;
    }

    esi = (uint32_t)a_4d8108;
    while (1) {
        if (edx >= edi) {
            break;
        }
        if (*(uint32_t *)esi == arg_1) {
            break;
        }
        edx++;
        esi += 0x10;
    }

    if (edx >= edi) {
        goto	check_thresholds;
    }

    edx = edx << 4;
    edx = edx + (uint32_t)a_4d8108;
    eax = edx;
    goto	end;

check_thresholds:
    if (arg_1 < 0x1388) {
        if (arg_1 < 0x7d0) {
            if (arg_1 < 0x3e8) {
                goto	end;
            }
            return (uint32_t)((struct ObjUntyped *)(arg_1))->Table4e3ad0_FindEntryByKey0();
        }
        return (uint32_t)((struct ObjUntyped *)(arg_1))->Table4e3b0c_FindEntryByKey4();
    }
    return (uint32_t)((struct ObjUntyped *)(arg_1))->Timer_FindEntryById();

end:
    return eax;
}

/* 0x402b40 */
uint32_t ObjUntyped::Table4d8108_ClearEntryById(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x402b40);
    uint32_t idx = 0;
    struct AudioEntry *base = g_4d8108_table;

    if (arg_1 != -1 && g_audioOpen != 0) {
        if (base[0].field_0x004 != arg_1) {
            while (1) {
                if (idx >= g_4e2140) break;
                idx++;
                if (base[idx].field_0x004 == arg_1) break;
            }
        }
        if (base[idx].field_0x004 == -1) {
            return 1;
        }
        if (idx >= g_4e2140) {
            return 1;
        }
        base[idx].field_0x000 = -1;
        base[idx].field_0x004 = -1;
        base[idx].field_0x008 = 0;
        base[idx].sound_handle = 0;
    }
    return 0;
}

/* 0x402bc0 */
uint32_t AM_FASTCALL Table4d8108_ReleaseEntryByKey(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x402bc0);
    uint32_t esi;
    esi = 0;
    uint32_t ebx;
    ebx = g_4e2140;
    uint32_t edi;
    edi = g_4d810c;

    if (arg_1 == -1) {
        goto	end;
    }

    if (g_audioOpen == 0) {
        goto	end;
    }

    if (edi != arg_1) {
        do {
            if (esi >= ebx) {
                goto	end;
            }
            edi = (uint32_t)a_4d810c + (esi * 0x10);
            esi = esi + 1;
        } while (*(uint32_t *)edi != arg_1);
    }

    if (*(uint32_t *)(a_4d810c + (esi * 0x10)) == 0xffffffff) {
        goto	end;
    }

    if (esi >= ebx) {
        goto	end;
    }

    *(uint32_t *)(a_4d8108 + (esi * 0x10)) = 0xffffffff;
    *(uint32_t *)(a_4d810c + (esi * 0x10)) = 0xffffffff;
    *(uint16_t *)(a_4d8110 + (esi * 0x10)) = 0;
    *(uint32_t *)(a_4d8114 + (esi * 0x10)) = 0;

    ((struct ObjUntyped *)(arg_2))->Table4e3ae4_ReleaseRef();

end:
    return 0;
}

/* 0x402c40 */
uint32_t AM_FASTCALL Audio_OffsetVolumeById(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x402c40);

    uint32_t eax;
    eax = g_audioOpen;
    uint16_t bx;
    bx = (uint16_t)arg_2;
    uint32_t edi;
    edi = (uint32_t)arg_1;
    uint32_t ebp;
    ebp = 1;

    if (eax == 0) {
        goto	end;
    }

    if (edi == 0xffffffff) {
        goto	end;
    }

    struct ObjE4 * obj;
    obj = (struct ObjE4 *)((struct ObjUntyped *)(edi))->Table4d8108_FindEntryById();
    uint16_t ax;
    ax = (uint16_t)obj->field_0x008;
    uint8_t al;
    al = (uint8_t)ax;

    if ((al & 0x4) == 0x4) {
        ((struct ObjUntyped *)((int32_t)(obj->current_image)))->Table6a5ba8_GetEntryVolume_4696b0();
    } else if ((al & 0x8) == 0x8) {
        ((struct ObjUntyped *)((int32_t)(obj->current_image)))->Table4e3b0c_IdIfFoundAndCall410500Zero_4118c0();
    } else if ((al & 0x1) == 0x1) {
        ((struct ObjUntyped *)((int32_t)(obj->current_image)))->Table4e3ad0_IdIfFoundAndCall410500Zero_40fbf0();
    } else {
        eax = (uint32_t)arg_1;
    }

    int32_t ecx_signed;
    ecx_signed = (int32_t)bx;
    int32_t edx;
    edx = (int32_t)arg_2 + ecx_signed;

    if (edx <= 0) {
        edx = 0;
    }

    if (edx >= 0xffffd8f0) {
        edx = 0xffffd8f0;
    }

    ax = (uint16_t)obj->field_0x008;
    al = (uint8_t)ax;

    if ((al & 0x4) == 0x4) {
        uint32_t ret;
        ret = Timer_SetEventBufferVolume(edi, (uint32_t)edx);
        if (ret != 0) {
            goto	end;
        }
        ebp = 0;
    } else if ((al & 0x8) == 0x8) {
        uint32_t ret;
        ret = Audio_SetBufferVolumeById(edi, (uint32_t)edx);
        if (ret != 0) {
            goto	end;
        }
        ebp = 0;
    } else if ((al & 0x1) == 0x1) {
        uint32_t ret;
        ret = SoundRec4e3ad0_SetVolumeById(edi, (uint32_t)edx);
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
int32_t ObjUntyped::NameTables_FindIdByName(void)
{
    void * arg_1 = (void *)this;
    const uint8_t *input = (const uint8_t *)arg_1;
    const uint8_t *table;
    int32_t result = -1;
    int32_t found;

    AM_TRACE(0x402d30);

    table = (const uint8_t *)a_4be618;
    for (;;) {
        found = *(const int32_t *)table;
        if (found == -1)
            break;

        const uint8_t *entry = table + 4;
        const uint8_t *candidate = input;
        for (;;) {
            uint8_t first = entry[0];
            if (first != candidate[0])
                break;
            if (first == 0) {
                result = found;
                return result;
            }

            uint8_t second = entry[1];
            if (second != candidate[1])
                break;
            entry += 2;
            candidate += 2;
            if (second == 0) {
                result = found;
                return result;
            }
        }
        table += 0x48;
    }

    table = (const uint8_t *)a_4bf8a8;
    for (;;) {
        found = *(const int32_t *)table;
        if (found == -1)
            break;

        const uint8_t *entry = table + 4;
        const uint8_t *candidate = input;
        for (;;) {
            uint8_t first = entry[0];
            if (first != candidate[0])
                break;
            if (first == 0) {
                result = found;
                return result;
            }

            uint8_t second = entry[1];
            if (second != candidate[1])
                break;
            entry += 2;
            candidate += 2;
            if (second == 0) {
                result = found;
                return result;
            }
        }
        table += 0x48;
    }

    table = (const uint8_t *)a_4bfbc0;
    for (;;) {
        found = *(const int32_t *)table;
        if (found == -1)
            break;

        const uint8_t *entry = table + 4;
        const uint8_t *candidate = input;
        for (;;) {
            uint8_t first = entry[0];
            if (first != candidate[0])
                break;
            if (first == 0) {
                result = found;
                return result;
            }

            uint8_t second = entry[1];
            if (second != candidate[1])
                break;
            entry += 2;
            candidate += 2;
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
void * ObjUntyped::NameTables_FindNameById(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x402e60);
    uint32_t id = (uint32_t)arg_1;
    struct Image *entry;

    entry = (struct Image *)a_4be618;
    while ((uint32_t)(uintptr_t)entry->source_surface != UINT32_MAX) {
        if ((uint32_t)(uintptr_t)entry->source_surface == id)
            return &entry->field_0x004;
        ++entry;
    }

    entry = (struct Image *)a_4bf8a8;
    while ((uint32_t)(uintptr_t)entry->source_surface != UINT32_MAX) {
        if ((uint32_t)(uintptr_t)entry->source_surface == id)
            return &entry->field_0x004;
        ++entry;
    }

    entry = (struct Image *)a_4bfbc0;
    while ((uint32_t)(uintptr_t)entry->source_surface != UINT32_MAX) {
        if ((uint32_t)(uintptr_t)entry->source_surface == id)
            return &entry->field_0x004;
        ++entry;
    }

    return 0;
}

struct NameTableEntry {
    int32_t field_0x000;
    uint8_t field_0x004[0x44];
};

/* 0x402ee0 */
int32_t ObjUntyped::NameTables_FindNameByEntryKey(void)
{
    uint32_t key = (uint32_t)this;
    AM_TRACE(0x402ee0);
    struct SoundRecord *entry;
    uint32_t index;
    const struct NameTableEntry *table;

    if (Table4e3ae4_FindEntryById((int32_t)key, &entry, &index) != 2 &&
        entry != (struct SoundRecord *)(uintptr_t)0xffffffffu) {
        table = (const struct NameTableEntry *)a_4be618;
        for (;;) {
            if (table->field_0x000 == -1)
                break;
            if (table->field_0x000 == entry->field_0x000)
                return (int32_t)&table->field_0x004;
            table++;
        }

        table = (const struct NameTableEntry *)a_4bf8a8;
        for (;;) {
            if (table->field_0x000 == -1)
                break;
            if (table->field_0x000 == entry->field_0x000)
                return (int32_t)&table->field_0x004;
            table++;
        }

        table = (const struct NameTableEntry *)a_4bfbc0;
        for (;;) {
            if (table->field_0x000 == -1)
                break;
            if (table->field_0x000 == entry->field_0x000)
                return (int32_t)&table->field_0x004;
            table++;
        }
    }

    return 0;
}

/* 0x402f80 */
uint32_t fn_402f80(void)
{
    AM_TRACE(0x402f80);
    return 0;
}

/* 0x402f90 */
uint32_t AM_FASTCALL Audio_SetVolumeByDistance(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x402f90);

    if (arg_1 == -1) {
        return 0;
    }

    uint32_t esi = ((struct ObjUntyped *)(1))->Audio_GetCategoryVolume();

    int32_t eax_result = ((struct ObjUntyped *)(arg_2))->Obj_DistancePercentOf1500_403190();

    int32_t ecx = eax_result;
    int64_t product = (int64_t)(int32_t)ecx * (int64_t)(int32_t)esi;
    int64_t tmp = product * (int64_t)0x51eb851f;
    int32_t edx = (int32_t)(tmp >> 32);
    int32_t sign = edx >> 31;
    edx += sign;

    return Audio_SetVolumeFromPercent(arg_1, edx, 0);
}

/* 0x402fe0 */
uint32_t AM_FASTCALL Audio_SetVolumeScaledByObjDistance(int32_t id, uint32_t object)
{
    AM_TRACE(0x402fe0);

    if (id != -1) {
        uint32_t category = ((struct ObjUntyped *)(1))->Audio_GetCategoryVolume();
        uint32_t distance = ((struct ObjUntyped *)(object))->Obj_DistancePercentOf1500OrDefault100();
        int32_t product = (int32_t)((uint32_t)distance * (uint32_t)category);
        int64_t scaled_full = (int64_t)product * (int64_t)(int32_t)0x51eb851fU;
        int32_t scaled = (int32_t)(scaled_full >> 32) >> 5;

        scaled += (int32_t)((uint32_t)scaled >> 31);
        ((struct ObjUntyped *)(id))->Audio_StartEntryById();
        return Audio_SetVolumeFromPercent(id, scaled, 0);
    }

    return 0;
}

/* 0x403030 */
int32_t AM_FASTCALL Audio_PlayBufferScaledByCategory1(int32_t id, int32_t b)
{
    AM_TRACE(0x403030);
    int32_t h = -1;
    int32_t scale = (int32_t)((struct ObjUntyped *)(1))->Audio_GetCategoryVolume();
    int32_t level = (int32_t)(((struct ObjUntyped *)(b))->Obj_DistancePercentOf1500OrDefault100() * (uint32_t)scale) / 100;
    if (level == 0)
        return -1;
    if ((int32_t)((struct ObjUntyped *)(id))->Audio_FindEntryById() == -1) {
        h = Audio_CreateBufferDispatchByFlags(g_4e2130, id, 0, 1);
        Audio_AddEntry(id, h, 1);
    } else {
        h = Audio_CreateBufferDispatchByFlags(g_4e2130, id, 0, 0x4001);
    }
    if (h != -1) {
        ((struct ObjUntyped *)(h))->Audio_StartEntryById();
        Audio_SetVolumeFromPercent(h, level, 0);
    }
    return h;
}

/* 0x4030d0 */
int32_t AM_FASTCALL Audio_StartSoundScaledByDistance(uint32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x4030d0);

    uint32_t ebp;
    ebp = arg_1;
    uint32_t edi;
    edi = arg_2;
    int32_t esi;
    esi = -1;
    uint32_t ebx;

    ebx = ((struct ObjUntyped *)(1))->Audio_GetCategoryVolume();
    edi = ((struct ObjUntyped *)(edi))->Obj_DistancePercentOf1500_403190();

    uint32_t eax;
    eax = 0x51eb851f;
    uint64_t product;
    product = (uint64_t)edi * (uint64_t)eax;
    int32_t edx;
    edx = (int32_t)(product >> 35);
    eax = (int32_t)product >> 31;
    eax >>= 31;
    edx += eax;
    edi = edx;

    if (edi == 0) {
        goto	L_done;
    }

    uint32_t ecx;
    ecx = g_4e2130;
    esi = Audio_CreateBufferDispatchByFlags(ecx, edi, 0, 0x4001);
    if (esi == -1) {
        goto	L_done;
    }

    ecx = esi;
    ((struct ObjUntyped *)(ecx))->Audio_StartEntryById();
    Audio_SetVolumeFromPercent(ecx, edi, 0);

L_done:
    return esi;
}

/* 0x403140 */
uint32_t AM_FASTCALL Audio_SetVolumeFromPercent(int32_t id, int32_t level, int32_t arg)
{
    AM_TRACE(0x403140);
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
    return Audio_SetEntryVolumeById(id, (uint32_t)value, arg);
}

/* 0x403190 */
int32_t ObjUntyped::Obj_DistancePercentOf1500_403190(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x403190);
    uint32_t v1 = Army0Obj_GetField4();
    int32_t v2 = Math_ApproxDistanceShortPoints((void *)(arg_1), &v1);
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
uint32_t ObjUntyped::Obj_DistancePercentOf1500OrDefault100(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4031e0);
    if (arg_1 == 0) {
        return 0x64;
    }
    return ((struct ObjUntyped *)(arg_1 + 4))->Obj_DistancePercentOf1500_403190();
}

/* 0x403200 */
uint32_t ObjUntyped::Audio_SetVolumeFromPercentIfValid(uint32_t arg_2)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x403200);
    if (arg_1 != -1) {
        Audio_SetVolumeFromPercent(arg_1, 0, arg_2);
    }
    return 0;
}

/* 0x403220 */
uint32_t AM_FASTCALL Audio_SetVolumeFromPercentPassArg(int32_t arg_1, int32_t arg_2, uint32_t arg_3)
{
    AM_TRACE(0x403220);

    if (arg_1 == -1) {
        return 0;
    }

    if (arg_2 == 0) {
        Audio_SetEntryVolumeById(arg_1, (int32_t)0xffffd8f0, arg_3);
        return 0;
    }

    int32_t temp = (arg_2 - 0x64) * 9;
    temp = temp * 2;

    if (temp > 0) {
        temp = 0;
    }

    if (temp >= (int32_t)0xfffff8f8) {
        Audio_SetEntryVolumeById(arg_1, temp, arg_3);
        return 0;
    }

    Audio_SetEntryVolumeById(arg_1, (int32_t)0xfffff8f8, arg_3);
    return 0;
}

/* 0x403270 */
uint32_t AM_FASTCALL Audio_AdjustVolumeByPercentStep(int32_t arg_1, uint32_t arg_2)
{
    AM_TRACE(0x403270);
    if (arg_1 == -1) {
        return 0;
    }

    uint32_t eax = ((struct ObjUntyped *)(arg_1))->Table4d8108_FindEntryByIdThenCallByTypeBit_402300();
    uint32_t ecx = arg_2 + arg_2 * 8;
    int32_t edx = (int32_t)(eax + ecx * 2);
    if (edx > 0) {
        edx = 0;
    }
    if (edx < -1800) {
        edx = -1800;
    }
    return Audio_SetEntryVolumeById(arg_1, (uint32_t)edx, 0);
}

/* 0x4032b0 */
uint32_t ObjUntyped::Event_PlaySoundId_4032b0(uint32_t arg_2)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4032b0);
    if (arg_1 == -1) {
        return 0;
    }
    if ((arg_2 & 0x4000) == 0x4000) {
        return Audio_StartSoundByIdAndFlags(arg_1, arg_2, 1);
    } else {
        return Audio_StartSoundByIdAndFlags(arg_1, arg_2, 0);
    }
}

/* 0x4032e0 */
uint32_t ObjUntyped::Rec4d8108_ReleaseByIdIfValid(void)
{
    int32_t arg_1 = (int32_t)this;
    AM_TRACE(0x4032e0);
    if (arg_1 == -1) {
        return 0;
    }
    return ((struct ObjUntyped *)(arg_1))->Rec4d8108_ReleaseById();
}

/* 0x4032f0 */
int32_t AM_FASTCALL Audio_StartSoundByIdAndFlags(int32_t id, uint32_t dx, int32_t loop)
{
    AM_TRACE(0x4032f0);
    if (id == -1)
        return -1;
    uint8_t lo = (uint8_t)dx;
    if ((lo & 8) == 8 && g_4e3b08 == 0)
        return -1;
    if ((lo & 4) == 4 && g_6a5bac == 0)
        return -1;
    if ((lo & 1) == 1 && g_4e3ac8 == 0)
        return -1;
    uint32_t flags = ((uint32_t)id & 0xffff0000u) | (uint16_t)dx;
    flags |= 2;
    if (loop != 0)
        flags |= 0x4000;
    int32_t h;
    if ((flags & 4) == 4) {
        h = (int32_t)Voice_CreateBufferFromWave_Forward_46a440(g_4e2114, (uint32_t)id, 0, flags);
        if (h == -1)
            return -1;
        Audio_AddEntry(id, h, flags);
        ((struct ObjUntyped *)(h))->Timer_StartEventTimeSetEvent();
    } else if ((flags & 8) == 8) {
        h = (int32_t)Audio_CreateStreamingBufferFromWave_Forward_412420(g_4e211c, (uint32_t)id, 0, flags);
        if (h == -1)
            return -1;
        Audio_AddEntry(id, h, flags);
        ((struct ObjUntyped *)(h))->Audio_StartStreamingBuffer();
    } else if ((flags & 1) == 1) {
        h = Audio_CreateBufferDispatchByFlags(g_4e2130, id, 0, flags);
        if (h == -1)
            return -1;
        Audio_AddEntry(id, h, flags);
        ((struct ObjUntyped *)(h))->Table4e3ac8_RestartEntryPlayback();
    } else {
        return -1;
    }
    return h;
}

/* 0x403440 */
uint32_t ObjUntyped::Audio_StopEntryAndKillLinkedById_403440(void)
{
    int32_t arg_1 = (int32_t)this;
    struct AudioEntry *record;
    uint32_t resource = UINT32_MAX;
    uint32_t result = 0;

    AM_TRACE(0x403440);

    if (arg_1 != -1) {
        for (;;) {
            result = ((struct ObjUntyped *)((uint32_t)arg_1))->Audio_FindEntryById();
            record = (struct AudioEntry *)(uintptr_t)result;
            if (result == UINT32_MAX || record->field_0x004 == -1)
                break;

            if (resource == (uint32_t)record->field_0x004) {
                result = (uint32_t)record->field_0x004;
                break;
            }

            ((struct ObjUntyped *)(record->field_0x000))->Audio_KillEntryTimerChainById();
            resource = (uint32_t)record->field_0x004;
            if ((record->field_0x008 & 4U) != 0)
                ((struct ObjUntyped *)(record->field_0x004))->Timer_KillEventByIdAndCall402b40();
            else if ((record->field_0x008 & 8U) != 0)
                ((struct ObjUntyped *)(record->field_0x004))->Audio_FreeTimerAndClearEntryById();
        }
    }

    return result;
}

/* 0x4034b0 */
void Audio_ReleaseAllEntries(void)
{
    uint32_t i;

    AM_TRACE(0x4034b0);
    if (g_audioOpen == 0)
        return;

    if (g_audioEntryId != 0) {
        uint32_t result = ((struct ObjUntyped *)(g_audioEntryId))->Table4d8108_FindEntryById();
        if (result != UINT32_MAX) {
            struct AudioEntry *record = (struct AudioEntry *)(uintptr_t)result;
            ((struct ObjUntyped *)(record->field_0x004))->Table4e3ac8_ReleaseEntry();
            ((struct ObjUntyped *)(record->field_0x004))->Table4d8108_ClearEntryById();
        }
    }
    if (g_audioStreamId != 0) {
        uint32_t result = ((struct ObjUntyped *)(g_audioStreamId))->Table4d8108_FindEntryById();
        if (result != UINT32_MAX) {
            struct AudioEntry *record = (struct AudioEntry *)(uintptr_t)result;
            ((struct ObjUntyped *)(record->field_0x004))->Timer_FreeEntryById();
            ((struct ObjUntyped *)(record->field_0x004))->Table4d8108_ClearEntryById();
        }
    }
    if (g_voiceBufferId != 0) {
        uint32_t result = ((struct ObjUntyped *)(g_voiceBufferId))->Table4d8108_FindEntryById();
        if (result != UINT32_MAX) {
            struct AudioEntry *record = (struct AudioEntry *)(uintptr_t)result;
            ((struct ObjUntyped *)(record->field_0x004))->Timer_KillEventById();
            ((struct ObjUntyped *)(record->field_0x004))->Table4d8108_ClearEntryById();
        }
    }

    for (i = 0; i < g_4e2140; ++i) {
        struct AudioEntry *record = &g_4d8108_table[i];
        uint16_t flags;

        if (record->field_0x004 == -1)
            continue;
        flags = record->field_0x008;
        if ((flags & 8) == 0 && (flags & 4) == 0)
            continue;

        ((struct ObjUntyped *)(record->field_0x000))->Audio_KillEntryTimerChainById();
        if ((flags & 4) != 0)
            ((struct ObjUntyped *)(record->field_0x004))->Timer_KillEventByIdAndCall402b40();
        else if ((flags & 8) != 0)
            ((struct ObjUntyped *)(record->field_0x004))->Audio_FreeTimerAndClearEntryById();

        record->field_0x000 = -1;
        record->field_0x004 = -1;
        record->field_0x008 = 0;
        record->sound_handle = 0;
    }
}

/* 0x4035c0 */
void Audio_ReleaseGlobalIdEntries(void)
{
    AM_TRACE(0x4035c0);
    if (g_audioOpen == 0) {
        return;
    }

    uint32_t id = g_audioEntryId;
    if (id != 0) {
        uint32_t raw = ((struct ObjUntyped *)((int32_t)id))->Table4d8108_FindEntryById();
        if (raw != 0xffffffffu) {
            struct AudioEntry *rec = (struct AudioEntry *)(uintptr_t)raw;
            ((struct ObjUntyped *)(rec->field_0x004))->Table4e3ac8_ReleaseEntry();
            ((struct ObjUntyped *)(rec->field_0x004))->Table4d8108_ClearEntryById();
        }
    }

    id = g_audioStreamId;
    if (id != 0) {
        uint32_t raw = ((struct ObjUntyped *)((int32_t)id))->Table4d8108_FindEntryById();
        if (raw != 0xffffffffu) {
            struct AudioEntry *rec = (struct AudioEntry *)(uintptr_t)raw;
            ((struct ObjUntyped *)(rec->field_0x004))->Timer_FreeEntryById();
            ((struct ObjUntyped *)(rec->field_0x004))->Table4d8108_ClearEntryById();
        }
    }

    id = g_voiceBufferId;
    if (id != 0) {
        uint32_t raw = ((struct ObjUntyped *)((int32_t)id))->Table4d8108_FindEntryById();
        if (raw != 0xffffffffu) {
            struct AudioEntry *rec = (struct AudioEntry *)(uintptr_t)raw;
            ((struct ObjUntyped *)(rec->field_0x004))->Timer_KillEventById();
            ((struct ObjUntyped *)(rec->field_0x004))->Table4d8108_ClearEntryById();
        }
    }
}

/* 0x403640 */
void Audio_ReleaseFlaggedEntryTargets(void)
{
    AM_TRACE(0x403640);
    if (g_audioOpen == 0)
        return;
    for (uint32_t i = 0; i < g_4e2140; i++) {
        const struct AudioEntry *r = &g_4d8108_table[i];
        if (((uint8_t)r->field_0x008 & 1) == 1)
            ((struct ObjUntyped *)(r->field_0x004))->Table4e3ac8_ReleaseFlaggedEntryByKey();
    }
    Table4e3ac8_ReleaseAllFlaggedEntries();
}

/* 0x403680 */
void Audio_ServiceEntriesAndTimerEvents(void)
{
    AM_TRACE(0x403680);
    if (g_audioOpen == 0)
        return;
    for (uint32_t i = 0; i < g_4e2140; i++) {
        const struct AudioEntry *r = &g_4d8108_table[i];
        uint16_t flags = r->field_0x008;
        if (((uint8_t)flags & 8) == 8) {
            ((struct ObjUntyped *)(r->field_0x004))->Audio_ServiceEntryByIdFlags();
        } else if (((uint8_t)flags & 4) == 4) {
            ((struct ObjUntyped *)(r->field_0x004))->Timer_ProcessEvent_46a480();
        }
    }
    Audio_ServiceStreamingEntries();
    Timer_ProcessEvents();
}

/* 0x4036e0 */
uint32_t ObjUntyped::Table4d8108_SetCount(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4036e0);
    g_4e2140 = arg_1;
    return arg_1;
}

/* 0x4036f0 */
uint32_t ObjUntyped::SetG4e2118FromEcx_4036f0(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x4036f0);
    g_4e2118 = arg_1;
    return 0;
}

/* 0x403700 */
uint32_t Global4e2118_Get_403700(void)
{
    AM_TRACE(0x403700);
    return g_4e2118;
}

/* 0x403710 */
uint32_t ObjUntyped::Audio_CompactEntryTable(void)
{
    uint32_t arg_1 = (uint32_t)this;
    AM_TRACE(0x403710);
    int32_t count = (int32_t)g_4e2140;
    int32_t last = count - 1;
    int32_t i = 0;
    int32_t removed = 0;
    int32_t n;
    (void)arg_1;

    for (n = count; n > 0; n--) {
        struct AudioEntry *entry = &g_4d8108_table[i];
        if (entry->field_0x004 != -1) {
            i++;
            continue;
        }
        int32_t clear = i;
        if (i < last) {
            int32_t k;
            for (k = i; k < last; k++) {
                g_4d8108_table[k].field_0x000 = g_4d8108_table[k + 1].field_0x000;
                g_4d8108_table[k].field_0x004 = g_4d8108_table[k + 1].field_0x004;
                g_4d8108_table[k].field_0x008 = g_4d8108_table[k + 1].field_0x008;
                g_4d8108_table[k].sound_handle = g_4d8108_table[k + 1].sound_handle;
            }
            clear = last;
        }
        g_4d8108_table[clear].field_0x000 = -1;
        g_4d8108_table[clear].field_0x004 = -1;
        g_4d8108_table[clear].field_0x008 = 0;
        g_4d8108_table[clear].sound_handle = 0;
        removed++;
    }
    g_4e2140 = g_4e2140 - (uint32_t)removed;
    return g_4e2140;
}

/* 0x4037c0 */
uint32_t Audio_ServiceReleaseCompact_4037c0(void)
{
    AM_TRACE(0x4037c0);
    Audio_ServiceEntriesAndTimerEvents();
    Audio_ReleaseFlaggedEntryTargets();
    return ((struct ObjUntyped *)(0))->Audio_CompactEntryTable();
}

AM_EXTERN_C_END
