#ifndef AM_GAME_H
#define AM_GAME_H

#include "am.h"
#include "mfc.h"

struct PathLine {
    int32_t count;
    uint32_t cells[0];
};
AM_FIELD_AT(struct PathLine, cells, 4);

struct ScriptToken {
    char text[32];
};
AM_STATIC_ASSERT(sizeof(struct ScriptToken) == 0x20, "script token stride");

struct ScriptAction {
    int32_t trigger_id;
    int32_t trigger_type;
    int32_t trigger_delay;
    int32_t action_code;
    int32_t item_id;
    int32_t behavior;
    int32_t atmode_behavior;
    int32_t target_item_id;
    uint16_t position_x;
    uint16_t position_y;
    int32_t action_operand;
    int32_t weapon_slot;
    uint32_t weapon_type;
    uint8_t byte_operand;
    uint8_t unknown_0x31[3];
    int32_t action_reference;
    int32_t arrival_event_type;
    uint32_t message_table_dword;
    uint8_t message_operation;
    uint8_t unknown_0x41[3];
};
AM_STATIC_ASSERT(sizeof(struct ScriptAction) == 0x44, "0x454a88 clears 17 dwords");

struct MapPreview {
    uint8_t unknown_0x000[8];
    char bitmap_name[0x42];
    AM_METHODS(MapPreview)
};
AM_FIELD_AT(struct MapPreview, bitmap_name, 8);
AM_STATIC_ASSERT(sizeof(struct MapPreview) == 0x4a, "0x4678d7 and 0x4678de clear 0x4a bytes");

struct Game {
    int state;
    int previous_state;
    uint32_t flags;
    int (Game::*handler_0c)(void);
    void (*frame_handler)(void);
    void (Game::*handler_14)(void);
    int restore_on_activate;
    int entering_play;
    int state_context;
    int music_enabled;
    int voice_enabled;
    int sfx_enabled;
    int map_loaded;
    int input_delay;
    int substate;
    int previous_substate;
    uint32_t last_tick_ms;
    uint32_t simulation_time_ms;
    uint32_t play_time_ms;
    uint32_t frame_delta_ms;
    int countdown_ms;
    CString map_filename;
    int map_header_checksum;
    CString rule_filename;
    int rule_checksum;
    int expected_rule_checksum;
    int network_role;
    int campaign_id;
    int scenario_id;
    int mission_id;
    int mission_selected;
    int army_slot_index;
    int boot_camp_active;
    int has_capture_game_entry;
    int draw_unoccupied_slot_icons;
    int low_memory;
    int use_small_movie;
    int running_from_cdrom;
    void (*on_input_delay_done)(void);
    AM_METHODS(Game)
};

AM_FIELD_AT(struct Game, state, 0x0);
AM_FIELD_AT(struct Game, previous_state, 0x4);
AM_FIELD_AT(struct Game, flags, 0x8);
AM_FIELD_AT(struct Game, handler_0c, 0xc);
AM_FIELD_AT(struct Game, frame_handler, 0x10);
AM_FIELD_AT(struct Game, handler_14, 0x14);
AM_FIELD_AT(struct Game, entering_play, 0x1c);
AM_FIELD_AT(struct Game, input_delay, 0x34);
AM_FIELD_AT(struct Game, substate, 0x38);
AM_FIELD_AT(struct Game, previous_substate, 0x3c);
AM_FIELD_AT(struct Game, last_tick_ms, 0x40);
AM_FIELD_AT(struct Game, simulation_time_ms, 0x44);
AM_FIELD_AT(struct Game, play_time_ms, 0x48);
AM_FIELD_AT(struct Game, frame_delta_ms, 0x4c);
AM_FIELD_AT(struct Game, countdown_ms, 0x50);
AM_FIELD_AT(struct Game, map_filename, 0x54);
AM_FIELD_AT(struct Game, rule_filename, 0x5c);
AM_FIELD_AT(struct Game, expected_rule_checksum, 0x64);
AM_FIELD_AT(struct Game, on_input_delay_done, 0x98);
AM_STATIC_ASSERT(sizeof(struct Game) == 0x9c, "struct Game is 0x9c bytes");

struct DialogRes206 {
    void *vtable;
    uint8_t unknown_0x004[0x58];
    CString text;
};
AM_FIELD_AT(struct DialogRes206, vtable, 0x0);
AM_FIELD_AT(struct DialogRes206, text, 0x5c);

