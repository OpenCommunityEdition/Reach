/* ---------- headers */

#include "omaha\interface\components\game_settings_pipe_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\files\file_path.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\megalogamengine\megalogamengine_traits.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "interfacelib\game_variant_component.h"
#include "omaha\interface\user_interface_multiplayer_game_settings_group.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\main\game_preferences.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario_map_variant_utilities.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_cui_game_settings_pipe_name = 0x00100087,
    k_sandbox_options_category = 191,
    k_megalo_options_category = 198,
    k_campaign_options_category = 247,
    k_survival_options_category = 248,
};

/* ---------- definitions */

/* ---------- prototypes */

static void verify_variant_settings_against_legal_values(
    e_game_engine_category category,
    e_game_engine_category template_category,
    c_game_variant const * game_variant);
static bool can_edit_settings(void);
static void propagate_game_variant_changes(c_game_variant const * game_variant);

/* ---------- globals */

bool debug_verify_game_variant_settings = false;

s_cui_component_description const c_cui_class_component_description<c_game_settings_pipe_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_component>::get()),
    k_cui_game_settings_pipe_name,
    13,
    &cui_component_create<c_game_settings_pipe_component>,
    &cui_component_clone<c_game_settings_pipe_component>,
    &cui_component_destroy
};

/* ---------- public code */

bool c_game_engine_custom_variant::is_base_variant_options_menu_hidden(
    e_game_engine_category parent_category,
    e_game_engine_category category) const
{
    return false;
}

c_game_settings_pipe::c_game_settings_pipe(void) :
    c_cui_screen_pipe(),
    m_stack_depth(0),
    m_dirty(false),
    m_locked(false),
    m_revert_game_variant(),
    m_edited_game_variant()
{
    e_game_engine_category root_category;
    memset(m_category_stack, 0, sizeof(m_category_stack));
    c_game_variant const * current_variant = user_interface_squad_get_game_variant();

    for (unsigned long stack_index = 0; stack_index < k_max_stack_count; stack_index++)
    {
        m_category_stack[stack_index].submenu_category = NONE;
        m_category_stack[stack_index].template_category = NONE;
        m_category_stack[stack_index].option_index = 0;
    }

    m_edited_game_variant.set_game_engine_index(_game_engine_type_none);

    if (current_variant != NULL)
    {
        m_revert_game_variant.copy_from_and_validate(current_variant);
        m_edited_game_variant.copy_from_and_validate(current_variant);
        m_dirty = true;

        switch (current_variant->get_game_engine_index())
        {
        case _game_engine_type_sandbox:
            root_category = static_cast<e_game_engine_category>(k_sandbox_options_category);
            break;
        case _game_engine_type_megalogamengine:
            root_category = static_cast<e_game_engine_category>(k_megalo_options_category);
            break;
        case _game_engine_type_campaign:
            root_category = static_cast<e_game_engine_category>(k_campaign_options_category);
            break;
        case _game_engine_type_survival:
            root_category = static_cast<e_game_engine_category>(k_survival_options_category);
            break;
        default:
            root_category = k_invalid_category;
            break;
        }

        if (root_category == k_invalid_category)
        {
            generate_event(_event_error, "ui: unhandled game variant type for options display!");
        }
        else
        {
            set_submenu_category(0, root_category);
            set_template_category(0, k_invalid_category);
            if (debug_verify_game_variant_settings)
            {
                verify_variant_settings_against_legal_values(root_category, k_invalid_category, current_variant);
            }
        }
    }
}

c_game_settings_pipe::~c_game_settings_pipe(void)
{
    if (can_edit_settings() && m_dirty)
    {
        propagate_game_variant_changes(&m_edited_game_variant);
    }
}

void c_game_settings_pipe::set_submenu_category(long stack_index, long category)
{
    m_category_stack[stack_index].submenu_category = category;
}

void c_game_settings_pipe::set_template_category(long stack_index, long category)
{
    m_category_stack[stack_index].template_category = category;
}

void c_game_settings_pipe::ascend(void)
{
    m_stack_depth--;
}

void c_game_settings_pipe::descend(void)
{
    m_stack_depth++;
    m_category_stack[get_stack_index(0)].option_index = 0;
}

long c_game_settings_pipe::get_stack_index(long offset) const
{
    long stack_index = m_stack_depth + offset;
    stack_index = int_max(stack_index, 0);
    stack_index = int_min(stack_index, static_cast<long>(k_max_stack_count - 1));
    return stack_index;
}

