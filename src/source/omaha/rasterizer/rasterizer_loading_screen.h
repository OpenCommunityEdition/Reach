#pragma once
#ifndef __RASTERIZER_LOADING_SCREEN_H__
#define __RASTERIZER_LOADING_SCREEN_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_rasterizer_loading_screen
{
public:
    static void stop(void);
    static bool active(void);
    static bool fading_out(void);
    static bool start_or_update_fade_out(bool fade_out);
    static void initialize(void);
    static void dispose(void);
    static void render(void);
    static void start(void);
    static bool suppress_render_scene(void);
    static void set_black_screen_delay_countdown(float seconds);
    static void set_completion_remainder(float remainder);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_LOADING_SCREEN_H__
