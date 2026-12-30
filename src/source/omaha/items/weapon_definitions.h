#pragma once
#ifndef __WEAPON_DEFINITIONS_H__
#define __WEAPON_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\objects\damage_reporting.h"
#include "omaha\tag_files\tag_groups.h"

#include "omaha\items\item_definitions.h"

/* ---------- constants */

/* ---------- definitions */

enum e_weapon_definition_flags
{
    _weapon_does_not_count_toward_maximum = 4,
    k_weapon_definition_flag_count = 32
};

enum e_weapon_definition_secondary_flags
{
    _weapon_is_equipment_special_weapon = 4,
    k_weapon_definition_secondary_flag_count = 11
};

enum e_weapon_barrel_definition_flags
{
    _weapon_barrel_firing_effect_flag_17 = 17,
    k_weapon_barrel_definition_flag_count = 18
};

enum e_player_character_type;
struct s_tag_field;

struct weapon_first_person_interface_definition
{
    s_tag_reference model;
    s_tag_reference animations;
};

struct melee_damage_parameters
{
    float pyramid_yaw;
    float pyramid_pitch;
    float pyramid_depth;
    float maximum_lunge_range;
    float lunge_explosive_depth;
    float lunge_explosive_fraction;
    s_tag_reference damage;
    s_tag_reference response;
    s_tag_reference lunge_damage;
    s_tag_reference lunge_response;
    s_tag_reference empty_damage;
    s_tag_reference empty_response;
    s_tag_reference clang_damage;
    s_tag_reference clang_response;
    s_tag_reference clang_weapon_damage;
    s_tag_reference clang_weapon_response;
    s_tag_reference explosive_damage;
};

struct weapon_ammunition_object_v1
{
    short rounds;
    unsigned char pad_02[10];
    s_tag_reference equipment;
};

struct weapon_ammunition_object
{
    short rounds;
    short pad_02;
    s_tag_reference equipment;
};

struct s_weapon_magazine_reserved
{
    long reserved[6];
};

struct weapon_magazine_v1
{
    unsigned long flags;
    short rounds_recharged;
    short rounds_total_initial;
    short rounds_total_maximum;
    short rounds_loaded_maximum;
    unsigned char pad_0C[8];
    short rounds_reloaded;
    short pad_16;
    float chamber_time;
    s_weapon_magazine_reserved reserved;
    s_tag_reference reloading_effect;
    s_tag_reference chambering_effect;
    unsigned char pad_54[12];
    s_tag_block magazines;
};

struct weapon_magazine
{
    unsigned long flags;
    short rounds_recharged;
    short rounds_total_initial;
    short rounds_total_maximum;
    short rounds_loaded_maximum;
    short rounds_inventory_maximum;
    short pad_0E;
    float reload_dialogue_time;
    short rounds_reloaded;
    short pad_16;
    float chamber_time;
    s_weapon_magazine_reserved reserved;
    s_tag_reference reloading_effect;
    s_tag_reference reloading_damage;
    s_tag_reference chambering_effect;
    s_tag_reference chambering_damage;
    s_tag_block magazines;
};

struct barrel_firing_effect_v1
{
    short shot_count_lower;
    short shot_count_upper;
    unsigned char pad_04[32];
    s_tag_reference effects[3];
    s_tag_reference damage[3];
};

struct barrel_firing_effect
{
    short shot_count_lower;
    short shot_count_upper;
    s_tag_reference effects[4];
    s_tag_reference damage[4];
    s_tag_reference rider_damage[4];
};

struct weapon_barrel_definition_v1
{
    c_flags_no_init<e_weapon_barrel_definition_flags, unsigned long, k_weapon_barrel_definition_flag_count, s_default_enum_string_resolver> flags;
    float rounds_per_second_min;
    float rounds_per_second_max;
    float acceleration_time;
    float deceleration_time;
    float blurred_rate_of_fire;
    short shots_per_fire_min;
    short shots_per_fire_max;
    float fire_recovery_time;
    float soft_recovery_fraction;
    short magazine;
    short rounds_per_shot;
    short minimum_rounds_loaded;
    short rounds_between_tracers;
    long barrel_marker_name;
    short pad_30;
    short firing_noise;
    unsigned char pad_34[8];
    float error_acceleration_time;
    float error_deceleration_time;
    float damage_error_min;
    float damage_error_max;
    float dual_error_acceleration_time;
    float dual_error_deceleration_time;
    unsigned char dual_error_pad[8];
    float dual_minimum_error;
    float dual_error_min;
    float dual_error_max;
    float dual_damage_scale;
    unsigned char pad_6C[20];
    short distribution_function;
    short projectiles_per_shot;
    float distribution_angle;
    unsigned char pad_88[4];
    float minimum_error;
    float error_angle_min;
    float error_angle_max;
    float first_person_offset[3];
    unsigned char damage_reporting_type;
    unsigned char reporting_pad[3];
    s_tag_reference projectile;
    s_tag_reference damage_effect;
    float ejection_port_recovery_time;
    float illumination_recovery_time;
    unsigned char pad_D0[12];
    float heat_per_round;
    float age_per_round;
    unsigned char pad_E4[4];
    float overload_time;
    unsigned char pad_EC[8];
    float angle_change_per_shot[2];
    float angle_acceleration_time;
    float angle_deceleration_time;
    short angle_change_function;
    short angle_change_pad;
    unsigned char recoil_pad[8];
    short prediction_type;
    short prediction_pad;
    unsigned char firing_effects_pad[24];
    s_tag_block firing_effects;
};

