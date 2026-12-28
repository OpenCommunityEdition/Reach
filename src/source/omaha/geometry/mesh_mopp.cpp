/* ---------- headers */

#include "omaha\geometry\mesh_mopp.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\geometry\geometry_definitions.h"
#include "omaha\rasterizer\rasterizer_primitives.h"

#include <string.h>

/* ---------- constants */

#ifndef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\geometry\\mesh_mopp.cpp"
#endif

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void enclose_subpart_bounds(s_render_geometry const * geometry, int mesh_index, int subpart_index, real_rectangle3d * bounds)
{
    assert_tag_debug_untracked_jul_11_2011(30, geometry);
    s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&geometry->meshes, mesh_index, sizeof(s_mesh)));
    assert_tag_debug_untracked_jul_11_2011(32, mesh);
    s_subpart * subpart = static_cast<s_subpart *>(tag_block_get_element_with_size(&mesh->subparts, subpart_index, sizeof(s_subpart)));
    assert_tag_debug_untracked_jul_11_2011(34, subpart);
    s_per_mesh_raw_data * raw_data = static_cast<s_per_mesh_raw_data *>(tag_block_get_element_with_size(&geometry->per_mesh_temporary, mesh_index, sizeof(s_per_mesh_raw_data)));
    assert_tag_debug_untracked_jul_11_2011(36, raw_data);

    s_raw_vertex * vertices = static_cast<s_raw_vertex *>(raw_data->raw_vertices.address);
    if (raw_data->is_index32())
    {
        unsigned long * indices = static_cast<unsigned long *>(raw_data->raw_indices.address) + subpart->index_start;
        for (int index = 0; index < subpart->index_count; index++)
        {
            unsigned long vertex_index = indices[index];
            real_rectangle3d_enclose_point(bounds, &vertices[vertex_index].position);
        }
    }
    else
    {
        unsigned short * indices = static_cast<unsigned short *>(raw_data->raw_indices.address) + subpart->index_start;
        for (int index = 0; index < subpart->index_count; index++)
        {
            unsigned long vertex_index = indices[index];
            real_rectangle3d_enclose_point(bounds, &vertices[vertex_index].position);
        }
    }
}

void enclose_part_bounds(s_render_geometry const * geometry, int mesh_index, int part_index, real_rectangle3d * bounds)
{
    assert_tag_debug_untracked_jul_11_2011(66, geometry);
    s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&geometry->meshes, mesh_index, sizeof(s_mesh)));
    assert_tag_debug_untracked_jul_11_2011(68, mesh);
    s_part * part = static_cast<s_part *>(tag_block_get_element_with_size(&mesh->parts, part_index, sizeof(s_part)));
    assert_tag_debug_untracked_jul_11_2011(70, part);

    for (int subpart_offset = 0; subpart_offset < part->subpart_count; subpart_offset++)
    {
        real_rectangle3d subpart_bounds;
        int subpart_index = part->subpart_start + subpart_offset;
        enclose_subpart_bounds(geometry, mesh_index, subpart_index, &subpart_bounds);
        real_rectangle3d_enclose_rectangle(bounds, &subpart_bounds);
    }
}

