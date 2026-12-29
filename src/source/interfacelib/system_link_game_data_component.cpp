/* ---------- headers */

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\system_link_game_data_component.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_network_search.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\main\levels.h"
#include "omaha\networking\logic\network_search.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_system_link_game_data_component_properties[] =
{
    {
        { 0x000E032F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_system_link_game_data_component, long, &c_system_link_game_data_component::get_item_count>,
        0,
    },
    {
        { 0x000E0321, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_system_link_game_data_component, &c_system_link_game_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_system_link_game_data_component, long, &c_system_link_game_data_component::get_item_count, &c_system_link_game_data_component::get_item_available_squad_index>,
        0,
    },
    {
        { 0x000E0334, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_system_link_game_data_component, &c_system_link_game_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_system_link_game_data_component, long, &c_system_link_game_data_component::get_item_count, &c_system_link_game_data_component::get_item_current_player_count>,
        0,
    },
    {
        { 0x000E033E, _cui_property_type_bool, 2, 0 },
        cui_object_component_get_property_element_count<c_system_link_game_data_component, &c_system_link_game_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_system_link_game_data_component, bool, &c_system_link_game_data_component::get_item_count, &c_system_link_game_data_component::get_item_enabled>,
        0,
    },
    {
        { 0x000E0344, _cui_property_type_string_id, 2, 0 },
        cui_object_component_get_property_element_count<c_system_link_game_data_component, &c_system_link_game_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_system_link_game_data_component, c_cui_string_id, &c_system_link_game_data_component::get_item_count, &c_system_link_game_data_component::get_item_game>,
        0,
    },
    {
        { 0x000E0360, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<c_system_link_game_data_component, &c_system_link_game_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_system_link_game_data_component, wchar_t const *, &c_system_link_game_data_component::get_item_count, &c_system_link_game_data_component::get_item_map>,
        0,
    },
    {
        { 0x000E0363, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_system_link_game_data_component, &c_system_link_game_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_system_link_game_data_component, long, &c_system_link_game_data_component::get_item_count, &c_system_link_game_data_component::get_item_maximum_player_count>,
        0,
    },
    {
        { 0x000E0365, _cui_property_type_string_id, 2, 0 },
        cui_object_component_get_property_element_count<c_system_link_game_data_component, &c_system_link_game_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_system_link_game_data_component, c_cui_string_id, &c_system_link_game_data_component::get_item_count, &c_system_link_game_data_component::get_item_mode>,
        0,
    },
    {
        { 0x000E0371, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_system_link_game_data_component, &c_system_link_game_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_system_link_game_data_component, long, &c_system_link_game_data_component::get_item_count, &c_system_link_game_data_component::get_item_open_public_slot_count>,
        0,
    },
    {
        { 0x000E0370, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_system_link_game_data_component, &c_system_link_game_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_system_link_game_data_component, long, &c_system_link_game_data_component::get_item_count, &c_system_link_game_data_component::get_item_open_private_slot_count>,
        0,
    },
    {
        { 0x000E037C, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_system_link_game_data_component, &c_system_link_game_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_system_link_game_data_component, long, &c_system_link_game_data_component::get_item_count, &c_system_link_game_data_component::get_item_public_player_count>,
        0,
    },
    {
        { 0x000E037A, _cui_property_type_string_id, 2, 0 },
        cui_object_component_get_property_element_count<c_system_link_game_data_component, &c_system_link_game_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_system_link_game_data_component, c_cui_string_id, &c_system_link_game_data_component::get_item_count, &c_system_link_game_data_component::get_item_privacy>,
        0,
    },
    {
        { 0x000E037C, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_system_link_game_data_component, &c_system_link_game_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_system_link_game_data_component, long, &c_system_link_game_data_component::get_item_count, &c_system_link_game_data_component::get_item_private_player_count>,
        0,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_system_link_game_data_component>::g_instance(
    g_system_link_game_data_component_properties,
    NUMBEROF(g_system_link_game_data_component_properties));

s_cui_component_description const c_cui_class_component_description<c_system_link_game_data_component>::g_instance =
{
    0,
    0x0010015A,
    9,
    &cui_component_create<c_system_link_game_data_component>,
    &cui_component_clone<c_system_link_game_data_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_system_link_game_data_component::c_system_link_game_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_system_link_game_data_component>::get(),
        c_cui_class_property_table<c_system_link_game_data_component>::get_instance()),
    m_games(),
    m_start_search(true)
{
}

c_system_link_game_data_component::~c_system_link_game_data_component(void)
{
    cleanup_network_search();
}

long c_system_link_game_data_component::get_item_count(void) const
{
    return m_games.count();
}

long c_system_link_game_data_component::get_item_available_squad_index(long index) const
{
    return m_games[index].available_squad_index;
}

long c_system_link_game_data_component::get_item_current_player_count(long index) const
{
    return m_games[index].status_data.game_details.player_count;
}

bool c_system_link_game_data_component::get_item_enabled(long index) const
{
    return user_interface_networking_build_is_compatible(
        *reinterpret_cast<long const *>(&m_games[index].status_data.m_pad_00[0x04]),
        *reinterpret_cast<long const *>(&m_games[index].status_data.m_pad_00[0x08]),
        *reinterpret_cast<long const *>(&m_games[index].status_data.m_pad_00[0x0C]));
}

c_cui_string_id c_system_link_game_data_component::get_item_game(long index) const
{
    s_network_session_status_data const * status_data = &m_games[index].status_data;
    if (status_data->game_details.game_data.campaign_id != _campaign_id_none)
    {
        return c_cui_string_id(131205);
    }
    else if (status_data->game_details.game_data.game_engine_type >= 1
        && status_data->game_details.game_data.game_engine_type <= 4)
    {
        switch (status_data->game_details.game_data.game_engine_type)
        {
        case 1:
            return c_cui_string_id(298);
        case 2:
            return c_cui_string_id(299);
        }
    }
    return c_cui_string_id(312);
}

wchar_t const * c_system_link_game_data_component::get_item_map(long index) const
{
    return m_games[index].map_name;
}

long c_system_link_game_data_component::get_item_maximum_player_count(long index) const
{
    return get_item_open_public_slot_count(index)
        + get_item_open_private_slot_count(index)
        + get_item_public_player_count(index)
        + get_item_private_player_count(index);
}

c_cui_string_id c_system_link_game_data_component::get_item_mode(long index) const
{
    s_network_session_status_data const * status_data = &m_games[index].status_data;
    switch (*reinterpret_cast<c_enum_no_init<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count> const *>(
        &status_data->game_details.m_pad_07[0]))
    {
    case 0:
        return c_cui_string_id(131201);
    case 1:
        return c_cui_string_id(131203);
    case 2:
        return c_cui_string_id(131202);
    case 4:
        return c_cui_string_id(131207);
    case 5:
        return c_cui_string_id(131208);
    case 3:
        if (status_data->game_details.game_data.campaign_id != _campaign_id_none)
        {
            return c_cui_string_id(131203);
        }
        else if (status_data->game_details.game_data.game_engine_type >= 1
            && status_data->game_details.game_data.game_engine_type <= 4)
        {
            return c_cui_string_id(131206);
        }
        break;
    default:
        switch (*reinterpret_cast<c_enum_no_init<e_network_game_type, unsigned char, _network_game_type_none, k_network_game_type_count> const *>(
            &status_data->game_details.m_pad_07[1]))
        {
        case 2:
            return c_cui_string_id(131202);
        case 3:
            return c_cui_string_id(131511);
        case 1:
            if (status_data->game_details.game_data.campaign_id != _campaign_id_none)
            {
                return c_cui_string_id(131203);
            }
            else if (status_data->game_details.game_data.game_engine_type >= 1
                && status_data->game_details.game_data.game_engine_type <= 4)
            {
                return c_cui_string_id(131206);
            }
            break;
        default:
            generate_event(
                _event_warning,
                "gui:game_browser: unknown game details - mode #%d type #%d",
                *reinterpret_cast<unsigned char const *>(&status_data->game_details.m_pad_07[0]),
                *reinterpret_cast<unsigned char const *>(&status_data->game_details.m_pad_07[1]));
            return c_cui_string_id(0);
        }
        break;
    }
    return c_cui_string_id(312);
}

long c_system_link_game_data_component::get_item_open_public_slot_count(long index) const
{
    return *reinterpret_cast<short const *>(&m_games[index].status_data.game_details.m_pad_46[0x60 - 0x5E]);
}

long c_system_link_game_data_component::get_item_open_private_slot_count(long index) const
{
    return *reinterpret_cast<short const *>(&m_games[index].status_data.game_details.m_pad_46[0x62 - 0x5E]);
}

long c_system_link_game_data_component::get_item_public_player_count(long index) const
{
    return *reinterpret_cast<short const *>(&m_games[index].status_data.game_details.m_pad_46[0x64 - 0x5E]);
}

c_cui_string_id c_system_link_game_data_component::get_item_privacy(long index) const
{
    s_network_session_status_data const * status_data = &m_games[index].status_data;
    switch (status_data->game_details.privacy_mode.get_game_privacy())
    {
    case _network_game_privacy_open:
        return c_cui_string_id(329);
    case _network_game_privacy_friends_only:
        return c_cui_string_id(330);
    case _network_game_privacy_invite_only:
        return c_cui_string_id(331);
    case _network_game_privacy_closed:
        return c_cui_string_id(332);
    default:
        return c_cui_string_id(312);
    }
}

long c_system_link_game_data_component::get_item_private_player_count(long index) const
{
    return *reinterpret_cast<short const *>(&m_games[index].status_data.game_details.m_pad_46[0x66 - 0x5E]);
}

/* ---------- private code */

void c_system_link_game_data_component::cleanup_network_search(void)
{
    if (user_interface_available_squads_ready())
    {
        user_interface_available_squads_dispose();
    }
}

void c_system_link_game_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        if (m_start_search)
        {
            cleanup_network_search();
            user_interface_available_squads_initialize(k_any_controller, 0);
            m_start_search = false;
        }
        m_games.clear();
        for (long index = user_interface_available_squads_iterate(NONE);
             index != NONE;
             index = user_interface_available_squads_iterate(index))
        {
            if (user_interface_available_squad_exists(index))
            {
                s_network_session_status_data const * status_data = user_interface_available_squad_get_status(index);
                s_available_session * dest = user_interface_available_squad_get(index);
                bool lookup = user_interface_available_squad_is_local_box(index);
                bool config = status_data != NULL && user_interface_remote_squad_contains_local_peer(status_data);
                if (dest != NULL && dest->connect_established && !lookup && !config)
                {
                    s_squad_game_data & game_data = m_games.add_element();
                    game_data.status_data = *status_data;
                    game_data.available_squad_index = index;
                    s_level_datum default_val;
                    if (status_data->game_details.game_data.campaign_id != _campaign_id_none
                        && levels_try_and_get_campaign_map(status_data->game_details.game_data.map_id, &default_val))
                    {
                        game_data.map_name.set(default_val.name);
                    }
                    else if (status_data->game_details.game_data.game_engine_type >= 1
                        && status_data->game_details.game_data.game_engine_type <= 4
                        && levels_try_and_get_multiplayer_map(status_data->game_details.game_data.map_id, &default_val))
                    {
                        game_data.map_name.set(default_val.name);
                    }
                }
            }
        }
    }
}
