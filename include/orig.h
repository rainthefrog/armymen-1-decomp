#ifndef AM_ORIG_H
#define AM_ORIG_H
#include "am.h"
#include "mfc.h"
#include "game_objects.h"
#include "army.h"

#if AM_HYBRID
#define Smack_OpenIfFileExists_UnwindHandler 0x49e13bu

typedef void (*am_fn_void)(void);
typedef int (*am_fn_int)(void);
typedef AM_FASTCALL void (*am_fn_ecx)(intptr_t ecx);
typedef AM_FASTCALL void (*am_fn_ecx_edx)(intptr_t ecx, intptr_t edx);
typedef AM_THISCALL void (*am_fn_this)(void *self);
typedef AM_THISCALL void (*am_fn_this_arg)(void *self, intptr_t arg);

#define CString_Construct    ((AM_THISCALL void (*)(CString *))0x48c588)
#define CString_Destruct     ((AM_THISCALL void (*)(CString *))0x48c6d3)
#define CObArray_Destruct    ((AM_THISCALL void (*)(struct CObArray *))0x489cca)
#define CFileFind_Destruct   fn_46dd00
#define CPtrArray_Destruct   fn_48a0ad
#define CDialog_OnCancel     fn_48d6d3_this
#define CFrameWnd_Destruct   fn_498c2b
#define CWinApp_Destruct ((AM_THISCALL uint32_t (*)(struct App *))0x49be77)
#define CString_AssignSz     ((AM_THISCALL void (*)(CString *, const char *))0x48c869)

#define lib_VerQueryValueA         ((AM_STDCALL BOOL (*)(LPCVOID, LPCSTR, LPVOID *, PUINT))0x46da98)
#define lib_GetFileVersionInfoA    ((AM_STDCALL BOOL (*)(LPCSTR, DWORD, DWORD, LPVOID))0x46da9e)
#define lib_GetFileVersionInfoSizeA ((AM_STDCALL DWORD (*)(LPCSTR, LPDWORD))0x46daa4)
#define lib_CFileFind_CFileFind ((AM_THISCALL struct CFileFind *(*)(struct CFileFind *))0x46dc9c)
#define Campaign_ClearCountersAndLoadFiles            ((AM_THISCALL uint32_t (*)(struct Obj45cc50 *))0x45da70)
#define Orig_DDraw_CreateColorKeyedSurface640x480 ((uint32_t (*)(void))0x46c2b0)
#define fn_46dd00            ((AM_THISCALL void (*)(struct CFileFind *))0x46dd00)
#define CString_AppendSz     ((AM_THISCALL void (*)(CString *, const char *))0x48cabf)
#define CString_SetAt        ((AM_THISCALL void (*)(CString *, int, char))0x48cc79)
#define lib_CString_operator_LPCSTR ((AM_STDCALL uint32_t (*)(char *))0x48cabf)
#define lib_CString_SetAt    ((AM_THISCALL uint32_t (*)(void *, int32_t, uint8_t))0x48cc79)
#define lib_fgets            ((char *(*)(char *, int32_t, void *))0x472190)
#define lib_stricmp          ((int32_t (*)(const void *, const void *))0x471d60)
#define crt_atexit           ((int (*)(void (*)(void)))0x470250)
#define crt_strncmp          ((int (*)(const char *, const char *, size_t))0x470740)
#define crt_strupr           ((char *(*)(char *))0x489550)
#define crt_fprintf          ((int (*)(void *, const char *, ...))0x472e60)

#define Input_ReadMouse              ((am_fn_ecx)0x41f4e0)
#define Input_PollKeyboardAnyKey     ((am_fn_void)0x41fbd0)
#define Input_PollKeyboardBindings   ((am_fn_void)0x41fca0)
#define CMainFrame_fn_4088e0            ((AM_THISCALL void (*)(struct CMainFrame *, const void *))0x4088e0)
#define CMainFrame_GetWindowHandle      ((AM_THISCALL void *(*)(struct CMainFrame *))0x407ca0)
#define fn_48d6d3_this                 ((AM_THISCALL uint32_t (*)(void *))0x48d6d3)

#define Audio_ReapplyVolumeToFlaggedEntries ((am_fn_void)0x402680)
#define Table4d8108_RestoreFlag8EntriesVolume ((am_fn_void)0x402750)
#define Palette_SetCurrent ((am_fn_this)0x403ae0)
#define DDraw_ClearBuffers ((am_fn_void)0x406250)

