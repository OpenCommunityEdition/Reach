/* ---------- headers */

#include "omaha\networking\session\network_session_parameters_game.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\bitstream.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_parameters_game.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void game_start_status_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    s_network_session_parameter_game_start_status const * message = static_cast<s_network_session_parameter_game_start_status const *>(data);
    packet->push_structure("start-status", NONE, 0);
    packet->write_enum("game_start_status", message->start_status);
    packet->write_enum("game_start_warning", message->start_warning);
    packet->write_flags("player_warning_mask", message->player_warning_mask);
    packet->write_enum("game_start_error", message->start_error);
    packet->write_flags("player_error_mask", message->player_error_mask);
    packet->write_integer("map_load_progress", message->map_load_progress, 7);
    packet->pop_structure("start-status", NONE);
}

bool game_start_status_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool result = true;
    s_network_session_parameter_game_start_status * status = static_cast<s_network_session_parameter_game_start_status *>(data);

    packet->push_structure("start-status", NONE, 0);
    packet->read_enum("game_start_status", &status->start_status);
    packet->read_enum("game_start_warning", &status->start_warning);
    packet->read_flags("player_warning_mask", &status->player_warning_mask);
    packet->read_enum("game_start_error", &status->start_error);
    packet->read_flags("player_error_mask", &status->player_error_mask);
    status->map_load_progress = static_cast<unsigned short>(packet->read_integer("map_load_progress", 7));
    packet->pop_structure("start-status", NONE);

    result = result && status->map_load_progress >= 0 && status->map_load_progress <= 100;
    result = result && !packet->error_occurred();
    return result;
}

long c_network_session_parameter_countdown_timer::get_countdown_timer(void) const
{
    long result = NONE;
    if (get_allowed() && m_parameter_data.countdown_running)
    {
        result = m_parameter_data.countdown_timer;
    }
    return result;
}

e_network_game_countdown_delayed_reason c_network_session_parameter_countdown_timer::get_countdown_delayed_reason(void) const
{
    e_network_game_countdown_delayed_reason reason = _network_game_countdown_delayed_reason_none;
    if (get_allowed() && m_parameter_data.countdown_running)
    {
        reason = m_parameter_data.countdown_delayed_reason;
    }
    return reason;
}

s_player_identifier const * c_network_session_parameter_countdown_timer::get_countdown_delayed_culprit(void) const
{
    s_player_identifier const * result = NULL;
    if (get_allowed() && m_parameter_data.countdown_running)
    {
        if (m_parameter_data.countdown_delayed_reason == _network_game_countdown_delayed_reason_waiting_on_player)
        {
            result = &m_parameter_data.countdown_delayed_culprit;
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(136, memcmp(&m_parameter_data.countdown_delayed_culprit, g_zero_buffer, sizeof(m_parameter_data.countdown_delayed_culprit))==0);
        }
    }
    return result;
}

bool c_network_session_parameter_countdown_timer::set(
    bool countdown_running,
    long countdown_timer,
    e_network_game_countdown_delayed_reason countdown_delayed_reason,
    s_player_identifier const * culprit)
{
    bool success = false;
    if (set_allowed())
    {
        set_internal(
            countdown_running,
            countdown_timer,
            m_parameter_data.countdown_delayed_timer,
            countdown_delayed_reason,
            culprit);
        if (!get_allowed())
        {
            set_update_required();
        }
        validate();
        success = true;
    }
    else
    {
        generate_event(
            _event_error,
            "networking:session_parameters:countdown_timer: [%s] can't set [%s]",
            get_session_description(),
            get_set_denied_reason());
    }
    return success;
}

bool c_network_session_parameter_countdown_timer::request_change(
    bool countdown_running,
    long countdown_timer,
    e_network_game_countdown_delayed_reason countdown_delayed_reason,
    s_player_identifier const * culprit)
{
    bool success = false;
    if (set_allowed())
    {
        success = set(countdown_running, countdown_timer, countdown_delayed_reason, culprit);
    }
    else if (change_request_allowed())
    {
        s_network_session_parameter_countdown_timer request;
        memset(&request, 0, sizeof(request));
        request.countdown_running = countdown_running;
        request.countdown_timer = countdown_timer;
        request.countdown_delayed_reason = countdown_delayed_reason;
        request.countdown_delayed_timer = NONE;
        if (culprit != NULL)
        {
            request.countdown_delayed_culprit = *culprit;
        }
        m_request_data = request;
        validate_request();
        if (!get_allowed() || memcmp(&m_parameter_data, &m_request_data, sizeof(m_parameter_data)) != 0)
        {
            set_desires_change_request();
        }
        success = true;
    }
    else
    {
        generate_event(
            _event_error,
            "networking:session_parameters:countdown_timer: [%s] can't request change [%s]",
            get_session_description(),
            get_change_request_denied_reason());
    }
    return success;
}

