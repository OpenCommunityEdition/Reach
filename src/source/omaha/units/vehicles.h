#pragma once
#ifndef __VEHICLES_H__
#define __VEHICLES_H__

/* ---------- constants */

static float const k_vehicle_suspension_ray_test_overcast_factor = 2.0f;
static float const k_vehicle_suspension_inverse_ray_test_overcast_factor = 1.0f / k_vehicle_suspension_ray_test_overcast_factor;

enum e_vehicle_type
{
    _vehicle_type_boat = 12,
};

/* ---------- definitions */

struct s_damage_owner;

struct s_vehicle_physics_cache
{
    unsigned char pad[32];
};

/* ---------- prototypes */

extern e_vehicle_type vehicle_get_type(long vehicle_index);
extern bool vehicle_get_auto_turret_damage_owner(long object_index, s_damage_owner * damage_owner);

/* ---------- globals */

/* ---------- public code */

#endif // __VEHICLES_H__
