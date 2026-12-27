/* ---------- headers */

#include <math.h>
#include <string.h>

#include "omaha\camera\saved_film_director.h"
#include "omaha\camera\camera_globals.h"
#include "omaha\camera\game_director.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine_internal.h"
#include "omaha\game\game_engine_util.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\interface\user_interface_messages.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\math\function_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\objects.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_object_mask_unit = 0x1003,
    k_gui_string_top_most = 0x0002000C,
    k_gui_string_item = 0x00020010,
    k_gui_string_saved_film_control_pad = 0x000200D6,
    k_gui_string_button_list = 0x000205DF,
    k_gui_string_play_film = 0x000205E6,
    k_gui_string_pause_film = 0x000205E7,
    k_gui_string_stop_recording = 0x000205E8,
    k_gui_string_eject = 0x000205E9,
    k_gui_string_end_preview = 0x000205ED
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_saved_film_director::c_saved_film_director(void) :
    c_observer_director()
{
    m_speed_controlled_by_trigger = false;
}

c_saved_film_director::c_saved_film_director(e_output_user_index user_index) :
    c_observer_director(user_index)
{
    m_speed_controlled_by_trigger = false;
    set_desired_camera_mode(_camera_mode_first_person);
    set_camera_mode(_camera_mode_first_person, 0.0f);
}

