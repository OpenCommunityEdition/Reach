#pragma once
#ifndef __RASTERIZER_PERFORMANCE_THROTTLES_H__
#define __RASTERIZER_PERFORMANCE_THROTTLES_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    PERFORMANCE_THROTTLES_TAG = 'perf',
    k_maximum_player_windows = 4
};

enum e_performance_throttles_flags
{
    _performance_throttle_flag_8 = 8,
    _performance_throttle_scale_in_coop_bit = 9,
    k_number_of_performance_throttles_flags = 10
};

/* ---------- definitions */

struct s_performance_throttles
{
    void update_version(long old_version, long index);

    unsigned long flags;
    float water_lod;
    float decorator_fade_distance_scale;
    float effects_lod_distance_scale;
    float instance_fade_modifier;
    float object_fade_modifier;
    float object_lod_modifier;
    float object_lod_threshold_scale;
    float decal_fade_distance_scale;
    float structure_lod;
    long cpu_dynamic_light_max_count;
    float cpu_dynamic_light_scale;
    long gpu_dynamic_light_max_count;
    float gpu_dynamic_light_scale;
    long gpu_dynamic_light_cluster_max_count;
    float gpu_dynamic_light_cluster_scale;
    long shadow_generate_count;
    float shadow_quality_lod;
    float coop_fade_scale;
};

struct s_performance_throttles_definition
{
    long version;
    s_tag_block throttles;
};

class c_performance_throttles
{
public:
    static bool postprocess_tag(long tag_index, bool for_editor);
    static long get_active_player_window_count(void);
    static void update_current_performance_throttles(void);
    static s_performance_throttles * get_current_performance_throttles(void);
    static void set_performance_throttle(char const * throttle_name, long num_players, float value);
    static float get_performance_throttle(char const * throttle_name, long num_players);
    static void update_single_pass_rendering_only(bool single_pass_only);
    static bool is_single_pass_rendering_only(void);

    static s_performance_throttles m_playtest_throttles;
    static s_performance_throttles m_default_throttles[k_maximum_player_windows];
    static s_performance_throttles m_current_throttles;
    static bool m_single_pass_rendering_only;
    static bool m_force_playtest_performance_throttles;
    static bool m_ignore_predefined_performance_throttles;
};

/* ---------- prototypes */

extern void set_performance_throttle(char const * throttle_name, long num_players, float value);
extern float get_performance_throttle(char const * throttle_name, long num_players);

/* ---------- globals */

extern float g_object_fade_modifiers[];

/* ---------- public code */

#endif // __RASTERIZER_PERFORMANCE_THROTTLES_H__

