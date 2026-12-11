#ifndef AM_GAME_H
#define AM_GAME_H

#include "am.h"
#include "mfc.h"

struct PathLine {
    int32_t count;
#if defined(_MSC_VER)
    uint32_t cells[0];
#else
    uint32_t cells[];
#endif
};
AM_FIELD_AT(struct PathLine, cells, 4);

struct ScriptToken {
    char text[32];
};
AM_STATIC_ASSERT(sizeof(struct ScriptToken) == 0x20, "script token stride");

struct ThingToDo {
    int32_t field_0x00;
    int32_t event_id;
    int32_t trigger_delay;
    int32_t action_code;
    int32_t item_id;
    int32_t behavior;
    int32_t field_0x18;
    int32_t second_item_id;
    uint16_t map_coordinate;
    uint16_t map_coordinate_second;
    int32_t field_0x24;
    int32_t weapon_slot;
    uint32_t weapon_type;
    uint8_t weapon_count;
    uint8_t unknown_0x31[3];
    int32_t field_0x34;
    int32_t event_type;
    uint32_t message_table_dword;
    uint8_t operation;
    uint8_t unknown_0x41[3];
};
AM_STATIC_ASSERT(sizeof(struct ThingToDo) == 0x44, "0x454a88 clears 17 dwords");

struct Obj4678c0 {
    uint8_t unknown_0x000[8];
    char map_name[0x42];
};
AM_FIELD_AT(struct Obj4678c0, map_name, 8);
AM_STATIC_ASSERT(sizeof(struct Obj4678c0) == 0x4a, "0x4678d7 and 0x4678de clear 0x4a bytes");

struct Game {
    int state;
    int prev_state;
    uint32_t flags;
    AM_THISCALL int (*handler_0c)(struct Game *);
    void (*frame_handler)(void);
    AM_THISCALL void (*handler_14)(struct Game *);
    int field_0x018;
    int in_play_enter;
    int field_0x020;
    int music_enabled;
    int voice_enabled;
    int sfx_enabled;
    int map_loaded;
    int input_delay;
    int sub_state;
    int prev_sub_state;
    uint32_t last_tick_ms;
    uint32_t time_ms_a;
    uint32_t time_ms_b;
    uint32_t frame_delta_ms;
    int countdown_ms;
    CString map_name;
    int map_header_checksum;
    CString string_5c;
    int rule_file_checksum;
    int expected_rule_file_checksum;
    int net_role;
    int record_id;
    int sub_record_id;
    int key;
    int mission_selected;
    int army_slot_index;
    int boot_camp_active;
    int has_capture_game_entry;
    int draw_unoccupied_slot_icons;
    int low_option_given;
    int slow_cpu_mode;
    int running_from_cdrom;
    void (*on_input_delay_done)(void);
};

AM_FIELD_AT(struct Game, state, 0x0);
AM_FIELD_AT(struct Game, prev_state, 0x4);
AM_FIELD_AT(struct Game, flags, 0x8);
AM_FIELD_AT(struct Game, handler_0c, 0xc);
AM_FIELD_AT(struct Game, frame_handler, 0x10);
AM_FIELD_AT(struct Game, handler_14, 0x14);
AM_FIELD_AT(struct Game, in_play_enter, 0x1c);
AM_FIELD_AT(struct Game, input_delay, 0x34);
AM_FIELD_AT(struct Game, sub_state, 0x38);
AM_FIELD_AT(struct Game, prev_sub_state, 0x3c);
AM_FIELD_AT(struct Game, last_tick_ms, 0x40);
AM_FIELD_AT(struct Game, time_ms_a, 0x44);
AM_FIELD_AT(struct Game, time_ms_b, 0x48);
AM_FIELD_AT(struct Game, frame_delta_ms, 0x4c);
AM_FIELD_AT(struct Game, countdown_ms, 0x50);
AM_FIELD_AT(struct Game, map_name, 0x54);
AM_FIELD_AT(struct Game, string_5c, 0x5c);
AM_FIELD_AT(struct Game, expected_rule_file_checksum, 0x64);
AM_FIELD_AT(struct Game, on_input_delay_done, 0x98);
AM_STATIC_ASSERT(sizeof(struct Game) == 0x9c, "struct Game is 0x9c bytes");

struct DialogRes206 {
    void *vtable;
    uint8_t unknown_0x004[0x58];
    CString text;
};
AM_FIELD_AT(struct DialogRes206, vtable, 0x0);
AM_FIELD_AT(struct DialogRes206, text, 0x5c);

struct Dlg108 {
    uint8_t unknown_0x000[0x5c];
    int32_t radio_choice;
    uint8_t unknown_0x060[0x08];
};
AM_FIELD_AT(struct Dlg108, radio_choice, 0x5c);
AM_STATIC_ASSERT(sizeof(struct Dlg108) == 0x68, "Dlg108 stack object size");

struct Dlg129 {
    uint8_t unknown_0x000[0x60];
};
AM_STATIC_ASSERT(sizeof(struct Dlg129) == 0x60, "Dlg129 stack object size");

struct ListBoxDialog {
    void *vtable;
    uint8_t unknown_0x004[0x58];
    uint32_t button_id;
    uint32_t selected_index;
    uint32_t field_0x064;
};
AM_FIELD_AT(struct ListBoxDialog, button_id, 0x5c);
AM_FIELD_AT(struct ListBoxDialog, selected_index, 0x60);
AM_FIELD_AT(struct ListBoxDialog, field_0x064, 0x64);

struct ConnectionDlg {
    uint8_t unknown_0x000[0x5c];
    uint32_t list_index;
};
AM_FIELD_AT(struct ConnectionDlg, list_index, 0x5c);

struct ConnectionListItem {
    uint32_t guid_dword_0;
    uint32_t guid_dword_1;
    uint32_t guid_dword_2;
    uint32_t guid_dword_3;
    void *address_data;
    uint32_t address_size;
};
AM_FIELD_AT(struct ConnectionListItem, address_data, 0x10);
AM_FIELD_AT(struct ConnectionListItem, address_size, 0x14);

struct Obj699ad0 {
    uint8_t unknown_0x000[0x1c];
    void *hwnd;
};
AM_FIELD_AT(struct Obj699ad0, hwnd, 0x1c);

struct Obj450880 {
    uint8_t unknown_0x000[0x60];
    uint32_t selected_index;
};
AM_FIELD_AT(struct Obj450880, selected_index, 0x60);

struct GameStateHandlers {
    AM_FASTCALL void (*enter)(int prev_state);
    AM_FASTCALL void (*leave)(int next_state);
    AM_THISCALL int (*handler_0c)(struct Game *);
    void (*frame_handler)(void);
    AM_THISCALL void (*handler_14)(struct Game *);
};
AM_STATIC_ASSERT(sizeof(struct GameStateHandlers) == 20, "state record size (lea [eax+eax*4], *4)");

#define GAME_STATE_COUNT 8

#define GAME_NULL_STATE          0
#define GAME_INIT_STATE          1
#define GAME_MOVIE_STATE         2
#define GAME_TITLE_SCREEN_STATE  3
#define GAME_INIT_PLAY_STATE     4
#define GAME_PLAY_STATE          5
#define GAME_EXIT_PLAY_STATE     6
#define GAME_TEST_STATE          7

#define NULL_SUB_STATE           0
#define PLAY_SUB_STATE           1
#define PLAY_SETUP_SUB_STATE     2
#define PLAY_OPTIONS_SUB_STATE   3
#define STAT_SUB_STATE           4

#define GAME_FLAG_SETSTATE_RUNNING 0x80

#define LOAD_PROGRESS_TOTAL      0x4e20

#if AM_HYBRID
#define g_game               AM_AT(struct Game *, 0x4b3f70)
#define g_game_state_handlers (&AM_AT(struct GameStateHandlers, 0x4b3f78))
#define g_game_state_names   (&AM_AT(const char *, 0x4b40b8))
#define g_sub_state_names    (&AM_AT(const char *, 0x4b4138))
#endif

AM_THISCALL uint32_t Game_SetFlags(struct Game *game, uint32_t bits);
AM_THISCALL uint32_t Game_ClearFlags(struct Game *game, uint32_t bits);
AM_THISCALL uint32_t Game_GetFlags(struct Game *game);
AM_THISCALL int Game_GetState(struct Game *game);
AM_THISCALL int Game_GetPrevState(struct Game *game);
AM_THISCALL int GameState_GetSubState(struct Game *game);
AM_THISCALL int GameState_GetPrevSubState(struct Game *game);
AM_FASTCALL const char *GameState_Name(int state);
AM_FASTCALL const char *GameState_SubStateName(int sub_state);
AM_THISCALL void GameState_RunHandler(struct Game *game);
AM_THISCALL void Game_CallHandler14(struct Game *game);
AM_THISCALL void Game_TickCountdown(struct Game *game);
AM_THISCALL intptr_t Game_CallHandler0c(struct Game *game);
AM_THISCALL void Game_SetState(struct Game *game, int state);
AM_THISCALL void GameState_SetSubState(struct Game *game, int sub_state);
AM_THISCALL struct Game *Game_Construct(struct Game *game);
AM_THISCALL void Game_Destruct(struct Game *game);
void Game_StaticInit(void);
void Game_ConstructStatic(void);
void Game_RegisterStaticDestructor(void);
void Game_DestroyStatic(void);
AM_THISCALL void Game_ToggleField24(struct Game *game);
AM_THISCALL void Game_ToggleField28(struct Game *game);
AM_THISCALL void Game_Nop_423f20(struct Game *game);
void fn_423f30(void);
void fn_424450(void);
struct Obj6a5050;
AM_FASTCALL uint32_t Obj6a5050_SetState(struct Obj6a5050 *obj, uint32_t state);
AM_FASTCALL uint32_t Audio_SetVolumeFromPercent(int32_t id, int32_t level, int32_t arg);
struct ArmyItem; struct Obj4490d0;
AM_THISCALL void *ObjId_Lookup(int32_t id);
AM_THISCALL struct ArmyItem *Army_GetItemById(uint32_t id);
AM_THISCALL struct Obj4490d0 *ObjId_GetArmyObj4490d0(uint32_t id);
struct tagRECT;
AM_FASTCALL uint32_t Rect_Intersect(const struct tagRECT *a, const struct tagRECT *b, struct tagRECT *out);
AM_THISCALL int32_t Table50504c_GetShort_445c50(int32_t index);
AM_THISCALL int32_t Table50504e_GetShortByIndex_445c60(int32_t index);
AM_THISCALL int32_t Army_FindNextOccupied_41ac60(int32_t army);
AM_FASTCALL int32_t Audio_CreateBufferDispatchByFlags(uint32_t ecx, int32_t edx, uint32_t a, uint32_t flags);
AM_THISCALL uint32_t Audio_GetCategoryVolume(uint32_t kind);
AM_FASTCALL int32_t Audio_PlayBufferScaledByCategory1(int32_t id, int32_t b);
AM_FASTCALL uint32_t DirectDraw_ShowError(const char *text, int32_t code);
struct HDC__;
AM_THISCALL long DDraw_ReleaseBackSurfaceDC_406640(struct HDC__ *hdc);
struct CMainFrame;
AM_THISCALL uint32_t MainFrame_ClearGameFlagsAndRestoreSurfaces(struct CMainFrame *frame);
AM_FASTCALL uint32_t Math_AngleBetweenShortPoints(const int16_t *from, const int16_t *to);
void Table4d8108_StopAndReleaseEntriesByCategory(void);
struct ActionState;
AM_FASTCALL uint32_t Obj4395b0_SetIndex_439660(struct ActionState *obj, int32_t row);
AM_THISCALL void Obj4395b0_Free(struct ActionState *obj);
AM_THISCALL uint32_t Obj4395b0_SetPointAndDir_4396c0(struct ActionState *obj, uint32_t xy);
AM_THISCALL int32_t Obj4395b0_GetTable4b83b0Entry8_43a140(const struct ActionState *obj);
AM_FASTCALL int32_t Forward_Obj4395b0_GetTable4b83b0Entry8_43a160(int32_t unused, const struct ActionState *obj);
struct AiDefaultRecord; struct AiDefaultSubRecord;
AM_THISCALL int32_t Table4fe4c0_FindIndexById(uint32_t key);
AM_FASTCALL int32_t Rec4fe4c0_FindSubIndexByWord(const struct AiDefaultRecord *rec, uint32_t key);
AM_FASTCALL int32_t Rec4fe4c0Sub_FindIndexByKey(const struct AiDefaultSubRecord *sub, uint32_t key);
#undef fn_4230e0
struct AiDefaultLeafRecord;
AM_FASTCALL struct AiDefaultLeafRecord *fn_4230e0(struct AiDefaultSubRecord *sub, uint32_t key);
AM_THISCALL void Audio_StartOrStopSoundOfTable4fe4c0Entry(int32_t flag);
AM_FASTCALL int32_t Audio_StartSoundByIdWithPercentVolume(int32_t id, int32_t b);
AM_THISCALL void Audio_StartMappedSoundForCode(int32_t n);
void Army_RunUpdateSequence(void);
struct ArmyItem;
AM_THISCALL int32_t Obj_MaxOf427b50OverSlotsB4(struct ArmyItem *item);
struct ObjE4;
AM_FASTCALL void ObjE4_SetFlag1Chain_414770(struct ObjE4 *obj, int32_t all);
AM_FASTCALL void ObjE4_ClearBit0Chain_4147c0(struct ObjE4 *obj, int32_t all);
AM_FASTCALL void ObjE4_SetDirTarget_414880(struct ObjE4 *obj, int32_t a, int32_t b);
AM_FASTCALL void ObjE4_SetField9E_414900(struct ObjE4 *obj, int32_t a, int32_t b);
AM_FASTCALL void ObjE4_SetFieldDC_414990(struct ObjE4 *obj, int32_t mode, int32_t value);
AM_THISCALL void ObjChain_AdvanceAnimFrames_415200(struct ObjE4 *obj);
struct Army; struct ArmyItem; struct Trooper; struct HDC__;
AM_THISCALL void Army_ReleaseItems(struct Army *army);
void Table4fdfd8_ReleaseAllAndAnimSeqs(void);
AM_FASTCALL struct Trooper *ArmyItem_FindNearestSlotToPoint(struct ArmyItem *item, void *p);
struct HDC__ *Surface4e2e4c_GetDCReturnSelfOrNull_406620(void);
AM_FASTCALL void Gfx_DrawRleSprite(int32_t x, int32_t y, const uint8_t *data, uint32_t skip,
                                   int32_t row0, uint32_t width, int32_t row1);
AM_FASTCALL void Gfx_BlitRleRowsToScreenBuffer(int32_t x, int32_t y, const uint8_t *data, uint32_t skip,
                           int32_t row0, uint32_t width, int32_t row1);
AM_FASTCALL void Gfx_DrawRleSpriteRemap(int32_t x, int32_t y, const uint8_t *data, uint32_t skip,
                           int32_t row0, uint32_t width, int32_t row1, const uint8_t *remap);
struct CMainFrame; struct KeyDispatchEntry;
AM_THISCALL uint32_t KeyBinding_DispatchKey(struct CMainFrame *frame, const struct KeyDispatchEntry *rec,
                               uint32_t value, uint32_t arg);
struct Mask16;
AM_THISCALL void Grid507f78_DecrementByMask16(const struct Mask16 *m);
struct Vehicle;
AM_THISCALL void Grid507f78_IncrementByMask16(struct Vehicle *obj);
AM_THISCALL void Obj416430_DecrementMask16_416430(struct Vehicle *obj);
AM_THISCALL void Item_Release_41bec0(struct ArmyItem *item);
AM_FASTCALL void ArmyItem_SetField0x0e4_41c920(struct ArmyItem *item, uint32_t v);
AM_THISCALL void ArmyItem_SetField0xa4ToMinus2_41cbd0(struct ArmyItem *item);
void PlayState_RunFrameUpdate_419ba0(void);
AM_FASTCALL void Vec2s16_ClampLengthTo32(int16_t *x, int16_t *y);
AM_FASTCALL void Gfx_PutPixelCurrentColor(int32_t x, int32_t y);
AM_FASTCALL void MousePoint_AddDeltaClamped_40e100(int32_t dx, int32_t dy);
void PlayState_UpdateFrame(void);
void Viewport_UpdateRectFromCenter(void);
struct Mask16;
AM_FASTCALL void Mask16_CountSetBitsAndFailedCellTests(uint32_t n, const struct Mask16 *m, int32_t *count, int32_t *blocked);
AM_FASTCALL uint32_t ItemMask_TestCell(int32_t x, int32_t y, const struct Mask16 *m);
void Ptrs4f72b0_ReleaseAll(void);
AM_FASTCALL void Extents4e3034_UpdateMaxByDistance_40ddb0(const int16_t *pt, int32_t strength);
struct TargetNode;
AM_THISCALL void List691968_UnlinkObjAndFree(struct TargetNode *node);
struct ObjE4; struct Image; struct CMainFrame; struct tagRECT;
AM_FASTCALL void Bytes_CopyWithOptionalLookup(uint8_t *dst, const uint8_t *src, const uint8_t *remap, int32_t n);
int32_t DDraw_ColorFillPrimary(void);
AM_FASTCALL void ObjE4_ClearAndCreateObject_4146f0(int32_t ecx, int32_t edx, struct ObjE4 *obj, uint32_t arg);
AM_FASTCALL void Globals4fdfb8_SetValuesKeepingPrevious(int32_t a, int32_t b, int32_t c);
AM_FASTCALL void ObjE4_Init_414340(struct ObjE4 *obj, int32_t x, int32_t y, int16_t *header, int32_t start,
                           int32_t row, int32_t mode);
void Table4d8108_MuteFlag1Entries(void);
AM_FASTCALL void DDraw_BltColorFill(const struct tagRECT *rect, uint32_t edx);
AM_FASTCALL int32_t Gfx_TextWidth(const char *text, int32_t font);
AM_FASTCALL void Obj413050_BltToPrimary(struct Image *obj, int32_t x, int32_t y);
AM_THISCALL void CMainFrame_4094b0(struct CMainFrame *frame);
AM_THISCALL int32_t Text_ReadNextToken(char *dst);
AM_FASTCALL int32_t Gfx_MeasureText(const char *text, int16_t *out, int32_t font);
AM_STDCALL uint32_t Display_RestoreLostSurfaces(uint32_t flag);
AM_FASTCALL int32_t Audio_StartSoundByIdAndFlags(int32_t id, uint32_t dx, int32_t loop);
struct Msg425330;
AM_THISCALL void Net_AppendMsgToSendBuffer(struct Msg425330 *msg);
AM_THISCALL void Ai_LoadResource(const char *name);
struct Display;
AM_THISCALL void Obj507e18_SetField0(struct Display *obj, int32_t value);
void Block4f7808_ZeroFill(void);
void Keyword_VEHICLE_DANGER(void); void Keyword_VEHICLE_STANDOFF(void); void Keyword_TROOPER_SLIDE_RATE(void); void Keyword_DEFENSE_RADIUS(void);
void Keyword_ATTACK_RADIUS(void); void Keyword_FOLLOW_RADIUS(void); void Keyword_FOLLOW_ENGAGED_RADIUS(void); void Keyword_PARACOUNT(void);
struct HDC__; struct tagSIZE;
AM_FASTCALL void Gfx_GetTextExtent(struct HDC__ *hdc, const char *text, struct tagSIZE *size);
void Audio_ReleaseFlaggedEntryTargets(void);
AM_STDCALL void Path_NormalizeSlashesAndEnsureTrailingSlash(CString *path);
void Map_RestoreLostTileSurface(void);
int32_t DDraw_LockBackSurface(void);
AM_FASTCALL void StrSlots_Set_40e730(const char *text, int32_t slot);
AM_THISCALL void Rec4e30ec_ClearForKey_40e6a0(int32_t key);
uint32_t Gfx_RefreshSavedRectThenBlt(void);
struct Weapon;
void Gfx_BltSavedRectToSurface4e2e48(void);
void Gfx_Save16x16BlockToSurface4fe49c(void);
AM_FASTCALL struct Weapon *Obj446190_Init_446190(struct Weapon *obj, int32_t kind, int32_t count);
struct IDirectSoundBuffer;
AM_FASTCALL long DSBuffer_GetFrequency(struct IDirectSoundBuffer *buf, unsigned long *frequency);
AM_FASTCALL long DSBuffer_SetFrequency(struct IDirectSoundBuffer *buf, unsigned long frequency);
AM_FASTCALL long DSBuffer_GetVolume(struct IDirectSoundBuffer *buf, long *volume);
AM_FASTCALL long DSBuffer_SetVolume(struct IDirectSoundBuffer *buf, long volume);
AM_FASTCALL long DSBuffer_GetPan(struct IDirectSoundBuffer *buf, long *pan);
AM_FASTCALL long DSBuffer_SetPan(struct IDirectSoundBuffer *buf, long pan);
AM_THISCALL int32_t DSBuffer_StopIfNonNull(struct IDirectSoundBuffer *buf);
struct CellMask810; struct Mask16; struct CMainFrame;
AM_FASTCALL int32_t ObjE4_FillRectCellMask_40d0d0(struct ObjE4 *obj, struct CellMask810 *mask);
AM_FASTCALL int32_t Bitmap_CopyDib8(uint8_t *dst, int32_t dst_pitch, const uint8_t *src, int32_t width,
                              int32_t height, const uint8_t *table);
AM_FASTCALL void Army_BuildItemFootprintMask(int32_t angle, int32_t kind, uint32_t pos, struct Mask16 *mask);
AM_THISCALL void CMainFrame_OnChar(struct CMainFrame *frame, uint32_t ch, uint32_t rep, uint32_t flags);
int ShowError(const char *fmt, ...);
AM_THISCALL int32_t JoinTextFiles(int32_t n);
struct GlyphHeader {
    uint16_t width;
    uint16_t height;
};

struct GlyphOffsetTable {
    uint16_t glyph_offsets[96];
};

AM_FASTCALL void Rle_FillClippedRuns(int32_t x, int32_t y, const uint8_t *shape, uint32_t left,
                           uint32_t first_row, uint32_t right, uint32_t end_row, uint32_t colour);
struct tagRECT;
AM_FASTCALL int32_t Rect_OffsetClip_404ee0(const struct tagRECT *r, int32_t *px, int32_t *py, struct tagRECT *out);
AM_FASTCALL void RemapBackBufferPixels(int32_t x, int32_t y, const uint8_t *shape, uint32_t left,
                           uint32_t first_row, uint32_t right, uint32_t end_row);
AM_FASTCALL void ObjE4_SetFrameCallback(struct ObjE4 *obj, AM_THISCALL void (*callback)(struct ObjE4 *), uint32_t a, uint32_t b);
AM_THISCALL uint32_t ObjE4_ClearCC_D0_414860(struct ObjE4 *obj);
AM_FASTCALL void Obj_SetField9eUnlessMinus1_4148f0(struct ObjE4 *obj, int32_t v);
AM_THISCALL int32_t Math_Mod256_414160(int32_t v);
uint32_t Map_ClearFlagsAndFreeBuffers(void);
AM_FASTCALL uint32_t Viewport_SetCenterClamped(int32_t x, int32_t y);
AM_FASTCALL uint32_t ObjId_SnapPositionToCellCenter(int32_t id, const uint32_t *fallback);
AM_FASTCALL uint32_t ObjE4_ForceRelinkGridCells_42d4e0(void *p, uint32_t edx_in);
AM_THISCALL int32_t Table4e3ad0_FindEntryByKey0(int32_t id);
AM_THISCALL uint32_t Map_Table4e3554AtLeast15AndTable608434HighNibbleClear_42a970(int32_t cell);
AM_FASTCALL void ObjE4_SetField0C_414810(void *p, int32_t value);
AM_THISCALL void Set_g_4b2878_ToTwoMinusEcxNonzero_413a20(int32_t x);
AM_FASTCALL uint32_t Army_SetDwordAt4f9194(int32_t a, int32_t b, uint32_t value);
AM_FASTCALL void ObjE4_SetFieldA0_4146c0(void *p, int32_t v);
AM_THISCALL uint32_t Army_SetDword1OfArmy0IfArgIs1_441dd0(int32_t x);
AM_THISCALL uint32_t Army_SetDword2OfArmy0IfArgIs1_441df0(int32_t x);
AM_THISCALL uint32_t Army_SetDword3OfArmy0IfArgIs1_441e20(int32_t x);
void Table4d8108_MuteFlag4Entries(void);
void Table4d8108_MuteFlag8Entries(void);
AM_FASTCALL uint32_t Audio_AddEntry(int32_t id, int32_t handle, uint32_t flags);
struct App;
AM_THISCALL uint32_t App_MessageLoop(struct App *app);
AM_FASTCALL uint32_t wrap_RegSetValueExA_4324d0(void *hkey, char *name, void *data, uint32_t size);
AM_FASTCALL uint32_t wrap_RegQueryValueExA(void *hkey, char *name, void *data, void *size);
AM_FASTCALL uint32_t Viewport_SetCenterFromObj_40e520(void *p, int32_t flag, int32_t a, int32_t b);
void PlaySubState_DispatchStartupEvent_424930(void);
AM_THISCALL uint32_t Net_CreateDirectPlayLobby(uint32_t unused_ecx, void *out);
struct CSpriteCatalog;
AM_THISCALL void SpriteCatalog_Release(struct CSpriteCatalog *catalog);
uint32_t DDraw_LockBackSurfaceIfUnlocked(void);
#undef CMainFrame_OnKeyUp
AM_THISCALL void CMainFrame_OnKeyUp(struct CMainFrame *frame, uint32_t key, uint32_t repeat, uint32_t flags);
void Gfx_LockSurface4e2e5c(void);
struct CSpriteSequence;
AM_THISCALL struct CSpriteSequence *CSpriteSequence_428a20(struct CSpriteSequence *seq);
#undef SaveAsf
AM_FASTCALL uint32_t SaveAsf(int32_t row, uint32_t dx, uint32_t a, uint32_t b);
#undef Obj_HasIndexEntry_449ab0
struct Obj4490d0;
AM_FASTCALL uint32_t Obj_HasIndexEntry_449ab0(int32_t index, struct Obj4490d0 *obj);
#undef ObjKind_Dispatch3Args_431f60
struct ObjHead;
AM_FASTCALL uint32_t ObjKind_Dispatch3Args_431f60(struct ObjHead *obj, int32_t value, int32_t a, uint32_t *b, uint32_t c);
#undef ObjHead_449d10
AM_THISCALL int32_t ObjHead_449d10(struct ObjHead *obj);
#undef Obj_AddGlobal4b3f70Field4c_ToField8
struct Weapon;
AM_THISCALL uint32_t Obj_AddGlobal4b3f70Field4c_ToField8(struct Weapon *obj);
#undef Rec4e30ec_ClearPosAndGridMask_40e560
struct MapObject;
AM_THISCALL void Rec4e30ec_ClearPosAndGridMask_40e560(struct MapObject *rec);
#undef Obj_GetHighNibbleX4_From4e355c
AM_THISCALL uint32_t Obj_GetHighNibbleX4_From4e355c(struct ObjHead *obj);
#undef Obj_GetKindValuePlusCellNibble_449f20
AM_THISCALL int32_t Obj_GetKindValuePlusCellNibble_449f20(struct ObjHead *obj);
#undef Obj_PlaySoundWithZeroArg_434b90
AM_FASTCALL uint32_t Obj_PlaySoundWithZeroArg_434b90(uint32_t cx, uint32_t dx, uint32_t s1, uint32_t s2, uint32_t s3,
                               uint32_t s4, uint32_t s5, uint32_t s6, uint32_t s7, uint32_t s8);

