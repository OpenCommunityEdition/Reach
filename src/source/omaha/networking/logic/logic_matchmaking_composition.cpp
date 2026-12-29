/* ---------- headers */

#include "omaha\networking\logic\logic_matchmaking_composition.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\multiplayer_game_hopper.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\logic\logic_matchmaking_configuration.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\logic\network_leaderboard.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\network_game_definitions.h"
#include "omaha\networking\network_team_picker.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameters.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\logic_matchmaking_composition.cpp"

/* ---------- constants */

static long const k_minimum_player_skill_level = 1;
static long const k_maximum_player_skill_level = 50;

/* ---------- definitions */

/* ---------- prototypes */

extern unsigned long system_milliseconds(void);

static bool network_session_matchmaking_composition_session_state_valid(
    c_network_session const * session,
    e_network_session_matchmaking_composition_build_result * result_out);
static bool network_session_matchmaking_composition_session_state_ready(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    e_network_session_matchmaking_composition_build_result * failure_build_result_out);
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_players_and_parties(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out);
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_player_team_indices(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out);
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_player_peer_indices(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out);
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_validate_party_indices(
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out);
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_squad_party_indices(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out);
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_player_party_indices(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    e_life_cycle_session_type current_session_hierarchy,
    s_network_session_matchmaking_composition * composition_out);
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_guest_statistics(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out);
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_statistics(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out);
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_party_statistics(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    e_life_cycle_session_type current_session_hierarchy,
    s_network_session_matchmaking_composition * composition_out);
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_global_statistics(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out);
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_flags(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out);
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_party_masks(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out);
static e_composition_slot_source network_session_matchmaking_composition_get_slot_source(
    c_hopper_configuration const * hopper_configuration,
    e_life_cycle_session_type composition_session_type);
static long network_session_matchmaking_composition_build_team_picker_players(
    s_network_session_matchmaking_composition const * composition,
    e_life_cycle_session_type composition_session_type,
    s_network_team_picker_player * team_picker_players,
    long max_team_picker_players);
static void network_session_matchmaking_composition_compute_party_sizes(
    c_hopper_configuration const * hopper_configuration,
    e_life_cycle_session_type composition_session_type,
    e_composition_slot_source slot_source,
    long * minimum_party_size_out,
    long * maximum_party_size_out);
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_session_statistics(
    c_network_session_membership const * session_membership,
    s_network_session_matchmaking_composition * composition_out);
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_local_properties(
    c_network_session const * session,
    c_network_session_membership const * session_membership,
    s_network_session_matchmaking_composition * composition_out);

/* ---------- globals */

char const * k_network_session_matchmaking_composition_build_results[k_network_session_matchmaking_composition_build_result_count] =
{
    "none",
    "all-peers-not-established",
    "session-state-not-ready",
    "no-hopper-configuration",
    "hopper-mismatch",
    "no-game-set",
    "session-not-ready-no-stats",
    "session-not-ready-banned",
    "session-not-ready-quit-banned",
    "session-not-ready-no-controller",
    "invalid-player-count",
    "invalid-local-player-count",
    "invalid-party-composition",
    "guests-not-allowed",
    "can't-pick-teams",
    "can't-even-out-teams",
    "big-party-no-rabble-yet",
    "big-party-teams-exceed-imbalance",
    "big-party-count-exceeds-teams",
    "no-signed-in-local-players",
    "invalid-skill-range",
    "success",
};

/* ---------- public code */

// [0] 0x82AF16E8
bool network_session_matchmaking_composition_session_state_valid(
    c_network_session const * session,
    e_network_session_matchmaking_composition_build_result * result_out)
{
    bool valid = true;
    c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
    e_network_session_matchmaking_composition_build_result failure_result = _network_session_matchmaking_composition_build_result_session_state_not_ready;

    assert_tag_debug_untracked_jul_11_2011(89, *result_out == _network_session_matchmaking_composition_build_result_none);

    if (valid)
    {
        valid = (hopper_configuration != NULL);
        if (!valid)
        {
            failure_result = _network_session_matchmaking_composition_build_result_no_hopper_configuration;
        }
    }

    if (valid)
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        s_network_session_matchmaking_hopper const * session_hopper = session_parameters->m_parameters.matchmaking_hopper.get();
        valid = (session_hopper != NULL && session_hopper->identifier == hopper_configuration->get_hopper_identifier());
        if (!valid)
        {
            failure_result = _network_session_matchmaking_composition_build_result_hopper_mismatch;
        }
    }

    if (valid)
    {
        e_network_file_load_status game_set_load_progress = multiplayer_game_hopper_game_set_load_status();
        valid = (game_set_load_progress == _network_files_load_complete);
        if (!valid)
        {
            failure_result = _network_session_matchmaking_composition_build_result_no_game_set;
        }
    }

    if (!valid)
    {
        *result_out = failure_result;
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(136, *result_out == _network_session_matchmaking_composition_build_result_none);
    }

    return valid;
}

// [1] 0x82AF1910
e_network_session_matchmaking_composition_build_result network_session_build_matchmaking_composition(
    t_network_session_matchmaking_composition_build_flags build_flags,
    c_network_session const * session,
    e_life_cycle_session_type session_type,
    s_network_session_matchmaking_composition * composition_out)
{
    assert_tag_debug_untracked_jul_11_2011(148, session);
    assert_tag_debug_untracked_jul_11_2011(149, composition_out);

    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_none;
    c_hopper_configuration const * hopper_configuration = NULL;
    c_network_session_membership const * session_membership = session->get_session_membership();

    memset(composition_out, 0, sizeof(*composition_out));
    composition_out->build_flags = build_flags;
    composition_out->session_type = session_type;

    if (!session_membership->all_peers_established())
    {
        result = _network_session_matchmaking_composition_build_result_all_peers_not_established;
    }
    else
    {
        if (network_session_matchmaking_composition_session_state_valid(session, &result))
        {
            hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
            if (network_session_matchmaking_composition_session_state_ready(session_membership, hopper_configuration, &result))
            {
                result = _network_session_matchmaking_composition_build_result_success;
            }
        }

        if (result == _network_session_matchmaking_composition_build_result_success)
        {
            composition_out->session_properties.hopper_identifier = hopper_configuration->get_hopper_identifier();
            result = network_session_matchmaking_composition_build_players_and_parties(session_membership, hopper_configuration, composition_out);

            if (result == _network_session_matchmaking_composition_build_result_success)
            {
                result = network_session_matchmaking_composition_build_party_masks(session_membership, hopper_configuration, composition_out);

                if (result == _network_session_matchmaking_composition_build_result_success)
                {
                    result = network_session_matchmaking_composition_build_session_statistics(session_membership, composition_out);

                    if (result == _network_session_matchmaking_composition_build_result_success)
                    {
                        result = network_session_matchmaking_composition_build_local_properties(session, session_membership, composition_out);

                        if (result == _network_session_matchmaking_composition_build_result_success)
                        {
                            composition_out->session_properties.flags.set(
                                _network_session_matchmaking_composition_team_matching_bit,
                                composition_out->build_flags.test(_network_session_matchmaking_composition_build_team_matchmaking_bit));
                            composition_out->session_properties.flags.set(_network_session_matchmaking_composition_valid_bit, true);

                            unsigned char temporary_buffer[sizeof(s_matchmaking_session_properties)];
                            c_bitstream temporary_stream(temporary_buffer, sizeof(temporary_buffer));
                            temporary_stream.begin_writing(1);
                            network_matchmaking_session_properties_encode(&temporary_stream, &composition_out->session_properties);
                            temporary_stream.finish_writing(NULL);
                            temporary_stream.begin_reading();
                            bool decode_success = network_matchmaking_session_properties_decode(&temporary_stream, &composition_out->session_properties);
                            assert_tag_debug_untracked_jul_11_2011(228, !temporary_stream.error_occurred());
                            assert_tag_debug_untracked_jul_11_2011(229, decode_success);
                            temporary_stream.finish_reading();
                        }
                    }
                }
            }
        }
    }

    return result;
}

