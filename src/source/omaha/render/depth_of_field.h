#pragma once
#ifndef __DEPTH_OF_FIELD_H__
#define __DEPTH_OF_FIELD_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_observer_depth_of_field
{
    long flags;
    float near_focal_plane_distance;
    float far_focal_plane_distance;
    float focal_depth;
    float blur_amount;
};

struct s_depth_of_field
{
    static s_depth_of_field * get(void);
    static bool get_enabled(void);
    static float get_depth_of_field_blur_sigma(s_observer_depth_of_field const * dof);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEPTH_OF_FIELD_H__