bool c_network_session_parameter_countdown_timer::handle_change_payload(void const * payload)
{
    bool result = false;
    s_network_session_parameter_countdown_timer const * timer_payload = static_cast<s_network_session_parameter_countdown_timer const *>(payload);
    assert_tag_debug_untracked_jul_11_2011(229, payload);
    result = set_internal(
        timer_payload->countdown_running,
        timer_payload->countdown_timer,
        timer_payload->countdown_delayed_timer,
        timer_payload->countdown_delayed_reason,
        &timer_payload->countdown_delayed_culprit);
    return result;
}

bool c_network_session_parameter_countdown_timer::handle_change_request_payload(void const * payload)
{
    bool result = false;
    s_network_session_parameter_countdown_timer const * timer_payload = static_cast<s_network_session_parameter_countdown_timer const *>(payload);
    assert_tag_debug_untracked_jul_11_2011(247, payload);
    result = set_internal(
        timer_payload->countdown_running,
        timer_payload->countdown_timer,
        timer_payload->countdown_delayed_timer,
        timer_payload->countdown_delayed_reason,
        &timer_payload->countdown_delayed_culprit);
    return result;
}

bool c_network_session_parameter_countdown_timer::set_internal(
    bool countdown_running,
    long countdown_timer,
    long countdown_delayed_timer,
    e_network_game_countdown_delayed_reason countdown_delayed_reason,
    s_player_identifier const * responsible_player)
{
    bool delay_started = false;
    bool update_required = false;
    assert_tag_debug_untracked_jul_11_2011(269, set_allowed());
    assert_tag_debug_untracked_jul_11_2011(270, countdown_timer>=0);

    if (m_parameter_data.countdown_delayed_reason != _network_game_countdown_delayed_reason_none &&
        m_parameter_data.countdown_delayed_timer > countdown_timer)
    {
        m_parameter_data.countdown_delayed_reason = _network_game_countdown_delayed_reason_none;
        m_parameter_data.countdown_delayed_timer = NONE;
        memset(&m_parameter_data.countdown_delayed_culprit, 0, sizeof(m_parameter_data.countdown_delayed_culprit));
        generate_event(
            _event_status,
            "networking:session_parameters:countdown_timer: [%s] clearing delay reason",
            get_session_description());
        update_required = true;
    }

    if (countdown_delayed_reason != _network_game_countdown_delayed_reason_none &&
        countdown_running &&
        m_parameter_data.countdown_running)
    {
        delay_started = true;
    }

    if (m_parameter_data.countdown_running != countdown_running ||
        m_parameter_data.countdown_timer != countdown_timer ||
        m_parameter_data.countdown_delayed_reason != countdown_delayed_reason)
    {
        m_parameter_data.countdown_running = countdown_running;
        m_parameter_data.countdown_timer = countdown_timer;
        generate_event(
            _event_status,
            "networking:session_parameters:countdown_timer: [%s] timer set (running=%d, timer=%d)",
            get_session_description(),
            countdown_running,
            countdown_timer);

        if (delay_started)
        {
            m_parameter_data.countdown_delayed_reason = countdown_delayed_reason;
            m_parameter_data.countdown_delayed_timer = countdown_timer;
            generate_event(
                _event_status,
                "networking:session_parameters:countdown_timer: [%s] timer delay set (reason=%d, delayed timer=%d)",
                get_session_description(),
                countdown_delayed_reason,
                countdown_timer);
            if (countdown_delayed_reason == _network_game_countdown_delayed_reason_waiting_on_player)
            {
                assert_tag_debug_untracked_jul_11_2011(322, responsible_player);
                m_parameter_data.countdown_delayed_culprit = *responsible_player;
            }
            else
            {
                memset(&m_parameter_data.countdown_delayed_culprit, 0, sizeof(m_parameter_data.countdown_delayed_culprit));
            }
        }
        else
        {
            generate_event(
                _event_status,
                "networking:session_parameters:countdown_timer: [%s] timer delay cleared",
                get_session_description());
            m_parameter_data.countdown_delayed_reason = _network_game_countdown_delayed_reason_none;
            m_parameter_data.countdown_delayed_timer = NONE;
            memset(&m_parameter_data.countdown_delayed_culprit, 0, sizeof(m_parameter_data.countdown_delayed_culprit));
        }
        update_required = true;
    }

    if (update_required)
    {
        set_update_required();
        validate();
    }
    return true;
}

void countdown_timer_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    s_network_session_parameter_countdown_timer const * message = static_cast<s_network_session_parameter_countdown_timer const *>(data);
    packet->push_structure("countdown-timer", NONE, 0);
    packet->write_bool("countdown-running", message->countdown_running);
    packet->write_integer("countdown-timer", message->countdown_timer, 6);
    packet->write_integer("delayed-reason", message->countdown_delayed_reason, 2);
    packet->write_integer("countdown-delayed-timer", message->countdown_delayed_timer + 1, 6);
    packet->write_raw_data("responsible-identifier", &message->countdown_delayed_culprit, 64);
    packet->pop_structure("countdown-timer", NONE);
}

