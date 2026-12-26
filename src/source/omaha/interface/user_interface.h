#pragma once
#ifndef __USER_INTERFACE_H__
#define __USER_INTERFACE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void user_interface_main_menu_music_initialize_for_saved_game(long game_state_proc_flags);
extern void user_interface_prepare_for_tag_reload(void);
extern bool get_alpha_is_locked_down(void);

/* ---------- globals */

extern bool g_eula_accepted;

/* ---------- public code */

#endif // __USER_INTERFACE_H__
