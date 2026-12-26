#pragma once
#ifndef __RENDER_WATER_DEFINITIONS_H__
#define __RENDER_WATER_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    RENDER_WATER_RIPPLE_TAG = 'rwrd',
};

/* ---------- definitions */

struct s_render_water_ripple_definition
{
    unsigned long flags;
    float initial_radius;
    float initial_amplitude;
    float spread_speed;
    float speed_bias;
    float position_random_range;
    float max_visibility_distance;
    float duration_max;
    float duration_min;
    float rise_period_ratio;
    short rise_function;
    short descend_function;
    float phase_revolution_speed;
    float phase_repeat_along_radius;
    float pattern_start_index;
    float pattern_end_index;
    short pattern_transition;
    unsigned char pad_3E[2];
    float foam_out_radius;
    float foam_fade_distance;
    float foam_duration;
    short foam_fade_function;
    unsigned char pad_4E[2];
};

/* ---------- prototypes */

/* ---------- globals */

extern struct s_tag_block_definition render_water_ripple_block;
extern struct s_tag_group render_water_ripple_group;

/* ---------- public code */

#endif // __RENDER_WATER_DEFINITIONS_H__

