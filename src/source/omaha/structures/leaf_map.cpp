/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\structures\\leaf_map.cpp"

#include "omaha\structures\leaf_map.h"

#include <string.h>
#include <math.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\cseries\progress.h"
#include "omaha\errors\error_report_render.h"
#include "omaha\math\color_math.h"
#include "omaha\memory\array.h"
#include "omaha\profiler\profiler.h"
#include "omaha\render\render_debug.h"
#include "omaha\structures\instanced_geometry_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable map_leaf_face_vertex_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition map_leaf_face_vertex_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim map_leaf_face_vertex_block_struct_definition_vtable_shim(&map_leaf_face_vertex_block_struct_definition_legacy_vtable, &map_leaf_face_vertex_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable map_leaf_face_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition map_leaf_face_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim map_leaf_face_block_struct_definition_vtable_shim(&map_leaf_face_block_struct_definition_legacy_vtable, &map_leaf_face_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable map_leaf_connection_index_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition map_leaf_connection_index_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim map_leaf_connection_index_block_struct_definition_vtable_shim(&map_leaf_connection_index_block_struct_definition_legacy_vtable, &map_leaf_connection_index_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable global_map_leaf_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition global_map_leaf_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim global_map_leaf_block_struct_definition_vtable_shim(&global_map_leaf_block_struct_definition_legacy_vtable, &global_map_leaf_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable leaf_connection_vertex_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition leaf_connection_vertex_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim leaf_connection_vertex_block_struct_definition_vtable_shim(&leaf_connection_vertex_block_struct_definition_legacy_vtable, &leaf_connection_vertex_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable global_leaf_connection_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition global_leaf_connection_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim global_leaf_connection_block_struct_definition_vtable_shim(&global_leaf_connection_block_struct_definition_legacy_vtable, &global_leaf_connection_block_struct_definition_manual_fixup);

