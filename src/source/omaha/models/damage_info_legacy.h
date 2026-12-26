#pragma once
#ifndef __DAMAGE_INFO_LEGACY_H__
#define __DAMAGE_INFO_LEGACY_H__

#include "omaha\game\materials.h"
#include "omaha\tag_files\tag_groups.h"

struct s_damage_response_region_transition
{
    long region;
    short new_state;
    short runtime_region_index;
};

struct s_instantaneous_damage_response
{
    short response_type;
    short constraint_damage_type;
    long constraint_group_name;
    unsigned long flags;
    float damage_threshold;
    unsigned long body_threshold_flags;
    float body_damage_threshold;
    s_tag_reference generic_transition_effect;
    s_tag_reference specific_transition_effect;
    s_tag_reference damage_effect;
    s_damage_response_region_transition primary_region;
    s_damage_response_region_transition secondary_region;
    short destroy_instance_group;
    short custom_response_behavior;
    long custom_response_label;
    long effect_marker_name;
    long damage_effect_marker;
    float response_delay;
    s_tag_reference delay_effect;
    long delay_effect_marker_name;
    long ejecting_seat_label;
    float skip_fraction;
    long destroyed_child_object_marker_name;
    float total_damage_threshold;
};

struct s_global_damage_info_v1
{
    unsigned long flags;
    long global_indirect_material_name;
    float maximum_vitality;
    float body_system_shock;
    float friendly_damage_resistance;
    s_tag_reference localized_damage_effect;
    float area_damage_effect_threshold;
    s_tag_reference area_damage_effect;
    float body_damaged_threshold;
    s_tag_reference body_damaged_effect;
    s_tag_reference body_depleted_effect;
    float body_destroyed_threshold;
    s_tag_reference body_destroyed_effect;
    float maximum_shield_vitality;
    long global_shield_material_name;
    float minimum_stun_damage;
    float stun_time;
    float recharge_time;
    float shield_damaged_threshold;
    s_tag_reference shield_damaged_effect;
    s_tag_reference shield_depleted_effect;
    s_tag_reference shield_recharging_effect;
    s_tag_block damage_sections;
    s_tag_block nodes;
    c_global_material_type runtime_shield_material_type;
    c_global_material_type runtime_indirect_material_type;
    float runtime_shield_recharge_velocity;
};

struct s_damage_body_parameters
{
    float maximum_vitality;
    float minimum_stun_damage;
    float stun_time;
    float recharge_time;
    float recharge_fraction;
};

struct s_damage_shield_parameters
{
    float maximum_vitality;
    long global_material_name;
    float minimum_stun_damage;
    float stun_time;
    float recharge_time;
    float overcharge_fraction;
    float overcharge_time;
    float damaged_threshold;
    s_tag_reference damaged_effect;
    s_tag_reference depleted_effect;
    s_tag_reference recharging_effect;
};

struct s_global_damage_info
{
    unsigned long flags;
    long global_indirect_material_name;
    short indirect_damage_section;
    unsigned char reserved_section[6];
    unsigned char collision_damage_reporting_type;
    unsigned char response_damage_reporting_type;
    unsigned char reserved_reporting[22];
    s_damage_body_parameters body;
    unsigned char reserved_body[64];
    s_damage_shield_parameters shield;
    s_tag_block damage_sections;
    s_tag_block nodes;
    c_global_material_type runtime_shield_material_type;
    c_global_material_type runtime_indirect_material_type;
    float runtime_shield_recharge_velocity;
    float runtime_overcharge_velocity;
    float runtime_health_recharge_velocity;
    s_tag_block damage_seats;
    s_tag_block damage_constraints;
};

extern void reassign_tag_block_and_memory(s_tag_block * destination, s_tag_block * source);

#endif // __DAMAGE_INFO_LEGACY_H__