// [2] 0x82AF1D20
char const * network_session_matchmaking_composition_get_build_result_string(
    e_network_session_matchmaking_composition_build_result result)
{
    assert_tag_debug_untracked_jul_11_2011(245, VALID_INDEX(result, NUMBEROF(k_network_session_matchmaking_composition_build_results)));
    char const * result_string = k_network_session_matchmaking_composition_build_results[result];
    return result_string;
}

// [3] 0x82AF1DB8
void network_session_matchmaking_composition_build_weighted_properties_normalized_values(
    s_matchmaking_session_properties const * session_properties,
    s_matchmaking_session_weighted_properties * weighted_properties_out)
{
    memset(weighted_properties_out, 0, sizeof(*weighted_properties_out));

    multiplayer_game_hopper_normalize_mu(
        session_properties->average_mu,
        &weighted_properties_out->properties[_hopper_query_weight_average_party_mu].value);
    weighted_properties_out->properties[_hopper_query_weight_average_party_mu].valid = true;

    multiplayer_game_hopper_normalize_skill(
        session_properties->min_skill_level,
        &weighted_properties_out->properties[_hopper_query_weight_min_party_skill].value);
    weighted_properties_out->properties[_hopper_query_weight_min_party_skill].valid = true;

    multiplayer_game_hopper_normalize_skill(
        session_properties->max_skill_level,
        &weighted_properties_out->properties[_hopper_query_weight_max_party_skill].value);
    weighted_properties_out->properties[_hopper_query_weight_max_party_skill].valid = true;

    multiplayer_game_hopper_normalize_skill(
        session_properties->average_skill_level,
        &weighted_properties_out->properties[_hopper_query_weight_average_party_skill].value);
    weighted_properties_out->properties[_hopper_query_weight_average_party_skill].valid = true;

    multiplayer_game_hopper_normalize_locality_x(
        session_properties->locality.locality_x,
        &weighted_properties_out->properties[_hopper_query_weight_locality_x].value);
    weighted_properties_out->properties[_hopper_query_weight_locality_x].valid = true;

    multiplayer_game_hopper_normalize_locality_y(
        session_properties->locality.locality_y,
        &weighted_properties_out->properties[_hopper_query_weight_locality_y].value);
    weighted_properties_out->properties[_hopper_query_weight_locality_y].valid = true;

    multiplayer_game_hopper_normalize_locality_z(
        session_properties->locality.locality_z,
        &weighted_properties_out->properties[_hopper_query_weight_locality_z].value);
    weighted_properties_out->properties[_hopper_query_weight_locality_z].valid = true;

    multiplayer_game_hopper_normalize_player_grade(
        static_cast<e_player_grade>(session_properties->average_grade),
        &weighted_properties_out->properties[_hopper_query_weight_average_grade].value);
    weighted_properties_out->properties[_hopper_query_weight_average_grade].valid = true;

    multiplayer_game_hopper_normalize_dlc_pack(
        session_properties->dlc_map_packs.test(_dlc_map_pack_1),
        &weighted_properties_out->properties[_hopper_query_weight_dlc_1].value);
    weighted_properties_out->properties[_hopper_query_weight_dlc_1].valid = true;

    multiplayer_game_hopper_normalize_dlc_pack(
        session_properties->dlc_map_packs.test(_dlc_map_pack_2),
        &weighted_properties_out->properties[_hopper_query_weight_dlc_2].value);
    weighted_properties_out->properties[_hopper_query_weight_dlc_2].valid = true;

    multiplayer_game_hopper_normalize_dlc_pack(
        session_properties->dlc_map_packs.test(_dlc_map_pack_3),
        &weighted_properties_out->properties[_hopper_query_weight_dlc_3].value);
    weighted_properties_out->properties[_hopper_query_weight_dlc_3].valid = true;

    multiplayer_game_hopper_normalize_social_axis(
        session_properties->social_axes[_network_social_axis_motivation],
        &weighted_properties_out->properties[_hopper_query_weight_social_motivation].value);
    weighted_properties_out->properties[_hopper_query_weight_social_motivation].valid = true;

    multiplayer_game_hopper_normalize_social_axis(
        session_properties->social_axes[_network_social_axis_tone],
        &weighted_properties_out->properties[_hopper_query_weight_social_tone].value);
    weighted_properties_out->properties[_hopper_query_weight_social_tone].valid = true;

    multiplayer_game_hopper_normalize_social_axis(
        session_properties->social_axes[_network_social_axis_chattiness],
        &weighted_properties_out->properties[_hopper_query_weight_social_chattiness].value);
    weighted_properties_out->properties[_hopper_query_weight_social_chattiness].valid = true;

    multiplayer_game_hopper_normalize_social_axis(
        session_properties->social_axes[_network_social_axis_teamwork],
        &weighted_properties_out->properties[_hopper_query_weight_social_teamwork].value);
    weighted_properties_out->properties[_hopper_query_weight_social_teamwork].valid = true;

    multiplayer_game_hopper_normalize_language(
        session_properties->language,
        &weighted_properties_out->properties[_hopper_query_weight_language].value);
    weighted_properties_out->properties[_hopper_query_weight_language].valid = true;

    multiplayer_game_hopper_normalize_guest(
        session_properties->flags.test(_network_session_matchmaking_composition_has_guests_bit),
        &weighted_properties_out->properties[_hopper_query_weight_has_guests].value);
    weighted_properties_out->properties[_hopper_query_weight_has_guests].valid = true;
}

/* ---------- private code */

// [4] 0x82AF2198
static bool network_session_matchmaking_composition_session_state_ready(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    e_network_session_matchmaking_composition_build_result * failure_build_result_out)
{
    bool ready = true;
    long local_peer_index = session_membership->local_peer_index();
    bool found_local_player_with_valid_controller = false;
    e_network_session_matchmaking_composition_build_result failure_build_result = _network_session_matchmaking_composition_build_result_none;

    for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
    {
        if (session_membership->is_player_valid(player_index))
        {
            s_network_session_player const * player = session_membership->get_player(player_index);
            if (!network_leaderboard_player_stats_valid(player))
            {
                failure_build_result = _network_session_matchmaking_composition_build_result_session_not_ready_no_stats;
                ready = false;
            }
            if (player->player_data.client.ban_flags.test(static_cast<e_network_banhammer_ban_flags>(1)))
            {
                failure_build_result = _network_session_matchmaking_composition_build_result_session_not_ready_banned;
                ready = false;
            }
            if (player->player_data.client.ban_flags.test(static_cast<e_network_banhammer_ban_flags>(13)))
            {
                failure_build_result = _network_session_matchmaking_composition_build_result_session_not_ready_quit_banned;
                ready = false;
            }
            if (player->peer_index == local_peer_index &&
                player->controller_index != k_no_controller &&
                !online_xuid_is_guest_account(player->player_data.client.player_xuid))
            {
                found_local_player_with_valid_controller = true;
            }
        }
        if (!ready)
        {
            break;
        }
    }

    if (ready && !found_local_player_with_valid_controller)
    {
        failure_build_result = _network_session_matchmaking_composition_build_result_session_not_ready_no_controller;
        ready = false;
    }

    if (!ready)
    {
        assert_tag_debug_untracked_jul_11_2011(1164, failure_build_result != _network_session_matchmaking_composition_build_result_none);
        *failure_build_result_out = failure_build_result;
    }

    return ready;
}

