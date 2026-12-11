#ifndef AM_ARMY_H
#define AM_ARMY_H
#include "am.h"

struct ArmyItem;
struct Vehicle;
struct ObjE4;

struct Weapon {
    int32_t kind;
    int32_t field_0x004;
    int32_t reload_elapsed_ms;
    int16_t count;
    int16_t field_0x00e;
    int16_t effect_amount_percent;
    int16_t reload_ms;
    int16_t speed;
    int16_t height_velocity;
    uint8_t field_0x018;
    uint8_t range_percent;
    uint8_t unknown_0x01a[2];
    int16_t *rec_indices;
    uint32_t last_call_time_ms;
    int16_t last_entry_slot;
    uint8_t kind_flag;
    uint8_t unknown_0x027;
    AM_METHODS(Weapon)
};
AM_FIELD_AT(struct Weapon, field_0x004, 0x4);
AM_FIELD_AT(struct Weapon, rec_indices, 0x1c);
AM_FIELD_AT(struct Weapon, kind_flag, 0x26);
AM_STATIC_ASSERT(sizeof(struct Weapon) == 0x28, "Weapon");

struct ScenarioGroupArmy {
    int8_t unit_counts[8];
    int8_t group_byte_sum[6];
    int8_t extra_unit_counts[4];
    int16_t count;
    void *records;
};
AM_STATIC_ASSERT(sizeof(struct ScenarioGroupArmy) == 0x18, "0x4194f0: army * 0x18");
struct ScenarioGroup {
    union {
        struct {
            uint32_t field_0x000;
            uint32_t field_0x004;
            uint32_t scenario_char;
            uint32_t field_0x00c;
        };
        uint8_t unknown_0x000[0x10];
    };
    struct ScenarioGroupArmy armies[4];
};
AM_STATIC_ASSERT(sizeof(struct ScenarioGroup) == 0x70, "0x4194f0: group * 0x70");

struct ArmyBlock {
    uint32_t in_use;
    int8_t obj_sums[8];
    int8_t field_0x00c[6];
    int8_t field_0x012[4];
    uint8_t unknown_0x016[2];
    uint8_t army_record[0x19e8 - 0x18];
};
AM_STATIC_ASSERT(sizeof(struct ArmyBlock) == 0x19e8, "0x419b5d: add ebp, 0x19e8");
#define g_4f7808_slots ((struct ArmyBlock *)0x4f7808)

struct PathFollower {
    union {
        int32_t target;
        struct {
            int16_t field_0x000_low;
            int16_t target_y;
        };
    };
    uint8_t arrived;
    uint8_t unknown_0x005[3];
    uint32_t flags;
    union {
        uint32_t reset_point;
        struct {
            int16_t field_0x00c_low;
            int16_t waypoint_y;
        };
    };
    int32_t queued_waypoint_count;
    union {
        uint32_t field_0x014[99];
        struct {
            int16_t low;
            int16_t high;
        } field_0x014_xy[99];
    };
    uint8_t unknown_0x1a0[8];
    int32_t route_failed;
    int32_t last_update_frame;
    union {
        int32_t waypoint;
        struct {
            int16_t field_0x1b0_low;
            int16_t last_position_y;
        };
    };
    int32_t unit_id;
    uint8_t unknown_0x1b8[4];
    int32_t skip_waypoints_delay;
    uint8_t unknown_0x1c0[4];
    AM_METHODS(PathFollower)
};
AM_FIELD_AT(struct PathFollower, route_failed, 0x1a8);
AM_FIELD_AT(struct PathFollower, skip_waypoints_delay, 0x1bc);
AM_STATIC_ASSERT(sizeof(struct PathFollower) == 0x1c4, "PathFollower: +0xa4..+0x268 of Trooper");

struct VehiclePathState {
    struct PathFollower base;
    uint32_t movement_flags;
    uint8_t unknown_0x1c8[4];
    uint32_t last_waypoint;
    uint32_t last_vehicle_packed_position;
    int32_t stuck_tick_count;
    int32_t unstick_maneuver_state;
    uint8_t unknown_0x1dc[4];
    uint32_t start_point;
};
AM_FIELD_AT(struct VehiclePathState, movement_flags, 0x1c4);
AM_FIELD_AT(struct VehiclePathState, last_waypoint, 0x1cc);
AM_FIELD_AT(struct VehiclePathState, last_vehicle_packed_position, 0x1d0);
AM_FIELD_AT(struct VehiclePathState, stuck_tick_count, 0x1d4);
AM_FIELD_AT(struct VehiclePathState, unstick_maneuver_state, 0x1d8);
AM_FIELD_AT(struct VehiclePathState, start_point, 0x1e0);
AM_STATIC_ASSERT(sizeof(struct VehiclePathState) == 0x1e4, "VehiclePathState: allocated as 0x1e4 in 0x430040");

