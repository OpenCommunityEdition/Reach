#pragma once
#ifndef __VEHICLES_H__
#define __VEHICLES_H__

#include "omaha\cseries\location.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

#include "omaha\units\vehicle_type_component.h"

/* ---------- constants */

static float const k_vehicle_suspension_ray_test_overcast_factor = 2.0f;
static float const k_vehicle_suspension_inverse_ray_test_overcast_factor = 1.0f / k_vehicle_suspension_ray_test_overcast_factor;

enum e_vehicle_type
{
    _vehicle_type_human_tank = 0,
    _vehicle_type_human_jeep = 1,
    _vehicle_type_human_plane = 2,
    _vehicle_type_wolverine = 3,
    _vehicle_type_alien_scout = 4,
    _vehicle_type_alien_fighter = 5,
    _vehicle_type_turret = 6,
    _vehicle_type_mantis = 7,
    _vehicle_type_vtol = 8,
    _vehicle_type_chopper = 9,
    _vehicle_type_guardian = 10,
    _vehicle_type_jackal_glider = 11,
    _vehicle_type_boat = 12,
    _vehicle_type_space_fighter = 13,
    _vehicle_type_revenant = 14,
    k_vehicle_type_count,
};

/* ---------- definitions */

enum e_vehicle_flags
{
    _vehicle_control_jump_bit = 4,
    _vehicle_boosting_bit = 5,
    _vehicle_auto_turret_active_bit = 8,
    _vehicle_auto_turret_fire_primary_bit = 9,
    _vehicle_auto_turret_fire_secondary_bit = 10,
    k_vehicle_flag_count = 11,
};

struct vehicle_datum;

struct vehicle_datum
{
    long definition_index;                                  // 0x000
    union
    {
    unsigned char m_pad_004[0x50 - 0x04];                   // 0x004
        struct
        {
            unsigned char m_pad_004_to_location[4];
            s_location location; // 0x008
        };
    };
    vector3d forward;                                       // 0x050
    vector3d up;                                            // 0x05C
    vector3d linear_velocity;                               // 0x068
    unsigned char m_pad_074[0x260 - 0x074];                 // 0x074
    vector3d control_direction;                                      // 0x260
    unsigned char m_pad_26C[0x284 - 0x26C];                 // 0x26C
    float m_unknown_284;                                    // 0x284
    unsigned char m_pad_288[0x388 - 0x288];                 // 0x288
    long motion_control_unit_index;                         // 0x388
    unsigned char m_pad_38C[0x39C - 0x38C];                 // 0x38C
    float seat_power[1];                                    // 0x39C
    unsigned char m_pad_3A0[0x544 - 0x3A0];                 // 0x3A0
    float boost;                                    // 0x544
    unsigned char m_pad_548[0x9B8 - 0x548];                 // 0x548
    union
    {
        struct
        {
    c_flags_no_init<e_vehicle_flags, unsigned short, k_vehicle_flag_count> flags; // 0x9B8
    unsigned char m_pad_9BA[0x9C8 - 0x9BA];
        };
        struct
        {
            unsigned char m_data_9B8[0x9C4 - 0x9B8];
            float mean_antigrav_fraction;                        // 0x9C4
        };
    };
    c_vehicle_type_component type_component;                 // 0x9C8
};

struct s_vehicle_physics_cache
{
    unsigned char pad[32];
};

struct s_damage_owner;
struct s_havok_vehicle_physics_instance;

/* ---------- prototypes */

extern s_unit_trick_definition const * vehicle_get_current_trick_definition(long vehicle_index);
extern bool vehicle_is_running_animated_trick(long vehicle_index);
extern e_vehicle_type vehicle_get_type(long vehicle_index);
extern e_vehicle_type vehicle_definition_get_default_type(long vehicle_definition_index);
extern void vehicle_try_to_join_local_physics(long vehicle_index, s_havok_vehicle_physics_instance const * instance);
extern bool vehicle_get_auto_turret_damage_owner(long object_index, s_damage_owner * damage_owner);
extern long vehicle_unit_occupant(long vehicle_index, long * unit_index, bool include_passengers, bool include_children);
extern void vehicle_eject_all_players(long vehicle_index);

extern long vehicle_get_ultimate_parent(long vehicle_index);
extern void vehicle_get_seat_position(long vehicle_index, short seat_index, real_point3d * position);

#define vehicle_get(vehicle_index) static_cast<vehicle_datum *>(object_get_and_verify_type((vehicle_index), _object_type_mask_vehicle))

extern bool vehicle_moving_near_any_player(long * out_object_index);
extern bool vehicle_about_to_detonate_near_any_player(long * out_object_index);

#endif // __VEHICLES_H__
