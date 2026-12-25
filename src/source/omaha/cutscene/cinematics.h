#pragma once
#ifndef __CINEMATICS_H__
#define __CINEMATICS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool cinematic_in_progress(void);
extern void cinematic_load_from_game_state(long game_state_proc_flags);
extern void cinematics_handle_tag_reload(void);

/* ---------- globals */

/* ---------- public code */

#endif // __CINEMATICS_H__

