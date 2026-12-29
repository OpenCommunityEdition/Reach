/* ---------- headers */

#include "interfacelib\pgcr_multi_player_medal_list_data_component.h"

#include <stdlib.h>
#include <string.h>

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_results.h"
#include "omaha\game\player_rewards\internal\player_reward_persistence.h"
#include "omaha\game\player_rewards\player_commendation_definitions.h"
#include "omaha\game\player_rewards\player_medals.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_identifier_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_pgcr_multi_player_medal_list_data_component_type_name = 0x001000E8,
    k_pgcr_multi_player_medal_list_data_component_category = 9,

    k_property_player_identifier = 0x000E04B4,
    k_property_medal_count = 0x000E042A,
    k_property_medal_type = 0x000E0431,
    k_property_medal_is_commendation = 0x000E042D,
    k_property_medal_is_medal = 0x000E042E,
    k_property_medal_name = 0x000E042F,
    k_property_medal_description = 0x000E042B,
    k_property_medal_awarded_count = 0x000E0426,
    k_property_medal_commendation_level = 0x000E0428,
    k_property_medal_commendation_medal_sprite_index = 0x000E0429,
    k_property_medal_commendation_game_type_sprite_index = 0x000E0427,
};

/* ---------- definitions */

/* ---------- prototypes */

static c_game_results const * get_game_results(void);
static short player_index_from_identifier(c_game_results const * game_results, s_player_identifier const * identifier);

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_pgcr_award_type_enum_entries[] =
{
    { c_pgcr_campaign_data_component::_pgcr_award_type_commendation, -1 },
    { c_pgcr_campaign_data_component::_pgcr_award_type_medal, -1 },
};

static c_cui_long_property_enum_table g_pgcr_award_type_enum_table(
    g_pgcr_award_type_enum_entries,
    sizeof(g_pgcr_award_type_enum_entries) / sizeof(g_pgcr_award_type_enum_entries[0]));

