#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\structures\\structure_physics_definitions.cpp"

#include "omaha\structures\structure_physics_definitions.h"
#include "omaha\physics\havok_mopp_code_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "core\corelib\cseries\cseries_macros.h"
#include <string.h>

extern s_tag_block_definition mopp_code_definition_block;

static real const k_maximum_soft_surface_depth[] = { 0.0f, 0.2f, 0.09f, 0.2f, 0.04f, 0.0f };

static s_tag_field structure_soft_ceiling_triangle_block_fields[] =
{
    { (e_tag_field)30, "plane!*" },
    { (e_tag_field)23, "bounding sphere center!*" },
    { _field_real, "bounding sphere radius!*" },
    { (e_tag_field)23, "vertex0!*" },
    { (e_tag_field)23, "vertex1!*" },
    { (e_tag_field)23, "vertex2!*" },
    { _field_terminator },
};

static s_tag_struct_legacy_vtable structure_soft_ceiling_triangle_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition structure_soft_ceiling_triangle_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim structure_soft_ceiling_triangle_block_struct_definition_vtable_shim(
    &structure_soft_ceiling_triangle_block_struct_definition_legacy_vtable, &structure_soft_ceiling_triangle_block_struct_definition_manual_fixup);

static s_tag_struct_definition structure_soft_ceiling_triangle_block_struct_definition =
{
    "structure_soft_ceiling_triangle_block", "structure_soft_ceiling_triangle_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 45,
    { 0xF75BE784, 0x41744702, 0xA1F258E9, 0x2CD5B9E4 },
    structure_soft_ceiling_triangle_block_fields, 68, "sizeof(struct s_structure_soft_ceiling_triangle)", 0,
    -1, -1, NULL, 0, NULL, 0, NULL, false, &structure_soft_ceiling_triangle_block_struct_definition_vtable_shim
};

static s_tag_block_definition structure_soft_ceiling_triangle_block =
{
    "structure_soft_ceiling_triangle_block", "structure_soft_ceiling_triangle_block",
    32767, "k_maximum_structure_soft_ceiling_triangles", &structure_soft_ceiling_triangle_block_struct_definition
};

char const * soft_ceiling_type_enum_strings[] = { "acceleration", "soft kill", "slip surface" };

s_string_list_definition soft_ceiling_type_enum =
{
    "soft_ceiling_type_enum", NUMBEROF(soft_ceiling_type_enum_strings), soft_ceiling_type_enum_strings,
    NULL, NULL, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 57 }
};

static s_tag_field structure_soft_ceiling_block_fields[] =
{
    { _field_string_id, "name*!" },
    { _field_enum, "type!*", &soft_ceiling_type_enum },
    { _field_pad, "fresh", (void const *)2 },
    { _field_block, "soft ceiling triangles!*", &structure_soft_ceiling_triangle_block },
    { _field_terminator },
};

static s_tag_struct_legacy_vtable structure_soft_ceiling_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition structure_soft_ceiling_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim structure_soft_ceiling_block_struct_definition_vtable_shim(
    &structure_soft_ceiling_block_struct_definition_legacy_vtable, &structure_soft_ceiling_block_struct_definition_manual_fixup);

static s_tag_struct_definition structure_soft_ceiling_block_struct_definition =
{
    "structure_soft_ceiling_block", "structure_soft_ceiling_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 64,
    { 0x51FDFC81, 0xC7EF4920, 0x8C353CCA, 0x2A23FF5D },
    structure_soft_ceiling_block_fields, 20, "sizeof(struct s_structure_soft_ceiling)", 0,
    -1, -1, NULL, 0, NULL, 0, NULL, false, &structure_soft_ceiling_block_struct_definition_vtable_shim
};

static s_tag_block_definition structure_soft_ceiling_block =
{
    "structure_soft_ceiling_block", "structure_soft_ceiling_block",
    128, "k_maximum_structure_soft_ceilings_count", &structure_soft_ceiling_block_struct_definition
};