bool countdown_timer_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    s_network_session_parameter_countdown_timer * message = static_cast<s_network_session_parameter_countdown_timer *>(data);
    bool success = true;

    packet->push_structure("countdown-timer", NONE, 0);
    message->countdown_running = packet->read_bool("countdown-running");
    message->countdown_timer = packet->read_integer("countdown-timer", 6);
    message->countdown_delayed_reason = static_cast<e_network_game_countdown_delayed_reason>(packet->read_integer("delayed-reason", 2));
    message->countdown_delayed_timer = packet->read_integer("countdown-delayed-timer", 6) - 1;
    packet->read_raw_data("responsible-identifier", &message->countdown_delayed_culprit, 64);
    packet->pop_structure("countdown-timer", NONE);

    success = success && !packet->error_occurred();
    success = success && message->countdown_timer >= 0;
    success = success && message->countdown_delayed_reason >= _network_game_countdown_delayed_reason_none && message->countdown_delayed_reason < k_network_game_countdown_delayed_reason_count;
    return success;
}

void map_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    s_network_session_parameter_map const * message = static_cast<s_network_session_parameter_map const *>(data);
    packet->push_structure("map", NONE, 0);
    packet->write_integer("campaign-id", message->campaign_id, 32);
    packet->write_integer("map-id", message->map_id, 32);
    packet->write_string("scenario-path", message->scenario_path, 128);
    game_campaign_armaments_encode(packet, reinterpret_cast<s_campaign_armaments const *>(message->campaign_progression));
    packet->pop_structure("map", NONE);
}

bool map_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    s_network_session_parameter_map * message = static_cast<s_network_session_parameter_map *>(data);
    bool success = true;
    packet->push_structure("map", NONE, 0);
    message->campaign_id = static_cast<e_campaign_id>(packet->read_integer("campaign-id", 32));
    message->map_id = static_cast<e_map_id>(packet->read_integer("map-id", 32));
    packet->read_string("scenario-path", message->scenario_path, 128);
    success = success && game_campaign_armaments_decode(packet, reinterpret_cast<s_campaign_armaments *>(message->campaign_progression));
    packet->pop_structure("map", NONE);
    success = success && !packet->error_occurred();
    return success;
}

bool c_network_session_parameter_initial_participants::get(
    game_machine_options const ** out_machines,
    game_player_options const ** out_players) const
{
    game_machine_options const * machines = NULL;
    game_player_options const * players = NULL;
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(451, out_machines);
    assert_tag_debug_untracked_jul_11_2011(452, out_players);

    if (get_allowed())
    {
        if (m_parameter_data.initial_participants_exist)
        {
            machines = &m_parameter_data.initial_machines;
            players = m_parameter_data.initial_players;
            result = true;
        }
    }
    else
    {
        generate_event(
            _event_error,
            "networking:session_parameters:initial_participants: [%s] can't get, unavailable",
            get_session_description());
    }

    *out_machines = machines;
    *out_players = players;
    return result;
}

bool c_network_session_parameter_initial_participants::set(
    game_machine_options const * machines,
    game_player_options const * players)
{
    bool success = false;

    if (set_allowed())
    {
        if (machines != NULL)
        {
            m_parameter_data.initial_participants_exist = true;
            memcpy(&m_parameter_data.initial_machines, machines, sizeof(m_parameter_data.initial_machines));
            memcpy(m_parameter_data.initial_players, players, sizeof(m_parameter_data.initial_players));
        }
        else
        {
            m_parameter_data.initial_participants_exist = false;
            memset(&m_parameter_data.initial_machines, 0, sizeof(m_parameter_data.initial_machines));
            memset(m_parameter_data.initial_players, 0, sizeof(m_parameter_data.initial_players));
        }
        set_update_required();
        validate();
        success = true;
    }
    else
    {
        generate_event(
            _event_error,
            "networking:session_parameters:initial_participants: [%s] can't set [%s]",
            get_session_description(),
            get_set_denied_reason());
    }
    return success;
}