struct Trooper {
    int32_t object_id;
    union {
        int16_t position[2];
        uint32_t field_0x004_packed;
    };
    union {
        int32_t field_0x008;
        int16_t direction;
    };
    int32_t cell;
    int32_t prev_position;
    int16_t prev_direction;
    uint8_t unknown_0x016[2];
    int32_t prev_cell;
    int16_t hit_points;
    int16_t max_hit_points;
    struct Weapon *weapon;
    uint8_t flags_0x4_image_bit30_0x8_seq63_64;
    uint8_t aim_direction;
    uint8_t use_aim_direction;
    uint8_t unknown_0x027;
    uint16_t aim_range;
    uint8_t unknown_0x02a[6];
    void *target;
    uint8_t unknown_0x034[4];
    int32_t field_0x038;
    uint8_t unknown_0x03c[0x2c];
    union {
        int32_t field_0x068;
        struct {
            int16_t field_0x068_low;
            int16_t field_0x06a;
        };
    };
    int32_t combat_step;
    union {
        int32_t action_id;
        struct {
            uint8_t field_0x070_b0;
            uint8_t field_0x071;
            uint8_t field_0x072;
            uint8_t field_0x073;
        };
    };
    union {
        int32_t heading_wrapped_256;
        uint8_t field_0x074_b0;
    };
    int32_t field_0x078;
    int32_t field_0x07c;
    int32_t fire_action_choice;
    int32_t mode;
    uint8_t unknown_0x088[4];
    int32_t field_0x08c;
    uint8_t unknown_0x090[4];
    struct ArmyItem *owning_army_item;
    int32_t field_0x098;
    int32_t field_0x09c;
    int32_t field_0x0a0;
    struct PathFollower path;
    union {
        struct ActionState *field_0x268;
        uint32_t waypoint_pos;
    };
    struct ActionState *field_0x26c;
    uint8_t unknown_0x270[4];
    union {
        int32_t destination;
        struct {
            int16_t field_0x274_x;
            int16_t y;
        };
    };
    uint32_t move_wait_ticks;
    uint32_t follow_target_cell;
    struct Weapon weapon_object;
    int32_t burst_shots_left;
    uint8_t unknown_0x2ac[4];
    int32_t repeat_count;
    int32_t alert_time_ms;
    int32_t target_object_id;
    int32_t last_step_point;
    int32_t field_0x2c0;
    int32_t mode12_hold_ticks;
    uint8_t aim_elevation;
    uint8_t last_sent_aim_elevation;
    uint8_t last_sent_aim_direction;
    uint8_t unknown_0x2cb;
    uint16_t last_sent_aim_range;
    uint8_t unknown_0x2ce[2];
    int32_t last_sent_fire_action_choice;
    uint8_t unknown_0x2d4[8];
    union {
        int16_t last_sent_position[2];
        uint32_t field_0x2dc_packed;
    };
    uint8_t aim_override_active;
    uint8_t unknown_0x2e1[3];
    int32_t aim_heading;
    int32_t path_retry_until_ms;
    int32_t path_retry_object_id;
    AM_METHODS(Trooper)
};
AM_FIELD_AT(struct Trooper, field_0x004_packed, 0x4);
AM_FIELD_AT(struct Trooper, direction, 0x8);
AM_FIELD_AT(struct Trooper, hit_points, 0x1c);
AM_FIELD_AT(struct Trooper, owning_army_item, 0x94);
AM_FIELD_AT(struct Trooper, path, 0xa4);
AM_FIELD_AT(struct Trooper, field_0x268, 0x268);
AM_FIELD_AT(struct Trooper, weapon_object, 0x280);
AM_FIELD_AT(struct Trooper, burst_shots_left, 0x2a8);
AM_FIELD_AT(struct Trooper, field_0x2dc_packed, 0x2dc);
AM_FIELD_AT(struct Trooper, path_retry_object_id, 0x2ec);
AM_STATIC_ASSERT(sizeof(struct Trooper) == 0x2f0, "Trooper");

struct Obj4490d0_068 {
    uint8_t unknown_0x000[0x10];
    uint16_t point_low_word;
    uint16_t point_high_word;
};