#define TileGrid_GetCellValuePlusMaxObjValueAtPoint ((AM_THISCALL int32_t (*)(void *))0x435dc0)
#undef Obj43b480_SetMode_43e110
AM_FASTCALL uint32_t Obj43b480_SetMode_43e110(struct Trooper *unit, int32_t value, uint32_t arg);
#undef Army_ResetTotalsAndPlaceUnitRecords
AM_FASTCALL void Army_ResetTotalsAndPlaceUnitRecords(int32_t army, int32_t group);
#undef Grid_CollectHitsAtPoint
AM_THISCALL int32_t Grid_CollectHitsAtPoint(int16_t *point);
#undef SetCurrentWeapon
AM_FASTCALL uint32_t SetCurrentWeapon(struct Obj4490d0 *obj, int32_t index);
struct IndexLinkNode;
#undef List6975f8_AppendNode
struct IndexLinkNode *List6975f8_AppendNode(void);
#undef Obj_Free0x268And0x2c_ZeroShort1c_448650
AM_THISCALL void Obj_Free0x268And0x2c_ZeroShort1c_448650(struct Obj4490d0 *obj);
#undef Rec4e30ec_SetPosition
AM_FASTCALL uint32_t Rec4e30ec_SetPosition(struct MapObject *rec, int16_t *pos);
#undef Obj4490d0_TurnHeadingByMouseOrStep_4471c0
AM_FASTCALL int32_t Obj4490d0_TurnHeadingByMouseOrStep_4471c0(struct Obj4490d0 *obj, int32_t mode);
#undef Bitmap_ReadAndConvertDib
AM_FASTCALL uint32_t Bitmap_ReadAndConvertDib(uint32_t file, uint32_t output);
struct Image;
#undef Image_Release
AM_THISCALL void Image_Release(struct Image *img);
struct GdiObjectPair;
#undef InitSystemPalette
AM_FASTCALL uint32_t InitSystemPalette(char *name, struct GdiObjectPair *out);
#undef Cheat_Telekinetic_SetViewportCenter_448a90
AM_FASTCALL uint32_t Cheat_Telekinetic_SetViewportCenter_448a90(struct Obj4490d0 *obj, uint32_t x, uint16_t y);
#undef Army_GetDwordAt4f9194
AM_FASTCALL uint32_t Army_GetDwordAt4f9194(int32_t a, int32_t b);
struct ObjHead;
#undef Obj_GetPositionOrCenteredIfCellBlocked_41c120
AM_THISCALL uint32_t Obj_GetPositionOrCenteredIfCellBlocked_41c120(struct ObjHead *obj);
struct ActionState;
#undef Obj4395b0_Code14OrSeq_439f40
AM_FASTCALL uint32_t Obj4395b0_Code14OrSeq_439f40(int32_t code, struct ActionState *obj);
struct ObjE4;
#undef Obj_ReleaseEntryArrayAndFree_42d420
AM_THISCALL uint32_t Obj_ReleaseEntryArrayAndFree_42d420(struct ObjE4 *obj);
typedef AM_THISCALL uint32_t (*CellCallback44a5e0)(uint32_t cell);
typedef AM_THISCALL uint32_t (*CellCallback44aca0)(uint32_t cell);
#undef Game_ToggleMute_Thunk_409950
uint32_t Game_ToggleMute_Thunk_409950(void);
#undef Table_GetEntryByKind_423600
AM_FASTCALL uint32_t Table_GetEntryByKind_423600(uint32_t kind, uint32_t arg2);
struct Dlg108;
#undef Dlg_OnCommand1017_ApplyRadioChoice
AM_THISCALL uint32_t Dlg_OnCommand1017_ApplyRadioChoice(struct Dlg108 *self);
#undef Control_FireDispatch_441000
AM_THISCALL uint32_t Control_FireDispatch_441000(int32_t arg_1);
#undef Map_DrawPixelsWeightAtLeast0f_446bb0
AM_THISCALL uint32_t Map_DrawPixelsWeightAtLeast0f_446bb0(uint32_t saved_ecx);
struct Game;
struct Obj4490d0;
struct Obj6a5944;
#undef Game_ToggleField24_Thunk_409940
void Game_ToggleField24_Thunk_409940(void);
#undef Text_ReadQuotedString_422d80
AM_FASTCALL uint32_t Text_ReadQuotedString_422d80(char *out_buf, uint32_t max_len);
#undef Game_ToggleMute_423ba0
AM_THISCALL uint32_t Game_ToggleMute_423ba0(struct Game *game);
#undef Set_g_60c2e0_Clear_g_60c2e4_ThenForward_Map60c2e4_SetIfBuffersAllocated_WithEcx0_42b8f0
AM_THISCALL uint32_t Set_g_60c2e0_Clear_g_60c2e4_ThenForward_Map60c2e4_SetIfBuffersAllocated_WithEcx0_42b8f0(uint32_t val);
#undef Obj4490d0_ForEachNearVehicle_431420
AM_THISCALL uint32_t Obj4490d0_ForEachNearVehicle_431420(struct Obj4490d0 *self);
#undef Obj6a5944_Redraw_4629a0
AM_THISCALL uint32_t Obj6a5944_Redraw_4629a0(struct Obj6a5944 *self);
struct Display;
#undef Display_Flip
AM_THISCALL uint32_t Display_Flip(struct Display *self);
struct tagPOINTS;
#undef Map_OpenFileDialog
uint32_t Map_OpenFileDialog(void);
#undef Int16_ClampToRange
AM_FASTCALL int16_t Int16_ClampToRange(int16_t value, int16_t lo, int16_t hi);
#undef Gfx_PutPixel
AM_FASTCALL uint32_t Gfx_PutPixel(const struct tagPOINTS *arg_1, uint32_t arg_2);
struct Vehicle;
#undef Obj_FireWeapon_416c60
AM_THISCALL uint32_t Obj_FireWeapon_416c60(struct Vehicle *self_);
struct MapView;
struct Obj6a5050;
#undef FloatMinusS5eDivF50PlusG4e2ff8_439050
AM_THISCALL long double FloatMinusS5eDivF50PlusG4e2ff8_439050(struct MapView *self_, float value);
#undef Lobby_LoadRuleFile
AM_THISCALL uint32_t Lobby_LoadRuleFile(struct Obj6a5050 *self);
struct MapView;
struct Obj6a5050;
#undef Audio_ServiceReleaseCompact_4037c0
uint32_t Audio_ServiceReleaseCompact_4037c0(void);
#undef UnitRecords_PlaceAll
AM_FASTCALL int32_t UnitRecords_PlaceAll(void *records, int32_t count, int32_t restore);
#undef Army_CreateObjectsFromTable4fdfac
AM_THISCALL void Army_CreateObjectsFromTable4fdfac(int32_t army);
#undef Input_PollKeyboardAnyKey
uint32_t Input_PollKeyboardAnyKey(void);
#undef Obj_ShortField5ePlusScaledOffsetFromGlobal4e2ff8_438ff0
AM_THISCALL long double Obj_ShortField5ePlusScaledOffsetFromGlobal4e2ff8_438ff0(struct MapView *self_, float value);
#undef BootCamp_Load_4630a0
AM_THISCALL uint32_t BootCamp_Load_4630a0(struct Obj6a5050 *self);
#undef MapEntry_CheckFileAndEnterScreen
AM_THISCALL uint32_t MapEntry_CheckFileAndEnterScreen(struct Obj6a5050 *obj);
struct Obj6a5944;
#undef fn_4627a0
AM_THISCALL uint16_t fn_4627a0(struct Obj6a5944 *obj);
struct MapView;
#undef Obj_ShortField5cPlusScaledOffsetFromGlobal4e2ff4_438fc0
AM_THISCALL long double Obj_ShortField5cPlusScaledOffsetFromGlobal4e2ff4_438fc0(struct MapView *self_, float value);
struct Obj4b4188;
#undef Bitmap_EncodeRowRuns_Offsets32
AM_FASTCALL uint32_t Bitmap_EncodeRowRuns_Offsets32(const uint8_t *pixels, uint8_t **out, int32_t width, int32_t height, int32_t unused, const uint8_t *remap);
#undef Net_Reset
AM_THISCALL uint32_t Net_Reset(struct Obj4b4188 *obj_arg);
struct CSpriteCatalog;
struct CrtFile;
struct DibImage;
struct DriveManager;
struct NetConnection;
struct NetPlayerRecord;
struct Vehicle;
struct Obj6a5050;
struct ObjE4;
struct SoundBufferRecord;
#undef CpuInfo_Detect
uint32_t CpuInfo_Detect(void);
#undef Bitmap_EncodeRowRuns_Offsets16
AM_FASTCALL uint32_t Bitmap_EncodeRowRuns_Offsets16(const uint8_t *bits, struct DibImage *out, int32_t width, int32_t height, uint32_t unused, const uint8_t *remap);
#undef Audio_ToggleVolume_407740
uint32_t Audio_ToggleVolume_407740(void);
#undef WM_COMMAND_32774_Set_g_60c2e0_1_409490
uint32_t WM_COMMAND_32774_Set_g_60c2e0_1_409490(void);
#undef CMainFrame_OnCommand40012_Set60c2e0To4_409a50
uint32_t CMainFrame_OnCommand40012_Set60c2e0To4_409a50(void);
#undef Errno_ErrorString
AM_THISCALL char *Errno_ErrorString(uint32_t arg_1);
#undef Audio_ReadStreamFromDataStart_PadSilence
AM_FASTCALL uint32_t Audio_ReadStreamFromDataStart_PadSilence(struct SoundBufferRecord *rec, void *dest, uint32_t size);
#undef Obj_ComputeProjectedPosition
AM_FASTCALL uint32_t Obj_ComputeProjectedPosition(struct ObjE4 *obj, uint32_t dir, int32_t speed);
#undef Obj_ClearAndDeploy_416f40
AM_THISCALL void Obj_ClearAndDeploy_416f40(struct Vehicle *self);
#undef List4fe4c0_ReadCurrentEntry_419120
uint32_t List4fe4c0_ReadCurrentEntry_419120(void);
#undef StrList_RemoveByString
AM_THISCALL uint32_t StrList_RemoveByString(struct DriveManager *self, const char *path);
#undef Keyword_TROOPS
AM_THISCALL uint32_t Keyword_TROOPS(uint16_t arg_1);
#undef Keyword_COLLISION
AM_THISCALL uint32_t Keyword_COLLISION(uint16_t arg_1);
#undef Keyword_DAMAGE
AM_THISCALL uint32_t Keyword_DAMAGE(uint16_t arg_1);
#undef Keyword_DRIFT
AM_THISCALL uint32_t Keyword_DRIFT(uint16_t arg_1);
#undef Net_ReceiveTracked
AM_THISCALL int32_t Net_ReceiveTracked(struct NetConnection *self, void *from, uint32_t to, uint32_t flags, void *data, void *size);
#undef Obj_DeleteAllInObArray1c
AM_THISCALL uint32_t Obj_DeleteAllInObArray1c(struct CSpriteCatalog *self);
#undef File_FindChunk
AM_FASTCALL int32_t File_FindChunk(struct CrtFile *f, int32_t tag);
#undef SetDwordAt0x600IndexedMod0x78To2_434330
AM_FASTCALL uint32_t SetDwordAt0x600IndexedMod0x78To2_434330(struct NetPlayerRecord *rec, uint32_t value);
#undef Obj_SetWord0COfPtr20_4466b0
AM_FASTCALL uint32_t Obj_SetWord0COfPtr20_4466b0(int32_t ecx, uint32_t edx);
#undef Army_InitSargeObject
AM_THISCALL uint32_t Army_InitSargeObject(int32_t army_index);
#undef Fire_TraceLine
AM_FASTCALL int32_t Fire_TraceLine(uint32_t unit_address, uint32_t unused_edx);
#undef DeployUnit
AM_FASTCALL uint32_t DeployUnit(void *unit, void *point, int16_t angle, int32_t named);
#undef Army0_GetCurPercentOfMax_448ee0
int32_t Army0_GetCurPercentOfMax_448ee0(void);
#undef Obj_WasSightedByArmyIndexRecently_449b10
AM_FASTCALL uint32_t Obj_WasSightedByArmyIndexRecently_449b10(uint32_t index, void *object);
#undef Map_AddCellsToList_44aca0
AM_FASTCALL uint32_t Map_AddCellsToList_44aca0(void *unit, int32_t start_cell, int32_t ring_count, CellCallback44aca0 callback);
#undef ImageLists4be1a8_LoadAllBmps
uint32_t ImageLists4be1a8_LoadAllBmps(void);
#undef LoadObjects_Flam
uint32_t LoadObjects_Flam(void);
#undef Obj_DispatchEventToHandlerSlot
AM_FASTCALL uint32_t Obj_DispatchEventToHandlerSlot(struct Obj6a5050 *self, uint32_t event);
#undef Obj6a5944_CallCallbackThenFn4206a0
uint32_t Obj6a5944_CallCallbackThenFn4206a0(void);
#undef Outcome_BuildBitmapName
AM_FASTCALL uint32_t Outcome_BuildBitmapName(int32_t arg_1, int32_t arg_2);
#undef Table6a5bb8_LookupValueByKey
AM_THISCALL uint32_t Table6a5bb8_LookupValueByKey(int32_t key);
struct Fn43a950Object;
struct Obj46c390;
struct Obj6a5944;
struct Pair434450;
#undef Obj_ClearHit_439bb0
AM_FASTCALL uint32_t Obj_ClearHit_439bb0(void *owner, uint32_t cell_index, uint32_t unused);
#undef fn_43a950
AM_THISCALL uint32_t fn_43a950(struct Fn43a950Object *self_);
#undef Net_AppendMsgType0x14_44b190
AM_FASTCALL uint32_t Net_AppendMsgType0x14_44b190(struct Obj46c390 *arg_1, uint32_t arg_2, uint32_t arg_3, const struct Pair434450 *arg_4, uint32_t arg_5);
#undef Rect_AppendRecord6IfContainsPoint_44e130
AM_FASTCALL uint32_t Rect_AppendRecord6IfContainsPoint_44e130( void *point, int32_t slot_kind);
#undef Lobby_Initialize
AM_THISCALL uint32_t Lobby_Initialize(struct Obj6a5944 **self);
#undef Asf_GetSlotRecord
AM_FASTCALL void * Asf_GetSlotRecord(int32_t arg_1, uint16_t arg_2);
#undef Records6a99c0_AppendZeroed
uint32_t Records6a99c0_AppendZeroed(void);
#undef Game_FrameTick
void Game_FrameTick(void);
#undef Obj5c_SetStringTruncatedAtCtrl
AM_FASTCALL uint32_t Obj5c_SetStringTruncatedAtCtrl(int32_t ecx, char *edx);
struct TargetNode;
#undef Obj_SetOrClearFlagBitsField8
AM_FASTCALL uint32_t Obj_SetOrClearFlagBitsField8(struct TargetNode *node, uint32_t mask, int32_t clear);
#undef LoadObjectsDat
AM_THISCALL uint32_t LoadObjectsDat(uint32_t this_arg);
struct ArmyItem;
struct Image;
#undef Image_Load
AM_FASTCALL int32_t Image_Load(struct Image *img, const char *name, uint32_t flags);
#undef ArmyItem_IsTargetWithinRange_41bfc0
AM_THISCALL uint32_t ArmyItem_IsTargetWithinRange_41bfc0(struct ArmyItem *item);
struct ArmyItem;
struct NetConnection;
#undef ArmyItem_Dispatch_41b350
AM_THISCALL uint32_t ArmyItem_Dispatch_41b350(struct ArmyItem *self);
#undef Armies_RefreshItemTargets_41c840
uint32_t Armies_RefreshItemTargets_41c840(void);
#undef Armies_SetObjsField44From41d0c0_41d000
uint32_t Armies_SetObjsField44From41d0c0_41d000(void);
#undef Net_DispatchPacketSubMessages
AM_FASTCALL uint32_t Net_DispatchPacketSubMessages(struct NetConnection *conn, uint32_t arg_2);
struct ArmyItem;
struct DibImage;
struct Image;
struct TargetNode;
struct MapView;
struct Obj6a5050;
struct Obj6a5944;
struct CSpriteCatalog;
struct Vehicle;
struct Obj4b4188;
struct CWndControl;
#undef Wnd_DefaultThenRedraw_44fae0
AM_THISCALL uint32_t Wnd_DefaultThenRedraw_44fae0(struct CWndControl *self, uint32_t a2, uint32_t a3);
#undef fn_45d0c0
AM_FASTCALL uint32_t fn_45d0c0(int32_t arg_1, uint32_t arg_2);
#undef Screen_CreateInputBindingRows_Variant2
AM_THISCALL uint32_t Screen_CreateInputBindingRows_Variant2(void *slot);
#undef fn_45d4a0
AM_THISCALL uint32_t fn_45d4a0(int32_t this_);
#undef Obj_GetField0x010OrG4e3aa4_43b0a0
AM_FASTCALL uint32_t Obj_GetField0x010OrG4e3aa4_43b0a0(int32_t arg_1, uint32_t arg_2);
#undef wrap_SendMessageA_44f5c0
AM_THISCALL uint32_t wrap_SendMessageA_44f5c0(struct ConnectionDlg *self);
struct Obj450880;
struct Point16;
#undef Gfx_DrawLineGdi
AM_FASTCALL uint32_t Gfx_DrawLineGdi(struct Point16 *from, struct Point16 *to, unsigned long color, int32_t clip);
#undef Table4e3ac8_ReleaseEntryByField14
AM_FASTCALL int32_t Table4e3ac8_ReleaseEntryByField14(int32_t arg_1, uint32_t arg_2);
#undef Records_ObjIdLookupSetField0xc_41ab30
AM_FASTCALL uint32_t Records_ObjIdLookupSetField0xc_41ab30(void *arg_1, int32_t arg_2, uint32_t arg_3);
#undef ArmyItem_StorePos94Cell98ByEdxSelector_41b270
AM_FASTCALL uint32_t ArmyItem_StorePos94Cell98ByEdxSelector_41b270(struct Obj4490d0 *a1, int32_t a2, uint32_t a3, struct Obj4490d0 *a4, uint32_t a5);
#undef ObjId_ApproxDistanceDifference
AM_FASTCALL int32_t ObjId_ApproxDistanceDifference(uint32_t arg_1, uint32_t arg_2, int32_t arg_3);
#undef Map_KeepBestCellByDistanceScore_430910
AM_THISCALL uint32_t Map_KeepBestCellByDistanceScore_430910(uint32_t arg_1);
#undef Net_SendMsgType2
AM_THISCALL uint32_t Net_SendMsgType2(struct MapObject *self);
#undef Map_ReleaseAndLoadImageThenInstallHandlerTable_441f70
uint32_t Map_ReleaseAndLoadImageThenInstallHandlerTable_441f70(void);
#undef fn_4466e0
AM_THISCALL int32_t fn_4466e0(struct Obj4490d0 *self);
#undef Dlg699bc0_ShowMode0_SelectFirstGetSel
AM_THISCALL uint32_t Dlg699bc0_ShowMode0_SelectFirstGetSel(struct Obj450880 *self);
#undef ListBox_DispatchItemDataAtIndex
AM_THISCALL uint32_t ListBox_DispatchItemDataAtIndex(int32_t arg_1);
#undef Obj_ClearByte4_458b30
AM_THISCALL void Obj_ClearByte4_458b30(struct MapObject *rec);
#undef Input_ToggleMouseRight
uint32_t Input_ToggleMouseRight(void);
#undef Btn_Back_4634b0
AM_THISCALL uint32_t Btn_Back_4634b0(struct Game *self);
#undef AudioMenu_IncreaseCategory1Setting
AM_THISCALL uint32_t AudioMenu_IncreaseCategory1Setting(struct Obj6a5050 *self_);
#undef AudioMenu_IncreaseCategory4Setting
AM_THISCALL uint32_t AudioMenu_IncreaseCategory4Setting(struct Obj6a5050 *self_);
#undef String_CopyTruncateAtFirstDot
AM_FASTCALL uint32_t String_CopyTruncateAtFirstDot(char *dest, char *src);
#undef Viewport_StoreArgAndSetCenterFromObj_46bb40
AM_THISCALL uint32_t Viewport_StoreArgAndSetCenterFromObj_46bb40(uint32_t arg_1);
#undef PlayState_FreeAllBuffersAndTables
uint32_t PlayState_FreeAllBuffersAndTables(void);
#undef ObjE4_AccumulateDirDelta_414ff0
AM_FASTCALL uint64_t ObjE4_AccumulateDirDelta_414ff0(struct ObjE4 *obj, int32_t sequence_id, int32_t row, int32_t mode);
#undef Script_ReadQuotedNameOrNoUnit_422640
AM_THISCALL uint32_t Script_ReadQuotedNameOrNoUnit_422640(char *arg_1);
#undef Screen_CreateFromDesc4d1158_StampTime
AM_THISCALL uint32_t Screen_CreateFromDesc4d1158_StampTime(void *self);
struct CSpriteSequence;
struct Obj45cc50;
#undef CSpriteSequence_428b20
AM_THISCALL uint32_t CSpriteSequence_428b20(struct CSpriteSequence *self);
#undef Obj45d100_CallEachChildUntilNonzero
AM_THISCALL uint32_t Obj45d100_CallEachChildUntilNonzero(struct Obj45cc50 *self_);
struct ArmyItem;
struct ObjE4;
#undef ObjE4_LinkChildAndSetFlag2
AM_FASTCALL uint32_t ObjE4_LinkChildAndSetFlag2(struct ObjE4 *ecx, struct ObjE4 *edx);
#undef ArmyItem_SetDword6cWord70_417330
AM_FASTCALL uint32_t ArmyItem_SetDword6cWord70_417330(struct ArmyItem *item, uint32_t *src, uint16_t value);
#undef Keyword_SCENARIO
AM_THISCALL uint32_t Keyword_SCENARIO(uint16_t arg_1);
#undef Obj_UpdateScriptPadsOnCellChange_45b0b0
AM_THISCALL uint32_t Obj_UpdateScriptPadsOnCellChange_45b0b0(int32_t arg_1);
struct ArmyItem;
struct CellMask810;
struct DlgMap4a0fe0Obj;
struct Entry46b0e0;
struct Mask16;
struct ObjectMsg;
struct Vehicle;
struct PathFollower;
struct Obj4490d0;
struct ListBoxDialog;
struct StateAnimator;
struct Obj463580This;
struct NetConnection;
struct ScenarioGroupArmy;
struct DashboardEntry;
struct Obj6a5050;
struct Box16;
struct ObjE4;
struct PathResult;
struct MapObject;
struct SoundBufferRecord;
struct AiDefaultRecord;
struct NetPlayerRecord;
struct tagPOINTS;
struct tagRECT;
#undef Dialog44f710_RunModalLoop
int32_t Dialog44f710_RunModalLoop(void);
#undef Table4e31c0_FindEntryAtPoint
AM_FASTCALL struct MapObject *Table4e31c0_FindEntryAtPoint(int16_t x, int16_t y, int32_t group);
#undef Table4e31c0_FindEntryHitByPoint
AM_FASTCALL struct MapObject *Table4e31c0_FindEntryHitByPoint(const int16_t *point, int32_t index);
#undef Obj_BuildCellMaskFromSurface_40cc10
AM_FASTCALL int32_t Obj_BuildCellMaskFromSurface_40cc10(struct ObjE4 *obj, struct CellMask810 *mask);
#undef Map_BuildCellPositionTable_40db10
void Map_BuildCellPositionTable_40db10(void);
#undef Audio_CreateSoundBufferFromWave
AM_FASTCALL int32_t Audio_CreateSoundBufferFromWave(uint32_t arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef Audio_CreateStreamingBufferFromWave
AM_FASTCALL int32_t Audio_CreateStreamingBufferFromWave(uint32_t arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef Audio_ReadStreamFromCurrentPos_PadSilence
AM_FASTCALL uint32_t Audio_ReadStreamFromCurrentPos_PadSilence(struct SoundBufferRecord *rec, void *dest, uint32_t size, uint32_t mark);
#undef ObjE4_SelectEntryById_414440
AM_FASTCALL void ObjE4_SelectEntryById_414440(struct ObjE4 *obj, uint16_t id);
#undef Obj_RampSpeedWordB8TowardTarget
AM_FASTCALL void Obj_RampSpeedWordB8TowardTarget(struct Vehicle *self_, int32_t request);
#undef Army_AddDeployUnit_416d40
AM_FASTCALL uint32_t Army_AddDeployUnit_416d40(uint32_t army_index, int32_t type);
#undef DeployUnit_417010
AM_FASTCALL uint32_t DeployUnit_417010(struct Vehicle *obj, int16_t *point, int16_t angle);
#undef DeployUnit_AndSendNetMsg
AM_FASTCALL uint32_t DeployUnit_AndSendNetMsg(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef Obj416430_CollectHits_417ef0
AM_FASTCALL int32_t Obj416430_CollectHits_417ef0(struct Vehicle *obj, struct Mask16 *mask, int32_t *cells);
#undef UpdateStatesAndSaveAsf_419230
uint32_t UpdateStatesAndSaveAsf_419230(void);
#undef LoadMissionStatsAndResetArmyTotals_419430
AM_FASTCALL uint32_t LoadMissionStatsAndResetArmyTotals_419430(uint32_t arg_1);
#undef Army_IncrementByteTable4f91a4_419e80
AM_THISCALL uint32_t Army_IncrementByteTable4f91a4_419e80(uint32_t arg_1);
#undef Army4f91c4_GetDwordArrayElement
AM_FASTCALL uint32_t Army4f91c4_GetDwordArrayElement(int32_t arg_1, int32_t arg_2);
#undef ArmyItem_SetDword8aWord8e_41ad90
AM_FASTCALL uint32_t ArmyItem_SetDword8aWord8e_41ad90(struct ArmyItem *arg_1, uint32_t *arg_2, uint16_t arg_3);
#undef ArmyItem_StorePos94AndCell98_41b990
AM_FASTCALL uint32_t ArmyItem_StorePos94AndCell98_41b990(int32_t arg_1, int32_t arg_2, uint32_t arg_3, int32_t arg_4, uint32_t arg_5, uint32_t arg_6, uint32_t arg_7, uint32_t arg_8, uint32_t arg_9);
#undef Units_LoadSprites
uint32_t Units_LoadSprites(void);
#undef ArmyItem_Init_41bdb0
AM_FASTCALL uint32_t ArmyItem_Init_41bdb0(int32_t army_index, struct ArmyItem *item, uint32_t arg3);
#undef Item_UpdatePosition_41cd80
AM_THISCALL void Item_UpdatePosition_41cd80(struct ArmyItem *self_);
#undef Joystick_EnumDevicesCallback
AM_STDCALL uint32_t Joystick_EnumDevicesCallback(int32_t arg_1, void * arg_2);
#undef Scenario_ParseByteListsAndRecords_421200
AM_FASTCALL int32_t Scenario_ParseByteListsAndRecords_421200(struct ScenarioGroupArmy *out, const uint8_t *data);
#undef Text_ReadQuotedField
uint32_t Text_ReadQuotedField(void);
#undef Game_InitStatsAndEvents_424910
uint32_t Game_InitStatsAndEvents_424910(void);
#undef Net_Init
AM_THISCALL int32_t Net_Init(int32_t arg_1);
#undef Net_ConnectFromLobby
AM_THISCALL uint32_t Net_ConnectFromLobby(struct NetConnection *this_);
#undef Table4b4188_RemoveEntryAndShiftDown
AM_STDCALL uint32_t Table4b4188_RemoveEntryAndShiftDown(int32_t id);
#undef LoadAxsFile
AM_FASTCALL int32_t LoadAxsFile(char *path, uint32_t flags);
#undef Path_BuildPoints_42b0d0
AM_FASTCALL void Path_BuildPoints_42b0d0(uint32_t id, uint32_t flags, uint32_t from, uint32_t to, struct PathResult *result, uint32_t arg4);
#undef Map_FindCellChain_42b970
AM_FASTCALL void Map_FindCellChain_42b970(uint32_t from, uint32_t to, uint32_t unused, uint32_t *out);
#undef ObjList60c2f8_InsertSorted
AM_FASTCALL void ObjList60c2f8_InsertSorted(struct ObjE4 *obj, const struct tagRECT *rect);
#undef List60da68_AppendRecord
AM_FASTCALL uint32_t List60da68_AppendRecord(uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
#undef List60da68_IntersectRect_42f350
AM_THISCALL uint32_t List60da68_IntersectRect_42f350(const struct tagRECT *rect);
#undef Samples32_Push
AM_FASTCALL uint32_t Samples32_Push(struct NetPlayerRecord *rec, uint32_t value);
#undef Obj_SetField420IndexedMod78To2_4342d0
AM_FASTCALL uint32_t Obj_SetField420IndexedMod78To2_4342d0(struct NetPlayerRecord *rec, uint32_t value);
#undef ClearDwordAt0x600IndexedMod0x78_434310
AM_FASTCALL uint32_t ClearDwordAt0x600IndexedMod0x78_434310(struct NetPlayerRecord *rec, uint32_t value);
#undef Obj4377c0_SkipVisibleWaypoints_437e00
AM_THISCALL void Obj4377c0_SkipVisibleWaypoints_437e00(struct PathFollower *path);
#undef Obj_CallObjE4SetFieldA0ThenStoreField0C_4396e0
AM_FASTCALL uint32_t Obj_CallObjE4SetFieldA0ThenStoreField0C_4396e0(uint32_t value, struct ArmyItem *item);
#undef Grid6919f8_CollectInBoundsOffsetCells
AM_FASTCALL uint32_t Grid6919f8_CollectInBoundsOffsetCells(int32_t base, int32_t key, void *out);
#undef PlayState_Scroll_43f430
void PlayState_Scroll_43f430(void);
#undef Obj696eacEntry_BltAndDraw_43ffa0
AM_THISCALL uint32_t Obj696eacEntry_BltAndDraw_43ffa0(struct DashboardEntry *entry);
#undef Obj_GetPointAdjustedByFrameOrHeading_447a80
AM_FASTCALL uint32_t Obj_GetPointAdjustedByFrameOrHeading_447a80(struct Obj4490d0 *obj, struct tagPOINTS *out);
#undef DeployUnit_NotifyAndCenterViewport
AM_FASTCALL uint32_t DeployUnit_NotifyAndCenterViewport(struct Obj4490d0 *self, uint32_t other, uint32_t deploy_data);
#undef NetMsg_ApplyObjectRecord
AM_THISCALL uint32_t NetMsg_ApplyObjectRecord(struct ObjectMsg *msg);
#undef LoadObjects_Misc_fire
void LoadObjects_Misc_fire(void);
#undef Event_InvokeCallbacksForRecord
AM_THISCALL uint32_t Event_InvokeCallbacksForRecord(struct NetConnection *self_);
#undef DlgMap4a0fe0_OnCancel_4505d0
AM_THISCALL uint32_t DlgMap4a0fe0_OnCancel_4505d0(struct DlgMap4a0fe0Obj *self);
#undef Dialog_InitPlayerName_ImageList
AM_THISCALL uint32_t Dialog_InitPlayerName_ImageList(void *this_);
#undef EventAction_ResetAndSelectNext_4588f0
AM_THISCALL uint32_t EventAction_ResetAndSelectNext_4588f0(struct StateAnimator *self_);
#undef Obj6a5944Entry_StoreRectInSlot
AM_FASTCALL uint32_t Obj6a5944Entry_StoreRectInSlot(struct Obj6a5050 *obj, uint32_t kind, struct Box16 *src);
#undef SetImageFromStringOrResource
AM_FASTCALL uint32_t SetImageFromStringOrResource(struct Obj6a5050 *obj, char *name, uint32_t index);
#undef Game_InstallKeyHandlersAndResetInputDelay
AM_THISCALL uint32_t Game_InstallKeyHandlersAndResetInputDelay(struct Obj463580This *arg_1);
#undef Stats_Save
AM_FASTCALL uint32_t Stats_Save(uint32_t filename, uint32_t key, int16_t leaf_key, int32_t bump);
#undef Stats_LookupFlagsAndSelectRecord
AM_FASTCALL uint32_t Stats_LookupFlagsAndSelectRecord(struct AiDefaultRecord *self, const struct Entry46b0e0 *table, int32_t count);
struct ArmyItem;
struct CMainFrame;
struct CrtFile;
struct Game;
struct ObjectMsg;
struct Trooper;
struct Obj4490d0;
struct NodePool;
struct ConnectionDlg;
struct Obj45cc50;
struct SmackMovie;
struct Obj46bf50Source;
struct NetConnection;
struct Dashboard;
struct Obj696eacPos16;
struct Obj6a5050;
struct Obj6a5944;
struct ObjE4;
struct Pair434450;
struct Rec404e70Rect;
struct Rec4273e0;
struct Rec42e950Area;
struct PoolNode;
struct NetPlayerRecord;
struct tagPOINTS;
struct tagRECT;
#undef NameTables_FindNameByEntryKey
AM_THISCALL int32_t NameTables_FindNameByEntryKey(uint32_t key);
#undef Audio_SetVolumeScaledByObjDistance
AM_FASTCALL uint32_t Audio_SetVolumeScaledByObjDistance(int32_t id, uint32_t object);
#undef Bitmap_EncodeSkipLiteralRuns
AM_FASTCALL int32_t Bitmap_EncodeSkipLiteralRuns(void *dst_arg, void *src_arg, int32_t width, uint32_t height_arg, uint32_t match_arg, uint32_t remap_arg, uint32_t size);
#undef Point16_ClampToRectExclusive
AM_FASTCALL uint32_t Point16_ClampToRectExclusive(struct Obj696eacPos16 *point, struct Rec404e70Rect *rect);
#undef Gfx_PutPixelClippedSurface4e2e48
AM_FASTCALL uint32_t Gfx_PutPixelClippedSurface4e2e48(const struct tagPOINTS *arg_1, uint32_t arg_2);
#undef CMainFrame_SetKeyDispatchTable_4089b0
AM_THISCALL uint32_t CMainFrame_SetKeyDispatchTable_4089b0(struct CMainFrame *self, uint32_t arg_2);
#undef CMainFrame_OnCommand40029_Set60c2e0To5_409ab0
uint32_t CMainFrame_OnCommand40029_Set60c2e0To5_409ab0(void);
#undef Globals4e2e30_ToggleFlagPair
AM_FASTCALL uint32_t Globals4e2e30_ToggleFlagPair(uint32_t ecx, uint32_t edx);
#undef Table4e31c0_FindEntryWhoseAdjustedRectContainsPoint
AM_FASTCALL int32_t Table4e31c0_FindEntryWhoseAdjustedRectContainsPoint(uint32_t point, int32_t group_index);
#undef Map_FillCellIndexesOfRect
AM_FASTCALL uint32_t Map_FillCellIndexesOfRect( const struct Rec42e950Area *rect, int32_t *dst, int32_t limit);
#undef Map_GetCellByteAheadOfPointByHeading
AM_FASTCALL uint32_t Map_GetCellByteAheadOfPointByHeading(void *point, int16_t heading);
#undef Table4e3ac8_PlayEntryByField14
AM_FASTCALL uint32_t Table4e3ac8_PlayEntryByField14(int32_t arg_1, uint32_t unused);
#undef ValidateRiffWave
AM_THISCALL uint32_t ValidateRiffWave(struct CrtFile *stream);
#undef Timer_KillEntryTimerByKey4_4114a0
AM_THISCALL uint32_t Timer_KillEntryTimerByKey4_4114a0(int32_t key);
#undef Obj413050_DrawLinkedChain
AM_THISCALL uint32_t Obj413050_DrawLinkedChain(struct ObjE4 *node);
#undef Obj413050_DrawLinkedList_4154c0
AM_THISCALL uint32_t Obj413050_DrawLinkedList_4154c0(struct ObjE4 *obj);
#undef Map_CountMaskCellsAndBlocked
AM_FASTCALL uint32_t Map_CountMaskCellsAndBlocked(uint32_t arg_1, int32_t arg_2, void *arg_3, void *arg_4);
#undef Army_FindNextKind345ItemAtTimeA_41b8e0
AM_THISCALL int32_t Army_FindNextKind345ItemAtTimeA_41b8e0(void *arg_1);
#undef Map_CellOrZeroIfBlocked_41d7d0
AM_THISCALL uint32_t Map_CellOrZeroIfBlocked_41d7d0(uint32_t self_);
#undef Army_Deploy_41e140
AM_THISCALL uint32_t Army_Deploy_41e140(uint32_t arg_1);
#undef ObjId_DispatchByKind_41e300
AM_THISCALL uint32_t ObjId_DispatchByKind_41e300(int32_t arg_1);
#undef Scenario_Parse
AM_FASTCALL int32_t Scenario_Parse(char *input_arg, uint32_t cursor_arg);
#undef Keyword_LAT
AM_THISCALL uint32_t Keyword_LAT(uint16_t arg_1);
#undef Keyword_MLA
AM_THISCALL uint32_t Keyword_MLA(uint16_t arg_1);
#undef Keyword_PERCENTAGE_DECREASE_RATE
AM_THISCALL uint32_t Keyword_PERCENTAGE_DECREASE_RATE(uint8_t arg_1);
#undef Keyword_DAMAGE_DECREASE_RATE
AM_THISCALL uint32_t Keyword_DAMAGE_DECREASE_RATE(uint8_t arg_1);
#undef Keyword_TARGET
uint32_t Keyword_TARGET(void);
#undef Keyword_T_0_to_T_15
AM_THISCALL uint32_t Keyword_T_0_to_T_15(int32_t self_);
#undef Keyword_ROCK_to_SITEMS
AM_THISCALL uint32_t Keyword_ROCK_to_SITEMS(int16_t arg_1);
#undef Keyword_COMPOSITION
uint32_t Keyword_COMPOSITION(void);
#undef Token_MapFile_CopyArg_4229e0
void Token_MapFile_CopyArg_4229e0(void);
#undef ObjE4_ReadToken_422a00
void ObjE4_ReadToken_422a00(void);
#undef Text_FindNextSeparator
AM_THISCALL uint32_t Text_FindNextSeparator(char *arg_1);
#undef fn_4233e0
AM_THISCALL uint32_t fn_4233e0(struct Rec4273e0 *self_);
#undef Net_SendPacketToPeers
AM_THISCALL uint32_t Net_SendPacketToPeers(int32_t arg_1);
#undef Net_AddSlotEntry_425830
AM_THISCALL uint32_t Net_AddSlotEntry_425830(uint32_t ecx_arg, int32_t army_id, uint32_t arg2, int32_t msg_arg, uint32_t arg4, uint32_t arg5);
#undef Timing_RatePerSecondFromTickRing
AM_THISCALL uint32_t Timing_RatePerSecondFromTickRing(struct NetConnection *self);
#undef fn_427440
AM_THISCALL uint32_t fn_427440(struct NetConnection *self, int32_t idx);
#undef ClearDwordAtIndexFrom4_427480
AM_THISCALL uint32_t ClearDwordAtIndexFrom4_427480(struct NetConnection *self_, int32_t index);
#undef fn_427c40
AM_FASTCALL int32_t fn_427c40(uint32_t arg_1, int32_t arg_2);
#undef Rects60da6c_RedrawIntersecting
AM_THISCALL uint32_t Rects60da6c_RedrawIntersecting(struct tagRECT *rect);
#undef Obj4490d0_DecrementField1c_431750
AM_FASTCALL uint32_t Obj4490d0_DecrementField1c_431750(int32_t arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4, int32_t arg_5, uint32_t arg_6);
#undef Obj433ca0_ResetFields
AM_FASTCALL uint32_t Obj433ca0_ResetFields(struct NetPlayerRecord *self, int32_t mode);
#undef Net_AllowIdAfterInterval
AM_FASTCALL uint32_t Net_AllowIdAfterInterval(int32_t this_, int32_t id);
#undef NetMsg_SendSubtype1
AM_FASTCALL uint32_t NetMsg_SendSubtype1(const uint32_t *arg_1, uint32_t arg_2, uint32_t arg_3, const struct Pair434450 *arg_4);
#undef Obj67b498Pool_InitNextRingSlot
AM_FASTCALL uint32_t Obj67b498Pool_InitNextRingSlot(uint32_t start, uint32_t x_low, int32_t y, int32_t arg);
#undef Obj437390_DeployRecordById
AM_THISCALL uint32_t Obj437390_DeployRecordById(struct ObjectMsg *self_);
#undef Army_ParseFlaggedEntry_437480
AM_FASTCALL uint32_t Army_ParseFlaggedEntry_437480(void *data, struct ArmyItem *item);
#undef Obj_SetAngle8TowardLinkTargetIfInRange_438260
AM_THISCALL uint32_t Obj_SetAngle8TowardLinkTargetIfInRange_438260(struct ArmyItem *self);
#undef Obj_RateLimitedTargetCheck_439700
AM_FASTCALL uint32_t Obj_RateLimitedTargetCheck_439700(struct Trooper *obj, struct Obj4490d0 *target);
#undef Table4b83b0_GetEntryWord2OrOneForCodes15To20_439f10
AM_THISCALL int32_t Table4b83b0_GetEntryWord2OrOneForCodes15To20_439f10(int32_t arg_1, uint32_t arg_2);
#undef fn_43b010
AM_THISCALL uint32_t fn_43b010(int32_t arg_1);
#undef Table4b83b0Entry8OfField26c_Code_Map0B0C0DAtLeastEdx_43e1c0
AM_FASTCALL uint32_t Table4b83b0Entry8OfField26c_Code_Map0B0C0DAtLeastEdx_43e1c0(struct Trooper *self_, uint16_t arg_2);
#undef Image_ClipCenteredAtPointAndRemap
AM_FASTCALL uint32_t Image_ClipCenteredAtPointAndRemap(const uint16_t *image, uint32_t remap, int32_t x, int32_t y);
#undef ObjSlots_SelectSlotByG6968b8KindAndTypeAndSetState2_43f740
uint32_t ObjSlots_SelectSlotByG6968b8KindAndTypeAndSetState2_43f740(void);
#undef Obj696eac_BltAndDrawEnabledEntries
AM_THISCALL uint32_t Obj696eac_BltAndDrawEnabledEntries(struct Dashboard *self_);
#undef Obj696eac_ActivateAtPoint_440940
uint32_t Obj696eac_ActivateAtPoint_440940(void);
#undef Dashboard_Entry0Callback_441a60
AM_THISCALL uint32_t Dashboard_Entry0Callback_441a60(int32_t arg_1);
#undef fn_441ab0
uint32_t fn_441ab0(void);
#undef Movie_EnterPlaybackState
uint32_t Movie_EnterPlaybackState(void);
#undef Movie_EndRestoreHandlersFromAboutState_443f30
uint32_t Movie_EndRestoreHandlersFromAboutState_443f30(void);
#undef fn_444060
AM_FASTCALL uint16_t fn_444060(const uint8_t *base, uint32_t byte_offset);
#undef File_ReadDwordOrZero
AM_THISCALL uint32_t File_ReadDwordOrZero(uint32_t this_arg);
#undef fn_4469f0
AM_THISCALL uint32_t fn_4469f0(uint32_t this_arg);
#undef Field88PlusMinus8Mod256And0xF8_447180
AM_FASTCALL uint32_t Field88PlusMinus8Mod256And0xF8_447180(struct Obj4490d0 *obj, uint32_t step);
#undef Army_GetField3f4IfField1990Set_449150
AM_THISCALL uint32_t Army_GetField3f4IfField1990Set_449150(int32_t arg_1);
#undef Table4b83b0Entry8OfField268_Code_Map0B0C0DAtLeastEdx_449790
AM_FASTCALL uint32_t Table4b83b0Entry8OfField268_Code_Map0B0C0DAtLeastEdx_449790(const struct Trooper *obj, uint16_t arg_2);
#undef NetMsg_UpdateArmyObj_44b410
AM_THISCALL uint32_t NetMsg_UpdateArmyObj_44b410(struct ObjectMsg *msg);
#undef fn_44b740
AM_FASTCALL int32_t fn_44b740(int32_t table_index, char glyph);
#undef List6975f8_RemoveNode
AM_THISCALL int32_t List6975f8_RemoveNode(void *self_);
#undef List6975f8_FreeNodesOutsideRect4e2fd4
int32_t List6975f8_FreeNodesOutsideRect4e2fd4(void);
#undef LinkedRecArray_RemoveRecord
AM_FASTCALL int32_t LinkedRecArray_RemoveRecord(struct NodePool *pool, struct PoolNode *entry);
#undef ImagePtrTable4be068_ReleaseAllAndFree
uint32_t ImagePtrTable4be068_ReleaseAllAndFree(void);
#undef RecType6_Update
AM_FASTCALL int32_t RecType6_Update(uint32_t arg_1, struct PoolNode *arg_2, void *arg_3);
#undef TimedEventList699268_ScheduleWithCounter4be614
AM_STDCALL uint32_t TimedEventList699268_ScheduleWithCounter4be614(uint32_t arg_1, uint32_t arg_2);
#undef ConnectionDlg_Cmd3f9_ApplySelectedItem
AM_THISCALL uint32_t ConnectionDlg_Cmd3f9_ApplySelectedItem(struct ConnectionDlg *self);
#undef OnCancel_44f580
AM_THISCALL uint32_t OnCancel_44f580(uint32_t dialog);
#undef Dlg108_OnCancel
AM_THISCALL uint32_t Dlg108_OnCancel(uint32_t this_);
#undef ResetAndCancelDialog
AM_THISCALL uint32_t ResetAndCancelDialog(void *dialog);
#undef Obj699bec_StoreRecordGetTreeSelection
AM_THISCALL uint32_t Obj699bec_StoreRecordGetTreeSelection(uint32_t self, void *record, void *result);
#undef Dlg450220_GetItemTextAndTreeSelection
AM_THISCALL uint32_t Dlg450220_GetItemTextAndTreeSelection(uint32_t self);
#undef Dlg699bc0_ShowMode1_SelectFirstGetSel
AM_THISCALL uint32_t Dlg699bc0_ShowMode1_SelectFirstGetSel(int32_t arg_1);
#undef Dlg699bc0_ShowMode2_SelectFirstGetSel
AM_THISCALL uint32_t Dlg699bc0_ShowMode2_SelectFirstGetSel(int32_t arg_1);
#undef PlayerName_InsertItem_450cf0
AM_STDCALL uint32_t PlayerName_InsertItem_450cf0(uint32_t arg_1, uint32_t arg_2, struct Obj4490d0 *arg_3, uint32_t arg_4, void *arg_5);
#undef EventAction_RunMatchingRowEntries_Thunk_458ad0
AM_FASTCALL uint32_t EventAction_RunMatchingRowEntries_Thunk_458ad0(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef State69dbcc_FreeAllListsAndBuffers
uint32_t State69dbcc_FreeAllListsAndBuffers(void);
#undef Buf6a45d0_FreeAllAndClear
uint32_t Buf6a45d0_FreeAllAndClear(void);
#undef DDraw_FlipToGDISurfaceAndColorFillPrimary_45c2a0
uint32_t DDraw_FlipToGDISurfaceAndColorFillPrimary_45c2a0(void);
#undef fn_45cfb0
AM_THISCALL uint32_t fn_45cfb0(struct Obj45cc50 *self);
#undef fn_45cfd0
AM_THISCALL uint32_t fn_45cfd0(struct Obj45cc50 *arg_1);
#undef fn_45cff0
AM_THISCALL uint32_t fn_45cff0(struct Obj45cc50 *self_);
#undef fn_45d0f0
AM_THISCALL uint32_t fn_45d0f0(struct Obj45cc50 *obj);
#undef fn_45e940
AM_THISCALL uint32_t fn_45e940(struct Obj6a5050 *self_);
#undef fn_45e960
AM_FASTCALL uint32_t fn_45e960(struct NetConnection *arg_1, uint32_t arg_2);
#undef fn_45ead0
AM_THISCALL uint32_t fn_45ead0(struct Obj6a5050 *arg_1);
#undef fn_4609e0
AM_THISCALL uint32_t fn_4609e0(int16_t arg_1);
#undef Input_ToggleCursorColor
uint32_t Input_ToggleCursorColor(void);
#undef Army_StoreGameField_462500
AM_THISCALL uint32_t Army_StoreGameField_462500(int32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef fn_462800
AM_THISCALL uint32_t fn_462800(struct Rec4273e0 *self);
#undef Obj_CallOn45d100ForEachChild_462a70
AM_THISCALL uint32_t Obj_CallOn45d100ForEachChild_462a70(struct Obj6a5944 *obj);
#undef fn_462e60
AM_THISCALL uint32_t fn_462e60(struct Obj6a5944 *context);
#undef Multi_RunDialogThenEnterHostOrRemoteScreen
uint32_t Multi_RunDialogThenEnterHostOrRemoteScreen(void);
#undef Input_LoadKeyConfigThenCallStateHandler_463540
AM_THISCALL uint32_t Input_LoadKeyConfigThenCallStateHandler_463540(struct Trooper *self);
#undef Obj6a5050_CancelNameEntry
AM_FASTCALL uint32_t Obj6a5050_CancelNameEntry(int32_t arg_1, uint32_t arg_2);
#undef List4fe4c0_SelectRecordFromField38AndEnterState4
AM_THISCALL uint32_t List4fe4c0_SelectRecordFromField38AndEnterState4(struct Game *arg_1);
#undef ScreenSelectMission_Construct
AM_THISCALL uint32_t ScreenSelectMission_Construct(void *self);
#undef Credits_Initialize_464550
AM_THISCALL uint32_t Credits_Initialize_464550(void *arg_1);
#undef Screen_CreateAndOpenCreditsMovie
AM_THISCALL uint32_t Screen_CreateAndOpenCreditsMovie(void *self_);
#undef Obj_SetG2cAndRestoreFlag1EntriesVolume_464bd0
AM_THISCALL uint32_t Obj_SetG2cAndRestoreFlag1EntriesVolume_464bd0(void *arg_1);
#undef Obj_ClearG2cAndMuteFlag1Entries_464c20
AM_THISCALL uint32_t Obj_ClearG2cAndMuteFlag1Entries_464c20(struct Obj6a5050 *self);
#undef Audio_EnableCategory8Setting_464c80
AM_THISCALL uint32_t Audio_EnableCategory8Setting_464c80(void *self);
#undef AudioMenu_DecreaseCategory1Setting
AM_THISCALL uint32_t AudioMenu_DecreaseCategory1Setting(struct Obj6a5050 *self);
#undef AudioMenu_DecreaseCategory8Setting
AM_THISCALL uint32_t AudioMenu_DecreaseCategory8Setting(struct Obj6a5050 *self);
#undef AudioMenu_IncreaseCategory8Setting
AM_THISCALL uint32_t AudioMenu_IncreaseCategory8Setting(struct Obj6a5050 *self);
#undef AudioMenu_DecreaseCategory4Setting
AM_THISCALL uint32_t AudioMenu_DecreaseCategory4Setting(struct Obj6a5050 *self_);
#undef SetTextInt_466080
AM_FASTCALL uint32_t SetTextInt_466080(struct Obj45cc50 *arg_1, uint32_t arg_2);
#undef Net_ReportRemoteMapError
AM_FASTCALL uint32_t Net_ReportRemoteMapError(int32_t error_code, uint32_t map_name);
#undef Timer_ReleaseAllEntriesAndFreeTables
void Timer_ReleaseAllEntriesAndFreeTables(void);
#undef Voice_FillBufferByEntryId
AM_THISCALL int32_t Voice_FillBufferByEntryId(int32_t arg_1);
#undef Table_FindByteAtOffset3ByWordKey
AM_FASTCALL uint32_t Table_FindByteAtOffset3ByWordKey(uint16_t key, void *table, int32_t count, uint8_t *out);
#undef Object_LoadAsf
AM_THISCALL uint32_t Object_LoadAsf(int32_t self_);
#undef Cheat_Telekinetic_46b970
uint32_t Cheat_Telekinetic_46b970(void);
#undef MousePoint_AddDeltaClampedIf_g_6a659c_46bb60
AM_FASTCALL uint32_t MousePoint_AddDeltaClampedIf_g_6a659c_46bb60(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef Smack_ApplyPaletteToSurface
AM_THISCALL uint32_t Smack_ApplyPaletteToSurface(struct SmackMovie *arg_1, struct Obj46bf50Source *arg_2);
#undef Smack_ProcessFrame
AM_THISCALL void Smack_ProcessFrame(struct SmackMovie *self, uint32_t dst_surface);
struct Image;
struct Trooper;
struct MapView;
struct DibImage;
#undef Table4e21c8_ReleaseFirstEntryMatchingId
AM_THISCALL uint32_t Table4e21c8_ReleaseFirstEntryMatchingId(int32_t id);
#undef Image_InitFromBitmap_412e30
AM_FASTCALL int32_t Image_InitFromBitmap_412e30(struct Image *self, uint32_t dib, uint32_t src, struct DibImage *rec, uint32_t table);
#undef Obj_AdjustFieldBcByCodeAfter0x3cTicks_415a80
AM_FASTCALL uint32_t Obj_AdjustFieldBcByCodeAfter0x3cTicks_415a80(int32_t arg_1, uint32_t arg_2);
#undef Game_UpdateInputDelay
uint32_t Game_UpdateInputDelay(void);
#undef Net_HandleSystemMessageByType
AM_THISCALL uint32_t Net_HandleSystemMessageByType(void *self_, uint32_t a2, uint32_t a3);
#undef PackedId_Unpack4Fields_427af0
AM_FASTCALL uint32_t PackedId_Unpack4Fields_427af0(uint32_t id, uint32_t *out_26, uint32_t *out_22, uint32_t *out_16, uint32_t *out_0);
#undef DrawObjectsInRectSorted_42ea80
AM_THISCALL void DrawObjectsInRectSorted_42ea80(void *arg_1);
#undef Rec4e30ec_PlayBufferByTable4b45b0Entry_432180
AM_FASTCALL uint32_t Rec4e30ec_PlayBufferByTable4b45b0Entry_432180(int32_t rec, int32_t a2, int32_t event);
#undef Net_SendMsgType1
AM_FASTCALL uint32_t Net_SendMsgType1(struct Trooper *arg_1, uint32_t arg_2, uint32_t arg_3, const int16_t *arg_4, uint32_t arg_5);
#undef Obj_PlotTimedRecordsOnLockedBackSurface
AM_THISCALL uint32_t Obj_PlotTimedRecordsOnLockedBackSurface(struct MapView *collection);
struct App;
struct ArmyItem;
struct CArchive;
struct CSpriteCatalog;
struct CSpriteSequenceMember;
struct CWndControl;
struct CatalogSlotTable;
struct CellByteMap;
struct CrtFile;
struct DriveManager;
struct DriveNode;
struct Entry46b0e0;
struct EventListNode;
struct CellGrid;
struct Mask16;
struct Msg424e30;
struct Msg425330;
struct ObjectMsg;
struct TargetNode;
struct Node691968Owner;
struct Image;
struct Vehicle;
struct Obj42f120;
struct Obj42ff20;
struct Obj431e70;
struct PathFollower;
struct ActionState;
struct Trooper;
struct Weapon;
struct Obj4490d0;
struct SightedObject;
struct NodePool;
struct ListBoxDialog;
struct DialogRes206;
struct CompoundEvent;
struct StateAnimator;
struct Obj45cc50;
struct Obj4634f0;
struct Obj46b040;
struct Obj46b080;
struct SmackMovie;
struct Obj46c390;
struct NetConnection;
struct MapView;
struct Dashboard;
struct DashboardEntry;
struct Obj6a5050;
struct Box16;
struct Obj6a5944;
struct ObjE4;
struct ObjE4SortNode;
struct ObjHead;
struct Pair434450;
struct DibImage;
struct AiKeyEntry;
struct Rec42e950Area;
struct NetQueue;
struct NetQueueNode;
struct Projectile;
struct Rec445a50;
struct PoolNode;
struct Rec45d000;
struct Rec45d990;
struct AsfObjectRecord;
struct Rec4c8c20;
struct MapObject;
struct ObjectAnimation;
struct SoundBufferRecord;
struct AiDefaultLeafRecord;
struct NetPlayerRecord;
struct SoundVoice;
struct ScriptPadList;
struct ScriptToken;
struct WordKeyByteEntry;
struct ThingToDo;
struct tagPOINTS;
struct tagRECT;
struct tagSIZE;
#undef App_InitInstance
AM_THISCALL uint32_t App_InitInstance(struct App *self);
#undef Audio_InitSettings
uint32_t Audio_InitSettings(void);
#undef Audio_Open
AM_THISCALL uint32_t Audio_Open(uint32_t hwnd);
#undef Audio_FreeAllTablesAndClearOpenFlag
uint32_t Audio_FreeAllTablesAndClearOpenFlag(void);
#undef Audio_AdjustVolumeByPercentStep
AM_FASTCALL uint32_t Audio_AdjustVolumeByPercentStep(int32_t arg_1, uint32_t arg_2);
#undef Audio_ReleaseGlobalIdEntries
void Audio_ReleaseGlobalIdEntries(void);
#undef Palette_LoadFinal
AM_THISCALL uint32_t Palette_LoadFinal(uint32_t arg_1);
#undef Rect_ClipLineSegmentToRect4e2de8
AM_FASTCALL uint32_t Rect_ClipLineSegmentToRect4e2de8(struct tagPOINTS *first, struct tagPOINTS *second);
#undef Gfx_DrawBackSurfaceRectOutline_405980
AM_FASTCALL uint32_t Gfx_DrawBackSurfaceRectOutline_405980(int32_t x1, int32_t y1, int32_t x2, int32_t y2);
#undef Gdi_DrawLineWithPen
AM_FASTCALL uint32_t Gdi_DrawLineWithPen(void *arg_1, void *arg_2, void *arg_3, uint32_t arg_4, int32_t arg_5);
#undef Gfx_PutPixelClipped
AM_FASTCALL uint32_t Gfx_PutPixelClipped(const struct tagPOINTS *arg_1, uint32_t arg_2);
#undef Gdi_DrawLineOnPrimarySurfaceDC
AM_FASTCALL uint32_t Gdi_DrawLineOnPrimarySurfaceDC(const struct tagPOINTS *a, const struct tagPOINTS *b, unsigned long color, int32_t convert);
#undef Display_SetPixelViaSurfaceDC
AM_FASTCALL uint32_t Display_SetPixelViaSurfaceDC(uint32_t *arg_1, uint32_t arg_2);
#undef RunRows_Blit
AM_FASTCALL uint32_t RunRows_Blit(void *arg_1, int32_t arg_2, void *arg_3, int32_t arg_4);
#undef RunRows_BlitWithLookup
AM_FASTCALL uint32_t RunRows_BlitWithLookup(uint8_t *dest, int32_t stride, const uint8_t *src, int32_t rows, const uint8_t *table);
#undef WriteTable_406e40
AM_FASTCALL uint32_t WriteTable_406e40(uint8_t *dest, int32_t pitch, const uint8_t *src, struct tagRECT *clip, const uint8_t *table);
#undef WM_COMMAND_32778_Set_g_60c2e0_0_4098b0
uint32_t WM_COMMAND_32778_Set_g_60c2e0_0_4098b0(void);
#undef CMainFrame_OnCommand40017_Set60c2e0To3_409a70
uint32_t CMainFrame_OnCommand40017_Set60c2e0To3_409a70(void);
#undef Rec4e30ec_GrowArray_40a6b0
void Rec4e30ec_GrowArray_40a6b0(void);
#undef Map_ReadFormHeader
AM_THISCALL uint32_t Map_ReadFormHeader(const char *filename);
#undef Map_LoadTileFile
AM_THISCALL uint32_t Map_LoadTileFile(uint32_t name);
#undef Rec4e30ec_UpdateCells_40ce70
AM_FASTCALL uint32_t Rec4e30ec_UpdateCells_40ce70(struct MapObject *rec, void *prev, uint32_t value);
#undef ObjE4_BuildCellMask_40d1a0
AM_FASTCALL uint32_t ObjE4_BuildCellMask_40d1a0(int32_t arg_1, void *arg_2);
#undef Obj_PlaySoundIfField4Nonzero_40d500
AM_THISCALL uint32_t Obj_PlaySoundIfField4Nonzero_40d500(struct Obj4490d0 *arg_1);
#undef PlaySoundFromTable4b0238_40d550
AM_STDCALL uint32_t PlaySoundFromTable4b0238_40d550(uint32_t a1, int32_t a2);
#undef ObjE4_ContainsPoint_40d6b0
AM_FASTCALL uint32_t ObjE4_ContainsPoint_40d6b0(struct ObjE4 *obj, const int16_t *point);
#undef ObjE4_GetBestCellValue_40d860
AM_FASTCALL int32_t ObjE4_GetBestCellValue_40d860(struct ObjE4 *obj, struct CellByteMap *grid);
#undef Extents4e3034_UpdateMax
AM_FASTCALL uint32_t Extents4e3034_UpdateMax(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, int32_t arg_4);
#undef SetPaddedRectFromPoint_40e400
AM_THISCALL uint32_t SetPaddedRectFromPoint_40e400(struct Obj4490d0 *self_);
#undef Table4e3ad0_FreeAllAndCloseFile
void Table4e3ad0_FreeAllAndCloseFile(void);
#undef Table4e3ad0_FreeEntryById
AM_THISCALL int32_t Table4e3ad0_FreeEntryById(int32_t arg_1);
#undef Table4e3ac8_FindEntryByField14
AM_THISCALL int32_t Table4e3ac8_FindEntryByField14(int32_t id);
#undef Table4e3ae4_ReleaseRef
AM_THISCALL uint32_t Table4e3ae4_ReleaseRef(int32_t arg_1);
#undef TimerTable_FreeAll
uint32_t TimerTable_FreeAll(void);
#undef Audio_StartStreamingBuffer
AM_THISCALL uint32_t Audio_StartStreamingBuffer(int32_t arg_1);
#undef Audio_SetBufferVolumeById
AM_FASTCALL uint32_t Audio_SetBufferVolumeById(int32_t arg_1, uint32_t arg_2);
#undef Audio_UpdateStreamingBuffer
AM_THISCALL uint32_t Audio_UpdateStreamingBuffer(int32_t arg_1);
#undef Table4e3b0c_FindEntryByField28
AM_THISCALL int32_t Table4e3b0c_FindEntryByField28(int32_t arg_1);
#undef Buf4e3b04_GetValueByKeyAndOffset
AM_FASTCALL uint32_t Buf4e3b04_GetValueByKeyAndOffset(int32_t arg_1, int32_t arg_2);
#undef Table4e3b0c_SetVolumeOnAllEntries
AM_THISCALL uint32_t Table4e3b0c_SetVolumeOnAllEntries(uint32_t arg_1);
#undef Text_CreateFontsAndInitGlyphTables
uint32_t Text_CreateFontsAndInitGlyphTables(void);
#undef Gfx_DrawText
AM_FASTCALL uint32_t Gfx_DrawText(void *surface, uint32_t x, int32_t y, char *text, int32_t font, void *size);
#undef Gfx_CreateFontFromStyleBits
AM_FASTCALL uint32_t Gfx_CreateFontFromStyleBits(char *face_name, int32_t height, uint32_t flags);
#undef Math_InitSinCosTables64
void Math_InitSinCosTables64(void);
#undef Obj_SetField98PlusThousand_4143c0
AM_FASTCALL uint32_t Obj_SetField98PlusThousand_4143c0(struct Obj4490d0 *obj, uint32_t tag);
#undef ObjE4_SetPointAndDir_414400
AM_FASTCALL uint32_t ObjE4_SetPointAndDir_414400(struct ObjE4 *obj, uint32_t x, uint16_t y, uint32_t facing);
#undef fn_414970
AM_FASTCALL uint32_t fn_414970(int32_t arg_1, uint8_t arg_2, uint16_t arg_3);
#undef Obj_AdvancePositionByVelocity
AM_FASTCALL uint32_t Obj_AdvancePositionByVelocity(struct ObjE4 *obj, int32_t use_stamp, int32_t turn);
#undef ObjChain_PositionFromParentFrameOffset
AM_THISCALL uint32_t ObjChain_PositionFromParentFrameOffset(struct ObjE4 *obj);
#undef ObjE4_AdvanceFrame_414d90
AM_FASTCALL uint32_t ObjE4_AdvanceFrame_414d90(struct ObjE4 *obj, int32_t sequence_id, int16_t row, uint32_t unused);
#undef ObjChain_PlaceChildrenAtOwnFrameOffset
AM_THISCALL uint32_t ObjChain_PlaceChildrenAtOwnFrameOffset(struct ObjE4 *obj);
#undef Obj416430_TurnTurretByMouseOrCommand_415840
AM_FASTCALL uint32_t Obj416430_TurnTurretByMouseOrCommand_415840(struct Vehicle *obj, int32_t cmd, int32_t ref);
#undef Geom_CrossProductSignNonNegative
AM_STDCALL uint32_t Geom_CrossProductSignNonNegative(uint32_t a1, uint32_t a2, uint32_t a3);
#undef Table4eb2a8_Build_415f40
void Table4eb2a8_Build_415f40(void);
#undef ItemMask_CopyClearingBitsOfOther
AM_FASTCALL uint32_t ItemMask_CopyClearingBitsOfOther(struct Mask16 *arg_1, struct Mask16 *arg_2, struct Mask16 *arg_3);
#undef Vehicles_Init
uint32_t Vehicles_Init(void);
#undef Obj_GetPointFromTableEntryPlusPos
AM_FASTCALL uint32_t Obj_GetPointFromTableEntryPlusPos(struct Vehicle *self, int16_t *out);
#undef Obj_StoreFireRangeAndAngle_416d10
AM_THISCALL uint32_t Obj_StoreFireRangeAndAngle_416d10(struct Vehicle *self_, uint32_t point);
#undef ItemFootprint_AllCellsPassMapCheck
AM_FASTCALL uint32_t ItemFootprint_AllCellsPassMapCheck(void *pos, int32_t angle, int32_t kind);
#undef Table4eb2a8_HasArmyEntry_4175f0
AM_FASTCALL uint32_t Table4eb2a8_HasArmyEntry_4175f0(void *arg_1, int32_t arg_2, uint32_t arg_3);
#undef ArmyItem_AdvancePositionAndAnim_418280
AM_FASTCALL uint32_t ArmyItem_AdvancePositionAndAnim_418280(struct ArmyItem *self, uint16_t x, uint16_t y);
#undef Obj_IsDxAtMostKindValuePlusCellNibble_418a80
AM_FASTCALL uint32_t Obj_IsDxAtMostKindValuePlusCellNibble_418a80(uint32_t arg_1, uint32_t arg_2);
#undef Pal_BuildNearestColourRemapTables
uint32_t Pal_BuildNearestColourRemapTables(void);
#undef Obj4b4188_FillTable4f75e8FromArray218Slots_418bc0
uint32_t Obj4b4188_FillTable4f75e8FromArray218Slots_418bc0(void);
#undef List4fe4c0_SelectLastFlaggedSubRecordAndEntry
void List4fe4c0_SelectLastFlaggedSubRecordAndEntry(void);
#undef Army_Items_Vehicles_Obj_419660
void Army_Items_Vehicles_Obj_419660(void);
#undef Army_UpdateAll_419c30
uint32_t Army_UpdateAll_419c30(void);
#undef Army_ForEachItemRunArmyItem4373c0
uint32_t Army_ForEachItemRunArmyItem4373c0(void);
#undef Army_InitFromSlot_419e90
AM_FASTCALL uint32_t Army_InitFromSlot_419e90(uint32_t army_index, int32_t slot_addr);
#undef Army_AssignParaItemNames
AM_FASTCALL void Army_AssignParaItemNames(int32_t army_index, int32_t slot_addr, int32_t army_addr, int32_t count);
#undef PlayerTable4f91c4_GetField20
AM_THISCALL uint32_t PlayerTable4f91c4_GetField20(int32_t index);
#undef PlayerTable4f91c4_GetField24
AM_THISCALL uint32_t PlayerTable4f91c4_GetField24(int32_t army_index);
#undef PlayerTable4f91c4_SumField20ExceptIndex
AM_THISCALL int32_t PlayerTable4f91c4_SumField20ExceptIndex(int32_t excluded_army);
#undef PlayerTable4f91c4_GetField28
AM_THISCALL uint32_t PlayerTable4f91c4_GetField28(int32_t index);
#undef Army4f91c4_IncrementDwordArrayElement
AM_FASTCALL uint32_t Army4f91c4_IncrementDwordArrayElement(int32_t arg_1, int32_t arg_2);
#undef Army_GetField198c_41a3c0
AM_THISCALL uint32_t Army_GetField198c_41a3c0(int32_t index);
#undef DeployUnitAndSendMsg_41b050
AM_FASTCALL void DeployUnitAndSendMsg_41b050(struct ArmyItem *arg_1, uint32_t *arg_2, uint32_t arg_3, uint32_t arg_4);
#undef Armies_ResetState_41b080
uint32_t Armies_ResetState_41b080(void);
#undef Army_DispatchToItems_41b1a0
AM_FASTCALL uint32_t Army_DispatchToItems_41b1a0(struct ArmyItem *item, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
#undef ArmyItem_41b3d0
AM_THISCALL uint32_t ArmyItem_41b3d0(struct ArmyItem *self);
#undef Army_FindItemAndSetField8a_41b7a0
AM_FASTCALL struct ArmyItem *Army_FindItemAndSetField8a_41b7a0(int32_t arg_1, int32_t arg_2);
#undef Army_GetEntryCountByIndex_41b840
AM_FASTCALL int32_t Army_GetEntryCountByIndex_41b840(uint32_t arg_1, int32_t arg_2);
#undef ArmyItem_Reset_41bd90
AM_FASTCALL uint32_t ArmyItem_Reset_41bd90(uint32_t arg_1, uint32_t arg_2, int32_t arg_3);
#undef Obj4490d0_ResetAndNewObj43b480s_41be40
AM_FASTCALL uint32_t Obj4490d0_ResetAndNewObj43b480s_41be40(struct Obj4490d0 *self, int32_t count_override);
#undef ArmyItem_ChooseDestinationAndRequestWaypoint_41c2c0
AM_THISCALL void ArmyItem_ChooseDestinationAndRequestWaypoint_41c2c0(struct ArmyItem *item);
#undef ArmyItem_ReturnE4Field4OrField94_41c490
AM_THISCALL uint32_t ArmyItem_ReturnE4Field4OrField94_41c490(struct ArmyItem *item);
#undef GetE4Field4OrField94_41c500
AM_THISCALL uint32_t GetE4Field4OrField94_41c500(struct ArmyItem *item);
#undef ArmyItem_FindCellCenter_41c570
AM_THISCALL uint32_t ArmyItem_FindCellCenter_41c570(struct ArmyItem *self_);
#undef ArmyItem_ReplacePos94Cell98ByDistanceOrRand_41c630
AM_THISCALL int32_t ArmyItem_ReplacePos94Cell98ByDistanceOrRand_41c630(struct ArmyItem *item);
#undef Armies_ProcessItemsWithStateOver2
uint32_t Armies_ProcessItemsWithStateOver2(void);
#undef Armies_RecordSightings_41cdc0
uint32_t Armies_RecordSightings_41cdc0(void);
#undef Army_DispatchOrQueueEventsForObjs_41d100
uint32_t Army_DispatchOrQueueEventsForObjs_41d100(void);
#undef Map_FindCell_41d350
AM_THISCALL uint32_t Map_FindCell_41d350(struct Obj4490d0 *obj);
#undef Obj_SetSlotMaxGlobalsAndFindCells_41d3a0
AM_THISCALL uint32_t Obj_SetSlotMaxGlobalsAndFindCells_41d3a0(struct ArmyItem *item);
#undef ArmyItem_41d570
AM_THISCALL uint32_t ArmyItem_41d570(struct ArmyItem *item, uint32_t pos);
#undef ArmyItem_41d800
AM_FASTCALL uint32_t ArmyItem_41d800(struct ArmyItem *a1, struct ArmyItem *a2);
#undef ArmyItem_41d8a0
AM_FASTCALL uint32_t ArmyItem_41d8a0(struct ArmyItem *self, uint32_t arg_2, uint32_t arg_3);
#undef Army_ItemCellTarget_41d940
AM_FASTCALL uint32_t Army_ItemCellTarget_41d940(int32_t id, uint32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5, uint32_t arg6, uint32_t arg7, int32_t arg8, int32_t arg9);
#undef DispatchUnitDeployment
AM_FASTCALL uint32_t DispatchUnitDeployment(int32_t id, uint32_t arg2, uint32_t point, uint32_t from_id);
#undef ObjId_LookupDispatch_41e530
AM_THISCALL uint32_t ObjId_LookupDispatch_41e530(int32_t id);
#undef Army_SetFlagByIdKind_41e750
AM_THISCALL uint32_t Army_SetFlagByIdKind_41e750(int32_t arg_1);
#undef Army_CallFn41e9c0OnFlaggedItems_41e8f0
AM_FASTCALL uint32_t Army_CallFn41e9c0OnFlaggedItems_41e8f0(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
#undef Event_PlaySound_41ec70
AM_FASTCALL uint32_t Event_PlaySound_41ec70(const uint32_t *fallback_pos, int32_t obj_id, int32_t arg_3);
#undef Army_IncrementDwordArray_41ee50
AM_FASTCALL uint32_t Army_IncrementDwordArray_41ee50(int32_t arg_1, int32_t arg_2, int32_t arg_3);
#undef Armies_FindEntryByLinearKey
AM_FASTCALL int32_t Armies_FindEntryByLinearKey(int32_t arg_1, int32_t arg_2);
#undef Cursor_WarpToSavedPos
void Cursor_WarpToSavedPos(void);
#undef Input_ReadMouse
AM_THISCALL uint32_t Input_ReadMouse(int32_t post_messages);
#undef Input_PollKeyboardBindings
uint32_t Input_PollKeyboardBindings(void);
#undef Input_InitDirectInput
AM_THISCALL uint32_t Input_InitDirectInput(uint32_t hwnd);
#undef Obj420820_DestroyNodesAndCStrings
AM_THISCALL uint32_t Obj420820_DestroyNodesAndCStrings(struct DriveManager *self_);
#undef StrListNode_DestroyStrings
AM_THISCALL void StrListNode_DestroyStrings(struct DriveNode *self);
#undef StrListNode_FindFileMatch
AM_THISCALL uint32_t StrListNode_FindFileMatch(struct DriveManager *self, struct DriveNode *search);
#undef Rec4fe4c0_AddTextAndStartOrStopSound_420e70
uint32_t Rec4fe4c0_AddTextAndStartOrStopSound_420e70(void);
#undef Obj4fdfac_FreeAll
uint32_t Obj4fdfac_FreeAll(void);
#undef Tables4ff2c4_4feaf4_SortAndFindRecords
uint32_t Tables4ff2c4_4feaf4_SortAndFindRecords(void);
#undef Ai_LoadDefault
AM_THISCALL uint32_t Ai_LoadDefault(uint32_t self_);
#undef Ai_FreeData
uint32_t Ai_FreeData(void);
#undef Keyword_TROOP_STRENGTH
AM_THISCALL uint32_t Keyword_TROOP_STRENGTH(uint16_t arg_1);
#undef ArmyItem_SetDefenderTarget_423300
AM_FASTCALL void ArmyItem_SetDefenderTarget_423300(struct ArmyItem *attacker, struct ArmyItem *defender);
#undef Node691968_CreateForOwner
AM_FASTCALL uint32_t Node691968_CreateForOwner(uint32_t arg_1, uint32_t arg_2, struct Node691968Owner *owner, uint32_t arg_4);
#undef DDraw_FillBackSurfaceRects_4237f0
AM_FASTCALL uint32_t DDraw_FillBackSurfaceRects_4237f0(int32_t a1, int32_t a2, uint32_t a3, uint32_t *a4);
#undef Net_SendStringPacket
AM_THISCALL uint32_t Net_SendStringPacket(char *arg_1);
#undef Net_SendStringPacketToTarget
AM_FASTCALL int32_t Net_SendStringPacketToTarget(char *arg_1, int32_t arg_2);
#undef Audio_StartOrStopFixedSound
AM_THISCALL uint32_t Audio_StartOrStopFixedSound(int32_t arg_1);
#undef Audio_StartOrStopEntryOfTable4fe4c0
AM_THISCALL uint32_t Audio_StartOrStopEntryOfTable4fe4c0(int32_t flag);
#undef Net_UpdateSessionDescAndSendTrackedPacket
uint32_t Net_UpdateSessionDescAndSendTrackedPacket(void);
#undef Net_SnapshotPlayerInfoAndSend
AM_THISCALL uint32_t Net_SnapshotPlayerInfoAndSend(int32_t arg_1);
#undef NetMsg_StorePlayerSlotsFromMessage
AM_THISCALL uint32_t NetMsg_StorePlayerSlotsFromMessage(int32_t arg_1);
#undef Net_HandleSlotMsgAsHost_425ef0
AM_FASTCALL uint32_t Net_HandleSlotMsgAsHost_425ef0(struct Msg424e30 *msg, uint32_t arg_2);
#undef Net_ResetAndCloseKey
uint32_t Net_ResetAndCloseKey(void);
#undef NetConnection_EnumConnections_4265e0
AM_THISCALL uint32_t NetConnection_EnumConnections_4265e0(struct NetConnection *self_, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
#undef Net_ResetConnection_426f00
AM_THISCALL uint32_t Net_ResetConnection_426f00(struct NetConnection *self_);
#undef Obj4b4188_GetArray218Entry_426f60
AM_THISCALL uint32_t Obj4b4188_GetArray218Entry_426f60(struct NetConnection *arg_1, int32_t arg_2);
#undef Obj4b4188_SetSlots_426fe0
AM_THISCALL uint32_t Obj4b4188_SetSlots_426fe0(struct NetConnection *arg_1, uint32_t arg_2, int32_t arg_3);
#undef NetConnection_GetSlotStatus_427410
AM_THISCALL int32_t NetConnection_GetSlotStatus_427410(struct NetConnection *self, int32_t idx);
#undef fn_427490
AM_THISCALL uint32_t fn_427490(struct NetConnection *arg_1);
#undef AllValidSlotsHaveFlag2bc_4277d0
AM_THISCALL uint32_t AllValidSlotsHaveFlag2bc_4277d0(struct NetConnection *arg_1);
#undef Obj_GetArmyDwordByOwnerBits_427820
AM_THISCALL uint32_t Obj_GetArmyDwordByOwnerBits_427820(int32_t arg);
#undef ObjId_Pack
AM_FASTCALL uint32_t ObjId_Pack(int32_t a0, int32_t a1, int32_t a2, int32_t a3);
#undef CalcAngleDeltaFlags_427d50
AM_THISCALL uint32_t CalcAngleDeltaFlags_427d50(struct Vehicle *self, uint32_t arg_2);
#undef Obj_TargetAimTurn_427dd0
AM_THISCALL uint32_t Obj_TargetAimTurn_427dd0(struct Vehicle *self, uint32_t target);
#undef Forward_Obj_UpdateSpeedWordB8ByMode_427f60
AM_FASTCALL uint32_t Forward_Obj_UpdateSpeedWordB8ByMode_427f60(struct Vehicle *self, int32_t mode);
#undef Call415840WithShortAt8_427f70
AM_FASTCALL uint32_t Call415840WithShortAt8_427f70(struct Vehicle *self, uint32_t action);
#undef CSpriteCatalog_428080
AM_THISCALL uint32_t CSpriteCatalog_428080(struct CSpriteCatalog *self);
#undef SpriteCatalog_SetFlags
AM_THISCALL uint32_t SpriteCatalog_SetFlags(struct CSpriteCatalog *arg_1, uint32_t arg_2);
#undef CSpriteCatalog_428360
AM_THISCALL uint32_t CSpriteCatalog_428360(struct CSpriteCatalog *self, struct CArchive *ar);
#undef CSpriteCatalog_SetupSlotsFromTable_428580
AM_THISCALL uint32_t CSpriteCatalog_SetupSlotsFromTable_428580(struct CSpriteCatalog *self, struct CatalogSlotTable *table);
#undef DwordArray_Serialize
AM_THISCALL void DwordArray_Serialize(struct CSpriteSequenceMember *self, struct CArchive *ar);
#undef CArchive_ReadDword_429210
AM_THISCALL struct CArchive *CArchive_ReadDword_429210(struct CArchive *self, uint32_t *out);
#undef Map_CellCrossProduct
AM_FASTCALL int32_t Map_CellCrossProduct(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef Map_TraceCellLine_42a360
AM_FASTCALL uint32_t Map_TraceCellLine_42a360(uint32_t from, uint32_t to, uint32_t *path);
#undef Map_BestCellPath_42b3c0
AM_FASTCALL uint32_t Map_BestCellPath_42b3c0(uint32_t *path, int32_t *cells, int32_t idx, uint32_t target, uint32_t *out, uint8_t flags);
#undef Path_FillCellCenterPoints_42b600
AM_FASTCALL void Path_FillCellCenterPoints_42b600(void *arg_1, void *arg_2, int32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
#undef Map_WriteEntry507f80ForCell_42c170
AM_THISCALL void Map_WriteEntry507f80ForCell_42c170(uint32_t cost);
#undef Grid_MaskOfSlotsWithMatchingObjectsAtCell
AM_THISCALL uint32_t Grid_MaskOfSlotsWithMatchingObjectsAtCell(uint32_t arg_1);
#undef ObjE4_CheckPositionLimits_42cab0
AM_FASTCALL uint32_t ObjE4_CheckPositionLimits_42cab0(struct ObjE4 *obj, int32_t x, int32_t y);
#undef Obj_InsertIntoCellsByDrawOrder_42ccf0
AM_THISCALL uint32_t Obj_InsertIntoCellsByDrawOrder_42ccf0(int32_t node);
#undef ObjList_ReorderNodeByDrawOrder_42ce30
AM_FASTCALL void ObjList_ReorderNodeByDrawOrder_42ce30(struct ObjE4SortNode *node, struct ObjE4SortNode **head);
#undef ObjE4_RelinkGridCellsIfMoved_42cfa0
AM_FASTCALL uint32_t ObjE4_RelinkGridCellsIfMoved_42cfa0(void *p, int32_t force);
#undef Viewport_RedrawRect_42e3e0
AM_THISCALL uint32_t Viewport_RedrawRect_42e3e0(struct tagRECT *rect);
#undef Grid_DrawObjectsInRectSorted
AM_FASTCALL uint32_t Grid_DrawObjectsInRectSorted(struct Rec42e950Area *area, struct CellGrid *grid);
#undef Gfx_DrawSpriteByKind
AM_FASTCALL uint32_t Gfx_DrawSpriteByKind(struct Image *image, int32_t x, int32_t y, struct tagRECT *clip);
#undef Obj_DrawSpriteByKindClippedToRect
AM_FASTCALL void Obj_DrawSpriteByKindClippedToRect(struct Obj42f120 *obj, const struct tagRECT *clip_rect);
#undef Obj_DrawImageClippedToRect
AM_FASTCALL void Obj_DrawImageClippedToRect(struct Obj42f120 *obj, const struct tagRECT *clip_rect);
#undef BitImage_AnySetBitInClippedRect_42f7d0
AM_FASTCALL uint32_t BitImage_AnySetBitInClippedRect_42f7d0(const struct ObjE4 *obj, const struct tagRECT *rect);
#undef Mask_TestBitAtPoint
AM_FASTCALL uint32_t Mask_TestBitAtPoint(struct ObjE4 *obj, struct tagPOINTS *pt);
#undef Grid_ChainHitsInCellAtPoint
AM_FASTCALL struct Obj42ff20 *Grid_ChainHitsInCellAtPoint(struct tagPOINTS *pt, struct CellGrid *grid, struct Obj42ff20 *head);
#undef Rect_Intersects_42fd20
AM_FASTCALL uint32_t Rect_Intersects_42fd20(uint32_t a, uint32_t b);
#undef Map_ApproxDistanceBetweenPoints
AM_STDCALL uint32_t Map_ApproxDistanceBetweenPoints(uint32_t arg_1, uint32_t arg_2);
#undef Point_SnapToCellCenter
AM_STDCALL uint32_t Point_SnapToCellCenter(uint32_t arg_1);
#undef Grid_CellIndexToCenterXY
AM_THISCALL uint32_t Grid_CellIndexToCenterXY(uint32_t tile_idx);
#undef Map_FindCell_4308c0
AM_FASTCALL uint32_t Map_FindCell_4308c0(int32_t arg_1, int32_t arg_2);
#undef Obj4490d0_UpdateTargetAngle_430b80
AM_THISCALL uint32_t Obj4490d0_UpdateTargetAngle_430b80(struct Obj4490d0 *self);
#undef Obj4490d0_ChooseActionByDistanceToPoint_431170
AM_THISCALL uint32_t Obj4490d0_ChooseActionByDistanceToPoint_431170(struct Obj4490d0 *self, uint32_t target_xy);
#undef Obj_TurnAngleBySideTest_431320
AM_FASTCALL void Obj_TurnAngleBySideTest_431320(struct Obj4490d0 *self, struct Obj4490d0 *other, int32_t flag);
#undef Obj4490d0_ArmyUnit_431400
AM_THISCALL uint32_t Obj4490d0_ArmyUnit_431400(struct Obj4490d0 *self);
#undef Rec4e30ec_SetField76_4315f0
AM_FASTCALL uint32_t Rec4e30ec_SetField76_4315f0(struct MapObject *rec, struct AiKeyEntry *def, int32_t state);
#undef Obj_DecrementField1CClampedAndDispatch_431860
AM_FASTCALL uint32_t Obj_DecrementField1CClampedAndDispatch_431860(struct SightedObject *self, int32_t arg_2);
#undef Rec4e30ec_SubtractField1cAndMsg_4318d0
AM_FASTCALL uint32_t Rec4e30ec_SubtractField1cAndMsg_4318d0(struct MapObject *rec, int32_t amount, int32_t kind, uint32_t *point, int32_t arg3, int32_t arg4);
#undef Rec4e30ec_SubField1cSetField76_431aa0
AM_FASTCALL uint32_t Rec4e30ec_SubField1cSetField76_431aa0(struct Obj4490d0 *obj, int32_t delta, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
#undef Obj4490d0_FindCellInRings_431c00
AM_FASTCALL uint32_t Obj4490d0_FindCellInRings_431c00(struct Obj4490d0 *arg_1, uint32_t arg_2);
#undef Obj_ApplyDamage_431c80
AM_FASTCALL uint32_t Obj_ApplyDamage_431c80(int32_t arg_1, void *arg_2, int32_t kind, uint32_t point, int32_t arg3, int32_t arg4);
#undef Obj_SubtractFromField1cClamped_431e70
AM_FASTCALL uint32_t Obj_SubtractFromField1cClamped_431e70(struct Obj431e70 *obj, int32_t amount, int32_t a, uint32_t *b, uint32_t c);
#undef Obj_DoubleValueIfInAngleRange_432050
AM_FASTCALL int32_t Obj_DoubleValueIfInAngleRange_432050(int32_t value, int32_t bound, struct ObjE4 *obj);
#undef Guid_ParseHexBytes
AM_FASTCALL void Guid_ParseHexBytes(uint8_t *dst, char **pstr, int32_t count, int32_t reverse);
#undef wrap_RegSetValueExA_4324f0
AM_FASTCALL uint32_t wrap_RegSetValueExA_4324f0(void *hKey, char *lpValueName, void *lpData, uint32_t cbData);
#undef File_ScanToDword
AM_FASTCALL int32_t File_ScanToDword(struct CrtFile *file, uint32_t target);
#undef File_ReadClampedBlock
AM_FASTCALL uint32_t File_ReadClampedBlock(uint32_t stream, uint32_t dst, uint32_t *max_len);
#undef NetQueue_GetCount_432790
AM_THISCALL int32_t NetQueue_GetCount_432790(struct NetQueue *self);
#undef Net_LockedList_InsertSorted
AM_FASTCALL struct NetQueueNode *Net_LockedList_InsertSorted(struct NetQueue *queue, struct NetQueueNode *node);
#undef Net_StopReceiveThread
uint32_t Net_StopReceiveThread(void);
#undef Net_FindEntryInTable674268ByFirstDword
AM_THISCALL int32_t Net_FindEntryInTable674268ByFirstDword(int32_t id);
#undef Samples32_Average
AM_THISCALL int32_t Samples32_Average(struct NetPlayerRecord *player);
#undef Random_DiscardDraws100MinusEdx_434000
AM_FASTCALL uint32_t Random_DiscardDraws100MinusEdx_434000(uint32_t arg_1, int32_t arg_2);
#undef Net_SendPendingQueueToPeers
uint32_t Net_SendPendingQueueToPeers(void);
#undef NetMsg_RecvSubtype11h
AM_THISCALL uint32_t NetMsg_RecvSubtype11h(struct ArmyItem *self);
#undef NetMsg_DispatchOnKindBits
AM_FASTCALL uint32_t NetMsg_DispatchOnKindBits(struct ObjectMsg *msg, int32_t a2, uint32_t a3);
#undef ObjE4_434a90
AM_THISCALL uint32_t ObjE4_434a90(struct ObjE4 *obj);
#undef Obj_CheckHitHeight_435c80
AM_FASTCALL uint32_t Obj_CheckHitHeight_435c80(struct Obj42ff20 *obj, struct Projectile *rec, uint32_t height, int32_t arg_4);
#undef TileGrid_GetCellValuePlusMaxObjValueAtPoint
AM_THISCALL int32_t TileGrid_GetCellValuePlusMaxObjValueAtPoint(int16_t *point);
#undef EncodeDeltaBytes_436ef0
AM_FASTCALL void EncodeDeltaBytes_436ef0(struct Msg425330 *msg, struct Trooper *unit);
#undef Army_ForEachEntryInSizedBlock_437440
AM_THISCALL uint32_t Army_ForEachEntryInSizedBlock_437440(struct ObjectMsg *msg);
#undef Rec4e30ec_ApplyDamageFromMsg_437680
AM_FASTCALL uint32_t Rec4e30ec_ApplyDamageFromMsg_437680(struct MapObject *arg_1, struct ObjectMsg *arg_2);
#undef Obj4377c0_GetWaypoint_4378f0
AM_THISCALL uint32_t Obj4377c0_GetWaypoint_4378f0(struct PathFollower *path, uint32_t position);
#undef Grid_TraceCellLine
AM_FASTCALL uint32_t Grid_TraceCellLine(uint32_t arg_1, uint32_t arg_2, int32_t arg_3);
#undef Obj_PlaySoundFromMsgFields_438180
AM_THISCALL uint32_t Obj_PlaySoundFromMsgFields_438180(struct ObjectMsg *msg);
#undef Msg_PlaySoundFromFieldsIfValue6_4381b0
AM_THISCALL uint32_t Msg_PlaySoundFromFieldsIfValue6_4381b0(struct ObjectMsg *msg);
#undef Obj_SetPositionAndCreateNode691968
AM_FASTCALL uint32_t Obj_SetPositionAndCreateNode691968(uint32_t arg_1, int32_t arg_2, void *arg_3);
#undef ObjId_RemapIdFindRecord_438550
AM_FASTCALL uint32_t ObjId_RemapIdFindRecord_438550(struct ObjectMsg *msg, struct MapObject *self);
#undef Gfx_PlotRecordPixelPattern
AM_FASTCALL void Gfx_PlotRecordPixelPattern(struct MapView *collection, int32_t index, int32_t flag);
#undef FloatMinusS5cDivF4cPlusG4e2ff4_439020
AM_THISCALL long double FloatMinusS5cDivF4cPlusG4e2ff4_439020(struct MapView *arg_1, float arg_2);
#undef Obj_ClearBit30OrCall439970After6000ms_4398d0
AM_FASTCALL void Obj_ClearBit30OrCall439970After6000ms_4398d0(struct Obj4490d0 *self, const uint32_t *arg_2);
#undef Obj_Call446390ThenPlaySound8b_439970
AM_THISCALL uint32_t Obj_Call446390ThenPlaySound8b_439970(struct NetConnection *self);
#undef Obj_VisitSurroundingCells
AM_THISCALL uint32_t Obj_VisitSurroundingCells(struct Obj4490d0 *obj);
#undef Obj4395b0_SetAction_439c50
AM_FASTCALL int32_t Obj4395b0_SetAction_439c50(int32_t action, int32_t alternate, uint32_t direction, int32_t unused, struct ActionState *obj);
#undef Obj_ClearByte26AndClearCC_43a190
AM_THISCALL uint32_t Obj_ClearByte26AndClearCC_43a190(struct ObjE4 *self);
#undef Obj_Mod256ArgIfIdIn13_31to35_3f_40_43a2f0
AM_FASTCALL uint32_t Obj_Mod256ArgIfIdIn13_31to35_3f_40_43a2f0(struct ObjE4 *obj, int32_t index, uint32_t direction);
#undef RemoveNodeFromTargetList_43a720
AM_FASTCALL void RemoveNodeFromTargetList_43a720(struct TargetNode *node, struct TargetNode *target);
#undef Obj_FindCandidateInOffsetCells_43a770
AM_THISCALL uint32_t Obj_FindCandidateInOffsetCells_43a770(uint32_t arg_1);
#undef Obj_FindCandidateInTable691a00_43a7d0
AM_FASTCALL struct TargetNode *Obj_FindCandidateInTable691a00_43a7d0(struct TargetNode *node, int32_t *indices, int32_t n);
#undef Obj_HasNonzeroField1cAndIndexEntryAndArmyDwordNot1_43a970
AM_FASTCALL uint32_t Obj_HasNonzeroField1cAndIndexEntryAndArmyDwordNot1_43a970(uint32_t index, struct Obj4490d0 *obj);
#undef Obj_RevalidateField14AndSetField10_43a9b0
AM_THISCALL void Obj_RevalidateField14AndSetField10_43a9b0(struct TargetNode *node);
#undef Obj_SetField10AndAppendToList_43aa10
AM_FASTCALL uint32_t Obj_SetField10AndAppendToList_43aa10(struct TargetNode *node, struct TargetNode *owner);
#undef Obj_SetCandidateIfNone_43ae10
AM_FASTCALL void Obj_SetCandidateIfNone_43ae10(uint32_t a1, uint16_t a2, uint32_t *rec);
#undef Obj_GetDwordAtField0xcPtrPlus4_43afa0
AM_THISCALL uint32_t Obj_GetDwordAtField0xcPtrPlus4_43afa0(struct Trooper *self);
#undef Obj_ApproxDistanceShortPoints_43b060
AM_THISCALL uint32_t Obj_ApproxDistanceShortPoints_43b060(struct Trooper *self);
#undef Obj43b480_InitObj43b480_43b480
AM_FASTCALL uint32_t Obj43b480_InitObj43b480_43b480(uint32_t *item, struct Trooper *self, uint32_t kind);
#undef Obj_AppendToArray0B8CountDC_43b5f0
AM_FASTCALL uint32_t Obj_AppendToArray0B8CountDC_43b5f0(struct Trooper *unit, struct ArmyItem *item);
#undef ArmyItem_Update_43b710
AM_FASTCALL uint32_t ArmyItem_Update_43b710(struct ArmyItem *self_, const int16_t *dir);
#undef Armies_SetField2b4OnItemsNearPoint
AM_STDCALL uint32_t Armies_SetField2b4OnItemsNearPoint(uint32_t arg_1);
#undef Obj_StorePosAndSetAction_43c810
AM_THISCALL uint32_t Obj_StorePosAndSetAction_43c810(struct Trooper *unit);
#undef ArmyItem_FreeObj4395b0Member
AM_THISCALL void ArmyItem_FreeObj4395b0Member(struct Trooper *self_);
#undef Globals6969e0_SetIfArgBelow2_43e660
AM_THISCALL uint32_t Globals6969e0_SetIfArgBelow2_43e660(int32_t arg_1);
#undef Point6968d4_StoreClippedProjectedPoint
uint32_t Point6968d4_StoreClippedProjectedPoint(void);
#undef Obj696eac_BeginTextEntry
AM_STDCALL uint32_t Obj696eac_BeginTextEntry(uint32_t arg_1);
#undef Obj696eac_ProcessTextEntryChar_43f970
AM_THISCALL uint32_t Obj696eac_ProcessTextEntryChar_43f970(char ch);
#undef FlaggedEntry_BlitText_43fd40
AM_THISCALL void FlaggedEntry_BlitText_43fd40(struct DashboardEntry *entry);
#undef Gfx_DrawWrappedText
AM_FASTCALL uint32_t Gfx_DrawWrappedText(void *rect, char *text);
#undef Obj696eac_AddWrappedText0_441a50
AM_FASTCALL uint32_t Obj696eac_AddWrappedText0_441a50(char *text);
#undef Event_ShowBriefingAndInstallHandlers_441e70
AM_THISCALL uint32_t Event_ShowBriefingAndInstallHandlers_441e70(uint32_t arg_1);
#undef Dashboard_FreeImages
uint32_t Dashboard_FreeImages(void);
#undef Obj696eac_Free
uint32_t Obj696eac_Free(void);
#undef Obj696eac_SubmitTextEntryIfPresent_443780
uint32_t Obj696eac_SubmitTextEntryIfPresent_443780(void);
#undef Map_LoadImage
uint32_t Map_LoadImage(void);
#undef Bitmap_TestMaskBit_444370
AM_FASTCALL uint32_t Bitmap_TestMaskBit_444370(int32_t arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4, int32_t arg_5);
#undef Bitmap_LoadResourceOrFile
AM_FASTCALL int32_t Bitmap_LoadResourceOrFile(char *arg_1, struct NetConnection *arg_2, uint32_t *arg_3);
#undef Sprite_LoadBitmap
AM_FASTCALL uint32_t Sprite_LoadBitmap(struct Image *obj, uint32_t name);
#undef Obj_StoreFirst16BytesOfFile
AM_FASTCALL void Obj_StoreFirst16BytesOfFile(struct Image *obj, const char *filename);
#undef LoadObjects
AM_THISCALL uint32_t LoadObjects(uint32_t arg_1);
#undef LoadObjects_Objects
AM_FASTCALL uint32_t LoadObjects_Objects(uint32_t index, struct ObjectAnimation *entry, uint32_t number, int32_t type, uint32_t dir, int32_t *stats);
#undef ObjectsDat_Release
uint32_t ObjectsDat_Release(void);
#undef Objects_AcquireByKey
AM_FASTCALL struct Image *Objects_AcquireByKey(int32_t arg_1, int32_t arg_2, int32_t arg_3);
#undef Sound_PlayByKindAtPoint_445a50
AM_FASTCALL uint32_t Sound_PlayByKindAtPoint_445a50(uint32_t ecx_arg, int32_t edx_arg, uint32_t kind, int16_t *pos, struct Rec445a50 *rec, uint32_t arg4);
#undef Weapon_IntervalElapsed_446120
AM_THISCALL uint32_t Weapon_IntervalElapsed_446120(struct Weapon *weapon);
#undef Rec4e30ec_ClearPosSetFlags64UpdateCell_4463b0
AM_THISCALL uint32_t Rec4e30ec_ClearPosSetFlags64UpdateCell_4463b0(int32_t arg_1);
#undef Army_SnapPointIfOccupied_446600
AM_FASTCALL uint32_t Army_SnapPointIfOccupied_446600(struct Weapon *a1, uint32_t a2, uint32_t a3);
#undef Item_GetName
AM_THISCALL uint32_t Item_GetName(struct ArmyItem *item);
#undef Map_PointWeightAtLeast0f_446ad0
AM_FASTCALL uint32_t Map_PointWeightAtLeast0f_446ad0(struct Obj4490d0 *obj, struct Obj4490d0 *chain, uint32_t point_xy);
#undef Obj_SetField68From6a547cBits_447290
AM_THISCALL uint32_t Obj_SetField68From6a547cBits_447290(struct Obj4490d0 *self);
#undef ClearG697540IfArmyIsOccupied_447bb0
AM_THISCALL uint32_t ClearG697540IfArmyIsOccupied_447bb0(const uint32_t *arg_1);
#undef Obj_StoreFireRangeAngleAndKind_447d80
AM_THISCALL uint32_t Obj_StoreFireRangeAngleAndKind_447d80(struct Obj4490d0 *self);
#undef Obj46c390_ApplyDamage_447fc0
AM_FASTCALL uint32_t Obj46c390_ApplyDamage_447fc0(struct Obj46c390 *obj, int32_t amount, uint32_t cause, const int16_t *from, uint32_t source_id);
#undef Obj_SetKilledAndCountKill_448440
AM_FASTCALL uint32_t Obj_SetKilledAndCountKill_448440(struct Obj4490d0 *obj, int32_t arg);
#undef Obj_SetField2C8_448a70
AM_FASTCALL uint32_t Obj_SetField2C8_448a70(struct Obj4490d0 *arg_1, uint32_t *arg_2, uint16_t arg_3);
#undef Army_EnterVehicle
AM_FASTCALL uint32_t Army_EnterVehicle(struct Obj4490d0 *obj, struct Vehicle *other);
#undef Army_SetPtrTableEntryField0c_448d30
AM_FASTCALL void Army_SetPtrTableEntryField0c_448d30(int32_t slot, int16_t count);
#undef Army0Obj_GetWeaponSlotFirstDword
AM_THISCALL uint32_t Army0Obj_GetWeaponSlotFirstDword(int32_t slot);
#undef ArmySub124_GetField2c4ByArmyIndex
AM_THISCALL int32_t ArmySub124_GetField2c4ByArmyIndex(int32_t army_index);
#undef Obj_RemoveFromSlotAndDrop_449190
AM_FASTCALL void Obj_RemoveFromSlotAndDrop_449190(struct Obj4490d0 *obj, int32_t slot, uint32_t pos);
#undef Obj4490d0_ApplyRecord_449330
AM_FASTCALL void Obj4490d0_ApplyRecord_449330(struct Obj4490d0 *arg_1, struct MapObject *arg_2, int32_t arg_3);
#undef Obj_UpdateRect2E0FromViewport_4498f0
AM_THISCALL uint32_t Obj_UpdateRect2E0FromViewport_4498f0(struct Obj4490d0 *self);
#undef SetCurrentWeaponIndex_449950
AM_THISCALL uint32_t SetCurrentWeaponIndex_449950(struct Trooper *self);
#undef WeaponType_GetIndex_449980
AM_THISCALL uint32_t WeaponType_GetIndex_449980(uint32_t arg_1);
#undef Obj_StoreGameField44AndField4ByIndex_449a90
AM_FASTCALL uint32_t Obj_StoreGameField44AndField4ByIndex_449a90(int32_t index, struct Obj4490d0 *obj);
#undef ObjHead_449bf0
AM_FASTCALL uint32_t ObjHead_449bf0(struct ObjHead *self, int16_t *pos);
#undef ObjHead_ClearFields10_12_14_18_449cf0
AM_THISCALL uint32_t ObjHead_ClearFields10_12_14_18_449cf0(int32_t arg_1);
#undef FormatUnitString
AM_THISCALL uint32_t FormatUnitString(struct ArmyItem *item);
#undef Map_FindFirstCellInExpandingSquareRings
AM_FASTCALL uint32_t Map_FindFirstCellInExpandingSquareRings(uint32_t arg_1, uint32_t cell, int32_t radius, CellCallback44a5e0 cb);
#undef CellCallback_GridAtLeast_44aef0
AM_THISCALL uint32_t CellCallback_GridAtLeast_44aef0(int32_t arg_1);
#undef Net_SendMsg14
AM_FASTCALL void Net_SendMsg14(struct Obj4490d0 *obj, uint32_t arg);
#undef NetMsg_HandleConsumeKindCounter
AM_THISCALL uint32_t NetMsg_HandleConsumeKindCounter(struct ObjectMsg *msg);
#undef Rle_DrawText_44b920
AM_FASTCALL uint32_t Rle_DrawText_44b920(int32_t x, int32_t y, const char *text, uint32_t font_index, const struct tagSIZE *bounds, uint32_t colour);
#undef Font_MeasureString
AM_FASTCALL uint32_t Font_MeasureString(char *text, int32_t font_index, void *result);
#undef Text_BuildGlyphTable
AM_THISCALL uint32_t Text_BuildGlyphTable(uint32_t font_id);
#undef Pool698d88_AllocEntry
uint32_t Pool698d88_AllocEntry(void);
#undef Pool698d88_FreeEntriesOutsideRect4e2fd4
int32_t Pool698d88_FreeEntriesOutsideRect4e2fd4(void);
#undef LinkedRecArray_FreeRecordsOutsideRect4e2fd4
AM_THISCALL void LinkedRecArray_FreeRecordsOutsideRect4e2fd4(struct NodePool *pool);
#undef RecType0_Update
AM_FASTCALL int32_t RecType0_Update(uint32_t index, struct PoolNode *effect, struct NodePool *owner);
#undef Rect_AppendRandomizedRecord_44cba0
AM_FASTCALL uint32_t Rect_AppendRandomizedRecord_44cba0(void *arg_1, uint32_t arg_2, int32_t arg_3, int32_t arg_4, int32_t arg_5);
#undef Rect_AppendRandomizedRecords_44ccb0
AM_THISCALL int32_t Rect_AppendRandomizedRecords_44ccb0(uint32_t arg_1);
#undef RecType1_Update
AM_FASTCALL int32_t RecType1_Update(uint32_t index, struct PoolNode *effect, struct NodePool *owner);
#undef Rand_Call44cba0RandomTimes
AM_FASTCALL int32_t Rand_Call44cba0RandomTimes(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3);
#undef RecArray698d70_AddType3Rec
AM_FASTCALL uint32_t RecArray698d70_AddType3Rec(uint32_t arg_1, uint32_t arg_2, int32_t arg_3, int32_t arg_4);
#undef RecType3_Update
AM_FASTCALL int32_t RecType3_Update(uint32_t arg_1, struct Obj4490d0 *arg_2, void *arg_3);
#undef List6975f8_FillNodeFromTable6975f4_44da60
AM_FASTCALL uint32_t List6975f8_FillNodeFromTable6975f4_44da60(uint32_t x, uint32_t y, int32_t idx);
#undef RecArray698d70_AddType4Rec
AM_FASTCALL void RecArray698d70_AddType4Rec(void *arg_1, uint32_t arg_2);
#undef RecType5_Update
AM_FASTCALL int32_t RecType5_Update(uint32_t arg_1, struct PoolNode *rec, void *pool);
#undef Army_DrawSlotIconsAndNumbers
uint32_t Army_DrawSlotIconsAndNumbers(void);
#undef TimedEventList699268_InsertSorted
AM_THISCALL uint32_t TimedEventList699268_InsertSorted(int32_t slot_idx);
#undef TimedEventList699268_Update
void TimedEventList699268_Update(void);
#undef List699a90_RemoveNodeAndFree
AM_STDCALL uint32_t List699a90_RemoveNodeAndFree(uint32_t arg_1, struct EventListNode *node);
#undef Event_AddToList_44efe0
AM_FASTCALL uint32_t Event_AddToList_44efe0(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
#undef Lists699a40_FreeAll
uint32_t Lists699a40_FreeAll(void);
#undef Net_SaveLobbyConfig
AM_THISCALL uint32_t Net_SaveLobbyConfig(void *dialog);
#undef Dialog_InitPlayerName
AM_THISCALL uint32_t Dialog_InitPlayerName(int32_t self);
#undef ProviderDlg_Cmd3f9_ConnectAndSaveRegistry
AM_THISCALL uint32_t ProviderDlg_Cmd3f9_ConnectAndSaveRegistry(int32_t self);
#undef OnInitDialog_4506e0
AM_THISCALL uint32_t OnInitDialog_4506e0(struct ListBoxDialog *self);
#undef Dlg699bc0_StopPrevStartSelectedItem_450a00
AM_THISCALL uint32_t Dlg699bc0_StopPrevStartSelectedItem_450a00(int32_t arg_1);
#undef Dlg699bc0_FillListBoxFromModeTable
AM_THISCALL uint32_t Dlg699bc0_FillListBoxFromModeTable(int32_t mode);
#undef Dlg_ListBoxAddStringSetItemData
AM_FASTCALL uint32_t Dlg_ListBoxAddStringSetItemData(int32_t id, void *text, struct CWndControl *wnd, int32_t mode);
#undef TreeView_MarkFirstMatchingItem
AM_FASTCALL void * TreeView_MarkFirstMatchingItem(uint32_t arg_1, uint32_t arg_2);
#undef Tree699bec_FreeItemDataAndDeleteAll
void Tree699bec_FreeItemDataAndDeleteAll(void);
#undef Script_ProcessItemScript
AM_THISCALL int32_t Script_ProcessItemScript(struct MapObject *record);
#undef Script_RegisterGameObjects
uint32_t Script_RegisterGameObjects(void);
#undef Event_RunEntriesByMode
AM_FASTCALL void Event_RunEntriesByMode(struct CompoundEvent *ev, uint32_t arg);
#undef Script_Tokenize
AM_FASTCALL int32_t Script_Tokenize(char *text, void *tokens, int32_t max);
#undef Script_ClassifyToken
AM_THISCALL uint32_t Script_ClassifyToken(char *arg_1);
#undef Script_ExpectToken
AM_FASTCALL uint32_t Script_ExpectToken(char *tokens, int32_t token_count, int32_t *index_ptr, const char *expected);
#undef Script_GetMapPadPosition
AM_FASTCALL int32_t Script_GetMapPadPosition(struct ScriptToken *tokens, int32_t count, struct ThingToDo *out);
#undef Event_Process
AM_FASTCALL void Event_Process(int32_t type, int32_t id, uint32_t arg, struct CompoundEvent *rec);
#undef Event_FormatParticipantDescriptions
AM_THISCALL uint32_t Event_FormatParticipantDescriptions(struct CompoundEvent *ev);
#undef List69dbc8_FreeAll
void List69dbc8_FreeAll(void);
#undef Rec458700_FindLastIndexOfValue
AM_FASTCALL int32_t Rec458700_FindLastIndexOfValue(struct StateAnimator *self, int32_t index, int32_t target);
#undef EventAction_SetFrame_SelectNext_458880
AM_FASTCALL uint32_t EventAction_SetFrame_SelectNext_458880(struct StateAnimator *self, int32_t table_index, int32_t action_index);
#undef Obj4589d0_AdvanceFramesEvery67msAndApply_458940
AM_THISCALL void Obj4589d0_AdvanceFramesEvery67msAndApply_458940(struct StateAnimator *self);
#undef Obj4589d0_RunActionOnDamageCrossing_458a80
AM_FASTCALL void Obj4589d0_RunActionOnDamageCrossing_458a80(struct StateAnimator *self, int32_t arg_2, int32_t arg_3);
#undef Obj_SetField10FromField0Field8c_458b20
AM_THISCALL uint32_t Obj_SetField10FromField0Field8c_458b20(struct StateAnimator *self);
#undef Event_ParseGoStopDone
AM_FASTCALL uint32_t Event_ParseGoStopDone(char *arg_1, int32_t *arg_2, int32_t *arg_3, uint32_t arg_4);
#undef Script_ParseSOBJList
AM_THISCALL uint32_t Script_ParseSOBJList(uint32_t src);
#undef Script_ParsePadsAndEvents
int32_t AM_FASTCALL Script_ParsePadsAndEvents(char *text);
#undef fn_42b060
uint32_t fn_42b060(void);
#undef Game_InitScriptEvents_45a790
AM_THISCALL uint32_t Game_InitScriptEvents_45a790(uint32_t arg_1);
#undef Event_DispatchStartupEvent
uint32_t Event_DispatchStartupEvent(void);
#undef ScriptPadList_DispatchEnterEvents_45afb0
AM_FASTCALL void ScriptPadList_DispatchEnterEvents_45afb0(void *source, struct ScriptPadList *pad_list);
#undef ScriptPadList_Decrement_45b040
AM_FASTCALL uint32_t ScriptPadList_Decrement_45b040(uint32_t arg_1, void *arg_2);
#undef Input_LoadControlConfig_45bc00
uint32_t Input_LoadControlConfig_45bc00(void);
#undef Image6a4df0_LoadAndBlt_45c3f0
AM_FASTCALL uint32_t Image6a4df0_LoadAndBlt_45c3f0(char *name, int32_t rebuild_palette);
#undef Image6a4df0_GetBoundsOrNull
AM_THISCALL uint32_t Image6a4df0_GetBoundsOrNull(uint32_t arg_1);
#undef Arr6a5058_SetStateOfObjAtPoint
AM_STDCALL uint32_t Arr6a5058_SetStateOfObjAtPoint(uint16_t a1, uint16_t a2);
#undef Obj45cc50_Create_45cc50
AM_FASTCALL struct Obj45cc50 *Obj45cc50_Create_45cc50(uint32_t arg_1, uint32_t arg_2, uint16_t *arg_3);
#undef Obj45cd10_ReleaseImageAndChildrenThenFree
AM_THISCALL uint32_t Obj45cd10_ReleaseImageAndChildrenThenFree(struct Obj45cc50 *obj);
#undef Obj45cc50_StoreShortPairAtA8_45ce10
AM_FASTCALL uint32_t Obj45cc50_StoreShortPairAtA8_45ce10(struct Obj45cc50 *arg_1, void *arg_2);
#undef SetTextFromStringOrResource
AM_FASTCALL uint32_t SetTextFromStringOrResource(struct Obj45cc50 *arg_1, char *arg_2);
#undef Obj45cc50_SetField0xb8_AndReturn0_45cfe0
AM_FASTCALL uint32_t Obj45cc50_SetField0xb8_AndReturn0_45cfe0(struct Obj45cc50 *self, uint32_t value);
#undef Obj_ForEachChildCall45f680_45d1a0
AM_FASTCALL uint32_t Obj_ForEachChildCall45f680_45d1a0(int32_t arg_1, uint32_t arg_2);
#undef Array6a4e40_FindFirstMatching
AM_THISCALL uint32_t Array6a4e40_FindFirstMatching(uint32_t arg_1);
#undef Obj_ForEachChildUntilNonzero_45d280
AM_THISCALL int32_t Obj_ForEachChildUntilNonzero_45d280(int32_t arg_1);
#undef Arr6a4e40_RemoveEntry
AM_THISCALL uint32_t Arr6a4e40_RemoveEntry(uint32_t arg_1);
#undef Obj6a5944Entry_RedrawDirtyWithChildren
AM_THISCALL uint32_t Obj6a5944Entry_RedrawDirtyWithChildren(struct Obj45cc50 *obj);
#undef Obj45d5a0_BlitOrColorFillRect
AM_THISCALL uint32_t Obj45d5a0_BlitOrColorFillRect(struct Obj45cc50 *obj);
#undef Obj45cc50_AddChildren_45d8f0
AM_FASTCALL uint32_t Obj45cc50_AddChildren_45d8f0(struct Obj45cc50 *arg_1, struct Rec45d000 *arg_2);
#undef Obj45cc50_InitTextLabelFromRec_45d990
AM_FASTCALL void Obj45cc50_InitTextLabelFromRec_45d990(struct Obj45cc50 *arg_1, struct Rec45d990 *arg_2);
#undef Campaign_ClearCountersAndLoadFiles
AM_THISCALL uint32_t Campaign_ClearCountersAndLoadFiles(struct Obj45cc50 *self);
#undef LoadCampaignFiles
AM_THISCALL int32_t LoadCampaignFiles(struct Obj45cc50 *obj);
#undef Obj_SetTextAndFlagsForFirstNIndices_45dd60
AM_THISCALL uint32_t Obj_SetTextAndFlagsForFirstNIndices_45dd60(struct Obj45cc50 *group, int32_t count);
#undef PtrList_ClearLow2BitsIfBit0x200_45de50
AM_THISCALL uint32_t PtrList_ClearLow2BitsIfBit0x200_45de50(struct Obj45cc50 *obj);
#undef Obj_SetField3cOfChildrenAndField9c_45df70
AM_THISCALL uint32_t Obj_SetField3cOfChildrenAndField9c_45df70(struct Obj45cc50 *self_);
#undef Arr6a5058_FreeAll_45e060
void Arr6a5058_FreeAll_45e060(void);
#undef Obj6a5050_SetField0x0C_45e6d0
AM_FASTCALL uint32_t Obj6a5050_SetField0x0C_45e6d0(struct Obj6a5050 *obj, uint32_t val);
#undef SetText_45e6f0
AM_FASTCALL uint32_t SetText_45e6f0(void *arg_1, char *arg_2);
#undef Obj6a5050_SetField10
AM_FASTCALL uint32_t Obj6a5050_SetField10(struct Obj6a5050 *obj, int32_t value);
#undef Obj6a5050_SetField038_45eac0
AM_FASTCALL uint32_t Obj6a5050_SetField038_45eac0(struct Obj6a5050 *arg_1, uint32_t arg_2);
#undef Obj6a5944Entry_DrawIfDirty_45f020
AM_THISCALL void Obj6a5944Entry_DrawIfDirty_45f020(struct Obj6a5050 *obj);
#undef Gfx_DrawFilledRectWithText
AM_FASTCALL void Gfx_DrawFilledRectWithText(struct Obj6a5050 *obj, uint32_t edx);
#undef Obj6a5944Entry_DrawRectColoursAndText
AM_THISCALL uint32_t Obj6a5944Entry_DrawRectColoursAndText(struct Obj6a5050 *object);
#undef Arr6a5058_FindFirstAcceptedBy45ed90
AM_THISCALL struct Obj6a5050 *Arr6a5058_FindFirstAcceptedBy45ed90(const struct tagPOINTS *point);
#undef Obj6a5050_GetOrCreate_45f800
AM_FASTCALL uint32_t Obj6a5050_GetOrCreate_45f800(struct Dashboard *a1, void *a2);
#undef Obj6a5050_SetArrayRectText_45f9a0
AM_FASTCALL uint32_t Obj6a5050_SetArrayRectText_45f9a0(struct Obj6a5050 *arg_1, struct Obj6a5050 *arg_2);
#undef Obj6a5050_SetImageSlotsFromStringFields
AM_FASTCALL uint32_t Obj6a5050_SetImageSlotsFromStringFields(uint32_t arg_1, uint32_t arg_2);
#undef Obj6a5050_SetTextRect_45fac0
AM_FASTCALL uint32_t Obj6a5050_SetTextRect_45fac0(struct Obj6a5050 *object, struct Rec4c8c20 *record);
#undef Obj6a5050_TranslatePositionFields
AM_FASTCALL uint32_t Obj6a5050_TranslatePositionFields(struct Obj6a5050 *obj, const struct Box16 *delta);
#undef Obj6a5050_HandleKeyChar
AM_THISCALL uint32_t Obj6a5050_HandleKeyChar(char key);
#undef Obj6a5050_RestoreDefaultName
AM_THISCALL uint32_t Obj6a5050_RestoreDefaultName(int32_t arg_1);
#undef Input_AssignKeyCode_4605b0
AM_THISCALL uint32_t Input_AssignKeyCode_4605b0(uint32_t arg_1);
#undef Control_Fire
AM_FASTCALL uint32_t Control_Fire(uint32_t arg_1, uint32_t arg_2);
#undef Input_LoadJoystickOn
uint32_t Input_LoadJoystickOn(void);
#undef Input_SaveJoystickOn
uint32_t Input_SaveJoystickOn(void);
#undef Input_LoadKeyConfig
AM_THISCALL uint32_t Input_LoadKeyConfig(int32_t arg_1);
#undef Input_SetControlConfig
AM_THISCALL uint32_t Input_SetControlConfig(int32_t config);
#undef LoadObjects_Misc_airs
uint32_t LoadObjects_Misc_airs(void);
#undef Table4e31ec_HasEntryNearPoint
AM_THISCALL uint32_t Table4e31ec_HasEntryNearPoint(int32_t arg_1, uint32_t arg_2);
#undef Obj6a5050_ValidateEnteredName
AM_THISCALL int32_t Obj6a5050_ValidateEnteredName(struct Obj6a5050 *next);
#undef Obj6a5944_BltImageOrFillRect_462d90
AM_THISCALL int16_t *Obj6a5944_BltImageOrFillRect_462d90(struct Obj6a5944 *self);
#undef Audio_MuteFindCdromOpen_463030
AM_THISCALL uint32_t Audio_MuteFindCdromOpen_463030(struct Obj6a5050 *self);
#undef Btn_BackReloadKeyConfig_4634f0
AM_THISCALL uint32_t Btn_BackReloadKeyConfig_4634f0(const struct Obj4634f0 *this_ptr);
#undef Obj6a5944_TailCallTableHandlerIfSet
AM_THISCALL uint32_t Obj6a5944_TailCallTableHandlerIfSet(int32_t arg_1);
#undef Player_StoreNameRowAndUpdateStats
AM_THISCALL uint32_t Player_StoreNameRowAndUpdateStats(int32_t arg_1);
#undef Obj6a5944_SetTextOfChildrenForNonzero4fe4c0EntriesFlagsForRest_463da0
AM_THISCALL uint32_t Obj6a5944_SetTextOfChildrenForNonzero4fe4c0EntriesFlagsForRest_463da0(struct Obj6a5944 *arg_1);
#undef G4b3f70_StopAudioOfTable4fe4c0EntryById_464000
AM_THISCALL uint32_t G4b3f70_StopAudioOfTable4fe4c0EntryById_464000(uint32_t arg_1);
#undef Obj6a5944_SetTextAndFlagsOfFourGroups_464060
AM_THISCALL void Obj6a5944_SetTextAndFlagsOfFourGroups_464060(struct Obj6a5944 *screen);
#undef Obj6a5944_CreateFromDescriptor_464640
AM_THISCALL uint32_t Obj6a5944_CreateFromDescriptor_464640(void *arg_1);
#undef Game_ClearFlag8AndSetState3_464ae0
AM_THISCALL uint32_t Game_ClearFlag8AndSetState3_464ae0(uint32_t arg_1);
#undef Audio_DisableCategory8Setting
AM_THISCALL uint32_t Audio_DisableCategory8Setting(void *self_);
#undef Obj6a5050_SetPanelChildState_464d30
AM_THISCALL uint32_t Obj6a5050_SetPanelChildState_464d30(struct Obj6a5050 *self);
#undef ScreenStats_Construct
AM_THISCALL uint32_t ScreenStats_Construct(void *arg_1);
#undef Input_SetAllBindingRowTexts_465be0
AM_FASTCALL uint32_t Input_SetAllBindingRowTexts_465be0(struct Obj6a5944 *arg_1, uint32_t arg_2, int32_t arg_3);
#undef Game_AdvanceToNextMapEntry_466180
uint32_t Game_AdvanceToNextMapEntry_466180(void);
#undef Obj6a5050_SetAndSend_4667e0
AM_THISCALL uint32_t Obj6a5050_SetAndSend_4667e0(struct Obj6a5050 *self);
#undef RulList_SetEntryTextsAndMarkCurrent
AM_THISCALL uint32_t RulList_SetEntryTextsAndMarkCurrent(struct Obj6a5050 *self);
#undef Obj6a5944_SetEntryStatesByRulNameMatch
AM_THISCALL uint32_t Obj6a5944_SetEntryStatesByRulNameMatch(struct Obj6a5050 *self);
#undef Lobby_UpdateSelectedBitmaps
AM_THISCALL uint32_t Lobby_UpdateSelectedBitmaps(struct Obj6a5944 *context);
#undef Gfx_TruncateStringToFitWidth
AM_FASTCALL int32_t Gfx_TruncateStringToFitWidth(char *text, struct Obj45cc50 *box);
#undef Lobby_RevalidateMapAndLoadImage_467840
AM_THISCALL int32_t Lobby_RevalidateMapAndLoadImage_467840(struct Obj6a5944 *this_obj);
#undef Net_ReportRemoteMapErrorForCode
AM_THISCALL uint32_t Net_ReportRemoteMapErrorForCode(int32_t selector);
#undef TextLines6a570c_DrawInChildRect
AM_THISCALL uint32_t TextLines6a570c_DrawInChildRect(struct Obj6a5944 *arg_1);
#undef Lobby_UpdateRule
AM_THISCALL uint32_t Lobby_UpdateRule(int32_t arg_1);
#undef StrQueue6a570c_AppendLine
AM_THISCALL uint32_t StrQueue6a570c_AppendLine(char *a1);
#undef Obj6a5944List_SetStateZeroExcept_468360
AM_THISCALL uint32_t Obj6a5944List_SetStateZeroExcept_468360(struct Obj6a5050 *keep);
#undef Obj6a5944List_SetStateZeroExcept_4683a0
AM_THISCALL uint32_t Obj6a5944List_SetStateZeroExcept_4683a0(struct Obj6a5050 *arg_1);
#undef Global6a5944_GetDwordAtA4PlusE8_468420
uint32_t Global6a5944_GetDwordAtA4PlusE8_468420(void);
#undef Screens_LoadImageOrTitleLegal
uint32_t Screens_LoadImageOrTitleLegal(void);
#undef Voice_CreateBufferFromWave
AM_FASTCALL int32_t Voice_CreateBufferFromWave(uint32_t arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef Voice_FillBufferFromStream
AM_THISCALL int32_t Voice_FillBufferFromStream(int32_t arg_1);
#undef Table6a5ba8_GetEntryVolume_4696b0
AM_THISCALL int32_t Table6a5ba8_GetEntryVolume_4696b0(int32_t arg_1);
#undef Timer_SetEventBufferVolume
AM_FASTCALL uint32_t Timer_SetEventBufferVolume(int32_t event_id, uint32_t volume);
#undef Stream_ReadAtOffset
AM_FASTCALL uint32_t Stream_ReadAtOffset(struct SoundVoice *arg_1, void *arg_2, uint32_t arg_3);
#undef Timer_FindFreeEntry
int32_t Timer_FindFreeEntry(void);
#undef Voice_Load
void Voice_Load(void);
#undef Table4fe4c0_SelectIndicesFromObj4b3f70
uint32_t Table4fe4c0_SelectIndicesFromObj4b3f70(void);
#undef UpdatePlayerStats
AM_FASTCALL uint32_t UpdatePlayerStats(int32_t row, uint32_t flags, int32_t save);
#undef Stats_Load
uint32_t Stats_Load(void);
#undef Stats_LookupFlagsAndSelectSubRecord
AM_FASTCALL void Stats_LookupFlagsAndSelectSubRecord(struct Obj46b040 *self, void *table, int32_t count);
#undef StatsEntry_LoadDwordFromByteTable
AM_FASTCALL uint32_t StatsEntry_LoadDwordFromByteTable(struct Obj46b080 *obj, void *table, int32_t count);
#undef StatsEntry_LoadByteFromByteTable
AM_FASTCALL uint32_t StatsEntry_LoadByteFromByteTable(struct AiDefaultLeafRecord *leaf, uint16_t *table, uint32_t count);
#undef Table_FindByteByWordKey
AM_FASTCALL uint32_t Table_FindByteByWordKey(uint16_t key, const struct Entry46b0e0 *table, int32_t count, int32_t *out_val);
#undef ObjAsf_ApplyRecordToObject
AM_THISCALL uint32_t ObjAsf_ApplyRecordToObject(struct AsfObjectRecord *self);
#undef SmackVideo_ConstructAndOpen
AM_THISCALL uint32_t SmackVideo_ConstructAndOpen(struct SmackMovie *self, char *path, uint32_t width, uint32_t height, uint32_t flag);
#undef Table6a99c0_FindByLeadingDword
AM_THISCALL struct Obj46c390 *Table6a99c0_FindByLeadingDword(int32_t id);
#undef Obj_ClearFlag0Field7c_46c500
AM_THISCALL uint32_t Obj_ClearFlag0Field7c_46c500(struct Obj4490d0 *arg_1);
#undef Map_TraceCellPath_42b2a0
AM_FASTCALL int32_t Map_TraceCellPath_42b2a0(uint32_t start, uint32_t end, uint32_t *output, uint32_t flags);
struct ArmyItem;
struct BitmapInfo256;
struct CArchive;
struct CMainFrame;
struct CSpriteCatalog;
struct CellMask810;
struct DriveManager;
struct DriveNode;
struct IDirectDrawSurface;
struct Image;
struct Vehicle;
struct PathFollower;
struct ActionState;
struct Trooper;
struct Obj4490d0;
struct NodePool;
struct CompoundEvent;
struct StateAnimator;
struct Obj45cc50;
struct Obj45ddb0Arg;
struct MapView;
struct Dashboard;
struct ImageLoadEntry;
struct Obj6a5944;
struct ObjE4;
struct Rec429400Table;
struct PoolNode;
struct MapObject;
struct AiDefaultSubRecord;
struct ScriptPad;
struct tagPOINTS;
#undef Bitmap_LoadData
AM_FASTCALL uint32_t Bitmap_LoadData(char *arg_1, struct BitmapInfo256 *arg_2);
#undef Rows_CopyRunsWithLookup_4049e0
AM_FASTCALL uint32_t Rows_CopyRunsWithLookup_4049e0(uint8_t *dst, const uint8_t *src, int32_t count, const uint8_t *remap, uint32_t n);
#undef Pal_NearestIndex_405610
AM_FASTCALL uint32_t Pal_NearestIndex_405610(struct IDirectDrawSurface *surface, uint32_t color);
#undef Surface_SetSrcColorKey_4056f0
AM_FASTCALL uint32_t Surface_SetSrcColorKey_4056f0(struct IDirectDrawSurface *surface, uint32_t colorkey);
#undef Surface_ColorFillBlt
AM_FASTCALL uint32_t Surface_ColorFillBlt(struct IDirectDrawSurface *surface, uint32_t color);
#undef DDraw_CreateOffscreenSurface
AM_FASTCALL uint32_t DDraw_CreateOffscreenSurface(uint32_t width, uint32_t height, uint8_t flags, uint32_t colorkey);
#undef CMainFrame_CMainFrame
AM_THISCALL uint32_t CMainFrame_CMainFrame(struct CMainFrame *self);
#undef CMainFrame_4079b0
AM_THISCALL uint32_t CMainFrame_4079b0(struct CMainFrame *self, CString *title);
#undef Gfx_ReleaseDDrawObjectsAndRestoreDisplayMode
AM_THISCALL void Gfx_ReleaseDDrawObjectsAndRestoreDisplayMode(struct CMainFrame *self_);
#undef KeyBinding_ProcessKey
AM_THISCALL uint32_t KeyBinding_ProcessKey(struct CMainFrame *self_, uint32_t arg1, uint32_t arg2, uint32_t arg3);
#undef CMainFrame_OnLButtonDown
AM_THISCALL void CMainFrame_OnLButtonDown(struct CMainFrame *frame, uint32_t flags, int32_t x, int32_t y);
#undef File_ReadAllWithChecksum
AM_FASTCALL int32_t File_ReadAllWithChecksum(uint32_t filename, void *size_out, void *sum_out);
#undef Rec4e30ec_InitFromTable_40c0f0
AM_THISCALL uint32_t Rec4e30ec_InitFromTable_40c0f0(int32_t arg_1);
#undef Rec4e30ec_ResolveArmyAndInit_40c1d0
AM_FASTCALL uint32_t Rec4e30ec_ResolveArmyAndInit_40c1d0(struct MapObject *rec, uint32_t arg_2);
#undef Map_Init_40c630
uint32_t Map_Init_40c630(void);
#undef Obj_InitCellMask_40cb80
AM_FASTCALL uint32_t Obj_InitCellMask_40cb80(struct ObjE4 *obj, struct CellMask810 *mask);
#undef Viewport_Move_40df00
uint32_t Viewport_Move_40df00(void);
#undef MousePoint_AddScaledDeltaFromOrigin_40e230
AM_FASTCALL uint32_t MousePoint_AddScaledDeltaFromOrigin_40e230(uint32_t arg_1, uint32_t arg_2);
#undef Point_OffsetByHeading_40e330
AM_FASTCALL uint32_t Point_OffsetByHeading_40e330(void *pos, int32_t reverse, uint32_t dir, int32_t min_dist);
#undef Table4e3ac8_RestartEntryPlayback
AM_THISCALL uint32_t Table4e3ac8_RestartEntryPlayback(int32_t arg_1);
#undef Table4e3ac8_ReleaseAllFlaggedEntries
uint32_t Table4e3ac8_ReleaseAllFlaggedEntries(void);
#undef Audio_Init
AM_FASTCALL int32_t Audio_Init(uint32_t hwnd, uint32_t channels);
struct _iobuf;
struct tWAVEFORMATEX;
#undef CheckFmtChunk
AM_FASTCALL uint32_t CheckFmtChunk(struct _iobuf *fp, uint32_t offset, struct tWAVEFORMATEX *out);
#undef Audio_FindDataChunk
AM_FASTCALL uint32_t Audio_FindDataChunk(int32_t stream_handle, uint32_t start_offset, uint32_t unused_arg, void *out_size);
#undef File_OpenAndReadFirstBlock_410c90
AM_THISCALL uint32_t File_OpenAndReadFirstBlock_410c90(const char *filename);
#undef Audio_ResetStreamAndFillBuffer
AM_THISCALL int32_t Audio_ResetStreamAndFillBuffer(int32_t arg_1);
#undef Obj_Blit_412f70
AM_FASTCALL uint32_t Obj_Blit_412f70(struct Image *obj, int32_t a2, int32_t a3);
#undef ObjE4_ClampXYToRegionWithMargin32
AM_THISCALL uint32_t ObjE4_ClampXYToRegionWithMargin32(struct ObjE4 *obj);
#undef Obj_UpdateSpeedWordB8ByMode
AM_FASTCALL uint32_t Obj_UpdateSpeedWordB8ByMode(struct Vehicle *self, int32_t mode);
#undef Obj_IncrementGridMaskAndSetField148
AM_FASTCALL void Obj_IncrementGridMaskAndSetField148(struct Vehicle *obj, int32_t flag);
#undef DeployUnit_Init_4173d0
AM_THISCALL void DeployUnit_Init_4173d0(struct Vehicle *obj);
#undef Sarge_EnterOrExitVehicle_418910
void Sarge_EnterOrExitVehicle_418910(void);
#undef List4fe4c0_AdvanceToNextEntryAndSaveAsf
uint32_t List4fe4c0_AdvanceToNextEntryAndSaveAsf(void);
#undef Army_Init_41acf0
AM_FASTCALL void Army_Init_41acf0(int32_t army_index, uint32_t arg_2, struct ArmyItem *items, int32_t count);
#undef Map_CellOrZeroIfBlockedOrKind3HitAt_41adf0
AM_THISCALL uint32_t Map_CellOrZeroIfBlockedOrKind3HitAt_41adf0(uint32_t self_);
#undef Army_GetRecordById
AM_THISCALL struct ArmyItem *Army_GetRecordById(uint32_t id);
#undef Army_CollectItemIds_41b700
AM_FASTCALL int32_t Army_CollectItemIds_41b700(uint32_t arg_1, int32_t arg_2, void *arg_3);
#undef ArmyItem_41bb80
AM_THISCALL uint32_t ArmyItem_41bb80(struct ArmyItem *self, uint32_t pos);
#undef Armies_SetItemsField70_41bf60
uint32_t Armies_SetItemsField70_41bf60(void);
#undef Armies_ExpireItemsField2bc_41c230
uint32_t Armies_ExpireItemsField2bc_41c230(void);
#undef Army_ProcessItems
uint32_t Army_ProcessItems(void);
#undef ArmyItem_41d250
AM_THISCALL uint32_t ArmyItem_41d250(struct ArmyItem *self, uint32_t target_pos);
#undef Event_MoveRecToPosition_41ed40
AM_FASTCALL uint32_t Event_MoveRecToPosition_41ed40(int32_t arg_1, uint32_t *arg_2, int32_t arg_3);
#undef Map_FindCell_Callback_NoArmyItem_41f1d0
AM_THISCALL int32_t Map_FindCell_Callback_NoArmyItem_41f1d0(int32_t arg_1);
#undef ArmyItem_SetField0x9cAndResetObjs_41f260
uint32_t ArmyItem_SetField0x9cAndResetObjs_41f260(void);
#undef ProcessMouseInput_41f380
AM_FASTCALL uint32_t ProcessMouseInput_41f380(int32_t arg_1, int32_t arg_2);
#undef Input_UpdateMousePos
uint32_t Input_UpdateMousePos(void);
#undef Obj420740_InitFromCwd
AM_THISCALL struct DriveManager *Obj420740_InitFromCwd(struct DriveManager *self, const char *target);
#undef StrList_FindOrAppendNode
AM_THISCALL uint32_t StrList_FindOrAppendNode(struct DriveManager *self, uint32_t a2);
#undef StrList_FindNodeByString
AM_THISCALL struct DriveNode *StrList_FindNodeByString(struct DriveManager *self, const char *path);
#undef File_FindFirstMatch
AM_THISCALL uint32_t File_FindFirstMatch(struct DriveManager *self, CString *directory, struct DriveNode *search);
#undef Table4ff2c4_SortByPackedKey
uint32_t Table4ff2c4_SortByPackedKey(void);
#undef Table4feaf4_SortByPackedKey
void Table4feaf4_SortByPackedKey(void);
#undef Keyword_WEAPON
AM_THISCALL void Keyword_WEAPON(int32_t arg_1);
#undef Keyword_CAMPAIGN
AM_THISCALL uint32_t Keyword_CAMPAIGN(uint16_t arg_1);
#undef Text_ReadIntFieldAndStoreWord8_422880
AM_THISCALL uint32_t Text_ReadIntFieldAndStoreWord8_422880(uint16_t arg_1);
#undef Keyword_MESSAGE
uint32_t Keyword_MESSAGE(void);
#undef Keyword_MUSIC
uint32_t Keyword_MUSIC(void);
#undef Table4b3208_FindEntryByToken
uint32_t Table4b3208_FindEntryByToken(void);
#undef Rec4fe4c0_GetEntryWord6ByGameStateKeys
uint32_t Rec4fe4c0_GetEntryWord6ByGameStateKeys(void);
#undef Obj_SetField0x30FromPtr10Field0c_423400
AM_THISCALL uint32_t Obj_SetField0x30FromPtr10Field0c_423400(int32_t arg_1);
#undef CSpriteCatalog_428150
AM_THISCALL void CSpriteCatalog_428150(struct CSpriteCatalog *self);
#undef CSpriteCatalog_428250
AM_THISCALL uint32_t CSpriteCatalog_428250(struct CSpriteCatalog *self_, struct CArchive *ar);
#undef Table429400_ResolveMissingValuesFromSource
AM_THISCALL uint32_t Table429400_ResolveMissingValuesFromSource(struct Rec429400Table *tbl, struct Rec429400Table *src);
#undef Grid_CellBlockedTest_42a260
AM_THISCALL uint32_t Grid_CellBlockedTest_42a260(uint32_t cell);
#undef Viewport_Update_42d610
void Viewport_Update_42d610(void);
#undef Grid_ObjectHitTestPoint
AM_FASTCALL uint32_t Grid_ObjectHitTestPoint(struct ObjE4 *obj, struct tagPOINTS *pt);
#undef Obj_IsCellCrossProductNonNeg_437cb0
AM_THISCALL uint32_t Obj_IsCellCrossProductNonNeg_437cb0(struct PathFollower *path, uint32_t position);
#undef Image_LoadCentered
AM_THISCALL uint32_t Image_LoadCentered(struct MapView *obj);
#undef Obj_CollectHitsAndVisitSurroundingCells_439800
AM_THISCALL void Obj_CollectHitsAndVisitSurroundingCells_439800(struct ActionState *self);
#undef Grid691a00_AppendNodeToCellList
AM_THISCALL uint32_t Grid691a00_AppendNodeToCellList(int32_t arg_1, uint32_t arg_2);
#undef ListTable691a00_MoveNode
AM_FASTCALL uint32_t ListTable691a00_MoveNode(uint32_t arg_1, int32_t arg_2, struct Obj4490d0 *arg_3, uint32_t arg_4);
#undef Grid6919f8_FindCellListNodeForObj
AM_THISCALL uint32_t Grid6919f8_FindCellListNodeForObj(struct ObjE4 *self_);
#undef Obj43b480_InitSpriteAtPointWithDir_43b550
AM_FASTCALL uint32_t Obj43b480_InitSpriteAtPointWithDir_43b550(struct Trooper *arg_1, uint32_t arg_2, uint32_t arg_3);
#undef ArmyItem_Clear278AndUpdateFollowTargetsOfOthers_43b790
AM_THISCALL uint32_t ArmyItem_Clear278AndUpdateFollowTargetsOfOthers_43b790(struct ArmyItem *self_, uint32_t target);
#undef Obj43b480_FireWeaponFromSpritePoint_43c150
AM_THISCALL void Obj43b480_FireWeaponFromSpritePoint_43c150(struct Trooper *self_);
#undef Obj43b480_SubtractField1cAndHandleZero_43c350
AM_FASTCALL void Obj43b480_SubtractField1cAndHandleZero_43c350(struct Trooper *unit, int32_t damage, uint32_t damage_type, uint32_t pos, uint32_t attacker_id);
#undef ObjId_FindInArmyItemSlots
AM_THISCALL struct Trooper *ObjId_FindInArmyItemSlots(uint32_t id);
#undef List696858_AppendLinkedObjOrMembers
AM_THISCALL void List696858_AppendLinkedObjOrMembers(struct ArmyItem *self_);
#undef Obj43b480_SetModeAndStorePos_43d680
AM_FASTCALL void Obj43b480_SetModeAndStorePos_43d680(struct Trooper *unit, const int16_t *dir);
#undef Obj43b480_UpdateFollowTarget_43d960
AM_FASTCALL void Obj43b480_UpdateFollowTarget_43d960(struct Trooper *obj, uint32_t arg_2);
#undef GetTargetPosWithDirOffset_43daa0
AM_THISCALL uint32_t GetTargetPosWithDirOffset_43daa0(struct Trooper *unit);
#undef Dashboard_FindObjectByKey_442b20
AM_FASTCALL void *Dashboard_FindObjectByKey_442b20(struct ImageLoadEntry *images, int32_t key, struct Dashboard *obj);
#undef LinkedRecArray_FreeAll
AM_THISCALL void LinkedRecArray_FreeAll(struct NodePool *pool);
#undef LoadObjects_BmpRowTable
uint32_t LoadObjects_BmpRowTable(void);
#undef Script_ProcessEventList
AM_FASTCALL int32_t Script_ProcessEventList(int32_t arg_1, int32_t arg_2, struct CompoundEvent *arg_3);
#undef EventRecords69dbc8_RegisterParticipants
void EventRecords69dbc8_RegisterParticipants(void);
#undef EventAction_SelectNext_458740
AM_THISCALL uint32_t EventAction_SelectNext_458740(struct StateAnimator *self_);
#undef List69a53c_AddEventBucketEntries
uint32_t List69a53c_AddEventBucketEntries(void);
#undef List69a53c_FreeAll
void List69a53c_FreeAll(void);
#undef ScriptPad_45ae60
AM_FASTCALL uint32_t ScriptPad_45ae60(struct ScriptPad *pad, void *source);
#undef Obj6a5944Entry_DrawLabelText
AM_THISCALL uint32_t Obj6a5944Entry_DrawLabelText(struct Obj45cc50 *obj);
#undef Obj45cc50_SetTextAndFlags_45dac0
AM_FASTCALL int32_t Obj45cc50_SetTextAndFlags_45dac0(struct Obj45cc50 *group, struct AiDefaultSubRecord *sub);
#undef Obj_SetTextAndFlags_45ddb0
AM_FASTCALL uint32_t Obj_SetTextAndFlags_45ddb0(struct Obj45cc50 *group, struct Obj45ddb0Arg *arg, int16_t *offset, int32_t index);
#undef Slot6a5458_CreateAndInit
AM_FASTCALL uint32_t Slot6a5458_CreateAndInit(int32_t arg_1, int32_t arg_2);
#undef Obj6a5944_CreateWithPlayerStats_463a20
AM_THISCALL uint32_t Obj6a5944_CreateWithPlayerStats_463a20(struct Obj6a5944 **out_screen);
#undef Obj6a5944_LoadCampaignFiles_463d40
AM_THISCALL uint32_t Obj6a5944_LoadCampaignFiles_463d40(struct Obj6a5944 *self_);
struct CMainFrame;
struct CSpriteSequenceMember;
struct DriveManager;
struct Image;
struct ObjE4SeqTable;
#undef Display_Init
AM_THISCALL uint32_t Display_Init(struct CMainFrame *self);
#undef CommandList_Check
AM_THISCALL void CommandList_Check(struct ObjE4SeqTable *table);
#undef DriveManager_420b50
AM_THISCALL int32_t DriveManager_420b50(struct DriveManager *self, uint32_t a2);
#undef DriveManager_ChdirDotThenPath
AM_THISCALL uint32_t DriveManager_ChdirDotThenPath(int32_t arg_1);
#undef CSpriteSequenceMember_Destructor
AM_THISCALL void CSpriteSequenceMember_Destructor(struct CSpriteSequenceMember *self);
#undef Image_ZeroAndLoadRunLengthMask_444660
AM_FASTCALL uint32_t Image_ZeroAndLoadRunLengthMask_444660(struct Image *obj, const char *filename, const uint8_t *remap);
struct App;
#undef App_Constructor
AM_THISCALL uint32_t App_Constructor(struct App *arg_1);
#undef ObjHeader_Load
AM_THISCALL uint32_t ObjHeader_Load(int32_t arg_1);
#undef GameState2_Enter_424590
uint32_t GameState2_Enter_424590(void);
#undef PairIndexedOffsetList_CallUntilNonzero
AM_FASTCALL int32_t PairIndexedOffsetList_CallUntilNonzero(uint32_t arg_1, uint32_t arg_2, void *callback_ptr);
#undef CreateSystemPalette
AM_THISCALL void *CreateSystemPalette(int32_t palette_bytes);
#undef Map_FindCellList_42b750
AM_FASTCALL void Map_FindCellList_42b750(uint32_t start_cell, uint32_t blocked_cell, int32_t *out);
#undef Map_IsCellInBorderOrRejectedByCallback
AM_THISCALL uint32_t Map_IsCellInBorderOrRejectedByCallback(uint32_t arg_1);
struct Trooper;
struct Obj4490d0;
struct CompoundEvent;
struct NetConnection;
#undef Obj_FreeBufferAndReleaseInterface
AM_THISCALL uint32_t Obj_FreeBufferAndReleaseInterface(struct NetConnection *self);
#undef Obj416430_FollowPath_430140
AM_THISCALL uint32_t Obj416430_FollowPath_430140(int32_t arg_1);
#undef Obj4490d0_ChooseMoveActionTowardDest_430bb0
AM_THISCALL void Obj4490d0_ChooseMoveActionTowardDest_430bb0(struct Obj4490d0 *self);
#undef Net_ReceiveMsg_432b60
AM_THISCALL int32_t Net_ReceiveMsg_432b60(int32_t arg_1);
#undef Obj43b480_Update_43cba0
AM_THISCALL uint32_t Obj43b480_Update_43cba0(struct Trooper *unit);
#undef Obj4490d0_StepMoveWithBlockedDirSearch_446c70
AM_FASTCALL uint32_t Obj4490d0_StepMoveWithBlockedDirSearch_446c70(struct Obj4490d0 *self_, uint32_t unused_edx);
#undef ArmySub124_UpdateSargeFromInputBits_4474c0
uint32_t ArmySub124_UpdateSargeFromInputBits_4474c0(void);
#undef Event_DispatchEntryByIndex_452480
AM_FASTCALL uint32_t Event_DispatchEntryByIndex_452480(struct CompoundEvent *ev, int32_t index, uint32_t arg);
#undef SOBJ_GenerateFromTokensInternal
AM_FASTCALL int32_t SOBJ_GenerateFromTokensInternal(char *tokens, int32_t count);
struct ArmyItem;
struct Obj6a5944;
struct Obj45cc50;
struct BitmapInfo256;
struct CArchive;
struct CMainFrame;
struct CSpriteCatalog;
struct CSpriteSequence;
struct CSpriteSequenceMember;
struct DriveManager;
struct IDirectDrawSurface;
struct Msg424e30;
struct ObjectMsg;
struct TargetNode;
struct Image;
struct Vehicle;
struct Weapon;
struct Obj4490d0;
struct DialogRes206;
struct StateAnimator;
struct Obj45cc50;
struct SmackMovie;
struct NetConnection;
struct MapView;
struct Obj6a5944;
struct ObjE4;
struct ObjE4SeqTable;
struct ObjHead;
struct PathLine;
struct DibImage;
struct NetQueue;
struct NetQueueNode;
struct RunLengthMask;
struct Point16;
struct EventSwitchNode;
struct Rec45d060;
struct MapObject;
struct AiDefaultLeafRecord;
struct tagRECT;
#undef Audio_StopEntryAndKillLinkedById_403440
AM_THISCALL uint32_t Audio_StopEntryAndKillLinkedById_403440(int32_t arg_1);
#undef DDraw_SetPrimaryPalette
uint32_t DDraw_SetPrimaryPalette(void);
#undef Vec2s16_AddOffsetFrom4e2de8
AM_THISCALL uint32_t Vec2s16_AddOffsetFrom4e2de8(struct Point16 *self_);
#undef Surface_FillColor_4060d0
AM_FASTCALL uint32_t Surface_FillColor_4060d0(struct IDirectDrawSurface *surface, struct tagRECT *rect, uint32_t color);
#undef DDraw_ColorFillRect_406410
AM_THISCALL uint32_t DDraw_ColorFillRect_406410(const struct tagRECT *rect);
#undef Bitmap_ConvertDib
AM_FASTCALL int32_t Bitmap_ConvertDib(struct BitmapInfo256 *dib, int32_t src, struct DibImage *rec, void *table);
#undef Gfx_SaveBitmapToFile
AM_FASTCALL int32_t Gfx_SaveBitmapToFile(uint32_t filename, struct IDirectDrawSurface *surface);
#undef Gfx_InitBitmapInfoFromSurfaceDesc_407220
AM_THISCALL uint32_t Gfx_InitBitmapInfoFromSurfaceDesc_407220(void *arg_1);
#undef Gfx_DDraw_Release
AM_THISCALL uint32_t Gfx_DDraw_Release(uint32_t arg_1);
#undef CMainFrame_OnUpdateCommand32771_SetCheckFrom4e2e70
AM_STDCALL uint32_t CMainFrame_OnUpdateCommand32771_SetCheckFrom4e2e70(void *arg_1);
#undef CMainFrame_OnUpdateCommand32784_SetCheckFromByte4fe140
AM_STDCALL uint32_t CMainFrame_OnUpdateCommand32784_SetCheckFromByte4fe140(void *obj);
#undef CMainFrame_OnUpdateCmd0x8020
AM_STDCALL uint32_t CMainFrame_OnUpdateCmd0x8020(void *arg_1);
#undef CMainFrame_OnUpdateCmd0x9c62_Flag4e2e3c
AM_STDCALL uint32_t CMainFrame_OnUpdateCmd0x9c62_Flag4e2e3c(void *arg_1);
#undef CMainFrame_OnUpdateCmd0x9c63_Flag4e2e34
AM_STDCALL uint32_t CMainFrame_OnUpdateCmd0x9c63_Flag4e2e34(void *arg_1);
#undef Rec4214d0_GetField6_40a120
AM_FASTCALL int32_t Rec4214d0_GetField6_40a120(uint32_t arg_1, uint32_t arg_2);
#undef Buf4e3ad4_GetDword4
uint32_t Buf4e3ad4_GetDword4(void);
#undef Table4e3ad0_PlayEntry
AM_THISCALL uint32_t Table4e3ad0_PlayEntry(int32_t arg_1);
#undef Table4e3ac8_ReleaseEntry
AM_THISCALL int32_t Table4e3ac8_ReleaseEntry(int32_t arg_1);
#undef Table4e3ac8_FindEntryByKey4
AM_THISCALL int32_t Table4e3ac8_FindEntryByKey4(int32_t arg_1);
#undef Table4e3ad0_FindFreeEntry
int32_t Table4e3ad0_FindFreeEntry(void);
#undef Table4e3b0c_ReleaseEntryByKey4
AM_THISCALL int32_t Table4e3b0c_ReleaseEntryByKey4(int32_t arg_1);
#undef Table4e3b0c_TimeKillEventAndFlag80ByField28_4119c0
AM_STDCALL uint32_t Table4e3b0c_TimeKillEventAndFlag80ByField28_4119c0(int32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
#undef Sprite_LoadAssets
AM_FASTCALL int32_t Sprite_LoadAssets(struct Image *obj, const char *name, uint32_t flags);
#undef Image_BltToPrimaryClipped_413610
AM_FASTCALL uint32_t Image_BltToPrimaryClipped_413610(struct Image *obj, int32_t x, int32_t y);
#undef Shutdown_FreePtrArrayAndDeleteGdiTable4e9f48
uint32_t Shutdown_FreePtrArrayAndDeleteGdiTable4e9f48(void);
#undef fn_414650
AM_FASTCALL uint32_t fn_414650(struct ObjE4 *obj, int16_t arg_2, int16_t arg_3);
#undef ObjE4_SetField8_4154b0
AM_FASTCALL void ObjE4_SetField8_4154b0(struct ObjE4 *obj, uint32_t value);
#undef fn_4156f0
AM_FASTCALL int32_t fn_4156f0(struct ObjE4 *obj, int32_t sequence_id, int16_t row, int16_t frame);
#undef Obj416430_UpdateAngle_415a20
AM_FASTCALL uint32_t Obj416430_UpdateAngle_415a20(struct Vehicle *obj, uint32_t count);
#undef Rec_GetCurPercentOfMax_4183f0
AM_THISCALL int32_t Rec_GetCurPercentOfMax_4183f0(struct Obj4490d0 *self);
#undef SetField0To5SaveAsfUnlessGameField94_418dd0
AM_THISCALL uint32_t SetField0To5SaveAsfUnlessGameField94_418dd0(struct AiDefaultLeafRecord *leaf);
#undef SaveMissionData
AM_THISCALL uint32_t SaveMissionData(uint32_t stream);
#undef Army_FindFirstItem_41b800
AM_THISCALL uint32_t Army_FindFirstItem_41b800(uint32_t arg_1);
#undef ArmyItem_CopyFieldsFromItemById
AM_FASTCALL uint32_t ArmyItem_CopyFieldsFromItemById(uint32_t arg_1, uint32_t arg_2);
#undef Joystick_EnumObjectsCallback
AM_STDCALL uint32_t Joystick_EnumObjectsCallback(int32_t arg_1, uint32_t arg_2);
#undef Joystick_AcquireDevice
uint32_t Joystick_AcquireDevice(void);
#undef DriveManager_FindCdromByVolumeLabel
AM_THISCALL uint32_t DriveManager_FindCdromByVolumeLabel(struct DriveManager *self, char *target);
#undef Keyword_FUEL
AM_THISCALL uint32_t Keyword_FUEL(uint16_t arg_1);
#undef Keyword_RATE_OF_FIRE
AM_THISCALL uint32_t Keyword_RATE_OF_FIRE(uint16_t arg_1);
#undef Record4fe5e4_SetField4To1_421fb0
uint32_t Record4fe5e4_SetField4To1_421fb0(void);
#undef Keyword_GROUND_MISSILE_421fc0
uint32_t Keyword_GROUND_MISSILE_421fc0(void);
#undef Keyword_CONE_421fd0
uint32_t Keyword_CONE_421fd0(void);
#undef Keyword_AREA_421fe0
uint32_t Keyword_AREA_421fe0(void);
#undef Keyword_MINIMUM_RANGE
AM_THISCALL uint32_t Keyword_MINIMUM_RANGE(uint16_t arg_1);
#undef Keyword_MAXIMUM_RANGE
AM_THISCALL void Keyword_MAXIMUM_RANGE(int32_t arg_1);
#undef Keyword_VELOCITY
AM_THISCALL void Keyword_VELOCITY(int32_t arg_1);
#undef Keyword_Z_VELOCITY
AM_THISCALL void Keyword_Z_VELOCITY(int32_t arg_1);
#undef Keyword_ARMOR
AM_THISCALL void Keyword_ARMOR(int32_t arg_1);
#undef Keyword_ACCEL
AM_THISCALL void Keyword_ACCEL(int32_t arg_1);
#undef Keyword_UNIT
void Keyword_UNIT(void);
#undef Keyword_BASEDOOR
AM_THISCALL uint32_t Keyword_BASEDOOR(int32_t arg_1);
#undef Keyword_KEY
AM_THISCALL uint32_t Keyword_KEY(uint16_t arg_1);
#undef fn_423090
AM_FASTCALL int32_t fn_423090(int32_t arg_1, uint32_t arg_2);
#undef Net_SendTextPacket
AM_THISCALL uint32_t Net_SendTextPacket(char *str);
#undef Net_DispatchQueuedMessage
AM_THISCALL uint32_t Net_DispatchQueuedMessage(void *arg_1, uint32_t arg_2, uint32_t arg_3);
#undef Net_StorePlayerFlagAndSendWhenAllSet
AM_FASTCALL uint32_t Net_StorePlayerFlagAndSendWhenAllSet(struct Msg424e30 *msg, uint32_t army_id);
#undef Net_PostMessage46cToWindow_425f80
void Net_PostMessage46cToWindow_425f80(void);
#undef Net_Atexit_4260b0
uint32_t Net_Atexit_4260b0(void);
#undef Net_CloseDirectPlay
uint32_t Net_CloseDirectPlay(void);
#undef Net_CreateDirectPlay
AM_THISCALL void * Net_CreateDirectPlay(struct NetConnection *self_, int32_t arg_2);
#undef Net_DestroyPlayerAndClearId
AM_THISCALL uint32_t Net_DestroyPlayerAndClearId(struct NetConnection *arg_1);
#undef Net_EnumPlayers
AM_STDCALL uint32_t Net_EnumPlayers(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef Obj4b4188_QueryIntoGrowableBuffer
AM_THISCALL int32_t Obj4b4188_QueryIntoGrowableBuffer(struct NetConnection *self_);
#undef fn_426c10
AM_THISCALL uint32_t fn_426c10(struct NetConnection *self_);
#undef RegisterAtexit_427910
int RegisterAtexit_427910(void);
#undef CSpriteCatalog_CreateObject
struct CSpriteCatalog *CSpriteCatalog_CreateObject(void);
#undef CSpriteSequence_428c30
AM_THISCALL void CSpriteSequence_428c30(struct CSpriteSequence *seq, struct CArchive *archive);
#undef Map_SetBitsFromStepCounts_42a820
AM_THISCALL uint32_t Map_SetBitsFromStepCounts_42a820(int32_t arg_1);
#undef Map_TraceCellLine
AM_FASTCALL int32_t Map_TraceCellLine(uint32_t start, uint32_t end, struct PathLine *line);
#undef Viewport_BltFastTiles_42d710
AM_THISCALL uint32_t Viewport_BltFastTiles_42d710(const struct tagRECT *bounds);
#undef Obj416430_AimTrace_4300c0
AM_THISCALL uint32_t Obj416430_AimTrace_4300c0(struct Vehicle *self);
#undef Obj_TargetAimTrace_4309c0
AM_THISCALL uint32_t Obj_TargetAimTrace_4309c0(struct Vehicle *self);
#undef Weapon_SetTargetAngle_431220
AM_THISCALL void Weapon_SetTargetAngle_431220(struct Obj4490d0 *self);
#undef Net_Queue_PopHead
AM_THISCALL struct NetQueueNode *Net_Queue_PopHead(struct NetQueue *queue);
#undef MutexList_Walk_432a80
AM_THISCALL uint32_t MutexList_Walk_432a80(struct NetQueue *queue);
#undef Net_SendPacket_4334a0
AM_FASTCALL int32_t Net_SendPacket_4334a0(void *packet_data, int32_t destination, uint32_t flags);
#undef Army_InitNextObjE4_435250
AM_FASTCALL uint32_t Army_InitNextObjE4_435250(int32_t army_idx, struct Weapon *weapon, int32_t x, int32_t y, int32_t height_override, uint32_t dir, int32_t range, uint8_t arg8, struct Vehicle *vehicle, uint32_t owner_id);
#undef Army_SetNextEntryAndAdvanceIndex_435750
AM_FASTCALL uint32_t Army_SetNextEntryAndAdvanceIndex_435750(int32_t army, struct Weapon *obj, int16_t x, int16_t y, int32_t dir, uint32_t arg6, int32_t arg7, uint32_t id);
#undef Sprite_AnimateAndMove_4368f0
uint32_t Sprite_AnimateAndMove_4368f0(void);
#undef Net_SendMsgType0xc
AM_THISCALL void Net_SendMsgType0xc(struct ArmyItem *item);
#undef Rec4e30ec_IfF68Is9AndF6aIs11ClearPosElse41ef00_437720
AM_THISCALL uint32_t Rec4e30ec_IfF68Is9AndF6aIs11ClearPosElse41ef00_437720(struct MapObject *record);
#undef Obj4385d0_AllocBuildEntryList
struct MapView *Obj4385d0_AllocBuildEntryList(void);
#undef Obj_LoadRecordPairByKind_43ae40
AM_THISCALL void Obj_LoadRecordPairByKind_43ae40(struct TargetNode *node);
#undef DeployUnit_MapCheck_43e900
AM_FASTCALL uint32_t DeployUnit_MapCheck_43e900(struct ObjHead *arg_1, void *arg_2);
#undef Obj696eac_RefreshWidgets
uint32_t Obj696eac_RefreshWidgets(void);
#undef DefendNow_DispatchToSelectedRecord
uint32_t DefendNow_DispatchToSelectedRecord(void);
#undef Obj696eac_CreateForSelectedRecordTable
void Obj696eac_CreateForSelectedRecordTable(void);
#undef DDraw_ReloadLostSurfaces
uint32_t DDraw_ReloadLostSurfaces(void);
#undef Army0Obj_GetField298
uint32_t Army0Obj_GetField298(void);
#undef Army0Obj_BlitImage6975ec0Clipped
uint32_t Army0Obj_BlitImage6975ec0Clipped(void);
#undef Map_FindFirstCellInRings_Margin14_44a8c0
AM_FASTCALL uint32_t Map_FindFirstCellInRings_Margin14_44a8c0(uint32_t arg_1, uint32_t arg_2, int32_t arg_3, CellCallback44aca0 arg_4);
#undef Obj4490d0_SendMsg18_44b1f0
AM_FASTCALL void Obj4490d0_SendMsg18_44b1f0(struct Obj4490d0 *obj, struct Vehicle *other, uint32_t action);
#undef NetMsg_RecvType14h_44b6d0
AM_THISCALL uint32_t NetMsg_RecvType14h_44b6d0(struct ObjectMsg *msg);
#undef Glyph_RleEncodeFromSurface
AM_THISCALL int32_t Glyph_RleEncodeFromSurface(void *output, uint32_t width, int32_t height);
#undef InitObjectSlots
void InitObjectSlots(void);
#undef Objects_LoadBmpFrameTables
uint32_t Objects_LoadBmpFrameTables(void);
#undef Point_AppendRecordIfInRect_44e2c0
AM_FASTCALL uint32_t Point_AppendRecordIfInRect_44e2c0(void *arg_1, uint32_t arg_2, int32_t arg_3, int32_t arg_4);
#undef OnTimer_450260
AM_THISCALL uint32_t OnTimer_450260(uint32_t self, int32_t value);
#undef Script_LookupKeyword
AM_THISCALL uint32_t Script_LookupKeyword(const char *str);
#undef Event_FormatDescription
AM_FASTCALL uint32_t Event_FormatDescription(uint32_t event_type, int32_t event_number, void *output);
#undef Obj4589d0_ApplyFrameToObject
AM_THISCALL void Obj4589d0_ApplyFrameToObject(struct StateAnimator *self);
#undef EventSwitchNode_Callback_458af0
AM_STDCALL uint32_t EventSwitchNode_Callback_458af0(uint32_t arg_1, struct EventSwitchNode *arg_2);
#undef GameStateTable4b3f78_Entry38_45c310
uint32_t GameStateTable4b3f78_Entry38_45c310(void);
#undef Obj45cc50_CopyFromRec45d060_45d060
AM_FASTCALL uint32_t Obj45cc50_CopyFromRec45d060_45d060(struct Obj45cc50 *arg_1, const struct Rec45d060 *arg_2);
#undef Array6a4e40_SetFlagsOnFirstMatchAndChildren
AM_THISCALL uint32_t Array6a4e40_SetFlagsOnFirstMatchAndChildren(struct Obj45cc50 *self_);
#undef Control_DropItem
uint32_t Control_DropItem(void);
#undef Input_WriteKeyConfig
AM_THISCALL uint32_t Input_WriteKeyConfig(int32_t arg_1);
#undef TimedOverlays6a5650_DrawAndAdvance
void TimedOverlays6a5650_DrawAndAdvance(void);
#undef Queue6a564c_DispatchFirstAndShift
uint32_t Queue6a564c_DispatchFirstAndShift(void);
#undef Obj6a5944_CallCallback_463870
void Obj6a5944_CallCallback_463870(void);
#undef Screen_CreateAudioChannelToggleSliderRowsFromGameFields
AM_THISCALL uint32_t Screen_CreateAudioChannelToggleSliderRowsFromGameFields(struct Obj6a5944 **out_screen);
#undef ScreenControls_Construct
AM_THISCALL uint32_t ScreenControls_Construct(void *self_);
#undef Screen_CreateAudioChannelToggleSliderRows
AM_THISCALL uint32_t Screen_CreateAudioChannelToggleSliderRows(struct Obj6a5944 **out);
#undef Lobby_UpdateFourItemTextsFromObj4b4188_467200
AM_THISCALL uint32_t Lobby_UpdateFourItemTextsFromObj4b4188_467200(struct Obj6a5944 *context);
#undef Lobby_ScanRuleFiles
AM_THISCALL uint32_t Lobby_ScanRuleFiles(struct Obj6a5944 *self);
#undef DrawTextBoxes6a5a50_6a5948_467c90
AM_THISCALL uint32_t DrawTextBoxes6a5a50_6a5948_467c90(struct Obj6a5944 *arg_1);
#undef Gfx_DrawTextWrapped
AM_FASTCALL int32_t Gfx_DrawTextWrapped(struct tagRECT *bounds, char *text, int32_t limit, uint32_t color, int32_t font);
#undef fn_468b40
uint32_t fn_468b40(void);
#undef Timer_KillMmEventAndClearFlags
AM_THISCALL uint32_t Timer_KillMmEventAndClearFlags(int32_t arg_1);
#undef Voice_ReleaseEntryById
AM_THISCALL int32_t Voice_ReleaseEntryById(int32_t arg_1);
#undef Block6a6490_GetDword1BySelector
AM_THISCALL uint32_t Block6a6490_GetDword1BySelector(int32_t arg_1);
#undef Timer_StopEvent
AM_THISCALL uint32_t Timer_StopEvent(struct SmackMovie *self);
#undef Timer_StartEvent
AM_THISCALL uint32_t Timer_StartEvent(struct SmackMovie *self, uint32_t unused);
#undef Smack_WaitAndStep
AM_THISCALL uint32_t Smack_WaitAndStep(struct SmackMovie *self);
#undef Smack_BlitFrameCentered
AM_THISCALL void Smack_BlitFrameCentered(struct SmackMovie *self, struct IDirectDrawSurface *dst_surface);
#undef Obj6a69a0_CallVtableSlot0AndClearField5_46c250
uint32_t Obj6a69a0_CallVtableSlot0AndClearField5_46c250(void);
struct Obj6a5944;
struct Obj45cc50;
struct GdiObjectPair;
struct IDirectDrawSurface;
struct ObjectMsg;
struct TargetNode;
struct Image;
struct Vehicle;
struct ActionState;
struct NetConnection;
struct MapView;
struct HitRegion;
struct Box16;
struct ObjE4;
struct ObjE4SeqTable;
struct Rec462e70;
struct MapObject;
struct SoundVoice;
struct tagPOINTS;
#undef StopEntryById_401fe0
AM_THISCALL int32_t StopEntryById_401fe0(int32_t arg_1);
#undef Table4d8108_KillEntryById_4021c0
AM_THISCALL int32_t Table4d8108_KillEntryById_4021c0(int32_t arg_1);
#undef Rec4d8108_ReleaseById
AM_THISCALL int32_t Rec4d8108_ReleaseById(int32_t arg_1);
#undef NameTables_FindIdByName
AM_THISCALL int32_t NameTables_FindIdByName(void *arg_1);
#undef Audio_ServiceEntriesAndTimerEvents
void Audio_ServiceEntriesAndTimerEvents(void);
#undef Palette_SetCurrent
AM_THISCALL uint32_t Palette_SetCurrent(struct GdiObjectPair *pair);
#undef Gfx_CreateDibSectionFromSurface
AM_FASTCALL uint32_t Gfx_CreateDibSectionFromSurface(struct IDirectDrawSurface *surface, struct HBITMAP__ **out_bitmap, void **out_bits);
#undef DDraw_FlipToGDISurface
uint32_t DDraw_FlipToGDISurface(void);
#undef StrSlots_FreeAll_40e7b0
uint32_t StrSlots_FreeAll_40e7b0(void);
#undef Table4e3ad0_ClearFlagsByKey_40f820
AM_THISCALL uint32_t Table4e3ad0_ClearFlagsByKey_40f820(int32_t arg_1);
#undef Table4e3ac8_ReleaseFlaggedEntryByKey
AM_THISCALL uint32_t Table4e3ac8_ReleaseFlaggedEntryByKey(int32_t arg_1);
#undef Tables4e3ae4_FreeAndCloseFiles
uint32_t Tables4e3ae4_FreeAndCloseFiles(void);
#undef Table4e3ae4_FindFreeSlot
AM_THISCALL int32_t Table4e3ae4_FindFreeSlot(void *self_);
#undef StringTable4e3afc_GetTagById
AM_THISCALL int32_t StringTable4e3afc_GetTagById(int32_t self_);
#undef Audio_LockBufferAndPadSilence
AM_THISCALL int32_t Audio_LockBufferAndPadSilence(int32_t arg_1);
#undef Table4e3b0c_FindEntryByKey4
AM_THISCALL int32_t Table4e3b0c_FindEntryByKey4(int32_t arg_1);
#undef Table4e3b0c_FindFreeEntry
int32_t Table4e3b0c_FindFreeEntry(void);
#undef Image_GetBounds
AM_FASTCALL uint32_t Image_GetBounds(const struct Image *obj, struct Box16 *out);
#undef Gfx_SelectFontOnSurfaceDC_413cf0
AM_FASTCALL uint32_t Gfx_SelectFontOnSurfaceDC_413cf0(void *arg_1, int32_t arg_2);
#undef Gfx_GetTextExtentViaSurfaceDC
AM_FASTCALL uint32_t Gfx_GetTextExtentViaSurfaceDC(void *arg_1, char *arg_2, void *arg_3);
#undef ObjE4_SetField18KeepPrevInField1A_4143e0
AM_FASTCALL uint32_t ObjE4_SetField18KeepPrevInField1A_4143e0(struct ObjE4 *arg_1, uint32_t arg_2, uint16_t arg_3);
#undef Obj_RunAndClearIfField148Eq2
AM_THISCALL uint32_t Obj_RunAndClearIfField148Eq2(struct Vehicle *obj);
#undef RegisterAtExit_420720
int RegisterAtExit_420720(void);
#undef Next_421460
AM_THISCALL uint32_t Next_421460(void *arg_1);
#undef Keyword_SPEED
AM_THISCALL void Keyword_SPEED(int32_t arg_1);
#undef Ai_ReadNextLine
uint32_t Ai_ReadNextLine(void);
#undef Net_CreateSession_426430
AM_STDCALL uint32_t Net_CreateSession_426430(char *arg_1);
#undef Net_SetSessionDesc
AM_THISCALL uint32_t Net_SetSessionDesc(struct NetConnection *self_, uint32_t a2, uint32_t a3);
#undef Net_OpenSessionJoin
AM_THISCALL int32_t Net_OpenSessionJoin(struct NetConnection *self_, void *arg_2);
#undef fn_426be0
AM_THISCALL uint32_t fn_426be0(struct NetConnection *self_, uint32_t a2, uint32_t a3, uint32_t a4);
#undef Obj4b4188_CountZeroSlots
AM_THISCALL int32_t Obj4b4188_CountZeroSlots(void *arg_1);
#undef fn_427d20
AM_THISCALL int32_t fn_427d20(struct ObjE4 *self_);
#undef AnimSeq_DeleteAll
AM_THISCALL uint32_t AnimSeq_DeleteAll(struct ObjE4SeqTable *table);
#undef Grid_TraceLineCells
AM_FASTCALL uint32_t Grid_TraceLineCells(uint32_t start, uint32_t target, uint32_t *output);
#undef Map_MarkBorderBitsAndAdd0x0fToTable4e3554Neighbours_42ae70
uint32_t Map_MarkBorderBitsAndAdd0x0fToTable4e3554Neighbours_42ae70(void);
#undef Obj416430_RunRecoveryStages_430780
AM_THISCALL uint32_t Obj416430_RunRecoveryStages_430780(struct Vehicle *self);
#undef Rec4e30ec_SetPositionFromMsg_437740
AM_FASTCALL uint32_t Rec4e30ec_SetPositionFromMsg_437740(struct MapObject *obj, struct ObjectMsg *msg);
#undef Obj691960_ReleaseImage_438a90
AM_THISCALL uint32_t Obj691960_ReleaseImage_438a90(struct MapView *obj);
#undef Table4b83b0_GetEntryPtr
AM_FASTCALL int32_t Table4b83b0_GetEntryPtr(struct ActionState *arg_1, int32_t arg_2);
#undef Obj_GetPtr1cField10_43a2e0
AM_THISCALL uint32_t Obj_GetPtr1cField10_43a2e0(struct ActionState *obj);
#undef Lists691968_FreeAllNodesThenTable691a00
uint32_t Lists691968_FreeAllNodesThenTable691a00(void);
#undef Table691a00_FreeAllNodeListsAndTable
uint32_t Table691a00_FreeAllNodeListsAndTable(void);
#undef Grid6919f8_ObjPointToCellIndex
AM_THISCALL int32_t Grid6919f8_ObjPointToCellIndex(struct TargetNode *node);
#undef Table691a10_BuildLineStepDeltaLists
void Table691a10_BuildLineStepDeltaLists(void);
#undef Map_BuildLineStepDeltas
AM_FASTCALL int32_t Map_BuildLineStepDeltas(uint32_t arg_1, uint32_t arg_2, int16_t *arg_3);
#undef ObjSlots_FreeAll_43ec40
uint32_t ObjSlots_FreeAll_43ec40(void);
#undef Widget_HandleHitPartByKind_43fb20
AM_FASTCALL uint32_t Widget_HandleHitPartByKind_43fb20(struct HitRegion *region, uint32_t value, int32_t index);
#undef ArmySelection_SelectNextAndCenterViewport
uint32_t ArmySelection_SelectNextAndCenterViewport(void);
#undef List4fe4c0_IsCurrentSubRecordNameDifferent
AM_THISCALL uint32_t List4fe4c0_IsCurrentSubRecordNameDifferent(int32_t arg_1);
#undef Bitmap_LoadRunLengthMask
AM_THISCALL uint32_t Bitmap_LoadRunLengthMask(uint32_t filename);
#undef File_ReadBlockTranslateRunBytes
AM_FASTCALL uint32_t File_ReadBlockTranslateRunBytes(uint32_t stream, uint32_t size, uint32_t mode);
#undef ObjSlots_DecrementRef
AM_THISCALL void ObjSlots_DecrementRef(struct Image *obj);
#undef ArmySub124_IsSargeOrVehicleWeaponReady_448eb0
uint32_t ArmySub124_IsSargeOrVehicleWeaponReady_448eb0(void);
#undef Army0Obj_GetField4
uint32_t Army0Obj_GetField4(void);
#undef fn_44aab0
AM_FASTCALL uint32_t fn_44aab0(uint32_t arg_1, uint32_t arg_2, int32_t arg_3, AM_THISCALL uint32_t (*arg_4)(uint32_t), int32_t arg_5, int32_t arg_6);
#undef NetMsg_DispatchByType
AM_THISCALL uint32_t NetMsg_DispatchByType(struct ObjectMsg *msg);
#undef List698d88_FreeAll
uint32_t List698d88_FreeAll(void);
#undef Rect_AppendRecordType1WithRandomFieldsIfContainsPoint_44cfa0
AM_FASTCALL uint32_t Rect_AppendRecordType1WithRandomFieldsIfContainsPoint_44cfa0(void *arg_1, uint32_t arg_2, int32_t arg_3, int32_t arg_4);
#undef Pool698d88_AllocEntryInitAndAppendRandomRecords_44d090
AM_FASTCALL uint32_t Pool698d88_AllocEntryInitAndAppendRandomRecords_44d090(int32_t arg_1, void *arg_2, uint32_t arg_3, int32_t arg_4);
#undef Smoke_Init
void Smoke_Init(void);
#undef RecArray699248_AddType5Rec
AM_FASTCALL uint32_t RecArray699248_AddType5Rec(void *arg_1, uint32_t arg_2);
#undef Screen_OnVk_45c1e0
AM_FASTCALL uint32_t Screen_OnVk_45c1e0(uint32_t arg_1, int32_t arg_2);
#undef Obj45cc50_GetBox_45d0a0
AM_THISCALL struct Box16 *Obj45cc50_GetBox_45d0a0(struct Obj45cc50 *arg_1);
#undef Obj6a5944_CopyFields64To6aFromDesc_462840
AM_FASTCALL uint32_t Obj6a5944_CopyFields64To6aFromDesc_462840(struct Obj6a5944 *ctx, const struct Rec462e70 *desc);
#undef Obj6a5944_SetPos_462880
AM_FASTCALL uint32_t Obj6a5944_SetPos_462880(struct Obj6a5944 *ctx, const struct tagPOINTS *pos);
#undef Table6a5ba8_SetEntryFlag200Or400_4691b0
AM_FASTCALL uint32_t Table6a5ba8_SetEntryFlag200Or400_4691b0(int32_t arg_1, int32_t arg_2);
#undef Timer_KillEventById
AM_THISCALL int32_t Timer_KillEventById(int32_t arg_1);
#undef Rec6a5ba8_TimeSetEventCallback
AM_STDCALL void Rec6a5ba8_TimeSetEventCallback(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
#undef Voice_RefillBuffer
AM_THISCALL void Voice_RefillBuffer(struct SoundVoice *sound);
#undef Timer_ProcessEvents
void Timer_ProcessEvents(void);
#undef Timer_GetEventFlags
AM_THISCALL uint16_t Timer_GetEventFlags(int32_t arg_1);
#undef SavePlayerStats
AM_FASTCALL uint32_t SavePlayerStats(int32_t player, uint32_t value);
#undef Array6a99c0_FreeUnflaggedEntries
uint32_t Array6a99c0_FreeUnflaggedEntries(void);
struct CMainFrame;
struct NodePool;
struct PoolNode;
struct tagPOINTS;
struct tagRECT;
#undef Rect_ClipLineSegment
AM_FASTCALL uint32_t Rect_ClipLineSegment(struct tagPOINTS *first, struct tagPOINTS *second, const struct tagRECT *bounds);
#undef Game_Init
AM_THISCALL uint32_t Game_Init(uint32_t arg_1, uint32_t arg_2);
#undef CMainFrame_WindowProc
AM_THISCALL uint32_t CMainFrame_WindowProc(struct CMainFrame *self, uint32_t message, uint32_t wParam, int32_t lParam);
#undef Input_DispatchJoystickBindings
void Input_DispatchJoystickBindings(void);
#undef LinkedRecArray_AppendRecord
AM_THISCALL struct PoolNode *LinkedRecArray_AppendRecord(struct NodePool *pool);
#undef Table6a45d0_FindIndexByString
AM_THISCALL int32_t Table6a45d0_FindIndexByString(const char *arg_1);
#undef Arr6a4e40_FreeAll_45cbd0
void Arr6a4e40_FreeAll_45cbd0(void);
#undef AudioMenu_DisableCategory4
AM_THISCALL uint32_t AudioMenu_DisableCategory4(void *self_);
struct Obj45cc50;
struct IDirectDrawSurface;
struct DashboardDescriptor;
struct ImageLoadEntry;
struct Obj696eacInitRecord;
struct ObjE4;
struct MapObject;
struct ScriptToken;
struct ThingToDo;
struct tagPOINTS;
#undef Rec4e30ec_Reallocate_40a140
uint32_t Rec4e30ec_Reallocate_40a140(void);
#undef Map_Load
AM_THISCALL uint32_t Map_Load(char *filename);
#undef Objs4e30ec_BuildPerArmyPointerArrays
uint32_t Objs4e30ec_BuildPerArmyPointerArrays(void);
#undef ObjE4_AnyImageMaskBitSetInTileSpan_40d710
AM_THISCALL uint32_t ObjE4_AnyImageMaskBitSetInTileSpan_40d710(struct ObjE4 *obj);
#undef Surface_SetupTextDC
AM_THISCALL int32_t Surface_SetupTextDC(struct IDirectDrawSurface *surface);
#undef Armies_ClearObjHeadFields10To18_4195d0
void Armies_ClearObjHeadFields10To18_4195d0(void);
#undef SetNonLocalPlayerSlotFlagByMsgValue_425e50
AM_FASTCALL uint32_t SetNonLocalPlayerSlotFlagByMsgValue_425e50(int32_t arg_1, uint32_t arg_2);
#undef Obj696eac_CreateFromRecords
AM_THISCALL uint32_t Obj696eac_CreateFromRecords(const struct Obj696eacInitRecord *records);
#undef LoadObjects_Dashboard
AM_FASTCALL int32_t LoadObjects_Dashboard(struct DashboardDescriptor *descs, struct ImageLoadEntry *images);
#undef Buffer_CopyRowsBottomUp
AM_FASTCALL uint32_t Buffer_CopyRowsBottomUp(void *arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4);
#undef fn_447bd0
AM_FASTCALL int32_t fn_447bd0(struct tagPOINTS *arg_1, struct tagPOINTS *arg_2, int32_t arg_3);
#undef GenerateThingToDoFromTokens
AM_FASTCALL int32_t GenerateThingToDoFromTokens(struct ScriptToken *tokens, int32_t count, struct ThingToDo *out);
#undef Script_ParseCompoundEvent
AM_FASTCALL int32_t Script_ParseCompoundEvent(char *tokens, int32_t token_count);
#undef GenerateEventFromToken
AM_FASTCALL int32_t GenerateEventFromToken(char *tokens, int32_t token_count, struct MapObject *obj);
#undef Script_ParsePad
int32_t AM_FASTCALL Script_ParsePad(void *tokens, int32_t count);
#undef Pad_GetValueById
AM_THISCALL int32_t Pad_GetValueById(int32_t arg_1);
#undef Obj45cc50_LoadImageOrCopyRecByFlags_45d000
AM_FASTCALL uint32_t Obj45cc50_LoadImageOrCopyRecByFlags_45d000(struct Obj45cc50 *arg_1, uint32_t arg_2);
struct Trooper;
struct Obj4490d0;
#undef DDraw_UnlockBackBuffer
long DDraw_UnlockBackBuffer(void);
#undef ImageTables4e3124_ReleaseAndFreeAll
void ImageTables4e3124_ReleaseAndFreeAll(void);
#undef ObjectAnimation_UpdateFrames_40d9f0
void ObjectAnimation_UpdateFrames_40d9f0(void);
#undef PlayState_RunNessieTempleScriptedEventsPerFrame_429880
void PlayState_RunNessieTempleScriptedEventsPerFrame_429880(void);
#undef Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51_4306b0
AM_FASTCALL uint32_t Forward_Forward_Obj_UpdateSpeedWordB8ByMode_WithEdx0x51_4306b0(void *self);
#undef Obj43b480_SubtractOrSendMsgType1_43c5a0
AM_FASTCALL void Obj43b480_SubtractOrSendMsgType1_43c5a0(struct Trooper *unit, int32_t damage, int32_t kind, uint32_t *point, uint32_t source_id);
#undef Game_InstallKeyHandlersAndResetInputDelay_ZeroOutOfRangeArgs_441fe0
AM_FASTCALL void Game_InstallKeyHandlersAndResetInputDelay_ZeroOutOfRangeArgs_441fe0(int32_t arg_1, int32_t arg_2);
#undef Obj4490d0_FireOrUseCurrentWeapon_447c30
AM_THISCALL void Obj4490d0_FireOrUseCurrentWeapon_447c30(struct Obj4490d0 *arg_1);
#undef LoadStrpFragFlagObjects
void LoadStrpFragFlagObjects(void);
#undef Input_SelectBindingByteAndRefreshRows
AM_THISCALL void Input_SelectBindingByteAndRefreshRows(int32_t arg_1);
struct Obj45cc50;
struct CMainFrame;
struct GdiObjectPair;
struct Node691968Owner;
struct Image;
struct Vehicle;
struct Obj6a5050;
struct ObjHead;
struct Projectile;
#undef GdiObjectPair_Release
AM_THISCALL void GdiObjectPair_Release(struct GdiObjectPair *pair);
#undef DDraw_ClearBuffers
uint32_t DDraw_ClearBuffers(void);
#undef DDraw_ColorFillBack
uint32_t DDraw_ColorFillBack(void);
#undef CMainFrame_4088a0
AM_THISCALL uint32_t CMainFrame_4088a0(struct CMainFrame *self);
#undef Obj416430_UpdateAngle_417eb0
AM_FASTCALL void Obj416430_UpdateAngle_417eb0(struct Vehicle *obj, int32_t delta);
#undef Army_SumItemField68WhereField70AtLeast2
AM_THISCALL int32_t Army_SumItemField68WhereField70AtLeast2(int32_t index);
#undef Ai_ReadLinesAndDispatchTokenHandlers
uint32_t Ai_ReadLinesAndDispatchTokenHandlers(void);
#undef Gfx_UnlockSurface4e2e5c
uint32_t Gfx_UnlockSurface4e2e5c(void);
#undef Obj_Call427f60WithCode51IfB8GreaterThanB4Else4
AM_THISCALL uint32_t Obj_Call427f60WithCode51IfB8GreaterThanB4Else4(int32_t arg_1);
#undef ArmyItem_AllocObjE4AtField68
AM_FASTCALL uint32_t ArmyItem_AllocObjE4AtField68(struct Projectile *rec, uint32_t army_index, uint32_t unused);
#undef Rec435220_AdvanceByDeltaMsAndCollide_435e20
uint32_t Rec435220_AdvanceByDeltaMsAndCollide_435e20(void);
#undef CheckGridHits_4367c0
AM_FASTCALL uint32_t CheckGridHits_4367c0(int16_t *arg_1, int32_t arg_2);
#undef List691968_AllocAndLinkNodeForObj
AM_FASTCALL uint32_t List691968_AllocAndLinkNodeForObj(int32_t army_idx, uint32_t kind, struct Node691968Owner *owner, uint32_t flags);
#undef Objects_LoadEntry
AM_THISCALL struct Image *Objects_LoadEntry(int32_t index);
#undef Map_AddCellToList
AM_FASTCALL uint32_t Map_AddCellToList(int32_t cell, int32_t *list);
#undef Obj45cc50_AppendChild_45d2b0
AM_FASTCALL uint32_t Obj45cc50_AppendChild_45d2b0(struct Obj45cc50 *arg_1, struct Obj6a5050 *arg_2);
#undef Obj_LoadImageByNameOrResourceId
AM_FASTCALL uint32_t Obj_LoadImageByNameOrResourceId(struct Obj45cc50 *obj, char *name);
#undef ObjHead_4625f0
AM_THISCALL uint32_t ObjHead_4625f0(const struct ObjHead *obj, uint32_t min_pos, uint32_t max_pos);
#undef File_OpenAndReadFirstBlock_468a90
AM_THISCALL uint32_t File_OpenAndReadFirstBlock_468a90(uint32_t arg_1);
#undef Timer_FindEntryByMmEventId
AM_THISCALL int32_t Timer_FindEntryByMmEventId(int32_t arg_1);
struct Obj45cc50;
struct EventNameCount;
struct IDirectDrawSurface;
struct ObjectMsg;
struct TargetNode;
struct Vehicle;
struct Weapon;
struct Obj4490d0;
struct NodePool;
struct SmackMovie;
struct Obj6a5050;
struct ObjE4;
struct ObjE4Image;
struct ObjHead;
struct PoolNode;
struct EventNameEntry;
struct SlotPoolEntry;
struct tagPOINTS;
struct tagSIZE;
#undef Viewport_GetOriginAndSize_40dda0
uint64_t Viewport_GetOriginAndSize_40dda0(void);
#undef ObjE4_4142d0
AM_THISCALL void ObjE4_4142d0(struct ObjE4 *obj);
#undef Army_InitAllSlots_4199e0
uint32_t Army_InitAllSlots_4199e0(void);
#undef Rects505348_Init_4238c0
void Rects505348_Init_4238c0(void);
#undef CreateObject
AM_FASTCALL int32_t CreateObject(int32_t arg_1, int32_t arg_2, struct ObjE4 *obj, uint32_t grid_type);
#undef ObjE4_42d530
AM_FASTCALL void ObjE4_42d530(struct ObjE4 *obj, int32_t grid_type, struct ObjE4Image *img);
#undef Obj_Call427f60WithCode3_4306c0
AM_FASTCALL uint32_t Obj_Call427f60WithCode3_4306c0(void *self);
#undef Obj_SetField0x100Minus2DispatchEvent_430970
AM_THISCALL uint32_t Obj_SetField0x100Minus2DispatchEvent_430970(struct Vehicle *self);
#undef ScaledSqOverApproxDist_43ad20
AM_FASTCALL uint32_t ScaledSqOverApproxDist_43ad20(int32_t army_idx, struct TargetNode *target, uint32_t origin_pos);
#undef Obj_CheckDistanceBandThenTraceLine
AM_FASTCALL int32_t Obj_CheckDistanceBandThenTraceLine(struct Weapon *weapon, struct ObjHead *shooter, uint32_t target_cell);
#undef Point16_AddScaledUnitVector64
AM_FASTCALL uint32_t Point16_AddScaledUnitVector64(int32_t arg_1, int32_t arg_2, uint32_t arg_3);
#undef LoadObjects_Cursors
void LoadObjects_Cursors(void);
#undef DDraw_LoadSurfaceFromFile
AM_FASTCALL struct IDirectDrawSurface *DDraw_LoadSurfaceFromFile(void *file, uint32_t size, int32_t width, int32_t height);
#undef DeployUnit_Init
AM_THISCALL void DeployUnit_Init(struct Obj4490d0 *obj);
#undef NetMsg_RecvType1_44b4e0
AM_THISCALL uint32_t NetMsg_RecvType1_44b4e0(struct ObjectMsg *msg);
#undef Text_DrawWrappedString
AM_FASTCALL int32_t Text_DrawWrappedString(struct IDirectDrawSurface *surface, int32_t x, int32_t y, const char *text, uint32_t font_index, const struct tagSIZE *bounds, uint32_t colour);
#undef Pool698d88_RemoveEntry
AM_THISCALL int32_t Pool698d88_RemoveEntry(struct SlotPoolEntry *entry);
#undef Scar_Init
void Scar_Init(void);
#undef RecType4_Update
AM_FASTCALL int32_t RecType4_Update(uint32_t index, struct PoolNode *effect, struct NodePool *owner);
#undef ParseTokens
AM_FASTCALL int32_t ParseTokens(const char *src, char *tokens, int32_t max_tokens);
#undef EventName_FindOrAdd
AM_FASTCALL int32_t EventName_FindOrAdd(struct EventNameEntry *table, struct EventNameCount *count, const char *name);
#undef Obj_IsPointInsideBounds_45d780
AM_FASTCALL uint32_t Obj_IsPointInsideBounds_45d780(const struct Obj45cc50 *arg_1, const struct tagPOINTS *arg_2);
#undef Obj_IsPointInsideBounds_45ed90
AM_FASTCALL uint32_t Obj_IsPointInsideBounds_45ed90(struct Obj6a5050 *obj, const struct tagPOINTS *point);
#undef SmackVideo_SetVolume
AM_THISCALL void SmackVideo_SetVolume(struct SmackMovie *self, uint32_t volume);
struct ArmyItem;
struct Obj6a5944;
struct BitmapInfo256;
struct CMainFrame;
struct CellGrid;
struct Image;
struct Vehicle;
struct Obj42ff20;
struct PathFollower;
struct ActionState;
struct Trooper;
struct Obj4490d0;
struct NodePool;
struct StateAnimator;
struct Obj4678c0;
struct MapView;
struct Obj6a5050;
struct ObjE4;
struct DibImage;
struct NamedBitmapRecord;
struct PoolNode;
struct MapObject;
struct tagPOINTS;
struct tagRECT;
#undef MainFrame_CenterWindowAndCursor
AM_THISCALL struct tagRECT *MainFrame_CenterWindowAndCursor(struct CMainFrame *self, struct tagRECT *out_rect);
#undef ObjE4_40e4e0
AM_FASTCALL uint32_t ObjE4_40e4e0(struct ObjE4 *obj, int32_t flag, int32_t a, int32_t b);
#undef Obj_CheckKindValueAtLeast_40e600
AM_FASTCALL uint32_t Obj_CheckKindValueAtLeast_40e600(struct Obj42ff20 *obj, int16_t height);
#undef NamedBitmapTable4e3b38_FindOrLoad
AM_FASTCALL int32_t NamedBitmapTable4e3b38_FindOrLoad(const char *name, struct DibImage **out_bitmap, uint32_t flags, struct NamedBitmapRecord **out_rec);
#undef Obj413050_Draw
AM_FASTCALL void Obj413050_Draw(struct Image *obj, int32_t x, int32_t y);
#undef Obj416430_UpdatePosition_4176f0
AM_THISCALL void Obj416430_UpdatePosition_4176f0(struct Vehicle *obj);
#undef Obj416430_EnterState2AndClearArmyLinks_4185f0
AM_THISCALL uint32_t Obj416430_EnterState2AndClearArmyLinks_4185f0(struct Vehicle *self);
#undef List4fe4c0_AdvanceToNextEntry
uint32_t List4fe4c0_AdvanceToNextEntry(void);
#undef Army_ResetField0x0ec_429640
AM_FASTCALL uint32_t Army_ResetField0x0ec_429640(uint32_t army_index, int32_t force_update);
#undef Map_UpdateCellNeighbors_42bb10
void Map_UpdateCellNeighbors_42bb10(void);
#undef Grid_FindOverlapsInRect_42fd40
AM_FASTCALL struct Obj42ff20 *Grid_FindOverlapsInRect_42fd40(const struct tagRECT *rect, struct CellGrid *grid, struct Obj42ff20 *head);
#undef Obj_Dispatch44f080_Type4_IfArgsMatch
AM_FASTCALL uint32_t Obj_Dispatch44f080_Type4_IfArgsMatch(void *arg_1, int32_t arg_2, int32_t arg_3, int32_t arg_4);
#undef ObjE4_CollectHitsAtPoint_435a10
AM_FASTCALL uint32_t ObjE4_CollectHitsAtPoint_435a10(struct tagPOINTS *point, struct Obj42ff20 **hit);
#undef ArmyItem_4373c0
AM_THISCALL void ArmyItem_4373c0(struct ArmyItem *item);
#undef Obj4377c0_ResetOrGetWaypoint_4377c0
AM_FASTCALL uint32_t Obj4377c0_ResetOrGetWaypoint_4377c0(struct PathFollower *path, uint32_t flags, uint32_t target, uint32_t position, uint32_t unused);
#undef Obj_ComputeRandomizedHeadingAndSendMsgType2_4382f0
AM_FASTCALL uint32_t Obj_ComputeRandomizedHeadingAndSendMsgType2_4382f0(struct MapObject *self, struct MapObject *target);
#undef Obj691960_UpdateEntryFlags_439080
AM_THISCALL uint32_t Obj691960_UpdateEntryFlags_439080(struct MapView *collection);
#undef Obj43b480_ComputeAndStorePos_439fa0
AM_FASTCALL uint32_t Obj43b480_ComputeAndStorePos_439fa0(int32_t action, int32_t alternate, uint32_t direction, int32_t flag, struct ActionState *obj);
#undef Obj43b480_UpdateMode_43bb30
AM_THISCALL void Obj43b480_UpdateMode_43bb30(struct Trooper *unit);
#undef Obj43b480_ForEachNearVehicle_43be10
AM_THISCALL uint32_t Obj43b480_ForEachNearVehicle_43be10(struct Trooper *unit);
#undef Unit_PlayRandomSoundAndSendMsg
AM_THISCALL uint32_t Unit_PlayRandomSoundAndSendMsg(struct Trooper *unit);
#undef PrevDirPos_43dba0
AM_FASTCALL uint32_t PrevDirPos_43dba0(struct Trooper *unit, int32_t arg_2);
#undef Obj696eac_AddWrappedText
AM_FASTCALL uint32_t Obj696eac_AddWrappedText(char *text, uint32_t value);
#undef Bitmap_ReadFromFile
AM_FASTCALL int32_t Bitmap_ReadFromFile(uint32_t file, struct BitmapInfo256 *info);
#undef SetPointAndCell_446530
AM_FASTCALL uint32_t SetPointAndCell_446530(struct Obj4490d0 *obj, uint32_t a2, uint32_t a3);
#undef Obj4490d0_ScaleAndClamp_448720
AM_FASTCALL void Obj4490d0_ScaleAndClamp_448720(struct Obj4490d0 *obj, int32_t a2);
#undef PoolNode_UpdateTimed_44e370
AM_FASTCALL int32_t PoolNode_UpdateTimed_44e370(uint32_t index, struct PoolNode *effect, struct NodePool *owner);
#undef TimedEventList699268_Schedule
AM_FASTCALL int32_t TimedEventList699268_Schedule(int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5);
#undef TreeView_InsertItem
AM_FASTCALL uint32_t TreeView_InsertItem(void *hwnd, uint32_t a2, uint32_t a3, int32_t a4);
#undef Script_ParseArmyType
AM_THISCALL uint32_t Script_ParseArmyType(const char *name);
#undef EventAction_RunMatchingRowEntries_4589d0
AM_FASTCALL uint32_t EventAction_RunMatchingRowEntries_4589d0(struct StateAnimator *self, int32_t event, int32_t qualifier);
#undef Obj45e200_ReleaseImagesAndFree
AM_THISCALL uint32_t Obj45e200_ReleaseImagesAndFree(struct Obj6a5050 *object);
#undef Arr6a5058_RemoveItem
AM_THISCALL uint32_t Arr6a5058_RemoveItem(struct Obj6a5050 *object);
#undef DispatchEvent_4622d0
AM_FASTCALL void DispatchEvent_4622d0(int32_t kind, uint32_t id, uint32_t arg);
#undef Obj6a5944_CallStateHandler
AM_THISCALL uint32_t Obj6a5944_CallStateHandler(int32_t arg_1);
#undef Obj_SetImageNameAndLoad_4628c0
AM_FASTCALL uint32_t Obj_SetImageNameAndLoad_4628c0(struct Obj6a5944 *ctx, char *name);
#undef Lobby_UpdateSlotObjectStates
AM_THISCALL uint32_t Lobby_UpdateSlotObjectStates(struct Obj6a5944 *context);
#undef Lobby_ValidateMap
AM_THISCALL int32_t Lobby_ValidateMap(struct Obj4678c0 *result);
#undef ArmyItem_CellCenterNearProjectedPos_41f130
AM_THISCALL uint32_t ArmyItem_CellCenterNearProjectedPos_41f130(uint32_t arg_1);
struct ObjE4;
#undef Obj_SetReturnSeqQuotient_414660
AM_FASTCALL uint32_t Obj_SetReturnSeqQuotient_414660(struct ObjE4 *obj, int32_t frame);
#undef Game_SetState3_StartDelay500
uint32_t Game_SetState3_StartDelay500(void);
struct CSpriteCatalog;
struct Image;
struct Trooper;
struct Obj4490d0;
struct SightedObject;
struct ObjHead;
struct DibImage;
#undef CSpriteCatalog_428900
AM_THISCALL void CSpriteCatalog_428900(struct CSpriteCatalog *arg_1);
#undef Viewport_ScrollRedraw_42e4b0
void Viewport_ScrollRedraw_42e4b0(void);
#undef Image_Draw
AM_FASTCALL void Image_Draw(struct Image *image, int32_t x, int32_t y, struct tagRECT *clip);
#undef Grids_FindOverlapsInRectAllThree_42ff20
AM_THISCALL uint32_t Grids_FindOverlapsInRectAllThree_42ff20(uint32_t arg_1);
#undef Obj_Dispatch44f080_Type3
AM_THISCALL uint32_t Obj_Dispatch44f080_Type3(struct SightedObject *self);
#undef Rec435220_SetPosAndPlaySound_4366e0
AM_FASTCALL uint32_t Rec435220_SetPosAndPlaySound_4366e0(struct Obj4490d0 *arg_1, uint16_t arg_2, uint16_t arg_3, int16_t arg_4, int32_t arg_5);
#undef Obj43b480_SetAngleToTargetAndMode_43d0d0
AM_FASTCALL uint32_t Obj43b480_SetAngleToTargetAndMode_43d0d0(struct Trooper *unit, struct ObjHead *target, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6);
#undef Obj43b480_SetModeAndPosFromCellCenter_43d2b0
AM_FASTCALL uint32_t Obj43b480_SetModeAndPosFromCellCenter_43d2b0(struct Trooper *unit, uint32_t cell);
#undef Map_AddCellsToListOrCell_43d410
AM_THISCALL int32_t Map_AddCellsToListOrCell_43d410(struct Trooper *unit);
#undef Obj43b480_UpdatePathThenSetModeAndPos_43d900
AM_THISCALL void Obj43b480_UpdatePathThenSetModeAndPos_43d900(struct Trooper *unit, uint32_t target);
#undef Obj43b480_SetHeadingTowardPoint_43dfd0
AM_FASTCALL uint32_t Obj43b480_SetHeadingTowardPoint_43dfd0(struct Trooper *unit, uint32_t unused_edx, uint32_t target, const int16_t *origin);
#undef Bitmap_LoadByName
AM_FASTCALL int32_t Bitmap_LoadByName(const char *name, struct DibImage *output);
struct ArmyItem;
struct Obj6a5944;
struct Trooper;
struct Weapon;
struct Obj4490d0;
struct SightedObject;
struct NodePool;
struct NetConnection;
struct Dashboard;
struct Obj6a5050;
struct ObjHead;
struct AiKeyEntry;
struct Rec462e70;
struct SoundVoice;
#undef ObjHead_40bd90
AM_THISCALL int32_t ObjHead_40bd90(struct ObjHead *obj);
#undef DeployUnit_41ae60
AM_FASTCALL uint32_t DeployUnit_41ae60(struct ArmyItem *item, int16_t arg2, uint32_t position, uint32_t arg4, int32_t arg5);
#undef Tables4ff2c4_4feaf8_FindRecordByKey
AM_FASTCALL struct AiKeyEntry *Tables4ff2c4_4feaf8_FindRecordByKey(int32_t arg_1, int32_t arg_2, int32_t arg_3);
#undef Obj4b4188_StoreSlotAndSendPacket_425630
AM_THISCALL void Obj4b4188_StoreSlotAndSendPacket_425630(uint32_t arg_1);
#undef Net_SendTracked
AM_THISCALL uint32_t Net_SendTracked(struct NetConnection *arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5);
#undef Net_RemovePlayer
AM_THISCALL uint32_t Net_RemovePlayer(int32_t id);
#undef ArmyItem_43c0b0
AM_THISCALL void ArmyItem_43c0b0(struct ArmyItem *arg_1);
#undef Map_CellNearListedEntryOrVehicleBlocked_43d430
AM_THISCALL uint32_t Map_CellNearListedEntryOrVehicleBlocked_43d430(uint32_t cell);
#undef Obj43b480_SetModeAndPos_43ddc0
AM_FASTCALL void Obj43b480_SetModeAndPos_43ddc0(struct Trooper *arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef Obj696eac_ActivateRegionAtPoint
AM_FASTCALL void Obj696eac_ActivateRegionAtPoint(struct Dashboard *obj, const struct tagPOINT *point, uint32_t arg3);
#undef Game_SetFlagsAndSendPacket_441ef0
void Game_SetFlagsAndSendPacket_441ef0(void);
#undef File_ReadChecked
AM_FASTCALL uint32_t File_ReadChecked(uint32_t arg_1, uint32_t arg_2, uint32_t arg_3, uint32_t arg_4, uint32_t arg_5, uint32_t arg_6);
#undef Obj_FireWeaponDispatch_445c70
AM_FASTCALL void Obj_FireWeaponDispatch_445c70(int32_t army, struct Weapon *obj, const struct tagPOINTS *point, int32_t arg4, uint32_t arg5, int32_t arg6, uint32_t arg7, uint32_t id);
#undef Value_IsNotOneOf_1_3_7_8_10
AM_THISCALL uint32_t Value_IsNotOneOf_1_3_7_8_10(struct Weapon *obj);
#undef Obj4490d0_UnlinkAndPlaceAtNearbyCell
AM_THISCALL void Obj4490d0_UnlinkAndPlaceAtNearbyCell(struct Obj4490d0 *obj);
#undef Obj_RecordSightingByArmy
AM_FASTCALL void Obj_RecordSightingByArmy(struct Obj4490d0 *source, struct SightedObject *target);
#undef RecArray_UpdateAllByType
AM_THISCALL void RecArray_UpdateAllByType(struct NodePool *arg_1);
#undef Event_Bucket_AddEntry_44ede0
AM_FASTCALL void Event_Bucket_AddEntry_44ede0(int32_t arg_1, int32_t arg_2, uint32_t arg_3, uint32_t arg_4);
#undef Event_InvokeRegisteredCallbacks
AM_FASTCALL void Event_InvokeRegisteredCallbacks(int32_t category, int32_t id, uint32_t arg3, uint32_t arg4, int32_t skip);
#undef Table69a540_ContainsString
AM_THISCALL uint32_t Table69a540_ContainsString(const char *arg_1);
#undef Event_ParseSpecialName
AM_FASTCALL int32_t Event_ParseSpecialName(char *arg_1, int32_t *arg_2, int32_t *arg_3);
#undef Cheat_ProcessKey
AM_FASTCALL uint32_t Cheat_ProcessKey(uint32_t arg_1, int32_t arg_2);
#undef Obj6a5944_SetChildFromRec_45da00
AM_FASTCALL void Obj6a5944_SetChildFromRec_45da00(struct Obj6a5050 *arg_1, int32_t arg_2);
#undef Slot6a5458_SetArray14Entry_45e950
AM_FASTCALL uint32_t Slot6a5458_SetArray14Entry_45e950(struct Obj6a5050 *arg_1, int32_t arg_2, uint32_t arg_3);
#undef Obj6a5944_CreateChildrenFromDescriptor
AM_FASTCALL void Obj6a5944_CreateChildrenFromDescriptor(struct Obj6a5944 *context, const struct Rec462e70 *desc);
#undef Input_SetAllBindingRowTexts
AM_FASTCALL uint32_t Input_SetAllBindingRowTexts(struct Obj6a5944 *context, uint32_t mode, int32_t move);
#undef Audio_StartOrStopSwitch_4688a0
AM_THISCALL void Audio_StartOrStopSwitch_4688a0(int32_t arg_1);
#undef Voice_ReadFileIntoBufferPadSilence
AM_FASTCALL uint32_t Voice_ReadFileIntoBufferPadSilence(struct SoundVoice *arg_1, void *arg_2, uint32_t arg_3, uint32_t arg_4);
struct PoolNode; struct ObjSlot; struct SoundVoice; struct SoundRecord; struct Obj42ff20; struct ObjectAnimation; struct Rec4e322c; struct ObjE4Frame;
#undef Army_FreeAndClear
AM_FASTCALL void Army_FreeAndClear(int32_t arg_1, int32_t arg_2);
#undef SelectTextKey_420ef0
AM_FASTCALL int32_t SelectTextKey_420ef0(int32_t arg1, int32_t use_config);
#undef Rec4e30ec_ApplyDamageToSelectorGroup_432100
AM_THISCALL void Rec4e30ec_ApplyDamageToSelectorGroup_432100(struct MapObject *rec);
#undef ObjList_Dispatch3ArgsToAllExcept
AM_FASTCALL void ObjList_Dispatch3ArgsToAllExcept(int16_t arg_1, int16_t arg_2, const int16_t *arg_3, int32_t arg_4, int32_t arg_5, struct Obj42ff20 *arg_6, uint32_t arg_7, uint32_t arg_8);
#undef Obj_PlaySound_434be0
AM_FASTCALL int32_t Obj_PlaySound_434be0(uint32_t x, uint32_t y, uint32_t sequence, uint32_t arg4, uint32_t arg5, int32_t arg6, uint32_t arg7, int32_t arg8, int32_t arg9, uint32_t arg10, int32_t sound);
#undef ArmyItem_43baf0
AM_THISCALL void ArmyItem_43baf0(struct ArmyItem *arg_1);
#undef Obj_StoreFireRangeAndAngleToTarget_43c280
AM_FASTCALL void Obj_StoreFireRangeAndAngleToTarget_43c280(struct Trooper *arg_1, uint32_t arg_2);
#undef Obj43b480_GetPosWithFrameOffset_43c300
AM_THISCALL uint32_t Obj43b480_GetPosWithFrameOffset_43c300(struct Trooper *unit);
#undef Obj43b480_UpdatePosition_43d310
AM_FASTCALL void Obj43b480_UpdatePosition_43d310(struct Trooper *arg_1, struct ObjHead *arg_2);
#undef Obj43b480_Remove_43d5a0
AM_THISCALL void Obj43b480_Remove_43d5a0(struct Trooper *arg_1);
#undef Obj43b480_Cell_43d7a0
AM_THISCALL uint32_t Obj43b480_Cell_43d7a0(struct Trooper *arg_1, uint32_t arg_2);
#undef Point_CellCornerTowardPoint_43dcc0
AM_STDCALL uint32_t Point_CellCornerTowardPoint_43dcc0(uint32_t arg_1, uint32_t arg_2);
#undef Table4b89b0_AnyEntryPasses
AM_THISCALL uint32_t Table4b89b0_AnyEntryPasses(struct Trooper *arg_1);
#undef RemapOverlayRect_43e1e0
AM_THISCALL void RemapOverlayRect_43e1e0(struct Trooper *unit);
#undef Anim_TriangleWavePercent
uint32_t Anim_TriangleWavePercent(void);
#undef MousePoint_ClampDelta_43f270
AM_FASTCALL void MousePoint_ClampDelta_43f270(int16_t arg_1, int16_t arg_2);
#undef GetFireRangeAndAngle_445fe0
AM_FASTCALL uint64_t GetFireRangeAndAngle_445fe0(struct Weapon *arg_1, void *arg_2, int32_t arg_3, struct ObjHead *arg_4);
#undef ArmySub124_SyncField68From6cOrClearField70_447940
void ArmySub124_SyncField68From6cOrClearField70_447940(void);
#undef Obj4490d0_ApplyRecordAndSend_4495c0
AM_FASTCALL void Obj4490d0_ApplyRecordAndSend_4495c0(struct Obj4490d0 *arg_1, struct MapObject *arg_2, int32_t arg_3);
#undef Army_SendMsgType0x19ForSlot_4496b0
AM_FASTCALL uint32_t Army_SendMsgType0x19ForSlot_4496b0(struct Obj4490d0 *arg_1, int32_t arg_2, uint32_t arg_3);
#undef ObjHead_449e90
AM_THISCALL uint32_t ObjHead_449e90(struct ObjHead *arg_1);
#undef ObjHead_44af10
AM_FASTCALL uint32_t ObjHead_44af10(struct ObjHead *arg_1, uint32_t arg_2);
#undef Rect_AppendRandomizedOctant_44d280
AM_FASTCALL void Rect_AppendRandomizedOctant_44d280(void *arg_1, int32_t arg_2, uint32_t arg_3);
#undef RecArray698d70_AddType2Rec
AM_FASTCALL void RecArray698d70_AddType2Rec(uint32_t x, uint32_t y, int32_t direction, int32_t slot_kind, uint32_t arg5);
#undef RecType2_Update
AM_FASTCALL int32_t RecType2_Update(uint32_t arg_1, struct PoolNode *arg_2, void *arg_3);
#undef Game_HandleEscapeKey
uint32_t Game_HandleEscapeKey(void);
#undef Timer_StartEventTimeSetEvent
AM_THISCALL uint32_t Timer_StartEventTimeSetEvent(int32_t arg_1);
#undef ValidateEventName
AM_THISCALL uint32_t ValidateEventName(void *arg_1);
struct NetConnection;
AM_THISCALL uint32_t CheckRegValue(struct NetConnection *obj, uint32_t a, uint32_t b, uint32_t c);
AM_THISCALL uint32_t RegSetValueExA_Succeeded_427860(struct NetConnection *obj, uint32_t a, uint32_t b, uint32_t c);

AM_FASTCALL void NullState_Enter(int prev_state);
AM_FASTCALL void NullState_Leave(int next_state);
AM_THISCALL int NullState_Handler0c(struct Game *game);
void NullState_Frame(void);
AM_THISCALL void NullState_Handler14(struct Game *game);
AM_FASTCALL void InitState_Enter(int prev_state);
AM_FASTCALL void InitState_Leave(int next_state);
AM_THISCALL int InitState_Handler0c(struct Game *game);
void InitState_Frame(void);
AM_THISCALL void InitState_Handler14(struct Game *game);
AM_FASTCALL void InitPlayState_Enter(int prev_state);
AM_FASTCALL void InitPlayState_Leave(int next_state);
AM_THISCALL int InitPlayState_Handler0c(struct Game *game);
void InitPlayState_Frame(void);
AM_THISCALL void InitPlayState_Handler14(struct Game *game);
AM_FASTCALL void PlayState_Enter(int prev_state);
AM_FASTCALL void PlayState_Leave(int next_state);
AM_THISCALL int PlayState_Handler0c(struct Game *game);
void PlayState_Frame(void);
AM_THISCALL void PlayState_Input(struct Game *game);

struct tagRECT;
AM_THISCALL void Tiles_DrawVisible(const struct tagRECT *bounds);

#endif
