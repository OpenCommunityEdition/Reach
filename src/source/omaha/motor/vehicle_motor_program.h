#pragma once
#ifndef __VEHICLE_MOTOR_PROGRAM_H__
#define __VEHICLE_MOTOR_PROGRAM_H__

/* ---------- headers */

#include "omaha\animations\animation_constants.h"
#include "omaha\game\materials.h"
#include "omaha\math\real_math.h"
#include "omaha\motor\motor_programs.h"
#include "omaha\motor\motor_request.h"
#include "omaha\motor\motor_system.h"
#include "omaha\objects\damage.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\havok_utilities.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

enum e_vehicle_motor_program_task_types
{
    _motor_task_melee = 19,
    _motor_task_vehicle_flip = 26,
    _motor_task_vehicle_animated_trick = 27,
    _motor_task_unit_enter = 28,
    _motor_task_weapon_animation = 29,
    _motor_task_unit_exit = 34,
    _motor_task_ping = 35,
    _motor_task_vehicle_animation = 37,
    _motor_task_vehicle_surge = 46,
    _motor_task_unit_phase = 47,
};

enum e_vehicle_motor_action_types
{
    _vehicle_action_none = -1,
};

enum e_vehicle_motor_unit_flags
{
    _unit_flag_actively_controlled_bit = 1,
};

enum e_vehicle_motor_unit_control_flags
{
    _unit_control_vehicle_surge_bit = 19,
};

enum e_vehicle_motor_flags
{
    _vehicle_flipping_bit = 6,
};

enum e_vehicle_flip_direction
{
    _vehicle_flip_direction_none = 0,
    _vehicle_flip_direction_right = 1,
    _vehicle_flip_direction_left = 2,
    _vehicle_flip_direction_forward = 3,
    _vehicle_flip_direction_backward = 4,
};

enum e_unit_weapon_config
{
    _unit_weapon_config_default = 0,
};

typedef c_flags<e_animation_state_change_flags, unsigned short, k_number_of_animation_state_change_flags, s_default_enum_string_resolver> t_animation_state_change_flags;
typedef c_flags<e_animation_playback_flags, unsigned long, k_number_of_animation_playback_flags, s_default_enum_string_resolver> t_animation_playback_flags;

/* ---------- definitions */

struct s_vehicle_suspension_cache
{
    plane3d ground_plane;
};

struct s_vehicle_suspension_state
{
    s_vehicle_suspension_cache cache; // 0x00
    float compression;                // 0x10
};

enum e_friction_point_definition_flags
{
    _friction_point_definition_destroy_bit = 5,
    k_friction_point_definition_flag_count = 7,
};

struct s_friction_point_definition_layout
{
    unsigned char pad00[0x04];
    c_flags_no_init<e_friction_point_definition_flags, unsigned long, k_friction_point_definition_flag_count, s_default_enum_string_resolver> flags; // 0x04
    unsigned char pad08[0x2A - 0x08];
    short destroyed_state;               // 0x2A
    long destroyed_region_name;          // 0x2C
    long destroyed_runtime_region_index; // 0x30
};

struct s_vehicle_globals_player_layout
{
    unsigned char pad00[0x50];
    float terminal_velocity;     // 0x50
    unsigned char pad54[0x60 - 0x54];
    long falling_damage_effect;  // 0x60
    unsigned char pad64[0xC4 - 0x64];
};

struct s_vehicle_game_globals_layout
{
    unsigned char pad000[0x1B4];
    s_tag_block player_information; // 0x1B4
};

struct s_vehicle_motor_physics_anti_gravity_point_layout
{
    unsigned char pad00[0x40];
    bool is_in_contact;            // 0x40
    unsigned char pad41[0x64 - 0x41];
    float antigrav_height_fraction; // 0x64
};

struct s_friction_vehicle_physics_point_datum
{
    unsigned char pad00[0xD4];
    c_global_material_type material_type; // 0xD4
    unsigned char padD6[0xD8 - 0xD6];
    bool on_ground;                       // 0xD8
    unsigned char padD9[0xDC - 0xD9];
};