c_game_variant * c_game_settings_pipe::get_edited_game_variant(void)
{
    return &m_edited_game_variant;
}

c_game_settings_pipe_component::c_game_settings_pipe_component(void) :
    c_screen_pipe_component(
        c_cui_class_component_description<c_game_settings_pipe_component>::get(),
        c_cui_class_property_table<c_screen_pipe_component>::get_instance())
{
}

c_game_settings_pipe_component::c_game_settings_pipe_component(c_game_settings_pipe_component const & other) :
    c_screen_pipe_component(other)
{
}

c_game_settings_pipe * c_game_settings_pipe_component::get_pipe(void) const
{
    return static_cast<c_game_settings_pipe *>(c_screen_pipe_component::get_pipe());
}

void c_screen_pipe_component::disconnect(void)
{
    m_endpoint.disconnect();
}

/* ---------- private code */

c_cui_screen_pipe * c_game_settings_pipe_component::do_create_pipe(void)
{
#line 346 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\game_settings_pipe_component.cpp"
    return new(__FILE__, 346, _ui_allocation_marker) c_game_settings_pipe();
}

void c_game_settings_pipe_component::do_update(c_cui_update_context * update_context)
{
    c_game_settings_pipe * pipe = get_pipe();
    c_screen_pipe_component::do_update(update_context);

    if (get_mode() == _cui_component_mode_running && pipe != NULL)
    {
        if (pipe->get_edited_game_variant()->get_game_engine_index() == _game_engine_type_none)
        {
            update_context->close_root_screen();
        }
    }

    if (update_context->is_screen_closing())
    {
        disconnect();
    }
}

static bool can_edit_settings(void)
{
    bool can_edit;
    bool squad_exists = user_interface_squad_exists();
    can_edit = squad_exists ? user_interface_squad_local_peer_is_leader() : true;
    return can_edit;
}

static void propagate_game_variant_changes(c_game_variant const * game_variant)
{
    c_game_variant const * squad_game_variant = user_interface_squad_get_game_variant();
    if (squad_game_variant != NULL)
    {
        if (!squad_game_variant->is_equal_to(game_variant))
        {
            if (!game_engine_variant_is_valid(game_variant))
            {
                generate_event(_event_critical, "ui: edited variant has become invalid during editing!");
                game_engine_variant_describe_invalidity(game_variant);
            }
            else if (user_interface_squad_local_peer_is_leader())
            {
                s_owned_content_item owned_content_item;
                global_preferences_get_game_variant_owned_content_item(game_variant->get_game_engine_index(), &owned_content_item);
                bool succeeded = user_interface_squad_set_game_variant(game_variant, owned_content_item, true, true);
                if (succeeded)
                {
                    generate_event(_event_message, "ui: network game variant settings updated successfully");
                }
                else
                {
                    generate_event(_event_error, "ui: failed to update changed game variant settings to networking!");
                }
            }
        }
        else
        {
            generate_event(_event_message, "ui: game variant settings did not change");
        }
    }
}

