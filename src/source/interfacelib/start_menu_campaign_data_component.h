#pragma once
#ifndef __START_MENU_CAMPAIGN_DATA_COMPONENT_H__
#define __START_MENU_CAMPAIGN_DATA_COMPONENT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_objectives.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_start_menu_campaign_data_component :
    public c_cui_object_component
{
public:
    typedef c_enum<e_campaign_difficulty_level, char, -1, k_campaign_difficulty_levels_count> t_difficulty_level_enum;
    typedef c_enum<e_campaign_metagame_scoring, char, _campaign_metagame_scoring_none, k_metagame_scoring_count> t_metagame_scoring_enum;
    typedef c_enum<e_objective_state, char, _objective_state_unavailable, k_objective_state_count> t_objective_state_enum;
    typedef c_flags<e_game_skulls, unsigned long, k_game_skulls_count> t_game_skulls_flags;

    struct s_start_menu_objective_state
    {
        e_objective_state state;
        long text_id;
    };

    c_start_menu_campaign_data_component(void);

    long get_campaign_map_id(void) const;
    wchar_t const * get_campaign_map_name(void) const;
    wchar_t const * get_campaign_map_description(void) const;
    t_difficulty_level_enum get_campaign_difficulty_level(void) const;
    c_cui_string_id get_campaign_difficulty_level_string(void) const;
    t_metagame_scoring_enum get_campaign_metagame_scoring(void) const;
    c_cui_string_id get_campaign_metagame_scoring_string(void) const;
    long get_game_skull_count(void) const;
    t_game_skulls_flags get_game_skulls(void) const;
    wchar_t const * get_campaign_primary_objective_string(void) const;
    long get_campaign_primary_objective_count(void) const;
    t_objective_state_enum get_campaign_primary_objective_state(long index) const;
    c_cui_string_id get_campaign_primary_objective_text_id(long index) const;
    wchar_t const * get_campaign_secondary_objective_string(void) const;
    long get_campaign_secondary_objective_count(void) const;
    t_objective_state_enum get_campaign_secondary_objective_state(long index) const;
    c_cui_string_id get_campaign_secondary_objective_text_id(long index) const;
    bool is_paused(void) const;
    c_cui_string_id get_pause_state(void) const;

private:
    virtual void do_update(c_cui_update_context * context);

    void update_once(void);
    void update_primary_objectives(void);
    void update_secondary_objectives(void);

    long m_campaign_map_id;
    wchar_t m_campaign_map_name[32];
    wchar_t m_campaign_map_description[128];
    c_static_wchar_string<1024> m_campaign_primary_objective_string;
    long m_campaign_primary_objective_count;
    s_static_array<s_start_menu_objective_state, k_maximum_objectives> m_campaign_primary_objectives;
    c_static_wchar_string<1024> m_campaign_secondary_objective_string;
    long m_campaign_secondary_objective_count;
    s_static_array<s_start_menu_objective_state, k_maximum_objectives> m_campaign_secondary_objectives;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __START_MENU_CAMPAIGN_DATA_COMPONENT_H__

