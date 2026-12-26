/* ---------- headers */

#include "omaha\models\model_skinning.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_resource_definitions.h"
#include "omaha\models\render_model_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\bsp3d.h"
#include "omaha\profiler\profiler.h"
#include "omaha\tag_files\tag_groups.h"

#include <ppcintrinsics.h>
#include <string.h>
#include <vectorintrinsics.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void model_skinning_matrix_from_real_matrix4x3s(
    real_matrix4x3 const * __restrict a,
    real_matrix4x3 const * __restrict b,
    s_model_skinning_matrix * __restrict result);

void model_skinning_matrix_from_real_matrix4x3s_vmx(
    real_matrix4x3 const * __restrict a,
    real_matrix4x3 const * __restrict b,
    s_model_skinning_matrix * __restrict result);

void real_matrix4x3_from_model_skinning_matrix(
    real_matrix4x3 * result,
    s_model_skinning_matrix const * matrix);

/* ---------- globals */

bool debug_render_model_skinning_disable = false;

/* ---------- private helpers */

#define VERTEX_TYPE_IS_RIGID(vertex_type) ((vertex_type) == _vertex_type_rigid || (vertex_type) == _vertex_type_rigid_compressed)

#define LOAD_UNALIGNED_VECTOR4(address) \
    __vor(__lvlx((address), 0), __lvrx((address), 16))

#define STORE_UNALIGNED_VECTOR4(value, address, offset) \
    do { \
        __stvlx((value), (address), (offset)); \
        __stvrx((value), static_cast<unsigned char *>(static_cast<void *>(address)) + (offset), 16); \
    } while (0)

/* ---------- public code */

long render_model_get_skinning_matrix_count(
    long render_model_index,
    unsigned char const * region_mesh_indices)
{
    long result = 0;

    if (render_model_index != NONE)
    {
        render_model_definition const * render_model = static_cast<render_model_definition const *>(
            tag_get(RENDER_MODEL_DEFINITION_TAG, render_model_index));

        if (TEST_BIT(render_model->flags, _render_model_has_node_maps_bit))
        {
            result = 1;
        }
        else
        {
            result += render_model->nodes.count;
        }

        if (render_model->render_geometry.per_mesh_node_map.count > 0)
        {
#line 70 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\models\\model_skinning.cpp"
            assert(TEST_BIT(render_model->flags, _render_model_has_node_maps_bit));

            for (long region_index = 0; region_index < render_model->regions.count; region_index++)
            {
                if (region_mesh_indices[region_index] != k_render_model_section_invalid)
                {
                    long mesh_index = region_mesh_indices[region_index];
                    s_per_mesh_node_map const * mesh_node_map = static_cast<s_per_mesh_node_map const *>(
                        tag_block_get_element_with_size(
                            &render_model->render_geometry.per_mesh_node_map,
                            mesh_index,
                            sizeof(s_per_mesh_node_map)));

#line 82
                    assert(mesh_node_map->node_map.count>0 || !TEST_BIT(render_model->flags, _render_model_has_node_maps_bit));

                    result += mesh_node_map->node_map.count;
                }
            }

            if (render_model->instance_starting_mesh_index != NONE &&
                render_model->render_geometry.per_mesh_node_map.count > render_model->instance_starting_mesh_index)
            {
                s_per_mesh_node_map const * instance_mesh_node_map = static_cast<s_per_mesh_node_map const *>(
                    tag_block_get_element_with_size(
                        &render_model->render_geometry.per_mesh_node_map,
                        render_model->instance_starting_mesh_index,
                        sizeof(s_per_mesh_node_map)));
                result += instance_mesh_node_map->node_map.count;
            }
        }
    }

    return result;
}

long imposter_model_get_skinning_matrix_count(long imposter_model_index)
{
    long result = 0;

    if (imposter_model_index != NONE)
    {
        s_imposter_model_definition const * imposter_model = static_cast<s_imposter_model_definition const *>(
            tag_get(IMPOSTER_MODEL_DEFINITION_TAG, imposter_model_index));

        if (imposter_model->node_maps.count > 0)
        {
            result += imposter_model->node_maps.count;
        }
        else
        {
            result += 1;
        }
    }

    return result;
}

