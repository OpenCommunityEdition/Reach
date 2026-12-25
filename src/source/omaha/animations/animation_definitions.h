#pragma once
#ifndef __ANIMATION_DEFINITIONS_H__
#define __ANIMATION_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\animations\animation.h"
#include "omaha\math\real_math.h"
#include "omaha\animations\animation_id.h"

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

class suspension_animation_iterator
{
public:
    suspension_animation_iterator(void);
    ~suspension_animation_iterator(void);
    void clear(void);

    long marker_name;                       // 0x00
    long region_name;                       // 0x04
    long destroyed_marker_name;             // 0x08
    long destroyed_region_name;             // 0x0C
    float offset;                           // 0x10
    float extension_distance;               // 0x14
    float compression_distance;             // 0x18
    float destroyed_offset;                 // 0x1C
    float destroyed_extension_distance;     // 0x20
    float destroyed_compression_distance;   // 0x24
    long suspension_index;                  // 0x28
    c_animation_id animation_id;            // 0x2C
    short subgraph;                         // 0x30
    short index;                            // 0x32
};

/* ---------- prototypes */

extern float convert_animation_frame_value_to_time_signature(float frame_value, float authored_rate);

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_DEFINITIONS_H__

