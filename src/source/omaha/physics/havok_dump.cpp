#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\havok_dump.cpp"

/* ---------- headers */

#include "omaha\physics\havok_dump.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\camera\observer.h"
#include "omaha\game\player_mapping.h"
#include "omaha\physics\havok.h"
#include "omaha\physics\havok_component.h"
#include "omaha\physics\havok_shapes.h"
#include "omaha\scenario\scenario.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_havok_dump_globals g_havok_dump_globals;

/* ---------- public code */

void havok_dump_world(char const * file_name, bool dump_movie)
{
    c_debug_output_path output_path;

    assert_tag_debug_untracked_jul_11_2011(180, file_name != NULL);

    havok_prepare_fpu_for_update();
    g_havok_dump_globals.state_file = fopen(c_string_builder("%s%s.txt", output_path.get_path(""), file_name), "w");
    g_havok_dump_globals.indent_level = 0;
    if (g_havok_dump_globals.state_file != NULL)
    {
        c_data_iterator<c_havok_component> iterator;

        havok_dump_camera();
        havok_dump_environment();
        iterator.begin(havok_components_get_data_array());
        while (iterator.next())
        {
            havok_dump_havok_component(iterator.get_index());
        }
        fclose(g_havok_dump_globals.state_file);
        g_havok_dump_globals.state_file = NULL;
    }
    havok_restore_fpu_from_update();

    if (dump_movie)
    {
        if (g_havok_dump_globals.movie_file != NULL)
        {
            havok_dump_world_close_movie();
        }
        assert_tag_debug_untracked_jul_11_2011(215, g_havok_dump_globals.movie_file == NULL);
        g_havok_dump_globals.movie_file = fopen(c_string_builder("%s%s%s.txt", output_path.get_path(""), file_name, "_movie"), "w");
    }
}

void havok_dump_environment(void)
{
    long structure_bsp_index = global_structure_bsp_first_active_index_get();
    c_environment_surface_shape const * environment_shape = havok_get_environment_surface_shape(structure_bsp_index);

    havok_dump_environment_shape(environment_shape);
}

void havok_dump_environment_shape(c_environment_surface_shape const * environment_shape)
{
    havok_dump_open_tag("environment");
    for (hkpShapeKey shape_key = environment_shape->getFirstKey();
        shape_key != HK_INVALID_SHAPE_KEY;
        shape_key = environment_shape->getNextKey(shape_key))
    {
        long index_value;
        long sub_index_value;
        long identifier_value;

        values_from_shape_key(&index_value, &sub_index_value, &identifier_value, shape_key);
        if (identifier_value == c_environment_surface_shape::_identifier_key_instanced_geometry ||
            identifier_value == c_environment_surface_shape::_identifier_key_mopp)
        {
            hkpShapeContainer::ShapeBuffer buffer;
            hkpShape const * child_shape = environment_shape->getChildShape(shape_key, buffer);

            havok_dump_open_tag("mopp_key");
            havok_dump_hex_string(sizeof(shape_key), reinterpret_cast<char const *>(&shape_key));
            havok_dump_open_tag("shape");
            havok_dump_shape(child_shape);
            havok_dump_close_tag("shape");
            havok_dump_close_tag("mopp_key");
        }
    }
    havok_dump_close_tag("environment");
}

void havok_dump_havok_component(long havok_component_index)
{
    c_havok_component * havok_component = get_havok_component(havok_component_index);

    if (havok_component->is_connected_to_world())
    {
        for (long rigid_body_index = 0; rigid_body_index < havok_component->get_rigid_body_count(); rigid_body_index++)
        {
            hkpRigidBody const * rigid_body = havok_component->DEBUG_get_rigid_body(rigid_body_index);

            havok_dump_open_tag("rigid_body");
            havok_dump_open_tag("construction_info");
            havok_dump_construction_info(rigid_body);
            havok_dump_close_tag("construction_info");
            havok_dump_open_tag("shape");
            havok_dump_shape(rigid_body->getCollidable()->getShape());
            havok_dump_close_tag("shape");
            havok_dump_open_tag("index");
            havok_dump_hex_string(sizeof(havok_component_index), reinterpret_cast<char const *>(&havok_component_index));
            havok_dump_hex_string(sizeof(rigid_body_index), reinterpret_cast<char const *>(&rigid_body_index));
            havok_dump_close_tag("index");
            havok_dump_open_tag("velocity");
            havok_dump_hex_string(sizeof(hkVector4), reinterpret_cast<char const *>(&rigid_body->getLinearVelocity()));
            havok_dump_hex_string(sizeof(hkVector4), reinterpret_cast<char const *>(&rigid_body->getAngularVelocity()));
            havok_dump_close_tag("velocity");
            havok_dump_close_tag("rigid_body");
        }
    }
}

