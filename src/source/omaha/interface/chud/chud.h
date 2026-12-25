#pragma once
#ifndef __CHUD_H__
#define __CHUD_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void chud_initialize_for_saved_game(long game_state_proc_flags);
extern void chud_handle_tag_changes(void);
extern void chud_awarded_cookies(long player_index, long cookie_count);

/* ---------- globals */

struct s_chud_globals_definition;
extern s_chud_globals_definition * chud_globals;

/* ---------- public code */

#endif // __CHUD_H__