struct s_havok_vehicle_physics_instance
{
    unsigned char pad000[0x0C4];
    s_vehicle_motor_physics_anti_gravity_point_layout anti_gravity_points[16]; // 0x0C4
    s_friction_vehicle_physics_point_datum friction_points[16];                // 0x744
};

struct s_vehicle_motor_physics_definition_layout
{
    unsigned char pad00[0x34];
    long suspension_point_count;   // 0x34
    long anti_gravity_point_count; // 0x38
    unsigned char pad3C[0x44 - 0x3C];
    union
    {
        long friction_point_count;        // 0x44
        s_tag_block friction_points_block; // 0x44
    };
};

enum e_vehicle_definition_flags
{
    _vehicle_definition_pop_wheelies_bit = 11,
    k_vehicle_definition_flag_count = 13,
};

struct s_vehicle_motor_definition_layout
{
    unsigned char pad000[0x518];
    c_flags_no_init<e_vehicle_definition_flags, unsigned long, k_vehicle_definition_flag_count, s_default_enum_string_resolver> flags; // 0x518
    unsigned char pad51C[0x5D0 - 0x51C];
    s_vehicle_motor_physics_definition_layout physics; // 0x5D0
    unsigned char pad620[0x634 - 0x620];
    float flip_rate_min; // 0x634
    float flip_rate_max; // 0x638
    unsigned char pad63C[0x640 - 0x63C];
    float crouch_transition_rate; // 0x640
    unsigned char pad644[0x64C - 0x644];
    float brake_light_threshold; // 0x64C
    unsigned char pad650[0x660 - 0x650];
    long suspension_sound; // 0x660
};

struct s_vehicle_motor_state
{
    unsigned char pad00[0x08];
    union
    {
        short animating_state;
        struct
        {
            bool phase_active;
            unsigned char pad09;
            union
            {
                bool surging;
                short phase_ticks;
            };
            vector3d phase_vector;
        };
    };
};

struct s_vehicle_motor_task_layout
{
    unsigned char pad00[0x14];
    short remaining_ticks;
};

struct s_vehicle_motor_unit_layout
{
    unsigned char pad00[0x88];
    c_object_identifier object_identifier; // 0x88
    unsigned char pad90[0x1C4 - 0x90];
    c_flags_no_init<e_unit_flags, unsigned long, k_unit_flag_count, s_default_enum_string_resolver> flags; // 0x1C4
    unsigned char pad1C8[0x1D8 - 0x1C8];
    t_unit_control_flags_no_init control_flags; // 0x1D8
    unsigned char pad1E0[0x388 - 0x1E0];
    long motion_control_unit_index; // 0x388
    long weapon_control_unit_index; // 0x38C
    long flipping_vehicle_index;    // 0x390
    long flipping_time;             // 0x394
    unsigned char pad398[0x9B8 - 0x398];
    c_flags_no_init<e_vehicle_flags, unsigned short, k_vehicle_flag_count> vehicle_flags; // 0x9B8
    unsigned char pad9BA[0x9BC - 0x9BA];
    unsigned char flip_direction;   // 0x9BC
    bool flip_started;              // 0x9BD
};

struct s_vehicle_motor_driver_layout
{
    unsigned char pad000[0x2B0];
    float throttle_i; // 0x2B0
};

