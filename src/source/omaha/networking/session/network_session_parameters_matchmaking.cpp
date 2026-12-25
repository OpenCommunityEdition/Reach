#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_parameters_matchmaking.cpp"

/* ---------- headers */

#include "omaha\networking\session\network_session_parameters_game.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"

#include <string.h>

/* ---------- constants */

#define COUNT_BITS(value) count_bits(value)

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void matchmaking_arbitration_nonce_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    unsigned __int64 const * nonce = static_cast<unsigned __int64 const *>(data);
    packet->push_structure("arbitration-nonce", NONE, 0);
    packet->write_raw_data("arbitration-nonce", nonce, 64);
    packet->pop_structure("arbitration-nonce", NONE);
}

bool matchmaking_arbitration_nonce_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    unsigned __int64 * nonce = static_cast<unsigned __int64 *>(data);
    packet->push_structure("arbitration-nonce", NONE, 0);
    packet->read_raw_data("arbitration-nonce", nonce, 64);
    packet->pop_structure("arbitration-nonce", NONE);
    success = success && !packet->error_occurred();
    return success;
}

void host_selected_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    bool const * host_selected = static_cast<bool const *>(data);
    packet->push_structure("host-selected", NONE, 0);
    packet->write_bool("host-selected", *host_selected);
    packet->pop_structure("host-selected", NONE);
}

bool host_selected_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool * host_selected = static_cast<bool *>(data);
    bool success = true;
    packet->push_structure("host-selected", NONE, 0);
    *host_selected = packet->read_bool("host-selected");
    packet->pop_structure("host-selected", NONE);
    success = success && !packet->error_occurred();
    return success;
}

void matchmaking_hopper_list_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    s_network_session_matchmaking_hopper_list const * hopper_list = static_cast<s_network_session_matchmaking_hopper_list const *>(data);
    assert_tag_debug_untracked_jul_11_2011(100, hopper_list->hopper_load_status >= 0 && hopper_list->hopper_load_status<k_network_file_load_count);
    packet->push_structure("hopper-list", NONE, 0);
    packet->write_integer("hopper_load_status", hopper_list->hopper_load_status, 2);
    packet->write_integer("session_membership_version", hopper_list->session_membership_version, 32);
    packet->write_integer("arena_season", hopper_list->arena_season, 9);
    packet->write_integer("visible_category_mask", hopper_list->visible_category_mask.get_unsafe(), 16);
    packet->write_integer("category_count", hopper_list->category_count, 5);
    for (long category_index = 0; category_index < hopper_list->category_count; category_index++)
    {
        packet->write_integer("category_identifier", hopper_list->hopper_categories[category_index].category_identifier, 16);
        packet->write_string_utf8("category_name", hopper_list->hopper_categories[category_index].name, 32);
        packet->write_valid_index<k_hopper_image_count>("category_image_index", hopper_list->hopper_categories[category_index].category_image_index);
    }
    packet->write_integer("hopper_count", hopper_list->count, 6);
    for (long hopper_index = 0; hopper_index < hopper_list->count; hopper_index++)
    {
        s_network_session_matchmaking_hopper_for_list const * hopper = &hopper_list->entries[hopper_index];
        packet->write_integer("hopper_identifier", hopper->identifier, 16);
        packet->write_integer("category_identifier", hopper->category_identifier, 16);
        packet->write_integer("category_index", hopper->category_index, 5);
        packet->write_integer("hopper_equivalency_id", hopper->hopper_equivalency_id, 16);
        packet->write_valid_index<k_hopper_image_count>("hopper_image_index", hopper->hopper_image_index);
        packet->write_bool("is_hopper_visible", hopper->is_hopper_visible);
        packet->write_bool("is_hopper_playable", hopper->is_hopper_playable);
        packet->write_bool("is_skill_visible", hopper->is_skill_visible);
        packet->write_enum("game_type", hopper->game_type);
        packet->write_enum("player_investment_category", hopper->player_investment_category);
        packet->write_string_utf8("hopper_name", hopper->name, 32);
    }
    packet->pop_structure("hopper-list", NONE);
}

bool matchmaking_hopper_list_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    s_network_session_matchmaking_hopper_list * hopper_list = static_cast<s_network_session_matchmaking_hopper_list *>(data);
    packet->push_structure("hopper-list", NONE, 0);
    hopper_list->hopper_load_status = static_cast<e_network_file_load_status>(packet->read_integer("hopper_load_status", 2));
    hopper_list->session_membership_version = packet->read_integer("session_membership_version", 32);
    hopper_list->arena_season = packet->read_integer("arena_season", 9);
    hopper_list->visible_category_mask.set_unsafe(static_cast<unsigned short>(packet->read_integer("visible_category_mask", 16)));
    hopper_list->category_count = packet->read_integer("category_count", 5);
    for (long category_index = 0; category_index < hopper_list->category_count; category_index++)
    {
        hopper_list->hopper_categories[category_index].category_identifier = static_cast<unsigned short>(packet->read_integer("category_identifier", 16));
        packet->read_string_utf8("category_name", hopper_list->hopper_categories[category_index].name, 32);
        hopper_list->hopper_categories[category_index].category_image_index = static_cast<unsigned short>(packet->read_valid_index<k_hopper_image_count>("category_image_index"));
    }
    hopper_list->count = packet->read_integer("hopper_count", 6);
    for (long hopper_index = 0; hopper_index < hopper_list->count; hopper_index++)
    {
        s_network_session_matchmaking_hopper_for_list * hopper = &hopper_list->entries[hopper_index];
        hopper->identifier = static_cast<unsigned short>(packet->read_integer("hopper_identifier", 16));
        hopper->category_identifier = static_cast<unsigned short>(packet->read_integer("category_identifier", 16));
        hopper->category_index = static_cast<unsigned char>(packet->read_integer("category_index", 5));
        hopper->hopper_equivalency_id = static_cast<unsigned char>(packet->read_integer("hopper_equivalency_id", 16));
        hopper->hopper_image_index = packet->read_valid_index<k_hopper_image_count>("hopper_image_index");
        hopper->is_hopper_visible = packet->read_bool("is_hopper_visible");
        hopper->is_hopper_playable = packet->read_bool("is_hopper_playable");
        hopper->is_skill_visible = packet->read_bool("is_skill_visible");
        packet->read_enum("game_type", &hopper->game_type);
        packet->read_enum("player_investment_category", &hopper->player_investment_category);
        packet->read_string_utf8("hopper_name", hopper->name, 32);
    }
    packet->pop_structure("hopper-list", NONE);
    success = success && VALID_INDEX(hopper_list->hopper_load_status, k_network_file_load_count);
    success = success && !packet->error_occurred();
    return success;
}

