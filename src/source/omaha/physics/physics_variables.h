#pragma once
#ifndef __PHYSICS_VARIABLES_H__
#define __PHYSICS_VARIABLES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct physics_variable_position
{
	float maximum_position; // 0x0
	float minimum_position; // 0x4
};

struct physics_variable_speed
{
	float maximum_forward_speed; // 0x0
	float maximum_reverse_speed; // 0x4
	float acceleration; // 0x8
	float deceleration; // 0xC
};

struct physics_variable
{
	physics_variable_position position; // 0x0
	physics_variable_speed speed; // 0x8
};

/* ---------- prototypes */

extern void physics_variable_position_update(float *position, physics_variable_position const *definition, bool cyclical_position, float speed, float dt);
extern bool physics_variable_position_update_seek(float *position, physics_variable_position const *definition, bool cyclical_position, float desired_position, float speed, float dt);
extern void physics_variable_speed_update(float *speed, physics_variable_speed const *definition, float magnitude, float dt);
extern bool physics_variable_speed_update_seek(float *speed, physics_variable_speed const *definition, float desired_speed, float magnitude, float dt);
extern void physics_variable_update(float *position, float *speed, physics_variable const *definition, bool cyclical_position, float magnitude, float dt);
extern bool physics_variable_update_seek(float *position, float *speed, physics_variable const *definition, bool cyclical_position, float desired_position, float magnitude, float dt);

/* ---------- globals */

/* ---------- public code */

#endif // __PHYSICS_VARIABLES_H__