long render_model_get_skinning_size_in_bytes(long skinning_matrix_count)
{
    long result = 0;
    if (skinning_matrix_count > 0)
    {
        s_model_skinning model_skinning;
        long const k_header_size = sizeof(model_skinning) - sizeof(model_skinning.matrices);
        result = static_cast<long>(sizeof(model_skinning.matrices[0])) * skinning_matrix_count + k_header_size;
    }
    return result;
}

long render_model_build_skinning_for_base_nodes(
    long render_model_index,
    real_matrix4x3 const * object_node_matrices,
    s_model_skinning_matrix * base_node_matrices)
{
    render_model_definition const * __restrict render_model = static_cast<render_model_definition const *>(
        tag_get(RENDER_MODEL_DEFINITION_TAG, render_model_index));

    if (debug_render_model_skinning_disable)
    {
        for (long node_index = 0; node_index < render_model->nodes.count; node_index++)
        {
            render_model_node const * node = static_cast<render_model_node const *>(
                tag_block_get_element_with_size(&render_model->nodes, node_index, sizeof(render_model_node)));
            real_matrix4x3 root_to_world;
            real_matrix4x3 temp_matrix;

            matrix4x3_translation(&root_to_world, &object_node_matrices->position);
            matrix4x3_from_point_and_quaternion(&temp_matrix, &node->default_translation, &node->default_rotation);
            model_skinning_matrix_from_real_matrix4x3s(&root_to_world, &temp_matrix, &base_node_matrices[node_index]);
        }
    }
    else
    {
        render_model_node const * node = static_cast<render_model_node const *>(
            tag_block_get_element_with_size(&render_model->nodes, 0, sizeof(render_model_node)));

        for (long node_index = 0; node_index < render_model->nodes.count; node_index++)
        {
            prefetch_memory(&node[node_index], 128);
            prefetch_memory(&object_node_matrices[node_index], 128);
            model_skinning_matrix_from_real_matrix4x3s(
                &object_node_matrices[node_index],
                &node[node_index].default_inverse_matrix,
                &base_node_matrices[node_index]);
        }
    }

    return render_model->nodes.count;
}

void render_model_build_skinning_for_node_map(
    long render_model_index,
    real_matrix4x3 const * object_node_matrices,
    s_model_node_map_node const * node_map,
    long node_map_count,
    s_model_skinning * skinning)
{
    render_model_definition const * render_model = static_cast<render_model_definition const *>(
        tag_get(RENDER_MODEL_DEFINITION_TAG, render_model_index));
    render_model_node const * nodes = static_cast<render_model_node const *>(
        tag_block_get_element_with_size(&render_model->nodes, 0, sizeof(render_model_node)));

    skinning->base_node_matrix_count = 0;
    skinning->region_count = 1;
    skinning->regions[0].first_matrix_index = 0;
    skinning->regions[0].matrix_count = static_cast<unsigned short>(node_map_count);
    skinning->instance_region.first_matrix_index = 0;
    skinning->instance_region.matrix_count = 0;

    if (node_map != NULL)
    {
        for (long node_map_index = 0; node_map_index < node_map_count; node_map_index++)
        {
            long object_node_index = node_map[node_map_index].base_node_index;

#line 204
            assert(VALID_INDEX(object_node_index, render_model->nodes.count));

            model_skinning_matrix_from_real_matrix4x3s(
                &object_node_matrices[object_node_index],
                &nodes[object_node_index].default_inverse_matrix,
                &skinning->matrices[node_map_index]);
        }
    }
    else
    {
        skinning->regions[0].matrix_count = 1;
        model_skinning_matrix_from_real_matrix4x3s(
            &object_node_matrices[0],
            &nodes[0].default_inverse_matrix,
            &skinning->matrices[0]);
    }
}

