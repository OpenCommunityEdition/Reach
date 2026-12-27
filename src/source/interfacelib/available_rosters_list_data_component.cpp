/* ---------- headers */

#include "interfacelib\available_rosters_list_data_component.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_bool_property.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\networking\logic\network_party.h"
#include "omaha\networking\transport\transport.h"

/* ---------- constants */

typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;
typedef c_enum<c_available_rosters_list_data_component::e_roster, char, c_available_rosters_list_data_component::_roster_offline, c_available_rosters_list_data_component::k_roster_count> t_roster_enum;
typedef c_enum<e_gui_network_session_advertisement_mode, char, _gui_network_session_advertisement_mode_xbox_live_friends, k_gui_network_session_advertisement_mode_count> t_advertisement_mode_enum;
typedef c_enum<e_network_active_roster_mode, char, _network_active_roster_mode_none, k_network_active_roster_mode_count> t_active_roster_mode_enum;

static c_cui_long_property_enum_table::s_entry const k_item_name_enum_table_entries[] =
{
    { c_available_rosters_list_data_component::_roster_offline, 0x00080066 },
    { c_available_rosters_list_data_component::_roster_system_link, 0x00080067 },
    { c_available_rosters_list_data_component::_roster_xbox_live_friends, 0x00080068 },
    { c_available_rosters_list_data_component::_roster_xbox_live_party, 0x00080069 },
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table g_item_name_enum_table(
    k_item_name_enum_table_entries,
    NUMBEROF(k_item_name_enum_table_entries));

static s_cui_object_property_table_entry g_available_rosters_list_data_component_property_entries[] =
{
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_available_rosters_list_data_component, t_controller_index_enum, &c_available_rosters_list_data_component::get_controller_index>,
        cui_set_scalar_property_by_value<c_available_rosters_list_data_component, t_controller_index_enum, &c_available_rosters_list_data_component::set_controller_index>,
    },
    {
        { 0x000E032F, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_available_rosters_list_data_component, long, &c_available_rosters_list_data_component::get_item_count>,
        NULL,
    },
    {
        { 0x000E02ED, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_available_rosters_list_data_component, long, &c_available_rosters_list_data_component::get_initial_selected_item_index>,
        NULL,
    },
    {
        { 0x000E036B, _cui_property_type_long, 2, &g_item_name_enum_table },
        cui_object_component_get_property_element_count<c_available_rosters_list_data_component, &c_available_rosters_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_available_rosters_list_data_component, t_roster_enum, &c_available_rosters_list_data_component::get_item_count, &c_available_rosters_list_data_component::get_item_name>,
        NULL,
    },
    {
        { 0x000E033E, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_available_rosters_list_data_component, &c_available_rosters_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_available_rosters_list_data_component, bool, &c_available_rosters_list_data_component::get_item_count, &c_available_rosters_list_data_component::is_item_enabled>,
        NULL,
    },
    {
        { 0x000E000E, _cui_property_type_long, 2, &g_network_session_advertisement_mode_enum_table },
        cui_object_component_get_property_element_count<c_available_rosters_list_data_component, &c_available_rosters_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_available_rosters_list_data_component, t_advertisement_mode_enum, &c_available_rosters_list_data_component::get_item_count, &c_available_rosters_list_data_component::get_advertisement_mode>,
        NULL,
    },
    {
        { 0x000E0008, _cui_property_type_long, 2, &g_network_active_roster_mode_enum_table },
        cui_object_component_get_property_element_count<c_available_rosters_list_data_component, &c_available_rosters_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_available_rosters_list_data_component, t_active_roster_mode_enum, &c_available_rosters_list_data_component::get_item_count, &c_available_rosters_list_data_component::get_active_roster_mode>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_available_rosters_list_data_component>::g_instance =
{
    NULL,
    0x00100010,
    9,
    cui_component_create<c_available_rosters_list_data_component>,
    cui_component_clone<c_available_rosters_list_data_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_available_rosters_list_data_component>::g_instance(
    g_available_rosters_list_data_component_property_entries,
    NUMBEROF(g_available_rosters_list_data_component_property_entries));

/* ---------- public code */

c_available_rosters_list_data_component::s_item::s_item(
    e_roster name,
    e_gui_network_session_advertisement_mode advertisement_mode,
    e_network_active_roster_mode active_roster_mode,
    bool enabled) :
    name(name),
    advertisement_mode(advertisement_mode),
    active_roster_mode(active_roster_mode),
    enabled(enabled)
{
}

c_available_rosters_list_data_component::c_available_rosters_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_available_rosters_list_data_component>::get(),
        c_cui_class_property_table<c_available_rosters_list_data_component>::get_instance()),
    m_controller_index(k_no_controller),
    m_items(),
    m_initial_selected_item_index(-1)
{
}

c_available_rosters_list_data_component::c_available_rosters_list_data_component(
    c_available_rosters_list_data_component const & other) :
    c_cui_object_component(other),
    m_controller_index(other.m_controller_index),
    m_items(other.m_items),
    m_initial_selected_item_index(other.m_initial_selected_item_index)
{
}

t_controller_index_enum c_available_rosters_list_data_component::get_controller_index(void) const
{
    return m_controller_index;
}

void c_available_rosters_list_data_component::set_controller_index(t_controller_index_enum controller_index)
{
    m_controller_index = controller_index;
}

long c_available_rosters_list_data_component::get_item_count(void) const
{
    return m_items.size();
}

long c_available_rosters_list_data_component::get_initial_selected_item_index(void) const
{
    return m_initial_selected_item_index;
}

t_roster_enum c_available_rosters_list_data_component::get_item_name(long item_index) const
{
    return m_items[item_index].name;
}

bool c_available_rosters_list_data_component::is_item_enabled(long item_index) const
{
    return m_items[item_index].enabled;
}

t_advertisement_mode_enum c_available_rosters_list_data_component::get_advertisement_mode(long item_index) const
{
    return m_items[item_index].advertisement_mode;
}

t_active_roster_mode_enum c_available_rosters_list_data_component::get_active_roster_mode(long item_index) const
{
    return m_items[item_index].active_roster_mode;
}

void c_available_rosters_list_data_component::do_update(c_cui_update_context * context)
{
    if (get_mode() == _cui_component_mode_running)
    {
        update_items(context);
        update_initial_selected_item_index();
    }
}

/* ---------- private code */

void c_available_rosters_list_data_component::update_initial_selected_item_index(void)
{
    e_network_session_class squad_session_class = user_interface_squad_get_session_class();
    e_roster initial_roster = _roster_none;

    // network_session.h currently has stale pre-Reach values; binary enum table has:
    // 0 = none, 1 = offline, 2 = system_link, 3 = xbox_live.
    if (squad_session_class == static_cast<e_network_session_class>(1))
    {
        initial_roster = _roster_offline;
    }
    else if (squad_session_class == static_cast<e_network_session_class>(2))
    {
        initial_roster = _roster_system_link;
    }
    else if (squad_session_class == static_cast<e_network_session_class>(3))
    {
        e_controller_index controller_index = k_no_controller;
        e_network_active_roster_mode active_roster_mode = _network_active_roster_mode_none;
        if (network_active_roster_get_mode(&controller_index, &active_roster_mode))
        {
            initial_roster = (active_roster_mode == _network_active_roster_mode_xbox_live_party)
                ? _roster_xbox_live_party
                : _roster_xbox_live_friends;
        }
    }

    for (unsigned int item_index = 0; item_index < m_items.size(); item_index++)
    {
        if (m_items[item_index].name == initial_roster)
        {
            m_initial_selected_item_index = item_index;
            break;
        }
    }
}

void c_available_rosters_list_data_component::update_items(c_cui_update_context * context)
{
    bool squad_leader = user_interface_squad_local_peer_is_leader();
    e_network_session_class squad_session_class = user_interface_squad_get_session_class();

    m_items.clear();

    add_item(s_item(
        _roster_offline,
        _gui_network_session_advertisement_mode_offline,
        _network_active_roster_mode_none,
        squad_leader));

    if (transport_available())
    {
        add_item(s_item(
            _roster_system_link,
            _gui_network_session_advertisement_mode_system_link,
            _network_active_roster_mode_none,
            squad_leader));
    }

    if (VALID_CONTROLLER(m_controller_index))
    {
        c_controller_interface * controller = controller_get(m_controller_index);
        if (controller->is_signed_in_to_live() && !controller->is_guest())
        {
            add_item(s_item(
                _roster_xbox_live_friends,
                _gui_network_session_advertisement_mode_xbox_live_friends,
                _network_active_roster_mode_friends,
                squad_leader || squad_session_class == static_cast<e_network_session_class>(3)));

            s_online_party online_party;
            add_item(s_item(
                _roster_xbox_live_party,
                _gui_network_session_advertisement_mode_xbox_live_friends,
                _network_active_roster_mode_xbox_live_party,
                network_party_get_membership(&online_party) &&
                    online_party.player_count != 0 &&
                    (squad_leader || squad_session_class == static_cast<e_network_session_class>(3))));
        }
    }
}

void c_available_rosters_list_data_component::add_item(s_item const & item)
{
    m_items.push_back(item);
}
