/* ---------- headers */

#include <string.h>

#include "omaha\interface\components\pgcr_multi_player_weapon_list_data_component.h"

#include "foundation\baselib\algorithms\qsort.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_engine_traits.h"
#include "omaha\game\game_results.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_identifier_property.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\pgcr_multi_player_weapon_list_data_component.cpp"

/* ---------- constants */

enum
{
    k_pgcr_multi_player_weapon_list_data_component_type_name = 0x001000E9,
    k_pgcr_multi_player_weapon_list_data_component_category = 9,
    k_property_player_identifier = 0x000E04B4,
    k_property_item_count = 0x000E032F,
    k_property_weapon_type = 0x000E06B2,
    k_property_weapon_name = 0x000E06B1,
    k_property_weapon_kills = 0x000E06B0,
    k_property_weapon_image_index = 0x000E06AF,
};

/* ---------- prototypes */

static c_game_results const * get_game_results(void);
static s_game_results_player_statistics const * get_player_statistics(c_game_results const * game_results, long player_index);
static short player_index_from_identifier(c_game_results const * game_results, s_player_identifier const * identifier);

/* ---------- globals */

static s_cui_object_property_table_entry g_pgcr_multi_player_weapon_list_data_component_properties[] =
{
    {
        { k_property_player_identifier, _cui_property_type_player_identifier, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_pgcr_multi_player_weapon_list_data_component, s_player_identifier, &c_pgcr_multi_player_weapon_list_data_component::get_player_identifier>,
        cui_set_scalar_property_by_const_reference<c_pgcr_multi_player_weapon_list_data_component, s_player_identifier, &c_pgcr_multi_player_weapon_list_data_component::set_player_identifier>,
    },
    {
        { k_property_item_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_pgcr_multi_player_weapon_list_data_component, long, &c_pgcr_multi_player_weapon_list_data_component::get_item_count>,
        NULL,
    },
    {
        { k_property_weapon_type, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_weapon_list_data_component, &c_pgcr_multi_player_weapon_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_weapon_list_data_component, c_pgcr_multi_player_weapon_list_data_component::t_weapon_type, &c_pgcr_multi_player_weapon_list_data_component::get_item_count, &c_pgcr_multi_player_weapon_list_data_component::get_weapon_type>,
        NULL,
    },
    {
        { k_property_weapon_name, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_weapon_list_data_component, &c_pgcr_multi_player_weapon_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_weapon_list_data_component, wchar_t const *, &c_pgcr_multi_player_weapon_list_data_component::get_item_count, &c_pgcr_multi_player_weapon_list_data_component::get_weapon_name>,
        NULL,
    },
    {
        { k_property_weapon_kills, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_weapon_list_data_component, &c_pgcr_multi_player_weapon_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_weapon_list_data_component, long, &c_pgcr_multi_player_weapon_list_data_component::get_item_count, &c_pgcr_multi_player_weapon_list_data_component::get_weapon_kills>,
        NULL,
    },
    {
        { k_property_weapon_image_index, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_player_weapon_list_data_component, &c_pgcr_multi_player_weapon_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_player_weapon_list_data_component, long, &c_pgcr_multi_player_weapon_list_data_component::get_item_count, &c_pgcr_multi_player_weapon_list_data_component::get_weapon_image_index>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_pgcr_multi_player_weapon_list_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_object_component>::get()),
    k_pgcr_multi_player_weapon_list_data_component_type_name,
    k_pgcr_multi_player_weapon_list_data_component_category,
    cui_component_create<c_pgcr_multi_player_weapon_list_data_component>,
    cui_component_clone<c_pgcr_multi_player_weapon_list_data_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_pgcr_multi_player_weapon_list_data_component>::g_instance(
    g_pgcr_multi_player_weapon_list_data_component_properties,
    sizeof(g_pgcr_multi_player_weapon_list_data_component_properties) / sizeof(g_pgcr_multi_player_weapon_list_data_component_properties[0]));

/* ---------- public code */

c_pgcr_multi_player_weapon_list_data_component::c_pgcr_multi_player_weapon_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_pgcr_multi_player_weapon_list_data_component>::get(),
        c_cui_class_property_table<c_pgcr_multi_player_weapon_list_data_component>::get_instance()),
    m_item_count(0)
{
    memset(&m_items, 0, sizeof(m_items));
}

c_pgcr_multi_player_weapon_list_data_component::c_pgcr_multi_player_weapon_list_data_component(c_pgcr_multi_player_weapon_list_data_component const & other) :
    c_cui_object_component(other),
    m_items(other.m_items),
    m_weapon_names(other.m_weapon_names),
    m_item_count(other.m_item_count),
    m_player_identifier(other.m_player_identifier)
{
}

s_player_identifier c_pgcr_multi_player_weapon_list_data_component::get_player_identifier(void) const
{
    return m_player_identifier;
}

void c_pgcr_multi_player_weapon_list_data_component::set_player_identifier(s_player_identifier const & identifier)
{
    memcpy(&m_player_identifier, &identifier, sizeof(m_player_identifier));
}

c_pgcr_multi_player_weapon_list_data_component::t_weapon_type c_pgcr_multi_player_weapon_list_data_component::get_weapon_type(long item_index) const
{
    t_weapon_type weapon_type;
    if (VALID_INDEX(item_index, m_item_count))
    {
        weapon_type = m_items[item_index];
    }
    else
    {
        weapon_type = _damage_reporting_type_unknown;
    }
    return weapon_type;
}

wchar_t const * c_pgcr_multi_player_weapon_list_data_component::get_weapon_name(long item_index) const
{
    if (!VALID_INDEX(item_index, m_item_count))
    {
        return NULL;
    }
    return m_weapon_names[item_index].get_string();
}

long c_pgcr_multi_player_weapon_list_data_component::get_weapon_kills(long item_index) const
{
    if (!VALID_INDEX(item_index, m_item_count))
    {
        return NONE;
    }
    c_game_results const * game_results = user_interface_networking_get_final_game_results();
    short player_index = player_index_from_identifier(game_results, &m_player_identifier);
    if (player_index != NONE)
    {
        s_game_results_player_statistics const * player_statistics = get_player_statistics(game_results, player_index);
        s_game_results_damage_statistic const * weapon_statistics =
            &reinterpret_cast<s_game_results_damage_statistic const *>(&player_statistics->statistics[356])[m_items[item_index]];
        return weapon_statistics->stats[1].value;
    }
    return NONE;
}

long c_pgcr_multi_player_weapon_list_data_component::get_weapon_image_index(long item_index) const
{
    if (!VALID_INDEX(item_index, m_item_count))
    {
        return NONE;
    }
    return m_items[item_index];
}

/* ---------- protected code */

void c_pgcr_multi_player_weapon_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items(update_context);
    }
}

/* ---------- private code */

void c_pgcr_multi_player_weapon_list_data_component::clear_items(void)
{
    m_item_count = 0;
}

static c_game_results const * get_game_results(void)
{
    return user_interface_networking_get_final_game_results();
}

static s_game_results_player_statistics const * get_player_statistics(c_game_results const * game_results, long player_index)
{
    s_game_results_player_statistics const * player_statistics = &game_results->player_statistics[player_index];
    assert_tag_debug_untracked_jul_11_2011(134, VALID_INDEX(player_index, k_maximum_players));
    assert_tag_debug_untracked_jul_11_2011(135, game_results->players[player_index].exists);
    return player_statistics;
}

static short player_index_from_identifier(c_game_results const * game_results, s_player_identifier const * identifier)
{
    short player_index = NONE;
    for (short index = 0; index < k_maximum_players; index++)
    {
        s_game_results_player_data const * player_data = &game_results->players[index];
        if (player_data->exists && reinterpret_cast<s_player_identifier const *>(player_data->identifier)->is_equal(identifier))
        {
            player_index = index;
            break;
        }
    }
    return player_index;
}

void c_pgcr_multi_player_weapon_list_data_component::add_item(e_damage_reporting_type weapon_type)
{
    if (VALID_INDEX(m_item_count, m_items.get_count()))
    {
        m_items[m_item_count] = weapon_type;
        m_item_count = m_item_count + 1;
    }
}

bool pgcr_multi_player_weapon_compare(long a, long b, void * context)
{
    e_damage_reporting_type weapon_a = static_cast<e_damage_reporting_type>(a);
    e_damage_reporting_type weapon_type_b = static_cast<e_damage_reporting_type>(b);
    s_game_results_player_statistics const * player_statistics = static_cast<s_game_results_player_statistics const *>(context);
    short kills_a = reinterpret_cast<s_game_results_damage_statistic const *>(&player_statistics->statistics[356])[weapon_a].stats[1].value;
    short kills_right = reinterpret_cast<s_game_results_damage_statistic const *>(&player_statistics->statistics[356])[weapon_type_b].stats[1].value;

    if (kills_a > kills_right)
        return false;
    else if (kills_a < kills_right)
        return true;
    else if (weapon_a > weapon_type_b)
        return false;
    else
        return true;
}

void c_pgcr_multi_player_weapon_list_data_component::update_items(c_cui_update_context * update_context)
{
    c_game_results const * game_results = get_game_results();
    clear_items();
    if (game_results != NULL)
    {
        short player_index = player_index_from_identifier(game_results, &m_player_identifier);
        if (player_index != NONE)
        {
            s_game_results_player_statistics const * player_statistics = get_player_statistics(game_results, player_index);
            for (short weapon_index = 0; weapon_index < k_damage_reporting_type_count; weapon_index++)
            {
                add_item(static_cast<e_damage_reporting_type>(weapon_index));
            }
            if (m_item_count > 0)
            {
                qsort_4byte(&m_items[0], m_item_count,
                    reinterpret_cast<bool (*)(long, long, void const *)>(pgcr_multi_player_weapon_compare), player_statistics);
            }
            s_user_interface_shared_globals const * ui_shared_globals = user_interface_shared_tag_globals_try_and_get();
            for (short item_index = 0; item_index < m_item_count; item_index++)
            {
                s_game_results_damage_statistic const * damage_statistics =
                    &reinterpret_cast<s_game_results_damage_statistic const *>(&player_statistics->statistics[356])[m_items[item_index]];
                short kill_count = damage_statistics->stats[1].value;
                if (kill_count <= 0)
                {
                    m_item_count = item_index;
                    break;
                }
                else if (ui_shared_globals && ui_shared_globals->weapon_string_list.index != NONE)
                {
                    // Retail constructs a temporary string here, then localizes directly into the list.
                    c_static_wchar_string<1024> weapon_name;
                    string_list_get_interface_string(ui_shared_globals->weapon_string_list.index,
                        g_damage_reporting_type_string_list[m_items[item_index]], &m_weapon_names[item_index], NULL);
                }
            }
        }
    }
}