void render_model_build_skinning(
    long object_index,
    long render_model_index,
    real_matrix4x3 const * input_object_node_matrices,
    unsigned char const * region_mesh_indices,
    bool first_person,
    bool use_render_time_node_matrices,
    long expected_total_matrix_count,
    s_model_skinning * skinning)
{
    static long profile_id = profiler_add_new_definition(
        "render_object_build_skinning",
        2,
        "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\models\\model_skinning.cpp",
        226);
    long total_node_matrix_count;
    c_profile_instance profile(profile_id);
    if (g_profiler_collection_enabled)
    {
        profile.begin();
    }

    {
        real_matrix4x3 const * rendering_node_matrices;
        long base_node_matrix_count;
        render_model_definition const * render_model = static_cast<render_model_definition const *>(
            tag_get(RENDER_MODEL_DEFINITION_TAG, render_model_index));

#line 231
        assert(input_object_node_matrices);
#line 232
        assert(skinning);
#line 233
        assert(render_model_index!= NONE);

        rendering_node_matrices = input_object_node_matrices;
        if (!first_person && object_index != NONE && use_render_time_node_matrices && expected_total_matrix_count > 1)
        {
            rendering_node_matrices = object_compute_render_time_node_matrices(
                object_index,
                render_model_index,
                region_mesh_indices,
                input_object_node_matrices);
        }

        s_model_skinning_matrix base_node_matrix_storage[MAXIMUM_NODES_PER_MODEL];
        s_model_skinning_matrix * base_node_matrices;
        if (TEST_BIT(render_model->flags, _render_model_has_node_maps_bit))
        {
            base_node_matrices = base_node_matrix_storage;
        }
        else
        {
            base_node_matrices = skinning->matrices;
        }

        skinning->region_count = static_cast<unsigned short>(render_model->regions.count);

#line 262
        assert(render_model->nodes.count<=NUMBEROF(skinning->matrices));

        base_node_matrix_count = render_model_build_skinning_for_base_nodes(
            render_model_index,
            rendering_node_matrices,
            base_node_matrices);

        total_node_matrix_count = 0;
        if (TEST_BIT(render_model->flags, _render_model_has_node_maps_bit))
        {
            total_node_matrix_count = 0;
            skinning->matrices[total_node_matrix_count++] = base_node_matrices[0];
        }
        else
        {
            total_node_matrix_count = base_node_matrix_count;
        }
        skinning->base_node_matrix_count = static_cast<unsigned short>(total_node_matrix_count);

#line 292
        assert(VALID_COUNT(render_model->regions.count, NUMBEROF(skinning->regions)));

        for (long region_index = 0; region_index < render_model->regions.count; region_index++)
        {
            if (region_mesh_indices[region_index] != k_render_model_section_invalid)
            {
                long mesh_index = region_mesh_indices[region_index];
                s_render_geometry const * geometry = &render_model->render_geometry;
                s_mesh const * mesh = static_cast<s_mesh const *>(
                    tag_block_get_element_with_size(&geometry->meshes, mesh_index, sizeof(s_mesh)));

                if (geometry->per_mesh_node_map.count > 0)
                {
                    s_per_mesh_node_map const * mesh_node_map = static_cast<s_per_mesh_node_map const *>(
                        tag_block_get_element_with_size(&geometry->per_mesh_node_map, mesh_index, sizeof(s_per_mesh_node_map)));
                    unsigned char const * node_map = static_cast<unsigned char const *>(mesh_node_map->node_map.address);
                    long local_node_index;

                    skinning->regions[region_index].first_matrix_index = static_cast<short>(total_node_matrix_count);
                    skinning->regions[region_index].matrix_count = static_cast<unsigned short>(mesh_node_map->node_map.count);

                    for (local_node_index = 0; local_node_index < mesh_node_map->node_map.count; local_node_index++)
                    {
                        long node_index = node_map[local_node_index];

#line 314
                        assert(total_node_matrix_count<NUMBEROF(skinning->matrices));

                        bool node_maps_bit = TEST_BIT(render_model->flags, _render_model_has_node_maps_bit) != 0;

#line 316
                        assert(!node_maps_bit || VALID_INDEX(node_index, NUMBEROF(base_node_matrix_storage)));
#line 317
                        assert(node_maps_bit || VALID_INDEX(node_index, NUMBEROF(skinning->matrices)));

                        skinning->matrices[total_node_matrix_count++] = base_node_matrices[node_index];
                    }
                }
                else
                {
#line 324
                    assert(!TEST_BIT(render_model->flags, _render_model_has_node_maps_bit));

                    bool rigid = mesh->rigid_node_index != k_render_model_section_invalid;

#line 327
                    assert(rigid==VERTEX_TYPE_IS_RIGID(mesh->vertex_type));

                    skinning->regions[region_index].first_matrix_index = static_cast<short>(rigid ? mesh->rigid_node_index : 0);
                    skinning->regions[region_index].matrix_count = static_cast<unsigned short>(rigid ? 1 : render_model->nodes.count);
                }
            }
            else
            {
                skinning->regions[region_index].first_matrix_index = 0;
                skinning->regions[region_index].matrix_count = 0;
            }
        }

        if (render_model->instance_starting_mesh_index != NONE &&
            render_model->render_geometry.per_mesh_node_map.count > render_model->instance_starting_mesh_index)
        {
            s_per_mesh_node_map const * instance_mesh_node_map = static_cast<s_per_mesh_node_map const *>(
                tag_block_get_element_with_size(
                    &render_model->render_geometry.per_mesh_node_map,
                    render_model->instance_starting_mesh_index,
                    sizeof(s_per_mesh_node_map)));

            skinning->instance_region.first_matrix_index = static_cast<short>(total_node_matrix_count);
            skinning->instance_region.matrix_count = static_cast<unsigned short>(instance_mesh_node_map->node_map.count);

            for (long local_node_index = 0; local_node_index < instance_mesh_node_map->node_map.count; local_node_index++)
            {
                unsigned char const * node_map_real_node_index = static_cast<unsigned char const *>(
                    tag_block_get_element_with_size(
                        &instance_mesh_node_map->node_map,
                        local_node_index,
                        sizeof(unsigned char)));

#line 352
                assert(total_node_matrix_count<NUMBEROF(skinning->matrices));
#line 353
                assert(*node_map_real_node_index<base_node_matrix_count);

                skinning->matrices[total_node_matrix_count++] = base_node_matrices[*node_map_real_node_index];
            }
        }
        else
        {
            skinning->instance_region.first_matrix_index = 0;
            skinning->instance_region.matrix_count = 0;
        }

#line 365
        assert(total_node_matrix_count==expected_total_matrix_count);
    }
}

