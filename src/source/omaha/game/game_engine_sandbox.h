#pragma once
#ifndef __GAME_ENGINE_SANDBOX_H__
#define __GAME_ENGINE_SANDBOX_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_sandbox_action;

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

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_SANDBOX_H__