struct NetworkRoleDialog {
    uint8_t unknown_0x000[0x5c];
    int32_t network_role_choice;
    uint8_t unknown_0x060[0x08];
    AM_METHODS(NetworkRoleDialog)
};
AM_FIELD_AT(struct NetworkRoleDialog, network_role_choice, 0x5c);
AM_STATIC_ASSERT(sizeof(struct NetworkRoleDialog) == 0x68, "Dlg108 stack object size");

struct Dialog129 {
    uint8_t unknown_0x000[0x60];
};
AM_STATIC_ASSERT(sizeof(struct Dialog129) == 0x60, "Dlg129 stack object size");

struct AudioPreviewDialog {
    void *vtable;
    uint8_t unknown_0x004[0x58];
    uint32_t sound_category;
    uint32_t selected_index;
    uint32_t previous_selected_index;
    AM_METHODS(AudioPreviewDialog)
};
AM_FIELD_AT(struct AudioPreviewDialog, sound_category, 0x5c);
AM_FIELD_AT(struct AudioPreviewDialog, selected_index, 0x60);
AM_FIELD_AT(struct AudioPreviewDialog, previous_selected_index, 0x64);

struct ProviderDialog {
    uint8_t unknown_0x000[0x5c];
    uint32_t selected_index;
    AM_METHODS(ProviderDialog)
};
AM_FIELD_AT(struct ProviderDialog, selected_index, 0x5c);

struct ConnectionListItem {
    uint32_t guid_dword_0;
    uint32_t guid_second_word;
    uint32_t guid_third_word;
    uint32_t guid_fourth_word;
    void *address_data;
    uint32_t address_size;
};
AM_FIELD_AT(struct ConnectionListItem, address_data, 0x10);
AM_FIELD_AT(struct ConnectionListItem, address_size, 0x14);

struct ListBoxWindow {
    uint8_t unknown_0x000[0x1c];
    void *window_handle;
};
AM_FIELD_AT(struct ListBoxWindow, window_handle, 0x1c);

struct AudioListDialog {
    uint8_t unknown_0x000[0x60];
    uint32_t selected_index;
    AM_METHODS(AudioListDialog)
};
AM_FIELD_AT(struct AudioListDialog, selected_index, 0x60);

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

#define g_game               (*(struct Game * *)am_addr_0x4b3f70)
#define g_game_state_handlers (&(*(struct GameStateHandlers *)am_addr_0x4b3f78))
#define g_stateNames   (&(*(const char * *)am_addr_0x4b40b8))
#define g_substateNames    (&(*(const char * *)am_addr_0x4b4138))

struct Control;

struct ArmyItem; struct Sarge;

struct tagRECT;

#define AUDIO_CATEGORY_SFX   1
#define AUDIO_CATEGORY_VOICE 4
#define AUDIO_CATEGORY_MUSIC 8

struct HDC__;

struct CMainFrame;

struct ActionState;

struct AiDefaultRecord; struct AiDefaultSubRecord;

struct AiDefaultLeafRecord;

struct ArmyItem;

struct Sprite;

struct Army; struct ArmyItem; struct Trooper; struct HDC__;

struct CMainFrame; struct KeyDispatchEntry;

struct FootprintMask;

struct Vehicle;

struct FootprintMask;

struct TargetNode;

struct Sprite; struct Image; struct CMainFrame; struct tagRECT;

struct Message425330;

struct DisplayMode;

void Keyword_VEHICLE_DANGER(void); void Keyword_VEHICLE_STANDOFF(void); void Keyword_TROOPER_SLIDE_RATE(void); void Keyword_DEFENSE_RADIUS(void);
void Keyword_ATTACK_RADIUS(void); void Keyword_FOLLOW_RADIUS(void); void Keyword_FOLLOW_ENGAGED_RADIUS(void); void Keyword_PARACOUNT(void);
struct HDC__; struct tagSIZE;

struct Weapon;

struct IDirectSoundBuffer;

struct CellMask; struct FootprintMask; struct CMainFrame;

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

struct Sarge;

struct ObjectHeader;

struct Weapon;

struct MapObject;

struct SpriteSlot;

struct Image;

struct PalettePair;

struct ObjectHeader;

struct ActionState;

struct Sprite;

typedef uint32_t (ObjUntyped::*CellCallback44a5e0)(void);
typedef uint32_t (ObjUntyped::*CellCallback44aca0)(void);

struct NetworkRoleDialog;

struct Game;
struct Sarge;
struct Screen;

struct DisplayMode;

struct tagPOINTS;

struct Vehicle;

struct MapView;
struct Control;

struct MapView;
struct Control;

struct Screen;

struct MapView;

struct Obj4b4188;

