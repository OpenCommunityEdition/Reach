#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_type_collection.cpp"

/* ---------- headers */

#include "omaha\simulation\simulation_type_collection.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\sound\game_sound.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_event_definition.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_simulation_type_collection::clear_types(void)
{
    m_entity_type_count = NONE;
    memset(m_entity_definitions, 0, sizeof(m_entity_definitions));
    m_event_type_count = NONE;
    memset(m_event_definitions, 0, sizeof(m_event_definitions));
}

void c_simulation_type_collection::finish_types(long entity_type_count, long event_type_count)
{
    assert_tag_debug_untracked_jul_11_2011(42, entity_type_count<=k_simulation_entity_type_maximum_count);
    assert_tag_debug_untracked_jul_11_2011(43, m_entity_type_count==NONE);
    m_entity_type_count = entity_type_count;
    for (long entity_type_index = 0; entity_type_index < k_simulation_entity_type_maximum_count; entity_type_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(48, (entity_type_index<m_entity_type_count) == (m_entity_definitions[entity_type_index]!=NULL));
    }

    assert_tag_debug_untracked_jul_11_2011(56, event_type_count<=k_simulation_event_type_maximum_count);
    assert_tag_debug_untracked_jul_11_2011(57, m_event_type_count==NONE);
    m_event_type_count = event_type_count;
    for (long event_type = 0; event_type < k_simulation_event_type_maximum_count; event_type++)
    {
        assert_tag_debug_untracked_jul_11_2011(62, (event_type<m_event_type_count) == (m_event_definitions[event_type]!=NULL));
    }
}

void c_simulation_type_collection::register_entity_definition(e_simulation_entity_type entity_type, c_simulation_entity_definition * entity_definition)
{
    assert_tag_debug_untracked_jul_11_2011(74, entity_type>=0 && entity_type<k_simulation_entity_type_maximum_count);
    assert_tag_debug_untracked_jul_11_2011(75, entity_definition!=NULL);
    assert_tag_debug_untracked_jul_11_2011(78, entity_definition->entity_type()==entity_type);
    assert_tag_debug_untracked_jul_11_2011(79, entity_definition->entity_type_name()!=NULL);
    assert_tag_debug_untracked_jul_11_2011(80, entity_definition->state_data_size()<=k_simulation_entity_maximum_state_data_size);
    assert_tag_debug_untracked_jul_11_2011(81, entity_definition->creation_data_size()<=k_simulation_entity_maximum_creation_data_size);
    assert_tag_debug_untracked_jul_11_2011(82, entity_definition->update_flag_count()<=k_simulation_entity_maximum_update_flag_count);
    assert_tag_debug_untracked_jul_11_2011(83, !entity_definition->initial_update_mask().any_flagged_outside_range(0, entity_definition->update_flag_count()-1));
    assert_tag_debug_untracked_jul_11_2011(86, m_entity_type_count==NONE);
    assert_tag_debug_untracked_jul_11_2011(87, m_entity_definitions[entity_type]==NULL);
    m_entity_definitions[entity_type] = entity_definition;
}

char const * c_simulation_type_collection::get_entity_type_name(e_simulation_entity_type entity_type) const
{
    char const * type_name = "unknown";
    if (entity_type >= 0 && entity_type < m_entity_type_count)
    {
        c_simulation_entity_definition * entity_definition = get_entity_definition(entity_type);
        type_name = entity_definition->entity_type_name();
    }
    return type_name;
}

void c_simulation_type_collection::register_event_definition(e_simulation_event_type event_type, c_simulation_event_definition * event_definition)
{
    assert_tag_debug_untracked_jul_11_2011(114, event_type>=0 && event_type<k_simulation_event_type_maximum_count);
    assert_tag_debug_untracked_jul_11_2011(115, event_definition!=NULL);
    assert_tag_debug_untracked_jul_11_2011(118, event_definition->event_type()==event_type);
    assert_tag_debug_untracked_jul_11_2011(119, event_definition->event_type_name()!=NULL);
    assert_tag_debug_untracked_jul_11_2011(120, event_definition->number_of_entity_references()<=k_simulation_event_maximum_entity_references);
    assert_tag_debug_untracked_jul_11_2011(121, !event_definition->reference_delays_entity_deletion() || event_definition->number_of_entity_references()>0);
    assert_tag_debug_untracked_jul_11_2011(124, m_event_type_count==NONE);
    assert_tag_debug_untracked_jul_11_2011(125, m_event_definitions[event_type]==NULL);
    m_event_definitions[event_type] = event_definition;
}

char const * c_simulation_type_collection::get_event_type_name(e_simulation_event_type event_type) const
{
    char const * type_name = "unknown";
    if (event_type >= 0 && event_type < m_event_type_count)
    {
        c_simulation_event_definition * event_definition = get_event_definition(event_type);
        type_name = event_definition->event_type_name();
    }
    return type_name;
}

/* ---------- private code */
