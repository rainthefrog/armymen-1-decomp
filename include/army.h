#ifndef AM_ARMY_H
#define AM_ARMY_H
#include "am.h"

struct ArmyItem;
struct Vehicle;
struct Sprite;

struct Weapon {
    int32_t type;
    int32_t audio_object;
    int32_t reload_elapsed_ms;
    int16_t use_count;
    int16_t map_object_count;
    int16_t effect_percent;
    int16_t reload_ms;
    int16_t speed;
    int16_t height_velocity;
    uint8_t type_effect_byte;
    uint8_t range_percent;
    uint8_t unknown_0x01a[2];
    int16_t *map_object_indices;
    uint32_t last_fire_ms;
    int16_t last_projectile_slot;
    uint8_t requires_aim;
    uint8_t unknown_0x027;
    AM_METHODS(Weapon)
};
AM_FIELD_AT(struct Weapon, audio_object, 0x4);
AM_FIELD_AT(struct Weapon, map_object_indices, 0x1c);
AM_FIELD_AT(struct Weapon, requires_aim, 0x26);
AM_STATIC_ASSERT(sizeof(struct Weapon) == 0x28, "Weapon");

struct ScenarioArmy {
    int8_t item_counts[8];
    int8_t vehicle_counts[6];
    int8_t extra_counts[4];
    int16_t deployment_count;
    void *deployments;
};
AM_STATIC_ASSERT(sizeof(struct ScenarioArmy) == 0x18, "0x4194f0: army * 0x18");
struct ScenarioGroup {
    union {
        struct {
            uint32_t tag_prefix;
            uint32_t tag_suffix;
            uint32_t group_digit;
            uint32_t reserved;
        };
        uint8_t unknown_0x000[0x10];
    };
    struct ScenarioArmy armies[4];
};
AM_STATIC_ASSERT(sizeof(struct ScenarioGroup) == 0x70, "0x4194f0: group * 0x70");

struct ArmySlot {
    uint32_t in_use;
    int8_t item_counts[8];
    int8_t vehicle_counts[6];
    int8_t paratrooper_counts[4];
    uint8_t unknown_0x016[2];
    uint8_t army[0x19e8 - 0x18];
};
AM_STATIC_ASSERT(sizeof(struct ArmySlot) == 0x19e8, "0x419b5d: add ebp, 0x19e8");
#define g_armySlots ((struct ArmySlot *)am_addr_0x4f7808)

struct PathFollower {
    union {
        int32_t target_point;
        struct {
            int16_t target_x;
            int16_t target_y;
        };
    };
    uint8_t arrived;
    uint8_t unknown_0x005[3];
    uint32_t flags;
    union {
        uint32_t current_waypoint;
        struct {
            int16_t waypoint_x;
            int16_t waypoint_y;
        };
    };
    int32_t queued_waypoint_count;
    union {
        uint32_t queued_waypoints[99];
        struct {
            int16_t low;
            int16_t high;
        } waypoint_coordinates[99];
    };
    uint8_t unknown_0x1a0[8];
    int32_t route_failed;
    int32_t last_update_frame;
    union {
        int32_t last_position;
        struct {
            int16_t last_position_x;
            int16_t last_position_y;
        };
    };
    int32_t unit_id;
    uint8_t unknown_0x1b8[4];
    int32_t waypoint_skip_delay;
    uint8_t unknown_0x1c0[4];
    AM_METHODS(PathFollower)
};
AM_FIELD_AT(struct PathFollower, route_failed, 0x1a8);
AM_FIELD_AT(struct PathFollower, waypoint_skip_delay, 0x1bc);
AM_STATIC_ASSERT(sizeof(struct PathFollower) == 0x1c4, "PathFollower: +0xa4..+0x268 of Trooper");

struct VehiclePathState {
    struct PathFollower base;
    uint32_t movement_flags;
    uint8_t unknown_0x1c8[4];
    uint32_t last_waypoint;
    uint32_t previous_position;
    int32_t stalled_ticks;
    int32_t recovery_state;
    uint8_t unknown_0x1dc[4];
    uint32_t start_point;
};
AM_FIELD_AT(struct VehiclePathState, movement_flags, 0x1c4);
AM_FIELD_AT(struct VehiclePathState, last_waypoint, 0x1cc);
AM_FIELD_AT(struct VehiclePathState, previous_position, 0x1d0);
AM_FIELD_AT(struct VehiclePathState, stalled_ticks, 0x1d4);
AM_FIELD_AT(struct VehiclePathState, recovery_state, 0x1d8);
AM_FIELD_AT(struct VehiclePathState, start_point, 0x1e0);
AM_STATIC_ASSERT(sizeof(struct VehiclePathState) == 0x1e4, "VehiclePathState: allocated as 0x1e4 in 0x430040");