c_mesh_shape::c_mesh_shape(s_render_geometry * geometry, int mesh_index, e_mesh_shape_type shape_type, real_matrix4x3 const * transform) :
    hkpShapeCollection(HK_SHAPE_LIST, COLLECTION_USER)
{
    m_geometry = geometry;
    m_mesh_index = mesh_index;
    m_shape_type = shape_type;
    m_transform = *transform;

    s_per_mesh_raw_data * mesh_data = static_cast<s_per_mesh_raw_data *>(tag_block_get_element_with_size(&m_geometry->per_mesh_temporary, m_mesh_index, sizeof(s_per_mesh_raw_data)));
    assert_tag_debug_untracked_jul_11_2011(95, mesh_data);

    m_stripified = (mesh_data->flags & FLAG(_per_mesh_raw_data_stripified_bit)) != 0;
    m_num_child_shapes = -1;

    s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&m_geometry->meshes, m_mesh_index, sizeof(s_mesh)));
    assert_tag_debug_untracked_jul_11_2011(103, (mesh->index_buffer_type == _primitive_type_triangle_strip) == m_stripified);

    if (m_shape_type == _mesh_shape_type_subpart)
    {
        vassert_tag_debug_untracked_jul_11_2011(107, mesh->subparts.count > 0, "mesh->subparts.count>0");
        m_num_child_shapes = 0;
        for (int subpart_index = 0; subpart_index < mesh->subparts.count; subpart_index++)
        {
            s_subpart * subpart = static_cast<s_subpart *>(tag_block_get_element_with_size(&mesh->subparts, subpart_index, sizeof(s_subpart)));
            if (subpart->index_count > 0)
            {
                m_num_child_shapes++;
            }
        }
        m_max_key = mesh->subparts.count - 1;
    }
    else
    {
        vassert_tag_debug_untracked_jul_11_2011(124, m_shape_type == _mesh_shape_type_part, "m_shape_type==_mesh_shape_type_part");
        vassert_tag_debug_untracked_jul_11_2011(125, mesh->parts.count > 0, "mesh->parts.count>0");
        m_num_child_shapes = mesh->parts.count;
        m_max_key = m_num_child_shapes - 1;
    }
}

c_mesh_shape::~c_mesh_shape(void)
{
}

void c_mesh_shape::getAabb(hkTransform const & localToWorld, float tolerance, hkAabb & out) const
{
    halt_tag_debug_untracked_jul_11_2011(136, "getAabb doesnt use transform");

    s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&m_geometry->meshes, m_mesh_index, sizeof(s_mesh)));
    real_rectangle3d bounds = *global_null_rectangle3d;
    for (int part_index = 0; part_index < mesh->parts.count; part_index++)
    {
        enclose_part_bounds(m_geometry, m_mesh_index, part_index, &bounds);
    }

    hkVector4 center;
    hkVector4 half_extent;
    center.set(
        0.5f * (bounds.x0 + bounds.x1),
        0.5f * (bounds.y0 + bounds.y1),
        0.5f * (bounds.z0 + bounds.z1),
        0.0f);
    half_extent.set(
        0.5f * (bounds.x1 - bounds.x0),
        0.5f * (bounds.y1 - bounds.y0),
        0.5f * (bounds.z1 - bounds.z0),
        0.0f);

    assert_tag_debug_untracked_jul_11_2011(148, IN_RANGE_INCLUSIVE(half_extent(_x), k_real_epsilon, 10000.0f));
    assert_tag_debug_untracked_jul_11_2011(149, IN_RANGE_INCLUSIVE(half_extent(_y), k_real_epsilon, 10000.0f));
    assert_tag_debug_untracked_jul_11_2011(150, IN_RANGE_INCLUSIVE(half_extent(_z), k_real_epsilon, 10000.0f));

    hkAabbUtil::calcAabb(localToWorld, half_extent, center, tolerance, out);
}

int c_mesh_shape::getNumChildShapes(void) const
{
    vassert_tag_debug_untracked_jul_11_2011(158, m_shape_type >= 0 && m_shape_type < k_number_of_mesh_shape_types, "m_shape_type>=0 && m_shape_type<k_number_of_mesh_shape_types");
    return m_num_child_shapes;
}

hkpShapeKey c_mesh_shape::getFirstKey(void) const
{
    hkpShapeKey key = 0;
    while (!isValidKey(key) && key < m_max_key)
    {
        key++;
    }
    return key <= m_max_key ? key : HK_INVALID_SHAPE_KEY;
}

hkpShapeKey c_mesh_shape::getNextKey(hkpShapeKey old_key) const
{
    if (old_key != HK_INVALID_SHAPE_KEY)
    {
        while (!isValidKey(++old_key) && old_key <= m_max_key)
        {
        }
    }
    return old_key <= m_max_key ? old_key : HK_INVALID_SHAPE_KEY;
}

