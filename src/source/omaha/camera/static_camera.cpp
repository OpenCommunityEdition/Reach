/* ---------- headers */

#include "omaha\camera\static_camera.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\camera\observer.h"
#include "omaha\objects\objects.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\camera\\static_camera.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_static_camera::c_static_camera(void)
{
}

c_static_camera::c_static_camera(e_output_user_index user_index)
{
    s_observer_result const * camera = observer_get_camera(user_index);
    m_position = camera->position;
    m_forward = camera->forward;
    m_field_of_view = camera->horizontal_field_of_view;
}

void c_static_camera::update(e_output_user_index user_index, float dt, s_observer_command * result)
{
    assert_tag_debug_untracked_jul_11_2011(38, result);
    result->focus_position = m_position;
    result->focus_distance = 0.0f;

    if (m_object_index != NONE)
    {
        real_point3d const * camera_position = &observer_get_camera(user_index)->position;
        real_point3d object_center_of_mass;
        object_get_center_of_mass(m_object_index, &object_center_of_mass);
        vector3d forward;
        vector_from_points3d(camera_position, &object_center_of_mass, &forward);
        if (normalize3d(&forward) != 0.0f)
        {
            m_forward = forward;
        }
    }

    result->forward = m_forward;
    generate_up_vector3d(&m_forward, &result->up);
    result->horizontal_field_of_view = m_field_of_view;
    result->flags = FLAG(_observer_command_valid_bit);
}

void c_static_camera::set_target(long object_index)
{
    c_camera::set_target(object_index);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