void havok_dump_specific_havok_components(char const * file_name, long const * havok_component_indices, long havok_component_count)
{
    c_debug_output_path output_path;

    assert_tag_debug_untracked_jul_11_2011(230, file_name != NULL);

    havok_prepare_fpu_for_update();
    g_havok_dump_globals.state_file = fopen(c_string_builder("%s%s.txt", output_path.get_path(""), file_name), "w");
    g_havok_dump_globals.indent_level = 0;
    if (g_havok_dump_globals.state_file != NULL)
    {
        havok_dump_camera();
        for (long index = 0; index < havok_component_count; index++)
        {
            havok_dump_havok_component(havok_component_indices[index]);
        }
        fclose(g_havok_dump_globals.state_file);
        g_havok_dump_globals.state_file = NULL;
    }
    havok_restore_fpu_from_update();
}

void havok_dump_world_close_movie(void)
{
    if (g_havok_dump_globals.movie_file != NULL)
    {
        fclose(g_havok_dump_globals.movie_file);
    }
}

void havok_dump_world_record_frame(void)
{
    if (g_havok_dump_globals.movie_file != NULL)
    {
        c_data_iterator<c_havok_component> iterator;

        iterator.begin(havok_components_get_data_array());
        g_havok_dump_globals.indent_level = 0;
        assert_tag_debug_untracked_jul_11_2011(273, g_havok_dump_globals.state_file == NULL);
        g_havok_dump_globals.state_file = g_havok_dump_globals.movie_file;
        havok_dump_open_tag("frame");
        havok_dump_camera();
        while (iterator.next())
        {
            c_havok_component * havok_component = iterator.get_datum();

            if (havok_component->is_connected_to_world())
            {
                for (long rigid_body_index = 0; rigid_body_index < havok_component->get_rigid_body_count(); rigid_body_index++)
                {
                    hkpRigidBody const * rigid_body = havok_component->DEBUG_get_rigid_body(rigid_body_index);
                    long havok_component_index = iterator.get_index();

                    havok_dump_open_tag("update_rigid_body");
                    havok_dump_open_tag("index");
                    havok_dump_hex_string(sizeof(havok_component_index), reinterpret_cast<char const *>(&havok_component_index));
                    havok_dump_hex_string(sizeof(rigid_body_index), reinterpret_cast<char const *>(&rigid_body_index));
                    havok_dump_close_tag("index");
                    havok_dump_open_tag("velocity");
                    havok_dump_hex_string(sizeof(hkVector4), reinterpret_cast<char const *>(&rigid_body->getLinearVelocity()));
                    havok_dump_hex_string(sizeof(hkVector4), reinterpret_cast<char const *>(&rigid_body->getAngularVelocity()));
                    havok_dump_close_tag("velocity");
                    havok_dump_close_tag("update_rigid_body");
                }
            }
        }
        havok_dump_close_tag("frame");
        g_havok_dump_globals.state_file = NULL;
    }
}

/* ---------- private code */

void havok_dump_open_tag(char const * tag_name)
{
    havok_dump_indent();
    fprintf(g_havok_dump_globals.state_file, "<%s>%s", tag_name, "\r\n");
    g_havok_dump_globals.indent_level++;
}

void havok_dump_indent(void)
{
    for (short indent_index = 0; indent_index < g_havok_dump_globals.indent_level; indent_index++)
    {
        fprintf(g_havok_dump_globals.state_file, "\t");
    }
}

void havok_dump_close_tag(char const * tag_name)
{
    g_havok_dump_globals.indent_level--;
    havok_dump_indent();
    fprintf(g_havok_dump_globals.state_file, "</%s>%s", tag_name, "\r\n");
}