struct Obj4490d0 {
    uint32_t field_0x000;
    union {
        uint32_t field_0x004;
        int16_t xy[2];
        struct {
            uint16_t field_0x004_low;
            uint16_t point_y;
        };
    };
    union {
        int32_t next_node;
        int16_t field_0x008_low;
        uint8_t field_0x008_b0;
    };
    int32_t field_0x00c;
    union {
        int32_t field_0x010;
        struct {
            uint16_t field_0x010_low;
            uint16_t field_0x012;
        };
    };
    uint16_t field_0x014;
    uint16_t field_0x016;
    int32_t field_0x018;
    uint16_t field_0x01c;
    uint16_t field_0x01e;
    struct Weapon *current_weapon;
    uint8_t flags_unsighted_0x4;
    uint8_t field_0x025;
    uint8_t field_0x026;
    uint8_t field_0x027;
    union {
        int32_t fire_range;
        struct {
            uint16_t field_0x028_low;
            uint16_t field_0x02a;
        };
    };
    void *released_object;
    int32_t field_0x030;
    union {
        struct {
            int32_t field_0x034;
            int32_t field_0x038;
            union {
                int32_t field_0x03c;
                struct {
                    uint16_t field_0x03c_low;
                    uint16_t field_0x03c_high;
                };
            };
            int32_t field_0x040;
        };
        int32_t sighted_time_ms_by_army[4];
    };
    int32_t field_0x044;
    union {
        struct {
            int32_t field_0x048;
            union {
                int32_t field_0x04c;
                float field_0x04c_float;
            };
        };
        int32_t sighted_pos_by_army[2];
    };
    uint8_t field_0x050;
    uint8_t field_0x051;
    uint8_t field_0x052;
    uint8_t field_0x053;
    int32_t field_0x054;
    int32_t field_0x058;
    union {
        int32_t field_0x05c;
        const char *mission_string;
    };
    int32_t field_0x060;
    int32_t field_0x064;
    union {
        int32_t action;
        struct {
            int16_t field_0x068_low;
            int16_t field_0x06a;
        };
    };
    union {
        int32_t field_0x06c;
        struct {
            uint8_t field_0x06c_b0;
            uint8_t field_0x06c_b1;
            uint8_t field_0x06c_b2;
            int8_t field_0x06f;
        };
    };
    union {
        int32_t field_0x070;
        uint8_t field_0x070_b0;
    };
    union {
        int32_t field_0x074;
        uint8_t field_0x074_b0;
        struct {
            uint8_t field_0x074_pad[2];
            uint8_t field_0x076;
            uint8_t field_0x077;
        };
    };
    int32_t last_action;
    int32_t field_0x07c;
    int32_t field_0x080;
    int32_t field_0x084;
    int32_t heading;
    union {
        int32_t field_0x08c;
        struct {
            uint16_t field_0x08c_low;
            uint16_t field_0x08e;
        };
    };
    int32_t field_0x090;
    int32_t field_0x094;
    union {
        int32_t field_0x098;
        struct {
            uint16_t field_0x098_low;
            uint16_t field_0x09a;
        };
    };
    union {
        struct PathFollower field_0x09c_path;
        struct {
            union {
                int32_t field_0x09c;
                struct {
                    uint16_t field_0x09c_low;
                    uint16_t field_0x09e;
                };
            };
            union {
                int32_t field_0x0a0;
                int8_t field_0x0a0_b0;
                struct {
                    uint8_t field_0x0a1;
                    uint16_t field_0x0a2;
                };
            };
            int32_t field_0x0a4;
    int32_t field_0x0a8;
    uint16_t field_0x0ac;
    uint8_t field_0x0ae;
    uint8_t field_0x0af;
    int32_t field_0x0b0;
    int32_t obj43b480_array;
    int32_t field_0x0b8;
    int32_t field_0x0bc;
    int32_t field_0x0c0;
    int32_t field_0x0c4;
    int32_t field_0x0c8;
    int32_t position_set_time_ms;
    int32_t mask;
    int32_t field_0x0d4;
    int32_t field_0x0d8;
    union {
        int32_t obj43b480_count;
        uint8_t field_0x0dc_b0;
    };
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
    uint32_t field_0x138;
    int32_t field_0x13c;
    int32_t field_0x140;
    uint32_t field_0x144;
    uint8_t field_0x148;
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
    uint32_t field_0x1ac;
    int32_t field_0x1b0;
    int32_t field_0x1b4;
    uint32_t field_0x1b8;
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
    int32_t field_0x1fc;
    int32_t field_0x200;
    int32_t field_0x204;
    int32_t field_0x208;
    int32_t field_0x20c;
    int32_t field_0x210;
    int32_t field_0x214;
    int32_t field_0x218;
    int32_t field_0x21c;
    int32_t field_0x220;
    int32_t field_0x224;
    int32_t field_0x228;
    int32_t field_0x22c;
    int32_t field_0x230;
    int32_t field_0x234;
    int32_t field_0x238;
    int32_t field_0x23c;
    int32_t field_0x240;
    int32_t field_0x244;
    int32_t field_0x248;
    int32_t field_0x24c;
    int32_t field_0x250;
    int32_t field_0x254;
    int32_t field_0x258;
            union {
                int32_t target_pos;
                uint16_t field_0x25c_low;
                struct {
                    int16_t target_x;
                    int16_t target_y;
                };
            };
        };
    };
    int32_t field_0x260;
    int32_t last_unblocked_pos;
    struct ActionState *field_0x268;
    uint8_t field_0x26c;
    uint8_t field_0x26d;
    uint8_t field_0x26e;
    uint8_t field_0x26f;
    int32_t pending_action;
    int32_t timer_ms;
    int32_t killer_army;
    void *weapon_slots[3];
    union {
        struct {
            int32_t field_0x288;
            void *field_0x28c;
            void *field_0x290;
            int32_t field_0x294;
        };
        struct ObjHead *slot_items[4];
    };
    int32_t field_0x298;
    union {
        struct Weapon weapon_record_0;
        struct {
            int32_t field_0x29c_raw;
            int32_t field_0x2a0;
            int32_t field_0x2a4;
            int32_t field_0x2a8;
            int32_t field_0x2ac;
            int32_t field_0x2b0;
            int32_t field_0x2b4;
            int32_t field_0x2b8;
            int32_t field_0x2bc;
            int32_t field_0x2c0;
        };
    };
    int8_t current_weapon_index;
    uint8_t heading_changed;
    int16_t aim_angle;
    int32_t deploy_position;
    union {
        int32_t field_0x2cc;
        uint16_t field_0x2cc_low;
    };
    struct Vehicle *vehicle;
    int32_t field_0x2d4;
    int32_t field_0x2d8;
    int32_t countdown_ms;
    union {
        struct {
            int32_t field_0x2e0;
            int32_t field_0x2e4;
        };
        int16_t rect[4];
    };
    uint8_t field_0x2e8;
    uint8_t weapon_kind;
    uint8_t field_0x2ea;
    uint8_t field_0x2eb;
    int32_t field_0x2ec;
    int32_t sound_handle;
    int32_t field_0x2f4;
    int32_t rec4e30ec_index;
    int32_t next_check_time_ms;
    int32_t field_0x300;
    int32_t field_0x304;
    AM_METHODS(Obj4490d0)
};
AM_FIELD_AT(struct Obj4490d0, field_0x000, 0x0);
AM_FIELD_AT(struct Obj4490d0, field_0x004, 0x4);
AM_FIELD_AT(struct Obj4490d0, next_node, 0x8);
AM_FIELD_AT(struct Obj4490d0, field_0x00c, 0xc);
AM_FIELD_AT(struct Obj4490d0, field_0x010, 0x10);
AM_FIELD_AT(struct Obj4490d0, field_0x014, 0x14);
AM_FIELD_AT(struct Obj4490d0, field_0x018, 0x18);
AM_FIELD_AT(struct Obj4490d0, field_0x01c, 0x1c);
AM_FIELD_AT(struct Obj4490d0, field_0x01e, 0x1e);
AM_FIELD_AT(struct Obj4490d0, current_weapon, 0x20);
AM_FIELD_AT(struct Obj4490d0, flags_unsighted_0x4, 0x24);
AM_FIELD_AT(struct Obj4490d0, fire_range, 0x28);
AM_FIELD_AT(struct Obj4490d0, released_object, 0x2c);
AM_FIELD_AT(struct Obj4490d0, field_0x030, 0x30);
AM_FIELD_AT(struct Obj4490d0, field_0x034, 0x34);
AM_FIELD_AT(struct Obj4490d0, field_0x038, 0x38);
AM_FIELD_AT(struct Obj4490d0, field_0x03c, 0x3c);
AM_FIELD_AT(struct Obj4490d0, field_0x040, 0x40);
AM_FIELD_AT(struct Obj4490d0, field_0x044, 0x44);
AM_FIELD_AT(struct Obj4490d0, field_0x048, 0x48);
AM_FIELD_AT(struct Obj4490d0, field_0x04c, 0x4c);
AM_FIELD_AT(struct Obj4490d0, field_0x050, 0x50);
AM_FIELD_AT(struct Obj4490d0, field_0x054, 0x54);
AM_FIELD_AT(struct Obj4490d0, field_0x058, 0x58);
AM_FIELD_AT(struct Obj4490d0, field_0x05c, 0x5c);
AM_FIELD_AT(struct Obj4490d0, field_0x060, 0x60);
AM_FIELD_AT(struct Obj4490d0, field_0x064, 0x64);
AM_FIELD_AT(struct Obj4490d0, action, 0x68);
AM_FIELD_AT(struct Obj4490d0, field_0x068_low, 0x68);
AM_FIELD_AT(struct Obj4490d0, field_0x06a, 0x6a);
AM_FIELD_AT(struct Obj4490d0, field_0x06c, 0x6c);
AM_FIELD_AT(struct Obj4490d0, field_0x06f, 0x6f);
AM_FIELD_AT(struct Obj4490d0, field_0x070, 0x70);
AM_FIELD_AT(struct Obj4490d0, field_0x074, 0x74);
AM_FIELD_AT(struct Obj4490d0, last_action, 0x78);
AM_FIELD_AT(struct Obj4490d0, field_0x07c, 0x7c);
AM_FIELD_AT(struct Obj4490d0, field_0x080, 0x80);
AM_FIELD_AT(struct Obj4490d0, field_0x084, 0x84);
AM_FIELD_AT(struct Obj4490d0, heading, 0x88);
AM_FIELD_AT(struct Obj4490d0, field_0x08c, 0x8c);
AM_FIELD_AT(struct Obj4490d0, field_0x08c_low, 0x8c);
AM_FIELD_AT(struct Obj4490d0, field_0x08e, 0x8e);
AM_FIELD_AT(struct Obj4490d0, field_0x090, 0x90);
AM_FIELD_AT(struct Obj4490d0, field_0x094, 0x94);
AM_FIELD_AT(struct Obj4490d0, field_0x098, 0x98);
AM_FIELD_AT(struct Obj4490d0, field_0x09c, 0x9c);
AM_FIELD_AT(struct Obj4490d0, field_0x0a0, 0xa0);
AM_FIELD_AT(struct Obj4490d0, field_0x0a4, 0xa4);
AM_FIELD_AT(struct Obj4490d0, field_0x0a8, 0xa8);
AM_FIELD_AT(struct Obj4490d0, field_0x0ac, 0xac);
AM_FIELD_AT(struct Obj4490d0, field_0x0b0, 0xb0);
AM_FIELD_AT(struct Obj4490d0, obj43b480_array, 0xb4);
AM_FIELD_AT(struct Obj4490d0, field_0x0b8, 0xb8);
AM_FIELD_AT(struct Obj4490d0, field_0x0bc, 0xbc);
AM_FIELD_AT(struct Obj4490d0, field_0x0c0, 0xc0);
AM_FIELD_AT(struct Obj4490d0, field_0x0c4, 0xc4);
AM_FIELD_AT(struct Obj4490d0, field_0x0c8, 0xc8);
AM_FIELD_AT(struct Obj4490d0, position_set_time_ms, 0xcc);
AM_FIELD_AT(struct Obj4490d0, mask, 0xd0);
AM_FIELD_AT(struct Obj4490d0, field_0x0d4, 0xd4);
AM_FIELD_AT(struct Obj4490d0, field_0x0d8, 0xd8);
AM_FIELD_AT(struct Obj4490d0, obj43b480_count, 0xdc);
AM_FIELD_AT(struct Obj4490d0, field_0x0e0, 0xe0);
AM_FIELD_AT(struct Obj4490d0, field_0x0e4, 0xe4);
AM_FIELD_AT(struct Obj4490d0, field_0x0e8, 0xe8);
AM_FIELD_AT(struct Obj4490d0, field_0x0ec, 0xec);
AM_FIELD_AT(struct Obj4490d0, field_0x0f0, 0xf0);
AM_FIELD_AT(struct Obj4490d0, field_0x0f4, 0xf4);
AM_FIELD_AT(struct Obj4490d0, field_0x0f8, 0xf8);
AM_FIELD_AT(struct Obj4490d0, field_0x0fc, 0xfc);
AM_FIELD_AT(struct Obj4490d0, field_0x100, 0x100);
AM_FIELD_AT(struct Obj4490d0, field_0x104, 0x104);
AM_FIELD_AT(struct Obj4490d0, field_0x108, 0x108);
AM_FIELD_AT(struct Obj4490d0, field_0x10c, 0x10c);
AM_FIELD_AT(struct Obj4490d0, field_0x110, 0x110);
AM_FIELD_AT(struct Obj4490d0, field_0x114, 0x114);
AM_FIELD_AT(struct Obj4490d0, field_0x118, 0x118);
AM_FIELD_AT(struct Obj4490d0, field_0x11c, 0x11c);
AM_FIELD_AT(struct Obj4490d0, field_0x120, 0x120);
AM_FIELD_AT(struct Obj4490d0, field_0x124, 0x124);
AM_FIELD_AT(struct Obj4490d0, field_0x128, 0x128);
AM_FIELD_AT(struct Obj4490d0, field_0x12c, 0x12c);
AM_FIELD_AT(struct Obj4490d0, field_0x130, 0x130);
AM_FIELD_AT(struct Obj4490d0, field_0x134, 0x134);
AM_FIELD_AT(struct Obj4490d0, field_0x138, 0x138);
AM_FIELD_AT(struct Obj4490d0, field_0x13c, 0x13c);
AM_FIELD_AT(struct Obj4490d0, field_0x140, 0x140);
AM_FIELD_AT(struct Obj4490d0, field_0x144, 0x144);
AM_FIELD_AT(struct Obj4490d0, field_0x148, 0x148);
AM_FIELD_AT(struct Obj4490d0, field_0x14c, 0x14c);
AM_FIELD_AT(struct Obj4490d0, field_0x150, 0x150);
AM_FIELD_AT(struct Obj4490d0, field_0x154, 0x154);
AM_FIELD_AT(struct Obj4490d0, field_0x158, 0x158);
AM_FIELD_AT(struct Obj4490d0, field_0x15c, 0x15c);
AM_FIELD_AT(struct Obj4490d0, field_0x160, 0x160);
AM_FIELD_AT(struct Obj4490d0, field_0x164, 0x164);
AM_FIELD_AT(struct Obj4490d0, field_0x168, 0x168);
AM_FIELD_AT(struct Obj4490d0, field_0x16c, 0x16c);
AM_FIELD_AT(struct Obj4490d0, field_0x170, 0x170);
AM_FIELD_AT(struct Obj4490d0, field_0x174, 0x174);
AM_FIELD_AT(struct Obj4490d0, field_0x178, 0x178);
AM_FIELD_AT(struct Obj4490d0, field_0x17c, 0x17c);
AM_FIELD_AT(struct Obj4490d0, field_0x180, 0x180);
AM_FIELD_AT(struct Obj4490d0, field_0x184, 0x184);
AM_FIELD_AT(struct Obj4490d0, field_0x188, 0x188);
AM_FIELD_AT(struct Obj4490d0, field_0x18c, 0x18c);
AM_FIELD_AT(struct Obj4490d0, field_0x190, 0x190);
AM_FIELD_AT(struct Obj4490d0, field_0x194, 0x194);
AM_FIELD_AT(struct Obj4490d0, field_0x198, 0x198);
AM_FIELD_AT(struct Obj4490d0, field_0x19c, 0x19c);
AM_FIELD_AT(struct Obj4490d0, field_0x1a0, 0x1a0);
AM_FIELD_AT(struct Obj4490d0, field_0x1a4, 0x1a4);
AM_FIELD_AT(struct Obj4490d0, field_0x1a8, 0x1a8);
AM_FIELD_AT(struct Obj4490d0, field_0x1ac, 0x1ac);
AM_FIELD_AT(struct Obj4490d0, field_0x1b0, 0x1b0);
AM_FIELD_AT(struct Obj4490d0, field_0x1b4, 0x1b4);
AM_FIELD_AT(struct Obj4490d0, field_0x1b8, 0x1b8);
AM_FIELD_AT(struct Obj4490d0, field_0x1bc, 0x1bc);
AM_FIELD_AT(struct Obj4490d0, field_0x1c0, 0x1c0);
AM_FIELD_AT(struct Obj4490d0, field_0x1c4, 0x1c4);
AM_FIELD_AT(struct Obj4490d0, field_0x1c8, 0x1c8);
AM_FIELD_AT(struct Obj4490d0, field_0x1cc, 0x1cc);
AM_FIELD_AT(struct Obj4490d0, field_0x1d0, 0x1d0);
AM_FIELD_AT(struct Obj4490d0, field_0x1d4, 0x1d4);
AM_FIELD_AT(struct Obj4490d0, field_0x1d8, 0x1d8);
AM_FIELD_AT(struct Obj4490d0, field_0x1dc, 0x1dc);
AM_FIELD_AT(struct Obj4490d0, field_0x1e0, 0x1e0);
AM_FIELD_AT(struct Obj4490d0, field_0x1e4, 0x1e4);
AM_FIELD_AT(struct Obj4490d0, field_0x1e8, 0x1e8);
AM_FIELD_AT(struct Obj4490d0, field_0x1ec, 0x1ec);
AM_FIELD_AT(struct Obj4490d0, field_0x1f0, 0x1f0);
AM_FIELD_AT(struct Obj4490d0, field_0x1f4, 0x1f4);
AM_FIELD_AT(struct Obj4490d0, field_0x1f8, 0x1f8);
AM_FIELD_AT(struct Obj4490d0, field_0x1fc, 0x1fc);
AM_FIELD_AT(struct Obj4490d0, field_0x200, 0x200);
AM_FIELD_AT(struct Obj4490d0, field_0x204, 0x204);
AM_FIELD_AT(struct Obj4490d0, field_0x208, 0x208);
AM_FIELD_AT(struct Obj4490d0, field_0x20c, 0x20c);
AM_FIELD_AT(struct Obj4490d0, field_0x210, 0x210);
AM_FIELD_AT(struct Obj4490d0, field_0x214, 0x214);
AM_FIELD_AT(struct Obj4490d0, field_0x218, 0x218);
AM_FIELD_AT(struct Obj4490d0, field_0x21c, 0x21c);
AM_FIELD_AT(struct Obj4490d0, field_0x220, 0x220);
AM_FIELD_AT(struct Obj4490d0, field_0x224, 0x224);
AM_FIELD_AT(struct Obj4490d0, field_0x228, 0x228);
AM_FIELD_AT(struct Obj4490d0, field_0x22c, 0x22c);
AM_FIELD_AT(struct Obj4490d0, field_0x230, 0x230);
AM_FIELD_AT(struct Obj4490d0, field_0x234, 0x234);
AM_FIELD_AT(struct Obj4490d0, field_0x238, 0x238);
AM_FIELD_AT(struct Obj4490d0, field_0x23c, 0x23c);
AM_FIELD_AT(struct Obj4490d0, field_0x240, 0x240);
AM_FIELD_AT(struct Obj4490d0, field_0x244, 0x244);
AM_FIELD_AT(struct Obj4490d0, field_0x248, 0x248);
AM_FIELD_AT(struct Obj4490d0, field_0x24c, 0x24c);
AM_FIELD_AT(struct Obj4490d0, field_0x250, 0x250);
AM_FIELD_AT(struct Obj4490d0, field_0x254, 0x254);
AM_FIELD_AT(struct Obj4490d0, field_0x258, 0x258);
AM_FIELD_AT(struct Obj4490d0, target_pos, 0x25c);
AM_FIELD_AT(struct Obj4490d0, field_0x260, 0x260);
AM_FIELD_AT(struct Obj4490d0, last_unblocked_pos, 0x264);
AM_FIELD_AT(struct Obj4490d0, field_0x268, 0x268);
AM_FIELD_AT(struct Obj4490d0, field_0x26c, 0x26c);
AM_FIELD_AT(struct Obj4490d0, pending_action, 0x270);
AM_FIELD_AT(struct Obj4490d0, timer_ms, 0x274);
AM_FIELD_AT(struct Obj4490d0, killer_army, 0x278);
AM_FIELD_AT(struct Obj4490d0, weapon_slots, 0x27c);
AM_FIELD_AT(struct Obj4490d0, field_0x288, 0x288);
AM_FIELD_AT(struct Obj4490d0, field_0x28c, 0x28c);
AM_FIELD_AT(struct Obj4490d0, field_0x290, 0x290);
AM_FIELD_AT(struct Obj4490d0, field_0x294, 0x294);
AM_FIELD_AT(struct Obj4490d0, field_0x298, 0x298);
AM_FIELD_AT(struct Obj4490d0, weapon_record_0, 0x29c);
AM_FIELD_AT(struct Obj4490d0, field_0x2a0, 0x2a0);
AM_FIELD_AT(struct Obj4490d0, field_0x2a4, 0x2a4);
AM_FIELD_AT(struct Obj4490d0, field_0x2a8, 0x2a8);
AM_FIELD_AT(struct Obj4490d0, field_0x2ac, 0x2ac);
AM_FIELD_AT(struct Obj4490d0, field_0x2b0, 0x2b0);
AM_FIELD_AT(struct Obj4490d0, field_0x2b4, 0x2b4);
AM_FIELD_AT(struct Obj4490d0, field_0x2b8, 0x2b8);
AM_FIELD_AT(struct Obj4490d0, field_0x2bc, 0x2bc);
AM_FIELD_AT(struct Obj4490d0, field_0x2c0, 0x2c0);
AM_FIELD_AT(struct Obj4490d0, current_weapon_index, 0x2c4);
AM_FIELD_AT(struct Obj4490d0, heading_changed, 0x2c5);
AM_FIELD_AT(struct Obj4490d0, aim_angle, 0x2c6);
AM_FIELD_AT(struct Obj4490d0, deploy_position, 0x2c8);
AM_FIELD_AT(struct Obj4490d0, field_0x2cc, 0x2cc);
AM_FIELD_AT(struct Obj4490d0, vehicle, 0x2d0);
AM_FIELD_AT(struct Obj4490d0, field_0x2d4, 0x2d4);
AM_FIELD_AT(struct Obj4490d0, field_0x2d8, 0x2d8);
AM_FIELD_AT(struct Obj4490d0, countdown_ms, 0x2dc);
AM_FIELD_AT(struct Obj4490d0, rect, 0x2e0);
AM_FIELD_AT(struct Obj4490d0, field_0x2e0, 0x2e0);
AM_FIELD_AT(struct Obj4490d0, field_0x2e4, 0x2e4);
AM_FIELD_AT(struct Obj4490d0, field_0x2e8, 0x2e8);
AM_FIELD_AT(struct Obj4490d0, field_0x2ec, 0x2ec);
AM_FIELD_AT(struct Obj4490d0, sound_handle, 0x2f0);
AM_FIELD_AT(struct Obj4490d0, field_0x2f4, 0x2f4);
AM_FIELD_AT(struct Obj4490d0, rec4e30ec_index, 0x2f8);
AM_FIELD_AT(struct Obj4490d0, next_check_time_ms, 0x2fc);
AM_FIELD_AT(struct Obj4490d0, field_0x300, 0x300);
AM_FIELD_AT(struct Obj4490d0, field_0x304, 0x304);
AM_STATIC_ASSERT(sizeof(struct Obj4490d0) == 0x308, "observed Army region");

