#pragma once
#ifndef __GAME_STATE_PROCS_H__
#define __GAME_STATE_PROCS_H__

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"

/* ---------- constants */

enum e_game_state_proc_flags
{
    _flush_networking_bit = 1,
    _restored_by_scripting_bit = 4,
    _game_state_proc_flag_5_bit = 5,
    _use_insecure_signature_bit = 11,
    _defer_writing_signature_bit = 12,
};

enum e_game_state_proc_state
{
    _game_state_proc_state_none = 0,
    _game_state_proc_state_loading,
    _game_state_proc_state_saving,
    k_game_state_proc_state_count
};

/* ---------- definitions */

struct s_game_state_proc_globals
{
    c_synchronized_int32 state;
    unsigned long thread_interlock_token;
};

/* ---------- prototypes */

extern void game_state_proc_globals_initialize(void);
extern void game_state_proc_globals_dispose(void);
extern e_game_state_proc_state game_state_proc_globals_get_state(void);
extern void game_state_call_before_save_procs(long game_state_proc_flags);
extern void game_state_call_after_save_procs(long game_state_proc_flags);
extern void game_state_call_before_load_procs(long game_state_proc_flags);
extern void game_state_call_after_load_procs(long game_state_proc_flags);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_STATE_PROCS_H__
