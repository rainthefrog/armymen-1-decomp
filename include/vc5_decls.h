#ifndef AM_VC5_DECLS_H
#define AM_VC5_DECLS_H

struct ActionState;
struct AiDefaultLeafRecord;
struct AiDefaultRecord;
struct AiDefaultSubRecord;
struct AiKeyEntry;
struct AnimationSequenceTable;
struct __single_inheritance App;
struct Army;
struct ArmyItem;
struct AudioListDialog;
struct AudioPreviewDialog;
struct AudioWave;
struct BitmapCacheEntry;
struct Bounds;
struct CArchive;
struct __single_inheritance CCmdUI;
struct CFileFind;
struct CMainFrame;
struct __single_inheritance CObArray;
struct __single_inheritance CObject;
struct __single_inheritance CSpriteCatalog;
struct CSpriteSequence;
struct CampaignDescriptor;
struct CatalogSlotTable;
struct CellByteMap;
struct CellGrid;
struct CellMask;
struct CompoundEvent;
struct Control;
struct ControlDescriptor;
struct ConvertedBitmap;
struct DamageableObject;
struct Dashboard;
struct DashboardEntry;
struct DashboardImageBinding;
struct DashboardImageRecord;
struct DashboardInitRecord;
struct DelayedEventNode;
struct DialogWindow;
struct DisplayMode;
struct DrawBounds;
struct DriveManager;
struct DriveNode;
struct DwordArray;
struct EffectPool;
struct EffectSlot;
struct Entry46b0e0;
struct FileStream;
struct FootprintMask;
struct __single_inheritance Game;
struct GameWnd;
struct GridObject;
struct HBITMAP__;
struct HDC__;
struct HitRegion;
struct IDirectDrawSurface;
struct IDirectSoundBuffer;
struct Image;
struct ImpactEffectSpec;
struct IndexedBitmap;
struct IndexedBitmapHeader;
struct JoinDialog;
struct KeyDispatchEntry;
struct LabelDescriptor;
struct MapObject;
struct MapPreview;
struct MapView;
struct Message425330;
struct MissionProgressRecord;
struct MoviePaletteProvider;
struct __single_inheritance MoviePlayer;
struct MusicChannel;
struct NetConnection;
struct NetPlayerRecord;
struct NetQueue;
struct NetQueueNode;
struct NetworkRoleDialog;
struct NodeReference;
struct Obj4b4188;
struct __single_inheritance ObjUntyped;
struct ObjectAnimation;
struct ObjectHeader;
struct ObjectMessage;
struct ObjectSpriteImage;
struct PadList;
struct PalettePair;
struct PathFollower;
struct PathLine;
struct PathResult;
struct PlayerControlMessage;
struct Point16;
struct PositionPair;
struct PotentialTargetScoreObject;
struct Projectile;
struct ProviderDialog;
struct Record404e70Rect;
struct RemainsSlot;
struct Sarge;
struct SavedObjectRecord;
struct ScenarioArmy;
struct ScenarioProgressRecord;
struct Screen;
struct ScreenDescriptor;
struct ScreenReturnContext;
struct ScreenTransition;
struct ScriptAction;
struct ScriptAnimator;
struct ScriptPad;
struct ScriptToken;
struct __single_inheritance ScrollTextWidgetView;
struct SightedObject;
struct SignedPoint;
struct SlotTable;
struct __single_inheritance Sprite;
struct SpriteDrawEntry;
struct SpriteSlot;
struct SpriteSortNode;
struct StateName;
struct StateNameCount;
struct SwitchCase;
struct TargetNode;
struct TargetOwner;
struct ThresholdObject;
struct Trooper;
struct Vehicle;
struct VoiceChannel;
struct Weapon;
struct Widget;
struct WidgetBoxRecord;
struct WidgetContentRecord;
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
    void Free(void); \
    uint32_t SetSpritePosition(uint32_t xy); \
    void ProcessSpriteOverlaps(void); \
    uint32_t GetSpritePosition(void);

#define AM_METHODS_AiDefaultLeafRecord \
    uint32_t SetField0To5SaveAsfUnlessGameField94(void);

#define AM_METHODS_AnimationSequenceTable \
    void CommandList_Check(void); \
    uint32_t SequenceTable_ClearEntries(void);

#define AM_METHODS_App \
    uint32_t CWinApp_Destruct(void); \
    uint32_t App_Destroy(void); \
    uint32_t App_RunMessageLoop(void); \
    uint32_t App_InitInstance(void); \
    uint32_t App_Construct(void);

#define AM_METHODS_Army \
    void ReleaseItems(void);

#define AM_METHODS_ArmyItem \
    uint32_t Object_HasPendingOrder(void); \
    uint32_t SetAlert(void); \
    uint32_t ClearAlert(void); \
    uint32_t GetPackedId(void); \
    uint32_t ClearTrooperTargets(void); \
    int32_t GetMaxWeaponRange(void); \
    void Release(void); \
    void CompleteArrivalEvent(void); \
    uint32_t IsTargetInRange(void); \
    uint32_t Deactivate(void); \
    void SyncPosition(void); \
    uint32_t Object_AimAtLinkedTarget(void); \
    uint32_t ReturnToRoster(void); \
    void RequestOrderWaypoint(void); \
    uint32_t GetAttackDestination(void); \
    uint32_t GetDefenseDestination(void); \
    uint32_t FindFarthestFreeCellCenter(void); \
    int32_t RefreshOrderTargetPosition(void); \
    uint32_t Map_VisitCellsInWeaponRange(void); \
    uint32_t AdjustReservedPosition(uint32_t pos); \
    uint32_t Net_ApplyVehicleDamage(void); \
    uint32_t GetName(void); \
    uint32_t Object_FormatDescription(void); \
    uint32_t FindTrooperPlacement(uint32_t pos); \
    uint32_t BacktrackBlockedTarget(uint32_t target_pos); \
    uint32_t ResetFollowTargets(uint32_t target); \
    void Map_ListArmyItemCells(void); \
    void Net_QueueArmyDeploy(void); \
    void Net_QueueTrooperDeltas(void); \
    void UpdateTroopersActions(void); \
    void UpdateTroopersCombatMode(void);

#define AM_METHODS_AudioListDialog \
    uint32_t AudioPreviewDialog_ShowSfx(void);

#define AM_METHODS_AudioPreviewDialog \
    uint32_t InitSoundList(void);

#define AM_METHODS_CArchive \
    uint32_t lib_CArchive_ReadCount(void); \
    void lib_CArchive_WriteCount(uint32_t); \
    void lib_CArchive_ctor(void *, uint32_t, int32_t, void *); \
    void lib_CArchive_dtor(void); \
    struct CArchive * Archive_ReadDword(uint32_t *out);

#define AM_METHODS_CFileFind \
    struct CFileFind * lib_CFileFind_CFileFind(void); \
    void fn(void);

#define AM_METHODS_CMainFrame \
    void VtableStub_NopSlot0c(void); \
    uint32_t CMainFrame_EnterFullscreen(void); \
    uint32_t CMainFrame_SetCharCallback(uint32_t arg_2); \
    uint32_t CMainFrame_ToggleRecordsMarked(void); \
    uint32_t Timing_CalculateSampleFrequency(void); \
    uint32_t Display_LeaveGdi(void); \
    uint32_t KeyBinding_DispatchKey(const struct KeyDispatchEntry *rec, uint32_t value, uint32_t arg); \
    void Game_PreparePlay(void); \
    void CMainFrame_OnChar(uint32_t ch, uint32_t rep, uint32_t flags); \
    void CMainFrame_OnKeyUp(uint32_t key, uint32_t repeat, uint32_t flags); \
    uint32_t CMainFrame_SetKeyUpTables(uint32_t key_up_tables); \
    uint32_t CMainFrame_Construct(void); \
    uint32_t CMainFrame_CreateWindow(CString *title); \
    void Display_ReleaseSurfaces(void); \
    uint32_t CMainFrame_OnKeyDown(uint32_t arg1, uint32_t arg2, uint32_t arg3); \
    void CMainFrame_OnLButtonDown(uint32_t flags, int32_t x, int32_t y); \
    uint32_t Display_Init(void); \
    uint32_t CMainFrame_DispatchWindowMessage(uint32_t message, uint32_t wParam, int32_t lParam); \
    uint32_t CMainFrame_ShowGdiSurface(void); \
    struct tagRECT * CMainFrame_CenterWindowAndCursor(struct tagRECT *out_rect);

#define AM_METHODS_CObArray \
    void Destruct(void); \
    void CatalogObjectArray_ForwardDestruction(void);

#define AM_METHODS_CSpriteCatalog \
    uint32_t CSpriteCatalog_DeleteScalar(uint8_t arg_2); \
    void SpriteCatalog_Release(void); \
    uint32_t SpriteCatalog_ClearSequences(void); \
    uint32_t CSpriteCatalog_Construct(void); \
    uint32_t SpriteCatalog_SetFlags(uint32_t new_flags); \
    uint32_t CSpriteCatalog_ReadImages(struct CArchive *ar); \
    uint32_t CSpriteCatalog_BuildSlots(struct CatalogSlotTable *table); \
    void CSpriteCatalog_Destroy(void); \
    uint32_t CSpriteCatalog_ReadArchive(struct CArchive *ar); \
    void CSpriteCatalog_ReleaseSlots(void);

#define AM_METHODS_CSpriteSequence \
    uint32_t CSpriteSequence_DeleteScalar(uint8_t arg_2); \
    struct CSpriteSequence * CSpriteSequence_Construct(void); \
    uint32_t CSpriteSequence_Destroy(void); \
    void CSpriteSequence_ReadArchive(struct CArchive *archive);

#define AM_METHODS_CompoundEvent \
    uint32_t FormatParticipants(void);

#define AM_METHODS_Control \
    int32_t Player_ValidateEnteredName(void); \
    uint32_t Screen_ResetOtherEntries(void); \
    uint32_t Screen_ResetOtherEntriesAndReturnGroup(void); \
    uint32_t Destroy(void); \
    uint32_t GetState(void); \
    int32_t GetStateBounds(void); \
    uint32_t Input_ToggleJoystick(void); \
    uint32_t AudioMenu_ToggleSfxTest(void); \
    uint32_t Lobby_SelectRule(void); \
    uint32_t BootCamp_StartMission(void); \
    uint32_t Mission_StartSelectedMap(void); \
    uint32_t AudioMenu_SfxVolumeUp(void); \
    uint32_t AudioMenu_VoiceVolumeUp(void); \
    uint32_t GetBackgroundColorIndex(void); \
    uint32_t GetSelectionKey(void); \
    uint32_t Audio_DisableSfx(void); \
    uint32_t AudioMenu_SfxVolumeDown(void); \
    uint32_t AudioMenu_MusicVolumeDown(void); \
    uint32_t AudioMenu_MusicVolumeUp(void); \
    uint32_t AudioMenu_VoiceVolumeDown(void); \
    void Redraw(void); \
    uint32_t Control_DrawText(void); \
    uint32_t Audio_MuteFindCdromOpen(void); \
    uint32_t AudioMenu_VoiceOn(void); \
    uint32_t Lobby_SelectArmy(void); \
    uint32_t Lobby_ScrollRulesUp(void); \
    uint32_t Lobby_ScrollRulesDown(void); \
    uint32_t ReleaseChild(void); \
    uint32_t Unregister(void);

#define AM_METHODS_Dashboard \
    uint32_t DrawToBackSurface(void); \
    uint32_t DrawToPrimarySurface(void);

#define AM_METHODS_DashboardEntry \
    uint32_t DashboardWidget_DrawToPrimarySurface(void); \
    void DashboardWidget_DrawToBackSurface(void);

#define AM_METHODS_DialogWindow \
    uint32_t NetworkRoleDialog_RedrawOnMove(uint32_t a2, uint32_t a3);

#define AM_METHODS_DisplayMode \
    uint32_t Display_Flip_Entry(void); \
    void Display_SetFullscreen(int32_t value); \
    uint32_t Display_PresentBackSurface(void);

#define AM_METHODS_DriveManager \
    uint32_t ResetAndChangeDirectory(uint32_t a2); \
    uint32_t RemovePath(const char *path); \
    uint32_t Destroy(void); \
    uint32_t SearchDirectories(struct DriveNode *search); \
    struct DriveManager * Construct(const char *target); \
    uint32_t ResolvePath(uint32_t a2); \
    struct DriveNode * FindPathNode(const char *path); \
    uint32_t DriveNode_ProbeDirectory(CString *directory, struct DriveNode *search); \
    int32_t ChangeDirectory(uint32_t a2); \
    uint32_t FindCdrom(char *target);

#define AM_METHODS_DriveNode \
    void Destroy(void);

#define AM_METHODS_DwordArray \
    void Serialize(struct CArchive *ar); \
    void Destroy(void);

#define AM_METHODS_EffectPool \
    void Compact(void); \
    void Free(void); \
    struct EffectSlot * Append(void); \
    void Update(void);

#define AM_METHODS_FileStream \
    uint32_t Wave_CheckRiffHeader(void);

#define AM_METHODS_Game \
    uint32_t SetFlags(uint32_t bits); \
    uint32_t ClearFlags(uint32_t bits); \
    uint32_t GetFlags(void); \
    int GetState(void); \
    int GetPreviousState(void); \
    int GetSubstate(void); \
    int GetPreviousSubstate(void); \
    void RunFocusedFrame(void); \
    void RunInputHandler(void); \
    void AdvanceCountdown(void); \
    intptr_t CallHandler0c(void); \
    void SetState(int state); \
    void SetSubstate(int sub_state); \
    struct Game * Construct(void); \
    void Destroy(void); \
    void ToggleMusic(void); \
    void ToggleVoice(void); \
    void Nop1(void); \
    uint32_t ToggleSfx(void); \
    uint32_t Screen_ReturnToSubstate(void); \
    uint32_t Campaign_SelectAndOpenMissions(void); \
    int NullState_Handler0c(void); \
    void NullState_Handler14(void); \
    int InitState_Handler0c(void); \
    void InitState_Handler14(void); \
    int InitPlayState_Handler0c(void); \
    void InitPlayState_Handler14(void); \
    int PlayState_LoadAssets(void); \
    void PlayState_HandleInput(void);

#define AM_METHODS_Image \
    void Release(void); \
    void ObjectArchive_ReleaseImage(void);

#define AM_METHODS_JoinDialog \
    uint32_t Cancel(void);

#define AM_METHODS_MapObject \
    void ClearPositionAndGrid(void); \
    uint32_t Net_QueueTargetMessage(void); \
    void Object_ClearPointXLowByte(void); \
    int32_t Script_RegisterNamedItem(void); \
    uint32_t ClearPosition(void); \
    void DamageSelectorGroup(void);

#define AM_METHODS_MapPreview \
    int32_t Lobby_ValidateMap(void);

#define AM_METHODS_MapView \
    uint32_t UpdateMarkers(void); \
    uint32_t BlitToPrimary(void); \
    long double UnprojectY(float value); \
    long double ProjectY(float value); \
    long double ProjectX(float value); \
    uint32_t Draw(void); \
    long double UnprojectX(float screen_x); \
    uint32_t MapView_LoadImage(void); \
    uint32_t ReleaseImage(void);

#define AM_METHODS_Message425330 \
    void Net_AppendBatchMessage(void);

#define AM_METHODS_MoviePlayer \
    uint32_t Movie_UploadPalette(struct MoviePaletteProvider *palette_provider); \
    void Movie_DrawFrame(uint32_t dst_surface); \
    uint32_t Movie_CreatePlayer(char *path, uint32_t width, uint32_t height, uint32_t flag); \
    uint32_t Movie_ReleasePlayback(void); \
    uint32_t Movie_StartPlayback(uint32_t unused); \
    uint32_t Movie_StepWhenReady(void); \
    void Movie_BlitCenteredFrame(struct IDirectDrawSurface *dst_surface); \
    void Movie_SetVolume(uint32_t volume);

#define AM_METHODS_NetConnection \
    int32_t Net_RefreshSessionDescriptor(void); \
    uint32_t Net_ResetPacketStats(void); \
    int32_t Net_CreatePlayerAndRegister(uint32_t arg_2, int32_t arg_3, uint32_t arg_4, uint32_t arg_5); \
    uint32_t Net_EnumerateSessions(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5); \
    uint32_t Net_GetSlotArmy(int32_t arg_2); \
    uint32_t Net_FindArmySlot(int32_t arg_2); \
    uint32_t Net_GetSlotPlayerId(int32_t arg_2); \
    uint32_t Net_FindArmyByPlayerId(int32_t arg_2); \
    uint32_t Net_SampleSendRate(void); \
    uint32_t Net_MarkSlotOccupied(int32_t arg_2); \
    uint32_t Net_DisconnectPlayer(int32_t arg_2); \
    uint32_t Net_AreAllPlayersUnready(void); \
    uint32_t Registry_WriteRecord(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4); \
    int32_t Net_ReceiveTrackedPacket(void *from, uint32_t to, uint32_t flags, void *data, void *size); \
    uint32_t Net_ConnectFromLobby(void); \
    uint32_t Net_DispatchReceivedEvent(void); \
    uint32_t Net_SampleReceiveRate(void); \
    uint32_t Net_GetPlayerSlotOccupancy(int32_t idx); \
    uint32_t Net_ClearSlotOccupancy(int32_t index); \
    uint32_t Net_EnumerateConnections(uint32_t unused_arg_2, uint32_t connection_callback, uint32_t callback_context, uint32_t enum_flags); \
    uint32_t Net_ResetConnection(void); \
    uint32_t Net_ReadSlotArmy(int32_t slot_index); \
    uint32_t Net_SwapSlotArmies(uint32_t player_id, int32_t army); \
    int32_t Net_GetSlotOccupancy(int32_t idx); \
    uint32_t Net_GetRegistryKey(void); \
    uint32_t Net_HaveAllPlayersAcknowledgedRule(void); \
    uint32_t MapObject_NotifyAndStartExplosion(void); \
    uint32_t Net_ReleaseLobbyConnection(void); \
    void * Net_CreateDirectPlay(int32_t provider_address); \
    uint32_t Net_DestroyLocalPlayer(void); \
    uint32_t Net_HasDirectPlay(void); \
    uint32_t Net_SetSessionDescriptor(uint32_t a2, uint32_t a3); \
    int32_t Net_JoinSession(void *instance_guid); \
    uint32_t Net_GetSlotPlayerName(uint32_t a2, uint32_t a3, uint32_t a4); \
    uint32_t Net_SendTrackedPacket(uint32_t recipient_id, uint32_t send_flags, uint32_t packet_address, uint32_t packet_size); \
    uint32_t Registry_ReadValue(uint32_t a, uint32_t b, uint32_t c); \
    uint32_t Registry_WriteSetting(uint32_t a, uint32_t b, uint32_t c);

#define AM_METHODS_NetPlayerRecord \
    int32_t Net_AverageRoundTrip(void);

#define AM_METHODS_NetQueue \
    uint32_t GetHeadPriority(void); \
    int32_t GetCount(void); \
    struct NetQueueNode * PopHead(void); \
    uint32_t WalkNodes(void);

#define AM_METHODS_NetworkRoleDialog \
    uint32_t ApplyRoleChoice(void);

