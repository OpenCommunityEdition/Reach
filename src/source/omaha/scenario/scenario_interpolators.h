#pragma once
#ifndef __SCENARIO_INTERPOLATORS_H__
#define __SCENARIO_INTERPOLATORS_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    k_maximum_scenario_interpolators = 32
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool scenario_interpolator_is_active(long interpolator_name);
extern void hs_interpolator_start(long interpolator_name);
extern void hs_interpolator_stop(long interpolator_name);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_INTERPOLATORS_H__

