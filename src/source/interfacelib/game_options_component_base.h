#pragma once
#ifndef __GAME_OPTIONS_COMPONENT_BASE_H__
#define __GAME_OPTIONS_COMPONENT_BASE_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

enum
{
    k_maximum_game_options = 16,
};

/* ---------- definitions */

class c_cui_update_context;
class c_screen_pipe_component;

class c_game_options_component_base : public c_cui_object_component
{
public:
    struct s_game_option
    {
        long option_id;
        bool enabled;
    };

    c_game_options_component_base(c_game_options_component_base const & other);
    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);
    long get_item_count(void) const;
    long get_item_option_id(long item_index) const;
    bool get_item_enabled(long item_index) const;
    bool are_teams_enabled(void) const;
    void set_teams_enabled(bool teams_enabled);
    long get_score_to_win(void) const;
    void set_score_to_win(long score_to_win);

protected:
    c_game_options_component_base(s_cui_component_description const * description, c_cui_object_property_table * property_table);

    virtual void do_update(c_cui_update_context *context);
    void update_items(void);

    s_static_array<s_game_option, k_maximum_game_options> m_options; // 0x38
    long m_item_count; // 0xB8
    c_cui_component *m_pipe_component; // 0xBC
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_game_options_component_base::c_game_options_component_base(s_cui_component_description const *description, c_cui_object_property_table *property_table) :
    c_cui_object_component(description, property_table),
    m_item_count(0),
    m_pipe_component(NULL)
{
}

inline c_game_options_component_base::c_game_options_component_base(c_game_options_component_base const &other) :
    c_cui_object_component(other),
    m_options(other.m_options),
    m_item_count(other.m_item_count),
    m_pipe_component(other.m_pipe_component)
{
}

inline c_screen_pipe_component *c_game_options_component_base::get_pipe_component(void) const
{
    return (c_screen_pipe_component *)m_pipe_component;
}

inline void c_game_options_component_base::set_pipe_component(c_screen_pipe_component *pipe_component)
{
    m_pipe_component = (c_cui_component *)pipe_component;
}

#endif // __GAME_OPTIONS_COMPONENT_BASE_H__
