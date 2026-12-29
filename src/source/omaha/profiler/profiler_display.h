#pragma once
#ifndef __PROFILER_DISPLAY_H__
#define __PROFILER_DISPLAY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void profiler_display_render(void);
extern void profiler_display_enable(bool enable);
extern void profiler_display_freeze_toggle(void);
extern void profiler_display_session_cycle(long delta);
extern void profiler_display_sort_method_cycle(long delta);
extern void profiler_display_attribute_class_cycle(long delta);
extern void profiler_display_update_type_cycle(long delta);
extern void profiler_display_layout_type_cycle(long delta);
extern void profiler_display_timings_scroll(long delta);

/* ---------- globals */

extern char const * k_profiler_data_sorting_method_names[];
extern char const * k_profiler_display_type_names[];
extern char const * k_profiler_layout_type_names[];

/* ---------- public code */

#endif // __PROFILER_DISPLAY_H__

