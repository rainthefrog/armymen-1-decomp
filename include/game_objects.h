#ifndef AM_GAME_OBJECTS_H
#define AM_GAME_OBJECTS_H
#include <windows.h>
#include "am.h"

struct IntegerRecord {
    uint16_t first_integer;
    uint16_t unused_002;
    uint16_t unused_004;
    uint16_t fourth_integer;
};
AM_STATIC_ASSERT(sizeof(struct IntegerRecord) == 0x08, "0x422210: 8-byte keyword record");
#include "mfc.h"

struct Sarge;

struct NodeReference {
    uint32_t padding_0x000;
    uint32_t node_move_argument;
    uint32_t padding_0x008;
    uint32_t node;
    uint32_t padding_0x010;
    AM_METHODS(NodeReference)
};
AM_FIELD_AT(struct NodeReference, node_move_argument, 0x4);
AM_FIELD_AT(struct NodeReference, padding_0x008, 0x8);
AM_FIELD_AT(struct NodeReference, node, 0xc);
AM_FIELD_AT(struct NodeReference, padding_0x010, 0x10);
AM_STATIC_ASSERT(sizeof(struct NodeReference) == 0x14, "NodeReference");

struct ScenarioHeader {
    uint32_t tag_prefix;
    uint32_t tag_suffix;
    uint32_t group_digit;
    uint32_t reserved;
};
AM_STATIC_ASSERT(sizeof(struct ScenarioHeader) == 0x10, "ScenarioEntry4210f0");

struct WeaponSoundPair {
    int32_t primary_sfx_id;
    int32_t secondary_sfx_id;
    int32_t padding_0x008;
};
AM_FIELD_AT(struct WeaponSoundPair, secondary_sfx_id, 0x4);
AM_STATIC_ASSERT(sizeof(struct WeaponSoundPair) == 0xc, "WeaponSoundPair");

struct PathSearchCell {
    uint32_t visit_stamp;
    uint16_t parent_cell;
    uint16_t cost;
    uint16_t heuristic;
    uint16_t bucket_next;
    uint16_t bucket_previous;
    uint16_t bucket_index;
};
AM_STATIC_ASSERT(sizeof(struct PathSearchCell) == 0x10, "PathSearchCell");
AM_FIELD_AT(struct PathSearchCell, parent_cell, 0x04);
AM_FIELD_AT(struct PathSearchCell, cost, 0x06);
AM_FIELD_AT(struct PathSearchCell, bucket_next, 0x0a);
AM_FIELD_AT(struct PathSearchCell, bucket_previous, 0x0c);

typedef void (AM_FASTCALL *EventCallback44ede0)(int32_t category, int32_t id,
                                               uint32_t event_arg, uint32_t handler_arg);
struct EventCallback {
    EventCallback44ede0 callback;
    uint32_t callback_argument;
    struct EventCallback *next;
};
struct EventCallbackBucket {
    int32_t event_id;
    struct EventCallback *callbacks;
    struct EventCallbackBucket *next;
};
AM_FIELD_AT(struct EventCallback, next, 0x8);
AM_FIELD_AT(struct EventCallbackBucket, next, 0x8);
AM_STATIC_ASSERT(sizeof(struct EventCallback) == 0xc, "EventHandlerNode");
AM_STATIC_ASSERT(sizeof(struct EventCallbackBucket) == 0xc, "EventIdNode");

struct DelayedEventNode {
    uint32_t event_type;
    uint32_t event_id;
    uint32_t object_id;
    uint32_t event_flags;
    struct DelayedEventNode *next;
};
AM_FIELD_AT(struct DelayedEventNode, next, 0x10);
AM_STATIC_ASSERT(sizeof(struct DelayedEventNode) == 0x14, "EventListNode");

struct NetPacketHeader {
    uint32_t packet_type;
    uint32_t packet_size;
    uint32_t sequence;
    uint32_t checksum;
    uint32_t ack_sequence;
};

struct NetQueueNode {
    struct NetQueueNode *previous;
    struct NetQueueNode *next;
    uint32_t source_player_id;
    uint32_t destination_player_id;
    uint32_t capacity;
    int32_t priority;
    uint32_t mask;
    uint32_t enqueue_tick;
    void *packet_buffer;
    uint32_t packet_size;
};
AM_FIELD_AT(struct NetQueueNode, mask, 0x18);

struct NetQueue {
    HANDLE mutex;
    struct NetQueueNode *head;
    struct NetQueueNode *tail;
    int32_t count;
    AM_METHODS(NetQueue)
};
AM_FIELD_AT(struct NetQueue, count, 0xc);
AM_STATIC_ASSERT(sizeof(struct NetQueue) == 0x10, "NetQueue");

struct ResendInterval {
    uint32_t id;
    uint32_t request_tick;
    uint32_t retries;
};
AM_STATIC_ASSERT(sizeof(struct ResendInterval) == 0xc, "Rec674268_IdInterval");

struct NetPlayerRecord {
    int32_t player_id;
    uint32_t in_order_sequence;
    uint32_t highest_sequence;
    uint32_t acked_send_sequence;
    uint32_t sent_ack_sequence;
    uint32_t slot_bit;
    uint32_t queue_node_mask;
    uint32_t last_send_tick;
    uint32_t received_packet_count;
    uint32_t total_received_bytes;
    uint32_t sent_packet_count;
    uint32_t total_sent_bytes;
    uint32_t acked_packet_count;
    uint32_t reset_counter;
    uint32_t missing_packet_count;
    uint32_t resend_count;
    uint32_t duplicate_packet_count;
    uint32_t round_trip_min;
    uint32_t round_trip_max;
    uint32_t round_trip_sum;
    uint32_t arrival_gap_min;
    uint32_t arrival_gap_max;
    uint32_t arrival_gap_sum;
    uint32_t record_start_tick;
    uint8_t unknown_0x060[8];
    uint32_t start_tick_adjustment;
    uint8_t unknown_0x06c[4];
    uint32_t in_order_tick;
    uint32_t last_receive_tick;
    struct NetQueue reorder_queue;
    uint32_t session_started;
    uint32_t bad_checksum_count;
    uint32_t session_start_tick;
    int32_t next_send_sequence;
    uint32_t reset_word;
    uint32_t slot_init_word;
    uint32_t slot_init_next_word;
    uint32_t drop_rule;
    int32_t drop_threshold;
    uint32_t drop_adjacent_word;
    uint32_t send_delay;
    int32_t delay_smoothing;
    uint32_t resend_interval_count;
    struct ResendInterval resend_intervals[60];
    union {
        uint32_t id_retry_counters[4];
        struct {
            uint32_t zero_retry_count;
            uint32_t one_retry_count;
            uint32_t two_retry_count;
            uint32_t higher_retry_count;
        };
    };
    uint32_t sample_index;
    int32_t round_trip_samples[0x20];
    uint32_t send_sequence_marks[0x78];
    uint32_t receive_sequence_marks[0x78];
    AM_METHODS(NetPlayerRecord)
};
AM_FIELD_AT(struct NetPlayerRecord, reorder_queue, 0x78);
AM_FIELD_AT(struct NetPlayerRecord, next_send_sequence, 0x94);
AM_STATIC_ASSERT(sizeof(struct NetPlayerRecord) == 0x7e0, "NetPlayerRecord");

struct NetReceiveHeader {
    uint32_t type;
    uint32_t packet_size;
    uint32_t sequence;
    uint32_t checksum;
    uint32_t ack_sequence;
};

struct NetReceivedPacket {
    uint8_t unknown_0x000[8];
    int32_t source_player_id;
    uint8_t unknown_0x00c[8];
    uint32_t queued_sequence;
    uint8_t unknown_0x018[8];
    struct NetReceiveHeader *packet;
};

struct IndexedBitmapHeader {
    BITMAPINFOHEADER header;
    RGBQUAD palette[256];
};
AM_FIELD_AT(struct IndexedBitmapHeader, palette, 0x28);
AM_STATIC_ASSERT(sizeof(struct IndexedBitmapHeader) == 0x428, "BitmapInfo256");

struct TileFileHeader {
    int32_t width;
    int32_t height;
    uint32_t tile_count;
    int32_t tile_format;
    uint32_t color_key_rgb;
};
AM_STATIC_ASSERT(sizeof(struct TileFileHeader) == 0x14, "TileFileHeader");

struct ConvertedBitmap {
    void *storage;
    int32_t width;
    int32_t height;
    int32_t horizontal_pixel_density;
    int32_t vertical_pixel_density;
    uint32_t format_flags;
    uint32_t color_key;
};
AM_FIELD_AT(struct ConvertedBitmap, format_flags, 0x14);
AM_FIELD_AT(struct ConvertedBitmap, color_key, 0x18);

struct CFile {
    const void *vtable;
    int32_t m_hFile;
    int32_t m_bCloseOnDelete;
    uint32_t m_strFileName;
};

struct AFX_EXCEPTION_LINK {
    uint32_t m_pLinkNext;
    void *m_pException;
};

struct CArchive {
    uint8_t unknown_0x000[0x10];
    struct CString file_path;
    uint32_t mode;
    uint8_t unknown_0x018[4];
    int32_t buffer_size;
    struct CFile *file;
    uint8_t *cursor;
    uint8_t *buffer_end;
    uint8_t *buffer;
    uint8_t padding_0x030[0x14];
    AM_METHODS(CArchive)
};

AM_FIELD_AT(struct CArchive, file_path, 0x10);
AM_FIELD_AT(struct CArchive, mode, 0x14);
AM_FIELD_AT(struct CArchive, buffer_size, 0x1c);
AM_FIELD_AT(struct CArchive, file, 0x20);
AM_FIELD_AT(struct CArchive, cursor, 0x24);
AM_FIELD_AT(struct CArchive, buffer_end, 0x28);
AM_FIELD_AT(struct CArchive, buffer, 0x2c);

struct CObject;
struct CObjectVtable {
    const void *(*slot_0x00)(void);
    void (CObject::*slot_0x04)(uint32_t flags);
};
struct CObject {
    const struct CObjectVtable *vtable;
};

struct CObArrayVtable;
struct CObArray {
    const struct CObArrayVtable *vtable;
    void **data;
    int32_t size;
    int32_t capacity;
    int32_t grow_by;
    AM_METHODS(CObArray)
};

AM_STATIC_ASSERT(sizeof(struct CObArray) == 0x14, "CObArray runtime-class size");
AM_FIELD_AT(struct CObArray, data, 0x04);
AM_FIELD_AT(struct CObArray, size, 0x08);
AM_FIELD_AT(struct CObArray, capacity, 0x0c);
AM_FIELD_AT(struct CObArray, grow_by, 0x10);

struct CObArrayVtable {
    const void *slot_0x00;
    const void *slot_0x04;
    void (CObArray::*slot_0x08)(struct CArchive *ar);
};

struct CSpriteCatalogVtable;
struct CSpriteCatalogEntry;
struct CSpriteCatalog;

struct CSpriteCatalogVtable {
    const void *(*slot_0x00)(void);
    void (CSpriteCatalog::*slot_0x04)(uint32_t flags);
    void (CSpriteCatalog::*slot_0x08)(void *arg);
    void (CSpriteCatalog::*slot_0x0c)(void);
    void (CSpriteCatalog::*slot_0x10)(uint32_t arg);
};

struct CatalogSlotRecord {
    uint16_t delay_ms;
    uint16_t element_value;
    int16_t x;
    int16_t y;
    uint16_t delta_x;
    uint16_t delta_y;
};
AM_STATIC_ASSERT(sizeof(struct CatalogSlotRecord) == 0xc, "0x42888b: stride 0xc");

struct CatalogSlotData {
    uint16_t records_per_frame;
    int16_t sequence_count;
    uint16_t step_256_div_count;
    uint16_t slot_value;
    struct CatalogSlotRecord *records;
    struct CSpriteCatalogEntry *entries;
    uint16_t last_entry_index;
    uint16_t version;
};
AM_STATIC_ASSERT(sizeof(struct CatalogSlotData) == 0x14, "0x4285ec: operator new(0x14)");

struct CatalogSlot {
    union {
        uint8_t unknown_0x000[0x4];
        uint16_t key;
    };
    union {
        void **owned_object;
        struct CatalogSlotData *slot_data;
    };
    uint8_t not_owned;
    uint8_t unknown_0x009[0x3];
};
AM_STATIC_ASSERT(sizeof(struct CatalogSlot) == 0xc, "0x428945: stride 0xc");

struct CatalogSlotTable {
    int16_t count;
    uint8_t unknown_0x002[0x2];
    struct CatalogSlot *slots;
};

struct CPtrArrayVtable;
struct CPtrArray {
    const struct CPtrArrayVtable *vtable;
    void **data;
    int32_t size;
    int32_t capacity;
    int32_t grow_by;
};

AM_STATIC_ASSERT(sizeof(struct CPtrArray) == 0x14, "CPtrArray constructor span");
AM_FIELD_AT(struct CPtrArray, data, 0x04);
AM_FIELD_AT(struct CPtrArray, size, 0x08);
AM_FIELD_AT(struct CPtrArray, capacity, 0x0c);
AM_FIELD_AT(struct CPtrArray, grow_by, 0x10);

struct CSpriteSequenceMemberVtable;
struct DwordArray {
    const struct CSpriteSequenceMemberVtable *vtable;
    void *elements;
    int32_t element_count;
    int32_t capacity;
    int32_t growth;
    AM_METHODS(DwordArray)
};

AM_STATIC_ASSERT(sizeof(struct DwordArray) == 0x14, "CSpriteSequenceMember span (CSpriteSequence +0x24..+0x38)");
AM_FIELD_AT(struct DwordArray, elements, 0x04);
AM_FIELD_AT(struct DwordArray, element_count, 0x08);
AM_FIELD_AT(struct DwordArray, capacity, 0x0c);
AM_FIELD_AT(struct DwordArray, growth, 0x10);

struct CSpriteSequenceVtable;
struct CSpriteSequenceMemberVtable {
    void (ObjUntyped::*slot_0)(void);
    void (ObjUntyped::*slot_1)(void);
    void (ObjUntyped::*slot_2)(struct CArchive *);
};

#include "sprite_catalog_class.h"

AM_STATIC_ASSERT(sizeof(struct CSpriteSequence) == 0x78, "CSpriteSequence runtime-class size");
AM_FIELD_AT(struct CSpriteSequence, archived_string, 0x04);
AM_FIELD_AT(struct CSpriteSequence, member_vtable, 0x24);
AM_FIELD_AT(struct CSpriteSequence, element_buffer_address, 0x28);
AM_FIELD_AT(struct CSpriteSequence, growth, 0x34);
AM_FIELD_AT(struct CSpriteSequence, pairs, 0x38);
AM_FIELD_AT(struct CSpriteSequence, points, 0x4c);
AM_FIELD_AT(struct CSpriteSequence, delta_points, 0x60);
AM_FIELD_AT(struct CSpriteSequence, unused_dword, 0x74);
AM_STATIC_ASSERT(sizeof(struct CSpriteCatalog) == 0x34, "CSpriteCatalog runtime-class size");
AM_FIELD_AT(struct CSpriteCatalog, entry_count, 0x04);
AM_FIELD_AT(struct CSpriteCatalog, entries, 0x08);
AM_FIELD_AT(struct CSpriteCatalog, slot_table, 0x0c);
AM_FIELD_AT(struct CSpriteCatalog, flags, 0x10);
AM_FIELD_AT(struct CSpriteCatalog, name, 0x14);
AM_FIELD_AT(struct CSpriteCatalog, objects_size, 0x18);
AM_FIELD_AT(struct CSpriteCatalog, objects, 0x1c);
AM_FIELD_AT(struct CSpriteCatalog, unused_dword, 0x30);

struct Image;
struct ObjectArchiveSlot {
    uint32_t key;
    uint32_t file_offset;
    int32_t reference_count;
    struct Image *image;
};
AM_STATIC_ASSERT(sizeof(struct ObjectArchiveSlot) == 0x10, "0x4454cf: index << 4");

struct MaskRuns {
    uint16_t width;
    uint16_t height;
};
AM_STATIC_ASSERT(sizeof(struct MaskRuns) == 0x4, "0x4443b0 RLE shadow header");

struct Image {
    union {
        IDirectDrawSurface *source_surface;
        uint8_t *pixels;
    };
    void *mask_pixels;
    uint8_t aux_rect[0x10];
    RECT source_rect;
    int16_t hotspot_x;
    int16_t hotspot_y;
    union {
        uint8_t base_hotspot_bytes[4];
        uint16_t base_hotspot_words[2];
    };
    union {
        void *shadow_runs;
        struct MaskRuns *shadow;
    };
    const uint8_t *remap_table;
    uint8_t color_key_index;
    uint8_t unknown_0x039;
    uint16_t flags;
    uint8_t renderer;
    uint8_t unknown_0x03d[3];
    struct BitmapCacheEntry *cache_entry;
    int32_t archive_slot_number;
    AM_METHODS(Image)
};
AM_FIELD_AT(struct Image, source_rect, 0x18);
AM_FIELD_AT(struct Image, base_hotspot_bytes, 0x2c);
AM_FIELD_AT(struct Image, shadow_runs, 0x30);
AM_FIELD_AT(struct Image, remap_table, 0x34);
AM_FIELD_AT(struct Image, color_key_index, 0x38);
AM_FIELD_AT(struct Image, renderer, 0x3c);
AM_FIELD_AT(struct Image, cache_entry, 0x40);
AM_STATIC_ASSERT(sizeof(struct Image) == 0x48, "Image_Load 0x412840 zeroes 0x12 dwords");
AM_FIELD_AT(struct Image, flags, 0x3a);

struct CSpriteCatalogEntry {
    struct Image image;
};
AM_STATIC_ASSERT(sizeof(struct CSpriteCatalogEntry) == 0x48, "0x428522: stride 0x48");

struct RuleListItem {
    uint32_t flags;
    int32_t state;
    uint8_t unknown_0x008[0x34];
    uint32_t unused_03c;
};
AM_FIELD_AT(struct RuleListItem, state, 0x4);
AM_FIELD_AT(struct RuleListItem, unused_03c, 0x3c);

struct Widget {
    uint32_t flags;
    int16_t box_x;
    int16_t box_y;
    int16_t box_width;
    int16_t box_height;
    union {
        struct Image image;
        struct {
            uint32_t box_payload;
            uint32_t extra_box_payload;
        };
    };
    const char *image_resource_id;
    char image_name[0x44];
    uint32_t needs_redraw;
    int16_t placement_x;
    int16_t placement_y;
    uint16_t unused_0a4;
    uint16_t unused_0a6;
    int16_t origin_x;
    int16_t origin_y;
    int16_t text_x;
    int16_t text_y;
    uint32_t font_index;
    uint32_t background_color_index;
    uint32_t text_color_index;
    union {
        uint8_t unknown_0x0bc[0x28];
        struct {
            uint8_t unknown_0x0bc_prefix[4];
            char text[0x24];
        };
        uint32_t text_resource_id;
    };
    int32_t child_count;
    void *children[9];
    AM_METHODS(Widget)
};
AM_FIELD_AT(struct Widget, flags, 0x0);
AM_FIELD_AT(struct Widget, box_x, 0x4);
AM_FIELD_AT(struct Widget, box_y, 0x6);
AM_FIELD_AT(struct Widget, box_width, 0x8);
AM_FIELD_AT(struct Widget, box_height, 0xa);
AM_FIELD_AT(struct Widget, image, 0xc);
AM_FIELD_AT(struct Widget, box_payload, 0xc);
AM_FIELD_AT(struct Widget, extra_box_payload, 0x10);
AM_FIELD_AT(struct Widget, image_resource_id, 0x54);
AM_FIELD_AT(struct Widget, image_name, 0x58);
AM_FIELD_AT(struct Widget, needs_redraw, 0x9c);
AM_FIELD_AT(struct Widget, placement_x, 0xa0);
AM_FIELD_AT(struct Widget, placement_y, 0xa2);
AM_FIELD_AT(struct Widget, unused_0a4, 0xa4);
AM_FIELD_AT(struct Widget, unused_0a6, 0xa6);
AM_FIELD_AT(struct Widget, origin_x, 0xa8);
AM_FIELD_AT(struct Widget, origin_y, 0xaa);
AM_FIELD_AT(struct Widget, text_x, 0xac);
AM_FIELD_AT(struct Widget, text_y, 0xae);
AM_FIELD_AT(struct Widget, font_index, 0xb0);
AM_FIELD_AT(struct Widget, background_color_index, 0xb4);
AM_FIELD_AT(struct Widget, text_color_index, 0xb8);
AM_FIELD_AT(struct Widget, text_resource_id, 0xbc);
AM_FIELD_AT(struct Widget, text, 0xc0);
AM_FIELD_AT(struct Widget, child_count, 0xe4);
AM_FIELD_AT(struct Widget, children, 0xe8);
AM_STATIC_ASSERT(sizeof(struct Widget) == 0x10c, "Widget allocation");

