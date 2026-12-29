#pragma once
#ifndef __MAIN_SCREENSHOT_H__
#define __MAIN_SCREENSHOT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_view_stack;
class c_player_view;
class c_camera_fx_values;

/* ---------- prototypes */

extern bool init_screenshot(short width, short height, char const * path_prefix);

extern bool screenshot_render(c_view_stack * view_stack, c_player_view * player_view, c_camera_fx_values * fx_values, long player_window_count);
extern bool screenshot_post_render(void);
extern float screenshot_get_frame_update_time_delta(void);
extern void clear_snapshot_settings(void);
extern void screenshot_get_object_imposter_settings(long * model_index, char * tag_name, char * base_filename);
extern bool screenshot_should_render_object_thumbnails(void);
extern void screenshot_get_object_thumbnail_settings(long * model_index, char * config_filename, char * output_filename);
extern bool screenshot_allow_antialias_blur(void);
extern void screenshot_get_scales(float * scale_x, float * scale_y);

/* ---------- globals */

/* ---------- public code */

#endif // __MAIN_SCREENSHOT_H__

