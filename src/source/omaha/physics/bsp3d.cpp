/* ---------- headers */

#include <xtl.h>
#include <xboxmath.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\physics\bsp3d.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\bsp3d.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern float plane3d_distance_to_point_safe(XMVECTOR plane, XMVECTOR point);

template<typename t_bsp3d_types>
long bsp3d_nodes_test_point_internal(typename t_bsp3d_types::t_bsp const * bsp, long node_index, real_point3d const * point);

template<typename t_bsp3d_types>
long bsp3d_super_nodes_test_point_internal(typename t_bsp3d_types::t_bsp const * bsp, long super_node_index, real_point3d const * point);

template<typename t_bsp3d_types>
long bsp3d_test_point_internal(typename t_bsp3d_types::t_bsp const * bsp, real_point3d const * point);

template<typename t_bsp3d_types>
long bsp3d_clip_line_to_leaves_internal(
    typename t_bsp3d_types::t_bsp const * bsp,
    long node_index,
    real_point3d const * p0,
    real_point3d const * p1,
    void (*handler)(real_point3d const *, real_point3d const *, long, void *),
    void * user_data);

template<typename t_bsp3d_types>
plane3d * bsp3d_get_plane_from_designator_internal(typename t_bsp3d_types::t_bsp const * bsp, long plane_designator, bool flipped, plane3d * result);

/* ---------- globals */

/* ---------- public code */

long bsp3d_test_point(c_bsp3d_reference bsp, real_point3d const * point)
{
    if (bsp.get_small_bsp() != NULL)
    {
        return bsp3d_test_point_internal<s_small_bsp3d_types>(bsp.get_small_bsp(), point);
    }
    else
    {
        return bsp3d_test_point_internal<s_large_bsp3d_types>(bsp.get_large_bsp(), point);
    }
}

long bsp3d_clip_line_to_leaves(
    c_bsp3d_reference bsp,
    long node_index,
    real_point3d const * p0,
    real_point3d const * p1,
    void (*handler)(real_point3d const *, real_point3d const *, long, void *),
    void * user_data)
{
    if (bsp.get_small_bsp() != NULL)
    {
        return bsp3d_clip_line_to_leaves_internal<s_small_bsp3d_types>(bsp.get_small_bsp(), node_index, p0, p1, handler, user_data);
    }
    else
    {
        return bsp3d_clip_line_to_leaves_internal<s_large_bsp3d_types>(bsp.get_large_bsp(), node_index, p0, p1, handler, user_data);
    }
}

plane3d * bsp3d_get_plane_from_designator(bsp3d const * bsp, long plane_designator, bool flipped, plane3d * plane)
{
    return bsp3d_get_plane_from_designator_internal<s_small_bsp3d_types>(bsp, plane_designator, flipped, plane);
}

plane3d * bsp3d_get_plane_from_designator(large_bsp3d const * bsp, long plane_designator, bool flipped, plane3d * plane)
{
    return bsp3d_get_plane_from_designator_internal<s_large_bsp3d_types>(bsp, plane_designator, flipped, plane);
}

long bsp3d_kd_plane_dimension_index_get(plane3d const * plane)
{
    long zero_count = 0;
    long non_zero_index = NONE;

    for (long dimension_index = 0; dimension_index < 3; dimension_index++)
    {
        if (plane->n.n[dimension_index] == 0.0f)
        {
            zero_count++;
        }
        else if ((plane->n.n[dimension_index] >= 0.0f ? plane->n.n[dimension_index] : -plane->n.n[dimension_index]) == 1.0f)
        {
            non_zero_index = dimension_index;
        }
    }

    return zero_count == 2 ? non_zero_index : NONE;
}

float plane3d_distance_to_point_safe(plane3d const * plane, real_point3d const * point)
{
    return plane3d_distance_to_point_safe(
        XMLoadFloat4(reinterpret_cast<XMFLOAT4 const *>(plane)),
        XMVectorSetW(XMLoadFloat3(reinterpret_cast<XMFLOAT3 const *>(point)), 0.0f));
}

/* ---------- private code */

template<typename t_bsp3d_types>
long bsp3d_nodes_test_point_internal(typename t_bsp3d_types::t_bsp const * bsp, long node_index, real_point3d const * point)
{
    do
    {
        typename t_bsp3d_types::t_node const * node = t_bsp3d_types::bsp3d_get_node(bsp, t_bsp3d_types::bsp3d_node_index_from_child_index(node_index));
        plane3d const * plane = t_bsp3d_types::bsp3d_get_plane(bsp, static_cast<long>(node->plane_index));
        long child0 = node->get_child_index(false);
        long child1 = node->get_child_index(true);

        prefetch_memory(bsp->nodes.address, t_bsp3d_types::bsp3d_node_index_from_child_index(child0) * sizeof(typename t_bsp3d_types::t_node));
        prefetch_memory(bsp->nodes.address, t_bsp3d_types::bsp3d_node_index_from_child_index(child1) * sizeof(typename t_bsp3d_types::t_node));

        node_index = plane3d_distance_to_point_safe(plane, point) >= 0.0f ? child1 : child0;
    }
    while (t_bsp3d_types::bsp3d_child_index_is_node(node_index));

    return node_index != NONE ? t_bsp3d_types::bsp3d_leaf_index_from_child_index(node_index) : NONE;
}

