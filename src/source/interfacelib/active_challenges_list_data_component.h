#pragma once
#ifndef __ACTIVE_CHALLENGES_LIST_DATA_COMPONENT_H__
#define __ACTIVE_CHALLENGES_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\challenges\challenge_definition_iterator.h"
#include "omaha\game\challenges\challenges.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_active_challenges_list_data_component :
    public c_cui_object_component
{
public:
    typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;
    typedef c_enum<e_challenge_category, char, _challenge_category_bounties, k_challenge_category_count> t_challenge_category_enum;

    c_active_challenges_list_data_component(void);

    t_controller_index_enum get_driving_controller_index(void) const
    {
        return t_controller_index_enum(m_driving_controller_index);
    }

    void set_driving_controller_index(t_controller_index_enum controller_index)
    {
        m_driving_controller_index = controller_index;
    }

    long get_item_count(void) const
    {
        return m_active_challenge_count;
    }

    c_cui_string_id get_challenge_name(long index) const;
    c_cui_string_id get_challenge_display_string(long index) const;
    c_cui_string_id get_challenge_display_name(long index) const;
    c_cui_string_id get_challenge_display_description(long index) const;
    t_challenge_category_enum get_challenge_category(long index) const;
    long get_required_progress(long index) const;
    long get_current_progress(long index) const;
    long get_cookie_reward(long index) const;
    float get_completion_percent(long index) const;
    bool get_is_challenge_completed(long index) const;
    bool get_is_challenge_active(long index) const;
    c_cui_string_id get_level_name(long index) const;
    long get_minimum_score(long index) const;
    long get_maximum_level_completion_seconds(long index) const;
    long get_maximum_player_death_count(long index) const;
    s_active_challenge * get_challenge_info(long index);

    bool get_is_daily_challenge(long index) const
    {
        return test_challenge_set(index, _challenge_set_daily);
    }

    bool get_is_weekly_challenge(long index) const
    {
        return test_challenge_set(index, _challenge_set_weekly);
    }

    bool get_is_game_type_campaign(long index) const
    {
        return test_game_type(index, _game_type_campaign);
    }

    bool get_is_game_type_firefight(long index) const
    {
        return test_game_type(index, _game_type_firefight);
    }

    bool get_is_game_type_multiplayer(long index) const
    {
        return test_game_type(index, _game_type_multiplayer);
    }

    bool get_is_game_activity_type_matchmaking(long index) const
    {
        return test_game_activity_type(index, _game_activity_type_matchmaking);
    }

    bool get_is_game_activity_type_custom(long index) const
    {
        return test_game_activity_type(index, _game_activity_type_custom_game);
    }

    bool get_is_game_player_count_any(long index) const
    {
        return test_game_player_count(index, _game_type_player_count_any);
    }

    bool get_is_game_player_count_1(long index) const
    {
        return test_game_player_count(index, _game_type_player_count_solo);
    }

    bool get_is_game_player_count_4(long index) const
    {
        return test_game_player_count(index, _game_type_player_count_four_players);
    }

    bool get_is_game_player_count_greater_than_1(long index) const
    {
        return test_game_player_count(index, _game_type_player_count_coop);
    }

    bool get_is_difficulty_easy(long index) const
    {
        return test_difficulty(index, _campaign_difficulty_level_easy);
    }

    bool get_is_difficulty_normal(long index) const
    {
        return test_difficulty(index, _campaign_difficulty_level_normal);
    }

    bool get_is_difficulty_heroic(long index) const
    {
        return test_difficulty(index, _campaign_difficulty_level_hard);
    }

    bool get_is_difficulty_legendary(long index) const
    {
        return test_difficulty(index, _campaign_difficulty_level_impossible);
    }

    bool get_is_skull_iron(long index) const
    {
        return test_skull(index, _skull_iron);
    }

    bool get_is_skull_black_eye(long index) const
    {
        return test_skull(index, _skull_black_eye);
    }

    bool get_is_skull_tough_luck(long index) const
    {
        return test_skull(index, _skull_tough_luck);
    }

    bool get_is_skull_catch(long index) const
    {
        return test_skull(index, _skull_catch);
    }

    bool get_is_skull_fog(long index) const
    {
        return test_skull(index, _skull_fog);
    }

    bool get_is_skull_famine(long index) const
    {
        return test_skull(index, _skull_famine);
    }

    bool get_is_skull_thunderstorm(long index) const
    {
        return test_skull(index, _skull_thunderstorm);
    }

    bool get_is_skull_tilt(long index) const
    {
        return test_skull(index, _skull_tilt);
    }

    bool get_is_skull_mythic(long index) const
    {
        return test_skull(index, _skull_mythic);
    }

    bool get_is_skull_assasin(long index) const
    {
        return test_skull(index, _skull_assassin);
    }

    bool get_is_skull_blind(long index) const
    {
        return test_skull(index, _skull_blind);
    }

    bool get_is_skull_superman(long index) const
    {
        return test_skull(index, _skull_superman);
    }

    bool get_is_skull_grunt_birthday_party(long index) const
    {
        return test_skull(index, _skull_birthday_party);
    }

    bool get_is_skull_daddy(long index) const
    {
        return test_skull(index, _skull_daddy);
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    enum
    {
        k_maximum_active_challenges = 2 * k_maximum_active_challenges_per_set
    };

    bool test_challenge_set(long index, e_challenge_set challenge_set) const;
    bool test_game_type(long index, e_game_type game_type) const;
    bool test_game_activity_type(long index, e_game_activity_type activity_type) const;
    bool test_game_player_count(long index, e_game_type_player_count player_count) const;
    bool test_difficulty(long index, e_campaign_difficulty_level difficulty) const;
    bool test_skull(long index, e_game_skulls skull) const;

    s_static_array<s_active_challenge, k_maximum_active_challenges> m_active_challenges;
    long m_active_challenge_count;
    e_controller_index m_driving_controller_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ACTIVE_CHALLENGES_LIST_DATA_COMPONENT_H__


