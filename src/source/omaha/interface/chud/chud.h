#pragma once
#ifndef __CHUD_H__
#define __CHUD_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

enum e_output_user_index;
struct c_chud_navpoint;

extern void chud_submit_navpoint(e_output_user_index user_index, c_chud_navpoint const * navpoint);
extern void chud_picked_up_grenade(long player_index, long equipment_definition_index);

extern void chud_handle_global_state_change(void);
extern void chud_initialize_for_saved_game(long game_state_proc_flags);
extern void chud_picked_up_survival_mode_lives(enum e_campaign_team campaign_team, long life_count);
extern void chud_handle_tag_changes(void);
extern void chud_awarded_cookies(long player_index, long cookie_count);
extern void chud_submit_navpoint(enum e_output_user_index user_index, struct c_chud_navpoint const * navpoint);

extern void chud_render_frame_begin(void);

/* ---------- globals */

struct s_chud_globals_definition;
extern s_chud_globals_definition * chud_globals;

/* ---------- public code */

#endif // __CHUD_H__

