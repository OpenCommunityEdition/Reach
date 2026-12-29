/* ---------- headers */

#include "omaha\interface\components\pgcr_campaign_player_list_data_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\campaign_metagame.h"
#include "omaha\game\player_control.h"
#include "omaha\game\players.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_player_identifier_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\units\units.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\pgcr_campaign_player_list_data_component.cpp"

/* ---------- constants */

enum
{
    k_pgcr_campaign_player_list_data_component_type_name = 0x001000E5,
    k_pgcr_campaign_player_list_data_component_category = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

static s_campaign_metagame_runtime_globals const * get_metagame(void);
static s_metagame_state const * get_metagame_state(s_campaign_metagame_runtime_globals const * metagame, long player_index);
static s_metagame_state const * get_metagame_state(long player_index);
static s_campaign_metagame_runtime_globals_secondary const * get_metagame_secondary(void);
static s_metagame_state_secondary const * get_metagame_state_secondary(s_campaign_metagame_runtime_globals_secondary const * metagame_secondary, long player_index);
static s_metagame_state_secondary const * get_metagame_state_secondary(long player_index);
static long player_identifier_to_player_index(s_player_identifier const * player_identifier);

/* ---------- globals */

static s_cui_object_property_table_entry g_pgcr_campaign_player_list_data_component_properties[] =
{
    {
        { 0x000E032F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        0
    },
    {
        { 0x000E049D, _cui_property_type_player_configuration_ptr, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            s_player_configuration const *,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_player_configuration>,
        0
    },
    {
        { 0x000E04B4, _cui_property_type_player_identifier, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<
            c_pgcr_campaign_player_list_data_component,
            s_player_identifier,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_player_identifier>,
        0
    },
    {
        { 0x000E008E, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_score>,
        0
    },
    {
        { 0x000E006D, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_deaths>,
        0
    },
    {
        { 0x000E0069, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_betrayals>,
        0
    },
    {
        { 0x000E0076, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_friendlyfire>,
        0
    },
    {
        { 0x000E007E, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_kills>,
        0
    },
    {
        { 0x000E007B, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_infantry>,
        0
    },
    {
        { 0x000E007F, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_leader>,
        0
    },
    {
        { 0x000E0079, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_hero>,
        0
    },
    {
        { 0x000E0095, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_specialist>,
        0
    },
    {
        { 0x000E0080, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_light>,
        0
    },
    {
        { 0x000E0096, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_standard>,
        0
    },
    {
        { 0x000E0078, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_heavy>,
        0
    },
    {
        { 0x000E0077, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_giant>,
        0
    },
    {
        { 0x000E0084, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_medals>,
        0
    },
    {
        { 0x000E0098, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_style>,
        0
    },
    {
        { 0x000E007D, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_kill_percent>,
        0
    },
    {
        { 0x000E0088, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_campaign_player_list_data_component,
            &c_pgcr_campaign_player_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_campaign_player_list_data_component,
            long,
            &c_pgcr_campaign_player_list_data_component::get_item_count,
            &c_pgcr_campaign_player_list_data_component::get_campaign_points>,
        0
    },
};

s_cui_component_description const c_cui_class_component_description<c_pgcr_campaign_player_list_data_component>::g_instance =
{
    0,
    k_pgcr_campaign_player_list_data_component_type_name,
    k_pgcr_campaign_player_list_data_component_category,
    &cui_component_create<c_pgcr_campaign_player_list_data_component>,
    &cui_component_clone<c_pgcr_campaign_player_list_data_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_pgcr_campaign_player_list_data_component>::g_instance(
    g_pgcr_campaign_player_list_data_component_properties,
    NUMBEROF(g_pgcr_campaign_player_list_data_component_properties));

/* ---------- public code */

c_pgcr_campaign_player_list_data_component::c_pgcr_campaign_player_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_pgcr_campaign_player_list_data_component>::get(),
        c_cui_class_property_table<c_pgcr_campaign_player_list_data_component>::get_instance()),
    m_item_count(0)
{
    memset(&m_player_indices, 0, sizeof(m_player_indices));
}

long c_pgcr_campaign_player_list_data_component::get_item_count(void) const
{
    return m_item_count;
}

s_player_configuration const * c_pgcr_campaign_player_list_data_component::get_player_configuration(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return 0;
    }
    s_player_identifier const * player_identifier = reinterpret_cast<s_player_identifier const *>(get_metagame_state(m_player_indices[item_index])->player_identifier);
    long player_index = player_identifier_to_player_index(player_identifier);
    if (player_index != NONE)
    {
        player_datum * player = player_get(player_index);
        return &player->current_configuration;
    }
    return 0;
}

bool c_pgcr_campaign_player_list_data_component::get_player_identifier(long item_index, s_player_identifier * out_identifier) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return false;
    }
    s_player_identifier const * player_identifier = reinterpret_cast<s_player_identifier const *>(get_metagame_state(m_player_indices[item_index])->player_identifier);
    long player_index = player_identifier_to_player_index(player_identifier);
    if (player_index != NONE)
    {
        player_datum * player = player_get(player_index);
        memcpy(out_identifier, &player->player_identifier, sizeof(*out_identifier));
        return true;
    }
    return false;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_score(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    s_metagame_state const * state = get_metagame_state(m_player_indices[item_index]);
    return state->score;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_deaths(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    s_metagame_state_secondary const * state = get_metagame_state_secondary(m_player_indices[item_index]);
    return state->deaths;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_betrayals(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    s_metagame_state_secondary const * state = get_metagame_state_secondary(m_player_indices[item_index]);
    return state->betrayals;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_friendlyfire(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return 0;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_kills(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return 0;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_infantry(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return 0;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_leader(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return 0;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_hero(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return 0;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_specialist(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return 0;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_light(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return 0;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_standard(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return 0;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_heavy(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return 0;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_giant(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return 0;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_medals(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return 0;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_style(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    return 0;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_kill_percent(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    s_metagame_state const * state = get_metagame_state(m_player_indices[item_index]);
    return state->points;
}

long c_pgcr_campaign_player_list_data_component::get_campaign_points(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NONE;
    }
    s_metagame_state const * state = get_metagame_state(m_player_indices[item_index]);
    return state->points;
}

/* ---------- private code */

void c_pgcr_campaign_player_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items(update_context);
    }
}

void c_pgcr_campaign_player_list_data_component::update_items(c_cui_update_context * update_context)
{
    s_campaign_metagame_runtime_globals const * metagame = get_metagame();
    clear_items();
    if (metagame != 0)
    {
        short item_count = 0;
        for (short i = 0; i < metagame->stats.get_count(); ++i)
        {
            s_player_identifier const * player_identifier = reinterpret_cast<s_player_identifier const *>(get_metagame_state(metagame, i)->player_identifier);
            long player_index = player_identifier_to_player_index(player_identifier);
            if (player_index != NONE)
            {
                add_item(i);
            }
        }
        m_item_count = item_count;
    }
}

void c_pgcr_campaign_player_list_data_component::clear_items(void)
{
    m_item_count = 0;
}

void c_pgcr_campaign_player_list_data_component::add_item(long metagame_player_index)
{
    if (m_item_count >= 0 && m_item_count < m_player_indices.get_count())
    {
        m_player_indices[m_item_count] = metagame_player_index;
        m_item_count++;
    }
}

static s_campaign_metagame_runtime_globals const * get_metagame(void)
{
    return campaign_metagame_runtime_globals_get();
}

static s_metagame_state const * get_metagame_state(s_campaign_metagame_runtime_globals const * metagame, long player_index)
{
    s_metagame_state const * state = &metagame->stats[player_index];
    vassert_tag_debug_untracked_jul_11_2011(
        349,
        player_index >= 0 && player_index < metagame->stats.get_count(),
        "VALID_INDEX(player_index, metagame->stats.get_count())");
    return state;
}

static s_metagame_state const * get_metagame_state(long player_index)
{
    return get_metagame_state(get_metagame(), player_index);
}

static s_campaign_metagame_runtime_globals_secondary const * get_metagame_secondary(void)
{
    return campaign_metagame_runtime_globals_secondary_get();
}

static s_metagame_state_secondary const * get_metagame_state_secondary(s_campaign_metagame_runtime_globals_secondary const * metagame_secondary, long player_index)
{
    s_metagame_state_secondary const * state = &reinterpret_cast<t_metagame_secondary_stats const *>(metagame_secondary->m_pad_04)->operator[](player_index);
    vassert_tag_debug_untracked_jul_11_2011(
        365,
        player_index >= 0 && player_index < reinterpret_cast<t_metagame_secondary_stats const *>(metagame_secondary->m_pad_04)->get_count(),
        "VALID_INDEX(player_index, metagame_secondary->stats.get_count())");
    return state;
}

static s_metagame_state_secondary const * get_metagame_state_secondary(long player_index)
{
    return get_metagame_state_secondary(get_metagame_secondary(), player_index);
}

static long player_identifier_to_player_index(s_player_identifier const * player_identifier)
{
    long result = NONE;
    c_data_iterator<player_datum> iterator;
    iterator.begin(player_data);
    while (iterator.next())
    {
        player_datum * player = iterator.get_datum();
        if (player_identifier->is_equal(&player->player_identifier))
        {
            result = iterator.get_index();
            break;
        }
    }
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