static s_cui_object_property_table_entry g_pgcr_multi_player_medal_list_data_component_properties[] =
{
    {
        { k_property_player_identifier, _cui_property_type_player_identifier, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_pgcr_multi_player_medal_list_data_component, s_player_identifier, &c_pgcr_multi_player_medal_list_data_component::get_player_identifier>,
        cui_set_scalar_property_by_const_reference<c_pgcr_multi_player_medal_list_data_component, s_player_identifier, &c_pgcr_multi_player_medal_list_data_component::set_player_identifier>,
    },
    {
        { k_property_medal_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_pgcr_multi_player_medal_list_data_component, long, &c_pgcr_multi_player_medal_list_data_component::get_medal_count>,
        NULL,
    },
    {
        { k_property_medal_type, _cui_property_type_long, 2, &g_pgcr_award_type_enum_table },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_medal_list_data_component, &c_pgcr_multi_player_medal_list_data_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_medal_list_data_component, c_pgcr_campaign_data_component::t_award_type_enum, &c_pgcr_multi_player_medal_list_data_component::get_medal_count, &c_pgcr_multi_player_medal_list_data_component::get_medal_type>,
        NULL,
    },
    {
        { k_property_medal_is_commendation, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_medal_list_data_component, &c_pgcr_multi_player_medal_list_data_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_medal_list_data_component, bool, &c_pgcr_multi_player_medal_list_data_component::get_medal_count, &c_pgcr_multi_player_medal_list_data_component::get_medal_is_commendation>,
        NULL,
    },
    {
        { k_property_medal_is_medal, _cui_property_type_bool, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_medal_list_data_component, &c_pgcr_multi_player_medal_list_data_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_medal_list_data_component, bool, &c_pgcr_multi_player_medal_list_data_component::get_medal_count, &c_pgcr_multi_player_medal_list_data_component::get_medal_is_medal>,
        NULL,
    },
    {
        { k_property_medal_name, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_medal_list_data_component, &c_pgcr_multi_player_medal_list_data_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_medal_list_data_component, c_cui_string_id, &c_pgcr_multi_player_medal_list_data_component::get_medal_count, &c_pgcr_multi_player_medal_list_data_component::get_medal_name>,
        NULL,
    },
    {
        { k_property_medal_description, _cui_property_type_string_id, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_medal_list_data_component, &c_pgcr_multi_player_medal_list_data_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_medal_list_data_component, c_cui_string_id, &c_pgcr_multi_player_medal_list_data_component::get_medal_count, &c_pgcr_multi_player_medal_list_data_component::get_medal_description>,
        NULL,
    },
    {
        { k_property_medal_awarded_count, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_medal_list_data_component, &c_pgcr_multi_player_medal_list_data_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_medal_list_data_component, long, &c_pgcr_multi_player_medal_list_data_component::get_medal_count, &c_pgcr_multi_player_medal_list_data_component::get_medal_awarded_count>,
        NULL,
    },
    {
        { k_property_medal_commendation_level, _cui_property_type_long, 2, &g_commendation_progression_level_enum_table },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_medal_list_data_component, &c_pgcr_multi_player_medal_list_data_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_medal_list_data_component, c_pgcr_multi_player_medal_list_data_component::t_commendation_level_enum, &c_pgcr_multi_player_medal_list_data_component::get_medal_count, &c_pgcr_multi_player_medal_list_data_component::get_medal_commendation_level>,
        NULL,
    },
    {
        { k_property_medal_commendation_medal_sprite_index, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_medal_list_data_component, &c_pgcr_multi_player_medal_list_data_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_medal_list_data_component, short, &c_pgcr_multi_player_medal_list_data_component::get_medal_count, &c_pgcr_multi_player_medal_list_data_component::get_medal_commendation_medal_sprite_index>,
        NULL,
    },
    {
        { k_property_medal_commendation_game_type_sprite_index, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_medal_list_data_component, &c_pgcr_multi_player_medal_list_data_component::get_medal_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_medal_list_data_component, short, &c_pgcr_multi_player_medal_list_data_component::get_medal_count, &c_pgcr_multi_player_medal_list_data_component::get_medal_commendation_game_type_sprite_index>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_pgcr_multi_player_medal_list_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_mixed_grid_list_data_base>::get()),
    k_pgcr_multi_player_medal_list_data_component_type_name,
    k_pgcr_multi_player_medal_list_data_component_category,
    cui_component_create<c_pgcr_multi_player_medal_list_data_component>,
    cui_component_clone<c_pgcr_multi_player_medal_list_data_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_pgcr_multi_player_medal_list_data_component>::g_instance(
    g_pgcr_multi_player_medal_list_data_component_properties,
    sizeof(g_pgcr_multi_player_medal_list_data_component_properties) / sizeof(g_pgcr_multi_player_medal_list_data_component_properties[0]));

/* ---------- public code */

c_pgcr_multi_player_medal_list_data_component::c_pgcr_multi_player_medal_list_data_component(void) :
    c_mixed_grid_list_data_base(
        c_cui_class_component_description<c_pgcr_multi_player_medal_list_data_component>::get(),
        c_cui_class_property_table<c_pgcr_multi_player_medal_list_data_component>::get_instance()),
    m_medal_count(0)
{
    memset(&m_medals, 0, sizeof(m_medals));
    memset(&m_player_identifier, 0, sizeof(m_player_identifier));
}

c_pgcr_multi_player_medal_list_data_component::c_pgcr_multi_player_medal_list_data_component(c_pgcr_multi_player_medal_list_data_component const & other) :
    c_mixed_grid_list_data_base(other),
    m_medals(other.m_medals),
    m_names(other.m_names),
    m_descriptions(other.m_descriptions),
    m_medal_count(other.m_medal_count),
    m_player_identifier(other.m_player_identifier)
{
}

long c_pgcr_multi_player_medal_list_data_component::get_element_width_units(long element_index) const
{
    return get_medal_is_commendation(element_index) ? 2 : 1;
}

long c_pgcr_multi_player_medal_list_data_component::get_element_selectable(long element_index) const
{
    return 1;
}

s_player_identifier c_pgcr_multi_player_medal_list_data_component::get_player_identifier(void) const
{
    return m_player_identifier;
}

void c_pgcr_multi_player_medal_list_data_component::set_player_identifier(s_player_identifier const & player_identifier)
{
    memcpy(&m_player_identifier, &player_identifier, sizeof(s_player_identifier));
}

c_pgcr_campaign_data_component::t_award_type_enum c_pgcr_multi_player_medal_list_data_component::get_medal_type(long index) const
{
    if (index < 0 || index >= m_medal_count)
    {
        return c_pgcr_campaign_data_component::t_award_type_enum(c_pgcr_campaign_data_component::_pgcr_award_type_medal);
    }
    return c_pgcr_campaign_data_component::t_award_type_enum(m_medals[index].type);
}

bool c_pgcr_multi_player_medal_list_data_component::get_medal_is_commendation(long index) const
{
    return get_medal_type(index) == c_pgcr_campaign_data_component::_pgcr_award_type_commendation;
}

bool c_pgcr_multi_player_medal_list_data_component::get_medal_is_medal(long index) const
{
    return get_medal_type(index) == c_pgcr_campaign_data_component::_pgcr_award_type_medal;
}

c_cui_string_id c_pgcr_multi_player_medal_list_data_component::get_medal_name(long index) const
{
    if (index < 0 || index >= m_medal_count)
    {
        return c_cui_string_id(0);
    }
    return c_cui_string_id(m_medals[index].name);
}

c_cui_string_id c_pgcr_multi_player_medal_list_data_component::get_medal_description(long index) const
{
    if (index < 0 || index >= m_medal_count)
    {
        return c_cui_string_id(0);
    }
    return c_cui_string_id(m_medals[index].description);
}

long c_pgcr_multi_player_medal_list_data_component::get_medal_awarded_count(long index) const
{
    if (index < 0 || index >= m_medal_count)
    {
        return -1;
    }
    return m_medals[index].awarded_count;
}

c_pgcr_multi_player_medal_list_data_component::t_commendation_level_enum c_pgcr_multi_player_medal_list_data_component::get_medal_commendation_level(long index) const
{
    if (index < 0 || index >= m_medal_count)
    {
        return t_commendation_level_enum(k_commendation_progression_level_none);
    }
    return t_commendation_level_enum(m_medals[index].commendation_level);
}

short c_pgcr_multi_player_medal_list_data_component::get_medal_commendation_medal_sprite_index(long index) const
{
    if (index < 0 || index >= m_medal_count)
    {
        return 0;
    }
    return m_medals[index].commendation_medal_sprite_index;
}

short c_pgcr_multi_player_medal_list_data_component::get_medal_commendation_game_type_sprite_index(long index) const
{
    if (index < 0 || index >= m_medal_count)
    {
        return 0;
    }
    return m_medals[index].commendation_game_type_sprite_index;
}

/* ---------- private code */

void c_pgcr_multi_player_medal_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items(update_context);
    }
}

void c_pgcr_multi_player_medal_list_data_component::update_items(c_cui_update_context * update_context)
{
    c_game_results const * game_results = get_game_results();
    clear_items();
    if (game_results != NULL)
    {
        short player_index = player_index_from_identifier(game_results, &m_player_identifier);
        if (player_index != NONE)
        {
            add_player_commendations(player_index, game_results);
            add_player_medals(player_index, game_results);
        }
    }
}

void c_pgcr_multi_player_medal_list_data_component::clear_items(void)
{
    m_medal_count = 0;
}

static c_game_results const * get_game_results(void)
{
    return user_interface_networking_get_final_game_results();
}

static short player_index_from_identifier(c_game_results const * game_results, s_player_identifier const * identifier)
{
    short result = NONE;
    for (short i = 0; i < k_maximum_players; i++)
    {
        s_game_results_player_data const * player_data = &game_results->players[i];
        if (player_data->exists && reinterpret_cast<s_player_identifier const *>(player_data->m_pad_001 + 6)->is_equal(identifier))
        {
            result = i;
            break;
        }
    }
    return result;
}

void c_pgcr_multi_player_medal_list_data_component::add_player_commendations(long player_index, c_game_results const * game_results)
{
    s_user_interface_session_player_index session_player_index;
    s_game_results_player_data const * player_data = &game_results->players[player_index];
    if (user_interface_interactive_session_get_player_index(reinterpret_cast<s_player_identifier const *>(player_data->m_pad_001 + 6), &session_player_index)
        && user_interface_interactive_session_is_local_player(&session_player_index))
    {
        long count;
        s_game_results_player_statistics const * stat_data = &game_results->player_statistics[player_index];
        long begin_index = m_medal_count;
        e_controller_index controller_index = user_interface_interactive_session_get_controller_index(&session_player_index);
        s_commendation_definition const * commendation_def;
        for (long statistic_index = 14; statistic_index <= 141; statistic_index++)
        {
            long commendation_index;
            count = (stat_data->statistics + 19)[statistic_index].value;
            if (count > 0 && m_medal_count >= 0 && m_medal_count < m_medals.get_count())
            {
                s_commendation_globals_definition const * globals = commendation_globals_try_and_get();
                commendation_index = statistic_index - 14;
                if (globals != NULL && commendation_index >= 0 && commendation_index < globals->commendations.count)
                {
                    commendation_def = static_cast<s_commendation_definition const *>(tag_block_get_element_with_size(&globals->commendations, commendation_index, sizeof(s_commendation_definition)));
                    if (commendation_def != NULL)
                    {
                        long current_progress = reward_persistence_commendation_get_progress(controller_index, commendation_index);
                        long previous_progress = current_progress - count;
                        e_commendation_progression_level new_level = commendation_definition_get_progress_level(commendation_def, current_progress);
                        e_commendation_progression_level previous_level = commendation_definition_get_progress_level(commendation_def, previous_progress);
                        if (previous_level < new_level)
                        {
                            m_medals[m_medal_count].type = c_pgcr_campaign_data_component::_pgcr_award_type_commendation;
                            m_medals[m_medal_count].name = commendation_def->name;
                            m_medals[m_medal_count].description = commendation_def->description_text;
                            m_medals[m_medal_count].awarded_count = current_progress;
                            m_medals[m_medal_count].commendation_level = new_level;
                            m_medals[m_medal_count].commendation_medal_sprite_index = commendation_def->medal_sprite_index;
                            m_medals[m_medal_count].commendation_game_type_sprite_index = commendation_def->game_type_sprite_index;
                            m_medal_count++;
                        }
                    }
                }
            }
        }

        long total_added = m_medal_count - begin_index;
        if (total_added > 0)
        {
            qsort(&m_medals[begin_index], total_added, sizeof(c_pgcr_campaign_data_component::s_pgcr_player_commendation_or_medal), commendation_compare);
        }
    }
}

void c_pgcr_multi_player_medal_list_data_component::add_player_medals(long player_index, c_game_results const * game_results)
{
    long medals_added;
    s_game_results_player_statistics const * player_statistics;
    long first_index;
    long awarded_count;
    player_statistics = &game_results->player_statistics[player_index];
    first_index = m_medal_count;
    for (short i = 0; i < 128; i++)
    {
        awarded_count = (player_statistics->statistics + 161)[i].value;
        if (awarded_count > 0 && m_medal_count >= 0 && m_medal_count < m_medals.get_count())
        {
            s_game_medal_definition const * medal_def = game_medal_definition_get(i);
            m_medals[m_medal_count].type = c_pgcr_campaign_data_component::_pgcr_award_type_medal;
            m_medals[m_medal_count].name = medal_def->name;
            m_medals[m_medal_count].description = medal_def->description;
            m_medals[m_medal_count].awarded_count = awarded_count;
            m_medals[m_medal_count].commendation_medal_sprite_index = static_cast<unsigned char>(medal_def->sequence_index);
            m_medal_count++;
        }
    }
    medals_added = m_medal_count - first_index;
    if (medals_added > 0)
    {
        qsort(&m_medals[first_index], medals_added, sizeof(c_pgcr_campaign_data_component::s_pgcr_player_commendation_or_medal), medal_compare);
    }
}