struct s_vehicle_motor_datum_layout
{
    long definition_index;          // 0x000
    unsigned char pad004[0x014 - 0x004];
    long parent_object_index;       // 0x014
    unsigned char pad018[0x050 - 0x018];
    vector3d forward;               // 0x050
    vector3d up;                    // 0x05C
    unsigned char pad068[0x088 - 0x068];
    c_object_identifier object_identifier; // 0x088
    unsigned char pad090[0x0CC - 0x090];
    long havok_component_index;     // 0x0CC
    unsigned char pad0D0[0x0D8 - 0x0D0];
    long last_active_time;          // 0x0D8
    c_flags_no_init<e_object_physics_flags, unsigned long, k_object_physics_flag_count, s_default_enum_string_resolver> physics_flags; // 0x0DC
    unsigned char pad0E0[0x13C - 0x0E0];
    c_flags_no_init<e_object_damage_flags, unsigned long, k_object_damage_flag_count, s_default_enum_string_resolver> damage_flags; // 0x13C
    unsigned char pad140[0x190 - 0x140];
    object_header_block_reference animation_manager; // 0x190
    unsigned char pad194[0x1B0 - 0x194];
    object_header_block_reference motor_state; // 0x1B0
    unsigned char pad1B4[0x1C4 - 0x1B4];
    c_flags_no_init<e_unit_flags, unsigned long, k_unit_flag_count, s_default_enum_string_resolver> unit_flags; // 0x1C4
    unsigned char pad1C8[0x1D8 - 0x1C8];
    t_unit_control_flags_no_init control_flags; // 0x1D8
    unsigned char pad1E0[0x1E4 - 0x1E0];
    vector3d desired_facing_vector; // 0x1E4
    unsigned char pad1F0[0x260 - 0x1F0];
    vector3d throttle;              // 0x260
    unsigned char pad26C[0x388 - 0x26C];
    long motion_control_unit_index; // 0x388
    unsigned char pad38C[0x39C - 0x38C];
    float scale;                    // 0x39C
    unsigned char pad3A0[0x4B8 - 0x3A0];
    float crouch_amount;            // 0x4B8
    unsigned char pad4BC[0x9B8 - 0x4BC];
    c_flags_no_init<e_vehicle_flags, unsigned short, k_vehicle_flag_count> vehicle_flags; // 0x9B8
    unsigned char flipped_ticks;    // 0x9BA
    unsigned char airborne_ticks;   // 0x9BB
    unsigned char flip_direction;   // 0x9BC
    unsigned char flip_ticks;       // 0x9BD
    unsigned char grounded_ticks;   // 0x9BE
    unsigned char pad9BF[0x9C4 - 0x9BF];
    float hover_height_fraction;    // 0x9C4
    c_vehicle_type_component type_component; // 0x9C8
    unsigned char padB4C[0xDA0 - 0xB4C];
    float wheelie_previous_value;   // 0xDA0
    float wheelie_velocity;         // 0xDA4
    unsigned char padDA8[0xDC4 - 0xDA8];
    object_header_block_reference suspensions; // 0xDC4
};

struct s_vehicle_motor_ray_test_layout
{
    real_point3d point;
    vector3d vector;
    unsigned char pad18[0x1C - 0x18];
    float t;
    vector3d normal;
};

class c_motor_request_vehicle_surge : public c_motor_request_base
{
public:
    float duration; // 0x10
};

class c_motor_request_unit_phase : public c_motor_request_base
{
public:
    vector3d vector; // 0x10
    float duration;  // 0x1C
};

class c_motor_request_vehicle_flip : public c_motor_request_base
{
public:
    long flipping_unit_index; // 0x10
};

class c_motor_request_vehicle_animated_trick : public c_motor_request_base
{
public:
    long animation_name; // 0x10
};

class c_motor_request_vehicle_animation : public c_motor_request_base
{
public:
    long animation_name; // 0x10
    long state_name;     // 0x14
    float playback_time; // 0x18
};

/* ---------- prototypes */

extern bool vehicle_program_default_finished(long mover_index, c_motor_task * task);
extern e_motor_result vehicle_surge_submit(long mover_index, c_motor_request_base const * request);
extern bool vehicle_surge_update(long mover_index, c_motor_task * task);
extern bool vehicle_surge_finished(long mover_index, c_motor_task * task);
extern e_motor_result unit_phase_submit(long mover_index, c_motor_request_base const * request);
extern bool unit_phase_update(long mover_index, c_motor_task * task);
extern e_motor_result vehicle_flip_submit(long mover_index, c_motor_request_base const * request);
extern e_motor_result vehicle_animated_trick_submit(long mover_index, c_motor_request_base const * request);
extern bool vehicle_animated_trick_finished(long mover_index, c_motor_task * task);
extern e_motor_result vehicle_animation_task_submit(long mover_index, c_motor_request_base const * request);
extern bool vehicle_animation_finished(long mover_index, c_motor_task * task);
extern bool vehicle_program_activate(long vehicle_index);
extern bool vehicle_program_update(long vehicle_index);
extern bool vehicle_update_wheelie_popping_force(long vehicle_index);
extern bool vehicle_update_flipping(long vehicle_index);
extern void create_vehicle_specific_effects(long vehicle_index);
extern bool update_suspension(long vehicle_index, bool active);
extern bool collision_test_suspension(
    long vehicle_index,
    real_point3d const * origin,
    vector3d const * direction,
    s_vehicle_suspension_cache * cache,
    float * out_distance,
    bool use_cached_plane);
