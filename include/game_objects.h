#ifndef AM_GAME_OBJECTS_H
#define AM_GAME_OBJECTS_H
#include <windows.h>
#include "am.h"

struct Rec4fd414 {
    uint16_t field_0x000;
    uint16_t field_0x002;
    uint16_t field_0x004;
    uint16_t field_0x006;
};
AM_STATIC_ASSERT(sizeof(struct Rec4fd414) == 0x08, "0x422210: 8-byte keyword record");
#include "mfc.h"

struct Obj4490d0;

struct Rec4273e0 {
    uint32_t field_0x000;
    uint32_t field_0x004;
    uint32_t field_0x008;
    uint32_t field_0x00c;
    uint32_t field_0x010;
    AM_METHODS(Rec4273e0)
};
AM_FIELD_AT(struct Rec4273e0, field_0x004, 0x4);
AM_FIELD_AT(struct Rec4273e0, field_0x008, 0x8);
AM_FIELD_AT(struct Rec4273e0, field_0x00c, 0xc);
AM_FIELD_AT(struct Rec4273e0, field_0x010, 0x10);
AM_STATIC_ASSERT(sizeof(struct Rec4273e0) == 0x14, "Rec4273e0");

struct ScenarioEntry4210f0 {
    uint32_t field_0x000;
    uint32_t field_0x004;
    uint32_t scenario_char;
    uint32_t field_0x00c;
};
AM_STATIC_ASSERT(sizeof(struct ScenarioEntry4210f0) == 0x10, "ScenarioEntry4210f0");

struct WeaponSoundPair {
    int32_t sound_id;
    int32_t field_0x004;
    int32_t field_0x008;
};
AM_FIELD_AT(struct WeaponSoundPair, field_0x004, 0x4);
AM_STATIC_ASSERT(sizeof(struct WeaponSoundPair) == 0xc, "WeaponSoundPair");

struct Rec507f80 {
    uint32_t generation;
    uint16_t parent_cell;
    uint16_t cost;
    uint16_t heuristic;
    uint16_t bucket_next;
    uint16_t bucket_prev;
    uint16_t bucket_index;
};
AM_STATIC_ASSERT(sizeof(struct Rec507f80) == 0x10, "Rec507f80");
AM_FIELD_AT(struct Rec507f80, parent_cell, 0x04);
AM_FIELD_AT(struct Rec507f80, cost, 0x06);
AM_FIELD_AT(struct Rec507f80, bucket_next, 0x0a);
AM_FIELD_AT(struct Rec507f80, bucket_prev, 0x0c);

typedef void (AM_FASTCALL *EventCallback44ede0)(int32_t category, int32_t id,
                                               uint32_t event_arg, uint32_t handler_arg);
struct EventHandlerNode {
    EventCallback44ede0 callback;
    uint32_t callback_arg;
    struct EventHandlerNode *next;
};
struct EventIdNode {
    int32_t id;
    struct EventHandlerNode *handlers;
    struct EventIdNode *next;
};
AM_FIELD_AT(struct EventHandlerNode, next, 0x8);
AM_FIELD_AT(struct EventIdNode, next, 0x8);
AM_STATIC_ASSERT(sizeof(struct EventHandlerNode) == 0xc, "EventHandlerNode");
AM_STATIC_ASSERT(sizeof(struct EventIdNode) == 0xc, "EventIdNode");

struct EventListNode {
    uint32_t field_0x000;
    uint32_t event_id;
    uint32_t object_id;
    uint32_t field_0x00c;
    struct EventListNode *next;
};
AM_FIELD_AT(struct EventListNode, next, 0x10);
AM_STATIC_ASSERT(sizeof(struct EventListNode) == 0x14, "EventListNode");

struct NetPacketHeader {
    uint32_t packet_type;
    uint32_t byte_length;
    uint32_t resend_lookup_key;
    uint32_t checksum;
    uint32_t sequence;
};

