#pragma once
#ifndef __VEHICLES_H__
#define __VEHICLES_H__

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

struct vehicle_datum;

struct s_vehicle_physics_cache
{
    unsigned char pad[32];
};

struct s_damage_owner;
struct s_havok_vehicle_physics_instance;

/* ---------- prototypes */

extern e_vehicle_type vehicle_get_type(long vehicle_index);
extern e_vehicle_type vehicle_definition_get_default_type(long vehicle_definition_index);
extern void vehicle_try_to_join_local_physics(long vehicle_index, s_havok_vehicle_physics_instance const * instance);
extern bool vehicle_get_auto_turret_damage_owner(long object_index, s_damage_owner * damage_owner);
extern long vehicle_unit_occupant(long vehicle_index, long * unit_index, bool include_passengers, bool include_children);
extern void vehicle_eject_all_players(long vehicle_index);

extern long vehicle_get_ultimate_parent(long vehicle_index);

#endif // __VEHICLES_H__
