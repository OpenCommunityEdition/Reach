#pragma once
#ifndef __CAMERA_SCRIPTING_H__
#define __CAMERA_SCRIPTING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void scripted_camera_get_deterministic_cinematic_camera_matrix(struct s_camera_frame_dynamic const * frame, struct real_matrix4x3 * camera);

extern void scripted_camera_set_cinematic_shot_user_input_constraints(long ticks, union short_rectangle2d const & bounds, float value);

extern void scripted_camera_handle_tag_reload(void);

/* ---------- globals */

/* ---------- public code */

#endif // __CAMERA_SCRIPTING_H__