static s_tag_field breakable_surface_key_table_block_fields[] =
{
    { _field_short_integer, "instanced geometry index!*" },
    { _field_char_integer, "breakable surface set index!*" },
    { _field_char_integer, "breakable surface index!*" },
    { _field_long_integer, "seed surface index!*" },
    { _field_real, "x0!*" },
    { _field_real, "x1!*" },
    { _field_real, "y0!*" },
    { _field_real, "y1!*" },
    { _field_real, "z0!*" },
    { _field_real, "z1!*" },
    { _field_terminator },
};

static s_tag_struct_legacy_vtable breakable_surface_key_table_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition breakable_surface_key_table_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim breakable_surface_key_table_block_struct_definition_vtable_shim(
    &breakable_surface_key_table_block_struct_definition_legacy_vtable, &breakable_surface_key_table_block_struct_definition_manual_fixup);

static s_tag_struct_definition breakable_surface_key_table_block_struct_definition =
{
    "breakable_surface_key_table_block", "breakable_surface_key_table_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 74,
    { 0x9815598B, 0x36884E51, 0x81CF6CB8, 0xAA8F19CD },
    breakable_surface_key_table_block_fields, 32, "sizeof(struct s_strucure_physics_breakable_surface_key_value)", 0,
    -1, -1, NULL, 0, NULL, 0, NULL, false, &breakable_surface_key_table_block_struct_definition_vtable_shim
};

static s_tag_block_definition breakable_surface_key_table_block =
{
    "breakable_surface_key_table_block", "breakable_surface_key_table_block",
    32767, "(SHORT_MAX)", &breakable_surface_key_table_block_struct_definition
};

static s_tag_field structure_water_groups_block_fields[] =
{
    { _field_string_id, "name*!" },
    { _field_terminator },
};

static s_tag_struct_legacy_vtable structure_water_groups_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition structure_water_groups_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim structure_water_groups_block_struct_definition_vtable_shim(
    &structure_water_groups_block_struct_definition_legacy_vtable, &structure_water_groups_block_struct_definition_manual_fixup);

static s_tag_struct_definition structure_water_groups_block_struct_definition =
{
    "structure_water_groups_block", "structure_water_groups_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 94,
    { 0xA1FDFC81, 0x07EF4920, 0xBC353CCA, 0x1A23FF5D },
    structure_water_groups_block_fields, 4, "sizeof(struct s_structure_physics_water_group)", 0,
    -1, -1, NULL, 0, NULL, 0, NULL, false, &structure_water_groups_block_struct_definition_vtable_shim
};

static s_tag_block_definition structure_water_groups_block =
{
    "structure_water_groups_block", "structure_water_groups_block",
    1024, "k_maximum_structure_water_groups", &structure_water_groups_block_struct_definition
};

static s_tag_field structure_water_instance_planes_block_fields[] =
{
    { (e_tag_field)30, "plane*!" },
    { _field_terminator },
};

static s_tag_struct_legacy_vtable structure_water_instance_planes_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition structure_water_instance_planes_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim structure_water_instance_planes_block_struct_definition_vtable_shim(
    &structure_water_instance_planes_block_struct_definition_legacy_vtable, &structure_water_instance_planes_block_struct_definition_manual_fixup);

static s_tag_struct_definition structure_water_instance_planes_block_struct_definition =
{
    "structure_water_instance_planes_block", "structure_water_instance_planes_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 101,
    { 0xAAFDFC81, 0x0BEF4920, 0xBC353CCA, 0x1D23FF5D },
    structure_water_instance_planes_block_fields, 16, "sizeof(real_plane3d)", 0,
    -1, -1, NULL, 0, NULL, 0, NULL, false, &structure_water_instance_planes_block_struct_definition_vtable_shim
};

static s_tag_block_definition structure_water_instance_planes_block =
{
    "structure_water_instance_planes_block", "structure_water_instance_planes_block",
    1024, "k_maximum_structure_water_instance_planes", &structure_water_instance_planes_block_struct_definition
};

