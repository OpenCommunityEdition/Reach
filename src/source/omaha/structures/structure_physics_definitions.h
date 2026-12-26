#pragma once
#ifndef __STRUCTURE_PHYSICS_DEFINITIONS_H__
#define __STRUCTURE_PHYSICS_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_structure_physics
{
    s_tag_block mopp_code;
    long reserved;
    real_point3d mopp_bounds_min;
    real_point3d mopp_bounds_max;
    s_tag_block breakable_surfaces_mopp_code;
    s_tag_block breakable_surface_key_table;
};

struct s_structure_soft_ceiling_triangle
{
    plane3d plane;
    real_point3d bounding_sphere_center;
    real bounding_sphere_radius;
    real_point3d vertices[3];
};

struct s_structure_soft_ceiling
{
    long name;
    short type;
    short reserved;
    s_tag_block triangles;
};

struct s_soft_surfaces_definition
{
    real depth[6];
};

struct s_structure_physics_water_debug_triangle
{
    real_point3d points[3];
};

struct s_structure_physics_water_instance
{
    unsigned char m_pad_00[0x04];
    vector3d water_velocity;
    unsigned char m_pad_10[0x24 - 0x10];
    s_tag_block planes;
    s_tag_block debug_triangles;
    real_rectangle3d bounds;
};

struct s_structure_design_physics
{
    union
    {
    unsigned char m_pad_00[0x1C];
        struct
        {
            long importer_version;
            s_tag_block soft_ceiling_mopp_code;
            s_tag_block soft_ceilings;
        };
    };
    s_tag_block water_mopp_code;
    union
    {
    unsigned char m_pad_28[0x34 - 0x28];
        s_tag_block water_groups;
    };
    s_tag_block water_instances;

    void clear();
};

/* ---------- prototypes */

extern void structure_physics_fixup(s_structure_physics * physics);
extern void structure_physics_design_fixup(s_structure_design_physics * physics);

bool structure_water_instance_postprocess(long tag_index, void * data, bool new_tag);
bool load_old_structure_physics_v1(unsigned long version,
    s_tag_field const * old_fields, long old_count, long old_size, void * old_data,
    s_tag_field const * new_fields, long new_count, long new_size, void * new_data);
bool soft_surfaces_definition_postprocess(long tag_index, void * data, bool new_tag);
bool structure_physics_postprocess(long tag_index, void * data, bool new_tag);
bool scenario_soft_ceilings_plane_from_triangle(plane3d * plane, real_point3d const * a,
    real_point3d const * b, real_point3d const * c);
bool scenario_soft_ceiling_triangle_postprocess(s_structure_soft_ceiling_triangle * triangle);
bool structure_physics_design_postprocess(long tag_index, void * data, bool new_tag);

/* ---------- globals */

extern s_tag_struct_definition global_structure_physics_struct;
extern s_tag_struct_definition global_structure_physics_design_struct;
extern s_tag_block_definition soft_surfaces_definition_block;

/* ---------- public code */

#endif // __STRUCTURE_PHYSICS_DEFINITIONS_H__

