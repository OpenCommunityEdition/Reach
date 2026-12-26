#pragma once
#ifndef __CAMERA_SHAKE_DEFINITIONS_H__
#define __CAMERA_SHAKE_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_camera_shake
{
    real shake_duration;
    c_function_definition mapping;
    real random_translation;
    real random_rotation;
    real wobble_function_period;
    real wobble_weight;
    short wobble_function;
    char animated_shake_playback;
    char animated_shake_weight;
    s_tag_reference animation_graph;
    long animation_name;
};

class c_camera_shake_struct_vtable
{
public:
    static bool postprocess_proc(long tag_index, void *address, bool new_tag);
};

/* ---------- prototypes */

bool camera_impulse_globals_on_new_proc(void *address);

/* ---------- globals */

/* ---------- public code */

#endif // __CAMERA_SHAKE_DEFINITIONS_H__

