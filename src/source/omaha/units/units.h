#pragma once
#ifndef __UNITS_H__
#define __UNITS_H__

/* ---------- headers */

#include "omaha\ai\ai_information.h"
#include "omaha\sound\game_sound.h"

#include "omaha\game\game_allegiance.h"
#include "omaha\objects\damage_owner.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\damage_reporting.h"

/* ---------- constants */

enum e_weapon_addition_method
{
    _unit_add_weapon_normally = 0,
    _unit_add_weapon_silently = 1,
    _unit_add_weapon_as_only_weapon = 2,
    _unit_add_weapon_as_primary_weapon = 3,
    k_unit_add_weapon_modes_count = 8
};

enum e_unit_flags
{
    _unit_invincible_bit = 16,
    _unit_crouching_bit = 20,
    _unit_armor_lock_bit = 28,
    _unit_armor_lock_active_bit = 29,
    _unit_armor_lock_releasing_bit = 30,
    _unit_flag_31 = 31,
    k_unit_flag_count = 32
};

enum e_unit_control_flags
{
    _unit_control_bit_0 = 0,
    _unit_control_bit_3 = 3,
    _unit_control_bit_9 = 9,
    _unit_control_laser_designation_bit = 10,
    _unit_control_bit_11 = 11,
    _unit_control_bit_12 = 12,
    _unit_control_bit_18 = 18,
    _unit_control_bit_24 = 24,
    _unit_control_bit_30 = 30,
    _unit_control_bit_31 = 31,
    _unit_control_bit_34 = 34,
    _unit_control_bit_39 = 39,
    _unit_control_bit_40 = 40,
    _unit_control_bit_41 = 41,
    _unit_control_bit_42 = 42,
    _unit_control_bit_46 = 46,
    k_unit_control_flag_count = 47
};

enum e_unit_seat_occupancy_type
{
    _unit_seat_occupancy_any = 0,
    _unit_seat_occupied,
    _unit_seat_empty,
};

enum
{
    _unit_weapon_set_primary = 0,
    _unit_weapon_set_secondary,
    k_unit_weapon_set_count
};

enum e_unit_drop_type
{
    _unit_drop_type_default = 0,
    _unit_drop_type_delete = 1
};

enum
{
    _unit_grenade_type_frag = 0,
    _unit_grenade_type_plasma,
    k_unit_grenade_types_count
};

enum e_dialogue_priority
{
    _dialogue_priority_none = 0,
    _dialogue_priority_act = 10,
    _dialogue_priority_react = 11,
    _dialogue_priority_involuntary = 12,
    _dialogue_priority_scream = 13,
    _dialogue_priority_scripted = 14,
    _dialogue_priority_death = 15,
};

/* ---------- definitions */

class c_global_screen_effect_state;
struct s_unit_camera;

struct s_unit_camera_info
{
    long object_index;            // 0x00
    short seat_index;             // 0x04
    unsigned char pad_06[2];      // 0x06
    s_unit_camera const * camera; // 0x08
    real_point3d position;        // 0x0C
    long support_weapon_index;    // 0x18
};

enum e_unit_animation_flags
{
    _unit_animation_bit_5 = 5,
    _unit_animation_bit_7 = 7,
    _unit_animation_bit_8 = 8,
    k_unit_animation_flag_count = 13,
};

struct s_unit_animation
{
    c_flags_no_init<e_unit_animation_flags, unsigned short, k_unit_animation_flag_count, s_default_enum_string_resolver> flags;
    unsigned char pad2[2];
    long m_unknown_04;
    unsigned char pad8[72];
};

struct unit_speech_item
{
    unit_speech_item(void);

    short vocalization_index;                                          // 0x00
    char priority;                                                     // 0x02
    bool permutation_valid;                                            // 0x03
    s_game_sound_deterministic_permutation deterministic_permutation;  // 0x04
    unsigned char pad_06[2];                                           // 0x06
    long vocalization_record_index;                                    // 0x08
    long sound_definition_index;                                       // 0x0C
    long dialogue_effect_id;                                           // 0x10
    short ai_notification_delay;                                       // 0x14
    short pause_time;                                                  // 0x16
    ai_information_packet ai;                                          // 0x18
};

