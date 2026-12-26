#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\camera\\animated_trick_camera.cpp"

/* ---------- headers */

#include "omaha\camera\animated_trick_camera.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\camera\director.h"
#include "omaha\camera\following_camera.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\math\real_math.h"
#include "omaha\models\render_models.h"
#include "omaha\objects\objects.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\units\unit_trick_definitions.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

bool animated_trick_camera_setup_target(long unit_index, s_unit_camera_info const * camera_info, s_observer_command * out_result);
void animated_trick_camera_setup_fov(long unit_index, s_unit_camera_info const * camera_info, s_observer_command * out_result);
void animated_trick_camera_setup_collision(long unit_index, s_unit_camera_info const * camera_info, s_observer_command * out_result);

/* ---------- globals */

long debug_vehicle_animated_trick_camera_name;
long debug_vehicle_animated_trick_animation_name;

/* ---------- public code */

c_animated_trick_camera::c_animated_trick_camera(void) :
    c_camera()
{
}

e_camera_mode c_animated_trick_camera::get_type(void) const
{
    return _camera_mode_animated_trick;
}

e_director_perspective c_animated_trick_camera::get_perspective(void) const
{
    return _director_perspective_third_person;
}

bool c_animated_trick_camera::should_draw_reticule(void) const
{
    return true;
}

c_animated_trick_camera::c_animated_trick_camera(long unit_index) :
    c_camera()
{
    set_target(unit_index);
}

void c_animated_trick_camera::update(e_output_user_index user_index, float dt, s_observer_command * out_result)
{
    s_unit_camera_info camera_info;
    unit_get_camera_info(m_object_index, &camera_info);
    out_result->flags = 0;

    if (animated_trick_camera_setup_target(m_object_index, &camera_info, out_result))
    {
        SET_FLAG(out_result->flags, _observer_command_valid_bit, true);
        animated_trick_camera_setup_fov(m_object_index, &camera_info, out_result);
        animated_trick_camera_setup_collision(m_object_index, &camera_info, out_result);
    }

    observer_validate_camera_command(out_result);
}

/* ---------- private code */

bool animated_trick_camera_setup_target(long unit_index, s_unit_camera_info const * camera_info, s_observer_command * out_result)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(84, unit_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(85, out_result);

    if (camera_info->camera != NULL)
    {
        long marker_name = camera_info->camera->camera_marker_name;
        if (marker_name != _string_id_empty_string && marker_name != k_string_id_invalid)
        {
            object_marker marker;
            if (object_get_markers_by_string_id(camera_info->object_index, marker_name, &marker, 1) != 0)
            {
                result = true;

                vehicle_datum * trick_vehicle = vehicle_get(camera_info->object_index);
                out_result->focus_position = marker.matrix.position;
                out_result->focus_distance = 0.0f;
                object_get_velocities(camera_info->object_index, &out_result->focus_velocity, NULL);

                real_matrix4x3 world_transform;
                real_matrix4x3 inverse_matrix;
                real_matrix4x3 trick_matrix;

                matrix4x3_inverse(object_get_node_matrix(camera_info->object_index, 0), &inverse_matrix);
                matrix4x3_multiply(&inverse_matrix, &marker.matrix, &world_transform);
                trick_vehicle->type_component.get_trick_desired_transform(camera_info->object_index, &trick_matrix);
                matrix4x3_multiply(&trick_matrix, &world_transform, &world_transform);

                s_unit_trick_definition const * trick_record = vehicle_get_current_trick_definition(camera_info->object_index);
                long ticks_remaining = trick_vehicle->type_component.get_trick_ticks_left(camera_info->object_index);

                out_result->timer = trick_record->camera_interpolation_time;

                if (ticks_remaining < game_seconds_to_ticks_round(trick_record->trick_exit_time))
                {
                    real_point3d follow_position;
                    vector3d target_forward;
                    vector3d follow_offset;

                    following_camera_deterministic(unit_index, &follow_position, &target_forward, _following_camera_deterministic_blending_default);
                    vector_from_points3d(&marker.matrix.position, &follow_position, &follow_offset);
                    point_from_line3d(&trick_matrix.position, &follow_offset, 1.0f, &follow_position);

                    out_result->timer = trick_record->trick_exit_camera_interpolation_time_min;

                    float blend_fraction = 1.0f - (game_ticks_to_seconds(static_cast<float>(ticks_remaining)) / trick_record->trick_exit_time);
                    points_interpolate(&world_transform.position, &follow_position, blend_fraction, &world_transform.position);
                }

                following_camera_at_point(camera_info->object_index, &world_transform.position, &world_transform.forward, &world_transform.up, out_result);
            }
        }
    }

    return result;
}

void animated_trick_camera_setup_fov(long unit_index, s_unit_camera_info const * camera_info, s_observer_command * out_result)
{
    assert_tag_debug_untracked_jul_11_2011(164, unit_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(165, camera_info);
    assert_tag_debug_untracked_jul_11_2011(166, out_result);

    SET_FLAG(out_result->flags, _observer_command_can_modify_fov_bit, true);
    out_result->horizontal_field_of_view = observer_suggested_field_of_view();

    if (camera_info->camera->field_of_view > 0.0f)
    {
        out_result->horizontal_field_of_view = camera_info->camera->field_of_view;
    }
    else if (unit_index != camera_info->object_index)
    {
        unit_definition const * definition = unit_definition_get(*static_cast<long const *>(object_get_and_verify_type(unit_index, _object_type_mask_unit)));
        if (definition->unit.camera_field_of_view > 0.0f)
        {
            out_result->horizontal_field_of_view = definition->unit.camera_field_of_view;
        }
    }
}

void animated_trick_camera_setup_collision(long unit_index, s_unit_camera_info const * camera_info, s_observer_command * out_result)
{
    assert_tag_debug_untracked_jul_11_2011(196, unit_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(197, camera_info);
    assert_tag_debug_untracked_jul_11_2011(198, out_result);

    if (camera_info->seat_index != NONE)
    {
        out_result->collision_ignore_objects[0] = object_get_ultimate_parent(unit_index);
        out_result->collision_ignore_objects_count = 1;
        SET_FLAG(out_result->flags, _observer_command_has_collision_ignore_objects_bit, true);
    }

    if (TEST_BIT(camera_info->camera->flags, _unit_camera_only_collides_with_environment_bit))
    {
        SET_FLAG(out_result->flags, _observer_command_ignore_obstructions_bit, true);
    }
}