static s_tag_field structure_water_instance_debug_triangles_block_fields[] =
{
    { (e_tag_field)23, "point0*!" },
    { (e_tag_field)23, "point1*!" },
    { (e_tag_field)23, "point2*!" },
    { _field_terminator },
};

static s_tag_struct_legacy_vtable structure_water_instance_debug_triangles_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition structure_water_instance_debug_triangles_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim structure_water_instance_debug_triangles_block_struct_definition_vtable_shim(
    &structure_water_instance_debug_triangles_block_struct_definition_legacy_vtable, &structure_water_instance_debug_triangles_block_struct_definition_manual_fixup);

static s_tag_struct_definition structure_water_instance_debug_triangles_block_struct_definition =
{
    "structure_water_instance_debug_triangles_block", "structure_water_instance_debug_triangles_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 108,
    { 0xAAFDFA81, 0x0BEF4B20, 0xBC3530CA, 0x1D23FD5D },
    structure_water_instance_debug_triangles_block_fields, 36, "sizeof(s_structure_physics_water_instance_debug_triangle)", 0,
    -1, -1, NULL, 0, NULL, 0, NULL, false, &structure_water_instance_debug_triangles_block_struct_definition_vtable_shim
};

static s_tag_block_definition structure_water_instance_debug_triangles_block =
{
    "structure_water_instance_debug_triangles_block", "structure_water_instance_debug_triangles_block",
    8192, "k_maximum_structure_water_instance_debug_triangles", &structure_water_instance_debug_triangles_block_struct_definition
};

static s_tag_field structure_water_instances_block_fields[] =
{
    { _field_short_block_index, "group*!", &structure_water_groups_block },
    { _field_pad, "PAD0", (void const *)2 },
    { _field_real_vector_3d, "flow velocity*!" },
    { (e_tag_field)32, "fog color*!" },
    { _field_real, "fog murkiness*!" },
    { _field_block, "water planes block!*", &structure_water_instance_planes_block },
    { _field_block, "water debug triangles block!*", &structure_water_instance_debug_triangles_block },
    { _field_real_bounds, "bounds x*" },
    { _field_real_bounds, "bounds y*" },
    { _field_real_bounds, "bounds z*" },
    { _field_terminator },
};

static s_tag_struct_legacy_vtable structure_water_instances_block_struct_definition_legacy_vtable = { NULL, structure_water_instance_postprocess };
static s_tag_struct_manual_fixup_definition structure_water_instances_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim structure_water_instances_block_struct_definition_vtable_shim(
    &structure_water_instances_block_struct_definition_legacy_vtable, &structure_water_instances_block_struct_definition_manual_fixup);

static s_tag_struct_definition structure_water_instances_block_struct_definition =
{
    "structure_water_instances_block", "structure_water_instances_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 141,
    { 0xA1FDFC80, 0x07EF4921, 0xBC353CC2, 0x1A23FF53 },
    structure_water_instances_block_fields, 84, "sizeof(struct s_structure_physics_water_instance)", 0,
    -1, -1, NULL, 0, NULL, 0, NULL, false, &structure_water_instances_block_struct_definition_vtable_shim
};

static s_tag_block_definition structure_water_instances_block =
{
    "structure_water_instances_block", "structure_water_instances_block",
    1024, "k_maximum_structure_water_instances", &structure_water_instances_block_struct_definition
};

static s_tag_field structure_physics_struct_fields_v1[] =
{
    { _field_block, "mopp code block!*", &mopp_code_definition_block },
    { _field_pad, "JWF", (void const *)4 },
    { (e_tag_field)23, "mopp bounds min!*" },
    { (e_tag_field)23, "mopp bounds max!*" },
    { _field_block, "breakable surfaces mopp code block!*", &mopp_code_definition_block },
    { _field_block, "breakable surfaace key table", &breakable_surface_key_table_block },
    { _field_terminator },
};

static s_tag_struct_definition global_structure_physics_field_set[] =
{
    declare_legacy_field_set(structure_physics_struct_fields_v1, "structure_physics_struct_fields_v1", sizeof(s_structure_physics), 0, -1, load_old_structure_physics_v1),
    declare_legacy_field_set(structure_physics_struct_fields_v1, "structure_physics_struct_fields_v1", sizeof(s_structure_physics), 0, -1, NULL),
};

