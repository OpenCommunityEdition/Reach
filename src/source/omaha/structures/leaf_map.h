#pragma once
#ifndef __LEAF_MAP_H__
#define __LEAF_MAP_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\math\real_math.h"
#include "omaha\physics\bsp3d.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    MAXIMUM_VERTICES_PER_LEAF_CONNECTION = 512,
    MAXIMUM_BSP3D_DEPTH = 128,
    k_vertices_per_quadrilateral_count = 4,
};

enum
{
    _leaf_map_remove_sliver_connections_bit = 0,
};

#define MAXIMUM_LEAVES_PER_BSP3D(is_large) ((is_large) ? 16 * (1 << (k_bsp3d_node_child_index_bits - 1)) : (1 << (k_bsp3d_node_child_index_bits - 1)))
#define MAXIMUM_FACES_PER_MAP_LEAF (1024 * 1024)
#define MAXIMUM_CONNECTIONS_PER_MAP_LEAF (1024 * 1024)
#define MAXIMUM_CONNECTIONS_PER_LEAF_MAP (1024 * 1024 * 1024)

/* ---------- definitions */

struct leaf_map
{
    long unused;
    s_tag_block leaves;
    s_tag_block connections;
};

struct map_leaf_face
{
    long node_index;
    s_tag_block vertices;
};

struct map_leaf
{
    s_tag_block faces;
    s_tag_block connection_designators;
};

struct leaf_connection
{
    long plane_index;
    long leaf_indices[2];
    s_tag_block vertices;
    float area;
};

struct leaf_map_input_data
{
    unsigned long flags;
    long bsp3d_node_count;
    large_bsp3d_node const * bsp3d_nodes;
    long bsp3d_plane_count;
    plane3d const * bsp3d_planes;
    long leaf_count;
    real_rectangle3d world_bounds;
};

struct build_leaf_map_face
{
    long plane_designator;
    long vertex_count;
    s_static_array<real_point3d, MAXIMUM_VERTICES_PER_LEAF_CONNECTION> vertices;
};

struct build_leaf_map_face_set
{
    long face_count;
    s_static_array<build_leaf_map_face, MAXIMUM_BSP3D_DEPTH + 1> faces;
};

struct build_leaf_map_data
{
    build_leaf_map_data(void);
    ~build_leaf_map_data(void);
    bool init(void);

    leaf_map * map;
    leaf_map_input_data const * input;
    float epsilon;
    long visited_node_count;
    long total_node_count;
    long plane_count;
    s_static_array<long, MAXIMUM_BSP3D_DEPTH> plane_designators;
    s_static_array<build_leaf_map_face_set *, MAXIMUM_BSP3D_DEPTH> face_sets;
};

struct bsp3d_clip_connection_data;

typedef bool (*bsp3d_clip_connection_proc)(bsp3d_clip_connection_data const *, long, long, real_point3d const *);

struct bsp3d_clip_connection_data
{
    leaf_map * map;
    leaf_map_input_data const * input;
    float epsilon;
    long plane_index;
    long build_connections_to_leaf_index;
    long node_index;
    bsp3d_clip_connection_proc proc;
};

struct visited_leaf_storage
{
    long leaf_index;
    long parent_storage_index;
    long path_depth;
    long connection_index;
};

template<typename t_type>
t_type other_index(t_type const * indices, t_type index)
{
    return indices[0] == index ? indices[1] : indices[0];
}

/* ---------- prototypes */