bool c_mesh_shape::isValidKey(hkpShapeKey key) const
{
    bool valid = VALID_COUNT(key, m_max_key);
    if (valid && m_shape_type == _mesh_shape_type_subpart)
    {
        s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&m_geometry->meshes, m_mesh_index, sizeof(s_mesh)));
        s_subpart * subpart = static_cast<s_subpart *>(tag_block_get_element_with_size(&mesh->subparts, key, sizeof(s_subpart)));
        valid = subpart->index_count > 0;
    }
    return valid;
}

hkpShape const * c_mesh_shape::getChildShape(hkpShapeKey key, char (&buffer)[512]) const
{
    vassert_tag_debug_untracked_jul_11_2011(206, m_shape_type >= 0 && m_shape_type < k_number_of_mesh_shape_types, "m_shape_type>=0 && m_shape_type<k_number_of_mesh_shape_types");
    if (m_shape_type == _mesh_shape_type_subpart)
    {
        return new (buffer) c_mesh_subpart_shape(m_geometry, m_mesh_index, key, &m_transform);
    }
    else
    {
        vassert_tag_debug_untracked_jul_11_2011(215, m_shape_type == _mesh_shape_type_part, "m_shape_type==_mesh_shape_type_part");
        return new (buffer) c_mesh_part_shape(m_geometry, m_mesh_index, key, &m_transform);
    }
}

c_mesh_subpart_shape::c_mesh_subpart_shape(s_render_geometry * geometry, int mesh_index, long subpart_index, real_matrix4x3 const * transform) :
    c_mesh_shape(geometry, mesh_index, _mesh_shape_type_subpart, transform)
{
    m_subpart_index = subpart_index;

    s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&m_geometry->meshes, m_mesh_index, sizeof(s_mesh)));
    s_per_mesh_raw_data * mesh_data = static_cast<s_per_mesh_raw_data *>(tag_block_get_element_with_size(&m_geometry->per_mesh_temporary, m_mesh_index, sizeof(s_per_mesh_raw_data)));
    s_subpart * subpart = static_cast<s_subpart *>(tag_block_get_element_with_size(&mesh->subparts, m_subpart_index, sizeof(s_subpart)));
    vassert_tag_debug_untracked_jul_11_2011(233, subpart->index_count > 0, "subpart->index_count>0");

    if (m_stripified)
    {
        long degenerate_count = 0;
        vassert_tag_debug_untracked_jul_11_2011(238, false == mesh_data->is_index32(), "false==mesh_data->is_index32()");
        count_strip_triangles(
            static_cast<unsigned short *>(mesh_data->raw_indices.address) + subpart->index_start,
            subpart->index_count,
            reinterpret_cast<long *>(&m_num_child_shapes),
            &degenerate_count);
    }
    else
    {
        m_num_child_shapes = subpart->index_count / 3;
    }
}

c_mesh_subpart_shape::~c_mesh_subpart_shape(void)
{
}

void c_mesh_subpart_shape::getAabb(hkTransform const & localToWorld, float tolerance, hkAabb & out) const
{
    halt_tag_debug_untracked_jul_11_2011(251, "getAabb doesnt use transform");

    real_rectangle3d bounds = *global_null_rectangle3d;
    enclose_subpart_bounds(m_geometry, m_mesh_index, m_subpart_index, &bounds);

    hkVector4 center;
    hkVector4 half_extent;
    center.set(
        0.5f * (bounds.x0 + bounds.x1),
        0.5f * (bounds.y0 + bounds.y1),
        0.5f * (bounds.z0 + bounds.z1),
        0.0f);
    half_extent.set(
        0.5f * (bounds.x1 - bounds.x0),
        0.5f * (bounds.y1 - bounds.y0),
        0.5f * (bounds.z1 - bounds.z0),
        0.0f);

    assert_tag_debug_untracked_jul_11_2011(265, IN_RANGE_INCLUSIVE(half_extent(_x), k_real_epsilon, 10000.0f));
    assert_tag_debug_untracked_jul_11_2011(266, IN_RANGE_INCLUSIVE(half_extent(_y), k_real_epsilon, 10000.0f));
    assert_tag_debug_untracked_jul_11_2011(267, IN_RANGE_INCLUSIVE(half_extent(_z), k_real_epsilon, 10000.0f));

    hkAabbUtil::calcAabb(localToWorld, half_extent, center, tolerance, out);
}

