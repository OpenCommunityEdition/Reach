#pragma once
#ifndef __WIND_H__
#define __WIND_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\scenario\wind_definitions.h"

/* ---------- constants */

/* ---------- definitions */

struct s_wind_values
{
    unsigned char pad_000[0x10];
    vector4d wind_constants[2];
};

/* ---------- prototypes */

extern s_wind_definition const * get_wind_definition(real_point3d const * point);
extern void setup_wind_constants(s_wind_definition const * definition, s_wind_values const * values);

/* ---------- globals */

/* ---------- public code */

#endif // __WIND_H__

