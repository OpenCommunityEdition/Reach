#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\logic_matchmaking_session_rating.cpp"

/* ---------- headers */

#include "omaha\networking\logic\logic_matchmaking_session_rating.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\logic\logic_matchmaking_composition.h"
#include "omaha\networking\logic\logic_matchmaking_configuration.h"
#include "omaha\networking\logic\logic_matchmaking_query_builder.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\online\online_session_search_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <math.h>
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

float network_session_matchmaking_get_session_rating(char const * searcher_name, s_matchmaking_session_properties const * searcher_properties, s_matchmaking_search_party_preferences const * search_preferences, char const * searchee_name, s_matchmaking_session_properties const * searchee_properties)
{
    s_online_session_search_parameters searcher_online_query;
    s_online_session_search_parameters searchee_online_query;
    e_online_context_value xlast_game_mode_context_value = _online_context_value_default;
    e_online_context_value xlast_game_type_context_value = _online_context_value_default;
    t_session_search_query_builder_flags query_flags;

    memset(&searcher_online_query, 0, sizeof(searcher_online_query));
    memset(&searchee_online_query, 0, sizeof(searchee_online_query));

    c_hopper_configuration const * hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
    assert_tag_debug_untracked_jul_11_2011(144, hopper_configuration!=NULL);
    assert_tag_debug_untracked_jul_11_2011(145, searcher_properties->hopper_identifier == hopper_configuration->get_hopper_identifier());

    xlast_game_mode_context_value = online_constant_get_game_mode_by_xlast_index(hopper_configuration->get_xlast_index());
    xlast_game_type_context_value = online_constant_get_game_type(hopper_configuration->is_ranked());
    query_flags.set(_session_search_query_builder_synchronous_networking_bit, hopper_configuration->get_games_use_syncronous_networking());

    network_build_session_search_parameters_from_session_properties(
        query_flags,
        searcher_name,
        searcher_properties,
        search_preferences,
        xlast_game_mode_context_value,
        xlast_game_type_context_value,
        &searcher_online_query);
    network_build_session_search_parameters_from_session_properties(
        query_flags,
        searchee_name,
        searchee_properties,
        search_preferences,
        xlast_game_mode_context_value,
        xlast_game_type_context_value,
        &searchee_online_query);

    return network_session_matchmaking_get_session_rating_internal(
        searcher_online_query.weighted_property_count,
        &searcher_online_query.weighted_properties,
        searchee_online_query.weighted_property_count,
        &searchee_online_query.weighted_properties);
}

float network_session_matchmaking_get_session_rating_internal(long my_weighted_property_count, s_static_array<s_online_weighted_property, 17> const * my_weighted_properties, long their_weighted_property_count, s_static_array<s_online_weighted_property, 17> const * their_weighted_properties)
{
    float session_rating = 0.0f;

    assert_tag_debug_untracked_jul_11_2011(61, my_weighted_property_count == their_weighted_property_count);

    double weighted_property_sum = 0.0;
    for (long property_index = 0; property_index < my_weighted_property_count; property_index++)
    {
        s_online_weighted_property const * search_parameter_property = &(*my_weighted_properties)[property_index];
        s_online_weighted_property const * search_result_property = &(*their_weighted_properties)[property_index];
        double search_parameter_property_value = search_parameter_property->property.value.data_as_float;
        double search_result_property_value = search_result_property->property.value.data_as_float;

        assert_tag_debug_untracked_jul_11_2011(77, search_parameter_property->property.value.type == _online_data_float);
        assert_tag_debug_untracked_jul_11_2011(78, search_result_property->property.value.type == _online_data_float);
        assert_tag_debug_untracked_jul_11_2011(79, search_parameter_property->property.id == search_result_property->property.id);

        // accumulate the weighted squared distance between the two properties
        {
            double property_distance = 0.0;
            if (network_session_matchmaking_hopper_property_is_boolean(search_result_property->property.id))
            {
                if (search_parameter_property_value != search_result_property_value)
                {
                    property_distance = 1.0;
                }
                else
                {
                    property_distance = 0.0;
                }
            }
            else
            {
                double value_difference = abs(search_parameter_property_value - search_result_property_value);
                property_distance = value_difference * value_difference;
            }

            double weighted_property_distance = property_distance * search_parameter_property->weight;
            weighted_property_sum += weighted_property_distance;
        }
    }

    // pin the accumulated rating into the range of a real
    {
        double pinned_rating = weighted_property_sum;
        assert_tag_debug_untracked_jul_11_2011(114, IN_RANGE_INCLUSIVE(session_rating, k_real_min, k_real_max));
        pinned_rating = real_pin((float)pinned_rating, k_real_min, k_real_max);
        session_rating = (float)pinned_rating;
    }

    return session_rating;
}

/* ---------- private code */

bool network_session_matchmaking_hopper_property_is_boolean(e_online_property_id property)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(35, online_constant_property_id_is_matchmaking_weighted_parameter(property));

    switch (property)
    {
    case _online_property_id_weighted_language:
    case _online_property_id_weighted_dlc_1:
    case _online_property_id_weighted_dlc_2:
    case _online_property_id_weighted_dlc_3:
    case _online_property_id_weighted_has_guests:
        result = true;
        break;
    }

    return result;
}
