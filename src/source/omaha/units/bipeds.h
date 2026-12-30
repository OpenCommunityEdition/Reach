#pragma once
#ifndef __BIPEDS_H__
#define __BIPEDS_H__

/* ---------- headers */

#include "omaha\units\units.h"
#include "omaha\game\player_appearance.h"
#include "omaha\physics\character_physics.h"

/* ---------- constants */

enum e_biped_flag
{
    _biped_flag_bit_0 = 0,
    _biped_falling_to_his_death_bit = 4,
    _biped_flag_bit_7 = 7,
    _biped_has_hologram_appearance_bit = 16,
    k_biped_flag_count = 17,
};

enum e_biped_pill_type
{
    _biped_pill_type_default = 0,
};

/* ---------- definitions */

struct biped_datum :
    public unit_datum
{
    union
    {
    unsigned char pad_558[0xA2C - 0x558];
        struct
        {
            unsigned char pad_558_to_980[0x980 - 0x558];
            long last_armor_lock_time; // 0x980
            unsigned char pad_984[0x9B8 - 0x984];
            c_flags_no_init<e_biped_flag, unsigned long, k_biped_flag_count> biped_flags; // 0x9B8
        };
        struct
        {
            unsigned char pad_558_to_A18[0xA18 - 0x558];
            float physics_height; // 0xA18
            unsigned char pad_A1C[0xA2C - 0xA1C];
        };
        struct
        {
            unsigned char pad_558_to_9D8[0x9D8 - 0x558];
            real_point3d pathfinding_position; // 0x9D8
            vector3d pathfinding_normal; // 0x9E4
            real_point3d pathfinding_destination; // 0x9F0
            unsigned char pad_9FC[0xA2C - 0x9FC];
        };
    };
    long laser_designation_index; // 0xA2C
    bool laser_designation_control_was_pressed; // 0xA30
    unsigned char pad_A31[0xDB2 - 0xA31];
    s_player_appearance hologram_appearance; // 0xDB2
    e_player_character_type hologram_character_type; // 0xDDC
};

/* ---------- prototypes */

extern void biped_get_physics_pill(long biped_index, union real_point3d * base, float * radius, float * height, e_biped_pill_type pill_type);
extern void biped_compute_lean(long biped_index, real_point3d * position, vector3d * forward, vector3d * up);
extern long biped_get_current_weapon(long biped_index);
extern float biped_get_gravity_scale(long biped_index);
extern void biped_enter_ground_physics(long biped_index);
extern void biped_verify(long biped_index, char const * stage);
extern bool biped_fix_position(long biped_index, long ignore_object_index, union real_point3d const * old_position, union real_point3d const * desired_position, union real_point3d * fixed_position, float height_offset, float radius_scale, bool scale_by_physics_pill, bool ignore_vehicles);

extern bool biped_execute_trick_animation(long biped_index, long animation_name, vector3d const * direction);
extern bool biped_is_animation_controlled_by_equipment(long biped_index);
extern bool biped_is_dead_or_dying(long biped_index);
extern bool biped_fell_to_death(long biped_index);
extern bool biped_in_airborne_state(long biped_index);
extern c_character_physics_component::e_mode biped_get_movement_type(long biped_index);
extern void unit_get_looking_vector(long unit_index, union vector3d * looking_vector);
extern void biped_reset_pathfinding_location(long biped_index);
extern bool biped_is_standing_on_biped(long biped_index);
extern void biped_notify_early_mover_deleted(long biped_index);

#endif // __BIPEDS_H__
