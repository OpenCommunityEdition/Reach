/* ---------- headers */

#include "interfacelib\player_equipment_info_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\multiplayer_object_list_definitions.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\players.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\objects\objects.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

enum
{
    k_player_equipment_info_component_type_name = 0x00100103,
    k_player_equipment_info_component_category = 13,

    k_property_driving_controller_index = 0x000E01F0,
    k_property_primary_weapon_name = 0x000E0516,
    k_property_primary_weapon_description = 0x000E0518,
    k_property_secondary_weapon_name = 0x000E0588,
    k_property_secondary_weapon_description = 0x000E058A,
    k_property_equipment_name = 0x000E0202,
    k_property_equipment_description = 0x000E0203,
    k_property_vehicle_name = 0x000E0680,
    k_property_vehicle_description = 0x000E0681,
    k_property_frag_grenade_count = 0x000E0254,
    k_property_plasma_grenade_count = 0x000E0483,
    k_property_primary_weapon_sprite_frame = 0x000E0519,
    k_property_secondary_weapon_sprite_frame = 0x000E058B,
    k_property_equipment_sprite_frame = 0x000E0204,
    k_property_vehicle_sprite_frame = 0x000E0682,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_player_equipment_info_component_properties[] =
{
    {
        { k_property_driving_controller_index, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_equipment_info_component, c_player_equipment_info_component::t_controller_index_enum, &c_player_equipment_info_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_player_equipment_info_component, c_player_equipment_info_component::t_controller_index_enum, &c_player_equipment_info_component::set_driving_controller_index>,
    },
    {
        { k_property_primary_weapon_name, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_equipment_info_component, c_cui_string_id, &c_player_equipment_info_component::get_primary_weapon_name>,
        NULL,
    },
    {
        { k_property_primary_weapon_description, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_equipment_info_component, c_cui_string_id, &c_player_equipment_info_component::get_primary_weapon_description>,
        NULL,
    },
    {
        { k_property_secondary_weapon_name, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_equipment_info_component, c_cui_string_id, &c_player_equipment_info_component::get_secondary_weapon_name>,
        NULL,
    },
    {
        { k_property_secondary_weapon_description, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_equipment_info_component, c_cui_string_id, &c_player_equipment_info_component::get_secondary_weapon_description>,
        NULL,
    },
    {
        { k_property_equipment_name, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_equipment_info_component, c_cui_string_id, &c_player_equipment_info_component::get_equipment_name>,
        NULL,
    },
    {
        { k_property_equipment_description, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_equipment_info_component, c_cui_string_id, &c_player_equipment_info_component::get_equipment_description>,
        NULL,
    },
    {
        { k_property_vehicle_name, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_equipment_info_component, c_cui_string_id, &c_player_equipment_info_component::get_vehicle_name>,
        NULL,
    },
    {
        { k_property_vehicle_description, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_equipment_info_component, c_cui_string_id, &c_player_equipment_info_component::get_vehicle_description>,
        NULL,
    },
    {
        { k_property_frag_grenade_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_equipment_info_component, long, &c_player_equipment_info_component::get_frag_grenade_count>,
        NULL,
    },
    {
        { k_property_plasma_grenade_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_equipment_info_component, long, &c_player_equipment_info_component::get_plasma_grenade_count>,
        NULL,
    },
    {
        { k_property_primary_weapon_sprite_frame, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_equipment_info_component, long, &c_player_equipment_info_component::get_primary_weapon_sprite_frame>,
        NULL,
    },
    {
        { k_property_secondary_weapon_sprite_frame, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_equipment_info_component, long, &c_player_equipment_info_component::get_secondary_weapon_sprite_frame>,
        NULL,
    },
    {
        { k_property_equipment_sprite_frame, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_equipment_info_component, long, &c_player_equipment_info_component::get_equipment_sprite_frame>,
        NULL,
    },
    {
        { k_property_vehicle_sprite_frame, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_equipment_info_component, long, &c_player_equipment_info_component::get_vehicle_sprite_frame>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_player_equipment_info_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_object_component>::get()),
    k_player_equipment_info_component_type_name,
    k_player_equipment_info_component_category,
    cui_component_create<c_player_equipment_info_component>,
    cui_component_clone<c_player_equipment_info_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_player_equipment_info_component>::g_instance(
    g_player_equipment_info_component_properties,
    sizeof(g_player_equipment_info_component_properties) / sizeof(g_player_equipment_info_component_properties[0]));

/* ---------- public code */

c_player_equipment_info_component::c_player_equipment_info_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_player_equipment_info_component>::get(),
        c_cui_class_property_table<c_player_equipment_info_component>::get_instance()),
    m_driving_controller_index(k_no_controller),
    m_primary_weapon_name(k_string_id_invalid),
    m_primary_weapon_description(k_string_id_invalid),
    m_primary_weapon_sprite_frame(NONE),
    m_secondary_weapon_name(k_string_id_invalid),
    m_secondary_weapon_description(k_string_id_invalid),
    m_secondary_weapon_sprite_frame(NONE),
    m_equipment_name(k_string_id_invalid),
    m_equipment_description(k_string_id_invalid),
    m_equipment_sprite_frame(NONE),
    m_vehicle_name(k_string_id_invalid),
    m_vehicle_description(k_string_id_invalid),
    m_vehicle_sprite_frame(NONE),
    m_frag_grenade_count(0),
    m_plasma_grenade_count(0),
    m_is_frag_grenade_active(true)
{
}

c_player_equipment_info_component::c_player_equipment_info_component(c_player_equipment_info_component const & other) :
    c_cui_object_component(other),
    m_driving_controller_index(other.m_driving_controller_index),
    m_primary_weapon_name(other.m_primary_weapon_name),
    m_primary_weapon_description(other.m_primary_weapon_description),
    m_primary_weapon_sprite_frame(other.m_primary_weapon_sprite_frame),
    m_secondary_weapon_name(other.m_secondary_weapon_name),
    m_secondary_weapon_description(other.m_secondary_weapon_description),
    m_secondary_weapon_sprite_frame(other.m_secondary_weapon_sprite_frame),
    m_equipment_name(other.m_equipment_name),
    m_equipment_description(other.m_equipment_description),
    m_equipment_sprite_frame(other.m_equipment_sprite_frame),
    m_vehicle_name(other.m_vehicle_name),
    m_vehicle_description(other.m_vehicle_description),
    m_vehicle_sprite_frame(other.m_vehicle_sprite_frame),
    m_frag_grenade_count(other.m_frag_grenade_count),
    m_plasma_grenade_count(other.m_plasma_grenade_count),
    m_is_frag_grenade_active(other.m_is_frag_grenade_active)
{
}

c_player_equipment_info_component::t_controller_index_enum c_player_equipment_info_component::get_driving_controller_index(void) const
{
    return t_controller_index_enum(m_driving_controller_index);
}

void c_player_equipment_info_component::set_driving_controller_index(t_controller_index_enum driving_controller_index)
{
    m_driving_controller_index = driving_controller_index;
}

c_cui_string_id c_player_equipment_info_component::get_primary_weapon_name(void) const
{
    return c_cui_string_id(m_primary_weapon_name);
}

c_cui_string_id c_player_equipment_info_component::get_primary_weapon_description(void) const
{
    return c_cui_string_id(m_primary_weapon_description);
}

c_cui_string_id c_player_equipment_info_component::get_secondary_weapon_name(void) const
{
    return c_cui_string_id(m_secondary_weapon_name);
}

c_cui_string_id c_player_equipment_info_component::get_secondary_weapon_description(void) const
{
    return c_cui_string_id(m_secondary_weapon_description);
}

c_cui_string_id c_player_equipment_info_component::get_equipment_name(void) const
{
    return c_cui_string_id(m_equipment_name);
}

c_cui_string_id c_player_equipment_info_component::get_equipment_description(void) const
{
    return c_cui_string_id(m_equipment_description);
}

c_cui_string_id c_player_equipment_info_component::get_vehicle_name(void) const
{
    return c_cui_string_id(m_vehicle_name);
}

c_cui_string_id c_player_equipment_info_component::get_vehicle_description(void) const
{
    return c_cui_string_id(m_vehicle_description);
}

/* ---------- private code */

void c_player_equipment_info_component::do_update(c_cui_update_context * update_context)
{
    m_primary_weapon_name = k_string_id_invalid;
    m_primary_weapon_description = k_string_id_invalid;
    m_primary_weapon_sprite_frame = NONE;
    m_secondary_weapon_name = k_string_id_invalid;
    m_secondary_weapon_description = k_string_id_invalid;
    m_secondary_weapon_sprite_frame = NONE;
    m_equipment_name = k_string_id_invalid;
    m_equipment_description = k_string_id_invalid;
    m_equipment_sprite_frame = NONE;
    m_vehicle_name = k_string_id_invalid;
    m_vehicle_description = k_string_id_invalid;
    m_vehicle_sprite_frame = NONE;
    m_frag_grenade_count = 0;
    m_plasma_grenade_count = 0;
    m_is_frag_grenade_active = true;

    if (VALID_INDEX(m_driving_controller_index, k_number_of_controllers))
    {
        s_multiplayer_object_type_list const * type_list = try_and_get_global_multiplayer_object_type_list();
        {
            long player_index = player_mapping_get_player_by_input_controller(m_driving_controller_index);
            if (type_list != NULL && player_index != NONE)
            {
                player_datum const * player = player_get(player_index);
                if (player->unit_index != NONE)
                {
                    long secondary_weapon_index;
                    {
                    long primary_weapon_index;
                    {
                    long unit_index = player->unit_index;
                    unit_datum const * unit = unit_get(unit_index);
                    s_multiplayer_object_collection_entry const * entry;
                    primary_weapon_index = unit_inventory_get_weapon(unit_index, unit_get_const(unit_index)->unit.current_weapon_set.weapon_indices[0]);
                    if (primary_weapon_index != NONE)
                    {
                        object_datum const * weapon = static_cast<object_datum const *>(object_get_and_verify_type(primary_weapon_index, _object_type_mask_weapon));
                        if (weapon->object.definition_index != NONE)
                        {
                            m_primary_weapon_name = type_list->find_multiplayer_weapon_name_by_tag_index(weapon->object.definition_index);
                            entry = type_list->find_multiplayer_weapon_object_collection_entry_by_tag_index(weapon->object.definition_index);
                            if (entry != NULL)
                            {
                                m_primary_weapon_description = entry->unknown_4;
                                m_primary_weapon_sprite_frame = entry->loadout_menu_sprite_frame;
                            }
                        }
                    }

                    secondary_weapon_index = unit_get_current_backpack_weapon(unit_index);
                    if (secondary_weapon_index != NONE)
                    {
                        object_datum const * weapon = static_cast<object_datum const *>(object_get_and_verify_type(secondary_weapon_index, _object_type_mask_weapon));
                        if (weapon->object.definition_index != NONE)
                        {
                            m_secondary_weapon_name = type_list->find_multiplayer_weapon_name_by_tag_index(weapon->object.definition_index);
                            entry = type_list->find_multiplayer_weapon_object_collection_entry_by_tag_index(weapon->object.definition_index);
                            if (entry != NULL)
                            {
                                m_secondary_weapon_description = entry->unknown_4;
                                m_secondary_weapon_sprite_frame = entry->loadout_menu_sprite_frame;
                            }
                        }
                    }

                    if (unit->unit.equipment_object_index != NONE)
                    {
                        object_datum const * equipment = static_cast<object_datum const *>(object_get_and_verify_type(unit->unit.equipment_object_index, _object_type_mask_equipment));
                        m_equipment_name = type_list->find_multiplayer_equipment_name_by_tag_index(equipment->object.definition_index);
                        entry = type_list->find_multiplayer_equipment_object_collection_entry_by_tag_index(equipment->object.definition_index);
                        if (entry != NULL)
                        {
                            m_equipment_description = entry->unknown_4;
                            m_equipment_sprite_frame = entry->loadout_menu_sprite_frame;
                        }
                    }

                    if (unit->parent_object_index != NONE && unit->unit.parent_seat_index != NONE && object_is_vehicle(unit->parent_object_index))
                    {
                        object_datum const * vehicle = static_cast<object_datum const *>(object_get_and_verify_type(unit->parent_object_index, _object_type_mask_vehicle));
                        m_vehicle_name = type_list->find_multiplayer_vehicle_name_by_tag_index(vehicle->object.definition_index);
                        entry = type_list->find_multiplayer_vehicle_object_collection_entry_by_tag_index(vehicle->object.definition_index);
                        if (entry != NULL)
                        {
                            m_vehicle_description = entry->unknown_4;
                            m_vehicle_sprite_frame = entry->loadout_menu_sprite_frame;
                        }
                    }

                    m_frag_grenade_count = unit_get_grenade_count(unit_index, _unit_grenade_type_frag);
                    m_plasma_grenade_count = unit_get_grenade_count(unit_index, _unit_grenade_type_plasma);
                    m_is_frag_grenade_active = unit_get_current_grenade_type(unit_index) == _unit_grenade_type_frag;
                    }
                    }
                }
            }
        }
    }
}
