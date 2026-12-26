#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\effects\\particle_event_definitions.cpp"

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\effects\particle_event_definitions.h"

/* ---------- constants */

static real_rectangle2d const k_indentity_azimuth_image = { 0.0f, k_2pi, 1.0f, 0.0f };

/* ---------- public code */

void c_particle_collision_event::initialize(
    real_point3d const * position,
    vector3d const * direction,
    vector3d const * normal,
    c_global_material_type material_type)
{
    assert_tag_debug_untracked_jul_11_2011(208, position != NULL);
    assert_tag_debug_untracked_jul_11_2011(209, direction != NULL);
    assert_tag_debug_untracked_jul_11_2011(210, normal != NULL);

    vector3d normalized_direction = *direction;
    normalize3d_with_default(&normalized_direction, global_down3d);

    m_material_type = material_type;
    m_position = *position;
    m_direction = normalized_direction;
    m_normal = *normal;
}