void initial_participants_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    s_network_session_parameter_initial_participants const * message = static_cast<s_network_session_parameter_initial_participants const *>(data);
    packet->push_structure("initial-participants", NONE, 0);
    packet->write_bool("initial-participants-exist", message->initial_participants_exist);

    if (message->initial_participants_exist)
    {
        packet->write_integer("machine-valid-mask", message->machine_valid_mask, 16);
        for (long machine_index = 0; machine_index < k_maximum_players; machine_index++)
        {
            if (TEST_BIT(message->machine_valid_mask, machine_index))
            {
                packet->write_raw_data("machine-identifier", &message->machine_identifiers[machine_index], 48);
            }
        }
        assert_tag_debug_untracked_jul_11_2011(538, !message->initial_machines.local_machine_exists);

        for (long player_index = 0; player_index < k_maximum_players; player_index++)
        {
            packet->write_bool("player-valid", message->initial_players[player_index].valid);
            if (message->initial_players[player_index].valid)
            {
                long other_player_index;
                packet->write_bool("player-left-game", message->initial_players[player_index].player_left_game);
                if (message->initial_players[player_index].player_left_game)
                {
                    assert_tag_debug_untracked_jul_11_2011(553, memcmp(&message->initial_players[player_index].machine_identifier, g_zero_buffer, sizeof(struct s_machine_identifier))==0);
                    assert_tag_debug_untracked_jul_11_2011(554, message->initial_players[player_index].input_user_index==k_input_user_none);
                    assert_tag_debug_untracked_jul_11_2011(555, message->initial_players[player_index].controller_index==k_no_controller);
                }
                else
                {
                    packet->write_integer("fireteam_index", message->initial_players[player_index].fireteam_index, 16);
                    packet->write_raw_data("player-machine-identifier", &message->initial_players[player_index].machine_identifier, 48);
                    packet->write_integer("player-input-user-index", message->initial_players[player_index].input_user_index, 2);
                    packet->write_integer("player-controller-index", message->initial_players[player_index].controller_index, 2);
                }
                packet->write_raw_data("player-identifier", &message->initial_players[player_index].identifier, 64);
                player_configuration_client_encode_simple(packet, &message->initial_players[player_index].configuration.client, _player_configuration_encoding_simple);
                player_configuration_host_encode_simple(packet, &message->initial_players[player_index].configuration.host, _player_configuration_encoding_simple);

                if (!message->initial_players[player_index].player_left_game)
                {
                    long found_machine_index = NONE;
                    for (long test_machine_index = 0; test_machine_index < k_maximum_players; test_machine_index++)
                    {
                        if (TEST_BIT(message->machine_valid_mask, test_machine_index) &&
                            memcmp(&message->machine_identifiers[test_machine_index], &message->initial_players[player_index].machine_identifier, sizeof(s_machine_identifier)) == 0)
                        {
                            vassert_tag_debug_untracked_jul_11_2011(585, found_machine_index==NONE, "player_machine_index==NONE");
                            found_machine_index = test_machine_index;
                        }
                    }
                    vassert_tag_debug_untracked_jul_11_2011(590, found_machine_index!=NONE, "player_machine_index!=NONE");
                }

                for (other_player_index = 0; other_player_index < player_index; other_player_index++)
                {
                    if (message->initial_players[other_player_index].valid)
                    {
                        assert_tag_debug_untracked_jul_11_2011(599, memcmp(&message->initial_players[player_index].player_identifier, &message->initial_players[other_player_index].player_identifier, sizeof(struct s_player_identifier))!=0);
                        if (!message->initial_players[player_index].player_left_game &&
                            memcmp(&message->initial_players[player_index].machine_identifier, &message->initial_players[other_player_index].machine_identifier, sizeof(s_machine_identifier)) == 0)
                        {
                            assert_tag_debug_untracked_jul_11_2011(605, !message->initial_players[other_player_index].player_left_game);
                            assert_tag_debug_untracked_jul_11_2011(606, message->initial_players[player_index].input_user_index!=message->initial_players[other_player_index].input_user_index);
                            assert_tag_debug_untracked_jul_11_2011(607, message->initial_players[player_index].controller_index!=message->initial_players[other_player_index].controller_index);
                        }
                    }
                }
            }
        }
    }

    packet->pop_structure("initial-participants", NONE);
}