static s_tag_field map_leaf_face_vertex_block_fields[] =
{
    { _field_real_point_3d, "vertex*", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};
static s_tag_struct_definition map_leaf_face_vertex_block_struct_definition = { "map_leaf_face_vertex_block", "map_leaf_face_vertex_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1433, { 0xF918DB0A, 0x67E04ADB, 0x9440FD77, 0x21A4734D }, map_leaf_face_vertex_block_fields, sizeof(real_point3d), "sizeof(real_point3d)", 0, 0xFFFFFFFF, -1, NULL, 0, NULL, 0, NULL, false, &map_leaf_face_vertex_block_struct_definition_vtable_shim };
static s_tag_block_definition map_leaf_face_vertex_block = { "map_leaf_face_vertex_block", "map_leaf_face_vertex_block", MAXIMUM_VERTICES_PER_LEAF_CONNECTION, "MAXIMUM_VERTICES_PER_LEAF_CONNECTION", &map_leaf_face_vertex_block_struct_definition };

static s_tag_field map_leaf_face_block_fields[] =
{
    { _field_long_integer, "node index*", NULL, NULL },
    { _field_block, "vertices*", &map_leaf_face_vertex_block, NULL },
    { _field_terminator, NULL, NULL, NULL },
};
static s_tag_struct_definition map_leaf_face_block_struct_definition = { "map_leaf_face_block", "map_leaf_face_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1440, { 0x76C78229, 0x504B49E6, 0xAE70E1D0, 0x63A16B1E }, map_leaf_face_block_fields, sizeof(map_leaf_face), "sizeof(struct map_leaf_face)", 0, 0xFFFFFFFF, -1, NULL, 0, NULL, 0, NULL, false, &map_leaf_face_block_struct_definition_vtable_shim };
static s_tag_block_definition map_leaf_face_block = { "map_leaf_face_block", "map_leaf_face_block", MAXIMUM_FACES_PER_MAP_LEAF, "MAXIMUM_FACES_PER_MAP_LEAF", &map_leaf_face_block_struct_definition };

static s_tag_field map_leaf_connection_index_block_fields[] =
{
    { _field_long_integer, "connection index*", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};
static s_tag_struct_definition map_leaf_connection_index_block_struct_definition = { "map_leaf_connection_index_block", "map_leaf_connection_index_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1450, { 0xDE3F27ED, 0x242A469D, 0xAF139C96, 0xFB3C81EA }, map_leaf_connection_index_block_fields, sizeof(long), "sizeof(long)", 0, 0xFFFFFFFF, -1, NULL, 0, NULL, 0, NULL, false, &map_leaf_connection_index_block_struct_definition_vtable_shim };
static s_tag_block_definition map_leaf_connection_index_block = { "map_leaf_connection_index_block", "map_leaf_connection_index_block", MAXIMUM_CONNECTIONS_PER_MAP_LEAF, "MAXIMUM_CONNECTIONS_PER_MAP_LEAF", &map_leaf_connection_index_block_struct_definition };

static s_tag_field global_map_leaf_block_fields[] =
{
    { _field_block, "faces*", &map_leaf_face_block, NULL },
    { _field_block, "connection indices*", &map_leaf_connection_index_block, NULL },
    { _field_terminator, NULL, NULL, NULL },
};
s_tag_block_definition global_map_leaf_block = { "global_map_leaf_block", "global_map_leaf_block", MAXIMUM_LEAVES_PER_BSP3D(true), "((true) ? 16*((1<<(k_bsp3d_node_child_index_bits-1))) : ((1<<(k_bsp3d_node_child_index_bits-1))))", &global_map_leaf_block_struct_definition };
s_tag_struct_definition global_map_leaf_block_struct_definition = { "global_map_leaf_block", "global_map_leaf_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1457, { 0x7963BAF0, 0x35ED4A23, 0x91FEC7CC, 0xC9477083 }, global_map_leaf_block_fields, sizeof(map_leaf), "sizeof(struct map_leaf)", 0, 0xFFFFFFFF, -1, NULL, 0, NULL, 0, NULL, false, &global_map_leaf_block_struct_definition_vtable_shim };

static s_tag_field leaf_connection_vertex_block_fields[] =
{
    { _field_real_point_3d, "vertex*", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};
static s_tag_struct_definition leaf_connection_vertex_block_struct_definition = { "leaf_connection_vertex_block", "leaf_connection_vertex_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1467, { 0x421E487D, 0x11484CA1, 0x853701FC, 0x69284A5C }, leaf_connection_vertex_block_fields, sizeof(real_point3d), "sizeof(real_point3d)", 0, 0xFFFFFFFF, -1, NULL, 0, NULL, 0, NULL, false, &leaf_connection_vertex_block_struct_definition_vtable_shim };
static s_tag_block_definition leaf_connection_vertex_block = { "leaf_connection_vertex_block", "leaf_connection_vertex_block", MAXIMUM_VERTICES_PER_LEAF_CONNECTION, "MAXIMUM_VERTICES_PER_LEAF_CONNECTION", &leaf_connection_vertex_block_struct_definition };

static s_tag_field global_leaf_connection_block_fields[] =
{
    { _field_long_integer, "plane index*", NULL, NULL },
    { _field_long_integer, "back leaf index*", NULL, NULL },
    { _field_long_integer, "front leaf index*", NULL, NULL },
    { _field_block, "vertices*", &leaf_connection_vertex_block, NULL },
    { _field_real, "area*", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};
s_tag_block_definition global_leaf_connection_block = { "global_leaf_connection_block", "global_leaf_connection_block", MAXIMUM_CONNECTIONS_PER_LEAF_MAP, "MAXIMUM_CONNECTIONS_PER_LEAF_MAP", &global_leaf_connection_block_struct_definition };
s_tag_struct_definition global_leaf_connection_block_struct_definition = { "global_leaf_connection_block", "global_leaf_connection_block", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1474, { 0x7FE10580, 0x88974F2E, 0x810AB1B9, 0xD47E3481 }, global_leaf_connection_block_fields, sizeof(leaf_connection), "sizeof(struct leaf_connection)", 0, 0xFFFFFFFF, -1, NULL, 0, NULL, 0, NULL, false, &global_leaf_connection_block_struct_definition_vtable_shim };

/* ---------- public code */

void leaf_map_initialize(leaf_map * map)
{
    assert_tag_debug_untracked_jul_11_2011(171, map);
    memset(map, 0, sizeof(leaf_map));
    tag_block_initialize(&map->leaves, &global_map_leaf_block);
    tag_block_initialize(&map->connections, &global_leaf_connection_block);
}

bool leaf_map_new(leaf_map * map, leaf_map_input_data const * input, float epsilon)
{
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(187, map);
    assert_tag_debug_untracked_jul_11_2011(188, input);

    static long profile_definition_index = profiler_add_new_definition("leaf_map_new", 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 190);
    c_profile_instance profile_scope(profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        profile_scope.begin();
    }

    tag_block_resize(&map->connections, 0);
    tag_block_resize(&map->leaves, 0);

    if (!tag_block_resize(&map->leaves, input->leaf_count))
    {
        generate_event(_event_critical, "could not resize leaf map leaves block");
        success = false;
    }
    else if (input->bsp3d_node_count > 0)
    {
        if (success && !build_leaf_map(map, input, epsilon))
        {
            generate_event(_event_critical, "build_leaf_map failed");
            success = false;
        }
        if (success && !remove_sliver_connections(map, input))
        {
            generate_event(_event_critical, "report_sliver_connections failed");
            success = false;
        }
        if (success && !build_leaf_connection_designators(map))
        {
            generate_event(_event_critical, "build_leaf_connection_designators failed");
            success = false;
        }
    }

    profile_scope.end();
    return success;
}

void leaf_map_update_indices(
    leaf_map * map,
    long node_count,
    long const * sorted_node_indices,
    long plane_count,
    long const * sorted_plane_indices,
    long leaf_count,
    long const * sorted_leaf_indices)
{
    assert_tag_debug_untracked_jul_11_2011(245, sorted_node_indices);
    assert_tag_debug_untracked_jul_11_2011(246, sorted_plane_indices);
    assert_tag_debug_untracked_jul_11_2011(247, sorted_leaf_indices);
    assert_tag_debug_untracked_jul_11_2011(248, leaf_count == map->leaves.count);

    long connection_index;
    for (long leaf_index = 0; leaf_index < map->leaves.count; leaf_index++)
    {
        map_leaf * leaf = static_cast<map_leaf *>(tag_block_get_element_with_size(&map->leaves, s_large_bsp3d_types::bsp3d_leaf_index_from_child_index(leaf_index), sizeof(map_leaf)));
        for (long face_index = 0; face_index < leaf->faces.count; face_index++)
        {
            map_leaf_face * face = static_cast<map_leaf_face *>(tag_block_get_element_with_size(&leaf->faces, face_index, sizeof(map_leaf_face)));
            long plane_index = s_large_bsp3d_types::bsp3d_plane_index(face->node_index);
            bool inverted = s_large_bsp3d_types::bsp3d_plane_is_negated(face->node_index);
            assert_tag_debug_untracked_jul_11_2011(261, (plane_index >= 0) && (plane_index < plane_count));
            face->node_index = s_large_bsp3d_types::bsp3d_plane_designator(sorted_plane_indices[plane_index], inverted);
        }
    }

    for (connection_index = 0; connection_index < map->connections.count; connection_index++)
    {
        leaf_connection * connection = static_cast<leaf_connection *>(tag_block_get_element_with_size(&map->connections, connection_index, sizeof(leaf_connection)));
        assert_tag_debug_untracked_jul_11_2011(270, (connection->plane_index >= 0) && (connection->plane_index < plane_count));
        connection->plane_index = sorted_plane_indices[connection->plane_index];
        assert_tag_debug_untracked_jul_11_2011(273, (connection->leaf_indices[0] >= 0) && (connection->leaf_indices[0] < leaf_count));
        assert_tag_debug_untracked_jul_11_2011(274, (connection->leaf_indices[1] >= 0) && (connection->leaf_indices[1] < leaf_count));
        connection->leaf_indices[0] = sorted_leaf_indices[connection->leaf_indices[0]];
        connection->leaf_indices[1] = sorted_leaf_indices[connection->leaf_indices[1]];
    }
}

long s_large_bsp3d_types::bsp3d_plane_designator(long plane_index, bool negated)
{
    return (plane_index & 0x7FFFFFFF) | (negated ? 0x80000000 : 0);
}

long s_large_bsp3d_types::bsp3d_plane_index(long plane_designator)
{
    return plane_designator & 0x7FFFFFFF;
}

bool s_large_bsp3d_types::bsp3d_plane_is_negated(long plane_designator)
{
    return (plane_designator & 0x80000000) != 0;
}

bool build_leaf_map(leaf_map * map, leaf_map_input_data const * input, float epsilon)
{
    bool success = true;
    build_leaf_map_data * data = new build_leaf_map_data();

    if (data && data->init())
    {
        data->map = map;
        data->input = input;
        data->epsilon = epsilon;
        data->visited_node_count = 0;
        data->total_node_count = input->bsp3d_node_count;
        data->plane_count = 0;
        data->face_sets[0]->face_count = 0;

        progress_new("building leaf map");
        success = build_leaf_map_recursive(data, 0);
        progress_done();
    }
    else
    {
        generate_event(_event_critical, "### OUT OF MEMORY couldn't allocate leaf map building structure");
        success = false;
    }

    if (data)
    {
        delete data;
    }

    return success;
}

build_leaf_map_data::build_leaf_map_data(void)
{
    memset(&face_sets, 0, sizeof(face_sets));
}

bool build_leaf_map_data::init(void)
{
    bool success = true;
    for (long index = 0; index < face_sets.get_count(); index++)
    {
        face_sets[index] = new build_leaf_map_face_set();
        if (!face_sets[index])
        {
            success = false;
            break;
        }
    }
    return success;
}

build_leaf_map_data::~build_leaf_map_data(void)
{
    for (long index = 0; index < face_sets.get_count(); index++)
    {
        if (face_sets[index])
        {
            delete face_sets[index];
            face_sets[index] = NULL;
        }
    }
}

bool build_leaf_map_recursive(build_leaf_map_data * data, long node_index)
{
    build_leaf_map_face_set * parent_face_set;
    s_static_array<real_point3d, MAXIMUM_VERTICES_PER_LEAF_CONNECTION> scratch_points;
    long count;
    large_bsp3d_node const * node_ptr;
    bool res;

    node_ptr = get_bsp_node(data->input, node_index);
    res = true;

    progress_update(data->visited_node_count, data->total_node_count);
    data->visited_node_count++;

    build_leaf_map_node_face(data, node_ptr->plane_index, true, &count, scratch_points);
    if (!bsp3d_build_back_and_front_connections(data, node_index, count, scratch_points.get_elements()))
    {
        res = false;
    }

    parent_face_set = data->face_sets[data->plane_count];
    build_leaf_map_face_set * dst_face_set = data->face_sets[data->plane_count + 1];

    assert_tag_debug_untracked_jul_11_2011(396, data->plane_count < MAXIMUM_BSP3D_DEPTH);
    assert_tag_debug_untracked_jul_11_2011(397, parent_face_set->face_count == data->plane_count);

    dst_face_set->face_count = parent_face_set->face_count + 1;
    short half;
    build_leaf_map_face * child_face_ptr = &dst_face_set->faces[dst_face_set->face_count - 1];
    build_leaf_map_node_face(data, node_ptr->plane_index, false, &child_face_ptr->vertex_count, child_face_ptr->vertices);

    for (half = 0; half < 2; half++)
    {
        long plane_des = s_large_bsp3d_types::bsp3d_plane_designator(node_ptr->plane_index, half == 0);
        dst_face_set->faces[dst_face_set->face_count - 1].plane_designator = plane_des;

        assert_tag_debug_untracked_jul_11_2011(418, parent_face_set->face_count == data->plane_count);
        for (long face_id = 0; face_id < parent_face_set->face_count; face_id++)
        {
            build_leaf_map_face const * src_face = &static_cast<build_leaf_map_face_set const *>(parent_face_set)->faces[face_id];
            build_leaf_map_face * child_face = &dst_face_set->faces[face_id];
            memcpy(child_face, src_face, sizeof(build_leaf_map_face));
            build_leaf_map_clip_face(
                data,
                s_large_bsp3d_types::bsp3d_plane_index(child_face->plane_designator),
                false,
                &child_face->vertex_count,
                child_face->vertices,
                plane_des);
        }

        assert_tag_debug_untracked_jul_11_2011(430, data->plane_count>=0 && data->plane_count<MAXIMUM_BSP3D_DEPTH);
        data->plane_designators[data->plane_count++] = plane_des;

        if (s_large_bsp3d_types::bsp3d_child_index_is_node(node_ptr->child_indices[half]))
        {
            if (!build_leaf_map_recursive(data, s_large_bsp3d_types::bsp3d_node_index_from_child_index(node_ptr->child_indices[half])))
            {
                res = false;
                break;
            }
        }
        else if (node_ptr->child_indices[half] != NONE)
        {
            if (!build_leaf_map_leaf_faces(data, s_large_bsp3d_types::bsp3d_leaf_index_from_child_index(node_ptr->child_indices[half])))
            {
                res = false;
                break;
            }
        }

        data->plane_count--;
        assert_tag_debug_untracked_jul_11_2011(454, data->plane_count>=0 && data->plane_count<MAXIMUM_BSP3D_DEPTH);
    }

    return res;
}

large_bsp3d_node const * get_bsp_node(leaf_map_input_data const * input, long node_index)
{
    assert_tag_debug_untracked_jul_11_2011(288, input);
    assert_tag_debug_untracked_jul_11_2011(289, input->bsp3d_nodes);
    assert_tag_debug_untracked_jul_11_2011(290, input->bsp3d_node_count>=0);
    vassert_tag_debug_untracked_jul_11_2011(
        292,
        (node_index >= 0) && (node_index < input->bsp3d_node_count),
        c_string_builder("leaf map: #%d is not a valid bsp node index in [#0,#%d)", node_index, input->bsp3d_node_count));
    return &input->bsp3d_nodes[node_index];
}

void build_leaf_map_clip_face(
    build_leaf_map_data const * data,
    long plane_index,
    bool is_node_face,
    long * face_vertex_count,
    s_static_array<real_point3d, MAXIMUM_VERTICES_PER_LEAF_CONNECTION> & face_vertices,
    long clip_plane_designator)
{
    assert_tag_debug_untracked_jul_11_2011(494, face_vertex_count);

    s_static_array<real_point3d, MAXIMUM_VERTICES_PER_LEAF_CONNECTION> clipped_points;
    long out_count = leaf_map_clip_polygon(
        data->input,
        is_node_face ? data->epsilon : -data->epsilon,
        is_node_face,
        plane_index,
        *face_vertex_count,
        face_vertices.get_elements(),
        clip_plane_designator,
        clipped_points);

    *face_vertex_count = out_count;
    if (out_count > 0)
    {
        memcpy(face_vertices.get_elements(), clipped_points.get_elements(), out_count * sizeof(real_point3d));
    }
}

long leaf_map_clip_polygon(
    leaf_map_input_data const * input,
    float epsilon,
    bool is_node_face,
    long plane_index,
    long vertex_count,
    real_point3d const * points,
    long clip_plane_designator,
    s_static_array<real_point3d, MAXIMUM_VERTICES_PER_LEAF_CONNECTION> & output_points)
{
    plane3d const * face_plane = get_bsp_plane(input, plane_index);
    plane3d const * split_plane = get_bsp_plane(input, s_large_bsp3d_types::bsp3d_plane_index(clip_plane_designator));
    float epsilon_scaled = is_node_face ? (epsilon * cross_product_magnitude3d(&face_plane->n, &split_plane->n)) : epsilon;
    bool flip = !s_large_bsp3d_types::bsp3d_plane_is_negated(clip_plane_designator);

    assert_tag_debug_untracked_jul_11_2011(477, points);
    return plane3d_clip_polygon(
        split_plane,
        flip,
        epsilon_scaled,
        vertex_count,
        points,
        output_points.get_count(),
        output_points.get_elements());
}

plane3d const * get_bsp_plane(leaf_map_input_data const * input, long plane_index)
{
    assert_tag_debug_untracked_jul_11_2011(301, input);
    assert_tag_debug_untracked_jul_11_2011(302, input->bsp3d_planes);
    assert_tag_debug_untracked_jul_11_2011(303, input->bsp3d_plane_count>=0);
    vassert_tag_debug_untracked_jul_11_2011(
        305,
        (plane_index >= 0) && (plane_index < input->bsp3d_plane_count),
        c_string_builder("leaf map: #%d is not a valid bsp plane index in [#0,#%d)", plane_index, input->bsp3d_plane_count));
    return &input->bsp3d_planes[plane_index];
}

void build_leaf_map_node_face(
    build_leaf_map_data const * data,
    long plane_index,
    bool is_node_face,
    long * face_vertex_count,
    s_static_array<real_point3d, MAXIMUM_VERTICES_PER_LEAF_CONNECTION> & face_vertices)
{
    assert_tag_debug_untracked_jul_11_2011(515, data);
    assert_tag_debug_untracked_jul_11_2011(516, face_vertex_count);

    s_static_array<real_point3d, MAXIMUM_VERTICES_PER_LEAF_CONNECTION> points;
    long point_count = build_infinite_polygon_on_plane(get_bsp_plane(data->input, plane_index), &data->input->world_bounds, points);

    for (short index = 0; index < data->plane_count; index++)
    {
        build_leaf_map_clip_face(data, plane_index, is_node_face, &point_count, points, data->plane_designators[index]);
    }

    *face_vertex_count = point_count;
    assert_tag_debug_untracked_jul_11_2011(534, point_count<=face_vertices.get_count() && point_count<=points.get_count());
    if (point_count > 0)
    {
        memcpy(face_vertices.get_elements(), points.get_elements(), point_count * sizeof(real_point3d));
    }
}

long build_infinite_polygon_on_plane(
    plane3d const * plane,
    real_rectangle3d const * bounds,
    s_static_array<real_point3d, MAXIMUM_VERTICES_PER_LEAF_CONNECTION> & points)
{
    short projection_axis = projection_from_vector3d(&plane->n);
    bool sign = projection_sign_from_vector3d(&plane->n, projection_axis);
    float x0 = bounds->m[global_projection3d_mappings[projection_axis][sign][0]][0];
    float x1 = bounds->m[global_projection3d_mappings[projection_axis][sign][0]][1];
    float y0 = bounds->m[global_projection3d_mappings[projection_axis][sign][1]][0];
    float y1 = bounds->m[global_projection3d_mappings[projection_axis][sign][1]][1];

    real_point2d points2d[k_vertices_per_quadrilateral_count];
    set_real_point2d(&points2d[0], x0, y0);
    set_real_point2d(&points2d[1], x1, y0);
    set_real_point2d(&points2d[2], x1, y1);
    set_real_point2d(&points2d[3], x0, y1);

    assert_tag_debug_untracked_jul_11_2011(562, k_vertices_per_quadrilateral_count<=points.get_count());
    project_polygon2d(k_vertices_per_quadrilateral_count, points2d, plane, projection_axis, sign, points.get_elements());
    return k_vertices_per_quadrilateral_count;
}

bool bsp3d_build_back_and_front_connections(
    build_leaf_map_data const * data,
    long node_index,
    long vertex_count,
    real_point3d const * vertices)
{
    large_bsp3d_node const * node = get_bsp_node(data->input, node_index);
    bsp3d_clip_connection_data connection_data;
    connection_data.map = data->map;
    connection_data.input = data->input;
    connection_data.epsilon = data->epsilon;
    connection_data.plane_index = node->plane_index;
    connection_data.build_connections_to_leaf_index = NONE;
    connection_data.node_index = node->child_indices[1];
    connection_data.proc = bsp3d_build_front_connections;

    return bsp3d_clip_connection_recursive(&connection_data, node->child_indices[0], static_cast<short>(vertex_count), vertices);
}

bool bsp3d_build_front_connections(
    bsp3d_clip_connection_data const * data,
    long leaf_index,
    long vertex_count,
    real_point3d const * vertices)
{
    bsp3d_clip_connection_data connection_data = *data;
    connection_data.build_connections_to_leaf_index = leaf_index;
    connection_data.proc = bsp3d_build_single_connection;
    connection_data.node_index = NONE;

    return bsp3d_clip_connection_recursive(&connection_data, data->node_index, static_cast<short>(vertex_count), vertices);
}

bool bsp3d_build_single_connection(
    bsp3d_clip_connection_data const * data,
    long leaf_index,
    long vertex_count,
    real_point3d const * vertices)
{
    long connection_index = tag_block_add_element(&data->map->connections);
    if (connection_index == NONE)
    {
        return false;
    }
    else
    {
        leaf_connection * connection = static_cast<leaf_connection *>(tag_block_get_element_with_size(&data->map->connections, connection_index, sizeof(leaf_connection)));
        assert_tag_debug_untracked_jul_11_2011(634, (data->build_connections_to_leaf_index >= 0) && (data->build_connections_to_leaf_index < data->input->leaf_count));
        assert_tag_debug_untracked_jul_11_2011(635, (leaf_index >= 0) && (leaf_index < data->input->leaf_count));
        assert_tag_debug_untracked_jul_11_2011(636, data->build_connections_to_leaf_index != leaf_index);

        connection->plane_index = data->plane_index;
        connection->leaf_indices[0] = data->build_connections_to_leaf_index;
        connection->leaf_indices[1] = leaf_index;
        connection->area = polygon3d_area(vertex_count, vertices, &get_bsp_plane(data->input, data->plane_index)->n);

        if (!tag_block_resize(&connection->vertices, vertex_count))
        {
            return false;
        }
        else
        {
            memcpy(connection->vertices.address, vertices, vertex_count * sizeof(real_point3d));
        }
    }

    return true;
}

bool bsp3d_clip_connection_recursive(
    bsp3d_clip_connection_data const * data,
    long child_index,
    short vertex_count,
    real_point3d const * vertices)
{
    if (vertex_count > 0)
    {
        if (s_large_bsp3d_types::bsp3d_child_index_is_node(child_index))
        {
            long child_side;
            large_bsp3d_node const * node = get_bsp_node(data->input, s_large_bsp3d_types::bsp3d_node_index_from_child_index(child_index));
            for (child_side = 0; child_side < 2; child_side++)
            {
                s_static_array<real_point3d, MAXIMUM_VERTICES_PER_LEAF_CONNECTION> clipped_vertices;
                short out_count = static_cast<short>(leaf_map_clip_polygon(
                    data->input,
                    data->epsilon,
                    true,
                    node->plane_index,
                    vertex_count,
                    vertices,
                    s_large_bsp3d_types::bsp3d_plane_designator(node->plane_index, child_side == 0),
                    clipped_vertices));
                if (!bsp3d_clip_connection_recursive(data, node->child_indices[child_side], out_count, clipped_vertices.get_elements()))
                {
                    return false;
                }
            }
        }
        else if (child_index != NONE)
        {
            return data->proc(data, s_large_bsp3d_types::bsp3d_leaf_index_from_child_index(child_index), vertex_count, vertices);
        }
    }

    return true;
}

bool build_leaf_map_leaf_faces(build_leaf_map_data * data, long child_index)
{
    map_leaf * leaf = static_cast<map_leaf *>(tag_block_get_element_with_size(&data->map->leaves, s_large_bsp3d_types::bsp3d_leaf_index_from_child_index(child_index), sizeof(map_leaf)));
    build_leaf_map_face_set const * face_set = data->face_sets[data->plane_count];
    long face_count = 0;
    bool success = true;

    for (long index = 0; index < face_set->face_count; index++)
    {
        if (face_set->faces[index].vertex_count > 0)
        {
            face_count++;
        }
    }

    if (!tag_block_resize(&leaf->faces, face_count))
    {
        generate_event(_event_warning, "### OUT OF MEMORY couldn't allocate %d leaf faces", face_count);
        success = false;
    }
    else
    {
        long used_face_count = 0;
        for (long index = 0; index < face_set->face_count; index++)
        {
            if (face_set->faces[index].vertex_count > 0)
            {
                build_leaf_map_face const * leaf_face = &face_set->faces[index];
                map_leaf_face * output_face = static_cast<map_leaf_face *>(tag_block_get_element_with_size(&leaf->faces, used_face_count++, sizeof(map_leaf_face)));
                output_face->node_index = leaf_face->plane_designator;

                if (!tag_block_resize(&output_face->vertices, leaf_face->vertex_count))
                {
                    generate_event(_event_warning, "### OUT OF MEMORY couldn't allocate %d leaf face vertices", leaf_face->vertex_count);
                    success = false;
                    break;
                }
                else
                {
                    assert_tag_debug_untracked_jul_11_2011(751, leaf_face->vertex_count<=leaf_face->vertices.get_count());
                    memcpy(output_face->vertices.address, leaf_face->vertices.get_elements(), leaf_face->vertex_count * sizeof(real_point3d));
                }
            }
        }

        assert_tag_debug_untracked_jul_11_2011(757, used_face_count == face_count);
    }

    return success;
}

bool remove_sliver_connections(leaf_map * map, leaf_map_input_data const * input)
{
    if (TEST_BIT(input->flags, _leaf_map_remove_sliver_connections_bit))
    {
        long connection_index;
        long new_count = 0;
        progress_new("removing sliver connections");

        for (connection_index = 0; connection_index < map->connections.count; connection_index++)
        {
            leaf_connection * connection = static_cast<leaf_connection *>(tag_block_get_element_with_size(&map->connections, connection_index, sizeof(leaf_connection)));
            progress_update(connection_index, map->connections.count);

            if (leaf_map_detect_sliver_connection(map, connection->area, connection->vertices.count, static_cast<real_point3d const *>(connection->vertices.address)))
            {
                connection->plane_index = NONE;
                connection->leaf_indices[0] = NONE;
                connection->leaf_indices[1] = NONE;
                tag_block_resize(&connection->vertices, 0);
            }
            else
            {
                long destination_index = new_count++;
                if (destination_index < connection_index)
                {
                    leaf_connection * destination = static_cast<leaf_connection *>(tag_block_get_element_with_size(&map->connections, destination_index, sizeof(leaf_connection)));
                    *destination = *connection;
                    connection->plane_index = NONE;
                    connection->leaf_indices[0] = NONE;
                    connection->leaf_indices[1] = NONE;
                    connection->vertices.count = 0;
                    connection->vertices.address = NULL;
                }
            }
        }

        tag_block_resize(&map->connections, new_count);
        progress_done();
    }

    return true;
}

bool leaf_map_detect_sliver_connection(
    leaf_map const * map,
    float area,
    long vertex_count,
    real_point3d const * vertices)
{
    if (vertex_count >= 3 && area > (1.0f / 65536.0f))
    {
        float perimeter = polygon3d_perimeter(vertex_count, vertices);
        if (perimeter > (1.0f / 65536.0f))
        {
            if (perimeter <= (area * 1024.0f))
            {
                return false;
            }
        }
    }

    return true;
}

bool build_leaf_connection_designators(leaf_map * map)
{
    progress_new("building leaf connections");

    long connection_index;
    long leaf_side;
    for (connection_index = 0; connection_index < map->connections.count; connection_index++)
    {
        leaf_connection * connection = static_cast<leaf_connection *>(tag_block_get_element_with_size(&map->connections, connection_index, sizeof(leaf_connection)));
        progress_update(connection_index, map->connections.count);

        for (leaf_side = 0; leaf_side < 2; leaf_side++)
        {
            map_leaf * leaf = static_cast<map_leaf *>(tag_block_get_element_with_size(&map->leaves, s_large_bsp3d_types::bsp3d_leaf_index_from_child_index(connection->leaf_indices[leaf_side]), sizeof(map_leaf)));
            long element_index = tag_block_add_element(&leaf->connection_designators);
            if (element_index == NONE)
            {
                return false;
            }
            else
            {
                *static_cast<long *>(tag_block_get_element_with_size(&leaf->connection_designators, element_index, sizeof(long))) = connection_index;
            }
        }
    }

    progress_done();
    return true;
}

void leaf_map_delete(leaf_map * map)
{
    tag_block_resize(&map->leaves, 0);
    tag_block_resize(&map->connections, 0);
}

void leaf_map_get_leaf_bounds(
    leaf_map const * map,
    long leaf_index,
    real_point3d * center,
    float * radius,
    bool warn_if_empty)
{
    map_leaf const * target_leaf = static_cast<map_leaf const *>(tag_block_get_element_with_size(&map->leaves, s_large_bsp3d_types::bsp3d_leaf_index_from_child_index(leaf_index), sizeof(map_leaf)));
    if (target_leaf->faces.count > 0)
    {
        real_rectangle3d bounding_box = *global_null_rectangle3d;
        {
            for (short face_index = 0; face_index < target_leaf->faces.count; face_index++)
        {
            map_leaf_face const * face = static_cast<map_leaf_face const *>(tag_block_get_element_with_size(&target_leaf->faces, face_index, sizeof(map_leaf_face)));
            for (long vertex_index = 0; vertex_index < face->vertices.count; vertex_index++)
            {
                real_point3d const * leaf_vertex = static_cast<real_point3d const *>(tag_block_get_element_with_size(&face->vertices, vertex_index, sizeof(real_point3d)));
                if (leaf_vertex->x < bounding_box.x0) bounding_box.x0 = leaf_vertex->x;
                if (leaf_vertex->x > bounding_box.x1) bounding_box.x1 = leaf_vertex->x;
                if (leaf_vertex->y < bounding_box.y0) bounding_box.y0 = leaf_vertex->y;
                if (leaf_vertex->y > bounding_box.y1) bounding_box.y1 = leaf_vertex->y;
                if (leaf_vertex->z < bounding_box.z0) bounding_box.z0 = leaf_vertex->z;
                if (leaf_vertex->z > bounding_box.z1) bounding_box.z1 = leaf_vertex->z;
            }
        }

        }

        center->x = 0.5f * (bounding_box.x0 + bounding_box.x1);
        center->y = 0.5f * (bounding_box.y0 + bounding_box.y1);
        center->z = 0.5f * (bounding_box.z0 + bounding_box.z1);

        {
            real_point3d corner;
            corner.x = bounding_box.x1;
            corner.y = bounding_box.y1;
            corner.z = bounding_box.z1;
            *radius = distance3d(center, &corner);
        }
    }
    else
    {
        if (warn_if_empty)
        {
            generate_event(_event_warning, "tried to get bounds for leaf #%d with no faces in leaf map", leaf_index);
        }
        *center = *global_origin3d;
        *radius = 0.1f;
    }
}

void leaf_map_close_connection(leaf_map * map, long connection_index)
{
    long i;
    leaf_connection * connection = static_cast<leaf_connection *>(tag_block_get_element_with_size(&map->connections, connection_index, sizeof(leaf_connection)));
    for (i = 0; i < 2; i++)
    {
        map_leaf * leaf = static_cast<map_leaf *>(tag_block_get_element_with_size(&map->leaves, s_large_bsp3d_types::bsp3d_leaf_index_from_child_index(connection->leaf_indices[i]), sizeof(map_leaf)));
        long connection_designator_index;
        for (connection_designator_index = 0; connection_designator_index < leaf->connection_designators.count; connection_designator_index++)
        {
            long * designator = static_cast<long *>(tag_block_get_element_with_size(&leaf->connection_designators, connection_designator_index, sizeof(long)));
            if ((*designator & 0x7FFFFFFF) == static_cast<unsigned long>(connection_index))
            {
                *designator = ((*designator & 0x7FFFFFFF) & 0x7FFFFFFF) | 0x80000000;
                break;
            }
        }
        assert_tag_debug_untracked_jul_11_2011(1380, connection_designator_index!=leaf->connection_designators.count);
    }
}

bool leaf_map_closure(leaf_map const * map, unsigned long const * input_vector, unsigned long * output_vector)
{
    if (input_vector != output_vector)
    {
        memcpy(output_vector, input_vector, ((map->leaves.count + 31) >> 5) * sizeof(unsigned long));
    }

    for (long leaf_index = 0; leaf_index < map->leaves.count; leaf_index++)
    {
        if (output_vector[leaf_index >> 5] & (1UL << (leaf_index & 31)))
        {
            leaf_map_family_mark(map, output_vector, leaf_index);
        }
    }

    return true;
}

void leaf_map_family_mark(leaf_map const * map, unsigned long * leaf_vector, long leaf_index)
{
    short index;
    map_leaf const * leaf = static_cast<map_leaf const *>(tag_block_get_element_with_size(&map->leaves, s_large_bsp3d_types::bsp3d_leaf_index_from_child_index(leaf_index), sizeof(map_leaf)));
    for (index = 0; index < leaf->connection_designators.count; index++)
    {
        leaf_connection const * connection = static_cast<leaf_connection const *>(tag_block_get_element_with_size(&map->connections, (*static_cast<long const *>(tag_block_get_element_with_size(&leaf->connection_designators, index, sizeof(long)))) & 0x7FFFFFFF, sizeof(leaf_connection)));
        long other_leaf_index = other_index<long>(connection->leaf_indices, leaf_index);
        if (!(leaf_vector[other_leaf_index >> 5] & (1UL << (other_leaf_index & 31))))
        {
            unsigned long set_word;
            unsigned long updated_word;
            if (true)
            {
                set_word = leaf_vector[other_leaf_index >> 5] | (1UL << (other_leaf_index & 31));
                leaf_vector[other_leaf_index >> 5] = set_word;
                updated_word = set_word;
            }
            else
            {
                unsigned long cleared_word = leaf_vector[other_leaf_index >> 5] & ~(1UL << (other_leaf_index & 31));
                leaf_vector[other_leaf_index >> 5] = cleared_word;
                updated_word = cleared_word;
            }
            leaf_map_family_mark(map, leaf_vector, other_leaf_index);
        }
    }
}

void render_debug_leaf(
    leaf_map const * map,
    long leaf_index,
    bool draw_edges,
    bool draw_faces,
    bool draw_connections,
    bool draw_connection_faces)
{
    map_leaf const * leaf = static_cast<map_leaf const *>(tag_block_get_element_with_size(&map->leaves, s_large_bsp3d_types::bsp3d_leaf_index_from_child_index(leaf_index), sizeof(map_leaf)));
    if (draw_edges || draw_faces)
    {
        argb_color face_color = { 0.2f, 1.0f, 0.0f, 0.0f };
        for (long face_index = 0; face_index < leaf->faces.count; face_index++)
        {
            map_leaf_face const * face = static_cast<map_leaf_face const *>(tag_block_get_element_with_size(&leaf->faces, face_index, sizeof(map_leaf_face)));
            for (long vertex_index = 0; vertex_index < face->vertices.count; vertex_index++)
            {
                if (draw_edges)
                {
                    render_debug_line(
                        true,
                        static_cast<real_point3d const *>(tag_block_get_element_with_size(&face->vertices, vertex_index, sizeof(real_point3d))),
                        static_cast<real_point3d const *>(tag_block_get_element_with_size(&face->vertices, (vertex_index + 1 < face->vertices.count) ? (vertex_index + 1) : 0, sizeof(real_point3d))),
                        global_real_argb_white);
                }
                if (draw_faces && vertex_index >= 1 && vertex_index + 1 < face->vertices.count)
                {
                    render_debug_triangle(
                        true,
                        static_cast<real_point3d const *>(tag_block_get_element_with_size(&face->vertices, 0, sizeof(real_point3d))),
                        static_cast<real_point3d const *>(tag_block_get_element_with_size(&face->vertices, vertex_index, sizeof(real_point3d))),
                        static_cast<real_point3d const *>(tag_block_get_element_with_size(&face->vertices, vertex_index + 1, sizeof(real_point3d))),
                        &face_color);
                }
            }
        }
    }

    if (draw_connections || draw_connection_faces)
    {
        for (long index = 0; index < leaf->connection_designators.count; index++)
        {
            render_debug_leaf_connection(
                map,
                *static_cast<long const *>(tag_block_get_element_with_size(&leaf->connection_designators, index, sizeof(long))),
                draw_connections,
                draw_connection_faces);
        }
    }
}

void render_debug_leaf_connection(
    leaf_map const * map,
    long connection_index,
    bool draw_edges,
    bool draw_faces)
{
    argb_color draw_colors[2] =
    {
        { 0.1f, 0.0f, 1.0f, 0.0f },
        { 0.1f, 1.0f, 0.0f, 0.0f },
    };

    leaf_connection const * connection = static_cast<leaf_connection const *>(tag_block_get_element_with_size(&map->connections, connection_index & 0x7FFFFFFF, sizeof(leaf_connection)));
    argb_color const * face_color = &draw_colors[(connection_index & 0x80000000) != 0];

    for (long vertex_index = 0; vertex_index < connection->vertices.count; vertex_index++)
    {
        if (draw_edges)
        {
            render_debug_line(
                true,
                static_cast<real_point3d const *>(tag_block_get_element_with_size(&connection->vertices, vertex_index, sizeof(real_point3d))),
                static_cast<real_point3d const *>(tag_block_get_element_with_size(&connection->vertices, (vertex_index + 1 < connection->vertices.count) ? (vertex_index + 1) : 0, sizeof(real_point3d))),
                global_real_argb_red);
        }
        if (draw_faces && vertex_index >= 1 && vertex_index + 1 < connection->vertices.count)
        {
            render_debug_triangle(
                true,
                static_cast<real_point3d const *>(tag_block_get_element_with_size(&connection->vertices, 0, sizeof(real_point3d))),
                static_cast<real_point3d const *>(tag_block_get_element_with_size(&connection->vertices, vertex_index, sizeof(real_point3d))),
                static_cast<real_point3d const *>(tag_block_get_element_with_size(&connection->vertices, vertex_index + 1, sizeof(real_point3d))),
                face_color);
        }
    }
}

void render_debug_leaf_path(leaf_map const * map, long leaf0_index, long leaf1_index)
{
    visited_leaf_storage leaf_storage[2048];
    long path_leaves[256];
    long path_connections[256];
    real_point3d leaf_points[256];
    real_point3d connection_centers[256];

    long path_length = leaf_map_find_path(
        map,
        leaf0_index,
        leaf1_index,
        2048,
        leaf_storage,
        256,
        path_leaves,
        path_connections,
        leaf_points,
        connection_centers);

    if (path_length > 0)
    {
        for (long index = 0; index < path_length; index++)
        {
            render_debug_point(true, &leaf_points[index], 0.125f, global_real_argb_green);
            render_debug_leaf(map, path_leaves[index], false, false, true, false);
            if (index > 0)
            {
                render_debug_line(true, &connection_centers[index], &leaf_points[index], global_real_argb_green);
            }
            if (index < path_length - 1)
            {
                render_debug_line(true, &connection_centers[index + 1], &leaf_points[index], global_real_argb_green);
            }
            if (index > 0)
            {
                render_debug_point(true, &connection_centers[index], 0.125f, global_real_argb_green);
                render_debug_leaf_connection(map, path_connections[index], false, true);
            }
        }
    }
}

long leaf_map_find_path(
    leaf_map const * map,
    long leaf0_index,
    long leaf1_index,
    long maximum_leaf_storage,
    visited_leaf_storage * leaf_storage,
    long maximum_path_length,
    long * path_leaves,
    long * path_connections,
    real_point3d * leaf_centers,
    real_point3d * connection_centers)
{
    array_template<unsigned long> visited_leaves;
    visited_leaf_storage * base_entry;
    long read = 0;
    long write = 0;
    bool found = false;
    long found_path_length = 0;

    assert_tag_debug_untracked_jul_11_2011(1636, leaf0_index>=0 && leaf0_index<map->leaves.count);
    assert_tag_debug_untracked_jul_11_2011(1637, leaf1_index>=0 && leaf1_index<map->leaves.count);
    assert_tag_debug_untracked_jul_11_2011(1638, leaf0_index!=leaf1_index);
    assert_tag_debug_untracked_jul_11_2011(1640, map->leaves.count<=MAXIMUM_LEAVES_PER_BSP3D(true));

    visited_leaves.bit_vector_new(map->leaves.count);

    base_entry = &leaf_storage[write++];
    visited_leaves.bit_vector_set_flag(leaf0_index, true);
    base_entry->leaf_index = leaf0_index;
    base_entry->parent_storage_index = NONE;
    base_entry->path_depth = 0;
    base_entry->connection_index = NONE;

    while (read < write && write < maximum_leaf_storage && leaf_storage[read].path_depth < maximum_path_length - 1 && !found)
    {
        long current_leaf_index = leaf_storage[read].leaf_index;
        long des_index;
        map_leaf const * current_leaf = static_cast<map_leaf const *>(tag_block_get_element_with_size(&map->leaves, s_large_bsp3d_types::bsp3d_leaf_index_from_child_index(current_leaf_index), sizeof(map_leaf)));

        for (des_index = 0; des_index < current_leaf->connection_designators.count; des_index++)
        {
            long connection_designator = *static_cast<long const *>(tag_block_get_element_with_size(&current_leaf->connection_designators, des_index, sizeof(long)));
            if (!TEST_BIT(connection_designator, 31))
            {
                long connection_index = connection_designator & 0x7FFFFFFF;
                leaf_connection const * connection = static_cast<leaf_connection const *>(tag_block_get_element_with_size(&map->connections, connection_index, sizeof(leaf_connection)));
                long other_leaf = other_index<long>(connection->leaf_indices, current_leaf_index);

                if (!visited_leaves.bit_vector_test_flag(other_leaf))
                {
                    visited_leaf_storage * next_entry = &leaf_storage[write++];
                    assert_tag_debug_untracked_jul_11_2011(1673, write<=maximum_leaf_storage);
                    next_entry->leaf_index = other_leaf;
                    next_entry->parent_storage_index = read;
                    next_entry->path_depth = leaf_storage[read].path_depth + 1;
                    next_entry->connection_index = connection_index;
                    visited_leaves.bit_vector_set_flag(other_leaf, true);
                }

                if (other_leaf == leaf1_index)
                {
                    found = true;
                    break;
                }
                else if (write >= maximum_leaf_storage)
                {
                    break;
                }
            }
        }

        read++;
    }

    assert_tag_debug_untracked_jul_11_2011(1697, write>0 && write<=maximum_leaf_storage);

    if (found)
    {
        long trace_index = write - 1;
        long current_path_depth = leaf_storage[trace_index].path_depth;
        found_path_length = current_path_depth + 1;
        assert_tag_debug_untracked_jul_11_2011(1705, found_path_length<=maximum_path_length);

        while (trace_index != NONE)
        {
            visited_leaf_storage const * leaf_entry = &leaf_storage[trace_index];
            assert_tag_debug_untracked_jul_11_2011(1711, leaf_entry->path_depth==current_path_depth);

            path_leaves[current_path_depth] = leaf_entry->leaf_index;
            path_connections[current_path_depth] = leaf_entry->connection_index;

            {
                {
                map_leaf const * leaf_ptr = static_cast<map_leaf const *>(tag_block_get_element_with_size(&map->leaves, s_large_bsp3d_types::bsp3d_leaf_index_from_child_index(leaf_entry->leaf_index), sizeof(map_leaf)));
            vector3d center_sum = *reinterpret_cast<vector3d const *>(global_origin3d);
            long total_vertex_count = 0;

            for (long face_idx = 0; face_idx < leaf_ptr->faces.count; face_idx++)
            {
                map_leaf_face const * face = static_cast<map_leaf_face const *>(tag_block_get_element_with_size(&leaf_ptr->faces, face_idx, sizeof(map_leaf_face)));
                for (long vertex_index = 0; vertex_index < face->vertices.count; vertex_index++)
                {
                    add_vectors3d(&center_sum, static_cast<vector3d const *>(tag_block_get_element_with_size(&face->vertices, vertex_index, sizeof(real_point3d))), &center_sum);
                }
                total_vertex_count += face->vertices.count;
            }
            scale_vector3d(&center_sum, 1.0f / static_cast<float>(total_vertex_count), reinterpret_cast<vector3d *>(&leaf_centers[current_path_depth]));

            }

            }

            if (leaf_entry->connection_index != NONE)
            {
                leaf_connection const * connection = static_cast<leaf_connection const *>(tag_block_get_element_with_size(&map->connections, leaf_entry->connection_index, sizeof(leaf_connection)));
                vector3d conn_center_sum = *reinterpret_cast<vector3d const *>(global_origin3d);
                for (long vertex_index = 0; vertex_index < connection->vertices.count; vertex_index++)
                {
                    add_vectors3d(&conn_center_sum, static_cast<vector3d const *>(tag_block_get_element_with_size(&connection->vertices, vertex_index, sizeof(real_point3d))), &conn_center_sum);
                }
                scale_vector3d(&conn_center_sum, 1.0f / static_cast<float>(connection->vertices.count), reinterpret_cast<vector3d *>(&connection_centers[current_path_depth]));
            }
            else
            {
                assert_tag_debug_untracked_jul_11_2011(1756, current_path_depth==0);
                connection_centers[0] = connection_centers[1];
            }

            trace_index = leaf_entry->parent_storage_index;
            current_path_depth--;
        }

        assert_tag_debug_untracked_jul_11_2011(1764, current_path_depth==-1);
    }

    return found_path_length;
}

/* ---------- private code */
