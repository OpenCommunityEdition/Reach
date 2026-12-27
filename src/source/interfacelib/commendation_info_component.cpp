/* ---------- headers */

#include "interfacelib\commendation_info_component.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\player_rewards\player_commendation_definitions.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_commendation_info_component_type_name = 0x00100026,
    k_commendation_info_component_category = 9
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_commendation_info_component_properties[] =
{
    {
        { 0x000E02F8, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_commendation_info_component, c_cui_string_id, &c_commendation_info_component::get_name>,
        cui_set_scalar_property_by_value<c_commendation_info_component, c_cui_string_id, &c_commendation_info_component::set_name>
    },
    {
        { 0x000E02F7, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_commendation_info_component, long, &c_commendation_info_component::get_count>,
        cui_set_scalar_property_by_value<c_commendation_info_component, long, &c_commendation_info_component::set_count>
    },
    {
        { 0x000E0109, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_commendation_info_component, long, &c_commendation_info_component::get_definition_index>,
        cui_set_scalar_property_by_value<c_commendation_info_component, long, &c_commendation_info_component::set_definition_index>
    },
    {
        { 0x000E0108, _cui_property_type_string_id, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_commendation_info_component, c_cui_string_id, &c_commendation_info_component::get_description>,
        NULL
    },
    {
        { 0x000E010A, _cui_property_type_long, 2, &g_commendation_progression_level_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_commendation_info_component, c_commendation_info_component::t_commendation_progression_level_enum, &c_commendation_info_component::get_current_level>,
        NULL
    },
    {
        { 0x000E045F, _cui_property_type_long, 2, &g_commendation_progression_level_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_commendation_info_component, c_commendation_info_component::t_commendation_progression_level_enum, &c_commendation_info_component::get_next_level>,
        NULL
    },
    {
        { 0x000E019B, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_commendation_info_component, long, &c_commendation_info_component::get_current_level_count>,
        NULL
    },
    {
        { 0x000E0460, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_commendation_info_component, long, &c_commendation_info_component::get_next_level_count>,
        NULL
    },
    {
        { 0x000E0599, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_commendation_info_component, char, &c_commendation_info_component::get_bitmap_sequence_index>,
        NULL
    },
    {
        { 0x000E0430, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_commendation_info_component, short, &c_commendation_info_component::get_medal_sprite_index>,
        NULL
    },
    {
        { 0x000E0278, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_commendation_info_component, short, &c_commendation_info_component::get_game_type_sprite_index>,
        NULL
    }
};

s_cui_component_description const c_cui_class_component_description<c_commendation_info_component>::g_instance =
{
    NULL,
    k_commendation_info_component_type_name,
    k_commendation_info_component_category,
    cui_component_create<c_commendation_info_component>,
    cui_component_clone<c_commendation_info_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_commendation_info_component>::g_instance(
    g_commendation_info_component_properties,
    sizeof(g_commendation_info_component_properties) / sizeof(g_commendation_info_component_properties[0]));

/* ---------- public code */

c_commendation_info_component::c_commendation_info_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_commendation_info_component>::get(),
        c_cui_class_property_table<c_commendation_info_component>::get_instance()),
    m_name(-1),
    m_definition_index(-1),
    m_count(-1),
    m_description(-1),
    m_current_level(k_commendation_progression_level_none),
    m_next_level(k_commendation_progression_level_none),
    m_current_level_count(-1),
    m_next_level_count(-1),
    m_bitmap_sequence_index(-1),
    m_medal_sprite_index(-1),
    m_game_type_sprite_index(-1)
{
}

c_commendation_info_component::c_commendation_info_component(c_commendation_info_component const & other) :
    c_cui_object_component(other),
    m_name(other.m_name),
    m_definition_index(other.m_definition_index),
    m_count(other.m_count),
    m_description(other.m_description),
    m_current_level(other.m_current_level),
    m_next_level(other.m_next_level),
    m_current_level_count(other.m_current_level_count),
    m_next_level_count(other.m_next_level_count),
    m_bitmap_sequence_index(other.m_bitmap_sequence_index),
    m_medal_sprite_index(other.m_medal_sprite_index),
    m_game_type_sprite_index(other.m_game_type_sprite_index)
{
}

/* ---------- private code */

void c_commendation_info_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_commendation_info();
    }
}

void c_commendation_info_component::update_commendation_info(void)
{
    s_commendation_globals_definition const * commendation_globals = commendation_globals_try_and_get();
    if (commendation_globals != NULL)
    {
        s_commendation_definition const * definition = NULL;
        if (m_definition_index >= 0 && m_definition_index < commendation_globals->commendations.count)
        {
            definition = static_cast<s_commendation_definition const *>(tag_block_get_element_with_size(&commendation_globals->commendations, m_definition_index, sizeof(s_commendation_definition)));
        }
        else if (m_name != -1)
        {
            definition = commendation_globals_try_and_get_commendation_definition_by_name(commendation_globals, m_name);
        }
        if (definition != NULL)
        {
            m_name = definition->name;
            m_description = definition->description_text;
            m_current_level = commendation_definition_get_progress_level(definition, m_count);
            m_next_level = commendation_definition_get_next_progress_level(definition, m_count);
            m_current_level_count = commendation_definition_get_progress_level_minimum(definition, m_current_level);
            if (m_next_level != k_commendation_progression_level_none)
            {
                m_next_level_count = commendation_definition_get_progress_level_minimum(definition, m_next_level);
            }
            else
            {
                m_next_level_count = m_current_level_count;
            }
            m_bitmap_sequence_index = definition->sequence_index;
            m_medal_sprite_index = definition->medal_sprite_index;
            m_game_type_sprite_index = definition->game_type_sprite_index;
        }
    }
}
