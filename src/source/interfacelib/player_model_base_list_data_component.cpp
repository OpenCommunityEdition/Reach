/* ---------- headers */

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\player_model_base_list_data_component.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_cookie_purchases.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_player_model_base_list_data_component_type_name = 0x001000F6,
    k_player_model_base_list_data_component_category = 9,

    k_property_driving_controller_index = 0x000E01F0,
    k_property_current_purchase_category = 0x000E01B1,
    k_property_item_count = 0x000E032F,
    k_property_item_family_index = 0x000E0323,
    k_property_item_display_family_index = 0x000E0322,
    k_property_item_name = 0x000E036B,
    k_property_item_description = 0x000E0336,
    k_property_item_bitmap_reference = 0x000E004C,
    k_property_item_bitmap_frame = 0x000E004B,
    k_property_item_new = 0x000E036E,
    k_property_item_worn = 0x000E035C,
    k_property_initial_item_index = 0x000E02E7,

    k_property_flag_read_only = 2,
    k_property_flag_read_write = 3,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_player_model_base_list_data_component_properties[] =
{
    {
        { k_property_driving_controller_index, _cui_property_type_long, k_property_flag_read_write, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_base_list_data_component, c_player_model_base_list_data_component::t_controller_index_enum, &c_player_model_base_list_data_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_player_model_base_list_data_component, c_player_model_base_list_data_component::t_controller_index_enum, &c_player_model_base_list_data_component::set_driving_controller_index>
    },
    {
        { k_property_current_purchase_category, _cui_property_type_long, k_property_flag_read_write, &g_purchase_category_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_base_list_data_component, c_player_model_base_list_data_component::t_purchase_category_enum, &c_player_model_base_list_data_component::get_current_purchase_category>,
        cui_set_scalar_property_by_value<c_player_model_base_list_data_component, c_player_model_base_list_data_component::t_purchase_category_enum, &c_player_model_base_list_data_component::set_current_purchase_category>
    },
    {
        { k_property_item_count, _cui_property_type_long, k_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_base_list_data_component, long, &c_player_model_base_list_data_component::get_item_count>,
        NULL
    },
    {
        { k_property_item_family_index, _cui_property_type_long, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_base_list_data_component, &c_player_model_base_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_base_list_data_component, long, &c_player_model_base_list_data_component::get_item_count, &c_player_model_base_list_data_component::get_item_family_index>,
        NULL
    },
    {
        { k_property_item_display_family_index, _cui_property_type_long, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_base_list_data_component, &c_player_model_base_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_base_list_data_component, long, &c_player_model_base_list_data_component::get_item_count, &c_player_model_base_list_data_component::get_item_display_family_index>,
        NULL
    },
    {
        { k_property_item_name, _cui_property_type_string_id, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_base_list_data_component, &c_player_model_base_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_base_list_data_component, c_cui_string_id, &c_player_model_base_list_data_component::get_item_count, &c_player_model_base_list_data_component::get_item_name>,
        NULL
    },
    {
        { k_property_item_description, _cui_property_type_string_id, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_base_list_data_component, &c_player_model_base_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_base_list_data_component, c_cui_string_id, &c_player_model_base_list_data_component::get_item_count, &c_player_model_base_list_data_component::get_item_description>,
        NULL
    },
    {
        { k_property_item_bitmap_reference, _cui_property_type_tag_reference, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_base_list_data_component, &c_player_model_base_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_player_model_base_list_data_component, s_tag_reference, &c_player_model_base_list_data_component::get_item_count, &c_player_model_base_list_data_component::get_item_bitmap_reference>,
        NULL
    },
    {
        { k_property_item_bitmap_frame, _cui_property_type_long, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_base_list_data_component, &c_player_model_base_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_base_list_data_component, long, &c_player_model_base_list_data_component::get_item_count, &c_player_model_base_list_data_component::get_item_bitmap_frame>,
        NULL
    },
    {
        { k_property_item_new, _cui_property_type_bool, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_base_list_data_component, &c_player_model_base_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_base_list_data_component, bool, &c_player_model_base_list_data_component::get_item_count, &c_player_model_base_list_data_component::get_item_new>,
        NULL
    },
    {
        { k_property_item_worn, _cui_property_type_bool, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_base_list_data_component, &c_player_model_base_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_base_list_data_component, bool, &c_player_model_base_list_data_component::get_item_count, &c_player_model_base_list_data_component::get_item_worn>,
        NULL
    },
    {
        { k_property_initial_item_index, _cui_property_type_long, k_property_flag_read_only, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_reference<c_player_model_base_list_data_component, long, &c_player_model_base_list_data_component::get_initial_item_index>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_player_model_base_list_data_component>::g_instance =
{
    NULL,
    k_player_model_base_list_data_component_type_name,
    k_player_model_base_list_data_component_category,
    cui_component_create<c_player_model_base_list_data_component>,
    cui_component_clone<c_player_model_base_list_data_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_player_model_base_list_data_component>::g_instance(
    g_player_model_base_list_data_component_properties,
    NUMBEROF(g_player_model_base_list_data_component_properties));

/* ---------- public code */

c_player_model_base_list_data_component::c_player_model_base_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_player_model_base_list_data_component>::get(),
        c_cui_class_property_table<c_player_model_base_list_data_component>::get_instance()),
    m_item_count(NONE),
    m_driving_controller_index(k_any_controller),
    m_current_purchase_category(_purchase_category_none),
    m_initial_item_index(NONE)
{
    memset(m_items, 0, sizeof(m_items));
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
}

c_player_model_base_list_data_component::c_player_model_base_list_data_component(
    c_player_model_base_list_data_component const & other) :
    c_cui_object_component(other),
    m_item_count(other.m_item_count),
    m_driving_controller_index(other.m_driving_controller_index),
    m_current_purchase_category(other.m_current_purchase_category),
    m_initial_item_index(other.m_initial_item_index)
{
    memcpy(m_items, other.m_items, sizeof(m_items));
    memcpy(&m_player_configuration, &other.m_player_configuration, sizeof(m_player_configuration));
}

c_player_model_base_list_data_component::t_controller_index_enum c_player_model_base_list_data_component::get_driving_controller_index(void) const
{
    return t_controller_index_enum(m_driving_controller_index);
}

void c_player_model_base_list_data_component::set_driving_controller_index(t_controller_index_enum driving_controller_index)
{
    m_driving_controller_index = driving_controller_index;
}

c_player_model_base_list_data_component::t_purchase_category_enum c_player_model_base_list_data_component::get_current_purchase_category(void) const
{
    return t_purchase_category_enum(m_current_purchase_category);
}

void c_player_model_base_list_data_component::set_current_purchase_category(t_purchase_category_enum current_purchase_category)
{
    m_current_purchase_category = current_purchase_category;
}

long c_player_model_base_list_data_component::get_item_count(void) const
{
    return m_item_count;
}

long c_player_model_base_list_data_component::get_item_family_index(long index) const
{
    return m_items[index].family_index;
}

long c_player_model_base_list_data_component::get_item_display_family_index(long index) const
{
    return m_items[index].family_index + 1;
}

c_cui_string_id c_player_model_base_list_data_component::get_item_name(long index) const
{
    return c_cui_string_id(m_items[index].name);
}

c_cui_string_id c_player_model_base_list_data_component::get_item_description(long index) const
{
    return c_cui_string_id(m_items[index].description);
}

long c_player_model_base_list_data_component::get_item_bitmap_frame(long index) const
{
    return m_items[index].bitmap_frame;
}

bool c_player_model_base_list_data_component::get_item_new(long index) const
{
    return m_items[index].is_new;
}

bool c_player_model_base_list_data_component::get_item_worn(long index) const
{
    return m_items[index].worn;
}

bool c_player_model_base_list_data_component::get_initial_item_index(long & out_index) const
{
    bool result = false;
    if (m_initial_item_index != NONE)
    {
        out_index = m_initial_item_index;
        result = true;
    }
    return result;
}

/* ---------- private code */

void c_player_model_base_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items();
    }
}

void c_player_model_base_list_data_component::update_items(void)
{
    if (!VALID_CONTROLLER(m_driving_controller_index))
    {
        static long warning_count = 0;
        if (warning_count++ < 1)
        {
            generate_event(_event_warning, "UI:c_player_model_base_list_data_component: no driving controller bound, your options will be borked");
        }
    }

    c_player_profile_interface const * player_profile = NULL;
    s_player_configuration player_configuration;
    long default_item_index = 0;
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
        m_initial_item_index = NONE;
        player_profile->get_player_appearance(&player_configuration.client.appearance);
    }
    else
    {
        memset(&player_configuration, 0, sizeof(player_configuration));
    }

    clear_items();

    long family_count = cookie_purchase_get_family_count_in_category(m_current_purchase_category);
    for (long family_index = 0; family_index < family_count; family_index++)
    {
        long family_item_count;
        s_purchasable_family_handle family_handle;
        bool family_visible = false;
        bool family_new = false;
        bool family_worn = false;
        family_handle = cookie_purchase_get_family_handle(m_current_purchase_category, family_index);
        s_cookie_purchase_family_definition const * family_definition = cookie_purchase_family_get_definition(family_handle);
        if (family_definition != NULL)
        {
            family_item_count = cookie_purchase_get_family_item_count(family_handle);
            for (long item_index = 0; item_index < family_item_count; item_index++)
            {
                s_purchasable_item_handle item_handle;
                item_handle = cookie_purchase_get_family_item_handle(family_handle, item_index);
                if (cookie_purchase_item_is_visible(m_driving_controller_index, item_handle))
                {
                    family_visible = true;
                    if (player_profile != NULL)
                    {
                        long absolute_index = cookie_purchase_item_get_absolute_index(item_handle);
                        family_new = (absolute_index == NONE) ? false : !player_profile->get_viewed_purchase_flags().test(absolute_index);
                    }
                }
                if (m_initial_item_index == NONE && family_visible)
                {
                    if (cookie_purchase_item_is_worn(item_handle, &player_configuration))
                    {
                        family_worn = true;
                        m_initial_item_index = m_item_count;
                    }
                    s_cookie_purchase_definition const * item_definition = cookie_purchase_item_get_definition(item_handle);
                    if (item_definition != NULL && item_definition->flags.test(_cookie_purchase_flag_default))
                    {
                        default_item_index = m_item_count;
                    }
                }
            }
            if (family_visible)
            {
                add_item(
                    family_index,
                    family_definition->display_name,
                    family_definition->display_description,
                    &family_definition->display_bitmap,
                    family_definition->sprite_index,
                    family_new,
                    family_worn);
            }
        }
    }

    if (m_initial_item_index == NONE)
    {
        m_initial_item_index = default_item_index;
    }
}

void c_player_model_base_list_data_component::clear_items(void)
{
    m_item_count = 0;
}

void c_player_model_base_list_data_component::add_item(
    long family_index,
    long name,
    long description,
    s_tag_reference const * bitmap_reference,
    long bitmap_frame,
    bool is_new,
    bool worn)
{
    if (static_cast<unsigned long>(m_item_count) < k_maximum_item_count)
    {
        m_items[m_item_count].family_index = family_index;
        m_items[m_item_count].name = name;
        m_items[m_item_count].description = description;
        m_items[m_item_count].bitmap_reference = *bitmap_reference;
        m_items[m_item_count].bitmap_frame = bitmap_frame;
        m_items[m_item_count].is_new = is_new;
        m_items[m_item_count].worn = worn;
        m_item_count++;
    }
}
