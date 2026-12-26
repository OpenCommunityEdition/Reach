#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_named_location_volumes.cpp"

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\ai\ai_hint_definitions.h"
#include "omaha\game\location_name_definitions.h"
#include "omaha\math\polygon_math.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_named_location_volumes.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const named_location_volume_point_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const named_location_volume_point_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim named_location_volume_point_block_struct_definition_vtable_shim(
    &named_location_volume_point_block_struct_definition_legacy_vtable,
    &named_location_volume_point_block_struct_definition_manual_fixup);

c_tag_struct_vtable<c_scenario_named_location_volume_block_vtable> scenario_named_location_volume_block_struct_struct_vtable;

/* ---------- public code */

bool point_in_named_location_volume(s_scenario_named_location_volume const * named_location_volume, real_point3d const * point)
{
    bool found = false;
    assert_tag_debug_untracked_jul_11_2011(75, named_location_volume);

    real minimum = k_real_max;
    real maximum = k_real_min;
    {
        c_static_stack<real_point2d, k_maximum_named_location_volume_points> points;
        points.resize(named_location_volume->points.count);
        for (long index = 0; index < named_location_volume->points.count; ++index)
        {
            s_sector_point_template<real_point3d> const * vertex = static_cast<s_sector_point_template<real_point3d> const *>(
                tag_block_get_element_with_size(&named_location_volume->points, index, sizeof(s_sector_point_template<real_point3d>)));
            minimum = real_min(minimum, vertex->point.z);
            maximum = real_max(maximum, vertex->point.z);
            points[index].x = vertex->point.x;
            points[index].y = vertex->point.y;
        }

        real_point2d projected_point;
        projected_point.x = point->x;
        projected_point.y = point->y;
        found = point->z <= maximum + named_location_volume->height
            && point->z >= minimum - named_location_volume->sink
            && point_in_polygon2d(&projected_point, points.count(), points.get_elements());
    }
    return found;
}

long named_location_volumes_get_location_name_index_for_point(real_point3d const * point)
{
    assert_tag_debug_untracked_jul_11_2011(109, point);
    scenario const * scenario = global_scenario_get();
    s_scenario_named_location_volume const * location = NULL;
    long index = NONE;
    for (long volume_index = 0; volume_index < scenario->named_location_volumes.count; ++volume_index)
    {
        s_scenario_named_location_volume const * volume = static_cast<s_scenario_named_location_volume const *>(
            tag_block_get_element_with_size(&scenario->named_location_volumes, volume_index, sizeof(s_scenario_named_location_volume)));
        if (point_in_named_location_volume(volume, point))
        {
            location = volume;
            break;
        }
    }
    if (location)
        index = location_names_get_name_index_from_string_id(location->location_name);
    return index;
}

bool c_scenario_named_location_volume_block_vtable::on_new_proc(void * address)
{
    s_scenario_named_location_volume * volume = static_cast<s_scenario_named_location_volume *>(address);
    volume->height = 1.0f;
    volume->sink = 1.0f;
    return true;
}
