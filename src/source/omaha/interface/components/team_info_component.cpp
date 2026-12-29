/* ---------- headers */

#include "omaha\interface\components\team_info_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_team.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_control.h"
#include "omaha\game\players.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\units\units.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\team_info_component.cpp"

/* ---------- constants */

enum
{
    k_team_info_component_type_name = 0x0010015F,
    k_team_info_component_category = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_team_info_component_properties[] =
{
    {
        { 0x000E0620, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_team_info_component,
            long,
            &c_team_info_component::get_team_count>,
        0
    },
    {
        { 0x000E0626, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_team_info_component,
            long,
            &c_team_info_component::get_team_rank>,
        cui_set_scalar_property_by_value<
            c_team_info_component,
            long,
            &c_team_info_component::set_team_rank>
    },
    {
        { 0x000E0622, _cui_property_type_long, 3, &g_team_index_multiplayer_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_team_info_component,
            c_team_info_component::t_multiplayer_team_enum,
            &c_team_info_component::get_team_index>,
        cui_set_scalar_property_by_value<
            c_team_info_component,
            c_team_info_component::t_multiplayer_team_enum,
            &c_team_info_component::set_team_index>
    },
};

s_cui_component_description const c_cui_class_component_description<c_team_info_component>::g_instance =
{
    0,
    k_team_info_component_type_name,
    k_team_info_component_category,
    &cui_component_create<c_team_info_component>,
    &cui_component_clone<c_team_info_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_team_info_component>::g_instance(
    g_team_info_component_properties,
    sizeof(g_team_info_component_properties) / sizeof(g_team_info_component_properties[0]));

/* ---------- public code */

c_team_info_component::c_team_info_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_team_info_component>::get(),
        c_cui_class_property_table<c_team_info_component>::get_instance()),
    m_team_count(-1),
    m_team_rank(-1),
    m_lookup_mode(_lookup_mode_rank)
{
    m_team_index = _multiplayer_team_none;
}

c_team_info_component::c_team_info_component(c_team_info_component const & other) :
    c_cui_object_component(other),
    m_team_count(other.m_team_count),
    m_team_rank(other.m_team_rank),
    m_team_index(other.m_team_index),
    m_lookup_mode(other.m_lookup_mode)
{
}

long c_team_info_component::get_team_count(void) const
{
    return m_team_count;
}

long c_team_info_component::get_team_rank(void) const
{
    return m_team_rank;
}

void c_team_info_component::set_team_rank(long team_rank)
{
    m_team_rank = team_rank;
    m_lookup_mode = _lookup_mode_rank;
}

c_team_info_component::t_multiplayer_team_enum c_team_info_component::get_team_index(void) const
{
    return m_team_index;
}

void c_team_info_component::set_team_index(t_multiplayer_team_enum team_index)
{
    m_team_index = team_index;
    m_lookup_mode = _lookup_mode_team_index;
}

/* ---------- private code */

void c_team_info_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_teams(update_context);
    }
}

void c_team_info_component::update_teams(c_cui_update_context * update_context)
{
    if (game_in_progress() && game_is_multiplayer() && game_engine_has_teams())
    {
        unsigned long active_team_mask = 0;
        {
            c_data_iterator<player_datum> player_iterator;
            player_iterator.begin(player_data);
            while (player_iterator.next())
            {
                player_datum const * player = player_iterator.get_datum();
                s_player_configuration const * configuration = &player->current_configuration;
                if (configuration->host.team_index != _multiplayer_team_none)
                {
                    SET_FLAG(active_team_mask, configuration->host.team_index, true);
                }
            }
        }

        s_static_array<e_multiplayer_team, k_multiplayer_team_count> sorted_teams;
        m_team_count = 0;
        for (e_multiplayer_team team = _multiplayer_team_red; team < k_multiplayer_team_count; team++)
        {
            if (game_engine_is_team_ever_active(team) || TEST_BIT(active_team_mask, team))
            {
                sorted_teams[m_team_count] = team;
                m_team_count++;
            }
        }

        sorted_teams.sort(&c_team_info_component::team_order_sort, 0);

        if (m_lookup_mode == _lookup_mode_team_index)
        {
            m_team_rank = -1;
            for (long rank_index = 0; rank_index < m_team_count; rank_index++)
            {
                if (sorted_teams[rank_index] == m_team_index)
                {
                    m_team_rank = rank_index;
                    break;
                }
            }
        }

        if (m_lookup_mode == _lookup_mode_rank)
        {
            m_team_index = _multiplayer_team_none;
            if (m_team_rank >= 0 && m_team_rank < m_team_count)
            {
                m_team_index = sorted_teams[m_team_rank];
            }
        }
    }
    else
    {
        m_team_count = -1;
    }
}

bool c_team_info_component::team_order_sort(void const * a, void const * b, void const * context)
{
    assert_tag_debug_untracked_jul_11_2011(194, a != NULL && b != NULL);
    long comparison = 0;
    e_multiplayer_team max_val = *static_cast<e_multiplayer_team const *>(a);
    e_multiplayer_team primary = *static_cast<e_multiplayer_team const *>(b);
    bool level = game_engine_has_teams();
    bool current = level && VALID_INDEX(max_val, k_multiplayer_team_count) ? true : false;
    bool finish = level && VALID_INDEX(primary, k_multiplayer_team_count) ? true : false;
    if (current && finish)
    {
        comparison = game_engine_compare_teams(max_val, primary, true);
    }
    if (comparison == 0)
    {
        comparison = max_val - primary;
    }
    return comparison > 0;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
