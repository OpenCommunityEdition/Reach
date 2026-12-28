/* ---------- headers */

#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "interfacelib\player_model_race_change_event_handler_component.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_cui_component_type_player_model_race_change_event_handler = 0x001000FC,
    k_cui_component_category_event_handler = 13,

    k_property_player_configuration = 0x000E049D,
    k_property_item_count = 0x000E032F,
    k_property_item_name = 0x000E036B,
    k_property_item_model = 0x000E0376,
    k_property_initial_item_index = 0x000E02E7,

    k_property_flag_read_only = 2,
    k_property_flag_read_write = 3,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_player_model_race_change_event_handler_component_properties[] =
{
    {
        { k_property_player_configuration, _cui_property_type_player_configuration_ptr, k_property_flag_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_race_change_event_handler_component, s_player_configuration const *, &c_player_model_race_change_event_handler_component::get_player_configuration>,
        cui_set_scalar_property_by_value<c_player_model_race_change_event_handler_component, s_player_configuration const *, &c_player_model_race_change_event_handler_component::set_player_configuration>
    },
    {
        { k_property_item_count, _cui_property_type_long, k_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_race_change_event_handler_component, long, &c_player_model_race_change_event_handler_component::get_item_count>,
        NULL
    },
    {
        { k_property_item_name, _cui_property_type_string_id, k_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<c_player_model_race_change_event_handler_component, &c_player_model_race_change_event_handler_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_race_change_event_handler_component, c_cui_string_id, &c_player_model_race_change_event_handler_component::get_item_count, &c_player_model_race_change_event_handler_component::get_item_name>,
        NULL
    },
    {
        { k_property_item_model, _cui_property_type_long, k_property_flag_read_only, &g_player_model_choice_enum_table },
        cui_object_component_get_property_element_count<c_player_model_race_change_event_handler_component, &c_player_model_race_change_event_handler_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_player_model_race_change_event_handler_component, c_player_model_race_change_event_handler_component::t_player_model_choice_enum, &c_player_model_race_change_event_handler_component::get_item_count, &c_player_model_race_change_event_handler_component::get_item_model>,
        NULL
    },
    {
        { k_property_initial_item_index, _cui_property_type_long, k_property_flag_read_only, NULL },
        NULL,
        cui_try_get_scalar_property_by_out_reference<c_player_model_race_change_event_handler_component, long, &c_player_model_race_change_event_handler_component::get_initial_item_index>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_player_model_race_change_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_cui_component_type_player_model_race_change_event_handler,
    k_cui_component_category_event_handler,
    cui_component_create<c_player_model_race_change_event_handler_component>,
    cui_component_clone<c_player_model_race_change_event_handler_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_player_model_race_change_event_handler_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_player_model_race_change_event_handler_component_properties,
    NUMBEROF(g_player_model_race_change_event_handler_component_properties));

/* ---------- public code */

c_player_model_race_change_event_handler_component::c_player_model_race_change_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_player_model_race_change_event_handler_component>::get(),
        c_cui_class_property_table<c_player_model_race_change_event_handler_component>::get_instance()),
    m_item_count(NONE),
    m_initial_item_index(NONE)
{
    memset(m_items, 0, sizeof(m_items));
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
    update_items();
}

s_player_configuration const * c_player_model_race_change_event_handler_component::get_player_configuration(void) const
{
    return &m_player_configuration;
}

void c_player_model_race_change_event_handler_component::set_player_configuration(
    s_player_configuration const * player_configuration)
{
    if (player_configuration != NULL)
    {
        memcpy(&m_player_configuration, player_configuration, sizeof(m_player_configuration));
        update_initial_index();
    }
}

long c_player_model_race_change_event_handler_component::get_item_count(void) const
{
    return m_item_count;
}

c_cui_string_id c_player_model_race_change_event_handler_component::get_item_name(long index) const
{
    return c_cui_string_id(m_items[index].name);
}

c_player_model_race_change_event_handler_component::t_player_model_choice_enum c_player_model_race_change_event_handler_component::get_item_model(long index) const
{
    return m_items[index].model;
}

bool c_player_model_race_change_event_handler_component::get_initial_item_index(long & out_index) const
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

void c_player_model_race_change_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
        c_controller_interface * controller = input_event != NULL
            ? controller_get(input_event->get_controller_index())
            : NULL;
        c_player_profile_interface * player_profile = (controller != NULL && controller->in_use())
            ? controller->get_player_profile_interface_writable()
            : NULL;
        if (player_profile != NULL)
        {
            e_player_model_choice model_choice = player_profile->get_player_model_choice();
            switch (model_choice)
            {
            case _player_model_choice_spartan:
                model_choice = _player_model_choice_elite;
                break;
            case _player_model_choice_elite:
                model_choice = _player_model_choice_spartan;
                break;
            }
            if (model_choice != player_profile->get_player_model_choice())
            {
                player_profile->set_player_model_choice(model_choice, true);
            }
        }
    }
}

void c_player_model_race_change_event_handler_component::update_items(void)
{
    clear_items();
    add_item(0x15E, _player_model_choice_spartan);
    add_item(0x0F9, _player_model_choice_elite);
}

void c_player_model_race_change_event_handler_component::clear_items(void)
{
    m_item_count = 0;
}

void c_player_model_race_change_event_handler_component::update_initial_index(void)
{
    m_initial_item_index = NONE;
    for (long item_index = 0; item_index < m_item_count; item_index++)
    {
        if (m_player_configuration.client.appearance.player_model_choice == m_items[item_index].model)
        {
            m_initial_item_index = item_index;
            break;
        }
    }
}

void c_player_model_race_change_event_handler_component::add_item(long name, e_player_model_choice model)
{
    if (static_cast<unsigned long>(m_item_count) < k_maximum_item_count)
    {
        m_items[m_item_count].name = name;
        m_items[m_item_count].model = model;
        m_item_count++;
    }
}
