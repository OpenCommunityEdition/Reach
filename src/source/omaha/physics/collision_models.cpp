#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\collision_models.cpp"

/* ---------- headers */

#include "omaha\physics\collision_models.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\matrix_math.h"
#include "omaha\models\model_definitions.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\bsp3d.h"
#include "omaha\physics\collision_bsp.h"
#include "omaha\physics\collision_features.h"
#include "omaha\physics\collision_model_definitions.h"
#include "omaha\tag_files\tag_groups.h"

#include <string.h>

/* ---------- constants */

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool collision_model_instance_new(collision_model_instance * instance, long object_index)
{
    object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, NONE));
    s_object_definition const * object_definition = static_cast<s_object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, object->object.definition_index));
    bool success = false;

    if (object_definition->model_definition_index != NONE)
    {
        s_model_definition const * model = static_cast<s_model_definition const *>(tag_get(MODEL_DEFINITION_TAG, object_definition->model_definition_index));

        if (model->collision_model.index != NONE)
        {
            collision_model_definition const * collision_model = static_cast<collision_model_definition const *>(tag_get(COLLISION_MODEL_DEFINITION_TAG, model->collision_model.index));
            long node_matrices_count;
            char * region_permutation_indices;
            long region_count;
            real_matrix4x3 const * node_matrices;

            object_get_region_information(object_index, &region_count, &region_permutation_indices, 0);
            node_matrices = object_get_node_matrices(object_index, &node_matrices_count);

            assert_tag_debug_untracked_jul_11_2011(43, region_count==model->runtime_regions.count);
            assert_tag_debug_untracked_jul_11_2011(44, node_matrices_count==model->runtime_nodes.count);

            instance->object_index = object_index;
            instance->model = model;
            instance->collision_model = collision_model;
            instance->region_permutation_indices = region_permutation_indices;
            instance->matrices = node_matrices;

            success = true;
        }
    }

    return success;
}

void collision_model_bsp_iterator_new(
    collision_model_bsp_iterator * iterator,
    s_model_definition const * model,
    collision_model_definition const * collision_model,
    char const * region_permutation_indices)
{
    assert_tag_debug_untracked_jul_11_2011(68, iterator);
    assert_tag_debug_untracked_jul_11_2011(69, collision_model);

    iterator->collision_model = collision_model;
    iterator->bsp_reference = static_cast<unsigned long>(NONE);

    if (region_permutation_indices == 0)
    {
        memset(iterator->collision_region_permutation_indices, 0, sizeof(iterator->collision_region_permutation_indices));
    }
    else if (model == 0)
    {
        memcpy(iterator->collision_region_permutation_indices, region_permutation_indices, sizeof(iterator->collision_region_permutation_indices));
    }
    else
    {
        long region_index;
        long region_count = MIN(MAXIMUM_REGIONS_PER_MODEL, model->runtime_regions.count);

        assert_tag_debug_untracked_jul_11_2011(90, model->runtime_regions.count <= MAXIMUM_REGIONS_PER_MODEL);

        memset(iterator->collision_region_permutation_indices, NONE, sizeof(iterator->collision_region_permutation_indices));

        for (region_index = 0; region_index < region_count; region_index++)
        {
            s_model_region const * region = static_cast<s_model_region const *>(tag_block_get_element_with_size(&model->runtime_regions, region_index, sizeof(s_model_region)));
            long permutation_index = region_permutation_indices[region_index];

            if (region->collision_region_index != NONE && permutation_index >= 0 && permutation_index < region->permutations.count)
            {
                s_model_permutation const * permutation = static_cast<s_model_permutation const *>(tag_block_get_element_with_size(&region->permutations, permutation_index, sizeof(s_model_permutation)));

                if (permutation->collision_permutation_index != NONE)
                {
                    assert_tag_debug_untracked_jul_11_2011(109, region->collision_region_index>=0 && region->collision_region_index<MAXIMUM_REGIONS_PER_MODEL);

                    iterator->collision_region_permutation_indices[region->collision_region_index] = permutation->collision_permutation_index;
                }
            }
        }
    }
}

