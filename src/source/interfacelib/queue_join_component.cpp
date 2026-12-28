#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\queue_join_component.cpp"

/* ---------- headers */

#include "interfacelib\queue_join_component.h"

#include "omaha\game\player_configuration.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\networking\logic\network_active_roster_join_manager.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_queue_join_component_type_name = 0x00100110,
    k_queue_join_component_category = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_queue_join_component_properties[] =
{
    {
        { 0x000E06BC, _cui_property_type_qword, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_queue_join_component, unsigned __int64, &c_queue_join_component::get_xuid>,
        cui_set_scalar_property_by_value<c_queue_join_component, unsigned __int64, &c_queue_join_component::set_xuid>,
    },
    {
        { 0x000E049D, _cui_property_type_player_configuration_ptr, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_queue_join_component, s_player_configuration const *, &c_queue_join_component::get_player_configuration>,
        cui_set_scalar_property_by_value<c_queue_join_component, s_player_configuration const *, &c_queue_join_component::set_player_configuration>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_queue_join_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_queue_join_component_type_name,
    k_queue_join_component_category,
    cui_component_create<c_queue_join_component>,
    cui_component_clone<c_queue_join_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_queue_join_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_queue_join_component_properties,
    sizeof(g_queue_join_component_properties) / sizeof(g_queue_join_component_properties[0]));

/* ---------- public code */

c_queue_join_component::c_queue_join_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_queue_join_component>::get(),
        c_cui_class_property_table<c_queue_join_component>::get_instance()),
    m_xuid(0),
    m_gamertag()
{
}

c_queue_join_component::c_queue_join_component(c_queue_join_component const & other) :
    c_event_handler_component(other),
    m_xuid(other.m_xuid),
    m_gamertag(other.m_gamertag)
{
}

unsigned __int64 c_queue_join_component::get_xuid(void) const
{
    return m_xuid;
}

void c_queue_join_component::set_xuid(unsigned __int64 xuid)
{
    m_xuid = xuid;
}

s_player_configuration const * c_queue_join_component::get_player_configuration(void) const
{
    return NULL;
}

void c_queue_join_component::set_player_configuration(s_player_configuration const * player_configuration)
{
    if (player_configuration != NULL)
    {
        m_xuid = player_configuration->client.player_xuid;
        m_gamertag.set(player_configuration->host.name);
    }
}

/* ---------- private code */

void c_queue_join_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_static_string<16> gamertag;
        gamertag.set_wchar(m_gamertag.get_string());
        network_active_roster_outgoing_join_request_set(&m_xuid, &gamertag);
    }
}