struct WidgetContentRecord {
    uint8_t unknown_0x000[0x08];
    uint32_t label_descriptor;
    int32_t image_name;
    uint32_t box_record;
    int32_t child_count;
    int32_t children[1];
};
AM_FIELD_AT(struct WidgetContentRecord, label_descriptor, 0x08);
AM_FIELD_AT(struct WidgetContentRecord, image_name, 0x0c);
AM_FIELD_AT(struct WidgetContentRecord, box_record, 0x10);
AM_FIELD_AT(struct WidgetContentRecord, child_count, 0x14);
AM_FIELD_AT(struct WidgetContentRecord, children, 0x18);

struct LabelDescriptor {
    int16_t offset_x;
    int16_t offset_y;
    uint32_t font_index;
    uint8_t unknown_0x008[0x0c];
    char *text;
};
AM_FIELD_AT(struct LabelDescriptor, offset_x, 0x00);
AM_FIELD_AT(struct LabelDescriptor, offset_y, 0x02);
AM_FIELD_AT(struct LabelDescriptor, font_index, 0x04);
AM_FIELD_AT(struct LabelDescriptor, text, 0x14);

struct WidgetBoxRecord {
    int16_t box_x_offset;
    int16_t box_y_offset;
    int16_t box_width;
    int16_t box_height;
    uint32_t box_payload;
    uint32_t extra_box_payload;
};
AM_FIELD_AT(struct WidgetBoxRecord, box_x_offset, 0x0);
AM_FIELD_AT(struct WidgetBoxRecord, box_y_offset, 0x2);
AM_FIELD_AT(struct WidgetBoxRecord, box_width, 0x4);
AM_FIELD_AT(struct WidgetBoxRecord, box_height, 0x6);
AM_FIELD_AT(struct WidgetBoxRecord, box_payload, 0x8);
AM_FIELD_AT(struct WidgetBoxRecord, extra_box_payload, 0xc);
AM_STATIC_ASSERT(sizeof(struct WidgetBoxRecord) == 0x10, "WidgetBoxRecord size");

struct BindingConfigRecord {
    uintptr_t handler;
    char label[16];
    uint8_t key_codes[4];
};
AM_FIELD_AT(struct BindingConfigRecord, key_codes, 0x14);
AM_STATIC_ASSERT(sizeof(struct BindingConfigRecord) == 0x18, "InputBindingRecord");

struct GroupDescriptor {
    uint32_t group_flags;
    uint8_t group_properties[0x10];
    int32_t child_count;
};
AM_FIELD_AT(struct GroupDescriptor, group_properties, 0x4);
AM_FIELD_AT(struct GroupDescriptor, child_count, 0x14);

struct ScreenDescriptor {
    uint16_t flags;
    uint8_t unknown_0x002[0x2];
    uint8_t position[0x8];
    uint16_t bounds[4];
    uint8_t unknown_0x014[0x44];
    int32_t child_count;
    const struct GroupDescriptor *children[73];
};
AM_FIELD_AT(struct ScreenDescriptor, child_count, 0x58);
AM_FIELD_AT(struct ScreenDescriptor, children, 0x5c);
AM_STATIC_ASSERT(sizeof(struct ScreenDescriptor) == 0x180, "ScreenDescriptor");

struct Screen {
    uint16_t flags;
    uint8_t unknown_0x002[0x2];
    int32_t state_index;
    uint32_t previous_state_index;
    uint32_t fill_color_index;
    uint32_t needs_redraw;
    uint32_t dialog_active;
    int16_t x;
    int16_t y;
    char image_name[0x44];
    uint32_t image;
    int16_t left;
    int16_t top;
    uint16_t width;
    uint16_t height;
    int32_t child_count;
    struct Widget *groups[73];
    AM_METHODS(Screen)
};
AM_FIELD_AT(struct Screen, flags, 0x0);
AM_FIELD_AT(struct Screen, state_index, 0x4);
AM_FIELD_AT(struct Screen, previous_state_index, 0x8);
AM_FIELD_AT(struct Screen, needs_redraw, 0x10);
AM_FIELD_AT(struct Screen, dialog_active, 0x14);
AM_FIELD_AT(struct Screen, x, 0x18);
AM_FIELD_AT(struct Screen, y, 0x1a);
AM_FIELD_AT(struct Screen, image_name, 0x1c);
AM_FIELD_AT(struct Screen, image, 0x60);
AM_FIELD_AT(struct Screen, left, 0x64);
AM_FIELD_AT(struct Screen, top, 0x66);
AM_FIELD_AT(struct Screen, width, 0x68);
AM_FIELD_AT(struct Screen, height, 0x6a);
AM_FIELD_AT(struct Screen, child_count, 0x6c);
AM_FIELD_AT(struct Screen, groups, 0x70);
AM_STATIC_ASSERT(sizeof(struct Screen) == 0x194, "Screen allocation");

struct DialogWindow {
    uint8_t unknown_0x000[0x1c];
    HWND hwnd;
    uint8_t unknown_0x020[0x40];
    uint32_t selected_index;
    uint32_t previous_selected_index;
    AM_METHODS(DialogWindow)
};
AM_FIELD_AT(struct DialogWindow, hwnd, 0x1c);
AM_FIELD_AT(struct DialogWindow, selected_index, 0x60);
AM_FIELD_AT(struct DialogWindow, previous_selected_index, 0x64);

struct ListBoxDialogSelection {
    uint8_t unknown_0x000[0x60];
    uint32_t selected_index;
    uint32_t unused_064;
};
AM_FIELD_AT(struct ListBoxDialogSelection, selected_index, 0x60);
AM_FIELD_AT(struct ListBoxDialogSelection, unused_064, 0x64);

struct DashboardEntry {
    int32_t type;
    int32_t enable_flag_index;
    void *widget;
    AM_METHODS(DashboardEntry)
};
AM_FIELD_AT(struct DashboardEntry, type, 0x0);
AM_FIELD_AT(struct DashboardEntry, enable_flag_index, 0x4);
AM_FIELD_AT(struct DashboardEntry, widget, 0x8);
AM_STATIC_ASSERT(sizeof(struct DashboardEntry) == 0xc, "DashboardEntry");

struct TextLineBuffer {
    uint32_t unused_000;
    char text[];
};
AM_FIELD_AT(struct TextLineBuffer, text, 0x4);

struct DashboardInitRecord {
    uint32_t type;
    uint32_t entry_index;
    uint32_t enabled_index;
    uint32_t table_pair[4];
    uint32_t payload;
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
    uint32_t first_argument;
    uint32_t second_argument;
    uint32_t type_3_selector;
};
AM_STATIC_ASSERT(sizeof(struct DashboardInitRecord) == 0x3c, "Obj696eacInitRecord");

struct ImageWidgetState {
    uint32_t payload;
    uint32_t type_0_value;
    uint32_t entry_latch;
    uint8_t selected;
    uint8_t unknown_0x00d[3];
    uintptr_t activate_callback;
};
AM_STATIC_ASSERT(sizeof(struct ImageWidgetState) == 0x14, "Obj696eacInitData02");

struct FlashImageSetWidgetState {
    uint32_t unused_000;
    uint32_t image_count;
    uint32_t image_index;
    uint32_t payload;
    uint32_t *first_images;
    uint32_t *second_images;
    uintptr_t activate_callback;
};
AM_STATIC_ASSERT(sizeof(struct FlashImageSetWidgetState) == 0x1c, "Obj696eacInitData1");

union ImageSelectionSlot {
    uint32_t payload;
    uint16_t payload_low_word;
};
struct ImageSelectionWidgetState {
    uint8_t selection_mode;
    uint8_t selected_index;
    uint8_t image_count;
    uint8_t unknown_0x003;
    union ImageSelectionSlot *slots;
    uint32_t *normal_images;
    uint32_t *selected_images;
    uintptr_t activate_callback;
};
AM_STATIC_ASSERT(sizeof(struct ImageSelectionWidgetState) == 0x14, "Obj696eacInitData3");

#pragma pack(push, 1)
struct TextLinesWidget {
    uint8_t line_count;
    uint8_t visible_line_count;
    union {
        uint32_t packed_point;
        struct {
            int16_t x;
            int16_t y;
        };
    };
    uint8_t line_height;
    uint8_t unknown_0x007;
    uint32_t type_3_selector;
    void **lines;
    void *line_allocation;
};
#pragma pack(pop)
AM_STATIC_ASSERT(sizeof(struct TextLinesWidget) == 0x14, "Obj696eacInitData5");

struct DashboardLineTable {
    uint32_t unknown_0x000;
    void *line_pointers[6];
    uint8_t lines[6][0x1c];
};
AM_STATIC_ASSERT(sizeof(struct DashboardLineTable) == 0xc4, "Obj696eacInitTable5");

#pragma pack(push, 1)
struct TextWidget {
    uint8_t selection_mode;
    uint8_t line_count;
    uint8_t first_visible_line;
    uint8_t line_capacity;
    uint8_t selected_index;
    uint8_t unknown_0x005;
    union {
        uint32_t payload;
        struct {
            int16_t x;
            int16_t y;
        };
    };
    uint8_t line_height;
    uint8_t unknown_0x00b;
    uint32_t unused_00c;
    uint32_t *scroll_up_flash;
    uint32_t *scroll_down_flash;
    char **line_buffers;
    uintptr_t activate_callback;
    void *allocation;
    void *line_table_base;
    uintptr_t draw_callback;
};
#pragma pack(pop)
AM_STATIC_ASSERT(sizeof(struct TextWidget) == 0x2c, "Obj696eacTextData");
AM_FIELD_AT(struct TextWidget, line_capacity, 0x3);
AM_FIELD_AT(struct TextWidget, line_buffers, 0x18);

struct DashboardImageBinding {
    uint32_t type;
    int32_t entry_index;
    uint8_t unknown_0x008[4];
    int32_t first_image_key;
    int32_t second_image_key;
    int32_t *first_image_keys;
    int32_t *second_image_keys;
    uint8_t unknown_0x01c[0x14];
    int32_t image_slot_index;
    uint8_t unknown_0x034[8];
};
AM_FIELD_AT(struct DashboardImageBinding, type, 0x0);
AM_FIELD_AT(struct DashboardImageBinding, entry_index, 0x4);
AM_FIELD_AT(struct DashboardImageBinding, first_image_key, 0xc);
AM_FIELD_AT(struct DashboardImageBinding, second_image_key, 0x10);
AM_FIELD_AT(struct DashboardImageBinding, first_image_keys, 0x14);
AM_FIELD_AT(struct DashboardImageBinding, second_image_keys, 0x18);
AM_FIELD_AT(struct DashboardImageBinding, image_slot_index, 0x30);
AM_STATIC_ASSERT(sizeof(struct DashboardImageBinding) == 0x3c, "DashboardDescriptor");

struct DashboardImageRecord {
    int32_t image_key;
    char *filename;
    uint8_t image_slot;
    uint8_t unknown_0x009[3];
    uint32_t load_flags;
};
AM_FIELD_AT(struct DashboardImageRecord, image_key, 0x0);
AM_FIELD_AT(struct DashboardImageRecord, filename, 0x4);
AM_FIELD_AT(struct DashboardImageRecord, image_slot, 0x8);
AM_FIELD_AT(struct DashboardImageRecord, load_flags, 0xc);
AM_STATIC_ASSERT(sizeof(struct DashboardImageRecord) == 0x10, "ImageLoadEntry");

struct FlashImageWidget {
    uint32_t flash_frames_left;
    int16_t x;
    int16_t y;
    void *normal_image;
    void *second_image;
};
AM_FIELD_AT(struct FlashImageWidget, normal_image, 0x8);
AM_FIELD_AT(struct FlashImageWidget, second_image, 0xc);

struct FlashImageSetWidget {
    uint32_t flash_frames_left;
    int32_t image_count;
    uint32_t image_index;
    int16_t x;
    int16_t y;
    void **ptr_010;
    void **flash_images;
};
AM_FIELD_AT(struct FlashImageSetWidget, image_count, 0x4);
AM_FIELD_AT(struct FlashImageSetWidget, ptr_010, 0x10);
AM_FIELD_AT(struct FlashImageSetWidget, flash_images, 0x14);

struct DashboardEntryType2Data {
    int16_t x;
    int16_t y;
    union {
        struct {
            void *first_image;
            void *second_image;
        };
        void *images[2];
    };
    uint8_t image_index;
};
AM_FIELD_AT(struct DashboardEntryType2Data, first_image, 0x4);
AM_FIELD_AT(struct DashboardEntryType2Data, second_image, 0x8);

struct SignedPoint {
    int16_t x;
    int16_t y;
};
AM_STATIC_ASSERT(sizeof(struct SignedPoint) == 0x4, "Obj696eacPos16");

struct ImageSelectionWidget {
    uint8_t selection_mode;
    uint8_t selected_index;
    uint8_t image_count;
    uint8_t unknown_0x003;
    struct SignedPoint *positions;
    void **normal_images;
    void **selected_images;
};
AM_FIELD_AT(struct ImageSelectionWidget, normal_images, 0x8);
AM_FIELD_AT(struct ImageSelectionWidget, selected_images, 0xc);

struct ScrollTextWidgetView {
    uint8_t selection_mode;
    uint8_t unknown_0x001;
    uint8_t first_visible_line;
    uint8_t visible_line_count;
    uint8_t selected_index;
    uint8_t unknown_0x005;
    int16_t x;
    int16_t y;
    uint8_t line_height;
    uint8_t unknown_0x00b[0xd];
    const char **lines;
    uint8_t unknown_0x01c[0xc];
    void (ScrollTextWidgetView::*callback)(void);
};
AM_FIELD_AT(struct ScrollTextWidgetView, selection_mode, 0x0);
AM_FIELD_AT(struct ScrollTextWidgetView, first_visible_line, 0x2);
AM_FIELD_AT(struct ScrollTextWidgetView, visible_line_count, 0x3);
AM_FIELD_AT(struct ScrollTextWidgetView, selected_index, 0x4);
AM_FIELD_AT(struct ScrollTextWidgetView, x, 0x6);
AM_FIELD_AT(struct ScrollTextWidgetView, y, 0x8);
AM_FIELD_AT(struct ScrollTextWidgetView, line_height, 0xa);
AM_FIELD_AT(struct ScrollTextWidgetView, lines, 0x18);
AM_FIELD_AT(struct ScrollTextWidgetView, callback, 0x28);

struct TextLinesWidgetView {
    uint8_t line_count;
    uint8_t visible_line_count;
    int16_t x;
    int16_t y;
    uint8_t line_height;
    uint8_t unknown_0x007[5];
    const char **lines;
};
AM_FIELD_AT(struct TextLinesWidgetView, x, 0x2);
AM_FIELD_AT(struct TextLinesWidgetView, y, 0x4);
AM_FIELD_AT(struct TextLinesWidgetView, line_height, 0x6);
AM_FIELD_AT(struct TextLinesWidgetView, lines, 0xc);

struct HitRegion {
    uint8_t part_index;
    uint8_t row_height;
    uint8_t unknown_0x002[2];
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
    struct DashboardEntry *entry;
};
AM_FIELD_AT(struct HitRegion, part_index, 0x0);
AM_FIELD_AT(struct HitRegion, row_height, 0x1);
AM_FIELD_AT(struct HitRegion, left, 0x4);
AM_FIELD_AT(struct HitRegion, top, 0x8);
AM_FIELD_AT(struct HitRegion, right, 0xc);
AM_FIELD_AT(struct HitRegion, bottom, 0x10);
AM_FIELD_AT(struct HitRegion, entry, 0x14);
AM_STATIC_ASSERT(sizeof(struct HitRegion) == 0x18, "HitRegion");

struct Dashboard {
    struct DashboardEntry *entries[0x4e];
    int32_t region_count;
    struct HitRegion *regions;
    void *background_image;
    int16_t background_x;
    int16_t background_y;
    int32_t hit_region_top;
    int32_t images_loaded;
    void **images;
    int32_t sprite_count;
    char chat_text[0x1c];
    int32_t chat_text_length;
    char *entry_text_pointer;
    int32_t chat_text_edited;
    int32_t chat_input_active;
    uint8_t entry_enabled[4];
    AM_METHODS(Dashboard)
};
AM_FIELD_AT(struct Dashboard, entries, 0x0);
AM_FIELD_AT(struct Dashboard, region_count, 0x138);
AM_FIELD_AT(struct Dashboard, regions, 0x13c);
AM_FIELD_AT(struct Dashboard, background_image, 0x140);
AM_FIELD_AT(struct Dashboard, background_x, 0x144);
AM_FIELD_AT(struct Dashboard, background_y, 0x146);
AM_FIELD_AT(struct Dashboard, hit_region_top, 0x148);
AM_FIELD_AT(struct Dashboard, images_loaded, 0x14c);
AM_FIELD_AT(struct Dashboard, images, 0x150);
AM_FIELD_AT(struct Dashboard, sprite_count, 0x154);
AM_FIELD_AT(struct Dashboard, chat_text, 0x158);
AM_FIELD_AT(struct Dashboard, chat_text_length, 0x174);
AM_FIELD_AT(struct Dashboard, entry_text_pointer, 0x178);
AM_FIELD_AT(struct Dashboard, chat_text_edited, 0x17c);
AM_FIELD_AT(struct Dashboard, chat_input_active, 0x180);
AM_FIELD_AT(struct Dashboard, entry_enabled, 0x184);
AM_STATIC_ASSERT(sizeof(struct Dashboard) == 0x188, "Dashboard");

typedef void (AM_FASTCALL *CMainFrameCharFn)(uint32_t ch, int32_t input_delay);
typedef int32_t (AM_FASTCALL *CMainFrameKeyFn)(uint32_t key, int32_t zero);
typedef void (AM_FASTCALL *CMainFrameMouseFn)(uint32_t flags, POINT point);
struct KeyDispatchEntry;

struct CMainFrame {
    int32_t vtable;
    int32_t padding_0x004;
    int32_t padding_0x008;
    int32_t window_handle;
    int32_t padding_0x010;
    int32_t padding_0x014;
    int32_t padding_0x018;
    HWND hwnd;
    int32_t padding_0x020;
    int32_t padding_0x024;
    int32_t padding_0x028;
    int32_t padding_0x02c;
    int32_t padding_0x030;
    int32_t padding_0x034;
    int32_t padding_0x038;
    int32_t padding_0x03c;
    int32_t padding_0x040;
    int32_t padding_0x044;
    int32_t padding_0x048;
    int32_t padding_0x04c;
    int32_t padding_0x050;
    int32_t padding_0x054;
    int32_t padding_0x058;
    int32_t radio_clear_first;
    int32_t radio_clear_second;
    int32_t radio_selected;
    int32_t padding_0x068;
    int32_t padding_0x06c;
    int32_t padding_0x070;
    int32_t padding_0x074;
    int32_t padding_0x078;
    int32_t padding_0x07c;
    int32_t padding_0x080;
    int32_t padding_0x084;
    int32_t padding_0x088;
    int32_t padding_0x08c;
    int32_t padding_0x090;
    int32_t padding_0x094;
    int32_t padding_0x098;
    int32_t padding_0x09c;
    int32_t padding_0x0a0;
    int32_t padding_0x0a4;
    int32_t padding_0x0a8;
    int32_t padding_0x0ac;
    int32_t padding_0x0b0;
    int32_t padding_0x0b4;
    int32_t requested_speed;
    int32_t color_depth;
    int32_t display_width;
    int32_t display_height;
    struct IDirectDrawClipper *clipper;
    CMainFrameMouseFn lbutton_down_callback;
    int32_t lbutton_up_callback;
    int32_t rbutton_down_callback;
    int32_t rbutton_up_callback;
    int32_t mouse_move_callback;
    CMainFrameKeyFn key_callback;
    CMainFrameCharFn char_callback;
    const struct KeyDispatchEntry *const *key_down_tables;
    const struct KeyDispatchEntry *const *key_up_tables;
    uint8_t palette_objects[0x10];
    int32_t window_width;
    int32_t window_height;
    int32_t gdi_active;
    int32_t mark_progress;
    uint32_t key_modifier_bits;
    int32_t timer_id;
    AM_METHODS(CMainFrame)
};
AM_FIELD_AT(struct CMainFrame, hwnd, 0x1c);
AM_FIELD_AT(struct CMainFrame, color_depth, 0xbc);
AM_FIELD_AT(struct CMainFrame, display_width, 0xc0);
AM_FIELD_AT(struct CMainFrame, rbutton_up_callback, 0xd8);
AM_FIELD_AT(struct CMainFrame, key_callback, 0xe0);
AM_FIELD_AT(struct CMainFrame, char_callback, 0xe4);
AM_FIELD_AT(struct CMainFrame, palette_objects, 0xf0);
AM_FIELD_AT(struct CMainFrame, window_width, 0x100);
AM_FIELD_AT(struct CMainFrame, window_height, 0x104);
AM_FIELD_AT(struct CMainFrame, gdi_active, 0x108);
AM_FIELD_AT(struct CMainFrame, key_modifier_bits, 0x110);
AM_FIELD_AT(struct CMainFrame, timer_id, 0x114);
AM_STATIC_ASSERT(sizeof(struct CMainFrame) == 0x118, "CMainFrame runtime-class size");

