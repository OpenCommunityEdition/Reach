/* ---------- headers */

#include "omaha\interface\user_interface_matchmaking.h"

#include <string.h>
#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\main\game_preferences.h"
#include "omaha\main\main_game.h"
#include "omaha\math\random_math.h"
#include "omaha\game\multiplayer_game_hopper.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameters.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_matchmaking.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern wchar_t * ustrnzcpy(wchar_t * s1, wchar_t const * s2, long s1_size);

/* ---------- globals */

long g_network_matchmaking_fake_progress_stage = NONE;
extern long g_fake_precache_percentage;

/* ---------- private variables */

static s_life_cycle_matchmaking_progress g_test_progress;

/* ---------- public code */

void user_interface_matchmaking_abort(void)
{
    network_life_cycle_abort_matchmaking();
}

bool user_interface_matchmaking_get_hopper_description(unsigned short hopper_identifier, wchar_t * const description)
{
    bool result = false;
    utf8 const * description_utf8 = multiplayer_game_hopper_get_description(hopper_identifier);
    if (description_utf8 != 0)
    {
        utf8_string_to_wchar_string(description_utf8, description, 256, 0);
        result = true;
    }
    return result;
}

long user_interface_matchmaking_get_category_ids(short (&category_ids)[16])
{
    long category_count = 0;
    c_network_session * session = 0;
    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.matchmaking_hopper_list.get_allowed())
        {
            s_network_session_matchmaking_hopper_list const * hopper_list = session_parameters->m_parameters.matchmaking_hopper_list.get();
            if (hopper_list != 0)
            {
                for (long category_index = 0; category_index < 16; category_index++)
                {
                    if (hopper_list->visible_category_mask.test(static_cast<unsigned char>(category_index)))
                    {
                        assert_tag_debug_untracked_jul_11_2011(81, VALID_INDEX(category_count, NUMBEROF(category_ids)));
                        category_ids[category_count] = static_cast<short>(category_index);
                        category_count++;
                    }
                }
            }
        }
    }
    return category_count;
}

bool user_interface_matchmaking_get_category_name(short category_identifier, wchar_t * const name)
{
    bool result = false;
    c_network_session * session = 0;
    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.matchmaking_hopper_list.get_allowed())
        {
            s_network_session_matchmaking_hopper_list const * hopper_list = session_parameters->m_parameters.matchmaking_hopper_list.get();
            assert_tag_debug_untracked_jul_11_2011(109, VALID_COUNT(hopper_list->category_count, NUMBEROF(hopper_list->hopper_categories)));
            for (long category_index = 0; category_index < hopper_list->category_count; category_index++)
            {
                if (hopper_list->hopper_categories[category_index].category_identifier == category_identifier)
                {
                    utf8_string_to_wchar_string(hopper_list->hopper_categories[category_index].name, name, 32, 0);
                    result = true;
                    break;
                }
            }
        }
    }
    return result;
}

bool user_interface_matchmaking_get_category_description(short category_identifier, wchar_t * const description)
{
    bool result = false;
    c_network_session * session = 0;
    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.matchmaking_hopper_list.get_allowed())
        {
            s_network_session_matchmaking_hopper_list const * hopper_list = session_parameters->m_parameters.matchmaking_hopper_list.get();
            assert_tag_debug_untracked_jul_11_2011(142, VALID_COUNT(hopper_list->category_count, NUMBEROF(hopper_list->hopper_categories)));
            for (long category_index = 0; category_index < hopper_list->category_count; category_index++)
            {
                if (hopper_list->hopper_categories[category_index].category_identifier == category_identifier)
                {
                    utf8 const * hopper_description = multiplayer_game_hopper_get_description(hopper_list->hopper_categories[category_index].category_identifier);
                    if (hopper_description != 0)
                    {
                        utf8_string_to_wchar_string(hopper_description, description, 256, 0);
                    }
                    else
                    {
                        ustrnzcpy(description, L" ", 256);
                    }
                    result = true;
                    break;
                }
            }
        }
    }
    return result;
}

