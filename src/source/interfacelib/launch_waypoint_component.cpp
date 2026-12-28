/* ---------- headers */

#include "interfacelib\launch_waypoint_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\components\waypoint_state_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\online\online_guide.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content_overlapped_tasks.h"

/* ---------- constants */

enum
{
    k_launch_waypoint_component_type_name = 0x0010009E,
    k_launch_waypoint_component_type_category = 9,

    k_launch_waypoint_component_property_waypoint_state = 0x000E06AE,

    k_waypoint_launch_data_version = 1,
    k_waypoint_launch_data_title_id = 0x4D53085B,

    k_waypoint_error_not_signed_in = 0x000400C7,
    k_waypoint_error_no_package = 0x000400CE,

    k_waypoint_dialog_name = 0x00060068,
};

static unsigned __int64 const k_waypoint_marketplace_offer_id = 0x4D5308CEF0000003ULL;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_launch_waypoint_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_launch_waypoint_component_type_name,
    k_launch_waypoint_component_type_category,
    cui_component_create<c_launch_waypoint_component>,
    cui_component_clone<c_launch_waypoint_component>,
    cui_component_destroy,
};

static s_cui_object_property_table_entry g_launch_waypoint_component_properties[] =
{
    {
        {
            k_launch_waypoint_component_property_waypoint_state,
            _cui_property_type_component_ptr,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_launch_waypoint_component,
            c_waypoint_state_component *,
            &c_launch_waypoint_component::get_waypoint_state>,
        cui_set_scalar_property_by_value<
            c_launch_waypoint_component,
            c_waypoint_state_component *,
            &c_launch_waypoint_component::set_waypoint_state>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_launch_waypoint_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_launch_waypoint_component_properties,
    1);

/* ---------- public code */

s_waypoint_launch_data::s_waypoint_launch_data(void) :
    version(k_waypoint_launch_data_version),
    controller_index(0xFF),
    flags(0),
    title_id(k_waypoint_launch_data_title_id),
    reserved(0)
{
}

s_waypoint_launch_data::s_waypoint_launch_data(e_controller_index in_controller_index) :
    version(k_waypoint_launch_data_version),
    controller_index(static_cast<unsigned char>((in_controller_index >= 0 && in_controller_index < 4) ? in_controller_index : 0xFF)),
    flags(0),
    title_id(k_waypoint_launch_data_title_id),
    reserved(0)
{
}

c_launch_waypoint_component::c_launch_waypoint_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_launch_waypoint_component>::get(),
        c_cui_class_property_table<c_launch_waypoint_component>::get_instance()),
    m_waypoint_state(0),
    m_dialog_reference()
{
}

c_launch_waypoint_component::c_launch_waypoint_component(c_launch_waypoint_component const & other) :
    c_event_handler_component(other),
    m_waypoint_state(other.m_waypoint_state),
    m_dialog_reference(other.m_dialog_reference)
{
}

c_waypoint_state_component * c_launch_waypoint_component::get_waypoint_state(void) const
{
    return m_waypoint_state;
}

void c_launch_waypoint_component::set_waypoint_state(c_waypoint_state_component * waypoint_state)
{
    m_waypoint_state = waypoint_state;
}

/* ---------- private code */

void c_launch_waypoint_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);
    s_cui_dialog_result dialog_result;
    if (m_dialog_reference.get_result(&dialog_result) && dialog_result.selection_index == 0)
    {
        if (m_waypoint_state == 0 || !m_waypoint_state->is_ready())
        {
            generate_event(_event_error, "cui:waypoint: no Waypoint State component provided or Waypoint State not ready");
        }
        else
        {
            e_controller_index controller_index = dialog_result.selection_event.get_controller_index();
            c_controller_interface * controller = controller_get(controller_index);
            if (!controller->is_signed_in_to_live() || controller->is_guest())
            {
                user_interface_error_manager_get()->post_error(k_waypoint_error_not_signed_in, controller_index, false);
                generate_event(_event_warning, "cui:waypoint: controller %d not signed in to Live", controller_index);
            }
            else
            {
                s_content_cross_title_enumeration_result const & enumeration_result = m_waypoint_state->get_enumeration_result();
                if (enumeration_result.platform_handle.is_valid())
                {
                    s_waypoint_launch_data launch_data(controller_index);
                    XSetLaunchData(&launch_data, sizeof(launch_data));
                    user_interface_launch_cross_title_image(enumeration_result);
                    generate_event(_event_warning, "cui:waypoint: hold on to your butts--launching Waypoint", controller_index);
                }
                else
                {
                    user_interface_error_manager_get()->post_error(k_waypoint_error_no_package, controller_index, false);
                    generate_event(_event_error, "cui:waypoint: no valid Waypoint package enumerated", controller_index);
                }
            }
        }
    }
}

void c_launch_waypoint_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
    if (input_event == 0)
    {
        generate_event(_event_error, "cui:waypoint: need input event component!");
    }
    else if (m_waypoint_state == 0)
    {
        generate_event(_event_error, "cui:waypoint: no Waypoint State component provided");
    }
    else if (!m_waypoint_state->is_ready())
    {
        generate_event(_event_error, "cui:waypoint: Waypoint State not ready!");
    }
    else
    {
        e_controller_index controller_index = input_event->get_controller_index();
        c_controller_interface * controller = controller_get(controller_index);
        if (!controller->is_signed_in_to_live() || controller->is_guest())
        {
            user_interface_error_manager_get()->post_error(k_waypoint_error_not_signed_in, controller_index, false);
            generate_event(_event_warning, "cui:waypoint: controller %d not signed in to Live", controller_index);
        }
        else
        {
            s_content_cross_title_enumeration_result const & enumeration_result = m_waypoint_state->get_enumeration_result();
            if (enumeration_result.platform_handle.is_valid())
            {
                cui_dialog_reference_create(&m_dialog_reference, update_context, controller_index, k_waypoint_dialog_name);
            }
            else
            {
                s_waypoint_launch_data launch_data(controller_index);
                XSetLaunchData(&launch_data, sizeof(launch_data));
                online_guide_show_marketplace_offer(controller_index, k_waypoint_marketplace_offer_id);
                generate_event(_event_warning, "cui:waypoint: showing Waypoint Marketplace offer", controller_index);
            }
        }
    }
}
