#pragma once
#ifndef __MULTIPLAYER_GAME_OBJECTS_BOUNDARY_H__
#define __MULTIPLAYER_GAME_OBJECTS_BOUNDARY_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_multiplayer_object_boundary_shape
{
    _multiplayer_object_boundary_shape_unused = 0,
    _multiplayer_object_boundary_shape_sphere = 1,
    _multiplayer_object_boundary_shape_cylinder = 2,
    _multiplayer_object_boundary_shape_box = 3,
    k_multiplayer_object_boundary_shape_count
};

float const k_multiplayer_object_boundary_dimension_scale = 0.1f;
float const k_maximum_multiplayer_object_boundary_dimension = 200.0f;

/* ---------- definitions */

struct s_multiplayer_object_boundary_shape_string_resolver
{
    static void to_string(e_multiplayer_object_boundary_shape value, c_static_string<64> * buffer);
};

class c_bitstream;

typedef c_enum<e_multiplayer_object_boundary_shape, char, _multiplayer_object_boundary_shape_unused, k_multiplayer_object_boundary_shape_count, s_multiplayer_object_boundary_shape_string_resolver> c_multiplayer_object_boundary_shape;

#pragma pack(push, 1)
struct s_multiplayer_object_boundary
{
    s_multiplayer_object_boundary(void)
    {
    }

    void initialize(void);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    bool lossy_compare_to(s_multiplayer_object_boundary const * other) const;
    bool build_update(s_multiplayer_object_boundary * update) const;
    void apply_update(s_multiplayer_object_boundary const * update);
    void apply_override_settings(s_multiplayer_object_boundary const * override_settings);

    float width_or_radius; // 0x0
    float box_length; // 0x4
    float positive_height; // 0x8
    float negative_height; // 0xC
    c_multiplayer_object_boundary_shape shape; // 0x10
};
#pragma pack(pop)

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MULTIPLAYER_GAME_OBJECTS_BOUNDARY_H__

