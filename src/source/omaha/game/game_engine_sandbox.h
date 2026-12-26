#pragma once
#ifndef __GAME_ENGINE_SANDBOX_H__
#define __GAME_ENGINE_SANDBOX_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_sandbox_action;
struct real_matrix4x3;
union real_point3d;

template<long k_maximum_count>
class c_static_string;

enum e_sandbox_rotation_snap
{
    k_sandbox_rotation_snap_count = 6
};

struct s_sandbox_rotation_snap_string_resolver
{
    static void to_string(e_sandbox_rotation_snap rotation_snap, c_static_string<64> * buffer);
};

/* ---------- prototypes */

extern bool game_engine_sandbox_legal_status(bool display_errors);
extern void game_engine_sandbox_apply_action(c_sandbox_action const * action);
extern void game_engine_sandbox_get_player_object_creation_position(long player_index, real_point3d * position, long object_index);
extern void game_engine_sandbox_get_player_desired_object_transform(long player_index, real_matrix4x3 * transform);
extern bool game_engine_sandbox_is_player_editing_object(long player_index);
extern e_sandbox_rotation_snap game_engine_sandbox_get_player_rotation_snap(long player_index);
extern bool game_engine_sandbox_get_megalo_running(void);
extern bool game_engine_is_player_in_edit_mode(long player_index, long * out_grabbed_object_index, long * out_highlighted_object_index);

/* ---------- globals */

extern bool superforge;

/* ---------- public code */

#endif // __GAME_ENGINE_SANDBOX_H__

