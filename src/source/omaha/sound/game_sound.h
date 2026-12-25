#pragma once
#ifndef __GAME_SOUND_H__
#define __GAME_SOUND_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_sound_azimuth_image
{
    float start_angle;
    float end_angle;
    float scale;
    float unused;
};

static s_sound_azimuth_image const k_indentity_azimuth_image =
{
    0.0f,
    k_2pi,
    1.0f,
    0.0f
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

enum e_campaign_unspatialized_sound
{
    _campaign_unspatialized_sound_0 = 0,
    _campaign_unspatialized_sound_1 = 1,
    _campaign_unspatialized_sound_2 = 2,
    _campaign_unspatialized_sound_3 = 3,
};

extern long unspatialized_campaign_impulse_sound_new(e_campaign_unspatialized_sound sound, float volume);

#endif // __GAME_SOUND_H__
