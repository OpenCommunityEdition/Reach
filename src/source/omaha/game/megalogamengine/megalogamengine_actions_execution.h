#pragma once
#ifndef __MEGALOGAMENGINE_ACTIONS_EXECUTION_H__
#define __MEGALOGAMENGINE_ACTIONS_EXECUTION_H__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h" // first: types the opaque members of objects.h

#include "omaha\game\megalogamengine\megalogamengine_actions.h"

/* ---------- constants */

/* ---------- definitions */

class c_object_reference;
enum e_biped_give_weapon_mode;
enum e_weapon_addition_method;
struct s_megalo_object_boundary_state;
struct s_megalogamengine_navpoint_state;

/* ---------- prototypes */

extern void postprocess_megalo_object_creation(long object_index);
extern s_megalogamengine_navpoint_state * get_navpoint_state_from_object_reference(c_object_reference const * object_reference);
extern void simulation_update_navpoint_state_on_object_reference(c_object_reference const * object_reference);
extern float pin_boundary_dimensions(float dimension);
extern bool can_set_respawn_filter_on_object(long object_index);
extern s_megalo_object_boundary_state * get_boundary_state_from_object_reference(c_object_reference const * object_reference);
extern void simulation_update_boundary_state_on_object_reference(c_object_reference const * object_reference);
extern void submit_incident_execute(long incident_id, s_team_or_player_target cause, s_team_or_player_target effect, long custom_value);
extern e_weapon_addition_method convert_weapon_addition_mode(e_biped_give_weapon_mode mode);

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_ACTIONS_EXECUTION_H__