#define AM_METHODS_NodeReference \
    uint32_t MoveNode(void); \
    uint32_t GetNode(void);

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
    uint32_t lib_mfc_CListCtrl_GetItemText(uint32_t, uint32_t, uint32_t, uint32_t); \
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
    int32_t lib_mfc_CImageList_Create(int32_t, int32_t, uint32_t, int32_t, int32_t); \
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
    uint32_t lib_mfc_CToolTipCtrl_UpdateTipText(uint32_t, uint32_t, uint32_t); \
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
    uint32_t lib_mfc_CWnd_ModifyStyleEx(uint32_t, uint32_t, uint32_t); \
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
    uint32_t lib_mfc_CString_Release(void); \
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
    uint32_t lib_CDialog_Destruct(void); \
    uint32_t lib_mfc_CDialog_Create(char *, uint32_t); \
    uint32_t lib_mfc_CDialog_CreateIndirect(uint32_t, int32_t, uint32_t, uint32_t); \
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
    uint8_t lib_mfc_CWnd_CreateEx(uint32_t, char *, char *, uint32_t, int32_t, int32_t, int32_t, int32_t, void *, void *, void *); \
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
    uint16_t lib_mfc_CWnd_ExecuteDlgInit(void *); \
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
    uint32_t lib_mfc_CDialogTemplate_GetFont(uint32_t, uint32_t); \
    uint32_t lib_mfc_CDialogTemplate_SetFont(char *, uint16_t); \
    uint32_t lib_mfc_CDialogTemplate_GetSizeInDialogUnits(void *); \
    uint32_t lib_mfc_CFile_GetStatus(void *); \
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
    uint32_t lib_mfc_CWinApp_SetRegistryKey(uint32_t); \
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
    uint32_t CMainFrame_InstallInputHandlers(void * arg_2); \
    uint32_t CMainFrame_GetWindowHandle(void); \
    uint32_t CDialog_OnCancel(void); \
    uint32_t Map_SetDebugModeAndEnableCellSearch(void); \
    struct Sarge * Army_GetSarge(void); \
    uint32_t Chat_EndTextEntry(void); \
    uint32_t Input_EndBindingCapture(void); \
    uint32_t Player_BeginNameEntry(void); \
    uint32_t Chat_BeginTextEntry(void); \
    uint32_t Input_BeginKeyboardBindingCapture(void); \
    uint32_t Input_BeginJoystickBindingCapture(void); \
    uint32_t Army_GetSlotMapping(void); \
    uint32_t Player_SetSelectedIndex(void); \
    void lib_CFile_ctor(void); \
    int32_t lib_CFile_Open_member(const char *, uint32_t, void *); \
    void lib_CFile_dtor(void); \
    void lib_ExceptionLink_ctor(void); \
    uint32_t lib_CDialog_OnOK(void); \
    uint32_t Mouse_DrainEvents(void); \
    uint32_t Map_LoadChunks(void); \
    uint32_t Cursor_SetSoftwareMode(void); \
    uint32_t Keywords_ResetAndLoadDefaults(void); \
    void Net_BroadcastReadyState(void); \
    uint32_t MapView_Destroy(void); \
    uint32_t App_ScalarDeletingDestructor(uint8_t a2); \
    uint32_t Dialog_DestroyBaseWindow(void); \
    uint32_t Audio_CloseArchive(void); \
    int32_t Audio_PrimeChain(void); \
    uint32_t Audio_StartChannel(void); \
    uint32_t Audio_StopSoundChain(void); \
    uint32_t Audio_SetSettingA(void); \
    uint32_t Audio_GetChannelVolume(void); \
    uint32_t Audio_SetSettingB(void); \
    uint32_t Audio_AddOpenArchive(void); \
    uint32_t Audio_FindActiveSoundByHandle(void); \
    uint32_t Audio_FindActiveSoundBySoundId(void); \
    uint32_t Audio_RemoveActiveSound(void); \
    void * Audio_GetSoundName(void); \
    int32_t Audio_DistanceVolumePercent(void); \
    uint32_t Audio_ObjectVolumePercent(void); \
    uint32_t Audio_PlayNewSoundFlags(uint32_t arg_2); \
    uint32_t Audio_ReleaseSoundIfValid(void); \
    uint32_t Audio_SetActiveSoundCount(void); \
    uint32_t Audio_SetSoundTableIndex(void); \
    uint32_t Audio_CompactActiveSounds(void); \
    uint32_t Point_SubtractViewportOrigin(void); \
    uint32_t CMainFrame_Allocate(void); \
    uint32_t CMainFrame_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t CMainFrame_Destroy(void); \
    uint32_t CMainFrame_ApplyLayout(void); \
    uint32_t Display_UpdateWindowLayout(void); \
    uint32_t CMainFrame_GetColorDepth(void); \
    uint32_t CMainFrame_SetColorDepth(uint32_t arg_2); \
    uint32_t Game_Shutdown(void); \
    uint32_t CMainFrame_ResumePresentation(void); \
    uint32_t CMainFrame_SetKeyDownTables(uint32_t a2); \
    uint32_t CMainFrame_SetKeyCallback(uint32_t arg_2); \
    uint32_t CMainFrame_OnLButtonUp(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4); \
    uint32_t CMainFrame_OnRButtonDown(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4); \
    uint32_t CMainFrame_OnRButtonUp(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4); \
    uint32_t CMainFrame_OnMouseMove(uint32_t arg_2, uint32_t arg_3, uint32_t arg_4); \
    void * Object_DeleteScalar(uint8_t arg_2); \
    uint32_t CMainFrame_OnClose(void); \
    uint32_t Dialog_DestroyLobbySetup(void); \
    int32_t Dialog_RunConnectionLoop(void); \
    uint32_t Dialog_DestroyConnection(void); \
    uint32_t DialogDerived_409730_Destructor(void); \
    uint32_t DialogDerived_409840_Destructor(void); \
    uint32_t CMainFrame_OnTimer(int32_t arg_2); \
    uint32_t Menu_DeleteScalar(uint8_t arg_2); \
    uint32_t Menu_Destroy(void); \
    uint32_t Army_FreeObjectList(void); \
    uint32_t Map_IsCellObjectByteBelow(int32_t arg_2); \
    int32_t Map_ReplaceScriptText(void); \
    int32_t Map_ReplaceObjectScriptText(void); \
    uint32_t Grid_ContainsPointInInnerBounds(void); \
    uint32_t File_ComputeXorChecksum(void); \
    uint32_t File_ChecksumTextVariant(void); \
    uint32_t DirectDraw_GetErrorMessage(void); \
    char * DirectSound_GetErrorMessage(void); \
    char * DirectInput_GetErrorMessage(void); \
    uint32_t Sfx_Init(void); \
    uint32_t Sfx_OpenArchive(void); \
    uint32_t Sfx_StopBySoundId(void); \
    uint32_t Sfx_Stop(void); \
    uint32_t Sfx_CloseArchive(void); \
    int32_t Sfx_GetFrequencyBySoundId(void); \
    int32_t Sfx_GetVolumeBySoundId(void); \
    int32_t Sfx_GetPanBySoundId(void); \
    uint32_t Sfx_HasWave(void); \
    uint32_t Sfx_IsPlaying(void); \
    uint32_t Sfx_SetStartAudible(void); \
    uint32_t Sfx_SetCategoryVolume(void); \
    uint32_t Wave_SlotLoaded(void); \
    int32_t Archive_GetPath(void); \
    uint32_t Archive_Close(void); \
    uint32_t Music_Init(void); \
    uint32_t Music_Stop(void); \
    uint32_t Music_StopAndClearLoopBySoundId(void); \
    int32_t Music_Free(void); \
    uint32_t Music_CloseArchive(void); \
    int32_t Music_GetFrequencyBySoundId(void); \
    int32_t Music_GetVolumeBySoundId(void); \
    int32_t Music_GetPanBySoundId(void); \
    int32_t Music_Find(void); \
    uint32_t Music_HasTimer(void); \
    int32_t Music_GetChainNextBySoundId(void); \
    uint32_t Music_SetSetting(void); \
    uint32_t Music_FreeAndRemove(void); \
    uint32_t Music_Service(void); \
    uint32_t Music_GetFlags(void); \
    uint32_t Audio_SetMusicStartAudible(void); \
    int32_t Gdi_DeleteObjectIfPresent(void); \
    uint32_t Sprite_ReleaseChainHead(void); \
    void SequenceTable_ForwardCommandValidation(void); \
    uint32_t Vehicle_Free(void); \
    uint32_t Map_GetCellWithRequiredFlag(void); \
    uint32_t Army_GetSlotRemap(void); \
    uint32_t Progress_SetMissionStateThreeAndSave(void); \
    uint32_t Progress_SelectCampaignById(void); \
    uint32_t Progress_SelectScenarioById(void); \
    uint32_t Progress_SelectMissionById(void); \
    uint32_t Army_GetSargeVehicle(void); \
    int32_t PlayerTable4f91c4_SumField24ExceptIndex(void); \
    int32_t Army_SumKillsByAttacker(void); \
    int32_t Army_SumKillsOfOtherArmies(void); \
    int32_t Army_FindNextActive(void); \
    uint32_t Army_IsLocallyControlled(void); \
    uint32_t Map_AcceptCellWithoutHits(void); \
    int32_t ArmyItem_GetTrooperSlotCount(void); \
    uint32_t Army_FindNextSelectableItem(void); \
    uint32_t ArmyItem_UnlinkTargetNode(void); \
    uint32_t Object_FindFreeOffsetPosition(void); \
    uint32_t Map_RecordFarthestFreeCell(void); \
    uint32_t MapObject_CheckWeaponAndSendFire(void); \
    uint32_t Object_IsSightedByOtherArmy(void); \
    uint32_t Map_VisitObjectCell(void); \
    uint32_t Map_VisitCellInWeaponRange(void); \
    int32_t Armies_FindSargeHoldingItem(void); \
    uint32_t Army_DropSlotItemsAndRelease(void); \
    uint32_t ObjectId_ClearPendingOrder(void); \
    uint32_t ObjectId_FindArmyItem(void); \
    uint32_t Event_ClearMapObjectPosition(void); \
    uint32_t Object_IsBoardableType(void); \
    uint32_t Joystick_SubtractBaseline(void); \
    uint32_t Joystick_GetInputLabel(void); \
    uint32_t Joystick_ReadState(void); \
    uint32_t Cursor_RestoreOverlappingBackground(void); \
    uint32_t Cursor_SetSystemVisibility(void); \
    uint32_t DriveManager_WalkDriveList(void); \
    uint32_t Scenario_FreeArmyDeployments(void); \
    uint32_t Keyword_VIS_RANGE(void); \
    uint32_t Keyword_TROOPER_TURN_RATE(void); \
    uint32_t Keyword_TROOPER_POSE_RATE(void); \
    uint32_t Keyword_ATTACK_HUNT_RADIUS(void); \
    uint32_t Unit_SelectRecord(void); \
    uint32_t Weapon_SelectSingleRecord(void); \
    uint32_t Keyword_SelectRecordMode1(void); \
    uint32_t Keyword_SelectRecordMode2(void); \
    uint32_t Keyword_CAPACITY(void); \
    uint32_t Keyword_AMMO(void); \
    uint32_t ObjectDefinition_ReadVariant(void); \
    uint32_t Keyword_UNIT_POWER(void); \
    uint32_t Text_ReadInteger(void); \
    uint32_t Text_IsDigitOrSign(void); \
    uint32_t Text_IsSeparatorOrEnd(void); \
    uint32_t Text_SkipLeadingSeparators(void); \
    int32_t Campaign_HasId(void); \
    uint32_t NodeList_RefreshFlaggedNodes(void); \
    uint32_t NodeList_UnlinkOwner(void); \
    uint32_t Object_GetTargetNodeTarget(void); \
    uint32_t Template_GetType2Entry(void); \
    void * Template_GetTrooperComposition(void); \
    void * Template_GetVehicleEntry(void); \
    void * Template_GetWeaponEntry(void); \
    uint32_t Template_GetWeaponRecord(void); \
    uint32_t Template_GetTrooperCompositionRecord(void); \
    uint32_t Template_GetVehicleRecord(void); \
    uint32_t PlayState_SelectOutcomeState(void); \
    uint32_t Script_DispatchArmyVictory(void); \
    uint32_t Lobby_HandleSessionStart(void); \
    uint32_t Net_SendRuleResponse(void); \
    uint32_t Net_RequestArmySlot(void); \
    uint32_t Net_ApplySendSettings(void); \
    uint32_t Net_UpdatePacketLimits(void); \
    uint32_t Net_GetSlotCount(void); \
    uint32_t Net_FindPlayerIdByArmy(int32_t arg_2); \
    uint32_t Net_GetPlayerLabel(uint32_t arg_2); \
    uint32_t Net_CalculateSendFrequency(void); \
    uint32_t Lobby_SetVariantSource(uint32_t arg_2); \
    uint32_t Lobby_GetVariantSource(void); \
    uint32_t Display_ReturnModeAddress(void); \
    uint32_t Display_PageLockBackSurface(void); \
    int32_t ObjectId_GetTypeIndex(void); \
    uint32_t Object_GetCellNodeLinkedRecord(void); \
    uint32_t Object_GetWeaponRange(void); \
    int32_t ObjectId_CountArmyItemsAndVehicles(void); \
    int32_t ObjectId_GetFirstVehicleNumber(void); \
    int32_t Vehicle_GetRequestedSpeed(void); \
    uint32_t Army_GetRecordField74ById(void); \
    uint32_t WeaponTypes_GetEntry(void); \
    uint32_t Item_FormatIndexedName(void); \
    uint32_t CatalogObjectArray_DeleteScalar(uint8_t arg_2); \
    uint32_t DwordTable_InitIdentity(void * arg_2); \
    uint32_t CSpriteCatalog_ReleaseImages(void); \
    uint32_t SequencePointerArray_DeleteScalar(uint8_t arg_2); \
    uint32_t DwordArray_DeleteScalar(uint8_t arg_2); \
    uint32_t Vehicle_UpdateRouter(void); \
    uint32_t Sarge_UpdateAIIfAlive(void); \
    uint32_t Map_GetClearPlacementCell(void); \
    uint32_t Map_HasBlockedPlacementNeighbor(void); \
    uint32_t MapObject_RelocateToClearCell(void); \
    uint32_t Map_IsCellBlocked(void); \
    uint32_t Grid_IsCellInEdgeMargin(void); \
    uint32_t Map_SetClearanceBits(void); \
    int32_t Map_CountLeftSteps(void); \
    int32_t Map_CountRightSteps(void); \
    int32_t Map_CountDownSteps(void); \
    int32_t Map_CountUpSteps(void); \
    int32_t Map_CountUpLeftSteps(void); \
    int32_t Map_CountUpRightSteps(void); \
    int32_t Map_CountDownLeftSteps(void); \
    int32_t Map_CountDownRightSteps(void); \
    uint32_t Grid_GetUnblockedCell(void); \
    uint32_t Grid_IsCellInMargin(void); \
    uint32_t Map_RefreshNeighborSlotMasks(void); \
    uint32_t Map_RefreshCellSlotMask(void); \
    uint32_t Flag_GetBitIndex(void); \
    uint32_t Grid_FreeCells(void); \
    uint32_t Grid_HasPointHit(void); \
    uint32_t Map_GetCellWithDirectionFlag(void); \
    uint32_t Vehicle_AllocateRouter(void); \
    uint32_t Vehicle_IsTargetInRange(void); \
    uint32_t Sarge_IsTargetInRange(void); \
    uint32_t Sarge_FindNearbyMapObject(void); \
    uint32_t Grid_ProcessCellDamageEffects(void); \
    int32_t Hex_DecodeDigit(void); \
    uint32_t NetQueue_Init(void); \
    uint32_t NetQueue_RecycleNodes(void); \
    uint32_t NetQueue_CloseMutex(void); \
    uint32_t Net_HandleSendBlockPacket(void); \
    uint32_t Net_ComputePacketChecksum(void); \
    uint32_t Net_ShowResourceError(void); \
    uint32_t Net_InitPlayerSlot(void); \
    uint32_t Net_RegisterPlayer(void); \
    uint32_t Net_GetPlayerSlotBit(void); \
    uint32_t Net_GetPlayerResendMask(void); \
    int32_t Net_GetPlayerRoundTrip(void); \
    uint32_t Net_QueueVehicleUpdate(void); \
    uint32_t Net_QueueVehicleDeploy(void); \
    uint32_t Net_QueueVehicleFire(void); \
    uint32_t Net_DispatchVehicleMessage(void); \
    uint32_t Net_ApplyVehicleUpdate(void); \
    uint32_t Net_ApplyVehicleFire(void); \
    uint32_t Net_ApplyVehicleUnlink(void); \
    uint32_t Net_ApplyVehicleDeploy(void); \
    uint32_t Projectile_FreeSprite(void); \
    uint32_t Army_UpdateProjectiles(void); \
    uint32_t Net_QueueTrooperSound(void); \
    uint32_t Net_QueueTrooperRemoval(void); \
    uint32_t Net_QueueMapObjectClear(void); \
    uint32_t Net_QueueMapObjectPosition(void); \
    uint32_t PathFollower_ResetPoint(void); \
    uint32_t PathFollower_PopWaypoint(uint32_t arg_2); \
    uint32_t PathFollower_MarkArrival(void); \
    uint32_t PathFollower_ReplaceTarget(uint32_t arg_2); \
    uint32_t Map_FindObjectById(void); \
    uint32_t NetMessage_FindRecordAndDispatch(void); \
    uint32_t BackSurface_FillBlackRect(void); \
    uint32_t MapView_ClearArmyMarkers(void); \
    uint32_t MapView_AddObjectMarker(void); \
    int32_t ActionState_Create(void); \
    uint32_t Object_ResolveUnitId(void); \
    uint32_t Unit_DispatchWeaponFire(void); \
    uint32_t ActionState_IsActionInRange(void); \
    uint32_t Action_GetHeight(void); \
    uint32_t TargetNode_UnlinkAndFree(void); \
    int32_t ObjectNode_GetArmyIndex(void); \
    int32_t ObjectNode_GetArmyIndexUnchecked(void); \
    uint32_t TargetNode_GetOwnerPosition(void); \
    int32_t TargetNode_GetOwnerHeading(void); \
    uint32_t Node_GetLinkedRecord(void); \
    uint32_t Obj_GetField0cOfPtr10_OrZero(void); \
    uint32_t TargetNode_GetTarget(void); \
    uint32_t Object_GetRangeByField0x04(void); \
    uint32_t Map_DrawCellMarker(void); \
    uint32_t Grid_IsCellAtTraceThreshold(void); \
    uint32_t Point_AlignIfDistant(uint32_t a2, uint32_t a3); \
    uint32_t Trooper_UpdateAlertMode(void); \
    uint32_t Map_ScoreCombatCell(void); \
    uint32_t Cursor_GetUnitImageOffset(void); \
    int32_t Army_CollectSlotUnits(void); \
    int32_t Range_InterpolateAimDistance(void); \
    uint32_t Viewport_CenterAndUpdateUnitRect(void); \
    uint32_t PlayerControl_ToggleScroll(void); \
    uint32_t Army_AttackAtCursor(void); \
    uint32_t Army_DefendAtCursor(void); \
    uint32_t PlayerControl_SelectAttack(void); \
    uint32_t PlayerControl_SelectDefend(void); \
    uint32_t PlayerControl_QueueAirReconAtCursor(void); \
    uint32_t Input_HandleRightButtonDown(uint32_t arg_2, int32_t arg_3); \
    uint32_t Text_DrawTextWithBackground(void); \
    uint32_t Game_ClearContextIndex(void); \
    uint32_t Army_SelectUnitFromRow(int32_t arg_2); \
    uint32_t Army_SetSelectedUnit(void); \
    uint32_t Deployment_ExchangeUnitWithSlot(void); \
    uint32_t EntryBits_SetOrClearBit1(void); \
    uint32_t EntryBits_SetOrClearBit2(void); \
    uint32_t EntryBits_SetOrClearBit3(void); \
    uint32_t Briefing_ReplaceImage(void); \
    uint32_t Briefing_LoadCampaignImage(void); \
    uint32_t Briefing_LoadNetworkImage(void); \
    uint32_t Movie_SnapshotSelection(void); \
    uint32_t File_ReadWordOrZero(void); \
    uint32_t File_Exists(void); \
    int32_t ObjectArchive_FindSlot(void); \
    uint32_t Object_FreeWeapon(void); \
    uint32_t MapObject_NotifyRemoval(void); \
    int32_t Vehicle_GetWeaponCount(void); \
    uint32_t Vehicle_GetTypeName(void); \
    void * Unit_GetTypeName(void); \
    uint32_t Trooper_GetTypeName(void); \
    char * Weapon_GetTypeName(void); \
    uint32_t Army_DetachSargeAndFreeName(void); \
    uint32_t Map_GetClearVehicleExitCell(void); \
    int32_t Sarge_GetWeaponSlotCount(void); \
    int32_t Army_DecrementCounter_42e(void); \
    int32_t Army_DecrementField_42d(void); \
    int32_t Army_DecrementField_42f(void); \
    uint32_t Army_GetSargePosition(void); \
    uint32_t Item_GetSlotCategory(void); \
    uint32_t Sarge_Free(void); \
    uint32_t Army_SetSlotFlag(void); \
    uint32_t Army_ClearSlotFlag(void); \
    uint32_t Object_StoreAllArmySightings(void); \
    uint32_t Object_FreeName(void); \
    int32_t Object_GetAssociatedVehicle(void); \
    uint32_t Net_QueueArmyObjectRelease(void); \
    uint32_t Net_ApplyArmyObjectAction(void); \
    uint32_t Net_ApplyArmyObjectRelease(void); \
    void * Surface_EncodeTerminatedRuns(uint8_t arg_2, int32_t arg_3); \
    uint32_t Image_ReleaseSlot(void); \
    uint32_t SpritePool_CopySprite(void); \
    uint32_t RemainsPool_CopySprite(void); \
    int32_t Object_FindSprite(void); \
    uint32_t ProviderDialog_FilterScreenSaver(int32_t arg_2, int32_t arg_3, uint32_t arg_4); \
    uint32_t Dialog129_Construct(uint32_t arg_2); \
    uint32_t Dialog129_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t ProviderDialog_CloseAfterListCleanup(void); \
    uint32_t ProviderDialog_RedrawMainWindowOnMove(uint32_t arg_2, uint32_t arg_3); \
    uint32_t BaseInitDialog_FilterScreenSaver(int32_t arg_2, int32_t arg_3, uint32_t arg_4); \
    void * Dialog114_Construct(uint32_t arg_2); \
    uint32_t Dialog114_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t BaseInitDialog_Destroy(void); \
    uint32_t BaseInitDialog_Init(void); \
    uint32_t NetworkRoleDialog_FilterScreenSaver(int32_t arg_2, int32_t arg_3, uint32_t arg_4); \
    uint32_t Dialog108_Construct(uint32_t arg_2); \
    uint32_t Dialog108_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t NetworkRoleDialog_InitRoleChoice(void); \
    uint32_t NetworkRoleDialog_Close(void); \
    uint32_t NetworkRoleDialog_SelectHost(void); \
    uint32_t NetworkRoleDialog_SelectJoin(void); \
    uint32_t NetworkRoleDialog_RunSessionDialog(void); \
    uint32_t HostDialog_Destroy(void); \
    uint32_t JoinDialog_Destroy(void); \
    uint32_t HostDialog_FilterScreenSaver(int32_t arg_2, int32_t arg_3, uint32_t arg_4); \
    uint32_t Dialog131_Construct(uint32_t arg_2); \
    uint32_t Dialog131_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t HostDialog_LoadNames(void); \
    uint32_t HostDialog_Close(void); \
    uint32_t HostDialog_ReadPlayerName(void); \
    uint32_t HostDialog_ReadSessionName(void); \
    uint32_t HostDialog_RedrawOnMove(uint32_t arg_2, uint32_t arg_3); \
    uint32_t JoinDialog_FilterScreenSaver(int32_t arg_2, int32_t arg_3, uint32_t arg_4); \
    uint32_t Dialog130_Construct(uint32_t arg_2); \
    uint32_t Vtable4a15c0_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t JoinDialog_ResetConnectionAndClose(void); \
    uint32_t Dialog_RedrawOnMove(uint32_t arg_2, uint32_t arg_3); \
    uint32_t Vtable4a1698_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t AudioPreviewDialog_RestoreAudioAndAccept(void); \
    uint32_t AudioPreviewDialog_UpdateSelectedIndex(void); \
    uint32_t Font_CreateGdiFonts(void); \
    void * Vtable4a1770_Construct(uint32_t arg_2); \
    uint32_t Vtable4a1770_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t Vtable4a1770_Destructor(void); \
    uint32_t OnMove_451660(uint32_t arg_2, uint32_t arg_3); \
    void * Vtable4a1848_Construct(uint32_t arg_2); \
    uint32_t Vtable4a1848_ScalarDeletingDestructor(uint8_t arg_2); \
    uint32_t Vtable4a1848_Destructor(void); \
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
    uint32_t Window_Disable(void); \
    uint32_t Window_Enable(void); \
    int32_t Number_ParseNonnegativeInteger(void); \
    int32_t Number_ParseTenths(void); \
    int32_t Script_RegisterUnnamedItem(void); \
    int32_t Script_FindItemNumber(void); \
    uint32_t Script_GetItemByNumber(void); \
    uint32_t Token_IsInlineWhitespace(void); \
    uint32_t Token_IsDelimiter(void); \
    uint32_t Script_ParseWeaponType(void); \
    uint32_t Animator_GetLastDamageTriggerCount(void); \
    uint32_t Net_GetArmySlotStatus(void); \
    uint32_t Pad_GetName(void); \
    uint32_t Game_EnterStateWithPaletteAndAudio(uint32_t arg_2, uint32_t arg_3); \
    uint32_t Screen_UpdateHover(uint32_t arg_2, uint32_t arg_3); \
    uint32_t Resource_IsIntegerId(void); \
    uint32_t Widget_GetFlags(void); \
    int32_t Widget_GetOrigin(void); \
    int32_t Widget_GetText(void); \
    int32_t Widget_GetTextPosition(void); \
    int32_t Widget_GetBoxPayloadAddress(void); \
    uint32_t Widget_GetBoxPayload(void); \
    uint32_t Widget_Register(void); \
    uint32_t Widget_AppendSharedControls(void); \
    uint32_t Widget_CallOnChildren(void); \
    uint32_t Control_GetFlags(void); \
    uint32_t Widget_GetImage(void); \
    int32_t Control_GetText(void); \
    int32_t Control_GetOffset(void); \
    uint32_t Control_DispatchStateEvent(void); \
    uint32_t Control_NeedsRedraw(void); \
    uint32_t Control_ResetState(void); \
    uint32_t Screen_ClearHoverOutsideControl(void); \
    uint32_t Control_Register(void); \
    uint32_t Control_IsShared(void); \
    uint32_t SharedControl_GetIndex(void); \
    uint32_t Control_GetInputMode(void); \
    uint32_t Screen_SetActiveControl(void); \
    uint32_t Chat_HandleTextKey(void); \
    uint32_t Input_AssignJoystickBinding(void); \
    uint32_t Input_GetKeyName(void); \
    char * Color_GetName(void); \
    uint32_t PlayerControl_RequestAirRecon(void); \
    uint32_t Cursor_SaveColor(void); \
    uint32_t Mouse_SaveRightAction(void); \
    uint32_t PlayerControl_DispatchEscape(void); \
    int32_t Screen_DestroyChildrenAndFree(void); \
    uint32_t Game_GetRuleChecksum(void); \
    int32_t Screen_GetBoundsAddress(void); \
    int32_t Screen_GetYAddress(void); \
    uint32_t Screen_ReportMissingFile(uint32_t arg_2); \
    uint32_t Screen_OpenPlayerSetup(void); \
    uint32_t Input_SelectFirstBindingPreset(void); \
    uint32_t Input_SelectSecondBindingPreset(void); \
    uint32_t Input_SelectDefaultBindings(void); \
    uint32_t Screen_ReleaseTimedTitle(void); \
    uint32_t Screen_CreateCampaignSelect(void); \
    uint32_t Screen_ReleaseCampaignResources(void); \
    uint32_t Screen_CreateFromDescriptor4d12d8(void); \
    uint32_t Screen_CreateOptions(void); \
    uint32_t Screen_ReleaseAudioOptions(void); \
    uint32_t Screen_ReleaseCredits(void); \
    uint32_t Screen_ReleaseAndClear(void); \
    uint32_t Screen_RestorePlayDisplayAndInput(void); \
    uint32_t AudioMenu_ToggleMusicTest(void); \
    uint32_t AudioMenu_ToggleVoiceTest(void); \
    uint32_t Screen_DismissOutcome(void); \
    uint32_t Screen_CreateFirstKeyboardConfig(void); \
    uint32_t Screen_CreateSecondKeyboardConfig(void); \
    char * Input_FindPrimaryActionLabel(void); \
    char * Input_FindSecondaryActionLabel(void); \
    uint32_t Screen_CreateJoystickConfig(void); \
    uint32_t Player_DeleteStatsFiles(void); \
    void * Screen_GetStateName(void); \
    uint32_t Lobby_LeaveHostScreen(void); \
    uint32_t Lobby_InitClientScreen(void); \
    uint32_t Lobby_LeaveClientScreen(void); \
    uint32_t Lobby_Disconnect(void); \
    uint32_t Net_GetPlayerStatus(void); \
    uint32_t Lobby_ConsumeTextRedrawFlags(void); \
    uint32_t Lobby_DrawText(void); \
    uint32_t Lobby_ParseRuleFile(void); \
    uint32_t String_StripTrailingNewline(void); \
    uint32_t Voice_Init(void); \
    uint32_t Voice_Stop(void); \
    uint32_t Voice_StopAndClearLoopBySoundId(void); \
    uint32_t Voice_CloseArchive(void); \
    int32_t Voice_GetFrequencyBySoundId(void); \
    int32_t Voice_GetPanBySoundId(void); \
    int32_t Voice_FindBySoundId(void); \
    int32_t Voice_Find(void); \
    uint32_t Voice_HasTimer(void); \
    int32_t Voice_GetChainNextBySoundId(void); \
    uint32_t Voice_SetCategoryVolume(void); \
    uint32_t Voice_SetSetting(void); \
    uint32_t Voice_FreeAndRemove(void); \
    uint32_t Voice_Service(void); \
    uint32_t Audio_SetVoiceStartAudible(void); \
    uint32_t Stats_GetPlayerFirstTally(void); \
    uint32_t Stats_GetPlayerSecondTally(void); \
    uint32_t Stats_GetOtherPlayersFirstTally(void); \
    uint32_t Stats_GetOtherPlayersSecondTally(void); \
    uint32_t Stats_GetPlayerThirdTally(void); \
    uint32_t Stats_GetArmySlotStat(void); \
    uint32_t Stats_GetPlayerCombinedTotal(void); \
    uint32_t Stats_GetOtherArmySlotTotal(void); \
    int32_t Player_HasName(void); \
    uint32_t Player_ClearName(void); \
    uint32_t Object_WriteSaveChunks(void); \
    uint32_t Movie_SetActivePlayer(void); \
    uint32_t MaskedObjects_AppendFromVehicle(void); \
    int32_t Grid_GetHeightAtPoint(void); \
    void * ObjectId_Find(void); \
    struct ArmyItem * Army_GetItemById(void); \
    struct Sarge * Army_GetSargeByObjectId(void); \
    int32_t Weapon_GetMinRange(void); \
    int32_t Weapon_GetMaxRange(void); \
    int32_t Army_FindNextControlled(void); \
    uint32_t Audio_GetCategoryVolume(void); \
    long Surface_ReleaseBackDc(void); \
    int32_t ActionState_GetSequenceAction(void); \
    int32_t Progress_FindCampaignIndex(void); \
    void Audio_SetProgressSoundStopped(void); \
    void Audio_StartSoundForCode(void); \
    void Map_DecrementFootprintOccupancy(void); \
    int32_t Text_ReadToken(void); \
    void Keywords_LoadInput(void); \
    void MapObject_ClearArmyPositions(void); \
    int32_t DSBuffer_StopIfNonNull(void); \
    int32_t Map_JoinScriptFiles(void); \
    int32_t Math_WrapAngle(void); \
    int32_t Sfx_FindBySoundId(void); \
    uint32_t Map_IsTerrainBlockedWithoutFlags(void); \
    void Text_SetTransparentBackground(void); \
    uint32_t Army_SetDword1OfArmy0IfArgIs1(void); \
    uint32_t Army_SetDword2OfArmy0IfArgIs1(void); \
    uint32_t Army_SetDword3OfArmy0IfArgIs1(void); \
    uint32_t Net_CreateDirectPlayLobby(void *out); \
    int32_t Grid_CollectPointHits(void); \
    uint32_t PlayerControl_ConfirmCursorAction(void); \
    uint32_t Map_DrawBlockedPixels(void); \
    void Army_BindScenarioObjects(void); \
    uint32_t Net_ResetSession(void); \
    char * Errno_GetErrorMessage(void); \
    uint32_t Keyword_TROOPS(void); \
    uint32_t Keyword_COLLISION(void); \
    uint32_t Keyword_DAMAGE(void); \
    uint32_t Keyword_DRIFT(void); \
    uint32_t Army_InitSarge(void); \
    uint32_t Voice_FindText(void); \
    uint32_t Object_StorePotentialTargetScore(void); \
    uint32_t Lobby_InitHostScreen(void); \
    uint32_t ObjectArchive_Open(void); \
    uint32_t Screen_CreateCustomKeyboardConfig(void); \
    uint32_t Widget_NeedsRedraw(void); \
    uint32_t Map_ScoreRetreatCell(void); \
    uint32_t AudioPreviewDialog_StopSelectedSound(void); \
    uint32_t Viewport_CenterOverrideOnSprite(void); \
    uint32_t Unit_ReadName(void); \
    uint32_t Screen_CreateTimedTitle(void); \
    uint32_t Keyword_SCENARIO(void); \
    uint32_t Pad_UpdateObjectMembership(void); \
    uint32_t Sprites_CountAdditionalTrooperType(void); \
    int32_t Net_InitConnection(void); \
    uint32_t DamageRect_QueueUncoveredArea(void); \
    uint32_t SessionTree_InitImageList(void); \
    int32_t Audio_GetWaveSoundName(void); \
    uint32_t Music_StopBySoundId(void); \
    int32_t Army_FindNextObjectAtGameTime(void); \
    uint32_t Map_AcceptUnreservedCell(void); \
    uint32_t Army_DeployReservedRoster(void); \
    uint32_t ObjectId_WithdrawObject(void); \
    uint32_t Keyword_LAT(void); \
    uint32_t Keyword_MLA(void); \
    uint32_t Keyword_PERCENTAGE_DECREASE_RATE(void); \
    uint32_t Keyword_DAMAGE_DECREASE_RATE(void); \
    uint32_t Keyword_T_0_to_T_15(void); \
    uint32_t Keyword_ROCK_to_SITEMS(void); \
    uint32_t Text_FindSeparatorOrEnd(void); \
    uint32_t Net_BroadcastBatch(void); \
    uint32_t Net_RegisterEnumeratedPlayer(int32_t army_id, uint32_t arg2, int32_t msg_arg, uint32_t arg4, uint32_t arg5); \
    uint32_t Viewport_RedrawIntersectingDamage(void); \
    int32_t ActionState_GetStepFlag(uint32_t action_state); \
    uint32_t Object_GetChildPayload(void); \
    uint32_t Dashboard_HandleFirstEntry(void); \
    uint32_t File_ReadDwordOrZero(void); \
    uint32_t Map_GetClearNeighborMask(void); \
    uint32_t Army_GetField3f4IfField1990Set(void); \
    int32_t SpritePool_Remove(void); \
    uint32_t ProviderDialog_CancelConnection(void); \
    uint32_t NetworkRoleDialog_Cancel(void); \
    uint32_t HostDialog_Cancel(void); \
    uint32_t JoinDialog_HandleTreeNotification(void *record, void *result); \
    uint32_t JoinDialog_UpdateNameAndSelection(void); \
    uint32_t AudioPreviewDialog_ShowMusic(void); \
    uint32_t AudioPreviewDialog_ShowVoice(void); \
    uint32_t Chat_GetPrefixCode(void); \
    uint32_t Army_RecordObjectsInRect(uint32_t min_point, uint32_t max_point); \
    uint32_t Screen_CreateMissionSelect(void); \
    uint32_t Screen_PlayCredits(void); \
    uint32_t Screen_PlayCreditsWithInputHandlers(void); \
    uint32_t Obj_SetG2cAndRestoreFlag1EntriesVolume(void); \
    uint32_t AudioMenu_MusicOn(void); \
    int32_t Voice_PrimeBySoundId(void); \
    uint32_t Object_LoadSaveChunks(void); \
    uint32_t Audio_CloseArchiveOnce(void); \
    uint32_t Net_HandleSystemMessage(uint32_t a2, uint32_t a3); \
    void DrawList_DrawSprites(void); \
    uint32_t Audio_Open(void); \
    uint32_t Palette_LoadFinal(void); \
    uint32_t Map_ReadFormChecksum(void); \
    uint32_t Map_LoadTileSurface(void); \
    int32_t Sfx_FreeBySoundId(void); \
    int32_t Sfx_FindByWaveSlot(void); \
    uint32_t Wave_Release(void); \
    uint32_t Music_Start(void); \
    uint32_t Music_Refill(void); \
    int32_t Music_FindByTimer(void); \
    uint32_t Music_SetCategoryVolume(void); \
    uint32_t PlayerTable4f91c4_GetField20(void); \
    uint32_t PlayerTable4f91c4_GetField24(void); \
    int32_t PlayerTable4f91c4_SumField20ExceptIndex(void); \
    uint32_t Army_GetTrooperKills(void); \
    uint32_t Army_GetField198c(void); \
    uint32_t ObjectId_DispatchResolvedObject(void); \
    uint32_t ObjectId_SetPendingOrder(void); \
    uint32_t Input_InitDirectInput(void); \
    uint32_t Keywords_LoadDefault(void); \
    uint32_t Keyword_TROOP_STRENGTH(void); \
    uint32_t Net_BroadcastChatText(void); \
    uint32_t Audio_ToggleFixedSound(void); \
    uint32_t Audio_ToggleCampaignSound(void); \
    uint32_t Net_BroadcastPlayerRoster(void); \
    uint32_t Net_ApplyPlayerRoster(void); \
    uint32_t Army_IsObjectOwnerActive(void); \
    void Path_QueueNeighbor(void); \
    uint32_t Grid_MaskOfSlotsWithMatchingObjectsAtCell(void); \
    uint32_t Sprite_LinkCoveredCells(void); \
    uint32_t Viewport_RedrawRect(void); \
    uint32_t Grid_GetCellCenter(void); \
    int32_t Net_FindPlayerRecord(void); \
    uint32_t TargetGrid_FindNearbyPotentialTarget(void); \
    uint32_t Range_BeginSweep(void); \
    uint32_t Dashboard_EditChatInput(void); \
    uint32_t Overlay_ShowBriefing(void); \
    uint32_t LoadObjects(void); \
    uint32_t MapObject_RemoveFromGrid(void); \
    uint32_t Object_ClearFireLatch(void); \
    uint32_t Sarge_GetWeaponSlotType(void); \
    int32_t Army_GetSargeWeaponIndex(void); \
    uint32_t Weapon_GetAnimationIndex(void); \
    uint32_t Object_ClearStoredPosition(void); \
    uint32_t Map_IsCellWeightAtLeast(void); \
    uint32_t Font_BuildGlyphTable(void); \
    int32_t Effect_SpawnDebrisBurst(void); \
    uint32_t Timer_InsertSlotByTick(void); \
    uint32_t HostDialog_CreateSession(void); \
    uint32_t JoinDialog_InitSessionTree(void); \
    uint32_t JoinDialog_JoinSession(void); \
    uint32_t AudioPreviewDialog_PlaySelectedSound(void); \
    uint32_t SoundListBox_PopulateCategory(void); \
    uint32_t Token_Classify(void); \
    uint32_t Script_ParseObjectDefinitions(void); \
    uint32_t Script_Init(void); \
    uint32_t Screen_GetImageBounds(void); \
    uint32_t Widget_FindAtPoint(void); \
    int32_t Widget_FindChildInputMode(void); \
    uint32_t Widget_Unregister(void); \
    struct Control * Control_FindAtPoint(void); \
    uint32_t Player_HandleNameKey(void); \
    uint32_t Player_EndNameEntry(void); \
    uint32_t Input_AssignKeyboardBinding(void); \
    uint32_t Input_LoadBindingConfig(void); \
    uint32_t Input_InstallKeyboardConfig(void); \
    uint32_t Map_HasOtherArmyObjectNearPoint(uint32_t packed_point); \
    uint32_t Screen_ReturnWithKeyboardReload(void); \
    uint32_t Screen_CallExitHandler(void); \
    uint32_t Player_CommitName(void); \
    uint32_t Screen_ReleaseMissionSelect(void); \
    uint32_t Screen_CreatePauseMenu(void); \
    uint32_t Game_ExitPlay(void); \
    uint32_t AudioMenu_MusicOff(void); \
    uint32_t Screen_CreateOutcome(void); \
    uint32_t Net_ReportMapValidationError(void); \
    uint32_t Lobby_ReloadRuleIfChanged(void); \
    uint32_t Lobby_AppendChatLine(void); \
    int32_t Voice_Prime(void); \
    int32_t Voice_GetVolumeBySoundId(void); \
    struct DamageableObject * MaskedObjects_FindById(void); \
    uint32_t MapObject_InitFromDefinition(void); \
    uint32_t Sfx_Play(void); \
    uint32_t Music_OpenArchive(void); \
    int32_t Music_Prime(void); \
    uint32_t Map_AcceptCellWithoutVehicle(void); \
    struct ArmyItem * Army_FindItemById(void); \
    int32_t Map_AcceptCellWithoutArmyItem(void); \
    void Keyword_WEAPON(void); \
    uint32_t Keyword_CAMPAIGN(void); \
    uint32_t Mission_ReadRecord(void); \
    uint32_t ArmyItem_RefreshTargets(void); \
    uint32_t Path_IsCellBlocked(void); \
    uint32_t TargetGrid_LinkCellNode(uint32_t packed_point); \
    struct Trooper * ArmyItem_FindTrooperById(void); \
    uint32_t Screen_CreatePlayerSelect(void); \
    uint32_t DriveManager_ChdirDotThenPath(void); \
    uint32_t Map_LoadObjectScript(void); \
    void * Palette_CreateSystemPalette(void); \
    uint32_t Path_IsCellRejected(void); \
    uint32_t Vehicle_FollowPath(void); \
    int32_t Net_ReceivePacket(void); \
    uint32_t Audio_StopAndFreeSound(void); \
    uint32_t Surface_ClearPrimaryRect(void); \
    uint32_t Bitmap_InitSurfaceCapture(void); \
    uint32_t Display_ReleaseDirectDraw(void); \
    uint32_t Sfx_PlayBySoundId(void); \
    int32_t Sfx_Free(void); \
    int32_t Sfx_Find(void); \
    int32_t Music_FreeBySoundId(void); \
    uint32_t Mission_WriteDeployments(void); \
    uint32_t Army_FindReserveParatrooper(void); \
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
    uint32_t Net_BroadcastText(void); \
    uint32_t Net_DispatchPacket(uint32_t lookup_player_id, uint32_t sender_player_id); \
    uint32_t Map_SetCardinalClearanceBits(void); \
    uint32_t Viewport_BlitTiles(void); \
    int32_t Glyph_EncodeRuns(uint32_t width, int32_t height); \
    uint32_t JoinDialog_RefreshSessionTree(int32_t value); \
    uint32_t Token_IsKeyword(void); \
    uint32_t Input_WriteBindingConfig(void); \
    uint32_t Screen_CreateAudioOptions(void); \
    uint32_t Screen_CreateControls(void); \
    uint32_t Screen_CreatePlayAudioOptions(void); \
    uint32_t Voice_StopBySoundId(void); \
    int32_t Voice_FreeBySoundId(void); \
    uint32_t Stats_GetArmyItemTotal(void); \
    int32_t Audio_StopChannel(void); \
    int32_t Audio_StopChannelAndClearLoop(void); \
    int32_t Audio_ReleaseSound(void); \
    int32_t Audio_FindSoundIdByName(void); \
    uint32_t Sfx_StopAndClearLoopBySoundId(void); \
    uint32_t Sfx_FreeIfFinished(void); \
    int32_t Wave_FindFree(void); \
    int32_t Archive_GetFile(void); \
    int32_t Music_PrimeBySoundId(void); \
    int32_t Music_FindBySoundId(void); \
    uint32_t ObjectDefinition_FindNextStage(void); \
    void Keyword_SPEED(void); \
    int32_t Net_CountUnusedArmySlots(void); \
    uint32_t Movie_TestSubrecordStem(void); \
    uint32_t Bitmap_EncodeMaskRuns(void); \
    int32_t Voice_Free(void); \
    uint16_t Voice_GetFlags(void); \
    uint32_t Game_Init(uint32_t unused_arg_2); \
    int32_t Pad_FindByName(void); \
    uint32_t AudioMenu_VoiceOff(void); \
    int32_t Text_InitSurfaceDc(void); \
    uint32_t Dashboard_CreateFromRecords(void); \
    int32_t Pad_GetMapNumber(void); \
    void Input_ApplyBindingPreset(void); \
    int32_t Army_CountDeployedTroopers(void); \
    uint32_t Vehicle_SelectSlowdownMode(void); \
    struct Image * ObjectArchive_LoadImage(void); \
    uint32_t Object_IsInsideRect(uint32_t min_pos, uint32_t max_pos); \
    uint32_t Voice_OpenArchive(void); \
    int32_t Voice_FindByTimer(void); \
    uint32_t Script_ParseArmyColor(void); \
    uint32_t Screen_ChangeState(void); \
    uint32_t ArmyItem_FindCellCenterBehindVehicle(void); \
    uint32_t Grid_CollectAllRectOverlaps(void); \
    uint32_t Net_RemovePlayer(void); \
    uint32_t Map_TestCellAgainstListedCells(void); \
    uint32_t Event_HasControlName(void); \
    void Audio_StartOrStopSwitch(void); \
    uint32_t Voice_Start(void); \
    uint32_t Event_RegisterControlName(void); \
    void Tiles_DrawLayers(void);