struct Projectile {
    uint32_t field_0x000;
    union {
        uint32_t current_x;
        struct {
            int16_t field_0x004;
            int16_t current_y;
        };
    };
    uint16_t angle;
    uint8_t unknown_0x00a[6];
    uint32_t previous_point;
    uint8_t unknown_0x014[0x54];
    struct ObjE4 *next_obj;
    int32_t travel_distance;
    int32_t max_range;
    uint8_t launch_height;
    uint8_t unknown_0x075[3];
    uint32_t owner_id;
    uint32_t height_calculation_index;
    int16_t entry_index;
    uint8_t unknown_0x082[2];
    int32_t field_0x084;
};
AM_FIELD_AT(struct Projectile, field_0x004, 0x4);
AM_FIELD_AT(struct Projectile, previous_point, 0x10);
AM_FIELD_AT(struct Projectile, launch_height, 0x74);
AM_FIELD_AT(struct Projectile, entry_index, 0x80);
AM_FIELD_AT(struct Projectile, field_0x084, 0x84);
AM_FIELD_AT(struct Projectile, next_obj, 0x68);
AM_FIELD_AT(struct Projectile, travel_distance, 0x6c);
AM_FIELD_AT(struct Projectile, launch_height, 0x74);
AM_FIELD_AT(struct Projectile, owner_id, 0x78);
AM_FIELD_AT(struct Projectile, height_calculation_index, 0x7c);
AM_STATIC_ASSERT(sizeof(struct Projectile) == 0x88, "0x419e25: add esi, 0x88");

