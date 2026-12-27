/* ---------- headers */

#include "interfacelib\campaign_skull_toggle_event_handler_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_campaign_skull_toggle_event_handler_component_type_name = 0x0010001A,
    k_campaign_skull_toggle_event_handler_component_category = 13,

    k_property_skull_type = 0x000E05BF
};

/* ---------- definitions */

typedef c_enum<e_game_skulls, char, NONE, k_game_skulls_count> t_game_skull_enum;

/* ---------- prototypes */

extern c_flags<e_game_skulls, unsigned long, k_game_skulls_count> user_interface_squad_get_active_skulls(void);
extern bool user_interface_squad_set_active_skulls(
    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> active_skulls,
    bool propagate);

/* ---------- globals */

static s_cui_object_property_table_entry g_campaign_skull_toggle_event_handler_component_properties[] =
{
    {
        { k_property_skull_type, _cui_property_type_long, 3, &g_game_skull_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_campaign_skull_toggle_event_handler_component, t_game_skull_enum, &c_campaign_skull_toggle_event_handler_component::get_skull_type>,
        cui_set_scalar_property_by_value<c_campaign_skull_toggle_event_handler_component, t_game_skull_enum, &c_campaign_skull_toggle_event_handler_component::set_skull_type>
    }
};

s_cui_component_description const c_cui_class_component_description<c_campaign_skull_toggle_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_campaign_skull_toggle_event_handler_component_type_name,
    k_campaign_skull_toggle_event_handler_component_category,
    cui_component_create<c_campaign_skull_toggle_event_handler_component>,
    cui_component_clone<c_campaign_skull_toggle_event_handler_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_campaign_skull_toggle_event_handler_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_campaign_skull_toggle_event_handler_component_properties,
    sizeof(g_campaign_skull_toggle_event_handler_component_properties) / sizeof(g_campaign_skull_toggle_event_handler_component_properties[0]));

/* ---------- public code */

c_campaign_skull_toggle_event_handler_component::c_campaign_skull_toggle_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_campaign_skull_toggle_event_handler_component>::get(),
        c_cui_class_property_table<c_campaign_skull_toggle_event_handler_component>::get_instance()),
    m_skull_type(static_cast<e_game_skulls>(NONE))
{
}

c_campaign_skull_toggle_event_handler_component::c_campaign_skull_toggle_event_handler_component(
    c_campaign_skull_toggle_event_handler_component const & other) :
    c_event_handler_component(other),
    m_skull_type(other.m_skull_type)
{
}

/* ---------- private code */

c_campaign_skull_toggle_event_handler_component::c_campaign_skull_toggle_event_handler_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_event_handler_component(description, property_table),
    m_skull_type(static_cast<e_game_skulls>(NONE))
{
}

void c_campaign_skull_toggle_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (m_skull_type >= _skull_iron && m_skull_type < k_game_skulls_count)
    {
        c_flags<e_game_skulls, unsigned long, k_game_skulls_count> active_skulls;
        active_skulls = user_interface_squad_get_active_skulls();
        active_skulls.toggle(m_skull_type);
        user_interface_squad_set_active_skulls(active_skulls, true);
    }
}
