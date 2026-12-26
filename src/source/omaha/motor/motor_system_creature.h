#pragma once
#ifndef __MOTOR_SYSTEM_CREATURE_H__
#define __MOTOR_SYSTEM_CREATURE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_character_physics_update_input_datum;
struct s_character_physics_update_output_datum;
struct s_character_physics_move_output_datum;

/* ---------- prototypes */

extern bool motor_system_creature_physics_update(long creature_index, s_character_physics_update_input_datum * physics_input, s_character_physics_update_output_datum * physics_output);
extern bool creature_should_remain_active(long creature_index);
extern bool motor_system_creature_move(long creature_index, s_character_physics_move_output_datum * physics_output);

/* ---------- globals */

/* ---------- public code */

#endif // __MOTOR_SYSTEM_CREATURE_H__