struct Army {
    uint32_t item_count;
    struct ArmyItem * items_begin;
    struct ArmyItem * items_end;
    union {
        struct ArmyItem * slot_ptr[16];
        struct {
            struct ArmyItem * items_capacity_end;
            uint16_t field_0x010;
            uint16_t field_0x012;
            int32_t field_0x014;
            int32_t field_0x018;
            uint16_t field_0x01c;
            uint16_t field_0x01e;
            int32_t field_0x020;
            int32_t field_0x024;
            int32_t field_0x028;
            uint32_t field_0x02c;
            int32_t field_0x030;
            int32_t field_0x034;
            int32_t field_0x038;
            int32_t field_0x03c;
            int32_t field_0x040;
            int32_t field_0x044;
            int32_t field_0x048;
        };
    };
    void *cell_buffer;
    uint8_t deploy_count;
    uint8_t field_0x051;
    uint8_t field_0x052;
    uint8_t field_0x053;
    union {
        struct Vehicle *vehicles[50];
        struct {
            struct ArmyItem * items[6];
            uint32_t field_0x06c;
            uint32_t field_0x070;
            int32_t field_0x074;
            int32_t field_0x078;
            int32_t field_0x07c;
            int32_t field_0x080;
            int32_t field_0x084;
            int32_t field_0x088;
            uint32_t field_0x08c;
            uint32_t field_0x090;
            int32_t field_0x094;
            int32_t field_0x098;
            int32_t field_0x09c;
            int32_t field_0x0a0;
            int32_t field_0x0a4;
            int32_t field_0x0a8;
            uint16_t field_0x0ac;
            uint8_t field_0x0ae;
            uint8_t field_0x0af;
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
            int32_t field_0x10c;
            int32_t field_0x110;
            int32_t field_0x114;
            int32_t field_0x118;
        };
    };
    uint32_t count;
    uint32_t rec4e30ec_ptrs;
    struct Obj4490d0 sarge_obj;
    union {
        uint8_t limit_levels[4];
        struct {
            uint8_t field_0x42c;
            uint8_t limit_level_state2;
            uint8_t limit_level_state3;
            uint8_t limit_level_state4;
        };
    };
    uint32_t next_entry_index;
    union {
        uint32_t field_0x434;
        struct Projectile objE4_entries[20];
    };
    struct Projectile field_0xed4_entries[20];
    union {
        uint32_t field_0x1974;
        uint32_t field_0x1974_by_army[4];
    };
    uint32_t field_0x1984;
    int32_t field_0x1988;
    uint32_t field_0x198c;
    uint32_t active;
    union {
        uint32_t field_0x1994;
        uint32_t kills_by_victim_army[4];
        struct {
            uint8_t unknown_0x1994[8];
            int8_t field_0x199c[8];
        };
    };
    union {
        uint32_t field_0x19a4;
        uint32_t kill_count[4];
    };
    union {
        uint32_t field_0x19b4;
        uint32_t field_0x19b4_by_army[4];
    };
    uint32_t field_0x19c4;
    uint32_t field_0x19c8;
    uint32_t kills_by_kind5_attacker;
    uint16_t field_0x19d0;
    uint16_t field_0x19d2;
    uint32_t field_0x19d4;
    int32_t field_0x19d8;
    int32_t field_0x19dc;
    uint32_t field_0x19e0;
    uint32_t field_0x19e4;
    AM_METHODS(Army)
};
AM_STATIC_ASSERT(sizeof(struct Army) == 0x19e8, "record stride of 0x41a160");
AM_FIELD_AT(struct Army, items_begin, 0x4);
AM_FIELD_AT(struct Army, items_end, 0x8);
AM_FIELD_AT(struct Army, items, 0x54);
AM_FIELD_AT(struct Army, vehicles, 0x54);
AM_FIELD_AT(struct Army, sarge_obj, 0x124);
AM_FIELD_AT(struct Army, field_0x42c, 0x42c);

