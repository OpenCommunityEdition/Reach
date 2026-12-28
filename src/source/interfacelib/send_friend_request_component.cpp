/* ---------- headers */

#include "interfacelib\send_friend_request_component.h"

#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\networking\online\online_guide.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_send_friend_request_component_type_name = 0x00100130,
    k_send_friend_request_component_category = 13,
    k_send_friend_request_property_player_configuration = 0x000E049D,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_send_friend_request_component_properties[] =
{
    {
        { k_send_friend_request_property_player_configuration, _cui_property_type_player_configuration_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_send_friend_request_component, s_player_configuration const *, &c_send_friend_request_component::get_player_configuration>,
        cui_set_scalar_property_by_value<c_send_friend_request_component, s_player_configuration const *, &c_send_friend_request_component::set_player_configuration>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_send_friend_request_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_send_friend_request_component_type_name,
    k_send_friend_request_component_category,
    &cui_component_create<c_send_friend_request_component>,
    &cui_component_clone<c_send_friend_request_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_send_friend_request_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_send_friend_request_component_properties,
    sizeof(g_send_friend_request_component_properties) / sizeof(g_send_friend_request_component_properties[0]));

/* ---------- public code */

c_send_friend_request_component::c_send_friend_request_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_send_friend_request_component>::get(),
        c_cui_class_property_table<c_send_friend_request_component>::get_instance())
{
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
}

c_send_friend_request_component::c_send_friend_request_component(c_send_friend_request_component const & other) :
    c_event_handler_component(other),
    m_player_configuration(other.m_player_configuration)
{
}

s_player_configuration const * c_send_friend_request_component::get_player_configuration(void) const
{
    return &m_player_configuration;
}

void c_send_friend_request_component::set_player_configuration(s_player_configuration const * player_configuration)
{
    if (player_configuration != NULL)
    {
        memcpy(&m_player_configuration, player_configuration, sizeof(m_player_configuration));
    }
}

/* ---------- private code */

void c_send_friend_request_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
        if (input_event != NULL)
        {
            unsigned __int64 player_xuid = m_player_configuration.client.player_xuid;
            if (player_xuid != 0)
            {
                online_guide_show_friend_request_ui(input_event->get_controller_index(), player_xuid);
            }
        }
    }
}