struct NetQueueNode {
    struct NetQueueNode *prev;
    struct NetQueueNode *next;
    uint32_t local_player_id;
    uint32_t dest_id;
    uint32_t capacity;
    int32_t priority;
    uint32_t mask;
    uint32_t tick;
    void *copy_destination;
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

struct Rec674268_IdInterval {
    uint32_t id;
    uint32_t tick;
    uint32_t retries;
};
AM_STATIC_ASSERT(sizeof(struct Rec674268_IdInterval) == 0xc, "Rec674268_IdInterval");

struct NetPlayerRecord {
    int32_t id;
    uint32_t last_in_order_seq;
    uint32_t highest_seq_seen;
    uint32_t last_acked_send_seq;
    uint32_t last_ack_sent;
    uint32_t slot_bit;
    uint32_t queue_node_mask;
    uint32_t last_send_tick;
    uint32_t received_packet_count;
    uint32_t size;
    uint32_t send_count;
    uint32_t packet_size;
    uint32_t acked_packet_count;
    uint32_t field_0x034;
    uint32_t missing_seq_total;
    uint32_t resend_count;
    uint32_t duplicate_packet_count;
    uint32_t round_trip_min_ms;
    uint32_t round_trip_max_ms;
    uint32_t round_trip_sum_ms;
    uint32_t arrival_gap_min_ms;
    uint32_t arrival_gap_max_ms;
    uint32_t arrival_gap_sum_ms;
    uint32_t tick;
    uint8_t unknown_0x060[8];
    uint32_t field_0x068;
    uint8_t unknown_0x06c[4];
    uint32_t last_in_order_arrival_ms;
    uint32_t last_receive_ms;
    struct NetQueue out_of_order_queue;
    uint32_t session_started;
    uint32_t bad_checksum_count;
    uint32_t session_start_ms;
    int32_t next_send_seq;
    uint32_t field_0x098;
    uint32_t field_0x09c;
    uint32_t field_0x0a0;
    uint32_t drop_rule;
    int32_t drop_threshold;
    uint32_t field_0x0ac;
    uint32_t delay_argument;
    int32_t field_0x0b4;
    uint32_t active_id_intervals;
    struct Rec674268_IdInterval id_interval_table[60];
    uint32_t field_0x38c;
    uint32_t field_0x390;
    uint32_t field_0x394;
    uint32_t field_0x398;
    uint32_t ring_index;
    int32_t samples[0x20];
    uint32_t resent_seq_marks[0x78];
    uint32_t requested_seq_marks[0x78];
    AM_METHODS(NetPlayerRecord)
};
AM_FIELD_AT(struct NetPlayerRecord, out_of_order_queue, 0x78);
AM_FIELD_AT(struct NetPlayerRecord, next_send_seq, 0x94);
AM_STATIC_ASSERT(sizeof(struct NetPlayerRecord) == 0x7e0, "NetPlayerRecord");

struct NetMessage {
    uint32_t type;
    uint32_t size;
    uint32_t sequence;
    uint32_t checksum;
    uint32_t ack_sequence;
};

struct NetReceivedPacket {
    uint8_t unknown_0x000[8];
    int32_t player_id;
    uint8_t unknown_0x00c[8];
    uint32_t queued_sequence;
    uint8_t unknown_0x018[8];
    struct NetMessage *msg;
};

struct BitmapInfo256 {
    BITMAPINFOHEADER header;
    RGBQUAD palette[256];
};
AM_FIELD_AT(struct BitmapInfo256, palette, 0x28);
AM_STATIC_ASSERT(sizeof(struct BitmapInfo256) == 0x428, "BitmapInfo256");

struct TileFileHeader {
    int32_t width;
    int32_t height;
    uint32_t count;
    int32_t field_0x00c;
    uint32_t color_key_rgb;
};
AM_STATIC_ASSERT(sizeof(struct TileFileHeader) == 0x14, "TileFileHeader");

struct DibImage {
    void *surface;
    int32_t width;
    int32_t height;
    int32_t x_pels_per_meter;
    int32_t y_pels_per_meter;
    uint32_t flags;
    uint32_t colour_key_index;
};
AM_FIELD_AT(struct DibImage, flags, 0x14);
AM_FIELD_AT(struct DibImage, colour_key_index, 0x18);

struct CFile {
    const void *vtable;
    int32_t m_hFile;
    int32_t m_bCloseOnDelete;
    uint32_t field_0x00c;
};

struct AFX_EXCEPTION_LINK {
    uint32_t field_0x000;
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
    uint8_t *end;
    uint8_t *buffer;
    uint8_t field_0x030[0x14];
    AM_METHODS(CArchive)
};

AM_FIELD_AT(struct CArchive, file_path, 0x10);
AM_FIELD_AT(struct CArchive, mode, 0x14);
AM_FIELD_AT(struct CArchive, buffer_size, 0x1c);
AM_FIELD_AT(struct CArchive, file, 0x20);
AM_FIELD_AT(struct CArchive, cursor, 0x24);
AM_FIELD_AT(struct CArchive, end, 0x28);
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
    const void *field_0x00;
    const void *field_0x04;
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

struct CatalogSlotRec {
    uint16_t delay_ms;
    uint16_t field_0x002;
    int16_t x;
    int16_t y;
    uint16_t delta_x;
    uint16_t delta_y;
};
AM_STATIC_ASSERT(sizeof(struct CatalogSlotRec) == 0xc, "0x42888b: stride 0xc");

struct CatalogSlotData {
    uint16_t records_per_frame;
    int16_t sequence_count;
    uint16_t step_256_div_count;
    uint16_t field_0x006;
    struct CatalogSlotRec *records;
    struct CSpriteCatalogEntry *entries;
    uint16_t last_entry_index;
    uint16_t field_0x012;
};
AM_STATIC_ASSERT(sizeof(struct CatalogSlotData) == 0x14, "0x4285ec: operator new(0x14)");

struct CatalogSlot {
    union {
        uint8_t unknown_0x000[0x4];
        uint16_t key;
    };
    union {
        void **owned_object;
        struct CatalogSlotData *field_0x004_data;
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

#ifndef __cplusplus
struct CSpriteCatalog {
    const struct CSpriteCatalogVtable *vtable;
    int32_t entry_count;
    struct CSpriteCatalogEntry *entries;
    struct CatalogSlotTable *slot_table;
    uint32_t flags;
    struct CString name;
    int32_t objects_size;
    struct CObArray objects;
    uint32_t field_0x030;
    AM_METHODS(CSpriteCatalog)
};
#endif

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
struct CSpriteSequenceMember {
    const struct CSpriteSequenceMemberVtable *vtable;
    void *data;
    int32_t size;
    int32_t capacity;
    int32_t grow_by;
    AM_METHODS(CSpriteSequenceMember)
};

AM_STATIC_ASSERT(sizeof(struct CSpriteSequenceMember) == 0x14, "CSpriteSequenceMember span (CSpriteSequence +0x24..+0x38)");
AM_FIELD_AT(struct CSpriteSequenceMember, data, 0x04);
AM_FIELD_AT(struct CSpriteSequenceMember, size, 0x08);
AM_FIELD_AT(struct CSpriteSequenceMember, capacity, 0x0c);
AM_FIELD_AT(struct CSpriteSequenceMember, grow_by, 0x10);

struct CSpriteSequenceVtable;
struct CSpriteSequenceMemberVtable {
    void (ObjUntyped::*slot_0)(void);
    void (ObjUntyped::*slot_1)(void);
    void (ObjUntyped::*slot_2)(struct CArchive *);
};

#ifndef __cplusplus
struct CSpriteSequence {
    const struct CSpriteSequenceVtable *vtable;
    struct CString field_0x004;
    uint32_t slot_key;
    uint32_t frame_index;
    uint32_t frames_per_second;
    uint32_t field_0x014;
    int32_t entry_count;
    int32_t entry_count_multiplier;
    uint32_t version;
    const struct CSpriteSequenceMemberVtable *member_vtable;
    union {
        int32_t field_0x028;
        uint32_t *element_buffer;
    };
    int32_t element_count;
    int32_t element_capacity;
    int32_t growth;
    struct CPtrArray pairs;
    struct CPtrArray points;
    struct CPtrArray field_0x060;
    uint32_t field_0x074;
    AM_METHODS(CSpriteSequence)
};
#else
#include "sprite_catalog_class.h"
#endif

AM_STATIC_ASSERT(sizeof(struct CSpriteSequence) == 0x78, "CSpriteSequence runtime-class size");
AM_FIELD_AT(struct CSpriteSequence, field_0x004, 0x04);
AM_FIELD_AT(struct CSpriteSequence, member_vtable, 0x24);
AM_FIELD_AT(struct CSpriteSequence, field_0x028, 0x28);
AM_FIELD_AT(struct CSpriteSequence, growth, 0x34);
AM_FIELD_AT(struct CSpriteSequence, pairs, 0x38);
AM_FIELD_AT(struct CSpriteSequence, points, 0x4c);
AM_FIELD_AT(struct CSpriteSequence, field_0x060, 0x60);
AM_FIELD_AT(struct CSpriteSequence, field_0x074, 0x74);
AM_STATIC_ASSERT(sizeof(struct CSpriteCatalog) == 0x34, "CSpriteCatalog runtime-class size");
AM_FIELD_AT(struct CSpriteCatalog, entry_count, 0x04);
AM_FIELD_AT(struct CSpriteCatalog, entries, 0x08);
AM_FIELD_AT(struct CSpriteCatalog, slot_table, 0x0c);
AM_FIELD_AT(struct CSpriteCatalog, flags, 0x10);
AM_FIELD_AT(struct CSpriteCatalog, name, 0x14);
AM_FIELD_AT(struct CSpriteCatalog, objects_size, 0x18);
AM_FIELD_AT(struct CSpriteCatalog, objects, 0x1c);
AM_FIELD_AT(struct CSpriteCatalog, field_0x030, 0x30);

struct Image;
struct ObjectsDatSlot {
    uint32_t first_dword;
    uint32_t fseek_offset;
    int32_t field_0x008;
    struct Image *field_0x00c;
};
AM_STATIC_ASSERT(sizeof(struct ObjectsDatSlot) == 0x10, "0x4454cf: index << 4");

struct RunLengthMask {
    uint16_t field_0x000;
    uint16_t height;
};
AM_STATIC_ASSERT(sizeof(struct RunLengthMask) == 0x4, "0x4443b0 RLE shadow header");

struct Image {
    union {
        IDirectDrawSurface *source_surface;
        uint8_t *pixels;
    };
    void *field_0x004;
    uint8_t file_header_dwords[0x10];
    RECT source_rect;
    int16_t field_0x028;
    int16_t field_0x02a;
    union {
        uint8_t field_0x02c[4];
        uint16_t field_0x02c_words[2];
    };
    union {
        void *field_0x030;
        struct RunLengthMask *shadow;
    };
    const uint8_t *remap_table;
    uint8_t field_0x038;
    uint8_t unknown_0x039;
    uint16_t flags;
    uint8_t renderer_selector;
    uint8_t unknown_0x03d[3];
    struct NamedBitmapRecord *shared_record;
    int32_t slot_index;
    AM_METHODS(Image)
};
AM_FIELD_AT(struct Image, source_rect, 0x18);
AM_FIELD_AT(struct Image, field_0x02c, 0x2c);
AM_FIELD_AT(struct Image, field_0x030, 0x30);
AM_FIELD_AT(struct Image, remap_table, 0x34);
AM_FIELD_AT(struct Image, field_0x038, 0x38);
AM_FIELD_AT(struct Image, renderer_selector, 0x3c);
AM_FIELD_AT(struct Image, shared_record, 0x40);
AM_STATIC_ASSERT(sizeof(struct Image) == 0x48, "Image_Load 0x412840 zeroes 0x12 dwords");
AM_FIELD_AT(struct Image, flags, 0x3a);

struct CSpriteCatalogEntry {
    struct Image image;
};
AM_STATIC_ASSERT(sizeof(struct CSpriteCatalogEntry) == 0x48, "0x428522: stride 0x48");

struct ObjRuleItem {
    uint32_t flags_matched_0x800;
    int32_t selected;
    uint8_t unknown_0x008[0x34];
    uint32_t field_0x03c;
};
AM_FIELD_AT(struct ObjRuleItem, selected, 0x4);
AM_FIELD_AT(struct ObjRuleItem, field_0x03c, 0x3c);

struct Obj45cc50 {
    uint32_t field_0x000;
    int16_t box_x_offset;
    int16_t box_y_offset;
    int16_t box_width;
    int16_t box_height;
    union {
        struct Image image;
        struct {
            uint32_t field_0x00c_u32;
            uint32_t field_0x010;
        };
    };
    const char *resource_id;
    char name[0x44];
    uint32_t needs_redraw;
    int16_t placement_x;
    int16_t placement_y;
    uint16_t field_0x0a4;
    uint16_t field_0x0a6;
    int16_t origin_x;
    int16_t origin_y;
    int16_t first_sum;
    int16_t second_sum;
    uint32_t font_index;
    uint32_t background_colour_index;
    uint32_t text_colour_index;
    union {
        uint8_t unknown_0x0bc[0x28];
        struct {
            uint8_t unknown_0x0bc_prefix[4];
            char text[0x24];
        };
        uint32_t text_resource_id;
    };
    int32_t count;
    void *children[9];
    AM_METHODS(Obj45cc50)
};
AM_FIELD_AT(struct Obj45cc50, field_0x000, 0x0);
AM_FIELD_AT(struct Obj45cc50, box_x_offset, 0x4);
AM_FIELD_AT(struct Obj45cc50, box_y_offset, 0x6);
AM_FIELD_AT(struct Obj45cc50, box_width, 0x8);
AM_FIELD_AT(struct Obj45cc50, box_height, 0xa);
AM_FIELD_AT(struct Obj45cc50, image, 0xc);
AM_FIELD_AT(struct Obj45cc50, field_0x00c_u32, 0xc);
AM_FIELD_AT(struct Obj45cc50, field_0x010, 0x10);
AM_FIELD_AT(struct Obj45cc50, resource_id, 0x54);
AM_FIELD_AT(struct Obj45cc50, name, 0x58);
AM_FIELD_AT(struct Obj45cc50, needs_redraw, 0x9c);
AM_FIELD_AT(struct Obj45cc50, placement_x, 0xa0);
AM_FIELD_AT(struct Obj45cc50, placement_y, 0xa2);
AM_FIELD_AT(struct Obj45cc50, field_0x0a4, 0xa4);
AM_FIELD_AT(struct Obj45cc50, field_0x0a6, 0xa6);
AM_FIELD_AT(struct Obj45cc50, origin_x, 0xa8);
AM_FIELD_AT(struct Obj45cc50, origin_y, 0xaa);
AM_FIELD_AT(struct Obj45cc50, first_sum, 0xac);
AM_FIELD_AT(struct Obj45cc50, second_sum, 0xae);
AM_FIELD_AT(struct Obj45cc50, font_index, 0xb0);
AM_FIELD_AT(struct Obj45cc50, background_colour_index, 0xb4);
AM_FIELD_AT(struct Obj45cc50, text_colour_index, 0xb8);
AM_FIELD_AT(struct Obj45cc50, text_resource_id, 0xbc);
AM_FIELD_AT(struct Obj45cc50, text, 0xc0);
AM_FIELD_AT(struct Obj45cc50, count, 0xe4);
AM_FIELD_AT(struct Obj45cc50, children, 0xe8);
AM_STATIC_ASSERT(sizeof(struct Obj45cc50) == 0x10c, "Obj45cc50 allocation");

struct Rec45d000 {
    uint8_t unknown_0x000[0x08];
    uint32_t label_record;
    int32_t image_name;
    uint32_t box_record;
    int32_t loop_count;
    int32_t children[1];
};
AM_FIELD_AT(struct Rec45d000, label_record, 0x08);
AM_FIELD_AT(struct Rec45d000, image_name, 0x0c);
AM_FIELD_AT(struct Rec45d000, box_record, 0x10);
AM_FIELD_AT(struct Rec45d000, loop_count, 0x14);
AM_FIELD_AT(struct Rec45d000, children, 0x18);

struct Rec45d990 {
    int16_t field_0x000;
    int16_t field_0x002;
    uint32_t field_0x004;
    uint8_t unknown_0x008[0x0c];
    char *text_string;
};
AM_FIELD_AT(struct Rec45d990, field_0x000, 0x00);
AM_FIELD_AT(struct Rec45d990, field_0x002, 0x02);
AM_FIELD_AT(struct Rec45d990, field_0x004, 0x04);
AM_FIELD_AT(struct Rec45d990, text_string, 0x14);

struct Rec45d060 {
    int16_t box_x_offset;
    int16_t box_y_offset;
    int16_t field_0x004;
    int16_t box_height;
    uint32_t field_0x008;
    uint32_t field_0x00c;
};
AM_FIELD_AT(struct Rec45d060, box_x_offset, 0x0);
AM_FIELD_AT(struct Rec45d060, box_y_offset, 0x2);
AM_FIELD_AT(struct Rec45d060, field_0x004, 0x4);
AM_FIELD_AT(struct Rec45d060, box_height, 0x6);
AM_FIELD_AT(struct Rec45d060, field_0x008, 0x8);
AM_FIELD_AT(struct Rec45d060, field_0x00c, 0xc);
AM_STATIC_ASSERT(sizeof(struct Rec45d060) == 0x10, "Rec45d060 size");

struct InputBindingRecord {
    uintptr_t code;
    char label[16];
    uint8_t key_codes[4];
};
AM_FIELD_AT(struct InputBindingRecord, key_codes, 0x14);
AM_STATIC_ASSERT(sizeof(struct InputBindingRecord) == 0x18, "InputBindingRecord");

struct Rec45d8f0 {
    uint32_t field_0x000;
    uint8_t child_descriptor[0x10];
    int32_t field_0x014;
};
AM_FIELD_AT(struct Rec45d8f0, child_descriptor, 0x4);
AM_FIELD_AT(struct Rec45d8f0, field_0x014, 0x14);

struct Rec462e70 {
    uint16_t field_0x000;
    uint8_t unknown_0x002[0x2];
    uint8_t field_0x004[0x8];
    uint16_t box[4];
    uint8_t unknown_0x014[0x44];
    int32_t count;
    const struct Rec45d8f0 *children[73];
};
AM_FIELD_AT(struct Rec462e70, count, 0x58);
AM_FIELD_AT(struct Rec462e70, children, 0x5c);
AM_STATIC_ASSERT(sizeof(struct Rec462e70) == 0x180, "Rec462e70");

struct Obj6a5944 {
    uint16_t field_0x000;
    uint8_t unknown_0x002[0x2];
    int32_t state_index;
    uint32_t previous_state_index;
    uint32_t fill_colour_index;
    uint32_t needs_redraw;
    uint32_t modal_dialog_active;
    int16_t x;
    int16_t y;
    char image_name[0x44];
    uint32_t image_ptr;
    int16_t left;
    int16_t top;
    uint16_t width;
    uint16_t height;
    int32_t count;
    struct Obj45cc50 *children[73];
    AM_METHODS(Obj6a5944)
};
AM_FIELD_AT(struct Obj6a5944, field_0x000, 0x0);
AM_FIELD_AT(struct Obj6a5944, state_index, 0x4);
AM_FIELD_AT(struct Obj6a5944, previous_state_index, 0x8);
AM_FIELD_AT(struct Obj6a5944, needs_redraw, 0x10);
AM_FIELD_AT(struct Obj6a5944, modal_dialog_active, 0x14);
AM_FIELD_AT(struct Obj6a5944, x, 0x18);
AM_FIELD_AT(struct Obj6a5944, y, 0x1a);
AM_FIELD_AT(struct Obj6a5944, image_name, 0x1c);
AM_FIELD_AT(struct Obj6a5944, image_ptr, 0x60);
AM_FIELD_AT(struct Obj6a5944, left, 0x64);
AM_FIELD_AT(struct Obj6a5944, top, 0x66);
AM_FIELD_AT(struct Obj6a5944, width, 0x68);
AM_FIELD_AT(struct Obj6a5944, height, 0x6a);
AM_FIELD_AT(struct Obj6a5944, count, 0x6c);
AM_FIELD_AT(struct Obj6a5944, children, 0x70);
AM_STATIC_ASSERT(sizeof(struct Obj6a5944) == 0x194, "Obj6a5944 allocation");

struct CWndControl {
    uint8_t unknown_0x000[0x1c];
    HWND hwnd;
    uint8_t unknown_0x020[0x40];
    uint32_t selected_index;
    uint32_t previous_selected_index;
    AM_METHODS(CWndControl)
};
AM_FIELD_AT(struct CWndControl, hwnd, 0x1c);
AM_FIELD_AT(struct CWndControl, selected_index, 0x60);
AM_FIELD_AT(struct CWndControl, previous_selected_index, 0x64);

struct Obj450aa0 {
    uint8_t unknown_0x000[0x60];
    uint32_t selected_index;
    uint32_t field_0x064;
};
AM_FIELD_AT(struct Obj450aa0, selected_index, 0x60);
AM_FIELD_AT(struct Obj450aa0, field_0x064, 0x64);

struct DashboardEntry {
    int32_t kind;
    int32_t enabled_index;
    void *widget_data;
    AM_METHODS(DashboardEntry)
};
AM_FIELD_AT(struct DashboardEntry, kind, 0x0);
AM_FIELD_AT(struct DashboardEntry, enabled_index, 0x4);
AM_FIELD_AT(struct DashboardEntry, widget_data, 0x8);
AM_STATIC_ASSERT(sizeof(struct DashboardEntry) == 0xc, "DashboardEntry");

struct Obj696eacTextBuffer {
    uint32_t field_0x000;
    char text[];
};
AM_FIELD_AT(struct Obj696eacTextBuffer, text, 0x4);

struct Obj696eacInitRecord {
    uint32_t tag;
    uint32_t entry_index;
    uint32_t entry_flag_index;
    uint32_t unknown_0x00c[4];
    uint32_t payload;
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
    uint32_t field_0x030;
    uint32_t field_0x034;
    uint32_t type_3_selector;
};
AM_STATIC_ASSERT(sizeof(struct Obj696eacInitRecord) == 0x3c, "Obj696eacInitRecord");

struct Obj696eacInitData02 {
    uint32_t field_0x000;
    uint32_t type_0_value;
    uint32_t unknown_0x008;
    uint8_t hit_flag;
    uint8_t unknown_0x00d[3];
    uintptr_t callback;
};
AM_STATIC_ASSERT(sizeof(struct Obj696eacInitData02) == 0x14, "Obj696eacInitData02");

struct Obj696eacInitData1 {
    uint32_t field_0x000;
    uint32_t array_count;
    uint32_t callback_arg;
    uint32_t field_0x00c;
    uint32_t *field_0x010;
    uint32_t *field_0x014;
    uintptr_t callback;
};
AM_STATIC_ASSERT(sizeof(struct Obj696eacInitData1) == 0x1c, "Obj696eacInitData1");

union Obj696eacInitSlot {
    uint32_t field_0x000;
    uint16_t field_0x000_word;
};
struct Obj696eacInitData3 {
    uint8_t selector_byte;
    uint8_t selected_byte;
    uint8_t array_count;
    uint8_t unknown_0x003;
    union Obj696eacInitSlot *slot_array;
    uint32_t *parallel_array;
    uint32_t *second_parallel_array;
    uintptr_t callback;
};
AM_STATIC_ASSERT(sizeof(struct Obj696eacInitData3) == 0x14, "Obj696eacInitData3");

#pragma pack(push, 1)
struct Obj696eacInitData5 {
    uint8_t pointer_count;
    uint8_t record_low_byte;
    union {
        uint32_t field_0x002;
        struct {
            int16_t x;
            int16_t y;
        };
    };
    uint8_t line_height;
    uint8_t unknown_0x007;
    uint32_t field_0x008;
    void **lines;
    void *allocation_base;
};
#pragma pack(pop)
AM_STATIC_ASSERT(sizeof(struct Obj696eacInitData5) == 0x14, "Obj696eacInitData5");

struct Obj696eacInitTable5 {
    uint32_t unknown_0x000;
    void *row_pointers[6];
    uint8_t rows[6][0x1c];
};
AM_STATIC_ASSERT(sizeof(struct Obj696eacInitTable5) == 0xc4, "Obj696eacInitTable5");

#pragma pack(push, 1)
struct Obj696eacTextData {
    uint8_t selection_mode;
    uint8_t pointer_count;
    uint8_t first_visible_line;
    uint8_t field_0x003;
    uint8_t selected;
    uint8_t unknown_0x005;
    union {
        uint32_t field_0x006;
        struct {
            int16_t x;
            int16_t y;
        };
    };
    uint8_t line_height;
    uint8_t unknown_0x00b;
    uint32_t field_0x00c;
    uint32_t *scroll_up_notify_ptr;
    uint32_t *scroll_down_notify_ptr;
    char **text_table;
    uintptr_t callback;
    void *allocation;
    void *table_base;
    uintptr_t drawn_callback;
};
#pragma pack(pop)
AM_STATIC_ASSERT(sizeof(struct Obj696eacTextData) == 0x2c, "Obj696eacTextData");
AM_FIELD_AT(struct Obj696eacTextData, field_0x003, 0x3);
AM_FIELD_AT(struct Obj696eacTextData, text_table, 0x18);

struct DashboardDescriptor {
    uint32_t kind;
    int32_t entry_index;
    uint8_t unknown_0x008[4];
    int32_t first_image_key;
    int32_t second_image_key;
    int32_t *first_image_key_array;
    int32_t *second_image_key_array;
    uint8_t unknown_0x01c[0x14];
    int32_t image_slot_index;
    uint8_t unknown_0x034[8];
};
AM_FIELD_AT(struct DashboardDescriptor, kind, 0x0);
AM_FIELD_AT(struct DashboardDescriptor, entry_index, 0x4);
AM_FIELD_AT(struct DashboardDescriptor, first_image_key, 0xc);
AM_FIELD_AT(struct DashboardDescriptor, second_image_key, 0x10);
AM_FIELD_AT(struct DashboardDescriptor, first_image_key_array, 0x14);
AM_FIELD_AT(struct DashboardDescriptor, second_image_key_array, 0x18);
AM_FIELD_AT(struct DashboardDescriptor, image_slot_index, 0x30);
AM_STATIC_ASSERT(sizeof(struct DashboardDescriptor) == 0x3c, "DashboardDescriptor");

struct ImageLoadEntry {
    int32_t key;
    char *image_filename;
    uint8_t slot_index;
    uint8_t unknown_0x009[3];
    uint32_t load_flags;
};
AM_FIELD_AT(struct ImageLoadEntry, key, 0x0);
AM_FIELD_AT(struct ImageLoadEntry, image_filename, 0x4);
AM_FIELD_AT(struct ImageLoadEntry, slot_index, 0x8);
AM_FIELD_AT(struct ImageLoadEntry, load_flags, 0xc);
AM_STATIC_ASSERT(sizeof(struct ImageLoadEntry) == 0x10, "ImageLoadEntry");

struct Obj696eacKind0Data {
    uint32_t flash_frames_left;
    int16_t x;
    int16_t y;
    void *lookup_result;
    void *flash_image;
};
AM_FIELD_AT(struct Obj696eacKind0Data, lookup_result, 0x8);
AM_FIELD_AT(struct Obj696eacKind0Data, flash_image, 0xc);

struct Obj696eacKind1Data {
    uint32_t flash_frames_left;
    int32_t array_element_count;
    uint32_t index;
    int16_t x;
    int16_t y;
    void **field_0x010;
    void **image_pointer_array;
};
AM_FIELD_AT(struct Obj696eacKind1Data, array_element_count, 0x4);
AM_FIELD_AT(struct Obj696eacKind1Data, field_0x010, 0x10);
AM_FIELD_AT(struct Obj696eacKind1Data, image_pointer_array, 0x14);

struct Obj696eacKind2Data {
    int16_t x;
    int16_t y;
    union {
        struct {
            void *field_0x004;
            void *second_image;
        };
        void *images[2];
    };
    uint8_t image_selector;
};
AM_FIELD_AT(struct Obj696eacKind2Data, field_0x004, 0x4);
AM_FIELD_AT(struct Obj696eacKind2Data, second_image, 0x8);

struct Obj696eacPos16 {
    int16_t x;
    int16_t y;
};
AM_STATIC_ASSERT(sizeof(struct Obj696eacPos16) == 0x4, "Obj696eacPos16");

struct Obj696eacKind3Data {
    uint8_t field_0x000;
    uint8_t selected_index;
    uint8_t element_count;
    uint8_t unknown_0x003;
    struct Obj696eacPos16 *positions;
    void **normal_images;
    void **selected_images;
};
AM_FIELD_AT(struct Obj696eacKind3Data, normal_images, 0x8);
AM_FIELD_AT(struct Obj696eacKind3Data, selected_images, 0xc);

struct Obj696eacKind4Data {
    uint8_t kind_byte;
    uint8_t unknown_0x001;
    uint8_t first_index_offset;
    uint8_t row_count;
    uint8_t threshold_row_index;
    uint8_t unknown_0x005;
    int16_t x;
    int16_t base_y;
    uint8_t row_y_step;
    uint8_t unknown_0x00b[0xd];
    const char **row_texts;
    uint8_t unknown_0x01c[0xc];
    void (Obj696eacKind4Data::*field_0x028)(void);
};
AM_FIELD_AT(struct Obj696eacKind4Data, kind_byte, 0x0);
AM_FIELD_AT(struct Obj696eacKind4Data, first_index_offset, 0x2);
AM_FIELD_AT(struct Obj696eacKind4Data, row_count, 0x3);
AM_FIELD_AT(struct Obj696eacKind4Data, threshold_row_index, 0x4);
AM_FIELD_AT(struct Obj696eacKind4Data, x, 0x6);
AM_FIELD_AT(struct Obj696eacKind4Data, base_y, 0x8);
AM_FIELD_AT(struct Obj696eacKind4Data, row_y_step, 0xa);
AM_FIELD_AT(struct Obj696eacKind4Data, row_texts, 0x18);
AM_FIELD_AT(struct Obj696eacKind4Data, field_0x028, 0x28);

struct Obj696eacKind5Data {
    uint8_t first_row_count;
    uint8_t second_row_count;
    int16_t x;
    int16_t base_y;
    uint8_t row_y_step;
    uint8_t unknown_0x007[5];
    const char **text_array;
};
AM_FIELD_AT(struct Obj696eacKind5Data, x, 0x2);
AM_FIELD_AT(struct Obj696eacKind5Data, base_y, 0x4);
AM_FIELD_AT(struct Obj696eacKind5Data, row_y_step, 0x6);
AM_FIELD_AT(struct Obj696eacKind5Data, text_array, 0xc);

struct HitRegion {
    uint8_t part_index;
    uint8_t row_height;
    uint8_t unknown_0x002[2];
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
    struct DashboardEntry *widget;
};
AM_FIELD_AT(struct HitRegion, part_index, 0x0);
AM_FIELD_AT(struct HitRegion, row_height, 0x1);
AM_FIELD_AT(struct HitRegion, left, 0x4);
AM_FIELD_AT(struct HitRegion, top, 0x8);
AM_FIELD_AT(struct HitRegion, right, 0xc);
AM_FIELD_AT(struct HitRegion, bottom, 0x10);
AM_FIELD_AT(struct HitRegion, widget, 0x14);
AM_STATIC_ASSERT(sizeof(struct HitRegion) == 0x18, "HitRegion");

struct Dashboard {
    struct DashboardEntry *entries[0x4e];
    int32_t region_count;
    struct HitRegion *regions;
    void *image;
    int16_t image_x;
    int16_t image_y;
    int32_t hit_area_top_y;
    int32_t images_loaded;
    void **sprites;
    int32_t count;
    char entry_text[0x1c];
    int32_t entry_text_length;
    char *entry_text_buffer;
    int32_t text_entry_edited;
    int32_t text_entry_active;
    uint8_t entry_enabled[4];
    AM_METHODS(Dashboard)
};
AM_FIELD_AT(struct Dashboard, entries, 0x0);
AM_FIELD_AT(struct Dashboard, region_count, 0x138);
AM_FIELD_AT(struct Dashboard, regions, 0x13c);
AM_FIELD_AT(struct Dashboard, image, 0x140);
AM_FIELD_AT(struct Dashboard, image_x, 0x144);
AM_FIELD_AT(struct Dashboard, image_y, 0x146);
AM_FIELD_AT(struct Dashboard, hit_area_top_y, 0x148);
AM_FIELD_AT(struct Dashboard, images_loaded, 0x14c);
AM_FIELD_AT(struct Dashboard, sprites, 0x150);
AM_FIELD_AT(struct Dashboard, count, 0x154);
AM_FIELD_AT(struct Dashboard, entry_text, 0x158);
AM_FIELD_AT(struct Dashboard, entry_text_length, 0x174);
AM_FIELD_AT(struct Dashboard, entry_text_buffer, 0x178);
AM_FIELD_AT(struct Dashboard, text_entry_edited, 0x17c);
AM_FIELD_AT(struct Dashboard, text_entry_active, 0x180);
AM_FIELD_AT(struct Dashboard, entry_enabled, 0x184);
AM_STATIC_ASSERT(sizeof(struct Dashboard) == 0x188, "Dashboard");

typedef void (AM_FASTCALL *CMainFrameCharFn)(uint32_t ch, int32_t input_delay);
typedef int32_t (AM_FASTCALL *CMainFrameKeyFn)(uint32_t key, int32_t zero);
typedef void (AM_FASTCALL *CMainFrameMouseFn)(uint32_t flags, POINT point);
struct KeyDispatchEntry;

struct CMainFrame {
    int32_t vtable;
    int32_t field_0x004;
    int32_t field_0x008;
    int32_t window_handle;
    int32_t field_0x010;
    int32_t field_0x014;
    int32_t field_0x018;
    HWND hwnd;
    int32_t field_0x020;
    int32_t field_0x024;
    int32_t field_0x028;
    int32_t field_0x02c;
    int32_t field_0x030;
    int32_t field_0x034;
    int32_t field_0x038;
    int32_t field_0x03c;
    int32_t field_0x040;
    int32_t field_0x044;
    int32_t field_0x048;
    int32_t field_0x04c;
    int32_t field_0x050;
    int32_t field_0x054;
    int32_t field_0x058;
    int32_t field_0x05c;
    int32_t field_0x060;
    int32_t field_0x064;
    int32_t field_0x068;
    int32_t field_0x06c;
    int32_t field_0x070;
    int32_t field_0x074;
    int32_t field_0x078;
    int32_t field_0x07c;
    int32_t field_0x080;
    int32_t field_0x084;
    int32_t field_0x088;
    int32_t field_0x08c;
    int32_t field_0x090;
    int32_t field_0x094;
    int32_t field_0x098;
    int32_t field_0x09c;
    int32_t field_0x0a0;
    int32_t field_0x0a4;
    int32_t field_0x0a8;
    int32_t field_0x0ac;
    int32_t field_0x0b0;
    int32_t field_0x0b4;
    int32_t field_0x0b8;
    int32_t field_0x0bc;
    int32_t display_width;
    int32_t display_height;
    struct IDirectDrawClipper *clipper;
    CMainFrameMouseFn lbutton_down_callback;
    int32_t lbutton_up_callback;
    int32_t rbutton_down_callback;
    int32_t rbutton_up_callback;
    int32_t mouse_move_callback;
    CMainFrameKeyFn key_up_callback;
    CMainFrameCharFn char_callback;
    const struct KeyDispatchEntry *const *key_dispatch_table;
    const struct KeyDispatchEntry *const *key_dispatch_tables;
    uint8_t sub_0x0f0[0x10];
    int32_t window_width;
    int32_t window_height;
    int32_t flipped_to_gdi;
    int32_t records_marked;
    uint32_t key_modifier_bits;
    int32_t timer_id;
    AM_METHODS(CMainFrame)
};
AM_FIELD_AT(struct CMainFrame, hwnd, 0x1c);
AM_FIELD_AT(struct CMainFrame, field_0x0bc, 0xbc);
AM_FIELD_AT(struct CMainFrame, display_width, 0xc0);
AM_FIELD_AT(struct CMainFrame, rbutton_up_callback, 0xd8);
AM_FIELD_AT(struct CMainFrame, key_up_callback, 0xe0);
AM_FIELD_AT(struct CMainFrame, char_callback, 0xe4);
AM_FIELD_AT(struct CMainFrame, sub_0x0f0, 0xf0);
AM_FIELD_AT(struct CMainFrame, window_width, 0x100);
AM_FIELD_AT(struct CMainFrame, window_height, 0x104);
AM_FIELD_AT(struct CMainFrame, flipped_to_gdi, 0x108);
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
    struct CMainFrame *main_wnd;
    uint8_t unknown_0x020[0x48];
    void *module_handle;
    uint8_t unknown_0x06c[0x4];
    char *cmd_line;
    int32_t show_cmd;
    const char *window_title;
    uint8_t unknown_0x07c[0x44];
    uint32_t product_version_ms;
    uint32_t product_version_ls;
    uint32_t file_version_ms;
    uint32_t file_version_ls;
    AM_METHODS(App)
};
AM_FIELD_AT(struct App, main_wnd, 0x1c);
AM_FIELD_AT(struct App, module_handle, 0x68);
AM_FIELD_AT(struct App, cmd_line, 0x70);
AM_FIELD_AT(struct App, show_cmd, 0x74);
AM_FIELD_AT(struct App, product_version_ms, 0xc0);
AM_FIELD_AT(struct App, file_version_ls, 0xcc);

struct DirectPlaySessionDesc {
    uint32_t size;
    uint32_t field_0x004;
    uint32_t field_0x008[4];
    uint32_t guid_application[4];
    uint32_t max_players;
    uint32_t current_players;
    char *session_name_a;
    uint32_t field_0x034;
    uint32_t field_0x038;
    uint32_t field_0x03c;
    int32_t army_slots;
    uint32_t field_0x044;
    uint32_t field_0x048;
    uint32_t field_0x04c;
};
AM_FIELD_AT(struct DirectPlaySessionDesc, field_0x004, 0x4);
AM_FIELD_AT(struct DirectPlaySessionDesc, guid_application, 0x18);
AM_FIELD_AT(struct DirectPlaySessionDesc, max_players, 0x28);
AM_FIELD_AT(struct DirectPlaySessionDesc, current_players, 0x2c);
AM_FIELD_AT(struct DirectPlaySessionDesc, session_name_a, 0x30);
AM_FIELD_AT(struct DirectPlaySessionDesc, army_slots, 0x40);
AM_STATIC_ASSERT(sizeof(struct DirectPlaySessionDesc) == 0x50, "DirectPlaySessionDesc size");

struct NetSystemMsg {
    uint32_t message_type;
    uint32_t field_0x004;
    uint32_t id;
    uint32_t field_0x00c[5];
    char *army_name;
};
AM_FIELD_AT(struct NetSystemMsg, id, 0x8);
AM_FIELD_AT(struct NetSystemMsg, army_name, 0x20);

struct NetConnection {
    int32_t field_0x000;
    union {
        struct {
            int32_t field_0x004;
            int32_t field_0x008;
            int32_t field_0x00c;
            int32_t field_0x010;
        };
        int32_t army_slot_used_by_army[4];
        int32_t field_0x004_by_index[1];
    };
    union {
        int32_t field_0x014;
        int32_t field_0x014_by_index[1];
    };
    int32_t field_0x018;
    union {
        struct {
            int32_t field_0x01c;
            int32_t field_0x020;
            int32_t field_0x024;
            int32_t field_0x028;
            int32_t field_0x02c;
            int32_t field_0x030;
            int32_t field_0x034;
            int32_t field_0x038;
            int32_t field_0x03c;
            int32_t field_0x040;
            int32_t field_0x044;
            int32_t field_0x048;
            float field_0x04c;
            float field_0x050;
            int32_t field_0x054;
            int32_t field_0x058;
            union {
                struct {
                    int16_t field_0x05c;
                    int16_t field_0x05e;
                };
                int32_t field_0x05c_dword;
            };
            int32_t field_0x060;
            int32_t field_0x064;
            int32_t field_0x068;
            int32_t field_0x06c;
            int32_t field_0x070;
            int32_t field_0x074;
            int32_t field_0x078;
            int32_t field_0x07c;
            int32_t field_0x080;
            int32_t field_0x084;
            int32_t field_0x088;
            int32_t field_0x08c;
            int32_t field_0x090;
        };
        uint32_t tick_ring[30];
    };
    union {
        struct {
            int32_t field_0x094;
            int32_t field_0x098;
            int32_t field_0x09c;
            int32_t field_0x0a0;
            int32_t field_0x0a4;
            int32_t field_0x0a8;
            int32_t field_0x0ac;
            int32_t field_0x0b0;
            int32_t field_0x0b4;
            int32_t field_0x0b8;
            int32_t field_0x0bc;
            int32_t field_0x0c0;
            int32_t field_0x0c4;
            int32_t field_0x0c8;
            int32_t field_0x0cc;
            int32_t field_0x0d0;
            int32_t field_0x0d4;
            int32_t field_0x0d8;
            int32_t field_0x0dc;
            int32_t field_0x0e0;
            int32_t field_0x0e4;
            int32_t field_0x0e8;
            int32_t field_0x0ec;
            int32_t field_0x0f0;
            int32_t field_0x0f4;
            int32_t field_0x0f8;
            int32_t field_0x0fc;
            int32_t field_0x100;
            int32_t field_0x104;
            int32_t field_0x108;
        };
        uint32_t sent_size_ring_buffer[30];
    };
    union {
        struct {
        int32_t field_0x10c;
        int32_t field_0x110;
        int32_t field_0x114;
        int32_t field_0x118;
        int32_t field_0x11c;
        int32_t field_0x120;
        int32_t field_0x124;
        int32_t field_0x128;
        int32_t field_0x12c;
        int32_t field_0x130;
        int32_t field_0x134;
        int32_t field_0x138;
        int32_t field_0x13c;
        int32_t field_0x140;
        int32_t field_0x144;
        int32_t field_0x148;
        int32_t field_0x14c;
        int32_t field_0x150;
        int32_t field_0x154;
        int32_t field_0x158;
        int32_t field_0x15c;
        int32_t field_0x160;
        int32_t field_0x164;
        int32_t field_0x168;
        int32_t field_0x16c;
        int32_t field_0x170;
        int32_t field_0x174;
        int32_t field_0x178;
        int32_t field_0x17c;
        int32_t field_0x180;
        };
        uint32_t received_tick_ring_buffer[30];
    };
    union {
        struct {
        int32_t field_0x184;
        int32_t field_0x188;
        int32_t field_0x18c;
        int32_t field_0x190;
        int32_t field_0x194;
        int32_t field_0x198;
        int32_t field_0x19c;
        int32_t field_0x1a0;
        int32_t field_0x1a4;
        int32_t field_0x1a8;
        int32_t field_0x1ac;
        int32_t field_0x1b0;
        int32_t field_0x1b4;
        int32_t field_0x1b8;
        int32_t field_0x1bc;
        int32_t field_0x1c0;
        int32_t field_0x1c4;
        int32_t field_0x1c8;
        int32_t field_0x1cc;
        int32_t field_0x1d0;
        int32_t field_0x1d4;
        int32_t field_0x1d8;
        int32_t field_0x1dc;
        int32_t field_0x1e0;
        int32_t field_0x1e4;
        int32_t field_0x1e8;
        int32_t field_0x1ec;
        int32_t field_0x1f0;
        int32_t field_0x1f4;
        int32_t field_0x1f8;
        };
        uint32_t received_size_ring_buffer[30];
    };
    int32_t max_received_size;
    int32_t max_sent_size;
    int32_t total_received_bytes;
    int32_t total_sent_bytes;
    int32_t received_packet_count;
    int32_t sent_packet_count;
    int32_t created_player_id;
    union {
        struct {
            int32_t field_0x218;
            int32_t field_0x21c;
            int32_t field_0x220;
            int32_t field_0x224;
        };
        int32_t army_slots[4];
    };
    int32_t slot_count;
    union {
        struct {
            int32_t field_0x22c;
            int32_t field_0x230;
            int32_t field_0x234;
            int32_t field_0x238;
        };
        int32_t bad_checksum_count_by_army[4];
    };
    void *application_guid;
    union {
        struct {
            int32_t field_0x240;
            int32_t field_0x244;
            int32_t field_0x248;
            int32_t field_0x24c;
        };
        int32_t player_id_by_army[4];
    };
    union {
        struct {
            void *field_0x250;
            int32_t field_0x254;
            int32_t field_0x258;
            int32_t field_0x25c;
        };
        char *army_name_buffers[4];
    };
    union {
        struct {
            int32_t field_0x260;
            int32_t field_0x264;
            int32_t field_0x268;
            int32_t field_0x26c;
        };
        uint32_t unanswered_send_count_by_army[4];
    };
    union {
        struct {
            int32_t field_0x270;
            int32_t field_0x274;
            int32_t field_0x278;
            int32_t field_0x27c;
        };
        int32_t field_0x270_by_army[4];
    };
    int32_t is_host;
    int32_t net_session_active;
    int32_t send_blocked;
    int32_t host_player_created;
    union {
        void *session_desc_buffer;
        struct DirectPlaySessionDesc *field_0x290_desc;
    };
    void *direct_play_interface;
    void *lobby_connection_settings;
    void *direct_play_lobby_interface;
    int32_t connected;
    int32_t lobby_connect_started;
    int32_t local_player_created;
    union {
        struct {
            int32_t field_0x2ac;
            int32_t field_0x2b0;
            int32_t field_0x2b4;
            int32_t field_0x2b8;
        };
        uint32_t army_ready_state[4];
    };
    union {
        struct {
            int32_t field_0x2bc;
            int32_t field_0x2c0;
            int32_t field_0x2c4;
            int32_t field_0x2c8;
        };
        uint32_t field_0x2bc_by_army[4];
    };
    int32_t field_0x2cc;
    int32_t field_0x2d0;
    union {
        struct {
            int32_t field_0x2d4;
            int32_t field_0x2d8;
            int32_t field_0x2dc;
            int32_t field_0x2e0;
        };
        uint32_t last_receive_tick_by_army[4];
    };
    int32_t packet_size_limit;
    int32_t registry_key_handle;
    int32_t registry_key_disposition;
    int32_t send_packet_flags;
    int32_t field_0x2f4;
    int32_t field_0x2f8;
    int32_t min_send_interval_ms;
    int32_t max_send_interval_ms;
    int32_t send_payload_limit;
    int32_t direct_play_caps;
    int32_t field_0x30c;
    int32_t caps_max_buffer_size;
    int32_t field_0x314;
    int32_t field_0x318;
    int32_t field_0x31c;
    int32_t field_0x320;
    int32_t field_0x324;
    int32_t field_0x328;
    int32_t field_0x32c;
    int32_t timeout_message_enabled;
    int32_t max_send_bytes_per_sec;
    int32_t max_receive_bytes_per_sec;
    int32_t send_rate_sample_count;
    int32_t receive_rate_sample_count;
    int32_t send_rate_over_2880_count;
    int32_t receive_rate_over_2880_count;
    AM_METHODS(NetConnection)
};
AM_FIELD_AT(struct NetConnection, field_0x000, 0x0);
AM_FIELD_AT(struct NetConnection, field_0x004, 0x4);
AM_FIELD_AT(struct NetConnection, field_0x008, 0x8);
AM_FIELD_AT(struct NetConnection, field_0x00c, 0xc);
AM_FIELD_AT(struct NetConnection, field_0x010, 0x10);
AM_FIELD_AT(struct NetConnection, field_0x014, 0x14);
AM_FIELD_AT(struct NetConnection, field_0x018, 0x18);
AM_FIELD_AT(struct NetConnection, field_0x01c, 0x1c);
AM_FIELD_AT(struct NetConnection, field_0x020, 0x20);
AM_FIELD_AT(struct NetConnection, field_0x024, 0x24);
AM_FIELD_AT(struct NetConnection, field_0x028, 0x28);
AM_FIELD_AT(struct NetConnection, field_0x02c, 0x2c);
AM_FIELD_AT(struct NetConnection, field_0x030, 0x30);
AM_FIELD_AT(struct NetConnection, field_0x034, 0x34);
AM_FIELD_AT(struct NetConnection, field_0x038, 0x38);
AM_FIELD_AT(struct NetConnection, field_0x03c, 0x3c);
AM_FIELD_AT(struct NetConnection, field_0x040, 0x40);
AM_FIELD_AT(struct NetConnection, field_0x044, 0x44);
AM_FIELD_AT(struct NetConnection, field_0x048, 0x48);
AM_FIELD_AT(struct NetConnection, field_0x04c, 0x4c);
AM_FIELD_AT(struct NetConnection, field_0x050, 0x50);
AM_FIELD_AT(struct NetConnection, field_0x054, 0x54);
AM_FIELD_AT(struct NetConnection, field_0x058, 0x58);
AM_FIELD_AT(struct NetConnection, field_0x05c, 0x5c);
AM_FIELD_AT(struct NetConnection, field_0x05e, 0x5e);
AM_FIELD_AT(struct NetConnection, field_0x060, 0x60);
AM_FIELD_AT(struct NetConnection, field_0x064, 0x64);
AM_FIELD_AT(struct NetConnection, field_0x068, 0x68);
AM_FIELD_AT(struct NetConnection, field_0x06c, 0x6c);
AM_FIELD_AT(struct NetConnection, field_0x070, 0x70);
AM_FIELD_AT(struct NetConnection, field_0x074, 0x74);
AM_FIELD_AT(struct NetConnection, field_0x078, 0x78);
AM_FIELD_AT(struct NetConnection, field_0x07c, 0x7c);
AM_FIELD_AT(struct NetConnection, field_0x080, 0x80);
AM_FIELD_AT(struct NetConnection, field_0x084, 0x84);
AM_FIELD_AT(struct NetConnection, field_0x088, 0x88);
AM_FIELD_AT(struct NetConnection, field_0x08c, 0x8c);
AM_FIELD_AT(struct NetConnection, field_0x090, 0x90);
AM_FIELD_AT(struct NetConnection, field_0x094, 0x94);
AM_FIELD_AT(struct NetConnection, field_0x098, 0x98);
AM_FIELD_AT(struct NetConnection, field_0x09c, 0x9c);
AM_FIELD_AT(struct NetConnection, field_0x0a0, 0xa0);
AM_FIELD_AT(struct NetConnection, field_0x0a4, 0xa4);
AM_FIELD_AT(struct NetConnection, field_0x0a8, 0xa8);
AM_FIELD_AT(struct NetConnection, field_0x0ac, 0xac);
AM_FIELD_AT(struct NetConnection, field_0x0b0, 0xb0);
AM_FIELD_AT(struct NetConnection, field_0x0b4, 0xb4);
AM_FIELD_AT(struct NetConnection, field_0x0b8, 0xb8);
AM_FIELD_AT(struct NetConnection, field_0x0bc, 0xbc);
AM_FIELD_AT(struct NetConnection, field_0x0c0, 0xc0);
AM_FIELD_AT(struct NetConnection, field_0x0c4, 0xc4);
AM_FIELD_AT(struct NetConnection, field_0x0c8, 0xc8);
AM_FIELD_AT(struct NetConnection, field_0x0cc, 0xcc);
AM_FIELD_AT(struct NetConnection, field_0x0d0, 0xd0);
AM_FIELD_AT(struct NetConnection, field_0x0d4, 0xd4);
AM_FIELD_AT(struct NetConnection, field_0x0d8, 0xd8);
AM_FIELD_AT(struct NetConnection, field_0x0dc, 0xdc);
AM_FIELD_AT(struct NetConnection, field_0x0e0, 0xe0);
AM_FIELD_AT(struct NetConnection, field_0x0e4, 0xe4);
AM_FIELD_AT(struct NetConnection, field_0x0e8, 0xe8);
AM_FIELD_AT(struct NetConnection, field_0x0ec, 0xec);
AM_FIELD_AT(struct NetConnection, field_0x0f0, 0xf0);
AM_FIELD_AT(struct NetConnection, field_0x0f4, 0xf4);
AM_FIELD_AT(struct NetConnection, field_0x0f8, 0xf8);
AM_FIELD_AT(struct NetConnection, field_0x0fc, 0xfc);
AM_FIELD_AT(struct NetConnection, field_0x100, 0x100);
AM_FIELD_AT(struct NetConnection, field_0x104, 0x104);
AM_FIELD_AT(struct NetConnection, field_0x108, 0x108);
AM_FIELD_AT(struct NetConnection, field_0x10c, 0x10c);
AM_FIELD_AT(struct NetConnection, field_0x110, 0x110);
AM_FIELD_AT(struct NetConnection, field_0x114, 0x114);
AM_FIELD_AT(struct NetConnection, field_0x118, 0x118);
AM_FIELD_AT(struct NetConnection, field_0x11c, 0x11c);
AM_FIELD_AT(struct NetConnection, field_0x120, 0x120);
AM_FIELD_AT(struct NetConnection, field_0x124, 0x124);
AM_FIELD_AT(struct NetConnection, field_0x128, 0x128);
AM_FIELD_AT(struct NetConnection, field_0x12c, 0x12c);
AM_FIELD_AT(struct NetConnection, field_0x130, 0x130);
AM_FIELD_AT(struct NetConnection, field_0x134, 0x134);
AM_FIELD_AT(struct NetConnection, field_0x138, 0x138);
AM_FIELD_AT(struct NetConnection, field_0x13c, 0x13c);
AM_FIELD_AT(struct NetConnection, field_0x140, 0x140);
AM_FIELD_AT(struct NetConnection, field_0x144, 0x144);
AM_FIELD_AT(struct NetConnection, field_0x148, 0x148);
AM_FIELD_AT(struct NetConnection, field_0x14c, 0x14c);
AM_FIELD_AT(struct NetConnection, field_0x150, 0x150);
AM_FIELD_AT(struct NetConnection, field_0x154, 0x154);
AM_FIELD_AT(struct NetConnection, field_0x158, 0x158);
AM_FIELD_AT(struct NetConnection, field_0x15c, 0x15c);
AM_FIELD_AT(struct NetConnection, field_0x160, 0x160);
AM_FIELD_AT(struct NetConnection, field_0x164, 0x164);
AM_FIELD_AT(struct NetConnection, field_0x168, 0x168);
AM_FIELD_AT(struct NetConnection, field_0x16c, 0x16c);
AM_FIELD_AT(struct NetConnection, field_0x170, 0x170);
AM_FIELD_AT(struct NetConnection, field_0x174, 0x174);
AM_FIELD_AT(struct NetConnection, field_0x178, 0x178);
AM_FIELD_AT(struct NetConnection, field_0x17c, 0x17c);
AM_FIELD_AT(struct NetConnection, field_0x180, 0x180);
AM_FIELD_AT(struct NetConnection, field_0x184, 0x184);
AM_FIELD_AT(struct NetConnection, field_0x188, 0x188);
AM_FIELD_AT(struct NetConnection, field_0x18c, 0x18c);
AM_FIELD_AT(struct NetConnection, field_0x190, 0x190);
AM_FIELD_AT(struct NetConnection, field_0x194, 0x194);
AM_FIELD_AT(struct NetConnection, field_0x198, 0x198);
AM_FIELD_AT(struct NetConnection, field_0x19c, 0x19c);
AM_FIELD_AT(struct NetConnection, field_0x1a0, 0x1a0);
AM_FIELD_AT(struct NetConnection, field_0x1a4, 0x1a4);
AM_FIELD_AT(struct NetConnection, field_0x1a8, 0x1a8);
AM_FIELD_AT(struct NetConnection, field_0x1ac, 0x1ac);
AM_FIELD_AT(struct NetConnection, field_0x1b0, 0x1b0);
AM_FIELD_AT(struct NetConnection, field_0x1b4, 0x1b4);
AM_FIELD_AT(struct NetConnection, field_0x1b8, 0x1b8);
AM_FIELD_AT(struct NetConnection, field_0x1bc, 0x1bc);
AM_FIELD_AT(struct NetConnection, field_0x1c0, 0x1c0);
AM_FIELD_AT(struct NetConnection, field_0x1c4, 0x1c4);
AM_FIELD_AT(struct NetConnection, field_0x1c8, 0x1c8);
AM_FIELD_AT(struct NetConnection, field_0x1cc, 0x1cc);
AM_FIELD_AT(struct NetConnection, field_0x1d0, 0x1d0);
AM_FIELD_AT(struct NetConnection, field_0x1d4, 0x1d4);
AM_FIELD_AT(struct NetConnection, field_0x1d8, 0x1d8);
AM_FIELD_AT(struct NetConnection, field_0x1dc, 0x1dc);
AM_FIELD_AT(struct NetConnection, field_0x1e0, 0x1e0);
AM_FIELD_AT(struct NetConnection, field_0x1e4, 0x1e4);
AM_FIELD_AT(struct NetConnection, field_0x1e8, 0x1e8);
AM_FIELD_AT(struct NetConnection, field_0x1ec, 0x1ec);
AM_FIELD_AT(struct NetConnection, field_0x1f0, 0x1f0);
AM_FIELD_AT(struct NetConnection, field_0x1f4, 0x1f4);
AM_FIELD_AT(struct NetConnection, field_0x1f8, 0x1f8);
AM_FIELD_AT(struct NetConnection, max_received_size, 0x1fc);
AM_FIELD_AT(struct NetConnection, max_sent_size, 0x200);
AM_FIELD_AT(struct NetConnection, total_received_bytes, 0x204);
AM_FIELD_AT(struct NetConnection, total_sent_bytes, 0x208);
AM_FIELD_AT(struct NetConnection, received_packet_count, 0x20c);
AM_FIELD_AT(struct NetConnection, sent_packet_count, 0x210);
AM_FIELD_AT(struct NetConnection, created_player_id, 0x214);
AM_FIELD_AT(struct NetConnection, field_0x218, 0x218);
AM_FIELD_AT(struct NetConnection, field_0x21c, 0x21c);
AM_FIELD_AT(struct NetConnection, field_0x220, 0x220);
AM_FIELD_AT(struct NetConnection, field_0x224, 0x224);
AM_FIELD_AT(struct NetConnection, slot_count, 0x228);
AM_FIELD_AT(struct NetConnection, field_0x22c, 0x22c);
AM_FIELD_AT(struct NetConnection, field_0x230, 0x230);
AM_FIELD_AT(struct NetConnection, field_0x234, 0x234);
AM_FIELD_AT(struct NetConnection, field_0x238, 0x238);
AM_FIELD_AT(struct NetConnection, application_guid, 0x23c);
AM_FIELD_AT(struct NetConnection, field_0x240, 0x240);
AM_FIELD_AT(struct NetConnection, field_0x244, 0x244);
AM_FIELD_AT(struct NetConnection, field_0x248, 0x248);
AM_FIELD_AT(struct NetConnection, field_0x24c, 0x24c);
AM_FIELD_AT(struct NetConnection, field_0x250, 0x250);
AM_FIELD_AT(struct NetConnection, field_0x254, 0x254);
AM_FIELD_AT(struct NetConnection, field_0x258, 0x258);
AM_FIELD_AT(struct NetConnection, field_0x25c, 0x25c);
AM_FIELD_AT(struct NetConnection, field_0x260, 0x260);
AM_FIELD_AT(struct NetConnection, field_0x264, 0x264);
AM_FIELD_AT(struct NetConnection, field_0x268, 0x268);
AM_FIELD_AT(struct NetConnection, field_0x26c, 0x26c);
AM_FIELD_AT(struct NetConnection, field_0x270, 0x270);
AM_FIELD_AT(struct NetConnection, field_0x274, 0x274);
AM_FIELD_AT(struct NetConnection, field_0x278, 0x278);
AM_FIELD_AT(struct NetConnection, field_0x27c, 0x27c);
AM_FIELD_AT(struct NetConnection, is_host, 0x280);
AM_FIELD_AT(struct NetConnection, net_session_active, 0x284);
AM_FIELD_AT(struct NetConnection, send_blocked, 0x288);
AM_FIELD_AT(struct NetConnection, host_player_created, 0x28c);
AM_FIELD_AT(struct NetConnection, session_desc_buffer, 0x290);
AM_FIELD_AT(struct NetConnection, direct_play_interface, 0x294);
AM_FIELD_AT(struct NetConnection, lobby_connection_settings, 0x298);
AM_FIELD_AT(struct NetConnection, direct_play_lobby_interface, 0x29c);
AM_FIELD_AT(struct NetConnection, connected, 0x2a0);
AM_FIELD_AT(struct NetConnection, lobby_connect_started, 0x2a4);
AM_FIELD_AT(struct NetConnection, local_player_created, 0x2a8);
AM_FIELD_AT(struct NetConnection, field_0x2ac, 0x2ac);
AM_FIELD_AT(struct NetConnection, field_0x2b0, 0x2b0);
AM_FIELD_AT(struct NetConnection, field_0x2b4, 0x2b4);
AM_FIELD_AT(struct NetConnection, field_0x2b8, 0x2b8);
AM_FIELD_AT(struct NetConnection, field_0x2bc, 0x2bc);
AM_FIELD_AT(struct NetConnection, field_0x2c0, 0x2c0);
AM_FIELD_AT(struct NetConnection, field_0x2c4, 0x2c4);
AM_FIELD_AT(struct NetConnection, field_0x2c8, 0x2c8);
AM_FIELD_AT(struct NetConnection, field_0x2cc, 0x2cc);
AM_FIELD_AT(struct NetConnection, field_0x2d0, 0x2d0);
AM_FIELD_AT(struct NetConnection, field_0x2d4, 0x2d4);
AM_FIELD_AT(struct NetConnection, field_0x2d8, 0x2d8);
AM_FIELD_AT(struct NetConnection, field_0x2dc, 0x2dc);
AM_FIELD_AT(struct NetConnection, field_0x2e0, 0x2e0);
AM_FIELD_AT(struct NetConnection, packet_size_limit, 0x2e4);
AM_FIELD_AT(struct NetConnection, registry_key_handle, 0x2e8);
AM_FIELD_AT(struct NetConnection, registry_key_disposition, 0x2ec);
AM_FIELD_AT(struct NetConnection, send_packet_flags, 0x2f0);
AM_FIELD_AT(struct NetConnection, field_0x2f4, 0x2f4);
AM_FIELD_AT(struct NetConnection, field_0x2f8, 0x2f8);
AM_FIELD_AT(struct NetConnection, min_send_interval_ms, 0x2fc);
AM_FIELD_AT(struct NetConnection, max_send_interval_ms, 0x300);
AM_FIELD_AT(struct NetConnection, send_payload_limit, 0x304);
AM_FIELD_AT(struct NetConnection, direct_play_caps, 0x308);
AM_FIELD_AT(struct NetConnection, field_0x30c, 0x30c);
AM_FIELD_AT(struct NetConnection, caps_max_buffer_size, 0x310);
AM_FIELD_AT(struct NetConnection, field_0x314, 0x314);
AM_FIELD_AT(struct NetConnection, field_0x318, 0x318);
AM_FIELD_AT(struct NetConnection, field_0x31c, 0x31c);
AM_FIELD_AT(struct NetConnection, field_0x320, 0x320);
AM_FIELD_AT(struct NetConnection, field_0x324, 0x324);
AM_FIELD_AT(struct NetConnection, field_0x328, 0x328);
AM_FIELD_AT(struct NetConnection, field_0x32c, 0x32c);
AM_FIELD_AT(struct NetConnection, timeout_message_enabled, 0x330);
AM_FIELD_AT(struct NetConnection, max_send_bytes_per_sec, 0x334);
AM_FIELD_AT(struct NetConnection, max_receive_bytes_per_sec, 0x338);
AM_FIELD_AT(struct NetConnection, send_rate_sample_count, 0x33c);
AM_FIELD_AT(struct NetConnection, receive_rate_sample_count, 0x340);
AM_FIELD_AT(struct NetConnection, send_rate_over_2880_count, 0x344);
AM_FIELD_AT(struct NetConnection, receive_rate_over_2880_count, 0x348);

struct LookupEntry20 {
    int16_t val0;
    int16_t val1;
    int16_t val2;
    int16_t pad[7];
};
AM_STATIC_ASSERT(sizeof(struct LookupEntry20) == 20, "LookupEntry20");
AM_FIELD_AT(struct LookupEntry20, val0, 0x0);
AM_FIELD_AT(struct LookupEntry20, val1, 0x2);
AM_FIELD_AT(struct LookupEntry20, val2, 0x4);

struct DriveNode {
    struct DriveNode *next;
    struct DriveNode *prev_node;
    int32_t volume_path_length;
    struct CString volume_path;
    int32_t root_directory_length;
    struct CString root_dir;
    AM_METHODS(DriveNode)
};
AM_STATIC_ASSERT(sizeof(struct DriveNode) == 0x18, "DriveNode");
AM_FIELD_AT(struct DriveNode, next, 0x00);
AM_FIELD_AT(struct DriveNode, prev_node, 0x04);
AM_FIELD_AT(struct DriveNode, volume_path_length, 0x08);
AM_FIELD_AT(struct DriveNode, volume_path, 0x0c);
AM_FIELD_AT(struct DriveNode, root_directory_length, 0x10);
AM_FIELD_AT(struct DriveNode, root_dir, 0x14);

struct DriveManager {
    struct CString current_drive;
    struct CString cwd;
    int32_t current_path;
    int32_t cdrom_search_status;
    struct DriveNode *drive_list_head;
    struct DriveNode *drive_list_tail;
    int32_t skip_cwd_search;
    struct CString volume_label;
    AM_METHODS(DriveManager)
};
AM_STATIC_ASSERT(sizeof(struct DriveManager) == 0x20, "DriveManager");
AM_FIELD_AT(struct DriveManager, current_drive, 0x00);
AM_FIELD_AT(struct DriveManager, cwd, 0x04);
AM_FIELD_AT(struct DriveManager, drive_list_head, 0x10);
AM_FIELD_AT(struct DriveManager, drive_list_tail, 0x14);
AM_FIELD_AT(struct DriveManager, volume_label, 0x1c);

struct Box16 {
    int16_t x;
    int16_t y;
    int16_t width;
    int16_t height;
};

struct Obj6a5050 {
    uint32_t flags;
    uint32_t field_0x004;
    uint32_t previous_state;
    int32_t field_0x00c;
    int32_t second_colour_index;
    uint32_t state_values[5];
    int32_t handler_event0;
    int32_t handler_event1;
    void *handler_event2;
    int32_t handler_event3;
    int32_t field_0x038;
    int32_t needs_redraw;
    int16_t x;
    int16_t y;
    union {
        char field_0x044[0x40];
        struct Obj6a5050 *next_0x044;
    };
    uint8_t unknown_0x084[0x41];
    uint8_t variant0_name;
    uint8_t unknown_0x0c6[0x1e];
    int32_t count;
    int32_t entry_values[7];
    uint8_t unknown_0x104[0x2];
    uint8_t variant1_name;
    uint8_t unknown_0x107[0x29];
    struct Box16 rect;
    uint8_t unknown_0x138[0xf];
    uint8_t variant23_name;
    uint8_t unknown_0x148[0x40];
    uint8_t variant4_name;
    uint8_t unknown_0x189[0x43];
    struct Image variant0_image;
    struct Image variant1_image;
    struct Image variant23_image;
    struct Image variant4_image;
    int32_t variant0_source;
    const char *variant1_source;
    const char *variant23_source;
    const char *image;
    union {
        struct Box16 bounds_0x2fc;
        struct {
            int16_t box_x;
            int16_t box_y;
            int16_t box_width;
            int16_t field_0x302;
        };
    };
    union {
        struct Box16 bounds_0x304;
        struct {
            int16_t left;
            int16_t top;
            int16_t field_0x308;
            int16_t height;
        };
    };
    union {
        struct Box16 variant0_4_offset;
        struct {
            uint8_t unknown_0x30c[0x4];
            int16_t variant0_4_width;
            int16_t variant0_4_height;
        };
    };
    struct Box16 variant1_offset;
    struct Box16 variant23_offset;
    int32_t key_accepted;
    int32_t field_0x328;
    int32_t max_text_length;
    int32_t text_width;
    struct Obj6a5050 *field_0x334;
    AM_METHODS(Obj6a5050)
};
AM_FIELD_AT(struct Obj6a5050, field_0x004, 0x4);
AM_FIELD_AT(struct Obj6a5050, handler_event0, 0x28);
AM_FIELD_AT(struct Obj6a5050, field_0x038, 0x38);
AM_FIELD_AT(struct Obj6a5050, x, 0x40);
AM_FIELD_AT(struct Obj6a5050, field_0x044, 0x44);
AM_FIELD_AT(struct Obj6a5050, count, 0x0e4);
AM_FIELD_AT(struct Obj6a5050, entry_values, 0x0e8);
AM_FIELD_AT(struct Obj6a5050, variant0_name, 0x0c5);
AM_FIELD_AT(struct Obj6a5050, variant1_name, 0x106);
AM_FIELD_AT(struct Obj6a5050, variant23_name, 0x147);
AM_FIELD_AT(struct Obj6a5050, variant4_name, 0x188);
AM_FIELD_AT(struct Obj6a5050, variant0_image, 0x1cc);
AM_FIELD_AT(struct Obj6a5050, variant1_image, 0x214);
AM_FIELD_AT(struct Obj6a5050, variant23_image, 0x25c);
AM_FIELD_AT(struct Obj6a5050, variant4_image, 0x2a4);
AM_FIELD_AT(struct Obj6a5050, variant0_source, 0x2ec);
AM_FIELD_AT(struct Obj6a5050, variant1_source, 0x2f0);
AM_FIELD_AT(struct Obj6a5050, variant23_source, 0x2f4);
AM_FIELD_AT(struct Obj6a5050, image, 0x2f8);
AM_FIELD_AT(struct Obj6a5050, box_x, 0x2fc);
AM_FIELD_AT(struct Obj6a5050, bounds_0x2fc, 0x2fc);
AM_FIELD_AT(struct Obj6a5050, bounds_0x304, 0x304);
AM_FIELD_AT(struct Obj6a5050, variant0_4_offset, 0x30c);
AM_FIELD_AT(struct Obj6a5050, variant1_offset, 0x314);
AM_FIELD_AT(struct Obj6a5050, variant23_offset, 0x31c);
AM_FIELD_AT(struct Obj6a5050, variant0_4_width, 0x310);
AM_FIELD_AT(struct Obj6a5050, key_accepted, 0x324);
AM_FIELD_AT(struct Obj6a5050, field_0x328, 0x328);
AM_FIELD_AT(struct Obj6a5050, max_text_length, 0x32c);
AM_FIELD_AT(struct Obj6a5050, field_0x334, 0x334);
AM_STATIC_ASSERT(sizeof(struct Obj6a5050) == 0x338, "Obj6a5050");

struct Rec4c8c20 {
    uint32_t field_0x000;
    int32_t field_0x004;
    int32_t field_0x008;
    uint8_t unknown_0x00c[0x18];
    int32_t field_0x024;
    char *text;
    uint8_t unknown_0x02c[0x104];
    struct Box16 text_rect;
    int32_t field_0x138;
    int32_t field_0x13c;
};
AM_FIELD_AT(struct Rec4c8c20, field_0x024, 0x24);
AM_FIELD_AT(struct Rec4c8c20, text_rect, 0x130);
AM_STATIC_ASSERT(sizeof(struct Rec4c8c20) == 0x140, "Rec4c8c20");

struct Rec4c8290 {
    int32_t label_text_colour_index;
    int32_t state0_colour_index;
    int32_t state1_colour_index;
    int32_t state23_colour_index;
    int32_t state4_colour_index;
    int32_t state0_alt_colour_index;
    int32_t second_colour_index;
    int32_t field_0x01c;
};
AM_STATIC_ASSERT(sizeof(struct Rec4c8290) == 0x20, "Rec4c8290");

struct WeaponTypeRecord {
    int16_t reload_ms;
    uint8_t unknown_0x002[6];
    int16_t min_range;
    int16_t max_range;
    uint8_t unknown_0x00c[4];
    int16_t effect_amount_percent;
    uint8_t unknown_0x012[2];
    int16_t speed;
    int16_t height_velocity;
};
AM_FIELD_AT(struct WeaponTypeRecord, min_range, 0x8);
AM_FIELD_AT(struct WeaponTypeRecord, effect_amount_percent, 0x10);
AM_FIELD_AT(struct WeaponTypeRecord, height_velocity, 0x16);
AM_STATIC_ASSERT(sizeof(struct WeaponTypeRecord) == 0x18, "WeaponTypeRecord");

struct AudioEntry {
    int32_t field_0x000;
    int32_t field_0x004;
    union {
        uint16_t field_0x008;
        struct {
            uint8_t field_0x008_low;
            uint8_t flags_high_byte_0x40;
        };
    };
    uint8_t unknown_0x00a[2];
    int32_t sound_handle;
#if defined(__cplusplus) && defined(__GNUC__)
#include "audio_entry_members.h"
#endif
};
AM_FIELD_AT(struct AudioEntry, field_0x004, 0x4);
AM_FIELD_AT(struct AudioEntry, field_0x008, 0x8);
AM_FIELD_AT(struct AudioEntry, sound_handle, 0xc);
AM_STATIC_ASSERT(sizeof(struct AudioEntry) == 0x10, "AudioEntry");

struct ActionState {
    int32_t row;
    int32_t frame_position_x;
    int32_t frame_position_y;
    int32_t direction;
    int32_t requested_action;
    int32_t action;
    int32_t entry_index;
    struct ObjE4 *sprite;
    int32_t last_direction;
    AM_METHODS(ActionState)
};
AM_FIELD_AT(struct ActionState, entry_index, 0x18);
AM_FIELD_AT(struct ActionState, sprite, 0x1c);
AM_STATIC_ASSERT(sizeof(struct ActionState) == 0x24, "ActionState");

struct ActionRecord {
    void *data_base;
    void *records;
    int32_t field_0x008;
};
AM_STATIC_ASSERT(sizeof(struct ActionRecord) == 0xc, "ActionRecord");

struct ActionStep {
    int16_t frame;
    int16_t field_0x002;
    int16_t callback_sequence_id;
};
AM_FIELD_AT(struct ActionStep, field_0x002, 0x2);
AM_STATIC_ASSERT(sizeof(struct ActionStep) == 0x6, "ActionStep");

struct AiDefaultLeafRecord {
    uint32_t entry_status_code;
    uint8_t output_byte;
    uint8_t unknown_0x005;
    uint16_t lookup_result;
    uint16_t key;
    uint8_t unknown_0x00a[2];
    int32_t sound_ids[4];
    union {
        int32_t sound_table[(0xc8 - 0x1c) / 4];
        struct {
            uint8_t unknown_0x01c[8];
            char mission_text[0x65 - 0x24];
            char mission_string[0xc8 - 0x65];
        };
    };
    AM_METHODS(AiDefaultLeafRecord)
};
AM_FIELD_AT(struct AiDefaultLeafRecord, key, 0x8);
AM_FIELD_AT(struct AiDefaultLeafRecord, sound_table, 0x1c);
AM_STATIC_ASSERT(sizeof(struct AiDefaultLeafRecord) == 0xc8, "AiDefaultLeafRecord");

struct AiDefaultSubRecord {
    uint32_t entry_status_code;
    uint16_t key;
    char smack_file_name[0xc6];
    int32_t leaf_index_upper_bound;
    struct AiDefaultLeafRecord leaf_entries[4];
};
AM_FIELD_AT(struct AiDefaultSubRecord, smack_file_name, 0x6);
AM_FIELD_AT(struct AiDefaultSubRecord, leaf_index_upper_bound, 0xcc);
AM_FIELD_AT(struct AiDefaultSubRecord, leaf_entries, 0xd0);
AM_STATIC_ASSERT(sizeof(struct AiDefaultSubRecord) == 0x3f0, "AiDefaultSubRecord");

struct StatsFileEntry {
    uint16_t field_0x0;
    uint8_t field_0x2;
    uint8_t field_0x3;
};
AM_STATIC_ASSERT(sizeof(struct StatsFileEntry) == 4, "StatsFileEntry");

struct AiDefaultRecord {
    uint32_t field_0x000;
    uint16_t record_id;
    uint8_t unknown_0x006[2];
    int32_t sound_id;
    uint8_t unknown_0x00c[0x41];
    char text_buffer[0x41];
    char image_name[0x42];
    int32_t field_0x0d0;
    struct AiDefaultSubRecord sub_entries[4];
};
AM_FIELD_AT(struct AiDefaultRecord, sound_id, 0x8);
AM_FIELD_AT(struct AiDefaultRecord, field_0x0d0, 0xd0);
AM_FIELD_AT(struct AiDefaultRecord, sub_entries, 0xd4);

struct Rec419430GroupCount {
    uint8_t unknown_0x000[0x1a0];
    uint32_t field_0x1a0;
    uint8_t unknown_0x1a4[0x24c];
};
AM_FIELD_AT(struct Rec419430GroupCount, field_0x1a0, 0x1a0);
AM_STATIC_ASSERT(sizeof(struct Rec419430GroupCount) == 0x3f0, "Rec419430GroupCount");

struct Rec419430Entry {
    uint8_t unknown_0x000[0x10];
    uint16_t field_0x010;
    uint8_t unknown_0x012[0xb6];
};
AM_FIELD_AT(struct Rec419430Entry, field_0x010, 0x10);
AM_STATIC_ASSERT(sizeof(struct Rec419430Entry) == 0xc8, "Rec419430Entry");

struct Rec419430LeafView {
    uint8_t unknown_0x000[0x10];
    struct Rec419430Entry field_0x010[4];
};
AM_FIELD_AT(struct Rec419430LeafView, field_0x010, 0x10);

struct ObjE4Frame {
    int16_t duration;
    int16_t image_index;
    int16_t x_pivot;
    int16_t y_pivot;
    int16_t x_offset;
    int16_t y_offset;
};
AM_STATIC_ASSERT(sizeof(struct ObjE4Frame) == 0xc, "ObjE4Frame");

struct ObjE4Seq {
    int16_t frame_count;
    int16_t command_count;
    int16_t direction_step;
    int16_t direction_speed;
    struct ObjE4Frame *frames;
    struct ObjE4Image *images;
    uint8_t unknown_0x010[2];
    int16_t callback_frame;
};
AM_FIELD_AT(struct ObjE4Seq, frames, 0x8);
AM_FIELD_AT(struct ObjE4Seq, images, 0xc);
AM_FIELD_AT(struct ObjE4Seq, callback_frame, 0x12);

struct ObjE4SeqEntry {
    int16_t entry_id;
    int16_t next_id;
    struct ObjE4Seq *anim_seq;
    uint8_t deleted;
    uint8_t unknown_0x009[3];
};
AM_FIELD_AT(struct ObjE4SeqEntry, anim_seq, 0x4);
AM_STATIC_ASSERT(sizeof(struct ObjE4SeqEntry) == 0xc, "0x414440: stride 0xc");

struct ObjE4SeqTable {
    int16_t entry_count;
    uint8_t unknown_0x002[2];
    struct ObjE4SeqEntry *sequence_entries;
    AM_METHODS(ObjE4SeqTable)
};
AM_FIELD_AT(struct ObjE4SeqTable, sequence_entries, 0x4);

struct ObjE4Image {
    union {
        void *sprite_data;
        IDirectDrawSurface *field_0x000_surface;
    };
    void *mask;
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
    int32_t source_rect_left;
    int32_t source_rect_top;
    int32_t image_width;
    int32_t image_height;
    int16_t hotspot_x;
    int16_t hotspot_y;
    int16_t base_hotspot_x;
    int16_t base_hotspot_y;
    uint8_t unknown_0x030[8];
    uint8_t pixel_value;
    uint8_t unknown_0x039;
    uint16_t flag_bits;
    uint8_t rle_format_selector;
    uint8_t unknown_0x03d[0xb];
};
AM_FIELD_AT(struct ObjE4Image, sprite_data, 0x0);
AM_FIELD_AT(struct ObjE4Image, source_rect_left, 0x18);
AM_FIELD_AT(struct ObjE4Image, source_rect_top, 0x1c);
AM_FIELD_AT(struct ObjE4Image, image_width, 0x20);
AM_FIELD_AT(struct ObjE4Image, image_height, 0x24);
AM_FIELD_AT(struct ObjE4Image, hotspot_x, 0x28);
AM_FIELD_AT(struct ObjE4Image, pixel_value, 0x38);
AM_FIELD_AT(struct ObjE4Image, flag_bits, 0x3a);
AM_FIELD_AT(struct ObjE4Image, rle_format_selector, 0x3c);
AM_STATIC_ASSERT(sizeof(struct ObjE4Image) == 0x48, "ObjE4Image");

struct GridCellLink;
struct CellGrid {
    int32_t row_width;
    int32_t row_count;
    int32_t shift;
    int32_t row_shift;
    struct GridCellLink **cell_list_heads;
};
AM_FIELD_AT(struct CellGrid, row_width, 0x0);
AM_FIELD_AT(struct CellGrid, shift, 0x8);
AM_FIELD_AT(struct CellGrid, row_shift, 0xc);
AM_FIELD_AT(struct CellGrid, cell_list_heads, 0x10);
AM_STATIC_ASSERT(sizeof(struct CellGrid) == 0x14, "stride of CreateObject's list heads");

struct ObjE4;
struct GridCellLink {
    struct ObjE4 *owner;
    struct GridCellLink *field_0x004;
    struct GridCellLink *next;
    int32_t cell_index;
};
AM_STATIC_ASSERT(sizeof(struct GridCellLink) == 0x10, "CreateObject: stride 0x10");

struct CellByteMap {
    struct tagRECT cell_rect;
    int8_t *cell_values;
};

struct CellMask810 {
    int32_t first_column;
    int32_t first_row;
    int32_t end_column;
    int32_t end_row;
    uint8_t cells[0x800];
};
AM_STATIC_ASSERT(sizeof(struct CellMask810) == 0x810, "CellMask810");

struct SoundPlayRecord {
    int16_t field_0x000[2];
    int16_t field_0x004;
    uint8_t unknown_0x006[2];
    uint32_t area_bounds;
    int32_t damage_scale;
    uint32_t excluded_object;
    uint32_t explosion_sequence;
    int32_t sound_id;
};
AM_STATIC_ASSERT(sizeof(struct SoundPlayRecord) == 0x1c, "0x434db0: allocation size");

struct AsfObjectRecord {
    uint32_t id;
    uint16_t field_0x004;
    uint16_t unknown_0x006;
    uint32_t field_0x008;
    uint32_t pos;
    uint32_t field_0x010;
    union {
        uint32_t field_0x014_dword;
        struct {
            uint8_t flags_0x20_0x4;
            uint8_t flags_0x40;
            uint16_t weapon_count;
        };
    };
    union {
        uint32_t field_0x018_dword;
        uint8_t field_0x018;
    };
    AM_METHODS(AsfObjectRecord)
};
AM_STATIC_ASSERT(sizeof(struct AsfObjectRecord) == 0x1c, "0x46b750 input");

struct ObjE4 {
    uint32_t flags_linked_0x2;
    struct ObjE4Image *current_image;
    uint32_t field_0x008;
    union {
        int32_t field_0x00c;
        struct Trooper *field_0x00c_unit;
        struct Obj4490d0 *field_0x00c_army;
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
        int32_t field_0x018_dword;
        struct {
            int16_t height;
            int16_t previous_height;
        };
    };
    int32_t rect_left;
    int32_t field_0x020;
    int32_t field_0x024;
    int32_t bottom;
    int16_t grid_link_count;
    uint8_t unknown_0x02e[2];
    struct GridCellLink *cell_nodes;
    struct ObjE4Image *image_copy;
    int32_t grid_type;
    uint16_t field_0x03c;
    uint8_t unknown_0x03e[0x32];
    int32_t field_0x070;
    uint16_t time_ms;
    uint8_t unknown_0x076[2];
    struct SoundPlayRecord *sound_record;
    struct ObjE4Image *image_records;
    int16_t *seq_table;
    struct ObjE4Seq *current_sequence;
    struct ObjE4Frame *frame_array;
    int32_t frame_start_ms;
    int32_t move_stamp_ms;
    int16_t frame_elapsed_ms;
    int16_t frame_index;
    int16_t sequence_id;
    int16_t dir_index;
    int16_t dir_slot;
    int16_t restart_sequence_id;
    int16_t target_dir_index;
    int16_t saved_speed;
    uint8_t unknown_0x0a4[0x8];
    int16_t speed;
    int16_t upper_half;
    int16_t step_y;
    int16_t height_velocity;
    int16_t move_distance;
    int16_t field_0x0b6;
    union {
        int32_t field_0x0b8;
        float position_x;
        struct {
            int16_t field_0x0b8_word;
            int16_t field_0x0ba;
        };
    };
    union {
        int32_t field_0x0bc;
        float y_fraction;
    };
    union {
        int32_t field_0x0c0;
        float height_fraction;
    };
    int16_t pivot_to_left;
    int16_t pivot_to_top;
    int16_t pivot_to_right;
    int16_t pivot_to_bottom;
    int16_t callback_sequence_id;
    int16_t callback_frame;
    void (ObjE4::*field_0x0d0)(void);
    struct ObjE4 *next;
    union {
        int32_t field_0x0d8;
        struct ObjE4 *base_obj;
    };
    uint8_t mode;
    uint8_t unknown_0x0dd;
    uint8_t unknown_0x0de[0x2];
    int32_t sound_id;
    AM_METHODS(ObjE4)
};
AM_FIELD_AT(struct ObjE4, flags_linked_0x2, 0x0);
AM_FIELD_AT(struct ObjE4, current_image, 0x4);
AM_FIELD_AT(struct ObjE4, field_0x008, 0x8);
AM_FIELD_AT(struct ObjE4, field_0x00c, 0xc);
AM_FIELD_AT(struct ObjE4, x, 0x10);
AM_FIELD_AT(struct ObjE4, y, 0x12);
AM_FIELD_AT(struct ObjE4, previous_point, 0x14);
AM_FIELD_AT(struct ObjE4, height, 0x18);
AM_FIELD_AT(struct ObjE4, previous_height, 0x1a);
AM_FIELD_AT(struct ObjE4, image_records, 0x7c);
AM_FIELD_AT(struct ObjE4, time_ms, 0x74);
AM_FIELD_AT(struct ObjE4, sound_record, 0x78);
AM_FIELD_AT(struct ObjE4, seq_table, 0x80);
AM_FIELD_AT(struct ObjE4, current_sequence, 0x84);
AM_FIELD_AT(struct ObjE4, frame_array, 0x88);
AM_FIELD_AT(struct ObjE4, frame_start_ms, 0x8c);
AM_FIELD_AT(struct ObjE4, move_stamp_ms, 0x90);
AM_FIELD_AT(struct ObjE4, frame_elapsed_ms, 0x94);
AM_FIELD_AT(struct ObjE4, frame_index, 0x96);
AM_FIELD_AT(struct ObjE4, sequence_id, 0x98);
AM_FIELD_AT(struct ObjE4, dir_index, 0x9a);
AM_FIELD_AT(struct ObjE4, dir_slot, 0x9c);
AM_FIELD_AT(struct ObjE4, restart_sequence_id, 0x9e);
AM_FIELD_AT(struct ObjE4, target_dir_index, 0xa0);
AM_FIELD_AT(struct ObjE4, saved_speed, 0xa2);
AM_FIELD_AT(struct ObjE4, speed, 0xac);
AM_FIELD_AT(struct ObjE4, upper_half, 0xae);
AM_FIELD_AT(struct ObjE4, step_y, 0xb0);
AM_FIELD_AT(struct ObjE4, height_velocity, 0xb2);
AM_FIELD_AT(struct ObjE4, move_distance, 0xb4);
AM_FIELD_AT(struct ObjE4, field_0x0b8, 0xb8);
AM_FIELD_AT(struct ObjE4, field_0x0ba, 0xba);
AM_FIELD_AT(struct ObjE4, field_0x0bc, 0xbc);
AM_FIELD_AT(struct ObjE4, field_0x0c0, 0xc0);
AM_FIELD_AT(struct ObjE4, pivot_to_left, 0xc4);
AM_FIELD_AT(struct ObjE4, pivot_to_top, 0xc6);
AM_FIELD_AT(struct ObjE4, pivot_to_right, 0xc8);
AM_FIELD_AT(struct ObjE4, pivot_to_bottom, 0xca);
AM_FIELD_AT(struct ObjE4, callback_sequence_id, 0xcc);
AM_FIELD_AT(struct ObjE4, callback_frame, 0xce);
AM_FIELD_AT(struct ObjE4, field_0x0d0, 0xd0);
AM_FIELD_AT(struct ObjE4, next, 0xd4);
AM_FIELD_AT(struct ObjE4, field_0x0d8, 0xd8);
AM_FIELD_AT(struct ObjE4, mode, 0xdc);
AM_FIELD_AT(struct ObjE4, sound_id, 0xe0);
AM_FIELD_AT(struct ObjE4, image_copy, 0x34);
AM_STATIC_ASSERT(sizeof(struct ObjE4) == 0xe4, "ObjE4");

struct KeyDispatchEntry {
    uint32_t key_min;
    uint32_t key_max;
    void (AM_FASTCALL *field_0x008)(uint32_t value, uint32_t arg);
    uint32_t modifier_bits;
};
AM_STATIC_ASSERT(sizeof(struct KeyDispatchEntry) == 0x10, "KeyDispatchEntry");

struct Mask16 {
    int16_t x_offset;
    int16_t y_offset;
    uint16_t row_bits[16];
};
AM_STATIC_ASSERT(sizeof(struct Mask16) == 0x24, "Mask16");

struct TargetNode;

struct Rec504b44 {
    int32_t kind;
    uint8_t unknown_0x004[4];
    uint16_t hit_points;
    int16_t accel_divisor;
    int16_t mode_divisor;
    int16_t alt_divisor;
    uint8_t unknown_0x010[2];
    int16_t forward_speed_limit;
    int16_t reverse_speed_limit;
    uint8_t unknown_0x016[2];
    int16_t count;
    uint8_t unknown_0x01a[0xa];
    uint16_t field_0x024;
    uint16_t field_0x026;
};
AM_FIELD_AT(struct Rec504b44, hit_points, 0x08);
AM_FIELD_AT(struct Rec504b44, forward_speed_limit, 0x12);
AM_FIELD_AT(struct Rec504b44, count, 0x18);
AM_FIELD_AT(struct Rec504b44, field_0x024, 0x24);
AM_STATIC_ASSERT(sizeof(struct Rec504b44) == 0x28, "Rec504b44");

struct Rec4f7310 {
    uint16_t field_0x000[16];
};
AM_STATIC_ASSERT(sizeof(struct Rec4f7310) == 0x20, "Rec4f7310");

struct VehiclePathState;

struct Vehicle {
    uint32_t packed_type_flags;
    union {
        uint32_t packed_point;
        int16_t coordinates[2];
    };
    int16_t angle;
    uint8_t unknown_0x00a[2];
    uint32_t cell;
    uint8_t unknown_0x010[4];
    uint16_t field_0x014;
    uint16_t unknown_0x016;
    uint32_t field_0x018;
    uint16_t field_0x01c;
    uint16_t max_health;
    struct Weapon *weapon;
    uint8_t flags_unsighted_by_army0_0x4;
    uint8_t fire_range;
    uint8_t unknown_0x026[2];
    uint16_t fire_angle;
    uint8_t unknown_0x02a[2];
    struct TargetNode *target_node;
    uint8_t unknown_0x030[0x2c];
    const char *mission_string;
    uint8_t unknown_0x060[8];
    uint32_t field_0x068;
    int16_t deployment_point[2];
    int16_t deployment_angle;
    uint8_t unknown_0x072[2];
    uint8_t embedded_obj[0x28];
    struct ObjE4 *sprite;
    struct Rec4f7310 *type_table_entry;
    uint8_t unknown_0x0a4[4];
    int32_t looped_audio_handle;
    int32_t acceleration_divisor;
    int32_t mode_divisor;
    int32_t deceleration_divisor;
    int16_t requested_speed;
    int16_t current_speed;
    int16_t angle_delta;
    int16_t forward_speed_limit;
    int16_t reverse_speed_limit;
    int16_t turret_facing_angle;
    union {
        uint16_t collision_damage;
        int16_t field_0x0c4_s16;
    };
    union {
        uint16_t damage_resistance;
        int16_t field_0x0c6_s16;
    };
    uint8_t unknown_0x0c8;
    uint8_t use_second_sprite;
    uint8_t unknown_0x0ca[0xe];
    uint32_t incremented_timer_ms;
    uint32_t timer_ms;
    struct VehiclePathState *vehicle_router;
    union {
        uint32_t target_point;
        struct {
            uint16_t field_0x0e4;
            int16_t target_point_y;
        };
    };
    uint32_t collision_mode;
    uint32_t field_0x0ec;
    uint32_t health_threshold_mode;
    uint32_t aim_mode_with_target_point;
    uint32_t aim_mode_without_target_point;
    uint8_t unknown_0x0fc[4];
    int32_t pending_event_id;
    int32_t field_0x104;
    uint32_t retry_deadline;
    uint32_t collision_counter;
    struct Mask16 footprint_mask;
    uint32_t field_0x134;
    uint16_t message_word;
    int16_t override_speed;
    int16_t secondary_sprite_angle;
    int16_t sprite_angle;
    union {
        uint32_t override_point;
        int16_t signed_coords[2];
    };
    uint16_t speed_word;
    uint16_t angle_word;
    uint16_t field_0x148;
    int16_t saved_collision_count;
    struct Obj4490d0 *reverse_link;
    uint32_t next_override_time;
    uint32_t action;
    uint32_t stored_pos;
    AM_METHODS(Vehicle)
};
AM_FIELD_AT(struct Vehicle, target_node, 0x2c);
AM_FIELD_AT(struct Vehicle, sprite, 0x9c);
AM_FIELD_AT(struct Vehicle, looped_audio_handle, 0xa8);
AM_FIELD_AT(struct Vehicle, angle_delta, 0xbc);
AM_FIELD_AT(struct Vehicle, collision_damage, 0xc4);
AM_FIELD_AT(struct Vehicle, damage_resistance, 0xc6);
AM_FIELD_AT(struct Vehicle, field_0x134, 0x134);
AM_FIELD_AT(struct Vehicle, vehicle_router, 0xe0);
AM_FIELD_AT(struct Vehicle, field_0x0e4, 0xe4);
AM_FIELD_AT(struct Vehicle, field_0x0ec, 0xec);
AM_FIELD_AT(struct Vehicle, pending_event_id, 0x100);
AM_FIELD_AT(struct Vehicle, field_0x104, 0x104);
AM_FIELD_AT(struct Vehicle, turret_facing_angle, 0xc2);
AM_FIELD_AT(struct Vehicle, footprint_mask, 0x110);
AM_FIELD_AT(struct Vehicle, override_point, 0x140);
AM_FIELD_AT(struct Vehicle, field_0x148, 0x148);
AM_FIELD_AT(struct Vehicle, reverse_link, 0x14c);
AM_FIELD_AT(struct Vehicle, next_override_time, 0x150);
AM_FIELD_AT(struct Vehicle, stored_pos, 0x158);

struct Rec4b0320 {
    int32_t field_0x000;
    int32_t field_0x004;
    int32_t field_0x008;
    int32_t field_0x00c;
};
AM_STATIC_ASSERT(sizeof(struct Rec4b0320) == 0x10, "Rec4b0320");

struct Node691968Owner {
    int32_t field_0x000;
    uint32_t point;
    uint8_t unknown_0x008[0x14];
    int16_t health;
    uint8_t unknown_0x01e[0x0e];
    void *node;
};
AM_FIELD_AT(struct Node691968Owner, point, 0x04);
AM_FIELD_AT(struct Node691968Owner, health, 0x1c);
AM_FIELD_AT(struct Node691968Owner, node, 0x2c);

struct TargetNode {
    struct TargetNode *army_next;
    uint32_t field_0x004;
    union {
        uint32_t flags_bitmask;
        struct TargetNode *list_link;
    };
    struct Node691968Owner *field_0x00c;
    struct TargetNode *next_node;
    struct TargetNode *candidate_target;
    uint8_t unknown_0x018[0x6];
    uint16_t field_0x01e;
    uint16_t field_0x020;
    uint16_t targeting_count;
    struct TargetNode *targeting_nodes[1];
    AM_METHODS(TargetNode)
};
AM_FIELD_AT(struct TargetNode, field_0x004, 0x04);
AM_FIELD_AT(struct TargetNode, flags_bitmask, 0x08);
AM_FIELD_AT(struct TargetNode, field_0x00c, 0x0c);
AM_FIELD_AT(struct TargetNode, field_0x01e, 0x1e);
AM_FIELD_AT(struct TargetNode, field_0x020, 0x20);
AM_FIELD_AT(struct TargetNode, targeting_count, 0x22);
AM_FIELD_AT(struct TargetNode, targeting_nodes, 0x24);

struct GridCell {
    uint32_t field_0x000;
    uint32_t field_0x004;
    union {
        struct TargetNode *field_0x008;
        struct Obj4490d0 *first_object;
    };
};
AM_FIELD_AT(struct GridCell, field_0x008, 0x08);
AM_STATIC_ASSERT(sizeof(struct GridCell) == 0x0c, "GridCell");

struct NamedBitmapRecord {
    char name[0x20];
    struct DibImage bitmap;
    int32_t use_count;
    int32_t load_result;
    void *cached_shadow_data;
    void *cached_mask_data;
    uint32_t cached_rect[4];
    uint8_t rect_cached_flag;
    uint8_t unknown_0x05d[3];
    uint32_t requested_flags_key;
};
AM_FIELD_AT(struct NamedBitmapRecord, bitmap, 0x20);
AM_FIELD_AT(struct NamedBitmapRecord, use_count, 0x3c);
AM_FIELD_AT(struct NamedBitmapRecord, load_result, 0x40);
AM_FIELD_AT(struct NamedBitmapRecord, requested_flags_key, 0x60);
AM_STATIC_ASSERT(sizeof(struct NamedBitmapRecord) == 0x64, "0x413766: rep stos 0x19 dwords");

struct Msg425330 {
    uint16_t msg_len;
    int16_t subtype;
    uint32_t object_id;
    AM_METHODS(Msg425330)
};

struct Msg425330Len14 {
    struct Msg425330 hdr;
    int32_t override_point;
    union {
        uint16_t input_word;
        uint32_t field_0x00c_dword;
        struct {
            uint16_t field_0x00c_word;
            uint16_t message_word;
        };
    };
    union {
        uint16_t field_0x010;
        int32_t field_0x010_dword;
        struct {
            uint16_t override_speed;
            uint8_t sprite_angle;
            uint8_t secondary_sprite_angle;
        };
    };
};
AM_FIELD_AT(struct Msg425330, subtype, 0x2);
AM_FIELD_AT(struct Msg425330, object_id, 0x4);
AM_STATIC_ASSERT(sizeof(struct Msg425330) == 8, "8-byte message header");
AM_FIELD_AT(struct Msg425330Len14, override_point, 0x8);
AM_FIELD_AT(struct Msg425330Len14, input_word, 0xc);
AM_FIELD_AT(struct Msg425330Len14, message_word, 0xe);
AM_FIELD_AT(struct Msg425330Len14, field_0x010, 0x10);
AM_FIELD_AT(struct Msg425330Len14, sprite_angle, 0x12);
AM_STATIC_ASSERT(sizeof(struct Msg425330Len14) == 0x14, "0x44b2b0: 20-byte message (len 0x14)");
struct Msg424e30 {
    uint32_t field_0x000;
    uint32_t field_0x004;
    uint32_t player_flag;
};
AM_FIELD_AT(struct Msg424e30, player_flag, 0x8);

struct NetPlayerEnumEntry {
    uint32_t field_0x000;
    uint32_t field_0x004;
    const char *text;
};
AM_FIELD_AT(struct NetPlayerEnumEntry, text, 0x8);

struct ObjectMsgAttackDamage {
    uint32_t position;
    int16_t damage;
    uint8_t field_0x00e;
    uint8_t unknown_0x00f;
    uint32_t attacker_id;
};
struct Msg4346e0_unit {
    uint32_t attacker_id;
    uint16_t field_0x00c;
    uint16_t field_0x00e;
    uint16_t field_0x010;
    uint8_t damage_type;
};
struct ObjectMsgK4Sound {
    uint32_t field_0x008;
    uint16_t field_0x00c;
    uint16_t field_0x00e;
    uint32_t sound_id;
    uint8_t field_0x014;
    uint8_t field_0x015;
};
struct Msg4346e0_k2_cc {
    int16_t x;
    int16_t y;
    int16_t angle;
};
struct Msg4346e0_k2_cd {
    uint32_t field_0x008;
    uint32_t field_0x00c;
    uint32_t field_0x010;
    uint8_t field_0x014;
};
struct ObjectMsgK6Damage {
    uint32_t id;
    uint16_t low_position_word;
    uint16_t high_position_word;
    int16_t damage;
    uint8_t damage_type;
};
struct DispatchItemByKindMsg {
    uint32_t id;
    uint32_t action;
    uint32_t field_0x010;
    union {
        uint8_t field_0x014;
        uint16_t message_word;
    };
};
struct Msg4346e0_k6_16 {
    uint32_t field_0x008;
    uint8_t fire_angle_div16;
    uint8_t fire_range;
    uint8_t weapon_type;
    uint8_t army_index;
    uint8_t action;
    uint8_t field_0x011;
    uint16_t health;
};
struct Msg4346e0_k6_14 {
    uint32_t field_0x008;
    uint32_t field_0x00c;
    uint32_t field_0x010;
};
struct Msg4346e0_k6_c19 {
    uint32_t field_0x008;
    uint32_t field_0x00c;
    uint32_t field_0x010;
    uint16_t field_0x014;
};
#pragma pack(push, 1)
struct ConsumeKindCounterMsg {
    int8_t counter_kind;
    uint8_t pad_0x009;
    uint32_t field_0x00a;
};
#pragma pack(pop)
struct ObjectMsg {
    uint16_t length;
    int16_t msg_type;
    uint32_t target_object_id;
    union {
        struct ObjectMsgAttackDamage obj_c6;
        struct Msg4346e0_unit unit;
        struct ObjectMsgK4Sound k4;
        struct Msg4346e0_k2_cc k2_cc;
        struct Msg4346e0_k2_cd k2_cd;
        struct ObjectMsgK6Damage k6_c1;
        struct DispatchItemByKindMsg k6_c17;
        struct Msg4346e0_k6_c19 k6_c19;
        struct Msg4346e0_k6_14 k6_14;
        struct Msg4346e0_k6_16 k6_16;
        struct ConsumeKindCounterMsg k6_1a;
    } u;
    AM_METHODS(ObjectMsg)
};
AM_FIELD_AT(struct ObjectMsg, target_object_id, 0x4);
AM_FIELD_AT(struct ObjectMsg, u, 0x8);
AM_FIELD_AT(struct ObjectMsg, u.obj_c6.field_0x00e, 0xe);
AM_FIELD_AT(struct ObjectMsg, u.obj_c6.attacker_id, 0x10);
AM_FIELD_AT(struct ObjectMsg, u.unit.damage_type, 0x12);
AM_FIELD_AT(struct ObjectMsg, u.k4.field_0x015, 0x15);
AM_FIELD_AT(struct ObjectMsg, u.k2_cc.x, 0x8);
AM_FIELD_AT(struct ObjectMsg, u.k2_cc.y, 0xa);
AM_FIELD_AT(struct ObjectMsg, u.k2_cc.angle, 0xc);
AM_FIELD_AT(struct ObjectMsg, u.k6_c1.id, 0x8);
AM_FIELD_AT(struct ObjectMsg, u.k6_c1.low_position_word, 0xc);
AM_FIELD_AT(struct ObjectMsg, u.k6_c1.high_position_word, 0xe);
AM_FIELD_AT(struct ObjectMsg, u.k6_c1.damage, 0x10);
AM_FIELD_AT(struct ObjectMsg, u.k6_c1.damage_type, 0x12);
AM_FIELD_AT(struct ObjectMsg, u.k6_c17.id, 0x8);
AM_FIELD_AT(struct ObjectMsg, u.k6_c17.action, 0xc);
AM_FIELD_AT(struct ObjectMsg, u.k6_c17.field_0x010, 0x10);
AM_FIELD_AT(struct ObjectMsg, u.k6_c17.field_0x014, 0x14);
AM_FIELD_AT(struct ObjectMsg, u.k6_c19.field_0x008, 0x8);
AM_FIELD_AT(struct ObjectMsg, u.k6_c19.field_0x00c, 0xc);
AM_FIELD_AT(struct ObjectMsg, u.k6_c19.field_0x010, 0x10);
AM_FIELD_AT(struct ObjectMsg, u.k6_c19.field_0x014, 0x14);
AM_FIELD_AT(struct ObjectMsg, u.k6_14.field_0x008, 0x8);
AM_FIELD_AT(struct ObjectMsg, u.k6_14.field_0x00c, 0xc);
AM_FIELD_AT(struct ObjectMsg, u.k6_14.field_0x010, 0x10);
AM_FIELD_AT(struct ObjectMsg, u.k6_1a.counter_kind, 0x8);
AM_FIELD_AT(struct ObjectMsg, u.k6_1a.field_0x00a, 0xa);

struct ScriptPadMapEntry {
    int8_t entries;
    uint8_t unknown_0x001;
    int16_t script_pad_indices[16];
};
AM_STATIC_ASSERT(sizeof(struct ScriptPadMapEntry) == 0x22, "ScriptPadMapEntry");

struct ScriptPad {
    int16_t record_index;
    int16_t pad_indices;
    int8_t has_count_condition;
    uint8_t unknown_0x005;
    int16_t required_count;
    uint32_t filter_flag;
    uint8_t relation_code;
    uint8_t unknown_0x00d;
    int16_t enter_delay_x10;
    int16_t event_number;
    uint8_t unknown_0x012[2];
    uint32_t enter_event_id;
    uint32_t dispatch_arg;
    uint32_t occupant_count;
    uint8_t condition_met;
    uint8_t unknown_0x021[3];
};
AM_FIELD_AT(struct ScriptPad, filter_flag, 0x8);
AM_FIELD_AT(struct ScriptPad, event_number, 0x10);
AM_FIELD_AT(struct ScriptPad, occupant_count, 0x1c);
AM_FIELD_AT(struct ScriptPad, condition_met, 0x20);
AM_STATIC_ASSERT(sizeof(struct ScriptPad) == 0x24, "ScriptPad");

struct ScriptPadList {
    int8_t count;
    uint8_t unknown_0x001;
    int16_t indices[16];
};
AM_FIELD_AT(struct ScriptPadList, indices, 0x2);
AM_STATIC_ASSERT(sizeof(struct ScriptPadList) == 0x22, "ScriptPadList");

struct KindSoundPair {
    int32_t sound_id_event_0;
    int32_t sound_id_event_1;
    uint8_t unknown_0x8[4];
};
AM_STATIC_ASSERT(sizeof(struct KindSoundPair) == 0xc, "KindSoundPair");

struct MapObject {
    uint32_t object_id;
    union {
        uint32_t packed_coordinates;
        struct {
            int16_t point_x;
            int16_t point_y;
        };
    };
    int16_t angle;
    uint8_t unknown_0x00a[2];
    uint32_t cell;
    uint8_t unknown_0x010[0xc];
    int16_t field_0x01c;
    int16_t max_health;
    struct Weapon *weapon;
    uint8_t unknown_0x024;
    uint8_t direction;
    uint8_t unknown_0x026[2];
    int16_t dx;
    uint8_t unknown_0x02a[6];
    struct MapObject *target;
    uint8_t unknown_0x034[0x24];
    uint32_t item_number;
    char *string;
    uint8_t unknown_0x060[8];
    int16_t field_0x068;
    int16_t field_0x06a;
    int16_t frame_index;
    int8_t army_list_class;
    uint8_t field_0x06f;
    uint8_t field_0x070;
    uint8_t field_0x071;
    uint8_t olay_property;
    uint8_t field_0x073;
    int8_t field_0x074;
    uint8_t hit_count;
    int8_t animation_state;
    uint8_t cell_value_4e3564;
    uint8_t field_0x078;
    uint8_t damage_reduction;
    uint8_t traversal_peer_select;
    uint8_t unknown_0x07b;
    uint32_t embedded_sprite;
    struct ObjE4Image *sprite_image;
    uint32_t field_0x084;
    uint8_t unknown_0x088[4];
    union {
        uint32_t placed_position;
        struct {
            int16_t field_0x08c;
            int16_t position_y;
        };
    };
    uint8_t unknown_0x090[0x8];
    int32_t x;
    int32_t y;
    int32_t rect_x1;
    int32_t rect_y1;
    uint8_t unknown_0x0a8[0x10];
    int16_t field_0x0b8;
    uint8_t unknown_0x0ba[2];
    struct MapObject *next;
    struct MapObject *previous_record;
    union {
        int32_t object;
        struct StateAnimator *field_0x0c4_sobj;
    };
    uint32_t object_layer;
    uint32_t drop_time_ms;
    AM_METHODS(MapObject)
};
AM_FIELD_AT(struct MapObject, weapon, 0x20);
AM_FIELD_AT(struct MapObject, field_0x068, 0x68);
AM_FIELD_AT(struct MapObject, field_0x070, 0x70);
AM_FIELD_AT(struct MapObject, field_0x074, 0x74);
AM_FIELD_AT(struct MapObject, embedded_sprite, 0x7c);
AM_FIELD_AT(struct MapObject, field_0x08c, 0x8c);
AM_FIELD_AT(struct MapObject, field_0x0b8, 0xb8);
AM_FIELD_AT(struct MapObject, object_layer, 0xc8);
AM_FIELD_AT(struct MapObject, drop_time_ms, 0xcc);
AM_FIELD_AT(struct MapObject, string, 0x5c);
AM_STATIC_ASSERT(sizeof(struct MapObject) == 0xd0, "MapObject");

struct MapObjectWithMask {
    struct MapObject object_record;
    struct Mask16 field_0x0d0;
};
AM_STATIC_ASSERT(sizeof(struct MapObjectWithMask) == 0xf4, "MapObjectWithMask");

struct ObjE4SortNode {
    struct ObjE4 *object;
    struct ObjE4SortNode *prev_node;
    struct ObjE4SortNode *next;
};
AM_STATIC_ASSERT(sizeof(struct ObjE4SortNode) == 0xc, "ObjE4SortNode");

struct ObjectAnimation {
    int16_t image_count;
    int16_t frame_count_divisor;
    int16_t frame_count;
    uint8_t unknown_0x006[2];
    struct ObjE4Image *images;
};
AM_STATIC_ASSERT(sizeof(struct ObjectAnimation) == 0xc, "0x40da26: stride 12");

struct Rec4e322c {
    struct MapObject *record;
    int16_t frame_index;
    int16_t elapsed_ms;
};
AM_STATIC_ASSERT(sizeof(struct Rec4e322c) == 8, "0x40da9f: add esi, 8");

struct ObjHead {
    uint32_t field_0x000;
    union {
        uint32_t field_0x004;
        int16_t field_0x004_xy[2];
        struct {
            int16_t x_coord;
            int16_t y;
        };
    };
    int16_t field_0x008;
    uint8_t unknown_0x00a[2];
    int32_t field_0x00c;
    uint32_t stored_pos;
    int16_t field_0x014;
    uint8_t unknown_0x016[2];
    int32_t stored_cell;
    AM_METHODS(ObjHead)
};
AM_FIELD_AT(struct ObjHead, x_coord, 0x04);
AM_FIELD_AT(struct ObjHead, y, 0x06);
AM_FIELD_AT(struct ObjHead, field_0x00c, 0x0c);
AM_FIELD_AT(struct ObjHead, stored_cell, 0x18);
AM_STATIC_ASSERT(sizeof(struct ObjHead) == 0x1c, "ObjHead");

struct Obj42ff20 {
    struct ObjHead head;
    uint16_t field_0x01c;
    uint8_t unknown_0x01e[0x42];
    struct Obj42ff20 *field_0x060;
    int16_t overlap_scale;
    uint8_t unknown_0x066[2];
    uint16_t field_0x068;
    uint16_t field_0x06a;
    uint8_t unknown_0x06c[3];
    union {
        uint8_t field_0x06f;
        int8_t field_0x06f_s8;
    };
    uint8_t unknown_0x070[3];
    uint8_t height;
    uint8_t unknown_0x074[4];
    uint8_t field_0x078;
};
AM_FIELD_AT(struct Obj42ff20, field_0x060, 0x60);
AM_FIELD_AT(struct Obj42ff20, overlap_scale, 0x64);
AM_FIELD_AT(struct Obj42ff20, field_0x06a, 0x6a);
AM_FIELD_AT(struct Obj42ff20, field_0x078, 0x78);

struct ImageSequence {
    int32_t field_0x000;
    struct ObjE4Image **field_0x004;
    uint8_t unknown_0x008[0x18];
};
AM_STATIC_ASSERT(sizeof(struct ImageSequence) == 0x20, "0x44ca3c: shl eax,5");

struct PoolNode {
    uint32_t field_0x000;
    union {
        uint32_t table_index;
        uint8_t field_0x004_byte;
    };
    uint32_t stage_index;
    uint32_t elapsed_ms;
    uint32_t duration_ms;
    union {
        uint32_t field_0x014_dword;
        struct {
            uint16_t horizontal_sprite_step;
            uint16_t unknown_0x016;
        };
    };
    union {
        uint32_t field_0x018_dword;
        struct {
            uint16_t vertical_sprite_step;
            uint16_t unknown_0x01a;
        };
    };
    uint32_t expiry_threshold;
    struct ObjE4 *sprite;
    uint8_t unknown_0x024[4];
    uint32_t owner_id;
    int16_t slot_index;
    int16_t prev_index;
    int16_t next_index;
    uint8_t unknown_0x032[2];
};
AM_FIELD_AT(struct PoolNode, stage_index, 0x08);
AM_FIELD_AT(struct PoolNode, elapsed_ms, 0x0c);
AM_FIELD_AT(struct PoolNode, horizontal_sprite_step, 0x14);
AM_FIELD_AT(struct PoolNode, vertical_sprite_step, 0x18);
AM_FIELD_AT(struct PoolNode, expiry_threshold, 0x1c);
AM_FIELD_AT(struct PoolNode, sprite, 0x20);
AM_FIELD_AT(struct PoolNode, slot_index, 0x2c);
AM_FIELD_AT(struct PoolNode, prev_index, 0x2e);
AM_FIELD_AT(struct PoolNode, next_index, 0x30);
AM_STATIC_ASSERT(sizeof(struct PoolNode) == 0x34, "0x44e900: stride 0x34");

struct NodePool {
    int32_t last_slot_index;
    int32_t tail_active_slot_index;
    int32_t capacity;
    int32_t compaction_headroom;
    struct PoolNode *pool_array;
    AM_METHODS(NodePool)
};
AM_FIELD_AT(struct NodePool, last_slot_index, 0x00);
AM_FIELD_AT(struct NodePool, tail_active_slot_index, 0x04);
AM_FIELD_AT(struct NodePool, capacity, 0x08);
AM_FIELD_AT(struct NodePool, compaction_headroom, 0x0c);
AM_FIELD_AT(struct NodePool, pool_array, 0x10);

struct SightedObject {
    struct ObjHead head;
    uint16_t hit_points;
    int16_t divisor;
    uint8_t unknown_0x020[0x10];
    uint32_t sighting_time_ms[8];
    uint8_t unknown_0x050[8];
    uint32_t event_id;
    uint8_t unknown_0x05c[0x14];
    uint8_t flags_damaged_0x40;
    uint8_t unknown_0x071[0x53];
    int32_t field_0x0c4;
    AM_METHODS(SightedObject)
};
AM_FIELD_AT(struct SightedObject, divisor, 0x1e);
AM_FIELD_AT(struct SightedObject, sighting_time_ms, 0x30);
AM_FIELD_AT(struct SightedObject, event_id, 0x58);
AM_FIELD_AT(struct SightedObject, flags_damaged_0x40, 0x70);
AM_FIELD_AT(struct SightedObject, field_0x0c4, 0xc4);

struct Obj439080EntryObject {
    struct ObjHead head;
    uint8_t unknown_0x01c[8];
    uint8_t flags_force_active_0x10;
};

struct ArmyObjectEntry {
    void *object;
    uint8_t dispatch_kind;
    int8_t army_selector;
    uint8_t active_byte;
    uint8_t unknown_0x007;
    uint16_t converted_x;
    uint16_t converted_y;
    uint32_t field_0x00c;
    uint8_t field_0x010;
    uint8_t unknown_0x011[3];
};
AM_STATIC_ASSERT(sizeof(struct ArmyObjectEntry) == 0x14, "entry stride at 0x439246");

struct Rec4b4908 {
    uint8_t red;
    uint8_t unknown_0x001[3];
    uint8_t green;
    uint8_t unknown_0x005[3];
    uint8_t blue;
    uint8_t unknown_0x009[0x1b];
};
AM_STATIC_ASSERT(sizeof(struct Rec4b4908) == 0x24, "Rec4b4908 stride at 0x43891b");

struct MapView {
    uint32_t image_loaded;
    union {
        struct Image image;
        struct {
            uint8_t unknown_0x004[0x13];
            uint8_t field_0x017[2];
            uint8_t unknown_0x019[0xb];
            int32_t image_width;
            int32_t image_height;
            uint8_t unknown_0x02c[0x20];
        };
    };
    float scale;
    float y_scale;
    int32_t entry_count;
    struct ArmyObjectEntry *entry_list;
    int16_t center_x;
    int16_t center_y;
    AM_METHODS(MapView)
};
AM_FIELD_AT(struct MapView, image, 0x04);
AM_STATIC_ASSERT(sizeof(struct MapView) == 0x60, "0x4385d0: malloc(0x60)");

struct Obj46c390 {
    uint32_t object_id;
    int16_t position[2];
    int16_t direction;
    uint8_t unknown_0x00a[0x12];
    int16_t hit_points;
    int16_t max_hit_points;
    struct Weapon *field_0x020;
    uint8_t unknown_0x024[0x44];
    int32_t death_state_code;
    uint8_t unknown_0x06c[7];
    uint8_t map_cell_bits;
    int32_t death_direction;
    uint8_t unknown_0x078[0x20];
    int32_t field_0x098;
    int32_t field_0x09c;
    int32_t field_0x0a0;
    int32_t field_0x0a4;
    uint8_t unknown_0x0a8[0x1c0];
    struct ActionState *obj_4395b0_ptr;
    uint8_t unknown_0x26c[0x70];
    int32_t field_0x2dc;
    uint8_t unknown_0x2e0[0xc];
    uint32_t hit_sound_handle;
    uint8_t unknown_0x2f0[4];
    int32_t low_health_sound_handle;
};
AM_FIELD_AT(struct Obj46c390, field_0x098, 0x98);
AM_FIELD_AT(struct Obj46c390, hit_points, 0x1c);
AM_FIELD_AT(struct Obj46c390, death_state_code, 0x68);
AM_FIELD_AT(struct Obj46c390, obj_4395b0_ptr, 0x268);
AM_FIELD_AT(struct Obj46c390, low_health_sound_handle, 0x2f4);

struct Smack {
    uint8_t unknown_0x000[0x04];
    uint32_t width;
    uint32_t height;
    uint32_t last_frame;
    uint8_t unknown_0x010[0x58];
    uint32_t field_0x068;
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
AM_FIELD_AT(struct Smack, width, 0x04);
AM_FIELD_AT(struct Smack, height, 0x08);
AM_FIELD_AT(struct Smack, last_frame, 0x0c);
AM_FIELD_AT(struct Smack, field_0x068, 0x68);
AM_FIELD_AT(struct Smack, frame_index, 0x374);

struct SmackMovie;
struct SmackVideoVtable {
    uint32_t (SmackMovie::*slot_0x00)(void);
};
struct SmackMovie {
    const struct SmackVideoVtable *vtable;
    IDirectDrawSurface *dd_surface;
    int32_t timer_running;
    int32_t playing;
    int32_t rect_from_args;
    int32_t timer_callback_set;
    uint32_t open_flags;
    struct Smack *movie_handle;
    int32_t field_0x020;
    uint32_t surface_type;
    uint32_t timer_event_id;
    char path[0x80];
    int32_t field_0x0ac;
    int32_t field_0x0b0;
    int32_t field_0x0b4;
    int32_t field_0x0b8;
    int32_t requested_width;
    int32_t requested_height;
    AM_METHODS(SmackMovie)
};

struct Obj46bf50Resource;

struct Obj46bf50ResourceVtable {
    void (*slot_0x00)(void);
    void (*slot_0x04)(void);
    void (AM_STDCALL *slot_0x08)(struct Obj46bf50Resource *self);
    void (*slot_0x0c)(void);
    void (*slot_0x10)(void);
    void (*slot_0x14)(void);
    void (AM_STDCALL *slot_0x18)(struct Obj46bf50Resource *self,
                                  uint32_t arg_0, uint32_t arg_4,
                                  uint32_t arg_8, void *arg_c);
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

struct Obj46bf50Resource {
    const struct Obj46bf50ResourceVtable *vtable;
};

struct Obj46bf50Source;
struct Obj46bf50SourceVtable {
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
    uint32_t (AM_STDCALL *slot_0x50)(struct Obj46bf50Source *self,
                                      struct Obj46bf50Resource **out);
};

struct Obj46bf50Source {
    const struct Obj46bf50SourceVtable *vtable;
};
AM_FIELD_AT(struct SmackMovie, movie_handle, 0x1c);
AM_FIELD_AT(struct SmackMovie, path, 0x2c);
AM_STATIC_ASSERT(sizeof(struct SmackMovie) == 0xc4, "0x4439f0: operator new(0xc4)");

struct Rec504b5c {
    int16_t field_0x000;
    uint8_t unknown_0x002[0x26];
};
AM_STATIC_ASSERT(sizeof(struct Rec504b5c) == 0x28, "Rec504b5c");

struct Display {
    int32_t fullscreen;
    AM_METHODS(Display)
};

struct IndexLinkNode {
    void *obj_e4_ptr;
    int16_t index;
    int16_t previous_index;
    int16_t next_index;
    uint8_t unknown_0x00a[2];
};
AM_STATIC_ASSERT(sizeof(struct IndexLinkNode) == 0xc, "0x44c0b3: add esi,0xc");

struct IDirectSoundBuffer;
struct SoundEntry {
    int32_t id;
    int32_t field_0x004;
    uint16_t field_0x008;
    uint8_t unknown_0x00a[0x06];
    uint32_t busy_lock_flag;
    int32_t field_0x014;
    struct IDirectSoundBuffer *field_0x018;
    void *owned_heap_buffer;
    uint32_t field_0x020;
    uint32_t field_0x024;
};
AM_FIELD_AT(struct SoundEntry, field_0x004, 0x04);
AM_STATIC_ASSERT(sizeof(struct SoundEntry) == 0x28, "SoundEntry");
AM_FIELD_AT(struct SoundEntry, field_0x004, 0x04);
AM_FIELD_AT(struct SoundEntry, field_0x008, 0x08);
AM_FIELD_AT(struct SoundEntry, field_0x018, 0x18);

struct IDirectSoundBuffer;
struct tWAVEFORMATEX;
struct SoundVoice {
    int32_t field_0x000;
    int32_t sound_id;
    uint16_t field_0x008;
    uint8_t unknown_0x00a[0x06];
    uint32_t timer_id;
    uint32_t release_in_progress;
    struct IDirectSoundBuffer *field_0x018;
    struct tWAVEFORMATEX *wave_format;
    int32_t buffer_offset;
    int32_t file_offset;
    int32_t data_start_offset;
    uint32_t field_0x02c;
    uint32_t buffer_byte_size;
    int32_t buffer_sixth_bytes;
    uint32_t write_cursor;
    uint32_t previous_play_cursor;
    uint32_t bytes_played;
    uint32_t real_bytes_remaining;
    int32_t lookup_key;
    AM_METHODS(SoundVoice)
};
AM_FIELD_AT(struct SoundVoice, field_0x000, 0x00);
AM_FIELD_AT(struct SoundVoice, field_0x008, 0x08);
AM_FIELD_AT(struct SoundVoice, release_in_progress, 0x14);
AM_FIELD_AT(struct SoundVoice, field_0x018, 0x18);
AM_FIELD_AT(struct SoundVoice, wave_format, 0x1c);
AM_FIELD_AT(struct SoundVoice, field_0x02c, 0x2c);
AM_FIELD_AT(struct SoundVoice, real_bytes_remaining, 0x44);
AM_STATIC_ASSERT(sizeof(struct SoundVoice) == 0x4c, "0x469f90: stride 0x4c");

struct SoundRecord {
    int32_t field_0x000;
    int32_t slot_index;
    uint16_t field_0x008;
    uint16_t refcount;
    uint32_t field_0x00c;
    int32_t field_0x010;
    int32_t resource_size;
    uint32_t field_0x018;
    WAVEFORMATEX wave_format;
    uint8_t unknown_0x02e[0x02];
};
AM_FIELD_AT(struct SoundRecord, field_0x000, 0x00);
AM_FIELD_AT(struct SoundRecord, field_0x008, 0x08);
AM_FIELD_AT(struct SoundRecord, field_0x00c, 0x0c);
AM_FIELD_AT(struct SoundRecord, field_0x010, 0x10);
AM_FIELD_AT(struct SoundRecord, field_0x018, 0x18);
AM_STATIC_ASSERT(sizeof(struct SoundRecord) == 0x30, "0x4107b0: stride 0x30");

struct Rec4e3afc {
    uint32_t key;
    uint32_t file_handle;
    uint32_t buffer;
};
AM_FIELD_AT(struct Rec4e3afc, key, 0x00);
AM_FIELD_AT(struct Rec4e3afc, file_handle, 0x04);
AM_FIELD_AT(struct Rec4e3afc, buffer, 0x08);
AM_STATIC_ASSERT(sizeof(struct Rec4e3afc) == 0x0c, "0x410090: stride 0x0c");

struct SlotPoolEntry {
    struct ObjE4 *field_0x000;
    union {
        uint32_t field_0x004_word;
        struct {
            int16_t slot_index;
            int16_t field_0x006;
        };
    };
    union {
        uint32_t field_0x008_word;
        int16_t field_0x008;
    };
    AM_METHODS(SlotPoolEntry)
};
AM_FIELD_AT(struct SlotPoolEntry, slot_index, 0x4);
AM_FIELD_AT(struct SlotPoolEntry, field_0x006, 0x6);
AM_FIELD_AT(struct SlotPoolEntry, field_0x008, 0x8);
AM_STATIC_ASSERT(sizeof(struct SlotPoolEntry) == 0xc, "0x44c4b4 table stride");

struct Rec44c5e0Child {
    uint32_t field_0x000;
    struct ObjE4Image *image;
    uint32_t field_0x008;
    uint8_t unknown_0x00c[4];
    int16_t x;
    int16_t y;
    uint8_t unknown_0x014[4];
    int16_t field_0x018;
    uint8_t unknown_0x01a[0x22];
    int16_t field_0x03c;
    uint8_t unknown_0x03e[2];
};
AM_STATIC_ASSERT(sizeof(struct Rec44c5e0Child) == 0x40, "0x44c5e0 child");

struct ObjSlot {
    uint32_t slot_kind;
    uint8_t table_index;
    uint8_t unknown_0x005[3];
    uint32_t field_0x008;
    uint32_t field_0x00c;
    uint32_t field_0x010;
    uint32_t field_0x014;
    uint32_t field_0x018;
    int32_t direction_index;
    struct Rec44c5e0Child *child;
    uint8_t unknown_0x024[4];
    uint32_t field_0x028;
    int16_t field_0x02c;
    int16_t field_0x02e;
    int16_t field_0x030;
    uint8_t unknown_0x032[2];
};
AM_STATIC_ASSERT(sizeof(struct ObjSlot) == 0x34, "0x44c710 slot stride");

struct Point16 {
    int16_t x;
    int16_t y;
    AM_METHODS(Point16)
};
AM_STATIC_ASSERT(sizeof(struct Point16) == 4, "0x44e5b0 table stride");

struct BmpFrameTableEntry {
    uint32_t field_0x000;
    uint8_t unknown_0x004[4];
    uint32_t file_name_prefix;
    int32_t direction_count;
    struct ObjE4Image **images;
    uint32_t field_0x014;
};
AM_STATIC_ASSERT(sizeof(struct BmpFrameTableEntry) == 0x18, "0x44d540 table stride");

struct AiKeyEntry {
    int16_t field_0x000;
    int16_t field_0x002;
    int16_t field_0x004;
    int16_t field_0x006;
    int16_t layer;
    int16_t field_0x00a;
    uint8_t height;
    uint8_t cell_4e3554_increment;
    uint8_t cell_value_4e3564;
    uint8_t field_0x00f;
    uint8_t damage_reduction;
    uint8_t unknown_0x011;
    int16_t cell_update_steps;
};
AM_STATIC_ASSERT(sizeof(struct AiKeyEntry) == 0x14, "0x421501: stride 20");

struct EventBucketNode {
    uint32_t callback;
    uint32_t callback_arg;
    struct EventBucketNode *next;
};
AM_STATIC_ASSERT(sizeof(struct EventBucketNode) == 0xc, "0x44ee36: lib_malloc(0xc)");

struct Node44ede0Bucket {
    int32_t key;
    struct EventBucketNode *entries;
    struct Node44ede0Bucket *next;
};
AM_STATIC_ASSERT(sizeof(struct Node44ede0Bucket) == 0xc, "0x44ee08: lib_malloc(0xc)");

struct ControlBindingRow {
    uint32_t field_0x000;
    uint8_t unknown_0x004[0x10];
    uint8_t active;
    uint8_t key_code;
    uint8_t preset_mode_byte;
    uint8_t preset;
};
AM_FIELD_AT(struct ControlBindingRow, active, 0x14);
AM_STATIC_ASSERT(sizeof(struct ControlBindingRow) == 0x18, "0x46199f: stride 0x18");

struct EventNameEntry {
    char name[0x20];
};
AM_STATIC_ASSERT(sizeof(struct EventNameEntry) == 0x20, "EventNameEntry");

struct EventNameCount {
    int32_t count;
};

struct AnimEvent {
    int32_t event_id;
    int32_t qualifier;
    int32_t field_0x008;
    int32_t event_number;
    int32_t event_dispatcher;
};
AM_STATIC_ASSERT(sizeof(struct AnimEvent) == 0x14, "0x458a66: entry stride");

struct AnimFrameEvent {
    int32_t event;
    uint8_t wildcard;
    uint8_t unknown_0x005;
    int16_t frame_offset_x;
    int16_t frame_offset_y;
    uint8_t unknown_0x00a[2];
};
AM_STATIC_ASSERT(sizeof(struct AnimFrameEvent) == 0x0c, "0x4590e7 and 0x459f7b: frame stride");

struct EventSwitchNode {
    int32_t event_type;
    int32_t wildcard;
    uint8_t transition_index;
    uint8_t unknown_0x009[3];
    int32_t event_number;
};
AM_STATIC_ASSERT(sizeof(struct EventSwitchNode) == 0x10, "0x459a08 and 0x459a9b: switch node stride");

struct EventAction {
    int32_t frame_index;
    uint8_t action_kind;
    uint8_t unknown_0x005[3];
    int32_t frame_offset_y;
    int32_t field_0x00c;
    struct EventSwitchNode *switch_nodes;
};
AM_STATIC_ASSERT(sizeof(struct EventAction) == 0x14, "0x459afc and 0x459b95: action stride");

struct AnimState {
    uint8_t loops;
    uint8_t unknown_0x001[3];
    int32_t event_type;
    struct EventAction *actions;
    int32_t *target_state_index;
    int32_t event_entry_count;
    struct AnimEvent *event_entries;
};
AM_FIELD_AT(struct AnimState, event_type, 0x04);
AM_FIELD_AT(struct AnimState, actions, 0x08);
AM_FIELD_AT(struct AnimState, target_state_index, 0x0c);
AM_FIELD_AT(struct AnimState, event_entry_count, 0x10);
AM_FIELD_AT(struct AnimState, event_entries, 0x14);
AM_STATIC_ASSERT(sizeof(struct AnimState) == 0x18, "0x4589ef and 0x4589f6: table stride");

struct StateAnimator {
    struct MapObject *field_0x000;
    uint8_t enabled;
    uint8_t unknown_0x005[3];
    int32_t action_array;
    struct AnimFrameEvent *frame_delay_array;
    union {
        uint32_t field_0x010;
        struct {
            int16_t base_x;
            int16_t base_y;
        };
    };
    uint8_t interpolation_flag;
    uint8_t dirty_flag;
    uint8_t unknown_0x016[2];
    uint32_t row_index;
    int32_t step_index;
    int32_t table_index;
    int32_t action_index;
    int32_t frame_index;
    int32_t next_frame_index;
    uint32_t time_ms;
    int32_t state_count;
    struct AnimState *field_0x038;
    int32_t damage_trigger_count;
    int32_t *damage_triggers;
    struct StateAnimator *next;
    AM_METHODS(StateAnimator)
};
AM_FIELD_AT(struct StateAnimator, enabled, 0x04);
AM_FIELD_AT(struct StateAnimator, action_array, 0x08);
AM_FIELD_AT(struct StateAnimator, frame_delay_array, 0x0c);
AM_FIELD_AT(struct StateAnimator, field_0x010, 0x10);
AM_FIELD_AT(struct StateAnimator, row_index, 0x18);
AM_FIELD_AT(struct StateAnimator, frame_index, 0x28);
AM_FIELD_AT(struct StateAnimator, time_ms, 0x30);
AM_FIELD_AT(struct StateAnimator, state_count, 0x34);
AM_FIELD_AT(struct StateAnimator, field_0x038, 0x38);
AM_FIELD_AT(struct StateAnimator, damage_trigger_count, 0x3c);
AM_FIELD_AT(struct StateAnimator, damage_triggers, 0x40);
AM_FIELD_AT(struct StateAnimator, next, 0x44);
AM_STATIC_ASSERT(sizeof(struct StateAnimator) == 0x48, "0x458dae: StateAnimator allocation size");

struct TimedEventSlot {
    int32_t start_tick;
    int32_t stride_ticks;
    int32_t remaining_count;
    int32_t dispatch_arg;
    uint32_t next_slot;
};
AM_FIELD_AT(struct TimedEventSlot, next_slot, 0x10);
AM_STATIC_ASSERT(sizeof(struct TimedEventSlot) == 0x14, "0x44eae0: pool slot stride 0x14");

struct Msg1100Block {
    uint32_t start;
    uint32_t stride;
    uint32_t remaining_count;
    uint32_t field_0x00c;
    uint32_t field_0x010;
    uint32_t field_0x014;
    uint32_t field_0x018;
    uint32_t field_0x01c;
    uint32_t field_0x020;
    uint32_t field_0x024;
    uint32_t field_0x028;
    uint32_t field_0x02c;
};
AM_STATIC_ASSERT(sizeof(struct Msg1100Block) == 0x30, "0x451060: 48-byte SendMessageA lParam block");

struct IDirectDrawPalette;
struct GdiObjectPair {
    HPALETTE hpalette;
    struct IDirectDrawPalette *ddpalette;
    AM_METHODS(GdiObjectPair)
};
AM_FIELD_AT(struct GdiObjectPair, hpalette, 0x0);
AM_FIELD_AT(struct GdiObjectPair, ddpalette, 0x4);
AM_STATIC_ASSERT(sizeof(struct GdiObjectPair) == 8, "0x408448/0x408453: CMainFrame+0xf0 and +0xf8");

struct TokenHandlerEntry {
    uint32_t field_0x000;
    uint32_t argument;
    void (AM_FASTCALL *field_0x008)(uint32_t arg);
};
AM_FIELD_AT(struct TokenHandlerEntry, argument, 0x4);
AM_FIELD_AT(struct TokenHandlerEntry, field_0x008, 0x8);

struct ThingToDoRecord {
    uint8_t unknown_0x000[0x44];
};
AM_STATIC_ASSERT(sizeof(struct ThingToDoRecord) == 0x44, "0x457fac and 0x457fc8: ThingToDo stride");

struct CompoundEvent {
    int32_t count;
    struct ThingToDo *entries;
    int32_t event_type;
    int8_t action_index;
    uint8_t event_kind;
    int16_t repeat_count;
    int32_t marked_entries_count;
    int32_t event_count;
    int32_t event_types[16];
    uint8_t unknown_0x058[0xc0];
    int32_t event_ids[16];
    uint8_t unknown_0x158[0xc0];
    int32_t fired_flags[64];
    struct CompoundEvent *next;
    AM_METHODS(CompoundEvent)
};
AM_FIELD_AT(struct CompoundEvent, count, 0x000);
AM_FIELD_AT(struct CompoundEvent, entries, 0x004);
AM_FIELD_AT(struct CompoundEvent, event_type, 0x008);
AM_FIELD_AT(struct CompoundEvent, action_index, 0x00c);
AM_FIELD_AT(struct CompoundEvent, event_kind, 0x00d);
AM_FIELD_AT(struct CompoundEvent, repeat_count, 0x00e);
AM_FIELD_AT(struct CompoundEvent, marked_entries_count, 0x010);
AM_FIELD_AT(struct CompoundEvent, event_count, 0x014);
AM_FIELD_AT(struct CompoundEvent, fired_flags, 0x218);
AM_FIELD_AT(struct CompoundEvent, event_types, 0x018);
AM_FIELD_AT(struct CompoundEvent, event_ids, 0x118);
AM_FIELD_AT(struct CompoundEvent, next, 0x318);
AM_STATIC_ASSERT(sizeof(struct CompoundEvent) == 0x31c, "0x4575c7: CompoundEvent allocation size");

struct SoundBufferRecord {
    int32_t busy_flag;
    int32_t field_0x004;
    union {
        int32_t field_0x008;
        uint8_t unknown_0x008[0x04];
    };
    int32_t field_0x00c;
    uint16_t field_0x010;
    uint8_t unknown_0x012[0x02];
    struct IDirectSoundBuffer *field_0x014;
    union {
        struct tWAVEFORMATEX *field_0x018;
        struct tWAVEFORMATEX *fmt;
    };
    uint32_t field_0x01c;
    uint32_t field_0x020;
    int32_t field_0x024;
    int32_t field_0x028;
    uint32_t field_0x02c;
    int32_t field_0x030;
    uint32_t field_0x034;
    uint32_t field_0x038;
    uint32_t field_0x03c;
    uint32_t field_0x040;
    int32_t entry_id;
};
AM_FIELD_AT(struct SoundBufferRecord, field_0x004, 0x04);
AM_FIELD_AT(struct SoundBufferRecord, field_0x00c, 0x0c);
AM_FIELD_AT(struct SoundBufferRecord, field_0x010, 0x10);
AM_FIELD_AT(struct SoundBufferRecord, field_0x014, 0x14);
AM_FIELD_AT(struct SoundBufferRecord, field_0x01c, 0x1c);
AM_FIELD_AT(struct SoundBufferRecord, field_0x020, 0x20);
AM_FIELD_AT(struct SoundBufferRecord, field_0x02c, 0x2c);
AM_FIELD_AT(struct SoundBufferRecord, field_0x034, 0x34);
AM_FIELD_AT(struct SoundBufferRecord, field_0x038, 0x38);
AM_FIELD_AT(struct SoundBufferRecord, field_0x03c, 0x3c);
AM_FIELD_AT(struct SoundBufferRecord, field_0x040, 0x40);
AM_STATIC_ASSERT(sizeof(struct SoundBufferRecord) == 0x48, "0x4121cf: stride 0x48");

struct KeyValuePair {
    uint32_t key;
    uint32_t value;
};
AM_STATIC_ASSERT(sizeof(struct KeyValuePair) == 0x8, "0x4122a0 entry stride");

struct Rec4122a0Table {
    uint32_t unknown_0x000;
    uint32_t count;
    struct KeyValuePair entries[];
};
AM_FIELD_AT(struct Rec4122a0Table, count, 0x004);
AM_FIELD_AT(struct Rec4122a0Table, entries, 0x008);

struct AiTrooperData {
    union {
        uint32_t trooper_type;
        struct {
            uint16_t field_0x000_w;
            uint16_t rate_of_fire;
        };
    };
    union {
        uint32_t field_0x004;
        struct {
            uint16_t field_0x004_low;
            uint16_t key;
        };
    };
    uint16_t field_0x008;
    int16_t troop_count;
    union {
        uint16_t speed_first;
        uint8_t field_0x00c_low;
    };
    uint16_t speed_second;
    uint16_t speed_third;
    uint8_t unknown_0x012[0x26];
    uint8_t member_uses_second_type[8];
};
AM_FIELD_AT(struct AiTrooperData, trooper_type, 0x00);
AM_FIELD_AT(struct AiTrooperData, field_0x004, 0x04);
AM_FIELD_AT(struct AiTrooperData, troop_count, 0x0a);
AM_FIELD_AT(struct AiTrooperData, speed_first, 0x0c);
AM_FIELD_AT(struct AiTrooperData, speed_second, 0x0e);
AM_FIELD_AT(struct AiTrooperData, speed_third, 0x10);
AM_FIELD_AT(struct AiTrooperData, member_uses_second_type, 0x38);
AM_STATIC_ASSERT(sizeof(struct AiTrooperData) == 0x40, "0x421c50: stride 0x40");

struct Rec500cc4 {
    union {
        uint32_t weapon_id_first;
        struct {
            uint16_t field_0x000;
            uint16_t field_0x002;
        };
    };
    union {
        uint32_t weapon_id_second;
        struct {
            uint16_t field_0x004_low;
            uint16_t field_0x006;
        };
    };
    uint16_t field_0x008;
    uint16_t field_0x00a;
    union {
        uint16_t field_0x00c;
        uint8_t percentage_decrease_rate;
    };
    uint16_t field_0x00e;
    uint16_t damage;
    union {
        uint16_t field_0x012;
        struct {
            uint8_t damage_decrease_rate;
            uint8_t field_0x013;
        };
    };
    uint16_t field_0x014;
    uint16_t z_velocity;
    uint8_t unknown_0x018[0x08];
    uint16_t target_first;
    uint16_t target_second;
    uint16_t collision;
    uint16_t armor;
};
AM_FIELD_AT(struct Rec500cc4, field_0x00a, 0x0a);
AM_FIELD_AT(struct Rec500cc4, field_0x00c, 0x0c);
AM_FIELD_AT(struct Rec500cc4, field_0x00e, 0x0e);
AM_FIELD_AT(struct Rec500cc4, field_0x012, 0x12);
AM_FIELD_AT(struct Rec500cc4, field_0x014, 0x14);
AM_FIELD_AT(struct Rec500cc4, z_velocity, 0x16);
AM_FIELD_AT(struct Rec500cc4, collision, 0x24);
AM_FIELD_AT(struct Rec500cc4, armor, 0x26);
AM_STATIC_ASSERT(sizeof(struct Rec500cc4) == 0x28, "0x421c90: stride 0x28");

struct Data6a6430 {
    uint32_t id;
    uint32_t field_0x004;
};
AM_FIELD_AT(struct Data6a6430, id, 0x0);
AM_FIELD_AT(struct Data6a6430, field_0x004, 0x4);

struct StatsBlock {
    uint8_t unknown_0x000[0x4];
    uint32_t field_0x004;
};
AM_FIELD_AT(struct StatsBlock, field_0x004, 0x4);

struct ObjFlags427b80 {
    uint32_t id;
    uint8_t unknown_0x004[0x20];
    uint8_t flags_listed_0x10;
    uint8_t unknown_0x025[0x4b];
    uint8_t field_0x070;
};
AM_FIELD_AT(struct ObjFlags427b80, flags_listed_0x10, 0x24);
AM_FIELD_AT(struct ObjFlags427b80, field_0x070, 0x70);
struct KeyValueBuffer {
    uint32_t field_0x000;
    uint32_t field_0x004;
};
AM_FIELD_AT(struct KeyValueBuffer, field_0x000, 0x00);
AM_FIELD_AT(struct KeyValueBuffer, field_0x004, 0x04);

struct FirstFileBlock {
    uint32_t field_0x000;
    uint32_t entry_count;
};
AM_FIELD_AT(struct FirstFileBlock, field_0x000, 0x00);
AM_FIELD_AT(struct FirstFileBlock, entry_count, 0x04);
struct Rec421ef0 {
    uint8_t unknown_0x000[0x18];
    uint16_t field_0x018;
    uint16_t field_0x01a;
};
AM_FIELD_AT(struct Rec421ef0, field_0x018, 0x018);
AM_FIELD_AT(struct Rec421ef0, field_0x01a, 0x01a);

struct Rec421f30 {
    uint8_t unknown_0x000[0x1c];
    uint16_t fuel;
    uint16_t field_0x01e;
};
AM_FIELD_AT(struct Rec421f30, fuel, 0x01c);
AM_FIELD_AT(struct Rec421f30, field_0x01e, 0x01e);

struct Node42fca0 {
    int32_t object_id;
    uint8_t unknown_0x004[0x5c];
    struct Node42fca0 *next;
};
AM_FIELD_AT(struct Node42fca0, object_id, 0x000);
AM_FIELD_AT(struct Node42fca0, next, 0x060);
AM_STATIC_ASSERT(sizeof(struct Node42fca0) == 0x64, "0x41ae42: link at +0x60");

struct ObjAudioStream {
    uint8_t field_0x000[0x0c];
    uint8_t field_0x00c;
};

struct Obj45ddb0Arg {
    uint32_t field_0x000;
    uint16_t field_0x004;
    uint16_t field_0x006;
    uint8_t field_0x008[4];
    char text[0x40];
};

struct Rec429400Table {
    int16_t count;
    uint16_t field_0x002;
    struct Rec429400Entry *entries;
    AM_METHODS(Rec429400Table)
};
AM_FIELD_AT(struct Rec429400Table, count, 0x0);
AM_FIELD_AT(struct Rec429400Table, entries, 0x4);
AM_STATIC_ASSERT(sizeof(struct Rec429400Table) == 0x8, "0x429400: count word and entries pointer");

struct Rec429400Entry {
    uint16_t key;
    uint16_t field_0x002;
    uint32_t value;
    uint8_t flag;
    uint8_t field_0x009[3];
};
AM_FIELD_AT(struct Rec429400Entry, key, 0x0);
AM_FIELD_AT(struct Rec429400Entry, value, 0x4);
AM_FIELD_AT(struct Rec429400Entry, flag, 0x8);
AM_STATIC_ASSERT(sizeof(struct Rec429400Entry) == 0xc, "0x429400: stride 12");

struct LibFile {
    uint32_t field_0x000_0x00b[3];
    uint32_t field_0x00c;
};
AM_FIELD_AT(struct LibFile, field_0x00c, 0xc);

struct BmpRowTableEntry {
    uint32_t field_0x000;
    uint8_t unknown_0x004[4];
    uint32_t file_name_prefix;
    int32_t image_count;
    struct ObjE4Image **image_array;
    uint8_t unknown_0x014[0x0c];
};
AM_STATIC_ASSERT(sizeof(struct BmpRowTableEntry) == 0x20, "0x44c920 table stride");

struct Rec445a50 {
    uint32_t field_0x000;
    uint32_t field_0x004;
    uint32_t field_0x008;
    uint32_t entry_count;
};
AM_STATIC_ASSERT(sizeof(struct Rec445a50) == 0x10, "Rec445a50");

struct Rec42e950Area {
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
};
AM_STATIC_ASSERT(sizeof(struct Rec42e950Area) == 0x10, "Rec42e950Area");

struct DrawListNode {
    void *column_start;
    uint32_t field_0x004;
    struct DrawListNode *next;
};
AM_STATIC_ASSERT(sizeof(struct DrawListNode) == 0xc, "DrawListNode");

struct Obj42f120 {
    uint8_t column_start;
    uint8_t unknown_0x001[3];
    struct Image *image;
    const uint8_t *field_0x008;
    uint8_t unknown_0x00c[0x10];
    RECT rect;
};
AM_FIELD_AT(struct Obj42f120, column_start, 0x0);
AM_FIELD_AT(struct Obj42f120, image, 0x4);
AM_FIELD_AT(struct Obj42f120, field_0x008, 0x8);
AM_FIELD_AT(struct Obj42f120, rect, 0x1c);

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
    uint16_t previous_tail_index;
    uint16_t next_index;
};
AM_FIELD_AT(struct DamageRectNode, top, 0x4);
AM_FIELD_AT(struct DamageRectNode, previous_tail_index, 0x10);
AM_FIELD_AT(struct DamageRectNode, next_index, 0x12);
AM_STATIC_ASSERT(sizeof(struct DamageRectNode) == 0x14, "0x42f2e4: lea eax,[esi+esi*4]; shl eax,2; also 0x42f3a5/0x42f3ae index*20+0x60da6c; rect compared at 0x42f3c4..0x42f408");

struct Msg425c30Entry {
    int32_t player_id;
    int32_t army_slot;
    int32_t field_0x008;
    uint8_t field_0x00c[4];
    char army_name[0x20];
};
AM_STATIC_ASSERT(sizeof(struct Msg425c30Entry) == 0x30, "0x425d97: add ebx,0x30");
struct NetPlayerSlotsMsg {
    uint8_t field_0x000[8];
    int32_t slot_count;
    int32_t sender_player_id;
    uint8_t field_0x010[4];
    int32_t clear_army_values_arg;
    char field_0x018[0x20];
    char map_name[0x20];
    int32_t map_header_checksum;
    int32_t expected_rule_file_checksum;
    struct Msg425c30Entry entries[4];
};
AM_FIELD_AT(struct NetPlayerSlotsMsg, field_0x018, 0x18);
AM_FIELD_AT(struct NetPlayerSlotsMsg, map_header_checksum, 0x58);
AM_FIELD_AT(struct NetPlayerSlotsMsg, entries, 0x60);

struct PaletteRemapRecord {
    uint16_t base_index;
    uint16_t entry_count;
    uint8_t *output_table;
};
AM_FIELD_AT(struct PaletteRemapRecord, base_index, 0x0);
AM_FIELD_AT(struct PaletteRemapRecord, entry_count, 0x2);
AM_FIELD_AT(struct PaletteRemapRecord, output_table, 0x4);
AM_STATIC_ASSERT(sizeof(struct PaletteRemapRecord) == 0x8, "0x418b10 record");

struct Rec4b0238 {
    uint32_t base_index;
    uint32_t field_0x004;
};
AM_FIELD_AT(struct Rec4b0238, base_index, 0x0);
AM_FIELD_AT(struct Rec4b0238, field_0x004, 0x4);
AM_STATIC_ASSERT(sizeof(struct Rec4b0238) == 0x8, "0x40d550 record");

struct ColourRefEntry {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t field_0x003;
};
AM_STATIC_ASSERT(sizeof(struct ColourRefEntry) == 0x4, "0x418b10 colour entry");

struct PathResult {
    uint16_t point_count;
    uint16_t pad_0x002;
    uint32_t from;
    uint32_t to;
};
AM_FIELD_AT(struct PathResult, point_count, 0x00);
AM_FIELD_AT(struct PathResult, from, 0x04);
AM_FIELD_AT(struct PathResult, to, 0x08);

struct Rec43b0c0 {
    int16_t offset_x;
    int16_t offset_y;
};
AM_STATIC_ASSERT(sizeof(struct Rec43b0c0) == 0x4, "0x43b0c0 offset pair");

struct WordKeyByteEntry {
    uint16_t key_word;
    uint8_t byte_after_key;
    uint8_t byte_result;
};
AM_STATIC_ASSERT(sizeof(struct WordKeyByteEntry) == 0x4, "WordKeyByteEntry");

struct Pair434450 {
    uint16_t point_x;
    uint16_t point_y;
};
AM_STATIC_ASSERT(sizeof(struct Pair434450) == 0x4, "Pair434450");

struct MissionDeployment {
    uint32_t field_0x00;
    uint16_t pos_x;
    uint16_t pos_y;
    void *field_0x08;
    uint32_t object_id;
    uint8_t angle;
    uint8_t deployed;
    uint8_t field_0x12;
    char mission_string[65];
    uint8_t weapon_count;
    uint8_t unknown_0x55[3];
    uint16_t field_0x58;
    uint8_t unknown_0x5a[2];
    uint32_t link_object_id;
    uint32_t unknown_0x60;
    int32_t stored_pos;
    uint8_t skip_deploy;
    uint8_t unknown_0x69[3];
};
AM_STATIC_ASSERT(sizeof(struct MissionDeployment) == 0x6c, "MissionDeployment");
struct Rec42e380 {
    struct tagRECT rect;
    uint16_t field_0x010;
    uint16_t next_index;
};
AM_FIELD_AT(struct Rec42e380, rect, 0x000);
AM_FIELD_AT(struct Rec42e380, next_index, 0x012);
AM_STATIC_ASSERT(sizeof(struct Rec42e380) == 0x14, "0x42e380: damage rectangle stride");

struct Obj43b010Child {
    uint32_t field_0x000;
    uint32_t field_0x004;
};
AM_FIELD_AT(struct Obj43b010Child, field_0x004, 0x004);

struct Obj43b010 {
    uint8_t unknown_0x000[0x10];
    struct Obj43b010Child *child;
};
AM_FIELD_AT(struct Obj43b010, child, 0x010);

struct DlgMap4a0fe0Obj {
    uint8_t unknown_0x000[0x1c];
    int32_t hwnd;
    AM_METHODS(DlgMap4a0fe0Obj)
};
AM_FIELD_AT(struct DlgMap4a0fe0Obj, hwnd, 0x1c);

struct Obj463580This {
    uint8_t unknown_0x000[0x38];
    int32_t state_index;
    AM_METHODS(Obj463580This)
};
AM_FIELD_AT(struct Obj463580This, state_index, 0x38);

struct QueuedEvent {
    uint32_t arg;
    int32_t kind;
    uint32_t id;
};
AM_STATIC_ASSERT(sizeof(struct QueuedEvent) == 0xc, "QueuedEvent");

struct PixelSurface {
    uint8_t unknown_0x000[4];
    uint32_t stride;
    int32_t height;
    uint8_t unknown_0x00c[8];
    const uint8_t *pixel_base;
};
AM_FIELD_AT(struct PixelSurface, stride, 0x04);
AM_FIELD_AT(struct PixelSurface, height, 0x08);
AM_FIELD_AT(struct PixelSurface, pixel_base, 0x14);

#endif
