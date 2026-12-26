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
    float minute_time;
    float half_hour_time;
    float four_hour_time;
    float day_time;

    unsigned long minute_ticks;
    unsigned long half_hour_ticks;
    unsigned long four_hour_ticks;
    unsigned long day_ticks;
    unsigned long fixed_time;

    void init(void);
    void update(float elapsed_seconds);
};

/* ---------- prototypes */

/* ---------- globals */

extern s_render_time g_render_time;

/* ---------- public code */

#endif // __RENDER_TIME_H__
