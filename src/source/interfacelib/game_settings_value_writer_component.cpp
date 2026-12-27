/* ---------- headers */

#include "interfacelib\game_settings_value_writer_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\game_engine_traits.h"
#include "omaha\game\game_variant.h"
#include "omaha\game\megalogamengine\megalogamengine_traits.h"
#include "omaha\interface\components\game_settings_pipe_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_multiplayer_game_settings_group.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_property_driving_controller_index = 0x000E01F0,
    k_property_pipe_component = 0x000E0568,
    k_property_current_submenu_category = 0x000E01BB,
    k_property_current_template_category = 0x000E01BC,
    k_property_current_option_index = 0x000E01AB,
    k_property_current_value_index = 0x000E01BE,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_game_settings_value_writer_component_properties[] =
{
    {
        { k_property_driving_controller_index, _cui_property_type_long, 1, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_value_writer_component, t_controller_index_enum, &c_game_settings_value_writer_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_game_settings_value_writer_component, t_controller_index_enum, &c_game_settings_value_writer_component::set_driving_controller_index>,
    },
    {
        { k_property_pipe_component, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_value_writer_component, c_screen_pipe_component *, &c_game_settings_value_writer_component::get_pipe_component>,
        cui_set_scalar_property_by_value<c_game_settings_value_writer_component, c_screen_pipe_component *, &c_game_settings_value_writer_component::set_pipe_component>,
    },
    {
        { k_property_current_submenu_category, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_value_writer_component, long, &c_game_settings_value_writer_component::get_current_submenu_category>,
        cui_set_scalar_property_by_value<c_game_settings_value_writer_component, long, &c_game_settings_value_writer_component::set_current_submenu_category>,
    },
    {
        { k_property_current_template_category, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_value_writer_component, long, &c_game_settings_value_writer_component::get_current_template_category>,
        cui_set_scalar_property_by_value<c_game_settings_value_writer_component, long, &c_game_settings_value_writer_component::set_current_template_category>,
    },
    {
        { k_property_current_option_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_value_writer_component, long, &c_game_settings_value_writer_component::get_current_option_index>,
        cui_set_scalar_property_by_value<c_game_settings_value_writer_component, long, &c_game_settings_value_writer_component::set_current_option_index>,
    },
    {
        { k_property_current_value_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_game_settings_value_writer_component, long, &c_game_settings_value_writer_component::get_current_value_index>,
        cui_set_scalar_property_by_value<c_game_settings_value_writer_component, long, &c_game_settings_value_writer_component::set_current_value_index>,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_game_settings_value_writer_component>::g_instance(
    g_game_settings_value_writer_component_properties,
    sizeof(g_game_settings_value_writer_component_properties) / sizeof(g_game_settings_value_writer_component_properties[0]));

// Ensure create/clone template instantiations match the TU's exported symbols.
template c_cui_component * cui_component_create<c_game_settings_value_writer_component>(void);
template c_cui_component * cui_component_clone<c_game_settings_value_writer_component>(c_cui_component const *);

/* ---------- public code */

c_game_settings_value_writer_component::c_game_settings_value_writer_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_game_settings_value_writer_component>::get(),
        c_cui_class_property_table<c_game_settings_value_writer_component>::get_instance()),
    m_current_submenu_category(k_invalid_category),
    m_current_template_category(k_invalid_category),
    m_current_option_index(NONE),
    m_current_value_index(NONE),
    m_driving_controller_index(k_any_controller),
    m_pipe_component(NULL)
{
}

c_game_settings_value_writer_component::c_game_settings_value_writer_component(c_game_settings_value_writer_component const & other) :
    c_cui_object_component(other),
    m_current_submenu_category(other.m_current_submenu_category),
    m_current_template_category(other.m_current_template_category),
    m_current_option_index(other.m_current_option_index),
    m_current_value_index(other.m_current_value_index),
    m_driving_controller_index(other.m_driving_controller_index),
    m_pipe_component(other.m_pipe_component)
{
}

t_controller_index_enum c_game_settings_value_writer_component::get_driving_controller_index(void) const
{
    return m_driving_controller_index;
}

void c_game_settings_value_writer_component::set_driving_controller_index(t_controller_index_enum controller_index)
{
    m_driving_controller_index = controller_index;
}

c_screen_pipe_component * c_game_settings_value_writer_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_game_settings_value_writer_component::set_pipe_component(c_screen_pipe_component * pipe_component)
{
    m_pipe_component = pipe_component;
}

long c_game_settings_value_writer_component::get_current_submenu_category(void) const
{
    return m_current_submenu_category;
}

void c_game_settings_value_writer_component::set_current_submenu_category(long submenu_category)
{
    m_current_submenu_category = submenu_category;
}

long c_game_settings_value_writer_component::get_current_template_category(void) const
{
    return m_current_template_category;
}

void c_game_settings_value_writer_component::set_current_template_category(long template_category)
{
    m_current_template_category = template_category;
}

long c_game_settings_value_writer_component::get_current_option_index(void) const
{
    return m_current_option_index;
}

void c_game_settings_value_writer_component::set_current_option_index(long option_index)
{
    m_current_option_index = option_index;
}

long c_game_settings_value_writer_component::get_current_value_index(void) const
{
    return m_current_value_index;
}

void c_game_settings_value_writer_component::set_current_value_index(long value_index)
{
    m_current_value_index = value_index;
}

/* ---------- private code */

void c_game_settings_value_writer_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_value();
    }
}

void c_game_settings_value_writer_component::update_value(void)
{
    s_variant_setting_edit_reference const * variant_setting_edit_reference =
        (m_current_submenu_category >= 0 && m_current_submenu_category < k_number_of_editable_game_engine_category_groups)
        ? variant_setting_edit_reference_try_and_get_by_setting(static_cast<e_game_engine_category>(m_current_submenu_category))
        : NULL;
    c_game_settings_pipe_component * pipe_component = cui_dynamic_cast<c_game_settings_pipe_component *>(m_pipe_component);
    c_game_settings_pipe * game_settings_pipe = pipe_component != NULL ? pipe_component->get_pipe() : NULL;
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
        s_text_value_pair const * text_value_pair =
            (value_definition != NULL && m_current_value_index >= 0 && m_current_value_index < value_definition->text_value_pair_block.count)
            ? text_value_pair_try_and_get_by_index(value_definition, static_cast<short>(m_current_value_index))
            : NULL;
        c_game_variant edited_game_variant = *game_settings_pipe->get_edited_game_variant();
        c_game_engine_custom_variant const * custom_variant =
            (edited_game_variant.get_game_engine_index() == _game_engine_type_megalogamengine ||
             edited_game_variant.get_game_engine_index() == _game_engine_type_sandbox)
            ? edited_game_variant.get_custom_variant()
            : NULL;
        if (text_value_pair != NULL)
        {
            e_game_variant_parameter parameter =
                (m_current_template_category != k_invalid_category)
                ? get_player_trait_parameter_from_template_parameter(static_cast<e_game_engine_category>(m_current_template_category), value_definition->parameter)
                : value_definition->parameter;
            e_text_value_pair_parameter_type expected_type = c_game_variant::get_expected_game_engine_setting_parameter_type(parameter);
            bool modified = false;
            if (expected_type == text_value_pair->type)
            {
                if (custom_variant == NULL || (parameter >= 0 && parameter < k_number_of_game_variant_parameters && !custom_variant->is_base_variant_parameter_locked(parameter)))
                {
                    modified = set_variant_parameter_value_from_text_value_pair_value(&edited_game_variant, parameter, text_value_pair);
                }
                if (modified)
                {
                    bool force_create = edited_game_variant.get_active_variant()->get_built_in();
                    c_game_engine_base_variant * active_variant = edited_game_variant.get_active_variant_writeable();
                    content_item_metadata_create_or_modify(
                        active_variant->get_metadata(),
                        force_create,
                        m_driving_controller_index);
                    game_settings_pipe->set_edited_game_variant(&edited_game_variant);
                }
            }
            else
            {
                generate_event(_event_warning, "ui: option value type does not match expected type for parameter %d", parameter);
            }
        }
    }
}
