#pragma once
#ifndef __USER_INTERFACE_H__
#define __USER_INTERFACE_H__

/* ---------- headers */

#include "omaha\interface\user_interface_messages.h"

/* ---------- constants */

enum e_controller_component;
enum e_event_type;

/* ---------- definitions */

struct s_event_record;

/* ---------- prototypes */

extern void user_interface_main_menu_music_initialize_for_saved_game(long game_state_proc_flags);
extern void user_interface_prepare_for_tag_reload(void);
extern bool get_alpha_is_locked_down(void);
extern unsigned long user_interface_milliseconds(void);
extern bool user_interface_is_shutting_down(void);
extern void user_interface_non_idle_event_occured(void);
extern bool user_interface_play_input_event_sound(s_event_record const * event, long sound_override);
extern bool user_interface_play_input_event_sound(e_event_type event_type, e_controller_component component, long sound_override);

/* ---------- globals */

extern bool g_eula_accepted;
extern bool g_user_interface_is_alpha;

/* ---------- public code */

#endif // __USER_INTERFACE_H__