long user_interface_matchmaking_get_category_image_index(short category_identifier)
{
    long image_index = NONE;
    c_network_session * session = 0;
    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.matchmaking_hopper_list.get_allowed())
        {
            s_network_session_matchmaking_hopper_list const * hopper_list = session_parameters->m_parameters.matchmaking_hopper_list.get();
            assert_tag_debug_untracked_jul_11_2011(185, VALID_COUNT(hopper_list->category_count, NUMBEROF(hopper_list->hopper_categories)));
            for (long category_index = 0; category_index < hopper_list->category_count; category_index++)
            {
                if (hopper_list->hopper_categories[category_index].category_identifier == category_identifier)
                {
                    image_index = hopper_list->hopper_categories[category_index].category_image_index;
                    break;
                }
            }
        }
    }
    return image_index;
}

long user_interface_matchmaking_get_hopper_ids(short category_id, unsigned short (&hopper_ids)[32])
{
    long hopper_count = 0;
    c_network_session * session = 0;
    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.matchmaking_hopper_list.get_allowed())
        {
            s_network_session_matchmaking_hopper_list const * hopper_list = session_parameters->m_parameters.matchmaking_hopper_list.get();
            for (long hopper_index = 0; hopper_index < hopper_list->count; hopper_index++)
            {
                s_network_session_matchmaking_hopper_for_list const * hopper = &hopper_list->entries[hopper_index];
                if (hopper->category_identifier == static_cast<unsigned long>(static_cast<unsigned short>(category_id)))
                {
                    assert_tag_debug_untracked_jul_11_2011(223, VALID_INDEX(hopper_count, NUMBEROF(hopper_ids)));
                    hopper_ids[hopper_count] = hopper->identifier;
                    hopper_count++;
                }
            }
        }
    }
    return hopper_count;
}

e_network_file_load_status user_interface_matchmaking_hopper_catalog_load_status(void)
{
    e_network_file_load_status status = _network_file_load_none;
    c_network_session * session = 0;
    if (network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.matchmaking_hopper_list.get_allowed())
        {
            s_network_session_matchmaking_hopper_list const * hopper_list = session_parameters->m_parameters.matchmaking_hopper_list.get();
            status = hopper_list->hopper_load_status;
        }
    }
    return status;
}

bool user_interface_matchmaking_get_hopper_information(unsigned short hopper_identifier, s_hopper_information * out_hopper_information)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(260, out_hopper_information);
    c_network_session * session = 0;
    if (hopper_identifier != 0xFFFF && network_session_interface_get_squad_session(&session))
    {
        c_network_session_parameters const * session_parameters = session->get_session_parameters();
        if (session_parameters->m_parameters.matchmaking_hopper_list.get_allowed())
        {
            s_network_session_matchmaking_hopper_list const * hopper_list = session_parameters->m_parameters.matchmaking_hopper_list.get();
            for (long hopper_index = 0; hopper_index < hopper_list->count; hopper_index++)
            {
                s_network_session_matchmaking_hopper_for_list const * hopper = &hopper_list->entries[hopper_index];
                if (hopper->identifier == hopper_identifier)
                {
                    utf8_string_to_wchar_string(hopper_list->entries[hopper_index].name, out_hopper_information->name, NUMBEROF(out_hopper_information->name), 0);
                    out_hopper_information->hopper_identifier = hopper->identifier;
                    out_hopper_information->category_identifier = hopper->category_identifier;
                    out_hopper_information->field_44 = hopper->hopper_image_index;
                    out_hopper_information->field_48 = hopper->is_hopper_visible;
                    out_hopper_information->field_49 = hopper->is_hopper_playable;
                    out_hopper_information->field_4A = hopper->is_skill_visible;
                    out_hopper_information->field_4B = hopper->field_0F;
                    out_hopper_information->game_type = hopper->game_type;
                    out_hopper_information->player_investment_category = hopper->player_investment_category;
                    out_hopper_information->game_type = hopper->game_type;
                    success = true;
                    break;
                }
            }
        }
    }
    return success;
}

bool user_interface_matchmaking_set_hopper(unsigned short hopper_identifier)
{
    bool result = false;
    if (network_squad_session_set_hopper(hopper_identifier))
    {
        global_preferences_set_matchmaking_hopper_id(hopper_identifier);
        result = true;
    }
    return result;
}

unsigned short user_interface_matchmaking_get_hopper(void)
{
    return network_squad_session_get_hopper();
}

