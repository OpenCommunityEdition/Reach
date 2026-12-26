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

class c_game_options_component_base : public c_cui_object_component
{
public:
    struct s_game_option
    {
        long option_id;
        bool enabled;
    };

    long get_item_count(void) const;
    long get_item_option_id(long item_index) const;
    bool get_item_enabled(long item_index) const;
    bool are_teams_enabled(void) const;
    void set_teams_enabled(bool teams_enabled);
    long get_score_to_win(void) const;
    void set_score_to_win(long score_to_win);

protected:
    virtual void do_update(c_cui_update_context *context);
    void update_items(void);

    s_static_array<s_game_option, k_maximum_game_options> m_options; // 0x38
    long m_item_count; // 0xB8
    c_cui_component *m_pipe_component; // 0xBC
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_OPTIONS_COMPONENT_BASE_H__