static s_tag_struct_legacy_vtable global_structure_physics_struct_legacy_vtable = { NULL, structure_physics_postprocess };
static s_tag_struct_manual_fixup_definition global_structure_physics_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim global_structure_physics_struct_vtable_shim(
    &global_structure_physics_struct_legacy_vtable, &global_structure_physics_struct_manual_fixup);

enum { k_structure_physics_version_count = NUMBEROF(global_structure_physics_field_set) };

s_tag_struct_definition global_structure_physics_struct =
{
    "global_structure_physics_struct", "global_structure_physics_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 195,
    { 0x85AE0045, 0x53D34FA6, 0x8EF153FA, 0x77162294 },
    global_structure_physics_field_set[k_structure_physics_version_count - 1].fields,
    global_structure_physics_field_set[k_structure_physics_version_count - 1].struct_size,
    global_structure_physics_field_set[k_structure_physics_version_count - 1].size_string,
    global_structure_physics_field_set[k_structure_physics_version_count - 1].alignment_bits,
    'spdf', -1, NULL, k_structure_physics_version_count - 1,
    global_structure_physics_field_set, k_structure_physics_version_count,
    k_structure_physics_version_count > 1 ? &global_structure_physics_field_set[k_structure_physics_version_count - 2] : NULL,
    false, &global_structure_physics_struct_vtable_shim
};

static s_tag_field structure_physics_design_struct_fields_v1[] =
{
    { _field_long_integer, "importer version*!" },
    { _field_block, "soft ceiling mopp code block!*", &mopp_code_definition_block },
    { _field_block, "soft ceilings block!*", &structure_soft_ceiling_block },
    { _field_block, "water mopp code!*", &mopp_code_definition_block },
    { _field_block, "water groups block!*", &structure_water_groups_block },
    { _field_block, "water instances block!*", &structure_water_instances_block },
    { _field_terminator },
};

static s_tag_struct_definition global_structure_physics_design_field_set[] =
{
    declare_legacy_field_set(structure_physics_design_struct_fields_v1, "structure_physics_design_struct_fields_v1", sizeof(s_structure_design_physics), 0, -1, NULL),
};

static s_tag_struct_legacy_vtable global_structure_physics_design_struct_legacy_vtable = { NULL, structure_physics_design_postprocess };
static s_tag_struct_manual_fixup_definition global_structure_physics_design_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim global_structure_physics_design_struct_vtable_shim(
    &global_structure_physics_design_struct_legacy_vtable, &global_structure_physics_design_struct_manual_fixup);

enum { k_structure_physics_design_version_count = NUMBEROF(global_structure_physics_design_field_set) };

s_tag_struct_definition global_structure_physics_design_struct =
{
    "global_structure_physics_design_struct", "global_structure_physics_design_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 215,
    { 0x85AE0A45, 0x13D34FA6, 0x8EB153FA, 0xA7162294 },
    global_structure_physics_design_field_set[k_structure_physics_design_version_count - 1].fields,
    global_structure_physics_design_field_set[k_structure_physics_design_version_count - 1].struct_size,
    global_structure_physics_design_field_set[k_structure_physics_design_version_count - 1].size_string,
    global_structure_physics_design_field_set[k_structure_physics_design_version_count - 1].alignment_bits,
    'spdd', -1, NULL, k_structure_physics_design_version_count - 1,
    global_structure_physics_design_field_set, k_structure_physics_design_version_count,
    k_structure_physics_design_version_count > 1 ? &global_structure_physics_design_field_set[k_structure_physics_design_version_count - 2] : NULL,
    false, &global_structure_physics_design_struct_vtable_shim
};

static s_tag_field soft_surfaces_definition_block_fields[] =
{
    { _field_pad, "CLASS_NONE", (void const *)4 },
    { _field_real, "class biped#max - .2f" },
    { _field_real, "class dead biped#max - .09f" },
    { _field_real, "class crates + vehicles#max - .2f" },
    { _field_real, "class debris#max - .04f" },
    { _field_pad, "CLASS_ALL", (void const *)4 },
    { _field_terminator },
};