bool initial_participants_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    s_network_session_parameter_initial_participants * message = static_cast<s_network_session_parameter_initial_participants *>(data);
    bool success = true;

    packet->push_structure("initial-participants", NONE, 0);
    message->initial_participants_exist = packet->read_bool("initial-participants-exist");
    if (message->initial_participants_exist)
    {
        message->machine_valid_mask = packet->read_integer("machine-valid-mask", 16);
        for (long machine_index = 0; machine_index < k_maximum_players; machine_index++)
        {
            if (TEST_BIT(message->machine_valid_mask, machine_index))
            {
                packet->read_raw_data("machine-identifier", &message->machine_identifiers[machine_index], 48);
                for (long other_machine_index = 0; other_machine_index < machine_index; other_machine_index++)
                {
                    if (TEST_BIT(message->machine_valid_mask, other_machine_index) &&
                        memcmp(&message->machine_identifiers[machine_index], &message->machine_identifiers[other_machine_index], sizeof(s_machine_identifier)) == 0)
                    {
                        success = false;
                    }
                }
            }
        }

        for (long player_index = 0; player_index < k_maximum_players; player_index++)
        {
            message->initial_players[player_index].valid = packet->read_bool("player-valid");
            if (message->initial_players[player_index].valid)
            {
                long other_player_index;
                message->initial_players[player_index].player_left_game = packet->read_bool("player-left-game");
                if (message->initial_players[player_index].player_left_game)
                {
                    message->initial_players[player_index].input_user_index = k_input_user_none;
                    message->initial_players[player_index].controller_index = k_no_controller;
                }
                else
                {
                    message->initial_players[player_index].fireteam_index = packet->read_integer("fireteam_index", 16);
                    packet->read_raw_data("player-machine-identifier", &message->initial_players[player_index].machine_identifier, 48);
                    message->initial_players[player_index].input_user_index = static_cast<e_input_user_index>(packet->read_integer("player-input-user-index", 2));
                    message->initial_players[player_index].controller_index = static_cast<e_controller_index>(packet->read_integer("player-controller-index", 2));
                }
                packet->read_raw_data("player-identifier", &message->initial_players[player_index].identifier, 64);
                bool configuration_valid = player_configuration_client_decode_simple(packet, &message->initial_players[player_index].configuration.client, _player_configuration_encoding_simple);
                success = success && configuration_valid;
                configuration_valid = player_configuration_host_decode_simple(packet, &message->initial_players[player_index].configuration.host, _player_configuration_encoding_simple);
                success = success && configuration_valid;

                if (success)
                {
                    if (!message->initial_players[player_index].player_left_game)
                    {
                        long player_machine_index = NONE;
                        for (long machine_index = 0; machine_index < k_maximum_players; machine_index++)
                        {
                            if (TEST_BIT(message->machine_valid_mask, machine_index) &&
                                memcmp(&message->machine_identifiers[machine_index], &message->initial_players[player_index].machine_identifier, sizeof(s_machine_identifier)) == 0)
                            {
                                assert_tag_debug_untracked_jul_11_2011(714, player_machine_index==NONE);
                                player_machine_index = machine_index;
                            }
                        }
                        success = success && (player_machine_index != NONE);
                    }

                    for (other_player_index = 0; other_player_index < player_index; other_player_index++)
                    {
                        if (message->initial_players[other_player_index].valid)
                        {
                            success = success && (memcmp(&message->initial_players[player_index].identifier, &message->initial_players[other_player_index].identifier, sizeof(s_player_identifier)) != 0);
                            if (!message->initial_players[player_index].player_left_game &&
                                memcmp(&message->initial_players[player_index].machine_identifier, &message->initial_players[other_player_index].machine_identifier, sizeof(s_machine_identifier)) == 0)
                            {
                                assert_tag_debug_untracked_jul_11_2011(734, !message->initial_players[other_player_index].player_left_game);
                                success = success && (message->initial_players[player_index].input_user_index != message->initial_players[other_player_index].input_user_index);
                                success = success && (message->initial_players[player_index].controller_index != message->initial_players[other_player_index].controller_index);
                            }
                        }
                    }
                }
            }
        }
    }

    packet->pop_structure("initial-participants", NONE);
    return success;
}

void game_instance_encode_function(
    c_bitstream * packet,
    void const * data,
    long update_message_size)
{
    unsigned __int64 const * message = static_cast<unsigned __int64 const *>(data);
    vassert_tag_debug_untracked_jul_11_2011(761, update_message_size == sizeof(unsigned __int64), "update_message_size == sizeof(qword)");
    packet->push_structure("game-instance", NONE, 0);
    packet->write_raw_data("game-instance", message, 64);
    packet->pop_structure("game-instance", NONE);
}

bool game_instance_decode_function(
    c_bitstream * packet,
    void * data,
    long update_message_size)
{
    unsigned __int64 * message = static_cast<unsigned __int64 *>(data);
    bool success = true;
    vassert_tag_debug_untracked_jul_11_2011(780, update_message_size == sizeof(unsigned __int64), "update_message_size == sizeof(qword)");
    packet->push_structure("game-instance", NONE, 0);
    packet->read_raw_data("game-instance", message, 64);
    packet->pop_structure("game-instance", NONE);
    success = success && !packet->error_occurred();
    return success;
}

void random_seed_encode_function(
    c_bitstream * packet,
    void const * data,
    long update_message_size)
{
    long const * message = static_cast<long const *>(data);
    packet->push_structure("random-seed", NONE, 0);
    packet->write_integer("random-seed", *message, 32);
    packet->pop_structure("random-seed", NONE);
}

bool random_seed_decode_function(
    c_bitstream * packet,
    void * data,
    long update_message_size)
{
    bool result = true;
    long * random_seed = static_cast<long *>(data);
    packet->push_structure("random-seed", NONE, 0);
    *random_seed = packet->read_integer("random-seed", 32);
    packet->pop_structure("random-seed", NONE);
    result = result && !packet->error_occurred();
    return result;
}

void language_encode_function(
    c_bitstream * packet,
    void const * data,
    long update_message_size)
{
    e_language const * message = static_cast<e_language const *>(data);
    assert_tag_debug_untracked_jul_11_2011(839, update_message_size == sizeof(e_language));
    packet->push_structure("language", NONE, 0);
    packet->write_integer("language", *message, 4);
    packet->pop_structure("language", NONE);
}