struct s_unit_speech
{
    union
    {
        struct
        {
            unsigned char pad0[0x2C];
            long m_unknown_2C;
            unsigned char pad30[0x14];
            unsigned char pad44[0x14];
            long m_unknown_58;
        };
        struct
        {
            long dialogue_index;            // 0x00
            long designator;                // 0x04
            long dialogue_effect_id;        // 0x08
            unit_speech_item current;       // 0x0C .. 0x43
            short damage_minor_decay_timer; // 0x44
            short damage_minor_sounds;      // 0x46
            short damage_minor_timer;       // 0x48
            short damage_major_timer;       // 0x4A
            bool played;                    // 0x4C
            bool notified_ai;               // 0x4D
            bool finished;                  // 0x4E
            unsigned char pad_4F;           // 0x4F
            short sound_timer;              // 0x50
            short ai_delay_timer;           // 0x52
            short post_delay_timer;         // 0x54
            unsigned char pad_56[2];        // 0x56
            long impulse_sound_index;       // 0x58
        };
    };
};

typedef c_flags_no_init<e_unit_control_flags, unsigned __int64, k_unit_control_flag_count> t_unit_control_flags_no_init;

enum e_unit_map_editor_helper_flags
{
    _unit_map_editor_detached_from_world = 0,
    k_unit_map_editor_helper_flag_count
};

struct s_unit_weapon_set
{
    char weapon_indices[k_unit_weapon_set_count];
};

struct s_unit_identified_weapon_set
{
    short weapon_set_identifier;
    char weapon_indices[k_unit_weapon_set_count];
};

struct s_aim_assist_targeting_result;

enum
{
    k_maximum_weapon_objects_per_unit = 4,
    k_recent_damage_sources_per_unit = 4
};

struct s_unit_recent_damage_source
{
    long game_time; // 0x0
    float body_damage; // 0x4
    float shield_damage; // 0x8
    long object_index; // 0xC
    long player_index; // 0x10
    s_damage_reporting_info damage_reporting_info; // 0x14
}; // 0x18

