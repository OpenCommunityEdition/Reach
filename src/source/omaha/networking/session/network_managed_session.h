#pragma once
#ifndef __NETWORK_MANAGED_SESSION_H__
#define __NETWORK_MANAGED_SESSION_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_managed_session_status_flags
{
    _managed_session_game_start_in_progress_bit = 8,
    _managed_session_game_started_bit = 9,
    _managed_session_game_start_failed_bit = 10,
    _managed_session_game_end_in_progress_bit = 11,
    _managed_session_game_ended_bit = 12,
    _managed_session_game_end_failed_bit = 13,
    k_managed_session_status_flags_count = 14
};

/* ---------- definitions */

/* ---------- prototypes */

extern c_flags_no_init<e_managed_session_status_flags, unsigned short, k_managed_session_status_flags_count> managed_session_get_status(long managed_session_index);
extern void managed_session_game_start(long managed_session_index);
extern void managed_session_game_end(long managed_session_index);
extern bool managed_session_get_nonce(long managed_session_index, unsigned __int64 * nonce_out);
extern bool managed_session_get_handle(long managed_session_index, void ** session_handle);
extern bool managed_session_handle_valid(void * session_handle);

extern void online_session_manager_initialize(void);
extern void online_session_manager_dispose(void);
extern void online_session_manager_update(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_MANAGED_SESSION_H__
