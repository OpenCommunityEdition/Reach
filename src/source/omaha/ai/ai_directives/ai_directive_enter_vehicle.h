#pragma once
#ifndef __AI_DIRECTIVE_ENTER_VEHICLE_H__
#define __AI_DIRECTIVE_ENTER_VEHICLE_H__

/* ---------- headers */

#include "omaha\ai\ai_directive_manager.h"

/* ---------- constants */

/* ---------- definitions */

struct ai_directive_vehicle
{
    short seat_index;
    long unit_index;
    long actor_index;
};

/* ---------- prototypes */

extern void ai_directive_enter_vehicle_evaluate(long ai_directive_index, fire_team_directive_data const * directive_data);
extern void ai_directive_score_actors_for_seat(long ai_directive_index, short seat_index, long vehicle_index);
extern void ai_directive_enter_vehicle_activate(long ai_directive_index);
extern void ai_directive_enter_vehicle_deactivate(long ai_directive_index, e_ai_directive_types next_directive_type);
extern bool ai_directive_enter_vehicle_directive_match(long ai_directive_index, fire_team_directive_data const * directive_data);
extern void ai_directive_enter_vehicle_handle_deleted_object(long ai_directive_index, long object_index);
extern void ai_directive_enter_vehicle_handle_deleted_actor(long ai_directive_index, long actor_index);
extern bool ai_directive_enter_vehicle_finished(long ai_directive_index);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_DIRECTIVE_ENTER_VEHICLE_H__

