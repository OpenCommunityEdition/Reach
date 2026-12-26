#ifndef __SIMULATION_GAME_BIPEDS_H__
#define __SIMULATION_GAME_BIPEDS_H__
#pragma once

/* ---------- headers */

#include "omaha\game\aim_target.h"
#include "omaha\game\materials.h"
#include "omaha\items\equipment.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\damage_reporting.h"

/* ---------- constants */

enum e_simulation_biped_update_flag
{
    _simulation_biped_update_desired_weapon_set_bit = 38,
    _simulation_biped_update_control_bit = 45,
    _simulation_biped_update_laser_designation_bit = 49,
    _simulation_unit_update_map_editor_flags_bit = 50
};

enum e_simulation_throw_type
{
    _simulation_throw_type_grenade = 0,
    _simulation_throw_type_equipment,
    k_simulation_throw_type_count
};

enum e_simulation_biped_pickup_type
{
    _simulation_biped_pickup_type_weapon = 0,
    _simulation_biped_pickup_type_ammo,
    _simulation_biped_pickup_type_equipment,
    _simulation_biped_pickup_type_powerup,
    _simulation_biped_pickup_type_teleporter_blocked,
    k_simulation_biped_pickup_type_count
};

enum e_simulation_biped_pickup_item_request_type
{
    _simulation_biped_pickup_item_request_type_grenade = 0,
    _simulation_biped_pickup_item_request_type_equipment = 1,
    k_simulation_biped_pickup_item_request_type_last = _simulation_biped_pickup_item_request_type_equipment
};

enum e_unit_melee_prediction_type
{
    _unit_melee_prediction_local = 0,
    _unit_melee_prediction_client,
    _unit_melee_prediction_remote,
    k_unit_melee_prediction_type_count
};

/* ---------- definitions */

struct s_simulation_biped_laser_designation_event_data
{
    bool enable; // 0x0
};

struct s_unit_player_melee_damage_target
{
    s_unit_player_melee_damage_target(void);

    real_point3d impact_point; // 0x0
    vector3d impact_normal; // 0xC
    long structure_bsp_index; // 0x18
    long object_index; // 0x1C
    short breakable_surface_set_index; // 0x20
    short breakable_surface_index; // 0x22
    long instanced_geometry_instance_index; // 0x24
    long surface_index; // 0x28
    long object_material_index; // 0x2C
    c_global_material_type global_material_type; // 0x30
    float scale; // 0x34
    s_damage_reporting_info damage_reporting_info; // 0x38
};

struct s_simulation_biped_enter_vehicle_event_data
{
    long parent_seat_index; // 0x0
};

struct s_simulation_biped_exit_vehicle_event_data
{
    long parent_seat_index; // 0x0
    bool detach_on_exit; // 0x4
};

struct s_simulation_biped_board_vehicle_event_data
{
    long boarding_seat_index; // 0x0
};

struct s_simulation_biped_debug_teleport_event_data
{
    real_point3d position; // 0x0
};

struct s_simulation_biped_dodge_event_data
{
    long animation_name; // 0x0
    vector3d direction; // 0x4
};

struct s_simulation_biped_throw_initiate_event_data
{
    short throw_type; // 0x0
    long throw_type_index; // 0x4
};

struct s_simulation_biped_throw_release_event_data
{
    short throw_type; // 0x0
    long throw_type_index; // 0x4
    real_point3d aiming_origin; // 0x8
    vector3d aiming_vector; // 0x14
    c_aim_target_simulation_entity target; // 0x20
    vector3d target_lead_vector; // 0x34
};

struct s_simulation_biped_melee_initiate_event_data
{
    short player_melee_type; // 0x0
    short melee_prediction_type; // 0x2
    long weapon_definition_index; // 0x4
};

struct s_simulation_biped_melee_damage_event_data
{
    real_point3d impact_point; // 0x0
    vector3d impact_normal; // 0xC
    long damage_definition_index; // 0x18
    long clang_damage_definition_index; // 0x1C
    short breakable_surface_set_index; // 0x20
    short breakable_surface_index; // 0x22
    long instanced_geometry_instance_index; // 0x24
    long surface_index; // 0x28
    long global_material_index; // 0x2C
    long object_material_index; // 0x30
    float scale; // 0x34
    s_damage_reporting_info damage_reporting_info; // 0x38
    bool blocked_melee_attack; // 0x3A
    bool attacker_aiming_vector_in_target_space_valid; // 0x3B
    vector3d attacker_aiming_vector_in_target_space; // 0x3C
};

struct s_simulation_biped_assassinate_event_data
{
    long sync_action_name; // 0x0
    real_point3d sync_action_position; // 0x4
    vector3d sync_action_forward; // 0x10
    vector3d sync_action_up; // 0x1C
    s_simulation_biped_melee_damage_event_data melee_damage_event_data; // 0x28
};

struct s_simulation_biped_melee_clang_event_data
{
    long source_player_absolute_index; // 0x0
    long target_player_absolute_index; // 0x4
    long clang_effect_index; // 0x8
    real_point3d position; // 0xC
    vector3d forward; // 0x18
};

struct s_simulation_biped_pickup_event_data
{
    short pickup_type; // 0x0
    long definition_index; // 0x4
    short count; // 0x8
};

struct s_simulation_biped_pickup_item_request_event_data
{
    c_enum<e_simulation_biped_pickup_item_request_type, unsigned char, 0, k_simulation_biped_pickup_item_request_type_last> item_type; // 0x0
    char grenade_swap_type; // 0x1
};

struct s_simulation_biped_equipment_activation_event_data
{
    long equipment_definition_index; // 0x0
    c_enum<e_equipment_request_type, char, 0, k_equipment_request_type_count> request_type; // 0x4
    float equipment_energy; // 0x8
    bool activation; // 0xC
};

struct s_simulation_unit_zoom_event_data
{
    long zoom_level; // 0x0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_BIPEDS_H__