void matchmaking_requested_hopper_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    unsigned short const * hopper_identifier = static_cast<unsigned short const *>(data);
    packet->push_structure("requested-hopper", NONE, 0);
    packet->write_integer("requested_hopper_identifier", *hopper_identifier, 16);
    packet->pop_structure("requested-hopper", NONE);
}

bool matchmaking_requested_hopper_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    unsigned short * message = static_cast<unsigned short *>(data);
    packet->push_structure("requested-hopper", NONE, 0);
    *message = static_cast<unsigned short>(packet->read_integer("requested_hopper_identifier", 16));
    packet->pop_structure("requested-hopper", NONE);
    success = success && !packet->error_occurred();
    return success;
}

void matchmaking_hopper_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    s_network_session_matchmaking_hopper const * hopper = static_cast<s_network_session_matchmaking_hopper const *>(data);
    assert_tag_debug_untracked_jul_11_2011(264, hopper->xlast_index>= 0);
    packet->push_structure("hopper", NONE, 0);
    packet->write_integer("hopper_identifier", hopper->identifier, 16);
    packet->write_valid_index<k_hopper_configuration_count>("xlast_index", hopper->xlast_index);
    multiplayer_game_hopper_voting_configuration_encode(packet, &hopper->voting_configuration);
    packet->write_integer("post_match_countdown_time_seconds", hopper->post_match_countdown_time_seconds, 7);
    packet->write_enum("posse_formation", hopper->posse_formation);
    packet->write_integer("draw-probability", hopper->draw_probability, 7);
    packet->write_raw_data("beta", &hopper->beta, 32);
    packet->write_raw_data("tau", &hopper->tau, 32);
    packet->write_integer("repeated_opponents_to_consider_for_penalty", hopper->repeated_opponents_to_consider_for_penalty, 7);
    packet->write_integer("repeated_opponents_skill_throttle_start", hopper->repeated_opponents_skill_throttle_start, 4);
    packet->write_integer("repeated_opponents_skill_throttle_stop", hopper->repeated_opponents_skill_throttle_stop, 4);
    packet->write_integer("pre-match-voice", hopper->pre_match_voice, 2);
    packet->write_integer("in-match-voice", hopper->in_match_voice, 2);
    packet->write_integer("post-match-voice", hopper->post_match_voice, 2);
    packet->write_enum("game-type", hopper->game_type);
    packet->write_flags("flags", hopper->flags);
    if (hopper->flags.test(_network_session_matchmaking_hopper_team_game_bit))
    {
        packet->write_flags("team-mask", hopper->valid_teams);
        for (e_multiplayer_team team = _multiplayer_team_first; team <= _multiplayer_team_last; team++)
        {
            if (hopper->valid_teams.test(team))
            {
                packet->write_enum("model-overide", hopper->teams[team].model_override_type);
                packet->write_enum("allegiance", hopper->teams[team].allegiance);
            }
        }
    }
    else
    {
        packet->write_enum("ffa-model-override", hopper->model_override_type);
    }
    packet->write_enum("investment-category", hopper->player_investment_category);
    packet->write_integer("jackpot", hopper->jackpot, 32);
    packet->write_integer("jackpot-seconds", hopper->jackpot_seconds, 32);
    packet->pop_structure("hopper", NONE);
}

bool matchmaking_hopper_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    s_network_session_matchmaking_hopper * hopper = static_cast<s_network_session_matchmaking_hopper *>(data);
    packet->push_structure("hopper", NONE, 0);
    hopper->identifier = static_cast<unsigned short>(packet->read_integer("hopper_identifier", 16));
    hopper->xlast_index = static_cast<unsigned char>(packet->read_valid_index<k_hopper_configuration_count>("xlast_index"));
    success = success && multiplayer_game_hopper_voting_configuration_decode(packet, &hopper->voting_configuration);
    hopper->post_match_countdown_time_seconds = packet->read_integer("post_match_countdown_time_seconds", 7);
    packet->read_enum("posse_formation", &hopper->posse_formation);
    hopper->draw_probability = packet->read_integer("draw-probability", 7);
    packet->read_raw_data("beta", &hopper->beta, 32);
    packet->read_raw_data("tau", &hopper->tau, 32);
    hopper->repeated_opponents_to_consider_for_penalty = packet->read_integer("repeated_opponents_to_consider_for_penalty", 7);
    hopper->repeated_opponents_skill_throttle_start = packet->read_integer("repeated_opponents_skill_throttle_start", 4);
    hopper->repeated_opponents_skill_throttle_stop = packet->read_integer("repeated_opponents_skill_throttle_stop", 4);
    hopper->pre_match_voice = packet->read_integer("pre-match-voice", 2);
    hopper->in_match_voice = packet->read_integer("in-match-voice", 2);
    hopper->post_match_voice = packet->read_integer("post-match-voice", 2);
    packet->read_enum("game-type", &hopper->game_type);
    packet->read_flags("flags", &hopper->flags);
    if (hopper->flags.test(_network_session_matchmaking_hopper_team_game_bit))
    {
        packet->read_flags("team-mask", &hopper->valid_teams);
        for (e_multiplayer_team team = _multiplayer_team_first; team <= _multiplayer_team_last; team++)
        {
            if (hopper->valid_teams.test(team))
            {
                packet->read_enum("model-overide", &hopper->teams[team].model_override_type);
                packet->read_enum("allegiance", &hopper->teams[team].allegiance);
            }
        }
    }
    else
    {
        packet->read_enum("ffa-model-override", &hopper->model_override_type);
    }
    packet->read_enum("investment-category", &hopper->player_investment_category);
    hopper->jackpot = packet->read_integer("jackpot", 32);
    hopper->jackpot_seconds = packet->read_integer("jackpot-seconds", 32);
    packet->pop_structure("hopper", NONE);
    success = success && !packet->error_occurred();
    success = success && VALID_INDEX(hopper->pre_match_voice, k_hopper_voice_configuration_count);
    success = success && VALID_INDEX(hopper->in_match_voice, k_hopper_voice_configuration_count);
    success = success && VALID_INDEX(hopper->post_match_voice, k_hopper_voice_configuration_count);
    return success;
}