struct App;
struct AppVtable {
    const void *(*slot_0x00)(void);
    struct App * (App::*slot_0x04)(uint32_t flags);
    void (App::*slot_0x08)(uint32_t arg);
    void (App::*slot_0x0c)(void);
    void (App::*slot_0x10)(uint32_t arg);
    uint32_t (App::*slot_0x14)(void);
    uint32_t (App::*slot_0x18)(void);
    uint32_t (App::*slot_0x1c)(void);
    uint32_t (App::*slot_0x20)(void);
    uint32_t (App::*slot_0x24)(void);
    uint32_t (App::*slot_0x28)(void);
    uint32_t (App::*slot_0x2c)(void);
    const void *(*slot_0x30)(void);
    uint32_t (App::*slot_0x34)(void);
    uint32_t (App::*slot_0x38)(void);
    uint32_t (App::*slot_0x3c)(void);
    uint32_t (App::*slot_0x40)(void);
    uint32_t (App::*slot_0x44)(void);
    uint32_t (App::*slot_0x48)(void);
    uint32_t (App::*slot_0x4c)(void);
    uint32_t (App::*slot_0x50)(void);
    uint32_t (App::*slot_0x54)(void);
    uint32_t (App::*init_instance)(void);
    uint32_t (App::*message_loop)(void);
    uint32_t (App::*slot_0x60)(void);
    uint32_t (App::*pump_message)(void);
    uint32_t (App::*slot_0x68)(void);
    uint32_t (App::*slot_0x6c)(void);
    uint32_t (App::*slot_0x70)(void);
    uint32_t (App::*slot_0x74)(void);
    uint32_t (App::*slot_0x78)(void);
    uint32_t (App::*slot_0x7c)(void);
    uint32_t (App::*slot_0x80)(void);
    uint32_t (App::*slot_0x84)(void);
    uint32_t (App::*slot_0x88)(void);
    uint32_t (App::*slot_0x8c)(void);
    uint32_t (App::*slot_0x90)(void);
    uint32_t (App::*slot_0x94)(void);
    uint32_t (App::*slot_0x98)(void);
    uint32_t (App::*slot_0x9c)(void);
    uint32_t (App::*slot_0xa0)(void);
};
AM_STATIC_ASSERT(sizeof(struct AppVtable) == 0xa4, "App vtable 0x4a00a8, 41 slots");
struct App {
    const struct AppVtable *vtable;
    uint8_t unknown_0x004[0x18];
    struct CMainFrame *main_frame;
    uint8_t unknown_0x020[0x48];
    void *module_handle;
    uint8_t unknown_0x06c[0x4];
    char *command_line;
    int32_t show_command;
    const char *app_title;
    uint8_t unknown_0x07c[0x44];
    uint32_t product_version_ms;
    uint32_t product_version_ls;
    uint32_t file_version_ms;
    uint32_t file_version_ls;
    AM_METHODS(App)
};
AM_FIELD_AT(struct App, main_frame, 0x1c);
AM_FIELD_AT(struct App, module_handle, 0x68);
AM_FIELD_AT(struct App, command_line, 0x70);
AM_FIELD_AT(struct App, show_command, 0x74);
AM_FIELD_AT(struct App, product_version_ms, 0xc0);
AM_FIELD_AT(struct App, file_version_ls, 0xcc);

struct DirectPlaySessionDescriptor {
    uint32_t descriptor_size;
    uint32_t session_flags;
    uint32_t instance_guid[4];
    uint32_t guid_application[4];
    uint32_t max_players;
    uint32_t current_players;
    char *session_name_a;
    uint32_t password_a;
    uint32_t reserved1;
    uint32_t reserved2;
    int32_t army_slots;
    uint32_t user2;
    uint32_t user3;
    uint32_t user4;
};
AM_FIELD_AT(struct DirectPlaySessionDescriptor, session_flags, 0x4);
AM_FIELD_AT(struct DirectPlaySessionDescriptor, guid_application, 0x18);
AM_FIELD_AT(struct DirectPlaySessionDescriptor, max_players, 0x28);
AM_FIELD_AT(struct DirectPlaySessionDescriptor, current_players, 0x2c);
AM_FIELD_AT(struct DirectPlaySessionDescriptor, session_name_a, 0x30);
AM_FIELD_AT(struct DirectPlaySessionDescriptor, army_slots, 0x40);
AM_STATIC_ASSERT(sizeof(struct DirectPlaySessionDescriptor) == 0x50, "DirectPlaySessionDesc size");

struct SystemMessage {
    uint32_t message_type;
    uint32_t padding_0x004;
    uint32_t id;
    uint32_t padding_0x00c[5];
    char *army_name;
};
AM_FIELD_AT(struct SystemMessage, id, 0x8);
AM_FIELD_AT(struct SystemMessage, army_name, 0x20);

struct NetConnection {
    int32_t leading_word;
    union {
        struct {
            int32_t following_word;
            int32_t header_height_word;
            int32_t map_object_cell_alias;
            int32_t linked_record;
        };
        int32_t occupied_slots[4];
        int32_t occupancy_flags[1];
    };
    union {
        int32_t send_ring_index;
    };
    int32_t receive_ring_index;
    union {
        struct {
            int32_t padding_0x01c;
            int32_t packet_buffer;
            int32_t packet_size;
            int32_t reset_handler;
            int32_t session_slot_count;
            int32_t shadow_run_word;
            int32_t unused_034;
            int32_t padding_0x038;
            int32_t padding_0x03c;
            int32_t padding_0x040;
            int32_t unused_044;
            int32_t unused_048;
            float padding_0x04c;
            float padding_0x050;
            int32_t padding_0x054;
            int32_t padding_0x058;
            union {
                struct {
                    int16_t padding_0x05c;
                    int16_t padding_0x05e;
                };
                int32_t unknown_0x05c;
            };
            int32_t padding_0x060;
            int32_t padding_0x064;
            int32_t padding_0x068;
            int32_t padding_0x06c;
            int32_t link_flags;
            int32_t record_lookup_payload;
            int32_t padding_0x078;
            int32_t object_flag_alias;
            int32_t stored_dword;
            int32_t padding_0x084;
            int32_t padding_0x088;
            int32_t padding_0x08c;
            int32_t padding_0x090;
        };
        uint32_t sent_ticks[30];
    };
    union {
        struct {
            int32_t sent_sizes;
            int32_t padding_0x098;
            int32_t padding_0x09c;
            int32_t padding_0x0a0;
            int32_t padding_0x0a4;
            int32_t padding_0x0a8;
            int32_t padding_0x0ac;
            int32_t padding_0x0b0;
            int32_t padding_0x0b4;
            int32_t padding_0x0b8;
            int32_t next_link;
            int32_t padding_0x0c0;
            int32_t padding_0x0c4;
            int32_t padding_0x0c8;
            int32_t padding_0x0cc;
            int32_t padding_0x0d0;
            int32_t padding_0x0d4;
            int32_t padding_0x0d8;
            int32_t padding_0x0dc;
            int32_t trooper_count_alias;
            int32_t padding_0x0e4;
            int32_t padding_0x0e8;
            int32_t padding_0x0ec;
            int32_t padding_0x0f0;
            int32_t padding_0x0f4;
            int32_t padding_0x0f8;
            int32_t padding_0x0fc;
            int32_t padding_0x100;
            int32_t padding_0x104;
            int32_t padding_0x108;
        };
        uint32_t sent_size_ring_buffer[30];
    };
    union {
        struct {
        int32_t padding_0x10c;
        int32_t padding_0x110;
        int32_t padding_0x114;
        int32_t padding_0x118;
        int32_t padding_0x11c;
        int32_t padding_0x120;
        int32_t padding_0x124;
        int32_t padding_0x128;
        int32_t padding_0x12c;
        int32_t padding_0x130;
        int32_t padding_0x134;
        int32_t padding_0x138;
        int32_t padding_0x13c;
        int32_t padding_0x140;
        int32_t padding_0x144;
        int32_t padding_0x148;
        int32_t padding_0x14c;
        int32_t padding_0x150;
        int32_t padding_0x154;
        int32_t padding_0x158;
        int32_t padding_0x15c;
        int32_t padding_0x160;
        int32_t padding_0x164;
        int32_t padding_0x168;
        int32_t padding_0x16c;
        int32_t padding_0x170;
        int32_t padding_0x174;
        int32_t padding_0x178;
        int32_t padding_0x17c;
        int32_t padding_0x180;
        };
        uint32_t received_ticks[30];
    };
    union {
        struct {
        int32_t padding_0x184;
        int32_t padding_0x188;
        int32_t padding_0x18c;
        int32_t padding_0x190;
        int32_t padding_0x194;
        int32_t padding_0x198;
        int32_t padding_0x19c;
        int32_t padding_0x1a0;
        int32_t padding_0x1a4;
        int32_t padding_0x1a8;
        int32_t padding_0x1ac;
        int32_t padding_0x1b0;
        int32_t padding_0x1b4;
        int32_t padding_0x1b8;
        int32_t padding_0x1bc;
        int32_t padding_0x1c0;
        int32_t padding_0x1c4;
        int32_t padding_0x1c8;
        int32_t padding_0x1cc;
        int32_t padding_0x1d0;
        int32_t padding_0x1d4;
        int32_t padding_0x1d8;
        int32_t padding_0x1dc;
        int32_t padding_0x1e0;
        int32_t padding_0x1e4;
        int32_t padding_0x1e8;
        int32_t padding_0x1ec;
        int32_t padding_0x1f0;
        int32_t padding_0x1f4;
        int32_t padding_0x1f8;
        };
        uint32_t receive_size_ring[30];
    };
    int32_t max_receive_size;
    int32_t max_send_size;
    int32_t received_bytes;
    int32_t sent_bytes;
    int32_t receive_packet_count;
    int32_t sent_packet_count;
    int32_t local_player_id;
    union {
        struct {
            int32_t army_by_slot;
            int32_t padding_0x21c;
            int32_t padding_0x220;
            int32_t padding_0x224;
        };
        int32_t army_slots[4];
    };
    int32_t slot_count;
    union {
        struct {
            int32_t padding_0x22c;
            int32_t padding_0x230;
            int32_t padding_0x234;
            int32_t padding_0x238;
        };
        int32_t checksum_failure_counts[4];
    };
    void *application_guid;
    union {
        struct {
            int32_t local_slot_player_id;
            int32_t remote_player_ids;
            int32_t padding_0x248;
            int32_t padding_0x24c;
        };
        int32_t player_ids[4];
    };
    union {
        struct {
            void *local_army_name;
            int32_t padding_0x254;
            int32_t padding_0x258;
            int32_t padding_0x25c;
        };
        char *player_names[4];
    };
    union {
        struct {
            int32_t padding_0x260;
            int32_t padding_0x264;
            int32_t padding_0x268;
            int32_t padding_0x26c;
        };
        uint32_t unanswered_send_count_by_army[4];
    };
    union {
        struct {
            int32_t padding_0x270;
            int32_t padding_0x274;
            int32_t padding_0x278;
            int32_t padding_0x27c;
        };
        int32_t army_value[4];
    };
    int32_t is_host;
    int32_t session_active;
    int32_t send_blocked;
    int32_t host_player_token;
    union {
        void *session_descriptor_buffer;
        struct DirectPlaySessionDescriptor *session_descriptor;
    };
    void *direct_play;
    void *lobby_connection_settings;
    void *direct_play_lobby;
    int32_t lobby_connected;
    int32_t lobby_connect_started;
    int32_t local_player_created;
    union {
        struct {
            int32_t play_ready;
            int32_t player_ready_1;
            int32_t player_ready_2;
            int32_t player_ready_3;
        };
        uint32_t player_ready[4];
    };
    union {
        struct {
            int32_t local_rule_ack;
            int32_t rule_ack_1;
            int32_t rule_ack_2;
            int32_t rule_ack_3;
        };
        uint32_t rule_ack_flags[4];
    };
    int32_t last_broadcast_tick;
    int32_t stats_reset_tick;
    union {
        struct {
            int32_t padding_0x2d4;
            int32_t padding_0x2d8;
            int32_t padding_0x2dc;
            int32_t padding_0x2e0;
        };
        uint32_t last_receive_ticks[4];
    };
    int32_t packet_size_limit;
    int32_t registry_key;
    int32_t registry_disposition;
    int32_t send_packet_flags;
    int32_t timeout_tick_enabled;
    int32_t unused_2f8;
    int32_t min_send_interval;
    int32_t max_send_interval_ms;
    int32_t send_payload_limit;
    int32_t direct_play_caps;
    int32_t padding_0x30c;
    int32_t caps_max_buffer_size;
    int32_t padding_0x314;
    int32_t padding_0x318;
    int32_t padding_0x31c;
    int32_t padding_0x320;
    int32_t padding_0x324;
    int32_t input_mode;
    int32_t padding_0x32c;
    int32_t timeout_message_enabled;
    int32_t peak_send_rate;
    int32_t peak_receive_rate;
    int32_t send_sample_count;
    int32_t receive_sample_count;
    int32_t send_overlimit_count;
    int32_t receive_overlimit_count;
    AM_METHODS(NetConnection)
};
AM_FIELD_AT(struct NetConnection, leading_word, 0x0);
AM_FIELD_AT(struct NetConnection, following_word, 0x4);
AM_FIELD_AT(struct NetConnection, header_height_word, 0x8);
AM_FIELD_AT(struct NetConnection, map_object_cell_alias, 0xc);
AM_FIELD_AT(struct NetConnection, linked_record, 0x10);
AM_FIELD_AT(struct NetConnection, send_ring_index, 0x14);
AM_FIELD_AT(struct NetConnection, receive_ring_index, 0x18);
AM_FIELD_AT(struct NetConnection, padding_0x01c, 0x1c);
AM_FIELD_AT(struct NetConnection, packet_buffer, 0x20);
AM_FIELD_AT(struct NetConnection, packet_size, 0x24);
AM_FIELD_AT(struct NetConnection, reset_handler, 0x28);
AM_FIELD_AT(struct NetConnection, session_slot_count, 0x2c);
AM_FIELD_AT(struct NetConnection, shadow_run_word, 0x30);
AM_FIELD_AT(struct NetConnection, unused_034, 0x34);
AM_FIELD_AT(struct NetConnection, padding_0x038, 0x38);
AM_FIELD_AT(struct NetConnection, padding_0x03c, 0x3c);
AM_FIELD_AT(struct NetConnection, padding_0x040, 0x40);
AM_FIELD_AT(struct NetConnection, unused_044, 0x44);
AM_FIELD_AT(struct NetConnection, unused_048, 0x48);
AM_FIELD_AT(struct NetConnection, padding_0x04c, 0x4c);
AM_FIELD_AT(struct NetConnection, padding_0x050, 0x50);
AM_FIELD_AT(struct NetConnection, padding_0x054, 0x54);
AM_FIELD_AT(struct NetConnection, padding_0x058, 0x58);
AM_FIELD_AT(struct NetConnection, padding_0x05c, 0x5c);
AM_FIELD_AT(struct NetConnection, padding_0x05e, 0x5e);
AM_FIELD_AT(struct NetConnection, padding_0x060, 0x60);
AM_FIELD_AT(struct NetConnection, padding_0x064, 0x64);
AM_FIELD_AT(struct NetConnection, padding_0x068, 0x68);
AM_FIELD_AT(struct NetConnection, padding_0x06c, 0x6c);
AM_FIELD_AT(struct NetConnection, link_flags, 0x70);
AM_FIELD_AT(struct NetConnection, record_lookup_payload, 0x74);
AM_FIELD_AT(struct NetConnection, padding_0x078, 0x78);
AM_FIELD_AT(struct NetConnection, object_flag_alias, 0x7c);
AM_FIELD_AT(struct NetConnection, stored_dword, 0x80);
AM_FIELD_AT(struct NetConnection, padding_0x084, 0x84);
AM_FIELD_AT(struct NetConnection, padding_0x088, 0x88);
AM_FIELD_AT(struct NetConnection, padding_0x08c, 0x8c);
AM_FIELD_AT(struct NetConnection, padding_0x090, 0x90);
AM_FIELD_AT(struct NetConnection, sent_sizes, 0x94);
AM_FIELD_AT(struct NetConnection, padding_0x098, 0x98);
AM_FIELD_AT(struct NetConnection, padding_0x09c, 0x9c);
AM_FIELD_AT(struct NetConnection, padding_0x0a0, 0xa0);
AM_FIELD_AT(struct NetConnection, padding_0x0a4, 0xa4);
AM_FIELD_AT(struct NetConnection, padding_0x0a8, 0xa8);
AM_FIELD_AT(struct NetConnection, padding_0x0ac, 0xac);
AM_FIELD_AT(struct NetConnection, padding_0x0b0, 0xb0);
AM_FIELD_AT(struct NetConnection, padding_0x0b4, 0xb4);
AM_FIELD_AT(struct NetConnection, padding_0x0b8, 0xb8);
AM_FIELD_AT(struct NetConnection, next_link, 0xbc);
AM_FIELD_AT(struct NetConnection, padding_0x0c0, 0xc0);
AM_FIELD_AT(struct NetConnection, padding_0x0c4, 0xc4);
AM_FIELD_AT(struct NetConnection, padding_0x0c8, 0xc8);
AM_FIELD_AT(struct NetConnection, padding_0x0cc, 0xcc);
AM_FIELD_AT(struct NetConnection, padding_0x0d0, 0xd0);
AM_FIELD_AT(struct NetConnection, padding_0x0d4, 0xd4);
AM_FIELD_AT(struct NetConnection, padding_0x0d8, 0xd8);
AM_FIELD_AT(struct NetConnection, padding_0x0dc, 0xdc);
AM_FIELD_AT(struct NetConnection, trooper_count_alias, 0xe0);
AM_FIELD_AT(struct NetConnection, padding_0x0e4, 0xe4);
AM_FIELD_AT(struct NetConnection, padding_0x0e8, 0xe8);
AM_FIELD_AT(struct NetConnection, padding_0x0ec, 0xec);
AM_FIELD_AT(struct NetConnection, padding_0x0f0, 0xf0);
AM_FIELD_AT(struct NetConnection, padding_0x0f4, 0xf4);
AM_FIELD_AT(struct NetConnection, padding_0x0f8, 0xf8);
AM_FIELD_AT(struct NetConnection, padding_0x0fc, 0xfc);
AM_FIELD_AT(struct NetConnection, padding_0x100, 0x100);
AM_FIELD_AT(struct NetConnection, padding_0x104, 0x104);
AM_FIELD_AT(struct NetConnection, padding_0x108, 0x108);
AM_FIELD_AT(struct NetConnection, padding_0x10c, 0x10c);
AM_FIELD_AT(struct NetConnection, padding_0x110, 0x110);
AM_FIELD_AT(struct NetConnection, padding_0x114, 0x114);
AM_FIELD_AT(struct NetConnection, padding_0x118, 0x118);
AM_FIELD_AT(struct NetConnection, padding_0x11c, 0x11c);
AM_FIELD_AT(struct NetConnection, padding_0x120, 0x120);
AM_FIELD_AT(struct NetConnection, padding_0x124, 0x124);
AM_FIELD_AT(struct NetConnection, padding_0x128, 0x128);
AM_FIELD_AT(struct NetConnection, padding_0x12c, 0x12c);
AM_FIELD_AT(struct NetConnection, padding_0x130, 0x130);
AM_FIELD_AT(struct NetConnection, padding_0x134, 0x134);
AM_FIELD_AT(struct NetConnection, padding_0x138, 0x138);
AM_FIELD_AT(struct NetConnection, padding_0x13c, 0x13c);
AM_FIELD_AT(struct NetConnection, padding_0x140, 0x140);
AM_FIELD_AT(struct NetConnection, padding_0x144, 0x144);
AM_FIELD_AT(struct NetConnection, padding_0x148, 0x148);
AM_FIELD_AT(struct NetConnection, padding_0x14c, 0x14c);
AM_FIELD_AT(struct NetConnection, padding_0x150, 0x150);
AM_FIELD_AT(struct NetConnection, padding_0x154, 0x154);
AM_FIELD_AT(struct NetConnection, padding_0x158, 0x158);
AM_FIELD_AT(struct NetConnection, padding_0x15c, 0x15c);
AM_FIELD_AT(struct NetConnection, padding_0x160, 0x160);
AM_FIELD_AT(struct NetConnection, padding_0x164, 0x164);
AM_FIELD_AT(struct NetConnection, padding_0x168, 0x168);
AM_FIELD_AT(struct NetConnection, padding_0x16c, 0x16c);
AM_FIELD_AT(struct NetConnection, padding_0x170, 0x170);
AM_FIELD_AT(struct NetConnection, padding_0x174, 0x174);
AM_FIELD_AT(struct NetConnection, padding_0x178, 0x178);
AM_FIELD_AT(struct NetConnection, padding_0x17c, 0x17c);
AM_FIELD_AT(struct NetConnection, padding_0x180, 0x180);
AM_FIELD_AT(struct NetConnection, padding_0x184, 0x184);
AM_FIELD_AT(struct NetConnection, padding_0x188, 0x188);
AM_FIELD_AT(struct NetConnection, padding_0x18c, 0x18c);
AM_FIELD_AT(struct NetConnection, padding_0x190, 0x190);
AM_FIELD_AT(struct NetConnection, padding_0x194, 0x194);
AM_FIELD_AT(struct NetConnection, padding_0x198, 0x198);
AM_FIELD_AT(struct NetConnection, padding_0x19c, 0x19c);
AM_FIELD_AT(struct NetConnection, padding_0x1a0, 0x1a0);
AM_FIELD_AT(struct NetConnection, padding_0x1a4, 0x1a4);
AM_FIELD_AT(struct NetConnection, padding_0x1a8, 0x1a8);
AM_FIELD_AT(struct NetConnection, padding_0x1ac, 0x1ac);
AM_FIELD_AT(struct NetConnection, padding_0x1b0, 0x1b0);
AM_FIELD_AT(struct NetConnection, padding_0x1b4, 0x1b4);
AM_FIELD_AT(struct NetConnection, padding_0x1b8, 0x1b8);
AM_FIELD_AT(struct NetConnection, padding_0x1bc, 0x1bc);
AM_FIELD_AT(struct NetConnection, padding_0x1c0, 0x1c0);
AM_FIELD_AT(struct NetConnection, padding_0x1c4, 0x1c4);
AM_FIELD_AT(struct NetConnection, padding_0x1c8, 0x1c8);
AM_FIELD_AT(struct NetConnection, padding_0x1cc, 0x1cc);
AM_FIELD_AT(struct NetConnection, padding_0x1d0, 0x1d0);
AM_FIELD_AT(struct NetConnection, padding_0x1d4, 0x1d4);
AM_FIELD_AT(struct NetConnection, padding_0x1d8, 0x1d8);
AM_FIELD_AT(struct NetConnection, padding_0x1dc, 0x1dc);
AM_FIELD_AT(struct NetConnection, padding_0x1e0, 0x1e0);
AM_FIELD_AT(struct NetConnection, padding_0x1e4, 0x1e4);
AM_FIELD_AT(struct NetConnection, padding_0x1e8, 0x1e8);
AM_FIELD_AT(struct NetConnection, padding_0x1ec, 0x1ec);
AM_FIELD_AT(struct NetConnection, padding_0x1f0, 0x1f0);
AM_FIELD_AT(struct NetConnection, padding_0x1f4, 0x1f4);
AM_FIELD_AT(struct NetConnection, padding_0x1f8, 0x1f8);
AM_FIELD_AT(struct NetConnection, max_receive_size, 0x1fc);
AM_FIELD_AT(struct NetConnection, max_send_size, 0x200);
AM_FIELD_AT(struct NetConnection, received_bytes, 0x204);
AM_FIELD_AT(struct NetConnection, sent_bytes, 0x208);
AM_FIELD_AT(struct NetConnection, receive_packet_count, 0x20c);
AM_FIELD_AT(struct NetConnection, sent_packet_count, 0x210);
AM_FIELD_AT(struct NetConnection, local_player_id, 0x214);
AM_FIELD_AT(struct NetConnection, army_by_slot, 0x218);
AM_FIELD_AT(struct NetConnection, padding_0x21c, 0x21c);
AM_FIELD_AT(struct NetConnection, padding_0x220, 0x220);
AM_FIELD_AT(struct NetConnection, padding_0x224, 0x224);
AM_FIELD_AT(struct NetConnection, slot_count, 0x228);
AM_FIELD_AT(struct NetConnection, padding_0x22c, 0x22c);
AM_FIELD_AT(struct NetConnection, padding_0x230, 0x230);
AM_FIELD_AT(struct NetConnection, padding_0x234, 0x234);
AM_FIELD_AT(struct NetConnection, padding_0x238, 0x238);
AM_FIELD_AT(struct NetConnection, application_guid, 0x23c);
AM_FIELD_AT(struct NetConnection, local_slot_player_id, 0x240);
AM_FIELD_AT(struct NetConnection, remote_player_ids, 0x244);
AM_FIELD_AT(struct NetConnection, padding_0x248, 0x248);
AM_FIELD_AT(struct NetConnection, padding_0x24c, 0x24c);
AM_FIELD_AT(struct NetConnection, local_army_name, 0x250);
AM_FIELD_AT(struct NetConnection, padding_0x254, 0x254);
AM_FIELD_AT(struct NetConnection, padding_0x258, 0x258);
AM_FIELD_AT(struct NetConnection, padding_0x25c, 0x25c);
AM_FIELD_AT(struct NetConnection, padding_0x260, 0x260);
AM_FIELD_AT(struct NetConnection, padding_0x264, 0x264);
AM_FIELD_AT(struct NetConnection, padding_0x268, 0x268);
AM_FIELD_AT(struct NetConnection, padding_0x26c, 0x26c);
AM_FIELD_AT(struct NetConnection, padding_0x270, 0x270);
AM_FIELD_AT(struct NetConnection, padding_0x274, 0x274);
AM_FIELD_AT(struct NetConnection, padding_0x278, 0x278);
AM_FIELD_AT(struct NetConnection, padding_0x27c, 0x27c);
AM_FIELD_AT(struct NetConnection, is_host, 0x280);
AM_FIELD_AT(struct NetConnection, session_active, 0x284);
AM_FIELD_AT(struct NetConnection, send_blocked, 0x288);
AM_FIELD_AT(struct NetConnection, host_player_token, 0x28c);
AM_FIELD_AT(struct NetConnection, session_descriptor_buffer, 0x290);
AM_FIELD_AT(struct NetConnection, direct_play, 0x294);
AM_FIELD_AT(struct NetConnection, lobby_connection_settings, 0x298);
AM_FIELD_AT(struct NetConnection, direct_play_lobby, 0x29c);
AM_FIELD_AT(struct NetConnection, lobby_connected, 0x2a0);
AM_FIELD_AT(struct NetConnection, lobby_connect_started, 0x2a4);
AM_FIELD_AT(struct NetConnection, local_player_created, 0x2a8);
AM_FIELD_AT(struct NetConnection, play_ready, 0x2ac);
AM_FIELD_AT(struct NetConnection, player_ready_1, 0x2b0);
AM_FIELD_AT(struct NetConnection, player_ready_2, 0x2b4);
AM_FIELD_AT(struct NetConnection, player_ready_3, 0x2b8);
AM_FIELD_AT(struct NetConnection, local_rule_ack, 0x2bc);
AM_FIELD_AT(struct NetConnection, rule_ack_1, 0x2c0);
AM_FIELD_AT(struct NetConnection, rule_ack_2, 0x2c4);
AM_FIELD_AT(struct NetConnection, rule_ack_3, 0x2c8);
AM_FIELD_AT(struct NetConnection, last_broadcast_tick, 0x2cc);
AM_FIELD_AT(struct NetConnection, stats_reset_tick, 0x2d0);
AM_FIELD_AT(struct NetConnection, padding_0x2d4, 0x2d4);
AM_FIELD_AT(struct NetConnection, padding_0x2d8, 0x2d8);
AM_FIELD_AT(struct NetConnection, padding_0x2dc, 0x2dc);
AM_FIELD_AT(struct NetConnection, padding_0x2e0, 0x2e0);
AM_FIELD_AT(struct NetConnection, packet_size_limit, 0x2e4);
AM_FIELD_AT(struct NetConnection, registry_key, 0x2e8);
AM_FIELD_AT(struct NetConnection, registry_disposition, 0x2ec);
AM_FIELD_AT(struct NetConnection, send_packet_flags, 0x2f0);
AM_FIELD_AT(struct NetConnection, timeout_tick_enabled, 0x2f4);
AM_FIELD_AT(struct NetConnection, unused_2f8, 0x2f8);
AM_FIELD_AT(struct NetConnection, min_send_interval, 0x2fc);
AM_FIELD_AT(struct NetConnection, max_send_interval_ms, 0x300);
AM_FIELD_AT(struct NetConnection, send_payload_limit, 0x304);
AM_FIELD_AT(struct NetConnection, direct_play_caps, 0x308);
AM_FIELD_AT(struct NetConnection, padding_0x30c, 0x30c);
AM_FIELD_AT(struct NetConnection, caps_max_buffer_size, 0x310);
AM_FIELD_AT(struct NetConnection, padding_0x314, 0x314);
AM_FIELD_AT(struct NetConnection, padding_0x318, 0x318);
AM_FIELD_AT(struct NetConnection, padding_0x31c, 0x31c);
AM_FIELD_AT(struct NetConnection, padding_0x320, 0x320);
AM_FIELD_AT(struct NetConnection, padding_0x324, 0x324);
AM_FIELD_AT(struct NetConnection, input_mode, 0x328);
AM_FIELD_AT(struct NetConnection, padding_0x32c, 0x32c);
AM_FIELD_AT(struct NetConnection, timeout_message_enabled, 0x330);
AM_FIELD_AT(struct NetConnection, peak_send_rate, 0x334);
AM_FIELD_AT(struct NetConnection, peak_receive_rate, 0x338);
AM_FIELD_AT(struct NetConnection, send_sample_count, 0x33c);
AM_FIELD_AT(struct NetConnection, receive_sample_count, 0x340);
AM_FIELD_AT(struct NetConnection, send_overlimit_count, 0x344);
AM_FIELD_AT(struct NetConnection, receive_overlimit_count, 0x348);