struct ObjE4;
struct ArmyItem {
    uint32_t unit_type;
    union {
        int32_t position;
        struct {
            int16_t field_0x004_x;
            int16_t position_y;
        };
    };
    union {
        int32_t field_0x008;
        int16_t field_0x008_low;
    };
    union {
        uint32_t field_0x00c;
        struct {
            uint16_t field_0x00c_low;
            uint16_t field_0x00e;
        };
    };
    union {
        int32_t field_0x010;
        struct {
            int16_t field_0x010_word;
            uint8_t field_0x012;
        };
    };
    union {
        int32_t field_0x014;
        uint16_t field_0x014_low;
    };
    int32_t field_0x018;
    union {
        struct {
            uint16_t field_0x01c;
            int16_t max_hit_points;
        };
        uint32_t obj_e4_ptr;
    };
    union {
        int32_t field_0x020;
        struct Weapon *field_0x020_obj;
    };
    union {
        int32_t field_0x024;
        struct {
            uint8_t field_0x024_b0;
            uint8_t field_0x025;
            uint8_t field_0x026;
            uint8_t field_0x027;
        };
    };
    union {
        int32_t field_0x028;
        int16_t field_0x028_low;
    };
    int32_t link_object;
    int32_t field_0x030;
    union {
        struct {
            int32_t time_ms;
            int32_t field_0x038;
            int32_t field_0x03c;
            int32_t field_0x040;
            uint32_t field_0x044;
        };
        int32_t field_0x034_by_index[5];
    };
    union {
        struct {
            int32_t field_0x048;
            int32_t field_0x04c;
            int32_t field_0x050;
            int32_t field_0x054;
            uint32_t field_0x058;
        };
        int32_t fire_position_by_target_army[5];
    };
    union {
        int32_t field_0x05c;
        const char *unit_name;
    };
    int32_t field_0x060;
    int32_t field_0x064;
    uint32_t unit_count;
    union {
        struct {
            uint16_t allocated;
            int16_t field_0x06e;
        };
        int32_t field_0x06c_dword;
    };
    union {
        uint32_t field_0x070;
        uint16_t state_code;
    };
    uint32_t order_kind;
    int32_t target_mode_en_route;
    uint32_t target_mode_at_cell;
    uint8_t para_assigned;
    uint8_t field_0x081;
    uint8_t field_0x082;
    uint8_t field_0x083;
    uint32_t slot_number;
    uint8_t pending_count;
    uint8_t field_0x089;
#pragma pack(push, 1)
    union {
        struct {
            int16_t deploy_position_x;
            int16_t deploy_position_y;
        };
        uint32_t field_0x08a_dword;
    };
#pragma pack(pop)
    uint16_t field_0x08e;
    union {
        uint32_t field_0x090;
        struct ObjHead *order_target_object;
    };
    union {
        uint32_t order_target_position;
        struct ArmyItem *field_0x094_item;
    };
    uint32_t order_target_cell;
    union {
        struct ObjE4 *field_0x09c;
        uint32_t field_0x09c_value;
    };
    int32_t idle_order;
    uint32_t event_arg;
    int32_t event_id;
    union {
        uint32_t follow_target;
        struct Vehicle *field_0x0ac_link;
    };
    uint32_t source_item_id;
    struct Trooper *unit_slots[10];
    int32_t last_used_index;
    union {
        uint32_t field_0x0e0;
        struct PathFollower *path_object;
    };
    union {
        uint32_t field_0x0e4;
        struct ObjHead *field_0x0e4_object;
    };
    uint32_t deploy_time_ms;
    uint32_t field_0x0ec;
    union {
        struct PathFollower field_0x0f0_path;
        struct {
            int32_t field_0x0f0;
            int32_t field_0x0f4;
            int32_t field_0x0f8;
            uint32_t field_0x0fc;
            int32_t field_0x100;
            int32_t field_0x104;
            int32_t field_0x108;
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
            int32_t order_frame;
            int32_t field_0x160;
            int32_t field_0x164;
            int32_t field_0x168;
            int32_t field_0x16c;
            int32_t field_0x170;
            int32_t field_0x174;
            int32_t field_0x178;
            int32_t field_0x17c;
            int32_t field_0x180;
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
            int32_t field_0x1fc;
            int32_t field_0x200;
            int32_t field_0x204;
            int32_t field_0x208;
            int32_t field_0x20c;
            int32_t field_0x210;
            int32_t field_0x214;
            int32_t field_0x218;
            int32_t field_0x21c;
            int32_t field_0x220;
            int32_t field_0x224;
            int32_t field_0x228;
            int32_t field_0x22c;
            int32_t field_0x230;
            int32_t field_0x234;
            int32_t field_0x238;
            int32_t field_0x23c;
            int32_t field_0x240;
            int32_t field_0x244;
            int32_t field_0x248;
            int32_t field_0x24c;
            int32_t field_0x250;
            int32_t field_0x254;
            int32_t field_0x258;
            int32_t field_0x25c;
            int32_t field_0x260;
            int32_t field_0x264;
            int32_t field_0x268;
            int32_t field_0x26c;
            int32_t field_0x270;
            int32_t field_0x274;
            int32_t field_0x278;
            int32_t field_0x27c;
            int32_t field_0x280;
            int32_t field_0x284;
            int32_t field_0x288;
            int32_t field_0x28c;
            int32_t field_0x290;
            int32_t field_0x294;
            int32_t field_0x298;
            int32_t field_0x29c;
            int32_t field_0x2a0;
            int32_t field_0x2a4;
            int32_t field_0x2a8;
            int32_t field_0x2ac;
            uint32_t field_0x2b0;
        };
    };
    uint8_t field_0x2b4;
    uint8_t arrived_at_target_cell;
    uint8_t position_bytes[4];
    uint8_t deployed;
    uint8_t field_0x2bb;
    int32_t deadline_tick_ms;
    int32_t field_0x2c0;
    AM_METHODS(ArmyItem)
};
AM_STATIC_ASSERT(sizeof(struct ArmyItem) == 0x2c4, "vector item stride (loops: + 0x2c4)");
AM_FIELD_AT(struct ArmyItem, allocated, 0x6c);
AM_FIELD_AT(struct ArmyItem, field_0x09c_value, 0x9c);
AM_FIELD_AT(struct ArmyItem, field_0x0f0_path, 0xf0);
AM_FIELD_AT(struct ArmyItem, field_0x0ac_link, 0xac);
AM_FIELD_AT(struct ArmyItem, unit_slots, 0xb4);
AM_FIELD_AT(struct ArmyItem, last_used_index, 0xdc);

#define ARMY_COUNT 4

#if AM_HYBRID
#define g_armies (&AM_AT(struct Army, 0x4f7820))
struct Army * AM_FASTCALL Army_Get(int32_t index);
#define OBJID_ARMY_PLUS1(id)  (((id) >> 26) & 7)
#define OBJID_KIND(id)        (((id) >> 22) & 0xf)
#endif

#endif
