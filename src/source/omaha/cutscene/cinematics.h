#pragma once
#ifndef __CINEMATICS_H__
#define __CINEMATICS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_cinematic_early_exit_state
{
    _cinematic_early_exit_state_none = 0,
    _cinematic_early_exit_state_exiting,
    _cinematic_early_exit_state_script_done,

    k_number_of_cinematic_early_exit_states
};

/* ---------- prototypes */

extern struct s_cinematic_light_globals * get_cinematic_light_globals(void);
extern struct s_cinematic_scene * global_cinematic_scene_try_and_get(void);
extern long cinematic_get_shot_index(void);
extern long cinematic_object_try_and_get_by_index(long object_index);

extern bool cinematic_in_progress(void);
extern void cinematic_game_pause_handler(bool paused);
extern void cinematic_load_from_game_state(long game_state_proc_flags);
extern void cinematics_handle_tag_reload(void);
extern long cinematic_get_tag_index(void);
extern long cinematic_get_early_exit(void);
extern void cinematic_fade_out(float red, float green, float blue, long ticks);
extern bool cinematic_get_debug_mode(void);
extern void cinematic_object_create_from_cinematic_scene(long object_name);
extern long cinematic_object_get_internal(long object_name);
extern long cinematic_tag_reference_get_scene(long scene_index);
extern void cinematic_set_shot(long scene_tag_index, long shot_index);
extern void cinematic_clips_destroy(void);
extern void cinematic_print(char const * string);
extern long cinematic_get_local_player_to_display(void);
extern void cinematic_screen_effect_new(long scene_index, long shot_index, long screen_effect_index);
extern void cinematic_screen_effect_destroy(long scene_index, long shot_index, long screen_effect_index);
extern void hs_subtitle(long subtitle, float duration, long character);

extern void cinematic_render_prepare_for_window(void);

extern void cinematic_render(bool render_chud, bool render_ui);
extern void draw_quad(union short_rectangle2d const * bounds, unsigned long color);

/* ---------- globals */

/* ---------- public code */

#endif // __CINEMATICS_H__

