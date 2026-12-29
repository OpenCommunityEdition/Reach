#pragma once
#ifndef __CHUD_H__
#define __CHUD_H__

/* ---------- headers */

#include "omaha\interface\chud\chud_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

enum e_output_user_index;
struct c_chud_navpoint;

extern void chud_scripting_show_messages(bool show);
extern float chud_scripting_class_get_alpha(long player_index, e_chud_scripting_class scripting_class);
extern long chud_get_active_skin_index(e_output_user_index output_user_index);
extern long chud_find_active_skin_index(long player_index);
extern long chud_compute_unit_backpack_weapon_index(long unit_index);
extern void chud_submit_navpoint(e_output_user_index user_index, c_chud_navpoint const * navpoint);
extern void chud_picked_up_grenade(long player_index, long equipment_definition_index);

extern void chud_handle_global_state_change(void);
extern void chud_initialize_for_saved_game(long game_state_proc_flags);
extern void chud_picked_up_survival_mode_lives(enum e_campaign_team campaign_team, long life_count);
extern void chud_handle_tag_changes(void);
extern void chud_awarded_cookies(long player_index, long cookie_count);
extern void chud_submit_navpoint(enum e_output_user_index user_index, struct c_chud_navpoint const * navpoint);

extern void chud_render_frame_begin(void);
extern void chud_draw_screen(e_output_user_index user_index);
enum e_minimap_ping_cause;
extern void chud_minimap_ping(e_output_user_index output_user_index, union real_point3d const * position, e_minimap_ping_cause cause, long unknown);

/* ---------- globals */

struct s_chud_globals_definition;
extern s_chud_globals_definition * chud_globals;

/* ---------- public code */

#endif // __CHUD_H__

