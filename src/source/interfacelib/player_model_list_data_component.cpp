/* ---------- headers */

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\player_model_list_data_component.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_cookie_purchases.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_player_model_list_data_component_type_name = 0x001000F9,
    k_player_model_list_data_component_category = 9,

    k_property_driving_controller_index = 0x000E01F0,
    k_property_item_count = 0x000E032F,
    k_property_item_name = 0x000E036B,
    k_property_item_model = 0x000E0376,
    k_property_item_player_model_elite = 0x000E033D,

    k_property_flag_read_only = 2,
    k_property_flag_read_write = 3,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_player_model_list_data_component_properties[] =
{
    {
        { k_property_driving_controller_index, _cui_property_type_long, k_property_flag_read_write, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_list_data_component, c_player_model_list_data_component::t_controller_index_enum, &c_player_model_list_data_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_player_model_list_data_component, c_player_model_list_data_component::t_controller_index_enum, &c_player_model_list_data_component::set_driving_controller_index>
    },
    {
        { k_property_item_count, _cui_property_type_long, k_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_list_data_component, long, &c_player_model_list_data_component::get_item_count>,
        NULL
    },
    {
        { k_property_item_name, _cui_property_type_string_id, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_list_data_component, &c_player_model_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_list_data_component, c_cui_string_id, &c_player_model_list_data_component::get_item_count, &c_player_model_list_data_component::get_item_name>,
        NULL
    },
    {
        { k_property_item_model, _cui_property_type_long, k_property_flag_read_only, &g_player_model_choice_enum_table },
        cui_object_component_get_property_element_count<c_player_model_list_data_component, &c_player_model_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_list_data_component, c_player_model_list_data_component::t_player_model_choice_enum, &c_player_model_list_data_component::get_item_count, &c_player_model_list_data_component::get_item_model>,
        NULL
    },
    {
        { k_property_item_player_model_elite, _cui_property_type_long, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_list_data_component, &c_player_model_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_list_data_component, long, &c_player_model_list_data_component::get_item_count, &c_player_model_list_data_component::get_item_player_model_elite>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_player_model_list_data_component>::g_instance =
{
    NULL,
    k_player_model_list_data_component_type_name,
    k_player_model_list_data_component_category,
    cui_component_create<c_player_model_list_data_component>,
    cui_component_clone<c_player_model_list_data_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_player_model_list_data_component>::g_instance(
    g_player_model_list_data_component_properties,
    NUMBEROF(g_player_model_list_data_component_properties));

/* ---------- public code */

c_player_model_list_data_component::c_player_model_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_player_model_list_data_component>::get(),
        c_cui_class_property_table<c_player_model_list_data_component>::get_instance()),
    m_item_count(NONE),
    m_driving_controller_index(k_any_controller),
    m_initial_item_index(NONE)
{
    memset(m_items, 0, sizeof(m_items));
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
}

c_player_model_list_data_component::c_player_model_list_data_component(
    c_player_model_list_data_component const & other) :
    c_cui_object_component(other),
    m_item_count(other.m_item_count),
    m_driving_controller_index(other.m_driving_controller_index),
    m_initial_item_index(other.m_initial_item_index)
{
    memcpy(m_items, other.m_items, sizeof(m_items));
    memcpy(&m_player_configuration, &other.m_player_configuration, sizeof(m_player_configuration));
}

c_player_model_list_data_component::t_controller_index_enum c_player_model_list_data_component::get_driving_controller_index(void) const
{
    return t_controller_index_enum(m_driving_controller_index);
}

void c_player_model_list_data_component::set_driving_controller_index(t_controller_index_enum driving_controller_index)
{
    m_driving_controller_index = driving_controller_index;
}

long c_player_model_list_data_component::get_item_count(void) const
{
    return m_item_count;
}

c_cui_string_id c_player_model_list_data_component::get_item_name(long index) const
{
    return c_cui_string_id(m_items[index].name);
}

c_player_model_list_data_component::t_player_model_choice_enum c_player_model_list_data_component::get_item_model(long index) const
{
    return m_items[index].model;
}

long c_player_model_list_data_component::get_item_player_model_elite(long index) const
{
    return m_items[index].player_model_elite;
}

/* ---------- private code */

void c_player_model_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items();
    }
}

void c_player_model_list_data_component::update_items(void)
{
    if (!VALID_CONTROLLER(m_driving_controller_index))
    {
        static long warning_count = 0;
        if (warning_count++ < 1)
        {
            generate_event(_event_warning, "UI:c_player_model_list_data_component: no driving controller bound, your options will be borked");
        }
    }

    clear_items();

    if (VALID_CONTROLLER(m_driving_controller_index))
    {
        s_purchasable_item_handle item_handle;
        long count;
        s_cookie_purchase_definition const * purchase_def;
        t_player_model_choice_enum model_choice;
        model_choice = _player_model_choice_spartan;
        add_item(0x15E, model_choice, m_player_configuration.client.appearance.model_customization[_player_model_customization_area_elite]);

        model_choice = _player_model_choice_elite;
        count = cookie_purchase_get_top_level_item_count_in_category(_purchase_category_elite_armor);
        for (long idx = 0; idx < count; idx++)
        {
            item_handle = cookie_purchase_get_top_level_item_handle(_purchase_category_elite_armor, idx);
            purchase_def = cookie_purchase_item_get_definition(item_handle);
            if (purchase_def != NULL &&
                cookie_purchase_item_is_visible(m_driving_controller_index, item_handle) &&
                cookie_purchase_item_is_owned(m_driving_controller_index, item_handle))
            {
                long sel_index;
                e_player_model_customization_area model_area;
                bool has_sel;
                has_sel = cookie_purchase_item_get_model_customization_selection(purchase_def, 0, &model_area, &sel_index);
                if (has_sel && model_area == _player_model_customization_area_elite)
                {
                    add_item(purchase_def->display_name, model_choice, sel_index);
                }
                else if (!has_sel)
                {
                    generate_event(_event_warning, "UI:c_player_model_list_data_component: no model customization entry matching elite armor %d", idx);
                }
                else if (model_area != _player_model_customization_area_elite)
                {
                    generate_event(_event_warning, "UI:c_player_model_list_data_component: the entry for elite armor %d is NOT applied to elites ", idx);
                }
            }
        }

        switch (static_cast<e_player_model_choice>(m_player_configuration.client.appearance.player_model_choice))
        {
        case _player_model_choice_spartan:
            m_initial_item_index = 0;
            break;
        case _player_model_choice_elite:
            for (long idx = 1; idx < m_item_count; idx++)
            {
                if (m_items[m_item_count].player_model_elite == m_player_configuration.client.appearance.model_customization[_player_model_customization_area_elite])
                {
                    m_initial_item_index = idx;
                    break;
                }
            }
            break;
        }
    }
}

void c_player_model_list_data_component::clear_items(void)
{
    m_item_count = 0;
}

void c_player_model_list_data_component::add_item(long name, t_player_model_choice_enum model, long player_model_elite)
{
    if (static_cast<unsigned long>(m_item_count) < k_maximum_item_count)
    {
        m_items[m_item_count].name = name;
        m_items[m_item_count].model = model;
        m_items[m_item_count].player_model_elite = player_model_elite;
        m_item_count++;
    }
}
