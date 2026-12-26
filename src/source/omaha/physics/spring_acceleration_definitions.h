#pragma once
#ifndef __SPRING_ACCELERATION_DEFINITIONS_H__
#define __SPRING_ACCELERATION_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\memory\wrapped_arrays.h"
/* ---------- constants */

/* ---------- definitions */

class c_function_definition;

struct s_spring_acceleration_linear_definition
{
    real acceleration_range;
    real inverse_acceleration_range;
    real world_acceleration_scale;
    c_opaque_data<c_function_definition, 20, 4> spring_damping;
    real velocity_domain;
    c_opaque_data<c_function_definition, 20, 4> spring_acceleration;
};

/* ---------- prototypes */

bool spring_acceleration_linear_postprocess(long tag_index, void * element, bool for_editor);
/* ---------- globals */

/* ---------- public code */

#endif // __SPRING_ACCELERATION_DEFINITIONS_H__

