#pragma once
#ifndef __ANIMATION_DEFINITIONS_H__
#define __ANIMATION_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\animations\animation.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_animation_graph_node
{
    long name;
    short next_sibling_node_index;
    short first_child_node_index;
    short parent_node_index;
    unsigned char model_flags;
    unsigned char node_joint_flags;
    vector3d base_vector;
    real vector_range;
    real z_pos;
};

/* ---------- prototypes */

extern float convert_animation_frame_value_to_time_signature(float frame_value, float authored_rate);

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_DEFINITIONS_H__

