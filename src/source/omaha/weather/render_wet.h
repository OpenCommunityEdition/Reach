#pragma once
#ifndef __RENDER_WET_H__
#define __RENDER_WET_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_wet_renderer_special_object_type
{
    _wet_renderer_special_object_type_0 = 0,
    _wet_renderer_special_object_type_1 = 1,
    k_wet_renderer_special_object_type_count = 2,
};

struct s_tag_reference;

class c_wet_renderer
{
public:
    static void initialize(void);
    static void dispose(void);
    static void initialize_for_new_map(void);
    static void set_performance_throttles(void);
    static void dispose_from_old_map(void);
    static void game_update(void);
    static bool is_wetness_enabled(void);
    static bool submit_wetness_constants_and_textures(void);
    static void setup_wetness_constants_special_objects(long player_window_index, e_wet_renderer_special_object_type object_type);
    static void setup_wetness_rendering(long player_window_index);
    static void disable_wetness_rendering(void);
    static void update_wetness_for_one_object(float wetness_scale, float rain_scale);
    static void restore_wetness_for_one_object(void);
    static void disable_vertex_wetness_control_by_texture(void);
    static void set_vertex_wetness_control_by_texture(s_tag_reference const * texture_reference, long mip_or_scale);
    static void render_full_screen_wet_effect(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_WET_H__