void matchmaking_abort_requested_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    bool const * abort_requested = static_cast<bool const *>(data);
    packet->push_structure("mm-abort", NONE, 0);
    packet->write_bool("matchmaking-abort", *abort_requested);
    packet->pop_structure("mm-abort", NONE);
}

bool matchmaking_abort_requested_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    bool * abort_requested = static_cast<bool *>(data);
    packet->push_structure("mm-abort", NONE, 0);
    *abort_requested = packet->read_bool("matchmaking-abort");
    packet->pop_structure("mm-abort", NONE);
    success = success && !packet->error_occurred();
    return success;
}

void matchmaking_preferences_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    t_matchmaking_preference_flags const * preferences = static_cast<t_matchmaking_preference_flags const *>(data);
    assert_tag_debug_untracked_jul_11_2011(435, preferences->valid());
    packet->push_structure("mm-pref", NONE, 0);
    packet->write_flags("matchmaking-preferences", *preferences);
    packet->pop_structure("mm-pref", NONE);
}

bool matchmaking_preferences_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    t_matchmaking_preference_flags * preferences = static_cast<t_matchmaking_preference_flags *>(data);
    packet->push_structure("mm-pref", NONE, 0);
    packet->read_flags("matchmaking-preferences", preferences);
    packet->pop_structure("mm-pref", NONE);
    success = success && !packet->error_occurred();
    success = success && preferences->valid();
    return success;
}

void matchmaking_progress_encode_searching_for_match(
    c_bitstream * packet,
    s_replicated_life_cycle_matchmaking_progress_searching_for_match const * progress)
{
    packet->write_integer("search_stage", progress->search_stage, 1);
    packet->write_enum("query_stage", progress->query_stage);
    packet->write_integer("contacted_session_count", progress->contacted_session_count, 10);
    packet->write_integer("potential_session_count", progress->potential_session_count, 6);
    packet->write_integer("search_queries_submitted", progress->search_queries_submitted, 8);
    packet->write_integer("qos_listener_data_replies_sent", progress->qos_listener_data_replies_sent, 16);
    if (progress->query_stage == _matchmaking_search_query_state_2)
    {
        for (long result_index = 0; result_index < NUMBEROF(progress->query_results); result_index++)
        {
            packet->write_enum("result-state", progress->query_results[result_index].state);
        }
    }
}

bool matchmaking_progress_decode_searching_for_match(
    c_bitstream * packet,
    s_replicated_life_cycle_matchmaking_progress_searching_for_match * progress)
{
    bool success = true;
    progress->search_stage = packet->read_integer("search_stage", 1);
    packet->read_enum("query_stage", &progress->query_stage);
    progress->contacted_session_count = packet->read_integer("contacted_session_count", 10);
    progress->potential_session_count = packet->read_integer("potential_session_count", 6);
    progress->search_queries_submitted = packet->read_integer("search_queries_submitted", 8);
    progress->qos_listener_data_replies_sent = packet->read_integer("qos_listener_data_replies_sent", 16);
    if (progress->query_stage == _matchmaking_search_query_state_2)
    {
        for (long result_index = 0; result_index < NUMBEROF(progress->query_results); result_index++)
        {
            packet->read_enum("result-state", &progress->query_results[result_index].state);
        }
    }
    success = success && !packet->error_occurred();
    success = success && progress->search_stage >= 0 && progress->search_stage <= 1;
    return success;
}

void matchmaking_progress_encode_assembling_match(
    c_bitstream * packet,
    s_replicated_life_cycle_matchmaking_progress_assembling_match const * progress)
{
    packet->write_integer("give_up_timer_seconds", progress->give_up_timer_seconds, 10);
    packet->write_integer("give_up_timer_maximum_seconds", progress->give_up_timer_maximum_seconds, 10);
    packet->write_integer("qos_listener_data_replies_sent", progress->qos_listener_data_replies_sent, 16);
}

bool matchmaking_progress_decode_assembling_match(
    c_bitstream * packet,
    s_replicated_life_cycle_matchmaking_progress_assembling_match * progress)
{
    bool success = true;
    progress->give_up_timer_seconds = packet->read_integer("give_up_timer_seconds", 10);
    progress->give_up_timer_maximum_seconds = packet->read_integer("give_up_timer_maximum_seconds", 10);
    progress->qos_listener_data_replies_sent = packet->read_integer("qos_listener_data_replies_sent", 16);
    success = success && !packet->error_occurred();
    return success;
}

void matchmaking_progress_encode_configuring_match(
    c_bitstream * packet,
    s_replicated_life_cycle_matchmaking_progress_configuring_match const * progress)
{
    packet->write_enum("state", progress->state);
    packet->write_valid_index<k_matchmaking_maximum_voting_rounds>("voting_round", progress->voting_round);
    packet->write_integer("countdown_timer", progress->countdown_timer, 10);
    packet->write_integer("map_load_progress", progress->map_load_progress, 7);
    packet->write_valid_index<k_matchmaking_voting_options_per_round>("voted_option_index", progress->voted_option_index);
}

bool matchmaking_progress_decode_configuring_match(
    c_bitstream * packet,
    s_replicated_life_cycle_matchmaking_progress_configuring_match * progress)
{
    bool success = true;
    packet->read_enum("state", &progress->state);
    progress->voting_round = packet->read_valid_index<k_matchmaking_maximum_voting_rounds>("voting_round");
    progress->countdown_timer = packet->read_integer("countdown_timer", 10);
    progress->map_load_progress = packet->read_integer("map_load_progress", 7);
    progress->voted_option_index = packet->read_valid_index<k_matchmaking_voting_options_per_round>("voted_option_index");
    success = success && !packet->error_occurred();
    return success;
}

