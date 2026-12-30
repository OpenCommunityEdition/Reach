/* ---------- headers */

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\math\integer_math.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\player_model_section_list_data_component.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_cookie_purchases.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_player_model_section_list_data_component_type_name = 0x001000FD,
    k_player_model_section_list_data_component_category = 9,

    k_property_driving_controller_index = 0x000E01F0,
    k_property_current_model = 0x000E01AA,
    k_property_has_new_supply_depot_items = 0x000E0298,
    k_property_item_count = 0x000E032F,
    k_property_item_purchase_category = 0x000E037D,
    k_property_item_name = 0x000E036B,
    k_property_item_new = 0x000E036E,

    k_property_flag_read_only = 2,
    k_property_flag_read_write = 3,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_player_model_section_list_data_component_properties[] =
{
    {
        { k_property_driving_controller_index, _cui_property_type_long, k_property_flag_read_write, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_section_list_data_component, c_player_model_section_list_data_component::t_controller_index_enum, &c_player_model_section_list_data_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_player_model_section_list_data_component, c_player_model_section_list_data_component::t_controller_index_enum, &c_player_model_section_list_data_component::set_driving_controller_index>
    },
    {
        { k_property_current_model, _cui_property_type_long, k_property_flag_read_write, &g_player_model_choice_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_section_list_data_component, c_player_model_section_list_data_component::t_player_model_choice_enum, &c_player_model_section_list_data_component::get_current_model>,
        cui_set_scalar_property_by_value<c_player_model_section_list_data_component, c_player_model_section_list_data_component::t_player_model_choice_enum, &c_player_model_section_list_data_component::set_current_model>
    },
    {
        { k_property_has_new_supply_depot_items, _cui_property_type_bool, k_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_section_list_data_component, bool, &c_player_model_section_list_data_component::get_has_new_supply_depot_items>,
        NULL
    },
    {
        { k_property_item_count, _cui_property_type_long, k_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_section_list_data_component, long, &c_player_model_section_list_data_component::get_item_count>,
        NULL
    },
    {
        { k_property_item_purchase_category, _cui_property_type_long, k_property_flag_read_only, &g_purchase_category_enum_table },
        cui_object_component_get_property_element_count<c_player_model_section_list_data_component, &c_player_model_section_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_section_list_data_component, c_player_model_section_list_data_component::t_purchase_category_enum, &c_player_model_section_list_data_component::get_item_count, &c_player_model_section_list_data_component::get_item_purchase_category>,
        NULL
    },
    {
        { k_property_item_name, _cui_property_type_string_id, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_section_list_data_component, &c_player_model_section_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_section_list_data_component, c_cui_string_id, &c_player_model_section_list_data_component::get_item_count, &c_player_model_section_list_data_component::get_item_name>,
        NULL
    },
    {
        { k_property_item_new, _cui_property_type_bool, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_section_list_data_component, &c_player_model_section_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_section_list_data_component, bool, &c_player_model_section_list_data_component::get_item_count, &c_player_model_section_list_data_component::get_item_new>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_player_model_section_list_data_component>::g_instance =
{
    NULL,
    k_player_model_section_list_data_component_type_name,
    k_player_model_section_list_data_component_category,
    cui_component_create<c_player_model_section_list_data_component>,
    cui_component_clone<c_player_model_section_list_data_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_player_model_section_list_data_component>::g_instance(
    g_player_model_section_list_data_component_properties,
    NUMBEROF(g_player_model_section_list_data_component_properties));

/* ---------- public code */

c_player_model_section_list_data_component::c_player_model_section_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_player_model_section_list_data_component>::get(),
        c_cui_class_property_table<c_player_model_section_list_data_component>::get_instance()),
    m_item_count(NONE),
    m_driving_controller_index(k_any_controller),
    m_has_new_supply_depot_items(false)
{
    memset(m_items, 0, sizeof(m_items));
    m_current_model = static_cast<e_player_model_choice>(NONE);
}

c_player_model_section_list_data_component::c_player_model_section_list_data_component(
    c_player_model_section_list_data_component const & other) :
    c_cui_object_component(other),
    m_item_count(other.m_item_count),
    m_driving_controller_index(other.m_driving_controller_index),
    m_has_new_supply_depot_items(other.m_has_new_supply_depot_items)
{
    memcpy(m_items, other.m_items, sizeof(m_items));
}

c_player_model_section_list_data_component::t_controller_index_enum c_player_model_section_list_data_component::get_driving_controller_index(void) const
{
    return t_controller_index_enum(m_driving_controller_index);
}

void c_player_model_section_list_data_component::set_driving_controller_index(t_controller_index_enum driving_controller_index)
{
    m_driving_controller_index = driving_controller_index;
}

c_player_model_section_list_data_component::t_player_model_choice_enum c_player_model_section_list_data_component::get_current_model(void) const
{
    return m_current_model;
}

void c_player_model_section_list_data_component::set_current_model(t_player_model_choice_enum current_model)
{
    m_current_model = current_model;
}

bool c_player_model_section_list_data_component::get_has_new_supply_depot_items(void) const
{
    return m_has_new_supply_depot_items;
}

long c_player_model_section_list_data_component::get_item_count(void) const
{
    return m_item_count;
}

c_player_model_section_list_data_component::t_purchase_category_enum c_player_model_section_list_data_component::get_item_purchase_category(long index) const
{
    return t_purchase_category_enum(m_items[index].purchase_category);
}

c_cui_string_id c_player_model_section_list_data_component::get_item_name(long index) const
{
    return c_cui_string_id(m_items[index].name);
}

bool c_player_model_section_list_data_component::get_item_new(long index) const
{
    return m_items[index].is_new;
}

/* ---------- private code */

void c_player_model_section_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items();
    }
}

void c_player_model_section_list_data_component::update_items(void)
{
    if (!VALID_CONTROLLER(m_driving_controller_index))
    {
        static long warning_count = 0;
        if (warning_count++ < 1)
        {
            generate_event(_event_warning, "UI:c_player_model_section_list_data_component: no driving controller bound, your options will be borked");
        }
    }

    clear_items();
    add_item(0x0002015D, _purchase_category_helmet);
    add_item(0x0002015E, _purchase_category_left_shoulder);
    add_item(0x0002015F, _purchase_category_right_shoulder);
    add_item(0x000000C1, _purchase_category_chest);
    add_item(0x0002018D, _purchase_category_wrist);
    add_item(0x0002018E, _purchase_category_utility);
    add_item(0x0002018F, _purchase_category_visor);
    add_item(0x00020190, _purchase_category_knee_guards);
    add_item(0x00020192, _purchase_category_armor_effect);
    add_item(0x00020194, _purchase_category_voice);
}

void c_player_model_section_list_data_component::clear_items(void)
{
    m_item_count = 0;
}

void c_player_model_section_list_data_component::add_item(long name, e_purchase_category purchase_category)
{
    m_has_new_supply_depot_items = false;
    if (static_cast<unsigned long>(m_item_count) < k_maximum_item_count)
    {
        s_purchasable_item_handle item_handle;
        bool is_new = false;
        c_player_profile_interface const * player_profile = NULL;
        long family_count;
        if (VALID_CONTROLLER(m_driving_controller_index))
        {
            c_controller_interface * controller = controller_get(m_driving_controller_index);
            if (controller->in_use())
            {
                player_profile = controller->get_player_profile_interface();
            }
        }
        if (player_profile != NULL)
        {
            family_count = cookie_purchase_get_family_count_in_category(purchase_category);
            for (long family_index = 0; family_index < int_max(1, family_count); family_index++)
            {
                s_purchasable_family_handle fam_handle;
                long item_count;
                if (family_count < 1)
                {
                    item_count = cookie_purchase_get_top_level_item_count_in_category(purchase_category);
                }
                else
                {
                    fam_handle = cookie_purchase_get_family_handle(purchase_category, family_index);
                    item_count = cookie_purchase_get_family_item_count(fam_handle);
                }
                for (long item_index = 0; item_index < item_count; item_index++)
                {
                    if (family_count < 1)
                    {
                        item_handle = cookie_purchase_get_top_level_item_handle(purchase_category, item_index);
                    }
                    else
                    {
                        item_handle = cookie_purchase_get_family_item_handle(fam_handle, item_index);
                    }
                    if (cookie_purchase_item_is_visible(m_driving_controller_index, item_handle))
                    {
                        long absolute_index = cookie_purchase_item_get_absolute_index(item_handle);
                        if (absolute_index != NONE && !player_profile->get_viewed_purchase_flags().test(absolute_index))
                        {
                            is_new = true;
                            break;
                        }
                    }
                }
            }
        }

        m_items[m_item_count].name = name;
        m_items[m_item_count].purchase_category = purchase_category;
        m_items[m_item_count].is_new = is_new;
        m_item_count++;
        m_has_new_supply_depot_items |= is_new;
    }
}