struct LookupEntry20 {
    int16_t player_id;
    int16_t value1;
    int16_t value2;
    int16_t pad[7];
};
AM_STATIC_ASSERT(sizeof(struct LookupEntry20) == 20, "LookupEntry20");
AM_FIELD_AT(struct LookupEntry20, player_id, 0x0);
AM_FIELD_AT(struct LookupEntry20, value1, 0x2);
AM_FIELD_AT(struct LookupEntry20, value2, 0x4);

struct DriveNode {
    struct DriveNode *next;
    struct DriveNode *previous;
    int32_t relative_path_length;
    struct CString relative_path;
    int32_t absolute_path_length;
    struct CString absolute_path;
    AM_METHODS(DriveNode)
};
AM_STATIC_ASSERT(sizeof(struct DriveNode) == 0x18, "DriveNode");
AM_FIELD_AT(struct DriveNode, next, 0x00);
AM_FIELD_AT(struct DriveNode, previous, 0x04);
AM_FIELD_AT(struct DriveNode, relative_path_length, 0x08);
AM_FIELD_AT(struct DriveNode, relative_path, 0x0c);
AM_FIELD_AT(struct DriveNode, absolute_path_length, 0x10);
AM_FIELD_AT(struct DriveNode, absolute_path, 0x14);

struct DriveManager {
    struct CString cdrom_path;
    struct CString working_directory;
    int32_t current_path;
    int32_t cdrom_search_status;
    struct DriveNode *list_head;
    struct DriveNode *list_tail;
    int32_t skip_working_directory;
    struct CString volume_label;
    AM_METHODS(DriveManager)
};
AM_STATIC_ASSERT(sizeof(struct DriveManager) == 0x20, "DriveManager");
AM_FIELD_AT(struct DriveManager, cdrom_path, 0x00);
AM_FIELD_AT(struct DriveManager, working_directory, 0x04);
AM_FIELD_AT(struct DriveManager, list_head, 0x10);
AM_FIELD_AT(struct DriveManager, list_tail, 0x14);
AM_FIELD_AT(struct DriveManager, volume_label, 0x1c);

struct Bounds {
    int16_t x;
    int16_t y;
    int16_t width;
    int16_t height;
};

struct Control {
    uint32_t flags;
    uint32_t state;
    uint32_t previous_state;
    int32_t font_index;
    int32_t background_color_index;
    uint32_t state_colors[5];
    int32_t reset_handler;
    int32_t hover_handler;
    void *activate_handler;
    int32_t text_handler;
    int32_t selection_key;
    int32_t needs_redraw;
    int16_t offset_x;
    int16_t offset_y;
    union {
        char text[0x40];
        struct Control *next_0x044;
    };
    uint8_t unknown_0x084[0x41];
    uint8_t idle_image_name;
    uint8_t unknown_0x0c6[0x1e];
    int32_t child_count;
    int32_t children[7];
    uint8_t unknown_0x104[0x2];
    uint8_t hover_image_name;
    uint8_t unknown_0x107[0x29];
    struct Bounds descriptor_bounds;
    uint8_t unknown_0x138[0xf];
    uint8_t active_image_name;
    uint8_t unknown_0x148[0x40];
    uint8_t alternate_image_name;
    uint8_t unknown_0x189[0x43];
    struct Image idle_image;
    struct Image hover_image;
    struct Image active_image;
    struct Image alternate_image;
    int32_t idle_resource_id;
    const char *hover_resource_id;
    const char *active_resource_id;
    const char *alternate_resource_id;
    union {
        struct Bounds container_bounds;
        struct {
            int16_t box_x;
            int16_t box_y;
            int16_t box_width;
            int16_t box_height;
        };
    };
    union {
        struct Bounds text_bounds;
        struct {
            int16_t text_x;
            int16_t text_y;
            int16_t text_width;
            int16_t text_height;
        };
    };
    union {
        struct Bounds idle_image_bounds;
        struct {
            uint8_t unknown_0x30c[0x4];
            int16_t idle_image_width;
            int16_t idle_image_height;
        };
    };
    struct Bounds hover_image_bounds;
    struct Bounds active_image_bounds;
    int32_t key_accepted;
    int32_t input_mode;
    int32_t max_text_length;
    int32_t text_width_limit;
    struct Control *linked_control;
    AM_METHODS(Control)
};
AM_FIELD_AT(struct Control, state, 0x4);
AM_FIELD_AT(struct Control, reset_handler, 0x28);
AM_FIELD_AT(struct Control, selection_key, 0x38);
AM_FIELD_AT(struct Control, offset_x, 0x40);
AM_FIELD_AT(struct Control, text, 0x44);
AM_FIELD_AT(struct Control, child_count, 0x0e4);
AM_FIELD_AT(struct Control, children, 0x0e8);
AM_FIELD_AT(struct Control, idle_image_name, 0x0c5);
AM_FIELD_AT(struct Control, hover_image_name, 0x106);
AM_FIELD_AT(struct Control, active_image_name, 0x147);
AM_FIELD_AT(struct Control, alternate_image_name, 0x188);
AM_FIELD_AT(struct Control, idle_image, 0x1cc);
AM_FIELD_AT(struct Control, hover_image, 0x214);
AM_FIELD_AT(struct Control, active_image, 0x25c);
AM_FIELD_AT(struct Control, alternate_image, 0x2a4);
AM_FIELD_AT(struct Control, idle_resource_id, 0x2ec);
AM_FIELD_AT(struct Control, hover_resource_id, 0x2f0);
AM_FIELD_AT(struct Control, active_resource_id, 0x2f4);
AM_FIELD_AT(struct Control, alternate_resource_id, 0x2f8);
AM_FIELD_AT(struct Control, box_x, 0x2fc);
AM_FIELD_AT(struct Control, container_bounds, 0x2fc);
AM_FIELD_AT(struct Control, text_bounds, 0x304);
AM_FIELD_AT(struct Control, idle_image_bounds, 0x30c);
AM_FIELD_AT(struct Control, hover_image_bounds, 0x314);
AM_FIELD_AT(struct Control, active_image_bounds, 0x31c);
AM_FIELD_AT(struct Control, idle_image_width, 0x310);
AM_FIELD_AT(struct Control, key_accepted, 0x324);
AM_FIELD_AT(struct Control, input_mode, 0x328);
AM_FIELD_AT(struct Control, max_text_length, 0x32c);
AM_FIELD_AT(struct Control, linked_control, 0x334);
AM_STATIC_ASSERT(sizeof(struct Control) == 0x338, "Control");

struct ControlDescriptor {
    uint32_t flags;
    int32_t font_index;
    int32_t background_color_index;
    uint8_t unknown_0x00c[0x18];
    int32_t max_text_length;
    char *text;
    uint8_t unknown_0x02c[0x104];
    struct Bounds text_bounds;
    int32_t handler_event3;
    int32_t selection_key;
};
AM_FIELD_AT(struct ControlDescriptor, max_text_length, 0x24);
AM_FIELD_AT(struct ControlDescriptor, text_bounds, 0x130);
AM_STATIC_ASSERT(sizeof(struct ControlDescriptor) == 0x140, "ControlDescriptor");

struct ControlColorScheme {
    int32_t label_color_index;
    int32_t idle_text_color;
    int32_t hover_text_color;
    int32_t active_text_color;
    int32_t alternate_state_color;
    int32_t alternate_text_color;
    int32_t background_color_index;
    int32_t padding_0x01c;
};
AM_STATIC_ASSERT(sizeof(struct ControlColorScheme) == 0x20, "ControlColorScheme");

struct WeaponTypeRecord {
    int16_t reload_ms;
    uint8_t unknown_0x002[6];
    int16_t min_range;
    int16_t max_range;
    uint8_t unknown_0x00c[4];
    int16_t damage_amount;
    uint8_t unknown_0x012[2];
    int16_t speed;
    int16_t height_velocity;
};
AM_FIELD_AT(struct WeaponTypeRecord, min_range, 0x8);
AM_FIELD_AT(struct WeaponTypeRecord, damage_amount, 0x10);
AM_FIELD_AT(struct WeaponTypeRecord, height_velocity, 0x16);
AM_STATIC_ASSERT(sizeof(struct WeaponTypeRecord) == 0x18, "WeaponTypeRecord");

struct ActiveSound {
    int32_t sound_id;
    int32_t handle;
    union {
        uint16_t play_flags;
        struct {
            uint8_t play_flags_low;
            uint8_t flags_high_byte_0x40;
        };
    };
    uint8_t unknown_0x00a[2];
    int32_t buffer_volume;
};
AM_FIELD_AT(struct ActiveSound, handle, 0x4);
AM_FIELD_AT(struct ActiveSound, play_flags, 0x8);
AM_FIELD_AT(struct ActiveSound, buffer_volume, 0xc);
AM_STATIC_ASSERT(sizeof(struct ActiveSound) == 0x10, "ActiveSound");

struct ActionState {
    int32_t sprite_row;
    int32_t frame_position_x;
    int32_t frame_position_y;
    int32_t direction;
    int32_t requested_action;
    int32_t action;
    int32_t sequence_id;
    struct Sprite *sprite;
    int32_t last_direction;
    AM_METHODS(ActionState)
};
AM_FIELD_AT(struct ActionState, sequence_id, 0x18);
AM_FIELD_AT(struct ActionState, sprite, 0x1c);
AM_STATIC_ASSERT(sizeof(struct ActionState) == 0x24, "ActionState");