hkpShapeKey c_mesh_subpart_shape::getFirstKey(void) const
{
    hkpShapeKey key = HK_INVALID_SHAPE_KEY;
    if (m_stripified)
    {
        s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&m_geometry->meshes, m_mesh_index, sizeof(s_mesh)));
        s_per_mesh_raw_data * mesh_data = static_cast<s_per_mesh_raw_data *>(tag_block_get_element_with_size(&m_geometry->per_mesh_temporary, m_mesh_index, sizeof(s_per_mesh_raw_data)));
        s_subpart * subpart = static_cast<s_subpart *>(tag_block_get_element_with_size(&mesh->subparts, m_subpart_index, sizeof(s_subpart)));
        vassert_tag_debug_untracked_jul_11_2011(328, false == mesh_data->is_index32(), "false==mesh_data->is_index32()");
        long next_key = find_next_valid_strip_triangle(
            static_cast<unsigned short *>(mesh_data->raw_indices.address) + subpart->index_start,
            subpart->index_count,
            -1);
        if (next_key >= 0)
        {
            key = next_key;
        }
    }
    else
    {
        key = 0;
    }
    return key;
}

hkpShapeKey c_mesh_subpart_shape::getNextKey(hkpShapeKey old_key) const
{
    hkpShapeKey key = HK_INVALID_SHAPE_KEY;
    s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&m_geometry->meshes, m_mesh_index, sizeof(s_mesh)));
    s_per_mesh_raw_data * mesh_data = static_cast<s_per_mesh_raw_data *>(tag_block_get_element_with_size(&m_geometry->per_mesh_temporary, m_mesh_index, sizeof(s_per_mesh_raw_data)));
    s_subpart * subpart = static_cast<s_subpart *>(tag_block_get_element_with_size(&mesh->subparts, m_subpart_index, sizeof(s_subpart)));

    if (old_key != HK_INVALID_SHAPE_KEY && old_key < static_cast<unsigned int>(subpart->index_count))
    {
        if (m_stripified)
        {
            vassert_tag_debug_untracked_jul_11_2011(356, false == mesh_data->is_index32(), "false==mesh_data->is_index32()");
            long next_key = find_next_valid_strip_triangle(
                static_cast<unsigned short *>(mesh_data->raw_indices.address) + subpart->index_start,
                subpart->index_count,
                old_key);
            if (next_key >= 0)
            {
                key = next_key;
            }
        }
        else
        {
            long next_key = old_key + 3;
            if (next_key < subpart->index_count)
            {
                key = next_key;
            }
        }
    }
    return key;
}

bool c_mesh_subpart_shape::isValidKey(hkpShapeKey key) const
{
    s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&m_geometry->meshes, m_mesh_index, sizeof(s_mesh)));
    s_subpart * subpart = static_cast<s_subpart *>(tag_block_get_element_with_size(&mesh->subparts, m_subpart_index, sizeof(s_subpart)));
    return VALID_INDEX(key, static_cast<unsigned int>(subpart->index_count));
}