bool collision_model_bsp_iterator_next(collision_model_bsp_iterator * iterator)
{
    long region_index;
    long permutation_index;
    long bsp_index;
    collision_model_region const * region;
    collision_model_permutation_block const * permutation;

    assert_tag_debug_untracked_jul_11_2011(128, iterator);

    if (iterator->bsp_reference == NONE)
    {
        region_index = NONE;
        permutation_index = NONE;
        bsp_index = NONE;
        region = 0;
        permutation = 0;
    }
    else
    {
        region_index = (iterator->bsp_reference >> 24) & 0xFF;
        permutation_index = (iterator->bsp_reference >> 16) & 0xFF;
        bsp_index = (iterator->bsp_reference >> 8) & 0xFF;
        region = static_cast<collision_model_region const *>(tag_block_get_element_with_size(&iterator->collision_model->regions, region_index, sizeof(collision_model_region)));
        permutation = static_cast<collision_model_permutation_block const *>(tag_block_get_element_with_size(&region->permutations, permutation_index, sizeof(collision_model_permutation_block)));
    }

    if (permutation != 0 && bsp_index + 1 < permutation->bsps.count)
    {
        bsp_index++;
    }
    else
    {
        while (true)
        {
            region_index = region_index == NONE ? 0 : region_index + 1;

            if (region_index < iterator->collision_model->regions.count)
            {
                region = static_cast<collision_model_region const *>(tag_block_get_element_with_size(&iterator->collision_model->regions, region_index, sizeof(collision_model_region)));

                assert_tag_debug_untracked_jul_11_2011(167, VALID_INDEX(region_index, NUMBEROF(iterator->collision_region_permutation_indices)));

                permutation_index = iterator->collision_region_permutation_indices[region_index];

                if (permutation_index >= 0 && permutation_index < region->permutations.count)
                {
                    permutation = static_cast<collision_model_permutation_block const *>(tag_block_get_element_with_size(&region->permutations, permutation_index, sizeof(collision_model_permutation_block)));

                    if (permutation->bsps.count > 0)
                    {
                        bsp_index = 0;
                        break;
                    }
                }
            }
            else
            {
                region_index = NONE;
                break;
            }
        }
    }

    if (region_index == NONE)
    {
        iterator->bsp_reference = static_cast<unsigned long>(NONE);
        iterator->bsp.invalidate();
    }
    else
    {
        collision_model_bsp const * model_bsp = static_cast<collision_model_bsp const *>(tag_block_get_element_with_size(&permutation->bsps, bsp_index, sizeof(collision_model_bsp)));
        c_collision_bsp_reference bsp(model_bsp);
        c_bsp3d_reference bsp3d = bsp.get_bsp3d_reference();

        assert_tag_debug_untracked_jul_11_2011(205, model_bsp->node_index>=0 && model_bsp->node_index<iterator->collision_model->nodes.count);
        assert_tag_debug_untracked_jul_11_2011(206, bsp3d.get_node_count()>0);

        iterator->bsp_reference = ((region_index & 0xFF) << 24) | ((permutation_index & 0xFF) << 16) | ((bsp_index & 0xFF) << 8) | (model_bsp->node_index & 0xFF);
        iterator->bsp = bsp;
    }

    return iterator->bsp.valid();
}

c_collision_bsp_reference collision_model_get_bsp(collision_model_instance const * instance, unsigned long bsp_reference)
{
    assert_tag_debug_untracked_jul_11_2011(223, instance);
    assert_tag_debug_untracked_jul_11_2011(224, instance->collision_model);
    assert_tag_debug_untracked_jul_11_2011(225, bsp_reference!=NONE);

    collision_model_region const * region = static_cast<collision_model_region const *>(tag_block_get_element_with_size(&instance->collision_model->regions, (bsp_reference >> 24) & 0xFF, sizeof(collision_model_region)));
    collision_model_permutation_block const * permutation = static_cast<collision_model_permutation_block const *>(tag_block_get_element_with_size(&region->permutations, (bsp_reference >> 16) & 0xFF, sizeof(collision_model_permutation_block)));
    collision_model_bsp const * bsp = static_cast<collision_model_bsp const *>(tag_block_get_element_with_size(&permutation->bsps, (bsp_reference >> 8) & 0xFF, sizeof(collision_model_bsp)));

    return c_collision_bsp_reference(bsp);
}

long collision_model_get_bsp_node_index(collision_model_instance const * instance, unsigned long bsp_reference)
{
    assert_tag_debug_untracked_jul_11_2011(240, instance);
    assert_tag_debug_untracked_jul_11_2011(241, instance->collision_model);
    assert_tag_debug_untracked_jul_11_2011(242, bsp_reference!=NONE);

    long node_index = bsp_reference & 0xFF;

    assert_tag_debug_untracked_jul_11_2011(245, node_index>=0 && node_index<instance->collision_model->nodes.count);

    return node_index;
}

bool collision_model_test_point(collision_model_instance const * instance, real_point3d const * point)
{
    collision_model_bsp_iterator iterator;

    collision_model_bsp_iterator_new(&iterator, instance->model, instance->collision_model, instance->region_permutation_indices);

    while (collision_model_bsp_iterator_next(&iterator))
    {
        real_point3d transformed_point;
        long node_index = iterator.bsp_reference & 0xFF;

        matrix4x3_inverse_transform_point(&instance->matrices[node_index], point, &transformed_point);

        if (bsp3d_test_point(iterator.bsp.get_bsp3d_reference(), &transformed_point) == NONE)
        {
            return true;
        }
    }

    return false;
}

bool collision_model_test_sphere(collision_model_instance const * instance, real_point3d const * center, float radius)
{
    collision_model_bsp_iterator iterator;

    collision_model_bsp_iterator_new(&iterator, instance->model, instance->collision_model, instance->region_permutation_indices);

    while (collision_model_bsp_iterator_next(&iterator))
    {
        real_matrix4x3 inverted_matrix;
        real_point3d transformed_center;
        long node_index = iterator.bsp_reference & 0xFF;

        matrix4x3_inverse(&instance->matrices[node_index], &inverted_matrix);
        matrix4x3_transform_point(&inverted_matrix, center, &transformed_center);

        float transformed_radius = inverted_matrix.scale * radius;
    }

    return false;
}