struct Display;
#define Display_Flip_Entry ((AM_THISCALL uint32_t (*)(struct Display *))0x4279c0)
#define DDraw_BltBackToPrimary ((am_fn_void)0x406310)
#define Rec4e30ec_Reallocate_40a140 ((am_fn_void)0x40a140)
#define Map_Load ((am_fn_ecx_edx)0x40a9a0)
#define orig_fn_403ef0 ((am_fn_ecx)0x403ef0)
#define Objs4e30ec_BuildPerArmyPointerArrays ((am_fn_void)0x40b8c0)
#define PlayState_FreeAllBuffersAndTables ((am_fn_void)0x40c3d0)
#define Copy_40c5d0 ((am_fn_void)0x40c5d0)
#define Globals4e2e18_CopyTo4e2e00_40c600 ((am_fn_void)0x40c600)
#define Map_BuildCellPositionTable_40db10 ((am_fn_void)0x40db10)
#define ClearForKeyWhereArmyFieldZero_40e700 ((am_fn_void)0x40e700)
#define StrSlots_FreeAll_40e7b0 ((am_fn_void)0x40e7b0)
#define Nop_415dc0 ((am_fn_void)0x415dc0)
#define Table4f7330_LoadFromTable4fe9f4 ((am_fn_void)0x415dd0)
#define Armies_FreeAllWithBufs_418b00 ((am_fn_void)0x418b00)
#define Obj4b4188_FillTable4f75e8FromArray218Slots_418bc0 ((am_fn_void)0x418bc0)
#define LoadMissionStatsAndResetArmyTotals_419430 ((am_fn_void)0x419430)
#define Army_InitAllSlots_4199e0 ((am_fn_void)0x4199e0)
#define Input_ReadJoystickState_4fe178 ((am_fn_void)0x41f990)
#define Input_DispatchJoystickBindings ((am_fn_void)0x41fef0)
#define Input_PollJoystickAxesAndFireBoundKeys ((am_fn_void)0x4200a0)
#define SetSubState_420610 ((am_fn_ecx)0x420610)
#define Rec4fe4c0_GetEntryWord6ByGameStateKeys ((uint16_t (*)(void))0x423250)
#define Ai_ResetAndLoadDefaults ((am_fn_this)0x423570)
#define Load_RunInitStagesWithProgress ((am_fn_int)0x424480)
#define PlayState_FreeResources_424500 ((am_fn_void)0x424500)
#define Game_InitStatsAndEvents_424910 ((am_fn_void)0x424910)
#define State69dbcc_FreeAll_424960 ((am_fn_void)0x424960)
#define PlayState_DrawFrame_424ab0 ((am_fn_ecx)0x424ab0)
#define PlayState_ScrollViewportAndRefreshWidgets_424b80 ((am_fn_void)0x424b80)
#define Table4d8108_MuteActiveCategories ((am_fn_void)0x424bb0)
#define Audio_OpenAndDispatchPendingFlags ((am_fn_void)0x424c00)
#define Net_InitPacketDescriptors ((am_fn_void)0x424ce0)
#define Net_SendPacket1_4254c0 ((am_fn_ecx_edx)0x4254c0)
#define Obj4b4188_StoreSlotAndSendPacket_425630 ((am_fn_ecx)0x425630)
#define Obj4b4188_QueryIntoGrowableBuffer ((AM_THISCALL int32_t (*)(struct NetConnection *))0x426630)
#define fn_427260_GetTickCount ((am_fn_void)0x427260)
#define Obj4b4188_ResetTimers_4271e0 ((am_fn_this)0x4271e0)
#define Map_InitCellGridState ((am_fn_void)0x42aca0)
#define Set_g_60c2e0_Clear_g_60c2e4_ThenForward_Map60c2e4_SetIfBuffersAllocated_WithEcx0_42b8f0 ((AM_FASTCALL uint32_t (*)(uint32_t))0x42b8f0)
#define ObjE4Table67b498_ClearAndCreateAll_434930 ((am_fn_void)0x434930)
#define Table67b498_FreeAllEntryBuffers ((am_fn_void)0x434970)
#define Obj4385d0_AllocBuildEntryList ((void *(*)(void))0x4385d0)
#define Obj691960_ReleaseImageAndFree ((am_fn_this)0x438ac0)
#define Obj691960_UpdateEntryFlags_439080 ((am_fn_this)0x439080)
#define Grid691a00_Init ((am_fn_void)0x43a360)
#define Lists691968_FreeAllNodesThenTable691a00 ((am_fn_void)0x43a3d0)
#define Globals6969e0_Init ((am_fn_void)0x43e630)
#define Global6969e0_Zero_43e650 ((am_fn_void)0x43e650)
#define Set_g_696eb4_43ea90 ((am_fn_void)0x43ea90)
#define Progress_DrawBar_441990 ((am_fn_ecx_edx)0x441990)
#define Game_SetFlagsAndSendPacket_441ef0 ((am_fn_void)0x441ef0)
#define Obj696eac_Free ((am_fn_void)0x443120)
#define Obj696eac_CreateForSelectedRecordTable ((am_fn_void)0x443300)
#define Obj696eac_SubmitTextEntryIfPresent_443780 ((am_fn_void)0x443780)
#define ObjectsDat_Release ((am_fn_void)0x445220)
#define Army_GetObj4490d0 ((AM_FASTCALL struct Obj4490d0 *(*)(intptr_t))0x4490d0)
#define Objects_InitSlotTablesAndTwoLists ((am_fn_void)0x44e9b0)
#define RecArrays_FreeAllLists ((am_fn_void)0x44e9f0)
#define Script_RegisterGameObjects ((am_fn_void)0x451ca0)
#define Set_g_6a547c_Zero_4611e0 ((am_fn_void)0x4611e0)
#define LoadObjects_Misc_airs ((am_fn_void)0x461bd0)
#define Globals6a5638_ReleaseImagesAndReset ((am_fn_void)0x461cc0)
#define FreeBuf6a5944AndReleaseGlobals ((am_fn_void)0x462650)
#define Obj6a5944_CallCallbackThenFn4206a0 ((am_fn_void)0x463840)
#define Obj6a5944_CallCallback_463870 ((am_fn_void)0x463870)
#define GameState_EnterStatSubState ((am_fn_void)0x465870)
#define GameState_ResetScreenAndInstallHandlerTableBySubState ((am_fn_void)0x4658b0)
#define ScreenPlayOptions_Enter ((am_fn_void)0x465920)
#define G6a5944_ReleaseAndClear ((am_fn_void)0x465970)
#define Screens_LoadImageOrTitleLegal ((am_fn_void)0x4684b0)
#define Obj6a5944_IsStateInSet ((am_fn_int)0x468510)
#define GameWnd                        CMainFrame
#define GameWnd_fn_4088e0              CMainFrame_fn_4088e0
#define GameWnd_GetWindowHandle        CMainFrame_GetWindowHandle
#define GameWnd_OnKeyUp                CMainFrame_OnKeyUp
#define GameWnd_OnLButtonDown          CMainFrame_OnLButtonDown
#define GameWnd_OnLButtonUp            CMainFrame_OnLButtonUp
#define GameWnd_OnRButtonUp            CMainFrame_OnRButtonUp
#define GameWnd_OnMouseMove            CMainFrame_OnMouseMove
#define GameWnd_OnTimer                CMainFrame_OnTimer

