/* ---------- headers */

#include "interfacelib\file_manager_listing_change_page_event_handler_component.h"

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_file_manager_listing_change_page_event_handler_component_type_name = 0x0010005E,
    k_file_manager_listing_change_page_event_handler_component_category = 13,

    k_property_moving_forward = 0x000E0449,
    k_property_file_manager_listing_reader = 0x000E021A
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_file_manager_listing_change_page_event_handler_component_properties[] =
{
    {
        { k_property_moving_forward, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_listing_change_page_event_handler_component, bool, &c_file_manager_listing_change_page_event_handler_component::get_moving_forward>,
        cui_set_scalar_property_by_value<c_file_manager_listing_change_page_event_handler_component, bool, &c_file_manager_listing_change_page_event_handler_component::set_moving_forward>
    },
    {
        { k_property_file_manager_listing_reader, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_file_manager_listing_change_page_event_handler_component, c_file_manager_listing_reader_component *, &c_file_manager_listing_change_page_event_handler_component::get_file_manager_listing_reader>,
        cui_set_scalar_property_by_value<c_file_manager_listing_change_page_event_handler_component, c_file_manager_listing_reader_component *, &c_file_manager_listing_change_page_event_handler_component::set_file_manager_listing_reader>
    }
};

s_cui_component_description const c_cui_class_component_description<c_file_manager_listing_change_page_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_file_manager_listing_change_page_event_handler_component_type_name,
    k_file_manager_listing_change_page_event_handler_component_category,
    cui_component_create<c_file_manager_listing_change_page_event_handler_component>,
    cui_component_clone<c_file_manager_listing_change_page_event_handler_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_file_manager_listing_change_page_event_handler_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_file_manager_listing_change_page_event_handler_component_properties,
    sizeof(g_file_manager_listing_change_page_event_handler_component_properties) / sizeof(g_file_manager_listing_change_page_event_handler_component_properties[0]));

/* ---------- public code */

c_file_manager_listing_change_page_event_handler_component::c_file_manager_listing_change_page_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_file_manager_listing_change_page_event_handler_component>::get(),
        c_cui_class_property_table<c_file_manager_listing_change_page_event_handler_component>::get_instance()),
    m_moving_forward(false),
    m_file_manager_listing_reader(NULL)
{
}

c_file_manager_listing_change_page_event_handler_component::c_file_manager_listing_change_page_event_handler_component(
    c_file_manager_listing_change_page_event_handler_component const & other) :
    c_event_handler_component(other),
    m_moving_forward(other.m_moving_forward),
    m_file_manager_listing_reader(other.m_file_manager_listing_reader)
{
}

/* ---------- private code */

c_file_manager_listing_change_page_event_handler_component::c_file_manager_listing_change_page_event_handler_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_event_handler_component(description, property_table),
    m_moving_forward(false),
    m_file_manager_listing_reader(NULL)
{
}

void c_file_manager_listing_change_page_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running && m_file_manager_listing_reader != NULL)
    {
        if (m_moving_forward)
        {
            m_file_manager_listing_reader->page_forward();
        }
        else
        {
            m_file_manager_listing_reader->page_back();
        }
    }
}
