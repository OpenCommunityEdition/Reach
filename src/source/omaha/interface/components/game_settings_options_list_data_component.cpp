/* ---------- headers */

#include "omaha\interface\components\game_settings_options_list_data_component.h"

#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_variant.h"
#include "omaha\game\megalogamengine\megalogamengine_traits.h"
#include "omaha\interface\components\game_settings_pipe_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\unicode.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\game_settings_options_list_data_component.cpp"

/* ---------- constants */

enum
{
    k_cui_component_type_game_settings_options_list_data = 0x00100086,
    k_cui_component_category_game_settings_options_list_data = 9,
};

enum
{
    k_cui_property_name_driving_controller_index = 0x000E01F0,
    k_cui_property_name_pipe_component = 0x000E0568,
    k_cui_property_name_current_submenu_category = 0x000E01BB,
    k_cui_property_name_current_template_category = 0x000E01BC,
    k_cui_property_name_current_menu_name = 0x000E01A9,
    k_cui_property_name_breadcrumb_delimiter_text_id = 0x000E0055,
    k_cui_property_name_default_breadcrumb_text_id = 0x000E01D1,
    k_cui_property_name_base_breadcrumb_text_id = 0x000E0041,
    k_cui_property_name_breadcrumb_text = 0x000E0056,
    k_cui_property_name_megalo_custom_trait_name_1 = 0x000E0437,
    k_cui_property_name_megalo_custom_trait_description_1 = 0x000E0433,
    k_cui_property_name_megalo_custom_trait_name_2 = 0x000E0438,
    k_cui_property_name_megalo_custom_trait_description_2 = 0x000E0434,
    k_cui_property_name_megalo_custom_trait_name_3 = 0x000E0439,
    k_cui_property_name_megalo_custom_trait_description_3 = 0x000E0435,
    k_cui_property_name_megalo_custom_trait_name_4 = 0x000E043A,
    k_cui_property_name_megalo_custom_trait_description_4 = 0x000E0436,
    k_cui_property_name_item_count = 0x000E032F,
    k_cui_property_name_item_type = 0x000E03A1,
    k_cui_property_name_item_action = 0x000E031D,
    k_cui_property_name_item_submenu_category = 0x000E0399,
    k_cui_property_name_item_template_category = 0x000E039B,
    k_cui_property_name_item_name = 0x000E036B,
    k_cui_property_name_item_description = 0x000E0336,
    k_cui_property_name_item_option_id = 0x000E0372,
    k_cui_property_name_item_is_default = 0x000E034F,
    k_cui_property_name_item_enabled = 0x000E033E,
};

enum
{
    k_cui_property_flags_read_write = 1,
    k_cui_property_flags_read_only = 2,
};

enum
{
    k_string_id_game_settings_action_open_submenu = 0x000200E1,
    k_string_id_game_settings_action_edit_option = 0x000200E2,
    k_string_id_game_settings_action_open_custom_traits = 0x000200E3,
};

enum
{
    k_megalo_custom_trait_text_count = 4,
    k_megalo_custom_trait_category_stride = 7,
    k_custom_traits_submenu_category = 249,
};

/* ---------- definitions */

/* ---------- prototypes */

void get_variant_settings_list(
    e_game_engine_category submenu_category,
    e_game_engine_category template_category,
    c_game_variant const * edited_variant,
    c_game_variant const * revert_variant,
    long first_index,
    long max_count,
    s_variant_setting_entry * out_entries,
    long * out_entry_count);

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_game_settings_item_type_enum_entries[] =
{
    { c_game_settings_options_list_data_component::_item_type_submenu, NONE },
    { c_game_settings_options_list_data_component::_item_type_submenu_with_player_traits, NONE },
    { c_game_settings_options_list_data_component::_item_type_option, NONE },
};

c_cui_long_property_enum_table g_game_settings_item_type_enum_table(
    g_game_settings_item_type_enum_entries,
    sizeof(g_game_settings_item_type_enum_entries) / sizeof(g_game_settings_item_type_enum_entries[0]));