extern void leaf_map_initialize(leaf_map * map);
extern bool leaf_map_new(leaf_map * map, leaf_map_input_data const * input, float epsilon);
extern void leaf_map_update_indices(leaf_map * map, long node_count, long const * sorted_node_indices, long plane_count, long const * sorted_plane_indices, long leaf_count, long const * sorted_leaf_indices);
extern bool build_leaf_map(leaf_map * map, leaf_map_input_data const * input, float epsilon);
extern bool build_leaf_map_recursive(build_leaf_map_data * data, long node_index);
extern large_bsp3d_node const * get_bsp_node(leaf_map_input_data const * input, long node_index);
extern void build_leaf_map_clip_face(build_leaf_map_data const * data, long plane_index, bool is_node_face, long * face_vertex_count, s_static_array<real_point3d, MAXIMUM_VERTICES_PER_LEAF_CONNECTION> & face_vertices, long clip_plane_designator);
extern long leaf_map_clip_polygon(leaf_map_input_data const * input, float epsilon, bool is_node_face, long plane_index, long vertex_count, real_point3d const * points, long clip_plane_designator, s_static_array<real_point3d, MAXIMUM_VERTICES_PER_LEAF_CONNECTION> & output_points);
extern plane3d const * get_bsp_plane(leaf_map_input_data const * input, long plane_index);
extern void build_leaf_map_node_face(build_leaf_map_data const * data, long plane_index, bool is_node_face, long * face_vertex_count, s_static_array<real_point3d, MAXIMUM_VERTICES_PER_LEAF_CONNECTION> & face_vertices);
extern long build_infinite_polygon_on_plane(plane3d const * plane, real_rectangle3d const * bounds, s_static_array<real_point3d, MAXIMUM_VERTICES_PER_LEAF_CONNECTION> & points);
extern bool bsp3d_build_back_and_front_connections(build_leaf_map_data const * data, long node_index, long vertex_count, real_point3d const * vertices);
extern bool bsp3d_build_front_connections(bsp3d_clip_connection_data const * data, long leaf_index, long vertex_count, real_point3d const * vertices);
extern bool bsp3d_build_single_connection(bsp3d_clip_connection_data const * data, long leaf_index, long vertex_count, real_point3d const * vertices);
extern bool bsp3d_clip_connection_recursive(bsp3d_clip_connection_data const * data, long child_index, short vertex_count, real_point3d const * vertices);
extern bool build_leaf_map_leaf_faces(build_leaf_map_data * data, long child_index);
extern bool remove_sliver_connections(leaf_map * map, leaf_map_input_data const * input);
extern bool leaf_map_detect_sliver_connection(leaf_map const * map, float area, long vertex_count, real_point3d const * vertices);
extern bool build_leaf_connection_designators(leaf_map * map);
extern void leaf_map_delete(leaf_map * map);
extern void leaf_map_get_leaf_bounds(leaf_map const * map, long leaf_index, real_point3d * center, float * radius, bool warn_if_empty);
extern void leaf_map_close_connection(leaf_map * map, long connection_index);
extern bool leaf_map_closure(leaf_map const * map, unsigned long const * input_vector, unsigned long * output_vector);
extern void leaf_map_family_mark(leaf_map const * map, unsigned long * leaf_vector, long leaf_index);
extern void render_debug_leaf(leaf_map const * map, long leaf_index, bool draw_edges, bool draw_faces, bool draw_connections, bool draw_connection_faces);
extern void render_debug_leaf_connection(leaf_map const * map, long connection_index, bool draw_edges, bool draw_faces);
extern void render_debug_leaf_path(leaf_map const * map, long leaf0_index, long leaf1_index);
extern long leaf_map_find_path(leaf_map const * map, long leaf0_index, long leaf1_index, long maximum_leaf_storage, visited_leaf_storage * leaf_storage, long maximum_path_length, long * path_leaves, long * path_connections, real_point3d * leaf_centers, real_point3d * connection_centers);

extern short projection_from_vector3d(vector3d const * vector);
extern bool projection_sign_from_vector3d(vector3d const * vector, short projection);
extern void project_polygon2d(long vertex_count, real_point2d const points2d[], plane3d const * plane, long projection, bool sign, real_point3d * const points3d);
extern long plane3d_clip_polygon(plane3d const * plane, bool negated, float epsilon, long vertex_count, real_point3d const points[], long output_maximum_count, real_point3d * const output_points);
extern float cross_product_magnitude3d(vector3d const * a, vector3d const * b);
extern float polygon3d_area(long vertex_count, real_point3d const vertices[], vector3d const * normal);
extern float polygon3d_perimeter(long vertex_count, real_point3d const vertices[]);

/* ---------- globals */

extern s_tag_block_definition global_map_leaf_block;
extern s_tag_struct_definition global_map_leaf_block_struct_definition;
extern s_tag_block_definition global_leaf_connection_block;
extern s_tag_struct_definition global_leaf_connection_block_struct_definition;

/* ---------- public code */

#endif // __LEAF_MAP_H__

