/* ---------- headers */

#include "interfacelib\start_menu_firefight_data_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine_traits_structures.h"
#include "omaha\game\game_time.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\main\levels.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

enum
{
    k_cui_component_type_start_menu_firefight_data = 0x00100145,
    k_cui_component_category_data = 9,
    k_cui_property_flag_read_only = 2,
};

enum
{
    k_firefight_difficulty_easy_string_id = 0x0008005B,
    k_firefight_difficulty_normal_string_id = 0x0008005C,
    k_firefight_difficulty_hard_string_id = 0x0008005D,
    k_firefight_difficulty_impossible_string_id = 0x0008005E,
    k_firefight_metagame_scoring_off_string_id = 0x0008005F,
    k_firefight_metagame_scoring_team_string_id = 0x00080060,
    k_firefight_metagame_scoring_free_for_all_string_id = 0x00080061,
    k_start_menu_paused_string_id = 0x00000337,
    k_start_menu_unpaused_string_id = 0x0002013A,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_start_menu_firefight_data_properties[] =
{
    {
        { 0x000E0237, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_firefight_data_component,
            long,
            &c_start_menu_firefight_data_component::get_firefight_map_id>,
        NULL,
    },
    {
        { 0x000E0238, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_firefight_data_component,
            wchar_t const *,
            &c_start_menu_firefight_data_component::get_firefight_map_name>,
        NULL,
    },
    {
        { 0x000E0236, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_firefight_data_component,
            wchar_t const *,
            &c_start_menu_firefight_data_component::get_firefight_map_description>,
        NULL,
    },
    {
        { 0x000E044B, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_firefight_data_component,
            wchar_t const *,
            &c_start_menu_firefight_data_component::get_game_variant_display_name>,
        NULL,
    },
    {
        { 0x000E027F, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_firefight_data_component,
            wchar_t const *,
            &c_start_menu_firefight_data_component::get_game_variant_display_description>,
        NULL,
    },
    {
        { 0x000E0232, _cui_property_type_long, k_cui_property_flag_read_only, &g_campaign_difficulty_level_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_firefight_data_component,
            c_enum<e_campaign_difficulty_level, char, -1, k_campaign_difficulty_levels_count>,
            &c_start_menu_firefight_data_component::get_firefight_difficulty_level>,
        NULL,
    },
    {
        { 0x000E0233, _cui_property_type_string_id, k_cui_property_flag_read_only, &g_campaign_difficulty_level_string_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_firefight_data_component,
            c_cui_string_id,
            &c_start_menu_firefight_data_component::get_firefight_difficulty_level_string>,
        NULL,
    },
    {
        { 0x000E0239, _cui_property_type_long, k_cui_property_flag_read_only, &g_campaign_metagame_scoring_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_firefight_data_component,
            c_enum<e_campaign_metagame_scoring, char, 0, k_metagame_scoring_count>,
            &c_start_menu_firefight_data_component::get_firefight_metagame_scoring>,
        NULL,
    },
    {
        { 0x000E023A, _cui_property_type_string_id, k_cui_property_flag_read_only, &g_campaign_metagame_scoring_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_firefight_data_component,
            c_cui_string_id,
            &c_start_menu_firefight_data_component::get_firefight_metagame_scoring_string>,
        NULL,
    },
    {
        { 0x000E023B, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_firefight_data_component,
            long,
            &c_start_menu_firefight_data_component::get_firefight_skull_count>,
        NULL,
    },
    {
        { 0x000E023C, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_firefight_data_component,
            c_flags<e_game_skulls, unsigned long, k_game_skulls_count>,
            &c_start_menu_firefight_data_component::get_firefight_skulls>,
        NULL,
    },
    {
        { 0x000E0310, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_firefight_data_component,
            bool,
            &c_start_menu_firefight_data_component::is_paused>,
        NULL,
    },
    {
        { 0x000E047F, _cui_property_type_string_id, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_firefight_data_component,
            c_cui_string_id,
            &c_start_menu_firefight_data_component::get_pause_state>,
        NULL,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_start_menu_firefight_data_component>::g_instance(
    g_start_menu_firefight_data_properties,
    sizeof(g_start_menu_firefight_data_properties) / sizeof(g_start_menu_firefight_data_properties[0]));

s_cui_component_description const c_cui_class_component_description<c_start_menu_firefight_data_component>::g_instance =
{
    NULL,
    k_cui_component_type_start_menu_firefight_data,
    k_cui_component_category_data,
    &cui_component_create<c_start_menu_firefight_data_component>,
    &cui_component_clone<c_start_menu_firefight_data_component>,
    &cui_component_destroy,
};

/* ---------- public code */

c_start_menu_firefight_data_component::c_start_menu_firefight_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_start_menu_firefight_data_component>::get(),
        c_cui_class_property_table<c_start_menu_firefight_data_component>::get_instance()),
    m_map_id(_map_id_none),
    m_game_variant_display_name(),
    m_game_variant_display_description()
{
    ustrnzcpy(m_map_name, L"", NUMBEROF(m_map_name));
    ustrnzcpy(m_map_description, L"", NUMBEROF(m_map_description));
    update_once();
}

void c_start_menu_firefight_data_component::update_once(void)
{
    s_game_options const * options = game_options_valid() ? game_options_get() : NULL;
    if (options != NULL)
    {
        m_map_id = options->map_id;
        s_level_datum level_data;
        if (levels_try_and_get_firefight_map(options->map_id, &level_data))
        {
            ustrnzcpy(m_map_name, level_data.name, NUMBEROF(m_map_name));
            ustrnzcpy(m_map_description, level_data.description, NUMBEROF(m_map_description));
        }

        c_game_engine_base_variant const * variant = options->game_variant.get_active_variant();
        m_game_variant_display_name.set(variant->get_name());
        m_game_variant_display_description.set(variant->get_description());
    }
}

long c_start_menu_firefight_data_component::get_firefight_map_id(void) const
{
    return m_map_id;
}

wchar_t const * c_start_menu_firefight_data_component::get_firefight_map_name(void) const
{
    return m_map_name;
}

wchar_t const * c_start_menu_firefight_data_component::get_firefight_map_description(void) const
{
    return m_map_description;
}

wchar_t const * c_start_menu_firefight_data_component::get_game_variant_display_name(void) const
{
    return m_game_variant_display_name.get_string();
}

wchar_t const * c_start_menu_firefight_data_component::get_game_variant_display_description(void) const
{
    return m_game_variant_display_description.get_string();
}

c_enum<e_campaign_difficulty_level, char, -1, k_campaign_difficulty_levels_count> c_start_menu_firefight_data_component::get_firefight_difficulty_level(void) const
{
    s_game_options const * options = game_options_valid() ? game_options_get() : NULL;
    return options != NULL ? options->campaign_difficulty : _campaign_difficulty_level_easy;
}

c_cui_string_id c_start_menu_firefight_data_component::get_firefight_difficulty_level_string(void) const
{
    long string_id = 0;
    switch (get_firefight_difficulty_level())
    {
    case _campaign_difficulty_level_easy:
        string_id = k_firefight_difficulty_easy_string_id;
        break;
    case _campaign_difficulty_level_normal:
        string_id = k_firefight_difficulty_normal_string_id;
        break;
    case _campaign_difficulty_level_hard:
        string_id = k_firefight_difficulty_hard_string_id;
        break;
    case _campaign_difficulty_level_impossible:
        string_id = k_firefight_difficulty_impossible_string_id;
        break;
    }
    return c_cui_string_id(string_id);
}

c_enum<e_campaign_metagame_scoring, char, 0, k_metagame_scoring_count> c_start_menu_firefight_data_component::get_firefight_metagame_scoring(void) const
{
    s_game_options const * options = game_options_valid() ? game_options_get() : NULL;
    return options != NULL ? options->metagame_scoring : _campaign_metagame_scoring_none;
}

c_cui_string_id c_start_menu_firefight_data_component::get_firefight_metagame_scoring_string(void) const
{
    long string_id = 0;
    switch (get_firefight_metagame_scoring())
    {
    case 0:
        string_id = k_firefight_metagame_scoring_off_string_id;
        break;
    case 2:
        string_id = k_firefight_metagame_scoring_team_string_id;
        break;
    case 1:
        string_id = k_firefight_metagame_scoring_free_for_all_string_id;
        break;
    }
    return c_cui_string_id(string_id);
}

long c_start_menu_firefight_data_component::get_firefight_skull_count(void) const
{
    return get_firefight_skulls().count_set();
}

c_flags<e_game_skulls, unsigned long, k_game_skulls_count> c_start_menu_firefight_data_component::get_firefight_skulls(void) const
{
    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> skulls;
    if (game_in_progress())
    {
        skulls = game_get_active_skulls();
    }
    return skulls;
}

bool c_start_menu_firefight_data_component::is_paused(void) const
{
    return game_time_get_paused();
}

c_cui_string_id c_start_menu_firefight_data_component::get_pause_state(void) const
{
    return c_cui_string_id(game_time_get_paused() ? k_start_menu_paused_string_id : k_start_menu_unpaused_string_id);
}