struct CSpriteCatalog;
struct FileStream;
struct ConvertedBitmap;
struct DriveManager;
struct NetConnection;
struct NetPlayerRecord;
struct Vehicle;
struct Control;
struct Sprite;
struct MusicChannel;

struct PotentialTargetScoreObject;
struct DamageableObject;
struct Screen;
struct PositionPair;

struct TargetNode;

struct ArmyItem;
struct Image;

struct ArmyItem;
struct NetConnection;

struct ArmyItem;
struct ConvertedBitmap;
struct Image;
struct TargetNode;
struct MapView;
struct Control;
struct Screen;
struct CSpriteCatalog;
struct Vehicle;
struct Obj4b4188;
struct DialogWindow;

struct AudioListDialog;
struct Point16;

struct CSpriteSequence;
struct Widget;

struct ArmyItem;
struct Sprite;

struct ArmyItem;
struct CellMask;
struct JoinDialog;
struct Entry46b0e0;
struct FootprintMask;
struct ObjectMessage;
struct Vehicle;
struct PathFollower;
struct Sarge;
struct AudioPreviewDialog;
struct ScriptAnimator;
struct ScreenTransition;
struct NetConnection;
struct ScenarioArmy;
struct DashboardEntry;
struct Control;
struct Bounds;
struct Sprite;
struct PathResult;
struct MapObject;
struct MusicChannel;
struct AiDefaultRecord;
struct NetPlayerRecord;
struct tagPOINTS;
struct tagRECT;

struct ArmyItem;
struct CMainFrame;
struct FileStream;
struct Game;
struct ObjectMessage;
struct Trooper;
struct Sarge;
struct EffectPool;
struct ProviderDialog;
struct Widget;
struct MoviePlayer;
struct MoviePaletteProvider;
struct NetConnection;
struct Dashboard;
struct SignedPoint;
struct Control;
struct Screen;
struct Sprite;
struct PositionPair;
struct Record404e70Rect;
struct NodeReference;
struct DrawBounds;
struct EffectSlot;
struct NetPlayerRecord;
struct tagPOINTS;
struct tagRECT;

struct Image;
struct Trooper;
struct MapView;
struct ConvertedBitmap;

struct App;
struct ArmyItem;
struct CArchive;
struct CSpriteCatalog;
struct DwordArray;
struct DialogWindow;
struct CatalogSlotTable;
struct CellByteMap;
struct FileStream;
struct DriveManager;
struct DriveNode;
struct Entry46b0e0;
struct DelayedEventNode;
struct CellGrid;
struct FootprintMask;
struct PlayerControlMessage;
struct Message425330;
struct ObjectMessage;
struct TargetNode;
struct TargetOwner;
struct Image;
struct Vehicle;
struct SpriteDrawEntry;
struct GridObject;
struct ThresholdObject;
struct PathFollower;
struct ActionState;
struct Trooper;
struct Weapon;
struct Sarge;
struct SightedObject;
struct EffectPool;
struct AudioPreviewDialog;
struct DialogRes206;
struct CompoundEvent;
struct ScriptAnimator;
struct Widget;
struct ScreenReturnContext;
struct ScenarioProgressRecord;
struct MissionProgressRecord;
struct MoviePlayer;
struct DamageableObject;
struct NetConnection;
struct MapView;
struct Dashboard;
struct DashboardEntry;
struct Control;
struct Bounds;
struct Screen;
struct Sprite;
struct SpriteSortNode;
struct ObjectHeader;
struct PositionPair;
struct ConvertedBitmap;
struct AiKeyEntry;
struct DrawBounds;
struct NetQueue;
struct NetQueueNode;
struct Projectile;
struct ImpactEffectSpec;
struct EffectSlot;
struct WidgetContentRecord;
struct LabelDescriptor;
struct SavedObjectRecord;
struct ControlDescriptor;
struct MapObject;
struct ObjectAnimation;
struct MusicChannel;
struct AiDefaultLeafRecord;
struct NetPlayerRecord;
struct VoiceChannel;
struct PadList;
struct ScriptToken;
struct SavedProgressEntry;
struct ScriptAction;
struct tagPOINTS;
struct tagRECT;
struct tagSIZE;

struct ArmyItem;
struct IndexedBitmapHeader;
struct CArchive;
struct CMainFrame;
struct CSpriteCatalog;
struct CellMask;
struct DriveManager;
struct DriveNode;
struct IDirectDrawSurface;
struct Image;
struct Vehicle;
struct PathFollower;
struct ActionState;
struct Trooper;
struct Sarge;
struct EffectPool;
struct CompoundEvent;
struct ScriptAnimator;
struct Widget;
struct CampaignDescriptor;
struct MapView;
struct Dashboard;
struct DashboardImageRecord;
struct Screen;
struct Sprite;
struct SlotTable;
struct EffectSlot;
struct MapObject;
struct AiDefaultSubRecord;
struct ScriptPad;
struct tagPOINTS;

