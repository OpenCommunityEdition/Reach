#ifndef __LIGHT_DEFINITIONS_H__
#define __LIGHT_DEFINITIONS_H__
#pragma once

/* ---------- headers */

#include "omaha\math\function_definitions.h"

/* ---------- constants */

/* ---------- definitions */

struct light_function
{
    long input_variable;
    long range_variable;
    short output_modifier;
    long output_modifier_input;
    c_function_definition mapping;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIGHT_DEFINITIONS_H__

