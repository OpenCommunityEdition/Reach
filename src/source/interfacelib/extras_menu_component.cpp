/* ---------- headers */

#include "interfacelib\extras_menu_component.h"

#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_marketplace.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_extras_menu_component_type_name = 0x00100052,
    k_extras_menu_component_category = 9,
    k_string_id_extras_menu_bad_controller = 0x000400B8,
    k_string_id_extras_portal_unavailable = 0x000400B9,
    k_string_id_none = -1
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_extras_menu_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_extras_menu_component_type_name,
    k_extras_menu_component_category,
    cui_component_create<c_extras_menu_component>,
    cui_component_clone<c_extras_menu_component>,
    cui_component_destroy
};

/* ---------- public code */

c_extras_menu_component::c_extras_menu_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_extras_menu_component>::get(),
        c_cui_class_property_table<c_event_handler_component>::get_instance()),
    m_dialog_reference()
{
}

c_extras_menu_component::c_extras_menu_component(c_extras_menu_component const & other) :
    c_event_handler_component(other),
    m_dialog_reference(other.m_dialog_reference)
{
}

/* ---------- private code */

void c_extras_menu_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);

    if (get_mode() == _cui_component_mode_running && input_event != NULL)
    {
        e_controller_index controller_index = input_event->get_controller_index();
        long error_name = k_string_id_none;

        if (controller_index == k_no_controller)
        {
            error_name = k_string_id_extras_menu_bad_controller;
        }
        else
        {
            c_controller_interface * controller = controller_get(controller_index);

            if (!controller->is_signed_in_to_live() || controller->is_guest())
            {
                error_name = k_string_id_extras_menu_bad_controller;
            }
            else
            {
                c_player_marketplace * marketplace = c_player_marketplace::get(input_event->get_controller_index());

                if (!marketplace->subscription_get_valid() || marketplace->get_portal_offer_count() == 0)
                {
                    error_name = k_string_id_extras_portal_unavailable;
                }
                else
                {
                    marketplace->show_portal_marketplace_ui();
                }
            }
        }

        if (error_name != k_string_id_none)
        {
            user_interface_error_manager_get()->post_error(error_name, controller_index, false);
        }
    }
}
