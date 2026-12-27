#pragma once
#ifndef __COLLISION_MODELS_H__
#define __COLLISION_MODELS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\physics\collision_bsp.h"
#include "omaha\physics\collision_bsp_references.h"

/* ---------- constants */

/* ---------- definitions */

struct s_model_definition;
struct collision_model_definition;
struct collision_feature_list;
struct s_collision_materials_extant_flags;

struct collision_model_instance
{
    long object_index;                                  // 0x00
    s_model_definition const * model;                   // 0x04
    collision_model_definition const * collision_model; // 0x08
    char const * region_permutation_indices;            // 0x0C
    real_matrix4x3 const * matrices;                    // 0x10
};

struct collision_model_test_vector_result
{
    unsigned long bsp_reference;                        // 0x00
    short node_index;                                   // 0x04
    short region_index;                                 // 0x06
    c_collision_bsp_test_vector_result bsp_result;      // 0x08
};

struct collision_model_test_pill_result
{
    unsigned long bsp_reference;                        // 0x00
    short node_index;                                   // 0x04
    short region_index;                                 // 0x06
    collision_bsp_test_pill_result bsp_result;          // 0x08
};

struct collision_model_bsp_iterator
{
    collision_model_bsp_iterator(void)
    {
    }

    collision_model_definition const * collision_model; // 0x00
    char collision_region_permutation_indices[16];      // 0x04
    unsigned long bsp_reference;                        // 0x14
    c_collision_bsp_reference bsp;                      // 0x18
};

#define COLLISION_MODEL_BSP_REFERENCE_GET_NODE_INDEX(bsp_reference) ((bsp_reference) & 0xFF)

/* ---------- prototypes */

extern bool collision_model_instance_new(collision_model_instance * instance, long object_index);
extern void collision_model_bsp_iterator_new(collision_model_bsp_iterator * iterator, s_model_definition const * model, collision_model_definition const * collision_model, char const * region_permutation_indices);
extern bool collision_model_bsp_iterator_next(collision_model_bsp_iterator * iterator);
extern c_collision_bsp_reference collision_model_get_bsp(collision_model_instance const * instance, unsigned long bsp_reference);
extern long collision_model_get_bsp_node_index(collision_model_instance const * instance, unsigned long bsp_reference);
extern bool collision_model_test_point(collision_model_instance const * instance, real_point3d const * point);
extern bool collision_model_test_sphere(collision_model_instance const * instance, real_point3d const * center, float radius);
extern bool collision_model_test_vector(collision_model_instance const * instance, unsigned long flags, real_point3d const * point, vector3d const * vector, s_collision_materials_extant_flags const * materials_extant_flags, collision_model_test_vector_result * result);
extern bool collision_model_test_pill(collision_model_instance const * instance, real_point3d const * point, vector3d const * vector, float radius, collision_model_test_pill_result * result);
extern bool collision_model_get_features_in_sphere(collision_model_instance const * instance, real_point3d const * center, float radius, float height, float width, collision_feature_list * features);
extern void render_debug_collision_model(collision_model_instance const * instance);

/* ---------- globals */

/* ---------- public code */

#endif // __COLLISION_MODELS_H__