extern void compute_airborne_ticks(long vehicle_index, s_havok_vehicle_physics_instance const * instance);
extern bool vehicle_has_dynamic_rigid_bodies(long vehicle_index);
extern bool vehicle_is_actively_controlled_turret(long vehicle_index);
extern e_motor_program vehicle_program_move(long vehicle_index);
extern void vehicle_program_handle_deleted_object(long vehicle_index, long deleted_object_index);

// External motor/physics helpers referenced by this TU
extern bool motor_task_allow(long mover_index, e_action action, short resource_mask);
extern c_motor_task * motor_task_new(long mover_index, e_motor_resource resource, long a3, long a4, e_motor_task task, e_action action);
extern c_motor_task * motor_task_start_animation(long mover_index, e_motor_task task, e_action action, long animation_name, float playback_time, bool force);
extern c_motor_task * motor_task_start_animation(long mover_index, e_motor_task task, e_action action, long animation_name, long state_name, e_unit_weapon_config weapon_config, float playback_time, bool force);
extern c_motor_task * motor_task_set_mode_and_state(long mover_index, e_motor_task task, e_action action, long mode, long state, float blend_time, short priority, t_animation_state_change_flags state_change_flags, t_animation_playback_flags playback_flags, bool force);
extern bool vehicle_is_flipped(long vehicle_index);
extern bool havok_ray_cast_in_aabb_phantom(long havok_component_index, s_havok_ray_test * ray_test, bool find_closest);
extern bool havok_object_has_contact_points(long object_index);
extern bool vector_intersect_plane3d(real_point3d const * origin, vector3d const * direction, plane3d const * plane, float * t_out);
extern void * object_get_and_verify_type(long object_index, unsigned long type_mask);
extern void * object_get_and_verify_type_const(long object_index, unsigned long type_mask);
extern void * object_header_block_get(long object_index, object_header_block_reference const * block_ref);
extern bool vehicle_physics_disabled(long vehicle_index);
extern bool vehicle_should_override_deactivation(long vehicle_index);
extern bool havok_vehicle_physics_calculate_phantom_aabb(long vehicle_index, s_havok_vehicle_physics_instance const * instance, real_rectangle3d * out_bounds);
extern bool havok_vehicle_physics_instance_new(s_havok_vehicle_physics_instance * instance, long vehicle_index, bool is_e_braking, bool a4);
extern void havok_vehicle_physics_render_debug(s_havok_vehicle_physics_instance * instance);
extern void object_update_function_interpolation_immediate(long object_index);
extern void object_cause_damage_simple(s_damage_data * data, long object_index, e_predictability predictability);
extern void object_set_model_state_property_per_region(long object_index, long a2, long a3, short mask, bool a5);
extern bool unit_animation_is_active(long unit_index);
extern long motor_animation_get_state(long unit_index);
extern bool debug_objects_vehicle_physics;

/* ---------- globals */

extern t_animation_state_change_flags const k_animation_state_change_zero_flags;
extern t_animation_playback_flags const k_animation_playback_default_looping_flags;

extern s_motor_task_definition g_weapon_animation_task;
extern s_motor_task_definition g_unit_enter_task;
extern s_motor_task_definition g_unit_exit_task;
extern s_motor_task_definition g_melee_task;

extern float k_driver_max_downward_force;
extern float k_driver_max_upward_force;
extern float k_driver_downward_velocity_scale;
extern float k_driver_upward_velocity_scale;
extern float k_driver_ground_velocity_falloff;
extern float k_driver_airborne_velocity_falloff;
extern bool g_debug_objects_vehicle_suspensions;
extern c_motor_program_definition vehicle_program_definition;

/* ---------- public code */

#endif // __VEHICLE_MOTOR_PROGRAM_H__

