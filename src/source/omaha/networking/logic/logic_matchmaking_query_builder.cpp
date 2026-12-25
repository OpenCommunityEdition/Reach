#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\logic_matchmaking_query_builder.cpp"

/* ---------- headers */

#include "omaha\networking\logic\logic_matchmaking_query_builder.h"

#include <string.h>

#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\networking\logic\logic_matchmaking_configuration.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void build_query_best(t_session_search_query_builder_flags query_flags, long search_stage_query_index, s_matchmaking_session_properties const * session_properties, s_matchmaking_session_search_query * query_out, bool * final_query_out);
void build_query_acceptible(t_session_search_query_builder_flags query_flags, long search_stage_query_index, s_matchmaking_session_properties const * session_properties, s_matchmaking_session_search_query * query_out, bool * final_query_out);
void build_static_query_parameters(t_session_search_query_builder_flags query_flags, e_hopper_query_type hopper_query_type, e_hopper_query_type skill_hopper_query_type, bool team_matching, e_matchmaking_search_stage search_stage, long search_stage_query_index, s_matchmaking_session_properties const * session_properties, s_matchmaking_session_search_query * query_out);
void build_expanding_query_parameters(t_session_search_query_builder_flags query_flags, e_hopper_query_type hopper_query_type, e_hopper_query_type skill_hopper_query_type, s_matchmaking_session_properties const * session_properties, long search_stage_query_index, s_matchmaking_session_search_query * query_out, bool * final_query_out);
void build_online_query_from_query(s_matchmaking_session_search_query const * query, e_online_context_value game_mode, e_online_context_value game_type, s_online_session_search_parameters * online_query_out);

/* ---------- globals */

static e_online_property_id const k_hopper_query_weight_property_ids[k_hopper_query_weight_count] =
{
    _online_property_id_weighted_average_party_mu,
    _online_property_id_weighted_min_party_skill,
    _online_property_id_weighted_max_party_skill,
    _online_property_id_weighted_average_party_skill,
    _online_property_id_weighted_social_motivation,
    _online_property_id_weighted_social_tone,
    _online_property_id_weighted_social_chattiness,
    _online_property_id_weighted_social_teamwork,
    _online_property_id_weighted_locality_x,
    _online_property_id_weighted_locality_y,
    _online_property_id_weighted_locality_z,
    _online_property_id_weighted_language,
    _online_property_id_weighted_average_experience,
    _online_property_id_weighted_dlc_1,
    _online_property_id_weighted_dlc_2,
    _online_property_id_weighted_dlc_3,
    _online_property_id_weighted_has_guests,
};

/* ---------- public code */

void network_build_session_search_query(
    t_session_search_query_builder_flags query_flags,
    s_matchmaking_search_party_preferences const * search_preferences,
    e_online_context_value game_mode,
    e_online_context_value game_type,
    s_matchmaking_session_properties const * session_properties,
    s_matchmaking_session_search_query * query_out,
    s_online_session_search_parameters * online_query_out,
    bool * final_query_out)
{
    bool final_query = false;
    memset(query_out, 0, sizeof(s_matchmaking_session_search_query));
    switch (search_preferences->search_stage)
    {
    case _matchmaking_search_stage_best:
        build_query_best(query_flags, search_preferences->search_stage_query_index, session_properties, query_out, &final_query);
        break;
    case _matchmaking_search_stage_acceptible:
        build_query_acceptible(query_flags, search_preferences->search_stage_query_index, session_properties, query_out, &final_query);
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(106, "unreachable");
        break;
    }
    assert_tag_debug_untracked_jul_11_2011(110, query_out->average_mu_min <= query_out->average_mu_max);
    assert_tag_debug_untracked_jul_11_2011(111, query_out->min_average_skill_level <= query_out->max_average_skill_level);
    assert_tag_debug_untracked_jul_11_2011(112, query_out->min_skill_level <= query_out->max_skill_level);
    build_online_query_from_query(query_out, game_mode, game_type, online_query_out);
    *final_query_out = final_query;
}

void network_build_session_search_parameters_from_session_properties(
    t_session_search_query_builder_flags query_flags,
    char const * description,
    s_matchmaking_session_properties const * session_properties,
    s_matchmaking_search_party_preferences const * search_preferences,
    e_online_context_value game_mode,
    e_online_context_value game_type,
    s_online_session_search_parameters * online_query_out)
{
    s_matchmaking_session_search_query search_query;
    bool is_final_query = false;
    network_build_session_search_query(query_flags, search_preferences, game_mode, game_type, session_properties, &search_query, online_query_out, &is_final_query);
    c_matchmaking_seeker::dump_session_query(description, search_preferences->search_stage_query_index, -1, &search_query);
}

