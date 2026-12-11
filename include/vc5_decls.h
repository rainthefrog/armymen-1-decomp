#ifndef AM_VC5_DECLS_H
#define AM_VC5_DECLS_H

struct ActionState;
struct AiDefaultLeafRecord;
struct AiDefaultRecord;
struct AiDefaultSubRecord;
struct AiKeyEntry;
struct __single_inheritance App;
struct Army;
struct ArmyItem;
struct AsfObjectRecord;
struct BitmapInfo256;
struct Box16;
struct CArchive;
struct __single_inheritance CCmdUI;
struct CFileFind;
struct CMainFrame;
struct __single_inheritance CObArray;
struct __single_inheritance CObject;
struct __single_inheritance CSpriteCatalog;
struct CSpriteSequence;
struct CSpriteSequenceMember;
struct CWndControl;
struct CatalogSlotTable;
struct CellByteMap;
struct CellGrid;
struct CellMask810;
struct CompoundEvent;
struct ConnectionDlg;
struct CrtFile;
struct Dashboard;
struct DashboardDescriptor;
struct DashboardEntry;
struct DibImage;
struct Display;
struct Dlg108;
struct DlgMap4a0fe0Obj;
struct DriveManager;
struct DriveNode;
struct Entry46b0e0;
struct EventListNode;
struct EventNameCount;
struct EventNameEntry;
struct EventSwitchNode;
struct Fn43a950Object;
struct __single_inheritance Game;
struct GameWnd;
struct GdiObjectPair;
struct HBITMAP__;
struct HDC__;
struct HitRegion;
struct IDirectDrawSurface;
struct IDirectSoundBuffer;
struct Image;
struct ImageLoadEntry;
struct IndexLinkNode;
struct KeyDispatchEntry;
struct ListBoxDialog;
struct MapObject;
struct MapView;
struct Mask16;
struct Msg424e30;
struct Msg425330;
struct NamedBitmapRecord;
struct NetConnection;
struct NetPlayerRecord;
struct NetQueue;
struct NetQueueNode;
struct Node691968Owner;
struct NodePool;
struct Obj42f120;
struct Obj42ff20;
struct Obj431e70;
struct Obj4490d0;
struct Obj450880;
struct Obj45cc50;
struct Obj45ddb0Arg;
struct Obj4634f0;
struct Obj463580This;
struct Obj4678c0;
struct Obj46b040;
struct Obj46b080;
struct Obj46bf50Source;
struct Obj46c390;
struct Obj4b4188;
struct Obj696eacInitRecord;
struct __single_inheritance Obj696eacKind4Data;
struct Obj696eacPos16;
struct Obj6a5050;
struct Obj6a5944;
struct __single_inheritance ObjE4;
struct ObjE4Image;
struct ObjE4SeqTable;
struct ObjE4SortNode;
struct ObjHead;
struct __single_inheritance ObjUntyped;
struct ObjectAnimation;
struct ObjectMsg;
struct Pair434450;
struct PathFollower;
struct PathLine;
struct PathResult;
struct PixelSurface;
struct Point16;
struct PoolNode;
struct Projectile;
struct Rec404e70Rect;
struct Rec4273e0;
struct Rec429400Table;
struct Rec42e950Area;
struct Rec445a50;
struct Rec45d000;
struct Rec45d060;
struct Rec45d990;
struct Rec462e70;
struct Rec4c8c20;
struct ScenarioGroupArmy;
struct ScriptPad;
struct ScriptPadList;
struct ScriptToken;
struct SightedObject;
struct SlotPoolEntry;
struct __single_inheritance SmackMovie;
struct SoundBufferRecord;
struct SoundRecord;
struct SoundVoice;
struct StateAnimator;
struct TargetNode;
struct ThingToDo;
struct Trooper;
struct Vehicle;
struct Weapon;
struct tagPOINT;
struct tagPOINTS;
struct tagRECT;
struct tagSIZE;
typedef struct CString CString;
typedef struct CStringData CStringData;

typedef uint32_t (ObjUntyped::*CellCallback44a5e0)(void);
typedef uint32_t (ObjUntyped::*CellCallback44aca0)(void);

struct am_fnaddr {
    void *v;
    operator void *() const { return v; }
    operator unsigned int() const { return (unsigned int)v; }
    operator unsigned long() const { return (unsigned long)v; }
    operator int() const { return (int)v; }
    operator long() const { return (long)v; }
    operator CellCallback44a5e0() const { return *(CellCallback44a5e0 *)&v; }
};
template <class P> inline am_fnaddr am_fnaddr_of(P p) { am_fnaddr r; r.v = *(void **)&p; return r; }
template <class M> inline M am_pmf_at(const void *p, M *) { M m; *(const void **)&m = p; return m; }

#define AM_METHODS_ActionState \
    void Obj4395b0_Free(void); \
    uint32_t Obj4395b0_SetPointAndDir_4396c0(uint32_t xy); \
    void Obj_CollectHitsAndVisitSurroundingCells_439800(void); \
    uint32_t Obj_GetPtr1cField10_43a2e0(void);

#define AM_METHODS_AiDefaultLeafRecord \
    uint32_t SetField0To5SaveAsfUnlessGameField94_418dd0(void);

#define AM_METHODS_App \
    uint32_t CWinApp_Destruct(void); \
    uint32_t App_Destructor(void); \
    uint32_t App_MessageLoop(void); \
    uint32_t App_InitInstance(void); \
    uint32_t App_Constructor(void);

#define AM_METHODS_Army \
    void Army_ReleaseItems(void);

#define AM_METHODS_ArmyItem \
    uint32_t ArmyItem_41dd10(void); \
    uint32_t ArmyItem_43b660(void); \
    uint32_t ArmyItem_43b6c0(void); \
    uint32_t Obj_GetId_43b780(void); \
    uint32_t ArmyItem_ClearObj43b480_43b810(void); \
    int32_t Obj_MaxOf427b50OverSlotsB4(void); \
    void Item_Release_41bec0(void); \
    void ArmyItem_SetField0xa4ToMinus2_41cbd0(void); \
    uint32_t ArmyItem_IsTargetWithinRange_41bfc0(void); \
    uint32_t ArmyItem_Dispatch_41b350(void); \
    void Item_UpdatePosition_41cd80(void); \
    uint32_t Obj_SetAngle8TowardLinkTargetIfInRange_438260(void); \
    uint32_t ArmyItem_41b3d0(void); \
    void ArmyItem_ChooseDestinationAndRequestWaypoint_41c2c0(void); \
    uint32_t ArmyItem_ReturnE4Field4OrField94_41c490(void); \
    uint32_t GetE4Field4OrField94_41c500(void); \
    uint32_t ArmyItem_FindCellCenter_41c570(void); \
    int32_t ArmyItem_ReplacePos94Cell98ByDistanceOrRand_41c630(void); \
    uint32_t Obj_SetSlotMaxGlobalsAndFindCells_41d3a0(void); \
    uint32_t ArmyItem_41d570(uint32_t pos); \
    uint32_t NetMsg_RecvSubtype11h(void); \
    uint32_t Item_GetName(void); \
    uint32_t FormatUnitString(void); \
    uint32_t ArmyItem_41bb80(uint32_t pos); \
    uint32_t ArmyItem_41d250(uint32_t target_pos); \
    uint32_t ArmyItem_Clear278AndUpdateFollowTargetsOfOthers_43b790(uint32_t target); \
    void List696858_AppendLinkedObjOrMembers(void); \
    void Net_SendMsgType0xc(void); \
    void ArmyItem_4373c0(void); \
    void ArmyItem_43c0b0(void); \
    void ArmyItem_43baf0(void);

#define AM_METHODS_AsfObjectRecord \
    uint32_t ObjAsf_ApplyRecordToObject(void);

#define AM_METHODS_CArchive \
    uint32_t lib_CArchive_ReadCount(void); \
    void lib_CArchive_WriteCount(uint32_t); \
    void lib_CArchive_ctor(void *, uint32_t, int32_t, void *); \
    void lib_CArchive_dtor(void); \
    struct CArchive * CArchive_ReadDword_429210(uint32_t *out);

#define AM_METHODS_CFileFind \
    struct CFileFind * lib_CFileFind_CFileFind(void); \
    void fn_46dd00(void);

#define AM_METHODS_CMainFrame \
    void CMainFrame_fn_4088e0(const void *); \
    void CMainFrame_401720(void); \
    uint32_t CMainFrame_EnterFullScreen(void); \
    uint32_t CMainFrame_4089c0(uint32_t arg_2); \
    uint32_t CMainFrame_409b10(void); \
    uint32_t Timing_EventsPerSecondFromOldestTick(void); \
    uint32_t MainFrame_ClearGameFlagsAndRestoreSurfaces(void); \
    uint32_t KeyBinding_DispatchKey(const struct KeyDispatchEntry *rec, uint32_t value, uint32_t arg); \
    void CMainFrame_4094b0(void); \
    void CMainFrame_OnChar(uint32_t ch, uint32_t rep, uint32_t flags); \
    void CMainFrame_OnKeyUp(uint32_t key, uint32_t repeat, uint32_t flags); \
    uint32_t CMainFrame_SetKeyDispatchTable_4089b0(uint32_t arg_2); \
    uint32_t CMainFrame_CMainFrame(void); \
    uint32_t CMainFrame_4079b0(CString *title); \
    void Gfx_ReleaseDDrawObjectsAndRestoreDisplayMode(void); \
    uint32_t KeyBinding_ProcessKey(uint32_t arg1, uint32_t arg2, uint32_t arg3); \
    void CMainFrame_OnLButtonDown(uint32_t flags, int32_t x, int32_t y); \
    uint32_t Display_Init(void); \
    uint32_t CMainFrame_WindowProc(uint32_t message, uint32_t wParam, int32_t lParam); \
    uint32_t CMainFrame_4088a0(void); \
    struct tagRECT * MainFrame_CenterWindowAndCursor(struct tagRECT *out_rect);

#define AM_METHODS_CObArray \
    void CObArray_Destruct(void); \
    void thunk_CObArray_Destructor_428140(void);

#define AM_METHODS_CSpriteCatalog \
    uint32_t CSpriteCatalog_428100(uint8_t arg_2); \
    void SpriteCatalog_Release(void); \
    uint32_t Obj_DeleteAllInObArray1c(void); \
    uint32_t CSpriteCatalog_428080(void); \
    uint32_t SpriteCatalog_SetFlags(uint32_t arg_2); \
    uint32_t CSpriteCatalog_428360(struct CArchive *ar); \
    uint32_t CSpriteCatalog_SetupSlotsFromTable_428580(struct CatalogSlotTable *table); \
    void CSpriteCatalog_428150(void); \
    uint32_t CSpriteCatalog_428250(struct CArchive *ar); \
    void CSpriteCatalog_428900(void);

#define AM_METHODS_CSpriteSequence \
    uint32_t CSpriteSequence_428ad0(uint8_t arg_2); \
    struct CSpriteSequence * CSpriteSequence_428a20(void); \
    uint32_t CSpriteSequence_428b20(void); \
    void CSpriteSequence_428c30(struct CArchive *archive);

#define AM_METHODS_CSpriteSequenceMember \
    void DwordArray_Serialize(struct CArchive *ar); \
    void CSpriteSequenceMember_Destructor(void);

#define AM_METHODS_CWndControl \
    uint32_t Wnd_DefaultThenRedraw_44fae0(uint32_t a2, uint32_t a3);

#define AM_METHODS_CompoundEvent \
    uint32_t Event_FormatParticipantDescriptions(void);

#define AM_METHODS_ConnectionDlg \
    uint32_t Dialog_InitServiceProvider(void); \
    uint32_t wrap_SendMessageA_44f5c0(void); \
    uint32_t ConnectionDlg_Cmd3f9_ApplySelectedItem(void);

#define AM_METHODS_CrtFile \
    uint32_t ValidateRiffWave(void);

#define AM_METHODS_Dashboard \
    uint32_t Obj696eac_BlitImageAndEachFlaggedEntry_440210(void); \
    uint32_t Obj696eac_BltAndDrawEnabledEntries(void);

#define AM_METHODS_DashboardEntry \
    uint32_t Obj696eacEntry_BltAndDraw_43ffa0(void); \
    void FlaggedEntry_BlitText_43fd40(void);

#define AM_METHODS_Display \
    uint32_t Display_Flip_Entry(void); \
    void Obj507e18_SetField0(int32_t value); \
    uint32_t Display_Flip(void);

#define AM_METHODS_Dlg108 \
    uint32_t Dlg_OnCommand1017_ApplyRadioChoice(void);

#define AM_METHODS_DlgMap4a0fe0Obj \
    uint32_t DlgMap4a0fe0_OnCancel_4505d0(void);

#define AM_METHODS_DriveManager \
    uint32_t fn_420b80(uint32_t a2); \
    uint32_t StrList_RemoveByString(const char *path); \
    uint32_t Obj420820_DestroyNodesAndCStrings(void); \
    uint32_t StrListNode_FindFileMatch(struct DriveNode *search); \
    struct DriveManager * Obj420740_InitFromCwd(const char *target); \
    uint32_t StrList_FindOrAppendNode(uint32_t a2); \
    struct DriveNode * StrList_FindNodeByString(const char *path); \
    uint32_t File_FindFirstMatch(CString *directory, struct DriveNode *search); \
    int32_t DriveManager_420b50(uint32_t a2); \
    uint32_t DriveManager_FindCdromByVolumeLabel(char *target);

#define AM_METHODS_DriveNode \
    void StrListNode_DestroyStrings(void);

#define AM_METHODS_Game \
    uint32_t Game_SetFlags(uint32_t bits); \
    uint32_t Game_ClearFlags(uint32_t bits); \
    uint32_t Game_GetFlags(void); \
    int Game_GetState(void); \
    int Game_GetPrevState(void); \
    int GameState_GetSubState(void); \
    int GameState_GetPrevSubState(void); \
    void GameState_RunHandler(void); \
    void Game_CallHandler14(void); \
    void Game_TickCountdown(void); \
    intptr_t Game_CallHandler0c(void); \
    void Game_SetState(int state); \
    void GameState_SetSubState(int sub_state); \
    struct Game * Game_Construct(void); \
    void Game_Destruct(void); \
    void Game_ToggleField24(void); \
    void Game_ToggleField28(void); \
    void Game_Nop_423f20(void); \
    uint32_t Game_ToggleMute_423ba0(void); \
    uint32_t Btn_Back_4634b0(void); \
    uint32_t List4fe4c0_SelectRecordFromField38AndEnterState4(void); \
    int NullState_Handler0c(void); \
    void NullState_Handler14(void); \
    int InitState_Handler0c(void); \
    void InitState_Handler14(void); \
    int InitPlayState_Handler0c(void); \
    void InitPlayState_Handler14(void); \
    int PlayState_Handler0c(void); \
    void PlayState_Input(void);

#define AM_METHODS_GdiObjectPair \
    uint32_t Palette_SetCurrent(void); \
    void GdiObjectPair_Release(void);

#define AM_METHODS_Image \
    void Image_Release(void); \
    void ObjSlots_DecrementRef(void);

#define AM_METHODS_ListBoxDialog \
    uint32_t OnInitDialog_4506e0(void);

#define AM_METHODS_MapObject \
    void Rec4e30ec_ClearPosAndGridMask_40e560(void); \
    uint32_t Net_SendMsgType2(void); \
    void Obj_ClearByte4_458b30(void); \
    int32_t Script_ProcessItemScript(void); \
    uint32_t Rec4e30ec_IfF68Is9AndF6aIs11ClearPosElse41ef00_437720(void); \
    void Rec4e30ec_ApplyDamageToSelectorGroup_432100(void);

#define AM_METHODS_MapView \
    uint32_t Obj691960_UpdateEntryFlags_439080(void); \
    uint32_t Obj_CallBltToPrimaryWithField5e_438fa0(void); \
    long double FloatMinusS5eDivF50PlusG4e2ff8_439050(float value); \
    long double Obj_ShortField5ePlusScaledOffsetFromGlobal4e2ff8_438ff0(float value); \
    long double Obj_ShortField5cPlusScaledOffsetFromGlobal4e2ff4_438fc0(float value); \
    uint32_t Obj_PlotTimedRecordsOnLockedBackSurface(void); \
    long double FloatMinusS5cDivF4cPlusG4e2ff4_439020(float arg_2); \
    uint32_t Image_LoadCentered(void); \
    uint32_t Obj691960_ReleaseImage_438a90(void);

#define AM_METHODS_Msg425330 \
    void Net_AppendMsgToSendBuffer(void);

#define AM_METHODS_NetConnection \
    int32_t Obj4b4188_QueryIntoGrowableBuffer(void); \
    uint32_t Obj4b4188_ResetTimers_4271e0(void); \
    int32_t Net_CreatePlayerAndRegister(uint32_t arg_2, int32_t arg_3, uint32_t arg_4, uint32_t arg_5); \
    uint32_t Net_EnumSessions_426560(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5); \
    uint32_t Obj4b4188_GetArray218Entry(int32_t arg_2); \
    uint32_t Obj4b4188_FindIndexInArray218(int32_t arg_2); \
    uint32_t Obj_GetField240ByIndex_427060(int32_t arg_2); \
    uint32_t Obj4b4188_LookupByKey(int32_t arg_2); \
    uint32_t Timing_UpdateTickStats(void); \
    uint32_t StoreOneInDwordArrayAt4ByIndex_427470(int32_t arg_2); \
    uint32_t RemovePlayer_427630(int32_t arg_2); \
    uint32_t NetConnection_NoFlaggedSlot_427780(void); \
    uint32_t RegSetValueExA_Succeeded(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4); \
    int32_t Net_ReceiveTracked(void *from, uint32_t to, uint32_t flags, void *data, void *size); \
    uint32_t Net_ConnectFromLobby(void); \
    uint32_t Event_InvokeCallbacksForRecord(void); \
    uint32_t Timing_RatePerSecondFromTickRing(void); \
    uint32_t fn_427440(int32_t idx); \
    uint32_t ClearDwordAtIndexFrom4_427480(int32_t index); \
    uint32_t NetConnection_EnumConnections_4265e0(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5); \
    uint32_t Net_ResetConnection_426f00(void); \
    uint32_t Obj4b4188_GetArray218Entry_426f60(int32_t arg_2); \
    uint32_t Obj4b4188_SetSlots_426fe0(uint32_t arg_2, int32_t arg_3); \
    int32_t NetConnection_GetSlotStatus_427410(int32_t idx); \
    uint32_t fn_427490(void); \
    uint32_t AllValidSlotsHaveFlag2bc_4277d0(void); \
    uint32_t Obj_Call446390ThenPlaySound8b_439970(void); \
    uint32_t Obj_FreeBufferAndReleaseInterface(void); \
    void * Net_CreateDirectPlay(int32_t arg_2); \
    uint32_t Net_DestroyPlayerAndClearId(void); \
    uint32_t fn_426c10(void); \
    uint32_t Net_SetSessionDesc(uint32_t a2, uint32_t a3); \
    int32_t Net_OpenSessionJoin(void *arg_2); \
    uint32_t fn_426be0(uint32_t a2, uint32_t a3, uint32_t a4); \
    uint32_t Net_SendTracked(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5); \
    uint32_t CheckRegValue(uint32_t a, uint32_t b, uint32_t c); \
    uint32_t RegSetValueExA_Succeeded_427860(uint32_t a, uint32_t b, uint32_t c);

#define AM_METHODS_NetPlayerRecord \
    int32_t Samples32_Average(void);

#define AM_METHODS_NetQueue \
    uint32_t Obj_GetField4Field14OrZero_4327e0(void); \
    int32_t NetQueue_GetCount_432790(void); \
    struct NetQueueNode * Net_Queue_PopHead(void); \
    uint32_t MutexList_Walk_432a80(void);

#define AM_METHODS_NodePool \
    void LinkedRecArray_FreeRecordsOutsideRect4e2fd4(void); \
    void LinkedRecArray_FreeAll(void); \
    struct PoolNode * LinkedRecArray_AppendRecord(void); \
    void RecArray_UpdateAllByType(void);

#define AM_METHODS_Obj4490d0 \
    uint32_t Obj_Table50504cShortOfMaxSlotValue_41d4b0(void); \
    uint32_t Obj_SetField68From6a547cBits_447480(void); \
    uint32_t Obj4490d0_ReleaseAndNotify_448590(void); \
    uint32_t Army_CycleWeaponSlotUntilSet(void); \
    uint32_t ObjHead_MoveListNodeIfPosChanged(void); \
    void Obj_Free0x268And0x2c_ZeroShort1c_448650(void); \
    uint32_t Obj4490d0_ForEachNearVehicle_431420(void); \
    int32_t fn_4466e0(void); \
    uint32_t Obj_PlaySoundIfField4Nonzero_40d500(void); \
    uint32_t SetPaddedRectFromPoint_40e400(void); \
    uint32_t Map_FindCell_41d350(void); \
    uint32_t Obj4490d0_UpdateTargetAngle_430b80(void); \
    uint32_t Obj4490d0_ChooseActionByDistanceToPoint_431170(uint32_t target_xy); \
    uint32_t Obj4490d0_ArmyUnit_431400(void); \
    uint32_t Obj_VisitSurroundingCells(void); \
    uint32_t Obj_SetField68From6a547cBits_447290(void); \
    uint32_t Obj_StoreFireRangeAngleAndKind_447d80(void); \
    uint32_t Obj_UpdateRect2E0FromViewport_4498f0(void); \
    uint32_t Obj_ClearFlag0Field7c_46c500(void); \
    void Obj4490d0_ChooseMoveActionTowardDest_430bb0(void); \
    int32_t Rec_GetCurPercentOfMax_4183f0(void); \
    void Weapon_SetTargetAngle_431220(void); \
    void Obj4490d0_FireOrUseCurrentWeapon_447c30(void); \
    void DeployUnit_Init(void); \
    void Obj4490d0_UnlinkAndPlaceAtNearbyCell(void);

#define AM_METHODS_Obj450880 \
    uint32_t Dlg699bc0_ShowMode0_SelectFirstGetSel(void);

#define AM_METHODS_Obj45cc50 \
    uint32_t Campaign_ClearCountersAndLoadFiles(void); \
    uint32_t Obj_PropagateBit200ToBit0OfChildren_45de90(void); \
    uint32_t Obj45d100_CallEachChildUntilNonzero(void); \
    uint32_t fn_45cfb0(void); \
    uint32_t fn_45cfd0(void); \
    uint32_t fn_45cff0(void); \
    uint32_t fn_45d0f0(void); \
    uint32_t Obj45cd10_ReleaseImageAndChildrenThenFree(void); \
    uint32_t Obj6a5944Entry_RedrawDirtyWithChildren(void); \
    uint32_t Obj45d5a0_BlitOrColorFillRect(void); \
    int32_t LoadCampaignFiles(void); \
    uint32_t Obj_SetTextAndFlagsForFirstNIndices_45dd60(int32_t count); \
    uint32_t PtrList_ClearLow2BitsIfBit0x200_45de50(void); \
    uint32_t Obj_SetField3cOfChildrenAndField9c_45df70(void); \
    uint32_t Obj6a5944Entry_DrawLabelText(void); \
    uint32_t Array6a4e40_SetFlagsOnFirstMatchAndChildren(void); \
    struct Box16 * Obj45cc50_GetBox_45d0a0(void);

#define AM_METHODS_Obj463580This \
    uint32_t Game_InstallKeyHandlersAndResetInputDelay(void);

#define AM_METHODS_Obj4678c0 \
    int32_t Lobby_ValidateMap(void);

#define AM_METHODS_Obj6a5050 \
    int32_t Obj6a5050_ValidateEnteredName(void); \
    uint32_t Obj6a5944List_SetStateZeroExcept_468360(void); \
    uint32_t Obj6a5944List_SetStateZeroExcept_4683a0(void); \
    uint32_t Obj45e2a0_ReleaseImagesAndFree(void); \
    uint32_t Obj_GetField4_45e640(void); \
    int32_t Obj6a5050_GetStateRectPtr(void); \
    uint32_t Input_ToggleJoystickOn(void); \
    uint32_t Table4e3ac8_ToggleEntryPlayback_465110(void); \
    uint32_t Lobby_LoadRuleFile(void); \
    uint32_t BootCamp_Load_4630a0(void); \
    uint32_t MapEntry_CheckFileAndEnterScreen(void); \
    uint32_t AudioMenu_IncreaseCategory1Setting(void); \
    uint32_t AudioMenu_IncreaseCategory4Setting(void); \
    uint32_t fn_45e940(void); \
    uint32_t fn_45ead0(void); \
    uint32_t Obj_ClearG2cAndMuteFlag1Entries_464c20(void); \
    uint32_t AudioMenu_DecreaseCategory1Setting(void); \
    uint32_t AudioMenu_DecreaseCategory8Setting(void); \
    uint32_t AudioMenu_IncreaseCategory8Setting(void); \
    uint32_t AudioMenu_DecreaseCategory4Setting(void); \
    void Obj6a5944Entry_DrawIfDirty_45f020(void); \
    uint32_t Obj6a5944Entry_DrawRectColoursAndText(void); \
    uint32_t Audio_MuteFindCdromOpen_463030(void); \
    uint32_t Obj6a5050_SetPanelChildState_464d30(void); \
    uint32_t Obj6a5050_SetAndSend_4667e0(void); \
    uint32_t RulList_SetEntryTextsAndMarkCurrent(void); \
    uint32_t Obj6a5944_SetEntryStatesByRulNameMatch(void); \
    uint32_t Obj45e200_ReleaseImagesAndFree(void); \
    uint32_t Arr6a5058_RemoveItem(void);

#define AM_METHODS_Obj6a5944 \
    uint32_t Obj6a5944_Redraw_4629a0(void); \
    uint16_t fn_4627a0(void); \
    uint32_t Obj_CallOn45d100ForEachChild_462a70(void); \
    uint32_t fn_462e60(void); \
    int16_t * Obj6a5944_BltImageOrFillRect_462d90(void); \
    uint32_t Obj6a5944_SetTextOfChildrenForNonzero4fe4c0EntriesFlagsForRest_463da0(void); \
    void Obj6a5944_SetTextAndFlagsOfFourGroups_464060(void); \
    uint32_t Lobby_UpdateSelectedBitmaps(void); \
    int32_t Lobby_RevalidateMapAndLoadImage_467840(void); \
    uint32_t TextLines6a570c_DrawInChildRect(void); \
    uint32_t Obj6a5944_LoadCampaignFiles_463d40(void); \
    uint32_t Lobby_UpdateFourItemTextsFromObj4b4188_467200(void); \
    uint32_t Lobby_ScanRuleFiles(void); \
    uint32_t DrawTextBoxes6a5a50_6a5948_467c90(void); \
    uint32_t Lobby_UpdateSlotObjectStates(void);

#define AM_METHODS_ObjE4 \
    void Obj_SetHalfExtentsFromSize(void); \
    uint32_t ObjE4_ClearAndAppendRecord_418420(void); \
    uint32_t Obj_ClearWeaponElapsedMs_446110(void); \
    void ObjChain_AdvanceAnimFrames_415200(void); \
    uint32_t ObjE4_ClearCC_D0_414860(void); \
    uint32_t Obj_ReleaseEntryArrayAndFree_42d420(void); \
    uint32_t Obj413050_DrawLinkedChain(void); \
    uint32_t Obj413050_DrawLinkedList_4154c0(void); \
    uint32_t ObjChain_PositionFromParentFrameOffset(void); \
    uint32_t ObjChain_PlaceChildrenAtOwnFrameOffset(void); \
    uint32_t ObjE4_434a90(void); \
    uint32_t Obj_ClearByte26AndClearCC_43a190(void); \
    uint32_t ObjE4_ClampXYToRegionWithMargin32(void); \
    uint32_t Grid6919f8_FindCellListNodeForObj(void); \
    int32_t fn_427d20(void); \
    uint32_t ObjE4_AnyImageMaskBitSetInTileSpan_40d710(void); \
    void ObjE4_4142d0(void);

#define AM_METHODS_ObjE4SeqTable \
    void CommandList_Check(void); \
    uint32_t AnimSeq_DeleteAll(void);

#define AM_METHODS_ObjHead \
    uint32_t ObjHead_449c80(void); \
    int32_t ObjHead_44b0a0(void); \
    int32_t ObjHead_449d10(void); \
    uint32_t Obj_GetHighNibbleX4_From4e355c(void); \
    int32_t Obj_GetKindValuePlusCellNibble_449f20(void); \
    uint32_t Obj_GetPositionOrCenteredIfCellBlocked_41c120(void); \
    int32_t ObjHead_40bd90(void); \
    uint32_t ObjHead_449e90(void);

#define AM_METHODS_ObjUntyped \
    uint32_t fn_46dbab(uint8_t); \
    uint32_t fn_46dbdb(uint8_t); \
    void * fn_46dc37(void); \
    uint32_t lib_mfc_CFileFind_Close(void); \
    uint32_t lib_CFileFind_FindFile(char *, uint32_t); \
    uint8_t lib_mfc_CFileFind_GetLastAccessTime(void *); \
    uint8_t lib_mfc_CFileFind_GetLastWriteTime(void *); \
    uint8_t lib_mfc_CFileFind_GetCreationTime(void *); \
    uint32_t lib_mfc_CFileFind_IsDots(void); \
    int32_t lib_CFileFind_FindNextFile(void); \
    uint32_t fn_46e065(uint32_t); \
    uint32_t fn_46e229(uint16_t); \
    uint32_t fn_46e250(uint32_t); \
    uint32_t fn_46e276(void *); \
    uint32_t fn_46e2a9(void *); \
    uint32_t fn_46e2db(uint8_t); \
    uint32_t fn_46e2fe(void *); \
    uint32_t fn_46e32d(void); \
    uint32_t fn_46e3af(uint32_t, uint32_t); \
    uint32_t fn_46e3f5(void); \
    uint32_t fn_46e3fc(uint32_t, uint32_t); \
    uint32_t fn_46e442(void); \
    uint32_t fn_46e449(uint32_t, uint32_t); \
    uint32_t fn_46e48f(void); \
    uint32_t fn_46e496(uint32_t, uint32_t); \
    uint32_t fn_46e4dc(void); \
    uint32_t lib_mfc_CDC_ExtTextOutA(int32_t, int32_t, uint32_t, void *, char *, uint32_t, void *); \
    int32_t lib_mfc_CDC_TabbedTextOutA(void *, int32_t, int32_t, char *, int32_t, int32_t, void *, int32_t); \
    uint32_t fn_46e689(int32_t, uint32_t, void *, int32_t, int32_t, int32_t, int32_t, int32_t); \
    int32_t lib_mfc_CDragListBox_Dragging(uint32_t, uint32_t); \
    uint32_t lib_mfc_CDragListBox_DrawInsert(int32_t); \
    uint32_t lib_mfc_CDragListBox_OnChildNotify(int32_t, uint32_t, void *, void *); \
    uint32_t fn_46eaa7(uint32_t, uint32_t, uint32_t, uint32_t); \
    int32_t lib_mfc_CToolBarCtrl_AddBitmap_46eb18(int32_t, void *); \
    uint32_t lib_mfc_CToolBarCtrl_AddBitmap_46eb4c(uint32_t, uint32_t); \
    uint32_t lib_mfc_CToolBarCtrl_SaveState(void *, char *, char *); \
    uint32_t lib_mfc_CToolBarCtrl_RestoreState(void *, char *, char *); \
    uint32_t lib_mfc_CToolBarCtrl_AddString(void *); \
    uint32_t lib_mfc_CToolBarCtrl_OnCreate(uint32_t); \
    uint32_t fn_46ec32(uint32_t, uint32_t, uint32_t, uint32_t); \
    int32_t lib_mfc_CStatusBarCtrl_GetBorders(void *, void *, void *); \
    uint32_t fn_46edd3(int32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t fn_46ee07(uint32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CListCtrl_InsertColumn(uint32_t, uint32_t, uint32_t, int32_t, int32_t); \
    uint32_t lib_mfc_CListCtrl_InsertItem(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t); \
    int32_t lib_mfc_CListCtrl_HitTest(uint32_t, uint32_t, void *); \
    uint32_t lib_mfc_CListCtrl_SetItem(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CListCtrl_GetItemText_46f060(uint32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CListCtrl_GetItemData(uint32_t); \
    uint32_t fn_46f0ea(int32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t fn_46f118(uint32_t); \
    uint32_t fn_46f1e1(uint32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CTreeCtrl_GetItemImage(uint32_t, void *, void *); \
    uint32_t lib_mfc_CTreeCtrl_GetItemState(uint32_t, uint32_t); \
    uint32_t lib_mfc_CTreeCtrl_GetItemData(uint32_t); \
    uint32_t lib_mfc_CTreeCtrl_ItemHasChildren(uint32_t); \
    int32_t lib_mfc_CTreeCtrl_SetItem(void *, uint32_t, char *, int32_t, int32_t, uint32_t, uint32_t, int32_t); \
    uint32_t lib_mfc_CTreeCtrl_InsertItem(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t); \
    void * lib_mfc_CTreeCtrl_HitTest(uint32_t, uint32_t, void *); \
    uint32_t fn_46f4bd(uint32_t); \
    uint32_t fn_46f575(uint32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t fn_46f612(uint32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t fn_46f753(uint32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t fn_46f7c4(uint32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t fn_46f838(int32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t fn_46f866(uint32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t fn_46f90c(uint32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t fn_46f980(int32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t fn_46f9e8(uint32_t, uint32_t, uint32_t, uint32_t); \
    int32_t fn_46faed(void); \
    int32_t fn_46fb87(void); \
    int32_t lib_mfc_CImageList_Create_46fbe3(int32_t, int32_t, uint32_t, int32_t, int32_t); \
    uint8_t fn_46fca0(int32_t); \
    uint8_t lib_mfc_CImageList_Read(uint32_t); \
    uint32_t lib_mfc_CImageList_Write(uint32_t); \
    uint32_t lib_mfc_CListBox_GetCurSel(void); \
    uint32_t fn_46ffcd(void); \
    uint32_t fn_46ffda(uint32_t); \
    uint32_t fn_47071d(void); \
    uint32_t lib_crt_type_info_dtor(void); \
    uint32_t lib_mfc_CToolTipCtrl_Create(int32_t, uint32_t); \
    uint32_t lib_mfc_CToolTipCtrl_DestroyToolTipCtrl(void); \
    uint32_t lib_mfc_CToolTipCtrl_OnAddTool(uint32_t, void *); \
    uint32_t lib_mfc_CToolTipCtrl_AddTool_488e3a(uint32_t, uint32_t, int32_t, uint32_t); \
    uint32_t lib_mfc_CToolTipCtrl_AddTool_488e88(uint32_t, uint16_t, int32_t, uint32_t); \
    uint32_t lib_mfc_CToolTipCtrl_DelTool(uint32_t, uint32_t); \
    uint32_t lib_mfc_CToolTipCtrl_GetText(uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CToolTipCtrl_GetToolInfo(int32_t, uint32_t, uint32_t); \
    uint8_t lib_mfc_CToolTipCtrl_HitTest(int32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CToolTipCtrl_SetToolRect(uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CToolTipCtrl_UpdateTipText_489045(uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CWnd_EnableToolTips(int32_t); \
    uint32_t lib_mfc_CSimpleException_InitString(void); \
    uint32_t lib_mfc_CTime_ctor_4897ba(int32_t, int32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CTime_ctor_489806(uint16_t, uint16_t, uint32_t); \
    uint32_t lib_mfc_CTime_ctor_48986f(void *, uint32_t); \
    uint32_t lib_mfc_CTime_ctor_4898bb(void *, uint32_t); \
    uint32_t lib_mfc_CTimeSpan_Format(uint32_t, void *); \
    uint32_t lib_CObArray_CObArray(void); \
    uint32_t lib_CObArray_SetSize(int32_t, int32_t); \
    int32_t fn_489e24(int32_t); \
    uint32_t fn_489e8a(void); \
    uint32_t fn_489ed0(int32_t, uint32_t); \
    uint32_t fn_489ef7(int32_t, uint32_t, int32_t); \
    uint32_t lib_mfc_CObArray_Serialize(int32_t); \
    uint32_t lib_CPtrArray_CPtrArray(void); \
    uint32_t lib_CPtrArray_SetSize(int32_t, int32_t); \
    int32_t fn_48a207(int32_t); \
    uint32_t fn_48a26d(void); \
    uint32_t fn_48a2b3(int32_t, uint32_t); \
    uint32_t fn_48a2da(int32_t, uint32_t, int32_t); \
    uint32_t fn_48a3ed(uint32_t); \
    uint32_t fn_48a42c(void); \
    uint32_t fn_48a47f(uint32_t, uint32_t); \
    uint32_t fn_48a4d4(void *); \
    uint32_t fn_48a4ed(uint32_t); \
    uint32_t fn_48a517(uint32_t); \
    int32_t fn_48a589(void); \
    uint32_t fn_48a64d(void *); \
    uint32_t fn_48a6a6(int32_t, void *); \
    uint32_t lib_mfc_CPlex_FreeDataChain(void); \
    uint32_t fn_48a742(int32_t, int32_t); \
    uint32_t fn_48a788(void); \
    uint32_t lib_mfc_CMapPtrToPtr_NewAssoc(void); \
    uint32_t fn_48a830(void *); \
    uint32_t fn_48a849(uint32_t, void *); \
    uint32_t lib_mfc_CMapPtrToPtr_GetValueAt(uint32_t); \
    uint32_t fn_48a8d0(int32_t); \
    uint32_t fn_48a920(uint32_t); \
    uint32_t lib_mfc_CMapPtrToPtr_GetNextAssoc(void *, void *, void *); \
    uint32_t fn_48aa17(int32_t, int32_t); \
    uint32_t fn_48aa5d(void); \
    uint32_t fn_48aae2(void); \
    uint32_t fn_48ab42(void *); \
    uint32_t fn_48ab6b(char *, void *); \
    uint32_t fn_48ac09(uint32_t); \
    uint32_t fn_48ac6b(char *); \
    uint32_t fn_48acd3(void *, uint32_t, void *); \
    uint32_t lib_CWinApp_Run(void); \
    uint32_t lib_mfc_CWinApp_WinHelpA(uint32_t, uint32_t); \
    uint8_t lib_mfc_CWinApp_OnIdle(int32_t); \
    uint32_t lib_mfc_CWinApp_DevModeChange(char *); \
    uint32_t lib_mfc_CWinThread_CreateThread(uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CWinThread_Run(void); \
    uint8_t lib_mfc_CWinThread_OnIdle(int32_t); \
    uint32_t lib_mfc_CWinThread_DispatchThreadMessageEx(int32_t); \
    uint32_t lib_CWinThread_PumpMessage(void); \
    uint32_t lib_mfc_CCmdTarget_ctor(void); \
    uint32_t lib_mfc_CCmdTarget_OnCmdMsg(uint32_t, uint32_t, int32_t, uint32_t); \
    uint32_t lib_mfc_CCmdTarget_OnFinalRelease(void); \
    uint32_t lib_mfc_CCmdUI_ctor(void); \
    uint32_t lib_mfc_CCmdUI_Enable(int32_t); \
    uint32_t lib_mfc_CCmdUI_SetCheck(uint32_t); \
    uint32_t lib_mfc_CCmdUI_SetRadio(int32_t); \
    uint32_t lib_mfc_CCmdUI_SetText(char *); \
    uint32_t lib_mfc_CCmdUI_DoUpdate(void *, int32_t); \
    uint32_t lib_mfc_CWnd_CheckRadioButton(int32_t, int32_t, int32_t); \
    uint32_t lib_CWnd_GetDlgItem(int32_t); \
    uint32_t lib_mfc_CWnd_GetDlgItemInt(int32_t, void *, int32_t); \
    uint32_t lib_CWnd_GetDlgItemText(int32_t, char *, int32_t); \
    uint32_t lib_CWnd_SendDlgItemMessage(int32_t, uint32_t, uint32_t, void *); \
    uint32_t lib_mfc_CWnd_SetDlgItemInt(int32_t, uint32_t, int32_t); \
    uint32_t lib_CWnd_SetDlgItemText(int32_t, char *); \
    uint32_t lib_mfc_CWnd_IsDlgButtonChecked(int32_t); \
    int32_t lib_mfc_CWnd_ScrollWindowEx(int32_t, int32_t, void *, void *, int32_t, void *, uint32_t); \
    uint32_t lib_mfc_CWnd_IsDialogMessageA(void *); \
    uint32_t lib_mfc_CWnd_GetStyle(void); \
    uint32_t lib_mfc_CWnd_GetExStyle(void); \
    uint32_t lib_CWnd_ModifyStyle(uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CWnd_ModifyStyleEx_48c24a(uint32_t, uint32_t, uint32_t); \
    uint32_t lib_CWnd_SetWindowText(char *); \
    uint32_t lib_mfc_CWnd_MoveWindow(int32_t, int32_t, int32_t, int32_t, int32_t); \
    uint32_t lib_CWnd_SetWindowPos(int32_t, int32_t, int32_t, int32_t, int32_t, uint32_t); \
    uint32_t lib_CWnd_ShowWindow(int32_t); \
    uint32_t lib_mfc_CWnd_IsWindowEnabled(void); \
    uint32_t lib_mfc_CWnd_EnableWindow(int32_t); \
    uint32_t lib_CWnd_SetFocus(void); \
    uint32_t lib_mfc_CWnd_GetDSCCursor(void); \
    uint32_t lib_mfc_CWnd_AttachControlSite_48c50d(void *); \
    uint32_t lib_mfc_CWnd_AttachControlSite_48c53d(int32_t); \
    uint32_t fn_48c588(void); \
    uint32_t lib_CString_CString_const_CString(void *); \
    uint32_t lib_mfc_CString_AllocBuffer(int32_t); \
    uint32_t lib_mfc_CString_Release_48c609(void); \
    uint32_t lib_mfc_CString_Empty(void); \
    uint32_t lib_mfc_CString_CopyBeforeWrite(void); \
    uint32_t lib_mfc_CString_AllocBeforeWrite(int32_t); \
    uint32_t fn_48c6d3(void); \
    uint32_t lib_mfc_CString_AllocCopy(void *, int32_t, int32_t, int32_t); \
    uint32_t lib_CString_CString_LPCSTR(char *); \
    uint32_t lib_mfc_CString_ctor(int32_t); \
    uint32_t lib_mfc_CString_AssignCopy(int32_t, uint32_t); \
    uint32_t lib_mfc_CString_op_assign_48c81a(void *); \
    uint32_t lib_mfc_CString_op_assign_48c890(int32_t); \
    uint32_t lib_mfc_CString_ConcatCopy(int32_t, uint32_t, int32_t, uint32_t); \
    uint32_t lib_mfc_CString_ConcatInPlace(int32_t, uint32_t); \
    int32_t lib_mfc_CString_GetBuffer(int32_t); \
    uint32_t lib_mfc_CString_ReleaseBuffer(int32_t); \
    int32_t lib_mfc_CString_GetBufferSetLength(int32_t); \
    uint32_t lib_mfc_CString_LockBuffer(void); \
    int32_t fn_48cc24(uint32_t); \
    uint32_t fn_48cc43(void); \
    uint32_t fn_48cc55(void); \
    uint32_t fn_48cc67(void); \
    uint32_t fn_48cc79(int32_t, uint8_t); \
    uint32_t fn_48cc92(void); \
    uint32_t fn_48cca6(void); \
    uint32_t fn_48ce51(uint32_t, int32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CDialog_ctor_48ced6(void); \
    uint32_t fn_48cef8(uint8_t); \
    uint32_t fn_48cf14(void); \
    uint32_t lib_mfc_CDialog_Create(char *, uint32_t); \
    uint32_t lib_mfc_CDialog_CreateIndirect_48cfed(uint32_t, int32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CDialog_ctor_48d29e(uint32_t, uint32_t); \
    uint32_t lib_CDialog_CDialog(uint32_t, uint32_t); \
    uint32_t lib_mfc_CDialog_PreModal(void); \
    uint32_t lib_mfc_CDialog_PostModal(void); \
    uint32_t lib_CDialog_EndDialog(uint32_t); \
    int32_t lib_mfc_CDialog_HandleInitDialog(uint32_t, uint32_t); \
    uint32_t lib_CDialog_OnInitDialog(void); \
    uint32_t lib_mfc_CDialog_CheckAutoCenter(void); \
    uint32_t lib_mfc_CWnd_ctor_48d8c6(void); \
    void * fn_48d8f0(uint32_t); \
    uint32_t lib_mfc_CWnd_ctor_48d90c(uint32_t); \
    uint32_t lib_CWnd_Default(void); \
    uint8_t lib_mfc_CWnd_Attach(int32_t); \
    int32_t lib_mfc_CWnd_Detach(void); \
    uint8_t lib_mfc_CWnd_CreateEx_48e215(uint32_t, char *, char *, uint32_t, int32_t, int32_t, int32_t, int32_t, void *, void *, void *); \
    uint32_t lib_mfc_CWnd_dtor(void); \
    uint32_t lib_mfc_CWnd_OnDestroy(void); \
    uint32_t lib_mfc_CWnd_OnNcDestroy(void); \
    int32_t lib_CWnd_DestroyWindow(void); \
    uint32_t lib_mfc_CWnd_DefWindowProcA(uint32_t, uint32_t, void *); \
    uint32_t lib_mfc_CWnd_OnToolHitTest(uint32_t, uint32_t, void *); \
    uint32_t lib_mfc_CWnd_GetWindowTextA(uint32_t); \
    uint32_t lib_mfc_CMenu_TrackPopupMenu(uint32_t, int32_t, int32_t, int32_t, void *); \
    uint32_t lib_mfc_CWnd_OnMeasureItem(uint32_t, void *); \
    uint32_t lib_mfc_CWnd_OnNTCtlColor(uint32_t, uint32_t); \
    uint32_t lib_CWnd_WindowProc(uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CTestCmdUI_ctor(void); \
    uint32_t lib_mfc_CWnd_OnCommand(uint32_t, int32_t); \
    uint32_t lib_mfc_CWnd_OnNotify(uint32_t, void *, uint32_t); \
    int32_t lib_mfc_CWnd_GetParentFrame(void); \
    uint32_t lib_mfc_CWnd_GetTopLevelParent(void); \
    uint32_t lib_mfc_CWnd_GetParentOwner(void); \
    uint32_t lib_mfc_CWnd_ActivateTopParent(void); \
    int32_t lib_mfc_CWnd_GetTopLevelFrame(void); \
    uint32_t fn_48f6d2(int32_t, int32_t, int32_t); \
    uint32_t lib_mfc_CWnd_GetScrollPos(uint32_t); \
    uint32_t lib_mfc_CWnd_SetScrollRange(int32_t, int32_t, int32_t, int32_t); \
    uint32_t fn_48f75d(int32_t, void *, void *); \
    uint32_t lib_mfc_CWnd_EnableScrollBarCtrl(int32_t, uint32_t); \
    uint32_t lib_mfc_CWnd_SetScrollInfo(int32_t, void *, int32_t); \
    int32_t lib_mfc_CWnd_GetScrollInfo(int32_t, void *, uint32_t); \
    uint32_t lib_mfc_CWnd_ScrollWindow(int32_t, int32_t, void *, void *); \
    uint32_t lib_mfc_CWnd_RepositionBars(uint32_t, uint32_t, uint32_t, int32_t, void *, void *, int32_t); \
    uint32_t lib_mfc_CWnd_HandleFloatingSysCommand(uint32_t, int32_t); \
    uint32_t lib_mfc_CWnd_SendChildNotifyLastMsg(uint32_t); \
    uint32_t lib_mfc_CWnd_OnChildNotify(uint32_t, uint32_t, void *, void *); \
    uint32_t lib_mfc_CWnd_OnSysColorChange(void); \
    uint32_t lib_mfc_CWnd_OnSettingChange(uint32_t, uint32_t); \
    uint32_t lib_mfc_CWnd_OnWinIniChange(uint32_t); \
    uint32_t lib_mfc_CWnd_OnDevModeChange(uint32_t); \
    int32_t lib_mfc_CWnd_OnDisplayChange(uint32_t, int32_t); \
    uint32_t lib_mfc_CDataExchange_ctor(uint32_t, uint32_t); \
    uint32_t lib_mfc_CWnd_CenterWindow(int32_t); \
    uint16_t lib_mfc_CWnd_ExecuteDlgInit_49054b(void *); \
    int32_t lib_mfc_CWnd_RunModalLoop(uint8_t); \
    uint32_t lib_mfc_CFrameWnd_IsTracking(void); \
    uint32_t lib_mfc_CWnd_SubclassCtl3d(int32_t); \
    uint32_t lib_mfc_CWnd_SubclassDlg3d(uint32_t); \
    uint32_t lib_mfc_CWnd_UnsubclassWindow(void); \
    uint32_t lib_mfc_CObject_IsKindOf(uint32_t); \
    uint32_t lib_mfc_CRuntimeClass_IsDerivedFrom(int32_t); \
    uint8_t lib_CMenu_Attach(int32_t); \
    int32_t lib_CMenu_Detach(void); \
    int32_t lib_CMenu_DestroyMenu(void); \
    char * fn_490fbe(char *, uint32_t, int32_t); \
    uint32_t lib_mfc_CFile_Read(void *, uint32_t); \
    uint32_t lib_mfc_CFile_Write(void *, uint32_t); \
    uint32_t lib_mfc_CFile_Close(void); \
    uint32_t lib_mfc_CFile_Abort(void); \
    uint32_t lib_mfc_CFile_SetLength(uint32_t); \
    uint32_t lib_mfc_CFile_GetLength(void); \
    uint32_t fn_491333(void); \
    uint32_t lib_mfc_CException_ctor(void); \
    uint32_t fn_4919d6(uint32_t); \
    uint32_t lib_CException_Delete(void); \
    uint32_t lib_mfc_CException_ReportError(uint32_t, int32_t); \
    uint32_t fn_491a70(void); \
    uint32_t lib_mfc_CString_vector_deleting_dtor(uint8_t); \
    uint32_t lib_mfc_CRecentFileList_Add(uint32_t); \
    uint32_t lib_mfc_CRecentFileList_Remove(int32_t); \
    uint32_t lib_mfc_CRecentFileList_GetDisplayName(uint32_t, int32_t, char *, int32_t, uint32_t); \
    uint32_t lib_mfc_CRecentFileList_WriteList(void); \
    uint32_t lib_mfc_AUX_DATA_UpdateSysColors(void); \
    uint32_t lib_mfc_AUX_DATA_UpdateSysMetrics(void); \
    uint32_t lib_mfc_CHandleMap_DeleteTemp(void); \
    uint32_t lib_mfc_CDialogTemplate_ctor_49268c(int32_t); \
    uint32_t lib_mfc_CDialogTemplate_ctor_4926bb(void *); \
    uint32_t lib_mfc_CDialogTemplate_SetTemplate(uint32_t, int32_t); \
    uint32_t fn_49275c(void); \
    uint32_t fn_4927bf(void); \
    uint32_t lib_mfc_CDialogTemplate_HasFont(void); \
    uint32_t lib_mfc_CDialogTemplate_GetFont_49296c(uint32_t, uint32_t); \
    uint32_t lib_mfc_CDialogTemplate_SetFont(char *, uint16_t); \
    uint32_t lib_mfc_CDialogTemplate_GetSizeInDialogUnits(void *); \
    uint32_t lib_mfc_CFile_GetStatus_492e5b(void *); \
    uint32_t lib_mfc_CArchive_CheckCount(void); \
    uint32_t lib_mfc_CArchive_WriteObject(void *); \
    int32_t lib_CArchive_ReadObject(int32_t); \
    uint32_t lib_mfc_CArchive_WriteClass(int32_t); \
    uint32_t lib_mfc_CRuntimeClass_Store(uint32_t); \
    uint32_t lib_mfc_CArchive_Abort(void); \
    uint32_t lib_mfc_CArchive_Close(void); \
    int32_t lib_CArchive_Read(int32_t, uint32_t); \
    uint32_t lib_CArchive_Write(int32_t, uint32_t); \
    uint32_t lib_mfc_CArchive_Flush(void); \
    uint32_t lib_CArchive_FillBuffer(uint32_t); \
    uint32_t lib_mfc_CDC_ctor(void); \
    uint8_t lib_mfc_CDC_Attach(int32_t); \
    int32_t lib_mfc_CDC_Detach(void); \
    uint32_t lib_mfc_CDC_StartDocA(char *); \
    int32_t lib_mfc_CDC_RestoreDC(int32_t); \
    uint32_t lib_mfc_CDC_SelectStockObject(void *); \
    uint32_t fn_49491d(void *); \
    uint32_t fn_494970(void *); \
    uint32_t fn_4949c3(void *); \
    void * fn_494a16(void *); \
    uint32_t fn_494a86(uint32_t); \
    int32_t fn_494abe(int32_t); \
    int32_t fn_494af6(int32_t); \
    int32_t fn_494b2e(int32_t); \
    int32_t fn_494b66(int32_t); \
    uint32_t fn_494b9e(uint32_t); \
    int32_t fn_494bd6(int32_t); \
    uint32_t fn_494c0e(void *, int32_t, int32_t); \
    uint32_t fn_494c5a(void *, int32_t, int32_t); \
    uint32_t fn_494ca6(void *, int32_t, int32_t); \
    uint32_t fn_494cf2(void *, int32_t, int32_t, int32_t, int32_t); \
    uint32_t fn_494d4a(void *, int32_t, int32_t); \
    uint32_t fn_494d96(void *, int32_t, int32_t); \
    uint32_t fn_494de2(void *, int32_t, int32_t); \
    uint32_t fn_494e2e(void *, int32_t, int32_t, int32_t, int32_t); \
    int32_t fn_494e96(int32_t); \
    int32_t fn_494ee4(int32_t, int32_t, int32_t, int32_t); \
    int32_t fn_494f2e(void *); \
    int32_t fn_494f7a(int32_t, int32_t, int32_t, int32_t); \
    int32_t fn_494fc4(void *); \
    int32_t fn_495010(int32_t, int32_t); \
    int32_t fn_49504e(int32_t, int32_t); \
    uint32_t fn_49508c(void *, int32_t, int32_t); \
    int32_t lib_mfc_CDC_LineTo(int32_t, int32_t); \
    uint32_t lib_mfc_CDC_SetTextAlign(uint32_t); \
    int32_t fn_495141(int32_t, int32_t); \
    int32_t fn_49517f(int32_t); \
    uint32_t fn_4951b7(uint32_t); \
    int32_t lib_mfc_CDC_ArcTo(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t); \
    int32_t fn_495247(int32_t); \
    int32_t lib_mfc_CDC_PolyDraw(void *, void *, int32_t); \
    int32_t fn_4952c8(void *, void *); \
    int32_t fn_49530e(void *); \
    int32_t fn_495346(void *, void *); \
    uint32_t lib_mfc_CDC_SelectClipPath(int32_t); \
    int32_t lib_mfc_CDC_SelectClipRgn(int32_t, int32_t); \
    int32_t lib_mfc_CDC_PlayMetaFile(void *); \
    uint32_t lib_mfc_CDC_LPtoDP(void *); \
    uint32_t lib_mfc_CDC_DPtoLP(void *); \
    void * fn_49593b(uint32_t); \
    uint32_t lib_mfc_CPaintDC_dtor(void); \
    uint8_t fn_495a38(int32_t); \
    int32_t fn_495a65(void); \
    int32_t fn_495a8f(void); \
    int32_t lib_mfc_CBrush_CreateDIBPatternBrush(void *, uint32_t); \
    uint32_t lib_mfc_CScrollView_ctor(void); \
    uint32_t fn_495e57(void); \
    uint32_t lib_mfc_CScrollView_OnPrepareDC(void *, uint32_t); \
    uint32_t lib_mfc_CScrollView_SetScaleToFitSize(uint32_t, uint32_t); \
    uint32_t lib_mfc_CScrollView_GetDeviceScrollPosition(void *); \
    uint32_t lib_mfc_CScrollView_FillOutsideRect(int32_t, int32_t); \
    uint32_t lib_mfc_CScrollView_ResizeParentToFit(int32_t); \
    uint32_t lib_mfc_CScrollView_OnSize(uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CScrollView_CenterOnPoint(int32_t, int32_t); \
    uint32_t lib_mfc_CScrollView_GetScrollBarSizes(void *); \
    uint32_t lib_mfc_CScrollView_GetTrueClientSize(void *, void *); \
    uint32_t lib_mfc_CScrollView_GetScrollBarState(int32_t, int32_t, void *, void *, void *, int32_t); \
    uint32_t lib_mfc_CScrollView_UpdateBars(void); \
    uint32_t lib_mfc_CScrollView_CalcWindowRect(void *, int32_t); \
    uint32_t lib_mfc_CScrollView_OnHScroll(uint8_t, uint32_t, int32_t); \
    uint32_t lib_mfc_CScrollView_OnVScroll(uint8_t, uint32_t, int32_t); \
    int32_t lib_mfc_CScrollView_DoMouseWheel(uint32_t, int16_t, uint32_t, uint32_t); \
    int32_t lib_mfc_CScrollView_OnScroll(uint32_t, int32_t, int32_t); \
    uint32_t lib_mfc_CScrollView_OnScrollBy(int32_t, int32_t, int32_t); \
    uint32_t lib_mfc_CView_ctor(void); \
    uint32_t lib_mfc_CView_OnCreate(void *); \
    uint32_t lib_mfc_CView_OnDestroy(void); \
    uint32_t lib_mfc_CView_OnCmdMsg(uint32_t, uint32_t, uint32_t, uint32_t); \
    int32_t lib_mfc_CView_OnMouseActivate(uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CView_GetScrollBarCtrl(int32_t); \
    uint32_t lib_mfc_CView_OnEndPrintPreview(uint32_t, uint32_t, uint32_t, uint32_t, void *); \
    uint32_t lib_mfc_CCtrlView_PreCreateWindow(int32_t); \
    uint32_t lib_mfc_CDocument_DisconnectViews(void); \
    uint32_t lib_mfc_CDocument_SetTitle(uint32_t); \
    uint32_t lib_mfc_CDocument_CanCloseFrame(uint32_t); \
    uint32_t lib_mfc_CDocument_SetPathName(uint32_t, int32_t); \
    uint32_t lib_mfc_CDocument_OnFileClose(void); \
    uint32_t lib_mfc_CDocument_DoFileSave(void); \
    uint32_t lib_mfc_CMirrorFile_Abort(void); \
    uint32_t lib_mfc_CDocument_OnNewDocument(void); \
    uint32_t lib_mfc_CDocument_OnCloseDocument(void); \
    uint32_t lib_mfc_CDocument_AddView(int32_t); \
    uint32_t lib_mfc_CDocument_RemoveView(int32_t); \
    uint32_t lib_mfc_CDocument_UpdateAllViews(void *, uint32_t, uint32_t); \
    uint32_t lib_mfc_CDocument_SendInitialUpdate(void); \
    uint32_t lib_mfc_CDocument_OnCmdMsg(uint32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CWinApp_HideApplication(void); \
    uint32_t lib_mfc_CWinApp_DoWaitCursor(int32_t); \
    int32_t lib_mfc_CWinApp_DoMessageBox(char *, uint32_t, int32_t); \
    uint32_t lib_mfc_CWinApp_AddToRecentFileList(uint32_t); \
    uint32_t lib_mfc_CWinApp_CloseAllDocuments(uint32_t); \
    uint32_t lib_mfc_CWinApp_WriteProfileInt(char *, char *, uint32_t); \
    uint32_t lib_mfc_CWinApp_WriteProfileStringA(char *, char *, void *); \
    uint32_t lib_mfc_CWinApp_WriteProfileBinary(uint32_t, char *, void *, uint32_t); \
    uint32_t lib_mfc_CWinApp_DoPromptFileName(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t fn_498c92(void); \
    uint32_t fn_498cb6(void); \
    uint8_t lib_mfc_CFrameWnd_LoadAccelTable(char *); \
    uint32_t lib_CFrameWnd_OnPaletteChanged(uint32_t); \
    uint32_t lib_mfc_CFrameWnd_OnQueryNewPalette(void); \
    uint32_t lib_mfc_CFrameWnd_OnCommandHelp(uint32_t, int32_t); \
    uint32_t lib_mfc_CFrameWnd_EndModalState(void); \
    uint32_t lib_mfc_CFrameWnd_ShowOwnedWindows(int32_t); \
    uint32_t lib_mfc_CFrameWnd_OnEnable(int32_t); \
    uint32_t lib_mfc_CFrameWnd_NotifyFloatingWindows(uint32_t); \
    uint32_t lib_CFrameWnd_Create(uint32_t, uint32_t, uint32_t, void *, int32_t, char *, uint32_t, uint32_t); \
    uint32_t lib_mfc_CFrameWnd_OnCreateHelper(uint32_t, uint32_t); \
    uint32_t lib_mfc_CFrameWnd_GetIconWndClass(uint32_t, uint16_t); \
    uint32_t lib_mfc_CFrameWnd_InitialUpdateFrame(void *, int32_t); \
    uint32_t lib_CFrameWnd_OnClose(void); \
    uint32_t lib_mfc_CFrameWnd_OnDestroy(void); \
    uint32_t lib_mfc_CFrameWnd_OnActivate(int32_t, void *, int32_t); \
    uint32_t lib_mfc_CFrameWnd_OnNcActivate(uint32_t); \
    uint32_t lib_mfc_CFrameWnd_OnSysCommand(uint32_t, uint32_t); \
    uint32_t lib_mfc_CFrameWnd_OnDropFiles(void *); \
    uint32_t lib_mfc_CFrameWnd_OnQueryEndSession(void); \
    uint32_t lib_mfc_CFrameWnd_OnEndSession(int32_t); \
    uint32_t lib_mfc_CFrameWnd_OnDDEExecute(void *, void *); \
    uint32_t lib_mfc_CFrameWnd_GetActiveView(void); \
    uint32_t lib_mfc_CFrameWnd_SetActiveView(void *, int32_t); \
    uint32_t lib_mfc_CFrameWnd_OnInitMenuPopup(int32_t, uint32_t, int32_t); \
    uint32_t lib_mfc_CFrameWnd_OnMenuSelect(uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CFrameWnd_OnEnterIdle(int32_t, uint32_t); \
    uint32_t lib_mfc_CFrameWnd_SetMessageText(uint32_t); \
    uint32_t lib_mfc_CFrameWnd_OnUpdateContextHelp(void *); \
    uint32_t lib_mfc_CFrameWnd_OnUpdateFrameTitle(int32_t); \
    uint32_t lib_mfc_CFrameWnd_UpdateFrameTitleForDocument(char *); \
    uint32_t lib_mfc_CFrameWnd_OnSetPreviewMode(int32_t, void *); \
    uint32_t lib_mfc_CFrameWnd_OnIdleUpdateCmdUI(void); \
    uint32_t lib_mfc_CFrameWnd_RecalcLayout(int32_t); \
    uint32_t lib_mfc_CFrameWnd_NegotiateBorderSpace(int32_t, void *); \
    uint32_t lib_mfc_CFrameWnd_OnSize(int32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CFrameWnd_OnRegisteredMouseWheel(int32_t, uint32_t); \
    uint32_t lib_mfc_CFrameWnd_BringToTop(int32_t); \
    int32_t lib_mfc_CControlBar_GetDockingFrame(void); \
    int32_t lib_mfc_CControlBar_IsFloating(void); \
    uint32_t fn_49ada2(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t fn_49adfc(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t fn_49ae81(int32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t lib_mfc_CListBox_OnChildNotify(int32_t, uint32_t, uint32_t, void *); \
    uint32_t lib_mfc_CListBox_GetText(uint32_t, uint32_t); \
    uint32_t lib_mfc_CComboBox_OnChildNotify(int32_t, uint32_t, uint32_t, void *); \
    uint32_t lib_mfc_CDC_DPtoHIMETRIC(void *); \
    uint32_t lib_mfc_CDC_HIMETRICtoDP(void *); \
    uint32_t lib_mfc_CDC_FillSolidRect_49b6ff(void *, uint32_t); \
    uint32_t lib_mfc_CDC_FillSolidRect_49b729(int32_t, int32_t, int32_t, int32_t, uint32_t); \
    uint32_t lib_mfc_CRect_MulDiv(void *, int32_t, int32_t); \
    uint32_t fn_49b9e1(void); \
    uint32_t fn_49b9ea(uint8_t); \
    uint32_t lib_mfc_CCommandLineInfo_ParseParamFlag(char *); \
    uint32_t lib_mfc_CCommandLineInfo_ParseParamNotFlag(uint32_t); \
    uint32_t lib_mfc_CCommandLineInfo_ParseLast(int32_t); \
    uint32_t lib_mfc_CWinApp_SaveStdProfileSettings(void); \
    uint32_t lib_mfc_CWinApp_ExitInstance(void); \
    void * fn_49c08e(uint32_t); \
    uint32_t lib_mfc_CWinThread_CommonConstruct(void); \
    uint32_t lib_mfc_AFX_THREAD_STATE_ctor(void); \
    uint32_t fn_49c352(uint8_t); \
    uint32_t fn_49c378(void); \
    uint32_t lib_mfc_AFX_MODULE_STATE_ctor(uint8_t); \
    uint32_t fn_49c481(uint8_t); \
    uint32_t fn_49c5ba(uint8_t); \
    uint32_t fn_49c72a(uint8_t); \
    uint32_t lib_mfc_CTypeLibCache_Unlock(void); \
    uint32_t lib_mfc_CSimpleList_AddHead(int32_t); \
    uint32_t lib_mfc_CSimpleList_Remove(int32_t); \
    uint32_t lib_mfc_CThreadSlotData_ctor(void); \
    uint32_t lib_mfc_CThreadSlotData_dtor(void); \
    int32_t lib_mfc_CThreadSlotData_AllocSlot(void); \
    uint32_t lib_mfc_CThreadSlotData_FreeSlot(int32_t); \
    uint32_t lib_mfc_CThreadSlotData_SetValue(int32_t, int32_t); \
    uint32_t fn_49cc32(uint8_t); \
    uint32_t fn_49cc4d(void); \
    uint32_t lib_mfc_CThreadSlotData_AssignInstance(uint32_t); \
    uint32_t lib_mfc_CThreadSlotData_DeleteValues_49cc95(void *, int32_t); \
    uint32_t lib_mfc_CThreadSlotData_DeleteValues_49cd1d(uint32_t, int32_t); \
    int32_t lib_mfc_CThreadLocalObject_GetData(void *); \
    uint32_t lib_mfc_CThreadLocalObject_GetDataNA(void); \
    uint32_t lib_mfc_CThreadLocalObject_dtor(void); \
    uint32_t lib_mfc_CProcessLocalObject_dtor(void); \
    uint32_t lib_mfc_CWinApp_SetRegistryKey_49cf27(uint32_t); \
    void * lib_mfc_CWinApp_GetAppRegistryKey(void); \
    uint32_t lib_mfc_CWinApp_GetProfileIntA(char *, char *, uint32_t); \
    uint32_t lib_mfc_AUX_DATA_ctor(void); \
    uint32_t lib_mfc_CWinApp_SetCurrentHandles(void); \
    uint32_t lib_mfc_CWinThread_dtor(void); \
    void CString_Construct(void); \
    void CString_Destruct(void); \
    void CString_AssignSz(const char *); \
    void CString_AppendSz(const char *); \
    void CString_SetAt(int, char); \
    uint32_t lib_CString_SetAt(int32_t, uint8_t); \
    uint32_t CMainFrame_GetWindowHandle(void); \
    uint32_t fn_48d6d3_this(void); \
    uint32_t Set_g_60c2e0_Clear_g_60c2e4_ThenForward_Map60c2e4_SetIfBuffersAllocated_WithEcx0_42b8f0(void); \
    struct Obj4490d0 * Army_GetObj4490d0(void); \
    uint32_t Obj6a5050_EndTextEntry(void); \
    uint32_t Obj6a5050_Clear_4608f0(void); \
    uint32_t Obj6a5050_BeginNameEntry(void); \
    uint32_t Obj6a5050_BeginNameEntryAppendCursor(void); \
    uint32_t Obj6a5050_EnterMode2IfIdle(void); \
    uint32_t Obj6a5050_EnterMode3IfIdle(void); \
    uint32_t Obj4b4188_GetArray218Entry_418bb0(void); \
    uint32_t g_6a6488_Set_46a7d0(void); \
    void lib_CFile_ctor(void); \
    int32_t lib_CFile_Open_member(const char *, uint32_t, void *); \
    void lib_CFile_dtor(void); \
    void lib_ExceptionLink_ctor(void); \
    uint32_t lib_CDialog_OnOK(void); \
    uint32_t Input_ReadMouse(void); \
    uint32_t Map_Load(void); \
    uint32_t SetSubState_420610(void); \
    uint32_t Ai_ResetAndLoadDefaults(void); \
    void Obj4b4188_StoreSlotAndSendPacket_425630(void); \
    uint32_t Obj691960_ReleaseImageAndFree(void); \
    uint32_t App_ScalarDeletingDestructor(uint8_t a2); \
    uint32_t Vtable4a1698_Destructor_4016f0(void); \
    uint32_t Table4e21c8_ReleaseAllEntriesMatchingId(void); \
    int32_t Audio_FillBufferById_401d60(void); \
    uint32_t Audio_StartEntryById(void); \
    uint32_t Audio_KillEntryTimerChainById(void); \
    uint32_t fn_4022f0(void); \
    uint32_t Table4d8108_FindEntryByIdThenCallByTypeBit_402300(void); \
    uint32_t Set_g_4e2120_AndReturn0_402400(void); \
    uint32_t Audio_RegisterHandleInFreeSlot(void); \
    uint32_t Table4d8108_FindEntryById(void); \
    uint32_t Audio_FindEntryById(void); \
    uint32_t Table4d8108_ClearEntryById(void); \
    void * NameTables_FindNameById(void); \
    int32_t Obj_DistancePercentOf1500_403190(void); \
    uint32_t Obj_DistancePercentOf1500OrDefault100(void); \
    uint32_t Audio_SetVolumeFromPercentIfValid(uint32_t arg_2); \
    uint32_t Event_PlaySoundId_4032b0(uint32_t arg_2); \
    uint32_t Rec4d8108_ReleaseByIdIfValid(void); \
    uint32_t Table4d8108_SetCount(void); \
    uint32_t SetG4e2118FromEcx_4036f0(void); \
    uint32_t Audio_CompactEntryTable(void); \
    uint32_t Point_SubtractGlobalOrigin4e2de8(void); \
    uint32_t CMainFrame_CreateObject(void); \
    uint32_t CMainFrame_407920(uint8_t arg_2); \
    uint32_t CMainFrame_407940(void); \
    uint32_t CMainFrame_407cb0(void); \
    uint32_t Display_UpdateMenuAndRects(void); \
    uint32_t CMainFrame_407eb0(void); \
    uint32_t CMainFrame_407ec0(uint32_t arg_2); \
    uint32_t Game_Shutdown(void); \
    uint32_t CMainFrame_4088c0(void); \
    uint32_t fn_4089a0(uint32_t a2); \
    uint32_t CMainFrame_4089d0(uint32_t arg_2); \
    uint32_t CMainFrame_OnLButtonUp(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4); \
    uint32_t CMainFrame_OnRButtonDown(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4); \
    uint32_t CMainFrame_OnRButtonUp(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4); \
    uint32_t GameWnd_OnMouseMove(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4); \
    void * CObject_ScalarDeletingDestructor_409390(uint8_t arg_2); \
    uint32_t CMainFrame_OnClose(void); \
    uint32_t Dlg108_Destructor_4095c0(void); \
    int32_t CMainFrame_4095d0(void); \
    uint32_t Dlg129_Destructor_409660(void); \
    uint32_t DialogDerived_409730_Destructor(void); \
    uint32_t DialogDerived_409840_Destructor(void); \
    uint32_t GameWnd_OnTimer(int32_t arg_2); \
    uint32_t Obj4a2ba4_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t Obj4a2ba4_DestructAndDestroyMenu(void); \
    uint32_t Army_FreePtrList120AndClear(void); \
    uint32_t Table4e3564_IsByteLessThan(int32_t arg_2); \
    int32_t JoinTextFiles_FreePrevious_40dab0(void); \
    int32_t ObjHeader_LoadAndFreeReplaced(void); \
    uint32_t Forward_Rect_ContainsPoint16_WithG_4e2ff4_40e690(void); \
    uint32_t File_ComputeDwordXorChecksum(void); \
    uint32_t File_ChecksumOfNamePlus_1txt(void); \
    uint32_t DirectDraw_ErrorString(void); \
    char * DirectSound_ErrorString(void); \
    char * DirectInput_ErrorString(void); \
    uint32_t Table4e3ad0_AllocAndInitEntries(void); \
    uint32_t File_OpenAndReadBlock810(void); \
    uint32_t Table4e3ad0_StopEntryBuffer(void); \
    uint32_t Audio_StopEntryByKey_40f7f0(void); \
    uint32_t Table4e3ac8_ReleaseFileTableAndBuffer(void); \
    int32_t Table4e3ad0_GetEntryFrequency(void); \
    int32_t Table4e3ad0_IdIfFoundAndCall410500Zero_40fbf0(void); \
    int32_t Table4e3ad0_GetEntryPan(void); \
    uint32_t Table4e3ac8_EntrySoundIdIsRegistered(void); \
    uint32_t Table4e3ac8_HasEntryFlag100_40fdd0(void); \
    uint32_t g_4b280c_Set_40fec0(void); \
    uint32_t Table4e3ad0_SetVolumeOnAllEntries(void); \
    uint32_t Table4e3ae4_HasEntryById(void); \
    int32_t StringTable4e3afc_GetStringById(void); \
    uint32_t Table4e3afc_ReleaseEntryFileAndBuffer(void); \
    uint32_t Table4e3b0c_AllocAndInitEntries(void); \
    uint32_t Timer_KillEntryTimerById_411530(void); \
    uint32_t Timer_KillEvent_4115c0(void); \
    int32_t Timer_FreeEntryById(void); \
    uint32_t Table4e3afc_ReleaseEntryAndClear4e3b28_411820(void); \
    int32_t Table4e3b0c_GetEntryFrequencyByKey4(void); \
    int32_t Table4e3b0c_IdIfFoundAndCall410500Zero_4118c0(void); \
    int32_t Table4e3b0c_GetEntryPanByKey4(void); \
    int32_t Table4e3b0c_FindEntryByKey0xc(void); \
    uint32_t Table4e3b0c_HasEntryWithField28(void); \
    int32_t Table4e3b08_GetEntryField44ById(void); \
    uint32_t g_4b2834_Set_4123b0(void); \
    uint32_t Audio_FreeTimerAndClearEntryById(void); \
    uint32_t Audio_ServiceEntryByIdFlags(void); \
    uint32_t Table4e3b0c_GetWord10ByKey0xc(void); \
    uint32_t g_4e3b10_Set_412580(void); \
    int32_t Gdi_DeleteObjectIfNonNull(void); \
    uint32_t ObjE4_ClearBit0ChainThenReleaseEntryArray(void); \
    void CommandList_CheckSmashed(void); \
    uint32_t Obj_FreeOwnedBlocksAndSelf(void); \
    uint32_t Map_CellIndexIfCheck41adf0AndBit8Set_416ff0(void); \
    uint32_t Table4f75e8_GetEntry_418ba0(void); \
    uint32_t Game_SetStateThreeAndSaveAsf_418d90(void); \
    uint32_t List4fe4c0_SelectRecordById(void); \
    uint32_t List4fe4c0_SelectSubRecordById(void); \
    uint32_t Rec4fe4c0Sub_SetIndexByKey_4193e0(void); \
    uint32_t Obj4490d0_GetField2d0(void); \
    int32_t PlayerTable4f91c4_SumField24ExceptIndex(void); \
    int32_t Army4f91c4_SumFirst4Dwords(void); \
    int32_t Army_SumOtherSlotsTable4f91b4(void); \
    int32_t Army_FindNextWithFirstDwordSet(void); \
    uint32_t Army_IsOccupied_41ac10(void); \
    uint32_t Map_FindCell_Callback_NoChainHit_41adb0(void); \
    int32_t fn_41b530(void); \
    uint32_t ArmyRecords_FindNextEligibleWrapping(void); \
    uint32_t ArmyItem_Unlink_41bf30(void); \
    uint32_t Obj_FindFreeCellNearOffsetPos_41c190(void); \
    uint32_t Map_UpdateFarthestCell(void); \
    uint32_t Obj_CheckDistanceAndSendMsg_41c7c0(void); \
    uint32_t Army_HasOtherArmyWhere449ab0_41d0c0(void); \
    uint32_t Map_FindCell_Callback_41d390(void); \
    uint32_t ObjHead_Distance_41d520(void); \
    int32_t Army_FindObj4490d0ByField28cOr290(void); \
    uint32_t Army_SendMsgType0x19AndFree_41e420(void); \
    uint32_t ObjId_ClearKindFlag_41e6c0(void); \
    uint32_t Army_GetRecordById_41e8e0(void); \
    uint32_t Event_ClearPosAndGridMaskOfObjId_41ef00(void); \
    uint32_t Obj_HasBits16to21Equal4Or5(void); \
    uint32_t Point_SubtractGlobalPair4fe178(void); \
    uint32_t Input_JoystickButtonName(void); \
    uint32_t Input_ReadJoystickState(void); \
    uint32_t Gfx_BltSavedRectIfOverlapping(void); \
    uint32_t Cursor_SetVisible(void); \
    uint32_t fn_420a50(void); \
    uint32_t Slot6dw_FreeBufferAndClear(void); \
    uint32_t Keyword_VIS_RANGE(void); \
    uint32_t Keyword_TROOPER_TURN_RATE(void); \
    uint32_t Keyword_TROOPER_POSE_RATE(void); \
    uint32_t Keyword_ATTACK_HUNT_RADIUS(void); \
    uint32_t Keyword_SelectUnitRecord(void); \
    uint32_t Keyword_SelectMenRecord(void); \
    uint32_t Keyword_SelectRecordMode1(void); \
    uint32_t Keyword_SelectRecordMode2(void); \
    uint32_t Keyword_CAPACITY(void); \
    uint32_t Keyword_AMMO(void); \
    uint32_t Table4ff2c4_FindOrAddAndReadRecord(void); \
    uint32_t Keyword_UNIT_POWER(void); \
    uint32_t Text_ReadIntField(void); \
    uint32_t Char_IsDigitOrSign(void); \
    uint32_t Text_IsSeparatorOrNul(void); \
    uint32_t Text_SkipLeadingBlanksAndSemicolons(void); \
    int32_t Table4fe4c0_FindRecordByWordId(void); \
    uint32_t Table691968_RevalidateNodesHavingAllFlagBits_4234c0(void); \
    uint32_t Obj_Unlink_423540(void); \
    uint32_t Obj_CallGetDword10IfNonNull_OnField0x2cIfNonNull_423560(void); \
    uint32_t fn_4235c0(void); \
    void * fn_4235d0(void); \
    void * fn_4235e0(void); \
    void * fn_4235f0(void); \
    uint32_t Table_GetRecordPtrKind2_423650(void); \
    uint32_t Table_GetRecordPtrKind0_423660(void); \
    uint32_t Table_GetRecordPtrKind1_423670(void); \
    uint32_t Game_TryEnterSubStateFromList4fe4c0_424740(void); \
    uint32_t Script_FireArmyWinsEvent_424870(void); \
    uint32_t Lobby_CheckAndPostMessage(void); \
    uint32_t Packet506b68_SendWithCode(void); \
    uint32_t g_507ac0_SetAndSendPacketIfNet_425ec0(void); \
    uint32_t Net_StoreMsgValuesInTable674268Entry(void); \
    uint32_t Net_GetCapsAndSetPacketLimits_4266f0(void); \
    uint32_t fn_426f80(void); \
    uint32_t Obj4b4188_LookupValueById(int32_t arg_2); \
    uint32_t ArmyColor_Name(uint32_t arg_2); \
    uint32_t FrameTimes_CalcFramesPerSecondFromRing_4273b0(void); \
    uint32_t SetField2ec_4274a0(uint32_t arg_2); \
    uint32_t fn_4274b0(void); \
    uint32_t ReturnArg_Ecx_427930(void); \
    uint32_t DDraw_PageLockOffscreenSurface(void); \
    int32_t fn_427b30(void); \
    uint32_t Obj_GetField0cOfPtr10_OrZero_427b40(void); \
    uint32_t Obj_Kind2SlotsMaxOrTable50504eShort_427b50(void); \
    int32_t fn_427cf0(void); \
    int32_t ArmyOfId_GetField0Plus1_427d10(void); \
    int32_t Obj416430_GetRequestedSpeed_427d30(void); \
    uint32_t Army_GetRecordField74ById(void); \
    uint32_t a_5042c4_Get_427f80(void); \
    uint32_t Item_FormatName(void); \
    uint32_t Obj4a0c08_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t fn_428330(void * arg_2); \
    uint32_t CSpriteCatalog_ReleaseImages(void); \
    uint32_t Obj4a0c38_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t CSpriteSequenceMember_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t Obj_AllocField0xe0IfNeededAndCall4300c0_4296f0(void); \
    uint32_t Forward_Obj4490d0_UpdateTargetAngle_IfWordField0x1cNonzero_429740(void); \
    uint32_t Map_ZeroIfAny3x3BlockPasses_429750(void); \
    uint32_t Map_AnyCellIn3x3BlockPasses(void); \
    uint32_t Rec4e30ec_FindPosition_42a1c0(void); \
    uint32_t Map_IsCellAtLeast0fOrVehicleBlocked(void); \
    uint32_t Grid_IsIndexInEdgeMargin(void); \
    uint32_t Map_SetBitsFromEightDirectionStepCounts(void); \
    int32_t Map_CountStepsLeftUntilCellTest(void); \
    int32_t Map_CountStepsRightUntilCellTest(void); \
    int32_t Map_CountStepsDownUntilCellTest(void); \
    int32_t Map_CountStepsUpUntilCellTest(void); \
    int32_t Map_CountStepsUpLeftUntilCellTest(void); \
    int32_t Map_CountStepsUpRightUntilCellTest(void); \
    int32_t Map_CountStepsDownLeftUntilCellTest(void); \
    int32_t Map_CountStepsDownRightUntilCellTest(void); \
    uint32_t Grid_ReturnSelfIfUnblocked_42b710(void); \
    uint32_t Grid_IsIndexInMargin_42c3f0(void); \
    uint32_t Map608424_UpdateCellAndNeighbours(void); \
    uint32_t Map608424_SetCellToOrOfNineNeighbourhoodValues(void); \
    uint32_t Flag_PowerOfTwoToIndex(void); \
    uint32_t Array2d_ZeroEntriesFreeAndReset(void); \
    uint32_t Grid_ChainHitsAtPoint_42fce0(void); \
    uint32_t Map_CellIndexIfTable608434Bit8Set_430010(void); \
    uint32_t Obj_AllocField0xe0Rec1e4AndInit_430040(void); \
    uint32_t Obj_IsDistanceWithinSlotMax_430700(void); \
    uint32_t Obj_IsDistanceWithinSlotMaxB_431030(void); \
    uint32_t ObjHead_FindNearRec_4310b0(void); \
    uint32_t Grid_ProcessHits_431b30(void); \
    int32_t Str_HexDigitValue(void); \
    uint32_t Net_CreateMutex(void); \
    uint32_t Net_MoveAllToQueue6101d0(void); \
    uint32_t Handle_Close(void); \
    uint32_t Obj_SetGlobalFlagIfMatch_4337d0(void); \
    uint32_t Buf_XorChecksumDwords(void); \
    uint32_t LoadAndFormatString(void); \
    uint32_t Net_ResetTable674268Entry(void); \
    uint32_t Table674268_AddEntry(void); \
    uint32_t Net_LookupEntryValueByFirstDword(void); \
    uint32_t Net_GetTable674268EntryDword18(void); \
    int32_t Net_AverageEntry674268Samples(void); \
    uint32_t NetMsg_SendSubtype0(void); \
    uint32_t NetMsg_SendType10Subtype11(void); \
    uint32_t NetMsg_SendSubtype2(void); \
    uint32_t NetMsg_DispatchOnSubtypeWord(void); \
    uint32_t NetMsg_HandleItemDeploy_4345c0(void); \
    uint32_t NetMsg_RecvSubtype2(void); \
    uint32_t NetMsg_RecvSubtype13h(void); \
    uint32_t ArmyItem_FreeObjE4AtField68(void); \
    uint32_t Army_UpdateRec435220EntriesByKind_436e50(void); \
    uint32_t Net_SendMsgType0xf(void); \
    uint32_t Net_SendMsgType0x10(void); \
    uint32_t Net_SendMsgType7(void); \
    uint32_t Net_AppendMsgType0x14Array218Entry_437640(void); \
    uint32_t fn_4377b0(void); \
    uint32_t Queue_RemoveFirstDwordShiftDown(uint32_t arg_2); \
    uint32_t SetThis4To1ThisCFromG4e3aa4This10To0_437b50(void); \
    uint32_t SetPoint16IfDifferent_437c80(uint32_t arg_2); \
    uint32_t ObjId_FindRecord(void); \
    uint32_t NetMsg_FindRecordAndDispatch_438580(void); \
    uint32_t BackSurface_FillRect_438b00(void); \
    uint32_t Obj691960_ClearEntriesForArmy(void); \
    uint32_t Obj691960_AddEntryIfAbsent(void); \
    int32_t Obj4395b0_Create(void); \
    uint32_t ObjId_ResolveByTypeNibble(void); \
    uint32_t Obj_ClearByte26_UpdateIfBits22to25Eq5Else447c30(void); \
    uint32_t Obj_IsField14In8To10_43a290(void); \
    uint32_t Code_Map0B0C0D(void); \
    uint32_t DList_UnlinkAndFreeNode(void); \
    int32_t fn_43acf0(void); \
    int32_t fn_43ad10(void); \
    uint32_t Obj_GetField0xcPtr4OrG4e3aa4_43af90(void); \
    int32_t Obj43b480_GetWordField0x8OfField0xc_IfField0x4In1To6_43afb0(void); \
    uint32_t fn_43afd0(void); \
    uint32_t Obj_GetField0cOfPtr10_OrZero(void); \
    uint32_t GetDword10IfNonNull_43b000(void); \
    uint32_t Obj43b480_JumpTableOnField0x4_43b020(void); \
    uint32_t Map_ColorFillSquareAtCell(void); \
    uint32_t Table4e3564_IsByteAtLeast696840(void); \
    uint32_t Round_ThisDownToShiftIfPointsFar_43b9b0(uint32_t a2, uint32_t a3); \
    uint32_t Obj43b480_ClearField2b4AfterTimeoutElseSetMode_43bdd0(void); \
    uint32_t Map_UpdateBestCellByApproxDistance_43d510(void); \
    uint32_t Obj_GetSlotIndexByKindAndType_43e790(void); \
    int32_t ArmyItems_Collect_43e840(void); \
    int32_t Obj_Table50504cToTable50504eTriangleWaveMix_43eef0(void); \
    uint32_t Viewport_SetCenterFromObj_UpdateRect2E0_43f3e0(void); \
    uint32_t Control_Scroll_Toggle_43f6c0(void); \
    uint32_t Input_DispatchShiftFlag_440ab0(void); \
    uint32_t Input_DispatchShiftFlag_440b20(void); \
    uint32_t Attack_RandText_440be0(void); \
    uint32_t DefendNow_AddTextAndSelectSlot_440c70(void); \
    uint32_t AirRecon_QueueEventAtCursor_440e50(void); \
    uint32_t Dashboard_ActivateRegion_4411c0(uint32_t arg_2, int32_t arg_3); \
    uint32_t Gfx_FillRectAndDrawWrappedText_4418a0(void); \
    uint32_t fn_441a30(void); \
    uint32_t CallSetG69195cIfKind2Owner1_441ad0(int32_t arg_2); \
    uint32_t ArmySelection_SetG69195c_441b10(void); \
    uint32_t ObjSlots_ExchangeG6968b8WithSlot_441be0(void); \
    uint32_t SetOrClearBit_g_696ed4_441d70(void); \
    uint32_t SetOrClearBit_g_696ed4_441d90(void); \
    uint32_t SetOrClearBit8OfG696ed4ByEcx1_441db0(void); \
    uint32_t Brief_ReleaseImageAndLoad(void); \
    uint32_t Brief_LoadCurrentEntryImage(void); \
    uint32_t Brief_LoadImage(void); \
    uint32_t Globals696ee4_SetFromArgAndTable4fe71c(void); \
    uint32_t File_ReadWordOrZero(void); \
    uint32_t File_Exists(void); \
    int32_t Objects_FindIndexByKey(void); \
    uint32_t Obj_FreeField20Block(void); \
    uint32_t Obj_SendMsgType7ThenCall4463b0_446390(void); \
    int32_t Obj_GetWordField0xcOfField0x20_IfBothNonNull_4466c0(void); \
    uint32_t Vehicle_GetTypeName(void); \
    void * UnitType_Name(void); \
    uint32_t TrooperType_Name(void); \
    char * GetWeaponString_446760(void); \
    uint32_t Army_ClearField0x2d0AndFreeString_4486a0(void); \
    uint32_t Map_CellIfNotBlockedAndPointWeightBelow0f_448c80(void); \
    int32_t Army0Obj_GetWeaponSlotWord0c(void); \
    int32_t Army_DecrementCounter_42e(void); \
    int32_t Army_DecrementField_42d(void); \
    int32_t Army_DecrementField_42f(void); \
    uint32_t Army_GetField128_449090(void); \
    uint32_t Obj_ClassifyTypeToCategory(void); \
    uint32_t Call_Obj_Free0x268And0x2c_ZeroShort1c_ThenGame_FreeString_449770(void); \
    uint32_t Obj4b4188_SetFlagByArrayIndex(void); \
    uint32_t Array697528_ClearEntryForItem(void); \
    uint32_t Obj_Call449a90ForSlots0To3(void); \
    uint32_t Game_FreeString(void); \
    int32_t Obj_FindOwningArmyObj4490d0_44b020(void); \
    uint32_t Net_SendMsg15(void); \
    uint32_t Army_DispatchItemByKind(void); \
    uint32_t NetMsg_ForwardToArmyObj(void); \
    void * fn_44bac0(uint8_t arg_2, int32_t arg_3); \
    uint32_t ImagePtr_ReleaseAndClear_44c020(void); \
    uint32_t List6975f8_AppendNodeFromFields4_8_10Set80000001_44d4c0(void); \
    uint32_t Pool698d88_AllocAndFillEntry_44d500(void); \
    int32_t ObjId_GetPtrByKind3Or5Or6_44d6d0(void); \
    uint32_t DlgWindowProc_NoScreenSave_44f250(int32_t arg_2, int32_t arg_3, uint32_t arg_4); \
    uint32_t Dlg129_Construct(uint32_t arg_2); \
    uint32_t Dlg129_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t Dialog_FreeListBoxDataAndEnd(void); \
    uint32_t OnMove_44f5e0(uint32_t arg_2, uint32_t arg_3); \
    uint32_t DlgWindowProc_NoScreenSave_44f610(int32_t arg_2, int32_t arg_3, uint32_t arg_4); \
    void * Dlg114_Construct(uint32_t arg_2); \
    uint32_t Dlg114_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t Dlg114_Destructor_44f690(void); \
    uint32_t OnInitDialog_44f6c0(void); \
    uint32_t DlgWindowProc_NoScreenSave_44f6d0(int32_t arg_2, int32_t arg_3, uint32_t arg_4); \
    uint32_t Dlg108_Construct(uint32_t arg_2); \
    uint32_t Dlg108_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t OnInitDialog_44f770(void); \
    uint32_t EndDialog_44f810(void); \
    uint32_t Dlg108_OnCommand1027_CheckRadio403(void); \
    uint32_t Dlg108_OnCommand1028_CheckRadio404(void); \
    uint32_t Dialog44f710_RunModalBySelector(void); \
    uint32_t Dlg131_Destructor_44fa60(void); \
    uint32_t Vtable4a15c0_Destructor_44fad0(void); \
    uint32_t DlgWindowProc_NoScreenSave_44fb10(int32_t arg_2, int32_t arg_3, uint32_t arg_4); \
    uint32_t Dlg131_Construct(uint32_t arg_2); \
    uint32_t Dlg131_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t Dialog_InitPlayerSession(void); \
    uint32_t EndDialog_44fcb0(void); \
    uint32_t GetDlgItemText_44fe60(void); \
    uint32_t GetDlgItemText_44fe80(void); \
    uint32_t OnMove_44fea0(uint32_t arg_2, uint32_t arg_3); \
    uint32_t Wnd_WindowProc_IgnoreScreenSaveSysCommand(int32_t arg_2, int32_t arg_3, uint32_t arg_4); \
    uint32_t Dlg130_Construct(uint32_t arg_2); \
    uint32_t Vtable4a15c0_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t Net_ResetAndEndDialog(void); \
    uint32_t Wnd_DefaultThenRedraw_450610(uint32_t arg_2, uint32_t arg_3); \
    uint32_t Vtable4a1698_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t OnOK_450b00(void); \
    uint32_t wrap_SendMessageA_450be0(void); \
    uint32_t InitFont(void); \
    void * Vtable4a1770_Construct(uint32_t arg_2); \
    uint32_t Vtable4a1770_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t Vtable4a1770_Destructor_451630(void); \
    uint32_t OnMove_451660(uint32_t arg_2, uint32_t arg_3); \
    void * Vtable4a1848_Construct(uint32_t arg_2); \
    uint32_t Vtable4a1848_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t Vtable4a1848_Destructor_4516d0(void); \
    uint32_t OnMove_451700(uint32_t arg_2, uint32_t arg_3); \
    uint32_t Dialog205_Ctor(uint32_t arg_2); \
    uint32_t Vtable4a1920_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t OnInitDialog_SetText455_4517e0(void); \
    uint32_t OnMove_RedrawParent_451810(uint32_t arg_2, uint32_t arg_3); \
    uint32_t EndDialog_451870(void); \
    uint32_t Vtable4a19f8_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t OnInitDialog_SetText455_451930(void); \
    uint32_t OnMove_RedrawParent_451960(uint32_t arg_2, uint32_t arg_3); \
    uint32_t EndDialog_4519c0(void); \
    uint32_t wrap_EnableWindow_4519d0(void); \
    uint32_t wrap_EnableWindow_4519e0(void); \
    int32_t Str_AtoiNonNegative(void); \
    int32_t Str_ParseDecimalTimes10_451a00(void); \
    int32_t Table699bf8_AppendEntry(void); \
    int32_t Event_ParseName(void); \
    uint32_t Table699bf4_GetByIndex(void); \
    uint32_t Script_IsBlankOrCR(void); \
    uint32_t Script_IsDelimiterChar(void); \
    uint32_t Script_ParseWeaponType(void); \
    uint32_t fn_45a3f0(void); \
    uint32_t Obj4b4188_GetSlotStatusById(void); \
    uint32_t Array6a45d0_GetByIndex(void); \
    uint32_t GameState_EnterState5(uint32_t arg_2, uint32_t arg_3); \
    uint32_t HandlerTable4c5ee8_MouseMove_45c4f0(uint32_t arg_2, uint32_t arg_3); \
    uint32_t IsResourceId(void); \
    uint32_t fn_45cde0(void); \
    int32_t AddrOfField0xA8_45ce30(void); \
    int32_t AddrOfField0xC0_45cf50(void); \
    int32_t AddrOfField0xAC_45cf90(void); \
    int32_t fn_45d050(void); \
    uint32_t fn_45d0d0(void); \
    uint32_t Arr6a4e40_AppendEntry(void); \
    uint32_t Obj_ApplyArray6a5458ByFlagBits_45d850(void); \
    uint32_t Obj45cc50_CallOnChildren_45dfb0(void); \
    uint32_t fn_45e690(void); \
    uint32_t fn_45e6e0(void); \
    int32_t fn_45e920(void); \
    int32_t Obj6a5050_GetAddrOfField0x40_45e9f0(void); \
    uint32_t Obj_DispatchEventReturnsOne_45f5b0(void); \
    uint32_t fn_45f5d0(void); \
    uint32_t Obj6a5050_SetState0_45f680(void); \
    uint32_t Obj6a5470_ResetIfPointOutside_45f690(void); \
    uint32_t Arr6a5058_AppendEntry(void); \
    uint32_t Obj_AnyOfBits0x10To0x100Set_45f750(void); \
    uint32_t Flags_GetFirstBitIndex_45f7a0(void); \
    uint32_t Obj6a5050_GetField328_45fc90(void); \
    uint32_t g_6a5050_Set_460260(void); \
    uint32_t Obj6a5050_HandleTextEditKey(void); \
    uint32_t AssignKey_4607e0(void); \
    uint32_t Input_KeyName(void); \
    char * SBTN_GetString_460a30(void); \
    uint32_t Control_AirRecon(void); \
    uint32_t Input_SaveCursorColor(void); \
    uint32_t Input_SaveMouseRight(void); \
    uint32_t Game_HandleEscapeKey_KeyEntry_461180(void); \
    int32_t Obj462740_ReleaseEntriesAndFree(void); \
    uint32_t fn_462830(void); \
    int32_t fn_462870(void); \
    int32_t fn_4628b0(void); \
    uint32_t UI_ReportMissingFile(uint32_t arg_2); \
    uint32_t Obj_SetBit800CallStateHandlerAfterAudio463030_463250(void); \
    uint32_t Btn_TypicalConfig_4636b0(void); \
    uint32_t RefreshInputRowsSetFlagsSetState_4636d0(void); \
    uint32_t Btn_ResetToDefaults_463700(void); \
    uint32_t ClearFlag6a5b68ReleaseHeldAndSetSubState0Return0_463a00(void); \
    uint32_t Title2Screen_Create_463c10(void); \
    uint32_t Arr6a4f60_FreeAllAndReleaseAudioEntries_463cc0(void); \
    uint32_t Screen_CreateFromDesc4d12d8(void); \
    uint32_t ScreenOptions_Construct(void); \
    uint32_t StopAudioAndReleaseObj_464530(void); \
    uint32_t ScreenAbout_Teardown_4645b0(void); \
    uint32_t Obj462740_ReleaseHeldAndSetSubState0(void); \
    uint32_t ScreenPlayAbout_ResetDisplayHandler(void); \
    uint32_t Audio_ToggleStreamPlayback_4651a0(void); \
    uint32_t EventTimer_ToggleRunning(void); \
    uint32_t ReleaseHeldAndSetSubState0Return1_465740(void); \
    uint32_t Screen_CreateInputBindingRows_Variant0(void); \
    uint32_t Screen_CreateInputBindingRows_Variant1(void); \
    char * KeyBinding_FindNameByScanCode(void); \
    char * ActionTable4d0380_GetNameByCodeByte(void); \
    uint32_t Screen_CreateJoystickToggle(void); \
    uint32_t Stats_DeleteAsfFiles(void); \
    void * ScreenState_Name(void); \
    uint32_t MainFrame_KillTimerResetState_4664d0(void); \
    uint32_t ScreenState6_Construct_StartTimer(void); \
    uint32_t MainFrame_KillTimerResetState_466720(void); \
    uint32_t ResetNetConnectionOpenAudioAndClearGameField0x68_4669b0(void); \
    uint32_t Net_GetPlayerStatus_4672a0(void); \
    uint32_t ClearAndTestField9cPair_467e40(void); \
    uint32_t Obj_DrawTextLinesThenTextBoxes(void); \
    uint32_t Lobby_ParseRuleFile(void); \
    uint32_t String_StripTrailingNewline(void); \
    uint32_t Voice_Init(void); \
    uint32_t Timer_KillEvent_469320(void); \
    uint32_t Timer_KillEntryTimerById_4693b0(void); \
    uint32_t IfG6a5bacReleaseEntryFileAndBufferClearG6a5bb0_469610(void); \
    int32_t Table6a5ba8_GetEntryFrequency(void); \
    int32_t Table6a5ba8_GetEntryPan(void); \
    int32_t Timer_FindEntryById(void); \
    int32_t Timer_FindEvent(void); \
    uint32_t Timer_HasEntryWithMmEventId(void); \
    int32_t Timer_GetEntryField48ById(void); \
    uint32_t Voice_ApplyVolumeToAllEntries(void); \
    uint32_t fn_46a1c0(void); \
    uint32_t Timer_KillEventByIdAndCall402b40(void); \
    uint32_t Timer_ProcessEvent_46a480(void); \
    uint32_t g_6a63b8_Set_46a5a0(void); \
    uint32_t fn_46b2e0(void); \
    uint32_t fn_46b300(void); \
    uint32_t fn_46b320(void); \
    uint32_t fn_46b340(void); \
    uint32_t fn_46b360(void); \
    uint32_t fn_46b380(void); \
    uint32_t fn_46b3a0(void); \
    uint32_t fn_46b3c0(void); \
    int32_t Table6a63e8_ContainsStringIgnoreCase(void); \
    uint32_t Table6a63e8_ClearEntryMatchingString(void); \
    uint32_t Save_WriteFlaggedObjectRecords(void); \
    uint32_t SetG6a69a0FromEcx_46c240(void); \
    uint32_t Records6a99c0_AppendAndInitFromObj_46c3d0(void); \
    int32_t TileGrid_GetCellValuePlusMaxObjValueAtPoint(void); \
    void * ObjId_Lookup(void); \
    struct ArmyItem * Army_GetItemById(void); \
    struct Obj4490d0 * ObjId_GetArmyObj4490d0(void); \
    int32_t Table50504c_GetShort_445c50(void); \
    int32_t Table50504e_GetShortByIndex_445c60(void); \
    int32_t Army_FindNextOccupied_41ac60(void); \
    uint32_t Audio_GetCategoryVolume(void); \
    long DDraw_ReleaseBackSurfaceDC_406640(void); \
    int32_t Obj4395b0_GetTable4b83b0Entry8_43a140(void); \
    int32_t Table4fe4c0_FindIndexById(void); \
    void Audio_StartOrStopSoundOfTable4fe4c0Entry(void); \
    void Audio_StartMappedSoundForCode(void); \
    void Grid507f78_DecrementByMask16(void); \
    int32_t Text_ReadNextToken(void); \
    void Ai_LoadResource(void); \
    void Rec4e30ec_ClearForKey_40e6a0(void); \
    int32_t DSBuffer_StopIfNonNull(void); \
    int32_t JoinTextFiles(void); \
    int32_t Math_Mod256_414160(void); \
    int32_t Table4e3ad0_FindEntryByKey0(void); \
    uint32_t Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970(void); \
    void Set_g_4b2878_ToTwoMinusEcxNonzero_413a20(void); \
    uint32_t Army_SetDword1OfArmy0IfArgIs1_441dd0(void); \
    uint32_t Army_SetDword2OfArmy0IfArgIs1_441df0(void); \
    uint32_t Army_SetDword3OfArmy0IfArgIs1_441e20(void); \
    uint32_t Net_CreateDirectPlayLobby(void *out); \
    int32_t Grid_CollectHitsAtPoint(void); \
    uint32_t Control_FireDispatch_441000(void); \
    uint32_t Map_DrawPixelsWeightAtLeast0f_446bb0(void); \
    void Army_CreateObjectsFromTable4fdfac(void); \
    uint32_t Net_Reset(void); \
    char * Errno_ErrorString(void); \
    uint32_t Keyword_TROOPS(void); \
    uint32_t Keyword_COLLISION(void); \
    uint32_t Keyword_DAMAGE(void); \
    uint32_t Keyword_DRIFT(void); \
    uint32_t Army_InitSargeObject(void); \
    uint32_t Table6a5bb8_LookupValueByKey(void); \
    uint32_t fn_43a950(void); \
    uint32_t Lobby_Initialize(void); \
    uint32_t LoadObjectsDat(void); \
    uint32_t Screen_CreateInputBindingRows_Variant2(void); \
    uint32_t fn_45d4a0(void); \
    uint32_t Map_KeepBestCellByDistanceScore_430910(void); \
    uint32_t ListBox_DispatchItemDataAtIndex(void); \
    uint32_t Viewport_StoreArgAndSetCenterFromObj_46bb40(void); \
    uint32_t Script_ReadQuotedNameOrNoUnit_422640(void); \
    uint32_t Screen_CreateFromDesc4d1158_StampTime(void); \
    uint32_t Keyword_SCENARIO(void); \
    uint32_t Obj_UpdateScriptPadsOnCellChange_45b0b0(void); \
    uint32_t Army_IncrementByteTable4f91a4_419e80(void); \
    int32_t Net_Init(void); \
    uint32_t List60da68_IntersectRect_42f350(void); \
    uint32_t Dialog_InitPlayerName_ImageList(void); \
    int32_t NameTables_FindNameByEntryKey(void); \
    uint32_t Timer_KillEntryTimerByKey4_4114a0(void); \
    int32_t Army_FindNextKind345ItemAtTimeA_41b8e0(void); \
    uint32_t Map_CellOrZeroIfBlocked_41d7d0(void); \
    uint32_t Army_Deploy_41e140(void); \
    uint32_t ObjId_DispatchByKind_41e300(void); \
    uint32_t Keyword_LAT(void); \
    uint32_t Keyword_MLA(void); \
    uint32_t Keyword_PERCENTAGE_DECREASE_RATE(void); \
    uint32_t Keyword_DAMAGE_DECREASE_RATE(void); \
    uint32_t Keyword_T_0_to_T_15(void); \
    uint32_t Keyword_ROCK_to_SITEMS(void); \
    uint32_t Text_FindNextSeparator(void); \
    uint32_t Net_SendPacketToPeers(void); \
    uint32_t Net_AddSlotEntry_425830(int32_t army_id, uint32_t arg2, int32_t msg_arg, uint32_t arg4, uint32_t arg5); \
    uint32_t Rects60da6c_RedrawIntersecting(void); \
    int32_t Table4b83b0_GetEntryWord2OrOneForCodes15To20_439f10(uint32_t arg_2); \
    uint32_t fn_43b010(void); \
    uint32_t Dashboard_Entry0Callback_441a60(void); \
    uint32_t File_ReadDwordOrZero(void); \
    uint32_t fn_4469f0(void); \
    uint32_t Army_GetField3f4IfField1990Set_449150(void); \
    int32_t List6975f8_RemoveNode(void); \
    uint32_t OnCancel_44f580(void); \
    uint32_t Dlg108_OnCancel(void); \
    uint32_t ResetAndCancelDialog(void); \
    uint32_t Obj699bec_StoreRecordGetTreeSelection(void *record, void *result); \
    uint32_t Dlg450220_GetItemTextAndTreeSelection(void); \
    uint32_t Dlg699bc0_ShowMode1_SelectFirstGetSel(void); \
    uint32_t Dlg699bc0_ShowMode2_SelectFirstGetSel(void); \
    uint32_t fn_4609e0(void); \
    uint32_t Army_StoreGameField_462500(uint32_t arg_2, uint32_t arg_3); \
    uint32_t ScreenSelectMission_Construct(void); \
    uint32_t Credits_Initialize_464550(void); \
    uint32_t Screen_CreateAndOpenCreditsMovie(void); \
    uint32_t Obj_SetG2cAndRestoreFlag1EntriesVolume_464bd0(void); \
    uint32_t Audio_EnableCategory8Setting_464c80(void); \
    int32_t Voice_FillBufferByEntryId(void); \
    uint32_t Object_LoadAsf(void); \
    uint32_t Table4e21c8_ReleaseFirstEntryMatchingId(void); \
    uint32_t Net_HandleSystemMessageByType(uint32_t a2, uint32_t a3); \
    void DrawObjectsInRectSorted_42ea80(void); \
    uint32_t Audio_Open(void); \
    uint32_t Palette_LoadFinal(void); \
    uint32_t Map_ReadFormHeader(void); \
    uint32_t Map_LoadTileFile(void); \
    int32_t Table4e3ad0_FreeEntryById(void); \
    int32_t Table4e3ac8_FindEntryByField14(void); \
    uint32_t Table4e3ae4_ReleaseRef(void); \
    uint32_t Audio_StartStreamingBuffer(void); \
    uint32_t Audio_UpdateStreamingBuffer(void); \
    int32_t Table4e3b0c_FindEntryByField28(void); \
    uint32_t Table4e3b0c_SetVolumeOnAllEntries(void); \
    uint32_t PlayerTable4f91c4_GetField20(void); \
    uint32_t PlayerTable4f91c4_GetField24(void); \
    int32_t PlayerTable4f91c4_SumField20ExceptIndex(void); \
    uint32_t PlayerTable4f91c4_GetField28(void); \
    uint32_t Army_GetField198c_41a3c0(void); \
    uint32_t ObjId_LookupDispatch_41e530(void); \
    uint32_t Army_SetFlagByIdKind_41e750(void); \
    uint32_t Input_InitDirectInput(void); \
    uint32_t Ai_LoadDefault(void); \
    uint32_t Keyword_TROOP_STRENGTH(void); \
    uint32_t Net_SendStringPacket(void); \
    uint32_t Audio_StartOrStopFixedSound(void); \
    uint32_t Audio_StartOrStopEntryOfTable4fe4c0(void); \
    uint32_t Net_SnapshotPlayerInfoAndSend(void); \
    uint32_t NetMsg_StorePlayerSlotsFromMessage(void); \
    uint32_t Obj_GetArmyDwordByOwnerBits_427820(void); \
    void Map_WriteEntry507f80ForCell_42c170(void); \
    uint32_t Grid_MaskOfSlotsWithMatchingObjectsAtCell(void); \
    uint32_t Obj_InsertIntoCellsByDrawOrder_42ccf0(void); \
    uint32_t Viewport_RedrawRect_42e3e0(void); \
    uint32_t Grid_CellIndexToCenterXY(void); \
    int32_t Net_FindEntryInTable674268ByFirstDword(void); \
    uint32_t Obj_FindCandidateInOffsetCells_43a770(void); \
    uint32_t Globals6969e0_SetIfArgBelow2_43e660(void); \
    uint32_t Obj696eac_ProcessTextEntryChar_43f970(void); \
    uint32_t Event_ShowBriefingAndInstallHandlers_441e70(void); \
    uint32_t LoadObjects(void); \
    uint32_t Rec4e30ec_ClearPosSetFlags64UpdateCell_4463b0(void); \
    uint32_t ClearG697540IfArmyIsOccupied_447bb0(void); \
    uint32_t Army0Obj_GetWeaponSlotFirstDword(void); \
    int32_t ArmySub124_GetField2c4ByArmyIndex(void); \
    uint32_t WeaponType_GetIndex_449980(void); \
    uint32_t ObjHead_ClearFields10_12_14_18_449cf0(void); \
    uint32_t CellCallback_GridAtLeast_44aef0(void); \
    uint32_t Text_BuildGlyphTable(void); \
    int32_t Rect_AppendRandomizedRecords_44ccb0(void); \
    uint32_t TimedEventList699268_InsertSorted(void); \
    uint32_t Net_SaveLobbyConfig(void); \
    uint32_t Dialog_InitPlayerName(void); \
    uint32_t ProviderDlg_Cmd3f9_ConnectAndSaveRegistry(void); \
    uint32_t Dlg699bc0_StopPrevStartSelectedItem_450a00(void); \
    uint32_t Dlg699bc0_FillListBoxFromModeTable(void); \
    uint32_t Script_ClassifyToken(void); \
    uint32_t Script_ParseSOBJList(void); \
    uint32_t Game_InitScriptEvents_45a790(void); \
    uint32_t Image6a4df0_GetBoundsOrNull(void); \
    uint32_t Array6a4e40_FindFirstMatching(void); \
    int32_t Obj_ForEachChildUntilNonzero_45d280(void); \
    uint32_t Arr6a4e40_RemoveEntry(void); \
    struct Obj6a5050 * Arr6a5058_FindFirstAcceptedBy45ed90(void); \
    uint32_t Obj6a5050_HandleKeyChar(void); \
    uint32_t Obj6a5050_RestoreDefaultName(void); \
    uint32_t Input_AssignKeyCode_4605b0(void); \
    uint32_t Input_LoadKeyConfig(void); \
    uint32_t Input_SetControlConfig(void); \
    uint32_t Table4e31ec_HasEntryNearPoint(uint32_t arg_2); \
    uint32_t Btn_BackReloadKeyConfig_4634f0(void); \
    uint32_t Obj6a5944_TailCallTableHandlerIfSet(void); \
    uint32_t Player_StoreNameRowAndUpdateStats(void); \
    uint32_t G4b3f70_StopAudioOfTable4fe4c0EntryById_464000(void); \
    uint32_t Obj6a5944_CreateFromDescriptor_464640(void); \
    uint32_t Game_ClearFlag8AndSetState3_464ae0(void); \
    uint32_t Audio_DisableCategory8Setting(void); \
    uint32_t ScreenStats_Construct(void); \
    uint32_t Net_ReportRemoteMapErrorForCode(void); \
    uint32_t Lobby_UpdateRule(void); \
    uint32_t StrQueue6a570c_AppendLine(void); \
    int32_t Voice_FillBufferFromStream(void); \
    int32_t Table6a5ba8_GetEntryVolume_4696b0(void); \
    struct Obj46c390 * Table6a99c0_FindByLeadingDword(void); \
    uint32_t Rec4e30ec_InitFromTable_40c0f0(void); \
    uint32_t Table4e3ac8_RestartEntryPlayback(void); \
    uint32_t File_OpenAndReadFirstBlock_410c90(void); \
    int32_t Audio_ResetStreamAndFillBuffer(void); \
    uint32_t Map_CellOrZeroIfBlockedOrKind3HitAt_41adf0(void); \
    struct ArmyItem * Army_GetRecordById(void); \
    int32_t Map_FindCell_Callback_NoArmyItem_41f1d0(void); \
    void Keyword_WEAPON(void); \
    uint32_t Keyword_CAMPAIGN(void); \
    uint32_t Text_ReadIntFieldAndStoreWord8_422880(void); \
    uint32_t Obj_SetField0x30FromPtr10Field0c_423400(void); \
    uint32_t Grid_CellBlockedTest_42a260(void); \
    uint32_t Grid691a00_AppendNodeToCellList(uint32_t arg_2); \
    struct Trooper * ObjId_FindInArmyItemSlots(void); \
    uint32_t Obj6a5944_CreateWithPlayerStats_463a20(void); \
    uint32_t DriveManager_ChdirDotThenPath(void); \
    uint32_t ObjHeader_Load(void); \
    void * CreateSystemPalette(void); \
    uint32_t Map_IsCellInBorderOrRejectedByCallback(void); \
    uint32_t Obj416430_FollowPath_430140(void); \
    int32_t Net_ReceiveMsg_432b60(void); \
    uint32_t Audio_StopEntryAndKillLinkedById_403440(void); \
    uint32_t DDraw_ColorFillRect_406410(void); \
    uint32_t Gfx_InitBitmapInfoFromSurfaceDesc_407220(void); \
    uint32_t Gfx_DDraw_Release(void); \
    uint32_t Table4e3ad0_PlayEntry(void); \
    int32_t Table4e3ac8_ReleaseEntry(void); \
    int32_t Table4e3ac8_FindEntryByKey4(void); \
    int32_t Table4e3b0c_ReleaseEntryByKey4(void); \
    uint32_t SaveMissionData(void); \
    uint32_t Army_FindFirstItem_41b800(void); \
    uint32_t Keyword_FUEL(void); \
    uint32_t Keyword_RATE_OF_FIRE(void); \
    uint32_t Keyword_MINIMUM_RANGE(void); \
    void Keyword_MAXIMUM_RANGE(void); \
    void Keyword_VELOCITY(void); \
    void Keyword_Z_VELOCITY(void); \
    void Keyword_ARMOR(void); \
    void Keyword_ACCEL(void); \
    uint32_t Keyword_BASEDOOR(void); \
    uint32_t Keyword_KEY(void); \
    uint32_t Net_SendTextPacket(void); \
    uint32_t Net_DispatchQueuedMessage(uint32_t arg_2, uint32_t arg_3); \
    uint32_t Map_SetBitsFromStepCounts_42a820(void); \
    uint32_t Viewport_BltFastTiles_42d710(void); \
    int32_t Glyph_RleEncodeFromSurface(uint32_t width, int32_t height); \
    uint32_t OnTimer_450260(int32_t value); \
    uint32_t Script_LookupKeyword(void); \
    uint32_t Input_WriteKeyConfig(void); \
    uint32_t Screen_CreateAudioChannelToggleSliderRowsFromGameFields(void); \
    uint32_t ScreenControls_Construct(void); \
    uint32_t Screen_CreateAudioChannelToggleSliderRows(void); \
    uint32_t Timer_KillMmEventAndClearFlags(void); \
    int32_t Voice_ReleaseEntryById(void); \
    uint32_t Block6a6490_GetDword1BySelector(void); \
    int32_t StopEntryById_401fe0(void); \
    int32_t Table4d8108_KillEntryById_4021c0(void); \
    int32_t Rec4d8108_ReleaseById(void); \
    int32_t NameTables_FindIdByName(void); \
    uint32_t Table4e3ad0_ClearFlagsByKey_40f820(void); \
    uint32_t Table4e3ac8_ReleaseFlaggedEntryByKey(void); \
    int32_t Table4e3ae4_FindFreeSlot(void); \
    int32_t StringTable4e3afc_GetTagById(void); \
    int32_t Audio_LockBufferAndPadSilence(void); \
    int32_t Table4e3b0c_FindEntryByKey4(void); \
    uint32_t Next_421460(void); \
    void Keyword_SPEED(void); \
    int32_t Obj4b4188_CountZeroSlots(void); \
    uint32_t List4fe4c0_IsCurrentSubRecordNameDifferent(void); \
    uint32_t Bitmap_LoadRunLengthMask(void); \
    int32_t Timer_KillEventById(void); \
    uint16_t Timer_GetEventFlags(void); \
    uint32_t Game_Init(uint32_t arg_2); \
    int32_t Table6a45d0_FindIndexByString(void); \
    uint32_t AudioMenu_DisableCategory4(void); \
    int32_t Surface_SetupTextDC(void); \
    uint32_t Obj696eac_CreateFromRecords(void); \
    int32_t Pad_GetValueById(void); \
    void Input_SelectBindingByteAndRefreshRows(void); \
    int32_t Army_SumItemField68WhereField70AtLeast2(void); \
    uint32_t Obj_Call427f60WithCode51IfB8GreaterThanB4Else4(void); \
    struct Image * Objects_LoadEntry(void); \
    uint32_t ObjHead_4625f0(uint32_t min_pos, uint32_t max_pos); \
    uint32_t File_OpenAndReadFirstBlock_468a90(void); \
    int32_t Timer_FindEntryByMmEventId(void); \
    uint32_t Script_ParseArmyType(void); \
    uint32_t Obj6a5944_CallStateHandler(void); \
    uint32_t ArmyItem_CellCenterNearProjectedPos_41f130(void); \
    uint32_t Grids_FindOverlapsInRectAllThree_42ff20(void); \
    uint32_t Net_RemovePlayer(void); \
    uint32_t Map_CellNearListedEntryOrVehicleBlocked_43d430(void); \
    uint32_t Table69a540_ContainsString(void); \
    void Audio_StartOrStopSwitch_4688a0(void); \
    uint32_t Timer_StartEventTimeSetEvent(void); \
    uint32_t ValidateEventName(void); \
    void Tiles_DrawVisible(void);

#define AM_METHODS_ObjectMsg \
    uint32_t Msg_HandleTypes1_0xF_0x10_437210(void); \
    uint32_t Deploy_4372f0(uint32_t a2); \
    uint32_t ArmyItem_DeployUnit_437320(void); \
    uint32_t FindRecordThenDispatchOnShort2_4376d0(void); \
    uint32_t Net_DispatchMessageType6ToObject(void); \
    uint32_t NetMsg_ApplyObjectRecord(void); \
    uint32_t Obj437390_DeployRecordById(void); \
    uint32_t NetMsg_UpdateArmyObj_44b410(void); \
    uint32_t Army_ForEachEntryInSizedBlock_437440(void); \
    uint32_t Obj_PlaySoundFromMsgFields_438180(void); \
    uint32_t Msg_PlaySoundFromFieldsIfValue6_4381b0(void); \
    uint32_t NetMsg_HandleConsumeKindCounter(void); \
    uint32_t NetMsg_RecvType14h_44b6d0(void); \
    uint32_t NetMsg_DispatchByType(void); \
    uint32_t NetMsg_RecvType1_44b4e0(void);

#define AM_METHODS_PathFollower \
    void Obj4377c0_SkipVisibleWaypoints_437e00(void); \
    uint32_t Obj4377c0_GetWaypoint_4378f0(uint32_t position); \
    uint32_t Obj_IsCellCrossProductNonNeg_437cb0(uint32_t position);

#define AM_METHODS_Point16 \
    uint32_t Vec2s16_AddOffsetFrom4e2de8(void);

#define AM_METHODS_Rec4273e0 \
    uint32_t fn_4233e0(void); \
    uint32_t fn_462800(void);

#define AM_METHODS_Rec429400Table \
    uint32_t Table429400_ResolveMissingValuesFromSource(struct Rec429400Table *src);

#define AM_METHODS_SightedObject \
    uint32_t Obj_Dispatch44f080_Type3(void);

#define AM_METHODS_SlotPoolEntry \
    int32_t Pool698d88_RemoveEntry(void);

#define AM_METHODS_SmackMovie \
    uint32_t Smack_ApplyPaletteToSurface(struct Obj46bf50Source *arg_2); \
    void Smack_ProcessFrame(uint32_t dst_surface); \
    uint32_t SmackVideo_ConstructAndOpen(char *path, uint32_t width, uint32_t height, uint32_t flag); \
    uint32_t Timer_StopEvent(void); \
    uint32_t Timer_StartEvent(uint32_t unused); \
    uint32_t Smack_WaitAndStep(void); \
    void Smack_BlitFrameCentered(struct IDirectDrawSurface *dst_surface); \
    void SmackVideo_SetVolume(uint32_t volume);

#define AM_METHODS_SoundVoice \
    void Voice_RefillBuffer(void);

#define AM_METHODS_StateAnimator \
    uint32_t EventAction_ResetAndSelectNext_4588f0(void); \
    void Obj4589d0_AdvanceFramesEvery67msAndApply_458940(void); \
    uint32_t Obj_SetField10FromField0Field8c_458b20(void); \
    uint32_t EventAction_SelectNext_458740(void); \
    void Obj4589d0_ApplyFrameToObject(void);

#define AM_METHODS_TargetNode \
    void List691968_UnlinkObjAndFree(void); \
    void Obj_RevalidateField14AndSetField10_43a9b0(void); \
    void Obj_LoadRecordPairByKind_43ae40(void); \
    int32_t Grid6919f8_ObjPointToCellIndex(void);

#define AM_METHODS_Trooper \
    uint32_t Obj_FreeMember26c_IfSet(void); \
    uint32_t Input_LoadKeyConfigThenCallStateHandler_463540(void); \
    uint32_t Obj_GetDwordAtField0xcPtrPlus4_43afa0(void); \
    uint32_t Obj_ApproxDistanceShortPoints_43b060(void); \
    uint32_t Obj_StorePosAndSetAction_43c810(void); \
    void ArmyItem_FreeObj4395b0Member(void); \
    uint32_t SetCurrentWeaponIndex_449950(void); \
    void Obj43b480_FireWeaponFromSpritePoint_43c150(void); \
    uint32_t GetTargetPosWithDirOffset_43daa0(void); \
    uint32_t Obj43b480_Update_43cba0(void); \
    void Obj43b480_UpdateMode_43bb30(void); \
    uint32_t Obj43b480_ForEachNearVehicle_43be10(void); \
    uint32_t Unit_PlayRandomSoundAndSendMsg(void); \
    int32_t Map_AddCellsToListOrCell_43d410(void); \
    void Obj43b480_UpdatePathThenSetModeAndPos_43d900(uint32_t target); \
    uint32_t Obj43b480_GetPosWithFrameOffset_43c300(void); \
    void Obj43b480_Remove_43d5a0(void); \
    uint32_t Obj43b480_Cell_43d7a0(uint32_t arg_2); \
    uint32_t Table4b89b0_AnyEntryPasses(void); \
    void RemapOverlayRect_43e1e0(void);

#define AM_METHODS_Vehicle \
    uint32_t Obj416430_ApplyDriveFireAndTurret_4182e0(void); \
    int32_t Obj416430_GetField0xbe_427d40(void); \
    void NetMsg_SendSubtype13h(void); \
    void Grid507f78_IncrementByMask16(void); \
    void Obj416430_DecrementMask16_416430(void); \
    uint32_t Obj_FireWeapon_416c60(void); \
    void Obj_ClearAndDeploy_416f40(void); \
    uint32_t Obj_StoreFireRangeAndAngle_416d10(uint32_t point); \
    uint32_t CalcAngleDeltaFlags_427d50(uint32_t arg_2); \
    uint32_t Obj_TargetAimTurn_427dd0(uint32_t target); \
    void DeployUnit_Init_4173d0(void); \
    uint32_t Obj416430_AimTrace_4300c0(void); \
    uint32_t Obj_TargetAimTrace_4309c0(void); \
    uint32_t Obj_RunAndClearIfField148Eq2(void); \
    uint32_t Obj416430_RunRecoveryStages_430780(void); \
    uint32_t Obj_SetField0x100Minus2DispatchEvent_430970(void); \
    void Obj416430_UpdatePosition_4176f0(void); \
    uint32_t Obj416430_EnterState2AndClearArmyLinks_4185f0(void);

#define AM_METHODS_Weapon \
    uint32_t Obj_AddGlobal4b3f70Field4c_ToField8(void); \
    uint32_t Weapon_IntervalElapsed_446120(void); \
    uint32_t Value_IsNotOneOf_1_3_7_8_10(void);

struct ObjUntyped { AM_METHODS_ObjUntyped };

extern "C" {
uint32_t fn_46c6d0(void);
uint32_t fn_46c6d6(void);
uint32_t fn_46da68(void);
int32_t fn_46da98(void *, char *, void *, void *);
int32_t fn_46da9e(char *, uint32_t, uint32_t, void *);
uint32_t fn_46daa4(char *, void *);
uint32_t fn_46db15(void);
uint32_t fn_46db49(void);
uint32_t lib_mfc_CHandleMap_dtor(void);
uint32_t fn_46dc9c(void);
uint32_t __stdcall fn_46dce4(uint8_t);
uint32_t __stdcall lib_mfc_CFileFind_GetFileURL(uint32_t);
uint32_t __stdcall lib_mfc_CFileFind_GetFilePath(uint32_t);
uint32_t __stdcall lib_mfc_CFileFind_GetFileTitle(uint32_t);
uint32_t __stdcall lib_mfc_CFileFind_GetFileName(uint32_t);
uint32_t __stdcall fn_46e334(uint8_t);
uint32_t fn_46e350(void);
uint32_t __stdcall fn_46e393(uint8_t);
uint32_t __stdcall fn_46e3d9(uint8_t);
uint32_t __stdcall fn_46e426(uint8_t);
uint32_t __stdcall fn_46e473(uint8_t);
uint32_t __stdcall fn_46e4c0(uint8_t);
uint32_t __stdcall fn_46e4e3(uint8_t);
uint32_t fn_46e4ff(void);
uint32_t __stdcall fn_46e532(uint8_t);
uint32_t fn_46e54e(void);
uint32_t __stdcall fn_46e581(uint8_t);
uint32_t fn_46e59d(void);
uint32_t __stdcall fn_46e6d5(uint8_t);
uint32_t fn_46e6f1(void);
uint32_t fn_46e725(void);
uint32_t __stdcall lib_mfc_CDragListBox_Dropped(uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CDragListBox_DrawSingle(uint32_t);
uint32_t fn_46eae0(void);
uint32_t fn_46ec6b(void);
uint32_t __stdcall lib_mfc_CStatusBarCtrl_GetText(uint32_t, uint32_t, uint32_t);
uint32_t fn_46ee40(void);
uint32_t __stdcall lib_mfc_CListCtrl_GetItemText_46efbb(uint32_t, uint32_t, uint32_t);
uint32_t fn_46f151(void);
uint32_t fn_46f21a(void);
uint32_t __stdcall lib_mfc_CTreeCtrl_GetItemText(uint32_t, uint32_t);
uint32_t fn_46f4f6(void);
uint32_t fn_46f5ae(void);
uint32_t fn_46f64b(void);
uint32_t fn_46f78c(void);
uint32_t fn_46f7fd(void);
uint32_t fn_46f89f(void);
uint32_t fn_46f945(void);
uint32_t fn_46fa21(void);
uint32_t fn_46fa59(void);
uint32_t __stdcall fn_46fa9e(uint8_t);
uint32_t fn_46faba(void);
uint32_t lib_mfc_afxMapHIMAGELIST(void);
uint32_t fn_46fb9d(void);
uint32_t __stdcall fn_46fbc7(uint32_t);
uint32_t __stdcall fn_46fc0b(char *, int32_t, int32_t, uint32_t);
uint32_t __stdcall fn_46fc3d(char *, int32_t, int32_t, uint32_t);
uint32_t __stdcall lib_mfc_CImageList_Create_46fc6f(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
uint32_t __stdcall fn_46fd1e(uint8_t);
uint32_t fn_46fd3a(void);
uint32_t __stdcall fn_46fd80(uint8_t);
uint32_t __stdcall fn_46fd9c(uint8_t);
uint32_t __stdcall fn_46fdb8(uint8_t);
uint32_t __stdcall fn_46fdd4(uint8_t);
uint32_t __stdcall fn_46fdf0(uint8_t);
uint32_t __stdcall fn_46fe0c(uint8_t);
uint32_t __stdcall fn_46fe28(uint8_t);
uint32_t __stdcall fn_46fe44(uint8_t);
uint32_t __stdcall fn_46fe60(uint8_t);
uint32_t __stdcall fn_46fe7c(uint8_t);
uint32_t __stdcall fn_46fe98(uint8_t);
uint32_t __stdcall fn_46feb4(uint8_t);
uint32_t __stdcall fn_46fed0(uint8_t);
uint32_t fn_46fef4(void);
uint32_t __stdcall fn_46ff25(uint8_t);
uint32_t __stdcall fn_46ff41(uint8_t);
uint32_t __stdcall fn_46ff5d(uint8_t);
uint32_t __stdcall fn_46ff79(uint8_t);
uint32_t __stdcall fn_46ff95(uint8_t);
uint32_t __stdcall fn_46ffb1(uint8_t);
uint32_t lib_mfc_CArchiveStream_Read(void);
uint32_t lib_mfc_CArchiveStream_Write(void);
uint32_t lib_mfc_CArchiveStream_Seek(void);
uint32_t lib_crt_onexit(uint32_t);
int32_t fn_470250(uint32_t);
uint32_t lib_crt_JumpToContinuation(void *);
uint32_t fn_4702f0(uint32_t, void *);
uint32_t fn_470300(uint32_t, void *);
uint32_t fn_470310(uint32_t, void *);
uint32_t __stdcall lib_crt_UnwindNestedFrames(void *, void *);
uint32_t lib_crt_CxxFrameHandler(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t lib_crt_CallCatchBlock2(uint32_t, uint32_t, uint32_t, int32_t, uint32_t);
uint32_t lib_crt_CatchGuardHandler(uint32_t, int32_t, uint32_t);
uint32_t lib_crt_CallSETranslator(void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t lib_crt_TranslatorGuardHandler(int32_t, int32_t, uint32_t);
int32_t lib_crt_GetRangeOfTrysToCheck(int32_t, int32_t, int32_t, void *, void *);
uint32_t lib_crt_global_unwind2(void *);
uint32_t lib_crt_local_unwind2(int32_t, int32_t);
int32_t lib_crt_abnormal_termination(void);
uint32_t __stdcall lib_crt_NLG_Notify(uint32_t);
int32_t fn_470740(char *, char *, uint32_t);
uint32_t lib_strtok(void *, void *);
uint32_t lib_free(void *);
uint32_t lib_malloc(uint32_t);
int32_t lib_crt_nh_malloc(uint32_t, int32_t);
void * lib_crt_heap_alloc(int32_t);
int32_t lib_crt_atol(void *);
uint32_t lib_atoi(uint32_t);
uint32_t lib_itoa(int32_t, uint32_t, int32_t);
uint32_t lib_crt_xtoa(uint32_t, char *, uint32_t, int32_t);
uint32_t lib_fclose(int32_t);
uint32_t lib_crt_fclose_lk(int32_t);
uint32_t lib_fread(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t lib_crt_fread(void *, uint32_t, uint32_t, void *);
uint32_t fn_470f80(uint32_t, uint32_t, uint32_t);
uint32_t lib_fopen(uint32_t, uint32_t);
uint32_t lib_crt_fpmath(int32_t);
uint32_t fn_471000(void);
uint32_t lib_crt_cfltcvt_init(void);
int64_t lib_crt_ftol(void);
int lib_sprintf(char *, const char *, ...);
uint32_t lib_chkstk(void);
uint32_t lib_realloc(void *, uint32_t);
uint32_t lib_fwrite(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t lib_crt_fwrite(char *, uint32_t, uint32_t, void *);
uint32_t lib_time(void *);
uint32_t lib_ftell(uint32_t);
int32_t lib_crt_ftell_lk(void *);
uint32_t lib_fseek(uint32_t, uint32_t, uint32_t);
int32_t lib_crt_fseek_lk(int32_t, int32_t, int32_t);
uint32_t lib_srand(uint32_t);
uint32_t lib_rand(void);
char * lib_crt_strncpy(char *, char *, uint32_t);
uint32_t lib_asin(void);
uint32_t fn_4719bd(int32_t, uint32_t);
uint32_t lib_strnicmp(void *, char *, int32_t);
uint32_t lib_getcwd(uint32_t, uint32_t);
char lib_crt_getdcwd_lk(int32_t, char *, uint32_t);
uint32_t lib_crt_validdrive(uint32_t);
char fn_471d60(void *, void *);
uint32_t lib_chdir(char *);
int32_t lib_mbscmp(void *, void *);
char * lib_fullpath(char *, char *, char *);
uint32_t lib_makepath(char *, char *, char *, char *, char *);
int lib_sscanf(const char *, const char *, ...);
char fn_472190(char *, int32_t, void *);
uint32_t fn_472220(void *, uint32_t, uint32_t);
uint32_t __stdcall fn_4722c0(uint8_t);
uint32_t lib_memmove(void *, void *, uint32_t);
uint32_t lib_fgetpos(uint32_t, void *);
uint32_t lib_fsetpos(uint32_t, void *);
uint32_t lib_crt_cinit(void);
uint32_t lib_exit(uint32_t);
uint32_t lib_crt_exit(int32_t);
uint32_t lib_crt_doexit(uint32_t, int32_t, int32_t);
uint32_t fn_472910(void);
uint32_t fn_472920(void);
uint32_t lib_crt_initterm(void *, void *);
uint32_t lib_strstr(void *, char *);
uint32_t lib_crt_isspace(int32_t);
uint32_t lib_fflush(int32_t);
int32_t lib_crt_fflush_lk(int32_t);
uint32_t lib_crt_flush(void *);
int32_t lib_crt_flsall(int32_t);
int32_t fn_472e60(void *, void *, uint32_t);
uint32_t lib_strchr(void *, char);
uint32_t lib_crt_WinMainCRTStartup(void);
uint32_t fn_473130(int32_t);
uint32_t lib_EH_prolog(void);
char fn_473180(char *);
void * lib_crt_beginthreadex(void *, uint32_t, uint32_t, uint32_t, uint32_t, void *);
uint32_t lib_crt_threadstartex(void *);
uint32_t lib_crt_endthreadex(uint32_t);
void * lib_crt_memset(void *, int32_t, uint32_t);
int32_t lib_crt_memcmp(void *, void *, uint32_t);
uint32_t fn_473450(void *, void *, uint32_t);
int32_t lib_crt_wcslen(void *);
uint8_t lib_crt_mbschr(void *, uint32_t);
char lib_crt_mbspbrk(void *, void *);
uint8_t lib_crt_mbsupr(void *);
uint8_t lib_crt_mbslwr(void *);
uint8_t lib_crt_mbsrev(void *);
uint32_t __stdcall lib_crt_CxxThrowException(uint32_t, uint32_t);
uint8_t lib_crt_mbsrchr(void *, uint32_t);
char * fn_473bf0(char *, char *);
uint32_t lib_crt_splitpath(void *, void *, void *, int32_t, void *);
uint8_t lib_crt_mbsinc(void *);
void * lib_crt_expand(void *, uint32_t);
uint32_t lib_crt_msize(void *);
uint32_t __stdcall fn_473fa0(uint32_t, uint32_t, int32_t, void *, uint32_t);
uint32_t fn_474018(void);
uint32_t __stdcall fn_474040(uint32_t, uint32_t, int32_t, void *);
uint32_t fn_4740b9(void);
uint32_t lib_crt_ArrayUnwind(uint32_t, uint32_t, int32_t, void *);
uint32_t lib_crt_setmbcp(uint32_t);
int32_t lib_crt_getSystemCP(int32_t);
uint32_t lib_crt_CPtoLCID(uint32_t);
uint32_t lib_crt_setSBCS(void);
uint32_t lib_crt_initmbctable(void);
int32_t fn_4744a0(int32_t);
uint32_t lib_crt_strtoxl(void *, void *, uint32_t, uint32_t);
uint32_t fn_474760(uint32_t, uint32_t, uint32_t);
uint32_t fn_474790(uint32_t);
int32_t lib_crt_make_time_t(void *, int32_t);
int32_t lib_crt_gmtime(void *);
uint32_t lib_crt_localtime(void *);
uint32_t lib_crt_strftime(uint32_t, uint32_t, uint32_t, uint32_t);
int32_t lib_crt_Strftime(void *, uint32_t, void *, uint32_t, void *);
uint32_t lib_crt_expandtime(uint8_t, void *, void *, void *, int32_t);
uint32_t lib_crt_store_str(char *, void *, void *);
uint32_t lib_crt_store_num(int32_t, uint32_t, void *, void *);
uint32_t lib_crt_store_number(int32_t, void *, void *);
uint32_t lib_crt_store_winword(void *, uint32_t, void *, void *, uint32_t);
uint32_t lib_crt_dosmaperr(void *);
int32_t fn_475ec0(void);
int32_t fn_475ed0(void);
uint32_t lib_crt_InternalCxxFrameHandler(void *, uint32_t, uint32_t, uint32_t, void *, int32_t, uint32_t, uint32_t);
uint32_t lib_crt_FindHandler(void *, int32_t, uint32_t, uint32_t, int32_t, char, uint32_t, uint32_t);
uint32_t lib_crt_FindHandlerForForeignException(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, int32_t, uint32_t, uint32_t);
uint32_t lib_crt_FrameUnwindToState(int32_t, uint32_t, int32_t, int32_t);
uint32_t lib_crt_CatchIt(uint32_t, int32_t, uint32_t, uint32_t, uint32_t, int32_t, int32_t, void *, uint32_t, int32_t);
uint32_t lib_crt_CallCatchBlock(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_4765b8(void);
uint32_t lib_crt_BuildCatchObject(int32_t, int32_t, void *, void *);
uint32_t lib_crt_DestructExceptionObject(int32_t);
int32_t lib_crt_AdjustPointer(int32_t, void *);
uint32_t __stdcall lib_crt_CallSettingFrame(uint32_t, uint32_t, int32_t);
uint32_t lib_crt_mtinit(void);
uint32_t lib_crt_initptd(int32_t);
uint32_t lib_crt_getptd(void);
uint32_t lib_crt_freeptd(void *);
uint32_t lib_crt_terminate(void);
uint32_t fn_476bc7(void);
uint32_t lib_crt_inconsistency(void);
uint32_t fn_476c6e(void);
uint32_t lib_crt_heap_init(void);
uint32_t lib_crt_mtinitlocks(void);
uint32_t lib_crt_lock(int32_t);
uint32_t lib_crt_unlock(int32_t);
uint32_t fn_476e60(uint32_t);
uint32_t fn_476ea0(int32_t, int32_t);
uint32_t fn_476ed0(uint32_t);
uint32_t fn_476f10(int32_t, int32_t);
uint8_t lib_crt_sbh_new_region(void);
uint32_t lib_crt_sbh_release_region(void *);
uint32_t lib_crt_sbh_decommit_pages(int32_t);
int32_t lib_crt_sbh_find_block(void *, void *, void *);
uint32_t lib_crt_sbh_free_block(int32_t, int32_t, void *);
int32_t lib_crt_sbh_alloc_block(uint32_t);
int32_t lib_crt_sbh_alloc_block_from_page(void *, uint32_t, uint32_t);
uint32_t lib_crt_sbh_resize_block(int32_t, void *, void *, uint32_t);
uint32_t lib_crt_callnewh(uint32_t);
uint32_t lib_crt_isctype(int32_t, uint32_t);
int64_t __stdcall lib_crt_allmul(uint32_t, int32_t, uint32_t, int32_t);
uint64_t __stdcall lib_crt_aulldiv(uint32_t, uint32_t, uint32_t, uint32_t);
uint64_t __stdcall lib_crt_aullrem(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t lib_crt_close(uint32_t);
uint32_t lib_crt_close_lk(uint32_t);
uint32_t lib_crt_freebuf(void *);
uint32_t lib_crt_filbuf(void *);
uint32_t fn_477db0(uint32_t, uint32_t, uint32_t);
int32_t lib_crt_read_lk(uint32_t, char *, uint32_t);
uint32_t lib_crt_openfile(uint32_t, char *, uint32_t, void *);
uint32_t lib_crt_getstream(void);
uint32_t lib_crt_setdefaultprecision(void);
uint32_t lib_crt_ms_p5_test_fdiv(void);
uint32_t lib_crt_ms_p5_mp_test_fdiv(void);
uint32_t lib_crt_forcdecpt(char *);
int32_t lib_crt_cftoe(void *, int32_t, int32_t, uint32_t);
uint8_t lib_crt_cftoe2(void *, int32_t, int32_t, void *, char);
int32_t lib_crt_cftof(void *, int32_t, int32_t);
uint8_t lib_crt_cftof2(void *, uint32_t, void *, char);
uint32_t lib_crt_cftog(void *, int32_t, int32_t, uint32_t);
uint32_t lib_crt_shift(char *, int32_t);
uint32_t lib_crt_flsbuf(uint32_t, void *);
int32_t lib_crt_output(uint32_t, char *, void *);
uint32_t lib_crt_write_char(uint32_t, void *, void *);
uint32_t fn_479420(uint32_t, int32_t, uint32_t, void *);
uint32_t lib_crt_write_string(char *, int32_t, uint32_t, void *);
uint32_t fn_4794a0(void *);
uint64_t fn_4794c0(void *);
uint32_t fn_4794e0(void *);
uint32_t fn_479500(uint32_t, uint32_t, uint32_t);
int32_t lib_crt_write_lk(uint32_t, char *, uint32_t);
int32_t lib_crt_loctotime_t(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
uint32_t lib_crt_ioinit(void);
uint32_t fn_479af0(uint32_t, uint32_t, uint32_t);
uint32_t lib_crt_lseek_lk(uint32_t, int32_t, uint32_t);
uint32_t lib_crt_startTwoArgErrorHandling(void);
uint32_t lib_crt_startOneArgErrorHandling(void);
uint32_t lib_crt_load_CW(void);
uint32_t lib_crt_convertTOStoQNaN(void);
uint32_t lib_crt_checkTOS_withFB(uint32_t, uint32_t);
uint32_t lib_crt_math_exit(void);
int32_t lib_crt_tolower_47a8f0(int32_t);
uint32_t lib_crt_tolower(uint32_t);
uint32_t lib_crt_mbctoupper(uint32_t);
uint8_t lib_crt_mbsdec(void *, void *);
int32_t lib_crt_input(uint32_t, void *, void *);
uint32_t fn_47b8e0(uint32_t);
uint32_t lib_crt_inc(void *);
uint32_t lib_crt_un_inc(int32_t, uint32_t);
uint32_t lib_crt_whiteout(void *, uint32_t);
uint64_t lib_crt_ftelli64(uint32_t);
uint64_t lib_crt_ftelli64_lk(void *);
uint32_t lib_crt_fseeki64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t lib_crt_fseeki64_lk(int32_t, uint32_t, uint32_t, int32_t);
uint32_t lib_crt_commit(uint32_t);
uint32_t lib_crt_stbuf(void *);
uint32_t lib_crt_ftbuf(int32_t, void *);
uint32_t lib_crt_ismbblead(uint32_t);
uint32_t lib_crt_x_ismbbtype(uint32_t, uint32_t, uint8_t);
uint32_t lib_crt_setenvp(void);
uint32_t lib_crt_setargv(void);
uint32_t lib_crt_parse_cmdline(void *, void *, void *, void *, void *);
char * lib_crt_crtGetEnvironmentStringsA(void);
uint32_t __stdcall lib_crt_seh_longjmp_unwind(int32_t);
uint32_t lib_crt_FF_MSGBANNER(void);
uint32_t lib_crt_NMSG_WRITE(int32_t);
uint32_t lib_crt_calloc(int32_t, int32_t);
char * lib_crt_strpbrk(char *, char *);
uint32_t lib_crt_crtLCMapStringW(uint32_t, uint32_t, void *, char *, void *, uint32_t, uint32_t);
int32_t fn_47d060(void *, int32_t);
int32_t lib_crt_crtLCMapStringA(uint32_t, uint32_t, char *, void *, void *, int32_t, uint32_t);
int32_t fn_47d2c0(char *, int32_t);
char * lib_crt_strrev(char *);
uint32_t __stdcall lib_crt_CxxUnhandledExceptionFilter(void *);
char * lib_crt_strrchr(char *, int32_t);
uint8_t lib_crt_mbsnbcpy(void *, void *, uint32_t);
int32_t lib_crt_toupper_47d4a0(int32_t);
uint32_t lib_crt_toupper(uint32_t);
uint32_t lib_crt_tzset(void);
uint32_t lib_crt_tzset_lk(void);
int32_t lib_crt_isindst_47d970(void *);
uint8_t lib_crt_isindst(void *);
uint32_t lib_crt_cvtdate(int32_t, int32_t, uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
uint8_t fn_47ddb0(void *, uint32_t);
uint8_t fn_47ddd0(void *, uint32_t);
uint8_t lib_crt_ValidateExecute(uint32_t);
uint32_t lib_crt_abort(void);
int32_t lib_crt_crtGetStringTypeW(uint32_t, void *, int32_t, void *, uint32_t, uint32_t);
int32_t lib_crt_crtGetStringTypeA(uint32_t, char *, int32_t, void *, uint32_t, uint32_t);
int32_t lib_crt_alloc_osfhnd(void);
uint32_t lib_crt_set_osfhnd(uint32_t, void *);
uint32_t lib_crt_free_osfhnd(uint32_t);
uint32_t lib_crt_get_osfhandle(uint32_t);
uint32_t lib_crt_lock_fhandle(uint32_t);
uint32_t lib_crt_unlock_fhandle(uint32_t);
uint32_t lib_crt_getbuf(void *);
uint32_t lib_crt_sopen(char *, uint32_t, uint32_t, uint32_t);
uint32_t lib_crt_statusfp(void);
uint32_t lib_crt_clearfp(void);
uint32_t lib_crt_control87(uint32_t, uint32_t);
uint32_t lib_crt_controlfp(uint32_t, uint32_t);
uint32_t lib_crt_abstract_cw(uint32_t);
uint32_t lib_crt_hw_cw(void);
uint32_t lib_crt_abstract_sw(uint8_t);
uint32_t lib_crt_ZeroTail(int32_t, int32_t);
uint32_t lib_crt_IncMan(int32_t, int32_t);
uint32_t lib_crt_RoundMan(int32_t, int32_t);
uint32_t lib_crt_CopyMan(int32_t, void *);
uint32_t lib_crt_FillZeroMan(void *);
uint32_t lib_crt_IsZeroMan(void *);
uint32_t lib_crt_ShrMan(void *, int32_t);
uint32_t lib_crt_ld12cvt(void *, void *, void *);
uint32_t fn_47f010(uint32_t, uint32_t);
uint32_t fn_47f030(uint32_t, uint32_t);
uint32_t fn_47f0d0(uint32_t, uint32_t);
uint32_t fn_47f150(uint32_t, uint32_t);
uint32_t lib_crt_fptostr(char *, int32_t, int32_t);
int32_t lib_crt_fltout2(uint32_t, uint32_t, void *, char *);
uint32_t lib_crt_dtold(void *, void *);
uint32_t lib_crt_fptrap(void);
uint8_t lib_crt_isatty(uint32_t);
uint32_t lib_crt_wctomb(uint32_t, uint32_t);
int32_t lib_crt_wctomb_lk(char *, uint32_t);
uint32_t lib_crt_87except(int32_t, void *, void *);
uint32_t lib_crt_get_lc_time(int32_t);
uint32_t lib_crt_free_lc_time(void *);
uint32_t lib_crt_storeTimeFmt(char *, int32_t);
uint32_t fn_47ff40(char *);
uint32_t fn_4801c0(char *);
uint32_t lib_crt_strcspn(char *, char *);
uint32_t fn_480a80(uint32_t, uint32_t, uint32_t);
uint32_t lib_crt_mbtowc_lk(void *, void *, uint32_t);
int64_t __fastcall lib_crt_allshl(uint32_t, int32_t);
uint32_t lib_crt_ungetc(uint32_t, void *);
uint64_t lib_crt_lseeki64(uint32_t, uint32_t, uint32_t, uint32_t);
uint64_t lib_crt_lseeki64_lk(uint32_t, int32_t, int32_t, uint32_t);
int32_t lib_crt_crtMessageBoxA(uint32_t, uint32_t, uint32_t);
uint32_t fn_480f50(uint32_t, uint32_t, uint32_t);
uint32_t lib_crt_wcstombs_lk(char *, void *, uint32_t);
int32_t lib_crt_wcsncnt(void *, int32_t);
int32_t lib_crt_getenv_lk(char *);
int32_t lib_crt_signal(int32_t, int32_t);
uint32_t lib_crt_raise(int32_t);
uint32_t lib_crt_siglookup(int32_t, uint32_t);
int32_t lib_crt_chsize_lk(void);
uint32_t lib_crt_addl(uint32_t, uint32_t, void *);
uint32_t lib_crt_add_12(void *, void *);
uint32_t lib_crt_shl_12(void *);
uint32_t lib_crt_shr_12(void *);
uint32_t lib_crt_mtold12(char *, int32_t, void *);
uint32_t lib_crt_strgtold12(void *, void *, void *, uint32_t, int32_t, int32_t, int32_t);
uint32_t fn_482390(int32_t, uint32_t, uint32_t, int32_t, uint8_t, void *);
uint32_t lib_crt_raise_exc(void *, void *, uint8_t, uint32_t, void *, void *);
uint8_t lib_crt_handle_exc(uint32_t, void *, uint32_t);
uint32_t lib_crt_set_errno(int32_t);
uint32_t fn_483160(void);
int32_t lib_crt_statfp(void);
int32_t lib_crt_clrfp(void);
int32_t lib_crt_ctrlfp(void);
uint32_t lib_crt_set_statfp(void);
uint32_t lib_crt_getlocaleinfo(int32_t, uint32_t, uint32_t, char *);
int32_t lib_crt_crtGetLocaleInfoW(uint32_t, uint32_t, void *, int32_t, uint32_t);
int32_t lib_crt_crtGetLocaleInfoA(uint32_t, uint32_t, char *, int32_t, uint32_t);
uint32_t lib_crt_wcstoxl(void *, void *, uint32_t, uint32_t);
int32_t lib_crt_mbsnbicoll(uint32_t, uint32_t, int32_t);
uint32_t lib_crt_wtomb_environ(void);
int32_t lib_crt_setmode_lk(uint32_t, int32_t);
uint32_t lib_crt_ld12mul(void *, void *);
uint32_t lib_crt_multtenpow12(void *, uint32_t, int32_t);
uint32_t lib_crt_set_exp(uint32_t, uint32_t, int16_t);
uint32_t lib_crt_decomp(uint32_t, uint32_t, void *);
uint32_t lib_crt_towupper_483fa0(uint32_t);
uint32_t lib_crt_towupper(uint32_t);
uint32_t lib_crt_iswctype(uint32_t, uint32_t);
int32_t lib_crt_crtCompareStringA(uint32_t, uint32_t, void *, void *, void *, int32_t, uint32_t);
int32_t fn_484660(char *, int32_t);
uint32_t lib_crt_crtsetenv(char *, int32_t);
int32_t lib_crt_findenv(uint32_t, int32_t);
uint32_t fn_484920(void *);
uint32_t fn_484bee(void *, void *, void *, void *);
void * fn_484f48(void *, uint32_t, uint32_t, uint32_t, uint32_t);
int32_t fn_484f4e(uint32_t, void *, void *, void *);
int16_t fn_4852d2(char *, char *, uint32_t);
int32_t fn_4852d8(void *);
int32_t fn_4852de(void *, void *, char *, void *, void *, uint32_t);
int32_t fn_4852e4(char *, void *, void *);
void * lib_ctl3d_LpfnGetDefWndProcNull(void *);
void * lib_ctl3d_LpfnGetDefWndProc(void *, int32_t);
uint32_t lib_ctl3d_SubclassWindow(void *, int32_t);
uint32_t lib_ctl3d_HookSubclassWindow(uint32_t, uint32_t);
uint32_t lib_ctl3d_CleanupSubclass(void *, uint32_t, uint32_t, void *, uint32_t);
uint32_t lib_ctl3d_DeleteObjectNull(void *);
uint32_t lib_ctl3d_DeleteObjects(void);
uint32_t lib_ctl3d_PatFill(void *, void *);
uint32_t lib_ctl3d_DrawRec3d(void *, void *, uint16_t, uint16_t, uint16_t);
uint32_t lib_ctl3d_DrawInsetRect3d(uint32_t, void *, uint16_t);
uint32_t lib_ctl3d_MyGetTextExtent(void *, char *, void *, void *);
uint32_t __stdcall lib_ctl3d_Ctl3dRegister(uint32_t);
uint32_t __stdcall lib_ctl3d_Ctl3dUnregister(int32_t);
uint32_t __stdcall lib_ctl3d_Ctl3dAutoSubclass(uint32_t);
uint32_t __stdcall lib_ctl3d_Ctl3dAutoSubclassEx(uint32_t, uint32_t);
uint32_t lib_ctl3d_Ctl3dIsAutoSubclass(void);
uint32_t lib_ctl3d_Ctl3dUnAutoSubclass(void);
uint32_t __stdcall lib_ctl3d_Ctl3dUnsubclassCtl(void *);
uint32_t lib_ctl3d_CheckChildSubclass(void *, uint32_t, uint32_t);
uint32_t __stdcall lib_ctl3d_Ctl3dCheckSubclassDlg(void *, uint16_t);
uint32_t __stdcall lib_ctl3d_Ctl3dCtlColorEx(uint32_t, void *, void *);
uint32_t __stdcall lib_ctl3d_Ctl3dDlgFramePaintI(void *, uint32_t, uint32_t, void *, int32_t);
uint32_t lib_ctl3d_Ctl3dWinIniChange(void);
uint32_t lib_ctl3d_FInit3dDialogs(void);
uint32_t lib_ctl3d_End3dDialogs(void);
uint32_t lib_ctl3d_InternalCtl3dColorChange(int32_t);
uint32_t __stdcall lib_ctl3d_Ctl3dDlgProc(void *, uint32_t, uint32_t, void *);
uint32_t lib_ctl3d_DoesChildNeedSubclass(void *);
uint32_t __stdcall lib_ctl3d_Ctl3dHook(int32_t, void *, void *);
uint32_t lib_ctl3d_FBtn(uint32_t, uint16_t);
uint8_t fn_486e50(void);
uint8_t fn_486ea0(void);
uint8_t lib_ctl3d_DoSubclassCtl(void *, uint16_t, int16_t, uint32_t);
uint32_t lib_ctl3d_Inval3dCtl(void *, int32_t);
uint32_t lib_ctl3d_Val3dCtl(void *);
uint32_t lib_ctl3d_DrawPushButton(void *, void *, void *, char *, int32_t, int16_t, int32_t);
uint32_t lib_ctl3d_BtnPaint(void *, void *, uint32_t);
uint32_t __stdcall lib_ctl3d_BtnWndProc3d(void *, uint32_t, void *, void *);
uint32_t lib_ctl3d_ListEditPaint3d(void *, int32_t, int32_t);
uint32_t lib_ctl3d_ShareEditComboWndProc3d(void *, uint32_t, uint32_t, void *, int32_t);
uint32_t lib_ctl3d_SharedListWndProc(void *, uint32_t, uint32_t, void *, uint32_t);
uint32_t lib_ctl3d_StaticPrint(void *, void *, void *, uint32_t);
uint32_t lib_ctl3d_StaticPaint(void *, void *);
uint32_t lib_ctl3d_LibMain(uint32_t, int32_t);
void * __stdcall lib_ctl3d_LoadUIBitmap(void *, char *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void * fn_488bac(void *);
int32_t fn_488bb2(void *, void *);
uint32_t __stdcall lib_mfc_WinMain(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxInitialize(int32_t, uint32_t);
uint32_t lib_mfc_AFX_TERM_APP_STATE_ctor(void);
uint32_t fn_488c15(void);
uint32_t fn_488c1f(void);
uint32_t lib_mfc_CToolTipCtrl_ctor(void);
uint32_t __stdcall fn_488c74(uint8_t);
uint32_t lib_mfc_CToolTipCtrl_dtor(void);
void * __stdcall lib_mfc_CToolTipCtrl_OnWindowFromPoint(uint32_t, void *);
uint32_t __stdcall lib_mfc_CToolTipCtrl_UpdateTipText_48907c(uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CToolTipCtrl_FillInToolInfo(void *, int32_t, int32_t);
uint32_t __stdcall lib_mfc_CWnd_FilterToolTipMessage(uint32_t);
uint32_t __stdcall lib_mfc_RelayToolTipMessage(int32_t, void *);
char fn_489550(char *);
uint32_t fn_489784(void);
uint32_t fn_48979f(void);
uint32_t __stdcall lib_mfc_CTime_GetLocalTm(void *);
uint32_t __stdcall fn_489ae1(uint32_t, uint32_t);
uint32_t __stdcall fn_489b3d(uint32_t, uint32_t);
uint32_t __stdcall fn_489b8e(uint32_t, uint32_t);
uint32_t __stdcall fn_489bdf(uint32_t, uint32_t);
uint32_t __stdcall fn_489c3b(uint32_t, uint32_t);
uint32_t __stdcall fn_489cae(uint8_t);
uint32_t fn_489cca(void);
uint32_t __stdcall fn_48a091(uint8_t);
uint32_t fn_48a0ad(void);
uint32_t __stdcall fn_48a410(uint8_t);
uint32_t fn_48a44c(void);
uint32_t __stdcall lib_mfc_CPlex_Create(void *, int32_t, int32_t);
uint32_t __stdcall fn_48a726(uint8_t);
uint32_t fn_48a7b3(void);
uint8_t __stdcall fn_48a8ae(uint32_t, void *);
uint32_t __stdcall fn_48a9fb(uint8_t);
uint32_t fn_48aaaf(void);
uint8_t __stdcall fn_48abc5(uint32_t, void *);
uint8_t __stdcall fn_48abe7(uint32_t, void *);
uint32_t lib_mfc_AfxThreadEntry(void);
uint32_t lib_mfc_AfxGetThread(void);
int32_t __stdcall lib_mfc_AfxBeginThread(uint32_t, int32_t, uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxEndThread(uint32_t, int32_t);
uint32_t lib_mfc_AfxInitThread(void);
uint32_t __stdcall lib_mfc_AfxTermThread(int32_t);
int32_t __stdcall lib_mfc_CWinThread_ProcessWndProcException(void *, void *);
uint32_t __stdcall lib_mfc_CWinThread_ProcessMessageFilter(int32_t, void *);
uint32_t __stdcall lib_mfc_IsHelpKey(int32_t);
uint32_t __stdcall fn_48b94f(uint8_t);
uint32_t lib_mfc_CCmdTarget_dtor(void);
uint32_t lib_mfc_DispatchCmdMsg(uint32_t, void *, uint32_t, void *, void *, uint32_t, void *);
uint32_t lib_mfc_CCmdTarget_BeginWaitCursor(void);
uint32_t lib_mfc_CCmdTarget_EndWaitCursor(void);
uint32_t lib_mfc_CCmdTarget_GetRoutingFrame(void);
uint32_t __stdcall lib_mfc_AfxSetNewHandler(uint32_t);
int32_t lib_operator_new(uint32_t);
uint32_t lib_operator_delete(uint32_t);
uint8_t fn_48c582(void);
uint32_t __stdcall lib_mfc_CString_Release_48c63b(void *);
uint32_t __stdcall fn_48c869(char *);
uint32_t __stdcall fn_48c912(uint32_t, uint32_t, uint32_t);
uint32_t __stdcall fn_48c978(uint32_t, uint32_t, uint32_t);
uint32_t __stdcall fn_48c9ec(uint32_t, uint32_t, uint32_t);
uint32_t __stdcall fn_48cabf(char *);
uint32_t __stdcall fn_48cae6(uint32_t);
uint32_t __stdcall lib_CString_operator_const_CString(void *);
int32_t lib_mfc_wcstombsz(char *, void *, int32_t);
int32_t lib_mfc_mbstowcsz(void *, char *, int32_t);
void * __stdcall lib_mfc_AfxA2WHelper(void *, char *, int32_t);
uint32_t __stdcall lib_mfc_CDialog_CreateIndirect_48cfb4(void *, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CWnd_CreateDlg(char *, uint32_t);
uint8_t lib_mfc_CWnd_CreateDlgIndirect(void);
int32_t lib_CDialog_DoModal(void);
uint32_t lib_mfc_AfxHelpEnabled(void);
uint32_t fn_48d6ba(void);
uint32_t fn_48d6d3(void);
uint32_t fn_48d7d8(void);
uint32_t fn_48d7e5(void);
uint32_t fn_48d816(void);
uint32_t fn_48d823(void);
uint32_t fn_48d854(void);
uint32_t fn_48d861(void);
uint32_t fn_48d892(void);
uint32_t fn_48d89f(void);
uint32_t __stdcall lib_mfc_CWnd_ModifyStyle(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxModifyStyle(void *, int32_t, uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CWnd_ModifyStyleEx_48d9a9(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t lib_mfc_AfxCallWndProc(void);
uint32_t __stdcall lib_mfc_AfxPreInitDialog(int32_t, void *, void *);
uint32_t __stdcall lib_mfc_AfxPostInitDialog(void *, void *, uint32_t);
int32_t lib_mfc_CWnd_GetCurrentMessage(void);
uint32_t fn_48dbab(void);
uint32_t lib_mfc_afxMapHWND(void);
uint32_t __stdcall lib_CWnd_FromHandle(uint32_t);
uint32_t __stdcall fn_48dc57(uint32_t);
uint32_t __stdcall lib_mfc_AfxWndProc(uint32_t, int32_t, uint32_t, uint32_t);
uint32_t fn_48dd0a(void);
uint32_t __stdcall lib_mfc_AfxActivationWndProc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxHandleActivate(int32_t, uint32_t, int32_t);
uint32_t __stdcall lib_mfc_AfxHandleSetCursor(uint32_t, int32_t, int32_t);
uint32_t __stdcall lib_mfc_AfxGrayBackgroundWndProc(uint32_t, int32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxCbtFilterHook(int32_t, void *, void *);
uint32_t __stdcall lib_mfc_AfxHookWindowCreate(int32_t);
uint32_t lib_mfc_AfxUnhookWindowCreate(void);
uint32_t __stdcall lib_mfc_CWnd_CreateEx_48e1ce(uint32_t, uint32_t, uint32_t, uint32_t, void *, int32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CWnd_PreCreateWindow(int32_t);
uint32_t __stdcall lib_mfc_CWnd_Create(uint32_t, uint32_t, uint32_t, void *, int32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CWnd_PreTranslateMessage(uint32_t);
uint32_t __stdcall lib_mfc_CWnd_CancelToolTips(int32_t);
int32_t __stdcall lib_mfc_CWnd_OnCompareItem(uint32_t, int32_t);
int32_t __stdcall fn_48e80c(uint32_t, int32_t, uint32_t);
int32_t __stdcall fn_48e837(uint32_t, int32_t, uint32_t);
int32_t lib_mfc_FindPopupMenuFromID(int32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxRegisterClass(uint32_t);
char * __stdcall lib_AfxRegisterWndClass(uint32_t, void *, void *, void *);
uint32_t __stdcall lib_mfc_CWnd_WinHelpA(uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxFindMessageEntry(void *, uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CWnd_OnWndMsg(uint32_t, uint32_t, uint32_t, uint32_t);
void * __stdcall lib_mfc_AfxGetParentOwner(void *);
uint8_t lib_mfc_CWnd_IsTopParentActive(void);
uint32_t __stdcall lib_mfc_CWnd_GetSafeOwner(int32_t, void *);
int32_t __stdcall lib_mfc_CWnd_GetDescendantWindow(void *, int32_t, int32_t);
uint32_t __stdcall lib_mfc_CWnd_SendMessageToDescendants(void *, uint32_t, uint32_t, void *, int32_t, int32_t);
int32_t __stdcall lib_mfc_CWnd_GetScrollLimit(uint32_t);
uint32_t __stdcall lib_mfc_AfxRepositionWindow(void *, void *, void *);
uint32_t __stdcall lib_mfc_CWnd_CalcWindowRect(void *, int32_t);
uint32_t __stdcall lib_mfc_CWnd_WalkPreTranslateTree(void *, void *);
uint32_t __stdcall lib_mfc_CWnd_ReflectLastMsg(uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CWnd_ReflectChildNotify(uint32_t, void *, int32_t, void *);
uint32_t __stdcall lib_mfc_CWnd_OnHelpInfo(uint32_t);
int32_t __stdcall lib_mfc_CWnd_OnDragList(uint32_t, int32_t);
uint32_t __stdcall fn_490131(uint32_t, uint32_t, int32_t);
uint32_t __stdcall fn_490152(uint32_t, uint32_t, int32_t);
uint32_t __stdcall lib_mfc_CWnd_OnEnterIdle(uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CWnd_OnCtlColor(uint32_t, uint32_t, uint32_t);
int32_t __stdcall lib_mfc_CWnd_OnGrayCtlColor(int32_t, int32_t, uint32_t);
uint32_t __stdcall lib_mfc_CWnd_GrayCtlColor(void *, uint32_t, int32_t, void *, uint32_t);
uint32_t lib_mfc_CWnd_UpdateData(void);
uint32_t __stdcall lib_mfc_CWnd_ExecuteDlgInit_4904fb(char *);
uint32_t __stdcall lib_mfc_CWnd_UpdateDialogControls(uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CWnd_PreTranslateInput(int32_t);
int32_t __stdcall lib_mfc_AfxEndDeferRegisterClass(uint8_t);
uint32_t __stdcall lib_mfc_RegisterWithIcon(int32_t, uint32_t, uint16_t);
int32_t lib_mfc_AfxDynamicDownCast(uint32_t, int32_t);
uint32_t lib_mfc_CRuntimeClass_CreateObject(void);
uint32_t __stdcall lib_AfxClassInit(uint32_t);
uint32_t fn_490c6c(void);
uint32_t lib_mfc_afxMapHMENU(void);
uint32_t __stdcall lib_CMenu_FromHandle(uint32_t);
uint32_t __stdcall fn_490d06(uint32_t);
uint32_t fn_490d95(void);
uint32_t __stdcall fn_490dd5(uint8_t);
uint32_t __stdcall lib_mfc_CFile_ctor_490df1(uint32_t);
uint32_t __stdcall lib_mfc_CFile_ctor_490e35(uint32_t, uint32_t);
uint32_t fn_490edf(void);
int32_t lib_mfc_CFile_Duplicate(void);
uint32_t __stdcall lib_mfc_CFile_Rename(char *, char *);
uint32_t __stdcall lib_mfc_CFile_Remove(char *);
int32_t __stdcall lib_mfc_AFX_COM_CreateInstance(uint32_t, uint32_t, uint32_t, uint32_t);
int32_t __stdcall lib_mfc_AFX_COM_GetClassObject(uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxStringFromCLSID(uint32_t, void *);
uint8_t __stdcall lib_mfc_AfxGetInProcServer(void *, uint32_t);
uint32_t __stdcall lib_mfc_AfxResolveShortcut(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxFullPath(uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxGetRoot(char *, uint32_t);
uint32_t __stdcall lib_mfc_AfxComparePath(char *, char *);
int32_t __stdcall lib_mfc_AfxGetFileTitle(char *, char *, uint32_t);
uint32_t __stdcall lib_mfc_AfxGetModuleShortFileName(void *, uint32_t);
int32_t lib_AfxGetExceptionContext(void);
uint32_t lib_AfxTryCleanup(void);
uint32_t __stdcall fn_491b98(uint8_t);
uint32_t lib_mfc_CRecentFileList_dtor(void);
uint32_t __stdcall lib_mfc_CRecentFileList_UpdateMenu(uint32_t);
uint32_t lib_mfc_CRecentFileList_ReadList(void);
uint32_t lib_mfc_AbbreviateName(char *, int32_t, int32_t);
uint8_t __stdcall lib_mfc_CString_LoadStringA(uint32_t);
uint32_t __stdcall lib_mfc_AfxLoadString(uint32_t, char *, int32_t);
uint32_t __stdcall lib_mfc_AfxExtractSubString(uint32_t, char *, int32_t, char);
uint32_t fn_4923fd(void);
uint8_t __stdcall lib_mfc_AfxUnlockTempMaps(int32_t);
int32_t __stdcall lib_mfc_CHandleMap_ctor(uint32_t, uint32_t, uint32_t);
int32_t lib_mfc_CHandleMap_FromHandle(void);
uint32_t __stdcall lib_mfc_CDialogTemplate_Load(char *);
uint32_t lib_mfc_CDialogTemplate_GetFontSizeField(int32_t);
int32_t lib_mfc_CDialogTemplate_GetTemplateSize(void *);
uint32_t lib_mfc_CDialogTemplate_GetFont_4928fd(void *, uint32_t, void *);
uint32_t __stdcall lib_mfc_CDialogTemplate_SetSystemFont(int32_t);
uint32_t __stdcall lib_mfc_CDialogTemplate_GetSizeInPixels(uint32_t);
uint32_t lib_mfc_ConvertDialogUnitsToPixels(char *, uint32_t, int32_t, int32_t, void *);
uint32_t __stdcall fn_492d28(uint32_t);
uint32_t __stdcall fn_492daa(uint32_t);
uint32_t __stdcall lib_mfc_CFile_GetFilePath(uint32_t);
uint32_t __stdcall lib_mfc_CFile_GetStatus_492f35(char *, void *);
uint32_t lib_mfc_AfxTimeToFileTime(uint32_t, void *);
uint32_t __stdcall lib_mfc_CFile_SetStatus(char *, void *);
uint32_t __stdcall lib_mfc_CFileException_ThrowOsError(int32_t, uint32_t);
uint32_t __stdcall lib_mfc_CFileException_GetErrorMessage(uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxThrowFileException(uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CFileException_OsErrorToException(uint32_t);
uint32_t __stdcall lib_mfc_AfxWinMain(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CArchive_MapObject(uint32_t);
int32_t __stdcall lib_mfc_CArchive_ReadClass(uint32_t, uint32_t, uint32_t);
uint32_t __stdcall fn_493aff(uint32_t, void *);
uint32_t __stdcall lib_operator_CArchive_CString(uint32_t, void *);
uint32_t __stdcall lib_mfc_ReadStringLength(uint32_t);
uint32_t __stdcall lib_mfc_SerializeElements(int32_t, int32_t, int32_t);
uint32_t __stdcall lib_mfc_CRuntimeClass_Load(uint32_t, void *);
uint32_t __stdcall fn_493d83(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_493e5f(void);
uint32_t __stdcall lib_mfc_CArchive_WriteString(char *);
int32_t lib_mfc_CArchive_ReadString_49424a(void);
uint8_t __stdcall lib_mfc_CArchive_ReadString_494301(void *);
uint32_t __stdcall lib_mfc_AfxCustomLogFont(uint32_t, void *);
uint8_t __stdcall lib_mfc_AfxIsComboBoxControl(void *, uint32_t);
uint8_t __stdcall lib_mfc_AfxCompareClassName(void *, char *);
void * __stdcall lib_mfc_AfxChildWindowFromPoint(void *, int32_t, int32_t);
uint32_t __stdcall lib_mfc_AfxSetWindowText(void *, char *);
uint32_t __stdcall lib_mfc_AfxDeleteObject(void *);
uint32_t __stdcall lib_mfc_AfxCancelModes(void *);
uint32_t __stdcall lib_mfc_AfxGlobalFree(void *);
uint32_t __stdcall fn_494682(uint8_t);
uint32_t fn_49469e(void);
uint32_t lib_mfc_afxMapHDC(void);
uint32_t __stdcall fn_494722(uint32_t);
uint32_t lib_mfc_CDC_dtor(void);
uint32_t __stdcall lib_mfc_AfxEnumMetaFileProc(void *, void *, void *, uint32_t, void *);
uint32_t __stdcall fn_49577d(uint32_t);
uint32_t __stdcall fn_4957d3(uint8_t);
uint32_t fn_4957ef(void);
uint32_t __stdcall fn_495831(uint32_t);
uint32_t __stdcall fn_495887(uint8_t);
uint32_t fn_4958a3(void);
uint32_t __stdcall lib_mfc_CPaintDC_ctor(uint32_t);
uint32_t fn_49599e(void);
uint32_t lib_mfc_afxMapHGDIOBJ(void);
uint32_t __stdcall fn_495a22(uint32_t);
uint32_t __stdcall lib_mfc_CPen_ctor(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CBrush_ctor_495b4b(uint32_t);
uint32_t __stdcall lib_mfc_CBrush_ctor_495b95(uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CBrush_ctor_495be2(uint32_t);
uint32_t fn_495c61(void);
uint32_t fn_495c7c(void);
uint32_t lib_mfc_AfxGetMouseScrollLines(void *);
uint32_t __stdcall fn_495e3b(uint8_t);
uint32_t __stdcall lib_mfc_CScrollView_SetScrollSizes(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CScrollView_GetScrollPosition(uint32_t);
uint32_t __stdcall lib_mfc_CScrollView_ScrollToPosition(uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CScrollView_ScrollToDevicePosition(int32_t, int32_t);
uint32_t __stdcall lib_mfc_CArchiveException_GetErrorMessage(uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxThrowArchiveException(uint32_t, uint32_t);
uint32_t __stdcall fn_496e05(uint8_t);
uint32_t lib_mfc_CView_dtor(void);
uint32_t __stdcall lib_mfc_CView_PreCreateWindow(int32_t);
uint32_t lib_mfc_CView_OnPaint(void);
uint32_t __stdcall lib_mfc_CView_GetParentSplitter(int32_t, int32_t);
uint32_t __stdcall lib_mfc_CView_OnPrepareDC(uint32_t, void *);
uint32_t __stdcall fn_4973fe(uint8_t);
uint32_t __stdcall fn_4974d9(uint8_t);
uint32_t lib_mfc_CDocument_dtor(void);
uint32_t lib_mfc_CDocument_SaveModified(void);
uint32_t __stdcall lib_mfc_CDocument_ReportSaveLoadException(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CMirrorFile_Open(uint32_t, uint32_t, uint32_t);
int32_t __stdcall lib_mfc_CDocument_GetFile(uint32_t, uint32_t, uint32_t);
uint32_t __stdcall fn_497eb4(uint8_t);
uint32_t lib_mfc_CMirrorFile_dtor(void);
uint32_t __stdcall lib_mfc_CWinApp_EnableModeless(uint32_t);
uint32_t __stdcall lib_AfxMessageBox(uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxMessageBox(uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxFormatStrings_498914(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxFormatStrings_49894e(void *, void *, int32_t, int32_t);
uint32_t __stdcall lib_mfc_AfxFormatString1(uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxFormatString2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t lib_CFrameWnd_CFrameWnd(void);
uint32_t __stdcall fn_498c0f(uint8_t);
uint32_t fn_498c2b(void);
uint32_t __stdcall lib_mfc_CFrameWnd_OnSetCursor(uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_AfxIsDescendant(void *, void *);
uint32_t __stdcall lib_mfc_CFrameWnd_PreCreateWindow(int32_t);
int32_t __stdcall lib_mfc_CFrameWnd_CreateView(uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CFrameWnd_LoadFrame(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CFrameWnd_OnCmdMsg(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CFrameWnd_OnDDEInitiate(void *, uint32_t);
uint32_t __stdcall lib_mfc_CFrameWnd_ShowControlBar(void *, int32_t, int32_t);
uint32_t __stdcall lib_mfc_CFrameWnd_OnSetMessageString(uint32_t, uint32_t);
uint32_t lib_mfc_CFrameWnd_DestroyDockBars(void);
uint32_t __stdcall lib_mfc_CFrameWnd_OnToolTipText(uint32_t, uint32_t, uint32_t);
uint8_t lib_mfc_AfxOleCanExitApp(void);
uint32_t __stdcall lib_mfc_AfxOleSetUserCtrl(uint32_t);
uint32_t fn_49ad99(void);
uint32_t fn_49adc4(void);
uint32_t fn_49ae1e(void);
int32_t __stdcall lib_mfc_CWnd_GetCheckedRadioButton(int32_t, int32_t);
uint32_t fn_49aed0(void);
uint32_t fn_49b05b(void);
uint32_t fn_49b16c(void);
uint32_t fn_49b1c5(void);
uint32_t fn_49b207(void);
uint32_t fn_49b208(void);
uint32_t __stdcall fn_49b341(uint32_t);
uint32_t __stdcall fn_49b35c(uint32_t);
uint32_t lib_mfc_CDC_GetHalftoneBrush(void);
uint32_t __stdcall lib_mfc_CDC_DrawDragRect(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CDC_Draw3dRect(int32_t, int32_t, int32_t, int32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CFont_CreatePointFont(uint32_t, char *, uint32_t);
uint32_t __stdcall lib_mfc_CFont_CreatePointFontIndirect(void *, int32_t);
uint32_t __stdcall lib_CWinApp_CWinApp(uint32_t);
uint32_t __stdcall fn_49baef(uint8_t);
uint32_t __stdcall lib_mfc_CWinApp_ParseCommandLine(void *);
uint32_t lib_mfc_CCommandLineInfo_ctor(void);
uint32_t __stdcall fn_49bc98(uint8_t);
uint32_t lib_mfc_CCommandLineInfo_dtor(void);
uint32_t fn_49be77(void);
uint32_t fn_49c02e(void);
uint32_t fn_49c02f(void);
uint32_t lib_mfc_CWinThread_ctor(void);
uint32_t lib_mfc_AfxLoadDotBitmap(void);
uint32_t lib_CWinApp_Enable3dControlsStatic(void);
uint32_t lib_mfc_AFX_THREAD_STATE_dtor(void);
uint32_t fn_49c3e7(void);
uint32_t fn_49c401(void);
uint32_t fn_49c402(void);
uint32_t lib_mfc_AFX_MODULE_STATE_dtor(void);
uint32_t lib_mfc_AFX_MODULE_THREAD_STATE_ctor(void);
uint32_t lib_mfc_AFX_MODULE_THREAD_STATE_dtor(void);
uint32_t fn_49c6bc(void);
uint32_t fn_49c6bd(void);
uint32_t fn_49c745(void);
uint32_t lib_AfxGetModuleState(void);
uint32_t lib_mfc_AfxGetModuleThreadState(void);
uint32_t fn_49c86c(void);
uint32_t fn_49c87e(void);
uint32_t fn_49c8a4(void);
uint32_t fn_49c8b6(void);
void * __stdcall fn_49c92a(uint32_t);
uint32_t __stdcall fn_49c948(void *);
int32_t lib_mfc_CProcessLocalObject_GetData(void);
uint32_t __stdcall lib_mfc_AfxTermLocalData(uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CWinApp_SetRegistryKey_49cf5f(uint32_t);
void * __stdcall lib_mfc_CWinApp_GetSectionKey(char *);
uint32_t __stdcall lib_mfc_CWinApp_GetProfileStringA(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __stdcall lib_mfc_CWinApp_GetProfileBinary(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_49d315(void);
uint32_t fn_49d327(void);
uint32_t fn_49d34d(void);
uint32_t fn_49d35f(void);
int32_t lib_mfc_AfxCriticalInit(void);
uint32_t __stdcall lib_mfc_AfxLockGlobals(int32_t);
uint32_t __stdcall lib_mfc_AfxUnlockGlobals(int32_t);
uint32_t fn_49d53a(void);
uint32_t fn_49d544(void);
uint32_t lib_mfc_AfxEnableWin40Compatibility(void);
uint32_t lib_mfc_AfxEnableWin31Compatibility(void);
uint32_t lib_mfc_AFX_CTL3D_STATE_dtor(void);
uint32_t lib_mfc_AFX_CTL3D_THREAD_dtor(void);
uint32_t fn_49d7fa(void);
uint32_t fn_49d7fb(void);
uint32_t fn_49d820(void);
uint32_t fn_49d821(void);
uint32_t __stdcall lib_mfc_AfxWinInit(uint32_t, uint32_t, uint32_t, uint32_t);
int32_t __stdcall lib_mfc_AfxGetFileName(char *, char *, int32_t);
uint32_t lib_mfc_AFX_WIN_STATE_dtor(void);
uint32_t __stdcall lib_mfc_AfxPostQuitMessage(int32_t);
uint32_t lib_mfc_AfxWinTerm(void);
BOOL __stdcall lib_VerQueryValueA(LPCVOID, LPCSTR, LPVOID *, PUINT);
BOOL __stdcall lib_GetFileVersionInfoA(LPCSTR, DWORD, DWORD, LPVOID);
DWORD __stdcall lib_GetFileVersionInfoSizeA(LPCSTR, LPDWORD);
uint32_t Orig_DDraw_CreateColorKeyedSurface640x480(void);
uint32_t __stdcall lib_CString_operator_LPCSTR(char *);
char * lib_fgets(char *, int32_t, void *);
int32_t lib_stricmp(const void *, const void *);
int crt_atexit(void (*)(void));
int crt_strncmp(const char *, const char *, size_t);
char * crt_strupr(char *);
int crt_fprintf(void *, const char *, ...);
uint32_t Rec4fe4c0_GetEntryWord6ByGameStateKeys(void);
struct MapView * Obj4385d0_AllocBuildEntryList(void);
uint32_t Obj6a5944_GetStateIndex(void);
uint32_t Obj6a5944_SetFlagsOnAllGroupsAndItems(void);
uint32_t __fastcall Obj6a5050_SetField10(struct Obj6a5050 *obj, int32_t value);
uint32_t __fastcall UpdatePlayerStats(int32_t row, uint32_t flags, int32_t save);
int32_t __fastcall Audio_CreateSoundBufferFromWave(uint32_t arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4);
int32_t __fastcall Audio_CreateStreamingBufferFromWave(uint32_t arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4);
int32_t __fastcall Voice_CreateBufferFromWave(uint32_t arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4);
void __fastcall ObjE4_SelectEntryById_414440(struct ObjE4 *obj, uint16_t id);
uint32_t __fastcall fn_43a270_edx(uint32_t, uint32_t);
void PlayState_Scroll_43f430(void);
uint32_t Table4e3ac8_ReleaseAllFlaggedEntries(void);
uint32_t __fastcall MousePoint_Delta_40e1e0(uint32_t arg_1, uint32_t arg_2, void * arg_3, void * arg_4);
uint32_t __fastcall MousePoint_AddDeltaClamped(uint32_t arg_1, uint32_t arg_2);
int fn_472b20(int);
uint32_t __fastcall Text_ReadQuotedString_422d80(char *out_buf, uint32_t max_len);
int32_t __fastcall Script_ParsePadsAndEvents(char *text);
HRESULT __stdcall fn_46da68_create(HINSTANCE, DWORD, IDirectInputA **, void *);
uint32_t __fastcall fn_414d90_original(struct ObjE4 *, int32_t, int32_t, uint32_t);
uint32_t Input_PollKeyboardAnyKey(void);
uint32_t Input_PollKeyboardBindings(void);
uint32_t Audio_ReapplyVolumeToFlaggedEntries(void);
uint32_t Table4d8108_RestoreFlag8EntriesVolume(void);
uint32_t DDraw_ClearBuffers(void);
uint8_t DDraw_BltBackToPrimary(void);
uint32_t Rec4e30ec_Reallocate_40a140(void);
void __fastcall orig_fn_403ef0(intptr_t ecx);
uint32_t Objs4e30ec_BuildPerArmyPointerArrays(void);
uint32_t PlayState_FreeAllBuffersAndTables(void);
uint32_t Copy_40c5d0(void);
uint32_t Globals4e2e18_CopyTo4e2e00_40c600(void);
void Map_BuildCellPositionTable_40db10(void);
uint32_t ClearForKeyWhereArmyFieldZero_40e700(void);
uint32_t StrSlots_FreeAll_40e7b0(void);
uint32_t Nop_415dc0(void);
uint32_t Table4f7330_LoadFromTable4fe9f4(void);
uint32_t Armies_FreeAllWithBufs_418b00(void);
uint32_t Obj4b4188_FillTable4f75e8FromArray218Slots_418bc0(void);
uint32_t __fastcall LoadMissionStatsAndResetArmyTotals_419430(uint32_t arg_1);
uint32_t Army_InitAllSlots_4199e0(void);
uint32_t Input_ReadJoystickState_4fe178(void);
void Input_DispatchJoystickBindings(void);
uint32_t Input_PollJoystickAxesAndFireBoundKeys(void);
uint32_t Load_RunInitStagesWithProgress(void);
uint32_t PlayState_FreeResources_424500(void);
uint32_t Game_InitStatsAndEvents_424910(void);
uint32_t State69dbcc_FreeAll_424960(void);
uint32_t PlayState_DrawFrame_424ab0(void);
uint32_t PlayState_ScrollViewportAndRefreshWidgets_424b80(void);
uint32_t Table4d8108_MuteActiveCategories(void);
uint32_t Audio_OpenAndDispatchPendingFlags(void);
uint32_t Net_InitPacketDescriptors(void);
uint32_t __fastcall Net_SendPacket1_4254c0(uint32_t arg_1, uint32_t arg_2);
uint32_t fn_427260_GetTickCount(void);
uint32_t Map_InitCellGridState(void);
void ObjE4Table67b498_ClearAndCreateAll_434930(void);
uint32_t Table67b498_FreeAllEntryBuffers(void);
uint32_t Grid691a00_Init(void);
uint32_t Lists691968_FreeAllNodesThenTable691a00(void);
uint32_t Globals6969e0_Init(void);
uint32_t Global6969e0_Zero_43e650(void);
uint32_t Set_g_696eb4_43ea90(void);
uint32_t __fastcall Progress_DrawBar_441990(int32_t arg_1, int32_t arg_2);
void Game_SetFlagsAndSendPacket_441ef0(void);
uint32_t Obj696eac_Free(void);
void Obj696eac_CreateForSelectedRecordTable(void);
uint32_t Obj696eac_SubmitTextEntryIfPresent_443780(void);
uint32_t ObjectsDat_Release(void);
uint32_t Objects_InitSlotTablesAndTwoLists(void);
void RecArrays_FreeAllLists(void);
uint32_t Script_RegisterGameObjects(void);
uint32_t Set_g_6a547c_Zero_4611e0(void);
uint32_t LoadObjects_Misc_airs(void);
uint32_t Globals6a5638_ReleaseImagesAndReset(void);
uint32_t FreeBuf6a5944AndReleaseGlobals(void);
uint32_t Obj6a5944_CallCallbackThenFn4206a0(void);
void Obj6a5944_CallCallback_463870(void);
uint32_t GameState_EnterStatSubState(void);
uint32_t GameState_ResetScreenAndInstallHandlerTableBySubState(void);
uint32_t ScreenPlayOptions_Enter(void);
uint32_t G6a5944_ReleaseAndClear(void);
uint32_t Screens_LoadImageOrTitleLegal(void);
uint32_t Obj6a5944_IsStateInSet(void);
uint32_t App_Initialize_401000(void);
uint32_t App_CallConstructor_401010(void);
uint32_t RegisterAtExit_401020(void);
uint32_t App_DestructorCall_401030(void);
uint32_t App_GetMessageMap_401040(void);
uint32_t Dlg450640_RunModal(void);
uint32_t __stdcall CMainFrame_401700(uint32_t arg_1);
uint32_t __stdcall Mem_OperatorDeleteStdcall(uint32_t arg_1);
uint32_t __stdcall CMainFrame_401730(uint32_t arg_1);
uint32_t Audio_SaveSettings(void);
uint32_t Audio_CloseOrFreeTables(void);
uint32_t Audio_Close(void);
int32_t __fastcall Audio_LoadByKindAndRegister(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Audio_StartOrCreateEntryById(int32_t arg_1, uint32_t arg_2);
uint32_t fn_4022e0(void);
uint32_t __fastcall Audio_SetEntryVolumeById(int32_t arg_1, uint32_t arg_2, int32_t arg_3);
uint32_t Get_g_4e2120_4023f0(void);
int32_t __fastcall Audio_CreateBuffersFromIdListReversed(uint32_t arg_1, void *arg_2, uint32_t arg_3);
uint32_t __fastcall SetEntryField44Or48ByFlag4_4024a0(uint32_t arg_1, uint32_t arg_2, uint8_t arg_3);
uint32_t __fastcall Audio_SetCategoryVolume(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall CallIfTableOrTimerHasEntry_402550(uint32_t arg_1, uint32_t arg_2);
uint32_t g_4ab258_Get_4026e0(void);
uint32_t Global4e3b10_Get_4027b0(void);
uint32_t Table4d8108_RestoreFlag1EntriesVolume(void);
uint32_t g_4b280c_Get_402890(void);
uint32_t __fastcall Table4d8108_ReleaseEntryByKey(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Audio_OffsetVolumeById(int32_t arg_1, uint32_t arg_2);
uint32_t fn_402f80(void);
uint32_t __fastcall Audio_SetVolumeByDistance(int32_t arg_1, uint32_t arg_2);
int32_t __fastcall Audio_StartSoundScaledByDistance(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Audio_SetVolumeFromPercentPassArg(int32_t arg_1, int32_t arg_2, uint32_t arg_3);
void Audio_ReleaseAllEntries(void);
uint32_t Global4e2118_Get_403700(void);
uint32_t SetAlignedPtr_4037d0(void);
uint32_t g_4e221c_SetAlignedPtr_4037e0(void);
uint32_t SetAlignedPtr_4037f0(void);
uint32_t g_4e2da8_SetAlignedPtr_403800(void);
uint32_t Set_g_4e2218_403810(void);
uint32_t g_4e2218_SetAlignedPtr_403820(void);
uint32_t SetFromG4e221c_403830(void);
uint32_t g_4e2440_SetFromG4e221c_403840(void);
uint32_t Pal_ResetSystemPaletteUse(void);
uint32_t Palette_LoadFinalUnlessMainFrameFlagSet(void);
uint32_t __fastcall Table696f00_ScatterReadFile256(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall PointHitTest_403fd0(uint32_t arg_1, uint32_t arg_2, void * arg_3);
uint32_t __fastcall Rle_HitTestPoint(uint32_t arg_1, uint32_t arg_2, void * arg_3);
uint32_t __stdcall fn_404380(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
uint32_t __fastcall Rle_FillShapeRunsUnclipped(int32_t arg_1, int32_t arg_2, int32_t arg_3, uint8_t arg_4);
int32_t __fastcall RunRows_Copy(char * arg_1, char * arg_2, int32_t arg_3, uint32_t arg_4, uint32_t arg_5);
void __fastcall Pts_SubtractGlobalOffset4e2de8_FromTwo(void * arg_1, void * arg_2);
uint32_t __fastcall Point16_ClampOffsetFromPointToSize4e2dec(void *arg_1, void *arg_2);
uint8_t __fastcall Rect_ContainsPoint16(void * arg_1, void * arg_2);
uint32_t __fastcall Rect16_ContainsPoint16(void * arg_1, void * arg_2);
int32_t __fastcall Int32_ClampToRange(int32_t arg_1, int32_t arg_2, int32_t arg_3);
uint32_t __fastcall Point16_SetXToMinus1IfOutsideRect(void * arg_1, void * arg_2);
uint32_t __fastcall Rect_IntersectInPlace(void * arg_1, void * arg_2);
uint32_t __fastcall Rect16_IntersectToOutput(void * arg_1, void * arg_2, void * arg_3);
uint32_t __fastcall Palette_GetNearestIndexOrCornerPixel(const struct PixelSurface *image, uint32_t color);
uint32_t DDraw_UnlockBackSurfaceIfLocked(void);
uint32_t __fastcall Gfx_FillBackSurfaceVSpanCurrentColor(int32_t arg_1, int32_t arg_2, int32_t arg_3);
uint32_t __fastcall Gfx_FillBackSurfaceHSpanCurrentColor(int32_t arg_1, int32_t arg_2, int32_t arg_3);
uint32_t fn_406110(void);
uint32_t fn_406120(void);
uint32_t __fastcall DDraw_FillBackSurfaceRect(uint32_t arg_1, uint32_t arg_2);
int32_t __fastcall DDraw_CreateColorKeyedSurface(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
uint32_t __fastcall DDraw_RemapBackBufferRect_4066c0(uint32_t x, uint32_t y, const uint8_t *shape, struct ObjE4 *obj, uint32_t param5);
uint32_t __fastcall Image_BlitTransparentRunRowsClipped_406cb0(char * arg_1, int32_t arg_2, char * arg_3, void * arg_4);
uint32_t __fastcall Pixels_CopyRectThroughLookup(void * arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4, void * arg_5, int32_t arg_6, int32_t arg_7);
uint32_t __fastcall Bitmap_WriteFileAndDelete(uint32_t arg_1, void * arg_2, void * arg_3);
uint32_t MainWnd_PostClose_407710(void);
uint32_t ToggleGameField2c_MuteOrRestoreFlag1Entries_407750(void);
uint32_t WM_COMMAND_32774_Set_g_60c2e0_1_407760(void);
uint32_t OnCommand40012_407770(void);
uint32_t fn_407780(void);
uint32_t fn_407790(void);
uint32_t CMainFrame_GetRuntimeClass(void);
uint32_t CMainFrame_407810(void);
uint32_t __stdcall Key_MapNavVkToNumpadVk(uint32_t arg_1, uint32_t arg_2);
uint32_t __stdcall CMainFrame_OnPaletteChanged(uint32_t arg_1);
uint32_t WM_COMMAND_32771_Toggle_g_4e2e70_409430(void);
uint32_t CMainFrame_Command_32795_409460(void);
uint32_t __stdcall CMainFrame_OnUpdateCommand32795_SetCheckFromDword4d8100(void * arg_1);
uint32_t __stdcall CMainFrame_OnUpdateUntrafficable_4094a0(void * arg_1);
uint32_t __stdcall UI_RunModalDialogRes205WithText(uint32_t arg_1, int32_t arg_2);
uint32_t __stdcall UI_RunModalDialog_409780(uint32_t arg_1, int32_t arg_2);
uint32_t __stdcall CMainFrame_OnUpdateCommand32778_CallVtableSlot0With1_4098c0(void *arg_1);
uint32_t CMainFrame_OnCommand32779_Set60c2e0To2_4098d0(void);
uint32_t __stdcall CMainFrame_OnUpdateCommand32779_CallVtableSlot0With1_4098e0(void * arg_1);
uint32_t CMainFrame_OnCommand32782_Empty_4098f0(void);
uint32_t __stdcall CMainFrame_OnUpdateCommand32782_Empty_409900(uint32_t arg_1);
uint32_t CMainFrame_Command_32784_409910(void);
uint32_t CMainFrame_EmptyCommand_409960(void);
uint32_t __stdcall CMainFrame_OnUpdateCommand32797_Empty_409970(uint32_t arg_1);
uint32_t Counter4e2e74_IncrementMod3(void);
uint32_t __stdcall CMainFrame_OnUpdateCommand32798_SetCheckFrom4e2e74(void * arg_1);
uint32_t CMainFrame_OnCommand32799_Set4fe150To1_4099c0(void);
uint32_t __stdcall CMainFrame_OnUpdateCommand32799_Enable_4099d0(void * arg_1);
uint32_t Flag4abb38_ToggleAndSetFlag4e2e70(void);
uint32_t Game_IsField68NonZero(void);
uint32_t __stdcall ShowPads_UpdateUI_409a60(void * arg_1);
uint32_t __stdcall CMainFrame_OnUpdateCommand40017_409a80(void * arg_1);
uint32_t CMainFrame_Command_40014_409a90(void);
uint32_t __stdcall CMainFrame_OnUpdateCommand40014_Empty_409aa0(uint32_t arg_1);
uint32_t CMainFrame_OnCommand40030_Set60c2e0To6_409ac0(void);
uint32_t Flag4fe148_Toggle(void);
uint32_t __stdcall CMainFrame_OnUpdateCmd0x9c5f_Flag4fe148(void *arg_1);
uint32_t CMainFrame_OnCmd0x9c60_CycleByte4e2e80(void);
uint32_t __stdcall CMainFrame_OnUpdateCmd0x9c60_Mode4e2e80(void *arg_1);
uint32_t __stdcall CMainFrame_OnUpdateCmd0x9c61_Flag4e2e30(void * arg_1);
uint32_t Flag4e2e3c_Toggle(void);
uint32_t Flag4e2e34_Toggle(void);
uint32_t Flag4e2e38_Toggle(void);
uint32_t __stdcall CMainFrame_OnUpdateCmd0x9c64_Flag4e2e38(void *arg_1);
uint32_t CMainFrame_OnCommand40037_Empty_409cc0(void);
uint32_t __stdcall CMainFrame_OnUpdateCommand40037_Empty_409cd0(uint32_t arg_1);
uint32_t Obj6a5944_SetFlagsOnAllGroupsAndItems_Then_CallCallbackThenFn4206a0_409ce0(void);
uint32_t __stdcall CMainFrame_409d60(uint32_t arg_1);
uint32_t Time_StoreCurrentTime_409d70(void);
uint32_t Time_StoreCurrentTime(void);
uint32_t Map_LoadTileFileAndInitOnce(void);
uint32_t Map_MarkBorderAndValueFCells(void);
uint32_t __fastcall Table4af4c0_WalkWithinRange_40be20(void * arg_1, void * arg_2, void * arg_3);
uint32_t __fastcall fn_40c090(uint32_t arg_1, uint32_t arg_2, int32_t arg_3);
uint32_t Set_g_4e30e4_40c5c0(void);
uint32_t __fastcall ObjE4_BuildCellMaskAndApplyToGrids_40d3a0(int32_t arg_1, void *arg_2);
uint32_t Counter4e3ab8_IncrementMod29(void);
uint32_t __fastcall IntArray_ContainsValue(int32_t arg_1, void * arg_2, int32_t arg_3);
uint32_t __fastcall fn_40d600(struct ObjE4 *obj, uint32_t arg_2);
uint32_t __fastcall fn_40d9d0(uint32_t arg_1, void * arg_2);
int32_t __fastcall MapPadPosition_Read_40dc90(int32_t arg_1, void * arg_2);
uint32_t __fastcall Short_ClampInPlace(void * arg_1, int32_t arg_2, int32_t arg_3);
uint32_t MousePoint_CopyTo_g_4e3050_40e090(void);
uint32_t __fastcall MousePoint_AddDeltaClamped_40e2b0(int16_t arg_1, int16_t arg_2);
uint32_t Nop_40e680(void);
uint32_t CopyToNames_40e790(void);
uint32_t DirectSound_ErrorString_ControlNotAvailableCase_40eec0(void);
uint32_t fn_40f5b0(void);
uint32_t fn_40f5c0(void);
uint32_t __fastcall Table4e3ad0_SetEntryFlag200Or400_40f750(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Table4e3ad0_SetEntryFrequency(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall SoundRec4e3ad0_SetVolumeById(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Table4e3ad0_SetEntryPan(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Buf4e3ad4_GetValueByKeyAndOffset(int32_t arg_1, int32_t arg_2);
uint32_t Get_g_4b280c_40fed0(void);
uint32_t g_4b280c_Toggle_40fee0(void);
uint32_t g_4b2810_Get(void);
uint32_t Audio_GetEntryTable(void);
uint32_t __fastcall Audio_LoadWave(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, void * arg_4);
uint32_t Obj4e3af4_ReleaseAndClear(void);
uint32_t Audio_GetGlobalPtr4e3af4_4104d0(void);
uint32_t __fastcall Table4e3ae4_FindEntryById(int32_t arg_1, struct SoundRecord **arg_2, uint32_t *arg_3);
uint32_t __fastcall Table4e3ae4_FindEntryByKey0_Status(int32_t arg_1, void * arg_2);
uint32_t __fastcall StringTable4e3afc_FindOrAddByTagAndText(uint32_t arg_1, void * arg_2);
uint32_t Buf4e3b04_GetDword4(void);
uint32_t fn_410fd0(void);
uint32_t fn_410fe0(void);
uint32_t __fastcall Table4e3b0c_SetFlag200Or400Key4_4113c0(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Table4e3b0c_SetFlag200Or400Key0xc_411430(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Table4e3b0c_SetEntryFrequencyByKey4(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Table4e3b0c_SetEntryPanByKey4(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Table4e3b0c_SetEntryField44ByKey4(int32_t arg_1, uint32_t arg_2);
uint32_t fn_4123a0(void);
uint32_t Audio_ReturnVolume_4123c0(void);
uint32_t __fastcall Audio_CreateStreamingBufferFromWave_Forward_412420(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
uint32_t Audio_ServiceStreamingEntries(void);
uint32_t Global4e3b10_Get_412590(void);
uint32_t Global4e3b10_Toggle_4125a0(void);
uint32_t fn_4125b0(void);
uint32_t Rec4e3b38_ClearAll(void);
uint32_t fn_4125e0(void);
uint32_t __fastcall File_LoadText(uint32_t arg_1, char *arg_2);
uint32_t __fastcall Surface_RestoreAndGetDC_413900(void * arg_1, uint32_t arg_2);
uint32_t __fastcall fn_413930(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Gfx_TextOut(void * arg_1, int32_t arg_2, int32_t arg_3, char * arg_4, int32_t arg_5);
uint32_t __fastcall wrap_SelectObject(void * arg_1, int32_t arg_2);
uint32_t __fastcall Gdi_SetTextCharExtraThenMapMode(void * arg_1, int32_t arg_2, int32_t arg_3);
uint32_t __fastcall SetTextColours_413e00(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall fn_413e10(void * arg_1, void * arg_2);
int32_t __fastcall Math_AddThenMaskMagnitude0xff(int32_t arg_1, int32_t arg_2);
int32_t __fastcall Math_SubtractMod256(int32_t arg_1, int32_t arg_2);
uint32_t SpriteCatalog_LoadInvisibleAxcOnce(void);
uint32_t Global4eb2a0_ReleaseAndClear(void);
uint32_t __fastcall ObjE4_SetField80_4143b0(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall fn_414820(int32_t arg_1, int32_t arg_2);
uint32_t fn_414ac0(void);
uint32_t __fastcall fn_4156c0(void *arg_1, void *arg_2);
uint32_t fn_415e70(void);
uint32_t __stdcall Geom_IsPointInConvexQuad(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
uint32_t __fastcall Map_AreAllMaskCellsInBoundsAndEmpty(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall Map_IsCellInBoundsAndEmpty(int32_t arg_1, int32_t arg_2, uint32_t arg_3);
uint32_t __fastcall Map_IsCellInBoundsAndByteBelow0f(int32_t arg_1, int32_t arg_2, uint32_t arg_3);
uint32_t fn_4166c0(void);
int32_t __fastcall Army_FindItemAtCell(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Army_ClaimFreeItemAndDeploy(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
int32_t __fastcall Army_ClaimFreeItem(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall fn_4183e0(struct ObjE4 *obj, int32_t frame);
int32_t __fastcall Obj416430_Damage_418460(void * arg_1, int32_t arg_2, int32_t arg_3, uint32_t arg_4, int32_t arg_5);
uint32_t __fastcall Obj_ControlLoopedAudioHandle(int32_t arg_1, int32_t arg_2);
int32_t __fastcall Army_CollectItemsMatchingIdField(uint32_t arg_1, int32_t arg_2, void * arg_3);
uint32_t ReleaseLoopedAudio_418aa0(void);
uint32_t Obj4490d0_ControlLoopedAudioIfField2D0_418ac0(void);
int32_t Load_RunUnitInitStagesOnce(void);
uint32_t PlayState_ReleaseTable4fdfd8AndPtrs4f72b0(void);
uint32_t List4fe4c0_MarkCurrentEntryAndTestIsLast(void);
uint32_t Table4fe4c0_GetAt4fe71c_418d10(void);
int32_t List4fe4c0_GetCurrentSubRecord(void);
int32_t List4fe4c0_GetCurrentEntryPtr(void);
uint32_t List4fe4c0_AdvanceToNextRecord(void);
uint32_t __fastcall fn_419100(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t Army_RunUpdatesAndAnimFrames_419c10(void);
uint32_t Armies_FreeAndClearAll(void);
uint32_t fn_41a180(void);
uint32_t Army_ClearHeadDwordsAt4f9194(void);
uint32_t __fastcall Stats_LoadMissionAsf(uint32_t arg_1, uint32_t arg_2);
uint32_t Table4fe4c0_IsCurrentKeyAtIndexZero(void);
uint32_t Units_InitSprites(void);
uint32_t __fastcall Obj4490d0_SetField0xe0_ThenForward_ResetAndNewObj43b480s_41ace0(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall ArmyItem_41aff0(struct ArmyItem * arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t fn_41b4e0(void);
uint32_t fn_41b4f0(void);
uint32_t Army_FindNextWithFirstDwordSetLoop_41b500(void);
uint32_t __fastcall fn_41b610(int32_t arg_1, uint32_t arg_2);
int32_t __fastcall Army_CollectEntryIdsAndCount_41b750(uint32_t arg_1, void *arg_2);
uint32_t ArmyItem_ResetAndUnlink_41c980(void);
uint32_t __fastcall Army_RecordSighting_41cf20(int32_t arg_1, uint32_t arg_2);
uint32_t Nop_41d340(void);
uint32_t __fastcall Army_ForEachItem_41de60(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6, uint32_t arg_7, uint32_t arg_8, uint32_t arg_9);
uint32_t __fastcall ArmyItem_Call43b6c0Or43b660_41df50(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Army_CopyObj1eTo1cOrRaise42dOr42fTo3ByEdx_41e250(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Army_SetRecordField07c_41e6a0(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall ObjId_HealByPercent(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Event_ArmyItemStoreObjectPosition_41e9c0(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
uint32_t __fastcall SnapPositionAndQueueEvent_41eac0(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Army_SnapPosThenConsumeKindCounterAndQueueEvent_41eae0(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t __fastcall ObjId_DispatchByTypeField(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t __fastcall Army_SetDwordAt4f9194BothWays_41ebf0(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Army_ClearDword_41ec30(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Army_Obj4490d0HasField28cOr290_41ee20(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall Army_CheckObjFields_41ef60(uint32_t arg_1, int32_t arg_2);
uint32_t Obj_DispatchType3ForAllArmyItemsAndRecs(void);
uint32_t ReturnConst_0_41f320(void);
uint32_t __fastcall DInputDevice_SetPropertyDword(void *arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
uint32_t Joystick_IsDevicePresentAndEnabled(void);
uint32_t HasJoystick_41f9c0(void);
uint32_t Objs4fe474_ReleaseAll(void);
uint32_t Set_g_4fe46c_ToAddr_4d0c98_4203f0(void);
uint32_t Cursor_Init(void);
void Globals4fe3f8_ReleaseImageAndReleaseObj4fe49c(void);
uint32_t Init4fe448_RunOnce(void);
uint32_t StaticInit_420700(void);
uint32_t InitFromCwd_ARMYMEN_420710(void);
uint32_t AtExit_DestroyObj4fe4a0_420730(void);
uint32_t __fastcall Obj696eac_AddWrappedTextForKey(uint32_t arg_1, uint32_t arg_2);
uint32_t Tables4fe600_4fe708_Clear(void);
uint32_t __fastcall Struct20_Swap(void * arg_1, void * arg_2);
uint32_t Keyword_TROOPERS(void);
uint32_t Text_ReadIntFieldIntoCurrent(void);
void Keyword_AVI(void);
uint32_t Text_ForceNewlineAtCursor(void);
uint32_t Rec4fe4c0_CallTable6a5bb8LookupPerEntryCount_422e90(void);
int32_t fn_422f30(void);
uint32_t Nop_422f70(void);
int32_t Terrain_FindIndex(void);
uint32_t g_4fe708_Get(void);
uint32_t fn_4232e0(void);
uint32_t __fastcall Obj_CallFn43b020OnField0x10IfNonNull_4232f0(struct Game *self_);
uint32_t Nop_423550(void);
uint32_t Ai_ClearStateAndLoadDefault(void);
uint32_t Ai_FreeDataAfterEmptyCall43a3c0_4235b0(void);
uint32_t __fastcall Table_GetRecordPtrByKindAndIndex(int32_t arg_1, int32_t arg_2);
uint32_t Nop_423710(void);
uint32_t Net_ClassifySlotSampleAverages_423720(void);
uint32_t ExitPlayState_Enter(void);
uint32_t ExitPlayState_Leave(void);
uint32_t ExitPlayState_Handler0c(void);
uint32_t ExitPlayState_Frame(void);
uint32_t ExitPlayState_Handler14(void);
uint32_t Game_ClearFlag200AndInstallHandlerTable_4245d0(void);
uint32_t MovieState_Handler0c(void);
uint32_t MovieState_Frame(void);
uint32_t MovieState_Handler14(void);
uint32_t fn_4249d0(void);
uint32_t fn_424e20(void);
uint32_t Net_ShutdownSession(void);
uint32_t wrap_CreateDialogParamA(void);
uint32_t __fastcall Net_ApplyPlayerSlotFlagsMessage(int32_t arg_1, uint32_t arg_2);
uint32_t Game_EnterPlaySubState_4256c0(void);
uint32_t Net_SendPacket_SetSubState_425780(void);
uint32_t __stdcall Net_CountPlayersCallback_4257e0(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
uint32_t Net_EnumPlayersWithCallback(void);
uint32_t Net_QuerySessionAndEnumPlayers(void);
uint32_t Net_InitGlobalAndRegisterAtexit_426090(void);
uint32_t Net_InitGlobal_4260a0(void);
uint32_t Net_HasDirectPlayInterface(void);
uint32_t Obj4b4188_SetField2a8To1_426ee0(void);
uint32_t GetObj4b4188Field2a8_426ef0(void);
int32_t __stdcall Obj4b4188_FindNonLocalPlayerSlot(int32_t arg_1);
uint32_t __stdcall Obj_FindNonLocalPlayerSlot_427050(uint32_t arg_1);
uint32_t __stdcall Obj4b4188_FindNonLocalPlayerSlot_Forward_4270d0(uint32_t arg_1);
uint32_t __stdcall Obj4b4188_RemapIdPlayerBitsViaArray218(uint32_t arg_1);
uint32_t __stdcall Obj4b4188_RemapIdPlayerBitsViaGetValue(uint32_t arg_1);
uint32_t StaticInit_4278f0(void);
uint32_t ReturnAddrOf_g_507e18_427900(void);
uint32_t Forward_fn_427940_WithG_507e18_427920(void);
int32_t __fastcall ObjId_LookupMemberAddr(uint32_t arg_1, int32_t arg_2);
uint32_t fn_427ce0(void);
uint32_t __fastcall Obj_AdjustFieldBc_427f50(int32_t arg_1, uint32_t arg_2);
uint32_t CSpriteCatalog_GetRuntimeClass(void);
uint32_t CSpriteCatalog_RegisterClass_428040(void);
uint32_t CSpriteCatalog_RegisterClass(void);
uint32_t __stdcall CSpriteCatalog_ArchiveReadPtr(uint32_t arg_1, void * arg_2);
uint32_t Globals507eec_Clear(void);
struct CSpriteSequence * CSpriteSequence_CreateObject(void);
uint32_t CSpriteSequence_GetRuntimeClass(void);
uint32_t CSpriteSequence_RegisterClass_4289e0(void);
uint32_t CSpriteSequence_RegisterClass(void);
uint32_t __stdcall CSpriteSequence_ArchiveReadPtr(uint32_t arg_1, void * arg_2);
uint32_t thunk_CPtrArray_Destructor_428af0(void);
uint32_t __stdcall Mem_ZeroDwords(void * arg_1, int32_t arg_2);
uint32_t __fastcall CSpriteCatalog_SetupSlotsFromTable_Forward_4293f0(uint32_t arg_1, uint32_t arg_2);
uint32_t thunk_AfxTryCleanup_429520(void);
uint32_t Forward_fn_429540_429530(void);
uint32_t Get_g_4e3aa4_Then_Set_g_507f00_429540(void);
uint32_t thunk_DebugBreak(void);
uint32_t Reset_429560(void);
uint32_t ReturnConst_0_4295c0(void);
uint32_t GameState_IfSubState1Every0x4a_4295d0(void);
uint32_t fn_42a220(void);
uint32_t Map_AllocCellBuffers(void);
uint32_t Map_AllocFourZeroedCellBuffers(void);
uint32_t Map_InitNeighbourOffsetTables(void);
uint32_t Map_FillBorderMarginCellsWith7f(void);
uint32_t Map60c2e4_SetIfBuffersAllocated(void);
int32_t __fastcall Map_ApproxDistanceCells(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Grid608434_SetBit_42c330(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Set6083d0AndMask608438ByFlags_42c370(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall Grid608424_OrBitIntoIndexAnd8Neighbours(int32_t arg_1, int32_t arg_2);
uint32_t __stdcall Nop_Ret4_42ca40(uint32_t arg_1);
uint32_t __fastcall Map_AreCellsAdjacent(uint32_t arg_1, uint32_t arg_2);
int32_t __fastcall ObjList_CompareDrawOrder(struct ObjE4 *a1, struct ObjE4 *a2);
uint32_t __fastcall ObjList_InsertSortedByDrawOrder(int32_t node, void *list_head_ptr);
uint32_t __fastcall DList_UnlinkNode(int32_t arg_1, void * arg_2);
uint32_t Nop_42e3d0(void);
uint32_t DDraw_WithLockedBackSurface_42e460(void);
uint32_t UnlockSurface_42ec80(void);
uint32_t __fastcall Grid_ResizeAndClearCells(void *arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4);
uint32_t List60da68_Reset(void);
uint32_t fn_431740(void);
uint32_t __stdcall Nop_Ret16_431850(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
uint32_t __fastcall LinkedRing_CheckFlags70_432010(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Guid_ToBracedWideString(int32_t arg_1, void * arg_2);
uint32_t __fastcall Guid_IsEqual(void * arg_1, void * arg_2);
uint32_t __fastcall Guid_ParseBracedString(uint32_t arg_1, void * arg_2);
uint32_t __fastcall wrap_WideCharToMultiByte(char * arg_1, void * arg_2, int32_t arg_3);
uint32_t __fastcall wrap_MultiByteToWideChar(void * arg_1, char * arg_2, int32_t arg_3);
int32_t __fastcall GetRandomInRange_432450(int32_t arg_1, int32_t arg_2);
double __stdcall Rand_DoubleInRange(double arg_1, double arg_2);
int32_t __fastcall Math_ApproxDistanceShortPoints(void * arg_1, void * arg_2);
uint32_t fn_432740(void);
uint32_t __fastcall Net_QueueAppend_4327a0(struct NetQueue *queue, struct NetQueueNode *node);
int32_t __fastcall Net_SetOrClearNodeFlagsById(void * arg_1, int32_t arg_2, int32_t arg_3, uint32_t arg_4);
uint32_t __fastcall Net_Queue_CopyNodeDataById(void * arg_1, int32_t arg_2, void * arg_3);
uint32_t __fastcall NodeList_TakeNodeMatchingMask67b480(void * arg_1, void * arg_2);
void __fastcall MutexList_RemoveNode(struct NetQueue *arg_1, struct NetQueueNode *arg_2);
uint32_t thunk_GetTickCount_432b40(void);
int32_t GetTickCount_Add_432b50(void);
uint32_t fn_433140(void);
uint32_t Net_ReceiveThread(void);
uint32_t Net_StartReceiveThread(void);
uint32_t Net_ProcessQueue(void);
uint32_t wrap_PostMessageA_4338e0(void);
int32_t Table674268_FindEntryByLocalId(void);
uint32_t Table674268_ResetActiveEntries_433da0(void);
uint32_t __fastcall Net_RemoveRecordByKey(int32_t arg_1, int32_t arg_2);
uint32_t Net_SendDueQueueEntries(void);
uint32_t fn_434250(void);
uint32_t FormatStringAndSetState3Once_434260(void);
uint32_t __fastcall SetDwordAt0x420IndexedMod0x78To1_434290(int32_t *arg_1, uint32_t arg_2);
uint32_t __fastcall ClearDwordAt0x420IndexedMod0x78_4342b0(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Net_SetOneAndReturnQuotient_4342f0(uint32_t *arg_1, uint32_t arg_2);
uint32_t Nop_434870(void);
uint32_t Nop_434880(void);
uint32_t Nop_434890(void);
uint32_t Explosions_Init(void);
uint32_t ReleaseSpriteCatalog_434900(void);
uint32_t Nop_4349a0(void);
uint32_t Noop_434a40(void);
uint32_t ObjE4Array67b498_UpdateActiveEntries(void);
uint32_t __fastcall Display_SetPixelIfInRect4e2fd4(uint16_t arg_1, uint16_t arg_2);
uint32_t __fastcall fn_4359c0(void * arg_1, int32_t arg_2);
uint32_t __fastcall Obj_SetField0x84_436ee0(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall ArmyItem_4370c0(struct ArmyItem * arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t __fastcall Net_SendMsgType6(void * arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, int32_t arg_5);
uint32_t __fastcall Obj_DrawClippedPathLines(int32_t arg_1, void * arg_2, uint32_t arg_3, uint32_t arg_4);
uint32_t __stdcall Point16_AreEqual(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Net_AppendMsgType0xa_438120(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
uint32_t fn_4381f0(void);
uint32_t fn_438200(void);
uint32_t __fastcall ArmyItem_SetWordField0x8_4382e0(struct ObjE4 *arg_1, uint16_t arg_2);
uint32_t fn_438490(void);
uint32_t Palette_FormatBmpName(void);
uint32_t __fastcall Point_ConvertToShortsInMapBounds_4393f0(struct MapView *param1, void *param2, void *param3);
uint32_t BlitAndTextSound_439570(void);
uint32_t __fastcall Fire_ProcessOrStoreTargetRange_43a1d0(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Fire_ProcessOrStoreTargetRange_43a220(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Code_Map0B0C0DAtLeastArg2_43a270(uint32_t arg_1, int16_t arg_2);
uint32_t Nop_43a3c0(void);
uint32_t __fastcall Grid691a00_AllocCells(int32_t arg_1, int32_t arg_2);
uint32_t Lists691968_TickDownByte138(void);
void * __fastcall List_FindNodeByDataDword(void * arg_1, void * arg_2, int32_t arg_3);
int32_t __stdcall Grid6919f8_PointToCellIndex(uint32_t arg_1);
uint32_t __fastcall Obj_ListContainsPtr(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Table691980_ContainsEntryWithSameDataDword(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Grid691a00_CellHasNodeWithSameKey(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Obj_HasAllFlagBits(struct CObArray *arg_1, uint32_t arg_2);
uint32_t fn_43b150(void);
uint32_t fn_43b160(void);
uint32_t fn_43b170(void);
uint32_t fn_43b180(void);
int32_t __fastcall Map_CellIndexFromPixelCoords(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall DDraw_FillWhiteMarkerAtPoint(int16_t arg_1, int16_t arg_2);
uint32_t __stdcall DrawBoxAtPoint_43b270(uint32_t arg_1);
uint32_t Buf6968ac_AllocZeroed(void);
uint32_t __fastcall ObjHead_Init_43b4f0(uint32_t arg_1, void * arg_2, int32_t arg_3);
uint32_t __fastcall Obj43b480_SetModeFromCellCrossProductOrField8_43b8a0(int32_t arg_1, int32_t arg_2, int32_t arg_3);
uint32_t Bufs6968ac_6968b0_FreeAll(void);
uint32_t __fastcall Obj43b480_SetField6C_43d480(struct Trooper * arg_1, uint32_t arg_2);
uint32_t __fastcall Obj43b480_CreateLinkedObj446190_43d570(struct Trooper * arg_1, uint32_t arg_2);
uint32_t __fastcall Obj_SetWrapped256Field74(int32_t arg_1, int32_t arg_2);
uint32_t Ptr6968b0_FreeAndClear(void);
uint32_t Globals6969e0_Clear(void);
uint32_t Anim_StopTriangleWave_43e760(void);
uint32_t Anim_TriangleWavePercentGuarded_43e780(void);
uint32_t __fastcall DeployUnitAndSend_43ea30(void * arg_1, uint32_t arg_2);
uint32_t fn_43eca0(void);
uint32_t fn_43ecb0(void);
uint32_t Cursor_SelectSlotAndDrawImage_43ed90(void);
int32_t __fastcall Math_CircularAbsDiff256(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall ObjSlots_SelectSlot_43f610(int32_t arg_1, uint32_t arg_2);
uint32_t Globals696eb4_ResetIfSubState1(void);
uint32_t ObjSlots_MoveG6968b8ToFirstFreeSlotAndSelectSlot0_43f670(void);
int32_t Obj4b4188_CountMatchingSlots1to3(void);
uint32_t Obj696eac_SubmitTextEntry(void);
uint32_t Obj696eac_ClearField180CallCMainFrame4089c0With0_43f8a0(void);
uint32_t Obj696eac_TextEntryExceedsLengthOrWidth_43fae0(void);
uint32_t __stdcall Viewport_AddOffsetToPoint_4407b0(int16_t arg_1, int32_t arg_2);
uint32_t __stdcall HandlerTable4d0090_LButtonDown_440800(uint32_t arg_1, int32_t arg_2);
uint32_t __stdcall HandlerTable4d0090_LButtonUp_Empty_440a20(uint32_t arg_1, uint32_t arg_2);
uint32_t AttackNow_DispatchToSelectedRecord(void);
uint32_t Follow_OnKey(void);
uint32_t Sarge_FollowIfActive_440d00(void);
uint32_t Army_AddTextSelectSlot_440d30(void);
uint32_t AirStrike_AirSupportCheck_440dc0(void);
uint32_t Control_Scroll_Perform(void);
uint32_t Control_ChatHandler(void);
uint32_t Obj696eac_ToggleScrollAfterClear_440fc0(void);
uint32_t __stdcall HandlerTable4d0090_RButtonUp_Empty_441290(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Mem_AllocZeroedRowPointerTable(int32_t arg_1, int32_t arg_2);
uint32_t Nop_441a40(void);
uint32_t ArmySelection_ResetG69195c_441b30(void);
uint32_t ArmySelection_SelectNextEligible(void);
uint32_t Army_SelectWeaponSlot0_ClearGlobals6969e0(void);
uint32_t Army_SetCurrentWeaponAndClearGlobals6969e0_441b80(void);
uint32_t Army_SetCurrentWeapon2_441bb0(void);
uint32_t ObjSlots_SelectSlot0_441c40(void);
uint32_t ObjSlots_SelectSlot1_441c50(void);
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441c60(void);
uint32_t ObjSlots_SelectSlot3_441c70(void);
uint32_t ObjSlots_SelectSlot4_441c80(void);
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441c90(void);
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441ca0(void);
uint32_t ObjSlots_ExchangeSlot7_441cb0(void);
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441cc0(void);
uint32_t ExchangeSlot9_441cd0(void);
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441ce0(void);
uint32_t ObjSlots_SelectSlot0xb_441cf0(void);
uint32_t ObjSlots_SelectSlot0xc_441d00(void);
uint32_t ObjSlots_ExchangeSlot0xd_441d10(void);
uint32_t ExchangeSlot14_441d20(void);
uint32_t ObjSlots_SelectSlot0xf_441d30(void);
uint32_t ObjSlots_SelectSlot0x10_441d40(void);
uint32_t ObjSlots_ExchangeG6968b8WithSlot_441d50(void);
uint32_t Nop_441d60(void);
uint32_t Game_ResetFields34And98_441e50(void);
uint32_t LoadObjects_DashboardSelectTablePair(void);
uint32_t ArmyItems_CollectInto696aa8_443760(void);
uint32_t __stdcall ClearByteG6968e0ReturnAddr_443770(uint32_t arg_1);
uint32_t Globals696eb4_ResetIfFlag4b8a88Set(void);
uint32_t Set_g_696ee4_Zero_443950(void);
uint32_t thunk_Obj696ef4_DeleteAndClear_443960(void);
uint32_t Get_g_696ee4_4439a0(void);
uint32_t __fastcall Smack_OpenIfFileExists(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t Movie_SelectNextStateAfterPlayback(void);
uint32_t Obj696ef4_DeleteAndClear(void);
uint32_t __fastcall Movie_BuildSmackFileName(char * arg_1, char * arg_2);
uint32_t Movie_OpenSmackLogo20(void);
uint32_t Game_SetState2_AfterDeletingMovieObject(void);
uint32_t Movie_OpenSmackIntro(void);
uint32_t Movie_ExitPlaybackState_443d50(void);
uint32_t Movie_OpenRandomOfThreeRecordSmacks(void);
uint32_t Movie_EndRestoreHandlersAndSelectState(void);
uint32_t Credits_OpenSmackMovie(void);
uint32_t __fastcall Obj696ef4_DeleteOnReturnOrEscapeKey(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall fn_444070(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Bitmap_LoadDibResource(void * arg_1, struct BitmapInfo256 * arg_2);
uint32_t __fastcall Bitmap_LoadFromFileName(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall LoadRunLengthMaskToThis30_444650(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall File_ReadFirst16Bytes(uint32_t arg_1, uint32_t arg_2);
int32_t __fastcall Objects_MakeKey(int32_t arg_1, int32_t arg_2, int32_t arg_3);
uint32_t __fastcall SetField19_4460e0(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Rec4e30ec_SetPosOfFirstFlag20RecAndDispatchOrQueue_4463e0(void * arg_1, int32_t arg_2, int32_t arg_3);
uint32_t __fastcall ObjE4_SetCurrentImage_446700(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Map_IsCellXYInBoundsAndNotBlocked_4469b0(int32_t arg_1, int32_t arg_2);
uint32_t ArmySub124_UpdateFields6c70ByTable4b83b0Entry8_4473a0(void);
uint32_t Army_SetFields6cAnd70IfField2d0Zero_447400(void);
uint32_t ArmySub124_Init6c70IfField2d0Zero(void);
uint32_t ArmySub124_RunFrameUpdate_4479b0(void);
uint32_t GetArmy0_448da0(void);
uint32_t ArmySub124_GetCurPercentOfMax(void);
uint32_t Army0_SetBytes42dTo42fTo3_448f60(void);
int32_t Army_GetField0x42e_448f80(void);
int32_t Army_GetField_42d(void);
int32_t Army0_GetField42f(void);
int32_t Army_GetId16To21Minus1_449010(void);
uint32_t g_697540_IsNonZero(void);
int32_t __fastcall Army_FindByCellIndex(int32_t arg_1, int32_t arg_2);
uint32_t ReturnConst_5_449a80(void);
uint32_t __fastcall ObjHead_449bd0(void * arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
uint32_t __fastcall Map_AreCellsWithinLimits4bdf1c(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Map_AreCellsWithinLimits4bdf24(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall ObjHead_SetPositionAndNotifyCellChange(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Obj_SetPosNotifyCell_44b080(uint32_t arg_1, uint32_t arg_2);
void __fastcall Net_AppendMsgType0x14IfFieldsChanged_44b0e0(struct Obj4490d0 *obj, int32_t force);
uint32_t __fastcall Net_SendMsgType0x19(uint32_t arg_1, void * arg_2, uint32_t arg_3, uint32_t arg_4);
uint32_t __fastcall Net_AppendMsg_Type1a(void * arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t PtrArray6975e0_FreeAllAndReset(void);
uint32_t Text_InitGlyphTables(void);
uint32_t __fastcall LoadObject_Bmp(void * arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
uint32_t __fastcall Sha_LoadObject(void * arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
uint32_t Table697608_AllocAndInitEntries(void);
void List6975f8_FreeAll(void);
uint32_t __fastcall ObjSlotList_InitAllocEntries(void *arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
uint32_t ImageLists4be1a8_ReleaseAndFreeAll(void);
uint32_t __fastcall Rect_AppendRandomFields_44d1c0(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t ImageLists4be348_ReleaseAndFreeAll_44d5d0(void);
uint32_t ImageGrid4be3a8_ReleaseAllAndFree(void);
uint32_t Array6975f4_ReleaseImagePtrsAndFree(void);
uint32_t ImageTables6975ec_ReleaseAndFreeAll(void);
uint32_t ImagePtrArray6975e8_ReleaseAllAndFree(void);
uint32_t ImageGrid4be518_ReleaseAllAndFree_44de50(void);
uint32_t LoadObjects_Misc_para(void);
uint32_t ImagePtrArray4be4fc_ReleaseAllAndFree(void);
uint32_t LoadObjects_CallLoaderSequence(void);
uint32_t ImageStores_ReleaseAndFreeAll(void);
uint32_t RecArrays_UpdateBothAndFreeArray6a99c0Unflagged(void);
int32_t RecArray699258_CountType7Records(void);
int32_t Counter4be610_Next(void);
uint32_t g_699a3c_Get(void);
uint32_t Clear_g_699a3c_g_699a8c_44ecf0(void);
uint32_t Nop_44ed00(void);
uint32_t Table699278_InitSequentialIds(void);
uint32_t __fastcall Net_SendMsgType0x1b(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
uint32_t fn_44eda0(void);
uint32_t __fastcall Event_DispatchOrQueue(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, int32_t arg_4, uint32_t arg_5);
uint32_t Block699a40_Clear(void);
uint32_t RegisterParticipants_AddEntries_44f120(void);
uint32_t Obj699ad0_ResetGlobalsInitFont(void);
uint32_t DeleteGdiObjectsIfNonNull_44f240(void);
uint32_t __stdcall Dlg129_DoDataExchange_44f2e0(uint32_t arg_1);
uint32_t Dlg129_GetMessageMap_44f2f0(void);
uint32_t __stdcall Dlg114_DoDataExchange_44f6a0(uint32_t arg_1);
uint32_t GetMessageMap_44f6b0(void);
uint32_t __stdcall Dlg108_DoDataExchange_44f750(uint32_t arg_1);
uint32_t Dlg108_GetMessageMap_44f760(void);
uint32_t Dlg131_RunModal(void);
uint32_t Dlg130_RunModal(void);
uint32_t __stdcall Dlg131_DoDataExchange_44fb90(uint32_t arg_1);
uint32_t GetMessageMap_44fba0(void);
uint32_t __stdcall Dlg130_DoDataExchange_44ff50(uint32_t arg_1);
uint32_t GetMessageMap_44ff60(void);
uint32_t __stdcall Dlg450640_DoDataExchange_4506c0(uint32_t arg_1);
uint32_t Dlg450640_GetMessageMap_4506d0(void);
uint32_t __stdcall ConnectionList_AddEntryCallback(void * arg_1, void * arg_2, uint32_t arg_3, int32_t arg_4, uint32_t arg_5, int32_t arg_6);
uint32_t __stdcall TreeView_SelectItemFromNode(int32_t arg_1, uint32_t arg_2, uint8_t arg_3, void * arg_4);
uint32_t TreeView_ResetRootItemParams(void);
uint32_t TreeView_FreeItemLParams(void);
uint32_t ListBox_FreeAllItemData_451350(void);
void Dlg699bc0_ResetListBoxReleaseItems(void);
uint32_t GdiObjects_DeleteGlobals(void);
uint32_t __stdcall Vtable4a1770_DoDataExchange_451640(uint32_t arg_1);
uint32_t Vtable4a1770_GetMessageMap_451650(void);
uint32_t __stdcall Vtable4a1848_DoDataExchange_4516e0(uint32_t arg_1);
uint32_t GetMessageMap_4516f0(void);
uint32_t __stdcall Dialog205_DoDataExchange_4517b0(uint32_t arg_1);
uint32_t Dialog205_GetMessageMap_4517d0(void);
uint32_t __stdcall Ret4_Empty_451900(uint32_t arg_1);
uint32_t GetMessageMap_451920(void);
uint32_t __stdcall Game_SetField7cFromObj4b4188_4520d0(uint32_t arg_1, uint32_t arg_2);
uint32_t __stdcall Game_SetArray218Index_452130(uint32_t arg_1, uint32_t arg_2);
uint32_t __stdcall Game_SetField7cToArray218Index2_4521a0(uint32_t arg_1, uint32_t arg_2);
uint32_t __stdcall Game_SetField7cToArray218Index3_4521f0(uint32_t arg_1, uint32_t arg_2);
int32_t __fastcall Event_SelectParam_452460(int32_t arg_1, int32_t arg_2);
int32_t __fastcall EdxMinus15FloorZeroPlus1_453110(uint32_t arg_1, int32_t arg_2);
int32_t __fastcall Pack_HighWordPlus0x80PlusLow_453980(int32_t arg_1, int32_t arg_2);
int32_t __fastcall Dword_PackEcxHighEdxLow_453990(int32_t arg_1, int32_t arg_2);
int32_t __fastcall Obj4b4188_TableEntryPlusIndexTimes256(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Script_GetItemByName(void * arg_1, int32_t arg_2, void * arg_3);
uint32_t Nop_458410(void);
uint32_t List69a53c_ForEachNode(void);
uint32_t __stdcall Nop_Ret8_45a770(uint32_t arg_1, uint32_t arg_2);
uint32_t __stdcall Nop_Ret8_45a780(uint32_t arg_1, uint32_t arg_2);
uint32_t Obj4b4188_DispatchNotPlayingAndLeftEarlyEvents(void);
uint32_t __fastcall ScriptPad_Test_45ab80(uint32_t arg_1, void * arg_2);
uint32_t __fastcall Compare_EvalRelationByCode(int32_t arg_1, int32_t arg_2, int32_t arg_3);
uint32_t __fastcall Event_DispatchType2_IfRecordField18Matches(uint32_t arg_1, int32_t arg_2, uint32_t arg_3, int32_t arg_4);
uint32_t __fastcall Event_DispatchType1_IfRecordField14Matches(uint32_t arg_1, int32_t arg_2, uint32_t arg_3, int32_t arg_4);
uint32_t Nop_45ba70(void);
uint32_t Array6a45d0_ResetAllTables(void);
uint32_t Flag6975d0_Toggle(void);
uint32_t Flag6975d8_Toggle(void);
uint32_t Screen_ShutdownClearHandlersAndRelease(void);
int TitleScreenState_Handler0c(void);
uint32_t TitleScreenState_Frame(void);
uint32_t Input_PollDevicesThenCallObj6a5944Callback(void);
uint32_t __fastcall HandlerTable4c5ee8_KeyCallback_45be40(int32_t arg_1, int32_t arg_2);
uint32_t Cheat_ClearBuffer(void);
uint32_t __stdcall HandlerTable4c5f98_LButtonDown_45c120(uint32_t arg_1, uint32_t arg_2);
uint32_t __stdcall HandlerTable4c5f98_LButtonUp_Empty_45c130(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall HandlerTable4c5f98_KeyCallback_45c140(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall HandlerTable4c5f98_KeyCallbackToggle_45c160(int32_t arg_1, int32_t arg_2);
uint32_t CMainFrame_ClearHandlerTable_45c190(void);
uint32_t fn_45c1a0(void);
uint32_t fn_45c1b0(void);
uint32_t fn_45c1c0(void);
uint32_t fn_45c1d0(void);
uint32_t TestState_Leave(void);
uint32_t TestState_Handler0c(void);
uint32_t TestState_Handler14(void);
uint32_t fn_45c380(void);
uint32_t __fastcall ScreenStats_KeyCallback_45c390(int32_t arg_1, int32_t arg_2);
void Image6a4df0_ReleaseAndClearLoaded(void);
uint32_t __stdcall HandlerTable4c5ee8_LButtonUp_Empty_45c4e0(uint32_t arg_1, uint32_t arg_2);
uint32_t SetPtr4c613c_GameStart_45c570(void);
uint32_t SetPtr4c613c_GameStart_45c580(void);
uint32_t SetPtr4c6154_PlayerVsComputer_45c590(void);
uint32_t SetPtr4c6154_PlayerVsComputer_45c5a0(void);
uint32_t SetPtr4c616c_PlayerCallsign_45c5b0(void);
uint32_t SetPtr4c616c_PlayerCallsign_45c5c0(void);
uint32_t SetPtr4c6184_CampaignSelect_45c5d0(void);
uint32_t SetPtr4c6184_CampaignSelect_45c5e0(void);
uint32_t SetPtr4c61b4_GameOptions_45c5f0(void);
uint32_t SetPtr4c61b4_GameOptions_45c600(void);
uint32_t SetPtr4c61cc_ControlOptions_45c610(void);
uint32_t SetPtr4c61cc_ControlOptions_45c620(void);
uint32_t SetPtr4c61e4_AudioOptions_45c630(void);
uint32_t SetPtr4c61e4_AudioOptions_45c640(void);
uint32_t SetPtr4c625c_SFXVolume_45c650(void);
uint32_t SetPtr4c625c_SFXVolume_45c660(void);
uint32_t SetPtr4c6274_MusicVolume_45c670(void);
uint32_t SetPtr4c6274_MusicVolume_45c680(void);
uint32_t SetPtr4c628c_VoiceVolume_45c690(void);
uint32_t SetPtr4c628c_VoiceVolume_45c6a0(void);
uint32_t SetPtr4c62a4_MissionComplete_45c6b0(void);
uint32_t SetPtr4c62a4_MissionComplete_45c6c0(void);
uint32_t SetPtr4c62bc_MissionWon_45c6d0(void);
uint32_t SetPtr4c62bc_MissionWon_45c6e0(void);
uint32_t SetPtr4c62d4_MissionFailedStr_45c6f0(void);
uint32_t SetPtr4c62d4_MissionFailedStr_45c700(void);
uint32_t SetPtr4c62ec_AnyKeyToContinue_45c710(void);
uint32_t SetPtr4c62ec_AnyKeyToContinue_45c720(void);
uint32_t SetPtr4c631c_SargeActions_45c730(void);
uint32_t SetPtr4c631c_SargeActions_45c740(void);
uint32_t SetPtr4c634c_BasicGameActions_45c750(void);
uint32_t SetPtr4c634c_BasicGameActions_45c760(void);
uint32_t SetPtr4c6364_JoystickButtons_45c770(void);
uint32_t SetPtr4c6364_JoystickButtons_45c780(void);
uint32_t SetPtr4c637c_RotateRight_45c790(void);
uint32_t SetPtr4c637c_RotateRight_45c7a0(void);
uint32_t SetPtr4c6394_RotateLeft_45c7b0(void);
uint32_t SetPtr4c6394_RotateLeft_45c7c0(void);
uint32_t SetPtr4c63ac_RunForward_45c7d0(void);
uint32_t SetPtr4c63ac_RunForward_45c7e0(void);
uint32_t SetPtr4c63c4_WalkForward_45c7f0(void);
uint32_t SetPtr4c63c4_WalkForward_45c800(void);
uint32_t SetPtr4c63dc_WalkBackward_45c810(void);
uint32_t SetPtr4c63dc_WalkBackward_45c820(void);
uint32_t SetPtr4c63f4_TurretRight_45c830(void);
uint32_t SetPtr4c63f4_TurretRight_45c840(void);
uint32_t SetPtr4c640c_TurretLeft_45c850(void);
uint32_t SetPtr4c640c_TurretLeft_45c860(void);
uint32_t SetPtr4c6424_Fire_45c870(void);
uint32_t SetPtr4c6424_Fire_45c880(void);
uint32_t SetPtr4c643c_StopBrake_45c890(void);
uint32_t SetPtr4c643c_StopBrake_45c8a0(void);
uint32_t SetPtr4c6454_Slow_45c8b0(void);
uint32_t SetPtr4c6454_Slow_45c8c0(void);
uint32_t SetPtr4c646c_MainWeapon_45c8d0(void);
uint32_t SetPtr4c646c_MainWeapon_45c8e0(void);
uint32_t SetPtr4c6484_HeavyWeapon_45c8f0(void);
uint32_t SetPtr4c6484_HeavyWeapon_45c900(void);
uint32_t SetPtr4c649c_SpecialItem_45c910(void);
uint32_t SetPtr4c649c_SpecialItem_45c920(void);
uint32_t SetPtr4c64b4_Dive_45c930(void);
uint32_t SetPtr4c64b4_Dive_45c940(void);
uint32_t SetPtr4c64cc_RollLeft_45c950(void);
uint32_t SetPtr4c64cc_RollLeft_45c960(void);
uint32_t SetPtr4c64e4_RollRight_45c970(void);
uint32_t SetPtr4c64e4_RollRight_45c980(void);
uint32_t SetPtr4c64fc_RaisePosition_45c990(void);
uint32_t SetPtr4c64fc_RaisePosition_45c9a0(void);
uint32_t SetPtr4c6514_LowerPosition_45c9b0(void);
uint32_t SetPtr4c6514_LowerPosition_45c9c0(void);
uint32_t SetPtr4c652c_Stand_45c9d0(void);
uint32_t SetPtr4c652c_Stand_45c9e0(void);
uint32_t SetPtr4c6544_Kneel_45c9f0(void);
uint32_t SetPtr4c6544_Kneel_45ca00(void);
uint32_t SetPtr4c655c_Prone_45ca10(void);
uint32_t SetPtr4c655c_Prone_45ca20(void);
uint32_t StoreEnterVehicleStringAtG4c6574_Thunk_45ca30(void);
uint32_t StoreEnterVehicleStringAtG4c6574_45ca40(void);
uint32_t SetPtr4c658c_DropItem_45ca50(void);
uint32_t SetPtr4c658c_DropItem_45ca60(void);
uint32_t SetPtr4c65a4_Follow_45ca70(void);
uint32_t SetPtr4c65a4_Follow_45ca80(void);
uint32_t SetPtr4c65bc_Attack_45ca90(void);
uint32_t SetPtr4c65bc_Attack_45caa0(void);
uint32_t SetPtr4c65d4_Defend_45cab0(void);
uint32_t SetPtr4c65d4_Defend_45cac0(void);
uint32_t SetPtr4c65ec_AirStrike_45cad0(void);
uint32_t SetPtr4c65ec_AirStrike_45cae0(void);
uint32_t SetPtr4c6604_AirDrop_45caf0(void);
uint32_t SetPtr4c6604_AirDrop_45cb00(void);
uint32_t SetPtr4c661c_Recon_45cb10(void);
uint32_t SetPtr4c661c_Recon_45cb20(void);
uint32_t SetPtr4c6634_FastAttack_45cb30(void);
uint32_t SetPtr4c6634_FastAttack_45cb40(void);
uint32_t SetPtr4c664c_FastDefend_45cb50(void);
uint32_t SetPtr4c664c_FastDefend_45cb60(void);
uint32_t InitSend_45cb70(void);
uint32_t SetPtr4c6664_Send_45cb80(void);
uint32_t SetPtr4c667c_UnitScroll_45cb90(void);
uint32_t SetPtr4c667c_UnitScroll_45cba0(void);
uint32_t Player_ClearTableAndInit(void);
uint32_t fn_45cc30(void);
uint32_t fn_45cc40(void);
uint32_t Arr6a4e40_ReleaseAll(void);
uint32_t __fastcall Flags_OrMaskOrClear(void * arg_1, uint32_t arg_2);
uint32_t __fastcall ClearBits_45cdd0(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Flags_TestAllMaskBitsSet(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Obj45cc50_SetSums_45cf60(struct Obj45cc50 * arg_1, void * arg_2);
uint32_t __fastcall SetThisB0ToEdxReturnZero_45cfa0(struct Obj45cc50 * arg_1, uint32_t arg_2);
uint32_t __fastcall Obj45cc50_SetField0xb4_AndReturn0_45cfc0(struct Obj45cc50 * arg_1, uint32_t arg_2);
uint32_t __fastcall Obj_LoadImageIfNameSet_45d030(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall fn_45d0e0(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Array6a4e40_ForEachChildCall45f680(uint32_t arg_1, uint32_t arg_2);
uint32_t fn_45d590(void);
uint32_t __fastcall FlagMaskToIndex_45d800(void * arg_1, uint32_t arg_2);
uint32_t Arr6a4f60_FreeAll_45da90(void);
uint32_t __fastcall TranslatePositionFields_45ded0(int32_t arg_1, void * arg_2, int32_t arg_3);
uint32_t Player_Init(void);
uint32_t Obj6a5458_ReleaseAllGlobals(void);
uint32_t __fastcall Obj6a5050_CreateAndInit_45e140(uint32_t arg_1, uint32_t arg_2, void * arg_3);
uint32_t Arr6a5058_ReleaseAll(void);
uint32_t Clear_g_6a5470_g_6a5050_AndReturn0_45e360(void);
uint32_t __fastcall Flags_OrMaskOrClearIfZero(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Flags_ClearMaskBitsOrZero(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Flags32_MatchesMask_45e6a0(void * arg_1, uint32_t arg_2);
uint32_t __fastcall SetImageFromStringOrResource_45e970(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
int32_t __fastcall fn_45e980(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Obj6a5050_SetFieldsFromRecord_45e9d0(int32_t arg_1, void * arg_2);
uint32_t __fastcall Obj_SetField28To34ByIndex_45eae0(void *a1, uint32_t a2, uint32_t a3);
uint32_t __fastcall Obj_IsPointOutsideBounds_45ef20(struct Obj6a5050 *obj, const void *point);
uint32_t Arr6a5058_DispatchEventToAll(void);
uint32_t Arr6a5058_SetAllStateZero(void);
uint32_t Forward_Slot6a5458_CreateAndInit_WithEdx0_WithG_4c8c20_45fd40(void);
uint32_t Forward_Slot6a5458_CreateAndInit_WithEdx1_WithG_4c8d60_45fd50(void);
uint32_t Slot6a5458_CreateAndInit4c8ea0Idx2_45fd60(void);
uint32_t InitSlot4_45fd70(void);
uint32_t Obj6a5458_ReleaseAndClear_45fd80(void);
uint32_t Obj45e2a0_ReleaseGlobal_6a545c(void);
uint32_t Obj45e2a0_ReleaseGlobal_6a5460(void);
uint32_t Obj45e2a0_ReleaseGlobal_6a5464(void);
uint32_t Obj45e2a0_ReleaseGlobal_6a5468(void);
uint32_t G6a5050_Get_460270(void);
uint32_t __fastcall TextEdit_AppendLineToMsgRingAndSendPacket(int32_t arg_1, int32_t arg_2);
uint32_t Arr6a5058_ForEachCall460a20(void);
uint32_t Obj_FirstDwordBit0_460a20(void);
uint32_t fn_460a60(void);
uint32_t fn_460a90(void);
uint32_t MainWnd_PostClose_460af0(void);
uint32_t Control_Right(void);
uint32_t Control_Left(void);
uint32_t Control_Dive(void);
uint32_t Control_RollRight(void);
uint32_t Control_RollLeft(void);
uint32_t Control_GunRight(void);
uint32_t Control_GunLeft(void);
uint32_t Control_Forward(void);
uint32_t fn_460c30(void);
uint32_t fn_460c40(void);
uint32_t __fastcall Control_Back(uint32_t arg_1, uint8_t arg_2);
uint32_t __fastcall Control_KneelProne(uint32_t arg_1, uint8_t arg_2);
uint32_t Control_Slow(void);
uint32_t SetBits_g_6a547c_460c90(void);
uint32_t Control_MainWeapon(void);
uint32_t Control_HeavyWeapon(void);
uint32_t Control_SpecialItem(void);
uint32_t Army_CycleWeaponSlotIfNotLocked(void);
uint32_t fn_460db0(void);
uint32_t Control_Follow(void);
uint32_t Control_Attack(void);
uint32_t Control_Defend(void);
uint32_t Control_AttackNow(void);
uint32_t Control_DefendNow(void);
uint32_t Control_Objective(void);
uint32_t Control_ViewMap(void);
uint32_t Control_Scroll(void);
uint32_t Control_Chat(void);
uint32_t Control_AirParatroop(void);
uint32_t Control_AirStrike(void);
uint32_t Control_NextUnit(void);
uint32_t Input_LoadCursorColor(void);
uint32_t Input_LoadMouseRight(void);
uint32_t Control_EnterVehicle(void);
void Rows4d0be4_CopyByteFromMatchingRows(void);
uint32_t Globals6a564c_ClearSeven(void);
uint32_t __stdcall StartPara_461cf0(uint32_t arg_1);
int32_t Army_DeployUnitAndRand_462030(void);
uint32_t TimedOverlay_RunAirSupportEffectByMode_4620a0(void);
uint32_t __fastcall Army_ConsumeKindCounterAndQueueEvent(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t Player_ClearFlagBytesAndTable(void);
struct Obj6a5944 * __fastcall Obj6a5944_Create(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Flags16_OrMaskOrClear_462780(void * arg_1, uint16_t arg_2);
uint32_t __fastcall Flags16_MatchesMask_4627b0(void * arg_1, uint16_t arg_2);
uint32_t __fastcall fn_4627f0(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Obj_SetImageNameIfNotNull_462810(struct Obj6a5944 * arg_1, uint32_t arg_2);
uint32_t Obj6a5944_BltAndRedrawChildren(void);
int32_t Obj6a5944_ForEachChildUntilNonzero(void);
uint32_t __fastcall Obj6a5944_AddChild_462f30(struct Obj6a5944 * arg_1, int32_t arg_2);
uint32_t Btn_Options_463370(void);
uint32_t MainWnd_PostClose_463450(void);
uint32_t ControlsDeviceScreen_ApplyConfigAndReturnToOptions(void);
uint32_t Btn_Cancel_4637a0(void);
uint32_t Input_SaveAndReloadKeyConfig(void);
uint32_t ScreenTable4d355c_Entry15_Empty_4638b0(void);
uint32_t OnTimeout5000_463970(void);
uint32_t Title2Screen_AdvanceEntryIndex_463ce0(void);
uint32_t Title2Screen_AdvanceG4fe720StopAudioCreate_464030(void);
uint32_t ReturnConst_0_464280(void);
uint32_t Btn_Controls_4645d0(void);
uint32_t Obj6a5944_CallStateHandler0xa_4645e0(void);
uint32_t Btn_TypicalConfiguration_4645f0(void);
uint32_t Btn_AlternativeConfiguration_464600(void);
uint32_t Obj6a5944_CallStateHandler0x13_464610(void);
uint32_t Btn_JoystickConfiguration_464620(void);
uint32_t Obj6a5944_CallStateHandler0x9_464630(void);
uint32_t Obj6a5944_CallStateHandler0xC_ThenMainFrame4089d0_464aa0(void);
uint32_t Btn_Audio_464ac0(void);
uint32_t Obj6a5944_CallStateHandler0xe_464b80(void);
uint32_t Obj6a5944_CallStateHandler0x11_464b90(void);
uint32_t Obj6a5944_CallStateHandler0x12_464ba0(void);
uint32_t Obj6a5944_CallStateHandler0x13_464bb0(void);
uint32_t Obj6a5944_CallStateHandler0x14_464bc0(void);
uint32_t fn_4652e0(void);
uint32_t Game_SaveAsfAndCallMainFrame_465300(void);
uint32_t Game_SaveAsfThenSelectNextScreen(void);
uint32_t Game_SetStateOrAdvanceMapEntry_465750(void);
uint32_t Obj6a5050_PostWmCloseAndResetState(void);
uint32_t __fastcall Input_SetBindingRowText(int32_t arg_1, int32_t arg_2, int32_t arg_3);
uint32_t __fastcall KeyBinding_SetRowText_465e00(int32_t arg_1, uint32_t arg_2, int32_t arg_3);
uint32_t Lobby_RefreshOnFocus(void);
uint32_t Lobby_CheckFocusUpdate(void);
uint32_t __fastcall Obj6a5050_ChdirToCampaignsAndSetState_4668b0(uint32_t arg_1, uint32_t arg_2);
uint32_t ReturnConst_0_467010(void);
uint32_t ReturnConst_0_467020(void);
uint32_t Lobby_UpdateItemTexts_4671c0(void);
uint32_t Packet506b68_SendWithCode0_467830(void);
uint32_t PtrArray6a5a98_FreeAll(void);
uint32_t Stamp6a5b68_ExpireAfter5000(void);
uint32_t Obj6a5050_Init_468440(void);
uint32_t fn_468760(void);
uint32_t fn_468770(void);
uint32_t fn_468780(void);
uint32_t __fastcall Obj6a5944_CallOn45dfb0ForEachChild(uint32_t arg_1, uint32_t arg_2);
uint32_t Obj6a5944_StoreFirstNonzeroChildFlag(void);
uint32_t fn_468dc0(void);
uint32_t fn_468dd0(void);
uint32_t __fastcall Timer_SetEventFlag(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Table6a5ba8_SetEntryFrequency(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Table6a5ba8_SetEntryPan(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Table6a5b90_LookupValueByKeyOff_46a050(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Timer_SetEntryField48ById(int32_t arg_1, uint32_t arg_2);
uint32_t Voice_GetVolume_46a150(void);
uint32_t g_4d3b00_Get_46a1b0(void);
uint32_t Table6a5bb8_FreeBuffersAndInvalidate(void);
uint32_t __fastcall Voice_CreateBufferFromWave_Forward_46a440(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
uint32_t Global6a63b8_Get_46a5b0(void);
uint32_t g_6a63b8_Toggle_46a5c0(void);
uint32_t fn_46a5d0(void);
uint32_t InitPlayerStats(void);
uint32_t Nop_46a6e0(void);
uint32_t g_6a6488_Get(void);
uint32_t Block6a6490_CopyFrom6a64c0(void);
uint32_t __fastcall File_LoadStatChunk(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall File_IsMissing(const char *name);
uint32_t __fastcall CheckNewPlayer(int32_t arg_1, uint32_t arg_2);
uint32_t Rec4fe4c0_SetBit0OnAllRecordsAndSubentries(void);
uint32_t fn_46b5b0(void);
uint32_t Cheat_Succumb_46b840(void);
uint32_t Game_FireArmyWinsEventIfSubState1(void);
uint32_t FlipAllahMode_Cycle_46b870(void);
uint32_t Counter4e3ab8_IncrementMod29_46b8d0(void);
uint32_t Cheat_Aeroballistic_46b8e0(void);
uint32_t Cheat_Invulnerable_46b8f0(void);
uint32_t Cheat_Paralysis_46b910(void);
uint32_t Flag4e3abc_Toggle(void);
uint32_t Cheat_Pyromancer_46b950(void);
uint32_t Obj4490d0_SetField0x280Shorts0xc0xeToFFFF_46b9e0(void);
uint32_t Cheat_Kahuna_46ba10(void);
uint32_t KeyBindings_InstallListOnce_46bac0(void);
uint32_t Viewport_SetCenterClampedFromG6a6590If6a659c_46bb00(void);
uint32_t __fastcall Viewport_SetCenterClampedIfG6a659c_46bb30(uint16_t arg_1, uint16_t arg_2);
uint32_t __stdcall fn_46bb80(uint32_t arg_1);
uint32_t Nop_46bb90(void);
uint32_t Nop_46bba0(void);
uint32_t Nop_46bbb0(void);
uint32_t Nop_46bbc0(void);
uint32_t Palette6a65a0_LoadSystemEntriesAndSetFlags(void);
uint32_t __stdcall TimeSetEventCallback_46c200(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
uint32_t wrap_PostMessageA_46c220(void);
uint32_t Obj6a69a0_ClearFieldAndPostMessage(void);
uint32_t ClearG6a69a0_46c290(void);
uint32_t DDraw_CreateColorKeyedSurface640x480(void);
uint32_t Array6a99c0_FreeAllElements(void);
uint32_t __fastcall Net_QueueMessageType6(void * arg_1, uint32_t arg_2, uint32_t arg_3, void * arg_4);
const char * __fastcall GameState_Name(int state);
const char * __fastcall GameState_SubStateName(int sub_state);
void Game_StaticInit(void);
void Game_ConstructStatic(void);
void Game_RegisterStaticDestructor(void);
void Game_DestroyStatic(void);
void fn_423f30(void);
void fn_424450(void);
uint32_t __fastcall Obj6a5050_SetState(struct Obj6a5050 *obj, uint32_t state);
uint32_t __fastcall Audio_SetVolumeFromPercent(int32_t id, int32_t level, int32_t arg);
uint32_t __fastcall Rect_Intersect(const struct tagRECT *a, const struct tagRECT *b, struct tagRECT *out);
int32_t __fastcall Audio_CreateBufferDispatchByFlags(uint32_t ecx, int32_t edx, uint32_t a, uint32_t flags);
int32_t __fastcall Audio_PlayBufferScaledByCategory1(int32_t id, int32_t b);
uint32_t __fastcall DirectDraw_ShowError(const char *text, int32_t code);
uint32_t __fastcall Math_AngleBetweenShortPoints(const int16_t *from, const int16_t *to);
void Table4d8108_StopAndReleaseEntriesByCategory(void);
uint32_t __fastcall Obj4395b0_SetIndex_439660(struct ActionState *obj, int32_t row);
int32_t __fastcall Forward_Obj4395b0_GetTable4b83b0Entry8_43a160(int32_t unused, const struct ActionState *obj);
int32_t __fastcall Rec4fe4c0_FindSubIndexByWord(const struct AiDefaultRecord *rec, uint32_t key);
int32_t __fastcall Rec4fe4c0Sub_FindIndexByKey(const struct AiDefaultSubRecord *sub, uint32_t key);
struct AiDefaultLeafRecord * __fastcall fn_4230e0(struct AiDefaultSubRecord *sub, uint32_t key);
int32_t __fastcall Audio_StartSoundByIdWithPercentVolume(int32_t id, int32_t b);
void Army_RunUpdateSequence(void);
void __fastcall ObjE4_SetFlag1Chain_414770(struct ObjE4 *obj, int32_t all);
void __fastcall ObjE4_ClearBit0Chain_4147c0(struct ObjE4 *obj, int32_t all);
void __fastcall ObjE4_SetDirTarget_414880(struct ObjE4 *obj, int32_t a, int32_t b);
void __fastcall ObjE4_SetField9E_414900(struct ObjE4 *obj, int32_t a, int32_t b);
void __fastcall ObjE4_SetFieldDC_414990(struct ObjE4 *obj, int32_t mode, int32_t value);
void Table4fdfd8_ReleaseAllAndAnimSeqs(void);
struct Trooper * __fastcall ArmyItem_FindNearestSlotToPoint(struct ArmyItem *item, void *p);
struct HDC__ * Surface4e2e4c_GetDCReturnSelfOrNull_406620(void);
void __fastcall Gfx_DrawRleSprite(int32_t x, int32_t y, const uint8_t *data, uint32_t skip, int32_t row0, uint32_t width, int32_t row1);
void __fastcall Gfx_BlitRleRowsToScreenBuffer(int32_t x, int32_t y, const uint8_t *data, uint32_t skip, int32_t row0, uint32_t width, int32_t row1);
void __fastcall Gfx_DrawRleSpriteRemap(int32_t x, int32_t y, const uint8_t *data, uint32_t skip, int32_t row0, uint32_t width, int32_t row1, const uint8_t *remap);
void __fastcall ArmyItem_SetField0x0e4_41c920(struct ArmyItem *item, uint32_t v);
void PlayState_RunFrameUpdate_419ba0(void);
void __fastcall Vec2s16_ClampLengthTo32(int16_t *x, int16_t *y);
void __fastcall Gfx_PutPixelCurrentColor(int32_t x, int32_t y);
void __fastcall MousePoint_AddDeltaClamped_40e100(int32_t dx, int32_t dy);
void PlayState_UpdateFrame(void);
void Viewport_UpdateRectFromCenter(void);
void __fastcall Mask16_CountSetBitsAndFailedCellTests(uint32_t n, const struct Mask16 *m, int32_t *count, int32_t *blocked);
uint32_t __fastcall ItemMask_TestCell(int32_t x, int32_t y, const struct Mask16 *m);
void Ptrs4f72b0_ReleaseAll(void);
void __fastcall Extents4e3034_UpdateMaxByDistance_40ddb0(const int16_t *pt, int32_t strength);
void __fastcall Bytes_CopyWithOptionalLookup(uint8_t *dst, const uint8_t *src, const uint8_t *remap, int32_t n);
int32_t DDraw_ColorFillPrimary(void);
void __fastcall ObjE4_ClearAndCreateObject_4146f0(int32_t ecx, int32_t edx, struct ObjE4 *obj, uint32_t arg);
void __fastcall Globals4fdfb8_SetValuesKeepingPrevious(int32_t a, int32_t b, int32_t c);
void __fastcall ObjE4_Init_414340(struct ObjE4 *obj, int32_t x, int32_t y, int16_t *header, int32_t start, int32_t row, int32_t mode);
void Table4d8108_MuteFlag1Entries(void);
void __fastcall DDraw_BltColorFill(const struct tagRECT *rect, uint32_t edx);
int32_t __fastcall Gfx_TextWidth(const char *text, int32_t font);
void __fastcall Obj413050_BltToPrimary(struct Image *obj, int32_t x, int32_t y);
int32_t __fastcall Gfx_MeasureText(const char *text, int16_t *out, int32_t font);
uint32_t __stdcall Display_RestoreLostSurfaces(uint32_t flag);
int32_t __fastcall Audio_StartSoundByIdAndFlags(int32_t id, uint32_t dx, int32_t loop);
void Block4f7808_ZeroFill(void);
void __fastcall Gfx_GetTextExtent(struct HDC__ *hdc, const char *text, struct tagSIZE *size);
void Audio_ReleaseFlaggedEntryTargets(void);
void __stdcall Path_NormalizeSlashesAndEnsureTrailingSlash(CString *path);
void Map_RestoreLostTileSurface(void);
int32_t DDraw_LockBackSurface(void);
void __fastcall StrSlots_Set_40e730(const char *text, int32_t slot);
uint32_t Gfx_RefreshSavedRectThenBlt(void);
void Gfx_BltSavedRectToSurface4e2e48(void);
void Gfx_Save16x16BlockToSurface4fe49c(void);
struct Weapon * __fastcall Obj446190_Init_446190(struct Weapon *obj, int32_t kind, int32_t count);
long __fastcall DSBuffer_GetFrequency(struct IDirectSoundBuffer *buf, unsigned long *frequency);
long __fastcall DSBuffer_SetFrequency(struct IDirectSoundBuffer *buf, unsigned long frequency);
long __fastcall DSBuffer_GetVolume(struct IDirectSoundBuffer *buf, long *volume);
long __fastcall DSBuffer_SetVolume(struct IDirectSoundBuffer *buf, long volume);
long __fastcall DSBuffer_GetPan(struct IDirectSoundBuffer *buf, long *pan);
long __fastcall DSBuffer_SetPan(struct IDirectSoundBuffer *buf, long pan);
int32_t __fastcall ObjE4_FillRectCellMask_40d0d0(struct ObjE4 *obj, struct CellMask810 *mask);
int32_t __fastcall Bitmap_CopyDib8(uint8_t *dst, int32_t dst_pitch, const uint8_t *src, int32_t width, int32_t height, const uint8_t *table);
void __fastcall Army_BuildItemFootprintMask(int32_t angle, int32_t kind, uint32_t pos, struct Mask16 *mask);
int ShowError(const char *fmt, ...);
void __fastcall Rle_FillClippedRuns(int32_t x, int32_t y, const uint8_t *shape, uint32_t left, uint32_t first_row, uint32_t right, uint32_t end_row, uint32_t colour);
int32_t __fastcall Rect_OffsetClip_404ee0(const struct tagRECT *r, int32_t *px, int32_t *py, struct tagRECT *out);
void __fastcall RemapBackBufferPixels(int32_t x, int32_t y, const uint8_t *shape, uint32_t left, uint32_t first_row, uint32_t right, uint32_t end_row);
void __fastcall ObjE4_SetFrameCallback(struct ObjE4 *obj, AM_THISCALL void (*callback)(struct ObjE4 *), uint32_t a, uint32_t b);
void __fastcall Obj_SetField9eUnlessMinus1_4148f0(struct ObjE4 *obj, int32_t v);
uint32_t Map_ClearFlagsAndFreeBuffers(void);
uint32_t __fastcall Viewport_SetCenterClamped(int32_t x, int32_t y);
uint32_t __fastcall ObjId_SnapPositionToCellCenter(int32_t id, const uint32_t *fallback);
uint32_t __fastcall ObjE4_ForceRelinkGridCells_42d4e0(void *p, uint32_t edx_in);
void __fastcall ObjE4_SetField0C_414810(void *p, int32_t value);
uint32_t __fastcall Army_SetDwordAt4f9194(int32_t a, int32_t b, uint32_t value);
void __fastcall ObjE4_SetFieldA0_4146c0(void *p, int32_t v);
void Table4d8108_MuteFlag4Entries(void);
void Table4d8108_MuteFlag8Entries(void);
uint32_t __fastcall Audio_AddEntry(int32_t id, int32_t handle, uint32_t flags);
uint32_t __fastcall wrap_RegSetValueExA_4324d0(void *hkey, char *name, void *data, uint32_t size);
uint32_t __fastcall wrap_RegQueryValueExA(void *hkey, char *name, void *data, void *size);
uint32_t __fastcall Viewport_SetCenterFromObj_40e520(void *p, int32_t flag, int32_t a, int32_t b);
void PlaySubState_DispatchStartupEvent_424930(void);
uint32_t DDraw_LockBackSurfaceIfUnlocked(void);
void Gfx_LockSurface4e2e5c(void);
uint32_t __fastcall SaveAsf(int32_t row, uint32_t dx, uint32_t a, uint32_t b);
uint32_t __fastcall Obj_HasIndexEntry_449ab0(int32_t index, struct Obj4490d0 *obj);
uint32_t __fastcall ObjKind_Dispatch3Args_431f60(struct ObjHead *obj, int32_t value, int32_t a, uint32_t *b, uint32_t c);
uint32_t __fastcall Obj_PlaySoundWithZeroArg_434b90(uint32_t cx, uint32_t dx, uint32_t s1, uint32_t s2, uint32_t s3, uint32_t s4, uint32_t s5, uint32_t s6, uint32_t s7, uint32_t s8);
uint32_t __fastcall Obj43b480_SetMode_43e110(struct Trooper *unit, int32_t value, uint32_t arg);
void __fastcall Army_ResetTotalsAndPlaceUnitRecords(int32_t army, int32_t group);
uint32_t __fastcall SetCurrentWeapon(struct Obj4490d0 *obj, int32_t index);
struct IndexLinkNode * List6975f8_AppendNode(void);
uint32_t __fastcall Rec4e30ec_SetPosition(struct MapObject *rec, int16_t *pos);
int32_t __fastcall Obj4490d0_TurnHeadingByMouseOrStep_4471c0(struct Obj4490d0 *obj, int32_t mode);
uint32_t __fastcall Bitmap_ReadAndConvertDib(uint32_t file, uint32_t output);
uint32_t __fastcall InitSystemPalette(char *name, struct GdiObjectPair *out);
uint32_t __fastcall Cheat_Telekinetic_SetViewportCenter_448a90(struct Obj4490d0 *obj, uint32_t x, uint16_t y);
uint32_t __fastcall Army_GetDwordAt4f9194(int32_t a, int32_t b);
uint32_t __fastcall Obj4395b0_Code14OrSeq_439f40(int32_t code, struct ActionState *obj);
uint32_t Game_ToggleMute_Thunk_409950(void);
uint32_t __fastcall Table_GetEntryByKind_423600(uint32_t kind, uint32_t arg2);
void Game_ToggleField24_Thunk_409940(void);
uint32_t Map_OpenFileDialog(void);
int16_t __fastcall Int16_ClampToRange(int16_t value, int16_t lo, int16_t hi);
uint32_t __fastcall Gfx_PutPixel(const struct tagPOINTS *arg_1, uint32_t arg_2);
uint32_t Audio_ServiceReleaseCompact_4037c0(void);
int32_t __fastcall UnitRecords_PlaceAll(void *records, int32_t count, int32_t restore);
uint32_t __fastcall Bitmap_EncodeRowRuns_Offsets32(const uint8_t *pixels, uint8_t **out, int32_t width, int32_t height, int32_t unused, const uint8_t *remap);
uint32_t CpuInfo_Detect(void);
uint32_t __fastcall Bitmap_EncodeRowRuns_Offsets16(const uint8_t *bits, struct DibImage *out, int32_t width, int32_t height, uint32_t unused, const uint8_t *remap);
uint32_t Audio_ToggleVolume_407740(void);
uint32_t WM_COMMAND_32774_Set_g_60c2e0_1_409490(void);
uint32_t CMainFrame_OnCommand40012_Set60c2e0To4_409a50(void);
uint32_t __fastcall Audio_ReadStreamFromDataStart_PadSilence(struct SoundBufferRecord *rec, void *dest, uint32_t size);
uint32_t __fastcall Obj_ComputeProjectedPosition(struct ObjE4 *obj, uint32_t dir, int32_t speed);
uint32_t List4fe4c0_ReadCurrentEntry_419120(void);
int32_t __fastcall File_FindChunk(struct CrtFile *f, int32_t tag);
uint32_t __fastcall SetDwordAt0x600IndexedMod0x78To2_434330(struct NetPlayerRecord *rec, uint32_t value);
uint32_t __fastcall Obj_SetWord0COfPtr20_4466b0(int32_t ecx, uint32_t edx);
int32_t __fastcall Fire_TraceLine(uint32_t unit_address, uint32_t unused_edx);
uint32_t __fastcall DeployUnit(void *unit, void *point, int16_t angle, int32_t named);
int32_t Army0_GetCurPercentOfMax_448ee0(void);
uint32_t __fastcall Obj_WasSightedByArmyIndexRecently_449b10(uint32_t index, void *object);
uint32_t __fastcall Map_AddCellsToList_44aca0(void *unit, int32_t start_cell, int32_t ring_count, CellCallback44aca0 callback);
uint32_t ImageLists4be1a8_LoadAllBmps(void);
uint32_t LoadObjects_Flam(void);
uint32_t __fastcall Obj_DispatchEventToHandlerSlot(struct Obj6a5050 *self, uint32_t event);
uint32_t __fastcall Outcome_BuildBitmapName(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Obj_ClearHit_439bb0(void *owner, uint32_t cell_index, uint32_t unused);
uint32_t __fastcall Net_AppendMsgType0x14_44b190(struct Obj46c390 *arg_1, uint32_t arg_2, uint32_t arg_3, const struct Pair434450 *arg_4, uint32_t arg_5);
uint32_t __fastcall Rect_AppendRecord6IfContainsPoint_44e130(void *point, int32_t slot_kind);
void * __fastcall Asf_GetSlotRecord(int32_t arg_1, uint16_t arg_2);
uint32_t Records6a99c0_AppendZeroed(void);
void Game_FrameTick(void);
uint32_t __fastcall Obj5c_SetStringTruncatedAtCtrl(int32_t ecx, char *edx);
uint32_t __fastcall Obj_SetOrClearFlagBitsField8(struct TargetNode *node, uint32_t mask, int32_t clear);
int32_t __fastcall Image_Load(struct Image *img, const char *name, uint32_t flags);
uint32_t Armies_RefreshItemTargets_41c840(void);
uint32_t Armies_SetObjsField44From41d0c0_41d000(void);
uint32_t __fastcall Net_DispatchPacketSubMessages(struct NetConnection *conn, uint32_t arg_2);
uint32_t __fastcall fn_45d0c0(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Obj_GetField0x010OrG4e3aa4_43b0a0(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Gfx_DrawLineGdi(struct Point16 *from, struct Point16 *to, unsigned long color, int32_t clip);
int32_t __fastcall Table4e3ac8_ReleaseEntryByField14(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Records_ObjIdLookupSetField0xc_41ab30(void *arg_1, int32_t arg_2, uint32_t arg_3);
uint32_t __fastcall ArmyItem_StorePos94Cell98ByEdxSelector_41b270(struct Obj4490d0 *a1, int32_t a2, uint32_t a3, struct Obj4490d0 *a4, uint32_t a5);
int32_t __fastcall ObjId_ApproxDistanceDifference(uint32_t arg_1, uint32_t arg_2, int32_t arg_3);
uint32_t Map_ReleaseAndLoadImageThenInstallHandlerTable_441f70(void);
uint32_t Input_ToggleMouseRight(void);
uint32_t __fastcall String_CopyTruncateAtFirstDot(char *dest, char *src);
uint64_t __fastcall ObjE4_AccumulateDirDelta_414ff0(struct ObjE4 *obj, int32_t sequence_id, int32_t row, int32_t mode);
uint32_t __fastcall ObjE4_LinkChildAndSetFlag2(struct ObjE4 *ecx, struct ObjE4 *edx);
uint32_t __fastcall ArmyItem_SetDword6cWord70_417330(struct ArmyItem *item, uint32_t *src, uint16_t value);
int32_t Dialog44f710_RunModalLoop(void);
struct MapObject * __fastcall Table4e31c0_FindEntryAtPoint(int16_t x, int16_t y, int32_t group);
struct MapObject * __fastcall Table4e31c0_FindEntryHitByPoint(const int16_t *point, int32_t index);
int32_t __fastcall Obj_BuildCellMaskFromSurface_40cc10(struct ObjE4 *obj, struct CellMask810 *mask);
uint32_t __fastcall Audio_ReadStreamFromCurrentPos_PadSilence(struct SoundBufferRecord *rec, void *dest, uint32_t size, uint32_t mark);
void __fastcall Obj_RampSpeedWordB8TowardTarget(struct Vehicle *self_, int32_t request);
uint32_t __fastcall Army_AddDeployUnit_416d40(uint32_t army_index, int32_t type);
uint32_t __fastcall DeployUnit_417010(struct Vehicle *obj, int16_t *point, int16_t angle);
uint32_t __fastcall DeployUnit_AndSendNetMsg(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
int32_t __fastcall Obj416430_CollectHits_417ef0(struct Vehicle *obj, struct Mask16 *mask, int32_t *cells);
uint32_t UpdateStatesAndSaveAsf_419230(void);
uint32_t __fastcall Army4f91c4_GetDwordArrayElement(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall ArmyItem_SetDword8aWord8e_41ad90(struct ArmyItem *arg_1, uint32_t *arg_2, uint16_t arg_3);
uint32_t __fastcall ArmyItem_StorePos94AndCell98_41b990(int32_t arg_1, int32_t arg_2, uint32_t arg_3, int32_t arg_4, uint32_t arg_5, uint32_t arg_6, uint32_t arg_7, uint32_t arg_8, uint32_t arg_9);
uint32_t Units_LoadSprites(void);
uint32_t __fastcall ArmyItem_Init_41bdb0(int32_t army_index, struct ArmyItem *item, uint32_t arg3);
uint32_t __stdcall Joystick_EnumDevicesCallback(int32_t arg_1, void * arg_2);
int32_t __fastcall Scenario_ParseByteListsAndRecords_421200(struct ScenarioGroupArmy *out, const uint8_t *data);
uint32_t Text_ReadQuotedField(void);
uint32_t __stdcall Table4b4188_RemoveEntryAndShiftDown(int32_t id);
int32_t __fastcall LoadAxsFile(char *path, uint32_t flags);
void __fastcall Path_BuildPoints_42b0d0(uint32_t id, uint32_t flags, uint32_t from, uint32_t to, struct PathResult *result, uint32_t arg4);
void __fastcall Map_FindCellChain_42b970(uint32_t from, uint32_t to, uint32_t unused, uint32_t *out);
void __fastcall ObjList60c2f8_InsertSorted(struct ObjE4 *obj, const struct tagRECT *rect);
uint32_t __fastcall List60da68_AppendRecord(uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t __fastcall Samples32_Push(struct NetPlayerRecord *rec, uint32_t value);
uint32_t __fastcall Obj_SetField420IndexedMod78To2_4342d0(struct NetPlayerRecord *rec, uint32_t value);
uint32_t __fastcall ClearDwordAt0x600IndexedMod0x78_434310(struct NetPlayerRecord *rec, uint32_t value);
uint32_t __fastcall Obj_CallObjE4SetFieldA0ThenStoreField0C_4396e0(uint32_t value, struct ArmyItem *item);
uint32_t __fastcall Grid6919f8_CollectInBoundsOffsetCells(int32_t base, int32_t key, void *out);
uint32_t __fastcall Obj_GetPointAdjustedByFrameOrHeading_447a80(struct Obj4490d0 *obj, struct tagPOINTS *out);
uint32_t __fastcall DeployUnit_NotifyAndCenterViewport(struct Obj4490d0 *self, uint32_t other, uint32_t deploy_data);
void LoadObjects_Misc_fire(void);
uint32_t __fastcall Obj6a5944Entry_StoreRectInSlot(struct Obj6a5050 *obj, uint32_t kind, struct Box16 *src);
uint32_t __fastcall SetImageFromStringOrResource(struct Obj6a5050 *obj, char *name, uint32_t index);
uint32_t __fastcall Stats_Save(uint32_t filename, uint32_t key, int16_t leaf_key, int32_t bump);
uint32_t __fastcall Stats_LookupFlagsAndSelectRecord(struct AiDefaultRecord *self, const struct Entry46b0e0 *table, int32_t count);
uint32_t __fastcall Audio_SetVolumeScaledByObjDistance(int32_t id, uint32_t object);
int32_t __fastcall Bitmap_EncodeSkipLiteralRuns(void *dst_arg, void *src_arg, int32_t width, uint32_t height_arg, uint32_t match_arg, uint32_t remap_arg, uint32_t size);
uint32_t __fastcall Point16_ClampToRectExclusive(struct Obj696eacPos16 *point, struct Rec404e70Rect *rect);
uint32_t __fastcall Gfx_PutPixelClippedSurface4e2e48(const struct tagPOINTS *arg_1, uint32_t arg_2);
uint32_t CMainFrame_OnCommand40029_Set60c2e0To5_409ab0(void);
uint32_t __fastcall Globals4e2e30_ToggleFlagPair(uint32_t ecx, uint32_t edx);
int32_t __fastcall Table4e31c0_FindEntryWhoseAdjustedRectContainsPoint(uint32_t point, int32_t group_index);
uint32_t __fastcall Map_FillCellIndexesOfRect(const struct Rec42e950Area *rect, int32_t *dst, int32_t limit);
uint32_t __fastcall Map_GetCellByteAheadOfPointByHeading(void *point, int16_t heading);
uint32_t __fastcall Table4e3ac8_PlayEntryByField14(int32_t arg_1, uint32_t unused);
uint32_t __fastcall Map_CountMaskCellsAndBlocked(uint32_t arg_1, int32_t arg_2, void *arg_3, void *arg_4);
int32_t __fastcall Scenario_Parse(char *input_arg, uint32_t cursor_arg);
uint32_t Keyword_TARGET(void);
uint32_t Keyword_COMPOSITION(void);
void Token_MapFile_CopyArg_4229e0(void);
void ObjE4_ReadToken_422a00(void);
int32_t __fastcall fn_427c40(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall Obj4490d0_DecrementField1c_431750(int32_t arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4, int32_t arg_5, uint32_t arg_6);
uint32_t __fastcall Obj433ca0_ResetFields(struct NetPlayerRecord *self, int32_t mode);
uint32_t __fastcall Net_AllowIdAfterInterval(int32_t this_, int32_t id);
uint32_t __fastcall NetMsg_SendSubtype1(const uint32_t *arg_1, uint32_t arg_2, uint32_t arg_3, const struct Pair434450 *arg_4);
uint32_t __fastcall Obj67b498Pool_InitNextRingSlot(uint32_t start, uint32_t x_low, int32_t y, int32_t arg);
uint32_t __fastcall Army_ParseFlaggedEntry_437480(void *data, struct ArmyItem *item);
uint32_t __fastcall Obj_RateLimitedTargetCheck_439700(struct Trooper *obj, struct Obj4490d0 *target);
uint32_t __fastcall Table4b83b0Entry8OfField26c_Code_Map0B0C0DAtLeastEdx_43e1c0(struct Trooper *self_, uint16_t arg_2);
uint32_t __fastcall Image_ClipCenteredAtPointAndRemap(const uint16_t *image, uint32_t remap, int32_t x, int32_t y);
uint32_t ObjSlots_SelectSlotByG6968b8KindAndTypeAndSetState2_43f740(void);
uint32_t Obj696eac_ActivateAtPoint_440940(void);
uint32_t fn_441ab0(void);
uint32_t Movie_EnterPlaybackState(void);
uint32_t Movie_EndRestoreHandlersFromAboutState_443f30(void);
uint16_t __fastcall fn_444060(const uint8_t *base, uint32_t byte_offset);
uint32_t __fastcall Field88PlusMinus8Mod256And0xF8_447180(struct Obj4490d0 *obj, uint32_t step);
uint32_t __fastcall Table4b83b0Entry8OfField268_Code_Map0B0C0DAtLeastEdx_449790(const struct Trooper *obj, uint16_t arg_2);
int32_t __fastcall fn_44b740(int32_t table_index, char glyph);
int32_t List6975f8_FreeNodesOutsideRect4e2fd4(void);
int32_t __fastcall LinkedRecArray_RemoveRecord(struct NodePool *pool, struct PoolNode *entry);
uint32_t ImagePtrTable4be068_ReleaseAllAndFree(void);
int32_t __fastcall RecType6_Update(uint32_t arg_1, struct PoolNode *arg_2, void *arg_3);
uint32_t __stdcall TimedEventList699268_ScheduleWithCounter4be614(uint32_t arg_1, uint32_t arg_2);
uint32_t __stdcall PlayerName_InsertItem_450cf0(uint32_t arg_1, uint32_t arg_2, struct Obj4490d0 *arg_3, uint32_t arg_4, void *arg_5);
uint32_t __fastcall EventAction_RunMatchingRowEntries_Thunk_458ad0(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
uint32_t State69dbcc_FreeAllListsAndBuffers(void);
uint32_t Buf6a45d0_FreeAllAndClear(void);
uint32_t DDraw_FlipToGDISurfaceAndColorFillPrimary_45c2a0(void);
uint32_t __fastcall fn_45e960(struct NetConnection *arg_1, uint32_t arg_2);
uint32_t Input_ToggleCursorColor(void);
uint32_t Multi_RunDialogThenEnterHostOrRemoteScreen(void);
uint32_t __fastcall Obj6a5050_CancelNameEntry(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall SetTextInt_466080(struct Obj45cc50 *arg_1, uint32_t arg_2);
uint32_t __fastcall Net_ReportRemoteMapError(int32_t error_code, uint32_t map_name);
void Timer_ReleaseAllEntriesAndFreeTables(void);
uint32_t __fastcall Table_FindByteAtOffset3ByWordKey(uint16_t key, void *table, int32_t count, uint8_t *out);
uint32_t Cheat_Telekinetic_46b970(void);
uint32_t __fastcall MousePoint_AddDeltaClampedIf_g_6a659c_46bb60(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
int32_t __fastcall Image_InitFromBitmap_412e30(struct Image *self, uint32_t dib, uint32_t src, struct DibImage *rec, uint32_t table);
uint32_t __fastcall Obj_AdjustFieldBcByCodeAfter0x3cTicks_415a80(int32_t arg_1, uint32_t arg_2);
uint32_t Game_UpdateInputDelay(void);
uint32_t __fastcall PackedId_Unpack4Fields_427af0(uint32_t id, uint32_t *out_26, uint32_t *out_22, uint32_t *out_16, uint32_t *out_0);
uint32_t __fastcall Rec4e30ec_PlayBufferByTable4b45b0Entry_432180(int32_t rec, int32_t a2, int32_t event);
uint32_t __fastcall Net_SendMsgType1(struct Trooper *arg_1, uint32_t arg_2, uint32_t arg_3, const int16_t *arg_4, uint32_t arg_5);
uint32_t Audio_InitSettings(void);
uint32_t Audio_FreeAllTablesAndClearOpenFlag(void);
uint32_t __fastcall Audio_AdjustVolumeByPercentStep(int32_t arg_1, uint32_t arg_2);
void Audio_ReleaseGlobalIdEntries(void);
uint32_t __fastcall Rect_ClipLineSegmentToRect4e2de8(struct tagPOINTS *first, struct tagPOINTS *second);
uint32_t __fastcall Gfx_DrawBackSurfaceRectOutline_405980(int32_t x1, int32_t y1, int32_t x2, int32_t y2);
uint32_t __fastcall Gdi_DrawLineWithPen(void *arg_1, void *arg_2, void *arg_3, uint32_t arg_4, int32_t arg_5);
uint32_t __fastcall Gfx_PutPixelClipped(const struct tagPOINTS *arg_1, uint32_t arg_2);
uint32_t __fastcall Gdi_DrawLineOnPrimarySurfaceDC(const struct tagPOINTS *a, const struct tagPOINTS *b, unsigned long color, int32_t convert);
uint32_t __fastcall Display_SetPixelViaSurfaceDC(uint32_t *arg_1, uint32_t arg_2);
uint32_t __fastcall RunRows_Blit(void *arg_1, int32_t arg_2, void *arg_3, int32_t arg_4);
uint32_t __fastcall RunRows_BlitWithLookup(uint8_t *dest, int32_t stride, const uint8_t *src, int32_t rows, const uint8_t *table);
uint32_t __fastcall WriteTable_406e40(uint8_t *dest, int32_t pitch, const uint8_t *src, struct tagRECT *clip, const uint8_t *table);
uint32_t WM_COMMAND_32778_Set_g_60c2e0_0_4098b0(void);
uint32_t CMainFrame_OnCommand40017_Set60c2e0To3_409a70(void);
void Rec4e30ec_GrowArray_40a6b0(void);
uint32_t __fastcall Rec4e30ec_UpdateCells_40ce70(struct MapObject *rec, void *prev, uint32_t value);
uint32_t __fastcall ObjE4_BuildCellMask_40d1a0(int32_t arg_1, void *arg_2);
uint32_t __stdcall PlaySoundFromTable4b0238_40d550(uint32_t a1, int32_t a2);
uint32_t __fastcall ObjE4_ContainsPoint_40d6b0(struct ObjE4 *obj, const int16_t *point);
int32_t __fastcall ObjE4_GetBestCellValue_40d860(struct ObjE4 *obj, struct CellByteMap *grid);
uint32_t __fastcall Extents4e3034_UpdateMax(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, int32_t arg_4);
void Table4e3ad0_FreeAllAndCloseFile(void);
uint32_t TimerTable_FreeAll(void);
uint32_t __fastcall Audio_SetBufferVolumeById(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Buf4e3b04_GetValueByKeyAndOffset(int32_t arg_1, int32_t arg_2);
uint32_t Text_CreateFontsAndInitGlyphTables(void);
uint32_t __fastcall Gfx_DrawText(void *surface, uint32_t x, int32_t y, char *text, int32_t font, void *size);
uint32_t __fastcall Gfx_CreateFontFromStyleBits(char *face_name, int32_t height, uint32_t flags);
void Math_InitSinCosTables64(void);
uint32_t __fastcall Obj_SetField98PlusThousand_4143c0(struct Obj4490d0 *obj, uint32_t tag);
uint32_t __fastcall ObjE4_SetPointAndDir_414400(struct ObjE4 *obj, uint32_t x, uint16_t y, uint32_t facing);
uint32_t __fastcall fn_414970(int32_t arg_1, uint8_t arg_2, uint16_t arg_3);
uint32_t __fastcall Obj_AdvancePositionByVelocity(struct ObjE4 *obj, int32_t use_stamp, int32_t turn);
uint32_t __fastcall ObjE4_AdvanceFrame_414d90(struct ObjE4 *obj, int32_t sequence_id, int16_t row, uint32_t unused);
uint32_t __fastcall Obj416430_TurnTurretByMouseOrCommand_415840(struct Vehicle *obj, int32_t cmd, int32_t ref);
uint32_t __stdcall Geom_CrossProductSignNonNegative(uint32_t a1, uint32_t a2, uint32_t a3);
void Table4eb2a8_Build_415f40(void);
uint32_t __fastcall ItemMask_CopyClearingBitsOfOther(struct Mask16 *arg_1, struct Mask16 *arg_2, struct Mask16 *arg_3);
uint32_t Vehicles_Init(void);
uint32_t __fastcall Obj_GetPointFromTableEntryPlusPos(struct Vehicle *self, int16_t *out);
uint32_t __fastcall ItemFootprint_AllCellsPassMapCheck(void *pos, int32_t angle, int32_t kind);
uint32_t __fastcall Table4eb2a8_HasArmyEntry_4175f0(void *arg_1, int32_t arg_2, uint32_t arg_3);
uint32_t __fastcall ArmyItem_AdvancePositionAndAnim_418280(struct ArmyItem *self, uint16_t x, uint16_t y);
uint32_t __fastcall Obj_IsDxAtMostKindValuePlusCellNibble_418a80(uint32_t arg_1, uint32_t arg_2);
uint32_t Pal_BuildNearestColourRemapTables(void);
void List4fe4c0_SelectLastFlaggedSubRecordAndEntry(void);
void Army_Items_Vehicles_Obj_419660(void);
uint32_t Army_UpdateAll_419c30(void);
uint32_t Army_ForEachItemRunArmyItem4373c0(void);
uint32_t __fastcall Army_InitFromSlot_419e90(uint32_t army_index, int32_t slot_addr);
void __fastcall Army_AssignParaItemNames(int32_t army_index, int32_t slot_addr, int32_t army_addr, int32_t count);
uint32_t __fastcall Army4f91c4_IncrementDwordArrayElement(int32_t arg_1, int32_t arg_2);
void __fastcall DeployUnitAndSendMsg_41b050(struct ArmyItem *arg_1, uint32_t *arg_2, uint32_t arg_3, uint32_t arg_4);
uint32_t Armies_ResetState_41b080(void);
uint32_t __fastcall Army_DispatchToItems_41b1a0(struct ArmyItem *item, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
struct ArmyItem * __fastcall Army_FindItemAndSetField8a_41b7a0(int32_t arg_1, int32_t arg_2);
int32_t __fastcall Army_GetEntryCountByIndex_41b840(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall ArmyItem_Reset_41bd90(uint32_t arg_1, uint32_t arg_2, int32_t arg_3);
uint32_t __fastcall Obj4490d0_ResetAndNewObj43b480s_41be40(struct Obj4490d0 *self, int32_t count_override);
uint32_t Armies_ProcessItemsWithStateOver2(void);
uint32_t Armies_RecordSightings_41cdc0(void);
uint32_t Army_DispatchOrQueueEventsForObjs_41d100(void);
uint32_t __fastcall ArmyItem_41d800(struct ArmyItem *a1, struct ArmyItem *a2);
uint32_t __fastcall ArmyItem_41d8a0(struct ArmyItem *self, uint32_t arg_2, uint32_t arg_3);
uint32_t __fastcall Army_ItemCellTarget_41d940(int32_t id, uint32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5, uint32_t arg6, uint32_t arg7, int32_t arg8, int32_t arg9);
uint32_t __fastcall DispatchUnitDeployment(int32_t id, uint32_t arg2, uint32_t point, uint32_t from_id);
uint32_t __fastcall Army_CallFn41e9c0OnFlaggedItems_41e8f0(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
uint32_t __fastcall Event_PlaySound_41ec70(const uint32_t *fallback_pos, int32_t obj_id, int32_t arg_3);
uint32_t __fastcall Army_IncrementDwordArray_41ee50(int32_t arg_1, int32_t arg_2, int32_t arg_3);
int32_t __fastcall Armies_FindEntryByLinearKey(int32_t arg_1, int32_t arg_2);
void Cursor_WarpToSavedPos(void);
uint32_t Rec4fe4c0_AddTextAndStartOrStopSound_420e70(void);
uint32_t Obj4fdfac_FreeAll(void);
uint32_t Tables4ff2c4_4feaf4_SortAndFindRecords(void);
uint32_t Ai_FreeData(void);
void __fastcall ArmyItem_SetDefenderTarget_423300(struct ArmyItem *attacker, struct ArmyItem *defender);
uint32_t __fastcall Node691968_CreateForOwner(uint32_t arg_1, uint32_t arg_2, struct Node691968Owner *owner, uint32_t arg_4);
uint32_t __fastcall DDraw_FillBackSurfaceRects_4237f0(int32_t a1, int32_t a2, uint32_t a3, uint32_t *a4);
int32_t __fastcall Net_SendStringPacketToTarget(char *arg_1, int32_t arg_2);
uint32_t Net_UpdateSessionDescAndSendTrackedPacket(void);
uint32_t __fastcall Net_HandleSlotMsgAsHost_425ef0(struct Msg424e30 *msg, uint32_t arg_2);
uint32_t Net_ResetAndCloseKey(void);
uint32_t __fastcall ObjId_Pack(int32_t a0, int32_t a1, int32_t a2, int32_t a3);
uint32_t __fastcall Forward_Obj_UpdateSpeedWordB8ByMode_427f60(struct Vehicle *self, int32_t mode);
uint32_t __fastcall Call415840WithShortAt8_427f70(struct Vehicle *self, uint32_t action);
int32_t __fastcall Map_CellCrossProduct(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t __fastcall Map_TraceCellLine_42a360(uint32_t from, uint32_t to, uint32_t *path);
uint32_t __fastcall Map_BestCellPath_42b3c0(uint32_t *path, int32_t *cells, int32_t idx, uint32_t target, uint32_t *out, uint8_t flags);
void __fastcall Path_FillCellCenterPoints_42b600(void *arg_1, void *arg_2, int32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
uint32_t __fastcall ObjE4_CheckPositionLimits_42cab0(struct ObjE4 *obj, int32_t x, int32_t y);
void __fastcall ObjList_ReorderNodeByDrawOrder_42ce30(struct ObjE4SortNode *node, struct ObjE4SortNode **head);
uint32_t __fastcall ObjE4_RelinkGridCellsIfMoved_42cfa0(void *p, int32_t force);
uint32_t __fastcall Grid_DrawObjectsInRectSorted(struct Rec42e950Area *area, struct CellGrid *grid);
uint32_t __fastcall Gfx_DrawSpriteByKind(struct Image *image, int32_t x, int32_t y, struct tagRECT *clip);
void __fastcall Obj_DrawSpriteByKindClippedToRect(struct Obj42f120 *obj, const struct tagRECT *clip_rect);
void __fastcall Obj_DrawImageClippedToRect(struct Obj42f120 *obj, const struct tagRECT *clip_rect);
uint32_t __fastcall BitImage_AnySetBitInClippedRect_42f7d0(const struct ObjE4 *obj, const struct tagRECT *rect);
uint32_t __fastcall Mask_TestBitAtPoint(struct ObjE4 *obj, struct tagPOINTS *pt);
struct Obj42ff20 * __fastcall Grid_ChainHitsInCellAtPoint(struct tagPOINTS *pt, struct CellGrid *grid, struct Obj42ff20 *head);
uint32_t __fastcall Rect_Intersects_42fd20(uint32_t a, uint32_t b);
uint32_t __stdcall Map_ApproxDistanceBetweenPoints(uint32_t arg_1, uint32_t arg_2);
uint32_t __stdcall Point_SnapToCellCenter(uint32_t arg_1);
uint32_t __fastcall Map_FindCell_4308c0(int32_t arg_1, int32_t arg_2);
void __fastcall Obj_TurnAngleBySideTest_431320(struct Obj4490d0 *self, struct Obj4490d0 *other, int32_t flag);
uint32_t __fastcall Rec4e30ec_SetField76_4315f0(struct MapObject *rec, struct AiKeyEntry *def, int32_t state);
uint32_t __fastcall Obj_DecrementField1CClampedAndDispatch_431860(struct SightedObject *self, int32_t arg_2);
uint32_t __fastcall Rec4e30ec_SubtractField1cAndMsg_4318d0(struct MapObject *rec, int32_t amount, int32_t kind, uint32_t *point, int32_t arg3, int32_t arg4);
uint32_t __fastcall Rec4e30ec_SubField1cSetField76_431aa0(struct Obj4490d0 *obj, int32_t delta, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
uint32_t __fastcall Obj4490d0_FindCellInRings_431c00(struct Obj4490d0 *arg_1, uint32_t arg_2);
uint32_t __fastcall Obj_ApplyDamage_431c80(int32_t arg_1, void *arg_2, int32_t kind, uint32_t point, int32_t arg3, int32_t arg4);
uint32_t __fastcall Obj_SubtractFromField1cClamped_431e70(struct Obj431e70 *obj, int32_t amount, int32_t a, uint32_t *b, uint32_t c);
int32_t __fastcall Obj_DoubleValueIfInAngleRange_432050(int32_t value, int32_t bound, struct ObjE4 *obj);
void __fastcall Guid_ParseHexBytes(uint8_t *dst, char **pstr, int32_t count, int32_t reverse);
uint32_t __fastcall wrap_RegSetValueExA_4324f0(void *hKey, char *lpValueName, void *lpData, uint32_t cbData);
int32_t __fastcall File_ScanToDword(struct CrtFile *file, uint32_t target);
uint32_t __fastcall File_ReadClampedBlock(uint32_t stream, uint32_t dst, uint32_t *max_len);
struct NetQueueNode * __fastcall Net_LockedList_InsertSorted(struct NetQueue *queue, struct NetQueueNode *node);
uint32_t Net_StopReceiveThread(void);
uint32_t __fastcall Random_DiscardDraws100MinusEdx_434000(uint32_t arg_1, int32_t arg_2);
uint32_t Net_SendPendingQueueToPeers(void);
uint32_t __fastcall NetMsg_DispatchOnKindBits(struct ObjectMsg *msg, int32_t a2, uint32_t a3);
uint32_t __fastcall Obj_CheckHitHeight_435c80(struct Obj42ff20 *obj, struct Projectile *rec, uint32_t height, int32_t arg_4);
void __fastcall EncodeDeltaBytes_436ef0(struct Msg425330 *msg, struct Trooper *unit);
uint32_t __fastcall Rec4e30ec_ApplyDamageFromMsg_437680(struct MapObject *arg_1, struct ObjectMsg *arg_2);
uint32_t __fastcall Grid_TraceCellLine(uint32_t arg_1, uint32_t arg_2, int32_t arg_3);
uint32_t __fastcall Obj_SetPositionAndCreateNode691968(uint32_t arg_1, int32_t arg_2, void *arg_3);
uint32_t __fastcall ObjId_RemapIdFindRecord_438550(struct ObjectMsg *msg, struct MapObject *self);
void __fastcall Gfx_PlotRecordPixelPattern(struct MapView *collection, int32_t index, int32_t flag);
void __fastcall Obj_ClearBit30OrCall439970After6000ms_4398d0(struct Obj4490d0 *self, const uint32_t *arg_2);
int32_t __fastcall Obj4395b0_SetAction_439c50(int32_t action, int32_t alternate, uint32_t direction, int32_t unused, struct ActionState *obj);
uint32_t __fastcall Obj_Mod256ArgIfIdIn13_31to35_3f_40_43a2f0(struct ObjE4 *obj, int32_t index, uint32_t direction);
void __fastcall RemoveNodeFromTargetList_43a720(struct TargetNode *node, struct TargetNode *target);
struct TargetNode * __fastcall Obj_FindCandidateInTable691a00_43a7d0(struct TargetNode *node, int32_t *indices, int32_t n);
uint32_t __fastcall Obj_HasNonzeroField1cAndIndexEntryAndArmyDwordNot1_43a970(uint32_t index, struct Obj4490d0 *obj);
uint32_t __fastcall Obj_SetField10AndAppendToList_43aa10(struct TargetNode *node, struct TargetNode *owner);
void __fastcall Obj_SetCandidateIfNone_43ae10(uint32_t a1, uint16_t a2, uint32_t *rec);
uint32_t __fastcall Obj43b480_InitObj43b480_43b480(uint32_t *item, struct Trooper *self, uint32_t kind);
uint32_t __fastcall Obj_AppendToArray0B8CountDC_43b5f0(struct Trooper *unit, struct ArmyItem *item);
uint32_t __fastcall ArmyItem_Update_43b710(struct ArmyItem *self_, const int16_t *dir);
uint32_t __stdcall Armies_SetField2b4OnItemsNearPoint(uint32_t arg_1);
uint32_t Point6968d4_StoreClippedProjectedPoint(void);
uint32_t __stdcall Obj696eac_BeginTextEntry(uint32_t arg_1);
uint32_t __fastcall Gfx_DrawWrappedText(void *rect, char *text);
uint32_t __fastcall Obj696eac_AddWrappedText0_441a50(char *text);
uint32_t Dashboard_FreeImages(void);
uint32_t Map_LoadImage(void);
uint32_t __fastcall Bitmap_TestMaskBit_444370(int32_t arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4, int32_t arg_5);
int32_t __fastcall Bitmap_LoadResourceOrFile(char *arg_1, struct NetConnection *arg_2, uint32_t *arg_3);
uint32_t __fastcall Sprite_LoadBitmap(struct Image *obj, uint32_t name);
void __fastcall Obj_StoreFirst16BytesOfFile(struct Image *obj, const char *filename);
uint32_t __fastcall LoadObjects_Objects(uint32_t index, struct ObjectAnimation *entry, uint32_t number, int32_t type, uint32_t dir, int32_t *stats);
struct Image * __fastcall Objects_AcquireByKey(int32_t arg_1, int32_t arg_2, int32_t arg_3);
uint32_t __fastcall Sound_PlayByKindAtPoint_445a50(uint32_t ecx_arg, int32_t edx_arg, uint32_t kind, int16_t *pos, struct Rec445a50 *rec, uint32_t arg4);
uint32_t __fastcall Army_SnapPointIfOccupied_446600(struct Weapon *a1, uint32_t a2, uint32_t a3);
uint32_t __fastcall Map_PointWeightAtLeast0f_446ad0(struct Obj4490d0 *obj, struct Obj4490d0 *chain, uint32_t point_xy);
uint32_t __fastcall Obj46c390_ApplyDamage_447fc0(struct Obj46c390 *obj, int32_t amount, uint32_t cause, const int16_t *from, uint32_t source_id);
uint32_t __fastcall Obj_SetKilledAndCountKill_448440(struct Obj4490d0 *obj, int32_t arg);
uint32_t __fastcall Obj_SetField2C8_448a70(struct Obj4490d0 *arg_1, uint32_t *arg_2, uint16_t arg_3);
uint32_t __fastcall Army_EnterVehicle(struct Obj4490d0 *obj, struct Vehicle *other);
void __fastcall Army_SetPtrTableEntryField0c_448d30(int32_t slot, int16_t count);
void __fastcall Obj_RemoveFromSlotAndDrop_449190(struct Obj4490d0 *obj, int32_t slot, uint32_t pos);
void __fastcall Obj4490d0_ApplyRecord_449330(struct Obj4490d0 *arg_1, struct MapObject *arg_2, int32_t arg_3);
uint32_t __fastcall Obj_StoreGameField44AndField4ByIndex_449a90(int32_t index, struct Obj4490d0 *obj);
uint32_t __fastcall ObjHead_449bf0(struct ObjHead *self, int16_t *pos);
uint32_t __fastcall Map_FindFirstCellInExpandingSquareRings(uint32_t arg_1, uint32_t cell, int32_t radius, CellCallback44a5e0 cb);
void __fastcall Net_SendMsg14(struct Obj4490d0 *obj, uint32_t arg);
uint32_t __fastcall Rle_DrawText_44b920(int32_t x, int32_t y, const char *text, uint32_t font_index, const struct tagSIZE *bounds, uint32_t colour);
uint32_t __fastcall Font_MeasureString(char *text, int32_t font_index, void *result);
uint32_t Pool698d88_AllocEntry(void);
int32_t Pool698d88_FreeEntriesOutsideRect4e2fd4(void);
int32_t __fastcall RecType0_Update(uint32_t index, struct PoolNode *effect, struct NodePool *owner);
uint32_t __fastcall Rect_AppendRandomizedRecord_44cba0(void *arg_1, uint32_t arg_2, int32_t arg_3, int32_t arg_4, int32_t arg_5);
int32_t __fastcall RecType1_Update(uint32_t index, struct PoolNode *effect, struct NodePool *owner);
int32_t __fastcall Rand_Call44cba0RandomTimes(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t __fastcall RecArray698d70_AddType3Rec(uint32_t arg_1, uint32_t arg_2, int32_t arg_3, int32_t arg_4);
int32_t __fastcall RecType3_Update(uint32_t arg_1, struct Obj4490d0 *arg_2, void *arg_3);
uint32_t __fastcall List6975f8_FillNodeFromTable6975f4_44da60(uint32_t x, uint32_t y, int32_t idx);
void __fastcall RecArray698d70_AddType4Rec(void *arg_1, uint32_t arg_2);
int32_t __fastcall RecType5_Update(uint32_t arg_1, struct PoolNode *rec, void *pool);
uint32_t Army_DrawSlotIconsAndNumbers(void);
void TimedEventList699268_Update(void);
uint32_t __stdcall List699a90_RemoveNodeAndFree(uint32_t arg_1, struct EventListNode *node);
uint32_t __fastcall Event_AddToList_44efe0(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
uint32_t Lists699a40_FreeAll(void);
uint32_t __fastcall Dlg_ListBoxAddStringSetItemData(int32_t id, void *text, struct CWndControl *wnd, int32_t mode);
void * __fastcall TreeView_MarkFirstMatchingItem(uint32_t arg_1, uint32_t arg_2);
void Tree699bec_FreeItemDataAndDeleteAll(void);
void __fastcall Event_RunEntriesByMode(struct CompoundEvent *ev, uint32_t arg);
int32_t __fastcall Script_Tokenize(char *text, void *tokens, int32_t max);
uint32_t __fastcall Script_ExpectToken(char *tokens, int32_t token_count, int32_t *index_ptr, const char *expected);
int32_t __fastcall Script_GetMapPadPosition(struct ScriptToken *tokens, int32_t count, struct ThingToDo *out);
void __fastcall Event_Process(int32_t type, int32_t id, uint32_t arg, struct CompoundEvent *rec);
void List69dbc8_FreeAll(void);
int32_t __fastcall Rec458700_FindLastIndexOfValue(struct StateAnimator *self, int32_t index, int32_t target);
uint32_t __fastcall EventAction_SetFrame_SelectNext_458880(struct StateAnimator *self, int32_t table_index, int32_t action_index);
void __fastcall Obj4589d0_RunActionOnDamageCrossing_458a80(struct StateAnimator *self, int32_t arg_2, int32_t arg_3);
uint32_t __fastcall Event_ParseGoStopDone(char *arg_1, int32_t *arg_2, int32_t *arg_3, uint32_t arg_4);
uint32_t fn_42b060(void);
uint32_t Event_DispatchStartupEvent(void);
void __fastcall ScriptPadList_DispatchEnterEvents_45afb0(void *source, struct ScriptPadList *pad_list);
uint32_t __fastcall ScriptPadList_Decrement_45b040(uint32_t arg_1, void *arg_2);
uint32_t Input_LoadControlConfig_45bc00(void);
uint32_t __fastcall Image6a4df0_LoadAndBlt_45c3f0(char *name, int32_t rebuild_palette);
uint32_t __stdcall Arr6a5058_SetStateOfObjAtPoint(uint16_t a1, uint16_t a2);
struct Obj45cc50 * __fastcall Obj45cc50_Create_45cc50(uint32_t arg_1, uint32_t arg_2, uint16_t *arg_3);
uint32_t __fastcall Obj45cc50_StoreShortPairAtA8_45ce10(struct Obj45cc50 *arg_1, void *arg_2);
uint32_t __fastcall SetTextFromStringOrResource(struct Obj45cc50 *arg_1, char *arg_2);
uint32_t __fastcall Obj45cc50_SetField0xb8_AndReturn0_45cfe0(struct Obj45cc50 *self, uint32_t value);
uint32_t __fastcall Obj_ForEachChildCall45f680_45d1a0(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Obj45cc50_AddChildren_45d8f0(struct Obj45cc50 *arg_1, struct Rec45d000 *arg_2);
void __fastcall Obj45cc50_InitTextLabelFromRec_45d990(struct Obj45cc50 *arg_1, struct Rec45d990 *arg_2);
void Arr6a5058_FreeAll_45e060(void);
uint32_t __fastcall Obj6a5050_SetField0x0C_45e6d0(struct Obj6a5050 *obj, uint32_t val);
uint32_t __fastcall SetText_45e6f0(void *arg_1, char *arg_2);
uint32_t __fastcall Obj6a5050_SetField038_45eac0(struct Obj6a5050 *arg_1, uint32_t arg_2);
void __fastcall Gfx_DrawFilledRectWithText(struct Obj6a5050 *obj, uint32_t edx);
uint32_t __fastcall Obj6a5050_GetOrCreate_45f800(struct Dashboard *a1, void *a2);
uint32_t __fastcall Obj6a5050_SetArrayRectText_45f9a0(struct Obj6a5050 *arg_1, struct Obj6a5050 *arg_2);
uint32_t __fastcall Obj6a5050_SetImageSlotsFromStringFields(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Obj6a5050_SetTextRect_45fac0(struct Obj6a5050 *object, struct Rec4c8c20 *record);
uint32_t __fastcall Obj6a5050_TranslatePositionFields(struct Obj6a5050 *obj, const struct Box16 *delta);
uint32_t __fastcall Control_Fire(uint32_t arg_1, uint32_t arg_2);
uint32_t Input_LoadJoystickOn(void);
uint32_t Input_SaveJoystickOn(void);
uint32_t __fastcall Input_SetAllBindingRowTexts_465be0(struct Obj6a5944 *arg_1, uint32_t arg_2, int32_t arg_3);
uint32_t Game_AdvanceToNextMapEntry_466180(void);
int32_t __fastcall Gfx_TruncateStringToFitWidth(char *text, struct Obj45cc50 *box);
uint32_t Global6a5944_GetDwordAtA4PlusE8_468420(void);
uint32_t __fastcall Timer_SetEventBufferVolume(int32_t event_id, uint32_t volume);
uint32_t __fastcall Stream_ReadAtOffset(struct SoundVoice *arg_1, void *arg_2, uint32_t arg_3);
int32_t Timer_FindFreeEntry(void);
void Voice_Load(void);
uint32_t Table4fe4c0_SelectIndicesFromObj4b3f70(void);
uint32_t Stats_Load(void);
void __fastcall Stats_LookupFlagsAndSelectSubRecord(struct Obj46b040 *self, void *table, int32_t count);
uint32_t __fastcall StatsEntry_LoadDwordFromByteTable(struct Obj46b080 *obj, void *table, int32_t count);
uint32_t __fastcall StatsEntry_LoadByteFromByteTable(struct AiDefaultLeafRecord *leaf, uint16_t *table, uint32_t count);
uint32_t __fastcall Table_FindByteByWordKey(uint16_t key, const struct Entry46b0e0 *table, int32_t count, int32_t *out_val);
int32_t __fastcall Map_TraceCellPath_42b2a0(uint32_t start, uint32_t end, uint32_t *output, uint32_t flags);
uint32_t __fastcall Bitmap_LoadData(char *arg_1, struct BitmapInfo256 *arg_2);
uint32_t __fastcall Rows_CopyRunsWithLookup_4049e0(uint8_t *dst, const uint8_t *src, int32_t count, const uint8_t *remap, uint32_t n);
uint32_t __fastcall Pal_NearestIndex_405610(struct IDirectDrawSurface *surface, uint32_t color);
uint32_t __fastcall Surface_SetSrcColorKey_4056f0(struct IDirectDrawSurface *surface, uint32_t colorkey);
uint32_t __fastcall Surface_ColorFillBlt(struct IDirectDrawSurface *surface, uint32_t color);
uint32_t __fastcall DDraw_CreateOffscreenSurface(uint32_t width, uint32_t height, uint8_t flags, uint32_t colorkey);
int32_t __fastcall File_ReadAllWithChecksum(uint32_t filename, void *size_out, void *sum_out);
uint32_t __fastcall Rec4e30ec_ResolveArmyAndInit_40c1d0(struct MapObject *rec, uint32_t arg_2);
uint32_t Map_Init_40c630(void);
uint32_t __fastcall Obj_InitCellMask_40cb80(struct ObjE4 *obj, struct CellMask810 *mask);
uint32_t Viewport_Move_40df00(void);
uint32_t __fastcall MousePoint_AddScaledDeltaFromOrigin_40e230(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Point_OffsetByHeading_40e330(void *pos, int32_t reverse, uint32_t dir, int32_t min_dist);
int32_t __fastcall Audio_Init(uint32_t hwnd, uint32_t channels);
uint32_t __fastcall Audio_FindDataChunk(int32_t stream_handle, uint32_t start_offset, uint32_t unused_arg, void *out_size);
uint32_t __fastcall Obj_Blit_412f70(struct Image *obj, int32_t a2, int32_t a3);
uint32_t __fastcall Obj_UpdateSpeedWordB8ByMode(struct Vehicle *self, int32_t mode);
void __fastcall Obj_IncrementGridMaskAndSetField148(struct Vehicle *obj, int32_t flag);
void Sarge_EnterOrExitVehicle_418910(void);
uint32_t List4fe4c0_AdvanceToNextEntryAndSaveAsf(void);
void __fastcall Army_Init_41acf0(int32_t army_index, uint32_t arg_2, struct ArmyItem *items, int32_t count);
int32_t __fastcall Army_CollectItemIds_41b700(uint32_t arg_1, int32_t arg_2, void *arg_3);
uint32_t Armies_SetItemsField70_41bf60(void);
uint32_t Armies_ExpireItemsField2bc_41c230(void);
uint32_t Army_ProcessItems(void);
uint32_t __fastcall Event_MoveRecToPosition_41ed40(int32_t arg_1, uint32_t *arg_2, int32_t arg_3);
uint32_t ArmyItem_SetField0x9cAndResetObjs_41f260(void);
uint32_t __fastcall ProcessMouseInput_41f380(int32_t arg_1, int32_t arg_2);
uint32_t Input_UpdateMousePos(void);
uint32_t Table4ff2c4_SortByPackedKey(void);
void Table4feaf4_SortByPackedKey(void);
uint32_t Keyword_MESSAGE(void);
uint32_t Keyword_MUSIC(void);
uint32_t Table4b3208_FindEntryByToken(void);
void Viewport_Update_42d610(void);
uint32_t __fastcall Grid_ObjectHitTestPoint(struct ObjE4 *obj, struct tagPOINTS *pt);
uint32_t __fastcall ListTable691a00_MoveNode(uint32_t arg_1, int32_t arg_2, struct Obj4490d0 *arg_3, uint32_t arg_4);
uint32_t __fastcall Obj43b480_InitSpriteAtPointWithDir_43b550(struct Trooper *arg_1, uint32_t arg_2, uint32_t arg_3);
void __fastcall Obj43b480_SubtractField1cAndHandleZero_43c350(struct Trooper *unit, int32_t damage, uint32_t damage_type, uint32_t pos, uint32_t attacker_id);
void __fastcall Obj43b480_SetModeAndStorePos_43d680(struct Trooper *unit, const int16_t *dir);
void __fastcall Obj43b480_UpdateFollowTarget_43d960(struct Trooper *obj, uint32_t arg_2);
void * __fastcall Dashboard_FindObjectByKey_442b20(struct ImageLoadEntry *images, int32_t key, struct Dashboard *obj);
uint32_t LoadObjects_BmpRowTable(void);
int32_t __fastcall Script_ProcessEventList(int32_t arg_1, int32_t arg_2, struct CompoundEvent *arg_3);
void EventRecords69dbc8_RegisterParticipants(void);
uint32_t List69a53c_AddEventBucketEntries(void);
void List69a53c_FreeAll(void);
uint32_t __fastcall ScriptPad_45ae60(struct ScriptPad *pad, void *source);
int32_t __fastcall Obj45cc50_SetTextAndFlags_45dac0(struct Obj45cc50 *group, struct AiDefaultSubRecord *sub);
uint32_t __fastcall Obj_SetTextAndFlags_45ddb0(struct Obj45cc50 *group, struct Obj45ddb0Arg *arg, int16_t *offset, int32_t index);
uint32_t __fastcall Slot6a5458_CreateAndInit(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Image_ZeroAndLoadRunLengthMask_444660(struct Image *obj, const char *filename, const uint8_t *remap);
uint32_t GameState2_Enter_424590(void);
int32_t __fastcall PairIndexedOffsetList_CallUntilNonzero(uint32_t arg_1, uint32_t arg_2, void *callback_ptr);
void __fastcall Map_FindCellList_42b750(uint32_t start_cell, uint32_t blocked_cell, int32_t *out);
uint32_t __fastcall Obj4490d0_StepMoveWithBlockedDirSearch_446c70(struct Obj4490d0 *self_, uint32_t unused_edx);
uint32_t ArmySub124_UpdateSargeFromInputBits_4474c0(void);
uint32_t __fastcall Event_DispatchEntryByIndex_452480(struct CompoundEvent *ev, int32_t index, uint32_t arg);
int32_t __fastcall SOBJ_GenerateFromTokensInternal(char *tokens, int32_t count);
uint32_t DDraw_SetPrimaryPalette(void);
uint32_t __fastcall Surface_FillColor_4060d0(struct IDirectDrawSurface *surface, struct tagRECT *rect, uint32_t color);
int32_t __fastcall Bitmap_ConvertDib(struct BitmapInfo256 *dib, int32_t src, struct DibImage *rec, void *table);
int32_t __fastcall Gfx_SaveBitmapToFile(uint32_t filename, struct IDirectDrawSurface *surface);
uint32_t __stdcall CMainFrame_OnUpdateCommand32771_SetCheckFrom4e2e70(void *arg_1);
uint32_t __stdcall CMainFrame_OnUpdateCommand32784_SetCheckFromByte4fe140(void *obj);
uint32_t __stdcall CMainFrame_OnUpdateCmd0x8020(void *arg_1);
uint32_t __stdcall CMainFrame_OnUpdateCmd0x9c62_Flag4e2e3c(void *arg_1);
uint32_t __stdcall CMainFrame_OnUpdateCmd0x9c63_Flag4e2e34(void *arg_1);
int32_t __fastcall Rec4214d0_GetField6_40a120(uint32_t arg_1, uint32_t arg_2);
uint32_t Buf4e3ad4_GetDword4(void);
int32_t Table4e3ad0_FindFreeEntry(void);
uint32_t __stdcall Table4e3b0c_TimeKillEventAndFlag80ByField28_4119c0(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
int32_t __fastcall Sprite_LoadAssets(struct Image *obj, const char *name, uint32_t flags);
uint32_t __fastcall Image_BltToPrimaryClipped_413610(struct Image *obj, int32_t x, int32_t y);
uint32_t Shutdown_FreePtrArrayAndDeleteGdiTable4e9f48(void);
uint32_t __fastcall fn_414650(struct ObjE4 *obj, int16_t arg_2, int16_t arg_3);
void __fastcall ObjE4_SetField8_4154b0(struct ObjE4 *obj, uint32_t value);
int32_t __fastcall fn_4156f0(struct ObjE4 *obj, int32_t sequence_id, int16_t row, int16_t frame);
uint32_t __fastcall Obj416430_UpdateAngle_415a20(struct Vehicle *obj, uint32_t count);
uint32_t __fastcall ArmyItem_CopyFieldsFromItemById(uint32_t arg_1, uint32_t arg_2);
uint32_t __stdcall Joystick_EnumObjectsCallback(int32_t arg_1, uint32_t arg_2);
uint32_t Joystick_AcquireDevice(void);
uint32_t Record4fe5e4_SetField4To1_421fb0(void);
uint32_t Keyword_GROUND_MISSILE_421fc0(void);
uint32_t Keyword_CONE_421fd0(void);
uint32_t Keyword_AREA_421fe0(void);
void Keyword_UNIT(void);
int32_t __fastcall fn_423090(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Net_StorePlayerFlagAndSendWhenAllSet(struct Msg424e30 *msg, uint32_t army_id);
void Net_PostMessage46cToWindow_425f80(void);
uint32_t Net_Atexit_4260b0(void);
uint32_t Net_CloseDirectPlay(void);
uint32_t __stdcall Net_EnumPlayers(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
int RegisterAtexit_427910(void);
struct CSpriteCatalog * CSpriteCatalog_CreateObject(void);
int32_t __fastcall Map_TraceCellLine(uint32_t start, uint32_t end, struct PathLine *line);
int32_t __fastcall Net_SendPacket_4334a0(void *packet_data, int32_t destination, uint32_t flags);
uint32_t __fastcall Army_InitNextObjE4_435250(int32_t army_idx, struct Weapon *weapon, int32_t x, int32_t y, int32_t height_override, uint32_t dir, int32_t range, uint8_t arg8, struct Vehicle *vehicle, uint32_t owner_id);
uint32_t __fastcall Army_SetNextEntryAndAdvanceIndex_435750(int32_t army, struct Weapon *obj, int16_t x, int16_t y, int32_t dir, uint32_t arg6, int32_t arg7, uint32_t id);
uint32_t Sprite_AnimateAndMove_4368f0(void);
uint32_t __fastcall DeployUnit_MapCheck_43e900(struct ObjHead *arg_1, void *arg_2);
uint32_t Obj696eac_RefreshWidgets(void);
uint32_t DefendNow_DispatchToSelectedRecord(void);
uint32_t DDraw_ReloadLostSurfaces(void);
uint32_t Army0Obj_GetField298(void);
uint32_t Army0Obj_BlitImage6975ec0Clipped(void);
uint32_t __fastcall Map_FindFirstCellInRings_Margin14_44a8c0(uint32_t arg_1, uint32_t arg_2, int32_t arg_3, CellCallback44aca0 arg_4);
void __fastcall Obj4490d0_SendMsg18_44b1f0(struct Obj4490d0 *obj, struct Vehicle *other, uint32_t action);
void InitObjectSlots(void);
uint32_t Objects_LoadBmpFrameTables(void);
uint32_t __fastcall Point_AppendRecordIfInRect_44e2c0(void *arg_1, uint32_t arg_2, int32_t arg_3, int32_t arg_4);
uint32_t __fastcall Event_FormatDescription(uint32_t event_type, int32_t event_number, void *output);
uint32_t __stdcall EventSwitchNode_Callback_458af0(uint32_t arg_1, struct EventSwitchNode *arg_2);
uint32_t GameStateTable4b3f78_Entry38_45c310(void);
uint32_t __fastcall Obj45cc50_CopyFromRec45d060_45d060(struct Obj45cc50 *arg_1, const struct Rec45d060 *arg_2);
uint32_t Control_DropItem(void);
void TimedOverlays6a5650_DrawAndAdvance(void);
uint32_t Queue6a564c_DispatchFirstAndShift(void);
int32_t __fastcall Gfx_DrawTextWrapped(struct tagRECT *bounds, char *text, int32_t limit, uint32_t color, int32_t font);
uint32_t fn_468b40(void);
uint32_t Obj6a69a0_CallVtableSlot0AndClearField5_46c250(void);
void Audio_ServiceEntriesAndTimerEvents(void);
uint32_t __fastcall Gfx_CreateDibSectionFromSurface(struct IDirectDrawSurface *surface, struct HBITMAP__ **out_bitmap, void **out_bits);
uint32_t DDraw_FlipToGDISurface(void);
uint32_t Tables4e3ae4_FreeAndCloseFiles(void);
int32_t Table4e3b0c_FindFreeEntry(void);
uint32_t __fastcall Image_GetBounds(const struct Image *obj, struct Box16 *out);
uint32_t __fastcall Gfx_SelectFontOnSurfaceDC_413cf0(void *arg_1, int32_t arg_2);
uint32_t __fastcall Gfx_GetTextExtentViaSurfaceDC(void *arg_1, char *arg_2, void *arg_3);
uint32_t __fastcall ObjE4_SetField18KeepPrevInField1A_4143e0(struct ObjE4 *arg_1, uint32_t arg_2, uint16_t arg_3);
int RegisterAtExit_420720(void);
uint32_t Ai_ReadNextLine(void);
uint32_t __stdcall Net_CreateSession_426430(char *arg_1);
uint32_t __fastcall Grid_TraceLineCells(uint32_t start, uint32_t target, uint32_t *output);
uint32_t Map_MarkBorderBitsAndAdd0x0fToTable4e3554Neighbours_42ae70(void);
uint32_t __fastcall Rec4e30ec_SetPositionFromMsg_437740(struct MapObject *obj, struct ObjectMsg *msg);
int32_t __fastcall Table4b83b0_GetEntryPtr(struct ActionState *arg_1, int32_t arg_2);
uint32_t Table691a00_FreeAllNodeListsAndTable(void);
void Table691a10_BuildLineStepDeltaLists(void);
int32_t __fastcall Map_BuildLineStepDeltas(uint32_t arg_1, uint32_t arg_2, int16_t *arg_3);
uint32_t ObjSlots_FreeAll_43ec40(void);
uint32_t __fastcall Widget_HandleHitPartByKind_43fb20(struct HitRegion *region, uint32_t value, int32_t index);
uint32_t ArmySelection_SelectNextAndCenterViewport(void);
uint32_t __fastcall File_ReadBlockTranslateRunBytes(uint32_t stream, uint32_t size, uint32_t mode);
uint32_t ArmySub124_IsSargeOrVehicleWeaponReady_448eb0(void);
uint32_t Army0Obj_GetField4(void);
uint32_t __fastcall fn_44aab0(uint32_t arg_1, uint32_t arg_2, int32_t arg_3, AM_THISCALL uint32_t (*arg_4)(uint32_t), int32_t arg_5, int32_t arg_6);
uint32_t List698d88_FreeAll(void);
uint32_t __fastcall Rect_AppendRecordType1WithRandomFieldsIfContainsPoint_44cfa0(void *arg_1, uint32_t arg_2, int32_t arg_3, int32_t arg_4);
uint32_t __fastcall Pool698d88_AllocEntryInitAndAppendRandomRecords_44d090(int32_t arg_1, void *arg_2, uint32_t arg_3, int32_t arg_4);
void Smoke_Init(void);
uint32_t __fastcall RecArray699248_AddType5Rec(void *arg_1, uint32_t arg_2);
uint32_t __fastcall Screen_OnVk_45c1e0(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall Obj6a5944_CopyFields64To6aFromDesc_462840(struct Obj6a5944 *ctx, const struct Rec462e70 *desc);
uint32_t __fastcall Obj6a5944_SetPos_462880(struct Obj6a5944 *ctx, const struct tagPOINTS *pos);
uint32_t __fastcall Table6a5ba8_SetEntryFlag200Or400_4691b0(int32_t arg_1, int32_t arg_2);
void __stdcall Rec6a5ba8_TimeSetEventCallback(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
void Timer_ProcessEvents(void);
uint32_t __fastcall SavePlayerStats(int32_t player, uint32_t value);
uint32_t Array6a99c0_FreeUnflaggedEntries(void);
uint32_t __fastcall Rect_ClipLineSegment(struct tagPOINTS *first, struct tagPOINTS *second, const struct tagRECT *bounds);
void Arr6a4e40_FreeAll_45cbd0(void);
void Armies_ClearObjHeadFields10To18_4195d0(void);
uint32_t __fastcall SetNonLocalPlayerSlotFlagByMsgValue_425e50(int32_t arg_1, uint32_t arg_2);
int32_t __fastcall LoadObjects_Dashboard(struct DashboardDescriptor *descs, struct ImageLoadEntry *images);
uint32_t __fastcall Buffer_CopyRowsBottomUp(void *arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4);
int32_t __fastcall fn_447bd0(struct tagPOINTS *arg_1, struct tagPOINTS *arg_2, int32_t arg_3);
int32_t __fastcall GenerateThingToDoFromTokens(struct ScriptToken *tokens, int32_t count, struct ThingToDo *out);
int32_t __fastcall Script_ParseCompoundEvent(char *tokens, int32_t token_count);
int32_t __fastcall GenerateEventFromToken(char *tokens, int32_t token_count, struct MapObject *obj);
int32_t __fastcall Script_ParsePad(void *tokens, int32_t count);
uint32_t __fastcall Obj45cc50_LoadImageOrCopyRecByFlags_45d000(struct Obj45cc50 *arg_1, uint32_t arg_2);
long DDraw_UnlockBackBuffer(void);
void ImageTables4e3124_ReleaseAndFreeAll(void);
void ObjectAnimation_UpdateFrames_40d9f0(void);
void PlayState_RunNessieTempleScriptedEventsPerFrame_429880(void);
uint32_t __fastcall Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51_4306b0(void *self);
void __fastcall Obj43b480_SubtractOrSendMsgType1_43c5a0(struct Trooper *unit, int32_t damage, int32_t kind, uint32_t *point, uint32_t source_id);
void __fastcall Game_InstallKeyHandlersAndResetInputDelay_ZeroOutOfRangeArgs_441fe0(int32_t arg_1, int32_t arg_2);
void LoadStrpFragFlagObjects(void);
uint32_t DDraw_ColorFillBack(void);
void __fastcall Obj416430_UpdateAngle_417eb0(struct Vehicle *obj, int32_t delta);
uint32_t Ai_ReadLinesAndDispatchTokenHandlers(void);
uint32_t Gfx_UnlockSurface4e2e5c(void);
uint32_t __fastcall ArmyItem_AllocObjE4AtField68(struct Projectile *rec, uint32_t army_index, uint32_t unused);
uint32_t Rec435220_AdvanceByDeltaMsAndCollide_435e20(void);
uint32_t __fastcall CheckGridHits_4367c0(int16_t *arg_1, int32_t arg_2);
uint32_t __fastcall List691968_AllocAndLinkNodeForObj(int32_t army_idx, uint32_t kind, struct Node691968Owner *owner, uint32_t flags);
uint32_t __fastcall Map_AddCellToList(int32_t cell, int32_t *list);
uint32_t __fastcall Obj45cc50_AppendChild_45d2b0(struct Obj45cc50 *arg_1, struct Obj6a5050 *arg_2);
uint32_t __fastcall Obj_LoadImageByNameOrResourceId(struct Obj45cc50 *obj, char *name);
uint64_t Viewport_GetOriginAndSize_40dda0(void);
void Rects505348_Init_4238c0(void);
int32_t __fastcall CreateObject(int32_t arg_1, int32_t arg_2, struct ObjE4 *obj, uint32_t grid_type);
void __fastcall ObjE4_42d530(struct ObjE4 *obj, int32_t grid_type, struct ObjE4Image *img);
uint32_t __fastcall Obj_Call427f60WithCode3_4306c0(void *self);
uint32_t __fastcall ScaledSqOverApproxDist_43ad20(int32_t army_idx, struct TargetNode *target, uint32_t origin_pos);
int32_t __fastcall Obj_CheckDistanceBandThenTraceLine(struct Weapon *weapon, struct ObjHead *shooter, uint32_t target_cell);
uint32_t __fastcall Point16_AddScaledUnitVector64(int32_t arg_1, int32_t arg_2, uint32_t arg_3);
void LoadObjects_Cursors(void);
struct IDirectDrawSurface * __fastcall DDraw_LoadSurfaceFromFile(void *file, uint32_t size, int32_t width, int32_t height);
int32_t __fastcall Text_DrawWrappedString(struct IDirectDrawSurface *surface, int32_t x, int32_t y, const char *text, uint32_t font_index, const struct tagSIZE *bounds, uint32_t colour);
void Scar_Init(void);
int32_t __fastcall RecType4_Update(uint32_t index, struct PoolNode *effect, struct NodePool *owner);
int32_t __fastcall ParseTokens(const char *src, char *tokens, int32_t max_tokens);
int32_t __fastcall EventName_FindOrAdd(struct EventNameEntry *table, struct EventNameCount *count, const char *name);
uint32_t __fastcall Obj_IsPointInsideBounds_45d780(const struct Obj45cc50 *arg_1, const struct tagPOINTS *arg_2);
uint32_t __fastcall Obj_IsPointInsideBounds_45ed90(struct Obj6a5050 *obj, const struct tagPOINTS *point);
uint32_t __fastcall ObjE4_40e4e0(struct ObjE4 *obj, int32_t flag, int32_t a, int32_t b);
uint32_t __fastcall Obj_CheckKindValueAtLeast_40e600(struct Obj42ff20 *obj, int16_t height);
int32_t __fastcall NamedBitmapTable4e3b38_FindOrLoad(const char *name, struct DibImage **out_bitmap, uint32_t flags, struct NamedBitmapRecord **out_rec);
void __fastcall Obj413050_Draw(struct Image *obj, int32_t x, int32_t y);
uint32_t List4fe4c0_AdvanceToNextEntry(void);
uint32_t __fastcall Army_ResetField0x0ec_429640(uint32_t army_index, int32_t force_update);
void Map_UpdateCellNeighbors_42bb10(void);
struct Obj42ff20 * __fastcall Grid_FindOverlapsInRect_42fd40(const struct tagRECT *rect, struct CellGrid *grid, struct Obj42ff20 *head);
uint32_t __fastcall Obj_Dispatch44f080_Type4_IfArgsMatch(void *arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4);
uint32_t __fastcall ObjE4_CollectHitsAtPoint_435a10(struct tagPOINTS *point, struct Obj42ff20 **hit);
uint32_t __fastcall Obj4377c0_ResetOrGetWaypoint_4377c0(struct PathFollower *path, uint32_t flags, uint32_t target, uint32_t position, uint32_t unused);
uint32_t __fastcall Obj_ComputeRandomizedHeadingAndSendMsgType2_4382f0(struct MapObject *self, struct MapObject *target);
uint32_t __fastcall Obj43b480_ComputeAndStorePos_439fa0(int32_t action, int32_t alternate, uint32_t direction, int32_t flag, struct ActionState *obj);
uint32_t __fastcall PrevDirPos_43dba0(struct Trooper *unit, int32_t arg_2);
uint32_t __fastcall Obj696eac_AddWrappedText(char *text, uint32_t value);
int32_t __fastcall Bitmap_ReadFromFile(uint32_t file, struct BitmapInfo256 *info);
uint32_t __fastcall SetPointAndCell_446530(struct Obj4490d0 *obj, uint32_t a2, uint32_t a3);
void __fastcall Obj4490d0_ScaleAndClamp_448720(struct Obj4490d0 *obj, int32_t a2);
int32_t __fastcall PoolNode_UpdateTimed_44e370(uint32_t index, struct PoolNode *effect, struct NodePool *owner);
int32_t __fastcall TimedEventList699268_Schedule(int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5);
uint32_t __fastcall TreeView_InsertItem(void *hwnd, uint32_t a2, uint32_t a3, int32_t a4);
uint32_t __fastcall EventAction_RunMatchingRowEntries_4589d0(struct StateAnimator *self, int32_t event, int32_t qualifier);
void __fastcall DispatchEvent_4622d0(int32_t kind, uint32_t id, uint32_t arg);
uint32_t __fastcall Obj_SetImageNameAndLoad_4628c0(struct Obj6a5944 *ctx, char *name);
uint32_t __fastcall Obj_SetReturnSeqQuotient_414660(struct ObjE4 *obj, int32_t frame);
uint32_t Game_SetState3_StartDelay500(void);
void Viewport_ScrollRedraw_42e4b0(void);
void __fastcall Image_Draw(struct Image *image, int32_t x, int32_t y, struct tagRECT *clip);
uint32_t __fastcall Rec435220_SetPosAndPlaySound_4366e0(struct Obj4490d0 *arg_1, uint16_t arg_2, uint16_t arg_3, int16_t arg_4, int32_t arg_5);
uint32_t __fastcall Obj43b480_SetAngleToTargetAndMode_43d0d0(struct Trooper *unit, struct ObjHead *target, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6);
uint32_t __fastcall Obj43b480_SetModeAndPosFromCellCenter_43d2b0(struct Trooper *unit, uint32_t cell);
uint32_t __fastcall Obj43b480_SetHeadingTowardPoint_43dfd0(struct Trooper *unit, uint32_t unused_edx, uint32_t target, const int16_t *origin);
int32_t __fastcall Bitmap_LoadByName(const char *name, struct DibImage *output);
uint32_t __fastcall DeployUnit_41ae60(struct ArmyItem *item, int16_t arg2, uint32_t position, uint32_t arg4, int32_t arg5);
struct AiKeyEntry * __fastcall Tables4ff2c4_4feaf8_FindRecordByKey(int32_t arg_1, int32_t arg_2, int32_t arg_3);
void __fastcall Obj43b480_SetModeAndPos_43ddc0(struct Trooper *arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4);
void __fastcall Obj696eac_ActivateRegionAtPoint(struct Dashboard *obj, const struct tagPOINT *point, uint32_t arg3);
uint32_t __fastcall File_ReadChecked(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
void __fastcall Obj_FireWeaponDispatch_445c70(int32_t army, struct Weapon *obj, const struct tagPOINTS *point, int32_t arg4, uint32_t arg5, int32_t arg6, uint32_t arg7, uint32_t id);
void __fastcall Obj_RecordSightingByArmy(struct Obj4490d0 *source, struct SightedObject *target);
void __fastcall Event_Bucket_AddEntry_44ede0(int32_t arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4);
void __fastcall Event_InvokeRegisteredCallbacks(int32_t category, int32_t id, uint32_t arg3, uint32_t arg4, int32_t skip);
int32_t __fastcall Event_ParseSpecialName(char *arg_1, int32_t *arg_2, int32_t *arg_3);
uint32_t __fastcall Cheat_ProcessKey(uint32_t arg_1, int32_t arg_2);
void __fastcall Obj6a5944_SetChildFromRec_45da00(struct Obj6a5050 *arg_1, int32_t arg_2);
uint32_t __fastcall Slot6a5458_SetArray14Entry_45e950(struct Obj6a5050 *arg_1, int32_t arg_2, uint32_t arg_3);
void __fastcall Obj6a5944_CreateChildrenFromDescriptor(struct Obj6a5944 *context, const struct Rec462e70 *desc);
uint32_t __fastcall Input_SetAllBindingRowTexts(struct Obj6a5944 *context, uint32_t mode, int32_t move);
uint32_t __fastcall Voice_ReadFileIntoBufferPadSilence(struct SoundVoice *arg_1, void *arg_2, uint32_t arg_3, uint32_t arg_4);
void __fastcall Army_FreeAndClear(int32_t arg_1, int32_t arg_2);
int32_t __fastcall SelectTextKey_420ef0(int32_t arg1, int32_t use_config);
void __fastcall ObjList_Dispatch3ArgsToAllExcept(int16_t arg_1, int16_t arg_2, const int16_t *arg_3, int32_t arg_4, int32_t arg_5, struct Obj42ff20 *arg_6, uint32_t arg_7, uint32_t arg_8);
int32_t __fastcall Obj_PlaySound_434be0(uint32_t x, uint32_t y, uint32_t sequence, uint32_t arg4, uint32_t arg5, int32_t arg6, uint32_t arg7, int32_t arg8, int32_t arg9, uint32_t arg10, int32_t sound);
void __fastcall Obj_StoreFireRangeAndAngleToTarget_43c280(struct Trooper *arg_1, uint32_t arg_2);
void __fastcall Obj43b480_UpdatePosition_43d310(struct Trooper *arg_1, struct ObjHead *arg_2);
uint32_t __stdcall Point_CellCornerTowardPoint_43dcc0(uint32_t arg_1, uint32_t arg_2);
uint32_t Anim_TriangleWavePercent(void);
void __fastcall MousePoint_ClampDelta_43f270(int16_t arg_1, int16_t arg_2);
uint64_t __fastcall GetFireRangeAndAngle_445fe0(struct Weapon *arg_1, void *arg_2, int32_t arg_3, struct ObjHead *arg_4);
void ArmySub124_SyncField68From6cOrClearField70_447940(void);
void __fastcall Obj4490d0_ApplyRecordAndSend_4495c0(struct Obj4490d0 *arg_1, struct MapObject *arg_2, int32_t arg_3);
uint32_t __fastcall Army_SendMsgType0x19ForSlot_4496b0(struct Obj4490d0 *arg_1, int32_t arg_2, uint32_t arg_3);
uint32_t __fastcall ObjHead_44af10(struct ObjHead *arg_1, uint32_t arg_2);
void __fastcall Rect_AppendRandomizedOctant_44d280(void *arg_1, int32_t arg_2, uint32_t arg_3);
void __fastcall RecArray698d70_AddType2Rec(uint32_t x, uint32_t y, int32_t direction, int32_t slot_kind, uint32_t arg5);
int32_t __fastcall RecType2_Update(uint32_t arg_1, struct PoolNode *arg_2, void *arg_3);
uint32_t Game_HandleEscapeKey(void);
void __fastcall NullState_Enter(int prev_state);
void __fastcall NullState_Leave(int next_state);
void NullState_Frame(void);
void __fastcall InitState_Enter(int prev_state);
void __fastcall InitState_Leave(int next_state);
void InitState_Frame(void);
void __fastcall InitPlayState_Enter(int prev_state);
void __fastcall InitPlayState_Leave(int next_state);
void InitPlayState_Frame(void);
void __fastcall PlayState_Enter(int prev_state);
void __fastcall PlayState_Leave(int next_state);
void PlayState_Frame(void);
}

#endif
