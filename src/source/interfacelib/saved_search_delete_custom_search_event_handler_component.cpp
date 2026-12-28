/* ---------- headers */

#include "interfacelib\saved_search_delete_custom_search_event_handler_component.h"

#include "omaha\cseries\cseries.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_saved_search_delete_custom_search_component_type_name = 0x00100120,
    k_saved_search_delete_custom_search_component_category = 13,
    k_saved_search_delete_custom_search_dialog_name = 0x00060033,
    k_saved_search_delete_custom_search_property_saved_search_index = 0x000E055F,
    k_saved_search_delete_custom_search_property_is_enabled = 0x000E01D9,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_saved_search_delete_custom_search_event_handler_component_properties[] =
{
    {
        { k_saved_search_delete_custom_search_property_saved_search_index, _cui_property_type_long, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_delete_custom_search_event_handler_component,
            long,
            &c_saved_search_delete_custom_search_event_handler_component::get_saved_search_index>,
        cui_set_scalar_property_by_value<
            c_saved_search_delete_custom_search_event_handler_component,
            long,
            &c_saved_search_delete_custom_search_event_handler_component::set_saved_search_index>
    },
    {
        { k_saved_search_delete_custom_search_property_is_enabled, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_saved_search_delete_custom_search_event_handler_component,
            bool,
            &c_saved_search_delete_custom_search_event_handler_component::is_enabled>,
        0
    }
};

s_cui_component_description const c_cui_class_component_description<c_saved_search_delete_custom_search_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_dialog_event_handler_component>::get()),
    k_saved_search_delete_custom_search_component_type_name,
    k_saved_search_delete_custom_search_component_category,
    &cui_component_create<c_saved_search_delete_custom_search_event_handler_component>,
    &cui_component_clone<c_saved_search_delete_custom_search_event_handler_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_saved_search_delete_custom_search_event_handler_component>::g_instance(
    c_cui_class_property_table<c_dialog_event_handler_component>::get_instance(),
    g_saved_search_delete_custom_search_event_handler_component_properties,
    sizeof(g_saved_search_delete_custom_search_event_handler_component_properties) / sizeof(g_saved_search_delete_custom_search_event_handler_component_properties[0]));

/* ---------- public code */

c_saved_search_delete_custom_search_event_handler_component::c_saved_search_delete_custom_search_event_handler_component(void) :
    c_dialog_event_handler_component(
        k_saved_search_delete_custom_search_dialog_name,
        c_cui_class_component_description<c_saved_search_delete_custom_search_event_handler_component>::get(),
        c_cui_class_property_table<c_saved_search_delete_custom_search_event_handler_component>::get_instance()),
    m_saved_search_index(NONE)
{
}

c_saved_search_delete_custom_search_event_handler_component::c_saved_search_delete_custom_search_event_handler_component(
    c_saved_search_delete_custom_search_event_handler_component const & other) :
    c_dialog_event_handler_component(other),
    m_saved_search_index(other.m_saved_search_index)
{
}

bool c_saved_search_delete_custom_search_event_handler_component::is_enabled(void) const
{
    return m_saved_search_index != NONE;
}

/* ---------- private code */

void c_saved_search_delete_custom_search_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
        if (input_event != 0)
        {
            c_controller_interface * controller = controller_get(input_event->get_controller_index());
            if (controller->in_use())
            {
                c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
                if (player_profile != 0 &&
                    m_saved_search_index >= 0 &&
                    m_saved_search_index < player_profile->get_saved_search_count())
                {
                    c_dialog_event_handler_component::do_handle_event(update_context, event);
                }
            }
        }
    }
}

void c_saved_search_delete_custom_search_event_handler_component::do_handle_dialog_result(
    c_cui_update_context * update_context,
    s_cui_dialog_result * dialog_result)
{
    if (get_mode() == _cui_component_mode_running && dialog_result->selection_index == 0)
    {
        c_controller_interface * controller = controller_get(dialog_result->selection_event.get_controller_index());
        if (controller->in_use())
        {
            c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
            if (player_profile != 0 &&
                m_saved_search_index >= 0 &&
                m_saved_search_index < player_profile->get_saved_search_count())
            {
                player_profile->delete_saved_search(m_saved_search_index);
            }
        }
    }
}
