#pragma once
#ifndef __EXIT_EXPERIENCE_PIPE_COMPONENT_H__
#define __EXIT_EXPERIENCE_PIPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_configuration.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\math\color_math.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_screen_pipe.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_exit_experience_pipe :
    public c_cui_screen_pipe
{
public:
    enum e_state
    {
        _state_none = 0,
        _state_game_complete = 1,
        _state_time_spent = 2,
        _state_winning = 3,
        _state_hopper = 4,
        _state_invasion = 5,
        _state_commendation = 6,
        _state_unused_7 = 7,
        _state_challenge = 8,
        _state_achievement = 9,
        _state_jackpot = 10,
        _state_heat = 11,
        _state_summary = 12,
        _state_sub_rank_up = 13,
        _state_rank_up = 14,
        _state_complete = 15,
        k_state_count = 16,
    };

    c_exit_experience_pipe(void);

    void update(c_cui_update_context * update_context);
    unsigned long get_last_update_time(void);
    void set_go_to_next_item(void);
    void set_skip_to_end(void);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const
    {
        return m_driving_controller_index;
    }

    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> driving_controller_index)
    {
        m_driving_controller_index = driving_controller_index;
    }


    void get_player_primary_model_tint_color(argb_color * out_color) const
    {
        *out_color = m_player_primary_model_tint_color;
    }

    void get_player_secondary_model_tint_color(argb_color * out_color) const
    {
        *out_color = m_player_secondary_model_tint_color;
    }

    void get_player_tertiary_model_tint_color(argb_color * out_color) const
    {
        *out_color = m_player_tertiary_model_tint_color;
    }

    void get_player_quaternary_model_tint_color(argb_color * out_color) const
    {
        *out_color = m_player_quaternary_model_tint_color;
    }

    s_player_configuration const * get_player_configuration(void) const
    {
        return &m_player_configuration;
    }

    long get_item_count(void) const
    {
        return m_item_count;
    }

    long get_visible_item_count(void) const;

    c_enum<e_state, unsigned char, 0, k_state_count> get_current_state(void) const
    {
        return c_enum<e_state, unsigned char, 0, k_state_count>(static_cast<e_state>(m_current_item_index));
    }

    s_tag_reference get_current_sound_reference(void) const
    {
        return m_current_sound_reference;
    }

    c_cui_string_id get_item_name(long index) const
    {
        return c_cui_string_id(m_items[index].name);
    }

    long get_item_value(long index) const
    {
        return m_items[index].value;
    }

    c_enum<e_state, unsigned char, 0, k_state_count> get_item_bonus_type(long index) const
    {
        return c_enum<e_state, unsigned char, 0, k_state_count>(*reinterpret_cast<e_state const *>(&m_items[index].bonus_type));
    }

    long get_commendation_count(void) const
    {
        return m_commendation_count;
    }

    c_cui_string_id get_commendation_name(long index) const
    {
        return c_cui_string_id(m_commendations[index].name);
    }

    long get_commendation_previous_value(long index) const
    {
        return m_commendations[index].previous_value;
    }

    long get_commendation_new_value(long index) const
    {
        return m_commendations[index].new_value;
    }

    long get_challenge_count(void) const
    {
        return m_challenge_count;
    }

    c_cui_string_id get_challenge_name(long index) const
    {
        return c_cui_string_id(m_challenges[index].name);
    }

    long get_challenge_value(long index) const
    {
        return m_challenges[index].value;
    }

    long get_achievements_count(void) const
    {
        return m_achievements_count;
    }

    long get_cookies_total(void) const
    {
        return m_cookies_total;
    }

    long get_cookies_previous_value(void) const
    {
        return m_cookies_previous_value;
    }

    long get_cookies_new_value(void) const
    {
        return m_cookies_new_value;
    }

    long get_credits_previous_value(void) const
    {
        return m_credits_previous_value;
    }

    long get_credits_new_value(void) const
    {
        return m_credits_new_value;
    }

    c_cui_string_id get_went_to_next_item_event_name(void) const
    {
        return c_cui_string_id(m_went_to_next_item_event_name);
    }

    c_cui_string_id get_rank_increased_event_name(void) const
    {
        return c_cui_string_id(m_rank_increased_event_name);
    }

    c_cui_string_id get_subrank_increased_event_name(void) const
    {
        return c_cui_string_id(m_subrank_increased_event_name);
    }

    bool is_complete(void) const
    {
        return m_complete;
    }

    s_tag_reference get_counting_sound_reference(void) const
    {
        return m_counting_sound_reference;
    }

private:
    void clear_items(void);
    void add_item(
        long title_string_id,
        long cookie_amount,
        c_enum<e_state, unsigned char, _state_none, k_state_count, s_default_enum_string_resolver> state,
        s_tag_reference const & sound);
    void add_commendation(long name, long previous_progress, long current_progress);
    void add_challenge(long name, long cookie_reward);

    struct s_item
    {
        long name;
        long value;
        e_state bonus_type;
        s_tag_reference sound_reference;
    };

    struct s_commendation
    {
        long name;
        long previous_value;
        long new_value;
        long reserved;
    };

    struct s_challenge
    {
        long name;
        long value;
    };

    enum
    {
        k_max_items = 16,
        k_max_commendations = 8,
        k_max_challenges = 10,
    };

    long m_item_count;
    long m_visible_item_count;
    long m_current_item_index;
    s_item m_items[k_max_items];
    long m_commendation_count;
    s_commendation m_commendations[k_max_commendations];
    long m_challenge_count;
    s_challenge m_challenges[k_max_challenges];
    long m_achievements_count;
    long m_cookies_total;
    long m_cookies_previous_value;
    long m_cookies_new_value;
    long m_credits_previous_value;
    long m_credits_new_value;
    union
    {
        long m_is_matchmade_game;
    unsigned long m_last_update_time;
    };
    e_controller_index m_driving_controller_index;
    bool m_test_mode;
    bool m_skip_animation;
    bool m_complete;
    s_tag_reference m_counting_sound_reference;
    s_tag_reference m_current_sound_reference;
    bool m_go_to_next_item;
    bool m_skip_to_end;
    long m_went_to_next_item_event_name;
    long m_rank_increased_event_name;
    long m_subrank_increased_event_name;
    union
    {
        unsigned long m_last_update_milliseconds;
    long m_challenge_completed_event_name;
    };
    s_player_configuration m_player_configuration;
    argb_color m_player_primary_model_tint_color;
    argb_color m_player_secondary_model_tint_color;
    argb_color m_player_tertiary_model_tint_color;
    argb_color m_player_quaternary_model_tint_color;
};

class c_exit_experience_pipe_component :
    public c_screen_pipe_component
{
public:
    c_exit_experience_pipe_component(void);
    c_exit_experience_pipe_component(c_exit_experience_pipe_component const & other);

    c_exit_experience_pipe * get_pipe(void) const;

    void set_go_to_next_item(bool go_to_next_item)
    {
        m_go_to_next_item = go_to_next_item;
    }

    void set_skip_to_end(bool skip_to_end)
    {
        m_skip_to_end = skip_to_end;
    }

private:
    virtual void do_update(c_cui_update_context * update_context);
    virtual c_cui_screen_pipe * do_create_pipe(void);

    bool m_go_to_next_item;
    bool m_skip_to_end;
};

/* ---------- prototypes */

inline long c_exit_experience_pipe::get_visible_item_count(void) const
{
    return int_min(m_visible_item_count, m_item_count);
}

/* ---------- globals */

/* ---------- public code */

#endif // __EXIT_EXPERIENCE_PIPE_COMPONENT_H__