// [5] 0x82AF2398
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_players_and_parties(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out)
{
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_success;

    assert_tag_debug_untracked_jul_11_2011(1180, session_membership);
    assert_tag_debug_untracked_jul_11_2011(1181, hopper_configuration);
    assert_tag_debug_untracked_jul_11_2011(1182, composition_out);

    composition_out->session_properties.player_count = session_membership->get_player_count();
    composition_out->session_properties.player_valid_flags = session_membership->get_player_valid_flags();

    if (result == _network_session_matchmaking_composition_build_result_success)
    {
        long maximum_player_count = 0;
        if (composition_out->build_flags.test(_network_session_matchmaking_composition_build_team_matchmaking_bit))
        {
            maximum_player_count = hopper_configuration->get_team_matchmaking_team_size();
        }
        else
        {
            maximum_player_count = hopper_configuration->get_maximum_player_count();
        }
        if (composition_out->session_properties.player_count > maximum_player_count)
        {
            result = _network_session_matchmaking_composition_build_result_invalid_player_count;
        }
    }

    if (result == _network_session_matchmaking_composition_build_result_success &&
        !composition_out->build_flags.test(_network_session_matchmaking_composition_build_skip_party_validation_bit))
    {
        for (long peer_index = session_membership->get_first_peer();
            peer_index != NONE;
            peer_index = session_membership->get_next_peer(peer_index))
        {
            s_network_session_peer const * peer = session_membership->get_peer(peer_index);
            if (peer->player_count < hopper_configuration->get_minimum_local_player_count() ||
                peer->player_count > hopper_configuration->get_maximum_local_player_count())
            {
                result = _network_session_matchmaking_composition_build_result_invalid_local_player_count;
            }
        }
    }

    if (result == _network_session_matchmaking_composition_build_result_success)
    {
        result = network_session_matchmaking_composition_build_player_peer_indices(session_membership, hopper_configuration, composition_out);
    }

    if (result == _network_session_matchmaking_composition_build_result_success &&
        composition_out->session_type == _life_cycle_session_type_squad)
    {
        result = network_session_matchmaking_composition_build_squad_party_indices(session_membership, hopper_configuration, composition_out);
    }

    if (result == _network_session_matchmaking_composition_build_result_success &&
        (composition_out->session_type == _life_cycle_session_type_posse ||
            composition_out->session_type == _life_cycle_session_type_group))
    {
        result = network_session_matchmaking_composition_build_player_party_indices(session_membership, hopper_configuration, _life_cycle_session_type_squad, composition_out);
    }

    if (result == _network_session_matchmaking_composition_build_result_success &&
        composition_out->session_type == _life_cycle_session_type_group)
    {
        result = network_session_matchmaking_composition_build_player_party_indices(session_membership, hopper_configuration, _life_cycle_session_type_posse, composition_out);
    }

    if (result == _network_session_matchmaking_composition_build_result_success)
    {
        result = network_session_matchmaking_composition_validate_party_indices(hopper_configuration, composition_out);
    }

    if (result == _network_session_matchmaking_composition_build_result_success)
    {
        result = network_session_matchmaking_composition_build_player_team_indices(session_membership, hopper_configuration, composition_out);
    }

    if (result == _network_session_matchmaking_composition_build_result_success)
    {
        result = network_session_matchmaking_composition_build_guest_statistics(session_membership, hopper_configuration, composition_out);
    }

    if (result == _network_session_matchmaking_composition_build_result_success)
    {
        result = network_session_matchmaking_composition_build_statistics(session_membership, hopper_configuration, composition_out);
    }

    if (result == _network_session_matchmaking_composition_build_result_success)
    {
        result = network_session_matchmaking_composition_build_flags(session_membership, hopper_configuration, composition_out);
    }

    return result;
}

// [6] 0x82AF2758
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_player_team_indices(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out)
{
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_success;
    s_static_array<unsigned __int64, k_network_maximum_players_per_session> team_nonces;

    vassert_tag_debug_untracked_jul_11_2011(425, composition_out->m_unknown_9AC[1] == 0, "composition_out->team_count == 0");

    if (composition_out->build_flags.test(_network_session_matchmaking_composition_build_player_team_indices_bit))
    {
        for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
        {
            if (composition_out->session_properties.player_valid_flags.test(player_index))
            {
                s_matchmaking_session_player_properties * properties_player = &composition_out->session_properties.players[player_index];
                s_network_session_player const * membership_player = session_membership->get_player(player_index);
                s_network_session_peer const * membership_peer = session_membership->get_peer(membership_player->peer_index);

                properties_player->team_index = NONE;

                for (long team_index = 0; team_index < composition_out->m_unknown_9AC[1]; team_index++)
                {
                    if (membership_peer->join_nonce == team_nonces[team_index])
                    {
                        properties_player->team_index = team_index;
                        break;
                    }
                }

                if (properties_player->team_index == NONE)
                {
                    properties_player->team_index = composition_out->m_unknown_9AC[1];
                    team_nonces[composition_out->m_unknown_9AC[1]] = membership_peer->join_nonce;
                    composition_out->m_unknown_9AC[1]++;
                }
            }
        }

        composition_out->session_properties.flags.set(_network_session_matchmaking_composition_has_teams_bit, true);
    }

    return result;
}

// [7] 0x82AF2960
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_player_peer_indices(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out)
{
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_success;

    assert_tag_debug_untracked_jul_11_2011(475, composition_out->session_properties.player_count > 0);
    assert_tag_debug_untracked_jul_11_2011(476, !composition_out->session_properties.player_valid_flags.is_clear());
    assert_tag_debug_untracked_jul_11_2011(477, hopper_configuration);

    for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
    {
        if (composition_out->session_properties.player_valid_flags.test(player_index))
        {
            s_matchmaking_session_player_properties * properties_player = &composition_out->session_properties.players[player_index];
            s_network_session_player const * membership_player = session_membership->get_player(player_index);
            properties_player->peer_index = membership_player->peer_index;
            properties_player->party_indices.set_all(NONE);
        }
    }

    return result;
}

// [8] 0x82AF2B18
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_validate_party_indices(
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out)
{
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_success;

    if (!composition_out->build_flags.test(_network_session_matchmaking_composition_build_skip_party_validation_bit))
    {
        for (long party_index = 0; party_index < composition_out->parties[_life_cycle_session_type_squad].party_count; party_index++)
        {
            s_network_session_party_matchmaking_composition * composition_party = &composition_out->parties[_life_cycle_session_type_squad].parties[party_index];
            if (composition_party->player_count < hopper_configuration->get_minimum_party_size() ||
                composition_party->player_count > hopper_configuration->get_maximum_party_size())
            {
                result = _network_session_matchmaking_composition_build_result_invalid_party_composition;
                break;
            }
        }
    }

    return result;
}

// [9] 0x82AF2C00
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_squad_party_indices(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out)
{
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_success;

    assert_tag_debug_untracked_jul_11_2011(535, composition_out->session_type == _life_cycle_session_type_squad);
    assert_tag_debug_untracked_jul_11_2011(536, composition_out->session_properties.player_count > 0);
    assert_tag_debug_untracked_jul_11_2011(537, !composition_out->session_properties.player_valid_flags.is_clear());
    vassert_tag_debug_untracked_jul_11_2011(538, composition_out->parties[_life_cycle_session_type_squad].party_count == 0, "composition_out->party_hierarchy[_life_cycle_session_type_squad].party_count == 0");
    vassert_tag_debug_untracked_jul_11_2011(539, composition_out->parties[_life_cycle_session_type_posse].party_count == 0, "composition_out->party_hierarchy[_life_cycle_session_type_posse].party_count == 0");
    assert_tag_debug_untracked_jul_11_2011(540, hopper_configuration);

    composition_out->parties[_life_cycle_session_type_squad].party_count = 1;

    for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
    {
        if (composition_out->session_properties.player_valid_flags.test(player_index))
        {
            s_matchmaking_session_player_properties * properties_player = &composition_out->session_properties.players[player_index];
            properties_player->party_indices[_life_cycle_session_type_squad] = 0;
            long squad_party_index = properties_player->party_indices[_life_cycle_session_type_squad];
            s_network_session_party_matchmaking_composition * party_composition =
                &composition_out->parties[_life_cycle_session_type_squad].parties[squad_party_index];
            party_composition->player_count++;
        }
    }

    return result;
}

