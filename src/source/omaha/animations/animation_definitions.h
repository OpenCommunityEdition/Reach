#pragma once
#ifndef __ANIMATION_DEFINITIONS_H__
#define __ANIMATION_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\animations\animation.h"
#include "omaha\math\real_math.h"
#include "omaha\animations\animation_id.h"
#include "omaha\animations\codecs\quantized_data_types.h"

/* ---------- constants */

enum e_animation_blend_screen_flags
{
    _animation_blend_screen_flag_use_yaw_pitch_bounds = 0,
    _animation_blend_screen_flag_use_object_space_override,
    _animation_blend_screen_flag_has_object_space_parent_nodes,
    k_animation_blend_screen_flag_count,
};
typedef c_flags_no_init<e_animation_blend_screen_flags, unsigned long, k_animation_blend_screen_flag_count> c_animation_blend_screen_flags;

/* ---------- definitions */

struct animation_aiming_screen_bounds
{
    float right_yaw_per_frame;
    float left_yaw_per_frame;
    short right_frame_count;
    short left_frame_count;
    float down_pitch_per_frame;
    float up_pitch_per_frame;
    short down_pitch_frame_count;
    short up_pitch_frame_count;
};

struct s_animation_node_mask
{
    long name;
    s_tag_block nodes;
    c_big_flags_typed_no_init<long, 256> node_flags;
};

struct s_animation_inheritance
{
    s_tag_reference inherited_graph;
    union
    {
    s_tag_block node_map;
        s_tag_block node_remap;
    };
    union
    {
    s_tag_block node_map_flags;
        s_tag_block node_remap_flags;
    };
    long inheritance_flags;
};

enum e_object_space_node_flags
{
    _object_space_node_flag_0 = 0,
    _object_space_node_flag_1,
    _object_space_node_flag_2,
    _object_space_node_flag_3,
    k_object_space_node_flag_count,
};

struct s_object_space_node_data
{
    short node_index;
    union
    {
    unsigned short component_flags;
        c_flags_no_init<e_object_space_node_flags, unsigned short, 4> flags;
    };
    c_quantized_orientation orientation;
};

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

