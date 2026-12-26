/* ---------- headers */
#line 2 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\camera\\first_person_camera.cpp"

#include "omaha\camera\first_person_camera.h"
#include "omaha\objects\objects.h"
#include "omaha\camera\observer.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_controller_globals.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\scenario\scenario.h"
#include "omaha\items\weapons.h"
#include "omaha\math\real_math.h"
#include "omaha\models\render_models.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\object_types.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\bipeds.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

enum
{
    _object_mask_unit = _object_type_mask_unit,
    k_string_id_global_primary_trigger = 0x101,
};

/* ---------- definitions */

/* ---------- prototypes */

static void first_person_camera_for_unit_and_vector(long unit_index, vector3d const * forward, s_observer_command * result);

/* ---------- globals */

/* ---------- public code */

c_first_person_camera::c_first_person_camera(void)
{
}

c_first_person_camera::c_first_person_camera(long unit_index) :
    c_camera()
{
    m_last_horizontal_field_of_view = 0.0f;
    m_allow_controlled_facing = false;
    m_orientation_offset.yaw = 0.0f;
    m_orientation_offset.pitch = 0.0f;

    set_target(unit_index);
}

void c_first_person_camera::update(e_output_user_index user_index, float dt, s_observer_command * result)
{
#line 68
    assert(result);

    long target_unit_index = player_mapping_get_unit_by_output_user(user_index);
    if (m_object_index != target_unit_index)
    {
        generate_event(_event_error, "camera: first person camera #%d attached to object 0x%08X != user object 0x%08X, this should never happen",
            user_index,
            m_object_index,
            target_unit_index);
        set_target(target_unit_index);
    }

    if (m_allow_controlled_facing)
    {
        e_controller_index controller_index = controller_index_from_output_user_index(user_index);
        if (controller_index != k_no_controller && !camera_input_inhibited(controller_index))
        {
            s_game_input_state * input_state;
            euler_angles2d look_velocity;
            input_abstraction_get_input_state(controller_index, &input_state);
            input_abstraction_get_player_look_angular_velocity(controller_index, &look_velocity);
            m_orientation_offset.yaw += dt * input_state->yaw * look_velocity.yaw;
            m_orientation_offset.pitch += dt * input_state->pitch * look_velocity.pitch;
            m_orientation_offset.pitch = PIN(m_orientation_offset.pitch, -0.95f * k_quarter_circle, 0.95f * k_quarter_circle);
        }
    }

    if (m_object_index != NONE)
    {
        vector3d forward;
        if (m_allow_controlled_facing)
        {
            vector3d_from_euler_angles2d(&forward, &m_orientation_offset);
        }
        else
        {
            player_control_get_aiming_vector(user_index, &forward);
        }
        first_person_camera_for_unit_and_vector(m_object_index, &forward, result);

        {
            real_point2d offsets = static_cast<s_game_globals_player_control *>(tag_block_get_element_with_size(&scenario_get_game_globals()->player_control, 0, sizeof(s_game_globals_player_control)))->crosshair_location;
            set_real_point2d(&result->view_offset, 1.0f, offsets.y);
        }

        {
            long unit_index = m_object_index;
            unit_datum const * unit = unit_get(unit_index);
            unit_definition const * unit_definition = unit_definition_get(unit->object.definition_index);
            float field_of_view = unit_definition->unit.camera_field_of_view;
            if (field_of_view == 0.0f)
            {
                field_of_view = observer_suggested_field_of_view();
            }
            result->horizontal_field_of_view = unit_get_field_of_view(unit_index, field_of_view, unit_get_zoom_level(unit_index));
            result->horizontal_field_of_view = PIN(result->horizontal_field_of_view, k_horizontal_field_of_view_min, k_horizontal_field_of_view_max);
            if (m_last_horizontal_field_of_view != result->horizontal_field_of_view)
            {
                long weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[0]);
                result->parameter_timers[_observer_field_of_view] = weapon_get_field_of_view_change_time(weapon_index);
                result->parameter_flags[_observer_field_of_view] = FLAG(_observer_time_valid_bit);
                m_last_horizontal_field_of_view = result->horizontal_field_of_view;
            }
            if (TEST_BIT(_object_type_mask_biped, object_get_type(unit_index)))
            {
                SET_FLAG(result->flags, _observer_command_collision_free_pill_bit, true);
                biped_get_physics_pill(unit_index, &result->pill_base, &result->pill_radius, &result->pill_height, _biped_pill_type_default);
            }
        }
        object_get_center_of_mass(object_get_ultimate_parent(m_object_index), &result->safe_position);
        SET_FLAG(result->flags, _observer_command_has_safe_position_bit, true);
        SET_FLAG(result->flags, _observer_command_can_modify_fov_bit, true);
        SET_FLAG(result->flags, _observer_command_valid_bit, true);
    }
    observer_validate_camera_command(result);
}

void c_first_person_camera::set_target(long object_index)
{
#line 179
    assert(object_index==NONE || TEST_BIT(_object_mask_unit, object_get_type(object_index)));
    c_camera::set_target(object_index);
}

bool c_first_person_camera::should_draw_reticule(void) const
{
    bool result = false;
    if (m_object_index != NONE)
    {
        result = !unit_desires_hidden_reticule(m_object_index);
    }
    return result;
}

void c_first_person_camera::set_allow_controlled_facing(bool enable)
{
    if (enable != m_allow_controlled_facing)
    {
        if (m_object_index != NONE)
        {
            vector3d forward;
            unit_get_aiming_vector(m_object_index, &forward);
            euler_angles2d_from_vector3d(&m_orientation_offset, &forward);
        }
    }
    m_allow_controlled_facing = enable;
}