void network_build_session_search_parameters_from_session_properties_simple(
    s_matchmaking_session_properties const * session_properties,
    s_matchmaking_search_party_preferences const * search_preferences,
    s_online_session_search_parameters * online_query_out)
{
    e_online_context_value mode = _online_context_value_default;
    e_online_context_value type = _online_context_value_default;
    t_session_search_query_builder_flags query_flags;
    memset(online_query_out, 0, sizeof(s_online_session_search_parameters));
    c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
    assert_tag_debug_untracked_jul_11_2011(169, hopper_configuration!=NULL);
    assert_tag_debug_untracked_jul_11_2011(170, session_properties->hopper_identifier == hopper_configuration->get_hopper_identifier());
    mode = online_constant_get_game_mode_by_xlast_index(hopper_configuration->get_xlast_index());
    type = online_constant_get_game_type(hopper_configuration->is_ranked());
    query_flags.set(_session_search_query_builder_synchronous_networking_bit, hopper_configuration->get_games_use_syncronous_networking());
    network_build_session_search_parameters_from_session_properties(query_flags, NULL, session_properties, search_preferences, mode, type, online_query_out);
}

/* ---------- private code */

void build_static_query_parameters(
    t_session_search_query_builder_flags query_flags,
    e_hopper_query_type hopper_query_type,
    e_hopper_query_type skill_hopper_query_type,
    bool team_matching,
    e_matchmaking_search_stage search_stage,
    long search_stage_query_index,
    s_matchmaking_session_properties const * session_properties,
    s_matchmaking_session_search_query * query_out)
{
    s_hopper_query_configuration const * hopper_query_configuration = &multiplayer_game_hoppers_get_current_hopper_configuration()->queries[hopper_query_type];
    s_hopper_query_configuration const * skill_query_configuration = &multiplayer_game_hoppers_get_current_hopper_configuration()->queries[skill_hopper_query_type];

    query_out->stage = search_stage;
    query_out->stage_round = search_stage_query_index;
    query_out->search_preference = session_properties->search_preference;
    if (!hopper_query_configuration->language_preference_allowed)
    {
        query_out->search_preference.set(_matchmaking_preference_flag_2, false);
    }
    query_out->hopper_identifier = session_properties->hopper_identifier;
    query_out->party_sizes = session_properties->party_sizes;
    query_out->query_flags.set(_matchmaking_session_search_query_big_party_bit, session_properties->flags.test(_network_session_matchmaking_composition_big_party_bit));
    query_out->query_flags.set(_matchmaking_session_search_query_team_matching_bit, team_matching);
    query_out->nat_type = online_get_maximum_compatible_nat_type(session_properties->most_restrictive_nat_type);

    {
        s_hopper_query_configuration const * skill_range_configuration = session_properties->search_preference.test(_matchmaking_preference_flag_0) ? skill_query_configuration : hopper_query_configuration;
        network_matchmaking_build_allowed_skill_range(session_properties, skill_range_configuration->desired_skill_range, &query_out->min_skill_level, &query_out->max_skill_level);
    }

    if (session_properties->search_preference.test(_matchmaking_preference_flag_0))
    {
        long min_to_verify = 0;
        long max_to_verify = 0;
        network_matchmaking_get_skill_bounds_for_prefer_skill(session_properties, &min_to_verify, &max_to_verify);
        assert_tag_debug_untracked_jul_11_2011(253, min_to_verify == query_out->min_skill_level);
        assert_tag_debug_untracked_jul_11_2011(254, max_to_verify == query_out->max_skill_level);
    }

    query_out->query_flags.set(_matchmaking_session_search_query_average_skill_excluded_bit, !hopper_query_configuration->average_skill_restricted);
    if (hopper_query_configuration->average_skill_restricted)
    {
        long average_skill_range = hopper_query_configuration->average_skill_range;
        query_out->min_average_skill_level = PIN(session_properties->average_skill_level - average_skill_range, 1, 50);
        query_out->max_average_skill_level = PIN(session_properties->average_skill_level + average_skill_range, 1, 50);
        assert_tag_debug_untracked_jul_11_2011(274, query_out->min_average_skill_level <= query_out->max_average_skill_level);
    }

    query_out->query_flags.set(_matchmaking_session_search_query_average_mu_excluded_bit, !hopper_query_configuration->average_mu_restricted);
    if (hopper_query_configuration->average_mu_restricted)
    {
        float average_mu_range = hopper_query_configuration->average_mu_range;
        query_out->average_mu_min = PIN(session_properties->average_mu - average_mu_range, k_online_minimum_mu, k_online_maximum_mu);
        query_out->average_mu_max = PIN(session_properties->average_mu + average_mu_range, k_online_minimum_mu, k_online_maximum_mu);
        assert_tag_debug_untracked_jul_11_2011(287, query_out->average_mu_min <= query_out->average_mu_max);
    }

    {
        bool restrict_language = false;
        if (hopper_query_configuration->language_restricted)
        {
            restrict_language = true;
        }
        else if (query_out->search_preference.test(_matchmaking_preference_flag_2))
        {
            assert_tag_debug_untracked_jul_11_2011(300, hopper_query_configuration->language_preference_allowed);
            restrict_language = true;
        }
        query_out->query_flags.set(_matchmaking_session_search_query_language_excluded_bit, !restrict_language);
        if (restrict_language)
        {
            query_out->language = session_properties->language;
        }
    }

    query_out->query_flags.set(_matchmaking_session_search_query_locality_excluded_bit, !hopper_query_configuration->locality_restricted);
    if (hopper_query_configuration->locality_restricted)
    {
        float x_offset = hopper_query_configuration->locality_range_x;
        query_out->min_locality.locality_x = session_properties->locality.locality_x - x_offset;
        query_out->max_locality.locality_x = session_properties->locality.locality_x + x_offset;
        float y_offset = hopper_query_configuration->locality_range_y;
        query_out->min_locality.locality_y = session_properties->locality.locality_y - y_offset;
        query_out->max_locality.locality_y = session_properties->locality.locality_y + y_offset;
        float z_offset = hopper_query_configuration->locality_range_z;
        query_out->min_locality.locality_z = session_properties->locality.locality_z - z_offset;
        query_out->max_locality.locality_z = session_properties->locality.locality_z + z_offset;
        machine_locality_sanitize(&query_out->min_locality);
        machine_locality_sanitize(&query_out->max_locality);
    }

    {
        s_matchmaking_session_weighted_properties session_weighted_properties;
        network_session_matchmaking_composition_build_weighted_properties_normalized_values(session_properties, &session_weighted_properties);

        {
            s_hopper_query_configuration const * skill_weight_configuration = session_properties->search_preference.test(_matchmaking_preference_flag_0) ? skill_query_configuration : hopper_query_configuration;
            if (skill_weight_configuration->weights[_hopper_query_weight_average_party_mu] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(363, session_weighted_properties.properties[_hopper_query_weight_average_party_mu].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_average_party_mu].value = session_weighted_properties.properties[_hopper_query_weight_average_party_mu].value;
                query_out->weighted_properties.properties[_hopper_query_weight_average_party_mu].weight = skill_weight_configuration->weights[_hopper_query_weight_average_party_mu];
                query_out->weighted_properties.properties[_hopper_query_weight_average_party_mu].valid = true;
            }

            if (skill_weight_configuration->weights[_hopper_query_weight_min_party_skill] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(375, session_weighted_properties.properties[_hopper_query_weight_min_party_skill].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_min_party_skill].value = session_weighted_properties.properties[_hopper_query_weight_min_party_skill].value;
                query_out->weighted_properties.properties[_hopper_query_weight_min_party_skill].weight = skill_weight_configuration->weights[_hopper_query_weight_min_party_skill];
                query_out->weighted_properties.properties[_hopper_query_weight_min_party_skill].valid = true;
            }

            if (skill_weight_configuration->weights[_hopper_query_weight_max_party_skill] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(387, session_weighted_properties.properties[_hopper_query_weight_max_party_skill].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_max_party_skill].value = session_weighted_properties.properties[_hopper_query_weight_max_party_skill].value;
                query_out->weighted_properties.properties[_hopper_query_weight_max_party_skill].weight = skill_weight_configuration->weights[_hopper_query_weight_max_party_skill];
                query_out->weighted_properties.properties[_hopper_query_weight_max_party_skill].valid = true;
            }

            if (skill_weight_configuration->weights[_hopper_query_weight_average_party_skill] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(399, session_weighted_properties.properties[_hopper_query_weight_average_party_skill].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_average_party_skill].value = session_weighted_properties.properties[_hopper_query_weight_average_party_skill].value;
                query_out->weighted_properties.properties[_hopper_query_weight_average_party_skill].weight = skill_weight_configuration->weights[_hopper_query_weight_average_party_skill];
                query_out->weighted_properties.properties[_hopper_query_weight_average_party_skill].valid = true;
            }
        }

        {
            s_hopper_query_configuration const * locality_weight_configuration = hopper_query_configuration;
            if (locality_weight_configuration->weights[_hopper_query_weight_locality_x] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(416, session_weighted_properties.properties[_hopper_query_weight_locality_x].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_locality_x].value = session_weighted_properties.properties[_hopper_query_weight_locality_x].value;
                query_out->weighted_properties.properties[_hopper_query_weight_locality_x].weight = locality_weight_configuration->weights[_hopper_query_weight_locality_x];
                query_out->weighted_properties.properties[_hopper_query_weight_locality_x].valid = true;
            }

            if (locality_weight_configuration->weights[_hopper_query_weight_locality_y] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(428, session_weighted_properties.properties[_hopper_query_weight_locality_y].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_locality_y].value = session_weighted_properties.properties[_hopper_query_weight_locality_y].value;
                query_out->weighted_properties.properties[_hopper_query_weight_locality_y].weight = locality_weight_configuration->weights[_hopper_query_weight_locality_y];
                query_out->weighted_properties.properties[_hopper_query_weight_locality_y].valid = true;
            }

            if (locality_weight_configuration->weights[_hopper_query_weight_locality_z] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(440, session_weighted_properties.properties[_hopper_query_weight_locality_z].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_locality_z].value = session_weighted_properties.properties[_hopper_query_weight_locality_z].value;
                query_out->weighted_properties.properties[_hopper_query_weight_locality_z].weight = locality_weight_configuration->weights[_hopper_query_weight_locality_z];
                query_out->weighted_properties.properties[_hopper_query_weight_locality_z].valid = true;
            }
        }

        {
            s_hopper_query_configuration const * dlc_weight_configuration = hopper_query_configuration;
            if (dlc_weight_configuration->weights[_hopper_query_weight_dlc_1] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(457, session_weighted_properties.properties[_hopper_query_weight_dlc_1].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_dlc_1].value = session_weighted_properties.properties[_hopper_query_weight_dlc_1].value;
                query_out->weighted_properties.properties[_hopper_query_weight_dlc_1].weight = dlc_weight_configuration->weights[_hopper_query_weight_dlc_1];
                query_out->weighted_properties.properties[_hopper_query_weight_dlc_1].valid = true;
            }

            if (dlc_weight_configuration->weights[_hopper_query_weight_dlc_2] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(469, session_weighted_properties.properties[_hopper_query_weight_dlc_2].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_dlc_2].value = session_weighted_properties.properties[_hopper_query_weight_dlc_2].value;
                query_out->weighted_properties.properties[_hopper_query_weight_dlc_2].weight = dlc_weight_configuration->weights[_hopper_query_weight_dlc_2];
                query_out->weighted_properties.properties[_hopper_query_weight_dlc_2].valid = true;
            }

            if (dlc_weight_configuration->weights[_hopper_query_weight_dlc_3] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(481, session_weighted_properties.properties[_hopper_query_weight_dlc_3].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_dlc_3].value = session_weighted_properties.properties[_hopper_query_weight_dlc_3].value;
                query_out->weighted_properties.properties[_hopper_query_weight_dlc_3].weight = dlc_weight_configuration->weights[_hopper_query_weight_dlc_3];
                query_out->weighted_properties.properties[_hopper_query_weight_dlc_3].valid = true;
            }
        }

        {
            s_hopper_query_configuration const * social_weight_configuration = hopper_query_configuration;
            if (social_weight_configuration->weights[_hopper_query_weight_social_motivation] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(498, session_weighted_properties.properties[_hopper_query_weight_social_motivation].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_social_motivation].value = session_weighted_properties.properties[_hopper_query_weight_social_motivation].value;
                query_out->weighted_properties.properties[_hopper_query_weight_social_motivation].weight = social_weight_configuration->weights[_hopper_query_weight_social_motivation];
                query_out->weighted_properties.properties[_hopper_query_weight_social_motivation].valid = true;
            }

            if (social_weight_configuration->weights[_hopper_query_weight_social_tone] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(510, session_weighted_properties.properties[_hopper_query_weight_social_tone].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_social_tone].value = session_weighted_properties.properties[_hopper_query_weight_social_tone].value;
                query_out->weighted_properties.properties[_hopper_query_weight_social_tone].weight = social_weight_configuration->weights[_hopper_query_weight_social_tone];
                query_out->weighted_properties.properties[_hopper_query_weight_social_tone].valid = true;
            }

            if (social_weight_configuration->weights[_hopper_query_weight_social_chattiness] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(522, session_weighted_properties.properties[_hopper_query_weight_social_chattiness].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_social_chattiness].value = session_weighted_properties.properties[_hopper_query_weight_social_chattiness].value;
                query_out->weighted_properties.properties[_hopper_query_weight_social_chattiness].weight = social_weight_configuration->weights[_hopper_query_weight_social_chattiness];
                query_out->weighted_properties.properties[_hopper_query_weight_social_chattiness].valid = true;
            }

            if (social_weight_configuration->weights[_hopper_query_weight_social_teamwork] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(534, session_weighted_properties.properties[_hopper_query_weight_social_teamwork].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_social_teamwork].value = session_weighted_properties.properties[_hopper_query_weight_social_teamwork].value;
                query_out->weighted_properties.properties[_hopper_query_weight_social_teamwork].weight = social_weight_configuration->weights[_hopper_query_weight_social_teamwork];
                query_out->weighted_properties.properties[_hopper_query_weight_social_teamwork].valid = true;
            }
        }

        {
            s_hopper_query_configuration const * grade_weight_configuration = hopper_query_configuration;
            if (grade_weight_configuration->weights[_hopper_query_weight_average_grade] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(551, session_weighted_properties.properties[_hopper_query_weight_average_grade].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_average_grade].value = session_weighted_properties.properties[_hopper_query_weight_average_grade].value;
                query_out->weighted_properties.properties[_hopper_query_weight_average_grade].weight = grade_weight_configuration->weights[_hopper_query_weight_average_grade];
                query_out->weighted_properties.properties[_hopper_query_weight_average_grade].valid = true;
            }
        }

        {
            s_hopper_query_configuration const * language_weight_configuration = hopper_query_configuration;
            if (language_weight_configuration->weights[_hopper_query_weight_language] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(568, session_weighted_properties.properties[_hopper_query_weight_language].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_language].value = session_weighted_properties.properties[_hopper_query_weight_language].value;
                query_out->weighted_properties.properties[_hopper_query_weight_language].weight = language_weight_configuration->weights[_hopper_query_weight_language];
                query_out->weighted_properties.properties[_hopper_query_weight_language].valid = true;
            }
        }

        {
            s_hopper_query_configuration const * guest_weight_configuration = hopper_query_configuration;
            if (guest_weight_configuration->weights[_hopper_query_weight_has_guests] > 0.0f)
            {
                assert_tag_debug_untracked_jul_11_2011(585, session_weighted_properties.properties[_hopper_query_weight_has_guests].valid);
                query_out->weighted_properties.properties[_hopper_query_weight_has_guests].value = session_weighted_properties.properties[_hopper_query_weight_has_guests].value;
                query_out->weighted_properties.properties[_hopper_query_weight_has_guests].weight = guest_weight_configuration->weights[_hopper_query_weight_has_guests];
                query_out->weighted_properties.properties[_hopper_query_weight_has_guests].valid = true;
            }
        }
    }
}