void user_interface_matchmaking_get_matchmaking_progress(s_life_cycle_matchmaking_progress * progress_out)
{
    network_life_cycle_get_matchmaking_progress(progress_out);
    if (g_network_matchmaking_fake_progress_stage != NONE)
    {
        user_interface_matchmaking_test_get_fake_progress();
        *progress_out = g_test_progress;
    }
    else
    {
        g_test_progress = *progress_out;
    }
}

void user_interface_matchmaking_test_get_fake_progress(void)
{
    if (IN_RANGE_INCLUSIVE(g_network_matchmaking_fake_progress_stage, 0, 10)
        || IN_RANGE_INCLUSIVE(g_network_matchmaking_fake_progress_stage, 100, 101))
    {
        long now = static_cast<long>(system_milliseconds());
        s_life_cycle_matchmaking_progress * progress = &g_test_progress;
        s_replicated_life_cycle_matchmaking_progress_search_criteria search_criteria;
        memset(&search_criteria, 0, sizeof(search_criteria));
        search_criteria.hopper_required_player_count = 6;
        search_criteria.hopper_preferred_player_count = 8;
        search_criteria.searching_party_size_min = 1;
        search_criteria.searching_party_size_max = 4;
        ustrnzcpy(progress->common.hopper_name, L"test me", NUMBEROF(progress->common.hopper_name));
        progress->common.current_squad_player_count = 1;
        progress->common.current_group_player_count = 3;
        switch (g_network_matchmaking_fake_progress_stage)
        {
        case 0:
        {
            static long next_ping_time;

            progress->progress_type = _life_cycle_matchmaking_progress_searching_for_match;
            progress->searching.search_criteria = search_criteria;
            progress->searching.search_preference.set(_matchmaking_preference_flag_2, true);
            progress->searching.contacted_session_count = 12;
            progress->searching.potential_session_count = 8;
            progress->searching.search_stage = 0;
            if (now > next_ping_time)
            {
                progress->searching.search_queries_submitted++;
                next_ping_time = now + 4000;
            }
        }
        break;
        case 1:
        {
            static long next_pong_time;

            progress->progress_type = _life_cycle_matchmaking_progress_assembling_match;
            progress->assembling.search_criteria = search_criteria;
            progress->assembling.search_preference.set(_matchmaking_preference_flag_2, true);
            progress->assembling.assembling_match.give_up_timer_seconds = 43;
            if (now > next_pong_time)
            {
                progress->assembling.assembling_match.qos_listener_data_replies_sent += _random_range(get_local_random_seed_address(), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 427, 1, 8);
                next_pong_time = now + 4000;
            }
            progress->assembling.assembling_match.give_up_timer_seconds = (now / 1000) % 30;
        }
        break;
        case 2:
        {
            progress->progress_type = _life_cycle_matchmaking_progress_setting_up_match;
            progress->setting_up_match.search_criteria = search_criteria;
        }
        break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        {
            progress->progress_type = _life_cycle_matchmaking_progress_configuring_match;
            progress->configuring_match.configuring_progress.countdown_timer = (now / 1000) % 60;
            progress->configuring_match.configuring_progress.map_load_progress = (g_fake_precache_percentage == NONE) ? 33 : g_fake_precache_percentage;
            progress->configuring_match.configuring_progress.voted_option_index = 1;
            progress->configuring_match.configuring_progress.voting_round = 0;

            static long const k_fake_map_ids[3] = { 1000, 1055, 1040 };
            static wchar_t const * const k_fake_game_variant_names[3] = { L"Team Slayer", L"Slayer", L"CTF" };
            static wchar_t const * const k_fake_map_names[3] = { L"Sword Base", L"Settlement", L"Aftship" };
            for (long option_index = 0; option_index < 3; option_index++)
            {
                s_network_session_parameter_matchmaking_voting_description & voting_description = progress->configuring_match.voting_descriptions.voting_descriptions[option_index];
                voting_description.map_id = k_fake_map_ids[option_index];
                voting_description.game_variant.display_name.set(k_fake_game_variant_names[option_index]);
                voting_description.map_variant.display_name.set(k_fake_map_names[option_index]);
            }

            progress->configuring_match.voting_descriptions.veto_option_available = true;
            progress->configuring_match.voting_descriptions.voting_option_count = 3;
            progress->configuring_match.voting_descriptions.round_index = 0;
            progress->configuring_match.flags.set(_life_cycle_matchmaking_progress_configuring_match_flag_0, true);
            for (long player_index = 0; player_index < 16; player_index++)
            {
                progress->configuring_match.voting_results.peer_voted_flags.set(player_index, true);
                progress->configuring_match.voting_results.peer_voting_results[player_index].vote_flags.set(player_index % 4, true);
            }
            progress->configuring_match.voting_results.round_index = 0;
            progress->configuring_match.flags.set(_life_cycle_matchmaking_progress_configuring_match_flag_1, true);
            if (g_network_matchmaking_fake_progress_stage == 3)
            {
                progress->configuring_match.configuring_progress.state = _matchmaking_configuring_match_voting;
            }
            else if (g_network_matchmaking_fake_progress_stage == 4)
            {
                progress->configuring_match.configuring_progress.state = _matchmaking_configuring_match_loading_no_majority;
            }
            else if (g_network_matchmaking_fake_progress_stage == 5)
            {
                progress->configuring_match.configuring_progress.state = _matchmaking_configuring_match_loading_majority;
            }
            else if (g_network_matchmaking_fake_progress_stage == 6)
            {
                progress->configuring_match.configuring_progress.state = _matchmaking_configuring_match_vetoed_countdown;
            }
            else if (g_network_matchmaking_fake_progress_stage == 7)
            {
                progress->configuring_match.configuring_progress.state = _matchmaking_configuring_match_load_failure_countdown;
            }
            else if (g_network_matchmaking_fake_progress_stage == 8)
            {
                progress->configuring_match.configuring_progress.state = _matchmaking_configuring_match_countdown;
            }
            else if (g_network_matchmaking_fake_progress_stage == 9)
            {
                progress->configuring_match.configuring_progress.state = _matchmaking_configuring_match_voting;
                progress->configuring_match.configuring_progress.voting_round = 1;
                progress->configuring_match.voting_descriptions.round_index = 1;
                progress->configuring_match.voting_results.round_index = 1;
            }
            else if (g_network_matchmaking_fake_progress_stage == 10)
            {
            }
        }
        break;
        case 100:
        {
            progress->progress_type = _life_cycle_matchmaking_progress_post_match;
            progress->post_match.progress.countdown_running = true;
            progress->post_match.progress.countdown_timer = 9;
        }
        break;
        case 101:
        {
            progress->progress_type = _life_cycle_matchmaking_progress_post_match;
            progress->post_match.progress.countdown_running = true;
            progress->post_match.progress.countdown_timer = 9;
        }
        break;
        default:
            break;
        }
    }
}

