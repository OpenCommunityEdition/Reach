#ifndef __MATCHMAKING_PROGRESS_DATA_COMPONENT_H__
#define __MATCHMAKING_PROGRESS_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\math\integer_math.h"
#include "omaha\networking\logic\logic_matchmaking_desirability.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"

/* ---------- constants */

/* ---------- definitions */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/matchmaking_progress_data_component.h"

class c_matchmaking_progress_data_component :
    public c_cui_object_component
{
public:
    enum e_filter_mode
    {
        _filter_mode_all = 0,
        _filter_mode_configuring_match = 1,
        _filter_mode_post_match = 2,
        k_filter_mode_count = 3
    };

    typedef c_enum<e_filter_mode, char, _filter_mode_all, k_filter_mode_count> t_filter_mode;
    typedef c_enum<e_life_cycle_matchmaking_progress_type, char, _life_cycle_matchmaking_progress_none, k_life_cycle_matchmaking_progress_type_count> t_progress_type;
    typedef c_enum<e_matchmaking_search_stage, char, _matchmaking_search_stage_best, k_matchmaking_search_stage_count> t_search_stage;
    typedef c_enum<e_posse_formation, e_posse_formation, _posse_formation_disabled, k_posse_formation_count> t_posse_formation;
    typedef c_enum_no_init<e_matchmaking_configuring_match_state, e_matchmaking_configuring_match_state, _matchmaking_configuring_match_none, k_matchmaking_configuring_match_state_count> t_configuring_state;

    c_matchmaking_progress_data_component(void);
    c_matchmaking_progress_data_component(c_matchmaking_progress_data_component const & other);

    t_filter_mode get_filter_mode(void) const
    {
        return m_filter_mode;
    }

    void set_filter_mode(t_filter_mode filter_mode)
    {
        m_filter_mode = filter_mode;
    }

    t_progress_type get_type(void) const
    {
        return m_progress.progress_type;
    }

    bool is_type_none(void) const
    {
        return m_progress.progress_type == _life_cycle_matchmaking_progress_none;
    }

    bool is_type_not_none(void) const
    {
        return !is_type_none();
    }

    bool is_type_searching_for_match(void) const
    {
        return m_progress.progress_type == _life_cycle_matchmaking_progress_searching_for_match;
    }

    bool is_type_not_searching_for_match(void) const
    {
        return !is_type_searching_for_match();
    }

    bool is_type_assembling_match(void) const
    {
        return m_progress.progress_type == _life_cycle_matchmaking_progress_assembling_match;
    }

    bool is_type_not_assembling_match(void) const
    {
        return !is_type_assembling_match();
    }

    bool is_type_setting_up_match(void) const
    {
        return m_progress.progress_type == _life_cycle_matchmaking_progress_setting_up_match;
    }

    bool is_type_not_setting_up_match(void) const
    {
        return !is_type_setting_up_match();
    }

    bool is_type_configuring_match(void) const
    {
        return m_progress.progress_type == _life_cycle_matchmaking_progress_configuring_match;
    }

    bool is_type_not_configuring_match(void) const
    {
        return !is_type_configuring_match();
    }

    bool is_type_post_match(void) const
    {
        return m_progress.progress_type == _life_cycle_matchmaking_progress_post_match;
    }

    bool is_type_not_post_match(void) const
    {
        return !is_type_post_match();
    }

    wchar_t const * get_hopper_name(void) const
    {
        return m_progress.common.hopper_name;
    }

    long get_current_squad_player_count(void) const
    {
        return m_progress.common.current_squad_player_count;
    }

    long get_current_group_player_count(void) const
    {
        return m_progress.common.current_group_player_count;
    }

    bool is_hopper_skill_visible(void) const
    {
        return m_progress.common.hopper_is_ranked;
    }

    bool is_hopper_skill_not_visible(void) const
    {
        return !m_progress.common.hopper_is_ranked;
    }

    bool is_hopper_team_based(void) const
    {
        return m_progress.common.hopper_is_team;
    }

    bool is_hopper_not_team_based(void) const
    {
        return !m_progress.common.hopper_is_team;
    }

    bool get_status_string(c_cui_string_id * out_status_string) const
    {
        bool result = false;
        if (is_type_searching_for_match())
        {
            result = get_searching_status_string(out_status_string);
        }
        else if (is_type_assembling_match())
        {
            result = get_assembling_status_string(out_status_string);
        }
        return result;
    }

    bool get_searching_stage_string(c_cui_string_id * out_searching_stage_string) const;
    bool get_searching_status_string(c_cui_string_id * out_searching_status_string) const;
    bool get_assembling_status_string(c_cui_string_id * out_assembling_status_string) const;

    template<e_life_cycle_matchmaking_progress_type k_progress_type, typename t_property, t_property (c_matchmaking_progress_data_component::*t_getter)(void) const>
    bool try_get_progress_type_scalar_property(t_property * out_property_value) const
    {
        assert_tag_debug_untracked_jul_11_2011(236, out_property_value);
        bool result = false;
        if (m_progress.progress_type == k_progress_type)
        {
            *out_property_value = (this->*t_getter)();
            result = true;
        }
        return result;
    }

    bool get_searching_min_party_size(long * out_searching_min_party_size) const
    {
        assert_tag_debug_untracked_jul_11_2011(271, out_searching_min_party_size);
        s_replicated_life_cycle_matchmaking_progress_search_criteria const * search_criteria =
            user_interface_matchmaking_get_search_criteria(&m_progress);
        bool result = false;
        if (search_criteria != NULL)
        {
            *out_searching_min_party_size = m_progress.searching.search_criteria.searching_party_size_min;
            result = true;
        }
        return result;
    }

    bool get_searching_max_party_size(long * out_searching_max_party_size) const
    {
        assert_tag_debug_untracked_jul_11_2011(289, out_searching_max_party_size);
        s_replicated_life_cycle_matchmaking_progress_search_criteria const * search_criteria =
            user_interface_matchmaking_get_search_criteria(&m_progress);
        bool result = false;
        if (search_criteria != NULL)
        {
            *out_searching_max_party_size = m_progress.searching.search_criteria.searching_party_size_max;
            result = true;
        }
        return result;
    }

    bool get_searching_contacted_session_count(long * out_searching_contacted_session_count) const
    {
        assert_tag_debug_untracked_jul_11_2011(307, out_searching_contacted_session_count);
        bool result = false;
        if (m_progress.progress_type == _life_cycle_matchmaking_progress_searching_for_match)
        {
            *out_searching_contacted_session_count = m_progress.searching.contacted_session_count;
            result = true;
        }
        return result;
    }

    bool get_searching_potential_session_count(long * out_searching_potential_session_count) const
    {
        assert_tag_debug_untracked_jul_11_2011(323, out_searching_potential_session_count);
        bool result = false;
        if (m_progress.progress_type == _life_cycle_matchmaking_progress_searching_for_match)
        {
            *out_searching_potential_session_count = m_progress.searching.potential_session_count;
            result = true;
        }
        return result;
    }

    bool get_searching_stage(t_search_stage * out_searching_stage) const
    {
        assert_tag_debug_untracked_jul_11_2011(339, out_searching_stage);
        bool result = false;
        if (m_progress.progress_type == _life_cycle_matchmaking_progress_searching_for_match)
        {
            *out_searching_stage = static_cast<e_matchmaking_search_stage>(m_progress.searching.search_stage);
            result = true;
        }
        return result;
    }

    bool get_searching_party_big_and_mixed(bool * out_searching_party_big_and_mixed) const
    {
        assert_tag_debug_untracked_jul_11_2011(355, out_searching_party_big_and_mixed);
        s_replicated_life_cycle_matchmaking_progress_search_criteria const * search_criteria =
            user_interface_matchmaking_get_search_criteria(&m_progress);
        bool result = false;
        if (search_criteria != NULL)
        {
            *out_searching_party_big_and_mixed = search_criteria->search_party_big_and_mixed;
            result = true;
        }
        return result;
    }

    bool get_assembling_required_additional_player_count(long * out_assembling_required_additional_player_count) const
    {
        assert_tag_debug_untracked_jul_11_2011(373, out_assembling_required_additional_player_count);
        bool result = false;
        if (m_progress.progress_type == _life_cycle_matchmaking_progress_assembling_match)
        {
            *out_assembling_required_additional_player_count = MAX(0, m_progress.assembling.search_criteria.hopper_required_player_count - m_progress.common.current_group_player_count);
            result = true;
        }
        return result;
    }

    bool get_assembling_optional_additional_player_count(long * out_assembling_optional_additional_player_count) const
    {
        assert_tag_debug_untracked_jul_11_2011(391, out_assembling_optional_additional_player_count);
        bool result = false;
        if (m_progress.progress_type == _life_cycle_matchmaking_progress_assembling_match)
        {
            *out_assembling_optional_additional_player_count = MAX(0, m_progress.assembling.search_criteria.hopper_preferred_player_count - m_progress.common.current_group_player_count);
            result = true;
        }
        return result;
    }

    bool get_assembling_give_up_timer_max_seconds(long * out_assembling_give_up_timer_max_seconds) const
    {
        assert_tag_debug_untracked_jul_11_2011(409, out_assembling_give_up_timer_max_seconds);
        bool result = false;
        if (m_progress.progress_type == _life_cycle_matchmaking_progress_assembling_match)
        {
            *out_assembling_give_up_timer_max_seconds = m_progress.assembling.assembling_match.give_up_timer_maximum_seconds;
            result = true;
        }
        return result;
    }

    bool get_assembling_give_up_timer_total_seconds(long * out_assembling_give_up_timer_total_seconds) const
    {
        assert_tag_debug_untracked_jul_11_2011(426, out_assembling_give_up_timer_total_seconds);
        bool result = false;
        if (m_progress.progress_type == _life_cycle_matchmaking_progress_assembling_match)
        {
            *out_assembling_give_up_timer_total_seconds = m_progress.assembling.assembling_match.give_up_timer_seconds;
            result = true;
        }
        return result;
    }

    bool get_assembling_give_up_timer_minutes(long * out_assembling_give_up_timer_minutes) const
    {
        assert_tag_debug_untracked_jul_11_2011(442, out_assembling_give_up_timer_minutes);
        bool result = false;
        if (m_progress.progress_type == _life_cycle_matchmaking_progress_assembling_match)
        {
            *out_assembling_give_up_timer_minutes = m_progress.assembling.assembling_match.give_up_timer_seconds / 60;
            result = true;
        }
        return result;
    }

    bool get_assembling_give_up_timer_seconds(long * out_assembling_give_up_timer_seconds) const
    {
        assert_tag_debug_untracked_jul_11_2011(459, out_assembling_give_up_timer_seconds);
        bool result = false;
        if (m_progress.progress_type == _life_cycle_matchmaking_progress_assembling_match)
        {
            *out_assembling_give_up_timer_seconds = m_progress.assembling.assembling_match.give_up_timer_seconds % 60;
            result = true;
        }
        return result;
    }

    t_configuring_state get_configuring_state(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(476, is_type_configuring_match());
        return m_progress.configuring_match.configuring_progress.state;
    }

    bool is_configuring_state_none(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(484, is_type_configuring_match());
        return m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_none;
    }

    bool is_configuring_state_voting(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(492, is_type_configuring_match());
        return m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_voting;
    }

    bool is_configuring_state_not_voting(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(500, is_type_configuring_match());
        return m_progress.configuring_match.configuring_progress.state != _matchmaking_configuring_match_voting;
    }

    bool is_configuring_state_loading_no_majority(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(508, is_type_configuring_match());
        return m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_loading_no_majority;
    }

    bool is_configuring_state_loading_majority(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(517, is_type_configuring_match());
        return m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_loading_majority;
    }

    bool is_configuring_state_loading(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(525, is_type_configuring_match());
        return m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_loading_no_majority ||
               m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_loading_majority;
    }

    bool is_configuring_state_veto_countdown(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(534, is_type_configuring_match());
        return m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_vetoed_countdown;
    }

    bool is_configuring_state_load_failure_countdown(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(542, is_type_configuring_match());
        return m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_load_failure_countdown;
    }

    bool is_configuring_state_voting_round_countdown(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(551, is_type_configuring_match());
        return m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_vetoed_countdown ||
               m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_load_failure_countdown;
    }

    bool is_configuring_state_game_start_countdown(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(560, is_type_configuring_match());
        return m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_countdown;
    }

    bool is_configuring_state_countdown(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(569, is_type_configuring_match());
        return m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_voting ||
               m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_vetoed_countdown ||
               m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_load_failure_countdown ||
               m_progress.configuring_match.configuring_progress.state == _matchmaking_configuring_match_countdown;
    }

    long get_configuring_voting_round_index(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(580, is_type_configuring_match());
        return m_progress.configuring_match.configuring_progress.voting_round;
    }

    long get_configuring_countdown_timer_total_seconds(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(588, is_type_configuring_match());
        return int_max<long>(m_progress.configuring_match.configuring_progress.countdown_timer - 1, 0);
    }

    long get_configuring_countdown_timer_minutes(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(596, is_type_configuring_match());
        return int_max<long>(m_progress.configuring_match.configuring_progress.countdown_timer - 1, 0) / 60;
    }

    long get_configuring_countdown_timer_seconds(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(604, is_type_configuring_match());
        return int_max<long>(m_progress.configuring_match.configuring_progress.countdown_timer - 1, 0) % 60;
    }

    long get_configuring_map_load_progress(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(612, is_type_configuring_match());
        return m_progress.configuring_match.configuring_progress.map_load_progress;
    }

    long get_configuring_voted_option_index(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(620, is_type_configuring_match());
        return m_progress.configuring_match.configuring_progress.voted_option_index;
    }

    bool get_configuring_allow_vote_changing(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(628, is_type_configuring_match());
        return m_progress.configuring_match.flags.test(_life_cycle_matchmaking_progress_configuring_match_vote_counts_visible_bit);
    }

    long get_configuring_max_allowed_vote_count(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(637, is_type_configuring_match());
        return m_progress.configuring_match.number_of_votes_per_peer;
    }

    bool is_post_match_countdown(bool * out_post_match_countdown) const
    {
        assert_tag_debug_untracked_jul_11_2011(645, out_post_match_countdown);
        return is_type_post_match() && (*out_post_match_countdown = m_progress.post_match.progress.countdown_running, true);
    }

    bool get_post_match_countdown_timer_total_seconds(long * out_total_seconds) const
    {
        assert_tag_debug_untracked_jul_11_2011(654, out_total_seconds);
        return is_type_post_match() && m_progress.post_match.progress.countdown_running &&
               (*out_total_seconds = m_progress.post_match.progress.countdown_timer, true);
    }

    bool get_post_match_countdown_timer_minutes(long * out_minutes) const
    {
        assert_tag_debug_untracked_jul_11_2011(664, out_minutes);
        return is_type_post_match() && m_progress.post_match.progress.countdown_running &&
               (*out_minutes = m_progress.post_match.progress.countdown_timer / 60, true);
    }

    bool get_post_match_countdown_timer_seconds(long * out_seconds) const
    {
        assert_tag_debug_untracked_jul_11_2011(674, out_seconds);
        return is_type_post_match() && m_progress.post_match.progress.countdown_running &&
               (*out_seconds = m_progress.post_match.progress.countdown_timer % 60, true);
    }

    bool get_post_match_posse_formation(t_posse_formation * posse_formation) const
    {
        assert_tag_debug_untracked_jul_11_2011(684, posse_formation);
        return is_type_post_match() && (*posse_formation = m_progress.post_match.posse_formation, true);
    }

    template<typename t_property, t_property (c_matchmaking_progress_data_component::*t_getter)(void) const>
    bool try_get_voting_description_scalar_property(t_property * out_property_value) const
    {
        assert_tag_debug_untracked_jul_11_2011(694, out_property_value);
        bool result = false;
        if (is_type_configuring_match() && get_voting_descriptions_valid())
        {
            *out_property_value = (this->*t_getter)();
            result = true;
        }
        return result;
    }

    template<typename t_property, t_property (c_matchmaking_progress_data_component::*t_getter)(long) const>
    bool try_get_voting_description_array_property_element(long index, t_property * out_property_value) const
    {
        assert_tag_debug_untracked_jul_11_2011(712, out_property_value);
        bool result = false;
        if (is_type_configuring_match() && get_voting_descriptions_valid())
        {
            *out_property_value = (this->*t_getter)(index);
            result = true;
        }
        return result;
    }

    bool get_voting_descriptions_valid(void) const
    {
        return m_progress.configuring_match.flags.test(_life_cycle_matchmaking_progress_configuring_match_flag_0);
    }

    bool get_voting_results_valid(void) const
    {
        return m_progress.configuring_match.flags.test(_life_cycle_matchmaking_progress_configuring_match_flag_1);
    }

    long get_voting_option_count(void) const
    {
        long count = 0;
        if (is_type_configuring_match() && get_voting_descriptions_valid())
        {
            count = m_progress.configuring_match.voting_descriptions.voting_option_count;
            if (m_progress.configuring_match.voting_descriptions.veto_option_available)
            {
                count++;
            }
        }
        return count;
    }

    bool is_voting_veto_enabled(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(746, is_type_configuring_match());
        assert_tag_debug_untracked_jul_11_2011(747, get_voting_descriptions_valid());
        return m_progress.configuring_match.voting_descriptions.veto_option_available;
    }

    long get_voting_option_map_id(long index) const
    {
        assert_tag_debug_untracked_jul_11_2011(755, is_type_configuring_match());
        assert_tag_debug_untracked_jul_11_2011(756, get_voting_descriptions_valid());
        assert_tag_debug_untracked_jul_11_2011(757, VALID_INDEX(index, get_voting_option_count()));
        long map_id = NONE;
        if (VALID_INDEX(index, m_progress.configuring_match.voting_descriptions.voting_option_count))
        {
            map_id = m_progress.configuring_match.voting_descriptions.voting_descriptions[index].map_id;
        }
        return map_id;
    }

    wchar_t const * get_voting_option_game_variant_display_name(long index) const
    {
        assert_tag_debug_untracked_jul_11_2011(772, is_type_configuring_match());
        assert_tag_debug_untracked_jul_11_2011(773, get_voting_descriptions_valid());
        assert_tag_debug_untracked_jul_11_2011(774, VALID_INDEX(index, get_voting_option_count()));
        wchar_t const * result = NULL;
        if (VALID_INDEX(index, m_progress.configuring_match.voting_descriptions.voting_option_count))
        {
            s_network_session_parameter_matchmaking_voting_description const & option =
                m_progress.configuring_match.voting_descriptions.voting_descriptions[index];
            result = option.game_variant.display_name.get_string();
        }
        return result;
    }

    wchar_t const * get_voting_option_game_variant_description(long index) const
    {
        return L"";
    }

    wchar_t const * get_voting_option_game_variant_author(long index) const
    {
        return L"";
    }

    wchar_t const * get_voting_option_map_variant_display_name(long index) const
    {
        assert_tag_debug_untracked_jul_11_2011(804, is_type_configuring_match());
        assert_tag_debug_untracked_jul_11_2011(805, get_voting_descriptions_valid());
        assert_tag_debug_untracked_jul_11_2011(806, VALID_INDEX(index, get_voting_option_count()));
        wchar_t const * result = NULL;
        if (VALID_INDEX(index, m_progress.configuring_match.voting_descriptions.voting_option_count))
        {
            s_network_session_parameter_matchmaking_voting_description const & option =
                m_progress.configuring_match.voting_descriptions.voting_descriptions[index];
            result = option.map_variant.display_name.get_string();
        }
        return result;
    }

    wchar_t const * get_voting_option_map_variant_description(long index) const
    {
        return L"";
    }

    wchar_t const * get_voting_option_map_variant_author(long index) const
    {
        return L"";
    }

    bool is_voting_option_veto(long index) const
    {
        assert_tag_debug_untracked_jul_11_2011(836, is_type_configuring_match());
        assert_tag_debug_untracked_jul_11_2011(837, get_voting_descriptions_valid());
        assert_tag_debug_untracked_jul_11_2011(838, VALID_INDEX(index, get_voting_option_count()));
        return m_progress.configuring_match.voting_descriptions.veto_option_available
            ? (index == m_progress.configuring_match.voting_descriptions.voting_option_count)
            : false;
    }

    bool is_voting_option_not_veto(long index) const
    {
        assert_tag_debug_untracked_jul_11_2011(847, is_type_configuring_match());
        assert_tag_debug_untracked_jul_11_2011(848, get_voting_descriptions_valid());
        assert_tag_debug_untracked_jul_11_2011(849, VALID_INDEX(index, get_voting_option_count()));
        return m_progress.configuring_match.voting_descriptions.veto_option_available
            ? (index != m_progress.configuring_match.voting_descriptions.voting_option_count)
            : true;
    }

    bool is_voting_option_veto_in_veto_countdown(long index) const
    {
        assert_tag_debug_untracked_jul_11_2011(858, VALID_INDEX(index, get_voting_option_count()));
        return is_configuring_state_veto_countdown() && is_voting_option_veto(index);
    }

    bool is_voting_option_not_veto_in_veto_countdown(long index) const
    {
        assert_tag_debug_untracked_jul_11_2011(866, VALID_INDEX(index, get_voting_option_count()));
        return is_configuring_state_veto_countdown() && is_voting_option_not_veto(index);
    }

    bool is_voting_option_chosen_loading(long index) const
    {
        assert_tag_debug_untracked_jul_11_2011(874, VALID_INDEX(index, get_voting_option_count()));
        return is_configuring_state_loading() && index == get_configuring_voted_option_index();
    }

    bool is_voting_option_not_chosen_loading(long index) const
    {
        assert_tag_debug_untracked_jul_11_2011(882, VALID_INDEX(index, get_voting_option_count()));
        return is_configuring_state_loading() && index != get_configuring_voted_option_index();
    }

    long get_voted_map_id(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(890, is_type_configuring_match());
        assert_tag_debug_untracked_jul_11_2011(891, get_voting_descriptions_valid());
        long voted_index = m_progress.configuring_match.configuring_progress.voted_option_index;
        long voted_map_id = NONE;
        if (VALID_INDEX(voted_index, m_progress.configuring_match.voting_descriptions.voting_option_count))
        {
            s_network_session_parameter_matchmaking_voting_description const & option =
                m_progress.configuring_match.voting_descriptions.voting_descriptions[voted_index];
            voted_map_id = option.map_id;
        }
        return voted_map_id;
    }

    wchar_t const * get_voted_game_variant_display_name(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(910, is_type_configuring_match());
        assert_tag_debug_untracked_jul_11_2011(911, get_voting_descriptions_valid());
        long voted_index = m_progress.configuring_match.configuring_progress.voted_option_index;
        wchar_t const * result = NULL;
        if (VALID_INDEX(voted_index, m_progress.configuring_match.voting_descriptions.voting_option_count))
        {
            s_network_session_parameter_matchmaking_voting_description const & option =
                m_progress.configuring_match.voting_descriptions.voting_descriptions[voted_index];
            result = option.game_variant.display_name;
        }
        return result;
    }

    wchar_t const * get_voted_game_variant_description(void) const
    {
        return L"";
    }

    wchar_t const * get_voted_game_variant_author(void) const
    {
        return L"";
    }

    wchar_t const * get_voted_map_variant_display_name(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(942, is_type_configuring_match());
        assert_tag_debug_untracked_jul_11_2011(943, get_voting_descriptions_valid());
        long voted_index = m_progress.configuring_match.configuring_progress.voted_option_index;
        wchar_t const * result = NULL;
        if (VALID_INDEX(voted_index, m_progress.configuring_match.voting_descriptions.voting_option_count))
        {
            s_network_session_parameter_matchmaking_voting_description const & option =
                m_progress.configuring_match.voting_descriptions.voting_descriptions[voted_index];
            result = option.map_variant.display_name;
        }
        return result;
    }

    wchar_t const * get_voted_map_variant_description(void) const
    {
        return L"";
    }

    wchar_t const * get_voted_map_variant_author(void) const
    {
        return L"";
    }

    template<typename t_property, t_property (c_matchmaking_progress_data_component::*t_getter)(void) const>
    bool try_get_voting_result_scalar_property(t_property * out_property_value) const
    {
        assert_tag_debug_untracked_jul_11_2011(975, out_property_value);
        bool result = false;
        if (is_type_configuring_match() && get_voting_descriptions_valid() && get_voting_results_valid())
        {
            *out_property_value = (this->*t_getter)();
            result = true;
        }
        return result;
    }

    template<typename t_property, t_property (c_matchmaking_progress_data_component::*t_getter)(long) const>
    bool try_get_voting_result_array_property_element(long index, t_property * out_property_value) const
    {
        assert_tag_debug_untracked_jul_11_2011(993, out_property_value);
        bool result = false;
        if (is_type_configuring_match() && get_voting_descriptions_valid() && get_voting_results_valid())
        {
            *out_property_value = (this->*t_getter)(index);
            result = true;
        }
        return result;
    }

    long get_voting_option_vote_count(long index) const
    {
        assert_tag_debug_untracked_jul_11_2011(1009, is_type_configuring_match());
        assert_tag_debug_untracked_jul_11_2011(1010, get_voting_descriptions_valid());
        assert_tag_debug_untracked_jul_11_2011(1011, get_voting_results_valid());
        assert_tag_debug_untracked_jul_11_2011(1012, VALID_INDEX(index, get_voting_option_count()));
        return m_progress.configuring_match.vote_counts[index];
    }

    bool get_voting_option_locally_voted(long index) const
    {
        assert_tag_debug_untracked_jul_11_2011(1020, is_type_configuring_match());
        assert_tag_debug_untracked_jul_11_2011(1021, get_voting_descriptions_valid());
        assert_tag_debug_untracked_jul_11_2011(1022, get_voting_results_valid());
        assert_tag_debug_untracked_jul_11_2011(1023, VALID_INDEX(index, get_voting_option_count()));
        long local_peer_index = m_progress.configuring_match.local_peer_index;
        assert_tag_debug_untracked_jul_11_2011(1027, VALID_INDEX(local_peer_index, k_network_maximum_machines_per_session));
        return m_progress.configuring_match.voting_results.peer_voted_flags.test(local_peer_index) &&
               m_progress.configuring_match.voting_results.peer_voting_results[local_peer_index].vote_flags.test(index);
    }

    bool is_voting_option_winning(long index) const
    {
        assert_tag_debug_untracked_jul_11_2011(1036, is_type_configuring_match());
        assert_tag_debug_untracked_jul_11_2011(1037, get_voting_descriptions_valid());
        assert_tag_debug_untracked_jul_11_2011(1038, get_voting_results_valid());
        assert_tag_debug_untracked_jul_11_2011(1039, VALID_INDEX(index, get_voting_option_count()));
        return index == m_winning_voting_option_index;
    }

    unsigned char get_voting_local_votes(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(1047, is_type_configuring_match());
        assert_tag_debug_untracked_jul_11_2011(1048, get_voting_descriptions_valid());
        assert_tag_debug_untracked_jul_11_2011(1049, get_voting_results_valid());
        long local_peer_index = m_progress.configuring_match.local_peer_index;
        unsigned char votes = 0;
        assert_tag_debug_untracked_jul_11_2011(1054, VALID_INDEX(local_peer_index, k_network_maximum_machines_per_session));
        if (m_progress.configuring_match.voting_results.peer_voted_flags.test(local_peer_index))
        {
            votes = m_progress.configuring_match.voting_results.peer_voting_results[local_peer_index].vote_flags.get_unsafe();
        }
        return votes;
    }

    long get_voting_local_vote_count(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(1067, is_type_configuring_match());
        assert_tag_debug_untracked_jul_11_2011(1068, get_voting_descriptions_valid());
        assert_tag_debug_untracked_jul_11_2011(1069, get_voting_results_valid());
        long local_peer_index = m_progress.configuring_match.local_peer_index;
        long local_vote_count = 0;
        assert_tag_debug_untracked_jul_11_2011(1074, VALID_INDEX(local_peer_index, k_network_maximum_machines_per_session));
        if (m_progress.configuring_match.voting_results.peer_voted_flags.test(local_peer_index))
        {
            local_vote_count = m_progress.configuring_match.voting_results.peer_voting_results[local_peer_index].vote_flags.count_set() *
                               m_progress.configuring_match.local_peer_player_count;
        }
        return local_vote_count;
    }

    long get_voting_remaining_local_vote_count(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(1087, is_type_configuring_match());
        assert_tag_debug_untracked_jul_11_2011(1088, get_voting_descriptions_valid());
        assert_tag_debug_untracked_jul_11_2011(1089, get_voting_results_valid());
        long local_peer_index = m_progress.configuring_match.local_peer_index;
        long remaining_vote_count = 0;
        assert_tag_debug_untracked_jul_11_2011(1094, VALID_INDEX(local_peer_index, k_network_maximum_machines_per_session));
        if (m_progress.configuring_match.voting_results.peer_voted_flags.test(local_peer_index))
        {
            remaining_vote_count = MAX(0, m_progress.configuring_match.number_of_votes_per_peer -
                                          m_progress.configuring_match.voting_results.peer_voting_results[local_peer_index].vote_flags.count_set());
        }
        return remaining_vote_count;
    }

    long get_voting_countdown_warn_sound_seconds(void) const
    {
        return m_voting_countdown_warn_sound_seconds;
    }

    void set_voting_countdown_warn_sound_seconds(long seconds)
    {
        m_voting_countdown_warn_sound_seconds = seconds;
    }

    long get_game_start_countdown_warn_sound_seconds(void) const
    {
        return m_game_start_countdown_warn_sound_seconds;
    }

    void set_game_start_countdown_warn_sound_seconds(long seconds)
    {
        m_game_start_countdown_warn_sound_seconds = seconds;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_winning_voting_option_index(void);

    s_life_cycle_matchmaking_progress m_progress;
    e_life_cycle_matchmaking_progress_type m_previous_progress_type;
    t_filter_mode m_filter_mode;
    long m_winning_voting_option_index;
    long m_voting_countdown_warn_sound_seconds;
    long m_game_start_countdown_warn_sound_seconds;
    long m_last_warned_countdown_seconds;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MATCHMAKING_PROGRESS_DATA_COMPONENT_H__