#define Obj6a5944_GetStateIndex  ((uint32_t (*)(void))0x4626e0)
#define Obj6a5050_ValidateEnteredName  ((AM_THISCALL int32_t (*)(struct Obj6a5050 *))0x462af0)
#define a_code_464280 ((void *)0x464280)
#define a_code_463aa0 ((void *)0x463aa0)
#define a_code_4634b0 ((void *)0x4634b0)
#define Obj6a5050_EndTextEntry  ((AM_THISCALL uint32_t (*)(struct Obj6a5050 *))0x4603a0)
#define Obj6a5050_Clear_4608f0  ((AM_THISCALL uint32_t (*)(struct Obj6a5050 *))0x4608f0)
#define Obj6a5944_SetFlagsOnAllGroupsAndItems  ((uint32_t (*)(void))0x4638c0)
#define Obj6a5944List_SetStateZeroExcept_468360  ((AM_THISCALL uint32_t (*)(struct Obj6a5050 *))0x468360)
#define Obj6a5944List_SetStateZeroExcept_4683a0  ((AM_THISCALL uint32_t (*)(struct Obj6a5050 *))0x4683a0)
#define Obj6a5050_SetField10  ((AM_FASTCALL uint32_t (*)(struct Obj6a5050 *, int32_t))0x45e930)
#define Obj6a5050_BeginNameEntry  ((AM_THISCALL uint32_t (*)(struct Obj6a5050 *))0x460200)
#define Obj6a5050_BeginNameEntryAppendCursor  ((AM_THISCALL uint32_t (*)(struct Obj6a5050 *))0x460400)
#define Obj6a5050_EnterMode2IfIdle  ((AM_THISCALL uint32_t (*)(struct Obj6a5050 *))0x460940)
#define Obj6a5050_EnterMode3IfIdle  ((AM_THISCALL uint32_t (*)(struct Obj6a5050 *))0x460970)
#define Obj4b4188_GetArray218Entry_418bb0  ((AM_THISCALL uint32_t (*)(uint32_t))0x418bb0)
#define g_6a6488_Set_46a7d0  ((AM_THISCALL uint32_t (*)(int32_t))0x46a7d0)
#define UpdatePlayerStats ((AM_FASTCALL uint32_t (*)(int32_t, uint32_t, int32_t))0x46a7e0)
#define Audio_CreateSoundBufferFromWave  ((AM_FASTCALL int32_t (*)(uint32_t, int32_t, uint32_t, uint32_t))0x40f390)
#define Audio_CreateStreamingBufferFromWave  ((AM_FASTCALL int32_t (*)(uint32_t, int32_t, uint32_t, uint32_t))0x410d50)
#define Voice_CreateBufferFromWave  ((AM_FASTCALL int32_t (*)(uint32_t, int32_t, uint32_t, uint32_t))0x468b50)
#define ObjE4_SelectEntryById_414440  ((AM_FASTCALL uint32_t (*)(struct ObjE4 *, uint16_t))0x414440)
#define fn_43a270_edx ((AM_FASTCALL uint32_t (*)(uint32_t, uint32_t))0x43a270)
#define PlayState_Scroll_43f430  ((uint32_t (*)(void))0x43f430)
#define Table4e3ac8_ReleaseAllFlaggedEntries  ((uint32_t (*)(void))0x40fab0)
#define MousePoint_Delta_40e1e0 ((AM_FASTCALL uint32_t (*)(int16_t, int16_t, int16_t *, int16_t *))0x40e1e0)
#define MousePoint_AddDeltaClamped ((AM_FASTCALL uint32_t (*)(int16_t, int16_t))0x43f210)
#define fn_472b20 ((int (*)(int))0x472b20)
#define Text_ReadQuotedString_422d80 ((AM_FASTCALL uint32_t (*)(char *, uint32_t))0x422d80)
#endif