static s_tag_struct_legacy_vtable soft_surfaces_definition_block_struct_definition_legacy_vtable = { NULL, soft_surfaces_definition_postprocess };
static s_tag_struct_manual_fixup_definition soft_surfaces_definition_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim soft_surfaces_definition_block_struct_definition_vtable_shim(
    &soft_surfaces_definition_block_struct_definition_legacy_vtable, &soft_surfaces_definition_block_struct_definition_manual_fixup);

s_tag_struct_definition soft_surfaces_definition_block_struct_definition =
{
    "soft_surfaces_definition_block", "soft_surfaces_definition_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 217,
    { 0xBD13C0EA, 0x830B4239, 0xA55BF0F4, 0xCEC129A9 },
    soft_surfaces_definition_block_fields, 24, "sizeof(struct s_soft_surfaces_definition)", 0,
    -1, -1, NULL, 0, NULL, 0, NULL, false, &soft_surfaces_definition_block_struct_definition_vtable_shim
};

s_tag_block_definition soft_surfaces_definition_block =
{
    "soft_surfaces_definition_block", "soft_surfaces_definition_block",
    1, "1", &soft_surfaces_definition_block_struct_definition
};

void structure_physics_fixup(s_structure_physics * physics)
{
    havok_mopp_code_definitions_fixup(&physics->mopp_code);
    havok_mopp_code_definitions_fixup(&physics->breakable_surfaces_mopp_code);
}

void structure_physics_design_fixup(s_structure_design_physics * physics)
{
    havok_mopp_code_definitions_fixup(&physics->soft_ceiling_mopp_code);
    havok_mopp_code_definitions_fixup(&physics->water_mopp_code);
}

bool structure_water_instance_postprocess(long tag_index, void * data, bool new_tag)
{
    s_structure_physics_water_instance * instance = static_cast<s_structure_physics_water_instance *>(data);
    instance->bounds = *global_null_rectangle3d;
    for (long triangle_index = 0; triangle_index < instance->debug_triangles.count; ++triangle_index)
    {
        s_structure_physics_water_debug_triangle const * triangle =
            static_cast<s_structure_physics_water_debug_triangle const *>(tag_block_get_element_with_size(
                &instance->debug_triangles, triangle_index, sizeof(s_structure_physics_water_debug_triangle)));
        for (long point_index = 0; point_index < 3; ++point_index)
            real_rectangle3d_enclose_point(&instance->bounds, &triangle->points[point_index]);
    }
    return true;
}

bool load_old_structure_physics_v1(unsigned long version,
    s_tag_field const * old_fields, long old_count, long old_size, void * old_data,
    s_tag_field const * new_fields, long new_count, long new_size, void * new_data)
{
    s_structure_physics const * old_physics = static_cast<s_structure_physics const *>(old_data);
    s_structure_physics * new_physics = static_cast<s_structure_physics *>(new_data);
    memcpy(new_physics, old_physics, sizeof(s_structure_physics));
    tag_block_resize(&new_physics->breakable_surfaces_mopp_code, 0);
    tag_block_resize(&new_physics->mopp_code, 0);
    return true;
}

bool soft_surfaces_definition_postprocess(long tag_index, void * data, bool new_tag)
{
    if (!new_tag)
    {
        s_soft_surfaces_definition * definition = static_cast<s_soft_surfaces_definition *>(data);
        for (long index = 0; index < (long)NUMBEROF(k_maximum_soft_surface_depth); ++index)
            definition->depth[index] = PIN(definition->depth[index], 0.0f, k_maximum_soft_surface_depth[index]);
    }
    return true;
}

bool structure_physics_postprocess(long tag_index, void * data, bool new_tag)
{
    s_structure_physics * physics = static_cast<s_structure_physics *>(data);
    havok_mopp_code_definitions_fixup(&physics->mopp_code);
    havok_mopp_code_definitions_fixup(&physics->breakable_surfaces_mopp_code);
    return true;
}

