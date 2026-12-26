#pragma once
#ifndef __MOTOR_SYSTEM_BIPED_H__
#define __MOTOR_SYSTEM_BIPED_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\physics\character_physics.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool motor_system_biped_physics_preupdate_moving(
    long biped_index,
    s_character_physics_update_input_datum * input,
    s_character_physics_update_output_datum * output,
    bool arg4,
    bool arg5,
    float arg6,
    bool arg7,
    bool arg8);

extern void motor_system_biped_physics_postupdate_moving(
    long biped_index,
    s_character_physics_update_input_datum const * input,
    s_character_physics_update_output_datum * output,
    bool * crouching);

extern bool motor_system_biped_move(
    long biped_index,
    bool arg2,
    bool arg3,
    bool arg4,
    bool arg5,
    s_character_physics_move_output_datum * output);

/* ---------- globals */

/* ---------- public code */

#endif // __MOTOR_SYSTEM_BIPED_H__

