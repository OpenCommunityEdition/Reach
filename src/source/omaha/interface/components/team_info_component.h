#pragma once
#ifndef __TEAM_INFO_COMPONENT_H__
#define __TEAM_INFO_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_team_info_component :
    public c_cui_object_component
{
public:
    typedef c_enum_no_init<e_multiplayer_team, char, _multiplayer_team_none, k_network_multiplayer_team_maximum> t_multiplayer_team_enum;

    enum e_lookup_mode
    {
        _lookup_mode_rank = 0,
        _lookup_mode_team_index = 1,
    };

    c_team_info_component(void);
    c_team_info_component(c_team_info_component const & other);

    long get_team_count(void) const;
    long get_team_rank(void) const;
    void set_team_rank(long team_rank);
    t_multiplayer_team_enum get_team_index(void) const;
    void set_team_index(t_multiplayer_team_enum team_index);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    void update_teams(c_cui_update_context * update_context);
    static bool team_order_sort(void const * a, void const * b, void const * context);

private:
    long m_team_count;
    long m_team_rank;
    t_multiplayer_team_enum m_team_index;
    e_lookup_mode m_lookup_mode;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TEAM_INFO_COMPONENT_H__