static void verify_variant_settings_against_legal_values(
    e_game_engine_category category,
    e_game_engine_category template_category,
    c_game_variant const * game_variant)
{
    s_variant_setting_edit_reference const * edit_reference =
        (category >= 0 && category < k_number_of_editable_game_engine_category_groups)
            ? variant_setting_edit_reference_try_and_get_by_setting(category)
            : NULL;

    if (edit_reference != NULL)
    {
        s_game_variant_category_block const * category_blocks =
            static_cast<s_game_variant_category_block const *>(edit_reference->editing_options_block.address);

        c_game_engine_custom_variant const * custom_variant =
            (game_variant != NULL && (game_variant->get_game_engine_index() == _game_engine_type_megalogamengine || game_variant->get_game_engine_index() == _game_engine_type_sandbox))
                ? game_variant->get_custom_variant()
                : NULL;

        {
            e_game_engine_category child_category;
            e_game_engine_category child_template_category;
            for (long block_index = 0; block_index < edit_reference->editing_options_block.count; block_index++)
            {
                s_game_variant_category_block const * edit_block = &category_blocks[block_index];

                s_multiplayer_variant_settings_interface_definition const * sub_category =
                    (edit_block->subcategory_tag.index != NONE)
                        ? static_cast<s_multiplayer_variant_settings_interface_definition const *>(
                            tag_get(MULTIPLAYER_VARIANT_SETTINGS_INTERFACE_DEFINITION_TAG, edit_block->subcategory_tag.index))
                        : NULL;

                s_multiplayer_variant_settings_interface_definition const * player_trait_template =
                    (edit_block->player_trait_template_tag.index != NONE)
                        ? static_cast<s_multiplayer_variant_settings_interface_definition const *>(
                            tag_get(MULTIPLAYER_VARIANT_SETTINGS_INTERFACE_DEFINITION_TAG, edit_block->player_trait_template_tag.index))
                        : NULL;

                s_text_value_pair_definition const * value_definition =
                    (edit_block->value_pair_tag.index != NONE)
                        ? static_cast<s_text_value_pair_definition const *>(
                            tag_get(TEXT_VALUE_PAIR_DEFINITION_TAG, edit_block->value_pair_tag.index))
                        : NULL;

                if (sub_category != NULL || player_trait_template != NULL)
                {
                    child_category = k_invalid_category;
                    child_template_category = k_invalid_category;

                    if (player_trait_template != NULL)
                    {
                        s_variant_setting_edit_reference const * template_edit_ref =
                            (player_trait_template->game_engine_setting_blocks.count > 0)
                                ? static_cast<s_variant_setting_edit_reference const *>(player_trait_template->game_engine_setting_blocks.address)
                                : NULL;
                        child_category = template_edit_ref ? template_edit_ref->category : k_invalid_category;
                        child_template_category = edit_block->player_trait_category;
                    }
                    else if (sub_category != NULL)
                    {
                        s_variant_setting_edit_reference const * subcategory_edit_ref =
                            (sub_category->game_engine_setting_blocks.count > 0)
                                ? static_cast<s_variant_setting_edit_reference const *>(sub_category->game_engine_setting_blocks.address)
                                : NULL;
                        child_category = subcategory_edit_ref ? subcategory_edit_ref->category : k_invalid_category;
                        child_template_category = template_category;
                    }

                    if (custom_variant == NULL || !custom_variant->is_base_variant_options_menu_hidden(child_category, child_template_category))
                    {
                        switch (child_template_category)
                        {
                        case _megalo_custom_1_traits:
                        case _megalo_custom_2_traits:
                        case _megalo_custom_3_traits:
                        case _megalo_custom_4_traits:
                            break;
                        default:
                            verify_variant_settings_against_legal_values(child_category, child_template_category, game_variant);
                            break;
                        }
                    }
                }
                else if (value_definition != NULL)
                {
                    e_game_variant_parameter parameter =
                        (template_category != k_invalid_category)
                            ? get_player_trait_parameter_from_template_parameter(template_category, value_definition->parameter)
                            : value_definition->parameter;

                    if (parameter >= 0 && parameter < k_number_of_game_variant_parameters)
                    {
                        if (custom_variant == NULL ||
                            (!custom_variant->is_base_variant_parameter_hidden(parameter) &&
                             !custom_variant->is_base_variant_parameter_locked(parameter)))
                        {
                            short value_index = NONE;
                            s_text_value_pair value;

                            if (get_text_value_pair_value_from_variant_parameter_value(
                                    game_variant, parameter, value_definition, &value, &value_index))
                            {
                                if (value_index == NONE)
                                {
                                    switch (value.type)
                                    {
                                    case _integer_value:
                                        generate_event(
                                            _event_warning,
                                            "Game setting \"%s\" is set to %d which does not exist in value definition \"%s\"",
                                            get_game_variant_parameter_string(parameter),
                                            value.integer_value,
                                            string_id_get_string_const(value_definition->name));
                                        break;
                                    case _string_id_value:
                                        generate_event(
                                            _event_warning,
                                            "Game setting \"%s\" is named \"%s\" which does not exist in value definition \"%s\"",
                                            get_game_variant_parameter_string(parameter),
                                            string_id_get_string_const(value.string_id_value),
                                            string_id_get_string_const(value_definition->name));
                                        break;
                                    }
                                }
                            }
                            else
                            {
                                generate_event(
                                    _event_warning,
                                    "Game setting \"%s\" is not a valid game variant setting.",
                                    get_game_variant_parameter_string(parameter));
                            }
                        }
                    }
                }
            }
        }
    }
}