hkpShape const * c_mesh_subpart_shape::getChildShape(hkpShapeKey key, char (&buffer)[512]) const
{
    s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&m_geometry->meshes, m_mesh_index, sizeof(s_mesh)));
    s_per_mesh_raw_data * mesh_data = static_cast<s_per_mesh_raw_data *>(tag_block_get_element_with_size(&m_geometry->per_mesh_temporary, m_mesh_index, sizeof(s_per_mesh_raw_data)));
    s_subpart * subpart = static_cast<s_subpart *>(tag_block_get_element_with_size(&mesh->subparts, m_subpart_index, sizeof(s_subpart)));

    assert_tag_debug_untracked_jul_11_2011(392, mesh && mesh_data && subpart);
    assert_tag_debug_untracked_jul_11_2011(393, VALID_INDEX(key, subpart->index_count));

    hkVector4 vertices[3];
    void * raw_indices = NULL;
    if (mesh_data->is_index32())
    {
        raw_indices = static_cast<unsigned long *>(mesh_data->raw_indices32.address) + subpart->index_start;
    }
    else
    {
        raw_indices = static_cast<unsigned short *>(mesh_data->raw_indices.address) + subpart->index_start;
    }

    for (int point_index = 0; point_index < 3; point_index++)
    {
        vassert_tag_debug_untracked_jul_11_2011(433, VALID_INDEX(key + point_index, static_cast<unsigned int>(subpart->index_count)), "VALID_INDEX(key+point_index, subpart->index_count)");
        long vertex_index;
        if (mesh_data->is_index32())
        {
            vertex_index = static_cast<unsigned long *>(raw_indices)[key + point_index];
        }
        else
        {
            vertex_index = static_cast<unsigned short *>(raw_indices)[key + point_index];
        }
        s_raw_vertex * raw_vertex = static_cast<s_raw_vertex *>(tag_block_get_element_with_size(&mesh_data->raw_vertices, vertex_index, sizeof(s_raw_vertex)));
        real_point3d const * vertex = &raw_vertex->position;

        vassert_tag_debug_untracked_jul_11_2011(
            446,
            valid_real_point3d(vertex),
            c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "vertex", vertex->x, vertex->y, vertex->z));
        assert_tag_debug_untracked_jul_11_2011(447, IN_RANGE_INCLUSIVE(vertex->x, -10000.f, 10000.0f));
        assert_tag_debug_untracked_jul_11_2011(448, IN_RANGE_INCLUSIVE(vertex->y, -10000.f, 10000.0f));
        assert_tag_debug_untracked_jul_11_2011(449, IN_RANGE_INCLUSIVE(vertex->z, -10000.f, 10000.0f));

        matrix4x3_transform_point(&m_transform, vertex, reinterpret_cast<real_point3d *>(&vertices[point_index](0)));
        vertices[point_index](3) = 0.0f;
    }

    return new (buffer) hkpTriangleShape(vertices[0], vertices[1], vertices[2], hkConvexShapeDefaultRadius);
}

float c_mesh_subpart_shape::getMaximumProjection(hkVector4 const & direction) const
{
    s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&m_geometry->meshes, m_mesh_index, sizeof(s_mesh)));
    s_per_mesh_raw_data * mesh_data = static_cast<s_per_mesh_raw_data *>(tag_block_get_element_with_size(&m_geometry->per_mesh_temporary, m_mesh_index, sizeof(s_per_mesh_raw_data)));
    s_subpart * subpart = static_cast<s_subpart *>(tag_block_get_element_with_size(&mesh->subparts, m_subpart_index, sizeof(s_subpart)));

    assert_tag_debug_untracked_jul_11_2011(467, mesh && mesh_data && subpart);

    real max_projection = k_real_min;
    hkpShapeKey key = getFirstKey();
    while (isValidKey(key))
    {
    for (int point_index = 0; point_index < 3; point_index++)
    {
        vassert_tag_debug_untracked_jul_11_2011(480, VALID_INDEX(key + point_index, static_cast<unsigned int>(subpart->index_count)), "VALID_INDEX(key+point_index, subpart->index_count)");
        s_raw_vertex * raw_vertex = static_cast<s_raw_vertex *>(tag_block_get_element_with_size(&mesh_data->raw_vertices, mesh_data->get_vertex_index(subpart->index_start + key + point_index), sizeof(s_raw_vertex)));
        real_point3d const * vertex = &raw_vertex->position;

        vassert_tag_debug_untracked_jul_11_2011(
            484,
            valid_real_point3d(vertex),
            c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "vertex", vertex->x, vertex->y, vertex->z));
        assert_tag_debug_untracked_jul_11_2011(485, IN_RANGE_INCLUSIVE(vertex->x, -10000.f, 10000.0f));
        assert_tag_debug_untracked_jul_11_2011(486, IN_RANGE_INCLUSIVE(vertex->y, -10000.f, 10000.0f));
        assert_tag_debug_untracked_jul_11_2011(487, IN_RANGE_INCLUSIVE(vertex->z, -10000.f, 10000.0f));

        real_point3d transformed_vertex;
        matrix4x3_transform_point(&m_transform, vertex, &transformed_vertex);
        real dot = dot_product3d(reinterpret_cast<vector3d const *>(&transformed_vertex), reinterpret_cast<vector3d const *>(&direction));
        max_projection = MAX(max_projection, dot);
    }
        key = getNextKey(key);
    }
    return max_projection;
}