// [10] 0x82AF2F10
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_player_party_indices(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    e_life_cycle_session_type current_session_hierarchy,
    s_network_session_matchmaking_composition * composition_out)
{
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_success;
    c_flags<long, unsigned long, 16> processed_peers;

    assert_tag_debug_untracked_jul_11_2011(580, composition_out->session_properties.player_count > 0);
    assert_tag_debug_untracked_jul_11_2011(581, !composition_out->session_properties.player_valid_flags.is_clear());
    vassert_tag_debug_untracked_jul_11_2011(582, composition_out->parties[current_session_hierarchy].party_count == 0, "composition_out->party_hierarchy[current_session_hierarchy].party_count == 0");
    assert_tag_debug_untracked_jul_11_2011(583, hopper_configuration);

    session_membership->validate_peer_host_party_masks();
    processed_peers.clear();

    {
        for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
        {
            if (composition_out->session_properties.player_valid_flags.test(player_index))
            {
                s_matchmaking_session_player_properties * properties_player = &composition_out->session_properties.players[player_index];
                properties_player->party_indices[current_session_hierarchy] = NONE;
            }
        }
    }

    {
        for (long peer_index = session_membership->get_first_peer();
            peer_index != NONE;
            peer_index = session_membership->get_next_peer(peer_index))
        {
            s_network_session_peer const * membership_peer = session_membership->get_peer(peer_index);
            c_flags<long, unsigned long, 16> party_peer_mask = membership_peer->party_host_peer_masks[current_session_hierarchy];
            if (!party_peer_mask.is_clear())
            {
                s_network_session_party_matchmaking_composition * composition_party =
                    &composition_out->parties[current_session_hierarchy].parties[composition_out->parties[current_session_hierarchy].party_count];

                for (long member_peer_index = session_membership->get_first_peer();
                    member_peer_index != NONE;
                    member_peer_index = session_membership->get_next_peer(member_peer_index))
                {
                    if (party_peer_mask.test(member_peer_index))
                    {
                        for (long player_index = session_membership->get_first_player();
                            player_index != NONE;
                            player_index = session_membership->get_next_player(player_index))
                        {
                            s_network_session_player const * membership_player = session_membership->get_player(player_index);
                            assert_tag_debug_untracked_jul_11_2011(629, composition_out->session_properties.player_valid_flags.test(player_index));
                            if (membership_player->peer_index == member_peer_index)
                            {
                                s_matchmaking_session_player_properties * properties_player =
                                    &composition_out->session_properties.players[player_index];
                                assert_tag_debug_untracked_jul_11_2011(636, composition_out->session_properties.player_valid_flags.test(player_index));
                                vassert_tag_debug_untracked_jul_11_2011(637, properties_player->party_indices[current_session_hierarchy] == NONE, "properties_player->party_hierarchy_indices[current_session_hierarchy] == NONE");
                                properties_player->party_indices[current_session_hierarchy] =
                                    composition_out->parties[current_session_hierarchy].party_count;
                                composition_party->player_count++;
                            }
                        }
                    }
                }

                assert_tag_debug_untracked_jul_11_2011(648, composition_party->player_count > 0);
                composition_out->parties[current_session_hierarchy].party_count++;
            }
        }
    }

    {
        bool fixed_orphan = false;
        for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
        {
            if (composition_out->session_properties.player_valid_flags.test(player_index))
            {
                s_matchmaking_session_player_properties * properties_player = &composition_out->session_properties.players[player_index];
                if (properties_player->party_indices[current_session_hierarchy] == NONE)
                {
                    long current_party_index = composition_out->parties[current_session_hierarchy].party_count;
                    s_network_session_party_matchmaking_composition * composition_party =
                        &composition_out->parties[current_session_hierarchy].parties[current_party_index];
                    generate_event(
                        _event_warning,
                        "networking:composition: had to fixup orphaned player %d hierarchy %d",
                        player_index,
                        current_session_hierarchy);
                    properties_player->party_indices[current_session_hierarchy] = current_party_index;
                    composition_party->player_count++;
                    fixed_orphan = true;
                }
            }
        }

        if (fixed_orphan)
        {
            composition_out->parties[current_session_hierarchy].party_count++;
        }
    }

    vassert_tag_debug_untracked_jul_11_2011(695, composition_out->parties[current_session_hierarchy].party_count > 0, "composition_out->party_hierarchy[current_session_hierarchy].party_count > 0");

    {
        long players_in_party_count = 0;
        for (long party_index = 0; party_index < composition_out->parties[current_session_hierarchy].party_count; party_index++)
        {
            players_in_party_count += composition_out->parties[current_session_hierarchy].parties[party_index].player_count;
        }

        assert_tag_debug_untracked_jul_11_2011(706, players_in_party_count == composition_out->session_properties.player_count);
    }

    return result;
}

// [11] 0x82AF3760
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_guest_statistics(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out)
{
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_success;

    vassert_tag_debug_untracked_jul_11_2011(720, composition_out->m_unknown_1DC == 0, "composition_out->guest_count == 0");

    for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
    {
        if (composition_out->session_properties.player_valid_flags.test(player_index))
        {
            if (online_xuid_is_guest_account(session_membership->get_player_xuid(player_index)))
            {
                composition_out->m_unknown_1DC++;
            }
        }
    }

    if (composition_out->m_unknown_1DC > 0 && !hopper_configuration->are_guests_allowed())
    {
        result = _network_session_matchmaking_composition_build_result_guests_not_allowed;
    }

    if (composition_out->m_unknown_1DC > 0)
    {
        composition_out->session_properties.flags.set(_network_session_matchmaking_composition_has_guests_bit, true);
    }

    return result;
}

// [12] 0x82AF38A8
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_statistics(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out)
{
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_success;

    for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
    {
        if (composition_out->session_properties.player_valid_flags.test(player_index))
        {
            s_network_session_player_matchmaking_composition * composition_player = &composition_out->players[player_index];
            s_network_session_player const * membership_player = session_membership->get_player(player_index);
            s_network_session_peer const * membership_peer;

            composition_player->m_unknown_00[0] = membership_player->player_data.host.skill_level;
            composition_player->m_unknown_00[1] = membership_player->player_data.client.player_grade;
            *reinterpret_cast<float *>(&composition_player->m_unknown_00[2]) =
                *reinterpret_cast<float const *>(&membership_player->player_data.client.m_data_64[0x0C]);
            membership_peer = session_membership->get_peer(membership_player->peer_index);
            *reinterpret_cast<s_network_social_preferences *>(&composition_player->m_unknown_00[3]) =
                *reinterpret_cast<s_network_social_preferences const *>(&membership_peer->m_pad_120[4]);

            vassert_tag_debug_untracked_jul_11_2011(1032, IN_RANGE_INCLUSIVE(composition_player->m_unknown_00[0], k_minimum_player_skill_level, k_maximum_player_skill_level), "IN_RANGE_INCLUSIVE( composition_player->skill_level, k_minimum_player_skill_level, k_maximum_player_skill_level)");
            vassert_tag_debug_untracked_jul_11_2011(1034, network_social_preferences_valid(reinterpret_cast<s_network_social_preferences const *>(&composition_player->m_unknown_00[3])), "network_social_preferences_valid(&composition_player->social_preferences)");
        }
    }

    if (result == _network_session_matchmaking_composition_build_result_success)
    {
        result = network_session_matchmaking_composition_build_party_statistics(session_membership, hopper_configuration, _life_cycle_session_type_squad, composition_out);
    }

    if (result == _network_session_matchmaking_composition_build_result_success &&
        composition_out->session_type == _life_cycle_session_type_group)
    {
        result = network_session_matchmaking_composition_build_party_statistics(session_membership, hopper_configuration, _life_cycle_session_type_posse, composition_out);
    }

    if (result == _network_session_matchmaking_composition_build_result_success)
    {
        result = network_session_matchmaking_composition_build_global_statistics(session_membership, hopper_configuration, composition_out);
    }

    return result;
}