s_model_skinning_matrix const * model_skinning_get_region_matrices(
    s_model_skinning const * skinning,
    long region_index,
    long * count)
{
#line 376
    assert(skinning);
#line 377
    assert(region_index>=0 && region_index<NUMBEROF(skinning->regions));
#line 378
    assert(count);

    *count = skinning->regions[region_index].matrix_count;
    return &skinning->matrices[skinning->regions[region_index].first_matrix_index];
}

s_model_skinning_matrix const * model_skinning_get_rigid_region_matrix(
    s_model_skinning const * skinning,
    long region_index)
{
#line 390
    assert(skinning);
#line 391
    assert(region_index>=0 && region_index<NUMBEROF(skinning->regions));
#line 393
    assert(skinning->regions[region_index].matrix_count==1);

    return &skinning->matrices[skinning->regions[region_index].first_matrix_index];
}

s_model_skinning_matrix const * model_skinning_get_region_node_matrix(
    s_model_skinning const * skinning,
    long region_index,
    long region_node_index,
    real_matrix4x3 * result)
{
    s_model_skinning_matrix const * matrix = NULL;

#line 406
    assert(skinning);
#line 407
    assert(region_node_index>=0 && region_node_index<skinning->regions[region_index].matrix_count);

    matrix = &skinning->matrices[skinning->regions[region_index].first_matrix_index + region_node_index];
    if (result != NULL)
    {
        real_matrix4x3_from_model_skinning_matrix(result, matrix);
    }
    return matrix;
}