#define imp_ImageList_GetImageCount (*(int (WINAPI **)(void *))0x6ae8d0)
#define imp_ImageList_Create (*(void *(WINAPI **)(int, int, UINT, int, int))0x6ae8d8)
#define imp_ImageList_Add (*(int (WINAPI **)(void *, HBITMAP, HBITMAP))0x6ae8f4)

#define Script_ParsePadsAndEvents ((AM_FASTCALL int32_t (*)(char *))0x45a640)
#define fn_45a640 Script_ParsePadsAndEvents

struct CArchive;
#define lib_CArchive_ReadCount  ((AM_THISCALL uint32_t (*)(struct CArchive *))0x4941fd)
#define fn_4941fd lib_CArchive_ReadCount
#define lib_CArchive_WriteCount ((AM_THISCALL void (*)(struct CArchive *, uint32_t))0x4941cf)

#define lib_CFile_ctor    ((AM_THISCALL void (*)(void *))0x490d95)
#define lib_CFile_Open_member ((AM_THISCALL int32_t (*)(void *, const char *, uint32_t, void *))0x490fbe)
#define lib_CFile_dtor    ((AM_THISCALL void (*)(void *))0x490edf)
#define lib_ExceptionLink_ctor ((AM_THISCALL void (*)(void *))0x491a70)
#define lib_CArchive_ctor ((AM_THISCALL void (*)(struct CArchive *, void *, uint32_t, int32_t, void *))0x493d83)
#define lib_CArchive_dtor ((AM_THISCALL void (*)(struct CArchive *))0x493e5f)

#define fn_4941cf lib_CArchive_WriteCount

#define fn_46da68_create ((AM_STDCALL HRESULT (*)(HINSTANCE, DWORD, IDirectInputA **, void *))0x46da68)

#define a_46da50 ((const DIDATAFORMAT *)0x46da50)
#define a_46d9c0 ((const DIDATAFORMAT *)0x46d9c0)

#define a_46c9a0 ((const DIDATAFORMAT *)0x46c9a0)

#define fn_423710_log ((void (*)(const char *fmt, ...))Nop_423710)

#define fn_414d90_original ((AM_FASTCALL uint32_t (*)(struct ObjE4 *, int32_t, int32_t, uint32_t))0x414d90)

#define Bitmap_EncodeRowRuns_Offsets16_original \
    ((AM_FASTCALL uint32_t (*)(const uint8_t *, struct DibImage *, int32_t, int32_t, \
                               uint32_t, const uint8_t *))0x404880)

#define Bitmap_EncodeRowRuns_Offsets32_original \
    ((AM_FASTCALL uint32_t (*)(const uint8_t *, uint8_t **, int32_t, int32_t, \
                               int32_t, const uint8_t *))0x404730)

#define lib_CDialog_OnOK ((AM_THISCALL uint32_t (*)(void *))0x48d6ba)

#endif