// [13] 0x82AF3B18
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_party_statistics(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    e_life_cycle_session_type current_session_hierarchy,
    s_network_session_matchmaking_composition * composition_out)
{
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_success;

    for (long party_index = 0; party_index < composition_out->parties[current_session_hierarchy].party_count; party_index++)
    {
        s_network_session_party_matchmaking_composition * composition_party =
            &composition_out->parties[current_session_hierarchy].parties[party_index];
        composition_party->m_unknown_04[2] = k_maximum_player_skill_level;
        composition_party->m_unknown_04[1] = 0;
    }

    for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
    {
        if (composition_out->session_properties.player_valid_flags.test(player_index))
        {
            long party_index;
            s_matchmaking_session_player_properties const * properties_player = &composition_out->session_properties.players[player_index];
            s_network_session_player_matchmaking_composition const * composition_player = &composition_out->players[player_index];
            party_index = properties_player->party_indices[current_session_hierarchy];
            s_network_session_party_matchmaking_composition * composition_party =
                &composition_out->parties[current_session_hierarchy].parties[party_index];

            composition_party->m_unknown_04[1] = MAX(k_minimum_player_skill_level, MAX(composition_party->m_unknown_04[1], composition_player->m_unknown_00[0]));
        }
    }

    for (long party_index = 0; party_index < composition_out->parties[current_session_hierarchy].party_count; party_index++)
    {
        s_network_session_party_matchmaking_composition * composition_party =
            &composition_out->parties[current_session_hierarchy].parties[party_index];
        long skill_delta = multiplayer_game_hopper_compute_skill_match_delta();
        long min_party_skill_level = composition_party->m_unknown_04[1] - skill_delta;
        min_party_skill_level = int_pin(
            min_party_skill_level,
            k_minimum_player_skill_level,
            k_maximum_player_skill_level);
        vassert_tag_debug_untracked_jul_11_2011(809, composition_party->m_unknown_04[1] >= k_minimum_player_skill_level, "composition_party->maximum_skill_level >= k_minimum_player_skill_level");

        for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
        {
            if (composition_out->session_properties.player_valid_flags.test(player_index))
            {
                s_network_session_player_matchmaking_composition * composition_player = &composition_out->players[player_index];
                s_matchmaking_session_player_properties const * properties_player = &composition_out->session_properties.players[player_index];
                if (properties_player->party_indices[current_session_hierarchy] == party_index)
                {
                    (*reinterpret_cast<s_static_array<long, 2> *>(&composition_player->m_unknown_00[7]))[current_session_hierarchy] =
                        MAX(composition_player->m_unknown_00[0], min_party_skill_level);
                    composition_party->m_unknown_04[2] =
                        (composition_party->m_unknown_04[2] > (*reinterpret_cast<s_static_array<long, 2> *>(&composition_player->m_unknown_00[7]))[current_session_hierarchy])
                            ? (*reinterpret_cast<s_static_array<long, 2> *>(&composition_player->m_unknown_00[7]))[current_session_hierarchy]
                            : composition_party->m_unknown_04[2];
                }
            }
        }
    }

    for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
    {
        if (composition_out->session_properties.player_valid_flags.test(player_index))
        {
            long party_index;
            s_network_session_player_matchmaking_composition const * composition_player = &composition_out->players[player_index];
            s_matchmaking_session_player_properties const * properties_player = &composition_out->session_properties.players[player_index];
            party_index = properties_player->party_indices[current_session_hierarchy];
            s_network_session_party_matchmaking_composition * composition_party =
                &composition_out->parties[current_session_hierarchy].parties[party_index];
            composition_party->m_unknown_04[4] += composition_player->m_unknown_00[1];
            *reinterpret_cast<float *>(&composition_party->m_unknown_04[3]) += *reinterpret_cast<float const *>(&composition_player->m_unknown_00[2]);
            composition_party->m_unknown_04[0] +=
                (*reinterpret_cast<s_static_array<long, 2> const *>(&composition_player->m_unknown_00[7]))[current_session_hierarchy];
            for (unsigned long axis_index = 0; axis_index < k_network_social_axis_count; axis_index++)
            {
                (*reinterpret_cast<s_static_array<float, 4> *>(&composition_party->m_unknown_04[5]))[static_cast<long>(axis_index)] +=
                    (*reinterpret_cast<s_static_array<float, 4> const *>(&composition_player->m_unknown_00[3]))[static_cast<long>(axis_index)];
            }
        }
    }

    for (long party_index = 0; party_index < composition_out->parties[current_session_hierarchy].party_count; party_index++)
    {
        s_network_session_party_matchmaking_composition * composition_party =
            &composition_out->parties[current_session_hierarchy].parties[party_index];

        composition_party->m_unknown_04[0] /= composition_party->player_count;
        composition_party->m_unknown_04[4] /= composition_party->player_count;
        *reinterpret_cast<float *>(&composition_party->m_unknown_04[3]) /= static_cast<float>(composition_party->player_count);
        for (unsigned long axis_index = 0; axis_index < k_network_social_axis_count; axis_index++)
        {
            (*reinterpret_cast<s_static_array<float, 4> *>(&composition_party->m_unknown_04[5]))[static_cast<long>(axis_index)] /=
                static_cast<float>(composition_party->player_count);
        }

        vassert_tag_debug_untracked_jul_11_2011(883, IN_RANGE_INCLUSIVE(composition_party->m_unknown_04[0], k_minimum_player_skill_level, k_maximum_player_skill_level), "IN_RANGE_INCLUSIVE( composition_party->average_adjusted_skill_level, k_minimum_player_skill_level, k_maximum_player_skill_level)");
        vassert_tag_debug_untracked_jul_11_2011(884, VALID_INDEX(composition_party->m_unknown_04[4], k_player_grade_count), "VALID_INDEX(composition_party->average_grade, k_player_grade_count)");
        vassert_tag_debug_untracked_jul_11_2011(885, network_social_preferences_valid(reinterpret_cast<s_network_social_preferences const *>(&composition_party->m_unknown_04[5])), "network_social_preferences_valid(&composition_party->average_social_preferences)");
    }

    return result;
}

