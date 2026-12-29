#pragma once
#ifndef __PGCR_MULTI_PLAYER_MEDAL_LIST_DATA_COMPONENT_H__
#define __PGCR_MULTI_PLAYER_MEDAL_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "interfacelib\mixed_grid_list_data_base.h"
#include "interfacelib\pgcr_campaign_data_component.h"
#include "omaha\game\player_rewards\player_commendation_definitions.h"
#include "omaha\game\players.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;
class c_game_results;

class c_pgcr_multi_player_medal_list_data_component :
    public c_mixed_grid_list_data_base
{
public:
    typedef c_enum<e_commendation_progression_level, char, k_commendation_progression_level_none, k_commendation_progression_level_count> t_commendation_level_enum;

    c_pgcr_multi_player_medal_list_data_component(void);
    c_pgcr_multi_player_medal_list_data_component(c_pgcr_multi_player_medal_list_data_component const & other);

    virtual long get_element_width_units(long element_index) const;
    virtual long get_element_selectable(long element_index) const;

    s_player_identifier get_player_identifier(void) const;
    void set_player_identifier(s_player_identifier const & player_identifier);

    long get_medal_count(void) const { return m_medal_count; }
    c_pgcr_campaign_data_component::t_award_type_enum get_medal_type(long index) const;
    bool get_medal_is_commendation(long index) const;
    bool get_medal_is_medal(long index) const;
    c_cui_string_id get_medal_name(long index) const;
    c_cui_string_id get_medal_description(long index) const;
    long get_medal_awarded_count(long index) const;
    t_commendation_level_enum get_medal_commendation_level(long index) const;
    short get_medal_commendation_medal_sprite_index(long index) const;
    short get_medal_commendation_game_type_sprite_index(long index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_items(c_cui_update_context * update_context);
    void clear_items(void);
    void add_player_commendations(long player_index, c_game_results const * game_results);
    void add_player_medals(long player_index, c_game_results const * game_results);

    s_static_array<c_pgcr_campaign_data_component::s_pgcr_player_commendation_or_medal, 256> m_medals; // 0x00038
    s_static_array<c_static_wchar_string<1024>, 256> m_names; // 0x01838
    s_static_array<c_static_wchar_string<1024>, 256> m_descriptions; // 0x81838
    long m_medal_count; // 0x101838
    s_player_identifier m_player_identifier; // 0x10183C
}; // 0x101844

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PGCR_MULTI_PLAYER_MEDAL_LIST_DATA_COMPONENT_H__

