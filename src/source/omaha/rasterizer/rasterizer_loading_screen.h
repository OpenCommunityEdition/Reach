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
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_LOADING_SCREEN_H__
