/* ---------- headers */

#include "omaha\camera\debug_director.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\ai\ai_debug.h"
#include "omaha\ai\ai_profile.h"
#include "omaha\camera\flying_camera.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\cheats.h"
#include "omaha\game\game.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\main\console.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\collisions.h"
#include "omaha\simulation\simulation.h"
#include "omaha\units\bipeds.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_debug_director_camera_switch_fast = false;
bool g_debug_director_camera_switch_disable = false;

/* ---------- private variables */

static e_camera_mode debug_camera_modes[] = { _camera_mode_flying, _camera_mode_following };

/* ---------- public code */

e_gamepad_button debug_director_get_camera_mode_change_button(void)
{
    return _gamepad_button_x;
}

bool debug_director_should_camera_mode_change(s_game_input_state * input_state)
{
    c_abstract_button * button = &input_state->abstract_gamepad_buttons[debug_director_get_camera_mode_change_button()];
    return !g_debug_director_camera_switch_disable
        && ((g_debug_director_camera_switch_fast && button->down_frames() == 1)
            || (!g_debug_director_camera_switch_fast && button->down_msec() >= 1000));
}

c_debug_director::c_debug_director(void) :
    c_director()
{
}

e_director_mode c_debug_director::get_type(void) const
{
    return _director_mode_debug;
}

c_debug_director::c_debug_director(e_output_user_index output_user_index) :
    c_director(output_user_index)
{
    m_current_camera_mode_index = 0;
    changed_camera();
    m_last_object_index = player_mapping_get_unit_by_output_user(output_user_index);
}

void c_debug_director::update(float dt)
{
    long target_object_index = get_camera()->get_target();
    if (target_object_index != NONE)
    {
        m_last_object_index = target_object_index;
    }
    if (!object_try_and_get_and_verify_type(m_last_object_index, 0xFFFFFFFFUL))
    {
        m_last_object_index = NONE;
    }

    e_controller_index controller_index = debug_controller_index_from_output_user_index(get_output_user_index());
    if (controller_index != k_no_controller && !camera_input_inhibited(controller_index))
    {
        s_game_input_state * input_state;
        input_abstraction_get_input_state(controller_index, &input_state);
        c_abstract_button * lt = &input_state->abstract_gamepad_buttons[_gamepad_button_left_trigger];
        c_abstract_button * mode_change_button = &input_state->abstract_gamepad_buttons[debug_director_get_camera_mode_change_button()];
        if (lt->locked())
        {
            lt->unlock();
        }
        if (debug_director_should_camera_mode_change(input_state))
        {
            cycle_camera();
            mode_change_button->latch();
        }

        if (debug_camera_modes[m_current_camera_mode_index] == _camera_mode_flying)
        {
            if (input_state->abstract_gamepad_buttons[_gamepad_button_right_thumb].down_frames() == 1)
            {
                input_state->abstract_gamepad_buttons[_gamepad_button_right_thumb].latch();
                set_input_inhibited(!m_input_inhibited);
            }
            if (get_camera()->get_type() != _camera_mode_static &&
                input_state->abstract_gamepad_buttons[_gamepad_button_left_thumb].down_frames() == 1)
            {
                input_state->abstract_gamepad_buttons[_gamepad_button_left_thumb].latch();
                set_input_inhibited(!m_input_inhibited);
                if (get_camera()->get_type() == _camera_mode_static)
                {
                    get_camera()->set_target(m_last_object_index);
                }
            }
        }

        if (get_camera()->get_type() == _camera_mode_flying &&
            input_state->abstract_gamepad_buttons[_gamepad_button_b].down_frames() >= 1 &&
            !game_is_playback() &&
            !game_is_synchronous_networking())
        {
            cheat_teleport_to_camera();
        }

        if (input_state->abstract_gamepad_buttons[_gamepad_button_y].down_frames() == 1)
        {
            if (get_camera()->get_type() == _camera_mode_flying)
            {
                collision_result result;
                float distance = 100.0f;
                vector3d vector;
                scale_vector3d(&observer_get_camera(get_output_user_index())->forward, distance, &vector);
                bool hit_object = collision_test_vector(
                    collision_test_flags_or(_collision_test_for_vehicles_flags, collision_test_flags_build(0, 2)),
                    &observer_get_camera(get_output_user_index())->position,
                    &vector,
                    NONE,
                    NONE,
                    &result);
                if (hit_object && result.object_index != NONE && object_get_type(result.object_index) == _object_type_biped)
                {
                    set_camera_mode(_camera_mode_orbiting, 0.5f);
                    get_camera()->set_target(result.object_index);
                }
            }
            else if (get_camera()->get_type() == _camera_mode_orbiting)
            {
                set_camera_mode(_camera_mode_flying, 0.0f);
                static_cast<c_flying_camera *>(get_camera())->set_collision(false);
            }
        }

        if (!game_is_playback() && !game_is_distributed() && ai_profile.mode == 3U)
        {
            if (input_state->abstract_gamepad_buttons[_gamepad_button_dpad_up].is_down())
            {
                ai_debug.pathfinding_radius += 0.1f;
                ai_debug.pathfinding_radius = PIN(ai_debug.pathfinding_radius, 0.1f, 4.0f);
            }
            if (input_state->abstract_gamepad_buttons[_gamepad_button_left_thumb].down_frames() > 30)
            {
                ai_debug.draw_pathfinding_obstacles = !ai_debug.draw_pathfinding_obstacles;
                ai_debug.draw_pathfinding_connections = !ai_debug.draw_pathfinding_connections;
            }
            if (input_state->abstract_gamepad_buttons[_gamepad_button_dpad_down].is_down())
            {
                ai_debug.pathfinding_radius -= 0.1f;
                ai_debug.pathfinding_radius = PIN(ai_debug.pathfinding_radius, 0.1f, 4.0f);
            }
            if (input_state->abstract_gamepad_buttons[_gamepad_button_dpad_left].is_down())
            {
                ai_debug.pathfinding_height -= 0.1f;
                ai_debug.pathfinding_height = PIN(ai_debug.pathfinding_height, 0.1f, 1.0f);
            }
            if (input_state->abstract_gamepad_buttons[_gamepad_button_dpad_right].is_down())
            {
                ai_debug.pathfinding_height += 0.1f;
                ai_debug.pathfinding_height = PIN(ai_debug.pathfinding_height, 0.1f, 1.0f);
            }
            if (input_state->abstract_gamepad_buttons[_gamepad_button_b].is_down())
            {
                long biped_index = (target_object_index != NONE) ? target_object_index : m_last_object_index;
                if (biped_index != NONE)
                {
                    object_debug_teleport(object_get_ultimate_parent(biped_index), ai_debug.debug_point.point());
                    if (TEST_BIT(FLAG(object_get_type(biped_index)), _object_type_biped))
                    {
                        biped_datum * biped = static_cast<biped_datum *>(object_get_and_verify_type(biped_index, _object_type_mask_biped));
                        biped_reset_pathfinding_location(biped_index);
                        object_get_origin(biped_index, &biped->pathfinding_position);
                        biped->pathfinding_destination = biped->pathfinding_position;
                        biped->pathfinding_normal = *global_up3d;
                    }
                }
            }
        }
    }

    c_director::update(dt);
}