struct weapon_barrel_definition_v2
{
    c_flags_no_init<e_weapon_barrel_definition_flags, unsigned long, k_weapon_barrel_definition_flag_count, s_default_enum_string_resolver> flags;
    float rounds_per_second_min;
    float rounds_per_second_max;
    float acceleration_time;
    float deceleration_time;
    float blurred_rate_of_fire;
    short shots_per_fire_min;
    short shots_per_fire_max;
    float fire_recovery_time;
    float soft_recovery_fraction;
    short magazine;
    short rounds_per_shot;
    short minimum_rounds_loaded;
    short rounds_between_tracers;
    long barrel_marker_name;
    short prediction_type;
    short firing_noise;
    float error_acceleration_time;
    float error_deceleration_time;
    float damage_error_min;
    float damage_error_max;
    float dual_error_acceleration_time;
    float dual_error_deceleration_time;
    unsigned char dual_error_pad[8];
    float dual_minimum_error;
    float dual_error_min;
    float dual_error_max;
    float dual_damage_scale;
    short distribution_function;
    short projectiles_per_shot;
    float distribution_angle;
    float minimum_error;
    float error_angle_min;
    float error_angle_max;
    float first_person_offset[3];
    unsigned char damage_reporting_type;
    unsigned char reporting_pad[3];
    s_tag_reference projectile;
    s_tag_reference damage_effect;
    float ejection_port_recovery_time;
    float illumination_recovery_time;
    float heat_per_round;
    float age_per_round;
    float overload_time;
    float angle_change_per_shot[2];
    float angle_acceleration_time;
    float angle_deceleration_time;
    short angle_change_function;
    short angle_change_pad;
    unsigned char recoil_pad[8];
    unsigned char firing_effects_pad[24];
    s_tag_block firing_effects;
};

struct weapon_barrel_definition
{
    c_flags_no_init<e_weapon_barrel_definition_flags, unsigned long, k_weapon_barrel_definition_flag_count, s_default_enum_string_resolver> flags;
    float rounds_per_second_min;
    float rounds_per_second_max;
    long acceleration_function;
    float acceleration_time;
    long deceleration_function;
    float deceleration_time;
    float spin_scale;
    float blurred_rate_of_fire;
    short shots_per_fire_min;
    short shots_per_fire_max;
    float fire_recovery_time;
    float soft_recovery_fraction;
    float melee_fire_recovery_time;
    float melee_soft_recovery_fraction;
    short magazine;
    short rounds_per_shot;
    short minimum_rounds_loaded;
    short rounds_between_tracers;
    long barrel_marker_name;
    short firing_noise;
    short prediction_type;
    float event_synchronized_projectiles;
    float max_event_error;
    float error_deceleration_time;
    float damage_error_min;
    float damage_error_max;
    float min_error_pitch_rate;
    float full_error_pitch_rate;
    float pitch_error_power;
    short distribution_function;
    short projectiles_per_shot;
    float distribution_angle;
    float minimum_error;
    float error_angle_min;
    float error_angle_max;
    unsigned char accuracy_penalties[120];
    s_tag_block first_person_offset;
    c_enum_no_init<e_damage_reporting_type, unsigned char, 0, k_damage_reporting_type_count, s_default_enum_string_resolver> damage_reporting_type;
    unsigned char reporting_pad[3];
    s_tag_reference projectile;
    s_tag_reference secondary_projectile;
    s_tag_reference damage_effect;
    s_tag_reference crate_projectile;
    float crate_speed;
    float ejection_port_recovery_time;
    float illumination_recovery_time;
    float heat_per_round;
    long heat_function;
    float age_per_round;
    float campaign_age_per_round;
    float overload_time;
    float illumination_recovery_rate;
    float ejection_port_recovery_rate;
    float acceleration_rate;
    float deceleration_rate;
    float error_deceleration_rate;
    s_tag_block firing_effects;
};