void havok_dump_camera(void)
{
    havok_dump_open_tag("camera");

    s_observer_result const * camera = observer_get_camera(player_mapping_first_active_output_user());
    if (camera != NULL)
    {
        hkVector4 forward;
        hkVector4 up;
        hkVector4 position;

        hkVector4_from_real_point3d(&position, &camera->position);
        hkVector4_from_real_vector3d(&forward, &camera->forward);
        hkVector4_from_real_vector3d(&up, &camera->up);
        havok_dump_hex_string(sizeof(position), reinterpret_cast<char const *>(&position));
        havok_dump_hex_string(sizeof(forward), reinterpret_cast<char const *>(&forward));
        havok_dump_hex_string(sizeof(up), reinterpret_cast<char const *>(&up));
    }

    havok_dump_close_tag("camera");
}

void havok_dump_shape(hkpShape const * shape)
{
    assert_tag_debug_untracked_jul_11_2011(439, shape != NULL);

    switch (shape->getType())
    {
    case HK_SHAPE_MOPP:
    {
        havok_dump_open_tag("mopp_shape");

        hkpMoppBvTreeShape const * mopp_shape = static_cast<hkpMoppBvTreeShape const *>(shape);
        hkpShapeCollection const * shape_collection = mopp_shape->getShapeCollection();

        havok_dump_shape(shape_collection);
        havok_dump_close_tag("mopp_shape");
        break;
    }
    case HK_SHAPE_LIST:
    case HK_SHAPE_CONVEX_LIST:
    {
        havok_dump_open_tag("list_shape");

        hkpShapeCollection const * shape_collection = static_cast<hkpShapeCollection const *>(shape);
        for (hkpShapeKey shape_key = shape_collection->getFirstKey();
            shape_key != HK_INVALID_SHAPE_KEY;
            shape_key = shape_collection->getNextKey(shape_key))
        {
            hkpShapeContainer::ShapeBuffer buffer;
            hkpShape const * child_shape = shape_collection->getChildShape(shape_key, buffer);

            havok_dump_shape(child_shape);
        }
        havok_dump_close_tag("list_shape");
        break;
    }
    case HK_SHAPE_CONVEX_VERTICES:
    {
        havok_dump_open_tag("convex_vertices_shape");

        hkpConvexVerticesShape * convex_vertices_shape = const_cast<hkpConvexVerticesShape *>(static_cast<hkpConvexVerticesShape const *>(shape));

        assert_tag_debug_untracked_jul_11_2011(477, convex_vertices_shape->getPlaneEquations().getSize() > 0);
        assert_tag_debug_untracked_jul_11_2011(478, convex_vertices_shape->m_rotatedVertices.getSize() > 0);
        havok_dump_hex_string(sizeof(*convex_vertices_shape), reinterpret_cast<char const *>(convex_vertices_shape));
        havok_dump_hex_string(
            convex_vertices_shape->m_planeEquations.getSize() * sizeof(hkVector4),
            reinterpret_cast<char const *>(&convex_vertices_shape->m_planeEquations[0]));
        havok_dump_hex_string(
            convex_vertices_shape->m_rotatedVertices.getSize() * sizeof(hkpConvexVerticesShape::FourVectors),
            reinterpret_cast<char const *>(&const_cast<hkArray<hkpConvexVerticesShape::FourVectors> const &>(convex_vertices_shape->m_rotatedVertices)[0]));
        havok_dump_close_tag("convex_vertices_shape");
        break;
    }
    case HK_SHAPE_CAPSULE:
    {
        havok_dump_open_tag("line_segment_shape");
        havok_dump_hex_string(sizeof(hkpCapsuleShape), reinterpret_cast<char const *>(shape));
        havok_dump_close_tag("line_segment_shape");
        break;
    }
    case HK_SHAPE_BV:
    {
        havok_dump_open_tag("bv_shape");
        havok_dump_shape(static_cast<hkpBvShape const *>(shape)->getBoundingVolumeShape());
        havok_dump_close_tag("bv_shape");
        break;
    }
    case HK_SHAPE_TRANSFORM:
    {
        havok_dump_open_tag("transform_shape");
        havok_dump_hex_string(sizeof(hkpTransformShape), reinterpret_cast<char const *>(shape));
        havok_dump_shape(static_cast<hkpTransformShape const *>(shape)->getChildShape());
        havok_dump_close_tag("transform_shape");
        break;
    }
    case HK_SHAPE_CONVEX_TRANSFORM:
    {
        havok_dump_open_tag("convex_transform_shape");
        havok_dump_hex_string(sizeof(hkpConvexTransformShape), reinterpret_cast<char const *>(shape));
        havok_dump_shape(static_cast<hkpConvexTransformShape const *>(shape)->getChildShape());
        havok_dump_close_tag("convex_transform_shape");
        break;
    }
    case HK_SHAPE_CONVEX_TRANSLATE:
    {
        havok_dump_open_tag("convex_translate_shape");
        havok_dump_hex_string(sizeof(hkpConvexTranslateShape), reinterpret_cast<char const *>(shape));
        havok_dump_shape(static_cast<hkpConvexTranslateShape const *>(shape)->getChildShape());
        havok_dump_close_tag("convex_translate_shape");
        break;
    }
    case HK_SHAPE_SPHERE:
    {
        havok_dump_open_tag("sphere_shape");
        havok_dump_hex_string(sizeof(hkpSphereShape), reinterpret_cast<char const *>(shape));
        havok_dump_close_tag("sphere_shape");
        break;
    }
    case HK_SHAPE_BOX:
    {
        havok_dump_open_tag("box_shape");
        havok_dump_hex_string(sizeof(hkpBoxShape), reinterpret_cast<char const *>(shape));
        havok_dump_close_tag("box_shape");
        break;
    }
    case HK_SHAPE_MOPP_CODE:
    {
        havok_dump_open_tag("mopp_code_shape");

        hkpMoppBvTreeShape const * mopp_shape = static_cast<hkpMoppBvTreeShape const *>(shape);

        havok_dump_hex_string(sizeof(hkpMoppCode), reinterpret_cast<char const *>(mopp_shape->getMoppCode()));
        havok_dump_hex_string(mopp_shape->getMoppCode()->getCodeSize(), reinterpret_cast<char const *>(mopp_shape->getMoppCode()->m_data.m_data));
        havok_dump_shape(static_cast<hkpMoppBvTreeShape const *>(shape)->getShapeCollection());
        havok_dump_close_tag("mopp_code_shape");
        break;
    }
    case HK_SHAPE_COLLISION_SURFACE:
    case HK_SHAPE_COLLISION_SURFACE_COLLECTION:
    {
        havok_dump_open_tag("collision_surface_shape");

        c_collision_surface_shape const * collision_surface_shape = static_cast<c_collision_surface_shape const *>(shape);

        havok_dump_hex_string(sizeof(*collision_surface_shape), reinterpret_cast<char const *>(collision_surface_shape));
        havok_dump_close_tag("collision_surface_shape");
        break;
    }
    case HK_SHAPE_NULL:
    {
        havok_dump_open_tag("null_shape");
        havok_dump_close_tag("null_shape");
        break;
    }
    default:
        halt_tag_debug_untracked_jul_11_2011(600, "unreachable");
        break;
    }
}

