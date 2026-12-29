#pragma once
#ifndef __MULTIPLAYER_DEFINITIONS_H__
#define __MULTIPLAYER_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    MULTIPLAYER_GLOBALS_DEFINITION_TAG = 'mulg',
};

enum
{
    k_vehicle_spawn_influencer_maximum_count = 18,
    k_equipment_spawn_influencer_maximum_count = 18,
    k_projectile_spawn_influencer_maximum_count = 32,
};

/* ---------- definitions */

struct s_player_spawn_influence
{
    float full_weight_radius; // 0x0
    float falloff_radius; // 0x4
    s_tag_block falloff_function; // 0x8
    float upper_height; // 0x14
    float lower_height; // 0x18
    float weight; // 0x1C
};

struct s_weapon_spawn_influence
{
    s_tag_reference weapon; // 0x0
    float full_weight_range; // 0x10
    float falloff_range; // 0x14
    float falloff_cone_radius; // 0x18
    float weight; // 0x1C
};

struct s_vehicle_spawn_influence
{
    s_tag_reference vehicle; // 0x0
    float pill_radius; // 0x10
    float lead_time_seconds; // 0x14
    float minimum_velocity; // 0x18
    float weight; // 0x1C
};

struct s_projectile_spawn_influence
{
    s_tag_reference projectile; // 0x0
    float lead_time_seconds; // 0x10
    float collision_cylinder_radius; // 0x14
    float weight; // 0x18
};

struct s_equipment_spawn_influence
{
    s_tag_reference equipment; // 0x0
    float weight; // 0x10
};

struct s_multiplayer_constants
{
    s_player_spawn_influence enemy_forbid; // 0x0
    s_player_spawn_influence enemy_bias; // 0x20
    s_player_spawn_influence ally_bias; // 0x40
    s_player_spawn_influence selected_ally_bias; // 0x60
    s_player_spawn_influence fire_team_leader_bias; // 0x80
    s_player_spawn_influence dead_teammate_bias; // 0xA0
    float dead_teammate_influence_duration_seconds; // 0xC0
    s_tag_block weapon_influencers; // 0xC4
    s_tag_block vehicle_influencers; // 0xD0
    s_tag_block projectile_influencers; // 0xDC
    s_tag_block equipment_influencers; // 0xE8
    float maximum_random_spawn_bias; // 0xF4
    float teleporter_recharge_time_seconds; // 0xF8
    s_tag_reference sandbox_effect; // 0xFC
    long blocked_teleporter_string; // 0x10C
    long respawn_strings[16]; // 0x110
};

struct s_multiplayer_universal_globals_definition
{
    union
    {
    unsigned char m_pad[0x2c];
        struct
        {
            s_tag_reference random_player_names; // 0x00
            s_tag_reference team_names; // 0x10
            s_tag_block team_colors; // 0x20
        };
    };
    s_tag_reference multiplayer_text;
    union
    {
    unsigned char m_pad2[0x20];
        struct
        {
            unsigned char m_pad3C[0x10];
            s_tag_reference sandbox_object_properties_values;
        };
    };
};

struct s_multiplayer_runtime_globals_definition
{
    s_tag_reference editor_biped_reference; // 0x0
    s_tag_reference editor_helper_reference; // 0x10
    s_tag_reference flag_reference; // 0x20
    s_tag_reference ball_reference; // 0x30
    s_tag_reference bomb_reference; // 0x40
    s_tag_reference influence_area_reference; // 0x50
    union
    {
    unsigned char pad_060[0xBC - 0x60];
        struct
        {
            unsigned char pad_before_sounds[0x88 - 0x60];
            s_tag_reference megalo_sounds; // 0x88
            s_tag_reference communication_sounds; // 0x98
            unsigned char pad_0A8[0xBC - 0xA8];
        };
    };
    s_tag_block multiplayer_constants; // 0xBC
    s_tag_block state_responses; // 0xC8
    union
    {
    unsigned char pad_0D4[0x104 - 0xD4];
        struct
        {
            unsigned char pad_0D4_to_0F4[0xF4 - 0xD4];
            s_tag_reference default_boundary_shader; // 0xF4
        };
    };
    s_tag_reference multiplayer_intro_message[5]; // 0x104, by e_game_engine_type
    unsigned char pad_154[0x1B4 - 0x154];
    s_tag_reference coop_spawning_globals; // 0x1B4
    s_tag_reference megalo_string_id_table; // 0x1C4
};

struct s_multiplayer_globals_definition
{
    s_tag_block universal;
    s_tag_block runtime;
};

/* ---------- prototypes */

extern s_multiplayer_runtime_globals_definition * scenario_multiplayer_globals_try_and_get_runtime_data(void);
extern void multiplayer_globals_clean_for_mainmenu(s_multiplayer_globals_definition * multiplayer_globals);

extern s_multiplayer_universal_globals_definition * multiplayer_globals_try_and_get_universal_data(s_multiplayer_globals_definition const * multiplayer_globals);

/* ---------- globals */

/* ---------- public code */

inline s_multiplayer_runtime_globals_definition * multiplayer_globals_try_and_get_runtime_data(s_multiplayer_globals_definition const * multiplayer_globals)
{
    return multiplayer_globals != NULL && multiplayer_globals->runtime.count > 0
        ? static_cast<s_multiplayer_runtime_globals_definition *>(tag_block_get_element_with_size(&multiplayer_globals->runtime, 0, sizeof(s_multiplayer_runtime_globals_definition)))
        : NULL;
}

#endif // __MULTIPLAYER_DEFINITIONS_H__