void c_saved_film_director::update(float dt)
{
    e_controller_index controller_index = controller_index_from_output_user_index(get_output_user_index());
    if (controller_index != k_no_controller && !camera_input_inhibited(controller_index))
    {
        bool control_pad_active = false;
        s_game_input_state * input_state;

        input_abstraction_get_input_state(controller_index, &input_state);
        c_cui_screen_manager * screen_manager = cui_screen_manager_get();
        control_pad_active = screen_manager->category_active(k_number_of_player_windows, _cui_screen_category_saved_film_control_pad)
            || screen_manager->category_closing(k_number_of_player_windows, _cui_screen_category_saved_film_control_pad);

        if (game_is_authoritative_playback())
        {
            float trigger_amount = input_state->abstract_gamepad_buttons[_button_switch_grenade].down_amount();
            if (player_control_get_machinima_camera_use_old_controls())
            {
                trigger_amount = 0.0f;
            }
            if (trigger_amount > 0.0f)
            {
                float trigger_deadzone = 0.25f;
                float speed_step = game_tick_rate() > 0 ? 1.0f / static_cast<float>(game_tick_rate()) : (1.0f / 30.0f);

                m_speed_controlled_by_trigger = true;
                if (trigger_amount < trigger_deadzone)
                {
                    saved_film_manager_set_playback_game_speed(speed_step);
                }
                else
                {
                    float remapped_trigger = real_map_linear_intervals(trigger_deadzone, 1.0f, 0.0f, 1.0f, trigger_amount);
                    saved_film_manager_set_playback_game_speed(
                        speed_step + pow((g_camera_globals.saved_film_director_max_playback_speed + 1.0f) - speed_step, remapped_trigger) - 1.0f);
                }
            }
            else if (m_speed_controlled_by_trigger)
            {
                m_speed_controlled_by_trigger = false;
                saved_film_manager_set_playback_game_speed(0.0f);
            }
        }

        if (!control_pad_active)
        {
            bool show_control_pad = director_get_show_saved_film_control_pad()
                && !saved_film_manager_preparing_film()
                && saved_film_manager_get_snippet_state() == _saved_film_snippet_state_none;
            bool end_of_film = false;
            bool claws_combo_active = false;

            if (can_use_claws())
            {
                claws_combo_active = input_state->abstract_gamepad_buttons[_button_left_bumper].down_frames() != 0
                    && input_state->abstract_gamepad_buttons[_button_right_bumper].down_frames() != 0;
            }
            if (input_state->abstract_gamepad_buttons[_button_saved_film_control_pad].down_frames() == 1 && !claws_combo_active)
            {
                if (game_is_authoritative_playback())
                {
                    show_control_pad = true;
                }
                else
                {
                    user_interface_play_sound(_ui_global_sound_effect_failure, NONE);
                }
            }
            if (game_is_authoritative_playback()
                && saved_film_manager_get_ticks_remaining() == 0
                && saved_film_manager_get_snippet_state() == _saved_film_snippet_state_none)
            {
                show_control_pad = !film_farm_is_active();
                end_of_film = true;
            }
            if (saved_film_manager_film_is_ended(NULL))
            {
                show_control_pad = false;
            }
            if (show_control_pad)
            {
#line 170 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\camera\\saved_film_director.cpp"
                c_load_screen_message * load_screen_message = new ("C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\camera\\saved_film_director.cpp", 170, _ui_allocation_marker) c_load_screen_message(
                    k_gui_string_saved_film_control_pad,
                    static_cast<e_controller_index>(0xFF),
                    k_number_of_player_windows,
                    k_gui_string_top_most);

                if (load_screen_message != NULL)
                {
                    e_saved_film_snippet_state snippet_state = saved_film_manager_get_snippet_state();
                    long initial_focused_item = NONE;

                    if (snippet_state == _saved_film_snippet_state_previewing_waiting_for_seek || snippet_state == _saved_film_snippet_state_previewing)
                    {
                        initial_focused_item = k_gui_string_end_preview;
                    }
                    else if (snippet_state == _saved_film_snippet_state_recording || snippet_state == _saved_film_snippet_state_recording_waiting_for_seek)
                    {
                        initial_focused_item = k_gui_string_stop_recording;
                    }
                    else
                    {
                        initial_focused_item = end_of_film
                            ? k_gui_string_eject
                            : (saved_film_manager_get_playback_game_speed() > 0.0f ? k_gui_string_pause_film : k_gui_string_play_film);
                    }

                    user_interface_play_sound(_ui_global_sound_effect_button_x, NONE);
                    load_screen_message->set_focus_on_load_by_name(k_gui_string_button_list, k_gui_string_item, initial_focused_item);
                    user_interface_messaging_post(load_screen_message);
                    control_pad_active = true;
                }
            }
        }

        director_set_show_saved_film_control_pad(director_get_show_saved_film_control_pad() && !control_pad_active);

        if (!control_pad_active)
        {
            if (input_state->abstract_gamepad_buttons[_button_fire_tertiary].down_frames() == 1)
            {
                if (game_is_authoritative_playback())
                {
                    if (saved_film_manager_get_playback_game_speed() == 0.0f)
                    {
                        saved_film_manager_set_playback_game_speed(1.0f);
                        m_speed_controlled_by_trigger = false;
                    }
                    else
                    {
                        saved_film_manager_set_playback_game_speed(0.0f);
                    }
                }
                else
                {
                    user_interface_play_sound(_ui_global_sound_effect_failure, NONE);
                }
            }
            if (player_control_get_machinima_camera_enabled())
            {
            }
            else if (input_state->abstract_gamepad_buttons[_button_switch_weapon].down_amount() == 0.0f
                && input_state->abstract_gamepad_buttons[_button_action_weapon_primary].down_amount() == 0.0f)
            {
                if (input_state->abstract_gamepad_buttons[_button_action_weapon_secondary].down_frames() == 1)
                {
                    if (game_is_authoritative_playback() && saved_film_manager_can_revert(_saved_film_revert_backwards))
                    {
                        saved_film_manager_request_revert(_saved_film_revert_backwards);
                    }
                    else
                    {
                        user_interface_play_sound(_ui_global_sound_effect_failure, NONE);
                    }
                }
                else if (input_state->abstract_gamepad_buttons[_button_melee_attack].down_frames() == 1)
                {
                    if (game_is_authoritative_playback() && saved_film_manager_can_revert(_saved_film_revert_forwards))
                    {
                        saved_film_manager_request_revert(_saved_film_revert_forwards);
                    }
                    else
                    {
                        user_interface_play_sound(_ui_global_sound_effect_failure, NONE);
                    }
                }
            }
        }
    }

    {
        long snippet_start_tick = saved_film_manager_get_snippet_start_tick();
        if (snippet_start_tick != NONE)
        {
            long current_tick = saved_film_manager_get_current_tick_estimate();
            if (current_tick < snippet_start_tick)
            {
                director_set_fade_timer(-1.0f);
            }
        }
    }

    c_observer_director::update(dt);

    if (get_camera()->get_type() != _camera_mode_authored && (game_is_survival() || game_is_multiplayer()))
    {
        if (game_engine_round_condition_test(_game_engine_round_condition_4))
        {
            if (get_camera()->get_type() != _camera_mode_static)
            {
                e_output_user_index user_index = get_output_user_index();
                long player_index = player_mapping_get_player_by_output_user(user_index);
                if (player_index != NONE)
                {
                    real_point3d position;
                    bool found_camera_position;
                    vector3d forward;

                    found_camera_position = game_director_get_player_cinematic_camera_position(player_index, &position, &forward);
                    if (!found_camera_position)
                    {
                        if (game_is_survival())
                        {
                            found_camera_position = game_director_get_player_firefight_start_camera_position(player_index, &position, &forward);
                        }
                        else if (game_is_multiplayer())
                        {
                            found_camera_position = game_director_get_player_multiplayer_start_camera_position(player_index, &position, &forward);
                        }
                    }
                    if (found_camera_position)
                    {
                        set_camera_mode(_camera_mode_static, 0.0f);
                        c_camera * camera = get_camera();
                        camera->set_position(&position);
                        camera->set_forward(&forward);
                    }
                }
            }
        }
        else if (get_camera()->get_type() == _camera_mode_static)
        {
            set_desired_camera_mode(_camera_mode_first_person);
            set_camera_mode(_camera_mode_first_person, 0.0f);
        }
    }

    if (get_camera()->get_type() == _camera_mode_authored)
    {
        update_perspective();
    }
    if (director_in_scripted_camera())
    {
        set_camera_mode(_camera_mode_scripted, 0.0f);
    }
    else if (get_camera()->get_type() == _camera_mode_scripted)
    {
        set_desired_camera_mode(_camera_mode_first_person);
        set_camera_mode(_camera_mode_first_person, 0.0f);
    }
}