c_mesh_part_shape::c_mesh_part_shape(s_render_geometry * geometry, int mesh_index, long part_index, real_matrix4x3 const * transform) :
    c_mesh_shape(geometry, mesh_index, _mesh_shape_type_part, transform)
{
    m_part_index = part_index;

    s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&m_geometry->meshes, m_mesh_index, sizeof(s_mesh)));
    s_per_mesh_raw_data * mesh_data = static_cast<s_per_mesh_raw_data *>(tag_block_get_element_with_size(&m_geometry->per_mesh_temporary, m_mesh_index, sizeof(s_per_mesh_raw_data)));
    s_part * part = static_cast<s_part *>(tag_block_get_element_with_size(&mesh->parts, m_part_index, sizeof(s_part)));
    assert_tag_debug_untracked_jul_11_2011(517, part->index_count > 0);

    if (m_stripified)
    {
        long degenerate_count = 0;
        vassert_tag_debug_untracked_jul_11_2011(522, false == mesh_data->is_index32(), "false==mesh_data->is_index32()");
        count_strip_triangles(
            static_cast<unsigned short *>(mesh_data->raw_indices.address) + part->index_start,
            part->index_count,
            reinterpret_cast<long *>(&m_num_child_shapes),
            &degenerate_count);
    }
    else
    {
        m_num_child_shapes = part->index_count / 3;
    }
}

c_mesh_part_shape::~c_mesh_part_shape(void)
{
}

void c_mesh_part_shape::getAabb(hkTransform const & localToWorld, float tolerance, hkAabb & out) const
{
    halt_tag_debug_untracked_jul_11_2011(535, "getAabb doesnt use transform");

    real_rectangle3d bounds = *global_null_rectangle3d;
    enclose_part_bounds(m_geometry, m_mesh_index, m_part_index, &bounds);

    hkVector4 center;
    hkVector4 half_extent;
    center.set(
        0.5f * (bounds.x0 + bounds.x1),
        0.5f * (bounds.y0 + bounds.y1),
        0.5f * (bounds.z0 + bounds.z1),
        0.0f);
    half_extent.set(
        0.5f * (bounds.x1 - bounds.x0),
        0.5f * (bounds.y1 - bounds.y0),
        0.5f * (bounds.z1 - bounds.z0),
        0.0f);

    assert_tag_debug_untracked_jul_11_2011(544, IN_RANGE_INCLUSIVE(half_extent(_x), k_real_epsilon, 10000.0f));
    assert_tag_debug_untracked_jul_11_2011(545, IN_RANGE_INCLUSIVE(half_extent(_y), k_real_epsilon, 10000.0f));
    assert_tag_debug_untracked_jul_11_2011(546, IN_RANGE_INCLUSIVE(half_extent(_z), k_real_epsilon, 10000.0f));

    hkAabbUtil::calcAabb(localToWorld, half_extent, center, tolerance, out);
}