struct SequenceActions {
    void *base_steps;
    void *steps;
    int32_t sequence_action;
};
AM_STATIC_ASSERT(sizeof(struct SequenceActions) == 0xc, "ActionRecord");

struct ActionStep {
    int16_t sequence_id;
    int16_t step_flag;
    int16_t callback_sequence_id;
};
AM_FIELD_AT(struct ActionStep, step_flag, 0x2);
AM_STATIC_ASSERT(sizeof(struct ActionStep) == 0x6, "ActionStep");

struct AiDefaultLeafRecord {
    uint32_t mission_status;
    uint8_t save_count;
    uint8_t unknown_0x005;
    uint16_t lookup_result;
    uint16_t mission_id;
    uint8_t unknown_0x00a[2];
    int32_t sound_ids[4];
    union {
        int32_t sound_table[(0xc8 - 0x1c) / 4];
        struct {
            uint8_t unknown_0x01c[8];
            char mission_text[0x65 - 0x24];
            char map_basename[0xc8 - 0x65];
        };
    };
    AM_METHODS(AiDefaultLeafRecord)
};
AM_FIELD_AT(struct AiDefaultLeafRecord, mission_id, 0x8);
AM_FIELD_AT(struct AiDefaultLeafRecord, sound_table, 0x1c);
AM_STATIC_ASSERT(sizeof(struct AiDefaultLeafRecord) == 0xc8, "AiDefaultLeafRecord");

struct AiDefaultSubRecord {
    uint32_t progress_flags;
    uint16_t scenario_id;
    char smack_file_name[0xc6];
    int32_t mission_count;
    struct AiDefaultLeafRecord missions[4];
};
AM_FIELD_AT(struct AiDefaultSubRecord, smack_file_name, 0x6);
AM_FIELD_AT(struct AiDefaultSubRecord, mission_count, 0xcc);
AM_FIELD_AT(struct AiDefaultSubRecord, missions, 0xd0);
AM_STATIC_ASSERT(sizeof(struct AiDefaultSubRecord) == 0x3f0, "AiDefaultSubRecord");

struct LoadedProgressEntry {
    uint16_t progress_id;
    uint8_t progress_flags;
    uint8_t save_count;
};
AM_STATIC_ASSERT(sizeof(struct LoadedProgressEntry) == 4, "StatsFileEntry");

struct AiDefaultRecord {
    uint32_t byte_after_key;
    uint16_t campaign_id;
    uint8_t unknown_0x006[2];
    int32_t music_id;
    uint8_t campaign_name[0x41];
    char loading_image_path[0x41];
    char image_name[0x42];
    int32_t scenario_count;
    struct AiDefaultSubRecord scenarios[4];
};
AM_FIELD_AT(struct AiDefaultRecord, music_id, 0x8);
AM_FIELD_AT(struct AiDefaultRecord, scenario_count, 0xd0);
AM_FIELD_AT(struct AiDefaultRecord, scenarios, 0xd4);

struct Record419430GroupCount {
    uint8_t unknown_0x000[0x1a0];
    uint32_t group_count;
    uint8_t unknown_0x1a4[0x24c];
};
AM_FIELD_AT(struct Record419430GroupCount, group_count, 0x1a0);
AM_STATIC_ASSERT(sizeof(struct Record419430GroupCount) == 0x3f0, "Rec419430GroupCount");

struct MissionSaveEntry {
    uint8_t unknown_0x000[0x10];
    uint16_t save_number;
    uint8_t unknown_0x012[0xb6];
};
AM_FIELD_AT(struct MissionSaveEntry, save_number, 0x10);
AM_STATIC_ASSERT(sizeof(struct MissionSaveEntry) == 0xc8, "Rec419430Entry");

struct Record419430LeafView {
    uint8_t unknown_0x000[0x10];
    struct MissionSaveEntry army_entries[4];
};
AM_FIELD_AT(struct Record419430LeafView, army_entries, 0x10);

struct AnimationFrame {
    int16_t duration_ms;
    int16_t image_index;
    int16_t x_pivot;
    int16_t y_pivot;
    int16_t x_offset;
    int16_t y_offset;
};
AM_STATIC_ASSERT(sizeof(struct AnimationFrame) == 0xc, "ObjE4Frame");

struct AnimationSequence {
    int16_t frame_count;
    int16_t command_count;
    int16_t angle_step;
    int16_t speed;
    struct AnimationFrame *frames;
    struct ObjectSpriteImage *images;
    uint8_t unknown_0x010[2];
    int16_t callback_frame;
};
AM_FIELD_AT(struct AnimationSequence, frames, 0x8);
AM_FIELD_AT(struct AnimationSequence, images, 0xc);
AM_FIELD_AT(struct AnimationSequence, callback_frame, 0x12);

struct AnimationSequenceEntry {
    int16_t sequence_id;
    int16_t next_sequence_id;
    struct AnimationSequence *sequence;
    uint8_t deleted;
    uint8_t unknown_0x009[3];
};
AM_FIELD_AT(struct AnimationSequenceEntry, sequence, 0x4);
AM_STATIC_ASSERT(sizeof(struct AnimationSequenceEntry) == 0xc, "0x414440: stride 0xc");

struct AnimationSequenceTable {
    int16_t entry_count;
    uint8_t unknown_0x002[2];
    struct AnimationSequenceEntry *entries;
    AM_METHODS(AnimationSequenceTable)
};
AM_FIELD_AT(struct AnimationSequenceTable, entries, 0x4);

struct ObjectSpriteImage {
    union {
        void *sprite_pixels;
        IDirectDrawSurface *surface;
    };
    void *pixel_mask;
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
    int32_t source_rect_left;
    int32_t source_rect_top;
    int32_t width;
    int32_t height;
    int16_t pivot_x;
    int16_t pivot_y;
    int16_t base_hotspot_x;
    int16_t base_hotspot_y;
    uint8_t unknown_0x030[8];
    uint8_t transparent_index;
    uint8_t unknown_0x039;
    uint16_t flags;
    uint8_t rle_format;
    uint8_t unknown_0x03d[0xb];
};
AM_FIELD_AT(struct ObjectSpriteImage, sprite_pixels, 0x0);
AM_FIELD_AT(struct ObjectSpriteImage, source_rect_left, 0x18);
AM_FIELD_AT(struct ObjectSpriteImage, source_rect_top, 0x1c);
AM_FIELD_AT(struct ObjectSpriteImage, width, 0x20);
AM_FIELD_AT(struct ObjectSpriteImage, height, 0x24);
AM_FIELD_AT(struct ObjectSpriteImage, pivot_x, 0x28);
AM_FIELD_AT(struct ObjectSpriteImage, transparent_index, 0x38);
AM_FIELD_AT(struct ObjectSpriteImage, flags, 0x3a);
AM_FIELD_AT(struct ObjectSpriteImage, rle_format, 0x3c);
AM_STATIC_ASSERT(sizeof(struct ObjectSpriteImage) == 0x48, "ObjE4Image");

struct GridCellLink;
struct CellGrid {
    int32_t row_width;
    int32_t row_count;
    int32_t shift;
    int32_t row_shift;
    struct GridCellLink **cell_heads;
};
AM_FIELD_AT(struct CellGrid, row_width, 0x0);
AM_FIELD_AT(struct CellGrid, shift, 0x8);
AM_FIELD_AT(struct CellGrid, row_shift, 0xc);
AM_FIELD_AT(struct CellGrid, cell_heads, 0x10);
AM_STATIC_ASSERT(sizeof(struct CellGrid) == 0x14, "stride of CreateObject's list heads");

struct Sprite;
struct GridCellLink {
    struct Sprite *owner;
    struct GridCellLink *previous;
    struct GridCellLink *next;
    int32_t cell_index;
};
AM_STATIC_ASSERT(sizeof(struct GridCellLink) == 0x10, "CreateObject: stride 0x10");

struct CellByteMap {
    struct tagRECT cell_bounds;
    int8_t *cell_bytes;
};

struct CellMask {
    int32_t first_column;
    int32_t first_row;
    int32_t end_column;
    int32_t end_row;
    uint8_t cell_flags[0x800];
};
AM_STATIC_ASSERT(sizeof(struct CellMask) == 0x810, "CellMask810");

struct DeferredAreaDamage {
    int16_t point[2];
    int16_t damage_type;
    uint8_t unknown_0x006[2];
    uint32_t area_bounds;
    int32_t damage_scale;
    uint32_t excluded_object;
    uint32_t explosion_sequence;
    int32_t sound_id;
};
AM_STATIC_ASSERT(sizeof(struct DeferredAreaDamage) == 0x1c, "0x434db0: allocation size");

struct SavedObjectRecord {
    uint32_t object_id;
    uint16_t hit_points;
    uint16_t unknown_0x006;
    uint32_t animation_state;
    uint32_t packed_position;
    uint32_t placed_position;
    union {
        uint32_t flags_and_ammo;
        struct {
            uint8_t object_flags;
            uint8_t relink_flags;
            uint16_t ammo_count;
        };
    };
    union {
        uint32_t saved_object_dword;
        uint8_t saved_object_byte;
    };
    AM_METHODS(SavedObjectRecord)
};
AM_STATIC_ASSERT(sizeof(struct SavedObjectRecord) == 0x1c, "0x46b750 input");

struct Sprite {
    uint32_t flags;
    struct ObjectSpriteImage *current_image;
    uint32_t draw_or_sound_word;
    union {
        int32_t message_id;
        struct Trooper *unit;
        struct Sarge *linked_unit;
    };
    union {
        uint32_t packed_point;
        struct {
            int16_t x;
            int16_t y;
        };
    };
    int32_t previous_point;
    union {
        int32_t fourth_message_sound;
        struct {
            int16_t height;
            int16_t previous_height;
        };
    };
    int32_t rect_left;
    int32_t rect_top;
    int32_t rect_right;
    int32_t rect_bottom;
    int16_t grid_link_count;
    uint8_t unknown_0x02e[2];
    struct GridCellLink *cell_nodes;
    struct ObjectSpriteImage *previous_image;
    int32_t grid_type;
    uint16_t draw_order;
    uint8_t mission_token_buffer[0x32];
    int32_t linked_grid_type;
    uint16_t time_ms;
    uint8_t unknown_0x076[2];
    struct DeferredAreaDamage *deferred_damage;
    struct ObjectSpriteImage *images;
    int16_t *sequence_table;
    struct AnimationSequence *current_sequence;
    struct AnimationFrame *frames;
    int32_t frame_start_ms;
    int32_t move_stamp_ms;
    int16_t frame_elapsed_ms;
    int16_t frame_index;
    int16_t sequence_id;
    int16_t direction_index;
    int16_t direction_slot;
    int16_t next_sequence_id;
    int16_t target_angle;
    int16_t saved_speed;
    uint8_t unknown_0x0a4[0x8];
    int16_t speed;
    int16_t step_x;
    int16_t step_y;
    int16_t height_velocity;
    int16_t step_distance;
    int16_t step_timer_ms;
    union {
        int32_t x_motion_state;
        float x_fraction;
        struct {
            int16_t x_motion_word;
            int16_t signed_sprite_word;
        };
    };
    union {
        int32_t y_motion_state;
        float y_fraction;
    };
    union {
        int32_t launch_reset_word;
        float height_fraction;
    };
    int16_t pivot_to_left;
    int16_t pivot_to_top;
    int16_t pivot_to_right;
    int16_t pivot_to_bottom;
    int16_t callback_sequence_id;
    int16_t callback_frame;
    void (Sprite::*frame_callback)(void);
    struct Sprite *next;
    union {
        int32_t chain_root;
        struct Sprite *parent;
    };
    uint8_t speed_mode;
    uint8_t unknown_0x0dd;
    uint8_t unknown_0x0de[0x2];
    int32_t sound_handle;
    AM_METHODS(Sprite)
};
AM_FIELD_AT(struct Sprite, flags, 0x0);
AM_FIELD_AT(struct Sprite, current_image, 0x4);
AM_FIELD_AT(struct Sprite, draw_or_sound_word, 0x8);
AM_FIELD_AT(struct Sprite, message_id, 0xc);
AM_FIELD_AT(struct Sprite, x, 0x10);
AM_FIELD_AT(struct Sprite, y, 0x12);
AM_FIELD_AT(struct Sprite, previous_point, 0x14);
AM_FIELD_AT(struct Sprite, height, 0x18);
AM_FIELD_AT(struct Sprite, previous_height, 0x1a);
AM_FIELD_AT(struct Sprite, images, 0x7c);
AM_FIELD_AT(struct Sprite, time_ms, 0x74);
AM_FIELD_AT(struct Sprite, deferred_damage, 0x78);
AM_FIELD_AT(struct Sprite, sequence_table, 0x80);
AM_FIELD_AT(struct Sprite, current_sequence, 0x84);
AM_FIELD_AT(struct Sprite, frames, 0x88);
AM_FIELD_AT(struct Sprite, frame_start_ms, 0x8c);
AM_FIELD_AT(struct Sprite, move_stamp_ms, 0x90);
AM_FIELD_AT(struct Sprite, frame_elapsed_ms, 0x94);
AM_FIELD_AT(struct Sprite, frame_index, 0x96);
AM_FIELD_AT(struct Sprite, sequence_id, 0x98);
AM_FIELD_AT(struct Sprite, direction_index, 0x9a);
AM_FIELD_AT(struct Sprite, direction_slot, 0x9c);
AM_FIELD_AT(struct Sprite, next_sequence_id, 0x9e);
AM_FIELD_AT(struct Sprite, target_angle, 0xa0);
AM_FIELD_AT(struct Sprite, saved_speed, 0xa2);
AM_FIELD_AT(struct Sprite, speed, 0xac);
AM_FIELD_AT(struct Sprite, step_x, 0xae);
AM_FIELD_AT(struct Sprite, step_y, 0xb0);
AM_FIELD_AT(struct Sprite, height_velocity, 0xb2);
AM_FIELD_AT(struct Sprite, step_distance, 0xb4);
AM_FIELD_AT(struct Sprite, x_motion_state, 0xb8);
AM_FIELD_AT(struct Sprite, signed_sprite_word, 0xba);
AM_FIELD_AT(struct Sprite, y_motion_state, 0xbc);
AM_FIELD_AT(struct Sprite, launch_reset_word, 0xc0);
AM_FIELD_AT(struct Sprite, pivot_to_left, 0xc4);
AM_FIELD_AT(struct Sprite, pivot_to_top, 0xc6);
AM_FIELD_AT(struct Sprite, pivot_to_right, 0xc8);
AM_FIELD_AT(struct Sprite, pivot_to_bottom, 0xca);
AM_FIELD_AT(struct Sprite, callback_sequence_id, 0xcc);
AM_FIELD_AT(struct Sprite, callback_frame, 0xce);
AM_FIELD_AT(struct Sprite, frame_callback, 0xd0);
AM_FIELD_AT(struct Sprite, next, 0xd4);
AM_FIELD_AT(struct Sprite, chain_root, 0xd8);
AM_FIELD_AT(struct Sprite, speed_mode, 0xdc);
AM_FIELD_AT(struct Sprite, sound_handle, 0xe0);
AM_FIELD_AT(struct Sprite, previous_image, 0x34);
AM_STATIC_ASSERT(sizeof(struct Sprite) == 0xe4, "ObjE4");

struct KeyDispatchEntry {
    uint32_t key_min;
    uint32_t key_max;
    void (AM_FASTCALL *handler)(uint32_t value, uint32_t arg);
    uint32_t modifier_bits;
};
AM_STATIC_ASSERT(sizeof(struct KeyDispatchEntry) == 0x10, "KeyDispatchEntry");

struct FootprintMask {
    int16_t origin_x;
    int16_t origin_y;
    uint16_t row_bits[16];
};
AM_STATIC_ASSERT(sizeof(struct FootprintMask) == 0x24, "Mask16");

struct TargetNode;

struct VehicleTypeRecord {
    int32_t weapon_type;
    uint8_t unknown_0x004[4];
    uint16_t hit_points;
    int16_t acceleration_divisor;
    int16_t mode_divisor;
    int16_t deceleration_divisor;
    uint8_t unknown_0x010[2];
    int16_t forward_speed_limit;
    int16_t reverse_speed_limit;
    uint8_t unknown_0x016[2];
    int16_t weapon_count;
    uint8_t unknown_0x01a[0xa];
    uint16_t collision_weight;
    uint16_t damage_resistance;
};
AM_FIELD_AT(struct VehicleTypeRecord, hit_points, 0x08);
AM_FIELD_AT(struct VehicleTypeRecord, forward_speed_limit, 0x12);
AM_FIELD_AT(struct VehicleTypeRecord, weapon_count, 0x18);
AM_FIELD_AT(struct VehicleTypeRecord, collision_weight, 0x24);
AM_STATIC_ASSERT(sizeof(struct VehicleTypeRecord) == 0x28, "VehicleTypeRecord");

struct Record4f7310 {
    uint16_t word_table[16];
};
AM_STATIC_ASSERT(sizeof(struct Record4f7310) == 0x20, "VehicleSpriteTypeRecord");

struct VehiclePathState;

struct Vehicle {
    uint32_t object_id;
    union {
        uint32_t packed_point;
        int16_t position[2];
    };
    int16_t direction;
    uint8_t unknown_0x00a[2];
    uint32_t cell_index;
    uint8_t unknown_0x010[4];
    uint16_t previous_angle;
    uint16_t unknown_0x016;
    uint32_t previous_cell;
    uint16_t hit_points;
    uint16_t max_hit_points;
    struct Weapon *weapon;
    uint8_t visibility_flags;
    uint8_t fire_range;
    uint8_t unknown_0x026[2];
    uint16_t fire_angle;
    uint8_t unknown_0x02a[2];
    struct TargetNode *target_node;
    uint8_t unknown_0x030[0x2c];
    const char *mission_string;
    uint8_t unknown_0x060[8];
    uint32_t deployment_state;
    int16_t deploy_position[2];
    int16_t deploy_angle;
    uint8_t unknown_0x072[2];
    uint8_t embedded_obj[0x28];
    struct Sprite *sprites;
    struct Record4f7310 *type_record;
    uint8_t unknown_0x0a4[4];
    int32_t sound_handle;
    int32_t acceleration_divisor;
    int32_t reverse_acceleration_divisor;
    int32_t deceleration_divisor;
    int16_t requested_speed;
    int16_t current_speed;
    int16_t angle_delta;
    int16_t forward_speed_limit;
    int16_t reverse_speed_limit;
    int16_t turret_angle;
    union {
        uint16_t collision_damage;
        int16_t collision_weight;
    };
    union {
        uint16_t damage_resistance;
        int16_t damage_reduction;
    };
    uint8_t unknown_0x0c8;
    uint8_t use_second_sprite;
    uint8_t unknown_0x0ca[0xe];
    uint32_t steering_timer_ms;
    uint32_t turret_timer_ms;
    struct VehiclePathState *router;
    union {
        uint32_t target_position;
        struct {
            uint16_t order_target;
            int16_t target_point_y;
        };
    };
    uint32_t collision_mode;
    uint32_t collision_reset_pending;
    uint32_t health_threshold_mode;
    uint32_t aim_mode_with_target;
    uint32_t aim_mode_without_target;
    uint8_t unknown_0x0fc[4];
    int32_t pending_event_id;
    int32_t pending_event_type;
    uint32_t retry_deadline;
    uint32_t collision_count;
    struct FootprintMask footprint_mask;
    uint32_t deploy_reset_word;
    uint16_t message_word;
    int16_t override_speed;
    int16_t secondary_sprite_angle;
    int16_t sprite_angle;
    union {
        uint32_t override_point;
        int16_t signed_coords[2];
    };
    uint16_t previous_speed;
    uint16_t previous_turret_angle;
    uint16_t footprint_state;
    int16_t saved_collision_count;
    struct Sarge *driver;
    uint32_t next_override_time;
    uint32_t action;
    uint32_t stored_position;
    AM_METHODS(Vehicle)
};
AM_FIELD_AT(struct Vehicle, target_node, 0x2c);
AM_FIELD_AT(struct Vehicle, sprites, 0x9c);
AM_FIELD_AT(struct Vehicle, sound_handle, 0xa8);
AM_FIELD_AT(struct Vehicle, angle_delta, 0xbc);
AM_FIELD_AT(struct Vehicle, collision_damage, 0xc4);
AM_FIELD_AT(struct Vehicle, damage_resistance, 0xc6);
AM_FIELD_AT(struct Vehicle, deploy_reset_word, 0x134);
AM_FIELD_AT(struct Vehicle, router, 0xe0);
AM_FIELD_AT(struct Vehicle, order_target, 0xe4);
AM_FIELD_AT(struct Vehicle, collision_reset_pending, 0xec);
AM_FIELD_AT(struct Vehicle, pending_event_id, 0x100);
AM_FIELD_AT(struct Vehicle, pending_event_type, 0x104);
AM_FIELD_AT(struct Vehicle, turret_angle, 0xc2);
AM_FIELD_AT(struct Vehicle, footprint_mask, 0x110);
AM_FIELD_AT(struct Vehicle, override_point, 0x140);
AM_FIELD_AT(struct Vehicle, footprint_state, 0x148);
AM_FIELD_AT(struct Vehicle, driver, 0x14c);
AM_FIELD_AT(struct Vehicle, next_override_time, 0x150);
AM_FIELD_AT(struct Vehicle, stored_position, 0x158);

