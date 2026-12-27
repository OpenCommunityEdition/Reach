/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\emblem_update_new_item_record_component.h"
#include "omaha\game\player_rewards\player_cookie_purchases.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"

/* ---------- constants */

enum
{
    k_emblem_update_new_item_record_component_type_name = 0x00100045,
    k_emblem_update_new_item_record_component_category = 9,
    k_emblem_update_new_item_record_property_driving_controller_index = 0x000E01F0,
    k_emblem_update_new_item_record_property_foreground_image_index = 0x000E024C,
    k_emblem_update_new_item_record_property_background_image_index = 0x000E003B
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_emblem_update_new_item_record_component_properties[] =
{
    {
        { k_emblem_update_new_item_record_property_driving_controller_index, _cui_property_type_long, 1, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_emblem_update_new_item_record_component,
            c_emblem_update_new_item_record_component::t_controller_index_enum,
            &c_emblem_update_new_item_record_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_emblem_update_new_item_record_component,
            c_emblem_update_new_item_record_component::t_controller_index_enum,
            &c_emblem_update_new_item_record_component::set_driving_controller_index>
    },
    {
        { k_emblem_update_new_item_record_property_foreground_image_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_emblem_update_new_item_record_component,
            long,
            &c_emblem_update_new_item_record_component::get_emblem_foreground_image_index>,
        cui_set_scalar_property_by_value<
            c_emblem_update_new_item_record_component,
            long,
            &c_emblem_update_new_item_record_component::set_emblem_foreground_image_index>
    },
    {
        { k_emblem_update_new_item_record_property_background_image_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_emblem_update_new_item_record_component,
            long,
            &c_emblem_update_new_item_record_component::get_emblem_background_image_index>,
        cui_set_scalar_property_by_value<
            c_emblem_update_new_item_record_component,
            long,
            &c_emblem_update_new_item_record_component::set_emblem_background_image_index>
    }
};

s_cui_component_description const c_cui_class_component_description<c_emblem_update_new_item_record_component>::g_instance =
{
    NULL,
    k_emblem_update_new_item_record_component_type_name,
    k_emblem_update_new_item_record_component_category,
    cui_component_create<c_emblem_update_new_item_record_component>,
    cui_component_clone<c_emblem_update_new_item_record_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_emblem_update_new_item_record_component>::g_instance(
    g_emblem_update_new_item_record_component_properties,
    sizeof(g_emblem_update_new_item_record_component_properties) / sizeof(g_emblem_update_new_item_record_component_properties[0]));

/* ---------- public code */

c_emblem_update_new_item_record_component::c_emblem_update_new_item_record_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_emblem_update_new_item_record_component>::get(),
        c_cui_class_property_table<c_emblem_update_new_item_record_component>::get_instance()),
    m_driving_controller_index(k_any_controller),
    m_emblem_foreground_image_index(-1),
    m_emblem_background_image_index(-1)
{
}

c_emblem_update_new_item_record_component::c_emblem_update_new_item_record_component(
    c_emblem_update_new_item_record_component const & other) :
    c_cui_object_component(other),
    m_driving_controller_index(other.m_driving_controller_index),
    m_emblem_foreground_image_index(other.m_emblem_foreground_image_index),
    m_emblem_background_image_index(other.m_emblem_background_image_index)
{
}

void c_emblem_update_new_item_record_component::set_emblem_foreground_image_index(
    long emblem_foreground_image_index)
{
    m_emblem_foreground_image_index = emblem_foreground_image_index;
    if (get_mode() == _cui_component_mode_running)
    {
        long item_absolute_index = cookie_purchase_get_absolute_index_for_emblem_index(
            _purchase_category_foreground_emblem,
            m_emblem_foreground_image_index);
        mark_item_as_seen(m_driving_controller_index, item_absolute_index);
    }
}

void c_emblem_update_new_item_record_component::set_emblem_background_image_index(
    long emblem_background_image_index)
{
    m_emblem_background_image_index = emblem_background_image_index;
    if (get_mode() == _cui_component_mode_running)
    {
        long item_absolute_index = cookie_purchase_get_absolute_index_for_emblem_index(
            _purchase_category_background_emblem,
            m_emblem_background_image_index);
        mark_item_as_seen(m_driving_controller_index, item_absolute_index);
    }
}

/* ---------- private code */

void c_emblem_update_new_item_record_component::mark_item_as_seen(
    t_controller_index_enum controller_index,
    long item_absolute_index)
{
    if (item_absolute_index != NONE && VALID_CONTROLLER(controller_index))
    {
        c_controller_interface * controller = controller_get(m_driving_controller_index);
        c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
        if (player_profile != NULL)
        {
            c_big_flags<256> viewed_purchase_flags = player_profile->get_viewed_purchase_flags();
            if (!viewed_purchase_flags.test(item_absolute_index))
            {
                viewed_purchase_flags.set(item_absolute_index, true);
                player_profile->set_viewed_purchase_flags(viewed_purchase_flags, true);
            }
        }
    }
}