hkpShapeKey c_mesh_part_shape::getFirstKey(void) const
{
    hkpShapeKey key = HK_INVALID_SHAPE_KEY;
    if (m_stripified)
    {
        s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&m_geometry->meshes, m_mesh_index, sizeof(s_mesh)));
        s_per_mesh_raw_data * mesh_data = static_cast<s_per_mesh_raw_data *>(tag_block_get_element_with_size(&m_geometry->per_mesh_temporary, m_mesh_index, sizeof(s_per_mesh_raw_data)));
        s_part * part = static_cast<s_part *>(tag_block_get_element_with_size(&mesh->parts, m_part_index, sizeof(s_part)));
        vassert_tag_debug_untracked_jul_11_2011(605, false == mesh_data->is_index32(), "false==mesh_data->is_index32()");
        long next_key = find_next_valid_strip_triangle(
            static_cast<unsigned short *>(mesh_data->raw_indices.address) + part->index_start,
            part->index_count,
            -1);
        if (next_key >= 0)
        {
            key = next_key;
        }
    }
    else
    {
        key = 0;
    }
    return key;
}

hkpShapeKey c_mesh_part_shape::getNextKey(hkpShapeKey old_key) const
{
    hkpShapeKey result = HK_INVALID_SHAPE_KEY;
    s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&m_geometry->meshes, m_mesh_index, sizeof(s_mesh)));
    s_per_mesh_raw_data * mesh_data = static_cast<s_per_mesh_raw_data *>(tag_block_get_element_with_size(&m_geometry->per_mesh_temporary, m_mesh_index, sizeof(s_per_mesh_raw_data)));
    s_part * part = static_cast<s_part *>(tag_block_get_element_with_size(&mesh->parts, m_part_index, sizeof(s_part)));

    if (old_key != HK_INVALID_SHAPE_KEY && old_key < static_cast<unsigned int>(part->index_count))
    {
        if (m_stripified)
        {
            vassert_tag_debug_untracked_jul_11_2011(634, false == mesh_data->is_index32(), "false==mesh_data->is_index32()");
            long next_key = find_next_valid_strip_triangle(
                static_cast<unsigned short *>(mesh_data->raw_indices.address) + part->index_start,
                part->index_count,
                old_key);
            if (next_key >= 0)
            {
                result = next_key;
            }
        }
        else
        {
            long next_key = old_key + 3;
            if (next_key < part->index_count)
            {
                result = next_key;
            }
        }
    }
    return result;
}

bool c_mesh_part_shape::isValidKey(hkpShapeKey key) const
{
    s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&m_geometry->meshes, m_mesh_index, sizeof(s_mesh)));
    s_part * part = static_cast<s_part *>(tag_block_get_element_with_size(&mesh->parts, m_part_index, sizeof(s_part)));
    return VALID_INDEX(key, static_cast<unsigned int>(part->index_count));
}

hkpShape const * c_mesh_part_shape::getChildShape(hkpShapeKey key, char (&buffer)[512]) const
{
    s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&m_geometry->meshes, m_mesh_index, sizeof(s_mesh)));
    s_per_mesh_raw_data * mesh_data = static_cast<s_per_mesh_raw_data *>(tag_block_get_element_with_size(&m_geometry->per_mesh_temporary, m_mesh_index, sizeof(s_per_mesh_raw_data)));
    s_part * part = static_cast<s_part *>(tag_block_get_element_with_size(&mesh->parts, m_part_index, sizeof(s_part)));

    assert_tag_debug_untracked_jul_11_2011(670, mesh && mesh_data && part);
    assert_tag_debug_untracked_jul_11_2011(671, VALID_INDEX(key, part->index_count));

    hkVector4 vertices[3];
    void * raw_indices;
    if (mesh_data->is_index32())
    {
        raw_indices = static_cast<unsigned long *>(mesh_data->raw_indices32.address) + part->index_start;
    }
    else
    {
        raw_indices = static_cast<unsigned short *>(mesh_data->raw_indices.address) + part->index_start;
    }

    for (int point_index = 0; point_index < 3; point_index++)
    {
        vassert_tag_debug_untracked_jul_11_2011(706, VALID_INDEX(key + point_index, static_cast<unsigned int>(part->index_count)), "VALID_INDEX(key+point_index, part->index_count)");
        long vertex_index;
        if (mesh_data->is_index32())
        {
            vertex_index = static_cast<unsigned long *>(raw_indices)[key + point_index];
        }
        else
        {
            vertex_index = static_cast<unsigned short *>(raw_indices)[key + point_index];
        }
        s_raw_vertex * raw_vertex = static_cast<s_raw_vertex *>(tag_block_get_element_with_size(&mesh_data->raw_vertices, vertex_index, sizeof(s_raw_vertex)));
        real_point3d const * vertex = &raw_vertex->position;

        vassert_tag_debug_untracked_jul_11_2011(
            720,
            valid_real_point3d(vertex),
            c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "vertex", vertex->x, vertex->y, vertex->z));
        assert_tag_debug_untracked_jul_11_2011(721, IN_RANGE_INCLUSIVE(vertex->x, -10000.f, 10000.0f));
        assert_tag_debug_untracked_jul_11_2011(722, IN_RANGE_INCLUSIVE(vertex->y, -10000.f, 10000.0f));
        assert_tag_debug_untracked_jul_11_2011(723, IN_RANGE_INCLUSIVE(vertex->z, -10000.f, 10000.0f));

        matrix4x3_transform_point(&m_transform, vertex, reinterpret_cast<real_point3d *>(&vertices[point_index](0)));
        vertices[point_index](3) = 0.0f;
    }

    return new (buffer) hkpTriangleShape(vertices[0], vertices[1], vertices[2], hkConvexShapeDefaultRadius);
}

