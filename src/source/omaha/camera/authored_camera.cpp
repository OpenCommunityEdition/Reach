/* ---------- headers */

#include "omaha\camera\authored_camera.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\camera\camera.h"
#include "omaha\camera\camera_globals.h"
#include "omaha\camera\director.h"
#include "omaha\camera\first_person_camera.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\units\units.h"

/* ---------- constants */

static float const k_authored_camera_observer_result_interpolation_time_seconds = 1.0f / 30.0f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_authored_camera::c_authored_camera(void) :
    c_camera(),
    m_last_update_first_person(false)
{
    m_first_person_camera = c_first_person_camera(NONE);
    m_last_zoomed = false;
}

c_authored_camera::c_authored_camera(e_output_user_index user_index) :
    c_camera()
{
    m_first_person_camera = c_first_person_camera(NONE);
    m_position = observer_get_camera(user_index)->position;
    m_forward = observer_get_camera(user_index)->forward;
    m_last_update_first_person = false;
    m_last_zoomed = false;
}

e_director_perspective c_authored_camera::get_perspective(void) const
{
    if (get_target() == NONE)
    {
        return _director_perspective_neutral;
    }
    else
    {
        return m_last_update_first_person ? _director_perspective_first_person : _director_perspective_third_person;
    }
}

long c_authored_camera::get_target(void) const
{
    long target_object_index = NONE;

    if (m_last_update_first_person)
    {
        target_object_index = m_first_person_camera.get_target();
    }
    else
    {
        target_object_index = c_camera::get_target();
    }

    return target_object_index;
}

void c_authored_camera::set_target(long object_index)
{
}

bool c_authored_camera::should_draw_reticule(void) const
{
    return m_last_update_first_person;
}

bool c_authored_camera::should_apply_player_effects(void) const
{
    return m_last_update_first_person;
}

void c_authored_camera::update(e_output_user_index user_index, float dt, s_observer_command * result)
{
    unsigned long camera_mask = saved_film_manager_get_simulation_camera_update_mask();
    bool updated_first_person = false;
    bool zoomed = false;
    s_simulation_camera_update simulation_camera_update;

    if (TEST_BIT(camera_mask, 0))
    {
        if (saved_film_manager_get_simulation_camera_updates(0, &simulation_camera_update))
        {
            long target_unit_index = NONE;
            if (simulation_camera_update.camera_type != _simulation_update_camera_none &&
                simulation_camera_update.target_absolute_player_index != NONE)
            {
                player_datum * player = static_cast<player_datum *>(datum_try_and_get_absolute(player_data, simulation_camera_update.target_absolute_player_index));
                if (player != 0 && !player->flags.test(_player_left_game_bit))
                {
                    long player_index = player_index_from_absolute_player_index(simulation_camera_update.target_absolute_player_index);

                    assert_decomp(player_index != NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\camera\\authored_camera.cpp", 123);

                    player_mapping_attach_output_user(user_index, player_index);
                    target_unit_index = player->unit_index;
                }
            }
            if (simulation_camera_update.camera_type == _simulation_update_camera_first_person)
            {
                m_first_person_camera.set_target(target_unit_index);
                m_first_person_camera.update(user_index, dt, result);
                updated_first_person = true;
            }
            else if (simulation_camera_update.camera_type == _simulation_update_camera_third_person_or_flying)
            {
                c_camera::set_target(target_unit_index);
                m_position = simulation_camera_update.position;
                m_forward = simulation_camera_update.forward;
                result->focus_position = m_position;
                result->forward = m_forward;
                generate_up_vector3d(&result->forward, &result->up);
                result->horizontal_field_of_view = simulation_camera_update.zoomed
                    ? g_camera_globals.flying_camera_zoomed_field_of_view * k_degrees_to_radians
                    : observer_suggested_field_of_view();
                if (m_last_zoomed != simulation_camera_update.zoomed)
                {
                    result->parameter_timers[_observer_field_of_view] = g_camera_globals.flying_camera_zoom_transition_time;
                    result->parameter_flags[_observer_field_of_view] = FLAG(_observer_time_valid_bit);
                }
                result->timer = target_unit_index == NONE ? k_authored_camera_observer_result_interpolation_time_seconds : 0.0f;
                result->flags = FLAG(_observer_command_valid_bit) | FLAG(_observer_command_can_modify_fov_bit);
                zoomed = simulation_camera_update.zoomed;
            }
        }
    }

    m_last_update_first_person = updated_first_person;
    m_last_zoomed = zoomed;
}

unsigned long saved_film_manager_get_simulation_camera_update_mask(void)
{
    return 0;
}

bool saved_film_manager_get_simulation_camera_updates(long index, s_simulation_camera_update * camera_update)
{
    return false;
}

void c_authored_camera::handle_deleted_object(long object_index)
{
    if (m_first_person_camera.get_target() == object_index)
    {
        m_first_person_camera.set_target(NONE);
    }

    c_camera::handle_deleted_object(object_index);
}

/* ---------- private code */
