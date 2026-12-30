#pragma once
#ifndef __COLLISION_BSP_DEFINITIONS_H__
#define __COLLISION_BSP_DEFINITIONS_H__

#include "omaha\math\real_math.h"
#include "omaha\physics\bsp2d.h"
#include "omaha\physics\bsp3d.h"

enum
{
    MAXIMUM_VERTICES_PER_COLLISION_SURFACE = 8,
    MAXIMUM_COLLISION_FEATURES_PER_SPHERE_TEST = 256,
    k_maximum_leaves_per_test = 512,
};

enum
{
    _collision_leaf_contains_two_sided_bit = 0,
    NUMBER_OF_COLLISION_LEAF_FLAGS,
};

enum
{
    _collision_surface_two_sided_bit = 0,
    _collision_surface_invisible_bit,
    _collision_surface_climbable_bit,
    _collision_surface_breakable_bit,
    _collision_surface_invalid_bit,
    _collision_surface_conveyor_bit,
    _collision_surface_slip_bit,
    _collision_surface_plane_negated_bit,
    NUMBER_OF_COLLISION_SURFACE_FLAGS,
};

struct collision_leaf
{
    unsigned char flags;
    unsigned short bsp2d_reference_count;
    unsigned long first_bsp2d_reference_index;
};

struct large_collision_leaf
{
    unsigned short flags;
    short bsp2d_reference_count;
    long first_bsp2d_reference_index;
};

struct collision_vertex
{
    real_point3d point;
    unsigned short first_edge_index;
    short sink;
};

struct large_collision_vertex
{
    real_point3d point;
    long first_edge_index;
    long sink;
};

struct collision_edge
{
    unsigned short vertex_indices[2];
    unsigned short edge_indices[2];
    short surface_indices[2];
};

struct large_collision_edge
{
    long vertex_indices[2];
    long edge_indices[2];
    long surface_indices[2];
};

struct collision_surface
{
    unsigned short plane_index;
    short first_leaf_index;
    short material_index;
    short unknown_06;
    unsigned short breakable_surface_index;
    unsigned char flags;
    unsigned char best_plane_calculation_vertex_index;
};

struct large_collision_surface
{
    long plane_index;
    long first_leaf_index;
    short material_index;
    short unknown_0A;
    short breakable_surface_index;
    unsigned char flags;
    unsigned char best_plane_calculation_vertex_index;
};

struct collision_bsp : public bsp3d
{
    s_tag_block leaves;
    s_tag_block bsp2d_references;
    s_tag_block bsp2d_nodes;
    s_tag_block surfaces;
    s_tag_block edges;
    s_tag_block vertices;
};

struct large_collision_bsp : public large_bsp3d
{
    s_tag_block leaves;
    s_tag_block bsp2d_references;
    s_tag_block bsp2d_nodes;
    s_tag_block surfaces;
    s_tag_block edges;
    s_tag_block vertices;
};

struct collision_bsp_test_sphere_result
{
    long surface_count;
    long surface_indices[256];
    long surface_padding[256];
    long edge_count;
    long edge_indices[256];
    long edge_padding[256];
    long vertex_count;
    long vertex_indices[256];
    long vertex_padding[256];
    long leaf_count;
    long leaf_indices[256];
    long leaf_padding[256];
};

#endif // __COLLISION_BSP_DEFINITIONS_H__