struct s_unit_data
{
    unsigned char pad_1B8[0x1BC - 0x1B8];
    long actor_index; // 0x1BC
    long simulation_actor_index; // 0x1C0
    union
    {
    unsigned char pad_1C4[0x1C8 - 0x1C4];
        c_flags_no_init<e_unit_flags, unsigned long, k_unit_flag_count, s_default_enum_string_resolver> flags; // 0x1C4
    };
    c_game_team team; // 0x1C8
    unsigned char pad_1CA[0x1CC - 0x1CA];
    long player_index; // 0x1CC
    long last_player_index; // 0x1D0
    unsigned char pad_1D4[0x1D8 - 0x1D4];
    t_unit_control_flags_no_init control_flags; // 0x1D8
    unsigned char pad_1E0[0x1E4 - 0x1E0];
    vector3d throttle; // 0x1E4
    unsigned char pad_1F0[0x208 - 0x1F0];
    vector3d desired_aiming_vector; // 0x208
    vector3d aiming_vector; // 0x214
    unsigned char pad_220[0x238 - 0x220];
    vector3d looking_vector; // 0x238
    unsigned char pad_244[0x260 - 0x244];
    vector3d control_direction; // 0x260
    union
    {
    unsigned char pad_26C[0x2B4 - 0x26C];
        struct
        {
            unsigned char pad_26C_before_damage[0x291 - 0x26C];
            s_damage_reporting_info damage_reporting_info; // 0x291
            char special_damage_type; // 0x293
        };
    };
#ifdef __WRAPPED_ARRAYS_H__
    c_opaque_data<s_aim_assist_targeting_result, 40, 4> aim_assist_targeting_result; // 0x2B4
#else
    unsigned char aim_assist_targeting_result[0x2DC - 0x2B4]; // 0x2B4, typed for units that include wrapped_arrays.h before this header
#endif
    union
    {
        struct
        {
            unsigned char pad_2DC_to_32C[0x32C - 0x2DC];
            unsigned char primary_fire_timer; // 0x32C
            unsigned char secondary_fire_timer; // 0x32D
        };
    unsigned char pad_2DC[0x32E - 0x2DC];
        unsigned char target_tracking_system_storage[0x3C]; // 0x2DC
    };
    short parent_seat_index; // 0x32E
    unsigned char pad_330[0x340 - 0x330];
    union
    {
        s_unit_identified_weapon_set identified_current_weapon_set; // 0x340
        struct
        {
            short current_weapon_set_identifier; // 0x340
    s_unit_weapon_set current_weapon_set; // 0x342
        };
    };
    union
    {
    unsigned char pad_344[0x348 - 0x344];
        struct
        {
            unsigned char pad_344_to_346[2];
            s_unit_weapon_set desired_weapon_set; // 0x346
        };
    };
    long weapon_object_indices[4]; // 0x348
    unsigned char pad_358[0x36C - 0x358];
    long equipment_object_index; // 0x36C
    unsigned char pad_370[0x376 - 0x370];
    char current_grenade_index; // 0x376
    unsigned char pad_377[0x388 - 0x377];
    long motion_control_unit_index; // 0x388
    long weapon_control_unit_index; // 0x38C
    unsigned char pad_390[0x4AC - 0x390];
    c_flags_no_init<e_unit_map_editor_helper_flags, unsigned char, k_unit_map_editor_helper_flag_count, s_default_enum_string_resolver> map_editor_helper_flags; // 0x4AC
    unsigned char pad_4AD[0x4B0 - 0x4AD];
    short emp_timer; // 0x4B0
    long emp_player_index; // 0x4B4
    unsigned char pad_4B8[0x4D8 - 0x4B8];
    long time_of_death; // 0x4D8
    unsigned char pad_4DC[0x4E4 - 0x4DC];
    s_unit_recent_damage_source recent_damage_sources[k_recent_damage_sources_per_unit]; // 0x4E4
    float boost; // 0x544
    unsigned char pad_548[0x554 - 0x548];
    long last_teammate_damage_time; // 0x554
};

struct unit_datum
{
    union
    {
        struct
        {
            unsigned char pad_000_to_74[0x74];
            vector3d angular_velocity; // 0x74
            unsigned char pad_080_to_208[0x208 - 0x80];
            vector3d camera_desired_aiming_vector; // 0x208
            unsigned char pad_214_to_250[0x250 - 0x214];
            float camera_roll; // 0x250
            unsigned char pad_254_to_3B8[0x3B8 - 0x254];
            vector3d seat_acceleration; // 0x3B8
        };
        struct
        {
            unsigned char pad_000_to_346[0x346];
            s_unit_weapon_set desired_weapon_set; // 0x346
            unsigned char pad_348_to_358[0x358 - 0x348];
            long weapon_last_used_at_game_time[4]; // 0x358
            long secondary_weapon_last_used_at_game_time; // 0x368
            unsigned char pad_36C_to_376[0x376 - 0x36C];
            signed char current_grenade_index; // 0x376
            unsigned char pad_377; // 0x377
            signed char grenade_counts[4]; // 0x378
        };
#ifdef __OBJECTS_H__
        s_mover_datum_layout mover;
#endif
        struct
        {
            union
            {
                struct
                {
                    unsigned char pad_000_to_F0[0xF0];
                    s_damage_owner damage_owner; // 0xF0
                };
#ifdef __OBJECTS_H__
                s_object_data object; // 0x0, for units that include objects.h before this header
#endif
                struct
                {
                    long definition_index; // 0x0
                    unsigned char pad_004[0x14 - 0x04];
                    long parent_object_index; // 0x14
                    unsigned char object_and_mover_data[0x1B8 - 0x18];
                };
            };
            s_unit_data unit; // 0x1B8
        };
    };
};

