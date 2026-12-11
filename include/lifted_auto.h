#ifndef AM_LIFTED_AUTO_H
#define AM_LIFTED_AUTO_H
#include "am.h"
#undef App_Initialize_401000
uint32_t App_Initialize_401000(void);
#undef App_CallConstructor_401010
uint32_t App_CallConstructor_401010(void);
#undef RegisterAtExit_401020
uint32_t RegisterAtExit_401020(void);
#undef App_DestructorCall_401030
uint32_t App_DestructorCall_401030(void);
#undef App_GetMessageMap_401040
uint32_t App_GetMessageMap_401040(void);
#undef App_ScalarDeletingDestructor
AM_THISCALL uint32_t App_ScalarDeletingDestructor(uint32_t self_, uint8_t a2);
#undef App_Destructor
AM_THISCALL uint32_t App_Destructor(struct App *app);
#undef Dlg450640_RunModal
uint32_t Dlg450640_RunModal(void);
#undef Vtable4a1698_Destructor_4016f0
AM_THISCALL uint32_t Vtable4a1698_Destructor_4016f0(void * arg_1);
#undef CMainFrame_401700
AM_STDCALL uint32_t CMainFrame_401700(uint32_t arg_1);
#undef Mem_OperatorDeleteStdcall
AM_STDCALL uint32_t Mem_OperatorDeleteStdcall(uint32_t arg_1);
#undef CMainFrame_401720
void __thiscall CMainFrame_401720(struct CMainFrame *self_);
#undef CMainFrame_401730
AM_STDCALL uint32_t CMainFrame_401730(uint32_t arg_1);
#undef Audio_SaveSettings
uint32_t Audio_SaveSettings(void);
#undef Audio_CloseOrFreeTables
uint32_t Audio_CloseOrFreeTables(void);
#undef Audio_Close
uint32_t Audio_Close(void);
#undef Audio_LoadByKindAndRegister
AM_FASTCALL int32_t Audio_LoadByKindAndRegister(uint32_t arg_1, uint32_t arg_2);
#undef Table4e21c8_ReleaseAllEntriesMatchingId
AM_THISCALL uint32_t Table4e21c8_ReleaseAllEntriesMatchingId(int32_t arg_1);
#undef Audio_FillBufferById_401d60
AM_THISCALL int32_t Audio_FillBufferById_401d60(int32_t arg_1);
#undef Audio_StartOrCreateEntryById
AM_FASTCALL uint32_t Audio_StartOrCreateEntryById(int32_t arg_1, uint32_t arg_2);
#undef Audio_StartEntryById
AM_THISCALL uint32_t Audio_StartEntryById(int32_t arg_1);
#undef Audio_KillEntryTimerChainById
AM_THISCALL uint32_t Audio_KillEntryTimerChainById(int32_t arg_1);
#undef fn_4022e0
uint32_t fn_4022e0(void);
#undef fn_4022f0
AM_THISCALL uint32_t fn_4022f0(uint32_t arg_1);
#undef Table4d8108_FindEntryByIdThenCallByTypeBit_402300
AM_THISCALL uint32_t Table4d8108_FindEntryByIdThenCallByTypeBit_402300(int32_t arg_1);
#undef Audio_SetEntryVolumeById
AM_FASTCALL uint32_t Audio_SetEntryVolumeById(int32_t arg_1, uint32_t arg_2, int32_t arg_3);
#undef Get_g_4e2120_4023f0
uint32_t Get_g_4e2120_4023f0(void);
#undef Set_g_4e2120_AndReturn0_402400
AM_THISCALL uint32_t Set_g_4e2120_AndReturn0_402400(uint32_t arg_1);
#undef Audio_CreateBuffersFromIdListReversed
AM_FASTCALL int32_t Audio_CreateBuffersFromIdListReversed(uint32_t arg_1, void *arg_2, uint32_t arg_3);
#undef SetEntryField44Or48ByFlag4_4024a0
AM_FASTCALL uint32_t SetEntryField44Or48ByFlag4_4024a0(uint32_t arg_1, uint32_t arg_2, uint8_t arg_3);
#undef Audio_SetCategoryVolume
AM_FASTCALL uint32_t Audio_SetCategoryVolume(uint32_t arg_1, uint32_t arg_2);
#undef CallIfTableOrTimerHasEntry_402550
AM_FASTCALL uint32_t CallIfTableOrTimerHasEntry_402550(uint32_t arg_1, uint32_t arg_2);
#undef Audio_ReapplyVolumeToFlaggedEntries
uint32_t Audio_ReapplyVolumeToFlaggedEntries(void);
#undef g_4ab258_Get_4026e0
uint32_t g_4ab258_Get_4026e0(void);
#undef Table4d8108_RestoreFlag8EntriesVolume
uint32_t Table4d8108_RestoreFlag8EntriesVolume(void);
#undef Global4e3b10_Get_4027b0
uint32_t Global4e3b10_Get_4027b0(void);
#undef Table4d8108_RestoreFlag1EntriesVolume
uint32_t Table4d8108_RestoreFlag1EntriesVolume(void);
#undef g_4b280c_Get_402890
uint32_t g_4b280c_Get_402890(void);
#undef Audio_RegisterHandleInFreeSlot
AM_THISCALL uint32_t Audio_RegisterHandleInFreeSlot(int32_t arg_1);
#undef Table4d8108_FindEntryById
AM_THISCALL uint32_t Table4d8108_FindEntryById(int32_t arg_1);
#undef Audio_FindEntryById
AM_THISCALL uint32_t Audio_FindEntryById(uint32_t arg_1);
#undef Table4d8108_ClearEntryById
AM_THISCALL uint32_t Table4d8108_ClearEntryById(int32_t arg_1);
#undef Table4d8108_ReleaseEntryByKey
AM_FASTCALL uint32_t Table4d8108_ReleaseEntryByKey(int32_t arg_1, uint32_t arg_2);
#undef Audio_OffsetVolumeById
AM_FASTCALL uint32_t Audio_OffsetVolumeById(int32_t arg_1, uint32_t arg_2);
#undef NameTables_FindNameById
AM_THISCALL void * NameTables_FindNameById(int32_t arg_1);
#undef fn_402f80
uint32_t fn_402f80(void);
#undef Audio_SetVolumeByDistance
AM_FASTCALL uint32_t Audio_SetVolumeByDistance(int32_t arg_1, uint32_t arg_2);
#undef Audio_StartSoundScaledByDistance
AM_FASTCALL int32_t Audio_StartSoundScaledByDistance(uint32_t arg_1, uint32_t arg_2);
#undef Obj_DistancePercentOf1500_403190
AM_THISCALL int32_t Obj_DistancePercentOf1500_403190(uint32_t arg_1);
#undef Obj_DistancePercentOf1500OrDefault100
AM_THISCALL uint32_t Obj_DistancePercentOf1500OrDefault100(int32_t arg_1);
#undef Audio_SetVolumeFromPercentIfValid
AM_THISCALL uint32_t Audio_SetVolumeFromPercentIfValid(int32_t arg_1, uint32_t arg_2);
#undef Audio_SetVolumeFromPercentPassArg
AM_FASTCALL uint32_t Audio_SetVolumeFromPercentPassArg(int32_t arg_1, int32_t arg_2, uint32_t arg_3);
#undef Event_PlaySoundId_4032b0
AM_THISCALL uint32_t Event_PlaySoundId_4032b0(int32_t arg_1, uint32_t arg_2);
#undef Rec4d8108_ReleaseByIdIfValid
AM_THISCALL uint32_t Rec4d8108_ReleaseByIdIfValid(int32_t arg_1);
#undef Audio_ReleaseAllEntries
void Audio_ReleaseAllEntries(void);
#undef Table4d8108_SetCount
AM_THISCALL uint32_t Table4d8108_SetCount(uint32_t arg_1);
#undef SetG4e2118FromEcx_4036f0
AM_THISCALL uint32_t SetG4e2118FromEcx_4036f0(uint32_t arg_1);
#undef Global4e2118_Get_403700
uint32_t Global4e2118_Get_403700(void);
#undef Audio_CompactEntryTable
AM_THISCALL uint32_t Audio_CompactEntryTable(uint32_t arg_1);
#undef SetAlignedPtr_4037d0
uint32_t SetAlignedPtr_4037d0(void);
#undef g_4e221c_SetAlignedPtr_4037e0
uint32_t g_4e221c_SetAlignedPtr_4037e0(void);
#undef SetAlignedPtr_4037f0
uint32_t SetAlignedPtr_4037f0(void);
#undef g_4e2da8_SetAlignedPtr_403800
uint32_t g_4e2da8_SetAlignedPtr_403800(void);
#undef Set_g_4e2218_403810
uint32_t Set_g_4e2218_403810(void);
#undef g_4e2218_SetAlignedPtr_403820
uint32_t g_4e2218_SetAlignedPtr_403820(void);
#undef SetFromG4e221c_403830
uint32_t SetFromG4e221c_403830(void);
#undef g_4e2440_SetFromG4e221c_403840
uint32_t g_4e2440_SetFromG4e221c_403840(void);
#undef Pal_ResetSystemPaletteUse
uint32_t Pal_ResetSystemPaletteUse(void);
#undef Palette_LoadFinalUnlessMainFrameFlagSet
uint32_t Palette_LoadFinalUnlessMainFrameFlagSet(void);
#undef Table696f00_ScatterReadFile256
AM_FASTCALL uint32_t Table696f00_ScatterReadFile256(uint32_t arg_1, int32_t arg_2);
#undef PointHitTest_403fd0
AM_FASTCALL uint32_t PointHitTest_403fd0(uint32_t arg_1, uint32_t arg_2, void * arg_3);
#undef Rle_HitTestPoint
AM_FASTCALL uint32_t Rle_HitTestPoint(uint32_t arg_1, uint32_t arg_2, void * arg_3);
#undef fn_404380
AM_STDCALL uint32_t fn_404380(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
#undef Rle_FillShapeRunsUnclipped
AM_FASTCALL uint32_t Rle_FillShapeRunsUnclipped(int32_t arg_1, int32_t arg_2, int32_t arg_3, uint8_t arg_4);
#undef RunRows_Copy
AM_FASTCALL int32_t RunRows_Copy(char * arg_1, char * arg_2, int32_t arg_3, uint32_t arg_4, uint32_t arg_5);
#undef Point_SubtractGlobalOrigin4e2de8
AM_THISCALL uint32_t Point_SubtractGlobalOrigin4e2de8(void * arg_1);
#undef Pts_SubtractGlobalOffset4e2de8_FromTwo
AM_FASTCALL void Pts_SubtractGlobalOffset4e2de8_FromTwo(void * arg_1, void * arg_2);
#undef Point16_ClampOffsetFromPointToSize4e2dec
AM_FASTCALL uint32_t Point16_ClampOffsetFromPointToSize4e2dec(void *arg_1, void *arg_2);
#undef Rect_ContainsPoint16
AM_FASTCALL uint8_t Rect_ContainsPoint16(void * arg_1, void * arg_2);
#undef Rect16_ContainsPoint16
AM_FASTCALL uint32_t Rect16_ContainsPoint16(void * arg_1, void * arg_2);
#undef Int32_ClampToRange
AM_FASTCALL int32_t Int32_ClampToRange(int32_t arg_1, int32_t arg_2, int32_t arg_3);
#undef Point16_SetXToMinus1IfOutsideRect
AM_FASTCALL uint32_t Point16_SetXToMinus1IfOutsideRect(void * arg_1, void * arg_2);
#undef Rect_IntersectInPlace
AM_FASTCALL uint32_t Rect_IntersectInPlace(void * arg_1, void * arg_2);
#undef Rect16_IntersectToOutput
AM_FASTCALL uint32_t Rect16_IntersectToOutput(void * arg_1, void * arg_2, void * arg_3);
#undef Palette_GetNearestIndexOrCornerPixel
struct PixelSurface;
AM_FASTCALL uint32_t Palette_GetNearestIndexOrCornerPixel(const struct PixelSurface *image, uint32_t color);
#undef DDraw_UnlockBackSurfaceIfLocked
uint32_t DDraw_UnlockBackSurfaceIfLocked(void);
#undef Gfx_FillBackSurfaceVSpanCurrentColor
AM_FASTCALL uint32_t Gfx_FillBackSurfaceVSpanCurrentColor(int32_t arg_1, int32_t arg_2, int32_t arg_3);
#undef Gfx_FillBackSurfaceHSpanCurrentColor
AM_FASTCALL uint32_t Gfx_FillBackSurfaceHSpanCurrentColor(int32_t arg_1, int32_t arg_2, int32_t arg_3);
#undef fn_406110
uint32_t fn_406110(void);
#undef fn_406120
uint32_t fn_406120(void);
#undef DDraw_BltBackToPrimary
uint8_t DDraw_BltBackToPrimary(void);
#undef DDraw_FillBackSurfaceRect
AM_FASTCALL uint32_t DDraw_FillBackSurfaceRect(uint32_t arg_1, uint32_t arg_2);
#undef DDraw_CreateColorKeyedSurface
AM_FASTCALL int32_t DDraw_CreateColorKeyedSurface(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef DDraw_RemapBackBufferRect_4066c0
AM_FASTCALL uint32_t DDraw_RemapBackBufferRect_4066c0(uint32_t x, uint32_t y, const uint8_t *shape, struct ObjE4 *obj, uint32_t param5);
#undef Image_BlitTransparentRunRowsClipped_406cb0
AM_FASTCALL uint32_t Image_BlitTransparentRunRowsClipped_406cb0(char * arg_1, int32_t arg_2, char * arg_3, void * arg_4);
#undef Pixels_CopyRectThroughLookup
AM_FASTCALL uint32_t Pixels_CopyRectThroughLookup(void * arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4, void * arg_5, int32_t arg_6, int32_t arg_7);
#undef Bitmap_WriteFileAndDelete
AM_FASTCALL uint32_t Bitmap_WriteFileAndDelete(uint32_t arg_1, void * arg_2, void * arg_3);
#undef MainWnd_PostClose_407710
uint32_t MainWnd_PostClose_407710(void);
#undef ToggleGameField2c_MuteOrRestoreFlag1Entries_407750
uint32_t ToggleGameField2c_MuteOrRestoreFlag1Entries_407750(void);
#undef WM_COMMAND_32774_Set_g_60c2e0_1_407760
uint32_t WM_COMMAND_32774_Set_g_60c2e0_1_407760(void);
#undef OnCommand40012_407770
uint32_t OnCommand40012_407770(void);
#undef fn_407780
uint32_t fn_407780(void);
#undef fn_407790
uint32_t fn_407790(void);
#undef CMainFrame_CreateObject
AM_THISCALL uint32_t CMainFrame_CreateObject(uint32_t arg_1);
#undef CMainFrame_GetRuntimeClass
uint32_t CMainFrame_GetRuntimeClass(void);
#undef CMainFrame_407810
uint32_t CMainFrame_407810(void);
#undef CMainFrame_407920
AM_THISCALL uint32_t CMainFrame_407920(uint32_t arg_1, uint8_t arg_2);
#undef CMainFrame_407940
AM_THISCALL uint32_t CMainFrame_407940(void * arg_1);
#undef CMainFrame_GetWindowHandle
AM_THISCALL uint32_t CMainFrame_GetWindowHandle(int32_t arg_1);
#undef CMainFrame_407cb0
AM_THISCALL uint32_t CMainFrame_407cb0(int32_t arg_1);
#undef Display_UpdateMenuAndRects
AM_THISCALL uint32_t Display_UpdateMenuAndRects(int32_t arg_1);
#undef CMainFrame_407eb0
AM_THISCALL uint32_t CMainFrame_407eb0(int32_t arg_1);
#undef CMainFrame_407ec0
AM_THISCALL uint32_t CMainFrame_407ec0(struct GameWnd * arg_1, uint32_t arg_2);
#undef Game_Shutdown
AM_THISCALL uint32_t Game_Shutdown(uint32_t arg_1);
#undef Key_MapNavVkToNumpadVk
AM_STDCALL uint32_t Key_MapNavVkToNumpadVk(uint32_t arg_1, uint32_t arg_2);
#undef CMainFrame_EnterFullScreen
AM_THISCALL uint32_t CMainFrame_EnterFullScreen(struct CMainFrame *self_);
#undef CMainFrame_4088c0
AM_THISCALL uint32_t CMainFrame_4088c0(struct GameWnd * arg_1);
#undef GameWnd_fn_4088e0
AM_THISCALL uint32_t GameWnd_fn_4088e0(int32_t arg_1, void * arg_2);
#undef fn_4089a0
AM_THISCALL uint32_t fn_4089a0(void *self_, uint32_t a2);
#undef CMainFrame_4089c0
AM_THISCALL uint32_t CMainFrame_4089c0(struct CMainFrame * arg_1, uint32_t arg_2);
#undef CMainFrame_4089d0
AM_THISCALL uint32_t CMainFrame_4089d0(struct GameWnd * arg_1, uint32_t arg_2);
#undef CMainFrame_OnLButtonUp
AM_THISCALL uint32_t CMainFrame_OnLButtonUp(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef CMainFrame_OnRButtonDown
AM_THISCALL uint32_t CMainFrame_OnRButtonDown(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef CMainFrame_OnRButtonUp
AM_THISCALL uint32_t CMainFrame_OnRButtonUp(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef GameWnd_OnMouseMove
AM_THISCALL uint32_t GameWnd_OnMouseMove(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef CObject_ScalarDeletingDestructor_409390
AM_THISCALL void * CObject_ScalarDeletingDestructor_409390(void * arg_1, uint8_t arg_2);
#undef CObject_SetVtable_4093b0
void __fastcall CObject_SetVtable_4093b0(void *self_);
#undef CMainFrame_OnPaletteChanged
AM_STDCALL uint32_t CMainFrame_OnPaletteChanged(uint32_t arg_1);
#undef CMainFrame_OnClose
AM_THISCALL uint32_t CMainFrame_OnClose(uint32_t arg_1);
#undef WM_COMMAND_32771_Toggle_g_4e2e70_409430
uint32_t WM_COMMAND_32771_Toggle_g_4e2e70_409430(void);
#undef CMainFrame_Command_32795_409460
uint32_t CMainFrame_Command_32795_409460(void);
#undef CMainFrame_OnUpdateCommand32795_SetCheckFromDword4d8100
AM_STDCALL uint32_t CMainFrame_OnUpdateCommand32795_SetCheckFromDword4d8100(void * arg_1);
#undef CMainFrame_OnUpdateUntrafficable_4094a0
AM_STDCALL uint32_t CMainFrame_OnUpdateUntrafficable_4094a0(void * arg_1);
#undef Dlg108_Destructor_4095c0
AM_THISCALL uint32_t Dlg108_Destructor_4095c0(void * arg_1);
#undef CMainFrame_4095d0
AM_THISCALL int32_t CMainFrame_4095d0(uint32_t arg_1);
#undef Dlg129_Destructor_409660
AM_THISCALL uint32_t Dlg129_Destructor_409660(void * arg_1);
#undef UI_RunModalDialogRes205WithText
AM_STDCALL uint32_t UI_RunModalDialogRes205WithText(uint32_t arg_1, int32_t arg_2);
#undef DialogDerived_409730_Destructor
AM_THISCALL uint32_t DialogDerived_409730_Destructor(void * arg_1);
#undef UI_RunModalDialog_409780
AM_STDCALL uint32_t UI_RunModalDialog_409780(uint32_t arg_1, int32_t arg_2);
#undef DialogDerived_409840_Destructor
AM_THISCALL uint32_t DialogDerived_409840_Destructor(void * arg_1);
#undef GameWnd_OnTimer
AM_THISCALL uint32_t GameWnd_OnTimer(int32_t arg_1, int32_t arg_2);
#undef CMainFrame_OnUpdateCommand32778_CallVtableSlot0With1_4098c0
AM_STDCALL uint32_t CMainFrame_OnUpdateCommand32778_CallVtableSlot0With1_4098c0(void *arg_1);
#undef CMainFrame_OnCommand32779_Set60c2e0To2_4098d0
uint32_t CMainFrame_OnCommand32779_Set60c2e0To2_4098d0(void);
#undef CMainFrame_OnUpdateCommand32779_CallVtableSlot0With1_4098e0
AM_STDCALL uint32_t CMainFrame_OnUpdateCommand32779_CallVtableSlot0With1_4098e0(void * arg_1);
#undef CMainFrame_OnCommand32782_Empty_4098f0
uint32_t CMainFrame_OnCommand32782_Empty_4098f0(void);
#undef CMainFrame_OnUpdateCommand32782_Empty_409900
AM_STDCALL uint32_t CMainFrame_OnUpdateCommand32782_Empty_409900(uint32_t arg_1);
#undef CMainFrame_Command_32784_409910
uint32_t CMainFrame_Command_32784_409910(void);
#undef CMainFrame_EmptyCommand_409960
uint32_t CMainFrame_EmptyCommand_409960(void);
#undef CMainFrame_OnUpdateCommand32797_Empty_409970
AM_STDCALL uint32_t CMainFrame_OnUpdateCommand32797_Empty_409970(uint32_t arg_1);
#undef Counter4e2e74_IncrementMod3
uint32_t Counter4e2e74_IncrementMod3(void);
#undef CMainFrame_OnUpdateCommand32798_SetCheckFrom4e2e74
AM_STDCALL uint32_t CMainFrame_OnUpdateCommand32798_SetCheckFrom4e2e74(void * arg_1);
#undef CMainFrame_OnCommand32799_Set4fe150To1_4099c0
uint32_t CMainFrame_OnCommand32799_Set4fe150To1_4099c0(void);
#undef CMainFrame_OnUpdateCommand32799_Enable_4099d0
AM_STDCALL uint32_t CMainFrame_OnUpdateCommand32799_Enable_4099d0(void * arg_1);
#undef Flag4abb38_ToggleAndSetFlag4e2e70
uint32_t Flag4abb38_ToggleAndSetFlag4e2e70(void);
#undef Game_IsField68NonZero
uint32_t Game_IsField68NonZero(void);
#undef ShowPads_UpdateUI_409a60
AM_STDCALL uint32_t ShowPads_UpdateUI_409a60(void * arg_1);
#undef CMainFrame_OnUpdateCommand40017_409a80
AM_STDCALL uint32_t CMainFrame_OnUpdateCommand40017_409a80(void * arg_1);
#undef CMainFrame_Command_40014_409a90
uint32_t CMainFrame_Command_40014_409a90(void);
#undef CMainFrame_OnUpdateCommand40014_Empty_409aa0
AM_STDCALL uint32_t CMainFrame_OnUpdateCommand40014_Empty_409aa0(uint32_t arg_1);
#undef CMainFrame_OnCommand40030_Set60c2e0To6_409ac0
uint32_t CMainFrame_OnCommand40030_Set60c2e0To6_409ac0(void);
#undef Flag4fe148_Toggle
uint32_t Flag4fe148_Toggle(void);
#undef CMainFrame_OnUpdateCmd0x9c5f_Flag4fe148
AM_STDCALL uint32_t CMainFrame_OnUpdateCmd0x9c5f_Flag4fe148(void *arg_1);
#undef CMainFrame_409b10
AM_THISCALL uint32_t CMainFrame_409b10(struct CMainFrame * arg_1);
#undef CMainFrame_OnCmd0x9c60_CycleByte4e2e80
uint32_t CMainFrame_OnCmd0x9c60_CycleByte4e2e80(void);
#undef CMainFrame_OnUpdateCmd0x9c60_Mode4e2e80
AM_STDCALL uint32_t CMainFrame_OnUpdateCmd0x9c60_Mode4e2e80(void *arg_1);
#undef CMainFrame_OnUpdateCmd0x9c61_Flag4e2e30
AM_STDCALL uint32_t CMainFrame_OnUpdateCmd0x9c61_Flag4e2e30(void * arg_1);
#undef Flag4e2e3c_Toggle
uint32_t Flag4e2e3c_Toggle(void);
#undef Flag4e2e34_Toggle
uint32_t Flag4e2e34_Toggle(void);
#undef Flag4e2e38_Toggle
uint32_t Flag4e2e38_Toggle(void);
#undef CMainFrame_OnUpdateCmd0x9c64_Flag4e2e38
AM_STDCALL uint32_t CMainFrame_OnUpdateCmd0x9c64_Flag4e2e38(void *arg_1);
#undef CMainFrame_OnCommand40037_Empty_409cc0
uint32_t CMainFrame_OnCommand40037_Empty_409cc0(void);
#undef CMainFrame_OnUpdateCommand40037_Empty_409cd0
AM_STDCALL uint32_t CMainFrame_OnUpdateCommand40037_Empty_409cd0(uint32_t arg_1);
#undef Obj6a5944_SetFlagsOnAllGroupsAndItems_Then_CallCallbackThenFn4206a0_409ce0
uint32_t Obj6a5944_SetFlagsOnAllGroupsAndItems_Then_CallCallbackThenFn4206a0_409ce0(void);
#undef Obj4a2ba4_ScalarDeletingDestructor
AM_THISCALL uint32_t Obj4a2ba4_ScalarDeletingDestructor(uint32_t arg_1, uint8_t arg_2);
#undef Obj4a2ba4_DestructAndDestroyMenu
AM_THISCALL uint32_t Obj4a2ba4_DestructAndDestroyMenu(void * arg_1);
#undef CMainFrame_409d60
AM_STDCALL uint32_t CMainFrame_409d60(uint32_t arg_1);
#undef Time_StoreCurrentTime_409d70
uint32_t Time_StoreCurrentTime_409d70(void);
#undef Time_StoreCurrentTime
uint32_t Time_StoreCurrentTime(void);
#undef Map_LoadTileFileAndInitOnce
uint32_t Map_LoadTileFileAndInitOnce(void);
#undef Map_MarkBorderAndValueFCells
uint32_t Map_MarkBorderAndValueFCells(void);
#undef Army_FreePtrList120AndClear
AM_THISCALL uint32_t Army_FreePtrList120AndClear(uint32_t arg_1);
#undef Table4e3564_IsByteLessThan
AM_THISCALL uint32_t Table4e3564_IsByteLessThan(int32_t arg_1, int32_t arg_2);
#undef Table4af4c0_WalkWithinRange_40be20
AM_FASTCALL uint32_t Table4af4c0_WalkWithinRange_40be20(void * arg_1, void * arg_2, void * arg_3);
#undef fn_40c090
AM_FASTCALL uint32_t fn_40c090(uint32_t arg_1, uint32_t arg_2, int32_t arg_3);
#undef Set_g_4e30e4_40c5c0
uint32_t Set_g_4e30e4_40c5c0(void);
#undef Copy_40c5d0
uint32_t Copy_40c5d0(void);
#undef Globals4e2e18_CopyTo4e2e00_40c600
uint32_t Globals4e2e18_CopyTo4e2e00_40c600(void);
#undef ObjE4_BuildCellMaskAndApplyToGrids_40d3a0
AM_FASTCALL uint32_t ObjE4_BuildCellMaskAndApplyToGrids_40d3a0(int32_t arg_1, void *arg_2);
#undef Counter4e3ab8_IncrementMod29
uint32_t Counter4e3ab8_IncrementMod29(void);
#undef IntArray_ContainsValue
AM_FASTCALL uint32_t IntArray_ContainsValue(int32_t arg_1, void * arg_2, int32_t arg_3);
#undef fn_40d600
AM_FASTCALL uint32_t fn_40d600(struct ObjE4 *obj, uint32_t arg_2);
#undef fn_40d9d0
AM_FASTCALL uint32_t fn_40d9d0(uint32_t arg_1, void * arg_2);
#undef JoinTextFiles_FreePrevious_40dab0
AM_THISCALL int32_t JoinTextFiles_FreePrevious_40dab0(uint32_t arg_1);
#undef ObjHeader_LoadAndFreeReplaced
AM_THISCALL int32_t ObjHeader_LoadAndFreeReplaced(uint32_t arg_1);
#undef MapPadPosition_Read_40dc90
AM_FASTCALL int32_t MapPadPosition_Read_40dc90(int32_t arg_1, void * arg_2);
#undef Short_ClampInPlace
AM_FASTCALL uint32_t Short_ClampInPlace(void * arg_1, int32_t arg_2, int32_t arg_3);
#undef MousePoint_CopyTo_g_4e3050_40e090
uint32_t MousePoint_CopyTo_g_4e3050_40e090(void);
#undef MousePoint_Delta_40e1e0
AM_FASTCALL uint32_t MousePoint_Delta_40e1e0(uint32_t arg_1, uint32_t arg_2, void * arg_3, void * arg_4);
#undef MousePoint_AddDeltaClamped_40e2b0
AM_FASTCALL uint32_t MousePoint_AddDeltaClamped_40e2b0(int16_t arg_1, int16_t arg_2);
#undef Nop_40e680
uint32_t Nop_40e680(void);
#undef Forward_Rect_ContainsPoint16_WithG_4e2ff4_40e690
AM_THISCALL uint32_t Forward_Rect_ContainsPoint16_WithG_4e2ff4_40e690(uint32_t arg_1);
#undef ClearForKeyWhereArmyFieldZero_40e700
uint32_t ClearForKeyWhereArmyFieldZero_40e700(void);
#undef CopyToNames_40e790
uint32_t CopyToNames_40e790(void);
#undef File_ComputeDwordXorChecksum
AM_THISCALL uint32_t File_ComputeDwordXorChecksum(uint32_t arg_1);
#undef File_ChecksumOfNamePlus_1txt
AM_THISCALL uint32_t File_ChecksumOfNamePlus_1txt(char * arg_1);
#undef DirectDraw_ErrorString
AM_THISCALL uint32_t DirectDraw_ErrorString(int32_t arg_1);
#undef DirectSound_ErrorString
AM_THISCALL char * DirectSound_ErrorString(int32_t arg_1);
#undef DirectSound_ErrorString_ControlNotAvailableCase_40eec0
uint32_t DirectSound_ErrorString_ControlNotAvailableCase_40eec0(void);
#undef DirectInput_ErrorString
AM_THISCALL char * DirectInput_ErrorString(int32_t arg_1);
#undef Table4e3ad0_AllocAndInitEntries
AM_THISCALL uint32_t Table4e3ad0_AllocAndInitEntries(uint32_t arg_1);
#undef File_OpenAndReadBlock810
AM_THISCALL uint32_t File_OpenAndReadBlock810(uint32_t arg_1);
#undef fn_40f5b0
uint32_t fn_40f5b0(void);
#undef fn_40f5c0
uint32_t fn_40f5c0(void);
#undef Table4e3ad0_SetEntryFlag200Or400_40f750
AM_FASTCALL uint32_t Table4e3ad0_SetEntryFlag200Or400_40f750(int32_t arg_1, int32_t arg_2);
#undef Table4e3ad0_StopEntryBuffer
AM_THISCALL uint32_t Table4e3ad0_StopEntryBuffer(int32_t arg_1);
#undef Audio_StopEntryByKey_40f7f0
AM_THISCALL uint32_t Audio_StopEntryByKey_40f7f0(int32_t arg_1);
#undef Table4e3ac8_ReleaseFileTableAndBuffer
AM_THISCALL uint32_t Table4e3ac8_ReleaseFileTableAndBuffer(uint32_t arg_1);
#undef Table4e3ad0_GetEntryFrequency
AM_THISCALL int32_t Table4e3ad0_GetEntryFrequency(int32_t arg_1);
#undef Table4e3ad0_SetEntryFrequency
AM_FASTCALL uint32_t Table4e3ad0_SetEntryFrequency(int32_t arg_1, uint32_t arg_2);
#undef Table4e3ad0_IdIfFoundAndCall410500Zero_40fbf0
AM_THISCALL int32_t Table4e3ad0_IdIfFoundAndCall410500Zero_40fbf0(int32_t arg_1);
#undef SoundRec4e3ad0_SetVolumeById
AM_FASTCALL uint32_t SoundRec4e3ad0_SetVolumeById(int32_t arg_1, uint32_t arg_2);
#undef Table4e3ad0_GetEntryPan
AM_THISCALL int32_t Table4e3ad0_GetEntryPan(int32_t arg_1);
#undef Table4e3ad0_SetEntryPan
AM_FASTCALL uint32_t Table4e3ad0_SetEntryPan(int32_t arg_1, uint32_t arg_2);
#undef Table4e3ac8_EntrySoundIdIsRegistered
AM_THISCALL uint32_t Table4e3ac8_EntrySoundIdIsRegistered(uint32_t arg_1);
#undef Table4e3ac8_HasEntryFlag100_40fdd0
AM_THISCALL uint32_t Table4e3ac8_HasEntryFlag100_40fdd0(uint32_t self_);
#undef Buf4e3ad4_GetValueByKeyAndOffset
AM_FASTCALL uint32_t Buf4e3ad4_GetValueByKeyAndOffset(int32_t arg_1, int32_t arg_2);
#undef g_4b280c_Set_40fec0
AM_THISCALL uint32_t g_4b280c_Set_40fec0(uint32_t arg_1);
#undef Get_g_4b280c_40fed0
uint32_t Get_g_4b280c_40fed0(void);
#undef g_4b280c_Toggle_40fee0
uint32_t g_4b280c_Toggle_40fee0(void);
#undef g_4b2810_Get
uint32_t g_4b2810_Get(void);
#undef Table4e3ad0_SetVolumeOnAllEntries
AM_THISCALL uint32_t Table4e3ad0_SetVolumeOnAllEntries(uint32_t arg_1);
#undef Audio_GetEntryTable
uint32_t Audio_GetEntryTable(void);
#undef Audio_LoadWave
AM_FASTCALL uint32_t Audio_LoadWave(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, void * arg_4);
#undef Obj4e3af4_ReleaseAndClear
uint32_t Obj4e3af4_ReleaseAndClear(void);
#undef Audio_GetGlobalPtr4e3af4_4104d0
uint32_t Audio_GetGlobalPtr4e3af4_4104d0(void);
#undef Table4e3ae4_FindEntryById
AM_FASTCALL uint32_t Table4e3ae4_FindEntryById(int32_t arg_1, struct SoundRecord **arg_2, uint32_t *arg_3);
#undef Table4e3ae4_HasEntryById
AM_THISCALL uint32_t Table4e3ae4_HasEntryById(uint32_t self_);
#undef Table4e3ae4_FindEntryByKey0_Status
AM_FASTCALL uint32_t Table4e3ae4_FindEntryByKey0_Status(int32_t arg_1, void * arg_2);
#undef StringTable4e3afc_FindOrAddByTagAndText
AM_FASTCALL uint32_t StringTable4e3afc_FindOrAddByTagAndText(uint32_t arg_1, void * arg_2);
#undef StringTable4e3afc_GetStringById
AM_THISCALL int32_t StringTable4e3afc_GetStringById(int32_t arg_1);
#undef Table4e3afc_ReleaseEntryFileAndBuffer
AM_THISCALL uint32_t Table4e3afc_ReleaseEntryFileAndBuffer(int32_t arg_1);
#undef Table4e3b0c_AllocAndInitEntries
AM_THISCALL uint32_t Table4e3b0c_AllocAndInitEntries(uint32_t arg_1);
#undef Buf4e3b04_GetDword4
uint32_t Buf4e3b04_GetDword4(void);
#undef fn_410fd0
uint32_t fn_410fd0(void);
#undef fn_410fe0
uint32_t fn_410fe0(void);
#undef Table4e3b0c_SetFlag200Or400Key4_4113c0
AM_FASTCALL uint32_t Table4e3b0c_SetFlag200Or400Key4_4113c0(int32_t arg_1, int32_t arg_2);
#undef Table4e3b0c_SetFlag200Or400Key0xc_411430
AM_FASTCALL uint32_t Table4e3b0c_SetFlag200Or400Key0xc_411430(int32_t arg_1, int32_t arg_2);
#undef Timer_KillEntryTimerById_411530
AM_THISCALL uint32_t Timer_KillEntryTimerById_411530(int32_t arg_1);
#undef Timer_KillEvent_4115c0
AM_THISCALL uint32_t Timer_KillEvent_4115c0(int32_t arg_1);
#undef Timer_FreeEntryById
AM_THISCALL int32_t Timer_FreeEntryById(int32_t arg_1);
#undef Table4e3afc_ReleaseEntryAndClear4e3b28_411820
AM_THISCALL uint32_t Table4e3afc_ReleaseEntryAndClear4e3b28_411820(uint32_t arg_1);
#undef Table4e3b0c_GetEntryFrequencyByKey4
AM_THISCALL int32_t Table4e3b0c_GetEntryFrequencyByKey4(int32_t self_);
#undef Table4e3b0c_SetEntryFrequencyByKey4
AM_FASTCALL uint32_t Table4e3b0c_SetEntryFrequencyByKey4(int32_t arg_1, uint32_t arg_2);
#undef Table4e3b0c_IdIfFoundAndCall410500Zero_4118c0
AM_THISCALL int32_t Table4e3b0c_IdIfFoundAndCall410500Zero_4118c0(int32_t arg_1);
#undef Table4e3b0c_GetEntryPanByKey4
AM_THISCALL int32_t Table4e3b0c_GetEntryPanByKey4(int32_t arg_1);
#undef Table4e3b0c_SetEntryPanByKey4
AM_FASTCALL uint32_t Table4e3b0c_SetEntryPanByKey4(int32_t arg_1, uint32_t arg_2);
#undef Table4e3b0c_FindEntryByKey0xc
AM_THISCALL int32_t Table4e3b0c_FindEntryByKey0xc(int32_t arg_1);
#undef Table4e3b0c_HasEntryWithField28
AM_THISCALL uint32_t Table4e3b0c_HasEntryWithField28(int32_t arg_1);
#undef Table4e3b0c_SetEntryField44ByKey4
AM_FASTCALL uint32_t Table4e3b0c_SetEntryField44ByKey4(int32_t arg_1, uint32_t arg_2);
#undef Table4e3b08_GetEntryField44ById
AM_THISCALL int32_t Table4e3b08_GetEntryField44ById(int32_t arg_1);
#undef fn_4123a0
uint32_t fn_4123a0(void);
#undef g_4b2834_Set_4123b0
AM_THISCALL uint32_t g_4b2834_Set_4123b0(uint32_t arg_1);
#undef Audio_ReturnVolume_4123c0
uint32_t Audio_ReturnVolume_4123c0(void);
#undef Audio_CreateStreamingBufferFromWave_Forward_412420
AM_FASTCALL uint32_t Audio_CreateStreamingBufferFromWave_Forward_412420(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef Audio_FreeTimerAndClearEntryById
AM_THISCALL uint32_t Audio_FreeTimerAndClearEntryById(uint32_t arg_1);
#undef Audio_ServiceEntryByIdFlags
AM_THISCALL uint32_t Audio_ServiceEntryByIdFlags(int32_t arg_1);
#undef Audio_ServiceStreamingEntries
uint32_t Audio_ServiceStreamingEntries(void);
#undef Table4e3b0c_GetWord10ByKey0xc
AM_THISCALL uint32_t Table4e3b0c_GetWord10ByKey0xc(uint32_t self_);
#undef g_4e3b10_Set_412580
AM_THISCALL uint32_t g_4e3b10_Set_412580(uint32_t arg_1);
#undef Global4e3b10_Get_412590
uint32_t Global4e3b10_Get_412590(void);
#undef Global4e3b10_Toggle_4125a0
uint32_t Global4e3b10_Toggle_4125a0(void);
#undef fn_4125b0
uint32_t fn_4125b0(void);
#undef Rec4e3b38_ClearAll
uint32_t Rec4e3b38_ClearAll(void);
#undef fn_4125e0
uint32_t fn_4125e0(void);
#undef Obj_SetHalfExtentsFromSize
AM_THISCALL void Obj_SetHalfExtentsFromSize(struct ObjE4 *self_);
#undef File_LoadText
AM_FASTCALL uint32_t File_LoadText(uint32_t arg_1, char *arg_2);
#undef Surface_RestoreAndGetDC_413900
AM_FASTCALL uint32_t Surface_RestoreAndGetDC_413900(void * arg_1, uint32_t arg_2);
#undef fn_413930
AM_FASTCALL uint32_t fn_413930(void * arg_1, uint32_t arg_2);
#undef Gfx_TextOut
AM_FASTCALL uint32_t Gfx_TextOut(void * arg_1, int32_t arg_2, int32_t arg_3, char * arg_4, int32_t arg_5);
#undef wrap_SelectObject
AM_FASTCALL uint32_t wrap_SelectObject(void * arg_1, int32_t arg_2);
#undef Gdi_SetTextCharExtraThenMapMode
AM_FASTCALL uint32_t Gdi_SetTextCharExtraThenMapMode(void * arg_1, int32_t arg_2, int32_t arg_3);
#undef Gdi_DeleteObjectIfNonNull
AM_THISCALL int32_t Gdi_DeleteObjectIfNonNull(void * arg_1);
#undef SetTextColours_413e00
AM_FASTCALL uint32_t SetTextColours_413e00(uint32_t arg_1, uint32_t arg_2);
#undef fn_413e10
AM_FASTCALL uint32_t fn_413e10(void * arg_1, void * arg_2);
#undef Math_AddThenMaskMagnitude0xff
AM_FASTCALL int32_t Math_AddThenMaskMagnitude0xff(int32_t arg_1, int32_t arg_2);
#undef Math_SubtractMod256
AM_FASTCALL int32_t Math_SubtractMod256(int32_t arg_1, int32_t arg_2);
#undef SpriteCatalog_LoadInvisibleAxcOnce
uint32_t SpriteCatalog_LoadInvisibleAxcOnce(void);
#undef Global4eb2a0_ReleaseAndClear
uint32_t Global4eb2a0_ReleaseAndClear(void);
#undef ObjE4_SetField80_4143b0
AM_FASTCALL uint32_t ObjE4_SetField80_4143b0(int32_t arg_1, uint32_t arg_2);
#undef fn_414820
AM_FASTCALL uint32_t fn_414820(int32_t arg_1, int32_t arg_2);
#undef fn_414ac0
uint32_t fn_414ac0(void);
#undef ObjE4_ClearBit0ChainThenReleaseEntryArray
AM_THISCALL uint32_t ObjE4_ClearBit0ChainThenReleaseEntryArray(uint32_t arg_1);
#undef fn_4156c0
AM_FASTCALL uint32_t fn_4156c0(void *arg_1, void *arg_2);
#undef CommandList_CheckSmashed
AM_THISCALL void CommandList_CheckSmashed(int32_t arg_1);
#undef Nop_415dc0
uint32_t Nop_415dc0(void);
#undef Table4f7330_LoadFromTable4fe9f4
uint32_t Table4f7330_LoadFromTable4fe9f4(void);
#undef fn_415e70
uint32_t fn_415e70(void);
#undef Geom_IsPointInConvexQuad
AM_STDCALL uint32_t Geom_IsPointInConvexQuad(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
#undef Map_AreAllMaskCellsInBoundsAndEmpty
AM_FASTCALL uint32_t Map_AreAllMaskCellsInBoundsAndEmpty(uint32_t arg_1, int32_t arg_2);
#undef Map_IsCellInBoundsAndEmpty
AM_FASTCALL uint32_t Map_IsCellInBoundsAndEmpty(int32_t arg_1, int32_t arg_2, uint32_t arg_3);
#undef Map_IsCellInBoundsAndByteBelow0f
AM_FASTCALL uint32_t Map_IsCellInBoundsAndByteBelow0f(int32_t arg_1, int32_t arg_2, uint32_t arg_3);
#undef fn_4166c0
uint32_t fn_4166c0(void);
#undef Army_FindItemAtCell
AM_FASTCALL int32_t Army_FindItemAtCell(uint32_t arg_1, uint32_t arg_2);
#undef Obj_FreeOwnedBlocksAndSelf
AM_THISCALL uint32_t Obj_FreeOwnedBlocksAndSelf(int32_t arg_1);
#undef Army_ClaimFreeItemAndDeploy
AM_FASTCALL uint32_t Army_ClaimFreeItemAndDeploy(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef Map_CellIndexIfCheck41adf0AndBit8Set_416ff0
AM_THISCALL uint32_t Map_CellIndexIfCheck41adf0AndBit8Set_416ff0(uint32_t arg_1);
#undef Army_ClaimFreeItem
AM_FASTCALL int32_t Army_ClaimFreeItem(uint32_t arg_1, int32_t arg_2);
#undef Obj416430_ApplyDriveFireAndTurret_4182e0
AM_THISCALL uint32_t Obj416430_ApplyDriveFireAndTurret_4182e0(struct Vehicle *self_);
#undef fn_4183e0
AM_FASTCALL uint32_t fn_4183e0(struct ObjE4 *obj, int32_t frame);
#undef ObjE4_ClearAndAppendRecord_418420
AM_THISCALL uint32_t ObjE4_ClearAndAppendRecord_418420(struct ObjE4 *obj);
#undef Obj416430_Damage_418460
AM_FASTCALL int32_t Obj416430_Damage_418460(void * arg_1, int32_t arg_2, int32_t arg_3, uint32_t arg_4, int32_t arg_5);
#undef Obj_ControlLoopedAudioHandle
AM_FASTCALL uint32_t Obj_ControlLoopedAudioHandle(int32_t arg_1, int32_t arg_2);
#undef Army_CollectItemsMatchingIdField
AM_FASTCALL int32_t Army_CollectItemsMatchingIdField(uint32_t arg_1, int32_t arg_2, void * arg_3);
#undef ReleaseLoopedAudio_418aa0
uint32_t ReleaseLoopedAudio_418aa0(void);
#undef Obj4490d0_ControlLoopedAudioIfField2D0_418ac0
uint32_t Obj4490d0_ControlLoopedAudioIfField2D0_418ac0(void);
#undef Armies_FreeAllWithBufs_418b00
uint32_t Armies_FreeAllWithBufs_418b00(void);
#undef Table4f75e8_GetEntry_418ba0
AM_THISCALL uint32_t Table4f75e8_GetEntry_418ba0(int32_t arg_1);
#undef Obj4b4188_GetArray218Entry_418bb0
AM_THISCALL uint32_t Obj4b4188_GetArray218Entry_418bb0(uint32_t arg_1);
#undef Load_RunUnitInitStagesOnce
int32_t Load_RunUnitInitStagesOnce(void);
#undef PlayState_ReleaseTable4fdfd8AndPtrs4f72b0
uint32_t PlayState_ReleaseTable4fdfd8AndPtrs4f72b0(void);
#undef List4fe4c0_MarkCurrentEntryAndTestIsLast
uint32_t List4fe4c0_MarkCurrentEntryAndTestIsLast(void);
#undef Table4fe4c0_GetAt4fe71c_418d10
uint32_t Table4fe4c0_GetAt4fe71c_418d10(void);
#undef List4fe4c0_GetCurrentSubRecord
int32_t List4fe4c0_GetCurrentSubRecord(void);
#undef List4fe4c0_GetCurrentEntryPtr
int32_t List4fe4c0_GetCurrentEntryPtr(void);
#undef Game_SetStateThreeAndSaveAsf_418d90
AM_THISCALL uint32_t Game_SetStateThreeAndSaveAsf_418d90(void * arg_1);
#undef List4fe4c0_AdvanceToNextRecord
uint32_t List4fe4c0_AdvanceToNextRecord(void);
#undef fn_419100
AM_FASTCALL uint32_t fn_419100(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef List4fe4c0_SelectRecordById
AM_THISCALL uint32_t List4fe4c0_SelectRecordById(uint32_t arg_1);
#undef List4fe4c0_SelectSubRecordById
AM_THISCALL uint32_t List4fe4c0_SelectSubRecordById(uint32_t arg_1);
#undef Rec4fe4c0Sub_SetIndexByKey_4193e0
AM_THISCALL uint32_t Rec4fe4c0Sub_SetIndexByKey_4193e0(uint32_t arg_1);
#undef Army_RunUpdatesAndAnimFrames_419c10
uint32_t Army_RunUpdatesAndAnimFrames_419c10(void);
#undef Armies_FreeAndClearAll
uint32_t Armies_FreeAndClearAll(void);
#undef Obj4490d0_GetField2d0
AM_THISCALL uint32_t Obj4490d0_GetField2d0(uint32_t arg_1);
#undef fn_41a180
uint32_t fn_41a180(void);
#undef Army_ClearHeadDwordsAt4f9194
uint32_t Army_ClearHeadDwordsAt4f9194(void);
#undef PlayerTable4f91c4_SumField24ExceptIndex
AM_THISCALL int32_t PlayerTable4f91c4_SumField24ExceptIndex(int32_t arg_1);
#undef Army4f91c4_SumFirst4Dwords
AM_THISCALL int32_t Army4f91c4_SumFirst4Dwords(int32_t arg_1);
#undef Army_SumOtherSlotsTable4f91b4
AM_THISCALL int32_t Army_SumOtherSlotsTable4f91b4(int32_t arg_1);
#undef Stats_LoadMissionAsf
AM_FASTCALL uint32_t Stats_LoadMissionAsf(uint32_t arg_1, uint32_t arg_2);
#undef Table4fe4c0_IsCurrentKeyAtIndexZero
uint32_t Table4fe4c0_IsCurrentKeyAtIndexZero(void);
#undef Army_FindNextWithFirstDwordSet
AM_THISCALL int32_t Army_FindNextWithFirstDwordSet(int32_t arg_1);
#undef Army_IsOccupied_41ac10
AM_THISCALL uint32_t Army_IsOccupied_41ac10(int32_t arg_1);
#undef Units_InitSprites
uint32_t Units_InitSprites(void);
#undef Obj4490d0_SetField0xe0_ThenForward_ResetAndNewObj43b480s_41ace0
AM_FASTCALL uint32_t Obj4490d0_SetField0xe0_ThenForward_ResetAndNewObj43b480s_41ace0(int32_t arg_1, uint32_t arg_2);
#undef Map_FindCell_Callback_NoChainHit_41adb0
AM_THISCALL uint32_t Map_FindCell_Callback_NoChainHit_41adb0(uint32_t arg_1);
#undef ArmyItem_41aff0
AM_FASTCALL uint32_t ArmyItem_41aff0(struct ArmyItem * arg_1, uint32_t arg_2, uint32_t arg_3);
#undef fn_41b4e0
uint32_t fn_41b4e0(void);
#undef fn_41b4f0
uint32_t fn_41b4f0(void);
#undef Army_FindNextWithFirstDwordSetLoop_41b500
uint32_t Army_FindNextWithFirstDwordSetLoop_41b500(void);
#undef fn_41b530
AM_THISCALL int32_t fn_41b530(int32_t arg_1);
#undef fn_41b610
AM_FASTCALL uint32_t fn_41b610(int32_t arg_1, uint32_t arg_2);
#undef Army_CollectEntryIdsAndCount_41b750
AM_FASTCALL int32_t Army_CollectEntryIdsAndCount_41b750(uint32_t arg_1, void *arg_2);
#undef ArmyRecords_FindNextEligibleWrapping
AM_THISCALL uint32_t ArmyRecords_FindNextEligibleWrapping(uint32_t arg_1);
#undef ArmyItem_Unlink_41bf30
AM_THISCALL uint32_t ArmyItem_Unlink_41bf30(int32_t arg_1);
#undef Obj_FindFreeCellNearOffsetPos_41c190
AM_THISCALL uint32_t Obj_FindFreeCellNearOffsetPos_41c190(int32_t arg_1);
#undef Map_UpdateFarthestCell
AM_THISCALL uint32_t Map_UpdateFarthestCell(uint32_t arg_1);
#undef Obj_CheckDistanceAndSendMsg_41c7c0
AM_THISCALL uint32_t Obj_CheckDistanceAndSendMsg_41c7c0(int32_t arg_1);
#undef ArmyItem_ResetAndUnlink_41c980
uint32_t ArmyItem_ResetAndUnlink_41c980(void);
#undef Army_RecordSighting_41cf20
AM_FASTCALL uint32_t Army_RecordSighting_41cf20(int32_t arg_1, uint32_t arg_2);
#undef Army_HasOtherArmyWhere449ab0_41d0c0
AM_THISCALL uint32_t Army_HasOtherArmyWhere449ab0_41d0c0(void * arg_1);
#undef Nop_41d340
uint32_t Nop_41d340(void);
#undef Map_FindCell_Callback_41d390
AM_THISCALL uint32_t Map_FindCell_Callback_41d390(uint32_t arg_1);
#undef Obj_Table50504cShortOfMaxSlotValue_41d4b0
AM_THISCALL uint32_t Obj_Table50504cShortOfMaxSlotValue_41d4b0(struct Obj4490d0 * arg_1);
#undef ObjHead_Distance_41d520
AM_THISCALL uint32_t ObjHead_Distance_41d520(uint32_t self_);
#undef ArmyItem_41dd10
AM_THISCALL uint32_t ArmyItem_41dd10(struct ArmyItem * arg_1);
#undef Army_FindObj4490d0ByField28cOr290
AM_THISCALL int32_t Army_FindObj4490d0ByField28cOr290(int32_t arg_1);
#undef Army_ForEachItem_41de60
AM_FASTCALL uint32_t Army_ForEachItem_41de60(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6, uint32_t arg_7, uint32_t arg_8, uint32_t arg_9);
#undef ArmyItem_Call43b6c0Or43b660_41df50
AM_FASTCALL uint32_t ArmyItem_Call43b6c0Or43b660_41df50(int32_t arg_1, int32_t arg_2);
#undef Army_CopyObj1eTo1cOrRaise42dOr42fTo3ByEdx_41e250
AM_FASTCALL uint32_t Army_CopyObj1eTo1cOrRaise42dOr42fTo3ByEdx_41e250(int32_t arg_1, int32_t arg_2);
#undef Army_SendMsgType0x19AndFree_41e420
AM_THISCALL uint32_t Army_SendMsgType0x19AndFree_41e420(int32_t arg_1);
#undef Army_SetRecordField07c_41e6a0
AM_FASTCALL uint32_t Army_SetRecordField07c_41e6a0(uint32_t arg_1, uint32_t arg_2);
#undef ObjId_ClearKindFlag_41e6c0
AM_THISCALL uint32_t ObjId_ClearKindFlag_41e6c0(int32_t arg_1);
#undef ObjId_HealByPercent
AM_FASTCALL uint32_t ObjId_HealByPercent(int32_t arg_1, int32_t arg_2);
#undef Army_GetRecordById_41e8e0
AM_THISCALL uint32_t Army_GetRecordById_41e8e0(uint32_t arg_1);
#undef Event_ArmyItemStoreObjectPosition_41e9c0
AM_FASTCALL uint32_t Event_ArmyItemStoreObjectPosition_41e9c0(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
#undef SnapPositionAndQueueEvent_41eac0
AM_FASTCALL uint32_t SnapPositionAndQueueEvent_41eac0(uint32_t arg_1, uint32_t arg_2);
#undef Army_SnapPosThenConsumeKindCounterAndQueueEvent_41eae0
AM_FASTCALL uint32_t Army_SnapPosThenConsumeKindCounterAndQueueEvent_41eae0(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef ObjId_DispatchByTypeField
AM_FASTCALL uint32_t ObjId_DispatchByTypeField(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef Army_SetDwordAt4f9194BothWays_41ebf0
AM_FASTCALL uint32_t Army_SetDwordAt4f9194BothWays_41ebf0(uint32_t arg_1, uint32_t arg_2);
#undef Army_ClearDword_41ec30
AM_FASTCALL uint32_t Army_ClearDword_41ec30(uint32_t arg_1, uint32_t arg_2);
#undef Army_Obj4490d0HasField28cOr290_41ee20
AM_FASTCALL uint32_t Army_Obj4490d0HasField28cOr290_41ee20(uint32_t arg_1, int32_t arg_2);
#undef Event_ClearPosAndGridMaskOfObjId_41ef00
AM_THISCALL uint32_t Event_ClearPosAndGridMaskOfObjId_41ef00(int32_t arg_1);
#undef Army_CheckObjFields_41ef60
AM_FASTCALL uint32_t Army_CheckObjFields_41ef60(uint32_t arg_1, int32_t arg_2);
#undef Obj_DispatchType3ForAllArmyItemsAndRecs
uint32_t Obj_DispatchType3ForAllArmyItemsAndRecs(void);
#undef Obj_HasBits16to21Equal4Or5
AM_THISCALL uint32_t Obj_HasBits16to21Equal4Or5(void * arg_1);
#undef ReturnConst_0_41f320
uint32_t ReturnConst_0_41f320(void);
#undef DInputDevice_SetPropertyDword
AM_FASTCALL uint32_t DInputDevice_SetPropertyDword(void *arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
#undef Input_ReadJoystickState_4fe178
uint32_t Input_ReadJoystickState_4fe178(void);
#undef Joystick_IsDevicePresentAndEnabled
uint32_t Joystick_IsDevicePresentAndEnabled(void);
#undef HasJoystick_41f9c0
uint32_t HasJoystick_41f9c0(void);
#undef Point_SubtractGlobalPair4fe178
AM_THISCALL uint32_t Point_SubtractGlobalPair4fe178(void * arg_1);
#undef Input_JoystickButtonName
AM_THISCALL uint32_t Input_JoystickButtonName(int32_t arg_1);
#undef Input_ReadJoystickState
AM_THISCALL uint32_t Input_ReadJoystickState(void * arg_1);
#undef Input_PollJoystickAxesAndFireBoundKeys
uint32_t Input_PollJoystickAxesAndFireBoundKeys(void);
#undef Objs4fe474_ReleaseAll
uint32_t Objs4fe474_ReleaseAll(void);
#undef Set_g_4fe46c_ToAddr_4d0c98_4203f0
uint32_t Set_g_4fe46c_ToAddr_4d0c98_4203f0(void);
#undef Cursor_Init
uint32_t Cursor_Init(void);
#undef Globals4fe3f8_ReleaseImageAndReleaseObj4fe49c
void Globals4fe3f8_ReleaseImageAndReleaseObj4fe49c(void);
#undef Gfx_BltSavedRectIfOverlapping
AM_THISCALL uint32_t Gfx_BltSavedRectIfOverlapping(uint32_t arg_1);
#undef Init4fe448_RunOnce
uint32_t Init4fe448_RunOnce(void);
#undef SetSubState_420610
AM_THISCALL uint32_t SetSubState_420610(int32_t arg_1);
#undef Cursor_SetVisible
AM_THISCALL uint32_t Cursor_SetVisible(int32_t arg_1);
#undef StaticInit_420700
uint32_t StaticInit_420700(void);
#undef InitFromCwd_ARMYMEN_420710
uint32_t InitFromCwd_ARMYMEN_420710(void);
#undef AtExit_DestroyObj4fe4a0_420730
uint32_t AtExit_DestroyObj4fe4a0_420730(void);
#undef fn_420a50
AM_THISCALL uint32_t fn_420a50(int32_t arg_1);
#undef fn_420b80
AM_THISCALL uint32_t fn_420b80(struct DriveManager *self_, uint32_t a2);
#undef Obj696eac_AddWrappedTextForKey
AM_FASTCALL uint32_t Obj696eac_AddWrappedTextForKey(uint32_t arg_1, uint32_t arg_2);
#undef Slot6dw_FreeBufferAndClear
AM_THISCALL uint32_t Slot6dw_FreeBufferAndClear(void * arg_1);
#undef Tables4fe600_4fe708_Clear
uint32_t Tables4fe600_4fe708_Clear(void);
#undef Struct20_Swap
AM_FASTCALL uint32_t Struct20_Swap(void * arg_1, void * arg_2);
#undef Keyword_VIS_RANGE
AM_THISCALL uint32_t Keyword_VIS_RANGE(int32_t arg_1);
#undef Keyword_TROOPER_TURN_RATE
AM_THISCALL uint32_t Keyword_TROOPER_TURN_RATE(uint32_t arg_1);
#undef Keyword_TROOPER_POSE_RATE
AM_THISCALL uint32_t Keyword_TROOPER_POSE_RATE(uint32_t arg_1);
#undef Keyword_ATTACK_HUNT_RADIUS
AM_THISCALL uint32_t Keyword_ATTACK_HUNT_RADIUS(uint32_t arg_1);
#undef Keyword_SelectUnitRecord
AM_THISCALL uint32_t Keyword_SelectUnitRecord(int32_t arg_1);
#undef Keyword_SelectMenRecord
AM_THISCALL uint32_t Keyword_SelectMenRecord(int32_t arg_1);
#undef Keyword_SelectRecordMode1
AM_THISCALL uint32_t Keyword_SelectRecordMode1(int32_t arg_1);
#undef Keyword_SelectRecordMode2
AM_THISCALL uint32_t Keyword_SelectRecordMode2(int32_t arg_1);
#undef Keyword_TROOPERS
uint32_t Keyword_TROOPERS(void);
#undef Keyword_CAPACITY
AM_THISCALL uint32_t Keyword_CAPACITY(uint8_t arg_1);
#undef Keyword_AMMO
AM_THISCALL uint32_t Keyword_AMMO(uint16_t arg_1);
#undef Table4ff2c4_FindOrAddAndReadRecord
AM_THISCALL uint32_t Table4ff2c4_FindOrAddAndReadRecord(int32_t arg_1);
#undef Keyword_UNIT_POWER
AM_THISCALL uint32_t Keyword_UNIT_POWER(uint16_t arg_1);
#undef Text_ReadIntFieldIntoCurrent
uint32_t Text_ReadIntFieldIntoCurrent(void);
#undef Keyword_AVI
void Keyword_AVI(void);
#undef Text_ReadIntField
AM_THISCALL uint32_t Text_ReadIntField(void * arg_1);
#undef Text_ForceNewlineAtCursor
uint32_t Text_ForceNewlineAtCursor(void);
#undef Rec4fe4c0_CallTable6a5bb8LookupPerEntryCount_422e90
uint32_t Rec4fe4c0_CallTable6a5bb8LookupPerEntryCount_422e90(void);
#undef fn_422f30
int32_t fn_422f30(void);
#undef Nop_422f70
uint32_t Nop_422f70(void);
#undef Char_IsDigitOrSign
AM_THISCALL uint32_t Char_IsDigitOrSign(char * arg_1);
#undef Text_IsSeparatorOrNul
AM_THISCALL uint32_t Text_IsSeparatorOrNul(char * arg_1);
#undef Text_SkipLeadingBlanksAndSemicolons
AM_THISCALL uint32_t Text_SkipLeadingBlanksAndSemicolons(char * arg_1);
#undef Table4fe4c0_FindRecordByWordId
AM_THISCALL int32_t Table4fe4c0_FindRecordByWordId(uint32_t arg_1);
#undef Terrain_FindIndex
int32_t Terrain_FindIndex(void);
#undef g_4fe708_Get
uint32_t g_4fe708_Get(void);
#undef fn_4232e0
uint32_t fn_4232e0(void);
#undef Obj_CallFn43b020OnField0x10IfNonNull_4232f0
AM_FASTCALL uint32_t Obj_CallFn43b020OnField0x10IfNonNull_4232f0(struct Game *self_);
#undef Table691968_RevalidateNodesHavingAllFlagBits_4234c0
AM_THISCALL uint32_t Table691968_RevalidateNodesHavingAllFlagBits_4234c0(int32_t arg_1);
#undef Obj_Unlink_423540
AM_THISCALL uint32_t Obj_Unlink_423540(void * arg_1);
#undef Nop_423550
uint32_t Nop_423550(void);
#undef Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull_423560
AM_THISCALL uint32_t Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull_423560(int32_t arg_1);
#undef Ai_ResetAndLoadDefaults
AM_THISCALL uint32_t Ai_ResetAndLoadDefaults(uint32_t arg_1);
#undef Ai_ClearStateAndLoadDefault
uint32_t Ai_ClearStateAndLoadDefault(void);
#undef Ai_FreeDataAfterEmptyCall43a3c0_4235b0
uint32_t Ai_FreeDataAfterEmptyCall43a3c0_4235b0(void);
#undef fn_4235c0
AM_THISCALL uint32_t fn_4235c0(uint32_t arg_1);
#undef fn_4235d0
AM_THISCALL void * fn_4235d0(int32_t arg_1);
#undef fn_4235e0
AM_THISCALL void * fn_4235e0(int32_t arg_1);
#undef fn_4235f0
AM_THISCALL void * fn_4235f0(int32_t arg_1);
#undef Table_GetRecordPtrKind2_423650
AM_THISCALL uint32_t Table_GetRecordPtrKind2_423650(uint32_t arg_1);
#undef Table_GetRecordPtrKind0_423660
AM_THISCALL uint32_t Table_GetRecordPtrKind0_423660(uint32_t arg_1);
#undef Table_GetRecordPtrKind1_423670
AM_THISCALL uint32_t Table_GetRecordPtrKind1_423670(uint32_t arg_1);
#undef Table_GetRecordPtrByKindAndIndex
AM_FASTCALL uint32_t Table_GetRecordPtrByKindAndIndex(int32_t arg_1, int32_t arg_2);
#undef Nop_423710
uint32_t Nop_423710(void);
#undef Net_ClassifySlotSampleAverages_423720
uint32_t Net_ClassifySlotSampleAverages_423720(void);
#undef Load_RunInitStagesWithProgress
uint32_t Load_RunInitStagesWithProgress(void);
#undef PlayState_FreeResources_424500
uint32_t PlayState_FreeResources_424500(void);
#undef ExitPlayState_Enter
uint32_t ExitPlayState_Enter(void);
#undef ExitPlayState_Leave
uint32_t ExitPlayState_Leave(void);
#undef ExitPlayState_Handler0c
uint32_t ExitPlayState_Handler0c(void);
#undef ExitPlayState_Frame
uint32_t ExitPlayState_Frame(void);
#undef ExitPlayState_Handler14
uint32_t ExitPlayState_Handler14(void);
#undef Game_ClearFlag200AndInstallHandlerTable_4245d0
uint32_t Game_ClearFlag200AndInstallHandlerTable_4245d0(void);
#undef MovieState_Handler0c
uint32_t MovieState_Handler0c(void);
#undef MovieState_Frame
uint32_t MovieState_Frame(void);
#undef MovieState_Handler14
uint32_t MovieState_Handler14(void);
#undef Game_TryEnterSubStateFromList4fe4c0_424740
AM_THISCALL uint32_t Game_TryEnterSubStateFromList4fe4c0_424740(int32_t arg_1);
#undef Script_FireArmyWinsEvent_424870
AM_THISCALL uint32_t Script_FireArmyWinsEvent_424870(uint32_t arg_1);
#undef State69dbcc_FreeAll_424960
uint32_t State69dbcc_FreeAll_424960(void);
#undef fn_4249d0
uint32_t fn_4249d0(void);
#undef PlayState_DrawFrame_424ab0
uint32_t PlayState_DrawFrame_424ab0(void);
#undef PlayState_ScrollViewportAndRefreshWidgets_424b80
uint32_t PlayState_ScrollViewportAndRefreshWidgets_424b80(void);
#undef Table4d8108_MuteActiveCategories
uint32_t Table4d8108_MuteActiveCategories(void);
#undef Audio_OpenAndDispatchPendingFlags
uint32_t Audio_OpenAndDispatchPendingFlags(void);
#undef Net_InitPacketDescriptors
uint32_t Net_InitPacketDescriptors(void);
#undef fn_424e20
uint32_t fn_424e20(void);
#undef Net_ShutdownSession
uint32_t Net_ShutdownSession(void);
#undef wrap_CreateDialogParamA
uint32_t wrap_CreateDialogParamA(void);
#undef Net_SendPacket1_4254c0
AM_FASTCALL uint32_t Net_SendPacket1_4254c0(uint32_t arg_1, uint32_t arg_2);
#undef Net_ApplyPlayerSlotFlagsMessage
AM_FASTCALL uint32_t Net_ApplyPlayerSlotFlagsMessage(int32_t arg_1, uint32_t arg_2);
#undef Game_EnterPlaySubState_4256c0
uint32_t Game_EnterPlaySubState_4256c0(void);
#undef Net_SendPacket_SetSubState_425780
uint32_t Net_SendPacket_SetSubState_425780(void);
#undef Net_CountPlayersCallback_4257e0
AM_STDCALL uint32_t Net_CountPlayersCallback_4257e0(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
#undef Net_EnumPlayersWithCallback
uint32_t Net_EnumPlayersWithCallback(void);
#undef Net_QuerySessionAndEnumPlayers
uint32_t Net_QuerySessionAndEnumPlayers(void);
#undef Lobby_CheckAndPostMessage
AM_THISCALL uint32_t Lobby_CheckAndPostMessage(int32_t arg_1);
#undef Packet506b68_SendWithCode
AM_THISCALL uint32_t Packet506b68_SendWithCode(uint32_t arg_1);
#undef g_507ac0_SetAndSendPacketIfNet_425ec0
AM_THISCALL uint32_t g_507ac0_SetAndSendPacketIfNet_425ec0(uint32_t arg_1);
#undef Net_StoreMsgValuesInTable674268Entry
AM_THISCALL uint32_t Net_StoreMsgValuesInTable674268Entry(int32_t arg_1);
#undef Net_InitGlobalAndRegisterAtexit_426090
uint32_t Net_InitGlobalAndRegisterAtexit_426090(void);
#undef Net_InitGlobal_4260a0
uint32_t Net_InitGlobal_4260a0(void);
#undef Net_CreatePlayerAndRegister
AM_THISCALL int32_t Net_CreatePlayerAndRegister(struct NetConnection *arg_1, uint32_t arg_2, int32_t arg_3, uint32_t arg_4, uint32_t arg_5);
#undef Net_HasDirectPlayInterface
uint32_t Net_HasDirectPlayInterface(void);
#undef Net_EnumSessions_426560
AM_THISCALL uint32_t Net_EnumSessions_426560(struct NetConnection * arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
#undef Net_GetCapsAndSetPacketLimits_4266f0
AM_THISCALL uint32_t Net_GetCapsAndSetPacketLimits_4266f0(int32_t arg_1);
#undef Obj4b4188_SetField2a8To1_426ee0
uint32_t Obj4b4188_SetField2a8To1_426ee0(void);
#undef GetObj4b4188Field2a8_426ef0
uint32_t GetObj4b4188Field2a8_426ef0(void);
#undef Obj4b4188_FindNonLocalPlayerSlot
AM_STDCALL int32_t Obj4b4188_FindNonLocalPlayerSlot(int32_t arg_1);
#undef fn_426f80
AM_THISCALL uint32_t fn_426f80(int32_t arg_1);
#undef Obj4b4188_GetArray218Entry
AM_THISCALL uint32_t Obj4b4188_GetArray218Entry(struct NetConnection * arg_1, int32_t arg_2);
#undef Obj4b4188_FindIndexInArray218
AM_THISCALL uint32_t Obj4b4188_FindIndexInArray218(struct NetConnection * arg_1, int32_t arg_2);
#undef Obj_FindNonLocalPlayerSlot_427050
AM_STDCALL uint32_t Obj_FindNonLocalPlayerSlot_427050(uint32_t arg_1);
#undef Obj_GetField240ByIndex_427060
AM_THISCALL uint32_t Obj_GetField240ByIndex_427060(struct NetConnection * arg_1, int32_t arg_2);
#undef Obj4b4188_LookupValueById
AM_THISCALL uint32_t Obj4b4188_LookupValueById(int32_t arg_1, int32_t arg_2);
#undef Obj4b4188_FindNonLocalPlayerSlot_Forward_4270d0
AM_STDCALL uint32_t Obj4b4188_FindNonLocalPlayerSlot_Forward_4270d0(uint32_t arg_1);
#undef Obj4b4188_LookupByKey
AM_THISCALL uint32_t Obj4b4188_LookupByKey(struct NetConnection * arg_1, int32_t arg_2);
#undef Obj4b4188_RemapIdPlayerBitsViaArray218
AM_STDCALL uint32_t Obj4b4188_RemapIdPlayerBitsViaArray218(uint32_t arg_1);
#undef Obj4b4188_RemapIdPlayerBitsViaGetValue
AM_STDCALL uint32_t Obj4b4188_RemapIdPlayerBitsViaGetValue(uint32_t arg_1);
#undef ArmyColor_Name
AM_THISCALL uint32_t ArmyColor_Name(uint32_t arg_1, uint32_t arg_2);
#undef Obj4b4188_ResetTimers_4271e0
AM_THISCALL uint32_t Obj4b4188_ResetTimers_4271e0(struct NetConnection * arg_1);
#undef fn_427260_GetTickCount
uint32_t fn_427260_GetTickCount(void);
#undef Timing_UpdateTickStats
AM_THISCALL uint32_t Timing_UpdateTickStats(struct NetConnection *self_);
#undef Timing_EventsPerSecondFromOldestTick
AM_THISCALL uint32_t Timing_EventsPerSecondFromOldestTick(struct CMainFrame *arg_1);
#undef FrameTimes_CalcFramesPerSecondFromRing_4273b0
AM_THISCALL uint32_t FrameTimes_CalcFramesPerSecondFromRing_4273b0(int32_t arg_1);
#undef StoreOneInDwordArrayAt4ByIndex_427470
AM_THISCALL uint32_t StoreOneInDwordArrayAt4ByIndex_427470(struct NetConnection *arg_1, int32_t arg_2);
#undef SetField2ec_4274a0
AM_THISCALL uint32_t SetField2ec_4274a0(int32_t arg_1, uint32_t arg_2);
#undef fn_4274b0
AM_THISCALL uint32_t fn_4274b0(int32_t arg_1);
#undef RemovePlayer_427630
AM_THISCALL uint32_t RemovePlayer_427630(struct NetConnection * arg_1, int32_t arg_2);
#undef NetConnection_NoFlaggedSlot_427780
AM_THISCALL uint32_t NetConnection_NoFlaggedSlot_427780(struct NetConnection * arg_1);
#undef RegSetValueExA_Succeeded
AM_THISCALL uint32_t RegSetValueExA_Succeeded(struct NetConnection * arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef StaticInit_4278f0
uint32_t StaticInit_4278f0(void);
#undef ReturnAddrOf_g_507e18_427900
uint32_t ReturnAddrOf_g_507e18_427900(void);
#undef Forward_fn_427940_WithG_507e18_427920
uint32_t Forward_fn_427940_WithG_507e18_427920(void);
#undef ReturnArg_Ecx_427930
AM_THISCALL uint32_t ReturnArg_Ecx_427930(uint32_t arg_1);
#undef DDraw_PageLockOffscreenSurface
AM_THISCALL uint32_t DDraw_PageLockOffscreenSurface(void * arg_1);
#undef fn_427b30
AM_THISCALL int32_t fn_427b30(int32_t arg_1);
#undef Obj_GetField0cOfPtr10_OrZero_427b40
AM_THISCALL uint32_t Obj_GetField0cOfPtr10_OrZero_427b40(int32_t arg_1);
#undef Obj_Kind2SlotsMaxOrTable50504eShort_427b50
AM_THISCALL uint32_t Obj_Kind2SlotsMaxOrTable50504eShort_427b50(void * arg_1);
#undef ObjId_LookupMemberAddr
AM_FASTCALL int32_t ObjId_LookupMemberAddr(uint32_t arg_1, int32_t arg_2);
#undef fn_427ce0
uint32_t fn_427ce0(void);
#undef fn_427cf0
AM_THISCALL int32_t fn_427cf0(uint32_t arg_1);
#undef ArmyOfId_GetField0Plus1_427d10
AM_THISCALL int32_t ArmyOfId_GetField0Plus1_427d10(uint32_t arg_1);
#undef Obj416430_GetRequestedSpeed_427d30
AM_THISCALL int32_t Obj416430_GetRequestedSpeed_427d30(int32_t arg_1);
#undef Obj416430_GetField0xbe_427d40
AM_THISCALL int32_t Obj416430_GetField0xbe_427d40(struct Vehicle *self_);
#undef Army_GetRecordField74ById
AM_THISCALL uint32_t Army_GetRecordField74ById(uint32_t arg_1);
#undef Obj_AdjustFieldBc_427f50
AM_FASTCALL uint32_t Obj_AdjustFieldBc_427f50(int32_t arg_1, uint32_t arg_2);
#undef a_5042c4_Get_427f80
AM_THISCALL uint32_t a_5042c4_Get_427f80(int32_t arg_1);
#undef Item_FormatName
AM_THISCALL uint32_t Item_FormatName(void * arg_1);
#undef CSpriteCatalog_GetRuntimeClass
uint32_t CSpriteCatalog_GetRuntimeClass(void);
#undef CSpriteCatalog_RegisterClass_428040
uint32_t CSpriteCatalog_RegisterClass_428040(void);
#undef CSpriteCatalog_RegisterClass
uint32_t CSpriteCatalog_RegisterClass(void);
#undef CSpriteCatalog_ArchiveReadPtr
AM_STDCALL uint32_t CSpriteCatalog_ArchiveReadPtr(uint32_t arg_1, void * arg_2);
#undef CSpriteCatalog_428100
AM_THISCALL uint32_t CSpriteCatalog_428100(struct CSpriteCatalog * arg_1, uint8_t arg_2);
#undef Obj4a0c08_ScalarDeletingDestructor
AM_THISCALL uint32_t Obj4a0c08_ScalarDeletingDestructor(uint32_t arg_1, uint8_t arg_2);
#undef thunk_CObArray_Destructor_428140
AM_THISCALL void thunk_CObArray_Destructor_428140(struct CObArray *array);
#undef fn_428330
AM_THISCALL uint32_t fn_428330(void * arg_1, void * arg_2);
#undef CSpriteCatalog_ReleaseImages
AM_THISCALL uint32_t CSpriteCatalog_ReleaseImages(int32_t arg_1);
#undef Globals507eec_Clear
uint32_t Globals507eec_Clear(void);
#undef CSpriteSequence_CreateObject
struct CSpriteSequence *CSpriteSequence_CreateObject(void);
#undef CSpriteSequence_GetRuntimeClass
uint32_t CSpriteSequence_GetRuntimeClass(void);
#undef CSpriteSequence_RegisterClass_4289e0
uint32_t CSpriteSequence_RegisterClass_4289e0(void);
#undef CSpriteSequence_RegisterClass
uint32_t CSpriteSequence_RegisterClass(void);
#undef CSpriteSequence_ArchiveReadPtr
AM_STDCALL uint32_t CSpriteSequence_ArchiveReadPtr(uint32_t arg_1, void * arg_2);
#undef CSpriteSequence_428ad0
AM_THISCALL uint32_t CSpriteSequence_428ad0(struct CSpriteSequence * arg_1, uint8_t arg_2);
#undef thunk_CPtrArray_Destructor_428af0
uint32_t thunk_CPtrArray_Destructor_428af0(void);
#undef Obj4a0c38_ScalarDeletingDestructor
AM_THISCALL uint32_t Obj4a0c38_ScalarDeletingDestructor(uint32_t arg_1, uint8_t arg_2);
#undef CSpriteSequenceMember_ScalarDeletingDestructor
AM_THISCALL uint32_t CSpriteSequenceMember_ScalarDeletingDestructor(uint32_t arg_1, uint8_t arg_2);
#undef Mem_ZeroDwords
AM_STDCALL uint32_t Mem_ZeroDwords(void * arg_1, int32_t arg_2);
#undef CSpriteCatalog_SetupSlotsFromTable_Forward_4293f0
AM_FASTCALL uint32_t CSpriteCatalog_SetupSlotsFromTable_Forward_4293f0(uint32_t arg_1, uint32_t arg_2);
#undef thunk_AfxTryCleanup_429520
uint32_t thunk_AfxTryCleanup_429520(void);
#undef Forward_fn_429540_429530
uint32_t Forward_fn_429540_429530(void);
#undef Get_g_4e3aa4_Then_Set_g_507f00_429540
uint32_t Get_g_4e3aa4_Then_Set_g_507f00_429540(void);
#undef thunk_DebugBreak
uint32_t thunk_DebugBreak(void);
#undef Reset_429560
uint32_t Reset_429560(void);
#undef ReturnConst_0_4295c0
uint32_t ReturnConst_0_4295c0(void);
#undef GameState_IfSubState1Every0x4a_4295d0
uint32_t GameState_IfSubState1Every0x4a_4295d0(void);
#undef Obj_AllocField0xe0IfNeededAndCall4300c0_4296f0
AM_THISCALL uint32_t Obj_AllocField0xe0IfNeededAndCall4300c0_4296f0(int32_t arg_1);
#undef Forward_Obj4490d0_UpdateTargetAngle_IfWordField0x1cNonzero_429740
AM_THISCALL uint32_t Forward_Obj4490d0_UpdateTargetAngle_IfWordField0x1cNonzero_429740(int32_t arg_1);
#undef Map_ZeroIfAny3x3BlockPasses_429750
AM_THISCALL uint32_t Map_ZeroIfAny3x3BlockPasses_429750(uint32_t arg_1);
#undef Map_AnyCellIn3x3BlockPasses
AM_THISCALL uint32_t Map_AnyCellIn3x3BlockPasses(uint32_t arg_1);
#undef Rec4e30ec_FindPosition_42a1c0
AM_THISCALL uint32_t Rec4e30ec_FindPosition_42a1c0(int32_t arg_1);
#undef fn_42a220
uint32_t fn_42a220(void);
#undef Map_IsCellAtLeast0fOrVehicleBlocked
AM_THISCALL uint32_t Map_IsCellAtLeast0fOrVehicleBlocked(int32_t self_);
#undef Grid_IsIndexInEdgeMargin
AM_THISCALL uint32_t Grid_IsIndexInEdgeMargin(uint32_t arg_1);
#undef Map_SetBitsFromEightDirectionStepCounts
AM_THISCALL uint32_t Map_SetBitsFromEightDirectionStepCounts(int32_t arg_1);
#undef Map_CountStepsLeftUntilCellTest
AM_THISCALL int32_t Map_CountStepsLeftUntilCellTest(uint32_t arg_1);
#undef Map_CountStepsRightUntilCellTest
AM_THISCALL int32_t Map_CountStepsRightUntilCellTest(uint32_t arg_1);
#undef Map_CountStepsDownUntilCellTest
AM_THISCALL int32_t Map_CountStepsDownUntilCellTest(uint32_t arg_1);
#undef Map_CountStepsUpUntilCellTest
AM_THISCALL int32_t Map_CountStepsUpUntilCellTest(uint32_t arg_1);
#undef Map_CountStepsUpLeftUntilCellTest
AM_THISCALL int32_t Map_CountStepsUpLeftUntilCellTest(uint32_t arg_1);
#undef Map_CountStepsUpRightUntilCellTest
AM_THISCALL int32_t Map_CountStepsUpRightUntilCellTest(uint32_t arg_1);
#undef Map_CountStepsDownLeftUntilCellTest
AM_THISCALL int32_t Map_CountStepsDownLeftUntilCellTest(uint32_t arg_1);
#undef Map_CountStepsDownRightUntilCellTest
AM_THISCALL int32_t Map_CountStepsDownRightUntilCellTest(uint32_t arg_1);
#undef Map_AllocCellBuffers
uint32_t Map_AllocCellBuffers(void);
#undef Map_AllocFourZeroedCellBuffers
uint32_t Map_AllocFourZeroedCellBuffers(void);
#undef Map_InitCellGridState
uint32_t Map_InitCellGridState(void);
#undef Map_InitNeighbourOffsetTables
uint32_t Map_InitNeighbourOffsetTables(void);
#undef Map_FillBorderMarginCellsWith7f
uint32_t Map_FillBorderMarginCellsWith7f(void);
#undef RemoveEqualStepRun_42b670
void __fastcall RemoveEqualStepRun_42b670(uint32_t arg_1, void *arg_2);
#undef Grid_ReturnSelfIfUnblocked_42b710
AM_THISCALL uint32_t Grid_ReturnSelfIfUnblocked_42b710(uint32_t self_);
#undef Map60c2e4_SetIfBuffersAllocated
uint32_t Map60c2e4_SetIfBuffersAllocated(void);
#undef Map_ApproxDistanceCells
AM_FASTCALL int32_t Map_ApproxDistanceCells(uint32_t arg_1, uint32_t arg_2);
#undef Grid608434_SetBit_42c330
AM_FASTCALL uint32_t Grid608434_SetBit_42c330(int32_t arg_1, int32_t arg_2);
#undef Set6083d0AndMask608438ByFlags_42c370
AM_FASTCALL uint32_t Set6083d0AndMask608438ByFlags_42c370(uint32_t arg_1, int32_t arg_2);
#undef Grid_IsIndexInMargin_42c3f0
AM_THISCALL uint32_t Grid_IsIndexInMargin_42c3f0(uint32_t arg_1);
#undef Grid608424_OrBitIntoIndexAnd8Neighbours
AM_FASTCALL uint32_t Grid608424_OrBitIntoIndexAnd8Neighbours(int32_t arg_1, int32_t arg_2);
#undef Map608424_UpdateCellAndNeighbours
AM_THISCALL uint32_t Map608424_UpdateCellAndNeighbours(uint32_t arg_1);
#undef Map608424_SetCellToOrOfNineNeighbourhoodValues
AM_THISCALL uint32_t Map608424_SetCellToOrOfNineNeighbourhoodValues(int32_t arg_1);
#undef Nop_Ret4_42ca40
AM_STDCALL uint32_t Nop_Ret4_42ca40(uint32_t arg_1);
#undef Map_AreCellsAdjacent
AM_FASTCALL uint32_t Map_AreCellsAdjacent(uint32_t arg_1, uint32_t arg_2);
#undef Flag_PowerOfTwoToIndex
AM_THISCALL uint32_t Flag_PowerOfTwoToIndex(int32_t arg_1);
#undef ObjList_CompareDrawOrder
AM_FASTCALL int32_t ObjList_CompareDrawOrder(struct ObjE4 *a1, struct ObjE4 *a2);
#undef ObjList_InsertSortedByDrawOrder
AM_FASTCALL uint32_t ObjList_InsertSortedByDrawOrder(int32_t node, void *list_head_ptr);
#undef DList_UnlinkNode
AM_FASTCALL uint32_t DList_UnlinkNode(int32_t arg_1, void * arg_2);
#undef Nop_42e3d0
uint32_t Nop_42e3d0(void);
#undef DDraw_WithLockedBackSurface_42e460
uint32_t DDraw_WithLockedBackSurface_42e460(void);
#undef UnlockSurface_42ec80
uint32_t UnlockSurface_42ec80(void);
#undef Grid_ResizeAndClearCells
AM_FASTCALL uint32_t Grid_ResizeAndClearCells(void *arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4);
#undef Array2d_ZeroEntriesFreeAndReset
AM_THISCALL uint32_t Array2d_ZeroEntriesFreeAndReset(void * arg_1);
#undef List60da68_Reset
uint32_t List60da68_Reset(void);
#undef Grid_ChainHitsAtPoint_42fce0
AM_THISCALL uint32_t Grid_ChainHitsAtPoint_42fce0(uint32_t arg_1);
#undef Map_CellIndexIfTable608434Bit8Set_430010
AM_THISCALL uint32_t Map_CellIndexIfTable608434Bit8Set_430010(uint32_t arg_1);
#undef Obj_AllocField0xe0Rec1e4AndInit_430040
AM_THISCALL uint32_t Obj_AllocField0xe0Rec1e4AndInit_430040(void *self_);
#undef Obj_IsDistanceWithinSlotMax_430700
AM_THISCALL uint32_t Obj_IsDistanceWithinSlotMax_430700(int32_t arg_1);
#undef Obj_IsDistanceWithinSlotMaxB_431030
AM_THISCALL uint32_t Obj_IsDistanceWithinSlotMaxB_431030(int32_t arg_1);
#undef ObjHead_FindNearRec_4310b0
AM_THISCALL uint32_t ObjHead_FindNearRec_4310b0(int32_t arg_1);
#undef fn_431740
uint32_t fn_431740(void);
#undef Nop_Ret16_431850
AM_STDCALL uint32_t Nop_Ret16_431850(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef Grid_ProcessHits_431b30
AM_THISCALL uint32_t Grid_ProcessHits_431b30(uint32_t self_);
#undef LinkedRing_CheckFlags70_432010
AM_FASTCALL uint32_t LinkedRing_CheckFlags70_432010(int32_t arg_1, uint32_t arg_2);
#undef Guid_ToBracedWideString
AM_FASTCALL uint32_t Guid_ToBracedWideString(int32_t arg_1, void * arg_2);
#undef Guid_IsEqual
AM_FASTCALL uint32_t Guid_IsEqual(void * arg_1, void * arg_2);
#undef Str_HexDigitValue
AM_THISCALL int32_t Str_HexDigitValue(char * arg_1);
#undef Guid_ParseBracedString
AM_FASTCALL uint32_t Guid_ParseBracedString(uint32_t arg_1, void * arg_2);
#undef wrap_WideCharToMultiByte
AM_FASTCALL uint32_t wrap_WideCharToMultiByte(char * arg_1, void * arg_2, int32_t arg_3);
#undef wrap_MultiByteToWideChar
AM_FASTCALL uint32_t wrap_MultiByteToWideChar(void * arg_1, char * arg_2, int32_t arg_3);
#undef GetRandomInRange_432450
AM_FASTCALL int32_t GetRandomInRange_432450(int32_t arg_1, int32_t arg_2);
#undef Rand_DoubleInRange
AM_STDCALL double Rand_DoubleInRange(double arg_1, double arg_2);
#undef Math_ApproxDistanceShortPoints
AM_FASTCALL int32_t Math_ApproxDistanceShortPoints(void * arg_1, void * arg_2);
#undef fn_432740
uint32_t fn_432740(void);
#undef Net_CreateMutex
AM_THISCALL uint32_t Net_CreateMutex(void * arg_1);
#undef Net_QueueAppend_4327a0
AM_FASTCALL uint32_t Net_QueueAppend_4327a0(struct NetQueue *queue, struct NetQueueNode *node);
#undef Obj_GetField4Field14OrZero_4327e0
AM_THISCALL uint32_t Obj_GetField4Field14OrZero_4327e0(struct NetQueue *queue);
#undef Net_MoveAllToQueue6101d0
AM_THISCALL uint32_t Net_MoveAllToQueue6101d0(uint32_t arg_1);
#undef Net_SetOrClearNodeFlagsById
AM_FASTCALL int32_t Net_SetOrClearNodeFlagsById(void * arg_1, int32_t arg_2, int32_t arg_3, uint32_t arg_4);
#undef Net_Queue_CopyNodeDataById
AM_FASTCALL uint32_t Net_Queue_CopyNodeDataById(void * arg_1, int32_t arg_2, void * arg_3);
#undef NodeList_TakeNodeMatchingMask67b480
AM_FASTCALL uint32_t NodeList_TakeNodeMatchingMask67b480(void * arg_1, void * arg_2);
#undef MutexList_RemoveNode
void AM_FASTCALL MutexList_RemoveNode(struct NetQueue *arg_1, struct NetQueueNode *arg_2);
#undef thunk_GetTickCount_432b40
uint32_t thunk_GetTickCount_432b40(void);
#undef GetTickCount_Add_432b50
int32_t GetTickCount_Add_432b50(void);
#undef fn_433140
uint32_t fn_433140(void);
#undef Net_ReceiveThread
uint32_t Net_ReceiveThread(void);
#undef Handle_Close
AM_THISCALL uint32_t Handle_Close(void * arg_1);
#undef Net_StartReceiveThread
uint32_t Net_StartReceiveThread(void);
#undef Obj_SetGlobalFlagIfMatch_4337d0
AM_THISCALL uint32_t Obj_SetGlobalFlagIfMatch_4337d0(int32_t arg_1);
#undef Net_ProcessQueue
uint32_t Net_ProcessQueue(void);
#undef Buf_XorChecksumDwords
AM_THISCALL uint32_t Buf_XorChecksumDwords(void * arg_1);
#undef LoadAndFormatString
AM_THISCALL uint32_t LoadAndFormatString(uint32_t arg_1);
#undef wrap_PostMessageA_4338e0
uint32_t wrap_PostMessageA_4338e0(void);
#undef Net_ResetTable674268Entry
AM_THISCALL uint32_t Net_ResetTable674268Entry(int32_t arg_1);
#undef Table674268_AddEntry
AM_THISCALL uint32_t Table674268_AddEntry(int32_t arg_1);
#undef Table674268_FindEntryByLocalId
int32_t Table674268_FindEntryByLocalId(void);
#undef Net_LookupEntryValueByFirstDword
AM_THISCALL uint32_t Net_LookupEntryValueByFirstDword(uint32_t arg_1);
#undef Net_GetTable674268EntryDword18
AM_THISCALL uint32_t Net_GetTable674268EntryDword18(uint32_t arg_1);
#undef Table674268_ResetActiveEntries_433da0
uint32_t Table674268_ResetActiveEntries_433da0(void);
#undef Net_RemoveRecordByKey
AM_FASTCALL uint32_t Net_RemoveRecordByKey(int32_t arg_1, int32_t arg_2);
#undef Net_AverageEntry674268Samples
AM_THISCALL int32_t Net_AverageEntry674268Samples(uint32_t arg_1);
#undef Net_SendDueQueueEntries
uint32_t Net_SendDueQueueEntries(void);
#undef fn_434250
uint32_t fn_434250(void);
#undef FormatStringAndSetState3Once_434260
uint32_t FormatStringAndSetState3Once_434260(void);
#undef SetDwordAt0x420IndexedMod0x78To1_434290
AM_FASTCALL uint32_t SetDwordAt0x420IndexedMod0x78To1_434290(int32_t *arg_1, uint32_t arg_2);
#undef ClearDwordAt0x420IndexedMod0x78_4342b0
AM_FASTCALL uint32_t ClearDwordAt0x420IndexedMod0x78_4342b0(int32_t arg_1, uint32_t arg_2);
#undef Net_SetOneAndReturnQuotient_4342f0
AM_FASTCALL uint32_t Net_SetOneAndReturnQuotient_4342f0(uint32_t *arg_1, uint32_t arg_2);
#undef NetMsg_SendSubtype0
AM_THISCALL uint32_t NetMsg_SendSubtype0(void * arg_1);
#undef NetMsg_SendType10Subtype11
AM_THISCALL uint32_t NetMsg_SendType10Subtype11(void * arg_1);
#undef NetMsg_SendSubtype2
AM_THISCALL uint32_t NetMsg_SendSubtype2(void * arg_1);
#undef NetMsg_SendSubtype13h
AM_THISCALL void NetMsg_SendSubtype13h(struct Vehicle *self);
#undef NetMsg_DispatchOnSubtypeWord
AM_THISCALL uint32_t NetMsg_DispatchOnSubtypeWord(int32_t arg_1);
#undef NetMsg_HandleItemDeploy_4345c0
AM_THISCALL uint32_t NetMsg_HandleItemDeploy_4345c0(int32_t arg_1);
#undef NetMsg_RecvSubtype2
AM_THISCALL uint32_t NetMsg_RecvSubtype2(uint32_t arg_1);
#undef NetMsg_RecvSubtype13h
AM_THISCALL uint32_t NetMsg_RecvSubtype13h(uint32_t arg_1);
#undef Nop_434870
uint32_t Nop_434870(void);
#undef Nop_434880
uint32_t Nop_434880(void);
#undef Nop_434890
uint32_t Nop_434890(void);
#undef Explosions_Init
uint32_t Explosions_Init(void);
#undef ReleaseSpriteCatalog_434900
uint32_t ReleaseSpriteCatalog_434900(void);
#undef ObjE4Table67b498_ClearAndCreateAll_434930
void ObjE4Table67b498_ClearAndCreateAll_434930(void);
#undef Table67b498_FreeAllEntryBuffers
uint32_t Table67b498_FreeAllEntryBuffers(void);
#undef Nop_4349a0
uint32_t Nop_4349a0(void);
#undef Noop_434a40
uint32_t Noop_434a40(void);
#undef ObjE4Array67b498_UpdateActiveEntries
uint32_t ObjE4Array67b498_UpdateActiveEntries(void);
#undef ArmyItem_FreeObjE4AtField68
AM_THISCALL uint32_t ArmyItem_FreeObjE4AtField68(int32_t arg_1);
#undef Display_SetPixelIfInRect4e2fd4
AM_FASTCALL uint32_t Display_SetPixelIfInRect4e2fd4(uint16_t arg_1, uint16_t arg_2);
#undef fn_4359c0
AM_FASTCALL uint32_t fn_4359c0(void * arg_1, int32_t arg_2);
#undef Army_UpdateRec435220EntriesByKind_436e50
AM_THISCALL uint32_t Army_UpdateRec435220EntriesByKind_436e50(int32_t arg_1);
#undef Obj_SetField0x84_436ee0
AM_FASTCALL uint32_t Obj_SetField0x84_436ee0(int32_t arg_1, uint32_t arg_2);
#undef ArmyItem_4370c0
AM_FASTCALL uint32_t ArmyItem_4370c0(struct ArmyItem * arg_1, uint32_t arg_2, uint32_t arg_3);
#undef Net_SendMsgType0xf
AM_THISCALL uint32_t Net_SendMsgType0xf(void * arg_1);
#undef Net_SendMsgType0x10
AM_THISCALL uint32_t Net_SendMsgType0x10(void * arg_1);
#undef Msg_HandleTypes1_0xF_0x10_437210
AM_THISCALL uint32_t Msg_HandleTypes1_0xF_0x10_437210(struct ObjectMsg * arg_1);
#undef Deploy_4372f0
AM_THISCALL uint32_t Deploy_4372f0(struct ObjectMsg *self_, uint32_t a2);
#undef ArmyItem_DeployUnit_437320
AM_THISCALL uint32_t ArmyItem_DeployUnit_437320(struct ObjectMsg * arg_1);
#undef Net_SendMsgType6
AM_FASTCALL uint32_t Net_SendMsgType6(void * arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, int32_t arg_5);
#undef Net_SendMsgType7
AM_THISCALL uint32_t Net_SendMsgType7(void * arg_1);
#undef Net_AppendMsgType0x14Array218Entry_437640
AM_THISCALL uint32_t Net_AppendMsgType0x14Array218Entry_437640(void * arg_1);
#undef FindRecordThenDispatchOnShort2_4376d0
AM_THISCALL uint32_t FindRecordThenDispatchOnShort2_4376d0(struct ObjectMsg * arg_1);
#undef fn_4377b0
AM_THISCALL uint32_t fn_4377b0(int32_t arg_1);
#undef Queue_RemoveFirstDwordShiftDown
AM_THISCALL uint32_t Queue_RemoveFirstDwordShiftDown(int32_t arg_1, uint32_t arg_2);
#undef SetThis4To1ThisCFromG4e3aa4This10To0_437b50
AM_THISCALL uint32_t SetThis4To1ThisCFromG4e3aa4This10To0_437b50(int32_t arg_1);
#undef Obj_DrawClippedPathLines
AM_FASTCALL uint32_t Obj_DrawClippedPathLines(int32_t arg_1, void * arg_2, uint32_t arg_3, uint32_t arg_4);
#undef SetPoint16IfDifferent_437c80
AM_THISCALL uint32_t SetPoint16IfDifferent_437c80(void * arg_1, uint32_t arg_2);
#undef Point16_AreEqual
AM_STDCALL uint32_t Point16_AreEqual(uint32_t arg_1, uint32_t arg_2);
#undef Net_AppendMsgType0xa_438120
AM_FASTCALL uint32_t Net_AppendMsgType0xa_438120(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
#undef fn_4381f0
uint32_t fn_4381f0(void);
#undef fn_438200
uint32_t fn_438200(void);
#undef ArmyItem_SetWordField0x8_4382e0
AM_FASTCALL uint32_t ArmyItem_SetWordField0x8_4382e0(struct ObjE4 *arg_1, uint16_t arg_2);
#undef fn_438490
uint32_t fn_438490(void);
#undef ObjId_FindRecord
AM_THISCALL uint32_t ObjId_FindRecord(uint32_t arg_1);
#undef NetMsg_FindRecordAndDispatch_438580
AM_THISCALL uint32_t NetMsg_FindRecordAndDispatch_438580(int32_t arg_1);
#undef Palette_FormatBmpName
uint32_t Palette_FormatBmpName(void);
#undef Obj691960_ReleaseImageAndFree
AM_THISCALL uint32_t Obj691960_ReleaseImageAndFree(void * arg_1);
#undef BackSurface_FillRect_438b00
AM_THISCALL uint32_t BackSurface_FillRect_438b00(uint32_t arg_1);
#undef Obj_CallBltToPrimaryWithField5e_438fa0
AM_THISCALL uint32_t Obj_CallBltToPrimaryWithField5e_438fa0(struct MapView *self_);
#undef Point_ConvertToShortsInMapBounds_4393f0
AM_FASTCALL uint32_t Point_ConvertToShortsInMapBounds_4393f0(struct MapView *param1, void *param2, void *param3);
#undef Obj691960_ClearEntriesForArmy
AM_THISCALL uint32_t Obj691960_ClearEntriesForArmy(int32_t arg_1);
#undef Obj691960_AddEntryIfAbsent
AM_THISCALL uint32_t Obj691960_AddEntryIfAbsent(void * arg_1);
#undef BlitAndTextSound_439570
uint32_t BlitAndTextSound_439570(void);
#undef Obj4395b0_Create
AM_THISCALL int32_t Obj4395b0_Create(int32_t self_);
#undef ObjId_ResolveByTypeNibble
AM_THISCALL uint32_t ObjId_ResolveByTypeNibble(int32_t self_);
#undef Obj_ClearByte26_UpdateIfBits22to25Eq5Else447c30
AM_THISCALL uint32_t Obj_ClearByte26_UpdateIfBits22to25Eq5Else447c30(void * arg_1);
#undef Fire_ProcessOrStoreTargetRange_43a1d0
AM_FASTCALL uint32_t Fire_ProcessOrStoreTargetRange_43a1d0(void * arg_1, uint32_t arg_2);
#undef Fire_ProcessOrStoreTargetRange_43a220
AM_FASTCALL uint32_t Fire_ProcessOrStoreTargetRange_43a220(void * arg_1, uint32_t arg_2);
#undef Code_Map0B0C0DAtLeastArg2_43a270
AM_FASTCALL uint32_t Code_Map0B0C0DAtLeastArg2_43a270(uint32_t arg_1, int16_t arg_2);
#undef Obj_IsField14In8To10_43a290
AM_THISCALL uint32_t Obj_IsField14In8To10_43a290(int32_t arg_1);
#undef Code_Map0B0C0D
AM_THISCALL uint32_t Code_Map0B0C0D(int32_t arg_1);
#undef Grid691a00_Init
uint32_t Grid691a00_Init(void);
#undef Nop_43a3c0
uint32_t Nop_43a3c0(void);
#undef Grid691a00_AllocCells
AM_FASTCALL uint32_t Grid691a00_AllocCells(int32_t arg_1, int32_t arg_2);
#undef Lists691968_TickDownByte138
uint32_t Lists691968_TickDownByte138(void);
#undef DList_UnlinkAndFreeNode
AM_THISCALL uint32_t DList_UnlinkAndFreeNode(int32_t arg_1);
#undef List_FindNodeByDataDword
AM_FASTCALL void * List_FindNodeByDataDword(void * arg_1, void * arg_2, int32_t arg_3);
#undef Grid6919f8_PointToCellIndex
AM_STDCALL int32_t Grid6919f8_PointToCellIndex(uint32_t arg_1);
#undef fn_43acf0
AM_THISCALL int32_t fn_43acf0(int32_t arg_1);
#undef fn_43ad10
AM_THISCALL int32_t fn_43ad10(int32_t arg_1);
#undef Obj_ListContainsPtr
AM_FASTCALL uint32_t Obj_ListContainsPtr(int32_t arg_1, int32_t arg_2);
#undef Table691980_ContainsEntryWithSameDataDword
AM_FASTCALL uint32_t Table691980_ContainsEntryWithSameDataDword(int32_t arg_1, int32_t arg_2);
#undef Grid691a00_CellHasNodeWithSameKey
AM_FASTCALL uint32_t Grid691a00_CellHasNodeWithSameKey(int32_t arg_1, int32_t arg_2);
#undef Obj_GetField0xcPtr4OrG4e3aa4_43af90
AM_THISCALL uint32_t Obj_GetField0xcPtr4OrG4e3aa4_43af90(int32_t arg_1);
#undef Obj43b480_GetWordField0x8OfField0xc_IfField0x4In1To6_43afb0
AM_THISCALL int32_t Obj43b480_GetWordField0x8OfField0xc_IfField0x4In1To6_43afb0(int32_t arg_1);
#undef fn_43afd0
AM_THISCALL uint32_t fn_43afd0(int32_t arg_1);
#undef Obj_GetField0cOfPtr10_OrZero
AM_THISCALL uint32_t Obj_GetField0cOfPtr10_OrZero(int32_t self_);
#undef GetDword10IfNonNull_43b000
AM_THISCALL uint32_t GetDword10IfNonNull_43b000(int32_t arg_1);
#undef Obj43b480_JumpTableOnField0x4_43b020
AM_THISCALL uint32_t Obj43b480_JumpTableOnField0x4_43b020(int32_t arg_1);
#undef Obj_HasAllFlagBits
AM_FASTCALL uint32_t Obj_HasAllFlagBits(struct CObArray *arg_1, uint32_t arg_2);
#undef fn_43b150
uint32_t fn_43b150(void);
#undef fn_43b160
uint32_t fn_43b160(void);
#undef fn_43b170
uint32_t fn_43b170(void);
#undef fn_43b180
uint32_t fn_43b180(void);
#undef Map_CellIndexFromPixelCoords
AM_FASTCALL int32_t Map_CellIndexFromPixelCoords(int32_t arg_1, int32_t arg_2);
#undef Map_ColorFillSquareAtCell
AM_THISCALL uint32_t Map_ColorFillSquareAtCell(uint32_t arg_1);
#undef DDraw_FillWhiteMarkerAtPoint
AM_FASTCALL uint32_t DDraw_FillWhiteMarkerAtPoint(int16_t arg_1, int16_t arg_2);
#undef DrawBoxAtPoint_43b270
AM_STDCALL uint32_t DrawBoxAtPoint_43b270(uint32_t arg_1);
#undef Table4e3564_IsByteAtLeast696840
AM_THISCALL uint32_t Table4e3564_IsByteAtLeast696840(int32_t arg_1);
#undef Buf6968ac_AllocZeroed
uint32_t Buf6968ac_AllocZeroed(void);
#undef ObjHead_Init_43b4f0
AM_FASTCALL uint32_t ObjHead_Init_43b4f0(uint32_t arg_1, void * arg_2, int32_t arg_3);
#undef ArmyItem_43b660
AM_THISCALL uint32_t ArmyItem_43b660(struct ArmyItem * arg_1);
#undef ArmyItem_43b6c0
AM_THISCALL uint32_t ArmyItem_43b6c0(struct ArmyItem * arg_1);
#undef Obj_GetId_43b780
AM_THISCALL uint32_t Obj_GetId_43b780(struct ArmyItem *self_);
#undef ArmyItem_ClearObj43b480_43b810
AM_THISCALL uint32_t ArmyItem_ClearObj43b480_43b810(struct ArmyItem *self_);
#undef Obj43b480_SetModeFromCellCrossProductOrField8_43b8a0
AM_FASTCALL uint32_t Obj43b480_SetModeFromCellCrossProductOrField8_43b8a0(int32_t arg_1, int32_t arg_2, int32_t arg_3);
#undef Round_ThisDownToShiftIfPointsFar_43b9b0
AM_THISCALL uint32_t Round_ThisDownToShiftIfPointsFar_43b9b0(uint32_t self_, uint32_t a2, uint32_t a3);
#undef Obj43b480_ClearField2b4AfterTimeoutElseSetMode_43bdd0
AM_THISCALL uint32_t Obj43b480_ClearField2b4AfterTimeoutElseSetMode_43bdd0(int32_t arg_1);
#undef Obj_FreeMember26c_IfSet
AM_THISCALL uint32_t Obj_FreeMember26c_IfSet(struct Trooper * arg_1);
#undef Bufs6968ac_6968b0_FreeAll
uint32_t Bufs6968ac_6968b0_FreeAll(void);
#undef Obj43b480_SetField6C_43d480
AM_FASTCALL uint32_t Obj43b480_SetField6C_43d480(struct Trooper * arg_1, uint32_t arg_2);
#undef Map_UpdateBestCellByApproxDistance_43d510
AM_THISCALL uint32_t Map_UpdateBestCellByApproxDistance_43d510(uint32_t arg_1);
#undef Obj43b480_CreateLinkedObj446190_43d570
AM_FASTCALL uint32_t Obj43b480_CreateLinkedObj446190_43d570(struct Trooper * arg_1, uint32_t arg_2);
#undef Obj_SetWrapped256Field74
AM_FASTCALL uint32_t Obj_SetWrapped256Field74(int32_t arg_1, int32_t arg_2);
#undef Ptr6968b0_FreeAndClear
uint32_t Ptr6968b0_FreeAndClear(void);
#undef Globals6969e0_Init
uint32_t Globals6969e0_Init(void);
#undef Global6969e0_Zero_43e650
uint32_t Global6969e0_Zero_43e650(void);
#undef Globals6969e0_Clear
uint32_t Globals6969e0_Clear(void);
#undef Anim_StopTriangleWave_43e760
uint32_t Anim_StopTriangleWave_43e760(void);
#undef Anim_TriangleWavePercentGuarded_43e780
uint32_t Anim_TriangleWavePercentGuarded_43e780(void);
#undef Obj_GetSlotIndexByKindAndType_43e790
AM_THISCALL uint32_t Obj_GetSlotIndexByKindAndType_43e790(void * arg_1);
#undef ArmyItems_Collect_43e840
AM_THISCALL int32_t ArmyItems_Collect_43e840(int32_t arg_1);
#undef DeployUnitAndSend_43ea30
AM_FASTCALL uint32_t DeployUnitAndSend_43ea30(void * arg_1, uint32_t arg_2);
#undef Set_g_696eb4_43ea90
uint32_t Set_g_696eb4_43ea90(void);
#undef fn_43eca0
uint32_t fn_43eca0(void);
#undef fn_43ecb0
uint32_t fn_43ecb0(void);
#undef Cursor_SelectSlotAndDrawImage_43ed90
uint32_t Cursor_SelectSlotAndDrawImage_43ed90(void);
#undef Obj_Table50504cToTable50504eTriangleWaveMix_43eef0
AM_THISCALL int32_t Obj_Table50504cToTable50504eTriangleWaveMix_43eef0(int32_t arg_1);
#undef MousePoint_AddDeltaClamped
AM_FASTCALL uint32_t MousePoint_AddDeltaClamped(uint32_t arg_1, uint32_t arg_2);
#undef Viewport_SetCenterFromObj_UpdateRect2E0_43f3e0
AM_THISCALL uint32_t Viewport_SetCenterFromObj_UpdateRect2E0_43f3e0(uint32_t arg_1);
#undef Math_CircularAbsDiff256
AM_FASTCALL int32_t Math_CircularAbsDiff256(int32_t arg_1, int32_t arg_2);
#undef ObjSlots_SelectSlot_43f610
AM_FASTCALL uint32_t ObjSlots_SelectSlot_43f610(int32_t arg_1, uint32_t arg_2);
#undef Globals696eb4_ResetIfSubState1
uint32_t Globals696eb4_ResetIfSubState1(void);
#undef ObjSlots_MoveG6968b8ToFirstFreeSlotAndSelectSlot0_43f670
uint32_t ObjSlots_MoveG6968b8ToFirstFreeSlotAndSelectSlot0_43f670(void);
#undef Control_Scroll_Toggle_43f6c0
AM_THISCALL uint32_t Control_Scroll_Toggle_43f6c0(int32_t arg_1);
#undef Obj4b4188_CountMatchingSlots1to3
int32_t Obj4b4188_CountMatchingSlots1to3(void);
#undef Obj696eac_SubmitTextEntry
uint32_t Obj696eac_SubmitTextEntry(void);
#undef Obj696eac_ClearField180CallCMainFrame4089c0With0_43f8a0
uint32_t Obj696eac_ClearField180CallCMainFrame4089c0With0_43f8a0(void);
#undef Obj696eac_TextEntryExceedsLengthOrWidth_43fae0
uint32_t Obj696eac_TextEntryExceedsLengthOrWidth_43fae0(void);
#undef Obj696eac_BlitImageAndEachFlaggedEntry_440210
AM_THISCALL uint32_t Obj696eac_BlitImageAndEachFlaggedEntry_440210(struct Dashboard *self_);
#undef Viewport_AddOffsetToPoint_4407b0
AM_STDCALL uint32_t Viewport_AddOffsetToPoint_4407b0(int16_t arg_1, int32_t arg_2);
#undef HandlerTable4d0090_LButtonDown_440800
AM_STDCALL uint32_t HandlerTable4d0090_LButtonDown_440800(uint32_t arg_1, int32_t arg_2);
#undef HandlerTable4d0090_LButtonUp_Empty_440a20
AM_STDCALL uint32_t HandlerTable4d0090_LButtonUp_Empty_440a20(uint32_t arg_1, uint32_t arg_2);
#undef AttackNow_DispatchToSelectedRecord
uint32_t AttackNow_DispatchToSelectedRecord(void);
#undef Input_DispatchShiftFlag_440ab0
AM_THISCALL uint32_t Input_DispatchShiftFlag_440ab0(uint32_t arg_1);
#undef Input_DispatchShiftFlag_440b20
AM_THISCALL uint32_t Input_DispatchShiftFlag_440b20(uint32_t arg_1);
#undef Follow_OnKey
uint32_t Follow_OnKey(void);
#undef Attack_RandText_440be0
AM_THISCALL uint32_t Attack_RandText_440be0(int32_t arg_1);
#undef DefendNow_AddTextAndSelectSlot_440c70
AM_THISCALL uint32_t DefendNow_AddTextAndSelectSlot_440c70(int32_t arg_1);
#undef Sarge_FollowIfActive_440d00
uint32_t Sarge_FollowIfActive_440d00(void);
#undef Army_AddTextSelectSlot_440d30
uint32_t Army_AddTextSelectSlot_440d30(void);
#undef AirStrike_AirSupportCheck_440dc0
uint32_t AirStrike_AirSupportCheck_440dc0(void);
#undef AirRecon_QueueEventAtCursor_440e50
AM_THISCALL uint32_t AirRecon_QueueEventAtCursor_440e50(uint32_t arg_1);
#undef Control_Scroll_Perform
uint32_t Control_Scroll_Perform(void);
#undef Control_ChatHandler
uint32_t Control_ChatHandler(void);
#undef Obj696eac_ToggleScrollAfterClear_440fc0
uint32_t Obj696eac_ToggleScrollAfterClear_440fc0(void);
#undef Dashboard_ActivateRegion_4411c0
AM_THISCALL uint32_t Dashboard_ActivateRegion_4411c0(uint32_t arg_1, uint32_t arg_2, int32_t arg_3);
#undef HandlerTable4d0090_RButtonUp_Empty_441290
AM_STDCALL uint32_t HandlerTable4d0090_RButtonUp_Empty_441290(uint32_t arg_1, uint32_t arg_2);
#undef Mem_AllocZeroedRowPointerTable
AM_FASTCALL uint32_t Mem_AllocZeroedRowPointerTable(int32_t arg_1, int32_t arg_2);
#undef Gfx_FillRectAndDrawWrappedText_4418a0
AM_THISCALL uint32_t Gfx_FillRectAndDrawWrappedText_4418a0(char * arg_1);
#undef Progress_DrawBar_441990
AM_FASTCALL uint32_t Progress_DrawBar_441990(int32_t arg_1, int32_t arg_2);
#undef fn_441a30
AM_THISCALL uint32_t fn_441a30(int32_t arg_1);
#undef Nop_441a40
uint32_t Nop_441a40(void);
#undef CallSetG69195cIfKind2Owner1_441ad0
AM_THISCALL uint32_t CallSetG69195cIfKind2Owner1_441ad0(int32_t arg_1, int32_t arg_2);
#undef ArmySelection_SetG69195c_441b10
AM_THISCALL uint32_t ArmySelection_SetG69195c_441b10(int32_t arg_1);
#undef ArmySelection_ResetG69195c_441b30
uint32_t ArmySelection_ResetG69195c_441b30(void);
#undef ArmySelection_SelectNextEligible
uint32_t ArmySelection_SelectNextEligible(void);
#undef Army_SelectWeaponSlot0_ClearGlobals6969e0
uint32_t Army_SelectWeaponSlot0_ClearGlobals6969e0(void);
#undef Army_SetCurrentWeaponAndClearGlobals6969e0_441b80
uint32_t Army_SetCurrentWeaponAndClearGlobals6969e0_441b80(void);
#undef Army_SetCurrentWeapon2_441bb0
uint32_t Army_SetCurrentWeapon2_441bb0(void);
#undef ObjSlots_ExchangeG6968b8WithSlot_441be0
AM_THISCALL uint32_t ObjSlots_ExchangeG6968b8WithSlot_441be0(int32_t arg_1);
#undef ObjSlots_SelectSlot0_441c40
uint32_t ObjSlots_SelectSlot0_441c40(void);
#undef ObjSlots_SelectSlot1_441c50
uint32_t ObjSlots_SelectSlot1_441c50(void);
#undef ObjSlots_ExchangeG6968b8WithSlot_441c60
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441c60(void);
#undef ObjSlots_SelectSlot3_441c70
uint32_t ObjSlots_SelectSlot3_441c70(void);
#undef ObjSlots_SelectSlot4_441c80
uint32_t ObjSlots_SelectSlot4_441c80(void);
#undef ObjSlots_ExchangeG6968b8WithSlot_441c90
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441c90(void);
#undef ObjSlots_ExchangeG6968b8WithSlot_441ca0
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441ca0(void);
#undef ObjSlots_ExchangeSlot7_441cb0
uint32_t ObjSlots_ExchangeSlot7_441cb0(void);
#undef ObjSlots_ExchangeG6968b8WithSlot_441cc0
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441cc0(void);
#undef ExchangeSlot9_441cd0
uint32_t ExchangeSlot9_441cd0(void);
#undef ObjSlots_ExchangeG6968b8WithSlot_441ce0
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441ce0(void);
#undef ObjSlots_SelectSlot0xb_441cf0
uint32_t ObjSlots_SelectSlot0xb_441cf0(void);
#undef ObjSlots_SelectSlot0xc_441d00
uint32_t ObjSlots_SelectSlot0xc_441d00(void);
#undef ObjSlots_ExchangeSlot0xd_441d10
uint32_t ObjSlots_ExchangeSlot0xd_441d10(void);
#undef ExchangeSlot14_441d20
uint32_t ExchangeSlot14_441d20(void);
#undef ObjSlots_SelectSlot0xf_441d30
uint32_t ObjSlots_SelectSlot0xf_441d30(void);
#undef ObjSlots_SelectSlot0x10_441d40
uint32_t ObjSlots_SelectSlot0x10_441d40(void);
#undef ObjSlots_ExchangeG6968b8WithSlot_441d50
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441d50(void);
#undef Nop_441d60
uint32_t Nop_441d60(void);
#undef SetOrClearBit_g_696ed4_441d70
AM_THISCALL uint32_t SetOrClearBit_g_696ed4_441d70(int32_t arg_1);
#undef SetOrClearBit_g_696ed4_441d90
AM_THISCALL uint32_t SetOrClearBit_g_696ed4_441d90(int32_t arg_1);
#undef SetOrClearBit8OfG696ed4ByEcx1_441db0
AM_THISCALL uint32_t SetOrClearBit8OfG696ed4ByEcx1_441db0(int32_t arg_1);
#undef Game_ResetFields34And98_441e50
uint32_t Game_ResetFields34And98_441e50(void);
#undef LoadObjects_DashboardSelectTablePair
uint32_t LoadObjects_DashboardSelectTablePair(void);
#undef ArmyItems_CollectInto696aa8_443760
uint32_t ArmyItems_CollectInto696aa8_443760(void);
#undef ClearByteG6968e0ReturnAddr_443770
AM_STDCALL uint32_t ClearByteG6968e0ReturnAddr_443770(uint32_t arg_1);
#undef Globals696eb4_ResetIfFlag4b8a88Set
uint32_t Globals696eb4_ResetIfFlag4b8a88Set(void);
#undef Brief_ReleaseImageAndLoad
AM_THISCALL uint32_t Brief_ReleaseImageAndLoad(uint32_t arg_1);
#undef Brief_LoadCurrentEntryImage
AM_THISCALL uint32_t Brief_LoadCurrentEntryImage(int32_t arg_1);
#undef Brief_LoadImage
AM_THISCALL uint32_t Brief_LoadImage(int32_t arg_1);
#undef Set_g_696ee4_Zero_443950
uint32_t Set_g_696ee4_Zero_443950(void);
#undef thunk_Obj696ef4_DeleteAndClear_443960
uint32_t thunk_Obj696ef4_DeleteAndClear_443960(void);
#undef Globals696ee4_SetFromArgAndTable4fe71c
AM_THISCALL uint32_t Globals696ee4_SetFromArgAndTable4fe71c(uint32_t arg_1);
#undef Get_g_696ee4_4439a0
uint32_t Get_g_696ee4_4439a0(void);
#undef Smack_OpenIfFileExists
AM_FASTCALL uint32_t Smack_OpenIfFileExists(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef Movie_SelectNextStateAfterPlayback
uint32_t Movie_SelectNextStateAfterPlayback(void);
#undef Obj696ef4_DeleteAndClear
uint32_t Obj696ef4_DeleteAndClear(void);
#undef Movie_BuildSmackFileName
AM_FASTCALL uint32_t Movie_BuildSmackFileName(char * arg_1, char * arg_2);
#undef Movie_OpenSmackLogo20
uint32_t Movie_OpenSmackLogo20(void);
#undef Game_SetState2_AfterDeletingMovieObject
uint32_t Game_SetState2_AfterDeletingMovieObject(void);
#undef Movie_OpenSmackIntro
uint32_t Movie_OpenSmackIntro(void);
#undef Movie_ExitPlaybackState_443d50
uint32_t Movie_ExitPlaybackState_443d50(void);
#undef Movie_OpenRandomOfThreeRecordSmacks
uint32_t Movie_OpenRandomOfThreeRecordSmacks(void);
#undef Movie_EndRestoreHandlersAndSelectState
uint32_t Movie_EndRestoreHandlersAndSelectState(void);
#undef Credits_OpenSmackMovie
uint32_t Credits_OpenSmackMovie(void);
#undef Obj696ef4_DeleteOnReturnOrEscapeKey
AM_FASTCALL uint32_t Obj696ef4_DeleteOnReturnOrEscapeKey(int32_t arg_1, int32_t arg_2);
#undef fn_444070
AM_FASTCALL uint32_t fn_444070(int32_t arg_1, int32_t arg_2);
#undef File_ReadWordOrZero
AM_THISCALL uint32_t File_ReadWordOrZero(uint32_t arg_1);
#undef Bitmap_LoadDibResource
AM_FASTCALL uint32_t Bitmap_LoadDibResource(void * arg_1, struct BitmapInfo256 * arg_2);
#undef Bitmap_LoadFromFileName
AM_FASTCALL uint32_t Bitmap_LoadFromFileName(uint32_t arg_1, uint32_t arg_2);
#undef LoadRunLengthMaskToThis30_444650
AM_FASTCALL uint32_t LoadRunLengthMaskToThis30_444650(int32_t arg_1, uint32_t arg_2);
#undef File_ReadFirst16Bytes
AM_FASTCALL uint32_t File_ReadFirst16Bytes(uint32_t arg_1, uint32_t arg_2);
#undef File_Exists
AM_THISCALL uint32_t File_Exists(char * arg_1);
#undef Objects_MakeKey
AM_FASTCALL int32_t Objects_MakeKey(int32_t arg_1, int32_t arg_2, int32_t arg_3);
#undef Objects_FindIndexByKey
AM_THISCALL int32_t Objects_FindIndexByKey(int32_t key);
#undef SetField19_4460e0
AM_FASTCALL uint32_t SetField19_4460e0(int32_t arg_1, uint32_t arg_2);
#undef Obj_ClearWeaponElapsedMs_446110
AM_THISCALL uint32_t Obj_ClearWeaponElapsedMs_446110(struct ObjE4 *self_);
#undef Obj_FreeField20Block
AM_THISCALL uint32_t Obj_FreeField20Block(int32_t arg_1);
#undef Obj_SendMsgType7ThenCall4463b0_446390
AM_THISCALL uint32_t Obj_SendMsgType7ThenCall4463b0_446390(uint32_t arg_1);
#undef Rec4e30ec_SetPosOfFirstFlag20RecAndDispatchOrQueue_4463e0
AM_FASTCALL uint32_t Rec4e30ec_SetPosOfFirstFlag20RecAndDispatchOrQueue_4463e0(void * arg_1, int32_t arg_2, int32_t arg_3);
#undef Obj_GetWordField0xcOfField0x20_IfBothNonNull_4466c0
AM_THISCALL int32_t Obj_GetWordField0xcOfField0x20_IfBothNonNull_4466c0(int32_t arg_1);
#undef ObjE4_SetCurrentImage_446700
AM_FASTCALL uint32_t ObjE4_SetCurrentImage_446700(int32_t arg_1, uint32_t arg_2);
#undef Vehicle_GetTypeName
AM_THISCALL uint32_t Vehicle_GetTypeName(int32_t arg_1);
#undef UnitType_Name
AM_THISCALL void * UnitType_Name(int32_t arg_1);
#undef TrooperType_Name
AM_THISCALL uint32_t TrooperType_Name(int32_t arg_1);
#undef GetWeaponString_446760
AM_THISCALL char * GetWeaponString_446760(uint32_t arg_1);
#undef Map_IsCellXYInBoundsAndNotBlocked_4469b0
AM_FASTCALL uint32_t Map_IsCellXYInBoundsAndNotBlocked_4469b0(int32_t arg_1, int32_t arg_2);
#undef ArmySub124_UpdateFields6c70ByTable4b83b0Entry8_4473a0
uint32_t ArmySub124_UpdateFields6c70ByTable4b83b0Entry8_4473a0(void);
#undef Army_SetFields6cAnd70IfField2d0Zero_447400
uint32_t Army_SetFields6cAnd70IfField2d0Zero_447400(void);
#undef ArmySub124_Init6c70IfField2d0Zero
uint32_t ArmySub124_Init6c70IfField2d0Zero(void);
#undef Obj_SetField68From6a547cBits_447480
AM_THISCALL uint32_t Obj_SetField68From6a547cBits_447480(struct Obj4490d0 * arg_1);
#undef ArmySub124_RunFrameUpdate_4479b0
uint32_t ArmySub124_RunFrameUpdate_4479b0(void);
#undef Obj4490d0_ReleaseAndNotify_448590
AM_THISCALL uint32_t Obj4490d0_ReleaseAndNotify_448590(struct Obj4490d0 * arg_1);
#undef Army_ClearField0x2d0AndFreeString_4486a0
AM_THISCALL uint32_t Army_ClearField0x2d0AndFreeString_4486a0(int32_t arg_1);
#undef Map_CellIfNotBlockedAndPointWeightBelow0f_448c80
AM_THISCALL uint32_t Map_CellIfNotBlockedAndPointWeightBelow0f_448c80(uint32_t arg_1);
#undef Army0Obj_GetWeaponSlotWord0c
AM_THISCALL int32_t Army0Obj_GetWeaponSlotWord0c(int32_t self_);
#undef GetArmy0_448da0
uint32_t GetArmy0_448da0(void);
#undef Army_CycleWeaponSlotUntilSet
AM_THISCALL uint32_t Army_CycleWeaponSlotUntilSet(struct Obj4490d0 *self_);
#undef ArmySub124_GetCurPercentOfMax
uint32_t ArmySub124_GetCurPercentOfMax(void);
#undef Army0_SetBytes42dTo42fTo3_448f60
uint32_t Army0_SetBytes42dTo42fTo3_448f60(void);
#undef Army_GetField0x42e_448f80
int32_t Army_GetField0x42e_448f80(void);
#undef Army_GetField_42d
int32_t Army_GetField_42d(void);
#undef Army0_GetField42f
int32_t Army0_GetField42f(void);
#undef Army_DecrementCounter_42e
AM_THISCALL int32_t Army_DecrementCounter_42e(uint32_t arg_1);
#undef Army_DecrementField_42d
AM_THISCALL int32_t Army_DecrementField_42d(uint32_t arg_1);
#undef Army_DecrementField_42f
AM_THISCALL int32_t Army_DecrementField_42f(uint32_t arg_1);
#undef Army_GetId16To21Minus1_449010
int32_t Army_GetId16To21Minus1_449010(void);
#undef Army_GetField128_449090
AM_THISCALL uint32_t Army_GetField128_449090(int32_t arg_1);
#undef Army_GetObj4490d0
AM_THISCALL struct Obj4490d0 * Army_GetObj4490d0(int32_t arg_1);
#undef Obj_ClassifyTypeToCategory
AM_THISCALL uint32_t Obj_ClassifyTypeToCategory(int32_t arg_1);
#undef Call_Obj_Free0x268And0x2c_ZeroShort1c_ThenGame_FreeString_449770
AM_THISCALL uint32_t Call_Obj_Free0x268And0x2c_ZeroShort1c_ThenGame_FreeString_449770(uint32_t arg_1);
#undef g_697540_IsNonZero
uint32_t g_697540_IsNonZero(void);
#undef Army_FindByCellIndex
AM_FASTCALL int32_t Army_FindByCellIndex(int32_t arg_1, int32_t arg_2);
#undef Obj4b4188_SetFlagByArrayIndex
AM_THISCALL uint32_t Obj4b4188_SetFlagByArrayIndex(uint32_t arg_1);
#undef Array697528_ClearEntryForItem
AM_THISCALL uint32_t Array697528_ClearEntryForItem(uint32_t arg_1);
#undef ReturnConst_5_449a80
uint32_t ReturnConst_5_449a80(void);
#undef ObjHead_449bd0
AM_FASTCALL uint32_t ObjHead_449bd0(void * arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
#undef ObjHead_449c80
AM_THISCALL uint32_t ObjHead_449c80(struct ObjHead * arg_1);
#undef Obj_Call449a90ForSlots0To3
AM_THISCALL uint32_t Obj_Call449a90ForSlots0To3(uint32_t arg_1);
#undef ObjHead_MoveListNodeIfPosChanged
AM_THISCALL uint32_t ObjHead_MoveListNodeIfPosChanged(struct Obj4490d0 *self_);
#undef Map_AreCellsWithinLimits4bdf1c
AM_FASTCALL uint32_t Map_AreCellsWithinLimits4bdf1c(uint32_t arg_1, uint32_t arg_2);
#undef Map_AreCellsWithinLimits4bdf24
AM_FASTCALL uint32_t Map_AreCellsWithinLimits4bdf24(uint32_t arg_1, uint32_t arg_2);
#undef ObjHead_SetPositionAndNotifyCellChange
AM_FASTCALL uint32_t ObjHead_SetPositionAndNotifyCellChange(uint32_t arg_1, uint32_t arg_2);
#undef Game_FreeString
AM_THISCALL uint32_t Game_FreeString(int32_t arg_1);
#undef Obj_FindOwningArmyObj4490d0_44b020
AM_THISCALL int32_t Obj_FindOwningArmyObj4490d0_44b020(void * arg_1);
#undef Obj_SetPosNotifyCell_44b080
AM_FASTCALL uint32_t Obj_SetPosNotifyCell_44b080(uint32_t arg_1, uint32_t arg_2);
#undef ObjHead_44b0a0
AM_THISCALL int32_t ObjHead_44b0a0(struct ObjHead * arg_1);
#undef Net_AppendMsgType0x14IfFieldsChanged_44b0e0
AM_FASTCALL void Net_AppendMsgType0x14IfFieldsChanged_44b0e0(struct Obj4490d0 *obj, int32_t force);
#undef Net_SendMsgType0x19
AM_FASTCALL uint32_t Net_SendMsgType0x19(uint32_t arg_1, void * arg_2, uint32_t arg_3, uint32_t arg_4);
#undef Net_SendMsg15
AM_THISCALL uint32_t Net_SendMsg15(void * arg_1);
#undef Net_AppendMsg_Type1a
AM_FASTCALL uint32_t Net_AppendMsg_Type1a(void * arg_1, uint32_t arg_2, uint32_t arg_3);
#undef Army_DispatchItemByKind
AM_THISCALL uint32_t Army_DispatchItemByKind(int32_t arg_1);
#undef NetMsg_ForwardToArmyObj
AM_THISCALL uint32_t NetMsg_ForwardToArmyObj(uint32_t arg_1);
#undef fn_44bac0
AM_THISCALL void * fn_44bac0(void * arg_1, uint8_t arg_2, int32_t arg_3);
#undef PtrArray6975e0_FreeAllAndReset
uint32_t PtrArray6975e0_FreeAllAndReset(void);
#undef Text_InitGlyphTables
uint32_t Text_InitGlyphTables(void);
#undef LoadObject_Bmp
AM_FASTCALL uint32_t LoadObject_Bmp(void * arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
#undef Sha_LoadObject
AM_FASTCALL uint32_t Sha_LoadObject(void * arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
#undef ImagePtr_ReleaseAndClear_44c020
AM_THISCALL uint32_t ImagePtr_ReleaseAndClear_44c020(void * arg_1);
#undef Table697608_AllocAndInitEntries
uint32_t Table697608_AllocAndInitEntries(void);
#undef List6975f8_FreeAll
void List6975f8_FreeAll(void);
#undef ObjSlotList_InitAllocEntries
AM_FASTCALL uint32_t ObjSlotList_InitAllocEntries(void *arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
#undef ImageLists4be1a8_ReleaseAndFreeAll
uint32_t ImageLists4be1a8_ReleaseAndFreeAll(void);
#undef Rect_AppendRandomFields_44d1c0
AM_FASTCALL uint32_t Rect_AppendRandomFields_44d1c0(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef List6975f8_AppendNodeFromFields4_8_10Set80000001_44d4c0
AM_THISCALL uint32_t List6975f8_AppendNodeFromFields4_8_10Set80000001_44d4c0(int32_t arg_1);
#undef Pool698d88_AllocAndFillEntry_44d500
AM_THISCALL uint32_t Pool698d88_AllocAndFillEntry_44d500(int32_t arg_1);
#undef ImageLists4be348_ReleaseAndFreeAll_44d5d0
uint32_t ImageLists4be348_ReleaseAndFreeAll_44d5d0(void);
#undef ObjId_GetPtrByKind3Or5Or6_44d6d0
AM_THISCALL int32_t ObjId_GetPtrByKind3Or5Or6_44d6d0(uint32_t arg_1);
#undef ImageGrid4be3a8_ReleaseAllAndFree
uint32_t ImageGrid4be3a8_ReleaseAllAndFree(void);
#undef Array6975f4_ReleaseImagePtrsAndFree
uint32_t Array6975f4_ReleaseImagePtrsAndFree(void);
#undef ImageTables6975ec_ReleaseAndFreeAll
uint32_t ImageTables6975ec_ReleaseAndFreeAll(void);
#undef ImagePtrArray6975e8_ReleaseAllAndFree
uint32_t ImagePtrArray6975e8_ReleaseAllAndFree(void);
#undef ImageGrid4be518_ReleaseAllAndFree_44de50
uint32_t ImageGrid4be518_ReleaseAllAndFree_44de50(void);
#undef LoadObjects_Misc_para
uint32_t LoadObjects_Misc_para(void);
#undef ImagePtrArray4be4fc_ReleaseAllAndFree
uint32_t ImagePtrArray4be4fc_ReleaseAllAndFree(void);
#undef LoadObjects_CallLoaderSequence
uint32_t LoadObjects_CallLoaderSequence(void);
#undef ImageStores_ReleaseAndFreeAll
uint32_t ImageStores_ReleaseAndFreeAll(void);
#undef Objects_InitSlotTablesAndTwoLists
uint32_t Objects_InitSlotTablesAndTwoLists(void);
#undef RecArrays_FreeAllLists
void RecArrays_FreeAllLists(void);
#undef RecArrays_UpdateBothAndFreeArray6a99c0Unflagged
uint32_t RecArrays_UpdateBothAndFreeArray6a99c0Unflagged(void);
#undef RecArray699258_CountType7Records
int32_t RecArray699258_CountType7Records(void);
#undef Counter4be610_Next
int32_t Counter4be610_Next(void);
#undef g_699a3c_Get
uint32_t g_699a3c_Get(void);
#undef Clear_g_699a3c_g_699a8c_44ecf0
uint32_t Clear_g_699a3c_g_699a8c_44ecf0(void);
#undef Nop_44ed00
uint32_t Nop_44ed00(void);
#undef Table699278_InitSequentialIds
uint32_t Table699278_InitSequentialIds(void);
#undef Net_SendMsgType0x1b
AM_FASTCALL uint32_t Net_SendMsgType0x1b(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef fn_44eda0
uint32_t fn_44eda0(void);
#undef Event_DispatchOrQueue
AM_FASTCALL uint32_t Event_DispatchOrQueue(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, int32_t arg_4, uint32_t arg_5);
#undef Block699a40_Clear
uint32_t Block699a40_Clear(void);
#undef RegisterParticipants_AddEntries_44f120
uint32_t RegisterParticipants_AddEntries_44f120(void);
#undef Obj699ad0_ResetGlobalsInitFont
uint32_t Obj699ad0_ResetGlobalsInitFont(void);
#undef DeleteGdiObjectsIfNonNull_44f240
uint32_t DeleteGdiObjectsIfNonNull_44f240(void);
#undef DlgWindowProc_NoScreenSave_44f250
AM_THISCALL uint32_t DlgWindowProc_NoScreenSave_44f250(uint32_t arg_1, int32_t arg_2, int32_t arg_3, uint32_t arg_4);
#undef Dlg129_Construct
AM_THISCALL uint32_t Dlg129_Construct(void * arg_1, uint32_t arg_2);
#undef Dlg129_ScalarDeletingDestructor
AM_THISCALL uint32_t Dlg129_ScalarDeletingDestructor(void * arg_1, uint8_t arg_2);
#undef Dlg129_DoDataExchange_44f2e0
AM_STDCALL uint32_t Dlg129_DoDataExchange_44f2e0(uint32_t arg_1);
#undef Dlg129_GetMessageMap_44f2f0
uint32_t Dlg129_GetMessageMap_44f2f0(void);
#undef Dialog_InitServiceProvider
AM_THISCALL uint32_t Dialog_InitServiceProvider(struct ConnectionDlg *self);
#undef Dialog_FreeListBoxDataAndEnd
AM_THISCALL uint32_t Dialog_FreeListBoxDataAndEnd(uint32_t arg_1);
#undef OnMove_44f5e0
AM_THISCALL uint32_t OnMove_44f5e0(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef DlgWindowProc_NoScreenSave_44f610
AM_THISCALL uint32_t DlgWindowProc_NoScreenSave_44f610(uint32_t arg_1, int32_t arg_2, int32_t arg_3, uint32_t arg_4);
#undef Dlg114_Construct
AM_THISCALL void * Dlg114_Construct(void * arg_1, uint32_t arg_2);
#undef Dlg114_ScalarDeletingDestructor
AM_THISCALL uint32_t Dlg114_ScalarDeletingDestructor(void * arg_1, uint8_t arg_2);
#undef Dlg114_Destructor_44f690
AM_THISCALL uint32_t Dlg114_Destructor_44f690(void * arg_1);
#undef Dlg114_DoDataExchange_44f6a0
AM_STDCALL uint32_t Dlg114_DoDataExchange_44f6a0(uint32_t arg_1);
#undef GetMessageMap_44f6b0
uint32_t GetMessageMap_44f6b0(void);
#undef OnInitDialog_44f6c0
AM_THISCALL uint32_t OnInitDialog_44f6c0(uint32_t arg_1);
#undef DlgWindowProc_NoScreenSave_44f6d0
AM_THISCALL uint32_t DlgWindowProc_NoScreenSave_44f6d0(uint32_t arg_1, int32_t arg_2, int32_t arg_3, uint32_t arg_4);
#undef Dlg108_Construct
AM_THISCALL uint32_t Dlg108_Construct(void * arg_1, uint32_t arg_2);
#undef Dlg108_ScalarDeletingDestructor
AM_THISCALL uint32_t Dlg108_ScalarDeletingDestructor(void * arg_1, uint8_t arg_2);
#undef Dlg108_DoDataExchange_44f750
AM_STDCALL uint32_t Dlg108_DoDataExchange_44f750(uint32_t arg_1);
#undef Dlg108_GetMessageMap_44f760
uint32_t Dlg108_GetMessageMap_44f760(void);
#undef OnInitDialog_44f770
AM_THISCALL uint32_t OnInitDialog_44f770(int32_t arg_1);
#undef EndDialog_44f810
AM_THISCALL uint32_t EndDialog_44f810(uint32_t arg_1);
#undef Dlg108_OnCommand1027_CheckRadio403
AM_THISCALL uint32_t Dlg108_OnCommand1027_CheckRadio403(int32_t arg_1);
#undef Dlg108_OnCommand1028_CheckRadio404
AM_THISCALL uint32_t Dlg108_OnCommand1028_CheckRadio404(int32_t arg_1);
#undef Dialog44f710_RunModalBySelector
AM_THISCALL uint32_t Dialog44f710_RunModalBySelector(int32_t arg_1);
#undef Dlg131_RunModal
uint32_t Dlg131_RunModal(void);
#undef Dlg131_Destructor_44fa60
AM_THISCALL uint32_t Dlg131_Destructor_44fa60(void * arg_1);
#undef Dlg130_RunModal
uint32_t Dlg130_RunModal(void);
#undef Vtable4a15c0_Destructor_44fad0
AM_THISCALL uint32_t Vtable4a15c0_Destructor_44fad0(void * arg_1);
#undef DlgWindowProc_NoScreenSave_44fb10
AM_THISCALL uint32_t DlgWindowProc_NoScreenSave_44fb10(uint32_t arg_1, int32_t arg_2, int32_t arg_3, uint32_t arg_4);
#undef Dlg131_Construct
AM_THISCALL uint32_t Dlg131_Construct(void * arg_1, uint32_t arg_2);
#undef Dlg131_ScalarDeletingDestructor
AM_THISCALL uint32_t Dlg131_ScalarDeletingDestructor(void * arg_1, uint8_t arg_2);
#undef Dlg131_DoDataExchange_44fb90
AM_STDCALL uint32_t Dlg131_DoDataExchange_44fb90(uint32_t arg_1);
#undef GetMessageMap_44fba0
uint32_t GetMessageMap_44fba0(void);
#undef Dialog_InitPlayerSession
AM_THISCALL uint32_t Dialog_InitPlayerSession(uint32_t arg_1);
#undef EndDialog_44fcb0
AM_THISCALL uint32_t EndDialog_44fcb0(uint32_t arg_1);
#undef GetDlgItemText_44fe60
AM_THISCALL uint32_t GetDlgItemText_44fe60(uint32_t arg_1);
#undef GetDlgItemText_44fe80
AM_THISCALL uint32_t GetDlgItemText_44fe80(uint32_t arg_1);
#undef OnMove_44fea0
AM_THISCALL uint32_t OnMove_44fea0(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef Wnd_WindowProc_IgnoreScreenSaveSysCommand
AM_THISCALL uint32_t Wnd_WindowProc_IgnoreScreenSaveSysCommand(uint32_t arg_1, int32_t arg_2, int32_t arg_3, uint32_t arg_4);
#undef Dlg130_Construct
AM_THISCALL uint32_t Dlg130_Construct(void * arg_1, uint32_t arg_2);
#undef Vtable4a15c0_ScalarDeletingDestructor
AM_THISCALL uint32_t Vtable4a15c0_ScalarDeletingDestructor(void * arg_1, uint8_t arg_2);
#undef Dlg130_DoDataExchange_44ff50
AM_STDCALL uint32_t Dlg130_DoDataExchange_44ff50(uint32_t arg_1);
#undef GetMessageMap_44ff60
uint32_t GetMessageMap_44ff60(void);
#undef Net_ResetAndEndDialog
AM_THISCALL uint32_t Net_ResetAndEndDialog(int32_t arg_1);
#undef Wnd_DefaultThenRedraw_450610
AM_THISCALL uint32_t Wnd_DefaultThenRedraw_450610(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef Vtable4a1698_ScalarDeletingDestructor
AM_THISCALL uint32_t Vtable4a1698_ScalarDeletingDestructor(void * arg_1, uint8_t arg_2);
#undef Dlg450640_DoDataExchange_4506c0
AM_STDCALL uint32_t Dlg450640_DoDataExchange_4506c0(uint32_t arg_1);
#undef Dlg450640_GetMessageMap_4506d0
uint32_t Dlg450640_GetMessageMap_4506d0(void);
#undef OnOK_450b00
AM_THISCALL uint32_t OnOK_450b00(uint32_t arg_1);
#undef wrap_SendMessageA_450be0
AM_THISCALL uint32_t wrap_SendMessageA_450be0(int32_t arg_1);
#undef ConnectionList_AddEntryCallback
AM_STDCALL uint32_t ConnectionList_AddEntryCallback(void * arg_1, void * arg_2, uint32_t arg_3, int32_t arg_4, uint32_t arg_5, int32_t arg_6);
#undef TreeView_SelectItemFromNode
AM_STDCALL uint32_t TreeView_SelectItemFromNode(int32_t arg_1, uint32_t arg_2, uint8_t arg_3, void * arg_4);
#undef TreeView_ResetRootItemParams
uint32_t TreeView_ResetRootItemParams(void);
#undef TreeView_FreeItemLParams
uint32_t TreeView_FreeItemLParams(void);
#undef ListBox_FreeAllItemData_451350
uint32_t ListBox_FreeAllItemData_451350(void);
#undef Dlg699bc0_ResetListBoxReleaseItems
void Dlg699bc0_ResetListBoxReleaseItems(void);
#undef InitFont
AM_THISCALL uint32_t InitFont(void * arg_1);
#undef GdiObjects_DeleteGlobals
uint32_t GdiObjects_DeleteGlobals(void);
#undef Vtable4a1770_Construct
AM_THISCALL void * Vtable4a1770_Construct(void * arg_1, uint32_t arg_2);
#undef Vtable4a1770_ScalarDeletingDestructor
AM_THISCALL uint32_t Vtable4a1770_ScalarDeletingDestructor(void * arg_1, uint8_t arg_2);
#undef Vtable4a1770_Destructor_451630
AM_THISCALL uint32_t Vtable4a1770_Destructor_451630(void * arg_1);
#undef Vtable4a1770_DoDataExchange_451640
AM_STDCALL uint32_t Vtable4a1770_DoDataExchange_451640(uint32_t arg_1);
#undef Vtable4a1770_GetMessageMap_451650
uint32_t Vtable4a1770_GetMessageMap_451650(void);
#undef OnMove_451660
AM_THISCALL uint32_t OnMove_451660(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef Vtable4a1848_Construct
AM_THISCALL void * Vtable4a1848_Construct(void * arg_1, uint32_t arg_2);
#undef Vtable4a1848_ScalarDeletingDestructor
AM_THISCALL uint32_t Vtable4a1848_ScalarDeletingDestructor(void * arg_1, uint8_t arg_2);
#undef Vtable4a1848_Destructor_4516d0
AM_THISCALL uint32_t Vtable4a1848_Destructor_4516d0(void * arg_1);
#undef Vtable4a1848_DoDataExchange_4516e0
AM_STDCALL uint32_t Vtable4a1848_DoDataExchange_4516e0(uint32_t arg_1);
#undef GetMessageMap_4516f0
uint32_t GetMessageMap_4516f0(void);
#undef OnMove_451700
AM_THISCALL uint32_t OnMove_451700(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef Dialog205_Ctor
AM_THISCALL uint32_t Dialog205_Ctor(void * arg_1, uint32_t arg_2);
#undef Vtable4a1920_ScalarDeletingDestructor
AM_THISCALL uint32_t Vtable4a1920_ScalarDeletingDestructor(uint32_t arg_1, uint8_t arg_2);
#undef Dialog205_DoDataExchange_4517b0
AM_STDCALL uint32_t Dialog205_DoDataExchange_4517b0(uint32_t arg_1);
#undef Dialog205_GetMessageMap_4517d0
uint32_t Dialog205_GetMessageMap_4517d0(void);
#undef OnInitDialog_SetText455_4517e0
AM_THISCALL uint32_t OnInitDialog_SetText455_4517e0(int32_t arg_1);
#undef OnMove_RedrawParent_451810
AM_THISCALL uint32_t OnMove_RedrawParent_451810(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef EndDialog_451870
AM_THISCALL uint32_t EndDialog_451870(uint32_t arg_1);
#undef Vtable4a19f8_ScalarDeletingDestructor
AM_THISCALL uint32_t Vtable4a19f8_ScalarDeletingDestructor(uint32_t arg_1, uint8_t arg_2);
#undef Ret4_Empty_451900
AM_STDCALL uint32_t Ret4_Empty_451900(uint32_t arg_1);
#undef GetMessageMap_451920
uint32_t GetMessageMap_451920(void);
#undef OnInitDialog_SetText455_451930
AM_THISCALL uint32_t OnInitDialog_SetText455_451930(int32_t arg_1);
#undef OnMove_RedrawParent_451960
AM_THISCALL uint32_t OnMove_RedrawParent_451960(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef EndDialog_4519c0
AM_THISCALL uint32_t EndDialog_4519c0(uint32_t arg_1);
#undef wrap_EnableWindow_4519d0
AM_THISCALL uint32_t wrap_EnableWindow_4519d0(int32_t arg_1);
#undef wrap_EnableWindow_4519e0
AM_THISCALL uint32_t wrap_EnableWindow_4519e0(int32_t arg_1);
#undef Str_AtoiNonNegative
AM_THISCALL int32_t Str_AtoiNonNegative(uint32_t arg_1);
#undef Str_ParseDecimalTimes10_451a00
AM_THISCALL int32_t Str_ParseDecimalTimes10_451a00(char *arg_1);
#undef Table699bf8_AppendEntry
AM_THISCALL int32_t Table699bf8_AppendEntry(int32_t arg_1);
#undef Event_ParseName
AM_THISCALL int32_t Event_ParseName(void * arg_1);
#undef Table699bf4_GetByIndex
AM_THISCALL uint32_t Table699bf4_GetByIndex(int32_t arg_1);
#undef Game_SetField7cFromObj4b4188_4520d0
AM_STDCALL uint32_t Game_SetField7cFromObj4b4188_4520d0(uint32_t arg_1, uint32_t arg_2);
#undef Game_SetArray218Index_452130
AM_STDCALL uint32_t Game_SetArray218Index_452130(uint32_t arg_1, uint32_t arg_2);
#undef Game_SetField7cToArray218Index2_4521a0
AM_STDCALL uint32_t Game_SetField7cToArray218Index2_4521a0(uint32_t arg_1, uint32_t arg_2);
#undef Game_SetField7cToArray218Index3_4521f0
AM_STDCALL uint32_t Game_SetField7cToArray218Index3_4521f0(uint32_t arg_1, uint32_t arg_2);
#undef Event_SelectParam_452460
AM_FASTCALL int32_t Event_SelectParam_452460(int32_t arg_1, int32_t arg_2);
#undef Script_IsBlankOrCR
AM_THISCALL uint32_t Script_IsBlankOrCR(uint32_t arg_1);
#undef Script_IsDelimiterChar
AM_THISCALL uint32_t Script_IsDelimiterChar(uint32_t arg_1);
#undef EdxMinus15FloorZeroPlus1_453110
AM_FASTCALL int32_t EdxMinus15FloorZeroPlus1_453110(uint32_t arg_1, int32_t arg_2);
#undef Script_ParseWeaponType
AM_THISCALL uint32_t Script_ParseWeaponType(void * arg_1);
#undef Pack_HighWordPlus0x80PlusLow_453980
AM_FASTCALL int32_t Pack_HighWordPlus0x80PlusLow_453980(int32_t arg_1, int32_t arg_2);
#undef Dword_PackEcxHighEdxLow_453990
AM_FASTCALL int32_t Dword_PackEcxHighEdxLow_453990(int32_t arg_1, int32_t arg_2);
#undef Obj4b4188_TableEntryPlusIndexTimes256
AM_FASTCALL int32_t Obj4b4188_TableEntryPlusIndexTimes256(int32_t arg_1, int32_t arg_2);
#undef Script_GetItemByName
AM_FASTCALL uint32_t Script_GetItemByName(void * arg_1, int32_t arg_2, void * arg_3);
#undef Nop_458410
uint32_t Nop_458410(void);
#undef List69a53c_ForEachNode
uint32_t List69a53c_ForEachNode(void);
#undef fn_45a3f0
AM_THISCALL uint32_t fn_45a3f0(uint32_t arg_1);
#undef Nop_Ret8_45a770
AM_STDCALL uint32_t Nop_Ret8_45a770(uint32_t arg_1, uint32_t arg_2);
#undef Nop_Ret8_45a780
AM_STDCALL uint32_t Nop_Ret8_45a780(uint32_t arg_1, uint32_t arg_2);
#undef Obj4b4188_GetSlotStatusById
AM_THISCALL uint32_t Obj4b4188_GetSlotStatusById(uint32_t arg_1);
#undef Obj4b4188_DispatchNotPlayingAndLeftEarlyEvents
uint32_t Obj4b4188_DispatchNotPlayingAndLeftEarlyEvents(void);
#undef ScriptPad_Test_45ab80
AM_FASTCALL uint32_t ScriptPad_Test_45ab80(uint32_t arg_1, void * arg_2);
#undef Compare_EvalRelationByCode
AM_FASTCALL uint32_t Compare_EvalRelationByCode(int32_t arg_1, int32_t arg_2, int32_t arg_3);
#undef Event_DispatchType2_IfRecordField18Matches
AM_FASTCALL uint32_t Event_DispatchType2_IfRecordField18Matches(uint32_t arg_1, int32_t arg_2, uint32_t arg_3, int32_t arg_4);
#undef Event_DispatchType1_IfRecordField14Matches
AM_FASTCALL uint32_t Event_DispatchType1_IfRecordField14Matches(uint32_t arg_1, int32_t arg_2, uint32_t arg_3, int32_t arg_4);
#undef Array6a45d0_GetByIndex
AM_THISCALL uint32_t Array6a45d0_GetByIndex(int32_t arg_1);
#undef Nop_45ba70
uint32_t Nop_45ba70(void);
#undef Array6a45d0_ResetAllTables
uint32_t Array6a45d0_ResetAllTables(void);
#undef Flag6975d0_Toggle
uint32_t Flag6975d0_Toggle(void);
#undef Flag6975d8_Toggle
uint32_t Flag6975d8_Toggle(void);
#undef Screen_ShutdownClearHandlersAndRelease
uint32_t Screen_ShutdownClearHandlersAndRelease(void);
#undef TitleScreenState_Handler0c
int TitleScreenState_Handler0c(void);
#undef TitleScreenState_Frame
uint32_t TitleScreenState_Frame(void);
#undef Input_PollDevicesThenCallObj6a5944Callback
uint32_t Input_PollDevicesThenCallObj6a5944Callback(void);
#undef HandlerTable4c5ee8_KeyCallback_45be40
AM_FASTCALL uint32_t HandlerTable4c5ee8_KeyCallback_45be40(int32_t arg_1, int32_t arg_2);
#undef Cheat_ClearBuffer
uint32_t Cheat_ClearBuffer(void);
#undef HandlerTable4c5f98_LButtonDown_45c120
AM_STDCALL uint32_t HandlerTable4c5f98_LButtonDown_45c120(uint32_t arg_1, uint32_t arg_2);
#undef HandlerTable4c5f98_LButtonUp_Empty_45c130
AM_STDCALL uint32_t HandlerTable4c5f98_LButtonUp_Empty_45c130(uint32_t arg_1, uint32_t arg_2);
#undef HandlerTable4c5f98_KeyCallback_45c140
AM_FASTCALL uint32_t HandlerTable4c5f98_KeyCallback_45c140(uint32_t arg_1, int32_t arg_2);
#undef HandlerTable4c5f98_KeyCallbackToggle_45c160
AM_FASTCALL uint32_t HandlerTable4c5f98_KeyCallbackToggle_45c160(int32_t arg_1, int32_t arg_2);
#undef CMainFrame_ClearHandlerTable_45c190
uint32_t CMainFrame_ClearHandlerTable_45c190(void);
#undef fn_45c1a0
uint32_t fn_45c1a0(void);
#undef fn_45c1b0
uint32_t fn_45c1b0(void);
#undef fn_45c1c0
uint32_t fn_45c1c0(void);
#undef fn_45c1d0
uint32_t fn_45c1d0(void);
#undef TestState_Leave
uint32_t TestState_Leave(void);
#undef TestState_Handler0c
uint32_t TestState_Handler0c(void);
#undef TestState_Handler14
uint32_t TestState_Handler14(void);
#undef GameState_EnterState5
AM_THISCALL uint32_t GameState_EnterState5(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef fn_45c380
uint32_t fn_45c380(void);
#undef ScreenStats_KeyCallback_45c390
AM_FASTCALL uint32_t ScreenStats_KeyCallback_45c390(int32_t arg_1, int32_t arg_2);
#undef Image6a4df0_ReleaseAndClearLoaded
void Image6a4df0_ReleaseAndClearLoaded(void);
#undef HandlerTable4c5ee8_LButtonUp_Empty_45c4e0
AM_STDCALL uint32_t HandlerTable4c5ee8_LButtonUp_Empty_45c4e0(uint32_t arg_1, uint32_t arg_2);
#undef HandlerTable4c5ee8_MouseMove_45c4f0
AM_THISCALL uint32_t HandlerTable4c5ee8_MouseMove_45c4f0(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef IsResourceId
AM_THISCALL uint32_t IsResourceId(uint32_t arg_1);
#undef SetPtr4c613c_GameStart_45c570
uint32_t SetPtr4c613c_GameStart_45c570(void);
#undef SetPtr4c613c_GameStart_45c580
uint32_t SetPtr4c613c_GameStart_45c580(void);
#undef SetPtr4c6154_PlayerVsComputer_45c590
uint32_t SetPtr4c6154_PlayerVsComputer_45c590(void);
#undef SetPtr4c6154_PlayerVsComputer_45c5a0
uint32_t SetPtr4c6154_PlayerVsComputer_45c5a0(void);
#undef SetPtr4c616c_PlayerCallsign_45c5b0
uint32_t SetPtr4c616c_PlayerCallsign_45c5b0(void);
#undef SetPtr4c616c_PlayerCallsign_45c5c0
uint32_t SetPtr4c616c_PlayerCallsign_45c5c0(void);
#undef SetPtr4c6184_CampaignSelect_45c5d0
uint32_t SetPtr4c6184_CampaignSelect_45c5d0(void);
#undef SetPtr4c6184_CampaignSelect_45c5e0
uint32_t SetPtr4c6184_CampaignSelect_45c5e0(void);
#undef SetPtr4c61b4_GameOptions_45c5f0
uint32_t SetPtr4c61b4_GameOptions_45c5f0(void);
#undef SetPtr4c61b4_GameOptions_45c600
uint32_t SetPtr4c61b4_GameOptions_45c600(void);
#undef SetPtr4c61cc_ControlOptions_45c610
uint32_t SetPtr4c61cc_ControlOptions_45c610(void);
#undef SetPtr4c61cc_ControlOptions_45c620
uint32_t SetPtr4c61cc_ControlOptions_45c620(void);
#undef SetPtr4c61e4_AudioOptions_45c630
uint32_t SetPtr4c61e4_AudioOptions_45c630(void);
#undef SetPtr4c61e4_AudioOptions_45c640
uint32_t SetPtr4c61e4_AudioOptions_45c640(void);
#undef SetPtr4c625c_SFXVolume_45c650
uint32_t SetPtr4c625c_SFXVolume_45c650(void);
#undef SetPtr4c625c_SFXVolume_45c660
uint32_t SetPtr4c625c_SFXVolume_45c660(void);
#undef SetPtr4c6274_MusicVolume_45c670
uint32_t SetPtr4c6274_MusicVolume_45c670(void);
#undef SetPtr4c6274_MusicVolume_45c680
uint32_t SetPtr4c6274_MusicVolume_45c680(void);
#undef SetPtr4c628c_VoiceVolume_45c690
uint32_t SetPtr4c628c_VoiceVolume_45c690(void);
#undef SetPtr4c628c_VoiceVolume_45c6a0
uint32_t SetPtr4c628c_VoiceVolume_45c6a0(void);
#undef SetPtr4c62a4_MissionComplete_45c6b0
uint32_t SetPtr4c62a4_MissionComplete_45c6b0(void);
#undef SetPtr4c62a4_MissionComplete_45c6c0
uint32_t SetPtr4c62a4_MissionComplete_45c6c0(void);
#undef SetPtr4c62bc_MissionWon_45c6d0
uint32_t SetPtr4c62bc_MissionWon_45c6d0(void);
#undef SetPtr4c62bc_MissionWon_45c6e0
uint32_t SetPtr4c62bc_MissionWon_45c6e0(void);
#undef SetPtr4c62d4_MissionFailedStr_45c6f0
uint32_t SetPtr4c62d4_MissionFailedStr_45c6f0(void);
#undef SetPtr4c62d4_MissionFailedStr_45c700
uint32_t SetPtr4c62d4_MissionFailedStr_45c700(void);
#undef SetPtr4c62ec_AnyKeyToContinue_45c710
uint32_t SetPtr4c62ec_AnyKeyToContinue_45c710(void);
#undef SetPtr4c62ec_AnyKeyToContinue_45c720
uint32_t SetPtr4c62ec_AnyKeyToContinue_45c720(void);
#undef SetPtr4c631c_SargeActions_45c730
uint32_t SetPtr4c631c_SargeActions_45c730(void);
#undef SetPtr4c631c_SargeActions_45c740
uint32_t SetPtr4c631c_SargeActions_45c740(void);
#undef SetPtr4c634c_BasicGameActions_45c750
uint32_t SetPtr4c634c_BasicGameActions_45c750(void);
#undef SetPtr4c634c_BasicGameActions_45c760
uint32_t SetPtr4c634c_BasicGameActions_45c760(void);
#undef SetPtr4c6364_JoystickButtons_45c770
uint32_t SetPtr4c6364_JoystickButtons_45c770(void);
#undef SetPtr4c6364_JoystickButtons_45c780
uint32_t SetPtr4c6364_JoystickButtons_45c780(void);
#undef SetPtr4c637c_RotateRight_45c790
uint32_t SetPtr4c637c_RotateRight_45c790(void);
#undef SetPtr4c637c_RotateRight_45c7a0
uint32_t SetPtr4c637c_RotateRight_45c7a0(void);
#undef SetPtr4c6394_RotateLeft_45c7b0
uint32_t SetPtr4c6394_RotateLeft_45c7b0(void);
#undef SetPtr4c6394_RotateLeft_45c7c0
uint32_t SetPtr4c6394_RotateLeft_45c7c0(void);
#undef SetPtr4c63ac_RunForward_45c7d0
uint32_t SetPtr4c63ac_RunForward_45c7d0(void);
#undef SetPtr4c63ac_RunForward_45c7e0
uint32_t SetPtr4c63ac_RunForward_45c7e0(void);
#undef SetPtr4c63c4_WalkForward_45c7f0
uint32_t SetPtr4c63c4_WalkForward_45c7f0(void);
#undef SetPtr4c63c4_WalkForward_45c800
uint32_t SetPtr4c63c4_WalkForward_45c800(void);
#undef SetPtr4c63dc_WalkBackward_45c810
uint32_t SetPtr4c63dc_WalkBackward_45c810(void);
#undef SetPtr4c63dc_WalkBackward_45c820
uint32_t SetPtr4c63dc_WalkBackward_45c820(void);
#undef SetPtr4c63f4_TurretRight_45c830
uint32_t SetPtr4c63f4_TurretRight_45c830(void);
#undef SetPtr4c63f4_TurretRight_45c840
uint32_t SetPtr4c63f4_TurretRight_45c840(void);
#undef SetPtr4c640c_TurretLeft_45c850
uint32_t SetPtr4c640c_TurretLeft_45c850(void);
#undef SetPtr4c640c_TurretLeft_45c860
uint32_t SetPtr4c640c_TurretLeft_45c860(void);
#undef SetPtr4c6424_Fire_45c870
uint32_t SetPtr4c6424_Fire_45c870(void);
#undef SetPtr4c6424_Fire_45c880
uint32_t SetPtr4c6424_Fire_45c880(void);
#undef SetPtr4c643c_StopBrake_45c890
uint32_t SetPtr4c643c_StopBrake_45c890(void);
#undef SetPtr4c643c_StopBrake_45c8a0
uint32_t SetPtr4c643c_StopBrake_45c8a0(void);
#undef SetPtr4c6454_Slow_45c8b0
uint32_t SetPtr4c6454_Slow_45c8b0(void);
#undef SetPtr4c6454_Slow_45c8c0
uint32_t SetPtr4c6454_Slow_45c8c0(void);
#undef SetPtr4c646c_MainWeapon_45c8d0
uint32_t SetPtr4c646c_MainWeapon_45c8d0(void);
#undef SetPtr4c646c_MainWeapon_45c8e0
uint32_t SetPtr4c646c_MainWeapon_45c8e0(void);
#undef SetPtr4c6484_HeavyWeapon_45c8f0
uint32_t SetPtr4c6484_HeavyWeapon_45c8f0(void);
#undef SetPtr4c6484_HeavyWeapon_45c900
uint32_t SetPtr4c6484_HeavyWeapon_45c900(void);
#undef SetPtr4c649c_SpecialItem_45c910
uint32_t SetPtr4c649c_SpecialItem_45c910(void);
#undef SetPtr4c649c_SpecialItem_45c920
uint32_t SetPtr4c649c_SpecialItem_45c920(void);
#undef SetPtr4c64b4_Dive_45c930
uint32_t SetPtr4c64b4_Dive_45c930(void);
#undef SetPtr4c64b4_Dive_45c940
uint32_t SetPtr4c64b4_Dive_45c940(void);
#undef SetPtr4c64cc_RollLeft_45c950
uint32_t SetPtr4c64cc_RollLeft_45c950(void);
#undef SetPtr4c64cc_RollLeft_45c960
uint32_t SetPtr4c64cc_RollLeft_45c960(void);
#undef SetPtr4c64e4_RollRight_45c970
uint32_t SetPtr4c64e4_RollRight_45c970(void);
#undef SetPtr4c64e4_RollRight_45c980
uint32_t SetPtr4c64e4_RollRight_45c980(void);
#undef SetPtr4c64fc_RaisePosition_45c990
uint32_t SetPtr4c64fc_RaisePosition_45c990(void);
#undef SetPtr4c64fc_RaisePosition_45c9a0
uint32_t SetPtr4c64fc_RaisePosition_45c9a0(void);
#undef SetPtr4c6514_LowerPosition_45c9b0
uint32_t SetPtr4c6514_LowerPosition_45c9b0(void);
#undef SetPtr4c6514_LowerPosition_45c9c0
uint32_t SetPtr4c6514_LowerPosition_45c9c0(void);
#undef SetPtr4c652c_Stand_45c9d0
uint32_t SetPtr4c652c_Stand_45c9d0(void);
#undef SetPtr4c652c_Stand_45c9e0
uint32_t SetPtr4c652c_Stand_45c9e0(void);
#undef SetPtr4c6544_Kneel_45c9f0
uint32_t SetPtr4c6544_Kneel_45c9f0(void);
#undef SetPtr4c6544_Kneel_45ca00
uint32_t SetPtr4c6544_Kneel_45ca00(void);
#undef SetPtr4c655c_Prone_45ca10
uint32_t SetPtr4c655c_Prone_45ca10(void);
#undef SetPtr4c655c_Prone_45ca20
uint32_t SetPtr4c655c_Prone_45ca20(void);
#undef StoreEnterVehicleStringAtG4c6574_Thunk_45ca30
uint32_t StoreEnterVehicleStringAtG4c6574_Thunk_45ca30(void);
#undef StoreEnterVehicleStringAtG4c6574_45ca40
uint32_t StoreEnterVehicleStringAtG4c6574_45ca40(void);
#undef SetPtr4c658c_DropItem_45ca50
uint32_t SetPtr4c658c_DropItem_45ca50(void);
#undef SetPtr4c658c_DropItem_45ca60
uint32_t SetPtr4c658c_DropItem_45ca60(void);
#undef SetPtr4c65a4_Follow_45ca70
uint32_t SetPtr4c65a4_Follow_45ca70(void);
#undef SetPtr4c65a4_Follow_45ca80
uint32_t SetPtr4c65a4_Follow_45ca80(void);
#undef SetPtr4c65bc_Attack_45ca90
uint32_t SetPtr4c65bc_Attack_45ca90(void);
#undef SetPtr4c65bc_Attack_45caa0
uint32_t SetPtr4c65bc_Attack_45caa0(void);
#undef SetPtr4c65d4_Defend_45cab0
uint32_t SetPtr4c65d4_Defend_45cab0(void);
#undef SetPtr4c65d4_Defend_45cac0
uint32_t SetPtr4c65d4_Defend_45cac0(void);
#undef SetPtr4c65ec_AirStrike_45cad0
uint32_t SetPtr4c65ec_AirStrike_45cad0(void);
#undef SetPtr4c65ec_AirStrike_45cae0
uint32_t SetPtr4c65ec_AirStrike_45cae0(void);
#undef SetPtr4c6604_AirDrop_45caf0
uint32_t SetPtr4c6604_AirDrop_45caf0(void);
#undef SetPtr4c6604_AirDrop_45cb00
uint32_t SetPtr4c6604_AirDrop_45cb00(void);
#undef SetPtr4c661c_Recon_45cb10
uint32_t SetPtr4c661c_Recon_45cb10(void);
#undef SetPtr4c661c_Recon_45cb20
uint32_t SetPtr4c661c_Recon_45cb20(void);
#undef SetPtr4c6634_FastAttack_45cb30
uint32_t SetPtr4c6634_FastAttack_45cb30(void);
#undef SetPtr4c6634_FastAttack_45cb40
uint32_t SetPtr4c6634_FastAttack_45cb40(void);
#undef SetPtr4c664c_FastDefend_45cb50
uint32_t SetPtr4c664c_FastDefend_45cb50(void);
#undef SetPtr4c664c_FastDefend_45cb60
uint32_t SetPtr4c664c_FastDefend_45cb60(void);
#undef InitSend_45cb70
uint32_t InitSend_45cb70(void);
#undef SetPtr4c6664_Send_45cb80
uint32_t SetPtr4c6664_Send_45cb80(void);
#undef SetPtr4c667c_UnitScroll_45cb90
uint32_t SetPtr4c667c_UnitScroll_45cb90(void);
#undef SetPtr4c667c_UnitScroll_45cba0
uint32_t SetPtr4c667c_UnitScroll_45cba0(void);
#undef Player_ClearTableAndInit
uint32_t Player_ClearTableAndInit(void);
#undef fn_45cc30
uint32_t fn_45cc30(void);
#undef fn_45cc40
uint32_t fn_45cc40(void);
#undef Arr6a4e40_ReleaseAll
uint32_t Arr6a4e40_ReleaseAll(void);
#undef Flags_OrMaskOrClear
AM_FASTCALL uint32_t Flags_OrMaskOrClear(void * arg_1, uint32_t arg_2);
#undef ClearBits_45cdd0
AM_FASTCALL uint32_t ClearBits_45cdd0(void * arg_1, uint32_t arg_2);
#undef fn_45cde0
AM_THISCALL uint32_t fn_45cde0(void * arg_1);
#undef Flags_TestAllMaskBitsSet
AM_FASTCALL uint32_t Flags_TestAllMaskBitsSet(void * arg_1, uint32_t arg_2);
#undef AddrOfField0xA8_45ce30
AM_THISCALL int32_t AddrOfField0xA8_45ce30(int32_t arg_1);
#undef AddrOfField0xC0_45cf50
AM_THISCALL int32_t AddrOfField0xC0_45cf50(int32_t arg_1);
#undef Obj45cc50_SetSums_45cf60
AM_FASTCALL uint32_t Obj45cc50_SetSums_45cf60(struct Obj45cc50 * arg_1, void * arg_2);
#undef AddrOfField0xAC_45cf90
AM_THISCALL int32_t AddrOfField0xAC_45cf90(int32_t arg_1);
#undef SetThisB0ToEdxReturnZero_45cfa0
AM_FASTCALL uint32_t SetThisB0ToEdxReturnZero_45cfa0(struct Obj45cc50 * arg_1, uint32_t arg_2);
#undef Obj45cc50_SetField0xb4_AndReturn0_45cfc0
AM_FASTCALL uint32_t Obj45cc50_SetField0xb4_AndReturn0_45cfc0(struct Obj45cc50 * arg_1, uint32_t arg_2);
#undef Obj_LoadImageIfNameSet_45d030
AM_FASTCALL uint32_t Obj_LoadImageIfNameSet_45d030(uint32_t arg_1, int32_t arg_2);
#undef fn_45d050
AM_THISCALL int32_t fn_45d050(int32_t arg_1);
#undef fn_45d0d0
AM_THISCALL uint32_t fn_45d0d0(int32_t arg_1);
#undef fn_45d0e0
AM_FASTCALL uint32_t fn_45d0e0(int32_t arg_1, uint32_t arg_2);
#undef Array6a4e40_ForEachChildCall45f680
AM_FASTCALL uint32_t Array6a4e40_ForEachChildCall45f680(uint32_t arg_1, uint32_t arg_2);
#undef Arr6a4e40_AppendEntry
AM_THISCALL uint32_t Arr6a4e40_AppendEntry(uint32_t arg_1);
#undef fn_45d590
uint32_t fn_45d590(void);
#undef FlagMaskToIndex_45d800
AM_FASTCALL uint32_t FlagMaskToIndex_45d800(void * arg_1, uint32_t arg_2);
#undef Obj_ApplyArray6a5458ByFlagBits_45d850
AM_THISCALL uint32_t Obj_ApplyArray6a5458ByFlagBits_45d850(uint32_t arg_1);
#undef Arr6a4f60_FreeAll_45da90
uint32_t Arr6a4f60_FreeAll_45da90(void);
#undef Obj_PropagateBit200ToBit0OfChildren_45de90
AM_THISCALL uint32_t Obj_PropagateBit200ToBit0OfChildren_45de90(struct Obj45cc50 *self_);
#undef TranslatePositionFields_45ded0
AM_FASTCALL uint32_t TranslatePositionFields_45ded0(int32_t arg_1, void * arg_2, int32_t arg_3);
#undef Obj45cc50_CallOnChildren_45dfb0
AM_THISCALL uint32_t Obj45cc50_CallOnChildren_45dfb0(void * arg_1);
#undef Player_Init
uint32_t Player_Init(void);
#undef Obj6a5458_ReleaseAllGlobals
uint32_t Obj6a5458_ReleaseAllGlobals(void);
#undef Obj6a5050_CreateAndInit_45e140
AM_FASTCALL uint32_t Obj6a5050_CreateAndInit_45e140(uint32_t arg_1, uint32_t arg_2, void * arg_3);
#undef Obj45e2a0_ReleaseImagesAndFree
AM_THISCALL uint32_t Obj45e2a0_ReleaseImagesAndFree(struct Obj6a5050 *object);
#undef Arr6a5058_ReleaseAll
uint32_t Arr6a5058_ReleaseAll(void);
#undef Clear_g_6a5470_g_6a5050_AndReturn0_45e360
uint32_t Clear_g_6a5470_g_6a5050_AndReturn0_45e360(void);
#undef Obj_GetField4_45e640
AM_THISCALL uint32_t Obj_GetField4_45e640(struct Obj6a5050 *arg_1);
#undef Flags_OrMaskOrClearIfZero
AM_FASTCALL uint32_t Flags_OrMaskOrClearIfZero(void * arg_1, uint32_t arg_2);
#undef Flags_ClearMaskBitsOrZero
AM_FASTCALL uint32_t Flags_ClearMaskBitsOrZero(void * arg_1, uint32_t arg_2);
#undef fn_45e690
AM_THISCALL uint32_t fn_45e690(void * arg_1);
#undef Flags32_MatchesMask_45e6a0
AM_FASTCALL uint32_t Flags32_MatchesMask_45e6a0(void * arg_1, uint32_t arg_2);
#undef fn_45e6e0
AM_THISCALL uint32_t fn_45e6e0(int32_t arg_1);
#undef fn_45e920
AM_THISCALL int32_t fn_45e920(int32_t arg_1);
#undef SetImageFromStringOrResource_45e970
AM_FASTCALL uint32_t SetImageFromStringOrResource_45e970(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef fn_45e980
AM_FASTCALL int32_t fn_45e980(int32_t arg_1, uint32_t arg_2);
#undef Obj6a5050_SetFieldsFromRecord_45e9d0
AM_FASTCALL uint32_t Obj6a5050_SetFieldsFromRecord_45e9d0(int32_t arg_1, void * arg_2);
#undef Obj6a5050_GetAddrOfField0x40_45e9f0
AM_THISCALL int32_t Obj6a5050_GetAddrOfField0x40_45e9f0(int32_t arg_1);
#undef Obj6a5050_GetStateRectPtr
AM_THISCALL int32_t Obj6a5050_GetStateRectPtr(struct Obj6a5050 *self_);
#undef Obj_SetField28To34ByIndex_45eae0
AM_FASTCALL uint32_t Obj_SetField28To34ByIndex_45eae0(void *a1, uint32_t a2, uint32_t a3);
#undef Obj_IsPointOutsideBounds_45ef20
AM_FASTCALL uint32_t Obj_IsPointOutsideBounds_45ef20(struct Obj6a5050 *obj, const void *point);
#undef Arr6a5058_DispatchEventToAll
uint32_t Arr6a5058_DispatchEventToAll(void);
#undef Obj_DispatchEventReturnsOne_45f5b0
AM_THISCALL uint32_t Obj_DispatchEventReturnsOne_45f5b0(uint32_t arg_1);
#undef fn_45f5d0
AM_THISCALL uint32_t fn_45f5d0(int32_t arg_1);
#undef Arr6a5058_SetAllStateZero
uint32_t Arr6a5058_SetAllStateZero(void);
#undef Obj6a5050_SetState0_45f680
AM_THISCALL uint32_t Obj6a5050_SetState0_45f680(void * arg_1);
#undef Obj6a5470_ResetIfPointOutside_45f690
AM_THISCALL uint32_t Obj6a5470_ResetIfPointOutside_45f690(uint32_t arg_1);
#undef Arr6a5058_AppendEntry
AM_THISCALL uint32_t Arr6a5058_AppendEntry(uint32_t arg_1);
#undef Obj_AnyOfBits0x10To0x100Set_45f750
AM_THISCALL uint32_t Obj_AnyOfBits0x10To0x100Set_45f750(void * arg_1);
#undef Flags_GetFirstBitIndex_45f7a0
AM_THISCALL uint32_t Flags_GetFirstBitIndex_45f7a0(uint32_t arg_1);
#undef Obj6a5050_GetField328_45fc90
AM_THISCALL uint32_t Obj6a5050_GetField328_45fc90(int32_t arg_1);
#undef Forward_Slot6a5458_CreateAndInit_WithEdx0_WithG_4c8c20_45fd40
uint32_t Forward_Slot6a5458_CreateAndInit_WithEdx0_WithG_4c8c20_45fd40(void);
#undef Forward_Slot6a5458_CreateAndInit_WithEdx1_WithG_4c8d60_45fd50
uint32_t Forward_Slot6a5458_CreateAndInit_WithEdx1_WithG_4c8d60_45fd50(void);
#undef Slot6a5458_CreateAndInit4c8ea0Idx2_45fd60
uint32_t Slot6a5458_CreateAndInit4c8ea0Idx2_45fd60(void);
#undef InitSlot4_45fd70
uint32_t InitSlot4_45fd70(void);
#undef Obj6a5458_ReleaseAndClear_45fd80
uint32_t Obj6a5458_ReleaseAndClear_45fd80(void);
#undef Obj45e2a0_ReleaseGlobal_6a545c
uint32_t Obj45e2a0_ReleaseGlobal_6a545c(void);
#undef Obj45e2a0_ReleaseGlobal_6a5460
uint32_t Obj45e2a0_ReleaseGlobal_6a5460(void);
#undef Obj45e2a0_ReleaseGlobal_6a5464
uint32_t Obj45e2a0_ReleaseGlobal_6a5464(void);
#undef Obj45e2a0_ReleaseGlobal_6a5468
uint32_t Obj45e2a0_ReleaseGlobal_6a5468(void);
#undef Obj6a5050_BeginNameEntry
AM_THISCALL uint32_t Obj6a5050_BeginNameEntry(int32_t arg_1);
#undef g_6a5050_Set_460260
AM_THISCALL uint32_t g_6a5050_Set_460260(uint32_t arg_1);
#undef G6a5050_Get_460270
uint32_t G6a5050_Get_460270(void);
#undef Obj6a5050_HandleTextEditKey
AM_THISCALL uint32_t Obj6a5050_HandleTextEditKey(uint32_t arg_1);
#undef Obj6a5050_EndTextEntry
AM_THISCALL uint32_t Obj6a5050_EndTextEntry(int32_t arg_1);
#undef Obj6a5050_BeginNameEntryAppendCursor
AM_THISCALL uint32_t Obj6a5050_BeginNameEntryAppendCursor(int32_t arg_1);
#undef TextEdit_AppendLineToMsgRingAndSendPacket
AM_FASTCALL uint32_t TextEdit_AppendLineToMsgRingAndSendPacket(int32_t arg_1, int32_t arg_2);
#undef AssignKey_4607e0
AM_THISCALL uint32_t AssignKey_4607e0(uint32_t arg_1);
#undef Obj6a5050_Clear_4608f0
AM_THISCALL uint32_t Obj6a5050_Clear_4608f0(int32_t arg_1);
#undef Obj6a5050_EnterMode2IfIdle
AM_THISCALL uint32_t Obj6a5050_EnterMode2IfIdle(int32_t arg_1);
#undef Obj6a5050_EnterMode3IfIdle
AM_THISCALL uint32_t Obj6a5050_EnterMode3IfIdle(int32_t arg_1);
#undef Input_KeyName
AM_THISCALL uint32_t Input_KeyName(uint32_t arg_1);
#undef Arr6a5058_ForEachCall460a20
uint32_t Arr6a5058_ForEachCall460a20(void);
#undef Obj_FirstDwordBit0_460a20
uint32_t Obj_FirstDwordBit0_460a20(void);
#undef SBTN_GetString_460a30
AM_THISCALL char * SBTN_GetString_460a30(uint32_t arg_1);
#undef fn_460a60
uint32_t fn_460a60(void);
#undef fn_460a90
uint32_t fn_460a90(void);
#undef MainWnd_PostClose_460af0
uint32_t MainWnd_PostClose_460af0(void);
#undef Control_Right
uint32_t Control_Right(void);
#undef Control_Left
uint32_t Control_Left(void);
#undef Control_Dive
uint32_t Control_Dive(void);
#undef Control_RollRight
uint32_t Control_RollRight(void);
#undef Control_RollLeft
uint32_t Control_RollLeft(void);
#undef Control_GunRight
uint32_t Control_GunRight(void);
#undef Control_GunLeft
uint32_t Control_GunLeft(void);
#undef Control_Forward
uint32_t Control_Forward(void);
#undef fn_460c30
uint32_t fn_460c30(void);
#undef fn_460c40
uint32_t fn_460c40(void);
#undef Control_Back
AM_FASTCALL uint32_t Control_Back(uint32_t arg_1, uint8_t arg_2);
#undef Control_KneelProne
AM_FASTCALL uint32_t Control_KneelProne(uint32_t arg_1, uint8_t arg_2);
#undef Control_Slow
uint32_t Control_Slow(void);
#undef SetBits_g_6a547c_460c90
uint32_t SetBits_g_6a547c_460c90(void);
#undef Control_MainWeapon
uint32_t Control_MainWeapon(void);
#undef Control_HeavyWeapon
uint32_t Control_HeavyWeapon(void);
#undef Control_SpecialItem
uint32_t Control_SpecialItem(void);
#undef Army_CycleWeaponSlotIfNotLocked
uint32_t Army_CycleWeaponSlotIfNotLocked(void);
#undef fn_460db0
uint32_t fn_460db0(void);
#undef Control_Follow
uint32_t Control_Follow(void);
#undef Control_Attack
uint32_t Control_Attack(void);
#undef Control_Defend
uint32_t Control_Defend(void);
#undef Control_AttackNow
uint32_t Control_AttackNow(void);
#undef Control_DefendNow
uint32_t Control_DefendNow(void);
#undef Control_Objective
uint32_t Control_Objective(void);
#undef Control_ViewMap
uint32_t Control_ViewMap(void);
#undef Control_Scroll
uint32_t Control_Scroll(void);
#undef Control_Chat
uint32_t Control_Chat(void);
#undef Control_AirParatroop
uint32_t Control_AirParatroop(void);
#undef Control_AirRecon
AM_THISCALL uint32_t Control_AirRecon(uint32_t self_);
#undef Control_AirStrike
uint32_t Control_AirStrike(void);
#undef Control_NextUnit
uint32_t Control_NextUnit(void);
#undef Input_LoadCursorColor
uint32_t Input_LoadCursorColor(void);
#undef Input_LoadMouseRight
uint32_t Input_LoadMouseRight(void);
#undef Input_SaveCursorColor
AM_THISCALL uint32_t Input_SaveCursorColor(uint32_t arg_1);
#undef Input_SaveMouseRight
AM_THISCALL uint32_t Input_SaveMouseRight(uint32_t arg_1);
#undef Game_HandleEscapeKey_KeyEntry_461180
AM_THISCALL uint32_t Game_HandleEscapeKey_KeyEntry_461180(uint32_t arg_1);
#undef Control_EnterVehicle
uint32_t Control_EnterVehicle(void);
#undef Set_g_6a547c_Zero_4611e0
uint32_t Set_g_6a547c_Zero_4611e0(void);
#undef Rows4d0be4_CopyByteFromMatchingRows
void Rows4d0be4_CopyByteFromMatchingRows(void);
#undef Globals6a564c_ClearSeven
uint32_t Globals6a564c_ClearSeven(void);
#undef Globals6a5638_ReleaseImagesAndReset
uint32_t Globals6a5638_ReleaseImagesAndReset(void);
#undef StartPara_461cf0
AM_STDCALL uint32_t StartPara_461cf0(uint32_t arg_1);
#undef Army_DeployUnitAndRand_462030
int32_t Army_DeployUnitAndRand_462030(void);
#undef TimedOverlay_RunAirSupportEffectByMode_4620a0
uint32_t TimedOverlay_RunAirSupportEffectByMode_4620a0(void);
#undef Army_ConsumeKindCounterAndQueueEvent
AM_FASTCALL uint32_t Army_ConsumeKindCounterAndQueueEvent(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef Player_ClearFlagBytesAndTable
uint32_t Player_ClearFlagBytesAndTable(void);
#undef FreeBuf6a5944AndReleaseGlobals
uint32_t FreeBuf6a5944AndReleaseGlobals(void);
#undef Obj6a5944_GetStateIndex
uint32_t Obj6a5944_GetStateIndex(void);
#undef Obj6a5944_Create
AM_FASTCALL struct Obj6a5944 * Obj6a5944_Create(uint32_t arg_1, uint32_t arg_2);
#undef Obj462740_ReleaseEntriesAndFree
AM_THISCALL int32_t Obj462740_ReleaseEntriesAndFree(int32_t arg_1);
#undef Flags16_OrMaskOrClear_462780
AM_FASTCALL uint32_t Flags16_OrMaskOrClear_462780(void * arg_1, uint16_t arg_2);
#undef Flags16_MatchesMask_4627b0
AM_FASTCALL uint32_t Flags16_MatchesMask_4627b0(void * arg_1, uint16_t arg_2);
#undef fn_4627f0
AM_FASTCALL uint32_t fn_4627f0(int32_t arg_1, uint32_t arg_2);
#undef Obj_SetImageNameIfNotNull_462810
AM_FASTCALL uint32_t Obj_SetImageNameIfNotNull_462810(struct Obj6a5944 * arg_1, uint32_t arg_2);
#undef fn_462830
AM_THISCALL uint32_t fn_462830(int32_t arg_1);
#undef fn_462870
AM_THISCALL int32_t fn_462870(int32_t arg_1);
#undef fn_4628b0
AM_THISCALL int32_t fn_4628b0(int32_t arg_1);
#undef Obj6a5944_BltAndRedrawChildren
uint32_t Obj6a5944_BltAndRedrawChildren(void);
#undef Obj6a5944_ForEachChildUntilNonzero
int32_t Obj6a5944_ForEachChildUntilNonzero(void);
#undef Obj6a5944_AddChild_462f30
AM_FASTCALL uint32_t Obj6a5944_AddChild_462f30(struct Obj6a5944 * arg_1, int32_t arg_2);
#undef UI_ReportMissingFile
AM_THISCALL uint32_t UI_ReportMissingFile(uint32_t arg_1, uint32_t arg_2);
#undef Obj_SetBit800CallStateHandlerAfterAudio463030_463250
AM_THISCALL uint32_t Obj_SetBit800CallStateHandlerAfterAudio463030_463250(void * arg_1);
#undef Btn_Options_463370
uint32_t Btn_Options_463370(void);
#undef MainWnd_PostClose_463450
uint32_t MainWnd_PostClose_463450(void);
#undef ControlsDeviceScreen_ApplyConfigAndReturnToOptions
uint32_t ControlsDeviceScreen_ApplyConfigAndReturnToOptions(void);
#undef Btn_TypicalConfig_4636b0
AM_THISCALL uint32_t Btn_TypicalConfig_4636b0(uint32_t arg_1);
#undef RefreshInputRowsSetFlagsSetState_4636d0
AM_THISCALL uint32_t RefreshInputRowsSetFlagsSetState_4636d0(uint32_t arg_1);
#undef Btn_ResetToDefaults_463700
AM_THISCALL uint32_t Btn_ResetToDefaults_463700(uint32_t arg_1);
#undef Input_ToggleJoystickOn
AM_THISCALL uint32_t Input_ToggleJoystickOn(struct Obj6a5050 *self_);
#undef Btn_Cancel_4637a0
uint32_t Btn_Cancel_4637a0(void);
#undef Input_SaveAndReloadKeyConfig
uint32_t Input_SaveAndReloadKeyConfig(void);
#undef ScreenTable4d355c_Entry15_Empty_4638b0
uint32_t ScreenTable4d355c_Entry15_Empty_4638b0(void);
#undef Obj6a5944_SetFlagsOnAllGroupsAndItems
uint32_t Obj6a5944_SetFlagsOnAllGroupsAndItems(void);
#undef OnTimeout5000_463970
uint32_t OnTimeout5000_463970(void);
#undef ClearFlag6a5b68ReleaseHeldAndSetSubState0Return0_463a00
AM_THISCALL uint32_t ClearFlag6a5b68ReleaseHeldAndSetSubState0Return0_463a00(uint32_t arg_1);
#undef Title2Screen_Create_463c10
AM_THISCALL uint32_t Title2Screen_Create_463c10(void * arg_1);
#undef Arr6a4f60_FreeAllAndReleaseAudioEntries_463cc0
AM_THISCALL uint32_t Arr6a4f60_FreeAllAndReleaseAudioEntries_463cc0(uint32_t arg_1);
#undef Title2Screen_AdvanceEntryIndex_463ce0
uint32_t Title2Screen_AdvanceEntryIndex_463ce0(void);
#undef Title2Screen_AdvanceG4fe720StopAudioCreate_464030
uint32_t Title2Screen_AdvanceG4fe720StopAudioCreate_464030(void);
#undef Screen_CreateFromDesc4d12d8
AM_THISCALL uint32_t Screen_CreateFromDesc4d12d8(void * arg_1);
#undef ReturnConst_0_464280
uint32_t ReturnConst_0_464280(void);
#undef ScreenOptions_Construct
AM_THISCALL uint32_t ScreenOptions_Construct(void * arg_1);
#undef StopAudioAndReleaseObj_464530
AM_THISCALL uint32_t StopAudioAndReleaseObj_464530(uint32_t arg_1);
#undef ScreenAbout_Teardown_4645b0
AM_THISCALL uint32_t ScreenAbout_Teardown_4645b0(uint32_t arg_1);
#undef Btn_Controls_4645d0
uint32_t Btn_Controls_4645d0(void);
#undef Obj6a5944_CallStateHandler0xa_4645e0
uint32_t Obj6a5944_CallStateHandler0xa_4645e0(void);
#undef Btn_TypicalConfiguration_4645f0
uint32_t Btn_TypicalConfiguration_4645f0(void);
#undef Btn_AlternativeConfiguration_464600
uint32_t Btn_AlternativeConfiguration_464600(void);
#undef Obj6a5944_CallStateHandler0x13_464610
uint32_t Obj6a5944_CallStateHandler0x13_464610(void);
#undef Btn_JoystickConfiguration_464620
uint32_t Btn_JoystickConfiguration_464620(void);
#undef Obj6a5944_CallStateHandler0x9_464630
uint32_t Obj6a5944_CallStateHandler0x9_464630(void);
#undef Obj462740_ReleaseHeldAndSetSubState0
AM_THISCALL uint32_t Obj462740_ReleaseHeldAndSetSubState0(void * arg_1);
#undef ScreenPlayAbout_ResetDisplayHandler
AM_THISCALL uint32_t ScreenPlayAbout_ResetDisplayHandler(uint32_t arg_1);
#undef Obj6a5944_CallStateHandler0xC_ThenMainFrame4089d0_464aa0
uint32_t Obj6a5944_CallStateHandler0xC_ThenMainFrame4089d0_464aa0(void);
#undef Btn_Audio_464ac0
uint32_t Btn_Audio_464ac0(void);
#undef Obj6a5944_CallStateHandler0xe_464b80
uint32_t Obj6a5944_CallStateHandler0xe_464b80(void);
#undef Obj6a5944_CallStateHandler0x11_464b90
uint32_t Obj6a5944_CallStateHandler0x11_464b90(void);
#undef Obj6a5944_CallStateHandler0x12_464ba0
uint32_t Obj6a5944_CallStateHandler0x12_464ba0(void);
#undef Obj6a5944_CallStateHandler0x13_464bb0
uint32_t Obj6a5944_CallStateHandler0x13_464bb0(void);
#undef Obj6a5944_CallStateHandler0x14_464bc0
uint32_t Obj6a5944_CallStateHandler0x14_464bc0(void);
#undef Table4e3ac8_ToggleEntryPlayback_465110
AM_THISCALL uint32_t Table4e3ac8_ToggleEntryPlayback_465110(struct Obj6a5050 *self_);
#undef Audio_ToggleStreamPlayback_4651a0
AM_THISCALL uint32_t Audio_ToggleStreamPlayback_4651a0(int32_t arg_1);
#undef EventTimer_ToggleRunning
AM_THISCALL uint32_t EventTimer_ToggleRunning(int32_t arg_1);
#undef fn_4652e0
uint32_t fn_4652e0(void);
#undef Game_SaveAsfAndCallMainFrame_465300
uint32_t Game_SaveAsfAndCallMainFrame_465300(void);
#undef Game_SaveAsfThenSelectNextScreen
uint32_t Game_SaveAsfThenSelectNextScreen(void);
#undef ReleaseHeldAndSetSubState0Return1_465740
AM_THISCALL uint32_t ReleaseHeldAndSetSubState0Return1_465740(uint32_t arg_1);
#undef Game_SetStateOrAdvanceMapEntry_465750
uint32_t Game_SetStateOrAdvanceMapEntry_465750(void);
#undef Obj6a5050_PostWmCloseAndResetState
uint32_t Obj6a5050_PostWmCloseAndResetState(void);
#undef GameState_EnterStatSubState
uint32_t GameState_EnterStatSubState(void);
#undef GameState_ResetScreenAndInstallHandlerTableBySubState
uint32_t GameState_ResetScreenAndInstallHandlerTableBySubState(void);
#undef ScreenPlayOptions_Enter
uint32_t ScreenPlayOptions_Enter(void);
#undef G6a5944_ReleaseAndClear
uint32_t G6a5944_ReleaseAndClear(void);
#undef Screen_CreateInputBindingRows_Variant0
AM_THISCALL uint32_t Screen_CreateInputBindingRows_Variant0(void * arg_1);
#undef Screen_CreateInputBindingRows_Variant1
AM_THISCALL uint32_t Screen_CreateInputBindingRows_Variant1(void * arg_1);
#undef Input_SetBindingRowText
AM_FASTCALL uint32_t Input_SetBindingRowText(int32_t arg_1, int32_t arg_2, int32_t arg_3);
#undef KeyBinding_SetRowText_465e00
AM_FASTCALL uint32_t KeyBinding_SetRowText_465e00(int32_t arg_1, uint32_t arg_2, int32_t arg_3);
#undef KeyBinding_FindNameByScanCode
AM_THISCALL char * KeyBinding_FindNameByScanCode(char arg_1);
#undef ActionTable4d0380_GetNameByCodeByte
AM_THISCALL char * ActionTable4d0380_GetNameByCodeByte(char arg_1);
#undef Screen_CreateJoystickToggle
AM_THISCALL uint32_t Screen_CreateJoystickToggle(void * arg_1);
#undef Stats_DeleteAsfFiles
AM_THISCALL uint32_t Stats_DeleteAsfFiles(uint32_t arg_1);
#undef ScreenState_Name
AM_THISCALL void * ScreenState_Name(int32_t arg_1);
#undef MainFrame_KillTimerResetState_4664d0
AM_THISCALL uint32_t MainFrame_KillTimerResetState_4664d0(uint32_t arg_1);
#undef Lobby_RefreshOnFocus
uint32_t Lobby_RefreshOnFocus(void);
#undef ScreenState6_Construct_StartTimer
AM_THISCALL uint32_t ScreenState6_Construct_StartTimer(void * arg_1);
#undef MainFrame_KillTimerResetState_466720
AM_THISCALL uint32_t MainFrame_KillTimerResetState_466720(uint32_t arg_1);
#undef Lobby_CheckFocusUpdate
uint32_t Lobby_CheckFocusUpdate(void);
#undef Obj6a5050_ChdirToCampaignsAndSetState_4668b0
AM_FASTCALL uint32_t Obj6a5050_ChdirToCampaignsAndSetState_4668b0(uint32_t arg_1, uint32_t arg_2);
#undef ResetNetConnectionOpenAudioAndClearGameField0x68_4669b0
AM_THISCALL uint32_t ResetNetConnectionOpenAudioAndClearGameField0x68_4669b0(uint32_t arg_1);
#undef ReturnConst_0_467010
uint32_t ReturnConst_0_467010(void);
#undef ReturnConst_0_467020
uint32_t ReturnConst_0_467020(void);
#undef Lobby_UpdateItemTexts_4671c0
uint32_t Lobby_UpdateItemTexts_4671c0(void);
#undef Net_GetPlayerStatus_4672a0
AM_THISCALL uint32_t Net_GetPlayerStatus_4672a0(int32_t arg_1);
#undef Packet506b68_SendWithCode0_467830
uint32_t Packet506b68_SendWithCode0_467830(void);
#undef ClearAndTestField9cPair_467e40
AM_THISCALL uint32_t ClearAndTestField9cPair_467e40(int32_t arg_1);
#undef Obj_DrawTextLinesThenTextBoxes
AM_THISCALL uint32_t Obj_DrawTextLinesThenTextBoxes(uint32_t arg_1);
#undef PtrArray6a5a98_FreeAll
uint32_t PtrArray6a5a98_FreeAll(void);
#undef Stamp6a5b68_ExpireAfter5000
uint32_t Stamp6a5b68_ExpireAfter5000(void);
#undef Obj6a5050_Init_468440
uint32_t Obj6a5050_Init_468440(void);
#undef Obj6a5944_IsStateInSet
uint32_t Obj6a5944_IsStateInSet(void);
#undef Lobby_ParseRuleFile
AM_THISCALL uint32_t Lobby_ParseRuleFile(char * arg_1);
#undef fn_468760
uint32_t fn_468760(void);
#undef fn_468770
uint32_t fn_468770(void);
#undef fn_468780
uint32_t fn_468780(void);
#undef String_StripTrailingNewline
AM_THISCALL uint32_t String_StripTrailingNewline(char * arg_1);
#undef Obj6a5944_CallOn45dfb0ForEachChild
AM_FASTCALL uint32_t Obj6a5944_CallOn45dfb0ForEachChild(uint32_t arg_1, uint32_t arg_2);
#undef Obj6a5944_StoreFirstNonzeroChildFlag
uint32_t Obj6a5944_StoreFirstNonzeroChildFlag(void);
#undef Voice_Init
AM_THISCALL uint32_t Voice_Init(uint32_t arg_1);
#undef fn_468dc0
uint32_t fn_468dc0(void);
#undef fn_468dd0
uint32_t fn_468dd0(void);
#undef Timer_SetEventFlag
AM_FASTCALL uint32_t Timer_SetEventFlag(int32_t arg_1, int32_t arg_2);
#undef Timer_KillEvent_469320
AM_THISCALL uint32_t Timer_KillEvent_469320(int32_t arg_1);
#undef Timer_KillEntryTimerById_4693b0
AM_THISCALL uint32_t Timer_KillEntryTimerById_4693b0(int32_t arg_1);
#undef IfG6a5bacReleaseEntryFileAndBufferClearG6a5bb0_469610
AM_THISCALL uint32_t IfG6a5bacReleaseEntryFileAndBufferClearG6a5bb0_469610(uint32_t arg_1);
#undef Table6a5ba8_GetEntryFrequency
AM_THISCALL int32_t Table6a5ba8_GetEntryFrequency(int32_t arg_1);
#undef Table6a5ba8_SetEntryFrequency
AM_FASTCALL uint32_t Table6a5ba8_SetEntryFrequency(int32_t arg_1, uint32_t arg_2);
#undef Table6a5ba8_GetEntryPan
AM_THISCALL int32_t Table6a5ba8_GetEntryPan(int32_t arg_1);
#undef Table6a5ba8_SetEntryPan
AM_FASTCALL uint32_t Table6a5ba8_SetEntryPan(int32_t arg_1, uint32_t arg_2);
#undef Timer_FindEntryById
AM_THISCALL int32_t Timer_FindEntryById(int32_t arg_1);
#undef Timer_FindEvent
AM_THISCALL int32_t Timer_FindEvent(int32_t event_id);
#undef Table6a5b90_LookupValueByKeyOff_46a050
AM_FASTCALL uint32_t Table6a5b90_LookupValueByKeyOff_46a050(int32_t arg_1, int32_t arg_2);
#undef Timer_HasEntryWithMmEventId
AM_THISCALL uint32_t Timer_HasEntryWithMmEventId(int32_t arg_1);
#undef Timer_SetEntryField48ById
AM_FASTCALL uint32_t Timer_SetEntryField48ById(int32_t arg_1, uint32_t arg_2);
#undef Timer_GetEntryField48ById
AM_THISCALL int32_t Timer_GetEntryField48ById(int32_t arg_1);
#undef Voice_GetVolume_46a150
uint32_t Voice_GetVolume_46a150(void);
#undef Voice_ApplyVolumeToAllEntries
AM_THISCALL uint32_t Voice_ApplyVolumeToAllEntries(uint32_t arg_1);
#undef g_4d3b00_Get_46a1b0
uint32_t g_4d3b00_Get_46a1b0(void);
#undef fn_46a1c0
AM_THISCALL uint32_t fn_46a1c0(uint32_t arg_1);
#undef Table6a5bb8_FreeBuffersAndInvalidate
uint32_t Table6a5bb8_FreeBuffersAndInvalidate(void);
#undef Voice_CreateBufferFromWave_Forward_46a440
AM_FASTCALL uint32_t Voice_CreateBufferFromWave_Forward_46a440(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef Timer_KillEventByIdAndCall402b40
AM_THISCALL uint32_t Timer_KillEventByIdAndCall402b40(uint32_t arg_1);
#undef Timer_ProcessEvent_46a480
AM_THISCALL uint32_t Timer_ProcessEvent_46a480(int32_t arg_1);
#undef g_6a63b8_Set_46a5a0
AM_THISCALL uint32_t g_6a63b8_Set_46a5a0(uint32_t arg_1);
#undef Global6a63b8_Get_46a5b0
uint32_t Global6a63b8_Get_46a5b0(void);
#undef g_6a63b8_Toggle_46a5c0
uint32_t g_6a63b8_Toggle_46a5c0(void);
#undef fn_46a5d0
uint32_t fn_46a5d0(void);
#undef InitPlayerStats
uint32_t InitPlayerStats(void);
#undef Nop_46a6e0
uint32_t Nop_46a6e0(void);
#undef g_6a6488_Get
uint32_t g_6a6488_Get(void);
#undef g_6a6488_Set_46a7d0
AM_THISCALL uint32_t g_6a6488_Set_46a7d0(uint32_t arg_1);
#undef Block6a6490_CopyFrom6a64c0
uint32_t Block6a6490_CopyFrom6a64c0(void);
#undef File_LoadStatChunk
AM_FASTCALL uint32_t File_LoadStatChunk(uint32_t arg_1, uint32_t arg_2);
#undef File_IsMissing
AM_FASTCALL uint32_t File_IsMissing(const char *name);
#undef fn_46b2e0
AM_THISCALL uint32_t fn_46b2e0(int32_t arg_1);
#undef fn_46b300
AM_THISCALL uint32_t fn_46b300(int32_t arg_1);
#undef fn_46b320
AM_THISCALL uint32_t fn_46b320(int32_t arg_1);
#undef fn_46b340
AM_THISCALL uint32_t fn_46b340(int32_t arg_1);
#undef fn_46b360
AM_THISCALL uint32_t fn_46b360(int32_t arg_1);
#undef fn_46b380
AM_THISCALL uint32_t fn_46b380(int32_t arg_1);
#undef fn_46b3a0
AM_THISCALL uint32_t fn_46b3a0(int32_t arg_1);
#undef fn_46b3c0
AM_THISCALL uint32_t fn_46b3c0(int32_t arg_1);
#undef CheckNewPlayer
AM_FASTCALL uint32_t CheckNewPlayer(int32_t arg_1, uint32_t arg_2);
#undef Table6a63e8_ContainsStringIgnoreCase
AM_THISCALL int32_t Table6a63e8_ContainsStringIgnoreCase(uint32_t arg_1);
#undef Table6a63e8_ClearEntryMatchingString
AM_THISCALL uint32_t Table6a63e8_ClearEntryMatchingString(void *arg_1);
#undef Rec4fe4c0_SetBit0OnAllRecordsAndSubentries
uint32_t Rec4fe4c0_SetBit0OnAllRecordsAndSubentries(void);
#undef fn_46b5b0
uint32_t fn_46b5b0(void);
#undef Save_WriteFlaggedObjectRecords
AM_THISCALL uint32_t Save_WriteFlaggedObjectRecords(uint32_t arg_1);
#undef Cheat_Succumb_46b840
uint32_t Cheat_Succumb_46b840(void);
#undef Game_FireArmyWinsEventIfSubState1
uint32_t Game_FireArmyWinsEventIfSubState1(void);
#undef FlipAllahMode_Cycle_46b870
uint32_t FlipAllahMode_Cycle_46b870(void);
#undef Counter4e3ab8_IncrementMod29_46b8d0
uint32_t Counter4e3ab8_IncrementMod29_46b8d0(void);
#undef Cheat_Aeroballistic_46b8e0
uint32_t Cheat_Aeroballistic_46b8e0(void);
#undef Cheat_Invulnerable_46b8f0
uint32_t Cheat_Invulnerable_46b8f0(void);
#undef Cheat_Paralysis_46b910
uint32_t Cheat_Paralysis_46b910(void);
#undef Flag4e3abc_Toggle
uint32_t Flag4e3abc_Toggle(void);
#undef Cheat_Pyromancer_46b950
uint32_t Cheat_Pyromancer_46b950(void);
#undef Obj4490d0_SetField0x280Shorts0xc0xeToFFFF_46b9e0
uint32_t Obj4490d0_SetField0x280Shorts0xc0xeToFFFF_46b9e0(void);
#undef Cheat_Kahuna_46ba10
uint32_t Cheat_Kahuna_46ba10(void);
#undef KeyBindings_InstallListOnce_46bac0
uint32_t KeyBindings_InstallListOnce_46bac0(void);
#undef Viewport_SetCenterClampedFromG6a6590If6a659c_46bb00
uint32_t Viewport_SetCenterClampedFromG6a6590If6a659c_46bb00(void);
#undef Viewport_SetCenterClampedIfG6a659c_46bb30
AM_FASTCALL uint32_t Viewport_SetCenterClampedIfG6a659c_46bb30(uint16_t arg_1, uint16_t arg_2);
#undef fn_46bb80
AM_STDCALL uint32_t fn_46bb80(uint32_t arg_1);
#undef Nop_46bb90
uint32_t Nop_46bb90(void);
#undef Nop_46bba0
uint32_t Nop_46bba0(void);
#undef Nop_46bbb0
uint32_t Nop_46bbb0(void);
#undef Nop_46bbc0
uint32_t Nop_46bbc0(void);
#undef Palette6a65a0_LoadSystemEntriesAndSetFlags
uint32_t Palette6a65a0_LoadSystemEntriesAndSetFlags(void);
#undef TimeSetEventCallback_46c200
AM_STDCALL uint32_t TimeSetEventCallback_46c200(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
#undef wrap_PostMessageA_46c220
uint32_t wrap_PostMessageA_46c220(void);
#undef SetG6a69a0FromEcx_46c240
AM_THISCALL uint32_t SetG6a69a0FromEcx_46c240(uint32_t arg_1);
#undef Obj6a69a0_ClearFieldAndPostMessage
uint32_t Obj6a69a0_ClearFieldAndPostMessage(void);
#undef ClearG6a69a0_46c290
uint32_t ClearG6a69a0_46c290(void);
#undef DDraw_CreateColorKeyedSurface640x480
uint32_t DDraw_CreateColorKeyedSurface640x480(void);
#undef Records6a99c0_AppendAndInitFromObj_46c3d0
AM_THISCALL uint32_t Records6a99c0_AppendAndInitFromObj_46c3d0(void * arg_1);
#undef Array6a99c0_FreeAllElements
uint32_t Array6a99c0_FreeAllElements(void);
#undef Net_DispatchMessageType6ToObject
AM_THISCALL uint32_t Net_DispatchMessageType6ToObject(struct ObjectMsg * arg_1);
#undef Net_QueueMessageType6
AM_FASTCALL uint32_t Net_QueueMessageType6(void * arg_1, uint32_t arg_2, uint32_t arg_3, void * arg_4);
#endif
