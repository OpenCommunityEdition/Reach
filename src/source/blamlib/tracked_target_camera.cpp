/* ---------- headers */

#include "blamlib\tracked_target_camera.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\camera\director.h"
#include "omaha\camera\following_camera.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\aim_target.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\objects\objects.h"
#include "omaha\objects\target_tracking.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

typedef c_opaque_data<c_target_tracking_system, 0x3C, 4> t_target_tracking_data;

/* ---------- prototypes */

/* ---------- globals */

static float g_tracked_target_camera_up_scale = 1.0f;
static float g_tracked_target_camera_back_scale = 3.0f;

/* ---------- public code */

c_tracked_target_camera::c_tracked_target_camera(void) :
    c_camera()
{
}

e_camera_mode c_tracked_target_camera::get_type(void) const
{
    return _camera_mode_tracked_target;
}

e_director_perspective c_tracked_target_camera::get_perspective(void) const
{
    return _director_perspective_third_person;
}

bool c_tracked_target_camera::should_draw_reticule(void) const
{
    return true;
}

c_tracked_target_camera::c_tracked_target_camera(long object_index) :
    c_camera()
{
    set_target(object_index);
}

void c_tracked_target_camera::update(e_output_user_index user_index, float dt, s_observer_command * result)
{
    s_unit_camera_info camera_info;
    unit_get_camera_info(m_object_index, &camera_info);
    unit_datum * unit = unit_get(camera_info.object_index);

    if (reinterpret_cast<t_target_tracking_data const *>(unit->unit.target_tracking_system_storage)->get_const()->is_locked())
    {
        real_point3d unit_origin;
        object_get_center_of_mass_interpolated(camera_info.object_index, &unit_origin);

        real_point3d target_center;
        object_get_center_of_mass_interpolated(reinterpret_cast<t_target_tracking_data const *>(unit->unit.target_tracking_system_storage)->get_const()->get_target()->get_object_index(), &target_center);

        vector3d camera_direction;
        vector_from_points3d(&unit_origin, &target_center, &camera_direction);

        vector3d world_up = *global_up3d;
        vector3d perpendicular;
        cross_product3d(&world_up, &camera_direction, &perpendicular);
        cross_product3d(&camera_direction, &perpendicular, &world_up);

        vector3d camera_forward = camera_direction;
        normalize3d_with_default(&camera_forward, &unit->unit.desired_aiming_vector);
        normalize3d_with_default(&world_up, &unit->object.up);

        real_point3d sphere_origin;
        float bounding_sphere_radius;
        object_get_bounding_sphere(camera_info.object_index, &sphere_origin, &bounding_sphere_radius);

        point_from_line3d(&unit_origin, &camera_forward, -bounding_sphere_radius * g_tracked_target_camera_back_scale, &unit_origin);
        point_from_line3d(&unit_origin, &world_up, bounding_sphere_radius * g_tracked_target_camera_up_scale, &unit_origin);

        following_camera_at_point(camera_info.object_index, &unit_origin, &camera_forward, &world_up, result);
        object_get_velocities(camera_info.object_index, &result->focus_velocity, NULL);
        result->horizontal_field_of_view = observer_suggested_field_of_view();
        result->timer = 0.5f;
        SET_FLAG(result->flags, _observer_command_valid_bit, true);
        SET_FLAG(result->flags, _observer_command_variable_up_bit, true);
    }
    else
    {
        following_camera_deterministic(m_object_index, &result->focus_position, &result->forward, _following_camera_deterministic_blending_default);
    }
}

/* ---------- private code */
