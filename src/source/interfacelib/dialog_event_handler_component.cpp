/* ---------- headers */

#include "interfacelib\dialog_event_handler_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_dialog_event_handler_component_type_name = 0x0010003B,
    k_dialog_event_handler_component_category = 13,

    k_property_dialog_selection_event = 0x000E01E1,
    k_property_dialog_selection_event_name = 0x000E01E2,
    k_property_dialog_selection_index_event = 0x000E01E3,
    k_property_dialog_selection_index_event_name = 0x000E01E4,

    k_local_string_id_empty_string = 0,
    k_string_id_dialog_selection_0 = 0x00060000,
    k_string_id_dialog_selection_1 = 0x00060001,
    k_string_id_dialog_selection_2 = 0x00060002,
    k_string_id_dialog_selection_3 = 0x00060003,
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool cui_dialog_reference_create(
    c_cui_dialog_reference * dialog_reference,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    long dialog_name);

/* ---------- globals */

static s_cui_object_property_table_entry g_dialog_event_handler_component_properties[] =
{
    {
        { k_property_dialog_selection_event, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_dialog_event_handler_component, c_input_event_component *, &c_dialog_event_handler_component::get_dialog_selection_event>,
        NULL
    },
    {
        { k_property_dialog_selection_event_name, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_dialog_event_handler_component, c_cui_string_id, &c_dialog_event_handler_component::get_dialog_selection_event_name>,
        NULL
    },
    {
        { k_property_dialog_selection_index_event, _cui_property_type_component_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_dialog_event_handler_component, c_input_event_component *, &c_dialog_event_handler_component::get_dialog_selection_index_event>,
        NULL
    },
    {
        { k_property_dialog_selection_index_event_name, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_dialog_event_handler_component, c_cui_string_id, &c_dialog_event_handler_component::get_dialog_selection_index_event_name>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_dialog_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_dialog_event_handler_component_type_name,
    k_dialog_event_handler_component_category,
    NULL,
    NULL,
    NULL
};

c_cui_object_property_table c_cui_class_property_table<c_dialog_event_handler_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_dialog_event_handler_component_properties,
    sizeof(g_dialog_event_handler_component_properties) / sizeof(g_dialog_event_handler_component_properties[0]));

/* ---------- public code */

c_input_event_component * c_dialog_event_handler_component::get_dialog_selection_event(void) const
{
    return m_dialog_selection_event;
}

c_cui_string_id c_dialog_event_handler_component::get_dialog_selection_event_name(void) const
{
    return m_dialog_selection_event != NULL ? m_dialog_selection_event->get_event_name() : c_cui_string_id(k_local_string_id_empty_string);
}

c_input_event_component * c_dialog_event_handler_component::get_dialog_selection_index_event(void) const
{
    return m_dialog_selection_index_event;
}

c_cui_string_id c_dialog_event_handler_component::get_dialog_selection_index_event_name(void) const
{
    // Original binary reads m_dialog_selection_event instead of m_dialog_selection_index_event.
    return m_dialog_selection_event != NULL ? m_dialog_selection_event->get_event_name() : c_cui_string_id(k_local_string_id_empty_string);
}

/* ---------- private code */

c_dialog_event_handler_component::c_dialog_event_handler_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_event_handler_component(description, property_table),
    m_dialog_name(k_string_id_invalid),
    m_dialog_reference(),
    m_dialog_selection_event(NULL),
    m_dialog_selection_index_event(NULL)
{
}

c_dialog_event_handler_component::c_dialog_event_handler_component(
    long dialog_name,
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_event_handler_component(description, property_table),
    m_dialog_name(dialog_name),
    m_dialog_reference(),
    m_dialog_selection_event(NULL),
    m_dialog_selection_index_event(NULL)
{
}

c_dialog_event_handler_component::c_dialog_event_handler_component(
    c_dialog_event_handler_component const & other) :
    c_event_handler_component(other),
    m_dialog_name(other.m_dialog_name),
    m_dialog_reference(),
    m_dialog_selection_event(NULL),
    m_dialog_selection_index_event(NULL)
{
}

c_dialog_event_handler_component::~c_dialog_event_handler_component(void)
{
    if (m_dialog_selection_event != NULL)
    {
        ui_track_delete(m_dialog_selection_event);
        m_dialog_selection_event = NULL;
    }
    if (m_dialog_selection_index_event != NULL)
    {
        ui_track_delete(m_dialog_selection_index_event);
        m_dialog_selection_index_event = NULL;
    }
}

void c_dialog_event_handler_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);
    s_cui_dialog_result dialog_result;
    if (m_dialog_selection_event != NULL)
    {
        ui_track_delete(m_dialog_selection_event);
        m_dialog_selection_event = NULL;
    }
    if (m_dialog_selection_index_event != NULL)
    {
        ui_track_delete(m_dialog_selection_index_event);
        m_dialog_selection_index_event = NULL;
    }
    if (m_dialog_reference.get_result(&dialog_result))
    {
        do_handle_dialog_result(update_context, &dialog_result);
        c_input_event_component::create_or_update(&m_dialog_selection_event, &dialog_result.selection_event);
        if (m_dialog_selection_event != NULL)
        {
            m_dialog_selection_event->set_event_name(dialog_result.selection_value);
        }
        c_input_event_component::create_or_update(&m_dialog_selection_index_event, &dialog_result.selection_event);
        if (m_dialog_selection_index_event != NULL)
        {
            long event_name = k_local_string_id_empty_string;
            switch (dialog_result.selection_index)
            {
            case 0:
                event_name = k_string_id_dialog_selection_0;
                break;
            case 1:
                event_name = k_string_id_dialog_selection_1;
                break;
            case 2:
                event_name = k_string_id_dialog_selection_2;
                break;
            case 3:
                event_name = k_string_id_dialog_selection_3;
                break;
            }
            m_dialog_selection_index_event->set_event_name(event_name);
        }
    }
}

void c_dialog_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
        if (input_event != NULL)
        {
            show_dialog(input_event->get_controller_index(), update_context, get_dialog_name());
        }
    }
}

void c_dialog_event_handler_component::show_alert(
    c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> controller_index,
    long alert_name)
{
    c_gui_error_manager * error_manager = user_interface_error_manager_get();
    if (error_manager != NULL)
    {
        error_manager->post_error(alert_name, controller_index, false);
    }
}

void c_dialog_event_handler_component::show_alert(
    c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> controller_index,
    long alert_name,
    wchar_t const * custom_message)
{
    c_gui_error_manager * error_manager = user_interface_error_manager_get();
    if (error_manager != NULL)
    {
        error_manager->post_error_with_custom_message(alert_name, custom_message, controller_index, false);
    }
}

void c_dialog_event_handler_component::show_dialog(
    c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> controller_index,
    c_cui_update_context * update_context,
    long dialog_name)
{
    bool created = cui_dialog_reference_create(&m_dialog_reference, update_context, controller_index, dialog_name);
    if (!created)
    {
        generate_event(_event_error, "cui:dialog_event_handler_component: error creating dialog reference");
    }
}
