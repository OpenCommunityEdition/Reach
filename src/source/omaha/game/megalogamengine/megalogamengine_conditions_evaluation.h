#pragma once
#ifndef __MEGALOGAMENGINE_CONDITIONS_EVALUATION_H__
#define __MEGALOGAMENGINE_CONDITIONS_EVALUATION_H__

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_conditions.h"

/* ---------- constants */

/* ---------- definitions */

class c_object_reference;
struct s_multiplayer_object_boundary_geometry_data;

/* ---------- prototypes */

extern bool perform_numeric_comparison(long value_a, long value_b, e_numeric_comparison comparison);
extern bool object_in_multiplayer_boundary(c_object_reference const * object, s_multiplayer_object_boundary_geometry_data const * geometry);

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_CONDITIONS_EVALUATION_H__

