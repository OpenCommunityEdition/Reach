#pragma once
#ifndef __COLLISION_BSP_REFERENCES_H__
#define __COLLISION_BSP_REFERENCES_H__

struct structure_bsp;
struct collision_bsp;
struct large_collision_bsp;
struct collision_model_bsp;
class c_bsp3d_reference;

class c_collision_bsp_reference
{
public:
    c_collision_bsp_reference(void);
    c_collision_bsp_reference(structure_bsp const * bsp);
    c_collision_bsp_reference(collision_model_bsp const * bsp);
    c_bsp3d_reference get_bsp3d_reference(void) const;
    long get_surface_count(void) const;
    long get_vertex_count(void) const;
    long get_edge_count(void) const;
    void invalidate(void);
    bool valid(void) const;
    collision_bsp const * get_small_bsp(void) const;
    large_collision_bsp const * get_large_bsp(void) const;

    void const * m_bsp;
    long m_reference_type;
};

class c_collision_surface_reference
{
public:
    c_collision_surface_reference(c_collision_bsp_reference bsp_reference, long surface_index);
    long get_material_index(void) const;

    c_collision_bsp_reference m_bsp;
    long m_surface_index;
};

class c_collision_edge_reference
{
public:
    c_collision_edge_reference(c_collision_bsp_reference bsp_reference, long edge_index);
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
    long get_first_edge_index(void) const;

    c_collision_bsp_reference m_bsp;
    long m_vertex_index;
};

#endif // __COLLISION_BSP_REFERENCES_H__