float c_mesh_part_shape::getMaximumProjection(hkVector4 const & direction) const
{
    s_mesh * mesh = static_cast<s_mesh *>(tag_block_get_element_with_size(&m_geometry->meshes, m_mesh_index, sizeof(s_mesh)));
    s_per_mesh_raw_data * mesh_data = static_cast<s_per_mesh_raw_data *>(tag_block_get_element_with_size(&m_geometry->per_mesh_temporary, m_mesh_index, sizeof(s_per_mesh_raw_data)));
    s_part * part = static_cast<s_part *>(tag_block_get_element_with_size(&mesh->parts, m_part_index, sizeof(s_part)));

    assert_tag_debug_untracked_jul_11_2011(741, mesh && mesh_data && part);

    real max_projection = k_real_min;
    hkpShapeKey key = getFirstKey();
    while (isValidKey(key))
    {
        for (int point_index = 0; point_index < 3; point_index++)
        {
            vassert_tag_debug_untracked_jul_11_2011(753, VALID_INDEX(key + point_index, static_cast<unsigned int>(part->index_count)), "VALID_INDEX(key+point_index, part->index_count)");
            s_raw_vertex * raw_vertex = static_cast<s_raw_vertex *>(tag_block_get_element_with_size(&mesh_data->raw_vertices, mesh_data->get_vertex_index(part->index_start + key + point_index), sizeof(s_raw_vertex)));
            real_point3d const * vertex = &raw_vertex->position;

            vassert_tag_debug_untracked_jul_11_2011(
                758,
                valid_real_point3d(vertex),
                c_string_builder("%s: assert_valid_real_point3d(%f, %f, %f)", "vertex", vertex->x, vertex->y, vertex->z));
            assert_tag_debug_untracked_jul_11_2011(759, IN_RANGE_INCLUSIVE(vertex->x, -10000.f, 10000.0f));
            assert_tag_debug_untracked_jul_11_2011(760, IN_RANGE_INCLUSIVE(vertex->y, -10000.f, 10000.0f));
            assert_tag_debug_untracked_jul_11_2011(761, IN_RANGE_INCLUSIVE(vertex->z, -10000.f, 10000.0f));

            real_point3d transformed_vertex;
            matrix4x3_transform_point(&m_transform, vertex, &transformed_vertex);
            real dot = dot_product3d(reinterpret_cast<vector3d const *>(&transformed_vertex), reinterpret_cast<vector3d const *>(&direction));
            max_projection = MAX(max_projection, dot);
        }
        key = getNextKey(key);
    }
    return max_projection;
}

/* ---------- private code */