void matchmaking_progress_encode_post_match(
    c_bitstream * packet,
    s_replicated_life_cycle_progress_post_match const * progress)
{
    packet->write_bool("countdown-running", progress->countdown_running);
    packet->write_integer("countdown", progress->countdown_timer, 10);
}

bool matchmaking_progress_decode_post_match(
    c_bitstream * packet,
    s_replicated_life_cycle_progress_post_match * progress)
{
    bool success = true;
    progress->countdown_running = packet->read_bool("countdown-running");
    progress->countdown_timer = packet->read_integer("countdown", 10);
    success = success && !packet->error_occurred();
    return success;
}

void matchmaking_progress_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    s_replicated_life_cycle_matchmaking_progress const * progress = static_cast<s_replicated_life_cycle_matchmaking_progress const *>(data);
    packet->push_structure("mm-progress", NONE, 0);
    packet->write_enum("progress-type", progress->progress_type);
    switch (progress->progress_type)
    {
        case _life_cycle_matchmaking_progress_searching_for_match:
            matchmaking_progress_encode_searching_for_match(packet, &progress->searching_for_match);
            break;
        case _life_cycle_matchmaking_progress_assembling_match:
            matchmaking_progress_encode_assembling_match(packet, &progress->assembling_match);
            break;
        case _life_cycle_matchmaking_progress_configuring_match:
            matchmaking_progress_encode_configuring_match(packet, &progress->configuring_match);
            break;
        case _life_cycle_matchmaking_progress_post_match:
            matchmaking_progress_encode_post_match(packet, &progress->post_match);
            break;
    }
    packet->pop_structure("mm-progress", NONE);
}

bool matchmaking_progress_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    s_replicated_life_cycle_matchmaking_progress * message = static_cast<s_replicated_life_cycle_matchmaking_progress *>(data);
    packet->push_structure("mm-progress", NONE, 0);
    packet->read_enum("progress-type", &message->progress_type);
    switch (message->progress_type)
    {
        case _life_cycle_matchmaking_progress_searching_for_match:
            success = success && matchmaking_progress_decode_searching_for_match(packet, &message->searching_for_match);
            break;
        case _life_cycle_matchmaking_progress_assembling_match:
            success = success && matchmaking_progress_decode_assembling_match(packet, &message->assembling_match);
            break;
        case _life_cycle_matchmaking_progress_configuring_match:
            success = success && matchmaking_progress_decode_configuring_match(packet, &message->configuring_match);
            break;
        case _life_cycle_matchmaking_progress_post_match:
            success = success && matchmaking_progress_decode_post_match(packet, &message->post_match);
            break;
    }
    packet->pop_structure("mm-progress", NONE);
    success = success && !packet->error_occurred();
    return success;
}

void matchmaking_progress_search_criteria_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    s_replicated_life_cycle_matchmaking_progress_search_criteria const * message = static_cast<s_replicated_life_cycle_matchmaking_progress_search_criteria const *>(data);
    packet->push_structure("mm-progress-search", NONE, 0);
    packet->write_non_zero_count<k_maximum_players>("searching_party_size_min", message->searching_party_size_min);
    packet->write_non_zero_count<k_maximum_players>("searching_party_size_max", message->searching_party_size_max);
    packet->write_bool("search_party_big_and_mixed", message->search_party_big_and_mixed);
    packet->write_non_zero_count<k_maximum_players>("hopper_required_player_count", message->hopper_required_player_count);
    packet->write_non_zero_count<k_maximum_players>("hopper_preferred_player_count", message->hopper_preferred_player_count);
    packet->pop_structure("mm-progress-search", NONE);
}

bool matchmaking_progress_search_criteria_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    s_replicated_life_cycle_matchmaking_progress_search_criteria * message = static_cast<s_replicated_life_cycle_matchmaking_progress_search_criteria *>(data);
    packet->push_structure("mm-progress-search", NONE, 0);
    message->searching_party_size_min = packet->read_non_zero_count<k_maximum_players>("searching_party_size_min");
    message->searching_party_size_max = packet->read_non_zero_count<k_maximum_players>("searching_party_size_max");
    message->search_party_big_and_mixed = packet->read_bool("search_party_big_and_mixed");
    message->hopper_required_player_count = packet->read_non_zero_count<k_maximum_players>("hopper_required_player_count");
    message->hopper_preferred_player_count = packet->read_non_zero_count<k_maximum_players>("hopper_preferred_player_count");
    packet->pop_structure("mm-progress-search", NONE);
    success = success && !packet->error_occurred();
    success = success && IN_RANGE_INCLUSIVE(message->searching_party_size_min, 1, k_maximum_players);
    success = success && IN_RANGE_INCLUSIVE(message->searching_party_size_max, 1, k_maximum_players);
    success = success && IN_RANGE_INCLUSIVE(message->hopper_required_player_count, 1, k_maximum_players);
    success = success && IN_RANGE_INCLUSIVE(message->hopper_preferred_player_count, 1, k_maximum_players);
    return success;
}

void matchmaking_assembly_peer_evict_mask_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    unsigned long peer_evict_mask = *static_cast<unsigned long const *>(data);
    assert_tag_debug_untracked_jul_11_2011(726, peer_evict_mask != 0 && COUNT_BITS(peer_evict_mask) < k_maximum_machines);
    packet->push_structure("mm-peer-evice", NONE, 0);
    packet->write_integer("matchmaking-assembly-peer-evict-mask", peer_evict_mask, 16);
    packet->pop_structure("mm-peer-evice", NONE);
}

bool matchmaking_assembly_peer_evict_mask_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    unsigned long * peer_evict_mask = static_cast<unsigned long *>(data);
    packet->push_structure("mm-peer-evice", NONE, 0);
    *peer_evict_mask = packet->read_integer("matchmaking-assembly-peer-evict-mask", 16);
    packet->pop_structure("mm-peer-evice", NONE);
    success = success && !packet->error_occurred();
    success = *peer_evict_mask != 0 && COUNT_BITS(*peer_evict_mask) < k_maximum_machines;
    return success;
}

