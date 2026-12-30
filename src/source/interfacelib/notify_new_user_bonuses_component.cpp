/* ---------- headers */

#include "interfacelib\notify_new_user_bonuses_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum
{
    k_notify_new_user_bonuses_component_type_name = 0x001000D4,
    k_notify_new_user_bonuses_component_category = 9,

    k_property_driving_controller_index = 0x000E01F0,
    k_property_initial_credits_message_string_id = 0x000E02E4,
    k_property_loyalty_credits_message_string_id = 0x000E03C9,
    k_property_generic_credits_message_string_id = 0x000E0288,
    k_property_initial_credits_amount = 0x000E02E3,
    k_property_loyalty_credits_amount = 0x000E03C8,
    k_property_generic_credits_amount = 0x000E0287,

    k_toast_new_user_generic_credits = 0x00040004,
    k_toast_new_user_initial_credits = 0x00040005,
    k_toast_new_user_loyalty_credits = 0x00040006,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_notify_new_user_bonuses_component_properties[] =
{
    {
        { k_property_driving_controller_index, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_notify_new_user_bonuses_component, c_notify_new_user_bonuses_component::t_controller_index_enum, &c_notify_new_user_bonuses_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_notify_new_user_bonuses_component, c_notify_new_user_bonuses_component::t_controller_index_enum, &c_notify_new_user_bonuses_component::set_driving_controller_index>,
    },
    {
        { k_property_initial_credits_message_string_id, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_notify_new_user_bonuses_component, c_cui_string_id, &c_notify_new_user_bonuses_component::get_initial_credits_message_string_id>,
        cui_set_scalar_property_by_value<c_notify_new_user_bonuses_component, c_cui_string_id, &c_notify_new_user_bonuses_component::set_initial_credits_message_string_id>,
    },
    {
        { k_property_loyalty_credits_message_string_id, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_notify_new_user_bonuses_component, c_cui_string_id, &c_notify_new_user_bonuses_component::get_loyalty_credits_message_string_id>,
        cui_set_scalar_property_by_value<c_notify_new_user_bonuses_component, c_cui_string_id, &c_notify_new_user_bonuses_component::set_loyalty_credits_message_string_id>,
    },
    {
        { k_property_generic_credits_message_string_id, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_notify_new_user_bonuses_component, c_cui_string_id, &c_notify_new_user_bonuses_component::get_generic_credits_message_string_id>,
        cui_set_scalar_property_by_value<c_notify_new_user_bonuses_component, c_cui_string_id, &c_notify_new_user_bonuses_component::set_generic_credits_message_string_id>,
    },
    {
        { k_property_initial_credits_amount, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_notify_new_user_bonuses_component, long, &c_notify_new_user_bonuses_component::get_initial_credits_amount>,
        NULL,
    },
    {
        { k_property_loyalty_credits_amount, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_notify_new_user_bonuses_component, long, &c_notify_new_user_bonuses_component::get_loyalty_credits_amount>,
        NULL,
    },
    {
        { k_property_generic_credits_amount, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_notify_new_user_bonuses_component, long, &c_notify_new_user_bonuses_component::get_generic_credits_amount>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_notify_new_user_bonuses_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_object_component>::get()),
    k_notify_new_user_bonuses_component_type_name,
    k_notify_new_user_bonuses_component_category,
    cui_component_create<c_notify_new_user_bonuses_component>,
    cui_component_clone<c_notify_new_user_bonuses_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_notify_new_user_bonuses_component>::g_instance(
    g_notify_new_user_bonuses_component_properties,
    sizeof(g_notify_new_user_bonuses_component_properties) / sizeof(g_notify_new_user_bonuses_component_properties[0]));

/* ---------- public code */

c_notify_new_user_bonuses_component::c_notify_new_user_bonuses_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_notify_new_user_bonuses_component>::get(),
        c_cui_class_property_table<c_notify_new_user_bonuses_component>::get_instance()),
    m_driving_controller_index(static_cast<e_controller_index>(255)),
    m_next_toast_time(NONE),
    m_initial_credits_amount(NONE),
    m_loyalty_credits_amount(NONE),
    m_generic_credits_amount(NONE),
    m_initial_credits_message_string_id(k_string_id_invalid),
    m_loyalty_credits_message_string_id(k_string_id_invalid),
    m_generic_credits_message_string_id(k_string_id_invalid)
{
}

c_notify_new_user_bonuses_component::c_notify_new_user_bonuses_component(c_notify_new_user_bonuses_component const & other) :
    c_cui_object_component(other),
    m_driving_controller_index(other.m_driving_controller_index),
    m_next_toast_time(other.m_next_toast_time),
    m_initial_credits_amount(other.m_initial_credits_amount),
    m_loyalty_credits_amount(other.m_loyalty_credits_amount),
    m_generic_credits_amount(other.m_generic_credits_amount),
    m_initial_credits_message_string_id(other.m_initial_credits_message_string_id),
    m_loyalty_credits_message_string_id(other.m_loyalty_credits_message_string_id),
    m_generic_credits_message_string_id(other.m_generic_credits_message_string_id)
{
}

c_notify_new_user_bonuses_component::t_controller_index_enum c_notify_new_user_bonuses_component::get_driving_controller_index(void) const
{
    return t_controller_index_enum(m_driving_controller_index);
}

void c_notify_new_user_bonuses_component::set_driving_controller_index(t_controller_index_enum driving_controller_index)
{
    m_driving_controller_index = driving_controller_index;
}

c_cui_string_id c_notify_new_user_bonuses_component::get_initial_credits_message_string_id(void) const
{
    return c_cui_string_id(m_initial_credits_message_string_id);
}

void c_notify_new_user_bonuses_component::set_initial_credits_message_string_id(c_cui_string_id string_id)
{
    m_initial_credits_message_string_id = string_id;
}

c_cui_string_id c_notify_new_user_bonuses_component::get_loyalty_credits_message_string_id(void) const
{
    return c_cui_string_id(m_loyalty_credits_message_string_id);
}

void c_notify_new_user_bonuses_component::set_loyalty_credits_message_string_id(c_cui_string_id string_id)
{
    m_loyalty_credits_message_string_id = string_id;
}

c_cui_string_id c_notify_new_user_bonuses_component::get_generic_credits_message_string_id(void) const
{
    return c_cui_string_id(m_generic_credits_message_string_id);
}

void c_notify_new_user_bonuses_component::set_generic_credits_message_string_id(c_cui_string_id string_id)
{
    m_generic_credits_message_string_id = string_id;
}

/* ---------- private code */

void c_notify_new_user_bonuses_component::do_update(c_cui_update_context * update_context)
{
    if (get_mode() == _cui_component_mode_running)
    {
        update(update_context);
    }
}

void c_notify_new_user_bonuses_component::update(c_cui_update_context * update_context)
{
    if (!VALID_INDEX(m_driving_controller_index, k_number_of_controllers))
    {
        static long s_warned = 0;
        if (s_warned++ < 1)
        {
            generate_event(_event_warning, "UI:notify_new_user_bonuses: no driving controller bound, you won't get notifications");
        }
    }

    if (VALID_INDEX(m_driving_controller_index, k_number_of_controllers))
    {
        long alert_name;
        c_controller_interface * controller = controller_get(m_driving_controller_index);
        c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
        alert_name = k_string_id_invalid;
        c_gui_error_manager * error_manager = user_interface_error_manager_get();

        if (controller->in_use()
            && !controller->is_guest()
            && !controller->is_unsigned_in_user()
            && profile != NULL
            && error_manager != NULL)
        {
            if (m_next_toast_time == NONE)
            {
                m_next_toast_time = update_context->get_milliseconds() + 500;
                m_initial_credits_amount = 5000;
                m_loyalty_credits_amount = profile->get_new_user_loyalty_bonus();
                m_generic_credits_amount = profile->get_generic_bonus();
            }
            else if (error_manager->any_error_active_for_controller(m_driving_controller_index))
            {
                m_next_toast_time = update_context->get_milliseconds() + 200;
            }
            else if (static_cast<unsigned long>(m_next_toast_time) < update_context->get_milliseconds())
            {
                long message_string_id = k_string_id_invalid;

                if (!profile->test_new_user_experience_flag(_new_user_experience_1))
                {
                    alert_name = k_toast_new_user_initial_credits;
                    message_string_id = m_initial_credits_message_string_id;
                    profile->set_new_user_experience_flag(_new_user_experience_1, true, true);
                }
                else if (profile->get_new_user_loyalty_bonus() > 0)
                {
                    alert_name = k_toast_new_user_loyalty_credits;
                    message_string_id = m_loyalty_credits_message_string_id;
                    profile->set_new_user_loyalty_bonus(0, true);
                }
                else if (profile->get_generic_bonus() > 0)
                {
                    alert_name = k_toast_new_user_generic_credits;
                    message_string_id = m_generic_credits_message_string_id;
                    profile->set_generic_bonus(0, true);
                }

                if (alert_name != k_string_id_invalid)
                {
                    if (message_string_id != k_string_id_invalid && message_string_id != 0)
                    {
                        c_static_wchar_string<256> custom_message;
                        if (update_context->evaluate_string(this, message_string_id, custom_message.get_buffer(), custom_message.max_length()))
                        {
                            error_manager->post_controller_toast_with_custom_message(alert_name, m_driving_controller_index, NULL, custom_message.get_string());
                        }
                    }
                    else
                    {
                        error_manager->post_controller_toast(alert_name, m_driving_controller_index);
                    }
                }
                m_next_toast_time = update_context->get_milliseconds() + 2000;
            }
        }
    }
}
