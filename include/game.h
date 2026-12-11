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
    AM_METHODS(Obj4678c0)
};
AM_FIELD_AT(struct Obj4678c0, map_name, 8);
AM_STATIC_ASSERT(sizeof(struct Obj4678c0) == 0x4a, "0x4678d7 and 0x4678de clear 0x4a bytes");

struct Game {
    int state;
    int prev_state;
    uint32_t flags;
    int (Game::*handler_0c)(void);
    void (*frame_handler)(void);
    void (Game::*handler_14)(void);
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
    AM_METHODS(Game)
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
    AM_METHODS(Dlg108)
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
    AM_METHODS(ListBoxDialog)
};
AM_FIELD_AT(struct ListBoxDialog, button_id, 0x5c);
AM_FIELD_AT(struct ListBoxDialog, selected_index, 0x60);
AM_FIELD_AT(struct ListBoxDialog, field_0x064, 0x64);

struct ConnectionDlg {
    uint8_t unknown_0x000[0x5c];
    uint32_t list_index;
    AM_METHODS(ConnectionDlg)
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
    AM_METHODS(Obj450880)
};
AM_FIELD_AT(struct Obj450880, selected_index, 0x60);

struct GameStateHandlers {
    void (AM_FASTCALL *enter)(int prev_state);
    void (AM_FASTCALL *leave)(int next_state);
    int (Game::*handler_0c)(void);
    void (*frame_handler)(void);
    void (Game::*handler_14)(void);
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

struct Obj6a5050;

struct ArmyItem; struct Obj4490d0;

struct tagRECT;

struct HDC__;

struct CMainFrame;

struct ActionState;

struct AiDefaultRecord; struct AiDefaultSubRecord;

struct AiDefaultLeafRecord;

struct ArmyItem;

struct ObjE4;

struct Army; struct ArmyItem; struct Trooper; struct HDC__;

struct CMainFrame; struct KeyDispatchEntry;

struct Mask16;

struct Vehicle;

struct Mask16;

struct TargetNode;

struct ObjE4; struct Image; struct CMainFrame; struct tagRECT;

struct Msg425330;

struct Display;

void Keyword_VEHICLE_DANGER(void); void Keyword_VEHICLE_STANDOFF(void); void Keyword_TROOPER_SLIDE_RATE(void); void Keyword_DEFENSE_RADIUS(void);
void Keyword_ATTACK_RADIUS(void); void Keyword_FOLLOW_RADIUS(void); void Keyword_FOLLOW_ENGAGED_RADIUS(void); void Keyword_PARACOUNT(void);
struct HDC__; struct tagSIZE;

struct Weapon;

struct IDirectSoundBuffer;

struct CellMask810; struct Mask16; struct CMainFrame;

struct GlyphHeader {
    uint16_t width;
    uint16_t height;
};

struct GlyphOffsetTable {
    uint16_t glyph_offsets[96];
};

struct tagRECT;

struct App;

struct CSpriteCatalog;

struct CSpriteSequence;

struct Obj4490d0;

struct ObjHead;

struct Weapon;

struct MapObject;

#define TileGrid_GetCellValuePlusMaxObjValueAtPoint ((int32_t (ObjUntyped::*)(void))0x435dc0)

struct IndexLinkNode;

struct Image;

struct GdiObjectPair;

struct ObjHead;

struct ActionState;

struct ObjE4;

typedef uint32_t (ObjUntyped::*CellCallback44a5e0)(void);
typedef uint32_t (ObjUntyped::*CellCallback44aca0)(void);

struct Dlg108;

struct Game;
struct Obj4490d0;
struct Obj6a5944;

struct Display;

struct tagPOINTS;

struct Vehicle;

struct MapView;
struct Obj6a5050;

struct MapView;
struct Obj6a5050;

struct Obj6a5944;

struct MapView;

struct Obj4b4188;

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

struct Fn43a950Object;
struct Obj46c390;
struct Obj6a5944;
struct Pair434450;

struct TargetNode;

struct ArmyItem;
struct Image;

struct ArmyItem;
struct NetConnection;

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

struct Obj450880;
struct Point16;

struct CSpriteSequence;
struct Obj45cc50;

struct ArmyItem;
struct ObjE4;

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

struct Image;
struct Trooper;
struct MapView;
struct DibImage;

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

struct _iobuf;
struct tWAVEFORMATEX;
#undef CheckFmtChunk
uint32_t AM_FASTCALL CheckFmtChunk(struct _iobuf *fp, uint32_t offset, struct tWAVEFORMATEX *out);

struct CMainFrame;
struct CSpriteSequenceMember;
struct DriveManager;
struct Image;
struct ObjE4SeqTable;

struct App;

struct Trooper;
struct Obj4490d0;
struct CompoundEvent;
struct NetConnection;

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

struct CMainFrame;
struct NodePool;
struct PoolNode;
struct tagPOINTS;
struct tagRECT;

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

struct Trooper;
struct Obj4490d0;

struct Obj45cc50;
struct CMainFrame;
struct GdiObjectPair;
struct Node691968Owner;
struct Image;
struct Vehicle;
struct Obj6a5050;
struct ObjHead;
struct Projectile;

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

struct ObjE4;

struct CSpriteCatalog;
struct Image;
struct Trooper;
struct Obj4490d0;
struct SightedObject;
struct ObjHead;
struct DibImage;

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

struct PoolNode; struct ObjSlot; struct SoundVoice; struct SoundRecord; struct Obj42ff20; struct ObjectAnimation; struct Rec4e322c; struct ObjE4Frame;

struct NetConnection;

struct tagRECT;

#endif