#define AM_METHODS_ObjectHeader \
    uint32_t Object_SavePositionAndCell(void); \
    int32_t Object_GetPosition(void); \
    int32_t Object_GetSpriteCenter(void); \
    uint32_t Object_GetTerrainHeight(void); \
    int32_t Object_GetHeight(void); \
    uint32_t Object_GetFreePosition(void); \
    int32_t Object_ClassifyActionState(void); \
    uint32_t Object_GetRelativeHeight(void);

#define AM_METHODS_ObjectMessage \
    uint32_t Net_DispatchTrooperMessage(void); \
    uint32_t Net_DispatchArmyItemMessage(uint32_t a2); \
    uint32_t Net_ApplyArmyItemLink(void); \
    uint32_t Net_DispatchMapObjectMessage(void); \
    uint32_t Net_ApplyDamageMessage(void); \
    uint32_t Net_ApplyArmyObjectRecord(void); \
    uint32_t Net_ApplyArmyDeploy(void); \
    uint32_t Net_ApplyArmyObjectUpdate(void); \
    uint32_t Net_ApplyTrooperDeltas(void); \
    uint32_t Object_PlayMessageSound(void); \
    uint32_t Net_DispatchSoundMessage(void); \
    uint32_t Net_ApplyArmyCounterEvent(void); \
    uint32_t Net_ApplyArmyObjectKill(void); \
    uint32_t Net_DispatchArmyObjectMessage(void); \
    uint32_t Net_ApplyArmyObjectDamage(void);

#define AM_METHODS_PalettePair \
    uint32_t Palette_SetCurrent(void); \
    void Palette_ReleasePair(void);

#define AM_METHODS_PathFollower \
    void SkipVisibleWaypoints(void); \
    uint32_t UpdateWaypoint(uint32_t position); \
    uint32_t HasPassedWaypoint(uint32_t position);

#define AM_METHODS_Point16 \
    uint32_t Point_AddViewportOrigin(void);

#define AM_METHODS_ProviderDialog \
    uint32_t InitProviderList(void); \
    uint32_t UpdateSelectedIndex(void); \
    uint32_t ApplyProviderSelection(void);

#define AM_METHODS_RemainsSlot \
    int32_t RemainsPool_Remove(void);

#define AM_METHODS_Sarge \
    uint32_t ArmyItem_GetMinRangeOfLongestRangeWeapon(void); \
    uint32_t SelectAlternateAction(void); \
    uint32_t Object_ReleaseKilledUnit(void); \
    uint32_t CycleWeapon(void); \
    uint32_t Object_UpdateCellList(void); \
    void FreeActionState(void); \
    uint32_t Unit_AvoidNearbyVehicles(void); \
    int32_t GetCurrentWeaponMapObjectCount(void); \
    uint32_t Explosion_StartAtObjectPoint(void); \
    uint32_t Unit_SetPaddedViewRect(void); \
    uint32_t Map_VisitCellsNearObject(void); \
    uint32_t UpdateAI(void); \
    uint32_t ChooseActionForPoint(uint32_t target_xy); \
    uint32_t Unit_CheckActionAndAvoidVehicles(void); \
    uint32_t Unit_ProcessNeighborCells(void); \
    uint32_t SelectActionFromInput(void); \
    uint32_t Object_StoreFireParameters(void); \
    uint32_t StoreViewportRect(void); \
    uint32_t Object_RefreshGridFootprint(void); \
    void ChooseMoveAction(void); \
    int32_t Object_GetHealthPercent(void); \
    void AimWeapon(void); \
    void Object_UseWeapon(void); \
    void InitWeapons(void); \
    void ExitVehicle(void);

#define AM_METHODS_SavedObjectRecord \
    uint32_t Object_ApplySaveRecord(void);

#define AM_METHODS_Screen \
    uint32_t Redraw(void); \
    uint16_t GetFlags(void); \
    uint32_t UpdateChildren(void); \
    uint32_t NeedsRedraw(void); \
    int16_t * BlitImageOrFillRect(void); \
    uint32_t PopulateCampaignPage(void); \
    void PopulateScenarioPage(void); \
    uint32_t Lobby_UpdateArmyBitmaps(void); \
    int32_t Lobby_RefreshMapPreview(void); \
    uint32_t Lobby_DrawChatLines(void); \
    uint32_t LoadCampaignFiles(void); \
    uint32_t Lobby_UpdatePlayerLabels(void); \
    uint32_t Lobby_ScanRuleFiles(void); \
    uint32_t Lobby_DrawRuleText(void); \
    uint32_t Lobby_UpdateArmyControlStates(void);

#define AM_METHODS_ScreenTransition \
    uint32_t Game_ResumePlayInput(void);

#define AM_METHODS_ScriptAnimator \
    uint32_t Animator_Reset(void); \
    void Animator_Update(void); \
    uint32_t Animator_CopyBasePosition(void); \
    uint32_t Animator_SelectNextAction(void); \
    void Animator_ApplyFrame(void);

#define AM_METHODS_SightedObject \
    uint32_t Event_DispatchObjectRemoval(void);

#define AM_METHODS_SlotTable \
    uint32_t BorrowMissingPayloads(struct SlotTable *src);

#define AM_METHODS_Sprite \
    void Obj_SetHalfExtentsFromSize(void); \
    uint32_t RecordVehicleAndClear(void); \
    uint32_t Weapon_ResetReload(void); \
    void AdvanceChainFrames(void); \
    uint32_t ClearFrameCallback(void); \
    uint32_t FreeCellLinks(void); \
    uint32_t DrawChain(void); \
    uint32_t DrawChainWithHeight(void); \
    uint32_t UpdateChainFromRoot(void); \
    uint32_t PositionChildren(void); \
    uint32_t Explosion_ApplyDeferredDamage(void); \
    uint32_t FireWeaponAndClearCallback(void); \
    uint32_t ClampPosition(void); \
    uint32_t TargetGrid_FindObjectCellNode(void); \
    int32_t GetSignedSpriteWord(void); \
    uint32_t HasPixelsInCellSpan(void); \
    void ComputePivotExtents(void);

#define AM_METHODS_TargetNode \
    void TargetGrid_UnregisterObject(void); \
    void ValidatePotentialTarget(void); \
    void LoadTypeParameters(void); \
    int32_t TargetGrid_GetObjectCell(void);

#define AM_METHODS_Trooper \
    uint32_t FreeActionState(void); \
    uint32_t Screen_ReturnWithJoystickReload(void); \
    uint32_t TargetNode_GetPackedOwnerPosition(void); \
    uint32_t Point_ApproximateDistance(void); \
    uint32_t UpdateAction(void); \
    void ArmyItem_FreeActionState(void); \
    uint32_t UpdateWeaponAnimationIndex(void); \
    void FireWeapon(void); \
    uint32_t GetFollowOffsetPosition(void); \
    uint32_t ChooseCombatPosition(void); \
    void UpdateCombatMode(void); \
    uint32_t CheckNearbyVehicles(void); \
    uint32_t PlayActionSound(void); \
    int32_t Map_TestCellsNearArmyItem(void); \
    void FollowWaypoint(uint32_t target); \
    uint32_t GetFramePosition(void); \
    void Remove(void); \
    uint32_t ChooseCellMode(uint32_t target_position); \
    uint32_t Map_TestAnyOffsetCell(void); \
    void Sprite_RemapOverlay(void);

#define AM_METHODS_Vehicle \
    uint32_t ApplyDrivingInput(void); \
    int32_t GetForwardSpeedLimit(void); \
    void Net_QueueVehicleUnlink(void); \
    void AddFootprint(void); \
    void RemoveFootprint(void); \
    uint32_t FireWeapon(void); \
    void Deactivate(void); \
    uint32_t SetFireRangeAndAngle(uint32_t point); \
    uint32_t GetSteeringFlags(uint32_t destination_point); \
    uint32_t GetTurretTurnCommand(uint32_t target); \
    void InitFromType(void); \
    uint32_t UpdateAI(void); \
    uint32_t AimAtTarget(void); \
    uint32_t ClearRegisteredFootprint(void); \
    uint32_t RecoverFromStall(void); \
    uint32_t DispatchPendingEvent(void); \
    void UpdateMovement(void); \
    uint32_t Destroy(void);

#define AM_METHODS_VoiceChannel \
    void Voice_Refill(void);

#define AM_METHODS_Weapon \
    uint32_t AdvanceReload(void); \
    uint32_t IsReloaded(void); \
    uint32_t Value_IsNotOneOf_1_3_7_8_10(void);

