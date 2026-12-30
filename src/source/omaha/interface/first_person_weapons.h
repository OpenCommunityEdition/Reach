#pragma once
#ifndef __FIRST_PERSON_WEAPONS_H__
#define __FIRST_PERSON_WEAPONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_output_user_index;
struct s_animation_event_data;
struct object_marker;

/* ---------- prototypes */

extern void first_person_weapons_reset_animations(void);
extern void first_person_primary_animation_event_callback(s_animation_event_data const * event_data, long output_user_index);
extern void first_person_secondary_animation_event_callback(s_animation_event_data const * event_data, long output_user_index);
extern float first_person_weapon_get_pitch(e_output_user_index output_user_index);
extern float first_person_weapon_get_turn(e_output_user_index output_user_index);

extern void first_person_weapons_initialize(void);
extern void first_person_weapons_initialize_for_new_map(void);
extern void first_person_weapons_dispose_from_old_map(void);
extern void first_person_weapons_dispose(void);

extern short first_person_weapon_get_markers_by_string_id(e_output_user_index user_index, long marker_id, object_marker * markers, short maximum_marker_count);

/* ---------- globals */

/* ---------- public code */

#endif // __FIRST_PERSON_WEAPONS_H__

