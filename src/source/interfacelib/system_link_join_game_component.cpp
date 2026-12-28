/* ---------- headers */

#include "interfacelib\system_link_join_game_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_network_search.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\memory\array.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

enum
{
    k_system_link_join_game_component_type_name = 0x0010015C,
    k_system_link_join_game_component_category = 9,
    k_system_link_join_game_property_available_squad_index = 0x000E0037,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_system_link_join_game_component_properties[] =
{
    {
        { k_system_link_join_game_property_available_squad_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_system_link_join_game_component, long, &c_system_link_join_game_component::get_available_squad_index>,
        cui_set_scalar_property_by_value<c_system_link_join_game_component, long, &c_system_link_join_game_component::set_available_squad_index>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_system_link_join_game_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_system_link_join_game_component_type_name,
    k_system_link_join_game_component_category,
    &cui_component_create<c_system_link_join_game_component>,
    &cui_component_clone<c_system_link_join_game_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_system_link_join_game_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_system_link_join_game_component_properties,
    sizeof(g_system_link_join_game_component_properties) / sizeof(g_system_link_join_game_component_properties[0]));

/* ---------- public code */

c_system_link_join_game_component::c_system_link_join_game_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_system_link_join_game_component>::get(),
        c_cui_class_property_table<c_system_link_join_game_component>::get_instance()),
    m_available_squad_index(NONE)
{
}

c_system_link_join_game_component::c_system_link_join_game_component(c_system_link_join_game_component const & other) :
    c_event_handler_component(other),
    m_available_squad_index(other.m_available_squad_index)
{
}

long c_system_link_join_game_component::get_available_squad_index(void) const
{
    return m_available_squad_index;
}

void c_system_link_join_game_component::set_available_squad_index(long available_squad_index)
{
    m_available_squad_index = available_squad_index;
}

/* ---------- private code */

void c_system_link_join_game_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (m_available_squad_index != NONE && user_interface_available_squad_exists(m_available_squad_index))
    {
        s_network_session_status_data const * status_data = user_interface_available_squad_get_status(m_available_squad_index);
        if (status_data != NULL)
        {
            s_network_session_status_data_game_details const * game_details = &status_data->game_details;
            user_interface_join_remote_session(
                false,
                *reinterpret_cast<c_enum_no_init<e_network_session_class, unsigned char, 0, k_network_session_class_count> const *>(game_details),
                &game_details->description.id,
                &game_details->description.host_address,
                reinterpret_cast<s_transport_secure_key const *>(&game_details->description.key));
        }
    }
}