struct ViewportShakeEntry {
    int32_t duration;
    int32_t velocity_x;
    int32_t velocity_y;
    int32_t amplitude;
};
AM_STATIC_ASSERT(sizeof(struct ViewportShakeEntry) == 0x10, "ViewportShakeEntry");

struct TargetOwner {
    int32_t object_id;
    uint32_t point;
    uint8_t unknown_0x008[0x14];
    int16_t hit_points;
    uint8_t unknown_0x01e[0x0e];
    void *node;
};
AM_FIELD_AT(struct TargetOwner, point, 0x04);
AM_FIELD_AT(struct TargetOwner, hit_points, 0x1c);
AM_FIELD_AT(struct TargetOwner, node, 0x2c);

struct TargetNode {
    struct TargetNode *next_in_army;
    uint32_t type;
    union {
        uint32_t flags;
        struct TargetNode *list_link;
    };
    struct TargetOwner *owner;
    struct TargetNode *target;
    struct TargetNode *candidate;
    uint8_t unknown_0x018[0x6];
    uint16_t first_type_parameter;
    uint16_t second_type_parameter;
    uint16_t targeter_count;
    struct TargetNode *targeters[1];
    AM_METHODS(TargetNode)
};
AM_FIELD_AT(struct TargetNode, type, 0x04);
AM_FIELD_AT(struct TargetNode, flags, 0x08);
AM_FIELD_AT(struct TargetNode, owner, 0x0c);
AM_FIELD_AT(struct TargetNode, first_type_parameter, 0x1e);
AM_FIELD_AT(struct TargetNode, second_type_parameter, 0x20);
AM_FIELD_AT(struct TargetNode, targeter_count, 0x22);
AM_FIELD_AT(struct TargetNode, targeters, 0x24);

struct GridCell {
    uint32_t padding_0x000;
    uint32_t padding_0x004;
    union {
        struct TargetNode *first_target_node;
        struct Sarge *first_object;
    };
};
AM_FIELD_AT(struct GridCell, first_target_node, 0x08);
AM_STATIC_ASSERT(sizeof(struct GridCell) == 0x0c, "GridCell");

struct BitmapCacheEntry {
    char name[0x20];
    struct ConvertedBitmap bitmap;
    int32_t reference_count;
    int32_t load_result;
    void *cached_shadow_data;
    void *mask_pixels;
    uint32_t aux_rect[4];
    uint8_t has_aux_rect;
    uint8_t unknown_0x05d[3];
    uint32_t requested_flags;
};
AM_FIELD_AT(struct BitmapCacheEntry, bitmap, 0x20);
AM_FIELD_AT(struct BitmapCacheEntry, reference_count, 0x3c);
AM_FIELD_AT(struct BitmapCacheEntry, load_result, 0x40);
AM_FIELD_AT(struct BitmapCacheEntry, requested_flags, 0x60);
AM_STATIC_ASSERT(sizeof(struct BitmapCacheEntry) == 0x64, "0x413766: rep stos 0x19 dwords");

struct Message425330 {
    uint16_t length;
    int16_t message_code;
    uint32_t object_id;
    AM_METHODS(Message425330)
};

struct ObjectMessagePointPayload {
    struct Message425330 header;
    int32_t override_point;
    union {
        uint16_t position_x_word;
        uint32_t position_dword;
        struct {
            uint16_t position_x;
            uint16_t position_y;
        };
    };
    union {
        uint16_t speed_word;
        int32_t action_dword;
        struct {
            uint16_t override_speed;
            uint8_t sprite_angle;
            uint8_t secondary_sprite_angle;
        };
    };
};
AM_FIELD_AT(struct Message425330, message_code, 0x2);
AM_FIELD_AT(struct Message425330, object_id, 0x4);
AM_STATIC_ASSERT(sizeof(struct Message425330) == 8, "8-byte message header");
AM_FIELD_AT(struct ObjectMessagePointPayload, override_point, 0x8);
AM_FIELD_AT(struct ObjectMessagePointPayload, position_x_word, 0xc);
AM_FIELD_AT(struct ObjectMessagePointPayload, position_y, 0xe);
AM_FIELD_AT(struct ObjectMessagePointPayload, speed_word, 0x10);
AM_FIELD_AT(struct ObjectMessagePointPayload, sprite_angle, 0x12);
AM_STATIC_ASSERT(sizeof(struct ObjectMessagePointPayload) == 0x14, "0x44b2b0: 20-byte message (len 0x14)");
struct PlayerControlMessage {
    uint32_t dispatch_code;
    uint32_t padding_0x004;
    uint32_t player_flag;
};
AM_FIELD_AT(struct PlayerControlMessage, player_flag, 0x8);

struct PlayerEnumerationName {
    uint32_t padding_0x000;
    uint32_t padding_0x004;
    const char *army_name;
};
AM_FIELD_AT(struct PlayerEnumerationName, army_name, 0x8);

struct MapObjectDamage {
    uint32_t position;
    int16_t damage;
    uint8_t damage_type;
    uint8_t unknown_0x00f;
    uint32_t attacker_id;
};
struct TrooperDamage {
    uint32_t attacker_id;
    uint16_t position_x;
    uint16_t position_y;
    uint16_t damage;
    uint8_t damage_type;
};
struct ObjectSoundMessage {
    uint32_t padding_0x008;
    uint16_t position_x;
    uint16_t position_y;
    uint32_t sound_id;
    uint8_t explosion_sequence;
    uint8_t defer_sound;
};
struct ArmyDeployPosition {
    int16_t x;
    int16_t y;
    int16_t angle;
};
struct Message4346e0_k2_cd {
    uint32_t target_id;
    uint32_t argument;
    uint32_t position;
    uint8_t direction_byte;
};
struct ArmyObjectDamage {
    uint32_t attacker_id;
    uint16_t position_x;
    uint16_t position_y;
    int16_t damage;
    uint8_t damage_type;
};
struct ArmyObjectAction {
    uint32_t linked_object_id;
    uint32_t action;
    uint32_t position;
    union {
        uint8_t direction;
        uint16_t weapon_count;
    };
};
struct ArmyObjectUpdate {
    uint32_t position;
    uint8_t fire_angle_div16;
    uint8_t fire_range;
    uint8_t weapon_type;
    uint8_t direction;
    uint8_t action;
    uint8_t weapon_index;
    uint16_t health;
};
struct ArmyObjectKill {
    uint32_t killer_army;
    uint32_t position;
    uint32_t action;
};
struct Message4346e0_k6_c19 {
    uint32_t target_id;
    uint32_t position;
    uint32_t mode;
    uint16_t weapon_use_count;
};
#pragma pack(push, 1)
struct ArmyCounterEvent {
    int8_t counter_type;
    uint8_t pad_0x009;
    uint32_t event_argument;
};
#pragma pack(pop)
struct ObjectMessage {
    uint16_t length;
    int16_t message_code;
    uint32_t object_id;
    union {
        struct MapObjectDamage obj_c6;
        struct TrooperDamage unit;
        struct ObjectSoundMessage k4;
        struct ArmyDeployPosition k2_cc;
        struct Message4346e0_k2_cd k2_cd;
        struct ArmyObjectDamage k6_c1;
        struct ArmyObjectAction k6_c17;
        struct Message4346e0_k6_c19 k6_c19;
        struct ArmyObjectKill k6_14;
        struct ArmyObjectUpdate k6_16;
        struct ArmyCounterEvent k6_1a;
    } payload;
    AM_METHODS(ObjectMessage)
};
AM_FIELD_AT(struct ObjectMessage, object_id, 0x4);
AM_FIELD_AT(struct ObjectMessage, payload, 0x8);
AM_FIELD_AT(struct ObjectMessage, payload.obj_c6.damage_type, 0xe);
AM_FIELD_AT(struct ObjectMessage, payload.obj_c6.attacker_id, 0x10);
AM_FIELD_AT(struct ObjectMessage, payload.unit.damage_type, 0x12);
AM_FIELD_AT(struct ObjectMessage, payload.k4.defer_sound, 0x15);
AM_FIELD_AT(struct ObjectMessage, payload.k2_cc.x, 0x8);
AM_FIELD_AT(struct ObjectMessage, payload.k2_cc.y, 0xa);
AM_FIELD_AT(struct ObjectMessage, payload.k2_cc.angle, 0xc);
AM_FIELD_AT(struct ObjectMessage, payload.k6_c1.attacker_id, 0x8);
AM_FIELD_AT(struct ObjectMessage, payload.k6_c1.position_x, 0xc);
AM_FIELD_AT(struct ObjectMessage, payload.k6_c1.position_y, 0xe);
AM_FIELD_AT(struct ObjectMessage, payload.k6_c1.damage, 0x10);
AM_FIELD_AT(struct ObjectMessage, payload.k6_c1.damage_type, 0x12);
AM_FIELD_AT(struct ObjectMessage, payload.k6_c17.linked_object_id, 0x8);
AM_FIELD_AT(struct ObjectMessage, payload.k6_c17.action, 0xc);
AM_FIELD_AT(struct ObjectMessage, payload.k6_c17.position, 0x10);
AM_FIELD_AT(struct ObjectMessage, payload.k6_c17.direction, 0x14);
AM_FIELD_AT(struct ObjectMessage, payload.k6_c19.target_id, 0x8);
AM_FIELD_AT(struct ObjectMessage, payload.k6_c19.position, 0xc);
AM_FIELD_AT(struct ObjectMessage, payload.k6_c19.mode, 0x10);
AM_FIELD_AT(struct ObjectMessage, payload.k6_c19.weapon_use_count, 0x14);
AM_FIELD_AT(struct ObjectMessage, payload.k6_14.killer_army, 0x8);
AM_FIELD_AT(struct ObjectMessage, payload.k6_14.position, 0xc);
AM_FIELD_AT(struct ObjectMessage, payload.k6_14.action, 0x10);
AM_FIELD_AT(struct ObjectMessage, payload.k6_1a.counter_type, 0x8);
AM_FIELD_AT(struct ObjectMessage, payload.k6_1a.event_argument, 0xa);

struct MapPadList {
    int8_t pad_count;
    uint8_t unknown_0x001;
    int16_t pad_indices[16];
};
AM_STATIC_ASSERT(sizeof(struct MapPadList) == 0x22, "ScriptPadMapEntry");

struct ScriptPad {
    int16_t pad_index;
    int16_t map_pad_number;
    int8_t has_count_condition;
    uint8_t unknown_0x005;
    int16_t required_count;
    uint32_t filter_flag;
    uint8_t relation_code;
    uint8_t unknown_0x00d;
    int16_t enter_delay;
    int16_t exit_delay;
    uint8_t unknown_0x012[2];
    uint32_t pending_enter_id;
    uint32_t pending_exit_id;
    uint32_t occupant_count;
    uint8_t condition_met;
    uint8_t unknown_0x021[3];
};
AM_FIELD_AT(struct ScriptPad, filter_flag, 0x8);
AM_FIELD_AT(struct ScriptPad, exit_delay, 0x10);
AM_FIELD_AT(struct ScriptPad, occupant_count, 0x1c);
AM_FIELD_AT(struct ScriptPad, condition_met, 0x20);
AM_STATIC_ASSERT(sizeof(struct ScriptPad) == 0x24, "ScriptPad");

struct PadList {
    int8_t pad_count;
    uint8_t unknown_0x001;
    int16_t pad_indices[16];
};
AM_FIELD_AT(struct PadList, pad_indices, 0x2);
AM_STATIC_ASSERT(sizeof(struct PadList) == 0x22, "ScriptPadList");

struct ObjectDamageSounds {
    int32_t sound_id_event_0;
    int32_t sound_id_event_1;
    uint8_t unknown_0x8[4];
};
AM_STATIC_ASSERT(sizeof(struct ObjectDamageSounds) == 0xc, "KindSoundPair");

struct MapObject {
    uint32_t object_id;
    union {
        uint32_t packed_position;
        struct {
            int16_t x;
            int16_t y;
        };
    };
    int16_t angle;
    uint8_t unknown_0x00a[2];
    uint32_t cell_index;
    uint8_t unknown_0x010[0xc];
    int16_t hit_points;
    int16_t max_hit_points;
    struct Weapon *weapon;
    uint8_t unknown_0x024;
    uint8_t direction;
    uint8_t unknown_0x026[2];
    int16_t shot_distance;
    uint8_t unknown_0x02a[6];
    struct MapObject *target;
    uint8_t unknown_0x034[0x24];
    uint32_t script_item_number;
    char *name;
    uint8_t unknown_0x060[8];
    int16_t type;
    int16_t subtype;
    int16_t animation_index;
    int8_t army_list_class;
    uint8_t cell_increment;
    uint8_t pickup_flags;
    uint8_t carry_flags;
    uint8_t group_quantity;
    uint8_t relative_height;
    int8_t army_index;
    uint8_t hit_count;
    int8_t animation_frame;
    uint8_t cell_trace_value;
    uint8_t hit_threshold;
    uint8_t damage_reduction;
    uint8_t peer_selector;
    uint8_t unknown_0x07b;
    uint32_t embedded_sprite;
    struct ObjectSpriteImage *image;
    uint32_t sprite_word;
    uint8_t unknown_0x088[4];
    union {
        uint32_t placed_position;
        struct {
            int16_t position_x;
            int16_t position_y;
        };
    };
    uint8_t unknown_0x090[0x8];
    int32_t rect_left;
    int32_t rect_top;
    int32_t rect_right;
    int32_t rect_bottom;
    uint8_t unknown_0x0a8[0x10];
    int16_t record_key;
    uint8_t unknown_0x0ba[2];
    struct MapObject *next_peer;
    struct MapObject *previous_object;
    union {
        int32_t object;
        struct ScriptAnimator *animator;
    };
    uint32_t layer;
    uint32_t drop_time;
    AM_METHODS(MapObject)
};
AM_FIELD_AT(struct MapObject, weapon, 0x20);
AM_FIELD_AT(struct MapObject, type, 0x68);
AM_FIELD_AT(struct MapObject, pickup_flags, 0x70);
AM_FIELD_AT(struct MapObject, army_index, 0x74);
AM_FIELD_AT(struct MapObject, embedded_sprite, 0x7c);
AM_FIELD_AT(struct MapObject, position_x, 0x8c);
AM_FIELD_AT(struct MapObject, record_key, 0xb8);
AM_FIELD_AT(struct MapObject, layer, 0xc8);
AM_FIELD_AT(struct MapObject, drop_time, 0xcc);
AM_FIELD_AT(struct MapObject, name, 0x5c);
AM_STATIC_ASSERT(sizeof(struct MapObject) == 0xd0, "MapObject");

struct MaskedMapObject {
    struct MapObject object_record;
    struct FootprintMask footprint_mask;
};
AM_STATIC_ASSERT(sizeof(struct MaskedMapObject) == 0xf4, "MapObjectWithMask");

struct SpriteSortNode {
    struct Sprite *object;
    struct SpriteSortNode *previous;
    struct SpriteSortNode *next;
};
AM_STATIC_ASSERT(sizeof(struct SpriteSortNode) == 0xc, "ObjE4SortNode");

struct ObjectAnimation {
    int16_t base_image_count;
    int16_t frame_count;
    int16_t frame_duration_ms;
    uint8_t unknown_0x006[2];
    struct ObjectSpriteImage *images;
};
AM_STATIC_ASSERT(sizeof(struct ObjectAnimation) == 0xc, "0x40da26: stride 12");

struct ActiveAnimation {
    struct MapObject *map_object;
    int16_t frame_index;
    int16_t elapsed_ms;
};
AM_STATIC_ASSERT(sizeof(struct ActiveAnimation) == 8, "0x40da9f: add esi, 8");

struct ObjectHeader {
    uint32_t object_id;
    union {
        uint32_t position;
        int16_t xy[2];
        struct {
            int16_t x;
            int16_t y;
        };
    };
    int16_t facing_angle;
    uint8_t unknown_0x00a[2];
    int32_t cell_index;
    uint32_t stored_position;
    int16_t stored_facing_angle;
    uint8_t unknown_0x016[2];
    int32_t stored_cell;
    AM_METHODS(ObjectHeader)
};
AM_FIELD_AT(struct ObjectHeader, x, 0x04);
AM_FIELD_AT(struct ObjectHeader, y, 0x06);
AM_FIELD_AT(struct ObjectHeader, cell_index, 0x0c);
AM_FIELD_AT(struct ObjectHeader, stored_cell, 0x18);
AM_STATIC_ASSERT(sizeof(struct ObjectHeader) == 0x1c, "ObjHead");

struct GridObject {
    struct ObjectHeader first_hit;
    uint16_t hit_points;
    uint8_t unknown_0x01e[0x42];
    struct GridObject *next_hit;
    int16_t overlap_scale;
    uint8_t unknown_0x066[2];
    uint16_t type;
    uint16_t subtype;
    uint8_t unknown_0x06c[3];
    union {
        uint8_t height_gate;
        int8_t height_gate_signed;
    };
    uint8_t unknown_0x070[3];
    uint8_t height;
    uint8_t unknown_0x074[4];
    uint8_t hit_threshold;
};
AM_FIELD_AT(struct GridObject, next_hit, 0x60);
AM_FIELD_AT(struct GridObject, overlap_scale, 0x64);
AM_FIELD_AT(struct GridObject, subtype, 0x6a);
AM_FIELD_AT(struct GridObject, hit_threshold, 0x78);

struct ImageSequence {
    int32_t frame_count;
    struct ObjectSpriteImage **frame_images;
    uint8_t unknown_0x008[0x18];
};
AM_STATIC_ASSERT(sizeof(struct ImageSequence) == 0x20, "0x44ca3c: shl eax,5");

struct EffectSlot {
    uint32_t type;
    union {
        uint32_t image_set;
        uint8_t image_set_byte;
    };
    uint32_t frame_index;
    uint32_t elapsed_ms;
    uint32_t step_counter;
    union {
        uint32_t x_step_word;
        struct {
            uint16_t x_step;
            uint16_t unknown_0x016;
        };
    };
    union {
        uint32_t y_step_word;
        struct {
            uint16_t y_step;
            uint16_t unknown_0x01a;
        };
    };
    uint32_t expiry_threshold;
    struct Sprite *sprite;
    uint8_t unknown_0x024[4];
    uint32_t owner_id;
    int16_t slot_index;
    int16_t previous_index;
    int16_t next_index;
    uint8_t unknown_0x032[2];
};
AM_FIELD_AT(struct EffectSlot, frame_index, 0x08);
AM_FIELD_AT(struct EffectSlot, elapsed_ms, 0x0c);
AM_FIELD_AT(struct EffectSlot, x_step, 0x14);
AM_FIELD_AT(struct EffectSlot, y_step, 0x18);
AM_FIELD_AT(struct EffectSlot, expiry_threshold, 0x1c);
AM_FIELD_AT(struct EffectSlot, sprite, 0x20);
AM_FIELD_AT(struct EffectSlot, slot_index, 0x2c);
AM_FIELD_AT(struct EffectSlot, previous_index, 0x2e);
AM_FIELD_AT(struct EffectSlot, next_index, 0x30);
AM_STATIC_ASSERT(sizeof(struct EffectSlot) == 0x34, "0x44e900: stride 0x34");