bool c_network_session_parameter_matchmaking_rematch_data::request_change(s_network_session_parameter_matchmaking_rematch_data const * rematch_data)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(764, change_request_data_valid(rematch_data));
    if (set_allowed())
    {
        success = handle_change_request_payload(rematch_data);
    }
    else if (change_request_allowed())
    {
        m_request_data = *rematch_data;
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
            _event_warning,
            "networking:session_parameters:rematch_data: [%s] failed to request change [%s]",
            get_session_description(),
            get_change_request_denied_reason());
    }
    return success;
}

bool c_network_session_parameter_matchmaking_rematch_data::handle_change_request_payload(void const * payload)
{
    bool result = true;
    s_network_session_parameter_matchmaking_rematch_data const * request_data = static_cast<s_network_session_parameter_matchmaking_rematch_data const *>(payload);
    if (!change_request_data_valid(request_data))
    {
        generate_event(_event_warning, "networking:session_parameters:rematch_data: invalid change request received, ignoring...");
    }
    else
    {
        for (long team_index = 0; team_index < k_network_multiplayer_team_maximum; team_index++)
        {
            if (request_data->team_valid_mask.test(team_index))
            {
                s_network_session_parameter_matchmaking_rematch_data new_data = m_parameter_data;
                if (!new_data.team_valid_mask.test(team_index))
                {
                    generate_event(
                        _event_warning,
                        "networking:session_parameters:rematch_data: invalid change request received, team %d no longer valid",
                        team_index);
                }
                else
                {
                    s_network_session_parameter_matchmaking_rematch_team_data const * request_team = &request_data->teams[team_index];
                    s_network_session_parameter_matchmaking_rematch_team_data * new_team = &new_data.teams[team_index];
                    if (new_team->host_peer_index != request_team->host_peer_index)
                    {
                        generate_event(
                            _event_warning,
                            "networking:session_parameters:rematch_data: invalid change request received, host index %d != %d",
                            request_team->host_peer_index,
                            new_team->host_peer_index);
                    }
                    else
                    {
                        new_team->join_data_valid = true;
                        new_team->host_description = request_team->host_description;
                        result = set(&new_data);
                    }
                }
                break;
            }
        }
    }
    return result;
}

bool c_network_session_parameter_matchmaking_rematch_data::change_request_data_valid(s_network_session_parameter_matchmaking_rematch_data const * rematch_data)
{
    bool result = false;
    if (rematch_data->team_valid_mask.count_set() != 1)
    {
        generate_event(
            _event_warning,
            "networking:session_parameters:rematch_data: change request has bad team valid mask [0x%08X]",
            rematch_data->team_valid_mask.get_unsafe());
    }
    else
    {
        bool found = false;
        for (long team_index = 0; team_index < k_network_multiplayer_team_maximum; team_index++)
        {
            if (rematch_data->team_valid_mask.test(team_index))
            {
                s_network_session_parameter_matchmaking_rematch_team_data const * team = &rematch_data->teams[team_index];
                if (!team->join_data_valid)
                {
                    generate_event(_event_warning, "networking:session_parameters:rematch_data: change request has no join data?");
                }
                else if (!VALID_INDEX(team->host_peer_index, k_maximum_machines))
                {
                    generate_event(
                        _event_warning,
                        "networking:session_parameters:rematch_data: change request has invalid host index [team %d host index %d]",
                        team_index,
                        team->host_peer_index);
                }
                else
                {
                    result = true;
                }
                found = true;
                break;
            }
        }
        if (!found)
        {
            generate_event(
                _event_warning,
                "networking:session_parameters:rematch_data: change request has bad team valid mask [0x%08X]",
                rematch_data->team_valid_mask.get_unsafe());
            result = false;
        }
    }
    return result;
}

void matchmaking_rematch_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    s_network_session_parameter_matchmaking_rematch_data const * rematch_data = static_cast<s_network_session_parameter_matchmaking_rematch_data const *>(data);
    packet->push_structure("mm-rematch", NONE, 0);
    packet->write_integer("team-rematch-mask", rematch_data->team_valid_mask.get_unsafe(), 16);
    for (long team_index = 0; team_index < k_network_multiplayer_team_maximum; team_index++)
    {
        if (rematch_data->team_valid_mask.test(team_index))
        {
            s_network_session_parameter_matchmaking_rematch_team_data const * team = &rematch_data->teams[team_index];
            packet->write_integer("host-peer-index", team->host_peer_index, 4);
            packet->write_bool("join-data-valid", team->join_data_valid);
            if (team->join_data_valid)
            {
                packet->write_raw_data("host-description", &team->host_description, 480);
            }
        }
    }
    packet->pop_structure("mm-rematch", NONE);
}

bool matchmaking_rematch_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    s_network_session_parameter_matchmaking_rematch_data * rematch_data = static_cast<s_network_session_parameter_matchmaking_rematch_data *>(data);
    packet->push_structure("mm-rematch", NONE, 0);
    rematch_data->team_valid_mask.set_unsafe(packet->read_integer("team-rematch-mask", 16));
    for (long team_index = 0; team_index < k_network_multiplayer_team_maximum; team_index++)
    {
        if (rematch_data->team_valid_mask.test(team_index))
        {
            s_network_session_parameter_matchmaking_rematch_team_data * team = &rematch_data->teams[team_index];
            team->host_peer_index = packet->read_integer("host-peer-index", 4);
            team->join_data_valid = packet->read_bool("join-data-valid");
            if (team->join_data_valid)
            {
                packet->read_raw_data("host-description", &team->host_description, 480);
            }
        }
    }
    packet->pop_structure("mm-rematch", NONE);
    success = success && !packet->error_occurred();
    return success;
}

void matchmaking_suppress_progress_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    bool const * suppress_progress = static_cast<bool const *>(data);
    packet->write_bool("matchmaking-suppress-progress", *suppress_progress);
}

bool matchmaking_suppress_progress_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    bool * suppress_progress = static_cast<bool *>(data);
    *suppress_progress = packet->read_bool("matchmaking-suppress-progress");
    success = success && !packet->error_occurred();
    return success;
}

