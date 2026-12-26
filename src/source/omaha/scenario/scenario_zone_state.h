#pragma once
#ifndef __SCENARIO_ZONE_STATE_H__
#define __SCENARIO_ZONE_STATE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_scenario_zone_state;

/* ---------- prototypes */

extern bool scenario_zone_states_any_active_changes(s_scenario_zone_state const * lhs, s_scenario_zone_state const * rhs);
extern bool scenario_zone_states_any_pending_changes(s_scenario_zone_state const * lhs, s_scenario_zone_state const * rhs);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_ZONE_STATE_H__

