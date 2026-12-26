#pragma once
#ifndef __PROFILER_SUMMARY_H__
#define __PROFILER_SUMMARY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_profile_summary_modes
{
    _profile_summary_all,
    _profile_summary_objects,
    _profile_summary_object_memory,
    _profile_summary_graphics,
    _profile_summary_occlusion,
    _profile_summary_effects,
    _profile_summary_ai,
    _profile_summary_game_state,
    _profile_summary_environment_artist,

    k_profile_summary_mode_count
};

enum e_profile_summary_objects_mode
{
    _profile_summary_objects_disabled,
    _profile_summary_objects_memory,
    _profile_summary_objects_all
};

/* ---------- prototypes */

extern void profile_summary_cycle(void);

/* ---------- globals */

extern char const * const profile_dump_directory;
extern char const * k_profile_summary_names[k_profile_summary_mode_count];
extern e_profile_summary_objects_mode profile_summary_objects_profile_mode;
extern bool profile_summary_effects_enabled;
extern bool profile_summary_ai_enabled;
extern bool profile_summary_enabled;
extern bool profile_summary_graphics_enabled;
extern bool profile_summary_occlusion_enabled;
extern bool profile_summary_environment_artist_enabled;
extern e_profile_summary_modes g_profile_summary_mode;

/* ---------- public code */

#endif // __PROFILER_SUMMARY_H__

