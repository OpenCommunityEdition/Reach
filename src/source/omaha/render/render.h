#pragma once
#ifndef __RENDER_H__
#define __RENDER_H__

/* ---------- headers */

#include "graphicslib\render_globals.h"

/* ---------- constants */

/* ---------- definitions */

enum e_output_user_index;
struct s_render_fullscreen_text_context;
struct s_shader_extern_info;

struct s_render_time
{
    float delta_time;
    float real_time_seconds;
    float game_time_seconds;
    float game_time_seconds_repeat;
    float unknown_10;
    float unknown_14;
    float total_time_seconds;
    void update(float elapsed_time);
};

/* ---------- prototypes */
extern void render_exposure_set_environment_darken(float value);

extern void render_initialize(void);
extern void render_initialize_for_new_map(void);
extern void render_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask);
extern void render_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask);
extern void render_dispose_from_old_map(void);
extern void render_dispose(void);
extern void render_prepare_for_window(long player_window_index, e_output_user_index user_index);
extern void render_frame_begin(void);
extern void render_window_reset(e_output_user_index user_index);
extern void initialize_default_shader_extern_info(s_shader_extern_info * info);
extern void render_fullscreen_text(s_render_fullscreen_text_context const * context, bool game_has_crashed);
extern void render_animate_exposure_fade_out(float seconds);
extern bool screenshot_in_progress(void);

/* ---------- globals */

extern s_render_time g_render_time;

/* ---------- public code */

#endif // __RENDER_H__