#define AM_METHODS_Widget \
    uint32_t Campaign_InitFiles(void); \
    uint32_t SetConditionalChildFlags(void); \
    uint32_t DispatchChildren(void); \
    uint32_t GetFontIndex(void); \
    uint32_t GetBackgroundColorIndex(void); \
    uint32_t GetTextColorIndex(void); \
    uint32_t GetExtraBoxPayload(void); \
    uint32_t Destroy(void); \
    uint32_t RedrawWithChildren(void); \
    uint32_t DrawBackground(void); \
    int32_t Campaign_LoadFiles(void); \
    uint32_t Campaign_InitControls(int32_t count); \
    uint32_t ClearConditionalChildFlags(void); \
    uint32_t RequestRedraw(void); \
    uint32_t DrawLabel(void); \
    uint32_t MarkGroupAtPoint(void); \
    struct Bounds * GetBox(void);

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
uint32_t Mission_ReadLookupWord(void);
struct MapView * MapView_Create(void);
uint32_t Screen_GetStateIndex(void);
uint32_t Screen_Invalidate(void);
uint32_t __fastcall Control_SetBackgroundColorIndex(struct Control *obj, int32_t value);
uint32_t __fastcall Stats_UpdatePlayer(int32_t row, uint32_t flags, int32_t save);
int32_t __fastcall Sfx_CreateChannel(uint32_t archive_id, int32_t sound_id, uint32_t index_delta, uint32_t flags);
int32_t __fastcall Music_CreateChannel(uint32_t archive_id, int32_t sound_id, uint32_t index_delta, uint32_t flags);
int32_t __fastcall Voice_CreateChannel(uint32_t wave_data, int32_t sound_id, uint32_t table_key, uint32_t flags);
void __fastcall Sprite_SelectSequence(struct Sprite *obj, uint16_t id);
uint32_t __fastcall Action_TestHeightThreshold_edx(uint32_t, uint32_t);
void Viewport_FollowOrScroll(void);
uint32_t Sfx_FreeFinished(void);
uint32_t __fastcall Viewport_ApplyAndGetCenterDelta(uint32_t arg_1, uint32_t arg_2, void * arg_3, void * arg_4);
uint32_t __fastcall Cursor_AddClampedDelta(uint32_t arg_1, uint32_t arg_2);
int lib_crt_isalnum(int);
uint32_t __fastcall Text_ReadQuotedToken(char *out_buf, uint32_t max_len);
int32_t __fastcall Script_ParsePadsAndEvents(char *text);
HRESULT __stdcall DirectInputCreateA_Thunk(HINSTANCE, DWORD, IDirectInputA **, void *);
uint32_t __fastcall Sprite_AdvanceFrame_original(struct Sprite *, int32_t, int32_t, uint32_t);
uint32_t Keyboard_PollAssignmentPresses(void);
uint32_t Keyboard_DispatchBindings(void);
uint32_t Audio_UnmuteVoice(void);
uint32_t Audio_UnmuteMusic(void);
uint32_t Display_ClearSurfaces(void);
uint8_t Surface_BlitBackToPrimary(void);
uint32_t Map_RebuildObjectGroups(void);
void __fastcall Palette_LoadFinalIfFrameSlotClear_ecx(intptr_t ecx);
uint32_t Army_BuildObjectLists(void);
uint32_t Map_FreeBuffers(void);
uint32_t DisplayClip_UseMapViewport(void);
uint32_t DisplayClip_UseBackSurface(void);
void Map_BuildPadPositions(void);
uint32_t MapObject_ClearInactiveArmyPositions(void);
uint32_t StringSlots_FreeAll(void);
uint32_t Vehicle_Nop1(void);
uint32_t Table_CopyColumnsToRows(void);
uint32_t Army_FreeAll(void);
uint32_t Army_BuildSlotRemaps(void);
uint32_t __fastcall Mission_RestoreAndPlaceArmies(uint32_t save_number);
uint32_t Armies_InitScenarioRoster(void);
uint32_t Joystick_SampleBaseline(void);
void Joystick_DispatchBindings(void);
uint32_t Joystick_PollAxisAssignments(void);
uint32_t PlayState_LoadAssetsWithProgress(void);
uint32_t PlayState_FreeAssets(void);
uint32_t Game_InitStatsAndEvents(void);
uint32_t Script_Free_Thunk(void);
uint32_t PlayState_DrawFrame(void);
uint32_t PlayState_UpdateSetupFrame(void);
uint32_t Audio_MuteActiveCategories(void);
uint32_t Audio_OpenAndRestoreCategories(void);
uint32_t Net_InitPacketHeaders(void);
uint32_t __fastcall Net_BroadcastGameFlags(uint32_t arg_1, uint32_t arg_2);
uint32_t fn_427260_GetTickCount(void);
uint32_t Map_InitCellGrid(void);
void Explosion_CreateSpritePool(void);
uint32_t Explosion_FreeSpritePoolBuffers(void);
uint32_t TargetGrid_Init(void);
uint32_t TargetGrid_FreeArmyNodes(void);
uint32_t Range_InitSweep(void);
uint32_t Range_ClearSweepStart(void);
uint32_t Viewport_RequestRecenter(void);
uint32_t __fastcall Progress_DrawBar(int32_t arg_1, int32_t arg_2);
void Overlay_ShowDefaultBriefing(void);
uint32_t Dashboard_Destroy(void);
void Dashboard_CreateForArmyCount(void);
uint32_t Dashboard_SubmitTextEntry(void);
uint32_t ObjectArchive_Close(void);
uint32_t EffectPools_Init(void);
void EffectPools_Free(void);
uint32_t Script_RegisterItems(void);
uint32_t PlayerControl_ClearInputBits(void);
uint32_t AirSupport_LoadAircraftImages(void);
uint32_t AirSupport_ReleaseAircraftImages(void);
uint32_t Screen_FreeResources(void);
uint32_t Screen_RedrawAndRefresh(void);
void Screen_CallUpdateHandler(void);
uint32_t Screen_OpenOutcome(void);
uint32_t Screen_ReleaseAndRestorePlayInput(void);
uint32_t Screen_OpenPauseMenu(void);
uint32_t Screen_FreeActive(void);
uint32_t Screen_LoadLoadingImage(void);
uint32_t Screen_UsesScreenInput(void);
uint32_t App_InitStatic(void);
uint32_t App_ConstructStatic(void);
uint32_t App_RegisterExitDestructor(void);
uint32_t App_DestroyStatic(void);
uint32_t App_GetMessageMap_401040(void);
uint32_t Dialog_RunModalCommand(void);
uint32_t __stdcall VtableStub_ReturnFourSlot08(uint32_t arg_1);
uint32_t __stdcall Memory_Delete(uint32_t arg_1);
uint32_t __stdcall VtableStub_ReturnFourSlot10(uint32_t arg_1);
uint32_t Audio_SaveSettings(void);
uint32_t Audio_Shutdown(void);
uint32_t Audio_Close(void);
int32_t __fastcall Audio_OpenArchive(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Audio_PlaySound(int32_t arg_1, uint32_t arg_2);
uint32_t Audio_GetSettingA(void);
uint32_t __fastcall Audio_SetChannelVolume(int32_t arg_1, uint32_t arg_2, int32_t arg_3);
uint32_t Audio_GetSettingB(void);
int32_t __fastcall Audio_CreateChain(uint32_t arg_1, void *arg_2, uint32_t arg_3);
uint32_t __fastcall Audio_SetChainNext(uint32_t arg_1, uint32_t arg_2, uint8_t arg_3);
uint32_t __fastcall Audio_SetCategoryVolume(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Audio_RunTimerCallback(uint32_t arg_1, uint32_t arg_2);
uint32_t Audio_IsVoiceUnmuted(void);
uint32_t Audio_IsMusicStartAudible(void);
uint32_t Audio_UnmuteSfx(void);
uint32_t Audio_IsSfxStartAudible(void);
uint32_t __fastcall Audio_RemoveActiveSoundAndWave(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Audio_OffsetChannelVolume(int32_t arg_1, uint32_t arg_2);
uint32_t AudioEntries_Nop(void);
uint32_t __fastcall Audio_SetSfxVolumeAtPoint(int32_t arg_1, uint32_t arg_2);
int32_t __fastcall Audio_PlayOneShotSfxAtPoint(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Audio_SilenceChannel(int32_t arg_1, int32_t arg_2, uint32_t arg_3);
uint32_t __fastcall Audio_SetVolumeFromPercentPassArgument(int32_t arg_1, int32_t arg_2, uint32_t arg_3);
void Audio_FreeTestAndStreamSounds(void);
uint32_t Audio_GetSoundTableIndex(void);
uint32_t Remap_InitDefaultTable(void);
uint32_t Remap_SetDefaultTable(void);
uint32_t Remap_InitOverlayTable(void);
uint32_t Remap_SetOverlayTable(void);
uint32_t Memory_InitAlignedStorage(void);
uint32_t Memory_SetAlignedStorage(void);
uint32_t Remap_InitCurrentTable(void);
uint32_t Remap_ResetCurrentTable(void);
uint32_t Palette_ResetSystemUse(void);
uint32_t Palette_LoadFinalIfFrameSlotClear(void);
uint32_t __fastcall Palette_LoadScatterRemap(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall Rle_TestPointLongOffsets(uint32_t arg_1, uint32_t arg_2, void * arg_3);
uint32_t __fastcall Rle_TestPointShortOffsets(uint32_t arg_1, uint32_t arg_2, void * arg_3);
uint32_t __stdcall RleSprites_NopRet20(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
uint32_t __fastcall Rle_FillTerminatedMask(int32_t arg_1, int32_t arg_2, int32_t arg_3, uint8_t arg_4);
int32_t __fastcall Rle_CopyTerminatedRows(char * arg_1, char * arg_2, int32_t arg_3, uint32_t arg_4, uint32_t arg_5);
void __fastcall Line_SubtractViewportOrigin(void * arg_1, void * arg_2);
uint32_t __fastcall Point_LimitOffsetToViewport(void *arg_1, void *arg_2);
uint8_t __fastcall Rect_ContainsPoint(void * arg_1, void * arg_2);
uint32_t __fastcall Rect_ContainsPointByExtent(void * arg_1, void * arg_2);
int32_t __fastcall Integer_ClampRange(int32_t arg_1, int32_t arg_2, int32_t arg_3);
uint32_t __fastcall Point_MarkBeyondRectEdges(void * arg_1, void * arg_2);
uint32_t __fastcall Rect_IntersectInPlace(void * arg_1, void * arg_2);
uint32_t __fastcall Rect_CombineOverlappingExtents(void * arg_1, void * arg_2, void * arg_3);
uint32_t __fastcall Palette_MatchColorOrReadCorner(const struct IndexedBitmap *image, uint32_t color);
uint32_t Surface_UnlockBackIfLocked(void);
uint32_t __fastcall Surface_FillBackVerticalSpan(int32_t arg_1, int32_t arg_2, int32_t arg_3);
uint32_t __fastcall Surface_FillBackHorizontalSpan(int32_t arg_1, int32_t arg_2, int32_t arg_3);
uint32_t Bitmap_GetConversionBytes(void);
uint32_t Bitmap_ResetConversionBytes(void);
uint32_t __fastcall Surface_FillBackRect(uint32_t arg_1, uint32_t arg_2);
int32_t __fastcall Surface_CreatePrimaryFormatKeyed(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
uint32_t __fastcall Surface_RemapBackMask(uint32_t x, uint32_t y, const uint8_t *shape, struct Sprite *obj, uint32_t param5);
uint32_t __fastcall Rle_WalkClippedTerminatedRows(char * arg_1, int32_t arg_2, char * arg_3, void * arg_4);
uint32_t __fastcall Pixels_CopyRemappedRect(void * arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4, void * arg_5, int32_t arg_6, int32_t arg_7);
uint32_t __fastcall Bitmap_WriteCaptureAndDelete(uint32_t arg_1, void * arg_2, void * arg_3);
uint32_t CMainFrame_RequestClose(void);
uint32_t Audio_ToggleSfx(void);
uint32_t Map_DispatchDebugModeOne(void);
uint32_t Map_DispatchDebugModeFour(void);
uint32_t Map_DispatchDebugModeThree(void);
uint32_t Map_DispatchClearDebugMode(void);
uint32_t CMainFrame_GetRuntimeClass(void);
uint32_t CMainFrame_GetMessageMap(void);
uint32_t __stdcall Key_MapNavigationToNumpad(uint32_t arg_1, uint32_t arg_2);
uint32_t __stdcall CMainFrame_OnPaletteChanged(uint32_t arg_1);
uint32_t Game_ToggleFixedTimestep(void);
uint32_t Display_ToggleKeepWindowed(void);
uint32_t __stdcall CMainFrame_UpdateKeepWindowedCheck(void * arg_1);
uint32_t __stdcall CMainFrame_OnUpdateUntrafficable(void * arg_1);
uint32_t __stdcall Dialog_RunModalWithSubstate(uint32_t arg_1, int32_t arg_2);
uint32_t __stdcall UI_RunModalDialog(uint32_t arg_1, int32_t arg_2);
uint32_t __stdcall CMainFrame_OnUpdateClearMapOfMarks(void *arg_1);
uint32_t Map_SelectDebugModeTwo(void);
uint32_t __stdcall CMainFrame_OnUpdateShowElevationContours(void * arg_1);
uint32_t CMainFrame_OnCommand800e(void);
uint32_t __stdcall CMainFrame_OnUpdateCommand800e(uint32_t arg_1);
uint32_t CMainFrame_Command_32784(void);
uint32_t CMainFrame_EmptyCommand(void);
uint32_t __stdcall CMainFrame_OnUpdateCommand801d(uint32_t arg_1);
uint32_t Game_CycleWaypointMode(void);
uint32_t __stdcall CMainFrame_UpdateWaypointModeCheck(void * arg_1);
uint32_t Game_RequestTargetTrace(void);
uint32_t __stdcall CMainFrame_EnableTargetTraceCommand(void * arg_1);
uint32_t Game_ToggleVariableTimestepOption(void);
uint32_t Game_HasNetRole(void);
uint32_t __stdcall ShowPads_UpdateUI(void * arg_1);
uint32_t __stdcall CMainFrame_OnUpdateShowBITPADS(void * arg_1);
uint32_t CMainFrame_Command_40014(void);
uint32_t __stdcall CMainFrame_OnUpdateFogOfWar(uint32_t arg_1);
uint32_t Map_SelectDebugModeSix(void);
uint32_t Game_ToggleTargetTrace(void);
uint32_t __stdcall CMainFrame_UpdateTargetTraceCheck(void *arg_1);
uint32_t Game_CycleCheatMode(void);
uint32_t __stdcall CMainFrame_UpdateCheatModeCheck(void *arg_1);
uint32_t __stdcall CMainFrame_UpdateCombinedCheatCheck(void * arg_1);
uint32_t Flag4e2e3c_Toggle(void);
uint32_t Game_ToggleParalysis(void);
uint32_t Flag4e2e38_Toggle(void);
uint32_t __stdcall CMainFrame_OnUpdateCommand0x9c64_Flag4e2e38(void *arg_1);
uint32_t CMainFrame_OnNoCDOK(void);
uint32_t __stdcall CMainFrame_OnUpdateNoCDOK(uint32_t arg_1);
uint32_t Screen_RequestRedraw(void);
uint32_t __stdcall CMainFrame_409d60(uint32_t arg_1);
uint32_t Time_InitStoredTime(void);
uint32_t Time_StoreCurrentTime(void);
uint32_t Map_LoadGraphicsOnce(void);
uint32_t Map_FlagBorderAndMovementCells(void);
uint32_t __fastcall Map_WalkCellOffsetTable(void * arg_1, void * arg_2, void * arg_3);
uint32_t __fastcall Map_WalkBetweenCellIndices(uint32_t arg_1, uint32_t arg_2, int32_t arg_3);
uint32_t Map_RequestInitAndSyncViewport(void);
uint32_t __fastcall MapObject_RemoveCellContributions(int32_t arg_1, void *arg_2);
uint32_t Cheat_IncrementCounter(void);
uint32_t __fastcall IntArray_ContainsNumber(int32_t arg_1, void * arg_2, int32_t arg_3);
uint32_t __fastcall Sprite_TestPointAgainstBoundsAndMask(struct Sprite *obj, uint32_t arg_2);
uint32_t __fastcall MapObjects_InitEmptyBuffer(uint32_t arg_1, void * arg_2);
int32_t __fastcall Map_ReadPadPosition(int32_t arg_1, void * arg_2);
uint32_t __fastcall Short_ClampInPlace(void * arg_1, int32_t arg_2, int32_t arg_3);
uint32_t Viewport_RestoreCommittedCenter(void);
uint32_t __fastcall Viewport_ApplyCenterAndVerticalDelta(int16_t arg_1, int16_t arg_2);
uint32_t MapObjectPositions_Nop(void);
uint32_t StringSlots_CopyToNames(void);
uint32_t DirectSound_GetUnavailableControlMessage(void);
uint32_t Sfx_ReturnOne1(void);
uint32_t Sfx_ReturnOne2(void);
uint32_t __fastcall Sfx_SetFlagBySoundId(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Sfx_SetFrequencyBySoundId(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Sfx_SetVolume(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Sfx_SetPanBySoundId(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Sfx_GetIndexOffset(int32_t arg_1, int32_t arg_2);
uint32_t Sfx_IsStartAudible(void);
uint32_t Sfx_ToggleStartAudible(void);
uint32_t Sfx_GetVolume(void);
uint32_t Sfx_GetChannels(void);
uint32_t __fastcall Wave_Load(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, void * arg_4);
uint32_t Audio_ReleaseDirectSound(void);
uint32_t Audio_GetDirectSound(void);
uint32_t __fastcall Wave_FindBySlot(int32_t arg_1, struct AudioWave **arg_2, uint32_t *arg_3);
uint32_t __fastcall Wave_FindBySoundId(int32_t arg_1, void * arg_2);
uint32_t __fastcall Archive_FindOrAdd(uint32_t arg_1, void * arg_2);
uint32_t Music_GetIndexCount(void);
uint32_t Music_ReturnOne1(void);
uint32_t Music_ReturnOne2(void);
uint32_t __fastcall Music_SetFlagByKey0x04(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Music_SetFlagByKey0x0c(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Music_SetFrequencyBySoundId(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Music_SetPanBySoundId(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Music_SetChainNextBySoundId(int32_t arg_1, uint32_t arg_2);
uint32_t Get_g_4b2834_4123a0(void);
uint32_t Music_GetVolume(void);
uint32_t __fastcall Music_CreateChannel_Thunk(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
uint32_t Music_ServiceAll(void);
uint32_t Audio_GetMusicStartAudible(void);
uint32_t Audio_ToggleMusicStartAudible(void);
uint32_t BitmapCache_Nop1(void);
uint32_t Bitmap_ClearCache(void);
uint32_t BitmapCache_Nop2(void);
uint32_t __fastcall File_ReadShortText(uint32_t arg_1, char *arg_2);
uint32_t __fastcall Surface_RestoreAndGetDc(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Surface_ReleaseDc(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Text_DrawOnDc(void * arg_1, int32_t arg_2, int32_t arg_3, char * arg_4, int32_t arg_5);
uint32_t __fastcall Text_SelectFontOnDc(void * arg_1, int32_t arg_2);
uint32_t __fastcall Text_SetSpacingAndMapMode(void * arg_1, int32_t arg_2, int32_t arg_3);
uint32_t __fastcall Text_SetColors(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Text_GetColors(void * arg_1, void * arg_2);
int32_t __fastcall Math_AddSignedRemainder(int32_t arg_1, int32_t arg_2);
int32_t __fastcall Math_SubtractWrappedAngles(int32_t arg_1, int32_t arg_2);
uint32_t SpriteCatalog_LoadInvisibleCatalog(void);
uint32_t SpriteCatalog_ReleaseInvisibleCatalog(void);
uint32_t __fastcall Sprite_SetAnimationTable(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Record_HasField0x0cEqual(int32_t arg_1, int32_t arg_2);
uint32_t Sprites_Nop(void);
uint32_t __fastcall Point_ConvertToClippedViewport(void *arg_1, void *arg_2);
uint32_t Vehicle_Nop2(void);
uint32_t __stdcall Geometry_TestPointInQuad(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
uint32_t __fastcall Map_CanPlaceFootprint(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall Map_IsCellClear(int32_t arg_1, int32_t arg_2, uint32_t arg_3);
uint32_t __fastcall Map_IsCellBelowBlockThreshold(int32_t arg_1, int32_t arg_2, uint32_t arg_3);
uint32_t Deploy_Nop(void);
int32_t __fastcall Army_FindItemAtCell(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Army_ClaimAndDeployVehicle(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
int32_t __fastcall Army_ClaimVehicle(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall Sprite_SetSequenceFrame(struct Sprite *obj, int32_t frame);
int32_t __fastcall Vehicle_ApplyDamage(void * arg_1, int32_t arg_2, int32_t arg_3, uint32_t arg_4, int32_t arg_5);
uint32_t __fastcall Vehicle_ControlLoopedAudio(int32_t arg_1, int32_t arg_2);
int32_t __fastcall Army_CollectItemsByType(uint32_t arg_1, int32_t arg_2, void * arg_3);
uint32_t Sarge_ReleaseVehicleAudio(void);
uint32_t Sarge_UpdateVehicleAudio(void);
int32_t Army_LoadUnitAssets(void);
uint32_t Army_ReleaseUnitAssets(void);
uint32_t List4fe4c0_MarkCurrentEntryAndTestIsLast(void);
uint32_t Progress_GetCampaign(void);
int32_t Progress_GetScenario(void);
int32_t Progress_GetMission(void);
uint32_t List4fe4c0_AdvanceToNextRecord(void);
uint32_t __fastcall Progress_SetSelectedIndices(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t Armies_UpdateAndAnimate(void);
uint32_t Armies_ReleaseRosters(void);
uint32_t Armies_Nop1(void);
uint32_t Armies_ClearAffiliations(void);
uint32_t __fastcall Mission_LoadSave(uint32_t arg_1, uint32_t arg_2);
uint32_t Mission_IsFirstEntry(void);
uint32_t Sprites_InitUnitCatalogs(void);
uint32_t __fastcall ArmyItem_SetCountAndCreateTroopers(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall ArmyItem_PlaceTroopers(struct ArmyItem * arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t Armies_Nop2(void);
uint32_t Armies_Nop3(void);
uint32_t Army_FindNextWithFirstDwordSetLoop(void);
uint32_t __fastcall ArmyItem_GetTrooperHealthBand(int32_t arg_1, uint32_t arg_2);
int32_t __fastcall Army_CollectReserveParatrooperIds(uint32_t arg_1, void *arg_2);
uint32_t Armies_CleanupTargetsAndUpdateTroopers(void);
uint32_t __fastcall Army_RecordSightingsOf(int32_t arg_1, uint32_t arg_2);
uint32_t Armies_NopBracket(void);
uint32_t __fastcall Army_ApplyDestinationToItems(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6, uint32_t arg_7, uint32_t arg_8, uint32_t arg_9);
uint32_t __fastcall ArmyItem_UpdateAlertById(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Army_ReplenishSargeOrLimits(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Army_SetRecordField07c(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall ObjectId_AdjustHitPointsByPercent(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Order_SetItemFollowTarget(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
uint32_t __fastcall Event_QueueAtSnappedPosition(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Event_ConsumeLimitAndQueueAtPosition(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t __fastcall Deployment_RedeployById(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t __fastcall Army_SetMutualAffiliation(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Army_ClearMutualAffiliation(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Army_IsSargeHoldingItem(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall Army_DropMatchingSlotItem(uint32_t arg_1, int32_t arg_2);
uint32_t Armies_DispatchInactiveObjectEvents(void);
uint32_t Input_ReturnInitFailure(void);
uint32_t __fastcall Device_SetDwordProperty(void *arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
uint32_t Joystick_IsEnabledAndPresent(void);
uint32_t Joystick_IsPresent(void);
uint32_t Input_ReleaseDirectInput(void);
uint32_t Keyboard_InstallAssignmentBindings(void);
uint32_t Cursor_LoadResources(void);
void Cursor_ReleaseResources(void);
uint32_t Cursor_EnsureBackgroundSaved(void);
uint32_t DriveManager_Init(void);
uint32_t DriveManager_ConstructDefault(void);
uint32_t DriveManager_DestroyAtExit(void);
uint32_t __fastcall Audio_StartSoundWithText(uint32_t arg_1, uint32_t arg_2);
uint32_t Keywords_ClearDefinitions(void);
uint32_t __fastcall ObjectDefinition_SwapEntries(void * arg_1, void * arg_2);
uint32_t Keyword_TROOPERS(void);
uint32_t Keywords_ReadRecordInteger(void);
void Keyword_AVI(void);
uint32_t Text_ForceNewline(void);
uint32_t Campaign_FindMissionText(void);
int32_t Campaign_FindScenarioEnd(void);
uint32_t Keywords_Nop(void);
int32_t Terrain_FindNameIndex(void);
uint32_t Get_g_variantDefinitionCount(void);
uint32_t ObjectDefinition_GetDefaultCount(void);
uint32_t __fastcall Game_GetFrameHandlerRange(struct Game *self_);
uint32_t ArmyItem_Nop(void);
uint32_t Keywords_ClearStorageAndLoadDefault(void);
uint32_t Keywords_FreeCampaigns(void);
uint32_t __fastcall Template_GetByTypeAndIndex(int32_t arg_1, int32_t arg_2);
uint32_t Indicator_Nop(void);
uint32_t Net_DrawSlotSampleIndicators(void);
uint32_t ExitPlayState_Enter(void);
uint32_t ExitPlayState_Leave(void);
uint32_t ExitPlayState_Handler0c(void);
uint32_t ExitPlayState_Frame(void);
uint32_t ExitPlayState_Handler14(void);
uint32_t TransitionState_Leave(void);
uint32_t MovieState_Handler0c(void);
uint32_t MovieState_Frame(void);
uint32_t MovieState_Handler14(void);
uint32_t Game_ReturnZero(void);
uint32_t NetSession_ReturnZero(void);
uint32_t Net_ShutdownSession(void);
uint32_t Dialog_CreateNetworkDialog(void);
uint32_t __fastcall Net_ApplyPeerGameFlags(int32_t arg_1, uint32_t arg_2);
uint32_t Game_EnterPlaySubstate(void);
uint32_t Net_StartPlayWhenReady(void);
uint32_t __stdcall Net_CountEnumeratedPlayer(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
uint32_t Net_CountSessionPlayers(void);
uint32_t Net_RefreshPlayerRoster(void);
uint32_t Net_InitWithCleanup(void);
uint32_t Net_InitGlobalConnection(void);
uint32_t Net_HasGlobalDirectPlay(void);
uint32_t Net_MarkLocalPlayerCreated(void);
uint32_t Net_IsLocalPlayerCreated(void);
int32_t __stdcall Net_FindRemotePlayerSlot(int32_t arg_1);
uint32_t __stdcall Net_GetRemotePlayerSlot(uint32_t arg_1);
uint32_t __stdcall Net_LookupRemotePlayerSlot(uint32_t arg_1);
uint32_t __stdcall Net_MapObjectIdToSession(uint32_t arg_1);
uint32_t __stdcall Net_MapObjectIdToLocal(uint32_t arg_1);
uint32_t Display_InitStatic(void);
uint32_t Display_GetStaticMode(void);
uint32_t Display_DestroyStatic(void);
int32_t __fastcall ObjectId_GetPositionAddress(uint32_t arg_1, int32_t arg_2);
uint32_t ObjectId_ReturnZero(void);
uint32_t __fastcall Vehicle_ForwardAngleAdjustment(int32_t arg_1, uint32_t arg_2);
uint32_t CSpriteCatalog_GetRuntimeClass(void);
uint32_t CSpriteCatalog_ForwardClassRegistration(void);
uint32_t CSpriteCatalog_RegisterClass(void);
uint32_t __stdcall CSpriteCatalog_ReadObject(uint32_t arg_1, void * arg_2);
uint32_t SpriteCatalog_ResetByteCounts(void);
struct CSpriteSequence * CSpriteSequence_CreateObject(void);
uint32_t CSpriteSequence_GetRuntimeClass(void);
uint32_t CSpriteSequence_ForwardClassRegistration(void);
uint32_t CSpriteSequence_RegisterClass(void);
uint32_t __stdcall CSpriteSequence_ReadObject(uint32_t arg_1, void * arg_2);
uint32_t SequencePointerArray_ForwardDestruction(void);
uint32_t __stdcall Memory_ZeroDwords(void * arg_1, int32_t arg_2);
uint32_t __fastcall CSpriteCatalog_ForwardSlotBuild(uint32_t arg_1, uint32_t arg_2);
uint32_t thunk_AfxTryCleanup(void);
uint32_t Script_ClearSoundPosition_Thunk(void);
uint32_t Script_ClearSoundPosition(void);
uint32_t Debug_Break(void);
uint32_t MapAI_ResetState(void);
uint32_t MapAI_ReturnZero(void);
uint32_t MapAI_UpdateArmies(void);
uint32_t Map_Nop(void);
uint32_t Map_AllocateCellBuffers(void);
uint32_t Map_AllocateZeroedCellBuffers(void);
uint32_t Map_InitNeighborOffsets(void);
uint32_t Map_FillBorderCells(void);
uint32_t Map_EnableCellSearch(void);
int32_t __fastcall Map_ApproximateCellDistance(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Map_SetCellDirectionBit(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Path_ConfigureCellTest(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall Map_SetNeighborSlotBits(int32_t arg_1, int32_t arg_2);
uint32_t __stdcall Nop_Ret4(uint32_t arg_1);
uint32_t __fastcall Map_AreCellsAdjacent(uint32_t arg_1, uint32_t arg_2);
int32_t __fastcall Sprite_CompareDrawOrder(struct Sprite *a1, struct Sprite *a2);
uint32_t __fastcall Sprite_InsertSortedLink(int32_t node, void *list_head_ptr);
uint32_t __fastcall List_UnlinkNode(int32_t arg_1, void * arg_2);
uint32_t Tile_Nop(void);
uint32_t Surface_WithLockedMapPixels(void);
uint32_t Surface_UnlockMap(void);
uint32_t __fastcall Grid_Resize(void *arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4);
uint32_t DamageRect_ResetList(void);
uint32_t Hit_Nop(void);
uint32_t __stdcall Nop_Ret16(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
uint32_t __fastcall LinkedRing_CheckFlags70(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Guid_FormatWideString(int32_t arg_1, void * arg_2);
uint32_t __fastcall Guid_CompareEquality(void * arg_1, void * arg_2);
uint32_t __fastcall Guid_ParseWideString(uint32_t arg_1, void * arg_2);
uint32_t __fastcall Text_ConvertWideToMultibyte(char * arg_1, void * arg_2, int32_t arg_3);
uint32_t __fastcall Text_ConvertMultibyteToWide(void * arg_1, char * arg_2, int32_t arg_3);
int32_t __fastcall Random_SampleIntegerRange(int32_t arg_1, int32_t arg_2);
double __stdcall Random_SampleRealRange(double arg_1, double arg_2);
int32_t __fastcall Math_ApproximatePointDistance(void * arg_1, void * arg_2);
uint32_t NetPacketQueue_Nop1(void);
uint32_t __fastcall NetQueue_Append(struct NetQueue *queue, struct NetQueueNode *node);
struct NetQueueNode * __fastcall NetQueue_SetMaskBySequence(struct NetQueue *queue, int32_t sequence, int32_t set, uint32_t bits);
void * __fastcall NetQueue_CopyPacketBySequence(struct NetQueue *queue, int32_t sequence, void *destination);
uint32_t __fastcall NetQueue_TakeResendPacket(void * arg_1, void * arg_2);
void __fastcall NetQueue_RemoveNode(struct NetQueue *arg_1, struct NetQueueNode *arg_2);
uint32_t Clock_GetTick(void);
int32_t Clock_GetAdjustedTick(void);
uint32_t Net_PeekPacketSize(void);
uint32_t Net_RunReceiveThread(void);
uint32_t Net_StartReceiveThread(void);
uint32_t Net_DispatchReceivedPackets(void);
uint32_t Net_PostWindowClose(void);
int32_t Net_FindLocalPlayerRecord(void);
uint32_t Net_ResetActivePlayers(void);
uint32_t __fastcall Net_RemoveResendInterval(int32_t arg_1, int32_t arg_2);
uint32_t Net_SendDuePackets(void);
uint32_t NetPacketQueue_Nop2(void);
uint32_t Net_ReportQueueError(void);
uint32_t __fastcall Net_MarkSequenceSent(int32_t *arg_1, uint32_t arg_2);
uint32_t __fastcall Net_ClearSendSequenceMark(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Net_MarkSequenceReceived(uint32_t *arg_1, uint32_t arg_2);
uint32_t NetPacketQueue_Nop3(void);
uint32_t NetPacketQueue_Nop4(void);
uint32_t NetPacketQueue_Nop5(void);
uint32_t Explosion_LoadCatalog(void);
uint32_t Explosion_ReleaseCatalog(void);
uint32_t Explosion_Nop(void);
uint32_t Noop(void);
uint32_t Explosion_UpdateActiveSprites(void);
uint32_t __fastcall Display_SetPixelInViewport(uint16_t arg_1, uint16_t arg_2);
uint32_t __fastcall Projectile_TestArmyFilter(void * arg_1, int32_t arg_2);
uint32_t __fastcall Game_SetCaptureGameEntry(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Net_QueueArmyItemLink(struct ArmyItem * arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t __fastcall Net_QueueMapObjectDamage(void * arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, int32_t arg_5);
uint32_t __fastcall PathFollower_DrawClippedPath(int32_t arg_1, void * arg_2, uint32_t arg_3, uint32_t arg_4);
uint32_t __stdcall Point_AreEqual(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Net_QueueSoundMessage(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
uint32_t NetMessage_ReturnZero(void);
uint32_t NetMessage_Nop1(void);
uint32_t __fastcall Object_StoreAimAngle(struct Sprite *arg_1, uint16_t arg_2);
uint32_t NetMessage_Nop2(void);
uint32_t MapView_FormatBitmapPath(void);
uint32_t __fastcall MapView_UnprojectPoint(struct MapView *param1, void *param2, void *param3);
uint32_t Overlay_DrawAndProcessCue(void);
uint32_t __fastcall Unit_StoreFireAimOnce(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Unit_RefreshFireAim(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Action_TestHeightThreshold(uint32_t arg_1, int16_t arg_2);
void ObjectCellGrid_Nop1(void);
uint32_t __fastcall TargetGrid_AllocateCells(int32_t arg_1, int32_t arg_2);
uint32_t TargetGrid_UpdateNodeTimers(void);
void * __fastcall TargetGrid_FindNodeByObjectId(void * arg_1, void * arg_2, int32_t arg_3);
int32_t __stdcall TargetGrid_GetPointCell(uint32_t arg_1);
uint32_t __fastcall TargetGrid_ContainsPotentialTarget(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall TargetGrid_ContainsPotentialTargetId(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall TargetGrid_CellContainsObjectId(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall TargetNode_HasFlags(struct CObArray *arg_1, uint32_t arg_2);
uint32_t ObjectCellGrid_Nop2(void);
uint32_t ObjectCellGrid_Nop3(void);
uint32_t ObjectCellGrid_Nop4(void);
uint32_t ObjectCellGrid_Nop5(void);
int32_t __fastcall Map_GetCellIndexFromPixels(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Map_DrawMarkerAtCoordinates(int16_t arg_1, int16_t arg_2);
uint32_t __stdcall Map_DrawMarkerAtPackedPoint(uint32_t arg_1);
uint32_t Grid_AllocateCellBuffer(void);
uint32_t __fastcall Trooper_InitForArmy(uint32_t arg_1, void * arg_2, int32_t arg_3);
uint32_t __fastcall Trooper_ChooseTurnMode(int32_t arg_1, int32_t arg_2, int32_t arg_3);
uint32_t Trooper_FreeSearchBuffers(void);
uint32_t __fastcall Trooper_SetCombatStep(struct Trooper * arg_1, uint32_t arg_2);
uint32_t __fastcall Trooper_CreateWeapon(struct Trooper * arg_1, uint32_t arg_2);
uint32_t __fastcall Obj_SetWrapped256Field74(int32_t arg_1, int32_t arg_2);
uint32_t Grid_FreeLineStepBuffer(void);
uint32_t Range_ResetSweep(void);
uint32_t Range_StopSweep(void);
uint32_t Range_GetActiveSweepPercent(void);
uint32_t __fastcall Deployment_PlaceUnitAndSend(void * arg_1, uint32_t arg_2);
uint32_t Cursor_Show(void);
uint32_t Cursor_Hide(void);
uint32_t Cursor_Draw(void);
int32_t __fastcall Heading_GetCircularDistance(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Cursor_SelectImage(int32_t arg_1, uint32_t arg_2);
uint32_t PlayerControl_ResetScrollInPlay(void);
uint32_t Deployment_ClearPendingUnit(void);
int32_t Network_CountActiveSlots(void);
uint32_t Dashboard_SubmitChat(void);
uint32_t Dashboard_EndChatInput(void);
uint32_t Dashboard_CheckChatLimit(void);
uint32_t __stdcall Viewport_ConvertScreenPoint(int16_t arg_1, int32_t arg_2);
uint32_t __stdcall Input_HandleLeftButtonDown(uint32_t arg_1, int32_t arg_2);
uint32_t __stdcall Input_IgnoreLeftButtonUp(uint32_t arg_1, uint32_t arg_2);
uint32_t Army_AttackWithSelectedUnit(void);
uint32_t Army_FollowWithSelectedUnit(void);
uint32_t PlayerControl_DispatchFollow(void);
uint32_t PlayerControl_SelectParatroop(void);
uint32_t PlayerControl_SelectAirStrike(void);
uint32_t PlayerControl_HandleScroll(void);
uint32_t PlayerControl_StartChat(void);
uint32_t PlayerControl_EndChat(void);
uint32_t __stdcall Input_IgnoreRightButtonUp(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Memory_AllocateZeroedRowTable(int32_t arg_1, int32_t arg_2);
uint32_t Text_ReturnZero(void);
uint32_t Army_ClearSelectedUnit(void);
uint32_t Army_SelectNextEligibleUnit(void);
uint32_t Army_SelectWeaponSlot0(void);
uint32_t Army_SelectWeaponSlot1(void);
uint32_t Army_SelectWeaponSlot2(void);
uint32_t Deployment_ExchangeSlot0(void);
uint32_t Deployment_ExchangeSlot1(void);
uint32_t Deployment_ExchangeSlot2(void);
uint32_t Deployment_ExchangeSlot3(void);
uint32_t Deployment_ExchangeSlot4(void);
uint32_t Deployment_ExchangeSlot5(void);
uint32_t Deployment_ExchangeSlot6(void);
uint32_t Deployment_ExchangeSlot7(void);
uint32_t Deployment_ExchangeSlot8(void);
uint32_t Deployment_ExchangeSlot9(void);
uint32_t Deployment_ExchangeSlot10(void);
uint32_t Deployment_ExchangeSlot11(void);
uint32_t Deployment_ExchangeSlot12(void);
uint32_t Deployment_ExchangeSlot13(void);
uint32_t Deployment_ExchangeSlot14(void);
uint32_t Deployment_ExchangeSlot15(void);
uint32_t Deployment_ExchangeSlot16(void);
uint32_t Deployment_ExchangeSlot17(void);
uint32_t Dashboard_NopActivateCallback(void);
uint32_t Game_DisableInputDelay(void);
uint32_t Dashboard_LoadImagesForArmyCount(void);
uint32_t Dashboard_CollectArmyItems(void);
uint32_t __stdcall Dashboard_ClearByteAndReturnItsAddress(uint32_t arg_1);
uint32_t Globals696eb4_ResetIfFlag4b8a88Set(void);
uint32_t Movie_ResetSelectionArgument(void);
uint32_t Movie_DeletePlayer_Thunk(void);
uint32_t Movie_GetSelectionArgument(void);
uint32_t __fastcall Movie_OpenIfAvailable(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t Movie_SelectNextStateAfterPlayback(void);
uint32_t Movie_DeletePlayer(void);
uint32_t __fastcall Movie_BuildPath(char * arg_1, char * arg_2);
uint32_t Movie_OpenLogo(void);
uint32_t Game_SetState2_AfterDeletingMovieObject(void);
uint32_t Movie_OpenIntro(void);
uint32_t Movie_ExitPlaybackState(void);
uint32_t Movie_OpenRandomSubrecordMovie(void);
uint32_t Movie_ExitByRole(void);
uint32_t Movie_OpenCredits(void);
uint32_t __fastcall Movie_SkipOnKey(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Buffer_ReadDword(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Bitmap_ReadResource(void * arg_1, struct IndexedBitmapHeader * arg_2);
uint32_t __fastcall Bitmap_ReadPath(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Image_LoadShadow(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall File_ReadHeader(uint32_t arg_1, uint32_t arg_2);
int32_t __fastcall ObjectArchive_PackKey(int32_t arg_1, int32_t arg_2, int32_t arg_3);
uint32_t __fastcall Weapon_SetRangePercent(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Weapon_PlaceMapObject(void * arg_1, int32_t arg_2, int32_t arg_3);
uint32_t __fastcall Sprite_SetCurrentImage(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Map_IsCellInBoundsAndClear(int32_t arg_1, int32_t arg_2);
uint32_t Sarge_SwapIdleActionBySequenceAction(void);
uint32_t Army_SetFields6cAnd70IfField2d0Zero(void);
uint32_t ArmySub124_Init6c70IfField2d0Zero(void);
uint32_t Sarge_UpdateFrame(void);
uint32_t Army_GetPrimary(void);
uint32_t Sarge_GetVehicleHealthPercent(void);
uint32_t Army0_SetBytes42dTo42fTo3(void);
int32_t Army_GetField0x42e(void);
int32_t Army_GetField_42d(void);
int32_t Army0_GetField42f(void);
int32_t Sarge_GetVehicleType(void);
uint32_t IsNonZero_g_fireLatch(void);
int32_t __fastcall Army_FindSargeAtCell(int32_t arg_1, int32_t arg_2);
uint32_t ReturnConst_5(void);
uint32_t __fastcall Object_SetPackedId(void * arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
uint32_t __fastcall Map_AreCellsWithinSeparation(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Map_AreCellsWithinAlternateSeparation(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Object_SetPositionAndNotifyCellChange(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Object_SetPositionAndNotifyScripts(uint32_t arg_1, uint32_t arg_2);
void __fastcall Net_QueueArmyObjectUpdate(struct Sarge *obj, int32_t force);
uint32_t __fastcall Net_QueueArmyObjectRecord(uint32_t arg_1, void * arg_2, uint32_t arg_3, uint32_t arg_4);
uint32_t __fastcall Net_QueueArmyCounterEvent(void * arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t Font_FreeGlyphTables(void);
uint32_t Font_InitGlyphTables(void);
uint32_t __fastcall Image_LoadBitmapByName(void * arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
uint32_t __fastcall Image_LoadMaskByName(void * arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
uint32_t SpritePool_Init(void);
void SpritePool_Free(void);
uint32_t __fastcall EffectPool_Init(void *arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
uint32_t Image_FreeWreckSequences(void);
uint32_t __fastcall Effect_SpawnWreckDebrisPair(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t Image_FreeFlashDirections(void);
uint32_t Image_FreeFlameGrid(void);
uint32_t Image_FreeScars(void);
uint32_t Image_FreeOverlaySet(void);
uint32_t Image_FreeSmoke(void);
uint32_t Image_FreeFireGrid(void);
uint32_t Image_LoadParachutes(void);
uint32_t Image_FreeParachutes(void);
uint32_t Image_LoadEffectAssets(void);
uint32_t Image_FreeEffectAssets(void);
uint32_t EffectPools_Update(void);
int32_t EffectPool_CountFireEmitters(void);
int32_t Event_AllocateId(void);
uint32_t Timer_GetTick(void);
uint32_t Timer_ResetClock(void);
uint32_t EventTimers_Nop(void);
uint32_t Timer_InitSlotPool(void);
uint32_t __fastcall Net_SendEvent(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
uint32_t Event_WalkCallbackBuckets(void);
uint32_t __fastcall Event_Post(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, int32_t arg_4, uint32_t arg_5);
uint32_t Event_ResetCallbackBuckets(void);
uint32_t Script_RegisterEventCallbacks(void);
uint32_t Dialog_InitControlsAndFont(void);
uint32_t Display_DeleteGdiObjects(void);
uint32_t __stdcall ProviderDialog_DoDataExchange(uint32_t arg_1);
uint32_t ProviderDialog_GetMessageMap(void);
uint32_t __stdcall ConnectionStatusDialog_DoDataExchange(uint32_t arg_1);
uint32_t ConnectionStatusDialog_GetMessageMap(void);
uint32_t __stdcall NetworkRoleDialog_DoDataExchange(uint32_t arg_1);
uint32_t NetworkRoleDialog_GetMessageMap(void);
uint32_t Dialog131_RunModal(void);
uint32_t Dialog130_RunModal(void);
uint32_t __stdcall HostDialog_DoDataExchange(uint32_t arg_1);
uint32_t HostDialog_GetMessageMap(void);
uint32_t __stdcall JoinDialog_DoDataExchange(uint32_t arg_1);
uint32_t JoinDialog_GetMessageMap(void);
uint32_t __stdcall AudioPreviewDialog_DoDataExchange(uint32_t arg_1);
uint32_t AudioPreviewDialog_GetMessageMap(void);
uint32_t __stdcall ProviderListBox_AddProvider(void * arg_1, void * arg_2, uint32_t arg_3, int32_t arg_4, uint32_t arg_5, int32_t arg_6);
uint32_t __stdcall SessionTree_AddAndSelectSession(int32_t arg_1, uint32_t arg_2, uint8_t arg_3, void * arg_4);
uint32_t SessionTree_ClearSessionMarks(void);
uint32_t SessionTree_FreeSessionPayloads(void);
uint32_t ProviderListBox_FreeProviderItems(void);
void SoundListBox_ClearSounds(void);
uint32_t Font_DeleteGdiFonts(void);
uint32_t __stdcall Vtable4a1770_DoDataExchange_451640(uint32_t arg_1);
uint32_t Vtable4a1770_GetMessageMap_451650(void);
uint32_t __stdcall Vtable4a1848_DoDataExchange_4516e0(uint32_t arg_1);
uint32_t GetMessageMap_4516f0(void);
uint32_t __stdcall Dialog205_DoDataExchange_4517b0(uint32_t arg_1);
uint32_t Dialog205_GetMessageMap_4517d0(void);
uint32_t __stdcall Ret4_Empty_451900(uint32_t arg_1);
uint32_t GetMessageMap_451920(void);
uint32_t __stdcall Game_SelectGreenWinner(uint32_t arg_1, uint32_t arg_2);
uint32_t __stdcall Game_SelectTanWinner(uint32_t arg_1, uint32_t arg_2);
uint32_t __stdcall Game_SelectBlueWinner(uint32_t arg_1, uint32_t arg_2);
uint32_t __stdcall Game_SelectGrayWinner(uint32_t arg_1, uint32_t arg_2);
int32_t __fastcall Action_ResolveItemId(int32_t arg_1, int32_t arg_2);
int32_t __fastcall Token_ComputeContextStart(uint32_t arg_1, int32_t arg_2);
int32_t __fastcall Event_PackItemAndWeapon(int32_t arg_1, int32_t arg_2);
int32_t __fastcall Event_PackItemPair(int32_t arg_1, int32_t arg_2);
int32_t __fastcall Event_PackItemAndArmy(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Script_ParseItemId(void * arg_1, int32_t arg_2, void * arg_3);
uint32_t Script_Nop1(void);
uint32_t Animator_UpdateAll(void);
uint32_t __stdcall Script_NopEventCallbackType1(uint32_t arg_1, uint32_t arg_2);
uint32_t __stdcall Script_NopEventCallbackType2(uint32_t arg_1, uint32_t arg_2);
uint32_t Net_PostArmyStatusEvents(void);
uint32_t __fastcall Pad_MatchesFilter(uint32_t arg_1, void * arg_2);
uint32_t __fastcall Relation_Test(int32_t arg_1, int32_t arg_2, int32_t arg_3);
uint32_t __fastcall Pad_DispatchPendingExit(uint32_t arg_1, int32_t arg_2, uint32_t arg_3, int32_t arg_4);
uint32_t __fastcall Pad_DispatchPendingEnter(uint32_t arg_1, int32_t arg_2, uint32_t arg_3, int32_t arg_4);
uint32_t Script_Nop4(void);
uint32_t Pad_ResetTables(void);
uint32_t Cheat_Occultation(void);
uint32_t Cheat_Omniscient(void);
uint32_t Screen_Shutdown(void);
int TitleScreenState_Handler0c(void);
uint32_t Screen_UpdateFrame(void);
uint32_t Input_PollDevicesAndDispatch(void);
uint32_t __fastcall Screen_HandleKeyPress(int32_t arg_1, int32_t arg_2);
uint32_t Cheat_ClearBuffer(void);
uint32_t __stdcall Game_RestoreInputOnClick(uint32_t arg_1, uint32_t arg_2);
uint32_t __stdcall InputHandlers_NopLButtonUp2(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Game_RestoreInputOnKeyPress(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall Game_RestoreInputOrToggleFlag(int32_t arg_1, int32_t arg_2);
uint32_t CMainFrame_ClearHandlers(void);
uint32_t ScreenFrameInput_Nop1(void);
uint32_t ScreenFrameInput_ReturnOne(void);
uint32_t ScreenFrameInput_Nop2(void);
uint32_t ScreenFrameInput_Nop3(void);
uint32_t Screen_LeaveAndDetach(void);
uint32_t TestState_Handler0c(void);
uint32_t Screen_DispatchInput(void);
uint32_t ScreenFrameInput_ReturnZero(void);
uint32_t __fastcall Screen_AcceptStatsOnReturn(int32_t arg_1, int32_t arg_2);
void Screen_ReleaseImage(void);
uint32_t __stdcall InputHandlers_NopLButtonUp1(uint32_t arg_1, uint32_t arg_2);
uint32_t Label_InitGameStartThunk(void);
uint32_t Label_InitGameStart(void);
uint32_t Label_InitPlayerVsComputerThunk(void);
uint32_t Label_InitPlayerVsComputer(void);
uint32_t Label_InitPlayerCallsignThunk(void);
uint32_t Label_InitPlayerCallsign(void);
uint32_t Label_InitCampaignSelectThunk(void);
uint32_t Label_InitCampaignSelect(void);
uint32_t Label_InitGameOptionsThunk(void);
uint32_t Label_InitGameOptions(void);
uint32_t Label_InitControlOptionsThunk(void);
uint32_t Label_InitControlOptions(void);
uint32_t Label_InitAudioOptionsThunk(void);
uint32_t Label_InitAudioOptions(void);
uint32_t Label_InitSfxVolumeThunk(void);
uint32_t Label_InitSfxVolume(void);
uint32_t Label_InitMusicVolumeThunk(void);
uint32_t Label_InitMusicVolume(void);
uint32_t Label_InitVoiceVolumeThunk(void);
uint32_t Label_InitVoiceVolume(void);
uint32_t Label_InitMissionCompleteThunk(void);
uint32_t Label_InitMissionComplete(void);
uint32_t Label_InitMissionWonThunk(void);
uint32_t Label_InitMissionWon(void);
uint32_t Label_InitMissionFailedThunk(void);
uint32_t Label_InitMissionFailed(void);
uint32_t Label_InitAnyKeyToContinueThunk(void);
uint32_t Label_InitAnyKeyToContinue(void);
uint32_t Label_InitSargeActionsThunk(void);
uint32_t Label_InitSargeActions(void);
uint32_t Label_InitBasicGameActionsThunk(void);
uint32_t Label_InitBasicGameActions(void);
uint32_t Label_InitJoystickButtonsThunk(void);
uint32_t Label_InitJoystickButtons(void);
uint32_t Label_InitRotateRightThunk(void);
uint32_t Label_InitRotateRight(void);
uint32_t Label_InitRotateLeftThunk(void);
uint32_t Label_InitRotateLeft(void);
uint32_t Label_InitRunForwardThunk(void);
uint32_t Label_InitRunForward(void);
uint32_t Label_InitWalkForwardThunk(void);
uint32_t Label_InitWalkForward(void);
uint32_t Label_InitWalkBackwardThunk(void);
uint32_t Label_InitWalkBackward(void);
uint32_t Label_InitTurretRightThunk(void);
uint32_t Label_InitTurretRight(void);
uint32_t Label_InitTurretLeftThunk(void);
uint32_t Label_InitTurretLeft(void);
uint32_t Label_InitFireThunk(void);
uint32_t Label_InitFire(void);
uint32_t Label_InitStopBrakeThunk(void);
uint32_t Label_InitStopBrake(void);
uint32_t Label_InitSlowThunk(void);
uint32_t Label_InitSlow(void);
uint32_t Label_InitMainWeaponThunk(void);
uint32_t Label_InitMainWeapon(void);
uint32_t Label_InitHeavyWeaponThunk(void);
uint32_t Label_InitHeavyWeapon(void);
uint32_t Label_InitSpecialItemThunk(void);
uint32_t Label_InitSpecialItem(void);
uint32_t Label_InitDiveThunk(void);
uint32_t Label_InitDive(void);
uint32_t Label_InitRollLeftThunk(void);
uint32_t Label_InitRollLeft(void);
uint32_t Label_InitRollRightThunk(void);
uint32_t Label_InitRollRight(void);
uint32_t Label_InitRaisePositionThunk(void);
uint32_t Label_InitRaisePosition(void);
uint32_t Label_InitLowerPositionThunk(void);
uint32_t Label_InitLowerPosition(void);
uint32_t Label_InitStandThunk(void);
uint32_t Label_InitStand(void);
uint32_t Label_InitKneelThunk(void);
uint32_t Label_InitKneel(void);
uint32_t Label_InitProneThunk(void);
uint32_t Label_InitProne(void);
uint32_t Label_InitEnterVehicleThunk(void);
uint32_t Label_InitEnterVehicle(void);
uint32_t Label_InitDropItemThunk(void);
uint32_t Label_InitDropItem(void);
uint32_t Label_InitHkThunk(void);
uint32_t Label_InitHk(void);
uint32_t Label_InitAttackThunk(void);
uint32_t Label_InitAttack(void);
uint32_t Label_InitDefendThunk(void);
uint32_t Label_InitDefend(void);
uint32_t Label_InitAirStrikeThunk(void);
uint32_t Label_InitAirStrike(void);
uint32_t Label_InitAirDropThunk(void);
uint32_t Label_InitAirDrop(void);
uint32_t Label_InitReconThunk(void);
uint32_t Label_InitRecon(void);
uint32_t Label_InitFastAttackThunk(void);
uint32_t Label_InitFastAttack(void);
uint32_t Label_InitFastDefendThunk(void);
uint32_t Label_InitFastDefend(void);
uint32_t Label_InitSendThunk(void);
uint32_t Label_InitSend(void);
uint32_t Label_InitUnitScrollThunk(void);
uint32_t Label_InitUnitScroll(void);
uint32_t Widget_InitRegistry(void);
uint32_t WidgetRegistry_ReturnZero(void);
uint32_t WidgetRegistry_Nop(void);
uint32_t Widget_DestroyAll(void);
uint32_t __fastcall Widget_SetFlagsOrReset(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Widget_ClearFlags(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Widget_MatchFlags(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Widget_SetTextOffset(struct Widget * arg_1, void * arg_2);
uint32_t __fastcall Widget_SetFontIndex(struct Widget * arg_1, uint32_t arg_2);
uint32_t __fastcall Widget_SetBackgroundColorIndex(struct Widget * arg_1, uint32_t arg_2);
uint32_t __fastcall Widget_LoadNamedImage(uint32_t arg_1, int32_t arg_2);
uint32_t __fastcall Widget_SetExtraBoxPayload(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Widget_ResetRegisteredChildren(uint32_t arg_1, uint32_t arg_2);
uint32_t WidgetChildren_Nop(void);
uint32_t __fastcall SharedControl_GetMaskedIndex(void * arg_1, uint32_t arg_2);
uint32_t Campaign_FreeFileNames(void);
uint32_t __fastcall Widget_Translate(int32_t arg_1, void * arg_2, int32_t arg_3);
uint32_t Control_InitRegistry(void);
uint32_t SharedControl_DestroyAll(void);
uint32_t __fastcall Control_Create(uint32_t arg_1, uint32_t arg_2, void * arg_3);
uint32_t Control_DestroyAll(void);
uint32_t Screen_ClearHoverAndActiveControls(void);
uint32_t __fastcall Control_SetFlagsOrReset(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Control_ClearFlagsOrReset(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Control_MatchFlags(void * arg_1, uint32_t arg_2);
uint32_t __fastcall Control_SetStateImage(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
int32_t __fastcall Control_GetStateImage(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Control_SetOffset(int32_t arg_1, void * arg_2);
uint32_t __fastcall Control_SetEventHandler(void *a1, uint32_t a2, uint32_t a3);
uint32_t __fastcall Control_ExcludesPoint(struct Control *obj, const void *point);
uint32_t Control_DispatchResetToAll(void);
uint32_t Control_ResetAll(void);
uint32_t SharedControl_CreateFirst(void);
uint32_t SharedControl_CreateSecond(void);
uint32_t SharedControl_CreateThird(void);
uint32_t SharedControl_CreateFifth(void);
uint32_t SharedControl_DestroyFirst(void);
uint32_t SharedControl_DestroySecond(void);
uint32_t SharedControl_DestroyThird(void);
uint32_t SharedControl_DestroyFourth(void);
uint32_t SharedControl_DestroyFifth(void);
uint32_t Screen_GetActiveControl(void);
uint32_t __fastcall Chat_SendLine(int32_t arg_1, int32_t arg_2);
uint32_t Arr6a5058_ForEachCall460a20(void);
uint32_t Obj_FirstDwordBit0(void);
uint32_t Color_GetDarkMagentaName(void);
uint32_t Color_GetMagentaName(void);
uint32_t Window_PostClose(void);
uint32_t PlayerControl_SetRight(void);
uint32_t PlayerControl_SetLeft(void);
uint32_t PlayerControl_SetForwardAndStance(void);
uint32_t PlayerControl_SetRightAndStance(void);
uint32_t PlayerControl_SetLeftAndStance(void);
uint32_t PlayerControl_SetAimRight(void);
uint32_t PlayerControl_SetAimLeft(void);
uint32_t PlayerControl_SetForward(void);
uint32_t PlayerControl_SetForwardLeft(void);
uint32_t PlayerControl_SetForwardRight(void);
uint32_t __fastcall PlayerControl_SetBackward(uint32_t arg_1, uint8_t arg_2);
uint32_t __fastcall PlayerControl_DispatchStance(uint32_t arg_1, uint8_t arg_2);
uint32_t PlayerControl_SetSlow(void);
uint32_t PlayerControl_SetStance(void);
uint32_t PlayerControl_SelectPrimaryWeapon(void);
uint32_t PlayerControl_SelectSecondaryWeapon(void);
uint32_t PlayerControl_SelectSpecialItem(void);
uint32_t PlayerControl_CycleWeaponSlot(void);
uint32_t PlayerControl_SetInputBitEight(void);
uint32_t PlayerControl_RequestFollow(void);
uint32_t PlayerControl_RequestAttack(void);
uint32_t PlayerControl_RequestDefend(void);
uint32_t PlayerControl_RequestImmediateAttack(void);
uint32_t PlayerControl_RequestImmediateDefend(void);
uint32_t PlayerControl_RequestBriefing(void);
uint32_t PlayerControl_ShowMap(void);
uint32_t PlayerControl_RequestScroll(void);
uint32_t PlayerControl_BeginChat(void);
uint32_t PlayerControl_AirParatroop(void);
uint32_t PlayerControl_RequestAirStrike(void);
uint32_t PlayerControl_SelectNextUnit(void);
uint32_t Cursor_LoadColor(void);
uint32_t Mouse_LoadRightAction(void);
uint32_t PlayerControl_ToggleVehicle(void);
void Keyboard_SyncBindingKeys(void);
uint32_t AirSupport_Reset(void);
uint32_t __stdcall AirSupport_StartParachute(uint32_t arg_1);
int32_t AirSupport_DeployParatroopers(void);
uint32_t AirSupport_ApplyEffect(void);
uint32_t __fastcall AirSupport_RequestEvent(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
uint32_t Player_InitTable(void);
struct Screen * __fastcall Screen_Create(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Flags_AddMaskOrClear(void * arg_1, uint16_t arg_2);
uint32_t __fastcall Flags_MatchMask(void * arg_1, uint16_t arg_2);
uint32_t __fastcall Widget_SetImage(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Screen_LoadDescriptorImage(struct Screen * arg_1, uint32_t arg_2);
uint32_t Screen_RedrawActive(void);
int32_t Screen_FindChildInputMode(void);
uint32_t __fastcall Screen_AddChild(struct Screen * arg_1, int32_t arg_2);
uint32_t Screen_OpenOptions(void);
uint32_t CMainFrame_PostClose(void);
uint32_t Input_ApplyControlConfig(void);
uint32_t Screen_Cancel(void);
uint32_t Input_SaveAndReloadJoystickConfig(void);
uint32_t Screen_IgnoreStateCallback(void);
uint32_t Screen_CheckTitleTimeout(void);
uint32_t Screen_AdvanceCampaignPage(void);
uint32_t Screen_AdvanceScenarioPage(void);
uint32_t Screen_IgnoreControlAction(void);
uint32_t Screen_OpenControls(void);
uint32_t Screen_OpenCredits(void);
uint32_t Screen_OpenFirstKeyboardConfig(void);
uint32_t Screen_OpenSecondKeyboardConfig(void);
uint32_t Screen_OpenCustomKeyboardConfig(void);
uint32_t Screen_OpenJoystickConfig(void);
uint32_t Screen_OpenAudioOptions(void);
uint32_t Screen_OpenPlayControls(void);
uint32_t Screen_OpenPlayAudioOptions(void);
uint32_t Screen_OpenPlayAbout(void);
uint32_t Screen_OpenFirstKeyboardConfigAlt(void);
uint32_t Screen_OpenSecondKeyboardConfigAlt(void);
uint32_t Screen_OpenCustomKeyboardConfigAlt(void);
uint32_t Screen_OpenJoystickConfigAlt(void);
uint32_t Screen_ContinueFromOutcome(void);
uint32_t Mission_Retry(void);
uint32_t Mission_SaveAndExit(void);
uint32_t Mission_ContinueFromOutcome(void);
uint32_t CMainFrame_PostCloseAndResetControl(void);
uint32_t __fastcall Input_SetPrimaryBindingRowText(int32_t arg_1, int32_t arg_2, int32_t arg_3);
uint32_t __fastcall Input_SetSecondaryBindingRowText(int32_t arg_1, uint32_t arg_2, int32_t arg_3);
uint32_t Lobby_RefreshFocusedHostScreen(void);
uint32_t Lobby_RefreshFocusedClientScreen(void);
uint32_t __fastcall Lobby_StartCampaign(uint32_t arg_1, uint32_t arg_2);
uint32_t Lobby_ReturnZero1(void);
uint32_t Lobby_ReturnZero2(void);
uint32_t Lobby_RefreshFocusedPlayerLabels(void);
uint32_t Net_SendMapValidationSuccess(void);
uint32_t Lobby_FreeRuleNames(void);
uint32_t Screen_ExpireStartTick(void);
uint32_t Screen_BeginNameEntry(void);
uint32_t LobbyRules_ReturnZero(void);
uint32_t LobbyRules_Nop1(void);
uint32_t LobbyRules_Nop2(void);
uint32_t __fastcall Screen_CallOnChildrenOfGroups(uint32_t arg_1, uint32_t arg_2);
uint32_t Screen_PropagateRedrawFlag(void);
uint32_t Voice_ReturnOne1(void);
uint32_t Voice_ReturnOne2(void);
uint32_t __fastcall Timer_SetEventFlag(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Voice_SetFrequencyBySoundId(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Voice_SetPanBySoundId(int32_t arg_1, uint32_t arg_2);
uint32_t __fastcall Voice_GetIndexOffset(int32_t arg_1, int32_t arg_2);
uint32_t __fastcall Voice_SetChainNextBySoundId(int32_t arg_1, uint32_t arg_2);
uint32_t Voice_GetVolume(void);
uint32_t Voice_GetSetting(void);
uint32_t Voice_FreeTexts(void);
uint32_t __fastcall Voice_CreateChannel_Thunk(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
uint32_t Audio_GetVoiceStartAudible(void);
uint32_t Audio_ToggleVoiceStartAudible(void);
uint32_t Audio_ReturnZero(void);
uint32_t Stats_InitPlayers(void);
uint32_t Stats_ShutdownStub(void);
uint32_t Player_GetSelectedIndex(void);
uint32_t Stats_CopyStoredStats(void);
uint32_t __fastcall Stats_LoadSaveChunk(uint32_t arg_1, uint32_t arg_2);
uint32_t __fastcall File_IsSaveMissing(const char *name);
uint32_t __fastcall Stats_HasMissionSave(int32_t arg_1, uint32_t arg_2);
uint32_t Progress_MarkCampaignsAndScenarios(void);
uint32_t Stats_ReturnZero(void);
uint32_t Cheat_Succumb(void);
uint32_t Game_FireArmyWinsEventIfSubstateOne(void);
uint32_t Cheat_CycleAllahMode(void);
uint32_t Cheat_AdvanceCounter(void);
uint32_t Cheat_Aeroballistic(void);
uint32_t Cheat_Invulnerable(void);
uint32_t Cheat_Paralysis(void);
uint32_t Cheat_ToggleFlag(void);
uint32_t Cheat_Pyromancer(void);
uint32_t Cheat_Plethora(void);
uint32_t Cheat_Kahuna(void);
uint32_t Input_InstallBindingOverride(void);
uint32_t Input_RestoreBindingOverride(void);
uint32_t __fastcall Viewport_SetOverrideCenter(uint16_t arg_1, uint16_t arg_2);
uint32_t __stdcall Event_ReturnFour(uint32_t arg_1);
uint32_t ViewportKeyBindings_Nop1(void);
uint32_t ViewportKeyBindings_Nop2(void);
uint32_t ViewportKeyBindings_Nop3(void);
uint32_t ViewportKeyBindings_Nop4(void);
uint32_t Movie_LoadSystemPalette(void);
uint32_t __stdcall Movie_MarkFramePending(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
uint32_t Movie_PostPlaybackEnd(void);
uint32_t Movie_StopActivePlayback(void);
uint32_t Movie_ClearActivePlayer(void);
uint32_t Movie_CreateFrameSurface(void);
uint32_t MaskedObjects_FreeAll(void);
uint32_t __fastcall Net_QueueDamageMessage(void * arg_1, uint32_t arg_2, uint32_t arg_3, void * arg_4);
const char * __fastcall Game_GetStateName(int state);
const char * __fastcall Game_GetSubstateName(int sub_state);
void Game_InitStatic(void);
void Game_ConstructStatic(void);
void Game_RegisterStaticDestructor(void);
void Game_DestroyStatic(void);
void Net_InitPacketBuffers(void);
void Game_Nop2(void);
uint32_t __fastcall Control_SetState(struct Control *obj, uint32_t state);
uint32_t __fastcall Audio_SetChannelVolumePercent(int32_t id, int32_t level, int32_t arg);
uint32_t __fastcall Rect_Intersect(const struct tagRECT *a, const struct tagRECT *b, struct tagRECT *out);
int32_t __fastcall Audio_CreateChannel(uint32_t ecx, int32_t edx, uint32_t a, uint32_t flags);
int32_t __fastcall Audio_PlaySfxAtObject(int32_t id, int32_t b);
uint32_t __fastcall DirectDraw_ShowError(const char *text, int32_t code);
uint32_t __fastcall Math_GetPointAngle(const int16_t *from, const int16_t *to);
void Audio_StopAndFreeAll(void);
uint32_t __fastcall ActionState_SetSpriteRow(struct ActionState *obj, int32_t row);
int32_t __fastcall ActionState_GetSequenceActionFromSecondArgument(int32_t unused, const struct ActionState *obj);
int32_t __fastcall Progress_FindScenarioIndex(const struct AiDefaultRecord *rec, uint32_t key);
int32_t __fastcall Progress_FindMissionIndex(const struct AiDefaultSubRecord *sub, uint32_t key);
struct AiDefaultLeafRecord * __fastcall Progress_FindMission(struct AiDefaultSubRecord *sub, uint32_t key);
int32_t __fastcall Audio_StartSoundAtPercent(int32_t id, int32_t b);
void Armies_UpdateOrdersAndSightings(void);
void __fastcall Sprite_ActivateChain(struct Sprite *obj, int32_t all);
void __fastcall Sprite_DeactivateChain(struct Sprite *obj, int32_t all);
void __fastcall Sprite_SetNextSequenceAndAngle(struct Sprite *obj, int32_t a, int32_t b);
void __fastcall Sprite_RestartSequence(struct Sprite *obj, int32_t a, int32_t b);
void __fastcall Sprite_SetSpeedMode(struct Sprite *obj, int32_t mode, int32_t value);
void Sprites_ReleaseUnitCatalogs(void);
struct Trooper * __fastcall ArmyItem_FindNearestLivingTrooper(struct ArmyItem *item, void *p);
struct HDC__ * Surface_GetBackDc(void);
void __fastcall Rle_BlitLongOffsets(int32_t x, int32_t y, const uint8_t *data, uint32_t skip, int32_t row0, uint32_t width, int32_t row1);
void __fastcall Rle_BlitShortOffsets(int32_t x, int32_t y, const uint8_t *data, uint32_t skip, int32_t row0, uint32_t width, int32_t row1);
void __fastcall Rle_BlitRemappedShortOffsets(int32_t x, int32_t y, const uint8_t *data, uint32_t skip, int32_t row0, uint32_t width, int32_t row1, const uint8_t *remap);
void __fastcall ArmyItem_SetTargetAndNotify(struct ArmyItem *item, uint32_t v);
void PlayState_UpdateArmyFrame(void);
void __fastcall Vector_ClampLength(int16_t *x, int16_t *y);
void __fastcall Surface_PlotBackIndex(int32_t x, int32_t y);
void __fastcall Viewport_AddClampedCenterDelta(int32_t dx, int32_t dy);
void PlayState_UpdateFrame(void);
void Viewport_UpdateRectFromCenter(void);
void __fastcall Map_CountFootprintAndBlockedCells(uint32_t n, const struct FootprintMask *m, int32_t *count, int32_t *blocked);
uint32_t __fastcall FootprintMask_ContainsCell(int32_t x, int32_t y, const struct FootprintMask *m);
void Vehicle_ReleaseSprites(void);
void __fastcall Viewport_AddShakeByDistance(const int16_t *pt, int32_t strength);
void __fastcall Pixels_CopyWithRemap(uint8_t *dst, const uint8_t *src, const uint8_t *remap, int32_t n);
int32_t Surface_ClearPrimary(void);
void __fastcall Sprite_CreateObject(int32_t ecx, int32_t edx, struct Sprite *obj, uint32_t arg);
void __fastcall Globals4fdfb8_SetValuesKeepingPrevious(int32_t a, int32_t b, int32_t c);
void __fastcall Sprite_InitSequenceAndPosition(struct Sprite *obj, int32_t x, int32_t y, int16_t *header, int32_t start, int32_t row, int32_t mode);
void Audio_MuteSfx(void);
void __fastcall Surface_FillPrimaryRect(const struct tagRECT *rect, uint32_t edx);
int32_t __fastcall Text_GetPrimaryWidth(const char *text, int32_t font);
void __fastcall Image_BlitToPrimary(struct Image *obj, int32_t x, int32_t y);
int32_t __fastcall Text_MeasureOnPrimary(const char *text, int16_t *out, int32_t font);
uint32_t __stdcall Display_RestoreLostSurfaces(uint32_t flag);
int32_t __fastcall Audio_PlayNewSound(int32_t id, uint32_t dx, int32_t loop);
void Army_ResetStorage(void);
void __fastcall Text_MeasureOnDc(struct HDC__ *hdc, const char *text, struct tagSIZE *size);
void Audio_FreeFinishedSfx(void);
void __stdcall Path_Normalize(CString *path);
void Map_ReloadLostTileSurface(void);
int32_t Surface_LockBack(void);
void __fastcall StringSlots_StoreString(const char *text, int32_t slot);
uint32_t Cursor_DrawSoftwareImage(void);
void Cursor_RestoreBackground(void);
void Cursor_SaveBackground(void);
struct Weapon * __fastcall Weapon_Init(struct Weapon *obj, int32_t type, int32_t count);
long __fastcall DSBuffer_GetFrequency(struct IDirectSoundBuffer *buf, unsigned long *frequency);
long __fastcall DSBuffer_SetFrequency(struct IDirectSoundBuffer *buf, unsigned long frequency);
long __fastcall DSBuffer_GetVolume(struct IDirectSoundBuffer *buf, long *volume);
long __fastcall DSBuffer_SetVolume(struct IDirectSoundBuffer *buf, long volume);
long __fastcall DSBuffer_GetPan(struct IDirectSoundBuffer *buf, long *pan);
long __fastcall DSBuffer_SetPan(struct IDirectSoundBuffer *buf, long pan);
int32_t __fastcall Sprite_FillCellMaskFromBounds(struct Sprite *obj, struct CellMask *mask);
int32_t __fastcall Bitmap_CopyIndexedPixels(uint8_t *dst, int32_t dst_pitch, const uint8_t *src, int32_t width, int32_t height, const uint8_t *table);
void __fastcall Vehicle_BuildFootprint(int32_t angle, int32_t type, uint32_t pos, struct FootprintMask *mask);
int Dialog_ShowError(const char *fmt, ...);
void __fastcall Rle_FillMaskedPixels(int32_t x, int32_t y, const uint8_t *shape, uint32_t left, uint32_t first_row, uint32_t right, uint32_t end_row, uint32_t colour);
int32_t __fastcall Rect_OffsetAndClip(const struct tagRECT *r, int32_t *px, int32_t *py, struct tagRECT *out);
void __fastcall Rle_RemapMaskedPixels(int32_t x, int32_t y, const uint8_t *shape, uint32_t left, uint32_t first_row, uint32_t right, uint32_t end_row);
void __fastcall Sprite_SetFrameCallback(struct Sprite *obj, void (*callback)(struct Sprite *), uint32_t a, uint32_t b);
void __fastcall Sprite_SetNextSequence(struct Sprite *obj, int32_t v);
uint32_t Map_FreeCellBuffers(void);
uint32_t __fastcall Viewport_SetClampedCenter(int32_t x, int32_t y);
uint32_t __fastcall ObjectId_SnapPositionToCellCenter(int32_t id, const uint32_t *fallback);
uint32_t __fastcall Sprite_ForceRelinkCells(void *p, uint32_t edx_in);
void __fastcall Sprite_SetLookupId(void *p, int32_t value);
uint32_t __fastcall Army_SetAffiliation(int32_t a, int32_t b, uint32_t value);
void __fastcall Sprite_QueueTargetAngle(void *p, int32_t v);
void Audio_MuteVoice(void);
void Audio_MuteMusic(void);
uint32_t __fastcall Audio_AddActiveSound(int32_t id, int32_t handle, uint32_t flags);
uint32_t __fastcall Registry_WriteString(void *hkey, char *name, void *data, uint32_t size);
uint32_t __fastcall Registry_QueryValue(void *hkey, char *name, void *data, void *size);
uint32_t __fastcall Viewport_CenterOnSprite(void *p, int32_t flag, int32_t a, int32_t b);
void PlayState_DispatchStartupEvent(void);
uint32_t Surface_TryLockBack(void);
void Surface_LockMapPixels(void);
uint32_t __fastcall Progress_SavePlayer(int32_t row, uint32_t dx, uint32_t a, uint32_t b);
uint32_t __fastcall Object_HasArmySighting(int32_t index, struct Sarge *obj);
uint32_t __fastcall Object_DispatchDamageByType(struct ObjectHeader *obj, int32_t value, int32_t a, uint32_t *b, uint32_t c);
uint32_t __fastcall Explosion_StartAtShortPoint(uint32_t cx, uint32_t dx, uint32_t s1, uint32_t s2, uint32_t s3, uint32_t s4, uint32_t s5, uint32_t s6, uint32_t s7, uint32_t s8);
uint32_t __fastcall Trooper_SetMode(struct Trooper *unit, int32_t value, uint32_t arg);
void __fastcall Army_ApplyScenarioDeployments(int32_t army, int32_t group);
uint32_t __fastcall Sarge_SelectWeapon(struct Sarge *obj, int32_t index);
struct SpriteSlot * SpritePool_Append(void);
uint32_t __fastcall MapObject_SetPosition(struct MapObject *rec, int16_t *pos);
int32_t __fastcall Sarge_TurnFromInput(struct Sarge *obj, int32_t mode);
uint32_t __fastcall Bitmap_ConvertFromStream(uint32_t file, uint32_t output);
uint32_t __fastcall Palette_LoadSystemPalette(char *name, struct PalettePair *out);
uint32_t __fastcall Sarge_TeleportAndCenterViewport(struct Sarge *obj, uint32_t x, uint16_t y);
uint32_t __fastcall Army_GetAffiliation(int32_t a, int32_t b);
uint32_t __fastcall ActionState_HasCompletedSequence(int32_t code, struct ActionState *obj);
uint32_t Audio_DispatchSfxToggle(void);
uint32_t __fastcall Template_FindByTypeAndIndex(uint32_t type, uint32_t arg2);
void Audio_DispatchMusicToggle(void);
uint32_t Map_SelectFile(void);
int16_t __fastcall Short_ClampRange(int16_t value, int16_t lo, int16_t hi);
uint32_t __fastcall Surface_PlotBackColor(const struct tagPOINTS *point, uint32_t color);
uint32_t Audio_Update(void);
int32_t __fastcall Deployment_PlaceRecords(void *records, int32_t count, int32_t restore);
uint32_t __fastcall Rle_EncodeLongOffsets(const uint8_t *pixels, uint8_t **out, int32_t width, int32_t height, int32_t unused, const uint8_t *remap);
uint32_t Cpu_DetectSpeed(void);
uint32_t __fastcall Rle_EncodeShortOffsets(const uint8_t *bits, struct ConvertedBitmap *out, int32_t width, int32_t height, uint32_t unused, const uint8_t *remap);
uint32_t Audio_ToggleMusic(void);
uint32_t Map_SelectDebugModeOne(void);
uint32_t Map_SelectDebugModeFour(void);
uint32_t __fastcall Music_ReadFromStart(struct MusicChannel *rec, void *dest, uint32_t size);
uint32_t __fastcall Sprite_ProjectPosition(struct Sprite *obj, uint32_t dir, int32_t speed);
uint32_t Progress_GetCurrentCampaignId(void);
int32_t __fastcall File_FindChunk(struct FileStream *f, int32_t tag);
uint32_t __fastcall Net_MarkSequenceRequested(struct NetPlayerRecord *rec, uint32_t value);
uint32_t __fastcall Vehicle_SetWeaponCount(int32_t ecx, uint32_t edx);
int32_t __fastcall Object_TraceFireHeight(uint32_t unit_address, uint32_t unused_edx);
uint32_t __fastcall Sarge_Deploy(void *unit, void *point, int16_t angle, int32_t named);
int32_t Sarge_GetHealthPercent(void);
uint32_t __fastcall Object_IsVisibleToArmy(uint32_t index, void *object);
uint32_t __fastcall Map_CollectCellsInRings(void *unit, int32_t start_cell, int32_t ring_count, CellCallback44aca0 callback);
uint32_t Image_LoadWreckSequences(void);
uint32_t Image_LoadFlameGrid(void);
uint32_t __fastcall Control_DispatchEvent(struct Control *self, uint32_t event);
uint32_t __fastcall Outcome_BuildBitmapFilename(int32_t mission_won, int32_t single_player);
uint32_t __fastcall Grid_ClearCellTrigger(void *owner, uint32_t cell_index, uint32_t unused);
uint32_t __fastcall Net_QueueArmyObjectDamage(struct DamageableObject *object, uint32_t damage, uint32_t damage_type, const struct PositionPair *position, uint32_t attacker_id);
uint32_t __fastcall Effect_SpawnFire(void *point, int32_t slot_type);
void * __fastcall Stats_GetMissionRecord(int32_t player_index, uint16_t mission_id);
uint32_t MaskedObjects_AppendRecord(void);
void Game_UpdateFrame(void);
uint32_t __fastcall Object_SetName(int32_t ecx, char *edx);
uint32_t __fastcall TargetNode_UpdateFlags(struct TargetNode *node, uint32_t mask, int32_t clear);
int32_t __fastcall Image_LoadBitmap(struct Image *img, const char *name, uint32_t flags);
uint32_t Armies_RefreshTargets(void);
uint32_t Armies_SnapshotSightings(void);
uint32_t __fastcall Net_DispatchBatchMessages(struct NetConnection *conn, uint32_t sender_player_id);
uint32_t __fastcall Widget_SetBoxPayload(int32_t widget, uint32_t payload);
uint32_t __fastcall TargetNode_GetTargetPosition(int32_t trooper, uint32_t unknown_unused_argument);
uint32_t __fastcall Surface_DrawBackLine(struct Point16 *from, struct Point16 *to, unsigned long color, int32_t clip);
int32_t __fastcall Sfx_FreeByWaveSlot(int32_t wave_slot, uint32_t unused_edx);
uint32_t __fastcall Deployment_RestoreVehicleAmmo(void *deployments, int32_t deployment_count, uint32_t unknown_unused_argument);
uint32_t __fastcall ArmyItem_IssueSelectedOrder(struct Sarge *a1, int32_t a2, uint32_t a3, struct Sarge *a4, uint32_t a5);
int32_t __fastcall ObjectId_ComparePositionDistances(uint32_t first_object_id, uint32_t second_object_id, int32_t position_selector);
uint32_t Overlay_ShowMap(void);
uint32_t Mouse_ToggleRightAction(void);
uint32_t __fastcall String_CopyBeforeFirstDot(char *dest, char *src);
uint64_t __fastcall Sprite_ProjectSequenceDisplacement(struct Sprite *obj, int32_t sequence_id, int32_t row, int32_t mode);
uint32_t __fastcall Sprite_LinkChild(struct Sprite *ecx, struct Sprite *edx);
uint32_t __fastcall ArmyItem_SetDword6cWord70(struct ArmyItem *item, uint32_t *src, uint16_t value);
int32_t Dialog_RunLobbySetupLoop(void);
struct MapObject * __fastcall Map_FindObjectAtCoordinates(int16_t x, int16_t y, int32_t group);
struct MapObject * __fastcall Map_FindObjectAtPoint(const int16_t *point, int32_t index);
int32_t __fastcall Sprite_BuildCellMaskFromSurface(struct Sprite *obj, struct CellMask *mask);
uint32_t __fastcall Music_ReadNext(struct MusicChannel *rec, void *dest, uint32_t size, uint32_t mark);
void __fastcall Vehicle_RampRequestedSpeed(struct Vehicle *self_, int32_t request);
uint32_t __fastcall Army_AllocateVehicle(uint32_t army_index, int32_t type);
uint32_t __fastcall Vehicle_Deploy(struct Vehicle *obj, int16_t *point, int16_t angle);
uint32_t __fastcall Vehicle_DeployAndNotify(uint32_t vehicle, uint32_t deploy_point, uint32_t deploy_angle);
int32_t __fastcall Vehicle_CollectFootprintHits(struct Vehicle *obj, struct FootprintMask *mask, int32_t *cells);
uint32_t Progress_CommitSelection(void);
uint32_t __fastcall Army_GetSlotPairCount(int32_t army_index, int32_t other_army);
uint32_t __fastcall ArmyItem_SetDeployment(struct ArmyItem *item, uint32_t *packed_position_ptr, uint16_t deploy_angle);
uint32_t __fastcall ArmyItem_SetOrder(int32_t item_address, int32_t order_type, uint32_t target_position, int32_t target_address, uint32_t idle_order, uint32_t travel_target_mode, uint32_t arrival_target_mode, uint32_t event_argument, uint32_t event_id);
uint32_t Sprites_LoadUnitCatalogs(void);
uint32_t __fastcall ArmyItem_Init(int32_t army_index, struct ArmyItem *item, uint32_t arg3);
uint32_t __stdcall Joystick_ConfigureEnumeratedDevice(int32_t instance_ptr, void * input_interface);
int32_t __fastcall Scenario_ParseArmyDeployments(struct ScenarioArmy *out, const uint8_t *data);
uint32_t Keywords_ReadQuotedField(void);
uint32_t __stdcall Net_RemoveAndCompactSlot(int32_t id);
int32_t __fastcall SpriteCatalog_LoadFile(char *path, uint32_t flags);
void __fastcall Path_BuildWaypoints(uint32_t id, uint32_t flags, uint32_t from, uint32_t to, struct PathResult *result, uint32_t arg4);
void __fastcall Path_SearchCellChain(uint32_t from, uint32_t to, uint32_t unused, uint32_t *out);
void __fastcall DrawList_InsertSprite(struct Sprite *obj, const struct tagRECT *rect);
uint32_t __fastcall DamageRect_Append(uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t __fastcall Net_RecordRoundTrip(struct NetPlayerRecord *rec, uint32_t value);
uint32_t __fastcall Net_MarkSequenceResent(struct NetPlayerRecord *rec, uint32_t value);
uint32_t __fastcall Net_ClearReceiveSequenceMark(struct NetPlayerRecord *rec, uint32_t value);
uint32_t __fastcall ActionState_SetSpriteDirection(uint32_t value, struct ArmyItem *item);
uint32_t __fastcall TargetGrid_ListOffsetCells(int32_t base, int32_t key, void *out);
uint32_t __fastcall Object_ComputeFirePoint(struct Sarge *obj, struct tagPOINTS *out);
uint32_t __fastcall Sarge_DeployAndCenterViewport(struct Sarge *self, uint32_t other, uint32_t deploy_data);
void Image_LoadFireGrid(void);
uint32_t __fastcall Control_SetStateBounds(struct Control *obj, uint32_t type, struct Bounds *src);
uint32_t __fastcall Control_LoadStateImage(struct Control *obj, char *name, uint32_t index);
uint32_t __fastcall Progress_WriteSaveFile(uint32_t filename, uint32_t key, int16_t leaf_key, int32_t bump);
uint32_t __fastcall Progress_LoadCampaignFlags(struct AiDefaultRecord *self, const struct Entry46b0e0 *table, int32_t count);
uint32_t __fastcall Audio_StartSfxAtObject(int32_t id, uint32_t object);
int32_t __fastcall Rle_EncodeTerminatedRows(void *dst_arg, void *src_arg, int32_t width, uint32_t height_arg, uint32_t match_arg, uint32_t remap_arg, uint32_t size);
uint32_t __fastcall Point_ClampToRect(struct SignedPoint *point, struct Record404e70Rect *rect);
uint32_t __fastcall Surface_PlotClippedPrimaryColor(const struct tagPOINTS *viewport_point, uint32_t color);
uint32_t Map_SelectDebugModeFive(void);
uint32_t __fastcall Game_ToggleCombinedCheat(uint32_t ecx, uint32_t edx);
int32_t __fastcall Map_FindObjectBoundsAtPoint(uint32_t point, int32_t group_index);
uint32_t __fastcall Map_CollectRectCellIndices(const struct DrawBounds *rect, int32_t *dst, int32_t limit);
uint32_t __fastcall Map_ReadMovementCellAhead(void *point, int16_t heading);
uint32_t __fastcall Sfx_PlayByWaveSlot(int32_t wave_slot, uint32_t unused);
uint32_t __fastcall Map_CountFootprintAndOccupiedCells(uint32_t unknown_forwarded_argument, int32_t footprint, void *covered_count_out, void *blocked_count_out);
int32_t __fastcall Scenario_ParseGroups(char *input_arg, uint32_t cursor_arg);
uint32_t Keyword_TARGET(void);
uint32_t Keyword_COMPOSITION(void);
void Mission_ReadToken(void);
void Mission_ReadAdditionalToken(void);
int32_t __fastcall ObjectId_GetLinkedPositionAddress(uint32_t object_id, int32_t position_selector);
uint32_t __fastcall MapObject_ApplyDamageAndNotify(int32_t map_object, int32_t damage_amount, uint32_t damage_type, uint32_t impact_point, int32_t enable_area_damage, uint32_t source_id);
uint32_t __fastcall Net_ResetPlayerRecord(struct NetPlayerRecord *self, int32_t mode);
uint32_t __fastcall Net_CheckResendInterval(int32_t this_, int32_t id);
uint32_t __fastcall Net_QueueVehicleDamage(const uint32_t *object_id_ptr, uint32_t damage, uint32_t damage_type, const struct PositionPair *position);
uint32_t __fastcall Explosion_StartNextSprite(uint32_t start, uint32_t x_low, int32_t y, int32_t arg);
uint32_t __fastcall Net_DecodeTrooperDelta(void *data, struct ArmyItem *item);
uint32_t __fastcall Trooper_CheckTargetWithDelay(struct Trooper *obj, struct Sarge *target);
uint32_t __fastcall Trooper_TestFireAction(struct Trooper *self_, uint16_t height);
uint32_t __fastcall Image_RemapClippedCentered(const uint16_t *image, uint32_t remap, int32_t x, int32_t y);
uint32_t Deployment_SelectCursorImage(void);
uint32_t Input_ActivateAtCursor(void);
uint32_t Dashboard_SetFirstEntryLatch(void);
uint32_t Movie_OpenSubrecordMovie(void);
uint32_t Movie_ExitCredits(void);
uint16_t __fastcall Buffer_ReadWord(const uint8_t *base, uint32_t byte_offset);
uint32_t __fastcall Sarge_GetSteppedHeading(struct Sarge *obj, uint32_t step);
uint32_t __fastcall Trooper_MapWeaponActionCode(const struct Trooper *obj, uint16_t height);
int32_t __fastcall Font_FindGlyph(int32_t table_index, char glyph);
int32_t SpritePool_Compact(void);
int32_t __fastcall EffectPool_Remove(struct EffectPool *pool, struct EffectSlot *entry);
uint32_t Image_FreeDebrisSequences(void);
int32_t __fastcall RecordType6_Update(uint32_t slot_index, struct EffectSlot *entry, void *pool);
uint32_t __stdcall Timer_ScheduleCounterEvent(uint32_t unknown_unused_argument_1, uint32_t unknown_unused_argument_2);
uint32_t __stdcall SessionTree_AddPlayer(uint32_t player_id, uint32_t player_type, struct Sarge *player_descriptor, uint32_t enum_flags, void *tree_handle);
uint32_t __fastcall Animator_DispatchEventCallback(uint32_t event_type, uint32_t event_id, uint32_t unused_arg_3, uint32_t animator);
uint32_t Script_Free(void);
uint32_t Pad_FreeNames(void);
uint32_t Screen_EnterWithGdiSurface(void);
uint32_t __fastcall Control_GetStateColor(struct Control *control, uint32_t state_index);
uint32_t Cursor_ToggleColor(void);
uint32_t Lobby_OpenFromMultiplayerDialog(void);
uint32_t __fastcall Player_CancelNameEntry(int32_t control_address, uint32_t unused_edx);
uint32_t __fastcall Group_SetIntegerText(struct Widget *group, uint32_t integer);
uint32_t __fastcall Net_ReportRemoteMapError(int32_t error_code, uint32_t map_name);
void Voice_Shutdown(void);
uint32_t __fastcall Progress_FindSaveCountById(uint16_t key, void *table, int32_t count, uint8_t *out);
uint32_t Cheat_Telekinetic(void);
uint32_t __fastcall Viewport_ApplyOverrideCenterDelta(uint32_t point_x, uint32_t point_y, uint32_t unknown_unused_argument);
int32_t __fastcall Image_InitFromDib(struct Image *self, uint32_t dib, uint32_t src, struct ConvertedBitmap *rec, uint32_t table);
uint32_t __fastcall Vehicle_AdjustAngleDelta(int32_t vehicle_pointer, uint32_t turn_command);
uint32_t Game_UpdateInputDelay(void);
uint32_t __fastcall ObjectId_Unpack(uint32_t id, uint32_t *out_26, uint32_t *out_22, uint32_t *out_16, uint32_t *out_0);
uint32_t __fastcall MapObject_PlayDamageSfx(int32_t rec, int32_t a2, int32_t event);
uint32_t __fastcall Net_QueueTrooperDamage(struct Trooper *trooper, uint32_t damage, uint32_t damage_type, const int16_t *impact_position, uint32_t attacker_id);
uint32_t Audio_LoadSettingsAndOpen(void);
uint32_t Audio_FreeAll(void);
uint32_t __fastcall Audio_StepChannelVolume(int32_t handle, uint32_t step_count);
void Audio_FreeTestSounds(void);
uint32_t __fastcall Viewport_ClipLine(struct tagPOINTS *first, struct tagPOINTS *second);
uint32_t __fastcall Surface_DrawBackOutline(int32_t x1, int32_t y1, int32_t x2, int32_t y2);
uint32_t __fastcall Gdi_DrawLine(void *dc, void *start_point, void *end_point, uint32_t color, int32_t subtract_origin);
uint32_t __fastcall Surface_PlotClippedBackColor(const struct tagPOINTS *viewport_point, uint32_t color);
uint32_t __fastcall Surface_DrawPrimaryLine(const struct tagPOINTS *a, const struct tagPOINTS *b, unsigned long color, int32_t convert);
uint32_t __fastcall Surface_PlotPrimaryColorGdi(uint32_t *viewport_point, uint32_t color);
uint32_t __fastcall Rle_BlitTerminatedRows(void *destination, int32_t pitch, void *stream, int32_t row_count);
uint32_t __fastcall Rle_BlitRemappedTerminatedRows(uint8_t *dest, int32_t stride, const uint8_t *src, int32_t rows, const uint8_t *table);
uint32_t __fastcall Rle_BlitClippedRemappedRows(uint8_t *dest, int32_t pitch, const uint8_t *src, struct tagRECT *clip, const uint8_t *table);
uint32_t Map_ClearDebugMode(void);
uint32_t Map_SelectDebugModeThree(void);
void Map_AppendObjectSlots(void);
uint32_t __fastcall MapObject_UpdateCellGrids(struct MapObject *rec, void *prev, uint32_t value);
uint32_t __fastcall Sprite_BuildCellMaskFromPixels(int32_t sprite, void *mask_output);
uint32_t __stdcall Cheat_StartExplosionAtScreenPoint(uint32_t a1, int32_t a2);
uint32_t __fastcall Sprite_TestPointAgainstBounds(struct Sprite *obj, const int16_t *point);
int32_t __fastcall Sprite_FindHighestCellByte(struct Sprite *obj, struct CellByteMap *grid);
uint32_t __fastcall Viewport_MergeShake(int32_t duration, uint32_t velocity_x, uint32_t velocity_y, int32_t amplitude);
void Sfx_Shutdown(void);
uint32_t Music_Shutdown(void);
uint32_t __fastcall Music_SetVolume(int32_t handle, uint32_t volume);
uint32_t __fastcall Music_GetIndexOffset(int32_t sound_id, int32_t index_delta);
uint32_t Text_InitFontsAndGlyphs(void);
uint32_t __fastcall Text_DrawOnSurface(void *surface, uint32_t x, int32_t y, char *text, int32_t font, void *size);
uint32_t __fastcall Text_CreateFont(char *face_name, int32_t height, uint32_t flags);
void Math_BuildDirectionTables(void);
uint32_t __fastcall Object_SetBiasedTag(struct Sarge *obj, uint32_t tag);
uint32_t __fastcall Sprite_SetPositionAndAngle(struct Sprite *obj, uint32_t x, uint16_t y, uint32_t facing);
uint32_t __fastcall Sarge_SetPairedByteAndWord(int32_t object_pointer, uint8_t paired_byte, uint16_t word_value);
uint32_t __fastcall Sprite_AdvancePosition(struct Sprite *obj, int32_t use_stamp, int32_t turn);
uint32_t __fastcall Sprite_AdvanceFrame(struct Sprite *obj, int32_t sequence_id, int16_t row, uint32_t unused);
uint32_t __fastcall Vehicle_TurnTurret(struct Vehicle *obj, int32_t cmd, int32_t ref);
uint32_t __stdcall Geometry_TestCrossProductSign(uint32_t a1, uint32_t a2, uint32_t a3);
void Geometry_BuildFootprintSpans(void);
uint32_t __fastcall FootprintMask_SubtractOverlap(struct FootprintMask *base_mask, struct FootprintMask *source_mask, struct FootprintMask *dest_mask);
uint32_t Vehicle_LoadSprites(void);
uint32_t __fastcall Vehicle_GetWeaponOrigin(struct Vehicle *self, int16_t *out);
uint32_t __fastcall Vehicle_IsFootprintClear(void *pos, int32_t angle, int32_t type);
uint32_t __fastcall Vehicle_HasArmyEntryInFootprint(void *deploy_point, int32_t facing_angle, uint32_t vehicle_type);
uint32_t __fastcall ArmyItem_AdvancePositionAndAnimation(struct ArmyItem *self, uint16_t x, uint16_t y);
uint32_t __fastcall Object_IsHeightAtLeast(uint32_t object, uint32_t min_weight);
uint32_t Palette_BuildNearestColorRemaps(void);
void Progress_SelectLastMarkedEntries(void);
void Armies_UpdateScriptPads(void);
uint32_t Armies_UpdateMovement(void);
uint32_t Army_ForEachItemRunArmyItem4373c0(void);
uint32_t __fastcall Army_AllocateRoster(uint32_t army_index, int32_t slot_addr);
void __fastcall Army_NameParatroopers(int32_t army_index, int32_t slot_addr, int32_t army_addr, int32_t count);
uint32_t __fastcall Army_IncrementSlotPairCount(int32_t army_index, int32_t other_army);
void __fastcall ArmyItem_DeployAndNotify(struct ArmyItem *item, uint32_t *deploy_position, uint32_t deploy_angle, uint32_t target_mode);
uint32_t Armies_ResetOrders(void);
uint32_t __fastcall Army_IssueItemOrders(struct ArmyItem *item, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
struct ArmyItem * __fastcall Army_ClaimReserveItem(int32_t army_index, int32_t slot_index);
int32_t __fastcall Army_CountSlotItems(uint32_t army_index, int32_t slot_index);
uint32_t __fastcall ArmyItem_Reset(uint32_t army_index, uint32_t item_type, int32_t item_address);
uint32_t __fastcall ArmyItem_CreateTroopers(struct Sarge *self, int32_t count_override);
uint32_t Armies_UpdateDeployedItemPositions(void);
uint32_t Armies_RecordSightings(void);
uint32_t Armies_DispatchNewSightingEvents(void);
uint32_t __fastcall ArmyItem_EnterVehicle(struct ArmyItem *a1, struct ArmyItem *a2);
uint32_t __fastcall ArmyItem_ExitVehicle(struct ArmyItem *self, uint32_t deploy_angle, uint32_t exit_position);
uint32_t __fastcall Order_SetObjectDestination(int32_t id, uint32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5, uint32_t arg6, uint32_t arg7, int32_t arg8, int32_t arg9);
uint32_t __fastcall Deployment_DeployById(int32_t id, uint32_t arg2, uint32_t point, uint32_t from_id);
uint32_t __fastcall Army_ApplyFollowOrderToItems(int32_t army_selector, uint32_t target_object_id, uint32_t travel_target_mode, uint32_t arrival_target_mode, uint32_t event_arg, uint32_t event_id);
uint32_t __fastcall Event_PlaySoundAtObject(const uint32_t *fallback_pos, int32_t obj_id, int32_t sound_code);
uint32_t __fastcall Army_UpdateSlotPairCountOrIcons(int32_t first_slot_code, int32_t second_slot_code, int32_t update_mode);
int32_t __fastcall Armies_FindTrooperAtCell(int32_t cell_x, int32_t cell_y);
void Mouse_ReleaseCaptureAndWarpCursor(void);
uint32_t Progress_PlayMissionSound(void);
uint32_t Scenario_FreeGroups(void);
uint32_t ObjectDefinition_SortAndProbeStages(void);
uint32_t Campaign_FreeRecords(void);
void __fastcall ArmyItem_ChooseDefenderTarget(struct ArmyItem *attacker, struct ArmyItem *defender);
uint32_t __fastcall NodeList_LinkOwner(uint32_t army_idx, uint32_t type, struct TargetOwner *owner, uint32_t flags);
uint32_t __fastcall Display_FillIndicatorRectangles(int32_t a1, int32_t a2, uint32_t a3, uint32_t *a4);
int32_t __fastcall Net_SendTextToPlayer(char *packet_text, int32_t player_index);
uint32_t Net_BroadcastSessionStart(void);
uint32_t __fastcall Net_ApplySlotRequest(struct PlayerControlMessage *msg, uint32_t sender_player_id);
uint32_t Net_CleanupGlobalConnection(void);
uint32_t __fastcall ObjectId_Pack(int32_t a0, int32_t a1, int32_t a2, int32_t a3);
uint32_t __fastcall Vehicle_ForwardSpeedMode(struct Vehicle *self, int32_t mode);
uint32_t __fastcall Vehicle_TurnTurretRelativeToBody(struct Vehicle *self, uint32_t action);
int32_t __fastcall Map_CrossCellVectors(uint32_t origin_cell, uint32_t first_cell, uint32_t second_cell);
uint32_t __fastcall Map_TraceCellsWithDetours(uint32_t from, uint32_t to, uint32_t *path);
uint32_t __fastcall Path_FindBestCells(uint32_t *path, int32_t *cells, int32_t idx, uint32_t target, uint32_t *out, uint8_t flags);
void __fastcall Path_WriteCellCenters(void *path, void *centers_out, int32_t max_count, uint32_t start_point, uint32_t end_point, uint32_t flags);
uint32_t __fastcall Sprite_IsPositionOutOfBounds(struct Sprite *obj, int32_t x, int32_t y);
void __fastcall Sprite_ReorderDrawLink(struct SpriteSortNode *node, struct SpriteSortNode **head);
uint32_t __fastcall Sprite_RelinkMovedCells(void *p, int32_t force);
uint32_t __fastcall Grid_DrawSortedSprites(struct DrawBounds *area, struct CellGrid *grid);
uint32_t __fastcall Image_DrawByFormat(struct Image *image, int32_t x, int32_t y, struct tagRECT *clip);
void __fastcall Sprite_DrawClippedByFormat(struct SpriteDrawEntry *obj, const struct tagRECT *clip_rect);
void __fastcall Sprite_DrawClipped(struct SpriteDrawEntry *obj, const struct tagRECT *clip_rect);
uint32_t __fastcall Sprite_HasMaskOverlap(const struct Sprite *obj, const struct tagRECT *rect);
uint32_t __fastcall Sprite_TestMaskPoint(struct Sprite *obj, struct tagPOINTS *pt);
struct GridObject * __fastcall Grid_CollectCellPointHits(struct tagPOINTS *pt, struct CellGrid *grid, struct GridObject *head);
uint32_t __fastcall Rect_Intersects(uint32_t a, uint32_t b);
uint32_t __stdcall Map_ApproximatePointDistance(uint32_t first_packed_point, uint32_t second_packed_point);
uint32_t __stdcall Point_SnapToCellCenter(uint32_t packed_point);
uint32_t __fastcall Vehicle_FindRetreatPoint(int32_t vehicle, int32_t threat_object);
void __fastcall Unit_TurnAcrossVehicleDirection(struct Sarge *self, struct Sarge *other, int32_t flag);
uint32_t __fastcall MapObject_SetAnimationFrame(struct MapObject *rec, struct AiKeyEntry *def, int32_t state);
uint32_t __fastcall SightedObject_ApplyDamageAndNotify(struct SightedObject *self, int32_t damage_amount);
uint32_t __fastcall MapObject_ApplyDamageAndSetFrame(struct MapObject *rec, int32_t amount, int32_t type, uint32_t *point, int32_t arg3, int32_t arg4);
uint32_t __fastcall MapObject_UpdateDamageFrame(struct Sarge *obj, int32_t delta, uint32_t unknown_unused_argument_3, uint32_t unknown_unused_argument_4, uint32_t unknown_unused_argument_5);
uint32_t __fastcall Grid_SearchNearbyDamageEffects(struct Sarge *map_object, uint32_t effect_source_id);
uint32_t __fastcall MapObject_DispatchAdjustedDamage(int32_t map_object, void *raw_damage, int32_t type, uint32_t point, int32_t arg3, int32_t arg4);
uint32_t __fastcall ThresholdObject_ApplyDamage(struct ThresholdObject *obj, int32_t amount, int32_t a, uint32_t *b, uint32_t c);
int32_t __fastcall Damage_DoubleWithinDirectionBounds(int32_t value, int32_t bound, struct Sprite *obj);
void __fastcall Hex_ParseBytes(uint8_t *dst, char **pstr, int32_t count, int32_t reverse);
uint32_t __fastcall Registry_SetString(void *hKey, char *lpValueName, void *lpData, uint32_t cbData);
int32_t __fastcall File_FindChunkFromStart(struct FileStream *file, uint32_t target);
uint32_t __fastcall File_ReadClampedChunk(uint32_t stream, uint32_t dst, uint32_t *max_len);
struct NetQueueNode * __fastcall NetQueue_InsertByPriority(struct NetQueue *queue, struct NetQueueNode *node);
uint32_t Net_StopReceiveThread(void);
uint32_t __fastcall Net_SampleSendDelay(uint32_t delay, int32_t smoothing);
uint32_t Net_ResendPendingPackets(void);
uint32_t __fastcall NetMessage_DispatchOnTypeBits(struct ObjectMessage *msg, int32_t a2, uint32_t a3);
uint32_t __fastcall Projectile_CanHitObject(struct GridObject *obj, struct Projectile *rec, uint32_t height, int32_t travel_distance);
void __fastcall Net_EncodeTrooperDelta(struct Message425330 *msg, struct Trooper *unit);
uint32_t __fastcall Net_ApplyMapObjectDamage(struct MapObject *object, struct ObjectMessage *message);
uint32_t __fastcall Grid_IsCellLineClear(uint32_t start_cell, uint32_t end_cell, int32_t allow_vehicle_cells);
uint32_t __fastcall Object_PlaceAndRegister(uint32_t unused_param, int32_t placed_object, void *source_point);
uint32_t __fastcall Net_ApplyTargetMessage(struct ObjectMessage *msg, struct MapObject *self);
void __fastcall MapView_DrawMarker(struct MapView *collection, int32_t index, int32_t flag);
void __fastcall MapObject_UpdateTriggeredEffect(struct Sarge *self, const uint32_t *target_id);
int32_t __fastcall ActionState_SetAction(int32_t action, int32_t alternate, uint32_t direction, int32_t unused, struct ActionState *obj);
uint32_t __fastcall Sprite_AdjustSequenceDirection(struct Sprite *obj, int32_t index, uint32_t direction);
void __fastcall TargetNode_RemoveTargeter(struct TargetNode *node, struct TargetNode *target);
struct TargetNode * __fastcall TargetGrid_SelectPotentialTarget(struct TargetNode *node, int32_t *indices, int32_t n);
uint32_t __fastcall TargetNode_IsOwnerEligible(uint32_t index, struct Sarge *obj);
uint32_t __fastcall TargetNode_LinkTarget(struct TargetNode *node, struct TargetNode *owner);
void __fastcall TargetGrid_SetFirstPotentialTarget(uint32_t a1, uint16_t a2, uint32_t *rec);
uint32_t __fastcall Trooper_InitForArmyItem(uint32_t *item, struct Trooper *self, uint32_t type);
uint32_t __fastcall ArmyItem_AppendTrooper(struct Trooper *unit, struct ArmyItem *item);
uint32_t __fastcall ArmyItem_UpdateFollowTargets(struct ArmyItem *self_, const int16_t *dir);
uint32_t __stdcall Armies_AlertTroopersNearPoint(uint32_t packed_point);
uint32_t Cursor_UpdateAimPoint(void);
uint32_t __stdcall Dashboard_BeginChatInput(uint32_t unknown_unused_argument);
uint32_t __fastcall Graphics_DrawWrappedText(void *rect, char *text);
uint32_t __fastcall Dashboard_AppendText(char *text);
uint32_t Dashboard_FreeImages(void);
uint32_t Map_LoadOverlayImage(void);
uint32_t __fastcall Bitmap_TestMaskBit(int32_t mask_pixels, int32_t column, int32_t y, int32_t height, int32_t row_stride);
int32_t __fastcall Bitmap_LoadResourceOrFile(char *bitmap_name, struct NetConnection *header_palette, uint32_t *size_output);
uint32_t __fastcall Image_LoadMask(struct Image *obj, uint32_t name);
void __fastcall Image_LoadAuxRect(struct Image *obj, const char *filename);
uint32_t __fastcall ObjectAnimation_LoadImages(uint32_t index, struct ObjectAnimation *entry, uint32_t number, int32_t type, uint32_t dir, int32_t *stats);
struct Image * __fastcall ObjectArchive_AcquireImage(int32_t object_type, int32_t object_subtype, int32_t frame_index);
uint32_t __fastcall Audio_PlayImpactEffects(uint32_t ecx_arg, int32_t edx_arg, uint32_t type, int16_t *pos, struct ImpactEffectSpec *rec, uint32_t arg4);
uint32_t __fastcall Weapon_PlaceMapObjectAtCellCenter(struct Weapon *a1, uint32_t a2, uint32_t a3);
uint32_t __fastcall Map_IsPointBlockedForUnit(struct Sarge *obj, struct Sarge *chain, uint32_t point_xy);
uint32_t __fastcall DamageableObject_ApplyDamage(struct DamageableObject *obj, int32_t amount, uint32_t cause, const int16_t *from, uint32_t source_id);
uint32_t __fastcall Object_RecordKill(struct Sarge *obj, int32_t arg);
uint32_t __fastcall Sarge_SetDeployPositionAndAngle(struct Sarge *sarge, uint32_t *deploy_point, uint16_t deploy_angle);
uint32_t __fastcall Sarge_EnterVehicle(struct Sarge *obj, struct Vehicle *other);
void __fastcall Sarge_SetWeaponSlotCount(int32_t slot, int16_t count);
void __fastcall Sarge_DropSlotItem(struct Sarge *obj, int32_t slot, uint32_t pos);
void __fastcall Sarge_PickUpItem(struct Sarge *sarge, struct MapObject *pickup_object, int32_t suppress_sound);
uint32_t __fastcall Object_StoreArmySighting(int32_t index, struct Sarge *obj);
uint32_t __fastcall Object_SetPositionAndCell(struct ObjectHeader *self, int16_t *pos);
uint32_t __fastcall Map_FindCellInSquareRings(uint32_t search_context, uint32_t cell, int32_t radius, CellCallback44a5e0 cb);
void __fastcall Net_QueueArmyObjectKill(struct Sarge *obj, uint32_t arg);
uint32_t __fastcall Text_DrawWrappedText(int32_t x, int32_t y, const char *text, uint32_t font_index, const struct tagSIZE *bounds, uint32_t colour);
uint32_t __fastcall Font_MeasureText(char *text, int32_t font_index, void *result);
uint32_t RemainsPool_Append(void);
int32_t RemainsPool_Compact(void);
int32_t __fastcall RecordType0_Update(uint32_t index, struct EffectSlot *effect, struct EffectPool *owner);
uint32_t __fastcall Effect_SpawnDebris(void *position, uint32_t draw_or_sound_word, int32_t image_set, int32_t spread, int32_t angle);
int32_t __fastcall RecordType1_Update(uint32_t index, struct EffectSlot *effect, struct EffectPool *owner);
int32_t __fastcall Effect_SpawnRandomDebris(uint32_t origin_point, uint32_t draw_or_sound_word, uint32_t unknown_unused_argument);
uint32_t __fastcall Effect_SpawnFlame(uint32_t x, uint32_t y, int32_t image_row, int32_t frame_index);
int32_t __fastcall RecordType3_Update(uint32_t slot_index, struct Sarge *entry, void *pool);
uint32_t __fastcall Effect_SpawnScar(uint32_t x, uint32_t y, int32_t idx);
void __fastcall Effect_SpawnSmoke(void *position, uint32_t height);
int32_t __fastcall RecordType5_Update(uint32_t slot_index, struct EffectSlot *rec, void *pool);
uint32_t Army_DrawSlotIcons(void);
void TimedEventList699268_Update(void);
uint32_t __stdcall Event_DispatchAndFreeQueuedEvent(uint32_t unknown_unused_argument, struct DelayedEventNode *node);
uint32_t __fastcall Event_QueueDelayedEvent(uint32_t event_type, uint32_t event_id, uint32_t object_id, uint32_t delay_ticks, uint32_t event_flags);
uint32_t Event_FreeQueuesAndCallbacks(void);
uint32_t __fastcall SoundListBox_AddSound(int32_t id, void *text, struct DialogWindow *wnd, int32_t mode);
void * __fastcall SessionTree_MarkMatchingSession(uint32_t unused_ecx, uint32_t session_guid);
void SessionTree_RemoveUnmarkedSessions(void);
void __fastcall CompoundEvent_DispatchActions(struct CompoundEvent *ev, uint32_t arg);
int32_t __fastcall Script_TokenizeMessages(char *text, void *tokens, int32_t max);
uint32_t __fastcall Token_Expect(char *tokens, int32_t token_count, int32_t *index_ptr, const char *expected);
int32_t __fastcall Action_ParseLocation(struct ScriptToken *tokens, int32_t count, struct ScriptAction *out);
void __fastcall Event_Process(int32_t type, int32_t id, uint32_t arg, struct CompoundEvent *rec);
void CompoundEvent_FreeAll(void);
int32_t __fastcall Animator_FindLastActionAnchor(struct ScriptAnimator *self, int32_t index, int32_t target);
uint32_t __fastcall Animator_EnterAction(struct ScriptAnimator *self, int32_t table_index, int32_t action_index);
void __fastcall Animator_HandleDamageThresholds(struct ScriptAnimator *self, int32_t previous_durability, int32_t current_durability);
uint32_t __fastcall Animator_ParseEventName(char *event_name, int32_t *event_type_out, int32_t *event_id_out, uint32_t item_number);
uint32_t Map_FreeCellBuffersTail(void);
uint32_t Event_PostStartup(void);
void __fastcall PadList_HandleEnter(void *source, struct PadList *pad_list);
uint32_t __fastcall PadList_HandleExit(uint32_t occupant, void *pad_list);
uint32_t Input_LoadControlConfig(void);
uint32_t __fastcall Screen_LoadAndBlitImage(char *name, int32_t rebuild_palette);
uint32_t __stdcall Screen_ActivateControlAtPoint(uint16_t a1, uint16_t a2);
struct Widget * __fastcall Widget_Create(uint32_t origin, uint32_t group_flags, uint16_t *placement);
uint32_t __fastcall Widget_SetOrigin(struct Widget *group, void *origin);
uint32_t __fastcall Widget_SetText(struct Widget *group, char *text_source);
uint32_t __fastcall Widget_SetTextColorIndex(struct Widget *self, uint32_t value);
uint32_t __fastcall Widget_ResetChildren(int32_t group, uint32_t unused_edx);
uint32_t __fastcall Widget_InitChildren(struct Widget *group, struct WidgetContentRecord *group_descriptor);
void __fastcall Widget_InitLabel(struct Widget *group, struct LabelDescriptor *label_descriptor);
void Control_FreeRegistry(void);
uint32_t __fastcall Control_SetFontIndex(struct Control *obj, uint32_t val);
uint32_t __fastcall Control_SetText(void *control, char *text_source);
uint32_t __fastcall Control_SetSelectionKey(struct Control *control, uint32_t selection_key);
void __fastcall Control_DrawTextWithFill(struct Control *obj, uint32_t edx);
uint32_t __fastcall Control_GetOrCreate(struct Dashboard *a1, void *a2);
uint32_t __fastcall Control_InitStyledText(struct Control *control, struct Control *control_descriptor);
uint32_t __fastcall Control_InitStateImages(uint32_t control, uint32_t control_descriptor);
uint32_t __fastcall Control_InitTextEntry(struct Control *object, struct ControlDescriptor *record);
uint32_t __fastcall Control_Translate(struct Control *obj, const struct Bounds *delta);
uint32_t __fastcall PlayerControl_DispatchFire(uint32_t unknown_unused_argument, uint32_t handler_flags);
uint32_t Joystick_LoadEnabled(void);
uint32_t Joystick_SaveEnabled(void);
uint32_t __fastcall Input_RefreshJoystickBindingRows(struct Screen *screen, uint32_t binding_preset, int32_t translate_rows);
uint32_t Mission_Advance(void);
int32_t __fastcall Graphics_FitTextToBox(char *text, struct Widget *box);
uint32_t Screen_GetNameEntry(void);
uint32_t __fastcall Voice_SetVolume(int32_t event_id, uint32_t volume);
uint32_t __fastcall Voice_ReadFromStart(struct VoiceChannel *channel, void *buffer, uint32_t byte_count);
int32_t Voice_FindFree(void);
void Voice_LoadTexts(void);
uint32_t Progress_ResolveGameSelection(void);
uint32_t Progress_LoadPlayer(void);
void __fastcall Progress_LoadScenarioFlags(struct ScenarioProgressRecord *self, void *table, int32_t count);
uint32_t __fastcall Progress_LoadMissionFlags(struct MissionProgressRecord *obj, void *table, int32_t count);
uint32_t __fastcall Progress_LoadMissionSaveCount(struct AiDefaultLeafRecord *leaf, uint16_t *table, uint32_t count);
uint32_t __fastcall Progress_FindFlagsById(uint16_t key, const struct Entry46b0e0 *table, int32_t count, int32_t *out_val);
int32_t __fastcall Path_TraceCells(uint32_t start, uint32_t end, uint32_t *output, uint32_t flags);
uint32_t __fastcall Bitmap_ReadIndexedHeader(char *bitmap_name, struct IndexedBitmapHeader *bitmap_header);
uint32_t __fastcall Rle_CopyOffsetRowsWithRemap(uint8_t *dst, const uint8_t *src, int32_t count, const uint8_t *remap, uint32_t n);
uint32_t __fastcall Palette_MatchSurfaceColor(struct IDirectDrawSurface *surface, uint32_t color);
uint32_t __fastcall Surface_SetSourceColorKey(struct IDirectDrawSurface *surface, uint32_t colorkey);
uint32_t __fastcall Surface_FillColor(struct IDirectDrawSurface *surface, uint32_t color);
uint32_t __fastcall Surface_CreateOffscreenKeyed(uint32_t width, uint32_t height, uint8_t flags, uint32_t colorkey);
int32_t __fastcall File_ReadAllWithChecksum(uint32_t filename, void *size_out, void *sum_out);
uint32_t __fastcall MapObject_AssignArmyAndInit(struct MapObject *rec, uint32_t object_index);
uint32_t Map_SyncViewport(void);
uint32_t __fastcall Sprite_FillCellMaskFromFlag(struct Sprite *obj, struct CellMask *mask);
uint32_t Viewport_ApplyShake(void);
uint32_t __fastcall Viewport_ApproachPoint(uint32_t point_x, uint32_t point_y);
uint32_t __fastcall Point_ProjectByHeading(void *pos, int32_t reverse, uint32_t dir, int32_t min_dist);
int32_t __fastcall Audio_InitDirectSound(uint32_t hwnd, uint32_t channels);
uint32_t __fastcall Wave_FindData(int32_t stream_handle, uint32_t start_offset, uint32_t unused_arg, void *out_size);
uint32_t __fastcall Image_BlitToBack(struct Image *obj, int32_t a2, int32_t a3);
uint32_t __fastcall Vehicle_ApplySpeedMode(struct Vehicle *self, int32_t mode);
void __fastcall Vehicle_RegisterFootprint(struct Vehicle *obj, int32_t flag);
void Sarge_ToggleVehicle(void);
uint32_t List4fe4c0_AdvanceToNextEntryAndSaveAsf(void);
void __fastcall Army_InitItemSlot(int32_t army_index, uint32_t item_type, struct ArmyItem *items, int32_t count);
int32_t __fastcall Army_CollectReserveItemIds(uint32_t army_index, int32_t slot_index, void *item_ids);
uint32_t Armies_UpdateItemDeploymentStates(void);
uint32_t Armies_UpdateWaypointDeadlines(void);
uint32_t Armies_UpdateTrooperTargets(void);
uint32_t __fastcall Event_MoveMapObject(int32_t map_object_id, uint32_t *fallback_position, int32_t target_object_id);
uint32_t Armies_ResetMovementOrders(void);
uint32_t __fastcall Cursor_ApplyMouseDelta(int32_t delta_x, int32_t delta_y);
uint32_t Mouse_CaptureFromCursor(void);
uint32_t ObjectDefinition_SortVariants(void);
void ObjectDefinition_SortDefaults(void);
uint32_t Keyword_MESSAGE(void);
uint32_t Keyword_MUSIC(void);
uint32_t Keywords_FindEntry(void);
void Viewport_Update(void);
uint32_t __fastcall Sprite_HitTestPoint(struct Sprite *obj, struct tagPOINTS *pt);
uint32_t __fastcall TargetGrid_MoveCellNode(uint32_t unknown_unused_argument, int32_t old_cell, struct Sarge *object, uint32_t destination_point);
uint32_t __fastcall Trooper_PlaceSprite(struct Trooper *trooper, uint32_t placement_direction, uint32_t packed_point);
void __fastcall Trooper_ApplyDamage(struct Trooper *unit, int32_t damage, uint32_t damage_type, uint32_t pos, uint32_t attacker_id);
void __fastcall Trooper_ChooseModeAndHoldPosition(struct Trooper *unit, const int16_t *dir);
void __fastcall Trooper_UpdateFollowTarget(struct Trooper *obj, uint32_t facing);
void * __fastcall Dashboard_FindImageByKey(struct DashboardImageRecord *images, int32_t key, struct Dashboard *obj);
uint32_t Image_LoadDebrisSequences(void);
int32_t __fastcall CompoundEvent_ParseParticipants(int32_t tokens, int32_t token_count, struct CompoundEvent *compound_event);
void CompoundEvent_RegisterCallbacks(void);
uint32_t Animator_RegisterCallbacks(void);
void Animator_FreeAll(void);
uint32_t __fastcall Pad_UpdateCondition(struct ScriptPad *pad, void *source);
int32_t __fastcall Campaign_InitMissionControls(struct Widget *group, struct AiDefaultSubRecord *sub);
uint32_t __fastcall Campaign_InitControl(struct Widget *group, struct CampaignDescriptor *arg, int16_t *offset, int32_t index);
uint32_t __fastcall SharedControl_Create(int32_t control_descriptor, int32_t shared_index);
uint32_t __fastcall Image_InitFromShadow(struct Image *obj, const char *filename, const uint8_t *remap);
uint32_t TransitionState_Enter(void);
int32_t __fastcall Map_VisitLineSteps(uint32_t start_cell, uint32_t end_cell, void *callback_ptr);
void __fastcall Path_FindCellList(uint32_t start_cell, uint32_t blocked_cell, int32_t *out);
uint32_t __fastcall Sarge_UpdateMovement(struct Sarge *self_, uint32_t unused_edx);
uint32_t Sarge_ApplyInput(void);
uint32_t __fastcall Action_Dispatch(struct CompoundEvent *ev, int32_t index, uint32_t arg);
int32_t __fastcall Script_ParseObjectDefinition(char *tokens, int32_t count);
uint32_t Palette_AttachPrimaryPalette(void);
uint32_t __fastcall Surface_FillRect(struct IDirectDrawSurface *surface, struct tagRECT *rect, uint32_t color);
int32_t __fastcall Bitmap_ConvertIndexedImage(struct IndexedBitmapHeader *dib, int32_t src, struct ConvertedBitmap *rec, void *table);
int32_t __fastcall Bitmap_SaveSurface(uint32_t filename, struct IDirectDrawSurface *surface);
uint32_t __stdcall CMainFrame_UpdateFixedTimestepCheck(void *cmdui);
uint32_t __stdcall CMainFrame_UpdateLatchedCommandCheck(void *obj);
uint32_t __stdcall CMainFrame_UpdateVariableTimestepCommand(void *cmdui);
uint32_t __stdcall CMainFrame_OnUpdateCommand0x9c62_Flag4e2e3c(void *cmdui);
uint32_t __stdcall CMainFrame_UpdateParalysisCheck(void *cmdui);
int32_t __fastcall ObjectDefinition_GetCopyCount(uint32_t type, uint32_t subtype);
uint32_t Sfx_GetIndexCount(void);
int32_t Sfx_FindFree(void);
uint32_t __stdcall Music_TimerCallback(int32_t timer_id, uint32_t message, uint32_t user_data, uint32_t reserved1, uint32_t reserved2);
int32_t __fastcall Image_LoadSprite(struct Image *obj, const char *name, uint32_t flags);
uint32_t __fastcall Image_BlitClippedToPrimary(struct Image *obj, int32_t x, int32_t y);
uint32_t Text_ReleaseFontsAndGlyphs(void);
uint32_t __fastcall Sprite_OffsetPosition(struct Sprite *obj, int16_t x_offset, int16_t y_offset);
void __fastcall Sprite_SetDrawRemap(struct Sprite *obj, uint32_t value);
int32_t __fastcall Sprite_GetSequenceFrameImage(struct Sprite *obj, int32_t sequence_id, int16_t row, int16_t frame);
uint32_t __fastcall Vehicle_IntegrateTurretTurn(struct Vehicle *obj, uint32_t count);
uint32_t __fastcall ArmyItem_CopyOrderById(uint32_t destination_item_id, uint32_t source_item_id);
uint32_t __stdcall Joystick_CountButtonObject(int32_t object_record, uint32_t unknown_unused_argument);
uint32_t Joystick_AcquireDevice(void);
uint32_t Weapon_SetModeOne(void);
uint32_t Keyword_GROUND_MISSILE(void);
uint32_t Keyword_CONE(void);
uint32_t Keyword_AREA(void);
void Keyword_UNIT(void);
int32_t __fastcall Campaign_FindScenario(int32_t campaign, uint32_t scenario_id);
uint32_t __fastcall Net_ApplyPeerReadyState(struct PlayerControlMessage *msg, uint32_t army_id);
void Net_PostPeerTimeouts(void);
uint32_t Net_RegisterExitCleanup(void);
uint32_t Net_CloseDirectPlay(void);
uint32_t __stdcall Net_EnumeratePlayers(uint32_t instance_guid, uint32_t player_callback, uint32_t callback_context, uint32_t enum_flags);
int Display_RegisterExitDestructor(void);
struct CSpriteCatalog * CSpriteCatalog_CreateObject(void);
int32_t __fastcall Map_TraceCellSupercover(uint32_t start, uint32_t end, struct PathLine *line);
int32_t __fastcall Net_SendPacket(void *packet_data, int32_t destination, uint32_t flags);
uint32_t __fastcall Army_InitNextObjE4(int32_t army_idx, struct Weapon *weapon, int32_t x, int32_t y, int32_t height_override, uint32_t dir, int32_t range, uint8_t arg8, struct Vehicle *vehicle, uint32_t owner_id);
uint32_t __fastcall Army_LaunchFlameProjectile(int32_t army, struct Weapon *obj, int16_t x, int16_t y, int32_t dir, uint32_t arg6, int32_t arg7, uint32_t id);
uint32_t Projectile_AdvanceFlameSprite(void);
uint32_t __fastcall Deployment_CanPlaceUnit(struct ObjectHeader *unit, void *target_position);
uint32_t Dashboard_RefreshWidgets(void);
uint32_t Army_DefendWithSelectedUnit(void);
uint32_t ObjectArchive_ReloadLostSurfaces(void);
uint32_t Army0Obj_GetField298(void);
uint32_t Sarge_DrawClippedImage(void);
uint32_t __fastcall Map_FindCellInInsetRings(uint32_t search_context, uint32_t center_cell, int32_t ring_count, CellCallback44aca0 cell_callback);
void __fastcall Net_QueueArmyObjectAction(struct Sarge *obj, struct Vehicle *other, uint32_t action);
void RemainsPool_Init(void);
uint32_t Image_LoadFlashDirections(void);
uint32_t __fastcall Effect_SpawnFireEmitter(void *origin_point, uint32_t owner_id, int32_t x_step, int32_t y_step);
uint32_t __fastcall Event_FormatDescription(uint32_t event_type, int32_t event_number, void *output);
uint32_t __stdcall SwitchCase_MarkMatched(uint32_t unused_arg_1, struct SwitchCase *switch_case);
uint32_t Screen_DispatchFrame(void);
uint32_t __fastcall Widget_CopyBoxRecord(struct Widget *widget, const struct WidgetBoxRecord *box_record);
uint32_t PlayerControl_RequestItemDrop(void);
void AirSupport_AdvanceAndDraw(void);
uint32_t AirSupport_DispatchQueuedEvent(void);
int32_t __fastcall Graphics_DrawTextWrapped(struct tagRECT *bounds, char *text, int32_t limit, uint32_t color, int32_t font);
uint32_t Voice_GetIndexCount(void);
uint32_t Movie_UpdateActivePlayer(void);
void Audio_ServiceStreams(void);
uint32_t __fastcall Bitmap_CaptureSurface(struct IDirectDrawSurface *surface, struct HBITMAP__ **out_bitmap, void **out_bits);
uint32_t Display_EnterGdi(void);
uint32_t Audio_FreeWavesAndArchives(void);
int32_t Music_FindFree(void);
uint32_t __fastcall Image_GetBounds(const struct Image *obj, struct Bounds *out);
uint32_t __fastcall Text_SelectFontOnSurface(void *surface, int32_t font_index);
uint32_t __fastcall Text_MeasureOnSurface(void *source_surface, char *text, void *extent_output);
uint32_t __fastcall Sprite_SetHeightAndVelocity(struct Sprite *sprite, uint32_t height, uint16_t height_velocity);
int DriveManager_RegisterExit(void);
uint32_t Keywords_ReadLine(void);
uint32_t __stdcall Net_CreateSession(char *session_name);
uint32_t __fastcall Grid_TraceLineCells(uint32_t start, uint32_t target, uint32_t *output);
uint32_t Map_MarkBlockedBorders(void);
uint32_t __fastcall Net_ApplyMapObjectPosition(struct MapObject *obj, struct ObjectMessage *msg);
int32_t __fastcall ActionState_ResolveStep(struct ActionState *action_state, int32_t action_id);
uint32_t TargetGrid_Shutdown(void);
void Grid_BuildLineStepTables(void);
int32_t __fastcall Grid_BuildLineStepDeltas(uint32_t origin_cell, uint32_t target_cell, int16_t *step_deltas);
uint32_t Cursor_ReleaseImages(void);
uint32_t __fastcall DashboardWidget_ActivateRegion(struct HitRegion *region, uint32_t value, int32_t index);
uint32_t Army_SelectNextUnitAndCenter(void);
uint32_t __fastcall Bitmap_ReadRemappedRuns(uint32_t stream, uint32_t size, uint32_t mode);
uint32_t Sarge_IsWeaponReady(void);
uint32_t Sarge_GetPrimaryPosition(void);
uint32_t __fastcall Map_FindCellInRings(uint32_t search_context, uint32_t center_cell, int32_t radius, uint32_t (*cell_callback)(uint32_t), int32_t horizontal_side, int32_t vertical_side);
uint32_t RemainsPool_Free(void);
uint32_t __fastcall Effect_SpawnWreckDebris(void *position, uint32_t draw_or_sound_word, int32_t image_set, int32_t spread);
uint32_t __fastcall Effect_SpawnWreck(int32_t wreck_type, void *origin_point, uint32_t draw_or_sound_word, int32_t angle);
void Image_LoadSmoke(void);
uint32_t __fastcall Effect_SpawnSmokeEmitter(void *position, uint32_t owner_id);
uint32_t __fastcall Screen_FilterVirtualKey(uint32_t virtual_key, int32_t key_pressed);
uint32_t __fastcall Screen_CopyDescriptorBounds(struct Screen *ctx, const struct ScreenDescriptor *desc);
uint32_t __fastcall Screen_SetPosition(struct Screen *ctx, const struct tagPOINTS *pos);
uint32_t __fastcall Voice_SetFlagByEntry(int32_t sound_id, int32_t flag);
void __stdcall Voice_TimerCallback(uint32_t timer_id, uint32_t message, uint32_t user_data, uint32_t reserved1, uint32_t reserved2);
void Voice_ServiceAll(void);
uint32_t __fastcall Stats_SaveMission(int32_t player, uint32_t value);
uint32_t MaskedObjects_PruneUnmarked(void);
uint32_t __fastcall Rect_ClipLine(struct tagPOINTS *first, struct tagPOINTS *second, const struct tagRECT *bounds);
void Widget_FreeRegistry(void);
void Armies_ClearStoredPositions(void);
uint32_t __fastcall Net_ApplyRuleResponse(int32_t response_packet, uint32_t sender_player_id);
int32_t __fastcall Dashboard_LoadImages(struct DashboardImageBinding *descs, struct DashboardImageRecord *images);
uint32_t __fastcall Buffer_CopyRowsBottomUp(void *destination, int32_t source, int32_t pixel_bytes, int32_t row_count);
int32_t __fastcall Point_ComputeDirection(struct tagPOINTS *first_point, struct tagPOINTS *second_point, int32_t distance);
int32_t __fastcall Action_Parse(struct ScriptToken *tokens, int32_t count, struct ScriptAction *out);
int32_t __fastcall CompoundEvent_Parse(char *tokens, int32_t token_count);
int32_t __fastcall Animator_ParseDefinition(char *tokens, int32_t token_count, struct MapObject *obj);
int32_t __fastcall Pad_Parse(void *tokens, int32_t count);
uint32_t __fastcall Widget_ApplyContent(struct Widget *widget, uint32_t content_record);
long Surface_UnlockBack(void);
void Map_FreeGraphics(void);
void Map_AdvanceObjectAnimations(void);
void MapAI_UpdateScriptedEvents(void);
uint32_t __fastcall Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51(void *self);
void __fastcall Trooper_HandleDamage(struct Trooper *unit, int32_t damage, int32_t type, uint32_t *point, uint32_t source_id);
void __fastcall Overlay_Close(int32_t click_x, int32_t click_y);
void Image_LoadOverlaySet(void);
uint32_t Surface_ClearBack(void);
void __fastcall Vehicle_AddTurretAngle(struct Vehicle *obj, int32_t delta);
uint32_t Keywords_DispatchLines(void);
uint32_t Surface_UnlockMapPixels(void);
uint32_t __fastcall Projectile_AllocateSprite(struct Projectile *rec, uint32_t army_index, uint32_t unused);
uint32_t Projectile_AdvanceAndCollide(void);
uint32_t __fastcall Projectile_CheckFlameHits(int16_t *sample_point, int32_t launch_height);
uint32_t __fastcall TargetGrid_RegisterObject(int32_t army_idx, uint32_t type, struct TargetOwner *owner, uint32_t flags);
uint32_t __fastcall Map_AppendClearCell(int32_t cell, int32_t *list);
uint32_t __fastcall Widget_AppendChild(struct Widget *group, struct Control *child);
uint32_t __fastcall Widget_LoadImage(struct Widget *obj, char *name);
uint64_t Viewport_GetOriginAndSize(void);
void Display_InitIndicatorRectangles(void);
int32_t __fastcall Sprite_AllocateCellLinks(int32_t width, int32_t height, struct Sprite *obj, uint32_t grid_type);
void __fastcall Sprite_UpdateGridImage(struct Sprite *obj, int32_t grid_type, struct ObjectSpriteImage *img);
uint32_t __fastcall Vehicle_ForwardSpeedModeStop(void *self);
uint32_t __fastcall TargetNode_ScoreDistance(int32_t army_idx, struct TargetNode *target, uint32_t origin_pos);
int32_t __fastcall Weapon_CheckRangeAndLine(struct Weapon *weapon, struct ObjectHeader *shooter, uint32_t target_cell);
uint32_t __fastcall Point_OffsetByHeadingScaled(int32_t heading, int32_t step_distance, uint32_t packed_point);
void Cursor_LoadImages(void);
struct IDirectDrawSurface * __fastcall Surface_LoadPixels(void *file, uint32_t size, int32_t width, int32_t height);
int32_t __fastcall Text_DrawWrappedTextOnSurface(struct IDirectDrawSurface *surface, int32_t x, int32_t y, const char *text, uint32_t font_index, const struct tagSIZE *bounds, uint32_t colour);
void Image_LoadScars(void);
int32_t __fastcall RecordType4_Update(uint32_t index, struct EffectSlot *effect, struct EffectPool *owner);
int32_t __fastcall Script_TokenizeLines(const char *src, char *tokens, int32_t max_tokens);
int32_t __fastcall StateName_FindOrAdd(struct StateName *table, struct StateNameCount *count, const char *name);
uint32_t __fastcall Widget_ContainsPoint(const struct Widget *group, const struct tagPOINTS *point);
uint32_t __fastcall Control_ContainsPoint(struct Control *obj, const struct tagPOINTS *point);
uint32_t __fastcall Viewport_ApproachSprite(struct Sprite *obj, int32_t flag, int32_t a, int32_t b);
uint32_t __fastcall GridObject_TestHitThreshold(struct GridObject *obj, int16_t height);
int32_t __fastcall BitmapCache_AcquireBitmap(const char *name, struct ConvertedBitmap **out_bitmap, uint32_t flags, struct BitmapCacheEntry **out_rec);
void __fastcall Image_DrawClipped(struct Image *obj, int32_t x, int32_t y);
uint32_t List4fe4c0_AdvanceToNextEntry(void);
uint32_t __fastcall Army_UpdateVehicleAI(uint32_t army_index, int32_t force_update);
void Path_ExpandNeighbors(void);
struct GridObject * __fastcall Grid_CollectRectOverlaps(const struct tagRECT *rect, struct CellGrid *grid, struct GridObject *head);
uint32_t __fastcall Event_DispatchDamageChange(void *event_object, int32_t old_health, int32_t new_health, int32_t event_threshold);
uint32_t __fastcall Projectile_FindImpactAtPoint(struct tagPOINTS *point, struct GridObject **hit);
uint32_t __fastcall PathFollower_SetTargetAndGetWaypoint(struct PathFollower *path, uint32_t flags, uint32_t target, uint32_t position, uint32_t unused);
uint32_t __fastcall Object_FireAtTarget(struct MapObject *self, struct MapObject *target);
uint32_t __fastcall ActionState_ProjectPosition(int32_t action, int32_t alternate, uint32_t direction, int32_t flag, struct ActionState *obj);
uint32_t __fastcall Trooper_FindOffsetPosition(struct Trooper *unit, int32_t excluded_cell);
uint32_t __fastcall Dashboard_AppendWrappedText(char *text, uint32_t value);
int32_t __fastcall Bitmap_ReadFile(uint32_t file, struct IndexedBitmapHeader *info);
uint32_t __fastcall Object_SetPointAndCell(struct Sarge *obj, uint32_t a2, uint32_t a3);
void __fastcall Sarge_ScaleHealth(struct Sarge *obj, int32_t a2);
int32_t __fastcall Effect_UpdateFireEmitter(uint32_t index, struct EffectSlot *effect, struct EffectPool *owner);
int32_t __fastcall Timer_ScheduleEvent(int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5);
uint32_t __fastcall TreeView_InsertItem(void *hwnd, uint32_t a2, uint32_t a3, int32_t a4);
uint32_t __fastcall Animator_HandleEvent(struct ScriptAnimator *self, int32_t event, int32_t qualifier);
void __fastcall AirSupport_DispatchEvent(int32_t type, uint32_t id, uint32_t arg);
uint32_t __fastcall Screen_LoadImage(struct Screen *ctx, char *name);
uint32_t __fastcall Sprite_SetTargetAngleAndGetSlot(struct Sprite *obj, int32_t frame);
uint32_t Movie_ExitWithInputDelay(void);
void Viewport_ScrollRedraw(void);
void __fastcall Image_Draw(struct Image *image, int32_t x, int32_t y, struct tagRECT *clip);
uint32_t __fastcall Projectile_SetImpactPointAndPlaySfx(struct Sarge *projectile, uint16_t impact_x, uint16_t impact_y, int16_t impact_height, int32_t hit_object);
uint32_t __fastcall Trooper_AimAndChooseFireMode(struct Trooper *unit, struct ObjectHeader *target, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6);
uint32_t __fastcall Trooper_MoveToCellCenter(struct Trooper *unit, uint32_t cell);
uint32_t __fastcall Trooper_SetHeadingAndDestination(struct Trooper *unit, uint32_t unused_edx, uint32_t target, const int16_t *origin);
int32_t __fastcall Bitmap_ConvertByName(const char *name, struct ConvertedBitmap *output);
uint32_t __fastcall ArmyItem_Deploy(struct ArmyItem *item, int16_t arg2, uint32_t position, uint32_t arg4, int32_t arg5);
struct AiKeyEntry * __fastcall ObjectDefinition_FindByKey(int32_t key_part1, int32_t key_part2, int32_t key_part3);
void __fastcall Trooper_SetModeAndPosition(struct Trooper *trooper, int32_t mode, uint32_t target_position, uint32_t requested_facing);
void __fastcall Dashboard_ActivateRegionAtPoint(struct Dashboard *obj, const struct tagPOINT *point, uint32_t arg3);
uint32_t __fastcall File_ReadExact(uint32_t destination, uint32_t item_size, uint32_t item_count, uint32_t file_handle, uint32_t unused_arg_5, uint32_t unused_arg_6);
void __fastcall Weapon_DispatchFire(int32_t army, struct Weapon *obj, const struct tagPOINTS *point, int32_t arg4, uint32_t arg5, int32_t arg6, uint32_t arg7, uint32_t id);
void __fastcall Object_RecordSighting(struct Sarge *source, struct SightedObject *target);
void __fastcall Event_RegisterCallback(int32_t event_type, int32_t event_id, uint32_t callback, uint32_t callback_argument);
void __fastcall Event_DispatchCallbacks(int32_t category, int32_t id, uint32_t arg3, uint32_t arg4, int32_t skip);
int32_t __fastcall Event_ParseName(char *event_name, int32_t *event_type_out, int32_t *event_id_out);
uint32_t __fastcall Cheat_ProcessKey(uint32_t key_code, int32_t key_pressed);
void __fastcall Input_UpdateBindingLabelColor(struct Control *control, int32_t restore_colour);
uint32_t __fastcall Control_SetStateColor(struct Control *control, int32_t state_index, uint32_t colour_index);
void __fastcall Screen_ApplyDescriptor(struct Screen *context, const struct ScreenDescriptor *desc);
uint32_t __fastcall Input_RefreshKeyboardBindingRows(struct Screen *context, uint32_t mode, int32_t move);
uint32_t __fastcall Voice_ReadNext(struct VoiceChannel *channel, void *buffer, uint32_t byte_count, uint32_t play_cursor);
void __fastcall Army_ReleaseRoster(int32_t army_index, int32_t remove_player);
int32_t __fastcall Voice_PresentSelectedLine(int32_t arg1, int32_t use_config);
void __fastcall Grid_ApplyAreaDamage(int16_t center_x, int16_t center_y, const int16_t *area_bounds, int32_t damage_type, int32_t damage_scale, struct GridObject *excluded_object, uint32_t unknown_unused_argument, uint32_t source_id);
int32_t __fastcall Explosion_StartWithSfx(uint32_t x, uint32_t y, uint32_t sequence, uint32_t arg4, uint32_t arg5, int32_t arg6, uint32_t arg7, int32_t arg8, int32_t arg9, uint32_t arg10, int32_t sound);
void __fastcall Trooper_CalculateAim(struct Trooper *trooper, uint32_t base_angle);
void __fastcall Trooper_UpdateWaypoint(struct Trooper *trooper, struct ObjectHeader *target_object);
uint32_t __stdcall Point_GetCellCornerTowardPoint(uint32_t origin_packed_point, uint32_t toward_packed_point);
uint32_t Range_GetSweepPercent(void);
void __fastcall Viewport_ScrollWithCursor(int16_t delta_x, int16_t delta_y);
uint64_t __fastcall Weapon_ComputeFireAngleAndRange(struct Weapon *weapon, void *first_point, int32_t base_angle, struct ObjectHeader *target_object);
void Sarge_SyncAction(void);
void __fastcall Sarge_PickUpItemAndNotify(struct Sarge *sarge, struct MapObject *pickup_object, int32_t suppress_sound);
uint32_t __fastcall Sarge_SendSlotItemMessage(struct Sarge *sarge, int32_t item_slot, uint32_t drop_position);
uint32_t __fastcall Object_IsCellWithinDistance(struct ObjectHeader *object, uint32_t target_cell);
void __fastcall Effect_SpawnDirectionalDebris(void *position, int32_t direction_angle, uint32_t draw_or_sound_word);
void __fastcall Effect_SpawnFlash(uint32_t x, uint32_t y, int32_t direction, int32_t slot_type, uint32_t arg5);
int32_t __fastcall RecordType2_Update(uint32_t slot_index, struct EffectSlot *entry, void *pool);
uint32_t Game_HandleEscapeKey(void);
void __fastcall NullState_Enter(int prev_state);
void __fastcall NullState_Leave(int next_state);
void NullState_Frame(void);
void __fastcall InitState_Enter(int prev_state);
void __fastcall InitState_Leave(int next_state);
void InitState_Frame(void);
void __fastcall InitPlayState_LoadMission(int prev_state);
void __fastcall InitPlayState_Leave(int next_state);
void InitPlayState_Frame(void);
void __fastcall PlayState_Enter(int prev_state);
void __fastcall PlayState_Leave(int next_state);
void PlayState_RunSubstateFrame(void);
}

#endif
