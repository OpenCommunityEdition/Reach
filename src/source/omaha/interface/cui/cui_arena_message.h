#pragma once
#ifndef __CUI_ARENA_MESSAGE_H__
#define __CUI_ARENA_MESSAGE_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_screen_pipe.h"
#include "omaha\interface\cui\cui_screen_reference.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum
{
    k_cui_arena_message_maximum_season_hopper_stats = 8,
};

/* ---------- definitions */

class c_cui_screen_manager;
struct s_cui_screen_parameters;

struct s_cui_arena_message_parameters
{
    struct s_season_hopper_stats
    {
        unsigned char m_data[0x3C];
        c_static_wchar_string<32> m_hopper_name;
    };

    e_controller_index m_controller_index;
    long m_season_index;
    long m_season_day;
    unsigned long m_season_end_timestamp;
    bool m_season_has_end;
    long m_season_remaining_days;
    long m_required_qualifying_daily_games_for_day_rating;
    long m_remaining_qualifying_daily_games_for_day_rating;
    long m_required_qualifying_days_for_tier;
    long m_remaining_qualifying_days_for_tier;
    c_static_wchar_string<32> m_current_hopper_name;
    long m_current_hopper_old_day_rating;
    long m_current_hopper_new_day_rating;
    short m_current_hopper_tier;
    short m_current_hopper_tier_percentile;
    long m_season_hopper_stats_count;
    s_season_hopper_stats m_season_hopper_stats[k_cui_arena_message_maximum_season_hopper_stats];
};

class c_cui_arena_message_parameters : public s_cui_arena_message_parameters
{
public:
    c_cui_arena_message_parameters(void);
    c_cui_arena_message_parameters(s_cui_arena_message_parameters const & parameters);
};

class c_cui_arena_message_pipe : public c_cui_screen_pipe
{
public:
    c_cui_arena_message_pipe(void);
    c_cui_arena_message_pipe(s_cui_arena_message_parameters const & parameters);

private:
    c_cui_arena_message_parameters m_parameters;
};

class c_cui_arena_message_screen_reference :
    public c_cui_screen_reference
{
public:
    bool create_by_tag_index(
        c_cui_screen_manager * screen_manager,
        long tag_index,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_arena_message_parameters const * arena_message_parameters);
    bool create_by_name(
        c_cui_screen_manager * screen_manager,
        long name,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_arena_message_parameters const * arena_message_parameters);

private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * data);
};

/* ---------- prototypes */

extern void cui_arena_message_parameters_set_defaults(s_cui_arena_message_parameters * parameters);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_ARENA_MESSAGE_H__
