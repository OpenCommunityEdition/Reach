#pragma once
#ifndef __RENDER_H__
#define __RENDER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_render_time
{
    float delta_time;
    float real_time_seconds;
    float game_time_seconds;
    float game_time_seconds_repeat;
};

/* ---------- prototypes */

extern void render_animate_exposure_fade_out(float seconds);

/* ---------- globals */

extern s_render_time g_render_time;

/* ---------- public code */

#endif // __RENDER_H__