// [14] 0x82AF42E8
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_global_statistics(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out)
{
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_success;
    e_life_cycle_session_type session_hierarchy = k_life_cycle_session_type_none;

    assert_tag_debug_untracked_jul_11_2011(901, composition_out->session_properties.average_grade == 0);
    assert_tag_debug_untracked_jul_11_2011(902, composition_out->session_properties.average_mu == 0);
    vassert_tag_debug_untracked_jul_11_2011(903, composition_out->session_properties.average_skill_level == 0, "composition_out->session_properties.average_adjusted_skill_level == 0");

    for (unsigned long axis_index = 0; axis_index < k_network_social_axis_count; axis_index++)
    {
        vassert_tag_debug_untracked_jul_11_2011(906, composition_out->session_properties.social_axes[static_cast<long>(axis_index)] == 0.0f, "composition_out->session_properties.average_social_preferences.social_axes[axis_index] == 0.0f");
    }

    composition_out->session_properties.min_skill_level = k_maximum_player_skill_level;
    if (composition_out->session_type == _life_cycle_session_type_group)
    {
        session_hierarchy = _life_cycle_session_type_posse;
    }
    else
    {
        session_hierarchy = _life_cycle_session_type_squad;
    }

    for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
    {
        if (composition_out->session_properties.player_valid_flags.test(player_index))
        {
            s_network_session_player_matchmaking_composition * composition_player = &composition_out->players[player_index];

            composition_out->session_properties.max_skill_level = MAX(
                k_minimum_player_skill_level,
                MAX(composition_out->session_properties.max_skill_level, composition_player->m_unknown_00[0]));
            composition_out->session_properties.min_skill_level =
                (composition_out->session_properties.min_skill_level > (*reinterpret_cast<s_static_array<long, 2> *>(&composition_player->m_unknown_00[7]))[session_hierarchy])
                    ? (*reinterpret_cast<s_static_array<long, 2> *>(&composition_player->m_unknown_00[7]))[session_hierarchy]
                    : composition_out->session_properties.min_skill_level;

            composition_out->session_properties.average_grade += composition_player->m_unknown_00[1];
            composition_out->session_properties.average_mu += *reinterpret_cast<float *>(&composition_player->m_unknown_00[2]);
            composition_out->session_properties.average_skill_level +=
                (*reinterpret_cast<s_static_array<long, 2> *>(&composition_player->m_unknown_00[7]))[session_hierarchy];
            for (unsigned long axis_index = 0; axis_index < k_network_social_axis_count; axis_index++)
            {
                composition_out->session_properties.social_axes[static_cast<long>(axis_index)] +=
                    (*reinterpret_cast<s_static_array<float, 4> *>(&composition_player->m_unknown_00[3]))[static_cast<long>(axis_index)];
            }
        }
    }

    composition_out->session_properties.average_grade /= composition_out->session_properties.player_count;
    composition_out->session_properties.average_mu /= static_cast<float>(composition_out->session_properties.player_count);
    composition_out->session_properties.average_skill_level /= composition_out->session_properties.player_count;
    for (unsigned long axis_index = 0; axis_index < k_network_social_axis_count; axis_index++)
    {
        composition_out->session_properties.social_axes[static_cast<long>(axis_index)] /=
            static_cast<float>(composition_out->session_properties.player_count);
    }

    assert_tag_debug_untracked_jul_11_2011(963, VALID_INDEX(composition_out->session_properties.average_grade, k_player_grade_count));
    vassert_tag_debug_untracked_jul_11_2011(967, IN_RANGE_INCLUSIVE(composition_out->session_properties.average_skill_level, k_minimum_player_skill_level, k_maximum_player_skill_level), "IN_RANGE_INCLUSIVE( composition_out->session_properties.average_adjusted_skill_level, k_minimum_player_skill_level, k_maximum_player_skill_level)");
    vassert_tag_debug_untracked_jul_11_2011(968, network_social_preferences_valid(reinterpret_cast<s_network_social_preferences const *>(&composition_out->session_properties.social_axes)), "network_social_preferences_valid(&composition_out->session_properties.average_social_preferences)");

    if (result == _network_session_matchmaking_composition_build_result_success)
    {
        long min_delta = multiplayer_game_hopper_compute_skill_match_delta();
        long minimum_allowed_skill_level = composition_out->session_properties.max_skill_level - min_delta;
        minimum_allowed_skill_level = PIN(minimum_allowed_skill_level, k_minimum_player_skill_level, k_maximum_player_skill_level);
        long max_delta = multiplayer_game_hopper_compute_skill_match_delta();
        long max_allowed_skill_level = composition_out->session_properties.min_skill_level + max_delta;
        max_allowed_skill_level = PIN(max_allowed_skill_level, k_minimum_player_skill_level, k_maximum_player_skill_level);

        if (composition_out->session_properties.min_skill_level < minimum_allowed_skill_level ||
            composition_out->session_properties.max_skill_level > max_allowed_skill_level)
        {
            result = _network_session_matchmaking_composition_build_result_invalid_skill_range;
        }
    }

    return result;
}

// [15] 0x82AF4A40
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_flags(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out)
{
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_success;

    for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
    {
        if (composition_out->session_properties.player_valid_flags.test(player_index))
        {
            long party_index;
            s_network_session_player_matchmaking_composition const * composition_player = &composition_out->players[player_index];
            s_matchmaking_session_player_properties const * properties_player = &composition_out->session_properties.players[player_index];
            party_index = properties_player->party_indices[_life_cycle_session_type_squad];
            s_network_session_party_matchmaking_composition * composition_party =
                &composition_out->parties[_life_cycle_session_type_squad].parties[party_index];

            if ((*reinterpret_cast<s_static_array<long, 2> const *>(&composition_player->m_unknown_00[7]))[_life_cycle_session_type_squad] != composition_player->m_unknown_00[0])
            {
                composition_out->session_properties.flags.set(_network_session_matchmaking_composition_mixed_skill_bit, true);
                reinterpret_cast<t_network_session_matchmaking_composition_flags *>(&composition_party->m_unknown_04[9])->set(
                    _network_session_matchmaking_composition_mixed_skill_bit, true);
            }
        }
    }

    return result;
}