template<typename t_bsp3d_types>
long bsp3d_super_nodes_test_point_internal(typename t_bsp3d_types::t_bsp const * bsp, long super_node_index, real_point3d const * point)
{
    long child_index;
    do
    {
        s_bsp3d_kd_super_node const * super_node = t_bsp3d_types::collision_bsp_get_bsp3d_super_node(bsp, super_node_index);
        long node_index = 0;

        for (long depth = 0; depth < k_bsp3d_kd_super_node_depth; depth++)
        {
            long dimension_index = bsp3d_kd_super_node_plane_dimension_index_get(super_node, node_index);
            float distance = point->n[dimension_index] - super_node->planes[node_index];
            bool above = distance >= 0.0f;
            node_index = bsp3d_kd_super_node_child_index_get(node_index, above);
        }

        child_index = super_node->child_indices[node_index];
        super_node_index = child_index;
    }
    while (!BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_LEAF_OR_BSP_NODE(child_index));

    assert_tag_debug_untracked_jul_11_2011(69, child_index!=k_super_node_unused_super_node_child_index);

    if (BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_LEAF(child_index))
    {
        child_index = BSP3D_KD_SUPER_NODE_CHILD_INDEX_TO_LEAF_CHILD_INDEX(child_index);
        return child_index != NONE ? t_bsp3d_types::bsp3d_leaf_index_from_child_index(child_index) : NONE;
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(79, BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_BSP_NODE(child_index));
        return bsp3d_nodes_test_point_internal<t_bsp3d_types>(bsp, BSP3D_KD_SUPER_NODE_CHILD_INDEX_TO_BSP_NODE_INDEX(child_index), point);
    }
}

template<typename t_bsp3d_types>
long bsp3d_test_point_internal(typename t_bsp3d_types::t_bsp const * bsp, real_point3d const * point)
{
    if (bsp->super_nodes.count == 0)
    {
        return bsp3d_nodes_test_point_internal<t_bsp3d_types>(bsp, 0, point);
    }
    else
    {
        return bsp3d_super_nodes_test_point_internal<t_bsp3d_types>(bsp, 0, point);
    }
}

template<typename t_bsp3d_types>
long bsp3d_clip_line_to_leaves_internal(
    typename t_bsp3d_types::t_bsp const * bsp,
    long node_index,
    real_point3d const * p0,
    real_point3d const * p1,
    void (*handler)(real_point3d const *, real_point3d const *, long, void *),
    void * user_data)
{
    long intersected_leaf_count = 0;
    typename t_bsp3d_types::t_node const * node = t_bsp3d_types::bsp3d_get_node(bsp, node_index);
    plane3d const * plane = t_bsp3d_types::bsp3d_get_plane(bsp, static_cast<long>(node->plane_index));
    real_point3d intersection;
    bool p0_flags[2];
    float p0_d;
    bool p1_flags[2];
    long child_index;

    p0_d = plane3d_distance_to_point(plane, p0);
    float p1_d = plane3d_distance_to_point(plane, p1);

    p0_flags[_bsp3d_plane_test_back] = p0_d < -0.000244140625f;
    p0_flags[_bsp3d_plane_test_front] = p0_d > 0.000244140625f;
    p1_flags[_bsp3d_plane_test_back] = p1_d < -0.000244140625f;
    p1_flags[_bsp3d_plane_test_front] = p1_d > 0.000244140625f;

    if ((p0_flags[_bsp3d_plane_test_back] && p1_flags[_bsp3d_plane_test_front])
        || (p0_flags[_bsp3d_plane_test_front] && p1_flags[_bsp3d_plane_test_back]))
    {
        vector3d p0p1;
        vector_from_points3d(p0, p1, &p0p1);

        float t;
        vector_intersect_plane3d(p0, &p0p1, plane, &t);
        assert_tag_debug_untracked_jul_11_2011(133, t>0.f && t<1.f);

        point_from_line3d(p0, &p0p1, t, &intersection);
    }

    for (child_index = 0; child_index < 2; child_index++)
    {
        if (p0_flags[child_index] || p1_flags[child_index] || (!p0_flags[!child_index] && !p1_flags[!child_index]))
        {
            real_point3d const * c0 = p0_flags[!child_index] ? &intersection : p0;
            real_point3d const * c1 = p1_flags[!child_index] ? &intersection : p1;

            if (t_bsp3d_types::bsp3d_child_index_is_leaf(node->get_child_index(child_index != 0)))
            {
                if (node->get_child_index(child_index != 0) != NONE)
                {
                    if (handler != NULL)
                    {
                        handler(c0, c1, t_bsp3d_types::bsp3d_leaf_index_from_child_index(node->get_child_index(child_index != 0)), user_data);
                    }
                    intersected_leaf_count++;
                }
            }
            else
            {
                intersected_leaf_count += bsp3d_clip_line_to_leaves_internal<t_bsp3d_types>(bsp, node->get_child_index(child_index != 0), c0, c1, handler, user_data);
            }
        }
    }

    return intersected_leaf_count;
}

template<typename t_bsp3d_types>
plane3d * bsp3d_get_plane_from_designator_internal(typename t_bsp3d_types::t_bsp const * bsp, long plane_designator, bool flipped, plane3d * result)
{
    plane3d const * plane = t_bsp3d_types::bsp3d_get_plane(bsp, plane_designator);
    if (flipped)
    {
        plane3d_negate(plane, result);
    }
    else
    {
        *result = *plane;
    }
    return result;
}
