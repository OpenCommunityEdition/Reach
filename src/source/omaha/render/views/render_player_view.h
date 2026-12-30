#ifndef __RENDER_PLAYER_VIEW_H__
#define __RENDER_PLAYER_VIEW_H__
#pragma once

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\cseries\location.h"

/* ---------- constants */

/* ---------- definitions */

struct s_rain_occlusion_parameter
{
    static vector3d const x_axis;
    static vector3d const y_axis;
    static vector3d const z_axis;
    union
    {
        struct
        {
    real occlusion_bias;
    real occlusion_scale;
    real occlusion_fade_start;
    real occlusion_fade_end;
    real occlusion_height;
        };
        struct
        {
            real_point3d origin;
            float depth;
            float width;
        };
    };
    long map_resolution;
    s_cluster_reference cluster_reference;
};

/* ---------- prototypes */

/* ---------- globals */

extern s_rain_occlusion_parameter occlusion_settings;

/* ---------- public code */

#endif // __RENDER_PLAYER_VIEW_H__

