#pragma once
#ifndef __RENDER_TIME_H__
#define __RENDER_TIME_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_render_time
{
    float delta_time;
    float game_delta_time;
    float total_time;
    float game_time;
};

/* ---------- prototypes */

/* ---------- globals */

extern s_render_time g_render_time;

/* ---------- public code */

#endif // __RENDER_TIME_H__