static s_cui_object_property_table_entry g_game_settings_options_list_data_component_properties[] =
{
    {
        { k_cui_property_name_driving_controller_index, _cui_property_type_long, k_cui_property_flags_read_write, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, c_game_settings_options_list_data_component::t_controller_index_enum, &c_game_settings_options_list_data_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<c_game_settings_options_list_data_component, c_game_settings_options_list_data_component::t_controller_index_enum, &c_game_settings_options_list_data_component::set_driving_controller_index>,
    },
    {
        { k_cui_property_name_pipe_component, _cui_property_type_component_ptr, k_cui_property_flags_read_write | k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, c_screen_pipe_component *, &c_game_settings_options_list_data_component::get_pipe_component>,
        cui_set_scalar_property_by_value<c_game_settings_options_list_data_component, c_screen_pipe_component *, &c_game_settings_options_list_data_component::set_pipe_component>,
    },
    {
        { k_cui_property_name_current_submenu_category, _cui_property_type_long, k_cui_property_flags_read_write | k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, long, &c_game_settings_options_list_data_component::get_current_submenu_category>,
        cui_set_scalar_property_by_value<c_game_settings_options_list_data_component, long, &c_game_settings_options_list_data_component::set_current_submenu_category>,
    },
    {
        { k_cui_property_name_current_template_category, _cui_property_type_long, k_cui_property_flags_read_write | k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, long, &c_game_settings_options_list_data_component::get_current_template_category>,
        cui_set_scalar_property_by_value<c_game_settings_options_list_data_component, long, &c_game_settings_options_list_data_component::set_current_template_category>,
    },
    {
        { k_cui_property_name_current_menu_name, _cui_property_type_string_id, k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, c_cui_string_id, &c_game_settings_options_list_data_component::get_current_menu_name>,
        0,
    },
    {
        { k_cui_property_name_breadcrumb_delimiter_text_id, _cui_property_type_string_id, k_cui_property_flags_read_write | k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, c_cui_string_id, &c_game_settings_options_list_data_component::get_breadcrumb_delimiter_text_id>,
        cui_set_scalar_property_by_value<c_game_settings_options_list_data_component, c_cui_string_id, &c_game_settings_options_list_data_component::set_breadcrumb_delimiter_text_id>,
    },
    {
        { k_cui_property_name_default_breadcrumb_text_id, _cui_property_type_string_id, k_cui_property_flags_read_write | k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, c_cui_string_id, &c_game_settings_options_list_data_component::get_default_breadcrumb_text_id>,
        cui_set_scalar_property_by_value<c_game_settings_options_list_data_component, c_cui_string_id, &c_game_settings_options_list_data_component::set_default_breadcrumb_text_id>,
    },
    {
        { k_cui_property_name_base_breadcrumb_text_id, _cui_property_type_string_id, k_cui_property_flags_read_write | k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, c_cui_string_id, &c_game_settings_options_list_data_component::get_base_breadcrumb_text_id>,
        cui_set_scalar_property_by_value<c_game_settings_options_list_data_component, c_cui_string_id, &c_game_settings_options_list_data_component::set_base_breadcrumb_text_id>,
    },
    {
        { k_cui_property_name_breadcrumb_text, _cui_property_type_const_wchar_ptr, k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, wchar_t const *, &c_game_settings_options_list_data_component::get_breadcrumb_text>,
        0,
    },
    {
        { k_cui_property_name_megalo_custom_trait_name_1, _cui_property_type_const_wchar_ptr, k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, wchar_t const *, &c_game_settings_options_list_data_component::get_megalo_custom_trait_name_1>,
        0,
    },
    {
        { k_cui_property_name_megalo_custom_trait_description_1, _cui_property_type_const_wchar_ptr, k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, wchar_t const *, &c_game_settings_options_list_data_component::get_megalo_custom_trait_description_1>,
        0,
    },
    {
        { k_cui_property_name_megalo_custom_trait_name_2, _cui_property_type_const_wchar_ptr, k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, wchar_t const *, &c_game_settings_options_list_data_component::get_megalo_custom_trait_name_2>,
        0,
    },
    {
        { k_cui_property_name_megalo_custom_trait_description_2, _cui_property_type_const_wchar_ptr, k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, wchar_t const *, &c_game_settings_options_list_data_component::get_megalo_custom_trait_description_2>,
        0,
    },
    {
        { k_cui_property_name_megalo_custom_trait_name_3, _cui_property_type_const_wchar_ptr, k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, wchar_t const *, &c_game_settings_options_list_data_component::get_megalo_custom_trait_name_3>,
        0,
    },
    {
        { k_cui_property_name_megalo_custom_trait_description_3, _cui_property_type_const_wchar_ptr, k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, wchar_t const *, &c_game_settings_options_list_data_component::get_megalo_custom_trait_description_3>,
        0,
    },
    {
        { k_cui_property_name_megalo_custom_trait_name_4, _cui_property_type_const_wchar_ptr, k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, wchar_t const *, &c_game_settings_options_list_data_component::get_megalo_custom_trait_name_4>,
        0,
    },
    {
        { k_cui_property_name_megalo_custom_trait_description_4, _cui_property_type_const_wchar_ptr, k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, wchar_t const *, &c_game_settings_options_list_data_component::get_megalo_custom_trait_description_4>,
        0,
    },
    {
        { k_cui_property_name_item_count, _cui_property_type_long, k_cui_property_flags_read_only, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_game_settings_options_list_data_component, long, &c_game_settings_options_list_data_component::get_item_count>,
        0,
    },
    {
        { k_cui_property_name_item_type, _cui_property_type_long, k_cui_property_flags_read_only, &g_game_settings_item_type_enum_table },
        cui_object_component_get_property_element_count<c_game_settings_options_list_data_component, &c_game_settings_options_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_settings_options_list_data_component, c_game_settings_options_list_data_component::t_item_type_enum, &c_game_settings_options_list_data_component::get_item_count, &c_game_settings_options_list_data_component::get_item_type>,
        0,
    },
    {
        { k_cui_property_name_item_action, _cui_property_type_string_id, k_cui_property_flags_read_only, 0 },
        cui_object_component_get_property_element_count<c_game_settings_options_list_data_component, &c_game_settings_options_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_settings_options_list_data_component, c_cui_string_id, &c_game_settings_options_list_data_component::get_item_count, &c_game_settings_options_list_data_component::get_item_action>,
        0,
    },
    {
        { k_cui_property_name_item_submenu_category, _cui_property_type_long, k_cui_property_flags_read_only, 0 },
        cui_object_component_get_property_element_count<c_game_settings_options_list_data_component, &c_game_settings_options_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_settings_options_list_data_component, long, &c_game_settings_options_list_data_component::get_item_count, &c_game_settings_options_list_data_component::get_item_submenu_category>,
        0,
    },
    {
        { k_cui_property_name_item_template_category, _cui_property_type_long, k_cui_property_flags_read_only, 0 },
        cui_object_component_get_property_element_count<c_game_settings_options_list_data_component, &c_game_settings_options_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_settings_options_list_data_component, long, &c_game_settings_options_list_data_component::get_item_count, &c_game_settings_options_list_data_component::get_item_template_category>,
        0,
    },
    {
        { k_cui_property_name_item_name, _cui_property_type_string_id, k_cui_property_flags_read_only, 0 },
        cui_object_component_get_property_element_count<c_game_settings_options_list_data_component, &c_game_settings_options_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_settings_options_list_data_component, c_cui_string_id, &c_game_settings_options_list_data_component::get_item_count, &c_game_settings_options_list_data_component::get_item_name>,
        0,
    },
    {
        { k_cui_property_name_item_description, _cui_property_type_string_id, k_cui_property_flags_read_only, 0 },
        cui_object_component_get_property_element_count<c_game_settings_options_list_data_component, &c_game_settings_options_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_settings_options_list_data_component, c_cui_string_id, &c_game_settings_options_list_data_component::get_item_count, &c_game_settings_options_list_data_component::get_item_description>,
        0,
    },
    {
        { k_cui_property_name_item_option_id, _cui_property_type_long, k_cui_property_flags_read_only, 0 },
        cui_object_component_get_property_element_count<c_game_settings_options_list_data_component, &c_game_settings_options_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_settings_options_list_data_component, long, &c_game_settings_options_list_data_component::get_item_count, &c_game_settings_options_list_data_component::get_item_option_id>,
        0,
    },
    {
        { k_cui_property_name_item_is_default, _cui_property_type_bool, k_cui_property_flags_read_only, 0 },
        cui_object_component_get_property_element_count<c_game_settings_options_list_data_component, &c_game_settings_options_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_settings_options_list_data_component, bool, &c_game_settings_options_list_data_component::get_item_count, &c_game_settings_options_list_data_component::get_item_is_default>,
        0,
    },
    {
        { k_cui_property_name_item_enabled, _cui_property_type_bool, k_cui_property_flags_read_only, 0 },
        cui_object_component_get_property_element_count<c_game_settings_options_list_data_component, &c_game_settings_options_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_game_settings_options_list_data_component, bool, &c_game_settings_options_list_data_component::get_item_count, &c_game_settings_options_list_data_component::get_item_enabled>,
        0,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_game_settings_options_list_data_component>::g_instance(
    g_game_settings_options_list_data_component_properties,
    sizeof(g_game_settings_options_list_data_component_properties) / sizeof(g_game_settings_options_list_data_component_properties[0]));

s_cui_component_description const c_cui_class_component_description<c_game_settings_options_list_data_component>::g_instance =
{
    0,
    k_cui_component_type_game_settings_options_list_data,
    k_cui_component_category_game_settings_options_list_data,
    &cui_component_create<c_game_settings_options_list_data_component>,
    &cui_component_clone<c_game_settings_options_list_data_component>,
    &cui_component_destroy,
};

/* ---------- public code */

void get_variant_settings_list(
    e_game_engine_category submenu_category,
    e_game_engine_category template_category,
    c_game_variant const * edited_variant,
    c_game_variant const * revert_variant,
    long first_index,
    long max_count,
    s_variant_setting_entry * out_entries,
    long * out_entry_count)
{
    s_variant_setting_edit_reference const * edit_reference =
        (submenu_category >= 0 && submenu_category < k_number_of_editable_game_engine_category_groups)
            ? variant_setting_edit_reference_try_and_get_by_setting(submenu_category)
            : 0;

    *out_entry_count = 0;

    if (edit_reference != 0)
    {
        long visible_index = 0;
        s_game_variant_category_block const * category_blocks =
            static_cast<s_game_variant_category_block const *>(edit_reference->editing_options_block.address);

        c_game_engine_custom_variant const * custom_variant =
            (edited_variant != 0 &&
                (edited_variant->get_game_engine_index() == _game_engine_type_megalogamengine ||
                    edited_variant->get_game_engine_index() == _game_engine_type_sandbox))
                ? edited_variant->get_custom_variant()
                : 0;

        e_game_engine_category target_submenu_category;
        s_variant_setting_entry entry;

        {
        e_game_engine_category target_template_category;
        for (long category_index = 0;
            category_index < edit_reference->editing_options_block.count && *out_entry_count < max_count;
            ++category_index)
        {
            s_game_variant_category_block const * category_block = &category_blocks[category_index];

            s_multiplayer_variant_settings_interface_definition const * subcategory_definition =
                (category_block->subcategory_tag.index != NONE)
                    ? static_cast<s_multiplayer_variant_settings_interface_definition const *>(
                        tag_get(MULTIPLAYER_VARIANT_SETTINGS_INTERFACE_DEFINITION_TAG, category_block->subcategory_tag.index))
                    : 0;

            s_multiplayer_variant_settings_interface_definition const * trait_def =
                (category_block->player_trait_template_tag.index != NONE)
                    ? static_cast<s_multiplayer_variant_settings_interface_definition const *>(
                        tag_get(MULTIPLAYER_VARIANT_SETTINGS_INTERFACE_DEFINITION_TAG, category_block->player_trait_template_tag.index))
                    : 0;

            s_text_value_pair_definition const * tvp_def =
                (category_block->value_pair_tag.index != NONE)
                    ? static_cast<s_text_value_pair_definition const *>(
                        tag_get(TEXT_VALUE_PAIR_DEFINITION_TAG, category_block->value_pair_tag.index))
                    : 0;

            memset(&entry, 0, sizeof(entry));
            entry.type = _variant_setting_entry_type_none;
            entry.category_block = category_block;
            entry.option_id = static_cast<short>(category_index);
            entry.enabled = true;
            entry.is_default = true;

            if (subcategory_definition != 0 || trait_def != 0)
            {
                target_submenu_category = k_invalid_category;
                target_template_category = k_invalid_category;

                if (trait_def != 0)
                {
                    s_variant_setting_edit_reference const * child_edit_reference =
                        trait_def->game_engine_setting_blocks.count > 0
                            ? static_cast<s_variant_setting_edit_reference const *>(trait_def->game_engine_setting_blocks.address)
                            : 0;
                    target_submenu_category = child_edit_reference != 0 ? child_edit_reference->category : k_invalid_category;
                    target_template_category = category_block->player_trait_category;
                    entry.type = _variant_setting_entry_type_trait_template;
                    entry.settings_definition = trait_def;
                    entry.edit_reference = child_edit_reference;
                }
                else if (subcategory_definition != 0)
                {
                    s_variant_setting_edit_reference const * child_edit_reference =
                        subcategory_definition->game_engine_setting_blocks.count > 0
                            ? static_cast<s_variant_setting_edit_reference const *>(subcategory_definition->game_engine_setting_blocks.address)
                            : 0;
                    target_submenu_category = child_edit_reference != 0 ? child_edit_reference->category : k_invalid_category;
                    target_template_category = template_category;
                    entry.type = _variant_setting_entry_type_submenu;
                    entry.settings_definition = subcategory_definition;
                    entry.edit_reference = child_edit_reference;
                }

                if (custom_variant != 0 &&
                    custom_variant->is_base_variant_options_menu_hidden(target_submenu_category, target_template_category))
                {
                    entry.type = _variant_setting_entry_type_none;
                }
                else if (target_submenu_category == k_custom_traits_submenu_category)
                {
                    entry.type = _variant_setting_entry_type_player_traits;
                }

                switch (target_template_category)
                {
                case _megalo_custom_1_traits:
                case _megalo_custom_2_traits:
                case _megalo_custom_3_traits:
                case _megalo_custom_4_traits:
                {
                    long custom_trait_index = (target_template_category - _megalo_custom_1_traits) / k_megalo_custom_trait_category_stride;
                    if (custom_variant == 0 || custom_trait_index >= custom_variant->player_trait_count())
                    {
                        entry.type = _variant_setting_entry_type_none;
                    }
                }
                break;
                default:
                    break;
                }
            }
            else if (tvp_def != 0)
            {
                e_game_variant_parameter setting_parameter =
                    (template_category != k_invalid_category)
                        ? get_player_trait_parameter_from_template_parameter(template_category, tvp_def->parameter)
                        : tvp_def->parameter;

                entry.type = _variant_setting_entry_type_option;
                entry.value_pair_definition = tvp_def;

                if (custom_variant != 0 &&
                    setting_parameter >= 0 &&
                    setting_parameter < k_number_of_game_variant_parameters)
                {
                    if (custom_variant->is_base_variant_parameter_hidden(setting_parameter))
                    {
                        entry.type = _variant_setting_entry_type_none;
                    }
                    else
                    {
                        entry.enabled = !custom_variant->is_base_variant_parameter_locked(setting_parameter);
                    }
                }

                e_text_value_pair_parameter_type value_type =
                    c_game_variant::get_expected_game_engine_setting_parameter_type(setting_parameter);

                switch (value_type)
                {
                case _text_value_pair_parameter_type_integer:
                {
                    long edited_value;
                    long revert_value;
                    if (edited_variant->get_integer_game_engine_setting(setting_parameter, &edited_value) &&
                        revert_variant->get_integer_game_engine_setting(setting_parameter, &revert_value))
                    {
                        entry.is_default = (edited_value == revert_value);
                    }
                }
                break;
                case _text_value_pair_parameter_type_string_id:
                {
                    long edited_value;
                    long revert_value;
                    if (edited_variant->get_string_id_game_engine_setting(setting_parameter, &edited_value) &&
                        revert_variant->get_string_id_game_engine_setting(setting_parameter, &revert_value))
                    {
                        entry.is_default = (edited_value == revert_value);
                    }
                }
                break;
                default:
                    break;
                }
            }

            if (entry.type != _variant_setting_entry_type_none)
            {
                if (visible_index >= first_index && visible_index < first_index + max_count)
                {
                    out_entries[*out_entry_count] = entry;
                    (*out_entry_count)++;
                }
                visible_index++;
            }
        }
        }
    }
}

c_game_settings_options_list_data_component::c_game_settings_options_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_game_settings_options_list_data_component>::get(),
        c_cui_class_property_table<c_game_settings_options_list_data_component>::get_instance()),
    m_item_count(0),
    m_current_submenu_category(k_invalid_category),
    m_current_template_category(k_invalid_category),
    m_current_menu_name(NONE),
    m_breadcrumb_delimiter_text_id(0),
    m_default_breadcrumb_text_id(0),
    m_base_breadcrumb_text_id(0),
    m_breadcrumb_text(),
    m_driving_controller_index(k_any_controller),
    m_pipe_component(0)
{
    memset(m_items, 0, sizeof(m_items));
}

c_game_settings_options_list_data_component::c_game_settings_options_list_data_component(
    c_game_settings_options_list_data_component const & other) :
    c_cui_object_component(other),
    m_item_count(other.m_item_count),
    m_current_submenu_category(other.m_current_submenu_category),
    m_current_template_category(other.m_current_template_category),
    m_current_menu_name(NONE),
    m_breadcrumb_delimiter_text_id(other.m_breadcrumb_delimiter_text_id),
    m_default_breadcrumb_text_id(other.m_default_breadcrumb_text_id),
    m_base_breadcrumb_text_id(other.m_base_breadcrumb_text_id),
    m_breadcrumb_text(),
    m_driving_controller_index(other.m_driving_controller_index),
    m_pipe_component(other.m_pipe_component)
{
    memcpy(m_items, other.m_items, sizeof(m_items));
}

c_game_settings_options_list_data_component::t_controller_index_enum
c_game_settings_options_list_data_component::get_driving_controller_index(void) const
{
    return m_driving_controller_index;
}

void c_game_settings_options_list_data_component::set_driving_controller_index(
    t_controller_index_enum controller_index)
{
    m_driving_controller_index = controller_index;
}

c_screen_pipe_component * c_game_settings_options_list_data_component::get_pipe_component(void) const
{
    return m_pipe_component;
}

void c_game_settings_options_list_data_component::set_pipe_component(c_screen_pipe_component * pipe_component)
{
    m_pipe_component = pipe_component;
}

long c_game_settings_options_list_data_component::get_current_submenu_category(void) const
{
    return m_current_submenu_category;
}

void c_game_settings_options_list_data_component::set_current_submenu_category(long submenu_category)
{
    m_current_submenu_category = submenu_category;
}

long c_game_settings_options_list_data_component::get_current_template_category(void) const
{
    return m_current_template_category;
}

void c_game_settings_options_list_data_component::set_current_template_category(long template_category)
{
    m_current_template_category = template_category;
}

c_cui_string_id c_game_settings_options_list_data_component::get_current_menu_name(void) const
{
    return m_current_menu_name;
}

c_cui_string_id c_game_settings_options_list_data_component::get_breadcrumb_delimiter_text_id(void) const
{
    return m_breadcrumb_delimiter_text_id;
}

void c_game_settings_options_list_data_component::set_breadcrumb_delimiter_text_id(c_cui_string_id text_id)
{
    m_breadcrumb_delimiter_text_id = text_id;
}

c_cui_string_id c_game_settings_options_list_data_component::get_default_breadcrumb_text_id(void) const
{
    return m_default_breadcrumb_text_id;
}

void c_game_settings_options_list_data_component::set_default_breadcrumb_text_id(c_cui_string_id text_id)
{
    m_default_breadcrumb_text_id = text_id;
}

c_cui_string_id c_game_settings_options_list_data_component::get_base_breadcrumb_text_id(void) const
{
    return m_base_breadcrumb_text_id;
}

void c_game_settings_options_list_data_component::set_base_breadcrumb_text_id(c_cui_string_id text_id)
{
    m_base_breadcrumb_text_id = text_id;
}

wchar_t const * c_game_settings_options_list_data_component::get_breadcrumb_text(void) const
{
    return m_breadcrumb_text;
}

wchar_t const * c_game_settings_options_list_data_component::get_megalo_custom_trait_name_1(void) const
{
    return m_custom_trait_text[0].name;
}

wchar_t const * c_game_settings_options_list_data_component::get_megalo_custom_trait_description_1(void) const
{
    return m_custom_trait_text[0].description;
}

wchar_t const * c_game_settings_options_list_data_component::get_megalo_custom_trait_name_2(void) const
{
    return m_custom_trait_text[1].name;
}

wchar_t const * c_game_settings_options_list_data_component::get_megalo_custom_trait_description_2(void) const
{
    return m_custom_trait_text[1].description;
}

wchar_t const * c_game_settings_options_list_data_component::get_megalo_custom_trait_name_3(void) const
{
    return m_custom_trait_text[2].name;
}

wchar_t const * c_game_settings_options_list_data_component::get_megalo_custom_trait_description_3(void) const
{
    return m_custom_trait_text[2].description;
}

wchar_t const * c_game_settings_options_list_data_component::get_megalo_custom_trait_name_4(void) const
{
    return m_custom_trait_text[3].name;
}

wchar_t const * c_game_settings_options_list_data_component::get_megalo_custom_trait_description_4(void) const
{
    return m_custom_trait_text[3].description;
}

long c_game_settings_options_list_data_component::get_item_count(void) const
{
    return m_item_count;
}

c_game_settings_options_list_data_component::t_item_type_enum
c_game_settings_options_list_data_component::get_item_type(long element_index) const
{
    return m_items[element_index].type;
}

c_cui_string_id c_game_settings_options_list_data_component::get_item_action(long element_index) const
{
    return m_items[element_index].action;
}

long c_game_settings_options_list_data_component::get_item_submenu_category(long element_index) const
{
    return m_items[element_index].submenu_category;
}

long c_game_settings_options_list_data_component::get_item_template_category(long element_index) const
{
    return m_items[element_index].template_category;
}

c_cui_string_id c_game_settings_options_list_data_component::get_item_name(long element_index) const
{
    return m_items[element_index].name;
}

c_cui_string_id c_game_settings_options_list_data_component::get_item_description(long element_index) const
{
    return m_items[element_index].description;
}

long c_game_settings_options_list_data_component::get_item_option_id(long element_index) const
{
    return m_items[element_index].option_id;
}

bool c_game_settings_options_list_data_component::get_item_is_default(long element_index) const
{
    return m_items[element_index].is_default;
}

bool c_game_settings_options_list_data_component::get_item_enabled(long element_index) const
{
    return m_items[element_index].enabled;
}

/* ---------- private code */

void c_game_settings_options_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items(update_context);
    }
}

void c_game_settings_options_list_data_component::add_breadcrumb(
    c_cui_update_context * update_context,
    long text_id,
    wchar_t const * delimiter)
{
    c_static_wchar_string<1024> part_text;
    if (update_context->evaluate_string(this, text_id, part_text.get_buffer(), 1024))
    {
        if (m_breadcrumb_text.length() != 0)
        {
            m_breadcrumb_text.append_print(L"%s%s", delimiter, part_text.get_string());
        }
        else
        {
            m_breadcrumb_text.set(part_text.get_string());
        }
    }
}

void c_game_settings_options_list_data_component::update_items(c_cui_update_context * update_context)
{
    s_variant_setting_edit_reference const * edit_reference =
        (m_current_submenu_category >= 0 && m_current_submenu_category < k_number_of_editable_game_engine_category_groups)
            ? variant_setting_edit_reference_try_and_get_by_setting(static_cast<e_game_engine_category>(m_current_submenu_category))
            : 0;

    c_game_settings_pipe_component * settings_pipe_component =
        cui_dynamic_cast<c_game_settings_pipe_component *>(reinterpret_cast<c_cui_component *>(m_pipe_component));
    c_game_settings_pipe * game_settings_pipe = settings_pipe_component != 0 ? settings_pipe_component->get_pipe() : 0;

    clear_items();

    if (edit_reference != 0 && game_settings_pipe != 0)
    {
        c_game_variant * active_variant = game_settings_pipe->get_edited_game_variant();
        c_game_variant const * revert_variant = game_settings_pipe->get_revert_game_variant();
        long num_entries;
        c_game_engine_custom_variant const * custom_game_variant =
            (active_variant != 0 &&
                (active_variant->get_game_engine_index() == _game_engine_type_megalogamengine ||
                    active_variant->get_game_engine_index() == _game_engine_type_sandbox))
                ? active_variant->get_custom_variant()
                : 0;

        s_variant_setting_entry entries[k_max_item_count];

        if (m_current_menu_name == -1)
        {
            c_static_wchar_string<1024> delimiter_text;
            long top_stack_index = game_settings_pipe->get_stack_index(0) - 1;
            {
            long stack_index = top_stack_index;
            m_current_menu_name = edit_reference->name;
            update_context->evaluate_string(this, m_breadcrumb_delimiter_text_id, delimiter_text.get_buffer(), 1024);

                while (stack_index >= 0)
                {
                    long submenu_category = game_settings_pipe->get_submenu_category(stack_index);
                    long template_category = game_settings_pipe->get_template_category(stack_index);
                    get_variant_settings_list(
                        static_cast<e_game_engine_category>(submenu_category),
                        static_cast<e_game_engine_category>(template_category),
                        active_variant,
                        revert_variant,
                        game_settings_pipe->get_option_index(stack_index),
                        1,
                        entries,
                        &num_entries);

                    if (num_entries > 0)
                    {
                        if (stack_index == top_stack_index)
                        {
                            m_current_menu_name = entries[0].category_block->category_name;
                        }
                        else
                        {
                            add_breadcrumb(update_context, entries[0].category_block->category_name, delimiter_text.get_string());
                        }
                    }
                    --stack_index;
                }
            }

            if (top_stack_index >= 0)
            {
                add_breadcrumb(update_context, m_base_breadcrumb_text_id, delimiter_text.get_string());
            }
            if (top_stack_index >= -1)
            {
                add_breadcrumb(update_context, m_default_breadcrumb_text_id, delimiter_text.get_string());
            }
        }

        get_variant_settings_list(
            static_cast<e_game_engine_category>(m_current_submenu_category),
            static_cast<e_game_engine_category>(m_current_template_category),
            active_variant,
            revert_variant,
            0,
            k_max_item_count,
            entries,
            &num_entries);

        for (long entry_index = 0; entry_index < num_entries; ++entry_index)
        {
            e_item_type item_type = _item_type_option;
            long action = NONE;
            e_game_engine_category submenu_category = k_invalid_category;
            e_game_engine_category template_category = k_invalid_category;
            long name = NONE;
            long description = NONE;
            long option_id = NONE;
            bool option_enabled = true;
            bool option_is_default = true;

            switch (entries[entry_index].type)
            {
            default:
                halt_tag_debug_untracked_jul_11_2011(824, "unreachable");
                break;
            case _variant_setting_entry_type_submenu:
            case _variant_setting_entry_type_player_traits:
            case _variant_setting_entry_type_trait_template:
            {
                submenu_category =
                    entries[entry_index].edit_reference != 0
                        ? entries[entry_index].edit_reference->category
                        : k_invalid_category;

                if (entries[entry_index].type == _variant_setting_entry_type_submenu)
                {
                    template_category = static_cast<e_game_engine_category>(m_current_template_category);
                }
                if (entries[entry_index].type == _variant_setting_entry_type_trait_template)
                {
                    template_category = entries[entry_index].category_block->player_trait_category;
                }
                if (entries[entry_index].type == _variant_setting_entry_type_player_traits)
                {
                    item_type = _item_type_submenu_with_player_traits;
                    action = k_string_id_game_settings_action_open_custom_traits;
                }
                else
                {
                    item_type = _item_type_submenu;
                    action = k_string_id_game_settings_action_open_submenu;
                }

                name = entries[entry_index].category_block->category_name;
                description = entries[entry_index].category_block->category_description;
                option_enabled = true;
                option_is_default = true;
            }
            break;
            case _variant_setting_entry_type_option:
            {
                item_type = _item_type_option;
                action = k_string_id_game_settings_action_edit_option;
                name = entries[entry_index].value_pair_definition->name;
                description = entries[entry_index].value_pair_definition->description;
                option_id = entries[entry_index].option_id;
                option_enabled = entries[entry_index].is_default;
                option_is_default = entries[entry_index].enabled;
            }
            break;
            }

            if (action != -1)
            {
                add_item(item_type, action, submenu_category, template_category, name, description, static_cast<short>(option_id), option_enabled, option_is_default);
            }
        }

        if (custom_game_variant != 0)
        {
            long custom_trait_count = int_min<long>(custom_game_variant->player_trait_count(), k_megalo_custom_trait_text_count);

            for (long trait_index = 0; trait_index < sizeof(m_custom_trait_text) / sizeof(m_custom_trait_text[0]); ++trait_index)
            {
                m_custom_trait_text[trait_index].name.clear();
                m_custom_trait_text[trait_index].description.clear();
            }

            for (long trait_index = 0; trait_index < custom_trait_count; ++trait_index)
            {
                s_player_trait_option const * player_trait_option = custom_game_variant->get_player_trait_option(trait_index);
                s_custom_trait_text * trait_text = &m_custom_trait_text[trait_index];

                if (player_trait_option != 0)
                {
                    utf8 const * string = custom_game_variant->get_string(player_trait_option->name_string_index);
                    if (string != 0)
                    {
                        utf8_string_to_wchar_string(string, trait_text->name.get_buffer(), 256, 0);
                    }

                    string = custom_game_variant->get_string(player_trait_option->description_string_index);
                    if (string != 0)
                    {
                        utf8_string_to_wchar_string(string, trait_text->description.get_buffer(), 256, 0);
                    }
                }
            }
        }
    }
}

void c_game_settings_options_list_data_component::clear_items(void)
{
    m_item_count = 0;
}

void c_game_settings_options_list_data_component::add_item(
    e_item_type type,
    long action,
    e_game_engine_category submenu_category,
    e_game_engine_category template_category,
    long name,
    long description,
    short option_id,
    bool is_default,
    bool enabled)
{
    if (m_item_count < k_max_item_count)
    {
        m_items[m_item_count].type = type;
        m_items[m_item_count].action = action;
        m_items[m_item_count].submenu_category = submenu_category;
        m_items[m_item_count].template_category = template_category;
        m_items[m_item_count].name = name;
        m_items[m_item_count].description = description;
        m_items[m_item_count].option_id = option_id;
        m_items[m_item_count].is_default = is_default;
        m_items[m_item_count].enabled = enabled;
        m_item_count++;
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
