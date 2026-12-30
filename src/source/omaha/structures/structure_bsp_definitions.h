#ifndef __STRUCTURE_BSP_DEFINITIONS_H__
#define __STRUCTURE_BSP_DEFINITIONS_H__
#pragma once

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\tag_files\tag_groups.h"

enum
{
    STRUCTURE_BSP_TAG = 'sbsp',
    MAXIMUM_CLUSTERS_PER_STRUCTURE = 255,
    k_maximum_clusters_per_structure = 256,
};

struct s_collision_kd_hierarchy_static;
struct s_structure_bsp_resources;
struct pathfinding_data;

struct s_structure_material
{
    unsigned char unknown_00[0x14];
    short seam_mapping_index;
    short unknown_16;
};

struct s_structure_super_node_mapping
{
    enum e_flag
    {
        _above_bit = 0,
        k_flag_count,
    };

    short parent_super_node_index;
    char parent_internal_node_index;
    c_flags_no_init<e_flag, unsigned char, k_flag_count, s_default_enum_string_resolver> flags;
    unsigned long has_traversal_geometry_mask;
    short first_traversal_geometry_index;
    short first_aabb_index;
    unsigned long aabb_mask;
    short non_terminal_traversal_geometry_index;
};

struct s_structure_super_node_traversal_geometry
{
    s_tag_block portal_indices;
    s_tag_block seam_indices;
};

struct structure_cluster
{
    real_rectangle3d bounds;
    char sky_index;
    union
    {
    unsigned char unknown_19[0x1C - 0x19];
        struct
        {
            signed char atmosphere_index;
            signed char camera_fx_index;
            signed char weather_index;
        };
    };
    short acoustics_palette_index;
    short acoustics_sound_cluster_index;
    unsigned char unknown_20[0x34 - 0x20];
    s_tag_block portal_indices;
    short mesh_index;
    s_tag_block seam_indices;
    unsigned char unknown_50[0x80 - 0x50];
    s_tag_block cubemaps;
};

struct structure_leaf
{
    unsigned char cluster;
};

#ifndef __ORIENTEDBOX_DEFINED__
#define __ORIENTEDBOX_DEFINED__
struct OrientedBox
{
    real_point3d Center;
    vector3d Extents;
    float Orientation[4];
};
#endif

struct cluster_portal
{
    OrientedBox bounds;
    s_static_array<short, 2> cluster_indices;
    long plane_index;
    real_point3d centroid;
    float bounding_radius;
    unsigned long flags;
    s_tag_block vertices;
};

struct s_structure_bsp_resources
{
    unsigned char unknown_00[0x18];
    s_tag_block instanced_geometry_definitions;
};

class c_structure_bsp_resource_interface
{
public:
    s_structure_bsp_resources * get_resources(void) const;
    bool are_resources_valid(void) const;

private:
    s_tag_block m_raw_resources;
    unsigned char m_tag_resources[0x10];
    long m_use_tag_resources;
};

struct structure_bsp
{
    union
    {
    unsigned char unknown_00[0x34];
        struct
        {
            unsigned char unknown_00_to_checksum[0x30];
            long checksum;
        };
    };
    long import_version;
    unsigned char unknown_38[0x58 - 0x38];
    s_tag_block materials;
    s_tag_block leaves;
    s_tag_block super_node_aabbs;
    s_tag_block super_node_mappings;
    s_tag_block super_node_recursable_masks;
    s_tag_block super_node_traversal_geometry;
    c_opaque_data<s_collision_kd_hierarchy_static, 76, 4> collision_kd_hierarchy;
    union
    {
    unsigned char unknown_EC[0x11C - 0xEC];
        struct
        {
            real_rectangle3d world_bounds;
        };
    };
    s_tag_block cluster_portals;
    unsigned char unknown_128[0x134 - 0x128];
    s_tag_block clusters;
    union
    {
        s_tag_block render_materials;       // 0x140
    unsigned char unknown_140[0x254 - 0x140];
        struct
        {
            unsigned char unknown_140_to_error_geometry[0x218 - 0x140];
            s_tag_block error_geometry;     // 0x218
        };
        struct
        {
            unsigned char unknown_140_to_instance_groups[0x230 - 0x140];
            s_tag_block instance_group_to_instance_mopps; // 0x230
            unsigned char unknown_23C_to_248[0x248 - 0x23C];
            s_tag_block instance_groups;    // 0x248
        };
    };
    s_tag_block instanced_geometry_instances;
    unsigned char unknown_260[0x44C - 0x260];
    s_tag_block meshes;
    unsigned char unknown_458[0x4FC - 0x458];
    c_structure_bsp_resource_interface resource_interface;
};

extern long structure_bsp_get_instance_name(structure_bsp const * bsp, long instance_index);

struct s_structure_instance_group
{
    unsigned char unknown_00[0x28];
    long get_instance_index_count(void) const;
    unsigned short * get_instance_index(long index);
};

struct s_instanced_geometry_physics_definition
{
    unsigned char unknown_00[0x70];
};

extern void instanced_geometry_physics_initialize_for_new_bsp(s_instanced_geometry_physics_definition * physics_def, long structure_bsp_index, long instance_index);
extern pathfinding_data * pathfinding_data_get_from_resources(short structure_bsp_index);

#define structure_bsp_get_resources(bsp) ((bsp)->resource_interface.get_resources())

#endif // __STRUCTURE_BSP_DEFINITIONS_H__