void build_expanding_query_parameters(
    t_session_search_query_builder_flags query_flags,
    e_hopper_query_type hopper_query_type,
    e_hopper_query_type skill_hopper_query_type,
    s_matchmaking_session_properties const * session_properties,
    long search_stage_query_index,
    s_matchmaking_session_search_query * query_out,
    bool * final_query_out)
{
    bool final_query = false;
    s_hopper_query_configuration const * hopper_query_configuration = &multiplayer_game_hoppers_get_current_hopper_configuration()->queries[hopper_query_type];
    long connection_threshold_ms = 0;
    if (session_properties->search_preference.test(_matchmaking_preference_flag_1))
    {
        network_matchmaking_get_latency_for_prefer_good_connection(session_properties, &connection_threshold_ms);
        final_query = true;
    }
    else
    {
        connection_threshold_ms = hopper_query_configuration->initial_latency_threshold_ms + search_stage_query_index * hopper_query_configuration->latency_threshold_increment_ms;
        assert_tag_debug_untracked_jul_11_2011(633, search_stage_query_index <= hopper_query_configuration->latency_threshold_increment_queries);
        if (search_stage_query_index == hopper_query_configuration->latency_threshold_increment_queries)
        {
            if (hopper_query_configuration->final_query_ignores_latency)
            {
                query_out->query_flags.set(_matchmaking_session_search_query_connection_threshold_excluded_bit, true);
            }
            final_query = true;
        }
    }
    if (query_flags.test(_session_search_query_builder_synchronous_networking_bit))
    {
        connection_threshold_ms = CEILING(connection_threshold_ms, get_network_configuration().sub_050C_group.sub_052C.m_u32_0538);
        query_out->query_flags.set(_matchmaking_session_search_query_connection_threshold_excluded_bit, false);
    }
    query_out->connection_threshold_ms = connection_threshold_ms;
    *final_query_out = final_query;
}

