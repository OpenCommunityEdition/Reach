#ifndef __IMPACTS_H__
#define __IMPACTS_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_water_effects_state;

class c_impact
{
public:
    c_opaque_data<s_water_effects_state, 4100, 4> * get_water_effects(void);
};

/* ---------- prototypes */

extern long impacts_get_object_water_impact_index(long object_index);

/* ---------- globals */

extern __declspec(thread) s_data_array * g_impact_data;

/* ---------- public code */

#endif // __IMPACTS_H__

