/* ---------- headers */

#include "interfacelib\start_menu_campaign_data_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\cui_global_enum_tables.h"
#ifndef __RESTRICTED_MEMORY_REGIONS_H_USE_FORWARD_SLASH__
#define __RESTRICTED_MEMORY_REGIONS_H_USE_FORWARD_SLASH__
#endif
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_time.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_objectives.h"
#include "omaha\main\levels.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

enum
{
    k_cui_component_type_start_menu_campaign_data = 0x00100141,
    k_cui_component_category_data = 9,

    k_cui_property_campaign_map_id = 0x000E0082,
    k_cui_property_campaign_map_name = 0x000E0083,
    k_cui_property_campaign_map_description = 0x000E0081,
    k_cui_property_campaign_difficulty_level = 0x000E0071,
    k_cui_property_campaign_difficulty_level_string = 0x000E0072,
    k_cui_property_campaign_metagame_scoring = 0x000E0086,
    k_cui_property_campaign_metagame_scoring_string = 0x000E0087,
    k_cui_property_game_skull_count = 0x000E0093,
    k_cui_property_game_skulls = 0x000E0094,
    k_cui_property_campaign_primary_objective_string = 0x000E008B,
    k_cui_property_campaign_primary_objective_count = 0x000E0089,
    k_cui_property_campaign_primary_objective_state = 0x000E008A,
    k_cui_property_campaign_primary_objective_text_id = 0x000E008C,
    k_cui_property_campaign_secondary_objective_string = 0x000E0091,
    k_cui_property_campaign_secondary_objective_count = 0x000E008F,
    k_cui_property_campaign_secondary_objective_state = 0x000E0090,
    k_cui_property_campaign_secondary_objective_text_id = 0x000E0092,
    k_cui_property_is_paused = 0x000E0310,
    k_cui_property_pause_state = 0x000E047F,

    k_cui_property_flag_read_only = 2,

    k_string_id_pause = 0x00000337,
    k_string_id_resume = 0x0002013A,
    k_string_id_campaign_difficulty_level_easy = 0x0008005B,
    k_string_id_campaign_difficulty_level_normal = 0x0008005C,
    k_string_id_campaign_difficulty_level_hard = 0x0008005D,
    k_string_id_campaign_difficulty_level_impossible = 0x0008005E,
    k_string_id_campaign_metagame_scoring_off = 0x0008005F,
    k_string_id_campaign_metagame_scoring_on = 0x00080060,
    k_string_id_campaign_metagame_scoring_on_group_scoring = 0x00080061,
};

/* ---------- definitions */

struct s_current_objective_state;

typedef s_static_array<c_start_menu_campaign_data_component::t_objective_state_enum, k_maximum_objectives> t_objective_state_array;

/* ---------- prototypes */

void __tls_set_g_start_menu_campaign_objectives_allocator(void * address);

/* ---------- globals */

t_restricted_allocation_manager<
    k_game_state_update_region,
    NULL,
    NULL,
    &__tls_set_g_start_menu_campaign_objectives_allocator> g_start_menu_campaign_objectives_allocator;

__declspec(thread) s_current_objective_state * g_start_menu_campaign_objectives;

static c_cui_long_property_enum_table::s_entry const g_objective_state_enum_entries[] =
{
    { _objective_state_unavailable, NONE },
    { _objective_state_available, NONE },
    { _objective_state_complete, NONE },
    { _objective_state_failed, NONE },
};

static c_cui_long_property_enum_table g_objective_state_enum_table(
    g_objective_state_enum_entries,
    NUMBEROF(g_objective_state_enum_entries));