void c_first_person_camera::assemble_screen_effects(c_global_screen_effect_state * state)
{
    long unit_index = get_target();
    if (unit_index != NONE)
    {
#line 226
        assert(TEST_BIT(_object_mask_unit, object_get_type(unit_index)));
        unit_assemble_screen_effects(unit_index, state);
    }
}

void first_person_camera_deterministic(long unit_index, real_point3d * position, vector3d * forward, e_first_person_camera_type type)
{
    unit_datum const * unit = unit_get(unit_index);
    unit_get_camera_position(unit_index, position);
    *forward = unit->unit.aiming_vector;
    if (type == _first_person_camera_desired_aiming)
    {
        *forward = unit->unit.desired_aiming_vector;
    }
    if (unit->object.parent_object_index != NONE)
    {
        if (TEST_BIT(_object_mask_unit, object_get_type(unit->object.parent_object_index)))
        {
            if (unit->unit.parent_seat_index != NONE)
            {
                unit_datum const * parent_unit = unit_get(unit->object.parent_object_index);
                unit_definition const * parent_unit_definition = unit_definition_get(parent_unit->object.definition_index);
                unit_seat * seat = static_cast<unit_seat *>(tag_block_get_element_with_size(&parent_unit_definition->unit.seats, unit->unit.parent_seat_index, sizeof(unit_seat)));
                if (seat->flags.test(_unit_seat_slave_first_person_camera_bit))
                {
                    object_marker marker;
                    if (object_get_markers_by_string_id(unit->object.parent_object_index, k_string_id_global_primary_trigger, &marker, 1) != 0)
                    {
                        *position = marker.matrix.origin;
                        *forward = marker.matrix.matrix3x3.forward;
                    }
                }
            }
        }
    }
}

void first_person_camera_fake(long unit_index, s_observer_command * result)
{
    unit_datum const * unit = unit_get(unit_index);
    first_person_camera_for_unit_and_vector(unit_index, &unit->unit.aiming_vector, result);
}

/* ---------- private code */

static void first_person_camera_for_unit_and_vector(long unit_index, vector3d const * forward, s_observer_command * result)
{
    result->timer = 0.0f;
    result->flags = 0;
    result->focus_offset = *global_zero_vector3d;
    result->focus_distance = 0.0f;
    result->forward = *forward;
    result->horizontal_field_of_view = observer_suggested_field_of_view();
    result->focus_position = *global_origin3d;
    result->focus_velocity = *global_zero_vector3d;
    generate_up_vector3d(&result->forward, &result->up);
#line 309
    assert(valid_real_vector3d_axes2(&result->forward, &result->up));

    if (unit_index != NONE)
    {
        unit_datum const * unit = unit_get(unit_index);
        s_unit_camera_info camera_info;
        unit_get_camera_info(unit_index, &camera_info);
        result->horizontal_field_of_view = observer_suggested_field_of_view();
        if (camera_info.camera->field_of_view > 0.0f)
        {
            result->horizontal_field_of_view = camera_info.camera->field_of_view;
        }
        else if (unit_index != camera_info.object_index)
        {
            unit_definition const * definition = unit_definition_get(unit_get(unit_index)->object.definition_index);
            if (definition->unit.camera_field_of_view > 0.0f)
            {
                result->horizontal_field_of_view = definition->unit.camera_field_of_view;
            }
        }
        unit_get_camera_position(unit_index, &result->focus_position);
        object_get_velocities(unit_index, &result->focus_velocity, NULL);
        if (unit->object.parent_object_index != NONE)
        {
            if (TEST_BIT(_object_mask_unit, object_get_type(unit->object.parent_object_index)))
            {
                unit_datum const * parent_unit = unit_get(unit->object.parent_object_index);
                unit_definition const * parent_unit_definition = unit_definition_get(parent_unit->object.definition_index);
                unit_seat * seat = (unit->unit.parent_seat_index != NONE)
                    ? static_cast<unit_seat *>(tag_block_get_element_with_size(&parent_unit_definition->unit.seats, unit->unit.parent_seat_index, sizeof(unit_seat)))
                    : NULL;
                if (seat != NULL && seat->flags.test(_unit_seat_slave_first_person_camera_bit))
                {
                    object_marker marker;
                    if (object_get_markers_by_string_id(unit->object.parent_object_index, k_string_id_global_primary_trigger, &marker, 1) != 0)
                    {
                        result->focus_position = marker.matrix.origin;
                        result->forward = marker.matrix.matrix3x3.forward;
                        result->up = marker.matrix.matrix3x3.up;
                    }
                }
                else
                {
                    real_point3d parent_origin;
                    object_get_origin_interpolated(unit->object.parent_object_index, &parent_origin);
                    real_matrix4x3 matrix;
                    matrix4x3_from_point_and_vectors(&matrix, &parent_origin, &parent_unit->object.forward, &parent_unit->object.up);
                    matrix4x3_inverse_transform_normal(&matrix, &result->forward, &result->forward);
                    generate_up_vector3d(&result->forward, &result->up);
                    matrix4x3_transform_normal(&matrix, &result->forward, &result->forward);
                    matrix4x3_transform_normal(&matrix, &result->up, &result->up);
                }
            }
        }
        else if (TEST_BIT(_object_type_mask_biped, unit->object.m_object_identifier.get_type()))
        {
            real_point3d modified_position = result->focus_position;
            biped_compute_lean(unit_index, &modified_position, &result->forward, &result->up);
        }
        result->flags = FLAG(_observer_command_valid_bit);
    }
    observer_validate_camera_command(result);
}