// [16] 0x82AF4B70
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_party_masks(
    c_network_session_membership const * session_membership,
    c_hopper_configuration const * hopper_configuration,
    s_network_session_matchmaking_composition * composition_out)
{
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_success;
    e_composition_slot_source slot_source = network_session_matchmaking_composition_get_slot_source(hopper_configuration, composition_out->session_type);
    long team_count = 0;
    s_network_team_picker_team_data team_data[k_network_maximum_players_per_session];
    s_network_team_picker_player team_picker_players[k_network_maximum_players_per_session];
    long player_count = 0;
    e_party_liquidation_required liquidation_required = _party_liquidation_none;

    assert_tag_debug_untracked_jul_11_2011(1497, slot_source != _composition_slot_none);

    memset(team_data, 0, sizeof(*team_data));
    memset(team_picker_players, 0, sizeof(*team_picker_players));

    {
        c_flags<e_multiplayer_team, unsigned long, 16> valid_team_mask = hopper_configuration->get_valid_team_mask();
        for (e_multiplayer_team team_index = _multiplayer_team_first;
            team_index <= static_cast<e_multiplayer_team>(k_network_maximum_players_per_session - 1);
            team_index++)
        {
            if (valid_team_mask.test(team_index))
            {
                team_data[team_count].maximum_player_count = hopper_configuration->get_maximum_team_size(team_index);
                team_data[team_count].current_player_count = 0;
                team_data[team_count].team_index = team_index;
                team_count++;
            }
        }
    }

    assert_tag_debug_untracked_jul_11_2011(1520, team_count == hopper_configuration->get_maximum_team_count());

    player_count = network_session_matchmaking_composition_build_team_picker_players(
        composition_out,
        composition_out->session_type,
        team_picker_players,
        k_network_maximum_players_per_session);

    assert_tag_debug_untracked_jul_11_2011(1531, player_count == composition_out->session_properties.player_count);

    liquidation_required = network_team_picker_legalize_player_parties(
        team_count,
        team_data,
        player_count,
        team_picker_players,
        hopper_configuration->get_undersized_party_split_permissions(),
        team_picker_players);

    if (liquidation_required != _party_liquidation_none)
    {
        static unsigned long s_last_liquidation_log_time = 0;
        if (system_milliseconds() > s_last_liquidation_log_time + 5000)
        {
            generate_event(
                _event_critical,
                "networking:composition: liquidation was required for building team composition [%d for type %d player count %d]",
                liquidation_required,
                composition_out->session_type,
                player_count);
            s_last_liquidation_log_time = system_milliseconds();
        }
    }

    if (composition_out->session_properties.flags.test(_network_session_matchmaking_composition_has_teams_bit))
    {
        assert_tag_debug_untracked_jul_11_2011(1558, hopper_configuration->is_team_matching_enabled());
        composition_out->session_properties.party_sizes[hopper_configuration->get_team_matchmaking_team_size() - 1] += composition_out->m_unknown_9AC[1];
    }
    else
    {
        s_static_array<long, 16> primary_sizes;
        s_static_array<long, 16> secondary_sizes;
        s_static_array<long, 16> peer_party_sizes;

        primary_sizes.set_all(0);
        secondary_sizes.set_all(0);
        peer_party_sizes.set_all(0);

        for (long player_index = 0; player_index < player_count; player_index++)
        {
            s_network_team_picker_player * player = &team_picker_players[player_index];
            primary_sizes[player->primary_party_index]++;
            secondary_sizes[player->secondary_party_index]++;
            peer_party_sizes[player->peer_index]++;
        }

        for (unsigned long party_size = 0; party_size < k_network_maximum_players_per_session; party_size++)
        {
            for (long party_index = 0; party_index < s_static_array<long, 16>::get_count(); party_index++)
            {
                switch (slot_source)
                {
                case _composition_slot_primary_party:
                    if (primary_sizes[party_index] == static_cast<long>(party_size) + 1)
                    {
                        composition_out->session_properties.party_sizes[static_cast<long>(party_size)]++;
                    }
                    break;
                case _composition_slot_secondary_party:
                    if (secondary_sizes[party_index] == static_cast<long>(party_size) + 1)
                    {
                        composition_out->session_properties.party_sizes[static_cast<long>(party_size)]++;
                    }
                    break;
                case _composition_slot_peer:
                    if (peer_party_sizes[party_index] == static_cast<long>(party_size) + 1)
                    {
                        composition_out->session_properties.party_sizes[static_cast<long>(party_size)]++;
                    }
                    break;
                }
            }
        }
    }

    if (!composition_out->build_flags.test(_network_session_matchmaking_composition_build_team_matchmaking_bit) &&
        !composition_out->build_flags.test(_network_session_matchmaking_composition_build_skip_party_validation_bit) &&
        hopper_configuration->is_big_squad_restriction_enabled())
    {
        vassert_tag_debug_untracked_jul_11_2011(1620, composition_out->m_unknown_420 == 0, "composition_out->big_party_count == 0");
        for (long party_index = 0; party_index < composition_out->parties[_life_cycle_session_type_squad].party_count; party_index++)
        {
            s_network_session_party_matchmaking_composition * party_composition =
                &composition_out->parties[_life_cycle_session_type_squad].parties[party_index];
            if (party_composition->player_count >= hopper_configuration->get_big_squad_size_threshold())
            {
                composition_out->m_unknown_420++;
            }
        }

        if (composition_out->m_unknown_420 > 0 &&
            composition_out->m_unknown_420 < hopper_configuration->get_minimum_team_count())
        {
            composition_out->session_properties.flags.set(_network_session_matchmaking_composition_big_party_bit, true);
        }

        if (composition_out->m_unknown_420 > hopper_configuration->get_minimum_team_count())
        {
            result = _network_session_matchmaking_composition_build_result_big_party_count_exceeds_teams;
        }
    }

    if (!composition_out->build_flags.test(_network_session_matchmaking_composition_build_skip_party_validation_bit))
    {
        bool valid_teams = (network_team_picker_pick_teams(
            hopper_configuration->is_team_based(),
            hopper_configuration->get_minimum_team_count(),
            hopper_configuration->get_maximum_team_count(),
            team_data,
            hopper_configuration->get_maximum_team_imbalance(),
            _skill_balancing_quality_none,
            hopper_configuration->get_undersized_party_split_permissions(),
            false,
            player_count,
            team_picker_players,
            &composition_out->m_unknown_9AC[0],
            NULL,
            false) != NONE);

        if (!valid_teams)
        {
            result = _network_session_matchmaking_composition_build_result_cant_pick_teams;
        }

        if (result == _network_session_matchmaking_composition_build_result_success &&
            !composition_out->build_flags.test(_network_session_matchmaking_composition_build_skip_party_validation_bit))
        {
            long players_needed_to_even_out_teams =
                (composition_out->m_unknown_9AC[0] <= hopper_configuration->get_maximum_team_imbalance())
                    ? 0
                    : composition_out->m_unknown_9AC[0] - hopper_configuration->get_maximum_team_imbalance();
            long player_space_available = 0;
            long maximum_player_count = 0;

            if (composition_out->build_flags.test(_network_session_matchmaking_composition_build_team_matchmaking_bit))
            {
                maximum_player_count = hopper_configuration->get_team_matchmaking_team_size();
            }
            else
            {
                maximum_player_count = hopper_configuration->get_maximum_player_count();
            }
            player_space_available = maximum_player_count - composition_out->session_properties.player_count;

            if (players_needed_to_even_out_teams > player_space_available &&
                !composition_out->build_flags.test(_network_session_matchmaking_composition_build_team_matchmaking_bit))
            {
                result = _network_session_matchmaking_composition_build_result_cant_even_out_teams;
            }
            else if (composition_out->session_properties.flags.test(_network_session_matchmaking_composition_big_party_bit) &&
                player_space_available < hopper_configuration->get_minimum_team_count())
            {
                result = _network_session_matchmaking_composition_build_result_big_party_no_rabble_yet;
            }
            else
            {
                long minimum_party_size = NONE;
                long maximum_party_size = NONE;
                network_session_matchmaking_composition_compute_party_sizes(
                    hopper_configuration,
                    composition_out->session_type,
                    slot_source,
                    &minimum_party_size,
                    &maximum_party_size);

                if (hopper_configuration->is_team_matching_enabled())
                {
                    if (composition_out->build_flags.test(_network_session_matchmaking_composition_build_team_matchmaking_bit))
                    {
                        for (long party_size = minimum_party_size; party_size <= maximum_party_size; party_size++)
                        {
                            if (party_size <= player_space_available)
                            {
                                for (long team_slot_count = 1; team_slot_count <= k_network_maximum_players_per_session; team_slot_count++)
                                {
                                    if (party_size * team_slot_count <= player_space_available)
                                    {
                                        composition_out->session_properties.party_player_counts_can_join[party_size - 1]++;
                                    }
                                }
                            }
                        }
                    }
                    else
                    {
                        long remaining_team_count = 0;
                        remaining_team_count = MAX(0, hopper_configuration->get_maximum_team_count() - composition_out->m_unknown_9AC[1]);
                        composition_out->session_properties.party_player_counts_can_join[
                            hopper_configuration->get_maximum_team_size(hopper_configuration->get_first_valid_team()) - 1] = remaining_team_count;
                    }
                }
                else
                {
                    for (long party_size = minimum_party_size; party_size <= maximum_party_size; party_size++)
                    {
                        if (party_size <= player_space_available)
                        {
                            long joinable_count = 0;
                            network_team_picker_compute_joinable_primary_party_quantity(
                                hopper_configuration->is_team_based(),
                                party_size,
                                hopper_configuration->get_maximum_team_count(),
                                team_data,
                                composition_out->session_properties.player_count,
                                team_picker_players,
                                hopper_configuration->get_undersized_party_split_permissions(),
                                &joinable_count);
                            composition_out->session_properties.party_player_counts_can_join[party_size - 1] += joinable_count;
                        }
                    }
                }
            }
        }
    }

    return result;
}

// [17] 0x82AF5758
static e_composition_slot_source network_session_matchmaking_composition_get_slot_source(
    c_hopper_configuration const * hopper_configuration,
    e_life_cycle_session_type composition_session_type)
{
    e_composition_slot_source slot_source = _composition_slot_none;

    if (composition_session_type == _life_cycle_session_type_group)
    {
        e_undersized_party_split_permissions split_permissions = hopper_configuration->get_undersized_party_split_permissions();
        switch (split_permissions)
        {
        case _undersized_party_split_permission_0:
        case _undersized_party_split_permission_3:
            slot_source = _composition_slot_primary_party;
            break;
        case _undersized_party_split_permission_1:
            slot_source = _composition_slot_secondary_party;
            break;
        case _undersized_party_split_permission_2:
            slot_source = _composition_slot_peer;
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(1315, "unexpected split permissions");
            break;
        }
    }
    else
    {
        slot_source = _composition_slot_secondary_party;
    }

    return slot_source;
}

