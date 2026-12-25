#pragma once
#ifndef __SIMULATION_PRIORITY_DISPLAY_H__
#define __SIMULATION_PRIORITY_DISPLAY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void simulation_priority_display_set_enabled(bool enabled);
extern void simulation_priority_display_set_object_names(bool object_names);
extern void simulation_priority_display_set_machine_filter(void);
extern void simulation_priority_display_set_priority_scope_tick(void);
extern void simulation_priority_display_set_priority_scope_second_worst(void);
extern void simulation_priority_display_set_priority_scope_second_best(void);
extern void simulation_priority_display_set_color_by_relevance(void);
extern void simulation_priority_display_set_color_by_update_period(void);
extern void simulation_priority_display_set_color_by_final_priority(void);
extern void simulation_priority_display_set_help(bool help);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_PRIORITY_DISPLAY_H__