void build_query_best(
    t_session_search_query_builder_flags query_flags,
    long search_stage_query_index,
    s_matchmaking_session_properties const * session_properties,
    s_matchmaking_session_search_query * query_out,
    bool * final_query_out)
{
    bool team_matching = session_properties->flags.test(_network_session_matchmaking_composition_team_matching_bit);
    e_hopper_query_type hopper_query_type = team_matching ? _hopper_query_type_team_best : _hopper_query_type_individual_best;
    e_hopper_query_type skill_hopper_query_type = hopper_query_type;
    assert_tag_debug_untracked_jul_11_2011(674, search_stage_query_index >= 0);
    build_static_query_parameters(query_flags, hopper_query_type, skill_hopper_query_type, team_matching, _matchmaking_search_stage_best, search_stage_query_index, session_properties, query_out);
    build_expanding_query_parameters(query_flags, hopper_query_type, skill_hopper_query_type, session_properties, search_stage_query_index, query_out, final_query_out);
}

void build_query_acceptible(
    t_session_search_query_builder_flags query_flags,
    long search_stage_query_index,
    s_matchmaking_session_properties const * session_properties,
    s_matchmaking_session_search_query * query_out,
    bool * final_query_out)
{
    bool team_matching = session_properties->flags.test(_network_session_matchmaking_composition_team_matching_bit);
    e_hopper_query_type hopper_query_type = team_matching ? _hopper_query_type_team_acceptible : _hopper_query_type_individual_acceptible;
    e_hopper_query_type skill_hopper_query_type = team_matching ? _hopper_query_type_team_best : _hopper_query_type_individual_best;
    assert_tag_debug_untracked_jul_11_2011(709, search_stage_query_index >= 0);
    build_static_query_parameters(query_flags, hopper_query_type, skill_hopper_query_type, team_matching, _matchmaking_search_stage_acceptible, search_stage_query_index, session_properties, query_out);
    build_expanding_query_parameters(query_flags, hopper_query_type, skill_hopper_query_type, session_properties, search_stage_query_index, query_out, final_query_out);
}

