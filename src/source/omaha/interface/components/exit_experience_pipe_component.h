#pragma once
#ifndef __EXIT_EXPERIENCE_PIPE_COMPONENT_H__
#define __EXIT_EXPERIENCE_PIPE_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_exit_experience_pipe :
    public c_cui_screen_pipe
{
public:
    enum e_state
    {
        k_state_count = 16,
    };

    c_exit_experience_pipe(void);
    virtual ~c_exit_experience_pipe(void);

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

private:
    struct s_item
    {
        long name;
        long value;
        c_enum<e_state, unsigned char, static_cast<unsigned char>(0), k_state_count> bonus_type;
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
    unsigned long m_last_update_time;
    e_controller_index m_driving_controller_index;
};

class c_exit_experience_pipe_component :
    public c_screen_pipe_component
{
public:
    c_exit_experience_pipe_component(void);
    c_exit_experience_pipe_component(c_exit_experience_pipe_component const & other);
    virtual ~c_exit_experience_pipe_component(void);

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

/* ---------- globals */

/* ---------- public code */

#endif // __EXIT_EXPERIENCE_PIPE_COMPONENT_H__