bool language_decode_function(
    c_bitstream * packet,
    void * data,
    long update_message_size)
{
    bool success = true;
    e_language * message = static_cast<e_language *>(data);
    assert_tag_debug_untracked_jul_11_2011(858, update_message_size == sizeof(e_language));
    packet->push_structure("language", NONE, 0);
    *message = static_cast<e_language>(packet->read_integer("language", 4));
    packet->pop_structure("language", NONE);
    success = success && !packet->error_occurred();
    success = success && *message >= 0 && *message < k_language_count;
    return success;
}

void determinism_version_encode_function(
    c_bitstream * packet,
    void const * data,
    long update_message_size)
{
    long const * message = static_cast<long const *>(data);
    assert_tag_debug_untracked_jul_11_2011(881, update_message_size == sizeof(long));
    packet->push_structure("determinism-version", NONE, 0);
    packet->write_integer("determinism-version", *message + 1, 9);
    packet->pop_structure("determinism-version", NONE);
}

bool determinism_version_decode_function(
    c_bitstream * packet,
    void * data,
    long update_message_size)
{
    bool result = true;
    long * determinism_version = static_cast<long *>(data);
    assert_tag_debug_untracked_jul_11_2011(900, update_message_size == sizeof(long));
    packet->push_structure("determinism-version", NONE, 0);
    *determinism_version = packet->read_integer("determinism-version", 9) - 1;
    packet->pop_structure("determinism-version", NONE);
    result = result && !packet->error_occurred();
    return result;
}

void simulation_protocol_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    e_network_game_simulation_protocol const * message = static_cast<e_network_game_simulation_protocol const *>(data);
    packet->push_structure("simulation-protocol", NONE, 0);
    packet->write_integer("simulation-protocol", *message, 2);
    packet->pop_structure("simulation-protocol", NONE);
}

bool simulation_protocol_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    e_network_game_simulation_protocol * message = static_cast<e_network_game_simulation_protocol *>(data);
    packet->push_structure("simulation-protocol", NONE, 0);
    *message = static_cast<e_network_game_simulation_protocol>(packet->read_integer("simulation-protocol", 2));
    packet->pop_structure("simulation-protocol", NONE);
    success = success && *message >= 0 && *message < k_network_game_simulation_protocol_count;
    success = success && !packet->error_occurred();
    return success;
}

void campaign_difficulty_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    e_campaign_difficulty_level const * message = static_cast<e_campaign_difficulty_level const *>(data);
    packet->push_structure("campaign-difficulty", NONE, 0);
    packet->write_integer("campaign-difficulty", *message + 1, 3);
    packet->pop_structure("campaign-difficulty", NONE);
}

bool campaign_difficulty_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    e_campaign_difficulty_level * message = static_cast<e_campaign_difficulty_level *>(data);
    packet->push_structure("campaign-difficulty", NONE, 0);
    *message = static_cast<e_campaign_difficulty_level>(packet->read_integer("campaign-difficulty", 3) - 1);
    packet->pop_structure("campaign-difficulty", NONE);
    success = success && (*message == NONE || (*message >= 0 && *message < k_campaign_difficulty_levels_count));
    success = success && !packet->error_occurred();
    return success;
}

void active_skulls_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> const * message = static_cast<c_flags<e_game_skulls, unsigned long, k_game_skulls_count> const *>(data);
    packet->push_structure("skulls", NONE, 0);
    packet->write_flags("active-skulls", *message);
    packet->pop_structure("skulls", NONE);
}

bool active_skulls_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> * message = static_cast<c_flags<e_game_skulls, unsigned long, k_game_skulls_count> *>(data);
    packet->push_structure("skulls", NONE, 0);
    packet->read_flags("active-skulls", message);
    packet->pop_structure("skulls", NONE);
    success = success && !packet->error_occurred();
    return success;
}

void campaign_metagame_scoring_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    e_campaign_metagame_scoring const * message = static_cast<e_campaign_metagame_scoring const *>(data);
    packet->push_structure("campaign-metagame-scoring", NONE, 0);
    packet->write_integer("campaign-metagame-scoring", *message, 2);
    packet->pop_structure("campaign-metagame-scoring", NONE);
}

bool campaign_metagame_scoring_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    e_campaign_metagame_scoring * message = static_cast<e_campaign_metagame_scoring *>(data);
    packet->push_structure("campaign-metagame-scoring", NONE, 0);
    *message = static_cast<e_campaign_metagame_scoring>(packet->read_integer("campaign-metagame-scoring", 2));
    packet->pop_structure("campaign-metagame-scoring", NONE);
    success = success && !packet->error_occurred();
    return success;
}

void campaign_insertion_point_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    short const * message = static_cast<short const *>(data);
    packet->push_structure("campaign-insertion-point", NONE, 0);
    packet->write_integer("campaign-insertion-point", *message, 4);
    packet->pop_structure("campaign-insertion-point", NONE);
}

