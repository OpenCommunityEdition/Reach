#pragma once
#ifndef __MAIN_H__
#define __MAIN_H__

/* ---------- headers */

/* ---------- constants */

enum e_single_threaded_request_flags
{
    _single_threaded_request_fire_teams = 6
};

/* ---------- definitions */

/* ---------- prototypes */

extern void main_reset_map(void);
extern void main_revert_map_user(void);
extern void main_set_single_thread_request_flag(e_single_threaded_request_flags flag, bool enable);
extern void main_clear_global_pending_zone_activation(long game_state_proc_flags);
extern unsigned long _internal_halt_render_thread_and_lock_resources(char const * file, long line);
extern void unlock_resources_and_resume_render_thread(unsigned long lock_token);

/* ---------- globals */

/* ---------- public code */

#endif // __MAIN_H__

