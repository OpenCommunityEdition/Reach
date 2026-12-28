#pragma once
#ifndef __LOADOUT_LIST_DATA_COMPONENT_H__
#define __LOADOUT_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\loadout_definition.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "foundation\baselib\datatypes\static_array.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_loadout_list_data_component :
    public c_cui_object_component
{
public:
    enum
    {
        k_maximum_loadouts = 16
    };

    c_loadout_list_data_component(void);
    c_loadout_list_data_component(c_loadout_list_data_component const & other);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> controller_index);

    long get_previous_loadout_index(void) const;
    long get_item_count(void) const;

    c_cui_string_id get_display_name(long element_index) const;
    c_cui_string_id get_primary_weapon_name(long element_index) const;
    long get_primary_weapon_sprite_frame(long element_index) const;
    c_cui_string_id get_secondary_weapon_name(long element_index) const;
    long get_secondary_weapon_sprite_frame(long element_index) const;
    c_cui_string_id get_equipment_name(long element_index) const;
    long get_equipment_sprite_frame(long element_index) const;
    c_cui_string_id get_vehicle_name(long element_index) const;
    long get_vehicle_sprite_frame(long element_index) const;
    long get_frag_grenade_count(long element_index) const;
    long get_plasma_grenade_count(long element_index) const;
    bool get_was_loadout_selected(long element_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    s_static_array<s_player_loadout_definition, k_maximum_loadouts> m_loadouts; // 0x38
    long m_item_count; // 0x3F8
    e_controller_index m_driving_controller_index; // 0x3FC
    long m_previous_loadout_index; // 0x400
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LOADOUT_LIST_DATA_COMPONENT_H__