void c_saved_film_director::select_fallback_target(void)
{
    long player_index = get_watched_player();
    get_saved_film_recorder_player_index(get_output_user_index(), &player_index);
    if (player_index != NONE)
    {
        long player_unit_index = player_get_unit_index_even_if_dead(player_index);
        set_watched_player(player_index);
        get_camera()->set_target(player_unit_index);
    }
    if (m_ever_had_target)
    {
        if (get_camera()->get_target() == NONE)
        {
            c_observer_director::select_fallback_target();
        }
    }
}

bool c_saved_film_director::player_is_film_recorder(long player_index)
{
    player_datum const * player = DATUM_GET(player_data, player_datum, player_index);
    s_machine_identifier recorder_machine_identifier = game_options_get()->machines.local_machine_identifier;
    bool player_is_recorder = memcmp(&player->machine_identifier, &recorder_machine_identifier, sizeof(s_machine_identifier)) == 0;
    return player_is_recorder;
}

bool c_saved_film_director::unit_is_film_recorder(long unit_index)
{
    unit_datum const * unit = static_cast<unit_datum const *>(object_get_and_verify_type(unit_index, k_object_mask_unit));
    return unit->unit.player_index != NONE && player_is_film_recorder(unit->unit.player_index);
}

bool c_saved_film_director::get_saved_film_recorder_player_index(e_output_user_index user_index, long * player_index)
{
    long found_player_index = NONE;
    bool found_recorder = false;

    if (!found_recorder)
    {
        long mapped_player_index = player_mapping_get_player_by_output_user(user_index);
        if (player_is_film_recorder(mapped_player_index))
        {
            found_player_index = mapped_player_index;
            found_recorder = true;
        }
    }

    if (!found_recorder)
    {
        bool valid_controller = false;
        e_controller_index user_controller = controller_index_from_output_user_index(user_index);
        s_player_identifier player_identifier;

        if (user_controller != k_no_controller)
        {
            controller_get(user_controller)->get_player_identifier(&player_identifier);
            valid_controller = true;
        }
        if (valid_controller && !player_identifier.is_empty())
        {
            c_data_iterator<player_datum> iterator;
            iterator.begin(player_data);
            while (iterator.next())
            {
                bool player_is_recorder = player_is_film_recorder(iterator.get_index());
                if (player_is_recorder)
                {
                    player_datum const * player = DATUM_GET(player_data, player_datum, iterator.get_index());
                    if (player_identifier.is_equal(&player->player_identifier))
                    {
                        found_player_index = iterator.get_index();
                        found_recorder = true;
                    }
                }
            }
        }
    }

    if (!found_recorder)
    {
        long found_player_count = 0;
        c_data_iterator<player_datum> iterator;
        iterator.begin(player_data);
        while (iterator.next())
        {
            bool player_is_recorder = player_is_film_recorder(iterator.get_index());
            if (player_is_recorder && (found_player_index == NONE || found_player_count <= user_index))
            {
                found_player_index = iterator.get_index();
                found_recorder = player_is_recorder;
                found_player_count++;
            }
        }
    }

    if (!found_recorder)
    {
        long found_player_count = 0;
        c_data_iterator<player_datum> iterator;
        iterator.begin(player_data);
        while (iterator.next())
        {
            if (found_player_index == NONE || found_player_count <= user_index)
            {
                found_player_index = iterator.get_index();
                found_player_count++;
            }
        }
    }

    *player_index = found_player_index;
    return found_recorder;
}

void c_saved_film_director::notify_revert(void)
{
    m_speed_controlled_by_trigger = false;
    director_set_fade_timer(-g_camera_globals.saved_film_rewind_fade_in_time);
}

/* ---------- private code */
