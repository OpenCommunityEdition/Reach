#pragma once
#ifndef __CHEAP_LIGHT_DEFINITIONS_H__
#define __CHEAP_LIGHT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\objects\light_definitions.h"

/* ---------- constants */

static unsigned long const k_cheap_light_definition_tag = 'gldf';

/* ---------- definitions */

struct s_cheap_light_definition
{
    light_function color;
    light_function intensity;
    light_function radius;
    float falloff;
    float closeup_fading_distance;
};

/* ---------- prototypes */

extern bool new_cheap_light_tag_proc(void * tag);
extern bool cheap_light_postprocess(long tag_index, bool for_editor);

/* ---------- globals */

/* ---------- public code */

#endif // __CHEAP_LIGHT_DEFINITIONS_H__