void havok_dump_construction_info(hkpRigidBody const * rigid_body)
{
    assert_tag_debug_untracked_jul_11_2011(608, rigid_body != NULL);

    hkpRigidBodyCinfo construction_info;

    rigid_body->getCinfo(construction_info);
    havok_dump_hex_string(sizeof(construction_info), reinterpret_cast<char const *>(&construction_info));
}

void havok_dump_hex_string(long count, char const * data)
{
    long offset = 0;

    while (offset < count)
    {
        long const bytes_per_line = 30;

        havok_dump_indent();
        for (long byte_index = 0; byte_index < bytes_per_line && byte_index + offset < count; byte_index++)
        {
            long value = data[byte_index + offset];
            char hex[3];

            hex[0] = static_cast<char>(value & 0xF);
            hex[1] = static_cast<char>((value >> 4) & 0xF);
            hex[2] = '\0';
            assert_tag_debug_untracked_jul_11_2011(634, IN_RANGE_INCLUSIVE(hex[0], 0, 15));
            assert_tag_debug_untracked_jul_11_2011(635, IN_RANGE_INCLUSIVE(hex[1], 0, 15));
            hex[0] += hex[0] >= 10 ? 'a' - 10 : '0';
            hex[1] += hex[1] >= 10 ? 'a' - 10 : '0';
            fprintf(g_havok_dump_globals.state_file, "%s", hex);
        }
        fprintf(g_havok_dump_globals.state_file, "%s", "\r\n");
        offset += bytes_per_line;
    }
}