struct biped_datum;

struct unit_control_data
{
    long animation_seat;
    short aiming_speed;
    short weapon_set_identifier;
    s_unit_weapon_set weapon_set;
    short grenade_index;
    short zoom_level;
    unsigned char padE[2];
    t_unit_control_flags_no_init control_flags;
    vector3d throttle;
    float primary_trigger;
    unsigned char pad28[8];
    vector3d facing_vector;
    vector3d aiming_vector;
    vector3d looking_vector;
    unsigned char pad54[0x3C];
};

struct unit_seat;

struct unit_seat_source
{
    long unit_index; // 0x0
    short seat_index; // 0x4
    unit_seat const * seat; // 0x8
};

struct unit_passenger_iterator
{
    long unit_index;
    long passenger_unit_index;
    short passenger_seat_index;
    long next_child_index;
};

extern void unit_passenger_iterator_new(long unit_index, unit_passenger_iterator * iterator);
extern struct unit_datum * unit_passenger_iterator_next(unit_passenger_iterator * iterator);

class c_multi_unit_passenger_iterator
{
private:
    long m_primary_unit_index; // 0x0
    long m_current_unit_index; // 0x4
    long m_next_child_index;   // 0x8
public:
    long m_passenger_parent_unit_index; // 0xC
    long m_passenger_unit_index;        // 0x10
    short m_passenger_seat_index;       // 0x14

    void begin(long unit_index);
    bool next(void);
};

extern long unit_seat_get_occupant(long unit_index, short seat_index);
extern short unit_get_all_seats(long unit_index, unit_seat_source * out_seats, short maximum_seat_count, bool include_children);
extern void unit_control_clear(unit_control_data * control);
extern void unit_control_verify(unit_control_data const * control);
extern long unit_get_current_equipment(long unit_index);
extern long unit_get_ultimate_weapon_control_unit_index(long unit_index);
extern long unit_get_ultimate_motion_control_unit_index(long unit_index);
enum e_vehicle_type;
extern bool unit_is_in_specific_vehicle(long unit_index, e_vehicle_type vehicle_type);
extern bool unit_desires_blocked_tracking(long unit_index);
extern bool unit_seat_filled(long unit_index, short seat_index);
extern bool unit_add_weapon_to_inventory(long unit_index, long weapon_index, e_weapon_addition_method weapon_addition_method);
extern bool unit_has_weapon_definition_index(long unit_index, long weapon_definition_index);
extern void unit_get_camera_position(long unit_index, real_point3d * position);

extern short unit_get_zoom_level(long unit_index);
extern float unit_get_field_of_view(long unit_index, float base_fov, short zoom_level);
extern bool unit_desires_hidden_reticule(long unit_index);
extern bool unit_assemble_screen_effects(long unit_index, c_global_screen_effect_state * state);
extern bool unit_desires_tight_camera_track(long unit_index);
extern void unit_get_camera_info(long unit_index, s_unit_camera_info * camera_info);

static t_unit_control_flags_no_init const k_unit_control_motion_mask =
    t_unit_control_flags_no_init::make_mask_from_range(_unit_control_bit_0, _unit_control_bit_24);

static t_unit_control_flags_no_init const k_unit_control_weapon_mask =
    t_unit_control_flags_no_init::make_mask_from_range(_unit_control_bit_30, _unit_control_bit_46);