bool c_network_session_parameter_session_messaging::set(e_network_session_parameter_session_messaging_type type)
{
    bool success = false;
    if (set_allowed())
    {
        m_parameter_data.type = type;
        m_parameter_data.display_cookie = (m_parameter_data.display_cookie + 1) % 16;
        m_parameter_data.player_sequence_number = m_session->get_session_membership()->get_player_sequence_number();
        set_update_required();
        validate();
        success = true;
    }
    else
    {
        generate_event(
            _event_warning,
            "networking:session_parameters:session_messaging: [%s] failed to set [%s]",
            get_session_description(),
            get_set_denied_reason());
    }
    return success;
}

void session_messaging_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    s_network_session_parameter_session_messaging const * message = static_cast<s_network_session_parameter_session_messaging const *>(data);
    packet->push_structure("mm-message", NONE, 0);
    packet->write_integer("type", message->type, 4);
    packet->write_integer("display-cookie", message->display_cookie, 4);
    packet->write_integer("player-sequence-number", message->player_sequence_number, 20);
    packet->pop_structure("mm-message", NONE);
}

bool session_messaging_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    s_network_session_parameter_session_messaging * message = static_cast<s_network_session_parameter_session_messaging *>(data);
    packet->push_structure("mm-message", NONE, 0);
    message->type = static_cast<e_network_session_parameter_session_messaging_type>(packet->read_integer("type", 4));
    message->display_cookie = packet->read_integer("display-cookie", 4);
    message->player_sequence_number = packet->read_integer("player-sequence-number", 20);
    packet->pop_structure("mm-message", NONE);
    success = success && VALID_INDEX(message->type, k_network_session_parameter_session_messaging_type_count);
    success = success && !packet->error_occurred();
    return success;
}

void matchmaking_hopper_statistics_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    s_matchmaking_single_hopper_statistics const * statistics = static_cast<s_matchmaking_single_hopper_statistics const *>(data);
    packet->push_structure("hopper-stats", NONE, 0);
    packet->write_integer("total_population", statistics->total_population + 1, 32);
    packet->write_integer("hopper_population", statistics->hopper_population + 1, 32);
    packet->pop_structure("hopper-stats", NONE);
}

bool matchmaking_hopper_statistics_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    s_matchmaking_single_hopper_statistics * statistics = static_cast<s_matchmaking_single_hopper_statistics *>(data);
    packet->push_structure("hopper-stats", NONE, 0);
    statistics->total_population = packet->read_integer("total_population", 32) - 1;
    statistics->hopper_population = packet->read_integer("hopper_population", 32) - 1;
    packet->pop_structure("hopper-stats", NONE);
    success = success && !packet->error_occurred();
    return success;
}

void matchmaking_tip_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    long const * tip_index = static_cast<long const *>(data);
    packet->push_structure("hopper-tip", NONE, 0);
    packet->write_integer("tip_index", *tip_index, 6);
    packet->pop_structure("hopper-tip", NONE);
}

bool matchmaking_tip_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    long * tip_index = static_cast<long *>(data);
    packet->push_structure("hopper-tip", NONE, 0);
    *tip_index = packet->read_integer("tip_index", 6);
    packet->pop_structure("hopper-tip", NONE);
    success = success && !packet->error_occurred();
    return success;
}

bool c_network_session_parameter_matchmaking_voting_results::request_change(s_network_session_parameter_matchmaking_voting_results const * change_request)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(1142, change_request_data_valid(change_request));
    if (set_allowed())
    {
        success = handle_change_request_payload(change_request);
    }
    else if (change_request_allowed())
    {
        m_request_data = *change_request;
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
            _event_warning,
            "networking:session_parameters:voting_results: [%s] failed to request change [%s]",
            get_session_description(),
            get_change_request_denied_reason());
    }
    return success;
}

bool c_network_session_parameter_matchmaking_voting_results::handle_change_request_payload(void const * payload)
{
    bool success = true;
    s_network_session_parameter_matchmaking_voting_results const * request_data = static_cast<s_network_session_parameter_matchmaking_voting_results const *>(payload);
    if (!change_request_data_valid(request_data))
    {
        generate_event(_event_warning, "networking:session_parameters:voting_results: invalid change request received, ignoring...");
    }
    else
    {
        for (long peer_index = 0; peer_index < NUMBEROF(request_data->peer_voting_results); peer_index++)
        {
            if (request_data->peer_voted_flags.test(peer_index))
            {
                s_network_session_parameter_matchmaking_voting_results new_results = m_parameter_data;
                new_results.peer_voting_results[peer_index] = request_data->peer_voting_results[peer_index];
                new_results.peer_voted_flags.set(peer_index, true);
                success = set(&new_results);
                break;
            }
        }
    }
    return success;
}

bool c_network_session_parameter_matchmaking_voting_results::change_request_data_valid(s_network_session_parameter_matchmaking_voting_results const * change_request)
{
    bool success = false;
    if (!get_allowed())
    {
        generate_event(_event_warning, "networking:session_parameters:voting_results: our voting data has not been set, can't accept change request");
    }
    else if (change_request->round_index != get()->round_index)
    {
        generate_event(
            _event_warning,
            "networking:session_parameters:voting_results: change request has mismatched round index [0x%08X != 0x%08X]",
            change_request->round_index,
            get()->round_index);
    }
    else if (change_request->peer_voted_flags.count_set() != 1)
    {
        generate_event(
            _event_warning,
            "networking:session_parameters:voting_results: change request has bad peer mask [0x%08X]",
            change_request->peer_voted_flags.get_unsafe());
    }
    else
    {
        success = true;
    }
    return success;
}

void matchmaking_voting_results_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    s_network_session_parameter_matchmaking_voting_results const * voting_results = static_cast<s_network_session_parameter_matchmaking_voting_results const *>(data);
    packet->push_structure("voting-results", NONE, 0);
    packet->write_valid_index<k_matchmaking_maximum_voting_rounds>("voting_round", voting_results->round_index);
    packet->write_flags("peer-mask", voting_results->peer_voted_flags);
    for (long peer_index = 0; peer_index < NUMBEROF(voting_results->peer_voting_results); peer_index++)
    {
        if (voting_results->peer_voted_flags.test(peer_index))
        {
            packet->write_flags("peer-results", voting_results->peer_voting_results[peer_index].vote_flags);
        }
    }
    packet->pop_structure("voting-results", NONE);
}

