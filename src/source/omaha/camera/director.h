#pragma once
#ifndef __DIRECTOR_H__
#define __DIRECTOR_H__

/* ---------- headers */

/* ---------- constants */

enum e_director_perspective
{
    _director_perspective_first_person = 0,
};

enum e_output_user_index;

/* ---------- definitions */

/* ---------- prototypes */

extern e_director_perspective director_game_camera_deterministic(long unit_index, union real_point3d * position, union vector3d * forward);
extern e_director_perspective director_get_perspective(e_output_user_index user_index);
extern void director_synchronize_with_remote_camera(struct s_observer_result const * camera);
extern void director_fix_vtables_for_saved_game(long game_state_proc_flags);
extern void director_initialize_for_saved_game(long game_state_proc_flags);

extern void director_get_position(enum e_output_user_index user_index, union real_point3d * position);

enum e_director_perspective;
extern e_director_perspective director_game_camera_deterministic(long unit_index, union real_point3d * position, union vector3d * forward);

/* ---------- globals */

extern float g_objective_dead_cam_respawning_respawn_time_on_player_seconds;

/* ---------- public code */

#endif // __DIRECTOR_H__

