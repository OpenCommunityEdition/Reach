#pragma once
#ifndef __PARTICLE_EMITTER_CUSTOM_SHAPES_H__
#define __PARTICLE_EMITTER_CUSTOM_SHAPES_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    PARTICLE_EMITTER_CUSTOM_POINTS_TAG = 'pecp',
};

/* ---------- definitions */

struct s_particle_emitter_custom_points
{
    enum { k_maximum_points = 32768 };

    struct s_point
    {
        short position_x;
        short position_y;
        short position_z;
        char normal_x;
        char normal_y;
        char normal_z;
        unsigned char correlation;
    };

    static s_particle_emitter_custom_points * get(long tag_index);

    s_tag_reference source_reference;
    vector3d compression_scale;
    vector3d compression_offset;
    s_tag_block points;
};

/* ---------- prototypes */

extern void particle_emitter_custom_points_import_callback(long tag_index, long argument_index, char * buffer, long buffer_size);

/* ---------- globals */

extern struct s_tag_reference_definition particle_emitter_custom_shape_reference;
extern struct s_tag_reference_definition particle_model_reference;
extern struct s_custom_tool_command_definition particle_emitter_custom_points_import_definition;
extern struct s_tag_block_definition particle_emitter_custom_points_block;
extern struct s_tag_group particle_emitter_custom_points_group;

/* ---------- public code */

#endif // __PARTICLE_EMITTER_CUSTOM_SHAPES_H__