struct EffectPool {
    int32_t last_slot_index;
    int32_t tail_index;
    int32_t capacity;
    int32_t compaction_headroom;
    struct EffectSlot *slots;
    AM_METHODS(EffectPool)
};
AM_FIELD_AT(struct EffectPool, last_slot_index, 0x00);
AM_FIELD_AT(struct EffectPool, tail_index, 0x04);
AM_FIELD_AT(struct EffectPool, capacity, 0x08);
AM_FIELD_AT(struct EffectPool, compaction_headroom, 0x0c);
AM_FIELD_AT(struct EffectPool, slots, 0x10);

struct SightedObject {
    struct ObjectHeader header;
    uint16_t hit_points;
    int16_t max_hit_points;
    uint8_t unknown_0x020[0x10];
    uint32_t sighting_times[8];
    uint8_t unknown_0x050[8];
    uint32_t event_id;
    uint8_t unknown_0x05c[0x14];
    uint8_t damage_flags;
    uint8_t unknown_0x071[0x53];
    int32_t state_animator;
    AM_METHODS(SightedObject)
};
AM_FIELD_AT(struct SightedObject, max_hit_points, 0x1e);
AM_FIELD_AT(struct SightedObject, sighting_times, 0x30);
AM_FIELD_AT(struct SightedObject, event_id, 0x58);
AM_FIELD_AT(struct SightedObject, damage_flags, 0x70);
AM_FIELD_AT(struct SightedObject, state_animator, 0xc4);

struct MarkerObject {
    struct ObjectHeader object_head;
    uint8_t unknown_0x01c[8];
    uint8_t visibility_flags;
};

struct MapMarker {
    void *object;
    uint8_t object_type;
    int8_t army_slot;
    uint8_t visible;
    uint8_t unknown_0x007;
    uint16_t screen_x;
    uint16_t screen_y;
    uint32_t blink_deadline;
    uint8_t blink_phase;
    uint8_t unknown_0x011[3];
};
AM_STATIC_ASSERT(sizeof(struct MapMarker) == 0x14, "entry stride at 0x439246");

struct MarkerRgb {
    uint8_t red;
    uint8_t unknown_0x001[3];
    uint8_t green;
    uint8_t unknown_0x005[3];
    uint8_t blue;
    uint8_t unknown_0x009[0x1b];
};
AM_STATIC_ASSERT(sizeof(struct MarkerRgb) == 0x24, "MarkerRgb stride at 0x43891b");

struct MapView {
    uint32_t image_state;
    union {
        struct Image image;
        struct {
            uint8_t unknown_0x004[0x13];
            uint8_t unknown_0x017[2];
            uint8_t unknown_0x019[0xb];
            int32_t image_width;
            int32_t image_height;
            uint8_t unknown_0x02c[0x20];
        };
    };
    float scale_x;
    float scale_y;
    int32_t marker_count;
    struct MapMarker *markers;
    int16_t origin_x;
    int16_t origin_y;
    AM_METHODS(MapView)
};
AM_FIELD_AT(struct MapView, image, 0x04);
AM_STATIC_ASSERT(sizeof(struct MapView) == 0x60, "0x4385d0: malloc(0x60)");

struct DamageableObject {
    uint32_t object_id;
    int16_t position[2];
    int16_t direction;
    uint8_t unknown_0x00a[0x12];
    int16_t hit_points;
    int16_t max_hit_points;
    struct Weapon *current_weapon;
    uint8_t unknown_0x024[0x44];
    int32_t death_action;
    uint8_t unknown_0x06c[7];
    uint8_t relative_height;
    int32_t death_direction;
    uint8_t unknown_0x078[0x20];
    int32_t rect_left;
    int32_t rect_top;
    int32_t rect_right;
    int32_t rect_bottom;
    uint8_t unknown_0x0a8[0x1c0];
    struct ActionState *action_state;
    uint8_t unknown_0x26c[0x70];
    int32_t damage_disabled;
    uint8_t unknown_0x2e0[0xc];
    uint32_t hit_sfx_handle;
    uint8_t unknown_0x2f0[4];
    int32_t low_health_sfx;
};
AM_FIELD_AT(struct DamageableObject, rect_left, 0x98);
AM_FIELD_AT(struct DamageableObject, hit_points, 0x1c);
AM_FIELD_AT(struct DamageableObject, death_action, 0x68);
AM_FIELD_AT(struct DamageableObject, action_state, 0x268);
AM_FIELD_AT(struct DamageableObject, low_health_sfx, 0x2f4);

struct SmackerHandle {
    uint8_t unknown_0x000[0x04];
    uint32_t width;
    uint32_t height;
    uint32_t last_frame;
    uint8_t unknown_0x010[0x58];
    uint32_t palette_changed;
    union {
        struct {
            uint8_t unknown_0x06c[0x308];
            uint32_t frame_index;
        };
        struct {
            uint8_t unknown_0x06c_alt[0x1e];
            uint8_t frame_bytes[0xb00];
        };
    };
};
AM_FIELD_AT(struct SmackerHandle, width, 0x04);
AM_FIELD_AT(struct SmackerHandle, height, 0x08);
AM_FIELD_AT(struct SmackerHandle, last_frame, 0x0c);
AM_FIELD_AT(struct SmackerHandle, palette_changed, 0x68);
AM_FIELD_AT(struct SmackerHandle, frame_index, 0x374);

struct MoviePlayer;
struct SmackMovieVtable {
    uint32_t (MoviePlayer::*slot_0x00)(void);
};
struct MoviePlayer {
    const struct SmackMovieVtable *vtable;
    IDirectDrawSurface *frame_surface;
    int32_t timer_running;
    int32_t playing;
    int32_t use_requested_size;
    int32_t frame_pending;
    uint32_t open_option;
    struct SmackerHandle *smacker_handle;
    int32_t zero_initialized;
    uint32_t surface_type;
    uint32_t timer_id;
    char path[0x80];
    int32_t rectangle_left;
    int32_t rectangle_top;
    int32_t rectangle_right;
    int32_t rectangle_bottom;
    int32_t requested_width;
    int32_t requested_height;
    AM_METHODS(MoviePlayer)
};

struct MoviePalette;

struct MoviePaletteVtable {
    void (*slot_0x00)(void);
    void (*slot_0x04)(void);
    void (AM_STDCALL *slot_0x08)(struct MoviePalette *self);
    void (*slot_0x0c)(void);
    void (*slot_0x10)(void);
    void (*slot_0x14)(void);
    void (AM_STDCALL *slot_0x18)(struct MoviePalette *self,
                                  uint32_t flags, uint32_t start_entry,
                                  uint32_t entry_count, void *entries);
    void (*slot_0x1c)(void);
    void (*slot_0x20)(void);
    void (*slot_0x24)(void);
    void (*slot_0x28)(void);
    void (*slot_0x2c)(void);
    void (*slot_0x30)(void);
    void (*slot_0x34)(void);
    void (*slot_0x38)(void);
    void (*slot_0x3c)(void);
    void (*slot_0x40)(void);
    void (*slot_0x44)(void);
    void (*slot_0x48)(void);
    void (*slot_0x4c)(void);
    void (*slot_0x50)(void);
};

struct MoviePalette {
    const struct MoviePaletteVtable *vtable;
};

struct MoviePaletteProvider;
struct MoviePaletteProviderVtable {
    void (*slot_0x00)(void);
    void (*slot_0x04)(void);
    void (*slot_0x08)(void);
    void (*slot_0x0c)(void);
    void (*slot_0x10)(void);
    void (*slot_0x14)(void);
    void (*slot_0x18)(void);
    void (*slot_0x1c)(void);
    void (*slot_0x20)(void);
    void (*slot_0x24)(void);
    void (*slot_0x28)(void);
    void (*slot_0x2c)(void);
    void (*slot_0x30)(void);
    void (*slot_0x34)(void);
    void (*slot_0x38)(void);
    void (*slot_0x3c)(void);
    void (*slot_0x40)(void);
    void (*slot_0x44)(void);
    void (*slot_0x48)(void);
    void (*slot_0x4c)(void);
    uint32_t (AM_STDCALL *slot_0x50)(struct MoviePaletteProvider *self,
                                      struct MoviePalette **out);
};

struct MoviePaletteProvider {
    const struct MoviePaletteProviderVtable *vtable;
};
AM_FIELD_AT(struct MoviePlayer, smacker_handle, 0x1c);
AM_FIELD_AT(struct MoviePlayer, path, 0x2c);
AM_STATIC_ASSERT(sizeof(struct MoviePlayer) == 0xc4, "0x4439f0: operator new(0xc4)");

struct Record504b5c {
    int16_t weapon_count;
    uint8_t unknown_0x002[0x26];
};
AM_STATIC_ASSERT(sizeof(struct Record504b5c) == 0x28, "VehicleLoadoutRecord");

struct DisplayMode {
    int32_t fullscreen;
    AM_METHODS(DisplayMode)
};

struct SpriteSlot {
    void *sprite;
    int16_t slot_index;
    int16_t previous_index;
    int16_t next_index;
    uint8_t copied_bytes[2];
};
AM_STATIC_ASSERT(sizeof(struct SpriteSlot) == 0xc, "0x44c0b3: add esi,0xc");

struct IDirectSoundBuffer;
struct SfxChannel {
    int32_t sound_id;
    int32_t handle;
    uint16_t flags;
    uint8_t unknown_0x00a[0x06];
    uint32_t busy;
    int32_t wave_slot;
    struct IDirectSoundBuffer *buffer;
    void *owned_heap_buffer;
    uint32_t buffer_bytes;
    uint32_t unused_0x24;
};
AM_FIELD_AT(struct SfxChannel, handle, 0x04);
AM_STATIC_ASSERT(sizeof(struct SfxChannel) == 0x28, "SfxChannel");
AM_FIELD_AT(struct SfxChannel, handle, 0x04);
AM_FIELD_AT(struct SfxChannel, flags, 0x08);
AM_FIELD_AT(struct SfxChannel, buffer, 0x18);

struct IDirectSoundBuffer;
struct tWAVEFORMATEX;
struct VoiceChannel {
    int32_t sound_id;
    int32_t handle;
    uint16_t flags;
    uint8_t unknown_0x00a[0x06];
    uint32_t serial;
    uint32_t busy;
    struct IDirectSoundBuffer *buffer;
    struct tWAVEFORMATEX *format;
    int32_t data_offset;
    int32_t read_offset;
    int32_t data_size;
    uint32_t timer_id;
    uint32_t buffer_bytes;
    int32_t segment_bytes;
    uint32_t write_offset;
    uint32_t last_play_cursor;
    uint32_t bytes_played;
    uint32_t tail_bytes;
    int32_t chain_next;
    AM_METHODS(VoiceChannel)
};
AM_FIELD_AT(struct VoiceChannel, sound_id, 0x00);
AM_FIELD_AT(struct VoiceChannel, flags, 0x08);
AM_FIELD_AT(struct VoiceChannel, busy, 0x14);
AM_FIELD_AT(struct VoiceChannel, buffer, 0x18);
AM_FIELD_AT(struct VoiceChannel, format, 0x1c);
AM_FIELD_AT(struct VoiceChannel, timer_id, 0x2c);
AM_FIELD_AT(struct VoiceChannel, tail_bytes, 0x44);
AM_STATIC_ASSERT(sizeof(struct VoiceChannel) == 0x4c, "0x469f90: stride 0x4c");

struct AudioWave {
    int32_t sound_id;
    int32_t slot;
    uint16_t flags;
    uint16_t refcount;
    uint32_t archive_path;
    int32_t file;
    int32_t data_offset;
    uint32_t data_size;
    WAVEFORMATEX format;
    uint8_t unknown_0x02e[0x02];
};
AM_FIELD_AT(struct AudioWave, sound_id, 0x00);
AM_FIELD_AT(struct AudioWave, flags, 0x08);
AM_FIELD_AT(struct AudioWave, archive_path, 0x0c);
AM_FIELD_AT(struct AudioWave, file, 0x10);
AM_FIELD_AT(struct AudioWave, data_size, 0x18);
AM_STATIC_ASSERT(sizeof(struct AudioWave) == 0x30, "0x4107b0: stride 0x30");

struct AudioArchive {
    uint32_t id;
    uint32_t file;
    uint32_t path;
};
AM_FIELD_AT(struct AudioArchive, id, 0x00);
AM_FIELD_AT(struct AudioArchive, file, 0x04);
AM_FIELD_AT(struct AudioArchive, path, 0x08);
AM_STATIC_ASSERT(sizeof(struct AudioArchive) == 0x0c, "0x410090: stride 0x0c");

struct RemainsSlot {
    struct Sprite *sprite;
    union {
        uint32_t index_pair;
        struct {
            int16_t slot_index;
            int16_t previous_index;
        };
    };
    union {
        uint32_t next_index_dword;
        int16_t next_index;
    };
    AM_METHODS(RemainsSlot)
};
AM_FIELD_AT(struct RemainsSlot, slot_index, 0x4);
AM_FIELD_AT(struct RemainsSlot, previous_index, 0x6);
AM_FIELD_AT(struct RemainsSlot, next_index, 0x8);
AM_STATIC_ASSERT(sizeof(struct RemainsSlot) == 0xc, "0x44c4b4 table stride");

struct FlashSprite {
    uint32_t flags;
    struct ObjectSpriteImage *current_image;
    uint32_t remap_table;
    uint8_t unknown_0x00c[4];
    int16_t x;
    int16_t y;
    uint8_t unknown_0x014[4];
    int16_t height;
    uint8_t unknown_0x01a[0x22];
    int16_t draw_order;
    uint8_t unknown_0x03e[2];
};
AM_STATIC_ASSERT(sizeof(struct FlashSprite) == 0x40, "0x44c5e0 child");

struct FlashSlot {
    uint32_t type;
    uint8_t image_set;
    uint8_t unknown_0x005[3];
    uint32_t frame_index;
    uint32_t elapsed_ms;
    uint32_t step_counter;
    uint32_t x_step_word;
    uint32_t y_step_word;
    int32_t direction_index;
    struct FlashSprite *sprite;
    uint8_t unknown_0x024[4];
    uint32_t owner_id;
    int16_t padding_0x02c;
    int16_t padding_0x02e;
    int16_t padding_0x030;
    uint8_t unknown_0x032[2];
};
AM_STATIC_ASSERT(sizeof(struct FlashSlot) == 0x34, "0x44c710 slot stride");

struct Point16 {
    int16_t x;
    int16_t y;
    AM_METHODS(Point16)
};
AM_STATIC_ASSERT(sizeof(struct Point16) == 4, "0x44e5b0 table stride");

struct DirectionalBitmapSet {
    uint32_t padding_0x000;
    uint8_t unknown_0x004[4];
    uint32_t filename_prefix;
    int32_t direction_count;
    struct ObjectSpriteImage **direction_images;
    uint32_t duration_ms;
};
AM_STATIC_ASSERT(sizeof(struct DirectionalBitmapSet) == 0x18, "0x44d540 table stride");

struct AiKeyEntry {
    int16_t category_key;
    int16_t variant_key;
    int16_t stage_index;
    int16_t defined_flag;
    int16_t layer;
    int16_t hit_points;
    uint8_t height;
    uint8_t cell_increment;
    uint8_t cell_trace_value;
    uint8_t hit_threshold;
    uint8_t damage_reduction;
    uint8_t unknown_0x011;
    int16_t cell_update_steps;
};
AM_STATIC_ASSERT(sizeof(struct AiKeyEntry) == 0x14, "0x421501: stride 20");

struct EventRegistration {
    uint32_t callback;
    uint32_t callback_argument;
    struct EventRegistration *next;
};
AM_STATIC_ASSERT(sizeof(struct EventRegistration) == 0xc, "0x44ee36: lib_malloc(0xc)");

struct EventRegistrationBucket {
    int32_t event_id;
    struct EventRegistration *callbacks;
    struct EventRegistrationBucket *next;
};
AM_STATIC_ASSERT(sizeof(struct EventRegistrationBucket) == 0xc, "0x44ee08: lib_malloc(0xc)");

struct BindingPresetRow {
    uint32_t handler;
    uint8_t unknown_0x004[0x10];
    uint8_t active_key;
    uint8_t fixed_key;
    uint8_t preset_one_key;
    uint8_t preset_two_key;
};
AM_FIELD_AT(struct BindingPresetRow, active_key, 0x14);
AM_STATIC_ASSERT(sizeof(struct BindingPresetRow) == 0x18, "0x46199f: stride 0x18");

struct StateName {
    char name[0x20];
};
AM_STATIC_ASSERT(sizeof(struct StateName) == 0x20, "EventNameEntry");

struct StateNameCount {
    int32_t count;
};

struct StateEvent {
    int32_t match_event_type;
    int32_t match_event_id;
    int32_t target_state_index;
    int32_t posted_event_id;
    int32_t posted_event_type;
};
AM_STATIC_ASSERT(sizeof(struct StateEvent) == 0x14, "0x458a66: entry stride");

struct ScriptFrame {
    int32_t image_index;
    uint8_t relative_position;
    uint8_t unknown_0x005;
    int16_t frame_offset_x;
    int16_t frame_offset_y;
    uint8_t unknown_0x00a[2];
};
AM_STATIC_ASSERT(sizeof(struct ScriptFrame) == 0x0c, "0x4590e7 and 0x459f7b: frame stride");

struct SwitchCase {
    int32_t event_type;
    int32_t event_id;
    uint8_t matched;
    uint8_t unknown_0x009[3];
    int32_t target_state_index;
};
AM_STATIC_ASSERT(sizeof(struct SwitchCase) == 0x10, "0x459a08 and 0x459a9b: switch node stride");

struct FrameAction {
    int32_t frame_index;
    uint8_t action_type;
    uint8_t unknown_0x005[3];
    int32_t action_operand;
    int32_t event_type;
    struct SwitchCase *switch_nodes;
};
AM_STATIC_ASSERT(sizeof(struct FrameAction) == 0x14, "0x459afc and 0x459b95: action stride");

struct AnimatorState {
    uint8_t loops;
    uint8_t unknown_0x001[3];
    int32_t action_count;
    struct FrameAction *actions;
    int32_t *action_anchors;
    int32_t event_count;
    struct StateEvent *events;
};
AM_FIELD_AT(struct AnimatorState, action_count, 0x04);
AM_FIELD_AT(struct AnimatorState, actions, 0x08);
AM_FIELD_AT(struct AnimatorState, action_anchors, 0x0c);
AM_FIELD_AT(struct AnimatorState, event_count, 0x10);
AM_FIELD_AT(struct AnimatorState, events, 0x14);
AM_STATIC_ASSERT(sizeof(struct AnimatorState) == 0x18, "0x4589ef and 0x4589f6: table stride");

struct ScriptAnimator {
    struct MapObject *object;
    uint8_t enabled;
    uint8_t unknown_0x005[3];
    int32_t action_array;
    struct ScriptFrame *frames;
    union {
        uint32_t placed_position;
        struct {
            int16_t base_x;
            int16_t base_y;
        };
    };
    uint8_t interpolates;
    uint8_t frame_changed;
    uint8_t unknown_0x016[2];
    uint32_t state_index;
    int32_t action_index;
    int32_t next_state_index;
    int32_t next_action_index;
    int32_t frame_index;
    int32_t next_frame_index;
    uint32_t action_start_ms;
    int32_t state_count;
    struct AnimatorState *states;
    int32_t damage_trigger_count;
    int32_t *damage_triggers;
    struct ScriptAnimator *next;
    AM_METHODS(ScriptAnimator)
};
AM_FIELD_AT(struct ScriptAnimator, enabled, 0x04);
AM_FIELD_AT(struct ScriptAnimator, action_array, 0x08);
AM_FIELD_AT(struct ScriptAnimator, frames, 0x0c);
AM_FIELD_AT(struct ScriptAnimator, placed_position, 0x10);
AM_FIELD_AT(struct ScriptAnimator, state_index, 0x18);
AM_FIELD_AT(struct ScriptAnimator, frame_index, 0x28);
AM_FIELD_AT(struct ScriptAnimator, action_start_ms, 0x30);
AM_FIELD_AT(struct ScriptAnimator, state_count, 0x34);
AM_FIELD_AT(struct ScriptAnimator, states, 0x38);
AM_FIELD_AT(struct ScriptAnimator, damage_trigger_count, 0x3c);
AM_FIELD_AT(struct ScriptAnimator, damage_triggers, 0x40);
AM_FIELD_AT(struct ScriptAnimator, next, 0x44);
AM_STATIC_ASSERT(sizeof(struct ScriptAnimator) == 0x48, "0x458dae: StateAnimator allocation size");

