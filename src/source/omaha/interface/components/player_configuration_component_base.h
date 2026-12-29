#ifndef __PLAYER_CONFIGURATION_COMPONENT_BASE_H__
#define __PLAYER_CONFIGURATION_COMPONENT_BASE_H__
#pragma once

/* ---------- headers */

#include "blamlib\player_grades.h"
#include "omaha\game\challenges\challenges.h"
#include "omaha\game\player_configuration.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_player_configuration_component_base :
    public c_cui_object_component
{
public:
    c_player_configuration_component_base(
        s_cui_component_description const * description,
        c_cui_object_property_table * property_table);

    s_player_configuration const * get_player_configuration(void) const;
    void set_player_configuration(s_player_configuration const * configuration);
    s_emblem_info get_emblem_info(void) const;
    void set_emblem_info(s_emblem_info const & emblem_info);
    unsigned __int64 get_player_xuid(void) const;
    void set_player_xuid(unsigned __int64 xuid);
    c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> get_player_team(void) const;
    void set_player_team(c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> team);
    c_enum<e_player_grade, char, k_player_grade_none, 21> get_player_grade(void) const;
    void set_player_grade(c_enum<e_player_grade, char, k_player_grade_none, 21> grade);
    c_enum<e_player_sub_grade, char, -1, k_player_sub_grade_count> get_player_sub_grade(void) const;
    void set_player_sub_grade(c_enum<e_player_sub_grade, char, -1, k_player_sub_grade_count> sub_grade);
    long get_player_experience(void) const;
    void set_player_experience(long experience);
    long get_player_skill(void) const;
    void set_player_skill(long skill);
    long get_player_skill_to_display(void) const;
    void set_player_skill_to_display(long skill_to_display);
    long get_player_skill_update_weight(void) const;
    void set_player_skill_update_weight(long skill_update_weight);
    bool is_player_registered_bungienet_user(void) const;
    void set_player_registered_bungienet_user(bool registered);
    bool is_player_bungie_pro_member(void) const;
    void set_player_bungie_pro_member(bool member);
    bool is_player_bungie_staff(void) const;
    void set_player_bungie_staff(bool staff);
    long get_player_background_bitmap_frame(void) const;
    bool get_player_bungienet_user_community0(void) const;
    void set_player_bungienet_user_community0(bool value);
    bool get_player_bungienet_user_community1(void) const;
    void set_player_bungienet_user_community1(bool value);
    bool get_player_bungienet_user_community2(void) const;
    void set_player_bungienet_user_community2(bool value);
    bool is_guest_profile(void) const;
    bool is_live_account(void) const;
    bool is_live_enabled(void) const;
    bool can_have_file_shares(void) const;
    bool get_player_model_flag_female(void) const;
    void set_player_model_flag_female(bool female);
    c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count> get_player_model_choice(void) const;
    void set_player_model_choice(c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count> choice);
    c_cui_string_id get_player_model_choice_string(void) const;
    long get_player_model_spartan_helmet(void) const;
    void set_player_model_spartan_helmet(long value);
    long get_player_model_spartan_left_shoulder(void) const;
    void set_player_model_spartan_left_shoulder(long value);
    long get_player_model_spartan_right_shoulder(void) const;
    void set_player_model_spartan_right_shoulder(long value);
    long get_player_model_spartan_chest(void) const;
    void set_player_model_spartan_chest(long value);
    long get_player_model_spartan_wrist(void) const;
    void set_player_model_spartan_wrist(long value);
    long get_player_model_spartan_utility(void) const;
    void set_player_model_spartan_utility(long value);
    long get_player_model_elite(void) const;
    void set_player_model_elite(long value);
    long get_player_model_spartan_paint_scheme(void) const;
    void set_player_model_spartan_paint_scheme(long value);
    long get_player_model_spartan_armor_effect(void) const;
    void set_player_model_spartan_armor_effect(long value);
    long get_player_model_elite_armor_effect(void) const;
    void set_player_model_elite_armor_effect(long value);
    long get_player_model_spartan_firefight_voice(void) const;
    void set_player_model_spartan_firefight_voice(long value);
    c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count> get_player_model_primary_color_index(void) const;
    void set_player_model_primary_color_index(c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count> color_index);
    c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count> get_player_model_secondary_color_index(void) const;
    void set_player_model_secondary_color_index(c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count> color_index);
    c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count> get_player_model_tertiary_color_index(void) const;
    void set_player_model_tertiary_color_index(c_enum_no_init<e_player_color_index, char, k_player_color_index_none, k_player_color_index_count> color_index);
    wchar_t const * get_player_name(void) const;
    void set_player_name(wchar_t const * name);
    wchar_t const * get_player_service_tag(void) const;
    void set_player_service_tag(wchar_t const * service_tag);
    long get_mu(void) const;
    void set_mu(long mu);
    long get_sigma(void) const;
    void set_sigma(long sigma);

    c_enum<e_campaign_progress, char, _campaign_progress_none, k_campaign_progress_count> get_campaign_progress(void) const
    {
        return m_player_configuration.client.campaign_difficulty_completed;
    }

    float get_supply_depot_unlock_percentage(void) const
    {
        return static_cast<float>(m_player_configuration.client.purchasable_items_percentage_owned);
    }

    float get_commendation_completion_percentage(void) const
    {
        return static_cast<float>(m_player_configuration.client.commendation_percent_completed);
    }

    bool get_challenge_stats_valid(void) const
    {
        s_player_challenge_state const * challenge_state = reinterpret_cast<s_player_challenge_state const *>(m_player_configuration.client.challenge_state);
        return challenge_state->flags.test(_player_challenge_state_valid_bit);
    }

    bool get_daily_challenges_num_completed(long * out_daily_challenges_num_completed) const
    {
        assert_decomp(out_daily_challenges_num_completed, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/player_configuration_component_base.h", 277);
        s_player_challenge_state const * challenge_state = reinterpret_cast<s_player_challenge_state const *>(m_player_configuration.client.challenge_state);
        return challenge_state->flags.test(_player_challenge_state_valid_bit) &&
            (*out_daily_challenges_num_completed = challenge_state->daily_completed_count, true);
    }

    bool get_daily_challenges_num_available(long * out_daily_challenges_num_available) const
    {
        assert_decomp(out_daily_challenges_num_available, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/player_configuration_component_base.h", 288);
        s_player_challenge_state const * challenge_state = reinterpret_cast<s_player_challenge_state const *>(m_player_configuration.client.challenge_state);
        return challenge_state->flags.test(_player_challenge_state_valid_bit) &&
            (*out_daily_challenges_num_available = challenge_state->daily_count, true);
    }

    bool get_weekly_challenges_num_completed(long * out_weekly_challenges_num_completed) const
    {
        assert_decomp(out_weekly_challenges_num_completed, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/player_configuration_component_base.h", 299);
        s_player_challenge_state const * challenge_state = reinterpret_cast<s_player_challenge_state const *>(m_player_configuration.client.challenge_state);
        return challenge_state->flags.test(_player_challenge_state_valid_bit) &&
            (*out_weekly_challenges_num_completed = challenge_state->weekly_completed_count, true);
    }

    bool get_weekly_challenges_num_available(long * out_weekly_challenges_num_available) const
    {
        assert_decomp(out_weekly_challenges_num_available, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/player_configuration_component_base.h", 310);
        s_player_challenge_state const * challenge_state = reinterpret_cast<s_player_challenge_state const *>(m_player_configuration.client.challenge_state);
        return challenge_state->flags.test(_player_challenge_state_valid_bit) &&
            (*out_weekly_challenges_num_available = challenge_state->weekly_count, true);
    }

    bool get_global_stats_valid(void) const
    {
        return reinterpret_cast<bool const &>(m_player_configuration.client.m_data_64[0]);
    }

    bool get_matchmade_games_played(long * out_value) const
    {
        return false;
    }

    bool get_matchmade_games_won(long * out_value) const
    {
        return false;
    }

    bool get_matchmade_campaign_games_played(long * out_value) const
    {
        return false;
    }

    bool get_matchmade_firefight_games_played(long * out_value) const
    {
        return false;
    }

    bool get_matchmade_multiplayer_games_played(long * out_value) const
    {
        return false;
    }

    bool get_matchmade_campaign_kills(long * out_value) const
    {
        return false;
    }

    bool get_matchmade_firefight_kills(long * out_value) const
    {
        return false;
    }

    bool get_matchmade_multiplayer_kills(long * out_value) const
    {
        return false;
    }

protected:
    s_player_configuration m_player_configuration;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_CONFIGURATION_COMPONENT_BASE_H__

