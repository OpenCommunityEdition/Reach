/* ---------- headers */

#include "interfacelib\supply_depot_notification_event_handler_component.h"

#include "foundation\baselib\files\file_path.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\player_rewards\player_cookie_purchases.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\math\integer_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

static long const k_supply_depot_notification_min_delay_ms = 500;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_cui_supply_depot_notification_enabled = true;

template c_cui_component * cui_component_create<c_supply_depot_notification_event_handler_component>(void);
template c_cui_component * cui_component_clone<c_supply_depot_notification_event_handler_component>(c_cui_component const *);

template bool cui_get_scalar_property_by_return_value<
    c_supply_depot_notification_event_handler_component,
    c_supply_depot_notification_event_handler_component::t_controller_index_enum,
    &c_supply_depot_notification_event_handler_component::get_driving_controller_index>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_supply_depot_notification_event_handler_component,
    c_supply_depot_notification_event_handler_component::t_controller_index_enum,
    &c_supply_depot_notification_event_handler_component::set_driving_controller_index>(void *, long, s_cui_property_value const *);

static s_cui_object_property_table_entry g_supply_depot_notification_event_handler_component_properties[] =
{
    {
        { 0x000E01F0, _cui_property_type_long, 3, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_supply_depot_notification_event_handler_component,
            c_supply_depot_notification_event_handler_component::t_controller_index_enum,
            &c_supply_depot_notification_event_handler_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_supply_depot_notification_event_handler_component,
            c_supply_depot_notification_event_handler_component::t_controller_index_enum,
            &c_supply_depot_notification_event_handler_component::set_driving_controller_index>
    }
};

s_cui_component_description const c_cui_class_component_description<c_supply_depot_notification_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_dialog_event_handler_component>::get()),
    0x00100159,
    13,
    &cui_component_create<c_supply_depot_notification_event_handler_component>,
    &cui_component_clone<c_supply_depot_notification_event_handler_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_supply_depot_notification_event_handler_component>::g_instance(
    c_cui_class_property_table<c_dialog_event_handler_component>::get_instance(),
    g_supply_depot_notification_event_handler_component_properties,
    sizeof(g_supply_depot_notification_event_handler_component_properties) / sizeof(g_supply_depot_notification_event_handler_component_properties[0]));

/* ---------- public code */

c_supply_depot_notification_event_handler_component::c_supply_depot_notification_event_handler_component(void) :
    c_dialog_event_handler_component(
        c_cui_class_component_description<c_supply_depot_notification_event_handler_component>::get(),
        c_cui_class_property_table<c_supply_depot_notification_event_handler_component>::get_instance()),
    m_delay_ms(1000),
    m_last_update_ms(0),
    m_driving_controller_index(k_no_controller),
    m_notified(false)
{
}

c_supply_depot_notification_event_handler_component::c_supply_depot_notification_event_handler_component(c_supply_depot_notification_event_handler_component const & other) :
    c_dialog_event_handler_component(other),
    m_delay_ms(other.m_delay_ms),
    m_last_update_ms(other.m_last_update_ms),
    m_driving_controller_index(other.m_driving_controller_index),
    m_notified(other.m_notified)
{
}

c_supply_depot_notification_event_handler_component::t_controller_index_enum c_supply_depot_notification_event_handler_component::get_driving_controller_index(void) const
{
    return t_controller_index_enum(m_driving_controller_index);
}

void c_supply_depot_notification_event_handler_component::set_driving_controller_index(t_controller_index_enum controller_index)
{
    m_driving_controller_index = controller_index;
}

/* ---------- private code */

void c_supply_depot_notification_event_handler_component::do_update(c_cui_update_context * update_context)
{
    c_dialog_event_handler_component::do_update(update_context);

    if (get_mode() == _cui_component_mode_running)
    {
        if (m_last_update_ms == 0)
        {
            m_last_update_ms = update_context->get_milliseconds();
        }
        long elapsed_ms = update_context->get_milliseconds() - m_last_update_ms;

        if (!m_notified
            && m_driving_controller_index >= 0
            && m_driving_controller_index < k_number_of_controllers
            && g_cui_supply_depot_notification_enabled)
        {
            c_cui_screen_manager * screen_manager = cui_screen_manager_get();
            if (!screen_manager->get_active_in_category(static_cast<e_window_index>(4), static_cast<e_cui_screen_category>(0))
                && !screen_manager->get_active_in_category(static_cast<e_window_index>(4), static_cast<e_cui_screen_category>(2))
                && !screen_manager->get_active_in_category(static_cast<e_window_index>(4), static_cast<e_cui_screen_category>(3))
                && !screen_manager->get_active_in_category(static_cast<e_window_index>(4), static_cast<e_cui_screen_category>(12))
                && !screen_manager->get_active_in_category(static_cast<e_window_index>(4), static_cast<e_cui_screen_category>(13)))
            {
                m_delay_ms = int_max(m_delay_ms - elapsed_ms, 0);
                if (m_delay_ms <= 0)
                {
                    c_controller_interface * controller = controller_get(m_driving_controller_index);
                    if (controller->in_use()
                        && !controller->is_unsigned_in_user()
                        && !controller->is_guest()
                        && user_interface_controller_get_signed_in_controller_count() == 1)
                    {
                        c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
                        if (profile)
                        {
                            c_big_flags<256> notified_flags;
                            c_big_flags<256> new_items = profile->get_notified_purchase_flags();
                            cookie_purchase_item_do_auto_buy(m_driving_controller_index);
                            if (profile && cookie_purchase_item_test_new_items(
                                m_driving_controller_index,
                                new_items,
                                true,
                                true,
                                false,
                                true,
                                &notified_flags))
                            {
                                notified_flags |= new_items;
                                profile->set_notified_purchase_flags(notified_flags, true);
                                if (!new_items.is_clear())
                                {
                                    show_dialog(m_driving_controller_index, update_context, 0x00060063);
                                }
                            }
                            m_notified = true;
                        }
                    }
                }
            }
            else
            {
                m_delay_ms = int_min(k_supply_depot_notification_min_delay_ms, m_delay_ms);
            }
        }

        m_last_update_ms = update_context->get_milliseconds();
    }
}

void c_supply_depot_notification_event_handler_component::do_handle_dialog_result(
    c_cui_update_context * update_context,
    s_cui_dialog_result * dialog_result)
{
}