bool campaign_insertion_point_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    short * message = static_cast<short *>(data);
    packet->push_structure("campaign-insertion-point", NONE, 0);
    *message = static_cast<short>(packet->read_integer("campaign-insertion-point", 4));
    packet->pop_structure("campaign-insertion-point", NONE);
    success = success && !packet->error_occurred();
    return success;
}

void end_game_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    bool const * message = static_cast<bool const *>(data);
    packet->push_structure("end-game", NONE, 0);
    packet->write_bool("end-game", *message);
    packet->pop_structure("end-game", NONE);
}

bool end_game_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool * end_game = static_cast<bool *>(data);
    bool result = true;
    packet->push_structure("end-game", NONE, 0);
    *end_game = packet->read_bool("end-game");
    packet->pop_structure("end-game", NONE);
    result = result && !packet->error_occurred();
    return result;
}

void privacy_mode_encode_function(
    c_bitstream * packet,
    void const * data,
    long update_message_size)
{
    s_network_session_privacy_mode const * privacy = static_cast<s_network_session_privacy_mode const *>(data);
    assert_tag_debug_untracked_jul_11_2011(1150, privacy->privacy_mode != _network_session_privacy_none);
    assert_tag_debug_untracked_jul_11_2011(1151, privacy->closed_mode != _network_session_closed_none);
    assert_tag_debug_untracked_jul_11_2011(1152, update_message_size == sizeof(s_network_session_privacy_mode));

    packet->push_structure("privacy-mode", NONE, 0);
    packet->write_enum("privacy-mode", privacy->privacy_mode);
    packet->write_enum("closed-mode", privacy->closed_mode);
    packet->write_integer("maximum-player-count", privacy->maximum_player_count, 4);
    packet->write_bool("is-closed-by-user", privacy->is_closed_by_user);
    packet->pop_structure("privacy-mode", NONE);
}

bool privacy_mode_decode_function(
    c_bitstream * packet,
    void * data,
    long update_message_size)
{
    s_network_session_privacy_mode * privacy = static_cast<s_network_session_privacy_mode *>(data);
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(1174, update_message_size == sizeof(s_network_session_privacy_mode));

    packet->push_structure("privacy-mode", NONE, 0);
    packet->read_enum("privacy-mode", &privacy->privacy_mode);
    packet->read_enum("closed-mode", &privacy->closed_mode);
    privacy->maximum_player_count = static_cast<unsigned char>(packet->read_integer("maximum-player-count", 4));
    privacy->is_closed_by_user = packet->read_bool("is-closed-by-user");
    packet->pop_structure("privacy-mode", NONE);

    success = success && privacy->privacy_mode >= 0 && privacy->privacy_mode < k_network_session_privacy_count;
    success = success && privacy->closed_mode >= 0 && privacy->closed_mode < k_network_session_closed_status_count;
    success = success && !packet->error_occurred();
    return success;
}

void start_mode_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    e_network_game_start_mode const * message = static_cast<e_network_game_start_mode const *>(data);
    packet->push_structure("start-mode", NONE, 0);
    packet->write_integer("start-mode", *message, 2);
    packet->pop_structure("start-mode", NONE);
}

bool start_mode_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    e_network_game_start_mode * message = static_cast<e_network_game_start_mode *>(data);
    bool success = true;
    packet->push_structure("start-mode", NONE, 0);
    *message = static_cast<e_network_game_start_mode>(packet->read_integer("start-mode", 2));
    packet->pop_structure("start-mode", NONE);
    success = success && *message >= 0 && *message < k_network_game_start_mode_count;
    success = success && !packet->error_occurred();
    return success;
}

void synchronous_out_of_sync_encode_function(
    c_bitstream * packet,
    void const * data,
    long update_message_size)
{
    s_network_session_parameter_synchronous_out_of_sync const * oos = static_cast<s_network_session_parameter_synchronous_out_of_sync const *>(data);
    assert_tag_debug_untracked_jul_11_2011(1239, update_message_size == sizeof(s_network_session_parameter_synchronous_out_of_sync));
    assert_tag_debug_untracked_jul_11_2011(1240, oos->out_of_sync || !oos->determinism_failure);

    packet->push_structure("oos", NONE, 0);
    packet->write_bool("synchronous-out-of-sync", oos->out_of_sync);
    packet->write_bool("synchronous-determinism-failure", oos->determinism_failure);
    packet->pop_structure("oos", NONE);
}

bool synchronous_out_of_sync_decode_function(
    c_bitstream * packet,
    void * data,
    long update_message_size)
{
    bool success = true;
    s_network_session_parameter_synchronous_out_of_sync * oos = static_cast<s_network_session_parameter_synchronous_out_of_sync *>(data);
    assert_tag_debug_untracked_jul_11_2011(1260, update_message_size == sizeof(s_network_session_parameter_synchronous_out_of_sync));

    packet->push_structure("oos", NONE, 0);
    oos->out_of_sync = packet->read_bool("synchronous-out-of-sync");
    oos->determinism_failure = packet->read_bool("synchronous-determinism-failure");
    packet->pop_structure("oos", NONE);

    success = success && !packet->error_occurred();
    success = success && (oos->out_of_sync || !oos->determinism_failure);
    return success;
}