s_model_skinning_matrix const * model_skinning_get_instance_node_matrix(
    s_model_skinning const * skinning,
    long node_index,
    real_matrix4x3 * result)
{
    s_model_skinning_matrix const * matrix = NULL;

#line 426
    assert(skinning);

    if (skinning->instance_region.matrix_count > 0)
    {
#line 430
        assert(node_index>=0 && node_index<skinning->instance_region.matrix_count);

        matrix = &skinning->matrices[skinning->instance_region.first_matrix_index + node_index];
        if (result != NULL)
        {
            real_matrix4x3_from_model_skinning_matrix(result, matrix);
        }
    }
    else
    {
        matrix = model_skinning_get_node_matrix(skinning, node_index, result);
    }
    return matrix;
}

s_model_skinning_matrix const * model_skinning_get_node_matrix(
    s_model_skinning const * skinning,
    long node_index,
    real_matrix4x3 * result)
{
    s_model_skinning_matrix const * matrix = NULL;

#line 453
    assert(skinning);
#line 454
    assert(node_index>=0 && node_index<skinning->base_node_matrix_count);

    matrix = &skinning->matrices[node_index];
    if (result != NULL)
    {
        real_matrix4x3_from_model_skinning_matrix(result, matrix);
    }
    return matrix;
}

s_model_skinning_matrix * model_skinning_get_node_matrix_modifiable(
    s_model_skinning * skinning,
    long node_index,
    real_matrix4x3 * result)
{
    s_model_skinning_matrix * matrix = NULL;

#line 473
    assert(skinning);
#line 474
    assert(node_index>=0 && node_index<skinning->base_node_matrix_count);

    matrix = &skinning->matrices[node_index];
    if (result != NULL)
    {
        real_matrix4x3_from_model_skinning_matrix(result, matrix);
    }
    return matrix;
}

void model_skinning_inverse_transform_normal(
    s_model_skinning const * skinning,
    long node_index,
    vector3d const * normal,
    vector3d * result)
{
    real_matrix4x3 node_matrix;

#line 494
    assert(skinning);
#line 495
    assert(node_index>=0 && node_index<skinning->base_node_matrix_count);
#line 496
    assert(normal);
#line 497
    assert(result);

    model_skinning_get_node_matrix(skinning, node_index, &node_matrix);
    matrix4x3_inverse_transform_normal(&node_matrix, normal, result);
}

void model_skinning_inverse_transform_point(
    s_model_skinning const * skinning,
    long node_index,
    real_point3d const * point,
    real_point3d * result)
{
    real_matrix4x3 node_matrix;

#line 513
    assert(skinning);
#line 514
    assert(node_index>=0 && node_index<skinning->base_node_matrix_count);
#line 515
    assert(point);
#line 516
    assert(result);

    model_skinning_get_node_matrix(skinning, node_index, &node_matrix);
    matrix4x3_inverse_transform_point(&node_matrix, point, result);
}

void model_skinning_transform_normal(
    s_model_skinning const * skinning,
    long node_index,
    vector3d const * normal,
    vector3d * result)
{
    real_matrix4x3 node_matrix;

#line 532
    assert(skinning);
#line 533
    assert(node_index>=0 && node_index<skinning->base_node_matrix_count);
#line 534
    assert(normal);
#line 535
    assert(result);

    model_skinning_get_node_matrix(skinning, node_index, &node_matrix);
    matrix4x3_transform_normal(&node_matrix, normal, result);
}

