/* ---------- headers */

#include "interfacelib\player_promote_to_leader_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_player_identifier_property.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_player_promote_to_leader_component_type_name = 0x00100102,
    k_player_promote_to_leader_component_category = 13,
    k_player_promote_to_leader_property_player_identifier = 0x000E04B4,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_player_promote_to_leader_component_properties[] =
{
    {
        { k_player_promote_to_leader_property_player_identifier, _cui_property_type_player_identifier, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_promote_to_leader_component, s_player_identifier, &c_player_promote_to_leader_component::get_player_identifier>,
        cui_set_scalar_property_by_const_reference<c_player_promote_to_leader_component, s_player_identifier, &c_player_promote_to_leader_component::set_player_identifier>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_player_promote_to_leader_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_player_promote_to_leader_component_type_name,
    k_player_promote_to_leader_component_category,
    &cui_component_create<c_player_promote_to_leader_component>,
    &cui_component_clone<c_player_promote_to_leader_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_player_promote_to_leader_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_player_promote_to_leader_component_properties,
    sizeof(g_player_promote_to_leader_component_properties) / sizeof(g_player_promote_to_leader_component_properties[0]));

/* ---------- public code */

c_player_promote_to_leader_component::c_player_promote_to_leader_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_player_promote_to_leader_component>::get(),
        c_cui_class_property_table<c_player_promote_to_leader_component>::get_instance())
{
    memset(&m_player_identifier, 0, sizeof(m_player_identifier));
}

c_player_promote_to_leader_component::c_player_promote_to_leader_component(c_player_promote_to_leader_component const & other) :
    c_event_handler_component(other),
    m_player_identifier(other.m_player_identifier)
{
}

s_player_identifier c_player_promote_to_leader_component::get_player_identifier(void) const
{
    return m_player_identifier;
}

void c_player_promote_to_leader_component::set_player_identifier(s_player_identifier const & player_identifier)
{
    memcpy(&m_player_identifier, &player_identifier, sizeof(m_player_identifier));
}

/* ---------- private code */

void c_player_promote_to_leader_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running && user_interface_squad_local_peer_is_leader())
    {
        s_user_interface_session_player_index player_index;
        if (user_interface_squad_get_player_index(&m_player_identifier, &player_index) &&
            !user_interface_squad_is_local_player(&player_index))
        {
            user_interface_squad_delegate_leadership(&player_index);
        }
    }
}