struct TimedEventSlot {
    int32_t due_tick;
    int32_t interval_ticks;
    int32_t remaining_count;
    int32_t event_id;
    uint32_t next_slot;
};
AM_FIELD_AT(struct TimedEventSlot, next_slot, 0x10);
AM_STATIC_ASSERT(sizeof(struct TimedEventSlot) == 0x14, "0x44eae0: pool slot stride 0x14");

struct TreeInsertRequest {
    uint32_t parent_item;
    uint32_t insert_after;
    uint32_t item_mask;
    uint32_t item_handle;
    uint32_t item_state;
    uint32_t item_state_mask;
    uint32_t item_text;
    uint32_t item_text_capacity;
    uint32_t item_image;
    uint32_t item_selected_image;
    uint32_t item_child_count;
    uint32_t item_payload;
};
AM_STATIC_ASSERT(sizeof(struct TreeInsertRequest) == 0x30, "0x451060: 48-byte SendMessageA lParam block");

struct IDirectDrawPalette;
struct PalettePair {
    HPALETTE gdi_palette;
    struct IDirectDrawPalette *draw_palette;
    AM_METHODS(PalettePair)
};
AM_FIELD_AT(struct PalettePair, gdi_palette, 0x0);
AM_FIELD_AT(struct PalettePair, draw_palette, 0x4);
AM_STATIC_ASSERT(sizeof(struct PalettePair) == 8, "0x408448/0x408453: CMainFrame+0xf0 and +0xf8");

struct KeywordEntry {
    uint32_t padding_0x000;
    uint32_t argument;
    void (AM_FASTCALL *callback)(uint32_t arg);
};
AM_FIELD_AT(struct KeywordEntry, argument, 0x4);
AM_FIELD_AT(struct KeywordEntry, callback, 0x8);

struct ThingToDoRecord {
    uint8_t unknown_0x000[0x44];
};
AM_STATIC_ASSERT(sizeof(struct ThingToDoRecord) == 0x44, "0x457fac and 0x457fc8: ThingToDo stride");

struct CompoundEvent {
    int32_t action_count;
    struct ScriptAction *actions;
    int32_t action_mode;
    int8_t action_index;
    uint8_t condition_mode;
    int16_t condition_operand;
    int32_t match_count;
    int32_t participant_count;
    int32_t participant_types[16];
    uint8_t unknown_0x058[0xc0];
    int32_t participant_ids[16];
    uint8_t unknown_0x158[0xc0];
    int32_t match_flags[64];
    struct CompoundEvent *next;
    AM_METHODS(CompoundEvent)
};
AM_FIELD_AT(struct CompoundEvent, action_count, 0x000);
AM_FIELD_AT(struct CompoundEvent, actions, 0x004);
AM_FIELD_AT(struct CompoundEvent, action_mode, 0x008);
AM_FIELD_AT(struct CompoundEvent, action_index, 0x00c);
AM_FIELD_AT(struct CompoundEvent, condition_mode, 0x00d);
AM_FIELD_AT(struct CompoundEvent, condition_operand, 0x00e);
AM_FIELD_AT(struct CompoundEvent, match_count, 0x010);
AM_FIELD_AT(struct CompoundEvent, participant_count, 0x014);
AM_FIELD_AT(struct CompoundEvent, match_flags, 0x218);
AM_FIELD_AT(struct CompoundEvent, participant_types, 0x018);
AM_FIELD_AT(struct CompoundEvent, participant_ids, 0x118);
AM_FIELD_AT(struct CompoundEvent, next, 0x318);
AM_STATIC_ASSERT(sizeof(struct CompoundEvent) == 0x31c, "0x4575c7: CompoundEvent allocation size");

struct MusicChannel {
    int32_t busy;
    int32_t sound_id;
    union {
        int32_t serial;
        uint8_t unknown_0x008[0x04];
    };
    int32_t handle;
    uint16_t flags;
    uint8_t unknown_0x012[0x02];
    struct IDirectSoundBuffer *buffer;
    union {
        struct tWAVEFORMATEX *format;
        struct tWAVEFORMATEX *fmt;
    };
    uint32_t data_offset;
    uint32_t read_offset;
    int32_t data_size;
    int32_t timer_id;
    uint32_t buffer_bytes;
    int32_t segment_bytes;
    uint32_t write_offset;
    uint32_t last_play_cursor;
    uint32_t bytes_played;
    uint32_t tail_bytes;
    int32_t chain_next;
};
AM_FIELD_AT(struct MusicChannel, sound_id, 0x04);
AM_FIELD_AT(struct MusicChannel, handle, 0x0c);
AM_FIELD_AT(struct MusicChannel, flags, 0x10);
AM_FIELD_AT(struct MusicChannel, buffer, 0x14);
AM_FIELD_AT(struct MusicChannel, data_offset, 0x1c);
AM_FIELD_AT(struct MusicChannel, read_offset, 0x20);
AM_FIELD_AT(struct MusicChannel, buffer_bytes, 0x2c);
AM_FIELD_AT(struct MusicChannel, write_offset, 0x34);
AM_FIELD_AT(struct MusicChannel, last_play_cursor, 0x38);
AM_FIELD_AT(struct MusicChannel, bytes_played, 0x3c);
AM_FIELD_AT(struct MusicChannel, tail_bytes, 0x40);
AM_STATIC_ASSERT(sizeof(struct MusicChannel) == 0x48, "0x4121cf: stride 0x48");

struct AsdIndexEntry {
    uint32_t sound_id;
    uint32_t offset;
};
AM_STATIC_ASSERT(sizeof(struct AsdIndexEntry) == 0x8, "0x4122a0 entry stride");

struct AsdIndex {
    uint32_t unknown_0x000;
    uint32_t count;
    struct AsdIndexEntry entries[];
};
AM_FIELD_AT(struct AsdIndex, count, 0x004);
AM_FIELD_AT(struct AsdIndex, entries, 0x008);

struct UnitRecord {
    union {
        uint32_t trooper_type;
        struct {
            uint16_t unused_000;
            uint16_t rate_of_fire;
        };
    };
    union {
        uint32_t alternate_type;
        struct {
            uint16_t alternate_type_low;
            uint16_t key;
        };
    };
    uint16_t unused_008;
    int16_t trooper_count;
    union {
        uint16_t speed_first;
        uint8_t speed_first_low_byte;
    };
    uint16_t speed_second;
    uint16_t speed_third;
    uint8_t unknown_0x012[0x26];
    uint8_t use_alternate_type[8];
};
AM_FIELD_AT(struct UnitRecord, trooper_type, 0x00);
AM_FIELD_AT(struct UnitRecord, alternate_type, 0x04);
AM_FIELD_AT(struct UnitRecord, trooper_count, 0x0a);
AM_FIELD_AT(struct UnitRecord, speed_first, 0x0c);
AM_FIELD_AT(struct UnitRecord, speed_second, 0x0e);
AM_FIELD_AT(struct UnitRecord, speed_third, 0x10);
AM_FIELD_AT(struct UnitRecord, use_alternate_type, 0x38);
AM_STATIC_ASSERT(sizeof(struct UnitRecord) == 0x40, "0x421c50: stride 0x40");

struct WeaponRecord {
    union {
        uint32_t first_weapon_id;
        struct {
            uint16_t unused_000;
            uint16_t rate_of_fire;
        };
    };
    union {
        uint32_t second_weapon_id;
        struct {
            uint16_t second_weapon_id_low;
            uint16_t key;
        };
    };
    uint16_t unused_008;
    uint16_t unused_00a;
    union {
        uint16_t acceleration_or_target;
        uint8_t percentage_decrease_rate;
    };
    uint16_t unused_00e;
    uint16_t damage;
    union {
        uint16_t speed_or_target;
        struct {
            uint8_t damage_decrease_rate;
            uint8_t padding_0x013;
        };
    };
    uint16_t unused_014;
    uint16_t z_velocity;
    uint8_t unknown_0x018[0x08];
    uint16_t target_first;
    uint16_t target_second;
    uint16_t collision;
    uint16_t armor;
};
AM_FIELD_AT(struct WeaponRecord, unused_00a, 0x0a);
AM_FIELD_AT(struct WeaponRecord, acceleration_or_target, 0x0c);
AM_FIELD_AT(struct WeaponRecord, unused_00e, 0x0e);
AM_FIELD_AT(struct WeaponRecord, speed_or_target, 0x12);
AM_FIELD_AT(struct WeaponRecord, unused_014, 0x14);
AM_FIELD_AT(struct WeaponRecord, z_velocity, 0x16);
AM_FIELD_AT(struct WeaponRecord, collision, 0x24);
AM_FIELD_AT(struct WeaponRecord, armor, 0x26);
AM_STATIC_ASSERT(sizeof(struct WeaponRecord) == 0x28, "0x421c90: stride 0x28");

struct LoadedStats {
    uint32_t mission_id;
    uint32_t army_item_total;
};
AM_FIELD_AT(struct LoadedStats, mission_id, 0x0);
AM_FIELD_AT(struct LoadedStats, army_item_total, 0x4);

struct StatsBlock {
    uint8_t unknown_0x000[0x4];
    uint32_t army_item_total;
};
AM_FIELD_AT(struct StatsBlock, army_item_total, 0x4);

struct StrategicObject {
    uint32_t object_id;
    uint8_t unknown_0x004[0x20];
    uint8_t strategic_flags;
    uint8_t unknown_0x025[0x4b];
    uint8_t flags_070;
};
AM_FIELD_AT(struct StrategicObject, strategic_flags, 0x24);
AM_FIELD_AT(struct StrategicObject, flags_070, 0x70);
struct KeyValueBuffer {
    uint32_t padding_0x000;
    uint32_t entry_count;
};
AM_FIELD_AT(struct KeyValueBuffer, padding_0x000, 0x00);
AM_FIELD_AT(struct KeyValueBuffer, entry_count, 0x04);

struct FirstFileBlock {
    uint32_t padding_0x000;
    uint32_t entry_count;
};
AM_FIELD_AT(struct FirstFileBlock, padding_0x000, 0x00);
AM_FIELD_AT(struct FirstFileBlock, entry_count, 0x04);
struct Record421ef0 {
    uint8_t unknown_0x000[0x18];
    uint16_t ammo_first;
    uint16_t ammo_second;
};
AM_FIELD_AT(struct Record421ef0, ammo_first, 0x018);
AM_FIELD_AT(struct Record421ef0, ammo_second, 0x01a);

struct WordPairRecord {
    uint8_t unknown_0x000[0x1c];
    uint16_t fuel;
    uint16_t unused_01e;
};
AM_FIELD_AT(struct WordPairRecord, fuel, 0x01c);
AM_FIELD_AT(struct WordPairRecord, unused_01e, 0x01e);

struct CellHitNode {
    int32_t object_id;
    uint8_t unknown_0x004[0x5c];
    struct CellHitNode *next;
};
AM_FIELD_AT(struct CellHitNode, object_id, 0x000);
AM_FIELD_AT(struct CellHitNode, next, 0x060);
AM_STATIC_ASSERT(sizeof(struct CellHitNode) == 0x64, "0x41ae42: link at +0x60");

struct ObjAudioStream {
    uint8_t padding_0x000[0x0c];
    uint8_t flags_00c;
};

struct CampaignDescriptor {
    uint32_t enabled;
    uint16_t selection_key;
    uint16_t padding_0x006;
    uint8_t padding_0x008[4];
    char text[0x40];
};

struct SlotTable {
    int16_t slot_count;
    uint16_t padding_0x002;
    struct SlotEntry *slots;
    AM_METHODS(SlotTable)
};
AM_FIELD_AT(struct SlotTable, slot_count, 0x0);
AM_FIELD_AT(struct SlotTable, slots, 0x4);
AM_STATIC_ASSERT(sizeof(struct SlotTable) == 0x8, "0x429400: count word and entries pointer");

struct SlotEntry {
    uint16_t key;
    uint16_t padding_0x002;
    uint32_t slot_payload;
    uint8_t borrowed;
    uint8_t padding_0x009[3];
};
AM_FIELD_AT(struct SlotEntry, key, 0x0);
AM_FIELD_AT(struct SlotEntry, slot_payload, 0x4);
AM_FIELD_AT(struct SlotEntry, borrowed, 0x8);
AM_STATIC_ASSERT(sizeof(struct SlotEntry) == 0xc, "0x429400: stride 12");

struct LibFile {
    uint32_t unknown_0x000[3];
    uint32_t stream_flags;
};
AM_FIELD_AT(struct LibFile, stream_flags, 0xc);

struct BitmapSequence {
    uint32_t unknown_0x000;
    uint8_t unknown_0x004[4];
    uint32_t filename_prefix;
    int32_t frame_count;
    struct ObjectSpriteImage **frame_images;
    uint8_t unknown_0x014[0x0c];
};
AM_STATIC_ASSERT(sizeof(struct BitmapSequence) == 0x20, "0x44c920 table stride");

struct ImpactEffectSpec {
    uint32_t enabled;
    uint32_t effect_selector;
    uint32_t effect_argument;
    uint32_t entry_count;
};
AM_STATIC_ASSERT(sizeof(struct ImpactEffectSpec) == 0x10, "ImpactEffectSpec");

struct DrawBounds {
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
};
AM_STATIC_ASSERT(sizeof(struct DrawBounds) == 0x10, "Rec42e950Area");

struct DrawListNode {
    void *column_start;
    uint32_t padding_0x004;
    struct DrawListNode *next;
};
AM_STATIC_ASSERT(sizeof(struct DrawListNode) == 0xc, "DrawListNode");

struct SpriteDrawEntry {
    uint8_t column_start;
    uint8_t unknown_0x001[3];
    struct Image *image;
    const uint8_t *remap_table;
    uint8_t unknown_0x00c[0x10];
    RECT rect;
};
AM_FIELD_AT(struct SpriteDrawEntry, column_start, 0x0);
AM_FIELD_AT(struct SpriteDrawEntry, image, 0x4);
AM_FIELD_AT(struct SpriteDrawEntry, remap_table, 0x8);
AM_FIELD_AT(struct SpriteDrawEntry, rect, 0x1c);

struct DamageRectNode {
    union {
        struct tagRECT rect;
        struct {
            uint32_t visible_draw_flag;
            uint32_t top;
            uint32_t right;
            uint32_t bottom;
        };
    };
    uint16_t previous_index;
    uint16_t next_index;
};
AM_FIELD_AT(struct DamageRectNode, top, 0x4);
AM_FIELD_AT(struct DamageRectNode, previous_index, 0x10);
AM_FIELD_AT(struct DamageRectNode, next_index, 0x12);
AM_STATIC_ASSERT(sizeof(struct DamageRectNode) == 0x14, "0x42f2e4: lea eax,[esi+esi*4]; shl eax,2; also 0x42f3a5/0x42f3ae index*20+0x60da6c; rect compared at 0x42f3c4..0x42f408");

struct PlayerRosterEntry {
    int32_t player_id;
    int32_t army_slot;
    int32_t unused_008;
    uint8_t padding_0x00c[4];
    char army_name[0x20];
};
AM_STATIC_ASSERT(sizeof(struct PlayerRosterEntry) == 0x30, "0x425d97: add ebx,0x30");
struct PlayerRosterMessage {
    uint8_t padding_0x000[8];
    int32_t slot_count;
    int32_t sender_player_id;
    uint8_t padding_0x010[4];
    int32_t clear_rule_acks;
    char rule_name[0x20];
    char map_name[0x20];
    int32_t map_header_checksum;
    int32_t rule_file_checksum;
    struct PlayerRosterEntry roster_entries[4];
};
AM_FIELD_AT(struct PlayerRosterMessage, rule_name, 0x18);
AM_FIELD_AT(struct PlayerRosterMessage, map_header_checksum, 0x58);
AM_FIELD_AT(struct PlayerRosterMessage, roster_entries, 0x60);

struct PaletteRemapRecord {
    uint16_t base_index;
    uint16_t entry_count;
    uint8_t *remap_table;
};
AM_FIELD_AT(struct PaletteRemapRecord, base_index, 0x0);
AM_FIELD_AT(struct PaletteRemapRecord, entry_count, 0x2);
AM_FIELD_AT(struct PaletteRemapRecord, remap_table, 0x4);
AM_STATIC_ASSERT(sizeof(struct PaletteRemapRecord) == 0x8, "0x418b10 record");

struct Record4b0238 {
    uint32_t base_index;
    uint32_t damage_scale;
};
AM_FIELD_AT(struct Record4b0238, base_index, 0x0);
AM_FIELD_AT(struct Record4b0238, damage_scale, 0x4);
AM_STATIC_ASSERT(sizeof(struct Record4b0238) == 0x8, "0x40d550 record");

struct PaletteColor {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t padding_0x003;
};
AM_STATIC_ASSERT(sizeof(struct PaletteColor) == 0x4, "0x418b10 colour entry");

struct PathResult {
    uint16_t point_count;
    uint16_t pad_0x002;
    uint32_t start;
    uint32_t destination;
};
AM_FIELD_AT(struct PathResult, point_count, 0x00);
AM_FIELD_AT(struct PathResult, start, 0x04);
AM_FIELD_AT(struct PathResult, destination, 0x08);

struct CellOffset {
    int16_t offset_x;
    int16_t offset_y;
};
AM_STATIC_ASSERT(sizeof(struct CellOffset) == 0x4, "0x43b0c0 offset pair");

struct SavedProgressEntry {
    uint16_t progress_id;
    uint8_t progress_flags;
    uint8_t save_count;
};
AM_STATIC_ASSERT(sizeof(struct SavedProgressEntry) == 0x4, "WordKeyByteEntry");

struct PositionPair {
    uint16_t position_x;
    uint16_t position_y;
};
AM_STATIC_ASSERT(sizeof(struct PositionPair) == 0x4, "Pair434450");

struct MissionDeployment {
    uint32_t type_flags;
    uint16_t position_x;
    uint16_t position_y;
    void *object;
    uint32_t object_id;
    uint8_t angle;
    uint8_t deployed;
    uint8_t trooper_count;
    char unit_name[65];
    uint8_t ammo_count;
    uint8_t unknown_0x55[3];
    uint16_t hit_points;
    uint8_t unknown_0x5a[2];
    uint32_t link_object_id;
    uint32_t unknown_0x60;
    int32_t stored_position;
    uint8_t skip_deploy;
    uint8_t unknown_0x69[3];
};
AM_STATIC_ASSERT(sizeof(struct MissionDeployment) == 0x6c, "MissionDeployment");
struct DamageRectEntry {
    struct tagRECT rect;
    uint16_t padding_0x010;
    uint16_t next_index;
};
AM_FIELD_AT(struct DamageRectEntry, rect, 0x000);
AM_FIELD_AT(struct DamageRectEntry, next_index, 0x012);
AM_STATIC_ASSERT(sizeof(struct DamageRectEntry) == 0x14, "0x42e380: damage rectangle stride");

struct ObjectChildRecord {
    uint32_t padding_0x000;
    uint32_t child_payload;
};
AM_FIELD_AT(struct ObjectChildRecord, child_payload, 0x004);

struct ObjectChildHolder {
    uint8_t unknown_0x000[0x10];
    struct ObjectChildRecord *child;
};
AM_FIELD_AT(struct ObjectChildHolder, child, 0x010);

struct JoinDialog {
    uint8_t unknown_0x000[0x1c];
    int32_t window_handle;
    AM_METHODS(JoinDialog)
};
AM_FIELD_AT(struct JoinDialog, window_handle, 0x1c);

struct ScreenTransition {
    uint8_t unknown_0x000[0x38];
    int32_t state_index;
    AM_METHODS(ScreenTransition)
};
AM_FIELD_AT(struct ScreenTransition, state_index, 0x38);

struct QueuedEvent {
    uint32_t packed_point;
    int32_t type;
    uint32_t army_index;
};
AM_STATIC_ASSERT(sizeof(struct QueuedEvent) == 0xc, "QueuedEvent");

struct IndexedBitmap {
    uint8_t unknown_0x000[4];
    uint32_t width;
    int32_t height;
    uint8_t unknown_0x00c[8];
    const uint8_t *pixels;
};
AM_FIELD_AT(struct IndexedBitmap, width, 0x04);
AM_FIELD_AT(struct IndexedBitmap, height, 0x08);
AM_FIELD_AT(struct IndexedBitmap, pixels, 0x14);

#endif