void build_online_query_from_query(
    s_matchmaking_session_search_query const * query,
    e_online_context_value game_mode,
    e_online_context_value game_type,
    s_online_session_search_parameters * online_query_out)
{
    unsigned short advertised_hopper_identifier = query->hopper_identifier;
    memset(online_query_out, 0, sizeof(s_online_session_search_parameters));
    if (network_globals.m_matchmaking_hopper_id_adjustment != 0)
    {
        advertised_hopper_identifier |= (version_get_build_number() << 16) | network_globals.m_matchmaking_hopper_id_adjustment;
    }
    online_query_out->controller_index = user_interface_controller_get_first_xbox_live_signed_in_non_guest();
    if (online_query_out->controller_index == k_no_controller)
    {
        generate_event(_event_error, "networking:logic:query_builder: could not get signed in non-guest controller for search, defaulting to 0");
        online_query_out->controller_index = _controller_0;
    }
    online_query_out->query = _online_session_search_query_id_playlist;
    online_query_out->context_count = 0;
    online_query_out->contexts[online_query_out->context_count].id = _online_context_id_game_type;
    online_query_out->contexts[online_query_out->context_count].value = game_type;
    online_query_out->context_count++;
    online_query_out->contexts[online_query_out->context_count].id = _online_context_id_game_mode;
    online_query_out->contexts[online_query_out->context_count].value = game_mode;
    online_query_out->context_count++;

    {
        s_static_array<s_online_property, 23> & properties = online_query_out->properties;
        long property_count = 0;

        properties[property_count].id = _online_property_id_hopper_identifier;
        properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_hopper_identifier);
        assert_tag_debug_untracked_jul_11_2011(784, properties[property_count].value.type == _online_data_integer);
        properties[property_count].value.data_as_long = advertised_hopper_identifier;
        property_count++;

        properties[property_count].id = _online_property_id_min_skill_level;
        properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_min_skill_level);
        assert_tag_debug_untracked_jul_11_2011(791, properties[property_count].value.type == _online_data_integer);
        properties[property_count].value.data_as_long = query->min_skill_level;
        property_count++;

        properties[property_count].id = _online_property_id_max_skill_level;
        properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_max_skill_level);
        assert_tag_debug_untracked_jul_11_2011(798, properties[property_count].value.type == _online_data_integer);
        properties[property_count].value.data_as_long = query->max_skill_level;
        property_count++;

        properties[property_count].id = _online_property_id_mixed_skill_override;
        properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_mixed_skill_override);
        assert_tag_debug_untracked_jul_11_2011(805, properties[property_count].value.type == _online_data_integer);
        properties[property_count].value.data_as_long = query->query_flags.test(_matchmaking_session_search_query_big_party_bit) != false;
        property_count++;

        properties[property_count].id = _online_property_id_team_matching;
        properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_team_matching);
        assert_tag_debug_untracked_jul_11_2011(812, properties[property_count].value.type == _online_data_integer);
        properties[property_count].value.data_as_long = query->query_flags.test(_matchmaking_session_search_query_team_matching_bit) != false;
        property_count++;

        properties[property_count].id = _online_property_id_nat_type;
        properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_nat_type);
        assert_tag_debug_untracked_jul_11_2011(818, properties[property_count].value.type == _online_data_integer);
        properties[property_count].value.data_as_long = query->nat_type;
        property_count++;

        long const joinable_party_size_count = _online_property_id_joinable_party_size_15 - _online_property_id_joinable_party_size_1 + 1;
        for (long party_size_index = 0; party_size_index < joinable_party_size_count; party_size_index++)
        {
            if (query->party_sizes[party_size_index] > 0)
            {
                e_online_property_id party_property = static_cast<e_online_property_id>(_online_property_id_joinable_party_size_1 + party_size_index);
                assert_tag_debug_untracked_jul_11_2011(832, IN_RANGE_INCLUSIVE(party_property, _online_property_id_joinable_party_size_1, _online_property_id_joinable_party_size_15));

                properties[property_count].id = party_property;
                properties[property_count].value.type = online_constant_get_property_data_type(party_property);
                assert_tag_debug_untracked_jul_11_2011(836, properties[property_count].value.type == _online_data_integer);
                properties[property_count].value.data_as_long = query->party_sizes[party_size_index];
                property_count++;
            }
        }

        if (!query->query_flags.test(_matchmaking_session_search_query_language_excluded_bit))
        {
            properties[property_count].id = _online_property_id_language_override;
            properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_language_override);
            assert_tag_debug_untracked_jul_11_2011(848, properties[property_count].value.type == _online_data_integer);
            properties[property_count].value.data_as_long = query->language;
            property_count++;
        }

        if (!query->query_flags.test(_matchmaking_session_search_query_average_skill_excluded_bit))
        {
            properties[property_count].id = _online_property_id_min_average_skill_level;
            properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_min_average_skill_level);
            assert_tag_debug_untracked_jul_11_2011(858, properties[property_count].value.type == _online_data_integer);
            properties[property_count].value.data_as_long = query->min_average_skill_level;
            property_count++;

            properties[property_count].id = _online_property_id_max_average_skill_level;
            properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_max_average_skill_level);
            assert_tag_debug_untracked_jul_11_2011(865, properties[property_count].value.type == _online_data_integer);
            properties[property_count].value.data_as_long = query->max_average_skill_level;
            property_count++;
        }

        if (!query->query_flags.test(_matchmaking_session_search_query_average_mu_excluded_bit))
        {
            properties[property_count].id = _online_property_id_min_average_mu;
            properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_min_average_mu);
            assert_tag_debug_untracked_jul_11_2011(875, properties[property_count].value.type == _online_data_float);
            properties[property_count].value.data_as_float = query->average_mu_min;
            property_count++;

            properties[property_count].id = _online_property_id_max_average_mu;
            properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_max_average_mu);
            assert_tag_debug_untracked_jul_11_2011(882, properties[property_count].value.type == _online_data_float);
            properties[property_count].value.data_as_float = query->average_mu_max;
            property_count++;
        }

        if (!query->query_flags.test(_matchmaking_session_search_query_locality_excluded_bit))
        {
            properties[property_count].id = _online_property_id_min_locality_x;
            properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_min_locality_x);
            assert_tag_debug_untracked_jul_11_2011(892, properties[property_count].value.type == _online_data_float);
            properties[property_count].value.data_as_float = query->min_locality.locality_x;
            property_count++;

            properties[property_count].id = _online_property_id_min_locality_y;
            properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_min_locality_y);
            assert_tag_debug_untracked_jul_11_2011(899, properties[property_count].value.type == _online_data_float);
            properties[property_count].value.data_as_float = query->min_locality.locality_y;
            property_count++;

            properties[property_count].id = _online_property_id_min_locality_z;
            properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_min_locality_z);
            assert_tag_debug_untracked_jul_11_2011(906, properties[property_count].value.type == _online_data_float);
            properties[property_count].value.data_as_float = query->min_locality.locality_z;
            property_count++;

            properties[property_count].id = _online_property_id_max_locality_x;
            properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_max_locality_x);
            assert_tag_debug_untracked_jul_11_2011(913, properties[property_count].value.type == _online_data_float);
            properties[property_count].value.data_as_float = query->max_locality.locality_x;
            property_count++;

            properties[property_count].id = _online_property_id_max_locality_y;
            properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_max_locality_y);
            assert_tag_debug_untracked_jul_11_2011(920, properties[property_count].value.type == _online_data_float);
            properties[property_count].value.data_as_float = query->max_locality.locality_y;
            property_count++;

            properties[property_count].id = _online_property_id_max_locality_z;
            properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_max_locality_z);
            assert_tag_debug_untracked_jul_11_2011(927, properties[property_count].value.type == _online_data_float);
            properties[property_count].value.data_as_float = query->max_locality.locality_z;
            property_count++;
        }

        if (query->search_preference.test(_matchmaking_preference_flag_0))
        {
            properties[property_count].id = _online_property_id_pref_skill;
            properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_pref_skill);
            assert_tag_debug_untracked_jul_11_2011(939, properties[property_count].value.type == _online_data_integer);
            properties[property_count].value.data_as_long = 1;
            property_count++;
        }

        if (query->search_preference.test(_matchmaking_preference_flag_1))
        {
            properties[property_count].id = _online_property_id_pref_good_connection;
            properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_pref_good_connection);
            assert_tag_debug_untracked_jul_11_2011(949, properties[property_count].value.type == _online_data_integer);
            properties[property_count].value.data_as_long = 1;
            property_count++;
        }

        if (query->search_preference.test(_matchmaking_preference_flag_2))
        {
            properties[property_count].id = _online_property_id_pref_language;
            properties[property_count].value.type = online_constant_get_property_data_type(_online_property_id_pref_language);
            assert_tag_debug_untracked_jul_11_2011(959, properties[property_count].value.type == _online_data_integer);
            properties[property_count].value.data_as_long = 1;
            property_count++;
        }

        online_query_out->property_count = property_count;
    }

    {
        float weight_sum = 0.0f;
        for (long weight_index = 0; weight_index < NUMBEROF(k_hopper_query_weight_property_ids); weight_index++)
        {
            if (query->weighted_properties.properties[weight_index].valid)
            {
                s_online_weighted_property * current_weighted_property = &online_query_out->weighted_properties[online_query_out->weighted_property_count];
                current_weighted_property->property.id = k_hopper_query_weight_property_ids[weight_index];
                current_weighted_property->property.value.type = online_constant_get_property_data_type(k_hopper_query_weight_property_ids[weight_index]);
                assert_tag_debug_untracked_jul_11_2011(980, current_weighted_property->property.value.type == _online_data_float);
                current_weighted_property->property.value.data_as_float = query->weighted_properties.properties[weight_index].value;
                current_weighted_property->weight = query->weighted_properties.properties[weight_index].weight;
                weight_sum += current_weighted_property->weight;
                online_query_out->weighted_property_count++;
            }
        }

        if (online_query_out->weighted_property_count > 0 && weight_sum != 1.0f)
        {
            assert_tag_debug_untracked_jul_11_2011(993, weight_sum > 0.0f);
            generate_event(_event_message, "networking:logic:query_builder: weighted properties don't sum to 1, fixing up");
            for (long property_index = 0; property_index < online_query_out->weighted_property_count; property_index++)
            {
                online_query_out->weighted_properties[property_index].weight /= weight_sum;
            }
        }
    }
}