void request_campaign_quit_encode_function(
    c_bitstream * packet,
    void const * data,
    long update_message_size)
{
    s_network_session_parameter_request_campaign_quit const * message = static_cast<s_network_session_parameter_request_campaign_quit const *>(data);
    assert_tag_debug_untracked_jul_11_2011(1284, update_message_size == sizeof(s_network_session_parameter_request_campaign_quit));

    packet->push_structure("campaign-quit", NONE, 0);
    packet->write_integer("campaign-quit-reason", message->reason, 2);
    packet->write_integer("campaign-quitting-peer", message->peer_index + 1, 5);
    packet->pop_structure("campaign-quit", NONE);
}

bool request_campaign_quit_decode_function(
    c_bitstream * packet,
    void * data,
    long update_message_size)
{
    bool success = true;
    s_network_session_parameter_request_campaign_quit * message = static_cast<s_network_session_parameter_request_campaign_quit *>(data);
    assert_tag_debug_untracked_jul_11_2011(1304, update_message_size == sizeof(s_network_session_parameter_request_campaign_quit));

    packet->push_structure("campaign-quit", NONE, 0);
    message->reason = static_cast<e_network_session_request_campaign_quit_reason>(packet->read_integer("campaign-quit-reason", 2));
    message->peer_index = packet->read_integer("campaign-quitting-peer", 5) - 1;
    packet->pop_structure("campaign-quit", NONE);

    success = success && !packet->error_occurred();
    success = success && message->reason >= 0 && message->reason < k_network_session_request_campaign_quit_reason_count;
    return success;
}

void leader_properties_encode_function(
    c_bitstream * packet,
    void const * data,
    long update_message_size)
{
    s_network_session_parameter_leader_properties const * message = static_cast<s_network_session_parameter_leader_properties const *>(data);
    assert_tag_debug_untracked_jul_11_2011(1328, update_message_size == sizeof(s_network_session_parameter_leader_properties));

    packet->push_structure("leader-properties", NONE, 0);
    packet->write_string("override_hopper_directory", message->override_hopper_directory, 64);
    packet->pop_structure("leader-properties", NONE);
}

bool leader_properties_decode_function(
    c_bitstream * packet,
    void * data,
    long update_message_size)
{
    bool success = true;
    s_network_session_parameter_leader_properties * message = static_cast<s_network_session_parameter_leader_properties *>(data);
    assert_tag_debug_untracked_jul_11_2011(1347, update_message_size == sizeof(s_network_session_parameter_leader_properties));

    packet->push_structure("leader-properties", NONE, 0);
    packet->read_string("override_hopper_directory", message->override_hopper_directory, 64);
    packet->pop_structure("leader-properties", NONE);

    success = success && !packet->error_occurred();
    return success;
}

void synchronous_halt_state_encode_function(
    c_bitstream * packet,
    void const * data,
    long update_message_size)
{
    s_network_session_parameter_synchronous_halt_state const * message = static_cast<s_network_session_parameter_synchronous_halt_state const *>(data);
    assert_tag_debug_untracked_jul_11_2011(1373, update_message_size == sizeof(s_network_session_parameter_synchronous_halt_state));

    packet->push_structure("synchronous-halt-state", NONE, 0);
    packet->write_bool("showing_halt_screen", message->showing_halt_screen);
    packet->write_flags("halting_peer_mask", message->halting_peer_mask);
    for (long peer_index = 0; peer_index < 16; peer_index++)
    {
        packet->write_integer("peer_halt_countdowns_seconds", PIN(message->peer_halt_countdowns_seconds[peer_index], 0, 100), 7);
    }
    packet->pop_structure("synchronous-halt-state", NONE);
}

bool synchronous_halt_state_decode_function(
    c_bitstream * packet,
    void * data,
    long update_message_size)
{
    bool success = true;
    s_network_session_parameter_synchronous_halt_state * message = static_cast<s_network_session_parameter_synchronous_halt_state *>(data);
    assert_tag_debug_untracked_jul_11_2011(1402, update_message_size == sizeof(s_network_session_parameter_synchronous_halt_state));

    packet->push_structure("synchronous-halt-state", NONE, 0);
    message->showing_halt_screen = packet->read_bool("showing_halt_screen");
    packet->read_flags("halting_peer_mask", &message->halting_peer_mask);
    for (long peer_index = 0; peer_index < 16; peer_index++)
    {
        message->peer_halt_countdowns_seconds[peer_index] = packet->read_integer("peer_halt_countdowns_seconds", 7);
    }
    packet->pop_structure("synchronous-halt-state", NONE);

    success = success && !packet->error_occurred();
    return success;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
