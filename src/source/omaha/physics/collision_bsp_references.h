#pragma once
#ifndef __COLLISION_BSP_REFERENCES_H__
#define __COLLISION_BSP_REFERENCES_H__

struct structure_bsp;
struct collision_bsp;
struct large_collision_bsp;
struct collision_model_bsp;
struct s_structure_bsp_resources;
class c_bsp3d_reference;
struct plane3d;
union real_point3d;

class c_collision_bsp_reference
{
public:
    enum e_collision_bsp_reference_type
    {
        _collision_bsp_reference_type_collision = 0,
        _collision_bsp_reference_type_render = 1,
        _collision_bsp_reference_type_collision_render = 2,
        _collision_bsp_reference_type_cookie_cutter = 3,
    };

    c_collision_bsp_reference(structure_bsp const * bsp, long instance_index, e_collision_bsp_reference_type reference_type);
    c_collision_bsp_reference(void);
    c_collision_bsp_reference(structure_bsp const * bsp);
    c_collision_bsp_reference(collision_model_bsp const * bsp);
    c_collision_bsp_reference(s_structure_bsp_resources const * resources);
    c_collision_bsp_reference(s_structure_bsp_resources const * resources, long instance_definition_index, e_collision_bsp_reference_type reference_type);
    long get_leaf_count(void) const;
    long get_bsp2d_reference_count(void) const;
    long get_bsp2d_node_count(void) const;
    c_bsp3d_reference get_bsp3d_reference(void) const;
    long get_surface_count(void) const;
    long get_vertex_count(void) const;
    long get_edge_count(void) const;
    void invalidate(void);
    bool valid(void) const;
    bool is_small(void) const;
    collision_bsp const * get_small_bsp(void) const;
    large_collision_bsp const * get_large_bsp(void) const;
private:
    void initialize(s_structure_bsp_resources const * resources);
    void initialize(s_structure_bsp_resources const * resources, long instance_definition_index, e_collision_bsp_reference_type reference_type);
public:

    void const * m_bsp;
    long m_reference_type;
};

class c_collision_surface_reference
{
public:
    c_collision_surface_reference(c_collision_bsp_reference bsp_reference, long surface_index);
    c_collision_surface_reference(void);
    plane3d const * get_plane(bool * plane_negated) const;
    plane3d const * get_plane(plane3d * plane) const;
    bool is_plane_negated(void) const;
    long get_plane_index(void) const;
    long get_breakable_surface_index(void) const;
    long get_breakable_surface_set_index(void) const;
    unsigned char get_flags(void) const;
    unsigned char get_best_plane_calculation_vertex_index(void) const;
    long get_first_edge_index(void) const;
    long get_surface_index(void) const;
    void invalidate(void);
    bool valid(void) const;
    void set_best_plane_calculation_vertex_index(long best_index);
    long get_material_index(void) const;

    c_collision_bsp_reference m_bsp;
    long m_surface_index;
};

class c_collision_edge_reference
{
public:
    c_collision_edge_reference(c_collision_bsp_reference bsp_reference, long edge_index);
    c_collision_edge_reference(void);
    long get_edge_index(void) const;
    void invalidate(void);
    bool valid(void) const;
    long get_vertex_index(long end_index) const;
    long get_edge_index(long end_index) const;
    long get_surface_index(long side_index) const;

    c_collision_bsp_reference m_bsp;
    long m_edge_index;
};

class c_collision_vertex_reference
{
public:
    c_collision_vertex_reference(c_collision_bsp_reference bsp_reference, long vertex_index);
    c_collision_vertex_reference(void);
    real_point3d const * get_position(void) const;
    short get_sink(void) const;
    long get_vertex_index(void) const;
    void invalidate(void);
    bool valid(void) const;
    long get_first_edge_index(void) const;

    c_collision_bsp_reference m_bsp;
    long m_vertex_index;
};

extern long collision_geometry_size_calculate(c_collision_bsp_reference bsp_reference, long * out_mopp_size);
extern long collision_bsp_size_calculate(c_collision_bsp_reference bsp_reference, long * out_mopp_size);

#endif // __COLLISION_BSP_REFERENCES_H__
