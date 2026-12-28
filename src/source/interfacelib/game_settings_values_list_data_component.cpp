/* ---------- headers */

#include "interfacelib\game_settings_values_list_data_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_memory.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\game_engine_traits.h"
#include "omaha\game\game_variant.h"
#include "omaha\game\megalogamengine\megalogamengine_traits.h"
#include "omaha\interface\components\game_settings_pipe_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_multiplayer_game_settings_group.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario_map_variant_utilities.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_property_driving_controller_index = 0x000E01F0,
    k_property_pipe_component = 0x000E0568,
    k_property_current_submenu_category = 0x000E01BB,
    k_property_current_template_category = 0x000E01BC,
    k_property_current_option_index = 0x000E01AB,
    k_property_visible = 0x000E0684,
    k_property_item_count = 0x000E032F,
    k_property_item_name = 0x000E036B,
    k_property_item_description = 0x000E0336,
    k_property_item_enabled = 0x000E033E,
    k_property_initial_item_index = 0x000E02E7,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_game_settings_values_list_data_component_properties[] =
{
    {
        { k_property_driving_controller_index, _cui_property_type_long, 1, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_values_list_data_component, t_controller_index_enum, &c_game_settings_values_list_data_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_game_settings_values_list_data_component, t_controller_index_enum, &c_game_settings_values_list_data_component::set_driving_controller_index>,
    },
    {
        { k_property_pipe_component, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_values_list_data_component, c_screen_pipe_component *, &c_game_settings_values_list_data_component::get_pipe_component>,
        cui_set_scalar_property_by_value<c_game_settings_values_list_data_component, c_screen_pipe_component *, &c_game_settings_values_list_data_component::set_pipe_component>,
    },
    {
        { k_property_current_submenu_category, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_values_list_data_component, long, &c_game_settings_values_list_data_component::get_current_submenu_category>,
        cui_set_scalar_property_by_value<c_game_settings_values_list_data_component, long, &c_game_settings_values_list_data_component::set_current_submenu_category>,
    },
    {
        { k_property_current_template_category, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_values_list_data_component, long, &c_game_settings_values_list_data_component::get_current_template_category>,
        cui_set_scalar_property_by_value<c_game_settings_values_list_data_component, long, &c_game_settings_values_list_data_component::set_current_template_category>,
    },
    {
        { k_property_current_option_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_values_list_data_component, long, &c_game_settings_values_list_data_component::get_current_option_index>,
        cui_set_scalar_property_by_value<c_game_settings_values_list_data_component, long, &c_game_settings_values_list_data_component::set_current_option_index>,
    },
    {
        { k_property_visible, _cui_property_type_bool, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_values_list_data_component, bool, &c_game_settings_values_list_data_component::get_visible>,
        NULL,
    },
    {
        { k_property_item_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_values_list_data_component, long, &c_game_settings_values_list_data_component::get_item_count>,
        NULL,
    },
    {
        { k_property_item_name, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<c_game_settings_values_list_data_component, &c_game_settings_values_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_settings_values_list_data_component, c_cui_string_id, &c_game_settings_values_list_data_component::get_item_count, &c_game_settings_values_list_data_component::get_item_name>,
        NULL,
    },
    {
        { k_property_item_description, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<c_game_settings_values_list_data_component, &c_game_settings_values_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_settings_values_list_data_component, c_cui_string_id, &c_game_settings_values_list_data_component::get_item_count, &c_game_settings_values_list_data_component::get_item_description>,
        NULL,
    },
    {
        { k_property_item_enabled, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_game_settings_values_list_data_component, &c_game_settings_values_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_settings_values_list_data_component, bool, &c_game_settings_values_list_data_component::get_item_count, &c_game_settings_values_list_data_component::get_item_enabled>,
        NULL,
    },
    {
        { k_property_initial_item_index, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_values_list_data_component, long, &c_game_settings_values_list_data_component::get_initial_item_index>,
        NULL,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_game_settings_values_list_data_component>::g_instance(
    g_game_settings_values_list_data_component_properties,
    sizeof(g_game_settings_values_list_data_component_properties) / sizeof(g_game_settings_values_list_data_component_properties[0]));

template c_cui_component * cui_component_create<c_game_settings_values_list_data_component>(void);
template c_cui_component * cui_component_clone<c_game_settings_values_list_data_component>(c_cui_component const *);

/* ---------- public code */

c_game_settings_values_list_data_component::c_game_settings_values_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_game_settings_values_list_data_component>::get(),
        c_cui_class_property_table<c_game_settings_values_list_data_component>::get_instance()),
    m_item_count(0),
    m_current_submenu_category(k_invalid_category),
    m_current_template_category(k_invalid_category),
    m_current_option_index(NONE),
    m_driving_controller_index(k_any_controller),
    m_pipe_component(NULL)
{
    memset(m_items, 0, sizeof(m_items));
}

c_game_settings_values_list_data_component::c_game_settings_values_list_data_component(c_game_settings_values_list_data_component const & other) :
    c_cui_object_component(other),
    m_item_count(other.m_item_count),
    m_current_submenu_category(other.m_current_submenu_category),
    m_current_template_category(other.m_current_template_category),
    m_current_option_index(other.m_current_option_index),
    m_driving_controller_index(other.m_driving_controller_index),
    m_pipe_component(other.m_pipe_component)
{
    memcpy(m_items, other.m_items, sizeof(m_items));
}

t_controller_index_enum c_game_settings_values_list_data_component::get_driving_controller_index(void) const
{
    return m_driving_controller_index;
}

void c_game_settings_values_list_data_component::set_driving_controller_index(t_controller_index_enum controller_index)
{
    m_driving_controller_index = controller_index;
}

c_screen_pipe_component * c_game_settings_values_list_data_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_game_settings_values_list_data_component::set_pipe_component(c_screen_pipe_component * pipe_component)
{
    m_pipe_component = pipe_component;
}

long c_game_settings_values_list_data_component::get_current_submenu_category(void) const
{
    return m_current_submenu_category;
}

void c_game_settings_values_list_data_component::set_current_submenu_category(long submenu_category)
{
    m_current_submenu_category = submenu_category;
}

long c_game_settings_values_list_data_component::get_current_template_category(void) const
{
    return m_current_template_category;
}

void c_game_settings_values_list_data_component::set_current_template_category(long template_category)
{
    m_current_template_category = template_category;
}

long c_game_settings_values_list_data_component::get_current_option_index(void) const
{
    return m_current_option_index;
}

void c_game_settings_values_list_data_component::set_current_option_index(long option_index)
{
    m_current_option_index = option_index;
}

bool c_game_settings_values_list_data_component::get_visible(void) const
{
    return m_item_count > 0;
}

long c_game_settings_values_list_data_component::get_item_count(void) const
{
    return m_item_count;
}

c_cui_string_id c_game_settings_values_list_data_component::get_item_name(long item_index) const
{
    return m_items[item_index].name;
}

c_cui_string_id c_game_settings_values_list_data_component::get_item_description(long item_index) const
{
    return m_items[item_index].description;
}

bool c_game_settings_values_list_data_component::get_item_enabled(long item_index) const
{
    return m_items[item_index].enabled;
}

long c_game_settings_values_list_data_component::get_initial_item_index(void) const
{
    return m_initial_item_index;
}

/* ---------- private code */

void c_game_settings_values_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items();
    }
}

void c_game_settings_values_list_data_component::update_items(void)
{
    s_variant_setting_edit_reference const * variant_setting_edit_reference =
        (m_current_submenu_category >= 0 && m_current_submenu_category < k_number_of_editable_game_engine_category_groups)
        ? variant_setting_edit_reference_try_and_get_by_setting(static_cast<e_game_engine_category>(m_current_submenu_category))
        : NULL;
    c_game_settings_pipe_component * pipe_component = cui_dynamic_cast<c_game_settings_pipe_component *>(m_pipe_component);
    c_game_settings_pipe * game_settings_pipe = pipe_component != NULL ? pipe_component->get_pipe() : NULL;
    clear_items();
    m_initial_item_index = NONE;
    if (variant_setting_edit_reference != NULL && game_settings_pipe != NULL)
    {
        s_game_variant_category_block const * category_blocks =
            reinterpret_cast<s_game_variant_category_block const *>(variant_setting_edit_reference->editing_options_block.address);
        s_game_variant_category_block const * option_block =
            (m_current_option_index >= 0 && m_current_option_index < variant_setting_edit_reference->editing_options_block.count)
            ? &category_blocks[m_current_option_index]
            : NULL;
        s_text_value_pair_definition const * value_definition =
            (option_block != NULL && option_block->value_pair_tag.index != NONE)
            ? static_cast<s_text_value_pair_definition const *>(tag_get(TEXT_VALUE_PAIR_DEFINITION_TAG, option_block->value_pair_tag.index))
            : NULL;
        if (value_definition != NULL)
        {
            short value_tag_block_index = NONE;
            if (game_settings_pipe != NULL)
            {
                s_text_value_pair initial_value;
                c_game_engine_custom_variant const * custom_variant;
                {
                    e_game_variant_parameter parameter =
                        (m_current_template_category != k_invalid_category)
                        ? get_player_trait_parameter_from_template_parameter(static_cast<e_game_engine_category>(m_current_template_category), value_definition->parameter)
                        : value_definition->parameter;
                    get_text_value_pair_value_from_variant_parameter_value(
                        game_settings_pipe->get_edited_game_variant(),
                        parameter,
                        value_definition,
                        &initial_value,
                        &value_tag_block_index);
                    if (parameter != -1 && value_tag_block_index == NONE)
                    {
                        switch (initial_value.type)
                        {
                        case _integer_value:
                            generate_event(
                                _event_warning,
                                "Game setting \"%s\" was initially set to %d which does not exist in value definition \"%s\" - value will be overwritten",
                                get_game_variant_parameter_string(parameter),
                                initial_value.integer_value,
                                string_id_get_string_const(value_definition->name));
                            break;
                        case _string_id_value:
                            generate_event(
                                _event_warning,
                                "Game setting \"%s\" was initially named \"%s\" which does not exist in value definition \"%s\" - value will be overwritten",
                                get_game_variant_parameter_string(parameter),
                                string_id_get_string_const(initial_value.string_id_value),
                                string_id_get_string_const(value_definition->name));
                            break;
                        }
                    }
                    bool enabled = true;
                    c_game_variant * edited_game_variant = game_settings_pipe->get_edited_game_variant();
                    custom_variant =
                        (edited_game_variant != NULL &&
                         (edited_game_variant->get_game_engine_index() == _game_engine_type_megalogamengine ||
                          edited_game_variant->get_game_engine_index() == _game_engine_type_sandbox))
                        ? edited_game_variant->get_custom_variant()
                        : NULL;
                    if (custom_variant != NULL && parameter >= 0 && parameter < k_number_of_game_variant_parameters)
                    {
                        enabled = !custom_variant->is_base_variant_parameter_locked(parameter);
                    }
                    for (long item_index = 0; item_index < value_definition->text_value_pair_block.count; item_index++)
                    {
                        s_text_value_pair const * text_value_pair =
                            text_value_pair_try_and_get_by_index(value_definition, static_cast<short>(item_index));
                        if (text_value_pair != NULL)
                        {
                            if (item_index == value_tag_block_index)
                            {
                                m_initial_item_index = m_item_count;
                            }
                            add_item(text_value_pair->text_label, text_value_pair->description_text, enabled);
                        }
                    }
                }
            }
        }
    }
}

void c_game_settings_values_list_data_component::clear_items(void)
{
    m_item_count = 0;
}

void c_game_settings_values_list_data_component::add_item(long name, long description, bool enabled)
{
    if (static_cast<unsigned long>(m_item_count) < k_max_item_count)
    {
        m_items[m_item_count].name = name;
        m_items[m_item_count].description = description;
        m_items[m_item_count].enabled = enabled;
        m_item_count++;
    }
}