s_replicated_life_cycle_matchmaking_progress_search_criteria const * user_interface_matchmaking_get_search_criteria(s_life_cycle_matchmaking_progress const * progress)
{
    s_replicated_life_cycle_matchmaking_progress_search_criteria const * search_criteria = 0;
    if (progress != 0)
    {
        if (progress->progress_type == _life_cycle_matchmaking_progress_searching_for_match)
        {
            search_criteria = &progress->searching.search_criteria;
        }
        else if (progress->progress_type == _life_cycle_matchmaking_progress_assembling_match)
        {
            search_criteria = &progress->assembling.search_criteria;
        }
        else if (progress->progress_type == _life_cycle_matchmaking_progress_setting_up_match)
        {
            search_criteria = &progress->setting_up_match.search_criteria;
        }
    }
    return search_criteria;
}

bool user_interface_matchmaking_squad_set_preferences(t_matchmaking_preference_flags preferences)
{
    return network_squad_session_set_matchmaking_preferences(preferences);
}

t_matchmaking_preference_flags user_interface_matchmaking_squad_get_preferences(void)
{
    return network_squad_session_get_matchmaking_search_preference();
}

bool user_interface_squad_get_hopper_statistics(unsigned short hopper_identifier, s_matchmaking_single_hopper_statistics * hopper_statistics)
{
    return network_squad_session_get_hopper_statistics(hopper_identifier, hopper_statistics);
}

bool user_interface_squad_get_current_hopper_statistics(s_matchmaking_single_hopper_statistics * hopper_statistics)
{
    return network_squad_session_get_current_hopper_statistics(hopper_statistics);
}

bool user_interface_squad_set_matchmaking_tip(long matchmaking_tip_index)
{
    return network_squad_session_set_matchmaking_tip(matchmaking_tip_index);
}

long user_interface_squad_get_matchmaking_tip(void)
{
    return network_squad_session_get_matchmaking_tip();
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
