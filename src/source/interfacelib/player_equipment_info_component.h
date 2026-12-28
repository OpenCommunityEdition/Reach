#pragma once
#ifndef __PLAYER_EQUIPMENT_INFO_COMPONENT_H__
#define __PLAYER_EQUIPMENT_INFO_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_player_equipment_info_component :
    public c_cui_object_component
{
public:
    typedef c_enum<e_controller_index, short, k_no_controller, 255> t_controller_index_enum;

    c_player_equipment_info_component(void);
    c_player_equipment_info_component(c_player_equipment_info_component const & other);

    t_controller_index_enum get_driving_controller_index(void) const;
    void set_driving_controller_index(t_controller_index_enum driving_controller_index);

    c_cui_string_id get_primary_weapon_name(void) const;
    c_cui_string_id get_primary_weapon_description(void) const;
    long get_primary_weapon_sprite_frame(void) const { return m_primary_weapon_sprite_frame; }

    c_cui_string_id get_secondary_weapon_name(void) const;
    c_cui_string_id get_secondary_weapon_description(void) const;
    long get_secondary_weapon_sprite_frame(void) const { return m_secondary_weapon_sprite_frame; }

    c_cui_string_id get_equipment_name(void) const;
    c_cui_string_id get_equipment_description(void) const;
    long get_equipment_sprite_frame(void) const { return m_equipment_sprite_frame; }

    c_cui_string_id get_vehicle_name(void) const;
    c_cui_string_id get_vehicle_description(void) const;
    long get_vehicle_sprite_frame(void) const { return m_vehicle_sprite_frame; }

    long get_frag_grenade_count(void) const { return m_frag_grenade_count; }
    long get_plasma_grenade_count(void) const { return m_plasma_grenade_count; }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    e_controller_index m_driving_controller_index;
    long m_primary_weapon_name;
    long m_primary_weapon_description;
    long m_primary_weapon_sprite_frame;
    long m_secondary_weapon_name;
    long m_secondary_weapon_description;
    long m_secondary_weapon_sprite_frame;
    long m_equipment_name;
    long m_equipment_description;
    long m_equipment_sprite_frame;
    long m_vehicle_name;
    long m_vehicle_description;
    long m_vehicle_sprite_frame;
    long m_frag_grenade_count;
    long m_plasma_grenade_count;
    bool m_is_frag_grenade_active;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_EQUIPMENT_INFO_COMPONENT_H__

