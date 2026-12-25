#pragma once
#ifndef __GROUNDED_FRICTION_DEFINITIONS_H__
#define __GROUNDED_FRICTION_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\function_definitions.h"

/* ---------- constants */

/* ---------- definitions */

struct s_grounded_friction_definition
{
    c_function_definition friction_function;
    float friction_start_time;
    float friction_stop_time;
    float maximum_slope_angle;
    float rolling_axis_ratio;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GROUNDED_FRICTION_DEFINITIONS_H__