bool scenario_soft_ceilings_plane_from_triangle(plane3d * plane, real_point3d const * a,
    real_point3d const * b, real_point3d const * c)
{
    vector3d ab;
    vector3d ac;
    bool result = false;
    vector_from_points3d(a, b, &ab);
    vector_from_points3d(a, c, &ac);
    cross_product3d(&ab, &ac, &plane->n);
    if (normalize3d(&plane->n) != 0.0f)
    {
        plane->d = dot_product3d(&plane->n, reinterpret_cast<vector3d const *>(a));
        result = true;
    }
    return result;
}

bool scenario_soft_ceiling_triangle_postprocess(s_structure_soft_ceiling_triangle * triangle)
{
    real_point3d const * a = &triangle->vertices[0];
    real_point3d const * b = &triangle->vertices[1];
    real_point3d const * c = &triangle->vertices[2];
    real distance_squared;
    bool result;

    {
        real_point3d center;
        real radius_squared = 0.0f;
        result = false;

        add_vectors3d(global_zero_vector3d, reinterpret_cast<vector3d const *>(a), reinterpret_cast<vector3d *>(&center));
        add_vectors3d(reinterpret_cast<vector3d const *>(&center), reinterpret_cast<vector3d const *>(b), reinterpret_cast<vector3d *>(&center));
        add_vectors3d(reinterpret_cast<vector3d const *>(&center), reinterpret_cast<vector3d const *>(c), reinterpret_cast<vector3d *>(&center));
        scale_vector3d(reinterpret_cast<vector3d const *>(&center), 1.0f / 3.0f, reinterpret_cast<vector3d *>(&center));

        distance_squared = distance_squared3d(&center, a);
        radius_squared = MAX(radius_squared, distance_squared);
        distance_squared = distance_squared3d(&center, b);
        radius_squared = MAX(radius_squared, distance_squared);
        distance_squared = distance_squared3d(&center, c);
        radius_squared = MAX(radius_squared, distance_squared);
        triangle->bounding_sphere_radius = square_root(radius_squared);
        triangle->bounding_sphere_center = center;
    }

    if (scenario_soft_ceilings_plane_from_triangle(&triangle->plane, a, b, c))
    {
        result = true;
    }
    else
    {
        triangle->plane.n = *global_zero_vector3d;
        triangle->plane.d = 0.0f;
        result = false;
    }
    return result;
}

bool structure_physics_design_postprocess(long tag_index, void * data, bool new_tag)
{
    s_structure_design_physics * physics = static_cast<s_structure_design_physics *>(data);
    havok_mopp_code_definitions_fixup(&physics->soft_ceiling_mopp_code);
    havok_mopp_code_definitions_fixup(&physics->water_mopp_code);
    if (physics->importer_version < 1)
    {
        for (long ceiling_index = 0; ceiling_index < physics->soft_ceilings.count; ++ceiling_index)
        {
            s_structure_soft_ceiling * ceiling = static_cast<s_structure_soft_ceiling *>(
                tag_block_get_element_with_size(&physics->soft_ceilings, ceiling_index, sizeof(s_structure_soft_ceiling)));
            for (long triangle_index = 0; triangle_index < ceiling->triangles.count; ++triangle_index)
            {
                s_structure_soft_ceiling_triangle * triangle = static_cast<s_structure_soft_ceiling_triangle *>(
                    tag_block_get_element_with_size(&ceiling->triangles, triangle_index, sizeof(s_structure_soft_ceiling_triangle)));
                scenario_soft_ceiling_triangle_postprocess(triangle);
            }
        }
    }
    return true;
}

void s_structure_design_physics::clear()
{
    importer_version = -1;
    tag_block_resize(&soft_ceiling_mopp_code, 0);
    tag_block_resize(&soft_ceilings, 0);
    tag_block_resize(&water_mopp_code, 0);
    tag_block_resize(&water_groups, 0);
    tag_block_resize(&water_instances, 0);
}