static t_unit_control_flags_no_init const k_unit_control_latch_mask =
    t_unit_control_flags_no_init::make_flag(_unit_control_bit_18) |
    t_unit_control_flags_no_init::make_flag(_unit_control_bit_41) |
    t_unit_control_flags_no_init::make_flag(_unit_control_bit_42) |
    t_unit_control_flags_no_init::make_flag(_unit_control_bit_3) |
    t_unit_control_flags_no_init::make_flag(_unit_control_bit_12) |
    t_unit_control_flags_no_init::make_flag(_unit_control_bit_11) |
    t_unit_control_flags_no_init::make_flag(_unit_control_bit_40) |
    t_unit_control_flags_no_init::make_flag(_unit_control_bit_34) |
    t_unit_control_flags_no_init::make_flag(_unit_control_bit_39) |
    t_unit_control_flags_no_init::make_flag(_unit_control_bit_9);

extern void unit_euler_aiming_update(real_matrix4x3 const * parent_matrix, float interpolation, vector3d * vector, vector3d const * desired_vector, float dt, vector3d * angular_velocity, real_rectangle2d const * bounds, float maximum_angular_velocity, float maximum_angular_acceleration, float * remaining_angle);
extern bool unit_start_user_animation_relative(long unit_index, long animation_graph_index, long animation_name, bool interpolate, long relative_object_index);
extern struct unit_datum * object_try_and_dynamic_cast_to_unit(long object_index);
extern class c_game_team unit_get_team_index(long unit_index);
extern bool unit_is_flying_through_air(long unit_index);
extern bool unit_is_sprinting(long unit_index);
extern bool unit_is_really_armor_locked(long unit_index);
extern bool unit_is_reloading(long unit_index);
extern bool unit_is_using_jetpack(long unit_index);
extern bool unit_seat_is_driver(long unit_index, short seat_index);
extern short unit_get_driver_seat(long unit_index);

#define unit_get(unit_index) static_cast<unit_datum *>(object_get_and_verify_type((unit_index), _object_type_mask_unit))
#define unit_get_const(unit_index) static_cast<unit_datum const *>(object_get_and_verify_type_const((unit_index), _object_type_mask_unit))
#define unit_try_and_get(unit_index) static_cast<unit_datum *>(object_try_and_get_and_verify_type((unit_index), _object_type_mask_unit))

extern void unit_force_detach_from_parent_object(long unit_index);
extern void unit_force_drop_weapon(long unit_index, long weapon_index, bool drop_ammunition, bool delete_weapon);
extern bool unit_get_aim_position(long unit_index, real_point3d * position);
extern void unit_get_aiming_vector(long unit_index, vector3d * aiming_vector);
extern void unit_set_actively_controlled(long unit_index, bool actively_controlled);
extern void unit_inventory_weapon_simulation_update(long unit_index, long unit_inventory_index);
extern void unit_get_facing_vector(long unit_index, vector3d * facing_vector);
extern bool unit_is_fancy_assassinating(long unit_index);
extern void unit_set_aiming_vectors(long unit_index, vector3d const * facing_vector, vector3d const * aiming_vector);
extern bool unit_add_weapon_to_inventory(long unit_index, long weapon_index, e_weapon_addition_method weapon_addition_method);
extern void unit_drop_weapon(long unit_index, long weapon_index, e_unit_drop_type drop_type);
extern long unit_get_current_backpack_weapon(long unit_index);
extern long unit_get_current_equipment(long unit_index);
extern short unit_get_current_grenade_type(long unit_index);
extern short unit_get_grenade_count(long unit_index, short grenade_type);
extern void unit_set_hologram(long hologram_index, long unit_index, long equipment_definition_index, real_point3d const * destination);
extern void unit_add_initial_loadout(long unit_index, bool add_weapons, bool add_equipment, struct s_player_loadout * loadout);
extern long unit_inventory_get_weapon(long unit_index, short inventory_index);
extern void unit_networking_handle_grenade_count_change(long unit_index);
extern float unit_compute_boost_fraction(long unit_index);

extern long const k_unit_marker_name_head;

extern bool unit_does_not_show_readied_weapon(long unit_index);

extern bool any_unit_is_dangerous(long * out_object_index);

extern float unit_get_zoom_magnification(long unit_index, short zoom_level);
extern void unit_unzoom(long unit_index, bool immediate);

#endif // __UNITS_H__
