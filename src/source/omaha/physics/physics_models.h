#pragma once
#ifndef __PHYSICS_MODELS_H__
#define __PHYSICS_MODELS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_model_definition;
struct s_physics_model_definition;

struct s_physics_model_instance
{
    long object_index;                  // 0x00
    long havok_component_index;         // 0x04
    real_matrix4x3 object_matrix;       // 0x08
    long model_definition_index;        // 0x3C
    long physics_model_definition_index; // 0x40
    s_model_definition * model;         // 0x44
    s_physics_model_definition * physics_model; // 0x48
    char const * region_permutation_indices; // 0x4C
    real_matrix4x3 const * matrices;    // 0x50
};

/* ---------- prototypes */

extern bool physics_model_instance_new(s_physics_model_instance * instance, long object_index);
extern void render_debug_physics_shape(class hkpShape const * shape, real_matrix4x3 const * transform, union argb_color const * color);

/* ---------- globals */

/* ---------- public code */

#endif // __PHYSICS_MODELS_H__

