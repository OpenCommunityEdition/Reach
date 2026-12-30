#pragma once
#ifndef __PGCR_MULTI_PLAYER_WEAPON_LIST_DATA_COMPONENT_H__
#define __PGCR_MULTI_PLAYER_WEAPON_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\players.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\objects\damage_reporting.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_pgcr_multi_player_weapon_list_data_component :
    public c_cui_object_component
{
public:
    typedef c_enum_no_init<e_damage_reporting_type, unsigned char, 0, k_damage_reporting_type_count> t_weapon_type;

    c_pgcr_multi_player_weapon_list_data_component(void);
    c_pgcr_multi_player_weapon_list_data_component(c_pgcr_multi_player_weapon_list_data_component const & other);

    s_player_identifier get_player_identifier(void) const;
    void set_player_identifier(s_player_identifier const & identifier);
    long get_item_count(void) const { return m_item_count; }
    t_weapon_type get_weapon_type(long item_index) const;
    wchar_t const * get_weapon_name(long item_index) const;
    long get_weapon_kills(long item_index) const;
    long get_weapon_image_index(long item_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_items(c_cui_update_context * update_context);
    void clear_items(void);
    void add_item(e_damage_reporting_type weapon_type);

    s_static_array<e_damage_reporting_type, k_damage_reporting_type_count> m_items;
    s_static_array<c_static_wchar_string<1024>, k_damage_reporting_type_count> m_weapon_names;
    long m_item_count;
    s_player_identifier m_player_identifier;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PGCR_MULTI_PLAYER_WEAPON_LIST_DATA_COMPONENT_H__

