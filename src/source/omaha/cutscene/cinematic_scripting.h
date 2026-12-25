#pragma once
#ifndef __CINEMATIC_SCRIPTING_H__
#define __CINEMATIC_SCRIPTING_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern struct s_cinematic_definition * get_cinematic(long cinematic_index);
extern struct s_cinematic_scene * get_scene(struct s_cinematic_definition const * cinematic, long scene_index);
extern bool cinematic_index_is_valid(long cinematic_index);
extern struct s_cinematic_scene const * get_active_cinematic_scene(long scene_index);
extern struct s_scene_shot * get_shot(struct s_cinematic_scene const * scene, long shot_index);
extern struct s_scene_object * get_scene_object(struct s_cinematic_scene const * scene, long object_index);
extern bool cinematic_scripting_should_reset_object_lighting(struct s_cinematic_scene const * scene);
extern bool cinematic_scripting_object_coop_flags_valid(long scene_index, long object_index);
extern void cinematic_scripting_fade_out(float red, float green, float blue, short ticks);
extern void cinematic_scripting_create_object(long scene_index, long scene_object_index);
extern void cinematic_scripting_create_cinematic_object(long scene_index, long scene_object_index);
extern void cinematic_scripting_start_animation(long scene_index, long scene_object_index, long animation_name);
extern void cinematic_scripting_create_and_animate_cinematic_object(long scene_index, long shot_index, long scene_object_index, long animation_name, bool create);
extern void cinematic_scripting_create_and_animate_cinematic_object_no_animation(long scene_index, long shot_index, long scene_object_index, bool create);
extern void cinematic_scripting_create_and_animate_object_no_animation(long scene_index, long shot_index, long scene_object_index, bool create);
extern void cinematic_scripting_create_and_animate_object(long scene_index, long shot_index, long scene_object_index, long animation_name, bool create);
extern long cinematic_scripting_get_object_attachment(long scene_index, long scene_object_index, long attachment_index);
extern long cinematic_scripting_get_object(long scene_index, long scene_object_index);
extern long cinematic_scripting_get_object_by_name(long object_name);
extern long cinematic_scripting_get_unit_by_name(long object_name);
extern long cinematic_scripting_get_weapon_by_name(long object_name);
extern void cinematic_scripting_create_scene(long scene_index);
extern void cinematic_scripting_destroy_object(long scene_index, long scene_object_index);
extern void cinematic_scripting_destroy_objects(long scene_index);
extern void cinematic_scripting_destroy_scene(long scene_index);
extern void cinematic_scripting_start_effect(long scene_index, long shot_index, long effect_index, long object_index);
extern void cinematic_scripting_start_music(long scene_index, long shot_index, long music_index);
extern void cinematic_scripting_start_dialogue(long scene_index, long shot_index, long dialogue_index, long object_index);
extern void cinematic_scripting_stop_music(long scene_index, long shot_index, long music_index);
extern void cinematic_scripting_start_screen_effect(long scene_index, long shot_index, long screen_effect_index);
extern void cinematic_scripting_stop_screen_effect(long scene_index, long shot_index, long screen_effect_index);
extern void cinematic_scripting_set_user_input_constraints(long scene_index, long shot_index, long constraints_index);
extern void cinematic_scripting_clean_up(long cinematic_zone_index);

/* ---------- globals */

/* ---------- public code */

#endif // __CINEMATIC_SCRIPTING_H__

