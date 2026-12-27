#pragma once
#ifndef __SCREEN_SHADER_H__
#define __SCREEN_SHADER_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_surface_declarations.h"

/* ---------- constants */

enum e_screen_shader_layer
{
    _screen_shader_layer_pre_ui = 0,
    _screen_shader_layer_post_ui = 1,
    _screen_shader_layer_pre_transparents = 2,
    k_number_of_screen_shader_layers = 3,
};

enum e_screen_shader_context_function
{
    _screen_shader_function_game_time = 437,
    _screen_shader_function_real_time = 438,
    _screen_shader_function_custom = 439,
    _screen_shader_function_alpha = 440,
};

enum e_screen_shader_flags
{
    _screen_shader_flag_resolve_source_bit = 0,
};

enum
{
    k_maximum_screen_effect_shaders = 8,
};

/* ---------- definitions */

struct s_screen_effect_shader_sample_entry
{
    long tag_index;       // 0x00
    float alpha;          // 0x04
    float value;          // 0x08
    long sort_order;      // 0x0C
    long object_index;    // 0x10
};

struct s_screen_effect_shader_sample_result
{
    s_screen_effect_shader_sample_entry shaders[k_maximum_screen_effect_shaders]; // 0x00
    long count;                                                                   // 0xA0
};

struct s_screen_shader_context
{
    s_screen_effect_shader_sample_entry * shader;
};

/* ---------- prototypes */

extern void debug_screen_shaders(s_screen_effect_shader_sample_result * sample_result);
extern void render_screen_shaders(
    s_screen_effect_shader_sample_result * sample_result,
    long layer,
    e_surface target_surface,
    e_surface source_surface,
    real_rectangle2d const * bounds);
extern float screen_shader_context_function_callback(long context, long function_name, long entry_point);

/* ---------- globals */

extern bool g_render_debug_screen_shaders;

/* ---------- public code */

#endif // __SCREEN_SHADER_H__

