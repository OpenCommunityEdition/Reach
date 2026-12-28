/* ---------- headers */

#include "interfacelib\load_alert_component.h"

#include "omaha\input\controllers.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

enum
{
    k_load_alert_component_type_name = 0x001000A5,
    k_load_alert_component_category = 9,
    k_load_alert_property_alert_name = 0x000E0013,
    k_load_alert_property_message_text = 0x000E043B,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_load_alert_component_properties[] =
{
    {
        {
            k_load_alert_property_alert_name,
            _cui_property_type_string_id,
            3,
            NULL
        },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_load_alert_component,
            c_cui_string_id,
            &c_load_alert_component::get_alert_name>,
        cui_set_scalar_property_by_value<
            c_load_alert_component,
            c_cui_string_id,
            &c_load_alert_component::set_alert_name>
    },
    {
        {
            k_load_alert_property_message_text,
            _cui_property_type_const_wchar_ptr,
            3,
            NULL
        },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_load_alert_component,
            wchar_t const *,
            &c_load_alert_component::get_message_text>,
        cui_set_scalar_property_by_value<
            c_load_alert_component,
            wchar_t const *,
            &c_load_alert_component::set_message_text>
    }
};

s_cui_component_description const c_cui_class_component_description<c_load_alert_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_load_alert_component_type_name,
    k_load_alert_component_category,
    &cui_component_create<c_load_alert_component>,
    &cui_component_clone<c_load_alert_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_load_alert_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_load_alert_component_properties,
    sizeof(g_load_alert_component_properties) / sizeof(g_load_alert_component_properties[0]));

/* ---------- public code */

c_load_alert_component::c_load_alert_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_load_alert_component>::get(),
        c_cui_class_property_table<c_load_alert_component>::get_instance()),
    m_alert_name(k_string_id_invalid),
    m_message_text(NULL)
{
}

c_load_alert_component::c_load_alert_component(c_load_alert_component const & other) :
    c_event_handler_component(other),
    m_alert_name(other.m_alert_name),
    m_message_text(other.m_message_text)
{
}

/* ---------- private code */

void c_load_alert_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running && m_alert_name != k_string_id_invalid && m_alert_name != 0)
    {
        c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
        e_controller_index controller_index = (input_event != NULL)
            ? input_event->get_controller_index()
            : t_input_event_controller_index(k_any_controller);
        c_gui_error_manager * error_manager = user_interface_error_manager_get();
        if (controller_index == k_no_controller)
        {
            controller_index = k_any_controller;
        }
        if (m_message_text != NULL)
        {
            error_manager->post_error_with_custom_message(m_alert_name, m_message_text, controller_index, false);
        }
        else
        {
            error_manager->post_error(m_alert_name, controller_index, false);
        }
    }
}