static s_cui_object_property_table_entry g_start_menu_campaign_data_component_properties[] =
{
    {
        { k_cui_property_campaign_map_id, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_campaign_data_component,
            long,
            &c_start_menu_campaign_data_component::get_campaign_map_id>,
        NULL,
    },
    {
        { k_cui_property_campaign_map_name, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_campaign_data_component,
            wchar_t const *,
            &c_start_menu_campaign_data_component::get_campaign_map_name>,
        NULL,
    },
    {
        { k_cui_property_campaign_map_description, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_campaign_data_component,
            wchar_t const *,
            &c_start_menu_campaign_data_component::get_campaign_map_description>,
        NULL,
    },
    {
        { k_cui_property_campaign_difficulty_level, _cui_property_type_long, k_cui_property_flag_read_only, &g_campaign_difficulty_level_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_campaign_data_component,
            c_start_menu_campaign_data_component::t_difficulty_level_enum,
            &c_start_menu_campaign_data_component::get_campaign_difficulty_level>,
        NULL,
    },
    {
        { k_cui_property_campaign_difficulty_level_string, _cui_property_type_string_id, k_cui_property_flag_read_only, &g_campaign_difficulty_level_string_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_campaign_data_component,
            c_cui_string_id,
            &c_start_menu_campaign_data_component::get_campaign_difficulty_level_string>,
        NULL,
    },
    {
        { k_cui_property_campaign_metagame_scoring, _cui_property_type_long, k_cui_property_flag_read_only, &g_campaign_metagame_scoring_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_campaign_data_component,
            c_start_menu_campaign_data_component::t_metagame_scoring_enum,
            &c_start_menu_campaign_data_component::get_campaign_metagame_scoring>,
        NULL,
    },
    {
        { k_cui_property_campaign_metagame_scoring_string, _cui_property_type_string_id, k_cui_property_flag_read_only, &g_campaign_metagame_scoring_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_campaign_data_component,
            c_cui_string_id,
            &c_start_menu_campaign_data_component::get_campaign_metagame_scoring_string>,
        NULL,
    },
    {
        { k_cui_property_game_skull_count, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_campaign_data_component,
            long,
            &c_start_menu_campaign_data_component::get_game_skull_count>,
        NULL,
    },
    {
        { k_cui_property_game_skulls, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_campaign_data_component,
            c_start_menu_campaign_data_component::t_game_skulls_flags,
            &c_start_menu_campaign_data_component::get_game_skulls>,
        NULL,
    },
    {
        { k_cui_property_campaign_primary_objective_string, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_campaign_data_component,
            wchar_t const *,
            &c_start_menu_campaign_data_component::get_campaign_primary_objective_string>,
        NULL,
    },
    {
        { k_cui_property_campaign_primary_objective_count, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_campaign_data_component,
            long,
            &c_start_menu_campaign_data_component::get_campaign_primary_objective_count>,
        NULL,
    },
    {
        { k_cui_property_campaign_primary_objective_state, _cui_property_type_long, k_cui_property_flag_read_only, &g_objective_state_enum_table },
        cui_object_component_get_property_element_count<
            c_start_menu_campaign_data_component,
            &c_start_menu_campaign_data_component::get_campaign_primary_objective_count>,
        cui_get_array_property_element_by_return_value<
            c_start_menu_campaign_data_component,
            c_start_menu_campaign_data_component::t_objective_state_enum,
            &c_start_menu_campaign_data_component::get_campaign_primary_objective_count,
            &c_start_menu_campaign_data_component::get_campaign_primary_objective_state>,
        NULL,
    },
    {
        { k_cui_property_campaign_primary_objective_text_id, _cui_property_type_string_id, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<
            c_start_menu_campaign_data_component,
            &c_start_menu_campaign_data_component::get_campaign_primary_objective_count>,
        cui_get_array_property_element_by_return_value<
            c_start_menu_campaign_data_component,
            c_cui_string_id,
            &c_start_menu_campaign_data_component::get_campaign_primary_objective_count,
            &c_start_menu_campaign_data_component::get_campaign_primary_objective_text_id>,
        NULL,
    },
    {
        { k_cui_property_campaign_secondary_objective_string, _cui_property_type_const_wchar_ptr, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_campaign_data_component,
            wchar_t const *,
            &c_start_menu_campaign_data_component::get_campaign_secondary_objective_string>,
        NULL,
    },
    {
        { k_cui_property_campaign_secondary_objective_count, _cui_property_type_long, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_campaign_data_component,
            long,
            &c_start_menu_campaign_data_component::get_campaign_secondary_objective_count>,
        NULL,
    },
    {
        { k_cui_property_campaign_secondary_objective_state, _cui_property_type_long, k_cui_property_flag_read_only, &g_objective_state_enum_table },
        cui_object_component_get_property_element_count<
            c_start_menu_campaign_data_component,
            &c_start_menu_campaign_data_component::get_campaign_secondary_objective_count>,
        cui_get_array_property_element_by_return_value<
            c_start_menu_campaign_data_component,
            c_start_menu_campaign_data_component::t_objective_state_enum,
            &c_start_menu_campaign_data_component::get_campaign_secondary_objective_count,
            &c_start_menu_campaign_data_component::get_campaign_secondary_objective_state>,
        NULL,
    },
    {
        { k_cui_property_campaign_secondary_objective_text_id, _cui_property_type_string_id, k_cui_property_flag_read_only, NULL },
        cui_object_component_get_property_element_count<
            c_start_menu_campaign_data_component,
            &c_start_menu_campaign_data_component::get_campaign_secondary_objective_count>,
        cui_get_array_property_element_by_return_value<
            c_start_menu_campaign_data_component,
            c_cui_string_id,
            &c_start_menu_campaign_data_component::get_campaign_secondary_objective_count,
            &c_start_menu_campaign_data_component::get_campaign_secondary_objective_text_id>,
        NULL,
    },
    {
        { k_cui_property_is_paused, _cui_property_type_bool, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_campaign_data_component,
            bool,
            &c_start_menu_campaign_data_component::is_paused>,
        NULL,
    },
    {
        { k_cui_property_pause_state, _cui_property_type_string_id, k_cui_property_flag_read_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_start_menu_campaign_data_component,
            c_cui_string_id,
            &c_start_menu_campaign_data_component::get_pause_state>,
        NULL,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_start_menu_campaign_data_component>::g_instance(
    g_start_menu_campaign_data_component_properties,
    NUMBEROF(g_start_menu_campaign_data_component_properties));

s_cui_component_description const c_cui_class_component_description<c_start_menu_campaign_data_component>::g_instance =
{
    NULL,
    k_cui_component_type_start_menu_campaign_data,
    k_cui_component_category_data,
    &cui_component_create<c_start_menu_campaign_data_component>,
    &cui_component_clone<c_start_menu_campaign_data_component>,
    &cui_component_destroy,
};

/* ---------- public code */

void __tls_set_g_start_menu_campaign_objectives_allocator(void * address)
{
    g_start_menu_campaign_objectives = static_cast<s_current_objective_state *>(address);
}

c_start_menu_campaign_data_component::c_start_menu_campaign_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_start_menu_campaign_data_component>::get(),
        c_cui_class_property_table<c_start_menu_campaign_data_component>::get_instance()),
    m_campaign_map_id(NONE),
    m_campaign_primary_objective_string(),
    m_campaign_primary_objective_count(0),
    m_campaign_secondary_objective_string(),
    m_campaign_secondary_objective_count(0)
{
    ustrnzcpy(m_campaign_map_name, L"", NUMBEROF(m_campaign_map_name));
    ustrnzcpy(m_campaign_map_description, L"", NUMBEROF(m_campaign_map_description));
    update_once();
}

long c_start_menu_campaign_data_component::get_campaign_map_id(void) const
{
    return m_campaign_map_id;
}

wchar_t const * c_start_menu_campaign_data_component::get_campaign_map_name(void) const
{
    return m_campaign_map_name;
}

wchar_t const * c_start_menu_campaign_data_component::get_campaign_map_description(void) const
{
    return m_campaign_map_description;
}

c_start_menu_campaign_data_component::t_difficulty_level_enum c_start_menu_campaign_data_component::get_campaign_difficulty_level(void) const
{
    s_game_options const * game_options = game_options_valid() ? game_options_get() : NULL;
    return game_options != NULL ? game_options->campaign_difficulty : _campaign_difficulty_level_easy;
}

c_cui_string_id c_start_menu_campaign_data_component::get_campaign_difficulty_level_string(void) const
{
    long result = 0;

    switch (get_campaign_difficulty_level())
    {
    case _campaign_difficulty_level_easy:
        result = k_string_id_campaign_difficulty_level_easy;
        break;
    case _campaign_difficulty_level_normal:
        result = k_string_id_campaign_difficulty_level_normal;
        break;
    case _campaign_difficulty_level_hard:
        result = k_string_id_campaign_difficulty_level_hard;
        break;
    case _campaign_difficulty_level_impossible:
        result = k_string_id_campaign_difficulty_level_impossible;
        break;
    }

    return result;
}

c_start_menu_campaign_data_component::t_metagame_scoring_enum c_start_menu_campaign_data_component::get_campaign_metagame_scoring(void) const
{
    s_game_options const * game_options = game_options_valid() ? game_options_get() : NULL;
    return game_options != NULL ? game_options->metagame_scoring : _campaign_metagame_scoring_none;
}

c_cui_string_id c_start_menu_campaign_data_component::get_campaign_metagame_scoring_string(void) const
{
    long result = 0;

    switch (get_campaign_metagame_scoring())
    {
    case _campaign_metagame_scoring_none:
        result = k_string_id_campaign_metagame_scoring_off;
        break;
    case 2:
        result = k_string_id_campaign_metagame_scoring_on;
        break;
    case 1:
        result = k_string_id_campaign_metagame_scoring_on_group_scoring;
        break;
    }

    return result;
}

long c_start_menu_campaign_data_component::get_game_skull_count(void) const
{
    return get_game_skulls().count_set();
}

c_start_menu_campaign_data_component::t_game_skulls_flags c_start_menu_campaign_data_component::get_game_skulls(void) const
{
    t_game_skulls_flags active_skulls;
    if (game_in_progress())
    {
        active_skulls = game_get_active_skulls();
    }
    return active_skulls;
}

wchar_t const * c_start_menu_campaign_data_component::get_campaign_primary_objective_string(void) const
{
    return m_campaign_primary_objective_string.get_string();
}

long c_start_menu_campaign_data_component::get_campaign_primary_objective_count(void) const
{
    return m_campaign_primary_objective_count;
}

c_start_menu_campaign_data_component::t_objective_state_enum c_start_menu_campaign_data_component::get_campaign_primary_objective_state(long index) const
{
    return m_campaign_primary_objectives[index].state;
}

c_cui_string_id c_start_menu_campaign_data_component::get_campaign_primary_objective_text_id(long index) const
{
    return m_campaign_primary_objectives[index].text_id;
}

wchar_t const * c_start_menu_campaign_data_component::get_campaign_secondary_objective_string(void) const
{
    return m_campaign_secondary_objective_string.get_string();
}

long c_start_menu_campaign_data_component::get_campaign_secondary_objective_count(void) const
{
    return m_campaign_secondary_objective_count;
}

c_start_menu_campaign_data_component::t_objective_state_enum c_start_menu_campaign_data_component::get_campaign_secondary_objective_state(long index) const
{
    return m_campaign_secondary_objectives[index].state;
}

c_cui_string_id c_start_menu_campaign_data_component::get_campaign_secondary_objective_text_id(long index) const
{
    return m_campaign_secondary_objectives[index].text_id;
}

bool c_start_menu_campaign_data_component::is_paused(void) const
{
    return game_time_get_paused();
}

c_cui_string_id c_start_menu_campaign_data_component::get_pause_state(void) const
{
    return game_time_get_paused() ? k_string_id_pause : k_string_id_resume;
}

/* ---------- private code */

void c_start_menu_campaign_data_component::do_update(c_cui_update_context * context)
{
    c_cui_component::do_update(context);

    if (get_mode() == _cui_component_mode_running)
    {
        user_interface_build_primary_objectives_text(&m_campaign_primary_objective_string);
        user_interface_build_secondary_objectives_text(&m_campaign_secondary_objective_string);
        update_primary_objectives();
        update_secondary_objectives();
    }
}

void c_start_menu_campaign_data_component::update_once(void)
{
    s_game_options const * game_options = game_options_valid() ? game_options_get() : NULL;
    if (game_options != NULL)
    {
        m_campaign_map_id = game_options->map_id;

        s_level_datum level_datum;
        if (levels_try_and_get_campaign_map(game_options->map_id, &level_datum))
        {
            ustrnzcpy(m_campaign_map_name, level_datum.name, NUMBEROF(m_campaign_map_name));
            ustrnzcpy(m_campaign_map_description, level_datum.description, NUMBEROF(m_campaign_map_description));
        }
    }
}

void c_start_menu_campaign_data_component::update_primary_objectives(void)
{
    long objectives_tag_index = global_scenario_get()->objectives_reference.index;
    m_campaign_primary_objective_count = 0;

    if (objectives_tag_index != NONE)
    {
        for (long index = 0; index < t_objective_state_array::get_count(); index++)
        {
            e_objective_state state = user_interface_primary_objectives_get_state(index);
            if (state != _objective_state_unavailable)
            {
                m_campaign_primary_objectives[m_campaign_primary_objective_count].state = state;
                m_campaign_primary_objectives[m_campaign_primary_objective_count].text_id = primary_objectives_string_id_from_index(index);
                m_campaign_primary_objective_count++;
            }
        }
    }
    else
    {
        generate_event(_event_warning, "ui: failed to locate campaign objectives string list");
    }
}

void c_start_menu_campaign_data_component::update_secondary_objectives(void)
{
    long objectives_tag_index = global_scenario_get()->objectives_reference.index;
    m_campaign_secondary_objective_count = 0;

    if (objectives_tag_index != NONE)
    {
        for (long index = 0; index < t_objective_state_array::get_count(); index++)
        {
            e_objective_state state = user_interface_secondary_objectives_get_state(index);
            if (state != _objective_state_unavailable)
            {
                m_campaign_primary_objectives[m_campaign_secondary_objective_count].state = state;
                m_campaign_primary_objectives[m_campaign_secondary_objective_count].text_id = secondary_objectives_string_id_from_index(index);
                m_campaign_secondary_objective_count++;
            }
        }
    }
    else
    {
        generate_event(_event_warning, "ui: failed to locate secondary campaign objectives string list");
    }
}