bool collision_model_test_vector(
    collision_model_instance const * instance,
    unsigned long flags,
    real_point3d const * point,
    vector3d const * vector,
    s_collision_materials_extant_flags const * materials_extant_flags,
    collision_model_test_vector_result * result)
{
    bool hit = false;
    collision_model_bsp_iterator iterator;

    result->bsp_result.t = k_real_max;

    collision_model_bsp_iterator_new(&iterator, instance->model, instance->collision_model, instance->region_permutation_indices);

    while (collision_model_bsp_iterator_next(&iterator))
    {
        real_point3d transformed_point;
        vector3d transformed_vector;
        long node_index = iterator.bsp_reference & 0xFF;

        matrix4x3_inverse_transform_point(&instance->matrices[node_index], point, &transformed_point);
        matrix4x3_inverse_transform_vector(&instance->matrices[node_index], vector, &transformed_vector);

        if (collision_bsp_test_vector(flags, iterator.bsp, materials_extant_flags, 0, 0, &transformed_point, &transformed_vector, result->bsp_result.t, &result->bsp_result))
        {
            result->bsp_reference = iterator.bsp_reference;
            result->node_index = static_cast<short>(node_index);
            result->region_index = static_cast<unsigned short>((iterator.bsp_reference >> 24) & 0xFF);
            hit = true;
        }
    }

    return hit;
}

bool collision_model_test_pill(
    collision_model_instance const * instance,
    real_point3d const * point,
    vector3d const * vector,
    float radius,
    collision_model_test_pill_result * result)
{
    bool hit = false;
    collision_model_bsp_iterator iterator;

    result->bsp_result.t = k_real_max;

    collision_model_bsp_iterator_new(&iterator, instance->model, instance->collision_model, instance->region_permutation_indices);

    while (collision_model_bsp_iterator_next(&iterator))
    {
        real_point3d transformed_point;
        real_matrix4x3 inverted_matrix;
        vector3d transformed_vector;
        long node_index = iterator.bsp_reference & 0xFF;

        matrix4x3_inverse(&instance->matrices[node_index], &inverted_matrix);
        matrix4x3_transform_point(&inverted_matrix, point, &transformed_point);
        matrix4x3_transform_vector(&inverted_matrix, vector, &transformed_vector);

        float transformed_radius = inverted_matrix.scale * radius;

        if (collision_bsp_test_pill(iterator.bsp, &transformed_point, &transformed_vector, transformed_radius, result->bsp_result.t, &result->bsp_result))
        {
            result->bsp_reference = iterator.bsp_reference;
            result->node_index = static_cast<short>(node_index);
            result->region_index = static_cast<unsigned short>((iterator.bsp_reference >> 24) & 0xFF);
            hit = true;
        }
    }

    return hit;
}

bool collision_model_get_features_in_sphere(
    collision_model_instance const * instance,
    real_point3d const * center,
    float radius,
    float height,
    float width,
    collision_feature_list * features)
{
    bool added_features = false;
    collision_model_bsp_iterator iterator;

    collision_model_bsp_iterator_new(&iterator, instance->model, instance->collision_model, instance->region_permutation_indices);

    while (collision_model_bsp_iterator_next(&iterator))
    {
        collision_bsp_test_sphere_result result;
        real_matrix4x3 inverted_matrix;
        real_point3d transformed_center;
        long node_index = iterator.bsp_reference & 0xFF;
        real_matrix4x3 const * matrix = &instance->matrices[node_index];

        matrix4x3_inverse(matrix, &inverted_matrix);
        matrix4x3_transform_point(&inverted_matrix, center, &transformed_center);

        float transformed_radius = inverted_matrix.scale * radius;

        if (collision_bsp_test_sphere(iterator.bsp, 0, 0, &transformed_center, transformed_radius, &result))
        {
            collision_bsp_get_features_in_sphere(iterator.bsp, &result, matrix, height, width, instance->object_index, iterator.bsp_reference, NONE, NONE, features);
            added_features = true;
        }
    }

    return added_features;
}

void render_debug_collision_model(collision_model_instance const * instance)
{
    collision_model_bsp_iterator iterator;

    collision_model_bsp_iterator_new(&iterator, instance->model, instance->collision_model, instance->region_permutation_indices);

    while (collision_model_bsp_iterator_next(&iterator))
    {
        if (iterator.bsp.get_surface_count() > 0 && iterator.bsp.get_edge_count() > 0 && iterator.bsp.get_vertex_count() > 0)
        {
            long node_index = iterator.bsp_reference & 0xFF;

            render_debug_collision_bsp(iterator.bsp, &instance->matrices[node_index], global_real_argb_green, 0, false, false);
        }
    }
}

/* ---------- private code */
