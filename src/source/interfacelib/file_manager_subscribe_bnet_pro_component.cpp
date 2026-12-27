/* ---------- headers */

#include "interfacelib\file_manager_subscribe_bnet_pro_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_marketplace.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_file_manager_subscribe_bnet_pro_component_type_name = 0x00100064,
    k_file_manager_subscribe_bnet_pro_component_category = 13,
    k_property_driving_controller_index = 0x000E01F0,
    k_property_button_text = 0x000E0063,
    k_property_message_text = 0x000E043B,
    k_property_is_subscribed = 0x000E0318,
    k_property_is_subscribed_renew = 0x000E0319,
    k_error_bnet_pro_currently_subscribed = 0x00040009,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_file_manager_subscribe_bnet_pro_component_properties[] =
{
    {
        { k_property_driving_controller_index, _cui_property_type_long, 1, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_manager_subscribe_bnet_pro_component,
            c_file_manager_subscribe_bnet_pro_component::t_controller_index,
            &c_file_manager_subscribe_bnet_pro_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_file_manager_subscribe_bnet_pro_component,
            c_file_manager_subscribe_bnet_pro_component::t_controller_index,
            &c_file_manager_subscribe_bnet_pro_component::set_driving_controller_index>,
    },
    {
        { k_property_button_text, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_manager_subscribe_bnet_pro_component,
            wchar_t const *,
            &c_file_manager_subscribe_bnet_pro_component::get_button_text>,
        NULL,
    },
    {
        { k_property_message_text, _cui_property_type_const_wchar_ptr, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_manager_subscribe_bnet_pro_component,
            wchar_t const *,
            &c_file_manager_subscribe_bnet_pro_component::get_message_text>,
        NULL,
    },
    {
        { k_property_is_subscribed, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_manager_subscribe_bnet_pro_component,
            bool,
            &c_file_manager_subscribe_bnet_pro_component::is_subscribed>,
        NULL,
    },
    {
        { k_property_is_subscribed_renew, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_file_manager_subscribe_bnet_pro_component,
            bool,
            &c_file_manager_subscribe_bnet_pro_component::is_subscribed_renew>,
        NULL,
    },
};

template<>
s_cui_component_description const c_cui_class_component_description<c_file_manager_subscribe_bnet_pro_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_file_manager_subscribe_bnet_pro_component_type_name,
    k_file_manager_subscribe_bnet_pro_component_category,
    &cui_component_create<c_file_manager_subscribe_bnet_pro_component>,
    &cui_component_clone<c_file_manager_subscribe_bnet_pro_component>,
    &cui_component_destroy,
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_file_manager_subscribe_bnet_pro_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_file_manager_subscribe_bnet_pro_component_properties,
    NUMBEROF(g_file_manager_subscribe_bnet_pro_component_properties));

/* ---------- public code */

c_file_manager_subscribe_bnet_pro_component::c_file_manager_subscribe_bnet_pro_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_file_manager_subscribe_bnet_pro_component>::get(),
        c_cui_class_property_table<c_file_manager_subscribe_bnet_pro_component>::get_instance()),
    m_is_subscribed(false),
    m_is_subscribed_renew(false)
{
}

c_file_manager_subscribe_bnet_pro_component::c_file_manager_subscribe_bnet_pro_component(
    c_file_manager_subscribe_bnet_pro_component const & other) :
    c_event_handler_component(other),
    m_driving_controller_index(other.m_driving_controller_index),
    m_is_subscribed(other.m_is_subscribed),
    m_is_subscribed_renew(other.m_is_subscribed_renew),
    m_button_text(other.m_button_text),
    m_message_text(other.m_message_text)
{
}

bool get_bnet_pro_button_text(e_controller_index controller_index, c_static_wchar_string<256> & out_text)
{
    bool result = false;
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        c_player_marketplace * marketplace = c_player_marketplace::get(controller_index);
        if (marketplace->subscription_get_valid())
        {
            out_text.set(marketplace->subscription_get_message(c_player_marketplace::_message_type_file_share_button));
            result = true;
        }
    }
    return result;
}

bool get_bnet_pro_message_text(e_controller_index controller_index, c_static_wchar_string<256> & out_text)
{
    bool result = false;
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        c_player_marketplace * marketplace = c_player_marketplace::get(controller_index);
        if (marketplace->subscription_get_valid())
        {
            out_text.set(marketplace->subscription_get_message(c_player_marketplace::_message_type_file_share_message));
            result = true;
        }
    }
    return result;
}

c_player_marketplace::e_subscription_status get_bnet_pro_status(e_controller_index controller_index)
{
    c_player_marketplace::e_subscription_status status = c_player_marketplace::_subscription_status_none;
    if (VALID_CONTROLLER(controller_index) && controller_get(controller_index)->in_use())
    {
        c_player_marketplace * marketplace = c_player_marketplace::get(controller_index);
        status = marketplace->get_subscription_status();
    }
    return status;
}

/* ---------- private code */

void c_file_manager_subscribe_bnet_pro_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        get_bnet_pro_button_text(m_driving_controller_index, m_button_text);
        get_bnet_pro_message_text(m_driving_controller_index, m_message_text);
        c_player_marketplace::e_subscription_status status = get_bnet_pro_status(m_driving_controller_index);
        m_is_subscribed = status == c_player_marketplace::_subscription_status_subscribed;
        m_is_subscribed_renew = status == c_player_marketplace::_subscription_status_subscribed_renew;
    }
}

void c_file_manager_subscribe_bnet_pro_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
        if (input_event != NULL)
        {
            c_player_marketplace * marketplace;
            e_controller_index controller_index = input_event->get_controller_index();
            marketplace = c_player_marketplace::get(controller_index);
            if (marketplace->subscription_get_valid())
            {
                if (marketplace->subscription_get_next_offer_id() != 0)
                {
                    marketplace->show_purchase_ui(marketplace->subscription_get_next_offer_id());
                }
                else if (marketplace->get_subscription_status() == c_player_marketplace::_subscription_status_subscribed)
                {
                    user_interface_error_manager_get()->post_error_with_custom_message(
                        k_error_bnet_pro_currently_subscribed,
                        marketplace->subscription_get_message(
                            c_player_marketplace::_message_type_currently_subscribed_message),
                        controller_index,
                        false);
                }
            }
        }
    }
}
