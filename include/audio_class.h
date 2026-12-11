#pragma once
#include "am.h"
#include <stdint.h>
#if defined(__cplusplus) && defined(__GNUC__)
class Audio {
public:
    static uint32_t Audio_InitSettings(void) __asm__("_Audio_InitSettings");
    static uint32_t Audio_SaveSettings(void) __asm__("_Audio_SaveSettings");
    static uint32_t Audio_CloseOrFreeTables(void) __asm__("_Audio_CloseOrFreeTables");
    static AM_THISCALL uint32_t Audio_Open(uint32_t hwnd) __asm__("_Audio_Open");
    static uint32_t Audio_Close(void) __asm__("_Audio_Close");
    static uint32_t Audio_FreeAllTablesAndClearOpenFlag(void) __asm__("_Audio_FreeAllTablesAndClearOpenFlag");
    static AM_FASTCALL int32_t Audio_LoadByKindAndRegister(uint32_t arg_1, uint32_t arg_2) __asm__("@Audio_LoadByKindAndRegister@8");
    static AM_FASTCALL int32_t Audio_CreateBufferDispatchByFlags(uint32_t ecx, int32_t edx, uint32_t a, uint32_t flags) __asm__("@Audio_CreateBufferDispatchByFlags@16");
    static AM_THISCALL int32_t Audio_FillBufferById_401d60(int32_t arg_1) __asm__("_Audio_FillBufferById_401d60");
    static AM_FASTCALL uint32_t Audio_StartOrCreateEntryById(int32_t arg_1, uint32_t arg_2) __asm__("@Audio_StartOrCreateEntryById@8");
    static AM_THISCALL uint32_t Audio_StartEntryById(int32_t arg_1) __asm__("_Audio_StartEntryById");
    static AM_THISCALL uint32_t Audio_KillEntryTimerChainById(int32_t arg_1) __asm__("_Audio_KillEntryTimerChainById");
    static AM_FASTCALL uint32_t Audio_SetEntryVolumeById(int32_t arg_1, uint32_t arg_2, int32_t arg_3) __asm__("@Audio_SetEntryVolumeById@12");
    static AM_FASTCALL int32_t Audio_CreateBuffersFromIdListReversed(uint32_t arg_1, void *arg_2, uint32_t arg_3) __asm__("@Audio_CreateBuffersFromIdListReversed@12");
    static AM_FASTCALL uint32_t Audio_SetCategoryVolume(uint32_t arg_1, uint32_t arg_2) __asm__("@Audio_SetCategoryVolume@8");
    static AM_THISCALL uint32_t Audio_GetCategoryVolume(uint32_t kind) __asm__("_Audio_GetCategoryVolume");
    static uint32_t Audio_ReapplyVolumeToFlaggedEntries(void) __asm__("_Audio_ReapplyVolumeToFlaggedEntries");
    static AM_THISCALL uint32_t Audio_RegisterHandleInFreeSlot(int32_t arg_1) __asm__("_Audio_RegisterHandleInFreeSlot");
    static AM_FASTCALL uint32_t Audio_OffsetVolumeById(int32_t arg_1, uint32_t arg_2) __asm__("@Audio_OffsetVolumeById@8");
    static AM_FASTCALL uint32_t Audio_SetVolumeByDistance(int32_t arg_1, uint32_t arg_2) __asm__("@Audio_SetVolumeByDistance@8");
    static AM_FASTCALL uint32_t Audio_SetVolumeScaledByObjDistance(int32_t id, uint32_t object) __asm__("@Audio_SetVolumeScaledByObjDistance@8");
    static AM_FASTCALL int32_t Audio_PlayBufferScaledByCategory1(int32_t id, int32_t b) __asm__("@Audio_PlayBufferScaledByCategory1@8");
    static AM_FASTCALL int32_t Audio_StartSoundScaledByDistance(uint32_t arg_1, uint32_t arg_2) __asm__("@Audio_StartSoundScaledByDistance@8");
    static AM_FASTCALL uint32_t Audio_SetVolumeFromPercent(int32_t id, int32_t level, int32_t arg) __asm__("@Audio_SetVolumeFromPercent@12");
    static AM_THISCALL uint32_t Audio_SetVolumeFromPercentIfValid(int32_t arg_1, uint32_t arg_2) __asm__("_Audio_SetVolumeFromPercentIfValid");
    static AM_FASTCALL uint32_t Audio_SetVolumeFromPercentPassArg(int32_t arg_1, int32_t arg_2, uint32_t arg_3) __asm__("@Audio_SetVolumeFromPercentPassArg@12");
    static AM_FASTCALL uint32_t Audio_AdjustVolumeByPercentStep(int32_t arg_1, uint32_t arg_2) __asm__("@Audio_AdjustVolumeByPercentStep@8");
    static AM_FASTCALL int32_t Audio_StartSoundByIdAndFlags(int32_t id, uint32_t dx, int32_t loop) __asm__("@Audio_StartSoundByIdAndFlags@12");
    static AM_THISCALL uint32_t Audio_StopEntryAndKillLinkedById_403440(int32_t arg_1) __asm__("_Audio_StopEntryAndKillLinkedById_403440");
    static void Audio_ReleaseAllEntries(void) __asm__("_Audio_ReleaseAllEntries");
    static void Audio_ReleaseGlobalIdEntries(void) __asm__("_Audio_ReleaseGlobalIdEntries");
    static void Audio_ReleaseFlaggedEntryTargets(void) __asm__("_Audio_ReleaseFlaggedEntryTargets");
    static void Audio_ServiceEntriesAndTimerEvents(void) __asm__("_Audio_ServiceEntriesAndTimerEvents");
    static AM_THISCALL uint32_t Audio_CompactEntryTable(uint32_t arg_1) __asm__("_Audio_CompactEntryTable");
    static uint32_t Audio_ServiceReleaseCompact_4037c0(void) __asm__("_Audio_ServiceReleaseCompact_4037c0");
};
#endif
