#pragma once
#ifndef __EFFECT_DEFINITIONS_H__
#define __EFFECT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    EFFECT_DEFINITION_TAG = 'effe',
};

static float const k_instant_event_duration = 1.0f / 30.0f;
static float const k_longer_than_instant_event_duration = k_instant_event_duration * (1.0f + k_real_epsilon);

/* ---------- definitions */

struct effect_definition
{
    unsigned long flags;
    long fixed_random_seed;
    float restart_if_within;
    float continue_if_within;
    float death_delay;
    short loop_start_event_index;
    short local_locations[2];
    char priority;
    unsigned char pad_1B;
    float runtime_danger_radius;
    s_tag_block locations;
    s_tag_block events;
    s_tag_block looping_sounds;
    float always_play_distance;
    float never_play_distance;
    float runtime_lightprobe_death_delay;
    float runtime_local_space_death_delay;
    s_tag_block conical_distribution;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EFFECT_DEFINITIONS_H__