void model_skinning_transform_point(
    s_model_skinning const * skinning,
    long node_index,
    real_point3d const * point,
    real_point3d * result)
{
    real_matrix4x3 node_matrix;

#line 551
    assert(skinning);
#line 552
    assert(node_index>=0 && node_index<skinning->base_node_matrix_count);
#line 553
    assert(point);
#line 554
    assert(result);

    model_skinning_get_node_matrix(skinning, node_index, &node_matrix);
    matrix4x3_transform_point(&node_matrix, point, result);
}

void model_skinning_build_blended_matrix(
    s_model_skinning const * skinning,
    unsigned char const * node_indices,
    float const * node_weights,
    long node_index_count,
    real_matrix4x3 * result)
{
    long node_num;
    __declspec(align(16)) s_model_skinning_matrix blended_matrix;

#line 572
    assert(skinning);
#line 573
    assert(node_indices);
#line 574
    assert(node_weights);
#line 575
    assert(node_index_count>0);
#line 576
    assert(result);

    memset(&blended_matrix, 0, sizeof(blended_matrix));

    for (node_num = 0; node_num < node_index_count; node_num++)
    {
        float node_weight = node_weights[node_num];

        if (node_weight != 0.0f)
        {
            long node_index = node_indices[node_num];

#line 588
            assert(node_index>=0 && node_index<skinning->base_node_matrix_count);
#line 589
            assert(node_weight>=0.0f && node_weight<=1.0f);

            offset_vector4d(&blended_matrix.x, &skinning->matrices[node_index].x, node_weight, &blended_matrix.x);
            offset_vector4d(&blended_matrix.y, &skinning->matrices[node_index].y, node_weight, &blended_matrix.y);
            offset_vector4d(&blended_matrix.z, &skinning->matrices[node_index].z, node_weight, &blended_matrix.z);
        }
    }

    real_matrix4x3_from_model_skinning_matrix(result, &blended_matrix);
}

/* ---------- private code */

void model_skinning_matrix_from_real_matrix4x3s(
    real_matrix4x3 const * __restrict a,
    real_matrix4x3 const * __restrict b,
    s_model_skinning_matrix * __restrict result)
{
    model_skinning_matrix_from_real_matrix4x3s_vmx(a, b, result);
}

