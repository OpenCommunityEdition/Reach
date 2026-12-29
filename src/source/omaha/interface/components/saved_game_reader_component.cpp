/* ---------- headers */

#include "omaha\interface\components\saved_game_reader_component.h"

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\saved_games\saved_game_files.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\saved_game_reader_component.cpp"

/* ---------- constants */

enum
{
    k_saved_game_reader_component_type_name = 0x0010011F,
    k_saved_game_reader_component_category = 9,

    k_saved_game_reader_property_controller_index = 0x000E017E,
    k_saved_game_reader_property_saved_game_exists = 0x000E055E,
    k_saved_game_reader_property_campaign_id = 0x000E007A,
    k_saved_game_reader_property_map_id = 0x000E03CC,
    k_saved_game_reader_property_insertion_point = 0x000E02FB,
    k_saved_game_reader_property_difficulty_level = 0x000E01E5,
    k_saved_game_reader_property_skulls = 0x000E05C0,
    k_saved_game_reader_property_metagame_scoring = 0x000E043D,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template bool cui_get_scalar_property_by_return_value<
    c_saved_game_reader_component,
    t_saved_game_reader_controller_index_enum,
    &c_saved_game_reader_component::get_controller_index>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_saved_game_reader_component,
    t_saved_game_reader_controller_index_enum,
    &c_saved_game_reader_component::set_controller_index>(void *, long, s_cui_property_value const *);

template bool cui_get_scalar_property_by_return_value<
    c_saved_game_reader_component,
    bool,
    &c_saved_game_reader_component::get_saved_game_exists>(void const *, long, s_cui_property_value *);

template bool cui_try_get_scalar_property_by_out_pointer<
    c_saved_game_reader_component,
    long,
    &c_saved_game_reader_component::get_campaign_id>(void const *, long, s_cui_property_value *);

template bool cui_try_get_scalar_property_by_out_pointer<
    c_saved_game_reader_component,
    long,
    &c_saved_game_reader_component::get_map_id>(void const *, long, s_cui_property_value *);

template bool cui_try_get_scalar_property_by_out_pointer<
    c_saved_game_reader_component,
    short,
    &c_saved_game_reader_component::get_insertion_point>(void const *, long, s_cui_property_value *);

template bool cui_try_get_scalar_property_by_out_pointer<
    c_saved_game_reader_component,
    t_saved_game_reader_difficulty_level_enum,
    &c_saved_game_reader_component::get_difficulty_level>(void const *, long, s_cui_property_value *);

template bool cui_try_get_scalar_property_by_out_pointer<
    c_saved_game_reader_component,
    t_saved_game_reader_skulls_flags,
    &c_saved_game_reader_component::get_skulls>(void const *, long, s_cui_property_value *);

template bool cui_try_get_scalar_property_by_out_pointer<
    c_saved_game_reader_component,
    t_saved_game_reader_metagame_scoring_enum,
    &c_saved_game_reader_component::get_metagame_scoring>(void const *, long, s_cui_property_value *);

static s_cui_object_property_table_entry g_saved_game_reader_component_properties[] =
{
    {
        { k_saved_game_reader_property_controller_index, _cui_property_type_long, 3, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<c_saved_game_reader_component, t_saved_game_reader_controller_index_enum, &c_saved_game_reader_component::get_controller_index>,
        cui_set_scalar_property_by_value<c_saved_game_reader_component, t_saved_game_reader_controller_index_enum, &c_saved_game_reader_component::set_controller_index>
    },
    {
        { k_saved_game_reader_property_saved_game_exists, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_saved_game_reader_component, bool, &c_saved_game_reader_component::get_saved_game_exists>,
        0
    },
    {
        { k_saved_game_reader_property_campaign_id, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_saved_game_reader_component, long, &c_saved_game_reader_component::get_campaign_id>,
        0
    },
    {
        { k_saved_game_reader_property_map_id, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_saved_game_reader_component, long, &c_saved_game_reader_component::get_map_id>,
        0
    },
    {
        { k_saved_game_reader_property_insertion_point, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_saved_game_reader_component, short, &c_saved_game_reader_component::get_insertion_point>,
        0
    },
    {
        { k_saved_game_reader_property_difficulty_level, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_saved_game_reader_component, t_saved_game_reader_difficulty_level_enum, &c_saved_game_reader_component::get_difficulty_level>,
        0
    },
    {
        { k_saved_game_reader_property_skulls, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_saved_game_reader_component, t_saved_game_reader_skulls_flags, &c_saved_game_reader_component::get_skulls>,
        0
    },
    {
        { k_saved_game_reader_property_metagame_scoring, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_saved_game_reader_component, t_saved_game_reader_metagame_scoring_enum, &c_saved_game_reader_component::get_metagame_scoring>,
        0
    }
};

s_cui_component_description const c_cui_class_component_description<c_saved_game_reader_component>::g_instance =
{
    0,
    k_saved_game_reader_component_type_name,
    k_saved_game_reader_component_category,
    &cui_component_create<c_saved_game_reader_component>,
    &cui_component_clone<c_saved_game_reader_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_saved_game_reader_component>::g_instance(
    g_saved_game_reader_component_properties,
    sizeof(g_saved_game_reader_component_properties) / sizeof(g_saved_game_reader_component_properties[0]));

/* ---------- public code */

c_saved_game_reader_component::c_saved_game_reader_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_saved_game_reader_component>::get(),
        c_cui_class_property_table<c_saved_game_reader_component>::get_instance()),
    m_controller_index(k_no_controller),
    m_saved_game_owner_controller_index(k_no_controller),
    m_saved_game_exists(false),
    m_game_state_header()
{
    memset(&m_saved_game_owner_identifier, 0, sizeof(s_player_identifier));
}

c_saved_game_reader_component::c_saved_game_reader_component(c_saved_game_reader_component const & other) :
    c_cui_object_component(other),
    m_controller_index(other.m_controller_index),
    m_saved_game_owner_controller_index(other.m_saved_game_owner_controller_index),
    m_saved_game_owner_identifier(other.m_saved_game_owner_identifier),
    m_saved_game_exists(other.m_saved_game_exists),
    m_game_state_header(other.m_game_state_header)
{
}

void c_saved_game_reader_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    e_controller_index global = k_no_controller;
    s_player_identifier step;
    bool parent =
        user_interface_squad_get_player_count() == 1
        && saved_game_files_get_tracked_campaign_save_owner(&global, &step);
    bool dist;
    bool min_val = global != m_saved_game_owner_controller_index;
    bool identifier_diff = memcmp(&step, &m_saved_game_owner_identifier, sizeof(s_player_identifier)) != 0;
    bool reload = min_val || identifier_diff;
    dist = parent != m_saved_game_exists;
    if (reload || dist)
    {
        if (parent && global == m_controller_index)
        {
            m_saved_game_owner_controller_index = global;
            m_saved_game_owner_identifier = step;
            m_saved_game_exists = true;
            game_state_read_header_from_persistent_storage_blocking(m_controller_index, &m_game_state_header);
        }
        else
        {
            m_saved_game_owner_controller_index = k_no_controller;
            memset(&m_saved_game_owner_identifier, 0, sizeof(s_player_identifier));
            m_saved_game_exists = false;
        }
    }
}

bool c_saved_game_reader_component::get_campaign_id(long * out_campaign_id) const
{
    assert_tag_debug_untracked_jul_11_2011(172, out_campaign_id);
    return m_saved_game_exists ? (*out_campaign_id = m_game_state_header.options.campaign_id, 1) : 0;
}

bool c_saved_game_reader_component::get_map_id(long * out_map_id) const
{
    assert_tag_debug_untracked_jul_11_2011(179, out_map_id);
    return m_saved_game_exists ? (*out_map_id = m_game_state_header.options.map_id, 1) : 0;
}

bool c_saved_game_reader_component::get_insertion_point(short * out_insertion_point) const
{
    assert_tag_debug_untracked_jul_11_2011(186, out_insertion_point);
    return m_saved_game_exists ? (*out_insertion_point = m_game_state_header.options.campaign_insertion_point, 1) : 0;
}

bool c_saved_game_reader_component::get_difficulty_level(t_saved_game_reader_difficulty_level_enum * out_difficulty_level) const
{
    assert_tag_debug_untracked_jul_11_2011(193, out_difficulty_level);
    return m_saved_game_exists ? (*out_difficulty_level = m_game_state_header.options.campaign_difficulty, 1) : 0;
}

bool c_saved_game_reader_component::get_skulls(t_saved_game_reader_skulls_flags * out_skulls) const
{
    assert_tag_debug_untracked_jul_11_2011(200, out_skulls);
    return m_saved_game_exists ? (*out_skulls = m_game_state_header.options.active_skulls, 1) : 0;
}

bool c_saved_game_reader_component::get_metagame_scoring(t_saved_game_reader_metagame_scoring_enum * out_metagame_scoring) const
{
    assert_tag_debug_untracked_jul_11_2011(207, out_metagame_scoring);
    return m_saved_game_exists ? (*out_metagame_scoring = m_game_state_header.options.metagame_scoring, 1) : 0;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
