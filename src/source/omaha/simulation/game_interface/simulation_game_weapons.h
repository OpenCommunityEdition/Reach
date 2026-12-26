#ifndef __SIMULATION_GAME_WEAPONS_H__
#define __SIMULATION_GAME_WEAPONS_H__
#pragma once

/* ---------- headers */

#include "omaha\game\aim_assist.h"
#include "omaha\game\aim_target.h"
#include "omaha\items\weapons.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\replication\replication_encoding.h"
#include "omaha\simulation\simulation_encoding.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum e_simulation_weapon_update_flag
{
    _simulation_weapon_update_first_bit = 19,
    _simulation_weapon_update_magazines_bit = 22,
};

enum
{
    _simulation_weapon_effect_type_primary = 0,
    _simulation_weapon_effect_type_secondary,
    k_simulation_weapon_effect_type_count
};

enum
{
    k_weapon_fire_random_seed_bits = 6,
    k_simulation_weapon_fire_maximum_projectile_count = 16
};

/* ---------- definitions */

struct s_first_projectile_validation_data
{
    real_point3d firing_position; // 0x0
    vector3d firing_direction; // 0xC
    vector3d aiming_vector; // 0x18
    bool aim_assisted; // 0x24
    vector3d projectile_direction; // 0x28
};

struct s_simulation_projectile_fire_predicted_impact_target
{
    e_simulation_node_space_encoding_type impact_encoding_type; // 0x0
    long impact_entity_index; // 0x4
    long impact_simulation_object_glue_index; // 0x8
};

struct s_simulation_projectile_fire_predicted_data
{
    long projectile_creation_id; // 0x0
    bool impact_data_valid; // 0x4
    real_point3d impact_position; // 0x8
    long impact_node_index; // 0x14
    long target_index; // 0x18
    bool conical_data_valid; // 0x1C
    unsigned long conical_random_seed; // 0x20
};

struct s_simulation_weapon_fire_event_data
{
    bool valid; // 0x0
    long unit_inventory_index; // 0x4
    long weapon_definition_index; // 0x8
    long barrel_index; // 0xC
    bool barrel_should_recover; // 0x10
    bool aiming_vector_valid; // 0x11
    vector3d aiming_vector; // 0x14
    bool generated_from_host_live_fire; // 0x20
    long predicted_impact_target_count; // 0x24
    s_simulation_projectile_fire_predicted_impact_target predicted_impact_targets[k_simulation_weapon_fire_maximum_projectile_count]; // 0x28
    long predicted_projectile_fire_data_count; // 0xE8
    s_simulation_projectile_fire_predicted_data predicted_projectile_fire_data[k_simulation_weapon_fire_maximum_projectile_count]; // 0xEC
    s_player_predicted_aim_assist predicted_aim_assist; // 0x32C
    s_aim_assist_targeting_result reconstructed_aim_assist; // 0x350
    c_aim_target_simulation_entity tracked_target; // 0x378
    float projectile_error; // 0x38C
    short unit_zoom_level; // 0x390
    unsigned long random_seed; // 0x394
    s_first_projectile_validation_data first_projectile_validation; // 0x398
};

struct s_simulation_action_projectile_fire_result
{
    bool valid; // 0x0
    long projectile_creation_id; // 0x4
    bool impact_data_valid; // 0x8
    long impact_object_index; // 0xC
    long impact_node_index; // 0x10
    real_point3d impact_position; // 0x14
    bool conical_data_valid; // 0x20
    unsigned char conical_random_seed; // 0x21
    s_first_projectile_validation_data first_projectile_validation; // 0x24
};

struct s_weapon_fire_event_sending_data
{
    s_simulation_weapon_fire_event_data event_data; // 0x0
    long reference_object_index; // 0x3CC
    long exclude_player_index; // 0x3D0
};

struct s_simulation_weapon_pickup_event_data
{
    s_unit_identified_weapon_set current_weapon_set; // 0x0
    e_weapon_addition_method weapon_addition_method; // 0x4
};

struct s_simulation_weapon_put_away_event_data
{
    short unit_weapon_set_index; // 0x0
    short unit_inventory_index; // 0x2
    long weapon_definition_index; // 0x4
};

struct s_simulation_weapon_drop_event_data
{
    short unit_weapon_set_index; // 0x0
    short unit_inventory_index; // 0x2
    long weapon_definition_index; // 0x4
};

struct s_simulation_weapon_tether_request_event_data
{
    long unit_inventory_index; // 0x0
    long weapon_definition_index; // 0x4
};

struct s_simulation_weapon_effect_event_data
{
    long effect_type; // 0x0
    real_point3d position; // 0x4
};

struct s_simulation_weapon_empty_click_event_data
{
    long unit_inventory_index; // 0x0
    long weapon_definition_index; // 0x4
    long barrel_index; // 0x8
};

struct s_simulation_weapon_reload_event_data
{
    bool interrupt; // 0x0
    bool reload_primary; // 0x1
    bool reload_secondary; // 0x2
    bool rounds_loaded_before_interruption; // 0x3
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_WEAPONS_H__

