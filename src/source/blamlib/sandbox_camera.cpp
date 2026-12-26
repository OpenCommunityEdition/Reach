/* ---------- headers */

#include "blamlib\sandbox_camera.h"

#include "omaha\camera\camera_globals.h"
#include "omaha\camera\director.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_sandbox.h"
#include "omaha\game\game_engine_traits.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\objects.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_groups.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_sandbox_camera::c_sandbox_camera(void) :
    c_camera()
{
}

c_sandbox_camera::c_sandbox_camera(long player_index) :
    c_camera()
{
    m_player_index = player_index;
    set_target(static_cast<player_datum *>(datum_get(player_data, m_player_index))->unit_index);
}

e_camera_mode c_sandbox_camera::get_type(void) const
{
    return _camera_mode_sandbox;
}

e_director_perspective c_sandbox_camera::get_perspective(void) const
{
    return _director_perspective_first_person;
}

bool c_sandbox_camera::should_draw_reticule(void) const
{
    return true;
}

void c_sandbox_camera::update(
    e_output_user_index user_index,
    float dt,
    s_observer_command * command)
{
    object_datum * target_unit = static_cast<object_datum *>(object_get_and_verify_type(m_object_index, _object_type_mask_unit));
    long edited_object_index = game_engine_sandbox_get_edited_object_index_for_player(m_player_index);
    if (edited_object_index == NONE)
    {
        return;
    }

    real_point3d focus_position;
    object_get_center_of_mass_interpolated(edited_object_index, &focus_position);
    s_object_definition * object_definition = static_cast<s_object_definition *>(
        tag_get('obje', static_cast<object_datum *>(object_get_and_verify_type(edited_object_index, NONE))->object.definition_index));

    static float const k_pitch_offset_angle = 15.0f * k_degrees_to_radians;
    if (game_engine_sandbox_camera_should_apply_pitch_offset(m_player_index))
    {
        float pitch_angle = -arcsine(target_unit->unit.throttle.k);
        float input = real_pin((pitch_angle + k_half_pi) / k_pi, 0.0f, 1.0f);
        float offset = static_cast<s_game_globals_camera *>(
            tag_block_get_element_with_size(
                &scenario_get_game_globals()->camera,
                0,
                sizeof(s_game_globals_camera)))->sandbox_pitch_offset.evaluate_scalar(input, 0.0f);
        scale_vector3d(global_up3d, offset * object_definition->bounding_radius, &command->focus_offset);
    }

    command->focus_position = focus_position;
    command->forward = target_unit->unit.throttle;
    command->focus_distance = game_engine_sandbox_get_player_cursor_distance(m_player_index);
    command->horizontal_field_of_view = observer_suggested_field_of_view();
    command->collision_ignore_objects[command->collision_ignore_objects_count++] = edited_object_index;
    generate_up_vector3d(&command->forward, &command->up);
    command->obstruction = g_camera_globals.sandbox_obstruction;
    SET_FLAG(command->flags, _observer_command_has_collision_ignore_objects_bit, true);
    SET_FLAG(command->flags, _observer_command_valid_bit, true);
}

float c_sandbox_camera::get_deterministic(real_point3d * position, vector3d * forward)
{
    s_observer_command command;
    memset(&command, 0, sizeof(command));
    update(_output_user_0, 0.0f, &command);
    *position = command.focus_position;
    *forward = command.forward;
    observer_apply_focus_offset(position, &command.focus_offset, &command.forward, &command.up);
    point_from_line3d(position, forward, -command.focus_distance, position);
    return command.focus_distance;
}

/* ---------- private code */