struct s_weapon_definition_fields
{
    unsigned char pad_000[0x234];
    c_flags_no_init<e_weapon_definition_flags, unsigned long, k_weapon_definition_flag_count, s_default_enum_string_resolver> flags;
    c_flags_no_init<e_weapon_definition_secondary_flags, unsigned long, k_weapon_definition_secondary_flag_count, s_default_enum_string_resolver> secondary_flags;
    union
    {
    unsigned char pad_23C[660 - 572];
        struct
        {
            unsigned char pad_23C_to_270[0x270 - 0x23C];
            float overcharge_age_threshold; // 0x270
        };
    };
    float heat_warning_threshold;
    unsigned char pad_298[766 - 664];
    short magnification_levels;
    float magnification_range[2];
    float autoaim_angle;
    float autoaim_range;
    float autoaim_falloff;
    float autoaim_near_falloff;
    float magnetism_angle;
    unsigned char pad_31C[848 - 796];
    float arcing_firing_min;
    float arcing_firing_max;
    float arcing_fraction_min;
    float arcing_fraction_max;
    unsigned char pad_360[880 - 864];
    float power_on_time;
    float power_off_time;
    unsigned char pad_378[984 - 888];
    float active_camo_ding;
    long handle_node;
};

struct weapon_definition
{
    union
    {
        s_item_definition_fields item;
        s_weapon_definition_fields weapon;
    unsigned char pad_000[0x3E0];
    };
    long weapon_class; // 0x3E0
    long weapon_name;
    short weapon_type;
    short pad_3EA;
    s_tag_reference shared_interface;
    s_tag_block first_person;
    s_tag_reference chud_interface;
    s_tag_reference alternate_chud_interface;
    s_tag_block predicted_resources;
    s_tag_block magazines;
    s_tag_block triggers;
    s_tag_block barrels;
    float power_on_velocity;
    float power_off_velocity;
    unsigned char pad_460[1280 - 1120];
};

/* ---------- prototypes */

extern char * format_weapon_barrel_first_person_offset(long tag_index, __int64 offset, s_tag_block * block, long element_index, char * buffer, long buffer_size);
extern char * format_melee_damage_class_block(long tag_index, __int64 offset, s_tag_block * block, long melee_damage_class_index, char * buffer, long buffer_size);
extern char * format_trigger_definition(long tag_index, __int64 offset, s_tag_block * block, long trigger_index, char * buffer, long buffer_size);
extern char * format_barrel_definition(long tag_index, __int64 offset, s_tag_block * block, long barrel_index, char * buffer, long buffer_size);
extern char * format_magazine(long tag_index, __int64 offset, s_tag_block * block, long magazine_index, char * buffer, long buffer_size);
extern bool melee_damage_parameters_postprocess(long tag_index, void * element, bool for_editor);
extern bool weapon_tag_postprocess(long tag_index, bool for_editor);
extern bool weapon_postprocess(long tag_index, weapon_definition * definition, bool for_editor);
extern float weapon_definition_get_damage_potential(long tag_index, float * rounds_per_second);
extern bool weapon_definition_fires_fully_networked_projectiles(long tag_index, long barrel_index);
extern weapon_first_person_interface_definition const * weapon_definition_get_first_person_interface_by_character(
    weapon_definition const * definition, e_player_character_type character_type);
extern bool weapon_ammunition_object_conversion_func(
    unsigned long struct_tag, s_tag_field const * old_fields, long old_count, long old_size, void * old_elements,
    s_tag_field const * new_fields, long new_count, long new_size, void * new_elements);
extern bool weapon_magazine_conversion_func(
    unsigned long struct_tag, s_tag_field const * old_fields, long old_count, long old_size, void * old_elements,
    s_tag_field const * new_fields, long new_count, long new_size, void * new_elements);
extern bool barrel_firing_effect_conversion_func(
    unsigned long struct_tag, s_tag_field const * old_fields, long old_count, long old_size, void * old_elements,
    s_tag_field const * new_fields, long new_count, long new_size, void * new_elements);
extern bool weapon_barrel_definition_conversion_func_v1(
    unsigned long struct_tag, s_tag_field const * old_fields, long old_count, long old_size, void * old_elements,
    s_tag_field const * new_fields, long new_count, long new_size, void * new_elements);
extern bool weapon_barrel_definition_conversion_func_v2(
    unsigned long struct_tag, s_tag_field const * old_fields, long old_count, long old_size, void * old_elements,
    s_tag_field const * new_fields, long new_count, long new_size, void * new_elements);

/* ---------- globals */

extern struct s_string_list_definition global_weapon_function_string_list;
extern struct s_tag_reference_definition global_weapon_reference;
extern struct s_tag_block_definition weapon_block;
extern struct s_tag_group weapon_group;

/* ---------- public code */

#endif // __WEAPON_DEFINITIONS_H__

