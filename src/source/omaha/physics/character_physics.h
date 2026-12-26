#pragma once
#ifndef __CHARACTER_PHYSICS_H__
#define __CHARACTER_PHYSICS_H__

/* ---------- headers */

#include "omaha\animations\animation_id.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_character_physics_definition;
class c_animation_manager;
class hkpShape;

struct s_character_physics_move_input_datum
{
    struct s_ground
    {
        long last_support_havok_component_index;
        long last_support_rigid_body_index;
        bool simple_ground_plane_calculation;
    };

    struct s_dead
    {
        bool in_relaxation_state;
    };

    struct s_sentinel
    {
        real_point3d sentinel_physics_position;
    };

    s_character_physics_definition const * character_physics_definition;
    long early_mover_object_index;
    long accepted_early_mover_object_index;
    long mode;
    bool sub_initialized;
    unsigned long flags;
    real_point3d position;
    vector3d up;
    vector3d aiming;
    vector3d throttle;
    vector3d early_mover_localized_velocity;
    long object_index;
    long havok_component_index;
    s_ground ground;
    s_dead dead;
    s_sentinel sentinel;
};

struct s_character_physics_update_input_datum
{
    struct s_flying
    {
        float bank; // 0x0
    };
    struct s_sentinel
    {
        real_point3d position; // 0x0
        real_point3d animation_position; // 0xC
        vector3d desired_velocity; // 0x18
        c_animation_id animation_id; // 0x24
    };
    struct s_ground
    {
        long last_support_havok_component_index; // 0x0
        long last_support_rigid_body_index; // 0x4
        real_matrix4x3 last_support_havok_component_matrix; // 0x8
        vector3d ground_plane; // 0x3C
        float stun_fraction; // 0x48
        vector3d movement_forward; // 0x4C
        float adhesion_velocity_scale; // 0x58
        bool effected_by_phantom_this_tick; // 0x5C
    };
    struct s_dead
    {
        vector3d resting_surface_normal; // 0x0
        bool update_size; // 0xC
        bool in_relaxation_state; // 0xD
    };
    struct s_melee
    {
        bool has_target; // 0x0
        float physics_radius; // 0x4
        float target_physics_radius; // 0x8
        real_point3d target_position; // 0xC
        vector3d target_velocity; // 0x18
        float target_distance; // 0x24
    };

    long mode; // 0x0
    bool sub_initialized; // 0x4
    s_character_physics_definition const * character_physics_definition; // 0x8
    unsigned long flags; // 0xC
    long early_mover_object_index; // 0x10
    long accepted_early_mover_object_index; // 0x14
    long havok_component_index; // 0x18
    c_animation_manager const * animation_manager; // 0x1C
    float movement_scale; // 0x20
    long havok_group; // 0x24
    s_flying flying; // 0x28
    s_sentinel sentinel; // 0x2C
    s_ground ground; // 0x54
    s_dead dead; // 0xB4
    s_melee melee; // 0xC4
    vector3d throttle; // 0xEC
    real_point3d position; // 0xF8
    vector3d forward; // 0x104
    vector3d up; // 0x110
    vector3d desired_facing_vector; // 0x11C
    vector3d aiming; // 0x128
    vector3d velocity; // 0x134
    vector3d early_mover_localized_velocity; // 0x140
    float gravity; // 0x14C
    float boost_power; // 0x150
    vector3d desired_movement_speed; // 0x154
    float acceleration_maximum; // 0x160
    float airborne_acceleration_maximum; // 0x164
    hkpShape const * shape_switch_request; // 0x168
};

struct s_character_physics_update_output_datum
{
    enum e_animation_state
    {
        _state_idle = 0,
        _state_move_front,
        _state_move_back,
        _state_move_left,
        _state_move_right,
        _state_climb_up = 7,
        _state_climb_down = 8,
    };

    enum e_flag
    {
        _slipping_bit = 0,
        _can_swap_shape,
        _mode_failed_bit,
    };

    struct s_sentinel
    {
        bool is_origin_translated_flag; // 0x0
        real_point3d translated_origin; // 0x4
    };

    unsigned long flags; // 0x0
    e_animation_state animation_state; // 0x4
    bool animation_state_urgent; // 0x8
    vector3d new_velocity; // 0xC
    vector3d forward; // 0x18
    vector3d up; // 0x24
    matrix3x3 local_space_rotation; // 0x30
    s_sentinel sentinel; // 0x54
};

class c_character_physics_mode_melee_datum;

class c_character_physics_component
{
public:
    enum e_mode
    {
        _mode_none = 0,
        _mode_ground = 1,
        _mode_flying = 2,
        _mode_dead = 3,
        _mode_posture = 4,
        _mode_climbing = 5,
        _mode_melee = 6,
    };

    e_mode get_mode(void) const;
    c_character_physics_mode_melee_datum * get_mode_melee(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CHARACTER_PHYSICS_H__