struct _iobuf;
struct tWAVEFORMATEX;
uint32_t AM_FASTCALL Wave_ReadFormat(struct _iobuf *fp, uint32_t offset, struct tWAVEFORMATEX *out);

struct CMainFrame;
struct DwordArray;
struct DriveManager;
struct Image;
struct AnimationSequenceTable;

struct App;

struct Trooper;
struct Sarge;
struct CompoundEvent;
struct NetConnection;

struct ArmyItem;
struct Screen;
struct Widget;
struct IndexedBitmapHeader;
struct CArchive;
struct CMainFrame;
struct CSpriteCatalog;
struct CSpriteSequence;
struct DwordArray;
struct DriveManager;
struct IDirectDrawSurface;
struct PlayerControlMessage;
struct ObjectMessage;
struct TargetNode;
struct Image;
struct Vehicle;
struct Weapon;
struct Sarge;
struct DialogRes206;
struct ScriptAnimator;
struct Widget;
struct MoviePlayer;
struct NetConnection;
struct MapView;
struct Screen;
struct Sprite;
struct AnimationSequenceTable;
struct ObjectHeader;
struct PathLine;
struct ConvertedBitmap;
struct NetQueue;
struct NetQueueNode;
struct MaskRuns;
struct Point16;
struct SwitchCase;
struct WidgetBoxRecord;
struct MapObject;
struct AiDefaultLeafRecord;
struct tagRECT;

struct Screen;
struct Widget;
struct PalettePair;
struct IDirectDrawSurface;
struct ObjectMessage;
struct TargetNode;
struct Image;
struct Vehicle;
struct ActionState;
struct NetConnection;
struct MapView;
struct HitRegion;
struct Bounds;
struct Sprite;
struct AnimationSequenceTable;
struct ScreenDescriptor;
struct MapObject;
struct VoiceChannel;
struct tagPOINTS;

struct CMainFrame;
struct EffectPool;
struct EffectSlot;
struct tagPOINTS;
struct tagRECT;

struct Widget;
struct IDirectDrawSurface;
struct DashboardImageBinding;
struct DashboardImageRecord;
struct DashboardInitRecord;
struct Sprite;
struct MapObject;
struct ScriptToken;
struct ScriptAction;
struct tagPOINTS;

struct Trooper;
struct Sarge;

struct Widget;
struct CMainFrame;
struct PalettePair;
struct TargetOwner;
struct Image;
struct Vehicle;
struct Control;
struct ObjectHeader;
struct Projectile;

struct Widget;
struct StateNameCount;
struct IDirectDrawSurface;
struct ObjectMessage;
struct TargetNode;
struct Vehicle;
struct Weapon;
struct Sarge;
struct EffectPool;
struct MoviePlayer;
struct Control;
struct Sprite;
struct ObjectSpriteImage;
struct ObjectHeader;
struct EffectSlot;
struct StateName;
struct RemainsSlot;
struct tagPOINTS;
struct tagSIZE;

struct ArmyItem;
struct Screen;
struct IndexedBitmapHeader;
struct CMainFrame;
struct CellGrid;
struct Image;
struct Vehicle;
struct GridObject;
struct PathFollower;
struct ActionState;
struct Trooper;
struct Sarge;
struct EffectPool;
struct ScriptAnimator;
struct MapPreview;
struct MapView;
struct Control;
struct Sprite;
struct ConvertedBitmap;
struct BitmapCacheEntry;
struct EffectSlot;
struct MapObject;
struct tagPOINTS;
struct tagRECT;

struct Sprite;

struct CSpriteCatalog;
struct Image;
struct Trooper;
struct Sarge;
struct SightedObject;
struct ObjectHeader;
struct ConvertedBitmap;

struct ArmyItem;
struct Screen;
struct Trooper;
struct Weapon;
struct Sarge;
struct SightedObject;
struct EffectPool;
struct NetConnection;
struct Dashboard;
struct Control;
struct ObjectHeader;
struct AiKeyEntry;
struct ScreenDescriptor;
struct VoiceChannel;

struct EffectSlot; struct FlashSlot; struct VoiceChannel; struct AudioWave; struct GridObject; struct ObjectAnimation; struct ActiveAnimation; struct AnimationFrame;

struct NetConnection;

struct tagRECT;

#endif
