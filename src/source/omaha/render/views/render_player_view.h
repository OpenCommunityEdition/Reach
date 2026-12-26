#ifndef __RENDER_PLAYER_VIEW_H__
#define __RENDER_PLAYER_VIEW_H__
#pragma once

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_rain_occlusion_parameter
{
    real occlusion_bias;
    real occlusion_scale;
    real occlusion_fade_start;
    real occlusion_fade_end;
    real occlusion_height;
};

/* ---------- prototypes */

/* ---------- globals */

extern s_rain_occlusion_parameter occlusion_settings;

/* ---------- public code */

#endif // __RENDER_PLAYER_VIEW_H__