bool matchmaking_voting_results_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    s_network_session_parameter_matchmaking_voting_results * voting_results = static_cast<s_network_session_parameter_matchmaking_voting_results *>(data);
    packet->push_structure("voting-results", NONE, 0);
    voting_results->round_index = packet->read_valid_index<k_matchmaking_maximum_voting_rounds>("voting_round");
    packet->read_flags("peer-mask", &voting_results->peer_voted_flags);
    for (long peer_index = 0; peer_index < NUMBEROF(voting_results->peer_voting_results); peer_index++)
    {
        if (voting_results->peer_voted_flags.test(peer_index))
        {
            packet->read_flags("peer-results", &voting_results->peer_voting_results[peer_index].vote_flags);
        }
    }
    packet->pop_structure("voting-results", NONE);
    success = success && !packet->error_occurred();
    return success;
}

void matchmaking_voting_rounds_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    s_network_session_parameter_matchmaking_voting_rounds const * voting_rounds = static_cast<s_network_session_parameter_matchmaking_voting_rounds const *>(data);
    assert_tag_debug_untracked_jul_11_2011(1369, voting_rounds->load_failure_count <= voting_rounds->round_count);
    assert_tag_debug_untracked_jul_11_2011(1370, voting_rounds->round_count > 0);
    packet->push_structure("voting-rounds", NONE, 0);
    packet->write_non_zero_count<k_matchmaking_maximum_voting_rounds>("voting_round", voting_rounds->round_count);
    for (long round_index = 0; round_index < voting_rounds->round_count; round_index++)
    {
        matchmaking_voting_round_encode_function(packet, &voting_rounds->voting_rounds[round_index]);
    }
    packet->write_integer("load_failure_count", voting_rounds->load_failure_count, 3);
    for (long failure_index = 0; failure_index < voting_rounds->load_failure_count; failure_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(1383, voting_rounds->load_failures[failure_index].failure_type != _matchmaking_load_failure_none);
        packet->write_enum("failure_type", voting_rounds->load_failures[failure_index].failure_type);
        matchmaking_voting_option_encode_function(packet, &voting_rounds->load_failures[failure_index].voting_option);
        packet->write_bool("veto-available", voting_rounds->load_failures[failure_index].veto_option_available);
    }
    packet->pop_structure("voting-rounds", NONE);
}

void matchmaking_voting_option_encode_function(
    c_bitstream * packet,
    s_network_session_parameter_matchmaking_voting_option const * voting_option)
{
    packet->write_raw_data("map_id", &voting_option->map_id, 32);
    packet->write_raw_data("game_variant_hash", voting_option->game_variant_hash, 160);
    packet->write_raw_data("map_variant_hash", voting_option->map_variant_hash, 160);
    packet->write_bool("campaign-options-valid", voting_option->campaign_and_survival_data.campaign_options_valid);
    if (voting_option->campaign_and_survival_data.campaign_options_valid)
    {
        packet->write_index<k_campaign_difficulty_levels_count>("difficulty", voting_option->campaign_and_survival_data.difficulty);
        packet->write_flags("initial-skulls", voting_option->campaign_and_survival_data.initial_skulls);
    }
}

void matchmaking_voting_round_encode_function(
    c_bitstream * packet,
    s_network_session_parameter_matchmaking_voting_round const * voting_round)
{
    packet->write_non_zero_count<k_matchmaking_voting_options_per_round>("voting_option_count", voting_round->voting_option_count);
    for (long option_index = 0; option_index < voting_round->voting_option_count; option_index++)
    {
        matchmaking_voting_option_encode_function(packet, &voting_round->voting_options[option_index]);
    }
    packet->write_bool("veto_available", voting_round->veto_option_available);
}

bool matchmaking_voting_rounds_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    s_network_session_parameter_matchmaking_voting_rounds * voting_rounds = static_cast<s_network_session_parameter_matchmaking_voting_rounds *>(data);
    packet->push_structure("voting-rounds", NONE, 0);
    voting_rounds->round_count = packet->read_non_zero_count<k_matchmaking_maximum_voting_rounds>("voting_round");
    for (long round_index = 0; round_index < voting_rounds->round_count; round_index++)
    {
        success = success && matchmaking_voting_round_decode_function(packet, &voting_rounds->voting_rounds[round_index]);
    }
    voting_rounds->load_failure_count = packet->read_integer("load_failure_count", 3);
    for (long failure_index = 0; failure_index < voting_rounds->load_failure_count; failure_index++)
    {
        packet->read_enum("failure_type", &voting_rounds->load_failures[failure_index].failure_type);
        success = success && matchmaking_voting_option_decode_function(packet, &voting_rounds->load_failures[failure_index].voting_option);
        voting_rounds->load_failures[failure_index].veto_option_available = packet->read_bool("veto-available");
    }
    packet->pop_structure("voting-rounds", NONE);
    success = success && !packet->error_occurred();
    return success;
}

bool matchmaking_voting_option_decode_function(
    c_bitstream * packet,
    s_network_session_parameter_matchmaking_voting_option * voting_option)
{
    bool success = true;
    packet->read_raw_data("map_id", &voting_option->map_id, 32);
    packet->read_raw_data("game_variant_hash", voting_option->game_variant_hash, 160);
    packet->read_raw_data("map_variant_hash", voting_option->map_variant_hash, 160);
    voting_option->campaign_and_survival_data.campaign_options_valid = packet->read_bool("campaign-options-valid");
    if (voting_option->campaign_and_survival_data.campaign_options_valid)
    {
        voting_option->campaign_and_survival_data.difficulty = static_cast<e_campaign_difficulty_level>(packet->read_index<k_campaign_difficulty_levels_count>("difficulty"));
        packet->read_flags("initial-skulls", &voting_option->campaign_and_survival_data.initial_skulls);
    }
    success = success && !packet->error_occurred();
    return success;
}

