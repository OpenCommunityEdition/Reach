#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\bsp2d.cpp"

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "omaha\physics\bsp2d.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

template<typename t_bsp2d_types>
long bsp2d_test_point_node_offset_internal(typename t_bsp2d_types::t_bsp const * bsp, real_point2d const * point, long root_index);

template<typename t_bsp2d_types>
long bsp2d_test_point_internal(typename t_bsp2d_types::t_bsp const * bsp, real_point2d const * point, long child_index);

/* ---------- globals */

/* ---------- public code */

long bsp2d_test_point_node_offset(bsp2d const * bsp, real_point2d const * point, long root_index)
{
    return bsp2d_test_point_node_offset_internal<s_small_bsp2d_types>(bsp, point, root_index);
}

long bsp2d_test_point_node_offset(large_bsp2d const * bsp, real_point2d const * point, long root_index)
{
    return bsp2d_test_point_node_offset_internal<s_large_bsp2d_types>(bsp, point, root_index);
}

long bsp2d_test_point(bsp2d const * bsp, real_point2d const * point, long child_index)
{
    return bsp2d_test_point_internal<s_small_bsp2d_types>(bsp, point, child_index);
}

long bsp2d_test_point(large_bsp2d const * bsp, real_point2d const * point, long child_index)
{
    return bsp2d_test_point_internal<s_large_bsp2d_types>(bsp, point, child_index);
}

/* ---------- private code */

template<typename t_bsp2d_types>
long bsp2d_test_point_node_offset_internal(typename t_bsp2d_types::t_bsp const * bsp, real_point2d const * point, long root_index)
{
    if (t_bsp2d_types::bsp2d_child_index_is_node(root_index))
    {
        long root_node_index = t_bsp2d_types::bsp2d_node_index_from_child_index(root_index);
        long child = 0;

        do
        {
            root_node_index += t_bsp2d_types::bsp2d_node_index_from_child_index(child);

            typename t_bsp2d_types::t_node const * node = t_bsp2d_types::bsp2d_get_node(bsp, root_node_index);
            float d = plane2d_distance_to_point(&node->plane, point);

            child = node->child_indices[d >= 0.0f ? 1 : 0];
        }
        while (t_bsp2d_types::bsp2d_child_index_is_node(child));

        return child != NONE ? t_bsp2d_types::bsp2d_leaf_index_from_child_index(child) : NONE;
    }
    else
    {
        return root_index != NONE ? t_bsp2d_types::bsp2d_leaf_index_from_child_index(root_index) : NONE;
    }
}

template<typename t_bsp2d_types>
long bsp2d_test_point_internal(typename t_bsp2d_types::t_bsp const * bsp, real_point2d const * point, long child_index)
{
    while (t_bsp2d_types::bsp2d_child_index_is_node(child_index))
    {
        typename t_bsp2d_types::t_node const * node = t_bsp2d_types::bsp2d_get_node(bsp, t_bsp2d_types::bsp2d_node_index_from_child_index(child_index));
        float d = plane2d_distance_to_point(&node->plane, point);

        child_index = node->child_indices[d >= 0.0f ? 1 : 0];
    }

    return child_index != NONE ? t_bsp2d_types::bsp2d_leaf_index_from_child_index(child_index) : NONE;
}