void model_skinning_matrix_from_real_matrix4x3s_vmx(
    real_matrix4x3 const * __restrict a,
    real_matrix4x3 const * __restrict b,
    s_model_skinning_matrix * __restrict result)
{
    __vector4 a_translation, b_last_row;
    __vector4 a_left_xyz, a_up_vector, a_offset;
    __vector4 b_packed_left, b_up_data;

    __vector4 b_fj, b_f_k;
    __vector4 b_left_x_splat, b_lj, b_axis_y_k;
    __vector4 b_up_x, b_uj, splat_b_up_k;
    __vector4 b_position_x_vector, b_position_y, bpz;

    __vector4 forward_term, forward_ij, forward_xyz;
    __vector4 partial_up, position_two_terms;
    __vector4 position_first, rotated_position;
    __vector4 scale_of_a, b_matrix_scale, result_scale;
    __vector4 left_forward_term, left_partial, left_sum;
    __vector4 composed_up;
    __vector4 scaled_forward_column, final_left_vector, scaled_up, result_position;

    __vector4 a_scale_forward_packed = LOAD_UNALIGNED_VECTOR4(a);
    a_translation = LOAD_UNALIGNED_VECTOR4(&a->up.k);
    __vector4 b_scale_forward_packed = LOAD_UNALIGNED_VECTOR4(b);
    b_last_row = LOAD_UNALIGNED_VECTOR4(&b->up.k);
    b_packed_left = LOAD_UNALIGNED_VECTOR4(&b->left);
    b_up_data = LOAD_UNALIGNED_VECTOR4(&b->up);

    __vector4 a_axis_x = __vpermwi(a_scale_forward_packed, VPERMWI_CONST(1, 2, 3, 0));
    a_left_xyz = LOAD_UNALIGNED_VECTOR4(&a->left);
    a_up_vector = LOAD_UNALIGNED_VECTOR4(&a->up);
    a_offset = __vpermwi(a_translation, VPERMWI_CONST(1, 2, 3, 0));

    __vector4 b_forward_i_broadcast = __vspltw(b_scale_forward_packed, 1);
    b_fj = __vspltw(b_scale_forward_packed, 2);
    b_f_k = __vspltw(b_scale_forward_packed, 3);
    b_left_x_splat = __vspltw(b_packed_left, 0);
    b_lj = __vspltw(b_packed_left, 1);
    b_axis_y_k = __vspltw(b_packed_left, 2);
    b_up_x = __vspltw(b_up_data, 0);
    b_uj = __vspltw(b_up_data, 1);
    splat_b_up_k = __vspltw(b_up_data, 2);
    b_position_x_vector = __vspltw(b_last_row, 1);
    b_position_y = __vspltw(b_last_row, 2);
    bpz = __vspltw(b_last_row, 3);

    scale_of_a = __vspltw(a_scale_forward_packed, 0);
    b_matrix_scale = __vspltw(b_scale_forward_packed, 0);
    result_scale = __vmulfp(scale_of_a, b_matrix_scale);

    forward_term = __vmulfp(a_axis_x, b_forward_i_broadcast);
    forward_ij = __vmaddfp(a_left_xyz, b_fj, forward_term);
    forward_xyz = __vmaddfp(a_up_vector, b_f_k, forward_ij);

    left_forward_term = __vmulfp(a_axis_x, b_left_x_splat);
    left_partial = __vmaddfp(a_left_xyz, b_lj, left_forward_term);
    left_sum = __vmaddfp(a_up_vector, b_axis_y_k, left_partial);

    __vector4 up_forward_term = __vmulfp(a_axis_x, b_up_x);
    partial_up = __vmaddfp(a_left_xyz, b_uj, up_forward_term);
    composed_up = __vmaddfp(a_up_vector, splat_b_up_k, partial_up);

    position_first = __vmulfp(a_axis_x, b_position_x_vector);
    position_two_terms = __vmaddfp(a_left_xyz, b_position_y, position_first);
    rotated_position = __vmaddfp(a_up_vector, bpz, position_two_terms);

    scaled_forward_column = __vmulfp(forward_xyz, result_scale);
    final_left_vector = __vmulfp(left_sum, result_scale);
    scaled_up = __vmulfp(composed_up, result_scale);
    result_position = __vmaddfp(rotated_position, scale_of_a, a_offset);

    __vector4 forward_up_hi = __vmrghw(scaled_forward_column, scaled_up);
    __vector4 left_position_hi_pair = __vmrghw(final_left_vector, result_position);
    __vector4 forward_up_lo = __vmrglw(scaled_forward_column, scaled_up);
    __vector4 low_left_position = __vmrglw(final_left_vector, result_position);

    __vector4 row0 = __vmrghw(forward_up_hi, left_position_hi_pair);
    __vector4 y_row = __vmrglw(forward_up_hi, left_position_hi_pair);
    __vector4 output_z = __vmrghw(forward_up_lo, low_left_position);

    STORE_UNALIGNED_VECTOR4(row0, result, 0);
    STORE_UNALIGNED_VECTOR4(y_row, result, 16);
    STORE_UNALIGNED_VECTOR4(output_z, result, 32);
}

void real_matrix4x3_from_model_skinning_matrix(
    real_matrix4x3 * result,
    s_model_skinning_matrix const * matrix)
{
#line 772
    assert(result);
#line 773
    assert(matrix);

    result->forward.i = matrix->x.i;
    result->left.i = matrix->x.j;
    result->up.i = matrix->x.k;
    result->forward.j = matrix->y.i;
    result->left.j = matrix->y.j;
    result->up.j = matrix->y.k;
    result->forward.k = matrix->z.i;
    result->left.k = matrix->z.j;
    result->up.k = matrix->z.k;
    result->position.x = matrix->x.l;
    result->position.y = matrix->y.l;
    result->position.z = matrix->z.l;
    result->scale = 1.0f;
}
