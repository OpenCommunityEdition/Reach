/* ---------- headers */

#include "omaha\interface\components\select_storage_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

enum
{
    k_select_storage_component_type_name = 0x0010012F,
    k_select_storage_component_category = 9,
    k_select_storage_property_result_event_component = 0x000E0545,
    k_string_id_storage_selected = 0x0008009F,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_select_storage_component_properties[] =
{
    {
        {
            k_select_storage_property_result_event_component,
            _cui_property_type_component_ptr,
            2,
            0
        },
        0,
        cui_try_get_scalar_property_by_out_pointer<
            c_select_storage_component,
            c_input_event_component *,
            &c_select_storage_component::get_result_event_component>,
        0
    }
};

s_cui_component_description const c_cui_class_component_description<c_select_storage_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_select_storage_component_type_name,
    k_select_storage_component_category,
    &cui_component_create<c_select_storage_component>,
    &cui_component_clone<c_select_storage_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_select_storage_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_select_storage_component_properties,
    sizeof(g_select_storage_component_properties) / sizeof(g_select_storage_component_properties[0]));

/* ---------- public code */

c_select_storage_component::c_select_storage_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_select_storage_component>::get(),
        c_cui_class_property_table<c_select_storage_component>::get_instance()),
    m_result_event_component()
{
}

c_select_storage_component::c_select_storage_component(c_select_storage_component const & other) :
    c_event_handler_component(other),
    m_result_event_component(other.m_result_event_component)
{
}

/* ---------- private code */

void c_select_storage_component::do_update(c_cui_update_context * update_context)
{
    m_result_event_component.set_event_name(k_string_id_invalid);
    c_event_handler_component::do_update(update_context);
}

void c_select_storage_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
    if (input_event == 0)
    {
        generate_event(_event_error, "cui:select_storage_component: invalid event");
    }
    else
    {
        e_controller_index controller_index = input_event->get_controller_index();
        m_result_event_component.set_input_event(input_event->get_input_event());
        if (content_get_controller_state(controller_index) != _content_controller_state_ready)
        {
            user_interface_offer_opportunity_to_select_storage_device(controller_index, -1, -1);
            m_result_event_component.set_event_name(k_string_id_invalid);
        }
        else
        {
            m_result_event_component.set_event_name(k_string_id_storage_selected);
        }
    }
}
