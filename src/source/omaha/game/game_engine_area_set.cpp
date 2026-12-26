#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_area_set.cpp"

/* ---------- headers */

#include "omaha\game\game_engine_area_set.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\color_math.h"
#include "omaha\objects\multiplayer_game_objects.h"
#include "omaha\objects\objects.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_area::c_area(void)
{
    m_object_index = NONE;
    m_area_color = *global_real_argb_grey;
}

void c_area::get_center(real_point3d * area_center) const
{
    assert_tag_debug_untracked_jul_11_2011(30, area_center!=NULL);
    *area_center = m_boundary_data.boundary_transform.position;
}

float c_area::get_radius(void) const
{
    return m_boundary_data.bounding_sphere_radius;
}

float c_area::get_height(void) const
{
    float height = 0.0f;
    if (m_boundary_data.shape == _multiplayer_object_boundary_shape_cylinder ||
        m_boundary_data.shape == _multiplayer_object_boundary_shape_box)
    {
        height = m_boundary_data.positive_height;
    }
    return height;
}

void c_area::calculate_boundary_geometry(void)
{
    if (m_object_index != NONE)
    {
        multiplayer_object_calculate_boundary_geometry(m_object_index, &m_boundary_data, false);
    }
}

bool c_area::player_inside(long player_index) const
{
    return player_in_multiplayer_object_boundary(player_index, &m_boundary_data);
}

bool c_area::player_inside_radius(long player_index, float radius) const
{
    s_multiplayer_object_boundary_geometry_data boundary_data = m_boundary_data;
    boundary_data.width_or_radius = radius;
    boundary_data.bounding_sphere_radius = radius;
    if (boundary_data.shape == _multiplayer_object_boundary_shape_cylinder)
    {
        boundary_data.bounding_sphere_radius += MAX(boundary_data.positive_height, -boundary_data.negative_height);
    }
    return player_in_multiplayer_object_boundary(player_index, &boundary_data);
}

bool c_area::point_inside(real_point3d const * point) const
{
    return point_in_multiplayer_object_boundary(point, &m_boundary_data);
}

void c_area::render(void) const
{
}

void c_area::submit(void) const
{
    multiplayer_object_submit_boundary(&m_boundary_data, &m_area_color, m_object_index, static_cast<unsigned long>(NONE));
}

bool area_set_compare_by_order_index(void const * a, void const * b, void const * context)
{
    long object_index_a = *static_cast<long const *>(a);
    long object_index_b = *static_cast<long const *>(b);
    object_datum const * object_a = static_cast<object_datum const *>(object_get(object_index_a));
    object_datum const * object_b = static_cast<object_datum const *>(object_get(object_index_b));
    s_multiplayer_object_properties const * properties_a = static_cast<s_multiplayer_object_properties const *>(object_header_block_get(object_index_a, &object_a->object.multiplayer));
    s_multiplayer_object_properties const * properties_b = static_cast<s_multiplayer_object_properties const *>(object_header_block_get(object_index_b, &object_b->object.multiplayer));

    long result = properties_a->spawn_order - properties_b->spawn_order;
    if (result == 0)
    {
        result = object_a->object.scenario_datum_index - object_b->object.scenario_datum_index;
    }
    if (result == 0)
    {
        result = object_a->object.map_variant_index - object_b->object.map_variant_index;
    }
    if (object_index_a != object_index_b && result == 0)
    {
        generate_event(_event_error, "c_area_set: objects %x and %x are indistinguishable", object_index_a, object_index_b);
    }
    return result > 0;
}

/* ---------- private code */
