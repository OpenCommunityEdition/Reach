#ifndef __BSP3D_H__
#define __BSP3D_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_bsp3d_node_child_index_bits = 24,
    k_large_bsp3d_node_child_index_bits = 32,
    k_super_node_unused_super_node_child_index = 0,
    k_bsp3d_kd_super_node_depth = 4,
    k_bsp3d_kd_super_node_plane_count = 15,
    k_bsp3d_kd_super_node_child_count = 31,
    MAXIMUM_BSP3D_DEPTH = 128,
};

enum
{
    k_bsp3d_maximum_super_node_count = 2048,
    k_super_node_internal_node_levels = 4,
    k_super_node_node_count = 15,
    k_super_node_child_indices_count = 16,
};

enum
{
    _bsp3d_plane_test_back = 0,
    _bsp3d_plane_test_front,
    _bsp3d_plane_test_on,
};

#define BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_LEAF(child_index) (((child_index) & (1 << 31)) != 0)
#define BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_BSP_NODE(child_index) ((((child_index) & (1 << 30)) != 0) && (((child_index) & (1 << 31)) == 0))
#define BSP3D_KD_SUPER_NODE_CHILD_INDEX_IS_LEAF_OR_BSP_NODE(child_index) (((child_index) & 0xC0000000) != 0)
#define BSP3D_KD_SUPER_NODE_CHILD_INDEX_TO_LEAF_CHILD_INDEX(child_index) static_cast<long>(child_index)
#define BSP3D_KD_SUPER_NODE_CHILD_INDEX_TO_BSP_NODE_INDEX(child_index) ((child_index) & ~(1 << 30))

/* ---------- definitions */

struct bsp3d_node
{
    __int64 front_child : 24;
    __int64 back_child : 24;
    unsigned __int64 plane_index : 16;

    long get_child_index(bool above) const;
};

struct large_bsp3d_node
{
    long plane_index;
    long child_indices[2];

    long get_child_index(bool above) const;
};

struct s_bsp3d_kd_super_node
{
    union
    {
        s_static_array<float, k_bsp3d_kd_super_node_plane_count> planes;
        s_static_array<long, k_bsp3d_kd_super_node_child_count> child_indices;
    };
    unsigned long plane_dimensions;
};

struct bsp3d
{
    s_tag_block nodes;
    s_tag_block super_nodes;
    s_tag_block planes;
};

struct large_bsp3d
{
    s_tag_block nodes;
    s_tag_block super_nodes;
    s_tag_block planes;
};

class c_bsp3d_reference
{
public:
    c_bsp3d_reference(void);
    c_bsp3d_reference(bsp3d const * small_bsp, large_bsp3d const * large_bsp);
    long get_plane_count(void) const;
    plane3d const * get_plane_range(long first_plane_index, long plane_count) const;
    void get_node(long node_index, large_bsp3d_node * node) const;
    void invalidate(void);
private:
    bool is_small(void) const;
public:
    bool valid(void) const;
    long get_super_node_count(void) const;
    s_bsp3d_kd_super_node const * get_super_node(long super_node_index) const;
    bsp3d const * get_small_bsp(void) const;
    large_bsp3d const * get_large_bsp(void) const;
    long get_node_count(void) const;
    plane3d const * get_plane(long plane_index) const;

    void const * m_bsp;
    long m_reference_type;
};

struct s_small_bsp3d_types
{
    typedef bsp3d t_bsp;
    typedef bsp3d_node t_node;

    static bsp3d_node * bsp3d_get_node(bsp3d const * bsp, long node_index);
    static plane3d const * bsp3d_get_plane(bsp3d const * bsp, long plane_index);
    static s_bsp3d_kd_super_node const * collision_bsp_get_bsp3d_super_node(bsp3d const * bsp, long super_node_index);
    static bool bsp3d_child_index_is_leaf(long child_index);
    static long bsp3d_child_index_is_node(long child_index);
    static long bsp3d_leaf_index_from_child_index(long child_index);
    static long bsp3d_child_index_from_node_index(long node_index);
    static long bsp3d_node_index_from_child_index(long child_index);
    static long bsp3d_plane_designator(long plane_index, bool negated);
    static long bsp3d_plane_index(long plane_designator);
    static bool bsp3d_plane_is_negated(long plane_designator);
};

struct s_large_bsp3d_types
{
    typedef large_bsp3d t_bsp;
    typedef large_bsp3d_node t_node;

    static large_bsp3d_node * bsp3d_get_node(large_bsp3d const * bsp, long node_index);
    static plane3d const * bsp3d_get_plane(large_bsp3d const * bsp, long plane_index);
    static s_bsp3d_kd_super_node const * collision_bsp_get_bsp3d_super_node(large_bsp3d const * bsp, long super_node_index);
    static bool bsp3d_child_index_is_leaf(long child_index)
    {
        return (child_index & 0x80000000) != 0;
    }
    static long bsp3d_child_index_is_node(long child_index);
    static long bsp3d_leaf_index_from_child_index(long child_index);
    static long bsp3d_node_index_from_child_index(long child_index);
    static long bsp3d_child_index_from_node_index(long node_index);
    static long bsp3d_child_index_from_leaf_index(long leaf_index);
    static long bsp3d_plane_designator(long plane_index, bool negated);
    static long bsp3d_plane_index(long plane_designator);
    static bool bsp3d_plane_is_negated(long plane_designator);
};

/* ---------- prototypes */

extern long bsp3d_test_point(c_bsp3d_reference bsp, real_point3d const * point);
extern long bsp3d_clip_line_to_leaves(c_bsp3d_reference bsp, long node_index, real_point3d const * p0, real_point3d const * p1, void (*handler)(real_point3d const *, real_point3d const *, long, void *), void * user_data);
extern plane3d * bsp3d_get_plane_from_designator(bsp3d const * bsp, long plane_designator, bool flipped, plane3d * plane);
extern plane3d * bsp3d_get_plane_from_designator(large_bsp3d const * bsp, long plane_designator, bool flipped, plane3d * plane);
extern long bsp3d_kd_plane_dimension_index_get(plane3d const * plane);
extern long bsp3d_kd_super_node_plane_dimension_index_get(s_bsp3d_kd_super_node const * super_node, long node_index);
extern long bsp3d_kd_super_node_parent_index_get(long node_index);
extern long bsp3d_kd_super_node_child_index_get(long node_index, bool above);
extern float plane3d_distance_to_point_safe(plane3d const * plane, real_point3d const * point);

// external helpers declared in canonical headers (not yet filled in Reach)
extern bool vector_intersect_plane3d(real_point3d const * origin, vector3d const * direction, plane3d const * plane, float * t_out);
extern plane3d * plane3d_negate(plane3d const * plane, plane3d * result);
extern void prefetch_memory(void const * address, unsigned long offset);

#endif // __BSP3D_H__