// [18] 0x82AF5840
static long network_session_matchmaking_composition_build_team_picker_players(
    s_network_session_matchmaking_composition const * composition,
    e_life_cycle_session_type composition_session_type,
    s_network_team_picker_player * team_picker_players,
    long max_team_picker_players)
{
    long player_count = 0;

    memset(team_picker_players, 0, max_team_picker_players * sizeof(s_network_team_picker_player));

    for (long player_index = 0; player_index < k_network_maximum_players_per_session; player_index++)
    {
        if (composition->session_properties.player_valid_flags.test(player_index))
        {
            s_matchmaking_session_player_properties const * properties_player = &composition->session_properties.players[player_index];
            switch (composition_session_type)
            {
            case _life_cycle_session_type_squad:
                team_picker_players[player_count].primary_party_index = 0;
                team_picker_players[player_count].secondary_party_index = 0;
                break;
            case _life_cycle_session_type_posse:
                team_picker_players[player_count].primary_party_index = 0;
                team_picker_players[player_count].secondary_party_index = properties_player->party_indices[_life_cycle_session_type_squad];
                break;
            case _life_cycle_session_type_group:
                if (composition->session_properties.flags.test(_network_session_matchmaking_composition_has_teams_bit))
                {
                    team_picker_players[player_count].primary_party_index = properties_player->team_index;
                }
                else
                {
                    team_picker_players[player_count].primary_party_index = properties_player->party_indices[_life_cycle_session_type_posse];
                    team_picker_players[player_count].secondary_party_index = properties_player->party_indices[_life_cycle_session_type_squad];
                }
                break;
            default:
                halt_tag_debug_untracked_jul_11_2011(1370, "unknown life cycle session type");
                break;
            }

            team_picker_players[player_count].weight = 1;
            team_picker_players[player_count].peer_index = properties_player->peer_index;
            player_count++;

            assert_tag_debug_untracked_jul_11_2011(1380, player_count <= max_team_picker_players);
        }
    }

    assert_tag_debug_untracked_jul_11_2011(1384, player_count == composition->session_properties.player_count);

    return player_count;
}

// [19] 0x82AF5B48
static void network_session_matchmaking_composition_compute_party_sizes(
    c_hopper_configuration const * hopper_configuration,
    e_life_cycle_session_type composition_session_type,
    e_composition_slot_source slot_source,
    long * minimum_party_size_out,
    long * maximum_party_size_out)
{
    long minimum_party_size = 0x7FFFFFFF;
    long maximum_party_size = 0;

    if (slot_source == _composition_slot_primary_party)
    {
        e_posse_formation posse_formation = hopper_configuration->get_posse_formation();
        assert_tag_debug_untracked_jul_11_2011(1404, composition_session_type == _life_cycle_session_type_group);

        switch (posse_formation)
        {
        case _posse_formation_disabled:
            maximum_party_size = hopper_configuration->get_maximum_party_size();
            break;
        case _posse_formation_team:
            for (e_multiplayer_team team_index = _multiplayer_team_first;
                team_index <= _multiplayer_team_last;
                team_index++)
            {
                if (hopper_configuration->get_team_valid(team_index))
                {
                    maximum_party_size = MAX(maximum_party_size, hopper_configuration->get_maximum_team_size(team_index));
                }
            }
            break;
        case _posse_formation_allied_team:
        {
            s_static_array<long, k_hopper_team_allegiance_count> allegiance_sizes;
            allegiance_sizes.set_all(0);
            for (e_multiplayer_team team_index = _multiplayer_team_first;
                team_index <= _multiplayer_team_last;
                team_index++)
            {
                if (hopper_configuration->get_team_valid(team_index))
                {
                    e_hopper_team_allegiance allegiance = static_cast<e_hopper_team_allegiance>(hopper_configuration->per_team_data[team_index].unknownC);
                    allegiance_sizes[allegiance] += hopper_configuration->get_maximum_team_size(team_index);
                    maximum_party_size = MAX(maximum_party_size, allegiance_sizes[allegiance]);
                }
            }
            break;
        }
        case _posse_formation_group:
            maximum_party_size = hopper_configuration->get_maximum_player_count();
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(1450, "unexpected");
            break;
        }

        minimum_party_size = hopper_configuration->get_minimum_party_size();
    }
    else if (slot_source == _composition_slot_secondary_party)
    {
        minimum_party_size = hopper_configuration->get_minimum_party_size();
        maximum_party_size = hopper_configuration->get_maximum_party_size();
    }
    else if (slot_source == _composition_slot_peer)
    {
        minimum_party_size = hopper_configuration->get_minimum_local_player_count();
        maximum_party_size = hopper_configuration->get_maximum_local_player_count();
    }

    assert_tag_debug_untracked_jul_11_2011(1467, maximum_party_size >= minimum_party_size);
    if (slot_source == _composition_slot_secondary_party || slot_source == _composition_slot_primary_party)
    {
        assert_tag_debug_untracked_jul_11_2011(1473, maximum_party_size >= hopper_configuration->get_maximum_party_size());
    }

    *minimum_party_size_out = minimum_party_size;
    *maximum_party_size_out = maximum_party_size;
}

// [20] 0x82AF5F18
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_session_statistics(
    c_network_session_membership const * session_membership,
    s_network_session_matchmaking_composition * composition_out)
{
    assert_tag_debug_untracked_jul_11_2011(1787, session_membership);
    assert_tag_debug_untracked_jul_11_2011(1788, composition_out);

    e_online_nat_type most_restrictive_nat_type = _online_nat_type_none;
    for (long peer_index = session_membership->get_first_peer();
        peer_index != NONE;
        peer_index = session_membership->get_next_peer(peer_index))
    {
        s_network_session_peer const * peer = session_membership->get_peer(peer_index);
        most_restrictive_nat_type = MAX(
            most_restrictive_nat_type,
            *reinterpret_cast<e_online_nat_type const *>(&peer->m_pad_DF[0x29]));
    }

    composition_out->session_properties.most_restrictive_nat_type = most_restrictive_nat_type;
    matchmaking_evaluate_session_composition_host_quality(
        session_membership,
        NULL,
        &composition_out->m_unknown_9AC[2],
        NULL,
        reinterpret_cast<long *>(composition_out->session_properties.unknown1A0));
    composition_out->session_properties.dlc_map_packs = session_membership->get_available_dlc_map_pack_mask();

    return _network_session_matchmaking_composition_build_result_success;
}

// [21] 0x82AF60B0
t_dlc_map_pack_flags c_network_session_membership::get_available_dlc_map_pack_mask(void) const
{
    t_dlc_map_pack_flags available_dlc_map_pack_mask;
    available_dlc_map_pack_mask.set_all();

    for (long peer_index = get_first_peer();
        peer_index != NONE;
        peer_index = get_next_peer(peer_index))
    {
        s_network_session_peer const * peer = get_peer(peer_index);
        available_dlc_map_pack_mask &= *reinterpret_cast<t_dlc_map_pack_flags const *>(peer->m_pad_C0);
    }

    return available_dlc_map_pack_mask;
}

// [22] 0x82AF6150
static e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_local_properties(
    c_network_session const * session,
    c_network_session_membership const * session_membership,
    s_network_session_matchmaking_composition * composition_out)
{
    e_network_session_matchmaking_composition_build_result build_status = _network_session_matchmaking_composition_build_result_success;
    long local_peer_index = session_membership->local_peer_index();
    s_network_session_peer const * peer = session_membership->get_peer(local_peer_index);

    composition_out->session_properties.language = *reinterpret_cast<e_language const *>(peer->m_pad_120);
    composition_out->session_properties.nat_type = *reinterpret_cast<e_online_nat_type const *>(&peer->m_pad_DF[0x29]);
    composition_out->session_properties.locality = *network_banhammer_get_machine_locality();
    composition_out->session_properties.search_preference.clear();

    c_network_session_parameters const * parameters = session->get_session_parameters();
    if (parameters->m_parameters.matchmaking_search_preference.get_allowed())
    {
        composition_out->session_properties.search_preference = *parameters->m_parameters.matchmaking_search_preference.get();
    }

    bool found_local_player = false;
    for (long player_index = session_membership->get_first_player();
        player_index != NONE;
        player_index = session_membership->get_next_player(player_index))
    {
        s_network_session_player const * player = session_membership->get_player(player_index);
        if (player->peer_index == local_peer_index &&
            player->controller_index != k_no_controller &&
            !online_xuid_is_guest_account(player->player_data.client.player_xuid))
        {
            found_local_player = true;
            break;
        }
    }

    if (!found_local_player)
    {
        build_status = _network_session_matchmaking_composition_build_result_no_signed_in_local_players;
    }

    return build_status;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
