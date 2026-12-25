#pragma once
#ifndef __BREAKABLE_SURFACES_H__
#define __BREAKABLE_SURFACES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void breakable_surfaces_load_from_game_state(long game_state_proc_flags);
extern void breakable_surfaces_save_to_game_state(long game_state_proc_flags);
extern void breakable_surfaces_handle_tag_reload(void);

/* ---------- globals */

/* ---------- public code */

#endif // __BREAKABLE_SURFACES_H__

