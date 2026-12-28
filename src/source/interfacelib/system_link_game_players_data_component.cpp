/* ---------- headers */

#include "interfacelib\system_link_game_players_data_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_network_search.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template c_cui_component * cui_component_create<c_system_link_game_players_data_component>(void);
template c_cui_component * cui_component_clone<c_system_link_game_players_data_component>(c_cui_component const *);

template bool cui_get_scalar_property_by_return_value<
    c_system_link_game_players_data_component,
    long,
    &c_system_link_game_players_data_component::get_available_squad_index>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_system_link_game_players_data_component,
    long,
    &c_system_link_game_players_data_component::set_available_squad_index>(void *, long, s_cui_property_value const *);

template bool cui_get_scalar_property_by_return_value<
    c_system_link_game_players_data_component,
    long,
    &c_system_link_game_players_data_component::get_item_count>(void const *, long, s_cui_property_value *);

template long cui_object_component_get_property_element_count<
    c_system_link_game_players_data_component,
    &c_system_link_game_players_data_component::get_item_count>(void const *);

template bool cui_get_array_property_element_by_return_value<
    c_system_link_game_players_data_component,
    wchar_t const *,
    &c_system_link_game_players_data_component::get_item_count,
    &c_system_link_game_players_data_component::get_item_name>(void const *, long, s_cui_property_value *);

static s_cui_object_property_table_entry g_system_link_game_players_data_component_properties[] =
{
    {
        { 0x000E0037, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_system_link_game_players_data_component,
            long,
            &c_system_link_game_players_data_component::get_available_squad_index>,
        cui_set_scalar_property_by_value<
            c_system_link_game_players_data_component,
            long,
            &c_system_link_game_players_data_component::set_available_squad_index>
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_system_link_game_players_data_component,
            long,
            &c_system_link_game_players_data_component::get_item_count>,
        0
    },
    {
        { 0x000E036B, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<
            c_system_link_game_players_data_component,
            &c_system_link_game_players_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_system_link_game_players_data_component,
            wchar_t const *,
            &c_system_link_game_players_data_component::get_item_count,
            &c_system_link_game_players_data_component::get_item_name>,
        0
    }
};

c_cui_object_property_table c_cui_class_property_table<c_system_link_game_players_data_component>::g_instance(
    g_system_link_game_players_data_component_properties,
    sizeof(g_system_link_game_players_data_component_properties) / sizeof(g_system_link_game_players_data_component_properties[0]));

/* ---------- public code */

c_system_link_game_players_data_component::c_system_link_game_players_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_system_link_game_players_data_component>::get(),
        c_cui_class_property_table<c_system_link_game_players_data_component>::get_instance()),
    m_available_squad_index(NONE),
    m_players()
{
}

c_system_link_game_players_data_component::c_system_link_game_players_data_component(c_system_link_game_players_data_component const & other) :
    c_cui_object_component(other),
    m_available_squad_index(other.m_available_squad_index),
    m_players(other.m_players)
{
}

/* ---------- private code */

void c_system_link_game_players_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    m_players.clear();
    if (m_available_squad_index != NONE)
    {
        s_network_session_status_data const * status = user_interface_available_squad_get_status(m_available_squad_index);
        if (status)
        {
            for (int i = 0; i < status->game_details.player_count; ++i)
            {
                m_players.add_element() = status->game_details.players[i];
            }
        }
    }
}