bool c_debug_director::should_draw_hud_normal(void) const
{
    return get_camera()->get_type() != _camera_mode_flying &&
           get_camera()->get_type() != _camera_mode_static;
}

bool c_debug_director::should_draw_hud_saved_film(void) const
{
    return should_draw_hud_normal();
}

bool c_debug_director::inhibits_input(void) const
{
    return m_input_inhibited;
}

bool c_debug_director::inhibits_facing(void) const
{
    return m_input_inhibited;
}

void c_debug_director::cycle_camera(void)
{
    m_current_camera_mode_index = (m_current_camera_mode_index + 1) % NUMBEROF(debug_camera_modes);
    changed_camera();
}

bool c_debug_director::finished_cycle(void) const
{
    return m_current_camera_mode_index == NUMBEROF(debug_camera_modes) - 1;
}

void c_debug_director::set_input_inhibited(bool inhibited)
{
    m_input_inhibited = inhibited;
    if (m_input_inhibited)
    {
        set_camera_mode(_camera_mode_flying, 0.0f);
        static_cast<c_flying_camera *>(get_camera())->set_collision(false);
    }
    else
    {
        set_camera_mode(_camera_mode_static, 0.0f);
    }
}

/* ---------- private code */

void c_debug_director::changed_camera(void)
{
    set_camera_mode(debug_camera_modes[m_current_camera_mode_index], 0.0f);
    output_message("%s camera", global_camera_mode_names[debug_camera_modes[m_current_camera_mode_index]]);
    if (get_camera()->get_type() == _camera_mode_flying)
    {
        m_input_inhibited = true;
        static_cast<c_flying_camera *>(get_camera())->set_collision(false);
    }
    else
    {
        m_input_inhibited = false;
    }
}
