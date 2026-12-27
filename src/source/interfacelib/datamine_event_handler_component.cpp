/* ---------- headers */

#include "interfacelib\datamine_event_handler_component.h"

#include "omaha\data_mining\data_mining.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_long_property.h"

/* ---------- constants */

enum
{
    k_datamine_event_handler_component_type_name = 0x00100036,
    k_datamine_event_handler_component_category = 13,
    k_datamine_event_handler_property_datamine_event_type = 0x000E01CF
};

static char const * const k_datamine_event_names[c_datamine_event_handler_component::k_datamine_event_type_count] =
{
    "daily_challenge_screen_selected",
    "social_settings_screen_selected"
};

static char const * k_datamine_category_ui = "ui";
static char const * k_datamine_category_data_driven_events = "data_driven_events";

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_datamine_event_type_enum_entries[c_datamine_event_handler_component::k_datamine_event_type_count] =
{
    { c_datamine_event_handler_component::_datamine_event_type_daily_challenge_screen_selected, -1 },
    { c_datamine_event_handler_component::_datamine_event_type_social_settings_screen_selected, -1 }
};

c_cui_long_property_enum_table g_datamine_event_type_enum_table(
    g_datamine_event_type_enum_entries,
    c_datamine_event_handler_component::k_datamine_event_type_count);

static s_cui_object_property_table_entry g_datamine_event_handler_component_properties[] =
{
    {
        {
            k_datamine_event_handler_property_datamine_event_type,
            _cui_property_type_long,
            3,
            &g_datamine_event_type_enum_table
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_datamine_event_handler_component,
            c_datamine_event_handler_component::t_datamine_event_type,
            &c_datamine_event_handler_component::get_datamine_event_type>,
        cui_set_scalar_property_by_value<
            c_datamine_event_handler_component,
            c_datamine_event_handler_component::t_datamine_event_type,
            &c_datamine_event_handler_component::set_datamine_event_type>
    }
};

template<>
s_cui_component_description const c_cui_class_component_description<c_datamine_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_datamine_event_handler_component_type_name,
    k_datamine_event_handler_component_category,
    cui_component_create<c_datamine_event_handler_component>,
    cui_component_clone<c_datamine_event_handler_component>,
    cui_component_destroy
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_datamine_event_handler_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_datamine_event_handler_component_properties,
    sizeof(g_datamine_event_handler_component_properties) / sizeof(g_datamine_event_handler_component_properties[0]));

/* ---------- public code */

c_datamine_event_handler_component::c_datamine_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_datamine_event_handler_component>::get(),
        c_cui_class_property_table<c_datamine_event_handler_component>::get_instance()),
    m_datamine_event_type(_datamine_event_type_daily_challenge_screen_selected)
{
}

c_datamine_event_handler_component::c_datamine_event_handler_component(c_datamine_event_handler_component const & other) :
    c_event_handler_component(other),
    m_datamine_event_type(other.m_datamine_event_type)
{
}

/* ---------- private code */

void c_datamine_event_handler_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        if (m_datamine_event_type >= _datamine_event_type_daily_challenge_screen_selected &&
            m_datamine_event_type < k_datamine_event_type_count)
        {
            char const * event_name = k_datamine_event_names[m_datamine_event_type];
            c_datamine datamine(
                0,
                event_name,
                2,
                k_datamine_category_ui,
                k_datamine_category_data_driven_events);
        }
    }
}