struct Trooper {
    int32_t object_id;
    union {
        int16_t position[2];
        uint32_t packed_position;
    };
    union {
        int32_t direction_word;
        int16_t direction;
    };
    int32_t cell;
    int32_t previous_position;
    int16_t last_sent_direction;
    uint8_t unknown_0x016[2];
    int32_t previous_cell;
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
    int32_t input_handler_word;
    uint8_t unknown_0x03c[0x2c];
    union {
        int32_t movement_state;
        struct {
            int16_t type;
            int16_t record_subtype;
        };
    };
    int32_t combat_step;
    union {
        int32_t action;
        struct {
            uint8_t unused_070;
            uint8_t record_flags;
            uint8_t padding_0x072;
            uint8_t padding_0x073;
        };
    };
    union {
        int32_t heading;
        uint8_t unused_074;
    };
    int32_t held_mode;
    int32_t combat_phase;
    int32_t fire_action;
    int32_t mode;
    uint8_t unknown_0x088[4];
    int32_t record_parameter;
    uint8_t unknown_0x090[4];
    struct ArmyItem *army_item;
    int32_t last_heading;
    int32_t previous_stored_action;
    int32_t previous_stored_direction;
    struct PathFollower path;
    union {
        struct ActionState *weapon_action_state;
        uint32_t waypoint;
    };
    struct ActionState *action_state;
    uint8_t unknown_0x270[4];
    union {
        int32_t destination;
        struct {
            int16_t x;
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
    int32_t last_update_counter;
    int32_t mode12_hold_ticks;
    uint8_t aim_elevation;
    uint8_t last_sent_aim_elevation;
    uint8_t last_sent_aim_direction;
    uint8_t unknown_0x2cb;
    uint16_t last_sent_aim_range;
    uint8_t unknown_0x2ce[2];
    int32_t sent_fire_action;
    uint8_t unknown_0x2d4[8];
    union {
        int16_t last_sent_position[2];
        uint32_t sent_packed_position;
    };
    uint8_t aim_override_active;
    uint8_t unknown_0x2e1[3];
    int32_t aim_heading;
    int32_t path_retry_deadline;
    int32_t path_retry_object_id;
    AM_METHODS(Trooper)
};
AM_FIELD_AT(struct Trooper, packed_position, 0x4);
AM_FIELD_AT(struct Trooper, direction, 0x8);
AM_FIELD_AT(struct Trooper, hit_points, 0x1c);
AM_FIELD_AT(struct Trooper, army_item, 0x94);
AM_FIELD_AT(struct Trooper, path, 0xa4);
AM_FIELD_AT(struct Trooper, weapon_action_state, 0x268);
AM_FIELD_AT(struct Trooper, weapon_object, 0x280);
AM_FIELD_AT(struct Trooper, burst_shots_left, 0x2a8);
AM_FIELD_AT(struct Trooper, sent_packed_position, 0x2dc);
AM_FIELD_AT(struct Trooper, path_retry_object_id, 0x2ec);
AM_STATIC_ASSERT(sizeof(struct Trooper) == 0x2f0, "Trooper");

struct ProjectileImpactPoint {
    uint8_t unknown_0x000[0x10];
    uint16_t impact_x;
    uint16_t impact_y;
};

struct Sarge {
    uint32_t object_id;
    union {
        uint32_t position;
        int16_t xy[2];
        struct {
            uint16_t point_x;
            uint16_t position_y;
        };
    };
    union {
        int32_t next_node;
        int16_t direction;
        uint8_t direction_byte;
    };
    int32_t cell;
    union {
        int32_t update_position;
        struct {
            uint16_t stored_position_x;
            uint16_t stored_position_y;
        };
    };
    uint16_t stored_facing_angle;
    uint16_t padding_0x016;
    int32_t previous_cell;
    uint16_t hit_points;
    uint16_t max_hit_points;
    struct Weapon *current_weapon;
    uint8_t visibility_flags;
    uint8_t fire_angle;
    uint8_t fire_pending;
    uint8_t padding_0x027;
    union {
        int32_t aim_range;
        struct {
            uint16_t aim_range_low;
            uint16_t aim_range_high;
        };
    };
    void *cell_node;
    int32_t next_index;
    union {
        struct {
            int32_t first_sighting_slot;
            int32_t second_sighting_slot;
            union {
                int32_t third_sighting_slot;
                struct {
                    uint16_t third_sighting_slot_low;
                    uint16_t third_sighting_slot_high;
                };
            };
            int32_t fourth_sighting_slot;
        };
        int32_t sighting_times[4];
    };
    int32_t sighted_before;
    union {
        struct {
            int32_t unknown_0x048;
            union {
                int32_t padding_0x04c;
                float multiplier;
            };
        };
        int32_t sighting_positions[2];
    };
    uint8_t unknown_0x050;
    uint8_t padding_0x051;
    uint8_t padding_0x052;
    uint8_t padding_0x053;
    int32_t padding_0x054;
    int32_t event_id;
    union {
        int32_t padding_0x05c;
        const char *mission_string;
    };
    int32_t next_hit;
    int32_t padding_0x064;
    union {
        int32_t action;
        struct {
            int16_t type;
            int16_t subtype;
        };
    };
    union {
        int32_t idle_action;
        struct {
            uint8_t padding_0x06c;
            uint8_t padding_0x06d;
            uint8_t unknown_0x06e;
            int8_t hit_weight;
        };
    };
    union {
        int32_t action_pending;
        uint8_t pickup_flags;
    };
    union {
        int32_t move_heading;
        uint8_t army_index;
        struct {
            uint8_t padding_0x074[2];
            uint8_t animation_frame;
            uint8_t padding_0x077;
        };
    };
    int32_t last_action;
    int32_t placement_word;
    int32_t prior_action;
    int32_t previous_movement_flags;
    int32_t heading;
    union {
        int32_t travel_target_mode;
        struct {
            uint16_t effect_x;
            uint16_t effect_y;
        };
    };
    int32_t arrival_target_mode;
    int32_t fire_target;
    union {
        int32_t deployed_flag;
        struct {
            uint16_t biased_tag;
            uint16_t padding_0x09a;
        };
    };
    union {
        struct PathFollower path;
        struct {
            union {
                int32_t sprite;
                struct {
                    uint16_t padding_0x09c;
                    uint16_t previous_biased_tag;
                };
            };
            union {
                int32_t padding_0x0a0;
                int8_t unknown_0x0a0;
                struct {
                    uint8_t padding_0x0a1;
                    uint16_t returned_word;
                };
            };
            int32_t retry_position;
    int32_t padding_0x0a8;
    uint16_t unknown_0x0ac;
    uint8_t padding_0x0ae;
    uint8_t padding_0x0af;
    int32_t padding_0x0b0;
    int32_t trooper_slots;
    int32_t movement_speed;
    int32_t padding_0x0bc;
    int32_t padding_0x0c0;
    int32_t padding_0x0c4;
    int32_t padding_0x0c8;
    int32_t position_set_time_ms;
    int32_t footprint_mask;
    int32_t padding_0x0d4;
    int32_t padding_0x0d8;
    union {
        int32_t last_trooper_index;
        uint8_t paired_byte;
    };
    int32_t owned_allocation;
    int32_t range_target;
    int32_t unknown_0x0e8;
    int32_t padding_0x0ec;
    int32_t padding_0x0f0;
    int32_t default_range_mode;
    int32_t alternate_range_mode;
    int32_t padding_0x0fc;
    int32_t padding_0x100;
    int32_t padding_0x104;
    int32_t padding_0x108;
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
    uint32_t unknown_0x138;
    int32_t target_cell_changed;
    int32_t padding_0x140;
    uint32_t unknown_0x144;
    uint8_t unknown_0x148;
    int32_t padding_0x14c;
    int32_t padding_0x150;
    int32_t padding_0x154;
    int32_t vehicle_stored_position;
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
    uint32_t unknown_0x1ac;
    int32_t padding_0x1b0;
    int32_t padding_0x1b4;
    uint32_t unknown_0x1b8;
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
    int32_t padding_0x1fc;
    int32_t padding_0x200;
    int32_t padding_0x204;
    int32_t padding_0x208;
    int32_t padding_0x20c;
    int32_t padding_0x210;
    int32_t padding_0x214;
    int32_t padding_0x218;
    int32_t padding_0x21c;
    int32_t padding_0x220;
    int32_t padding_0x224;
    int32_t padding_0x228;
    int32_t padding_0x22c;
    int32_t padding_0x230;
    int32_t padding_0x234;
    int32_t padding_0x238;
    int32_t padding_0x23c;
    int32_t padding_0x240;
    int32_t padding_0x244;
    int32_t padding_0x248;
    int32_t padding_0x24c;
    int32_t deploy_object_id;
    int32_t padding_0x254;
    int32_t padding_0x258;
            union {
                int32_t target_position;
                uint16_t target_x_word;
                struct {
                    int16_t target_x;
                    int16_t target_y;
                };
            };
        };
    };
    int32_t idle_order;
    int32_t last_clear_position;
    struct ActionState *action_state;
    uint8_t alternate_action_mode;
    uint8_t padding_0x26d;
    uint8_t padding_0x26e;
    uint8_t padding_0x26f;
    int32_t pending_action;
    int32_t turn_elapsed_ms;
    int32_t killer_army;
    void *weapon_slots[3];
    union {
        struct {
            int32_t padding_0x288;
            void *first_slot_item;
            void *position_link;
            int32_t linked_item;
        };
        struct ObjectHeader *slot_items[4];
    };
    int32_t special_item_index;
    union {
        struct Weapon primary_weapon;
        struct {
            int32_t padding_0x29c;
            int32_t padding_0x2a0;
            int32_t padding_0x2a4;
            int32_t padding_0x2a8;
            int32_t padding_0x2ac;
            int32_t padding_0x2b0;
            int32_t padding_0x2b4;
            int32_t padding_0x2b8;
            int32_t padding_0x2bc;
            int32_t unknown_0x2c0;
        };
    };
    int8_t weapon_slot;
    uint8_t heading_changed;
    int16_t aim_angle;
    int32_t deploy_position;
    union {
        int32_t deploy_angle;
        uint16_t deploy_angle_low;
    };
    struct Vehicle *vehicle;
    int32_t pending_event_argument;
    int32_t pending_event_id;
    int32_t countdown_ms;
    union {
        struct {
            int32_t viewport_left;
            int32_t viewport_top;
        };
        int16_t view_rect[4];
    };
    uint8_t fire_height;
    uint8_t weapon_type;
    uint8_t padding_0x2ea;
    uint8_t padding_0x2eb;
    int32_t deploy_reset_word;
    int32_t sound_handle;
    int32_t deploy_reset_code;
    int32_t map_object_index;
    int32_t next_check_time_ms;
    int32_t stored_position;
    int32_t order_reset_word;
    AM_METHODS(Sarge)
};
AM_FIELD_AT(struct Sarge, object_id, 0x0);
AM_FIELD_AT(struct Sarge, position, 0x4);
AM_FIELD_AT(struct Sarge, next_node, 0x8);
AM_FIELD_AT(struct Sarge, cell, 0xc);
AM_FIELD_AT(struct Sarge, update_position, 0x10);
AM_FIELD_AT(struct Sarge, stored_facing_angle, 0x14);
AM_FIELD_AT(struct Sarge, previous_cell, 0x18);
AM_FIELD_AT(struct Sarge, hit_points, 0x1c);
AM_FIELD_AT(struct Sarge, max_hit_points, 0x1e);
AM_FIELD_AT(struct Sarge, current_weapon, 0x20);
AM_FIELD_AT(struct Sarge, visibility_flags, 0x24);
AM_FIELD_AT(struct Sarge, aim_range, 0x28);
AM_FIELD_AT(struct Sarge, cell_node, 0x2c);
AM_FIELD_AT(struct Sarge, next_index, 0x30);
AM_FIELD_AT(struct Sarge, first_sighting_slot, 0x34);
AM_FIELD_AT(struct Sarge, second_sighting_slot, 0x38);
AM_FIELD_AT(struct Sarge, third_sighting_slot, 0x3c);
AM_FIELD_AT(struct Sarge, fourth_sighting_slot, 0x40);
AM_FIELD_AT(struct Sarge, sighted_before, 0x44);
AM_FIELD_AT(struct Sarge, unknown_0x048, 0x48);
AM_FIELD_AT(struct Sarge, padding_0x04c, 0x4c);
AM_FIELD_AT(struct Sarge, unknown_0x050, 0x50);
AM_FIELD_AT(struct Sarge, padding_0x054, 0x54);
AM_FIELD_AT(struct Sarge, event_id, 0x58);
AM_FIELD_AT(struct Sarge, padding_0x05c, 0x5c);
AM_FIELD_AT(struct Sarge, next_hit, 0x60);
AM_FIELD_AT(struct Sarge, padding_0x064, 0x64);
AM_FIELD_AT(struct Sarge, action, 0x68);
AM_FIELD_AT(struct Sarge, type, 0x68);
AM_FIELD_AT(struct Sarge, subtype, 0x6a);
AM_FIELD_AT(struct Sarge, idle_action, 0x6c);
AM_FIELD_AT(struct Sarge, hit_weight, 0x6f);
AM_FIELD_AT(struct Sarge, action_pending, 0x70);
AM_FIELD_AT(struct Sarge, move_heading, 0x74);
AM_FIELD_AT(struct Sarge, last_action, 0x78);
AM_FIELD_AT(struct Sarge, placement_word, 0x7c);
AM_FIELD_AT(struct Sarge, prior_action, 0x80);
AM_FIELD_AT(struct Sarge, previous_movement_flags, 0x84);
AM_FIELD_AT(struct Sarge, heading, 0x88);
AM_FIELD_AT(struct Sarge, travel_target_mode, 0x8c);
AM_FIELD_AT(struct Sarge, effect_x, 0x8c);
AM_FIELD_AT(struct Sarge, effect_y, 0x8e);
AM_FIELD_AT(struct Sarge, arrival_target_mode, 0x90);
AM_FIELD_AT(struct Sarge, fire_target, 0x94);
AM_FIELD_AT(struct Sarge, deployed_flag, 0x98);
AM_FIELD_AT(struct Sarge, sprite, 0x9c);
AM_FIELD_AT(struct Sarge, padding_0x0a0, 0xa0);
AM_FIELD_AT(struct Sarge, retry_position, 0xa4);
AM_FIELD_AT(struct Sarge, padding_0x0a8, 0xa8);
AM_FIELD_AT(struct Sarge, unknown_0x0ac, 0xac);
AM_FIELD_AT(struct Sarge, padding_0x0b0, 0xb0);
AM_FIELD_AT(struct Sarge, trooper_slots, 0xb4);
AM_FIELD_AT(struct Sarge, movement_speed, 0xb8);
AM_FIELD_AT(struct Sarge, padding_0x0bc, 0xbc);
AM_FIELD_AT(struct Sarge, padding_0x0c0, 0xc0);
AM_FIELD_AT(struct Sarge, padding_0x0c4, 0xc4);
AM_FIELD_AT(struct Sarge, padding_0x0c8, 0xc8);
AM_FIELD_AT(struct Sarge, position_set_time_ms, 0xcc);
AM_FIELD_AT(struct Sarge, footprint_mask, 0xd0);
AM_FIELD_AT(struct Sarge, padding_0x0d4, 0xd4);
AM_FIELD_AT(struct Sarge, padding_0x0d8, 0xd8);
AM_FIELD_AT(struct Sarge, last_trooper_index, 0xdc);
AM_FIELD_AT(struct Sarge, owned_allocation, 0xe0);
AM_FIELD_AT(struct Sarge, range_target, 0xe4);
AM_FIELD_AT(struct Sarge, unknown_0x0e8, 0xe8);
AM_FIELD_AT(struct Sarge, padding_0x0ec, 0xec);
AM_FIELD_AT(struct Sarge, padding_0x0f0, 0xf0);
AM_FIELD_AT(struct Sarge, default_range_mode, 0xf4);
AM_FIELD_AT(struct Sarge, alternate_range_mode, 0xf8);
AM_FIELD_AT(struct Sarge, padding_0x0fc, 0xfc);
AM_FIELD_AT(struct Sarge, padding_0x100, 0x100);
AM_FIELD_AT(struct Sarge, padding_0x104, 0x104);
AM_FIELD_AT(struct Sarge, padding_0x108, 0x108);
AM_FIELD_AT(struct Sarge, padding_0x10c, 0x10c);
AM_FIELD_AT(struct Sarge, padding_0x110, 0x110);
AM_FIELD_AT(struct Sarge, padding_0x114, 0x114);
AM_FIELD_AT(struct Sarge, padding_0x118, 0x118);
AM_FIELD_AT(struct Sarge, padding_0x11c, 0x11c);
AM_FIELD_AT(struct Sarge, padding_0x120, 0x120);
AM_FIELD_AT(struct Sarge, padding_0x124, 0x124);
AM_FIELD_AT(struct Sarge, padding_0x128, 0x128);
AM_FIELD_AT(struct Sarge, padding_0x12c, 0x12c);
AM_FIELD_AT(struct Sarge, padding_0x130, 0x130);
AM_FIELD_AT(struct Sarge, padding_0x134, 0x134);
AM_FIELD_AT(struct Sarge, unknown_0x138, 0x138);
AM_FIELD_AT(struct Sarge, target_cell_changed, 0x13c);
AM_FIELD_AT(struct Sarge, padding_0x140, 0x140);
AM_FIELD_AT(struct Sarge, unknown_0x144, 0x144);
AM_FIELD_AT(struct Sarge, unknown_0x148, 0x148);
AM_FIELD_AT(struct Sarge, padding_0x14c, 0x14c);
AM_FIELD_AT(struct Sarge, padding_0x150, 0x150);
AM_FIELD_AT(struct Sarge, padding_0x154, 0x154);
AM_FIELD_AT(struct Sarge, vehicle_stored_position, 0x158);
AM_FIELD_AT(struct Sarge, padding_0x15c, 0x15c);
AM_FIELD_AT(struct Sarge, padding_0x160, 0x160);
AM_FIELD_AT(struct Sarge, padding_0x164, 0x164);
AM_FIELD_AT(struct Sarge, padding_0x168, 0x168);
AM_FIELD_AT(struct Sarge, padding_0x16c, 0x16c);
AM_FIELD_AT(struct Sarge, padding_0x170, 0x170);
AM_FIELD_AT(struct Sarge, padding_0x174, 0x174);
AM_FIELD_AT(struct Sarge, padding_0x178, 0x178);
AM_FIELD_AT(struct Sarge, padding_0x17c, 0x17c);
AM_FIELD_AT(struct Sarge, padding_0x180, 0x180);
AM_FIELD_AT(struct Sarge, padding_0x184, 0x184);
AM_FIELD_AT(struct Sarge, padding_0x188, 0x188);
AM_FIELD_AT(struct Sarge, padding_0x18c, 0x18c);
AM_FIELD_AT(struct Sarge, padding_0x190, 0x190);
AM_FIELD_AT(struct Sarge, padding_0x194, 0x194);
AM_FIELD_AT(struct Sarge, padding_0x198, 0x198);
AM_FIELD_AT(struct Sarge, padding_0x19c, 0x19c);
AM_FIELD_AT(struct Sarge, padding_0x1a0, 0x1a0);
AM_FIELD_AT(struct Sarge, padding_0x1a4, 0x1a4);
AM_FIELD_AT(struct Sarge, padding_0x1a8, 0x1a8);
AM_FIELD_AT(struct Sarge, unknown_0x1ac, 0x1ac);
AM_FIELD_AT(struct Sarge, padding_0x1b0, 0x1b0);
AM_FIELD_AT(struct Sarge, padding_0x1b4, 0x1b4);
AM_FIELD_AT(struct Sarge, unknown_0x1b8, 0x1b8);
AM_FIELD_AT(struct Sarge, padding_0x1bc, 0x1bc);
AM_FIELD_AT(struct Sarge, padding_0x1c0, 0x1c0);
AM_FIELD_AT(struct Sarge, padding_0x1c4, 0x1c4);
AM_FIELD_AT(struct Sarge, padding_0x1c8, 0x1c8);
AM_FIELD_AT(struct Sarge, padding_0x1cc, 0x1cc);
AM_FIELD_AT(struct Sarge, padding_0x1d0, 0x1d0);
AM_FIELD_AT(struct Sarge, padding_0x1d4, 0x1d4);
AM_FIELD_AT(struct Sarge, padding_0x1d8, 0x1d8);
AM_FIELD_AT(struct Sarge, padding_0x1dc, 0x1dc);
AM_FIELD_AT(struct Sarge, padding_0x1e0, 0x1e0);
AM_FIELD_AT(struct Sarge, padding_0x1e4, 0x1e4);
AM_FIELD_AT(struct Sarge, padding_0x1e8, 0x1e8);
AM_FIELD_AT(struct Sarge, padding_0x1ec, 0x1ec);
AM_FIELD_AT(struct Sarge, padding_0x1f0, 0x1f0);
AM_FIELD_AT(struct Sarge, padding_0x1f4, 0x1f4);
AM_FIELD_AT(struct Sarge, padding_0x1f8, 0x1f8);
AM_FIELD_AT(struct Sarge, padding_0x1fc, 0x1fc);
AM_FIELD_AT(struct Sarge, padding_0x200, 0x200);
AM_FIELD_AT(struct Sarge, padding_0x204, 0x204);
AM_FIELD_AT(struct Sarge, padding_0x208, 0x208);
AM_FIELD_AT(struct Sarge, padding_0x20c, 0x20c);
AM_FIELD_AT(struct Sarge, padding_0x210, 0x210);
AM_FIELD_AT(struct Sarge, padding_0x214, 0x214);
AM_FIELD_AT(struct Sarge, padding_0x218, 0x218);
AM_FIELD_AT(struct Sarge, padding_0x21c, 0x21c);
AM_FIELD_AT(struct Sarge, padding_0x220, 0x220);
AM_FIELD_AT(struct Sarge, padding_0x224, 0x224);
AM_FIELD_AT(struct Sarge, padding_0x228, 0x228);
AM_FIELD_AT(struct Sarge, padding_0x22c, 0x22c);
AM_FIELD_AT(struct Sarge, padding_0x230, 0x230);
AM_FIELD_AT(struct Sarge, padding_0x234, 0x234);
AM_FIELD_AT(struct Sarge, padding_0x238, 0x238);
AM_FIELD_AT(struct Sarge, padding_0x23c, 0x23c);
AM_FIELD_AT(struct Sarge, padding_0x240, 0x240);
AM_FIELD_AT(struct Sarge, padding_0x244, 0x244);
AM_FIELD_AT(struct Sarge, padding_0x248, 0x248);
AM_FIELD_AT(struct Sarge, padding_0x24c, 0x24c);
AM_FIELD_AT(struct Sarge, deploy_object_id, 0x250);
AM_FIELD_AT(struct Sarge, padding_0x254, 0x254);
AM_FIELD_AT(struct Sarge, padding_0x258, 0x258);
AM_FIELD_AT(struct Sarge, target_position, 0x25c);
AM_FIELD_AT(struct Sarge, idle_order, 0x260);
AM_FIELD_AT(struct Sarge, last_clear_position, 0x264);
AM_FIELD_AT(struct Sarge, action_state, 0x268);
AM_FIELD_AT(struct Sarge, alternate_action_mode, 0x26c);
AM_FIELD_AT(struct Sarge, pending_action, 0x270);
AM_FIELD_AT(struct Sarge, turn_elapsed_ms, 0x274);
AM_FIELD_AT(struct Sarge, killer_army, 0x278);
AM_FIELD_AT(struct Sarge, weapon_slots, 0x27c);
AM_FIELD_AT(struct Sarge, padding_0x288, 0x288);
AM_FIELD_AT(struct Sarge, first_slot_item, 0x28c);
AM_FIELD_AT(struct Sarge, position_link, 0x290);
AM_FIELD_AT(struct Sarge, linked_item, 0x294);
AM_FIELD_AT(struct Sarge, special_item_index, 0x298);
AM_FIELD_AT(struct Sarge, primary_weapon, 0x29c);
AM_FIELD_AT(struct Sarge, padding_0x2a0, 0x2a0);
AM_FIELD_AT(struct Sarge, padding_0x2a4, 0x2a4);
AM_FIELD_AT(struct Sarge, padding_0x2a8, 0x2a8);
AM_FIELD_AT(struct Sarge, padding_0x2ac, 0x2ac);
AM_FIELD_AT(struct Sarge, padding_0x2b0, 0x2b0);
AM_FIELD_AT(struct Sarge, padding_0x2b4, 0x2b4);
AM_FIELD_AT(struct Sarge, padding_0x2b8, 0x2b8);
AM_FIELD_AT(struct Sarge, padding_0x2bc, 0x2bc);
AM_FIELD_AT(struct Sarge, unknown_0x2c0, 0x2c0);
AM_FIELD_AT(struct Sarge, weapon_slot, 0x2c4);
AM_FIELD_AT(struct Sarge, heading_changed, 0x2c5);
AM_FIELD_AT(struct Sarge, aim_angle, 0x2c6);
AM_FIELD_AT(struct Sarge, deploy_position, 0x2c8);
AM_FIELD_AT(struct Sarge, deploy_angle, 0x2cc);
AM_FIELD_AT(struct Sarge, vehicle, 0x2d0);
AM_FIELD_AT(struct Sarge, pending_event_argument, 0x2d4);
AM_FIELD_AT(struct Sarge, pending_event_id, 0x2d8);
AM_FIELD_AT(struct Sarge, countdown_ms, 0x2dc);
AM_FIELD_AT(struct Sarge, view_rect, 0x2e0);
AM_FIELD_AT(struct Sarge, viewport_left, 0x2e0);
AM_FIELD_AT(struct Sarge, viewport_top, 0x2e4);
AM_FIELD_AT(struct Sarge, fire_height, 0x2e8);
AM_FIELD_AT(struct Sarge, deploy_reset_word, 0x2ec);
AM_FIELD_AT(struct Sarge, sound_handle, 0x2f0);
AM_FIELD_AT(struct Sarge, deploy_reset_code, 0x2f4);
AM_FIELD_AT(struct Sarge, map_object_index, 0x2f8);
AM_FIELD_AT(struct Sarge, next_check_time_ms, 0x2fc);
AM_FIELD_AT(struct Sarge, stored_position, 0x300);
AM_FIELD_AT(struct Sarge, order_reset_word, 0x304);
AM_STATIC_ASSERT(sizeof(struct Sarge) == 0x308, "observed Army region");

struct Projectile {
    uint32_t object_id;
    union {
        uint32_t packed_point;
        struct {
            int16_t position_x;
            int16_t position_y;
        };
    };
    uint16_t direction;
    uint8_t unknown_0x00a[6];
    uint32_t previous_point;
    uint8_t unknown_0x014[0x54];
    struct Sprite *next_obj;
    int32_t travel_distance;
    int32_t max_range;
    uint8_t launch_height;
    uint8_t unknown_0x075[3];
    uint32_t owner_id;
    uint32_t weapon_type;
    int16_t next_projectile_slot;
    uint8_t unknown_0x082[2];
    int32_t sound_handle;
};
AM_FIELD_AT(struct Projectile, position_x, 0x4);
AM_FIELD_AT(struct Projectile, previous_point, 0x10);
AM_FIELD_AT(struct Projectile, launch_height, 0x74);
AM_FIELD_AT(struct Projectile, next_projectile_slot, 0x80);
AM_FIELD_AT(struct Projectile, sound_handle, 0x84);
AM_FIELD_AT(struct Projectile, next_obj, 0x68);
AM_FIELD_AT(struct Projectile, travel_distance, 0x6c);
AM_FIELD_AT(struct Projectile, launch_height, 0x74);
AM_FIELD_AT(struct Projectile, owner_id, 0x78);
AM_FIELD_AT(struct Projectile, weapon_type, 0x7c);
AM_STATIC_ASSERT(sizeof(struct Projectile) == 0x88, "0x419e25: add esi, 0x88");

struct Army {
    uint32_t item_count;
    struct ArmyItem * items_begin;
    struct ArmyItem * items_end;
    union {
        struct ArmyItem * slot_bounds[16];
        struct {
            struct ArmyItem * paratrooper_begin;
            uint16_t unknown_0x010;
            uint16_t unknown_0x012;
            int32_t padding_0x014;
            int32_t padding_0x018;
            uint16_t unknown_0x01c;
            uint16_t unknown_0x01e;
            int32_t padding_0x020;
            int32_t padding_0x024;
            int32_t sarge_position;
            uint32_t paratrooper_end;
            int32_t padding_0x030;
            int32_t padding_0x034;
            int32_t padding_0x038;
            int32_t padding_0x03c;
            int32_t padding_0x040;
            int32_t padding_0x044;
            int32_t padding_0x048;
        };
    };
    void *cell_buffer;
    uint8_t vehicle_count;
    uint8_t padding_0x051;
    uint8_t padding_0x052;
    uint8_t padding_0x053;
    union {
        struct Vehicle *vehicles[50];
        struct {
            struct ArmyItem * vehicle_items[6];
            uint32_t unknown_0x06c;
            uint32_t unknown_0x070;
            int32_t padding_0x074;
            int32_t padding_0x078;
            int32_t padding_0x07c;
            int32_t padding_0x080;
            int32_t padding_0x084;
            int32_t padding_0x088;
            uint32_t unknown_0x08c;
            uint32_t unknown_0x090;
            int32_t padding_0x094;
            int32_t padding_0x098;
            int32_t padding_0x09c;
            int32_t padding_0x0a0;
            int32_t padding_0x0a4;
            int32_t padding_0x0a8;
            uint16_t unknown_0x0ac;
            uint8_t padding_0x0ae;
            uint8_t padding_0x0af;
            int32_t padding_0x0b0;
            int32_t padding_0x0b4;
            int32_t padding_0x0b8;
            int32_t padding_0x0bc;
            int32_t padding_0x0c0;
            int32_t padding_0x0c4;
            int32_t padding_0x0c8;
            int32_t padding_0x0cc;
            int32_t padding_0x0d0;
            int32_t padding_0x0d4;
            int32_t padding_0x0d8;
            int32_t padding_0x0dc;
            int32_t padding_0x0e0;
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
            int32_t padding_0x10c;
            int32_t padding_0x110;
            int32_t padding_0x114;
            int32_t padding_0x118;
        };
    };
    uint32_t map_object_count;
    uint32_t map_objects;
    struct Sarge sarge;
    union {
        uint8_t limit_levels[4];
        struct {
            uint8_t first_limit_level;
            uint8_t strike_count;
            uint8_t paradrop_count;
            uint8_t recon_count;
        };
    };
    uint32_t next_projectile_slot;
    union {
        uint32_t unknown_0x434;
        struct Projectile projectiles[20];
    };
    struct Projectile alternate_projectiles[20];
    union {
        uint32_t unknown_0x1974;
        uint32_t affiliation_flags[4];
    };
    uint32_t extra_sprite_type_counts_low;
    int32_t extra_sprite_type_counts_high;
    uint32_t player_stat;
    uint32_t active;
    union {
        uint32_t kills_first_victim;
        uint32_t kills_by_victim[4];
        struct {
            uint8_t unknown_0x1994[8];
            int8_t unknown_0x199c[8];
        };
    };
    union {
        uint32_t kills_first_attacker;
        uint32_t kills_by_attacker[4];
    };
    union {
        uint32_t unknown_0x19b4;
        uint32_t slot_pair_counts[4];
    };
    uint32_t first_stat_total;
    uint32_t second_stat_total;
    uint32_t trooper_kills;
    uint16_t reset_counter;
    uint16_t scenario_group_count;
    uint32_t scenario_groups;
    int32_t padding_0x19d8;
    int32_t padding_0x19dc;
    uint32_t current_entry_index;
    uint32_t sub_record_index;
    AM_METHODS(Army)
};
#define ARMY_SIZE 0x19e8
AM_STATIC_ASSERT(sizeof(struct Army) == ARMY_SIZE, "record stride of 0x41a160");
AM_FIELD_AT(struct Army, items_begin, 0x4);
AM_FIELD_AT(struct Army, items_end, 0x8);
AM_FIELD_AT(struct Army, vehicle_items, 0x54);
AM_FIELD_AT(struct Army, vehicles, 0x54);
AM_FIELD_AT(struct Army, sarge, 0x124);
AM_FIELD_AT(struct Army, first_limit_level, 0x42c);

struct Sprite;
struct ArmyItem {
    uint32_t object_id;
    union {
        int32_t position;
        struct {
            int16_t position_x;
            int16_t position_y;
        };
    };
    union {
        int32_t direction_storage;
        int16_t direction;
    };
    union {
        uint32_t cell;
        struct {
            uint16_t damage_position_x;
            uint16_t damage_position_y;
        };
    };
    union {
        int32_t sprite_point;
        struct {
            int16_t damage;
            uint8_t damage_type;
        };
    };
    union {
        int32_t padding_0x014;
        uint16_t unused_014;
    };
    int32_t padding_0x018;
    union {
        struct {
            uint16_t hit_points;
            int16_t max_hit_points;
        };
        uint32_t obj_e4_ptr;
    };
    union {
        int32_t padding_0x020;
        struct Weapon *fire_weapon;
    };
    union {
        int32_t padding_0x024;
        struct {
            uint8_t unknown_0x024;
            uint8_t fire_range;
            uint8_t padding_0x026;
            uint8_t padding_0x027;
        };
    };
    union {
        int32_t padding_0x028;
        int16_t unknown_0x028;
    };
    int32_t link_object;
    int32_t padding_0x030;
    union {
        struct {
            int32_t time_ms;
            int32_t second_fire_time;
            int32_t third_fire_time;
            int32_t fourth_fire_time;
            uint32_t sighted_before;
        };
        int32_t fire_time_by_army[5];
    };
    union {
        struct {
            int32_t padding_0x048;
            int32_t padding_0x04c;
            int32_t padding_0x050;
            int32_t padding_0x054;
            uint32_t script_item_number;
        };
        int32_t fire_position_by_army[5];
    };
    union {
        int32_t padding_0x05c;
        const char *unit_name;
    };
    int32_t padding_0x060;
    int32_t padding_0x064;
    uint32_t trooper_count;
    union {
        struct {
            uint16_t allocated;
            int16_t identity_word;
        };
        int32_t lead_trooper_index;
    };
    union {
        uint32_t deployment_state;
        uint16_t deployment_state_word;
    };
    uint32_t order_type;
    int32_t travel_target_mode;
    uint32_t target_mode_at_cell;
    uint8_t is_paratrooper;
    uint8_t padding_0x081;
    uint8_t padding_0x082;
    uint8_t padding_0x083;
    uint32_t slot_number;
    uint8_t pending_count;
    uint8_t padding_0x089;
#pragma pack(push, 1)
    union {
        struct {
            int16_t deploy_position_x;
            int16_t deploy_position_y;
        };
        uint32_t deploy_position;
    };
#pragma pack(pop)
    uint16_t deploy_angle;
    union {
        uint32_t order_target_address;
        struct ObjectHeader *order_target_object;
    };
    union {
        uint32_t order_target_position;
        struct ArmyItem *parent_unit;
    };
    uint32_t order_target_cell;
    union {
        struct Sprite *sprite;
        uint32_t at_order_cell;
    };
    int32_t idle_order;
    uint32_t event_argument;
    int32_t event_id;
    union {
        uint32_t follow_target;
        struct Vehicle *vehicle;
    };
    uint32_t source_item_id;
    struct Trooper *troopers[10];
    int32_t last_trooper_index;
    union {
        uint32_t trooper_count_override;
        struct PathFollower *path_object;
    };
    union {
        uint32_t target_address;
        struct ObjectHeader *target_object;
    };
    uint32_t deploy_time_ms;
    uint32_t path_target_position;
    union {
        struct PathFollower path;
        struct {
            int32_t order_idle_storage;
            int32_t travel_mode_storage;
            int32_t arrival_mode_storage;
            uint32_t follow_update_arg;
            int32_t order_event_arg;
            int32_t order_event_id;
            int32_t order_reset_word;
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
            int32_t order_frame;
            int32_t padding_0x160;
            int32_t padding_0x164;
            int32_t padding_0x168;
            int32_t padding_0x16c;
            int32_t padding_0x170;
            int32_t padding_0x174;
            int32_t padding_0x178;
            int32_t padding_0x17c;
            int32_t padding_0x180;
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
            int32_t padding_0x1fc;
            int32_t padding_0x200;
            int32_t padding_0x204;
            int32_t padding_0x208;
            int32_t padding_0x20c;
            int32_t padding_0x210;
            int32_t padding_0x214;
            int32_t padding_0x218;
            int32_t padding_0x21c;
            int32_t padding_0x220;
            int32_t padding_0x224;
            int32_t padding_0x228;
            int32_t padding_0x22c;
            int32_t padding_0x230;
            int32_t padding_0x234;
            int32_t padding_0x238;
            int32_t padding_0x23c;
            int32_t padding_0x240;
            int32_t padding_0x244;
            int32_t padding_0x248;
            int32_t padding_0x24c;
            int32_t padding_0x250;
            int32_t padding_0x254;
            int32_t padding_0x258;
            int32_t padding_0x25c;
            int32_t padding_0x260;
            int32_t padding_0x264;
            int32_t padding_0x268;
            int32_t sarge_pending_alias;
            int32_t padding_0x270;
            int32_t padding_0x274;
            int32_t padding_0x278;
            int32_t padding_0x27c;
            int32_t padding_0x280;
            int32_t padding_0x284;
            int32_t padding_0x288;
            int32_t padding_0x28c;
            int32_t padding_0x290;
            int32_t padding_0x294;
            int32_t padding_0x298;
            int32_t padding_0x29c;
            int32_t padding_0x2a0;
            int32_t padding_0x2a4;
            int32_t padding_0x2a8;
            int32_t padding_0x2ac;
            uint32_t announced_target;
        };
    };
    uint8_t alert;
    uint8_t arrival_pending;
    uint8_t stored_position[4];
    uint8_t deployed;
    uint8_t padding_0x2bb;
    int32_t waypoint_deadline_ms;
    int32_t path_order_frame;
    AM_METHODS(ArmyItem)
};
AM_STATIC_ASSERT(sizeof(struct ArmyItem) == 0x2c4, "vector item stride (loops: + 0x2c4)");
AM_FIELD_AT(struct ArmyItem, allocated, 0x6c);
AM_FIELD_AT(struct ArmyItem, at_order_cell, 0x9c);
AM_FIELD_AT(struct ArmyItem, path, 0xf0);
AM_FIELD_AT(struct ArmyItem, vehicle, 0xac);
AM_FIELD_AT(struct ArmyItem, troopers, 0xb4);
AM_FIELD_AT(struct ArmyItem, last_trooper_index, 0xdc);

#define ARMY_COUNT 4

#define g_armies (&(*(struct Army *)am_addr_0x4f7820))
struct Army * AM_FASTCALL Army_Get(int32_t index);

#define OBJID_ARMY_SHIFT        26
#define OBJID_ARMY_MASK         7
#define OBJID_ARMY_MASK_U       7u
#define OBJID_ARMY_BITS         0x1c000000
#define OBJID_ARMY_BITS_U       0x1c000000u
#define OBJID_ARMY_CLEAR        0xe3ffffff
#define OBJID_TYPE_SHIFT        22
#define OBJID_TYPE_MASK         0xf
#define OBJID_TYPE_MASK_U       0xfu
#define OBJID_TYPE_BITS         0x3c00000
#define OBJID_SUBTYPE_SHIFT     16
#define OBJID_SUBTYPE_MASK      0x3f
#define OBJID_SUBTYPE_MASK_U    0x3fu
#define OBJID_SUBTYPE_BITS      0x3f0000

#define OBJID_ARMY_PLUS1(id)    (((id) >> OBJID_ARMY_SHIFT) & OBJID_ARMY_MASK)
#define OBJID_TYPE(id)          (((id) >> OBJID_TYPE_SHIFT) & OBJID_TYPE_MASK)
#define OBJID_SUBTYPE(id)       (((id) >> OBJID_SUBTYPE_SHIFT) & OBJID_SUBTYPE_MASK)

#define OBJ_TYPE_NULL_ITEM           1
#define OBJ_TYPE_UNIT                2
#define OBJ_TYPE_VEHICLE             3
#define OBJ_TYPE_4                   4
#define OBJ_TYPE_TROOPER             5
#define OBJ_TYPE_SARGE               6
#define OBJ_TYPE_7                   7
#define OBJ_TYPE_8                   8
#define OBJ_TYPE_9                   9
#define OBJ_TYPE_10                  10

#define VEHICLE_JEEP                 2
#define VEHICLE_TANK                 3
#define VEHICLE_HALFTRACK            4
#define VEHICLE_CONVOY               5

#define WEAPON_LIGHT_MACHINE_GUN     1
#define WEAPON_GRENADE               2
#define WEAPON_FLAME_THROWER         3
#define WEAPON_BAZOOKA               4
#define WEAPON_MORTAR                5
#define WEAPON_LARGE_CANNON          6
#define WEAPON_MEDIUM_MACHINE_GUN    7
#define WEAPON_HEAVY_MACHINE_GUN     8
#define WEAPON_RIFLE                 9
#define WEAPON_AUTO_RIFLE            10
#define WEAPON_MINE                  11
#define WEAPON_EXPLOSIVE             12
#define WEAPON_DETONATOR             13
#define WEAPON_LURE                  14
#define WEAPON_FLAG                  15
#define WEAPON_GREEN_FLAG            16
#define WEAPON_TAN_FLAG              17
#define WEAPON_BLUE_FLAG             18
#define WEAPON_GRAY_FLAG             19
#define WEAPON_MINE_SWEEPER          20
#define WEAPON_TOWER_RIFLE           21

#endif
