#pragma once
#ifndef __MOVER_H__
#define __MOVER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

enum e_motor_program;
extern e_motor_program mover_get_motor_program(long mover_index);
extern bool mover_has_variable_camera_up(long mover_index);
extern void mover_render_debug_internal(long mover_index);

/* ---------- globals */

/* ---------- public code */

#endif // __MOVER_H__