bool matchmaking_voting_round_decode_function(
    c_bitstream * packet,
    s_network_session_parameter_matchmaking_voting_round * voting_round)
{
    bool success = true;
    voting_round->voting_option_count = packet->read_non_zero_count<k_matchmaking_voting_options_per_round>("voting_option_count");
    for (long option_index = 0; option_index < voting_round->voting_option_count; option_index++)
    {
        success = success && matchmaking_voting_option_decode_function(packet, &voting_round->voting_options[option_index]);
    }
    voting_round->veto_option_available = packet->read_bool("veto_available");
    success = success && !packet->error_occurred();
    return success;
}

void matchmaking_voting_descriptions_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    s_network_session_parameter_matchmaking_voting_descriptions const * voting_descriptions = static_cast<s_network_session_parameter_matchmaking_voting_descriptions const *>(data);
    packet->push_structure("voting-descriptions", NONE, 0);
    packet->write_valid_index<k_matchmaking_maximum_voting_rounds>("voting_round", voting_descriptions->round_index);
    packet->write_non_zero_count<k_matchmaking_voting_options_per_round>("voting_description_count", voting_descriptions->voting_option_count);
    for (long description_index = 0; description_index < voting_descriptions->voting_option_count; description_index++)
    {
        s_network_session_parameter_matchmaking_voting_description const * description = &voting_descriptions->voting_descriptions[description_index];
        matchmaking_voting_description_encode_function(packet, description);
    }
    packet->write_bool("veto_available", voting_descriptions->veto_option_available);
    packet->pop_structure("voting-descriptions", NONE);
}

void matchmaking_voting_description_encode_function(
    c_bitstream * packet,
    s_network_session_parameter_matchmaking_voting_description const * description)
{
    packet->push_structure("voting-description", NONE, 0);
    packet->write_flags("flags", description->flags);
    packet->write_integer("game-set-entry-index", description->game_set_entry_index, 8);
    packet->write_raw_data("map", &description->map_id, 32);
    matchmaking_voting_description_file_encode_function(packet, &description->game_variant);
    matchmaking_voting_description_file_encode_function(packet, &description->map_variant);
    if (description->flags.test(_matchmaking_voting_description_campaign_difficulty_bit))
    {
        packet->write_index<k_campaign_difficulty_levels_count>("difficulty", description->campaign_difficulty);
    }
    packet->pop_structure("voting-description", NONE);
}

void matchmaking_voting_description_file_encode_function(
    c_bitstream * packet,
    s_network_session_parameter_matchmaking_voting_description_file const * file)
{
    c_static_string<16> display_name;
    display_name.set_wchar(file->display_name.get_string());
    packet->write_string("display_name", display_name.get_string(), display_name.max_length());
}

bool matchmaking_voting_descriptions_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    s_network_session_parameter_matchmaking_voting_descriptions * voting_descriptions = static_cast<s_network_session_parameter_matchmaking_voting_descriptions *>(data);
    packet->push_structure("voting-descriptions", NONE, 0);
    voting_descriptions->round_index = packet->read_valid_index<k_matchmaking_maximum_voting_rounds>("voting_round");
    voting_descriptions->voting_option_count = packet->read_non_zero_count<k_matchmaking_voting_options_per_round>("voting_description_count");
    for (long description_index = 0; description_index < voting_descriptions->voting_option_count; description_index++)
    {
        s_network_session_parameter_matchmaking_voting_description * description = &voting_descriptions->voting_descriptions[description_index];
        matchmaking_voting_description_decode_function(packet, description);
    }
    voting_descriptions->veto_option_available = packet->read_bool("veto_available");
    packet->pop_structure("voting-descriptions", NONE);
    success = success && !packet->error_occurred();
    return success;
}

bool matchmaking_voting_description_decode_function(
    c_bitstream * packet,
    s_network_session_parameter_matchmaking_voting_description * description)
{
    bool success = true;
    packet->push_structure("voting-description", NONE, 0);
    packet->read_flags("flags", &description->flags);
    description->game_set_entry_index = packet->read_integer("game-set-entry-index", 8);
    packet->read_raw_data("map", &description->map_id, 32);
    success = success && matchmaking_voting_description_file_decode_function(packet, &description->game_variant);
    success = success && matchmaking_voting_description_file_decode_function(packet, &description->map_variant);
    if (description->flags.test(_matchmaking_voting_description_campaign_difficulty_bit))
    {
        description->campaign_difficulty = static_cast<e_campaign_difficulty_level>(packet->read_index<k_campaign_difficulty_levels_count>("difficulty"));
    }
    packet->pop_structure("voting-description", NONE);
    success = success && !packet->error_occurred();
    return success;
}

bool matchmaking_voting_description_file_decode_function(
    c_bitstream * packet,
    s_network_session_parameter_matchmaking_voting_description_file * file)
{
    bool success = true;
    c_static_string<16> string;
    packet->read_string("display_name", string.get_buffer(), string.max_length());
    file->display_name.set_char(string.get_string());
    success = success && !packet->error_occurred();
    return success;
}

void matchmaking_game_configuration_encode_function(
    c_bitstream * packet,
    void const * data,
    long data_size)
{
    s_network_session_parameter_matchmaking_game_configuration const * game_configuration = static_cast<s_network_session_parameter_matchmaking_game_configuration const *>(data);
    packet->push_structure("game-configuration", NONE, 0);
    packet->write_flags("flags", game_configuration->flags);
    multiplayer_game_set_replicated_data_encode(packet, &game_configuration->game_configuration);
    packet->pop_structure("game-configuration", NONE);
}

bool matchmaking_game_configuration_decode_function(
    c_bitstream * packet,
    void * data,
    long data_size)
{
    bool success = true;
    s_network_session_parameter_matchmaking_game_configuration * game_configuration = static_cast<s_network_session_parameter_matchmaking_game_configuration *>(data);
    packet->push_structure("game-configuration", NONE, 0);
    packet->read_flags("flags", &game_configuration->flags);
    success = multiplayer_game_set_replicated_data_decode(packet, &game_configuration->game_configuration);
    packet->pop_structure("game-configuration", NONE);
    success = success && !packet->error_occurred();
    return success;
}

/* ---------- private code */
