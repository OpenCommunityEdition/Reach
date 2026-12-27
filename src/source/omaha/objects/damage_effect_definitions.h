#pragma once
#ifndef __DAMAGE_EFFECT_DEFINITIONS_H__
#define __DAMAGE_EFFECT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum e_damage_definition_flags
{
    _damage_causes_flaming_death_bit = 8,
    k_damage_definition_flag_count = 26,
};

enum e_damage_death_vocalization
{
    _damage_death_vocalization_default = 0,
    _damage_death_vocalization_1,
    _damage_death_vocalization_2,
    _damage_death_vocalization_3,
    _damage_death_vocalization_4,
    _damage_death_vocalization_5,
    _damage_death_vocalization_6,
    _damage_death_vocalization_7,
    _damage_death_vocalization_8,
    _damage_death_vocalization_9,
    _damage_death_vocalization_10,
    _damage_death_vocalization_11,
    k_damage_death_vocalization_count = 12,
};

enum e_damage_effect_definition_flags
{
    k_damage_effect_definition_flag_count = 3,
};

enum
{
    DAMAGE_EFFECT_DEFINITION_TAG = 'jpt!',
};

/* ---------- definitions */

struct s_damage_breaking_effect_definition
{
    float forward_velocity;
    float forward_radius;
    float forward_exponent;
    float outward_velocity;
    float outward_radius;
    float outward_exponent;
};

struct s_damage_definition_v1
{
    short side_effect;
    short category;
    unsigned long flags;
    float area_of_effect_core_radius;
    float damage_lower_bound;
    float damage_upper_bound_min;
    float damage_upper_bound_max;
    float area_of_effect_inner_cone_angle;
    float area_of_effect_outer_cone_angle;
    float active_camouflage_damage;
    float stun;
    float maximum_stun;
    float stun_time;
    float instantaneous_acceleration;
    float rider_direct_damage_scale;
    float rider_maximum_transfer_damage_scale;
    float rider_minimum_transfer_damage_scale;
    long general_damage;
    long specific_damage;
    long custom_response_label;
};

struct s_damage_definition
{
    short side_effect;
    short category;
    union
    {
        long death_vocalization;
        c_enum_no_init<e_damage_death_vocalization, long, 0, k_damage_death_vocalization_count> death_vocalization_enum;
    };
    c_flags_no_init<e_damage_definition_flags, unsigned long, k_damage_definition_flag_count, s_default_enum_string_resolver> flags;
    float area_of_effect_core_radius;
    float damage_lower_bound;
    float damage_upper_bound_min;
    float damage_upper_bound_max;
    unsigned char damage_falloff_function[0x14];
    float area_of_effect_inner_cone_angle;
    float area_of_effect_outer_cone_angle;
    float active_camouflage_damage;
    float stun;
    float maximum_stun;
    float stun_time;
    long damage_stun;
    float instantaneous_acceleration;
    float rider_direct_damage_scale;
    float rider_maximum_transfer_damage_scale;
    float rider_minimum_transfer_damage_scale;
    float soft_ping_pain_screen_scale;
    long general_damage;
    long specific_damage;
    s_tag_block custom_response_labels;
};

struct s_damage_effect_definition_v1
{
    float radius_min;
    float radius_max;
    float cutoff_scale;
    unsigned long flags;
    float ai_stun_radius;
    float ai_stun_min;
    float ai_stun_max;
    unsigned char pad_1C[0x88 - 0x1C];
    s_tag_reference sound;
    s_damage_breaking_effect_definition breaking_effect;
    s_damage_definition_v1 damage;
};

struct s_damage_effect_definition
{
    union
    {
        struct
        {
    unsigned char pad0[0x5C];
    float instantaneous_acceleration; // 0x5C
        };
        struct
        {
            float radius_min;
            float radius_max;
            float cutoff_scale;
            c_flags_no_init<e_damage_effect_definition_flags, unsigned long, k_damage_effect_definition_flag_count, s_default_enum_string_resolver> flags;
            s_damage_definition damage;
            float ai_stun_radius;
            float ai_stun_min;
            float ai_stun_max;
            float shake_radius;
            float emp_radius;
            float aoe_spike_radius;
            float aoe_spike_damage_bump;
            float shield_render_effects_scale;
            s_tag_reference damage_response;
            s_tag_reference old_melee_sound;
            s_tag_block damage_sounds;
            s_damage_breaking_effect_definition breaking_effect;
        };
    };
};

/* ---------- prototypes */

extern bool damage_effect_definition_postprocess(long tag_index, bool for_editor);
extern void handle_missing_damage_effect(
    unsigned long group_tag,
    char const * name,
    unsigned long parent_group_tag,
    unsigned long stream_name,
    char const * parent_name,
    long * tag_index);
extern bool damage_effect_conversion_func(
    unsigned long group_tag,
    struct s_tag_field const * old_fields,
    long old_element_count,
    long old_element_size,
    void * old_elements,
    struct s_tag_field const * new_fields,
    long new_element_count,
    long new_element_size,
    void * new_elements);

/* ---------- globals */

extern struct s_tag_reference_definition global_damage_response_definition_reference;
extern struct s_tag_reference_definition global_sound_reference;
extern struct s_tag_struct_definition scalar_function_named_struct;
extern struct s_string_list_definition global_periodic_functions_enum;
extern struct s_string_list_definition global_reverse_transition_functions_enum;

/* ---------- public code */

#endif // __DAMAGE_EFFECT_DEFINITIONS_H__

