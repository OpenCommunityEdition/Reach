/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\player_rewards_update_auto_buy_component.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\player_rewards\player_cookie_purchases.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"

/* ---------- constants */

enum
{
    k_player_rewards_update_auto_buy_component_type_name = 0x00100103,
    k_player_rewards_update_auto_buy_component_category = 9,
    k_player_rewards_update_auto_buy_property_driving_controller_index = 0x000E01F0
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_player_rewards_update_auto_buy_component_properties[] =
{
    {
        { k_player_rewards_update_auto_buy_property_driving_controller_index, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_player_rewards_update_auto_buy_component,
            c_player_rewards_update_auto_buy_component::t_controller_index_enum,
            &c_player_rewards_update_auto_buy_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_player_rewards_update_auto_buy_component,
            c_player_rewards_update_auto_buy_component::t_controller_index_enum,
            &c_player_rewards_update_auto_buy_component::set_driving_controller_index>
    }
};

s_cui_component_description const c_cui_class_component_description<c_player_rewards_update_auto_buy_component>::g_instance =
{
    NULL,
    k_player_rewards_update_auto_buy_component_type_name,
    k_player_rewards_update_auto_buy_component_category,
    cui_component_create<c_player_rewards_update_auto_buy_component>,
    cui_component_clone<c_player_rewards_update_auto_buy_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_player_rewards_update_auto_buy_component>::g_instance(
    g_player_rewards_update_auto_buy_component_properties,
    sizeof(g_player_rewards_update_auto_buy_component_properties) / sizeof(g_player_rewards_update_auto_buy_component_properties[0]));

/* ---------- public code */

c_player_rewards_update_auto_buy_component::c_player_rewards_update_auto_buy_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_player_rewards_update_auto_buy_component>::get(),
        c_cui_class_property_table<c_player_rewards_update_auto_buy_component>::get_instance()),
    m_driving_controller_index(k_any_controller)
{
}

c_player_rewards_update_auto_buy_component::c_player_rewards_update_auto_buy_component(
    c_player_rewards_update_auto_buy_component const & other) :
    c_cui_object_component(other),
    m_driving_controller_index(other.m_driving_controller_index)
{
}

/* ---------- private code */

void c_player_rewards_update_auto_buy_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    if (get_mode() == _cui_component_mode_running)
    {
        if (!VALID_CONTROLLER(m_driving_controller_index))
        {
            static long s_no_controller_warning_count = 0;
            if (s_no_controller_warning_count++ < 1)
            {
                generate_event(_event_warning, "UI:c_player_rewards_update_auto_buy_component: no driving controller bound, your options will be borked");
            }
        }

        if (VALID_CONTROLLER(m_driving_controller_index) && cookie_purchase_item_do_auto_buy(m_driving_controller_index))
        {
            c_controller_interface * controller = controller_get(m_driving_controller_index);
            if (controller->in_use())
            {
                c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
                if (player_profile != NULL)
                {
                    c_big_flags<256> new_notified_flags;
                    c_big_flags<256> already_notified_flags = player_profile->get_notified_purchase_flags();
                    if (cookie_purchase_item_test_new_items(m_driving_controller_index, already_notified_flags, true, true, false, true, &new_notified_flags))
                    {
                        new_notified_flags |= already_notified_flags;
                        player_profile->set_notified_purchase_flags(new_notified_flags, true);
                    }
                }
            }
        }
    }
}
