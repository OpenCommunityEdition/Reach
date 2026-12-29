#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_trigger.cpp"

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_trigger.h"

#include <algorithm>

#include "blamlib\megalogamengine.h"
#include "blamlib\megalogamengine_debugging.h"
#include "blamlib\megalogamengine_map_objects.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\game_engine_megalo.h"
#include "omaha\game\megalogamengine\megalogamengine_actions.h"
#include "omaha\game\megalogamengine\megalogamengine_conditions.h"
#include "omaha\game\megalogamengine\megalogamengine_internal.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\math\random_math.h"
#include "omaha\memory\bitstream.h"
#include "omaha\objects\multiplayer_game_objects.h"
#include "omaha\objects\object_iterators.h"
#include "omaha\objects\objects.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool megalo_filter_iteration_enabled = true;
long g_megalo_objects_deleted_this_trigger = 0;

/* ---------- public code */

int megalo_random_player_generator(int max_value)
{
    return _random_range(get_random_seed_address(), "megalo-random-player", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 41, 0, static_cast<short>(max_value));
}

void c_trigger::update(s_custom_game_engine_definition const * definition) const
{
    long saved_deleted_object_count = g_megalo_objects_deleted_this_trigger;

    switch (static_cast<e_trigger_execution_mode>(m_execution_mode))
    {
    case _trigger_execution_mode_for_each_player:
        {
            c_player_in_game_iterator iterator;

            iterator.begin();
            while (iterator.next())
            {
                get_custom_game_engine_globals()->current_player = iterator.get_index();
                execute(definition);
            }
        }
        break;

    case _trigger_execution_mode_for_each_player_randomly:
        {
            c_static_stack<long, 16> players;
            c_player_in_game_iterator iterator;

            iterator.begin();
            while (iterator.next())
            {
                players.push_back(iterator.get_index());
            }

            std::random_shuffle(players.begin(), players.end(), megalo_random_player_generator);

            for (long player_slot = 0; player_slot < players.count(); player_slot++)
            {
                get_custom_game_engine_globals()->current_player = players[player_slot];
                execute(definition);
            }
        }
        break;

    case _trigger_execution_mode_general:
        execute(definition);
        break;

    case _trigger_execution_mode_for_each_object:
        {
            c_object_iterator<object_datum> iterator;

            iterator.begin(k_multiplayer_object_type_mask, 0);
            while (iterator.next())
            {
                get_custom_game_engine_globals()->current_object = iterator.get_index();
                execute(definition);
            }
        }
        break;

    case _trigger_execution_mode_for_each_team:
        {
            for (e_multiplayer_team_designator team_designator = _multiplayer_team_designator_0;
                team_designator < k_multiplayer_team_designator_count;
                ++team_designator)
            {
                get_custom_game_engine_globals()->current_team = team_designator;
                execute(definition);
            }
        }
        break;

    case _trigger_execution_mode_for_each_filtered_object:
        {
            if (megalo_filter_iteration_enabled)
            {
                long object_index = get_custom_game_engine_globals()->get_first_filtered_object_index(m_object_filter_index);

                while (object_index != NONE)
                {
                    get_custom_game_engine_globals()->current_object = object_index;

                    object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type(object_index, _object_mask_all));
                    s_multiplayer_object_properties const * properties = static_cast<s_multiplayer_object_properties const *>(object_header_block_get(object_index, &object->object.multiplayer));

                    object_index = properties->next_filtered_object_indices[m_object_filter_index];
                    execute(definition);
                }
            }
            else
            {
                c_object_iterator<object_datum> iterator;

                iterator.begin(k_multiplayer_object_type_mask, 0);
                while (iterator.next())
                {
                    get_custom_game_engine_globals()->current_object = iterator.get_index();
                    execute(definition);
                }
            }
        }
        break;

    default:
        halt_tag_debug_untracked_jul_11_2011(159, "unreachable");
        break;
    }

    long deleted_object_count = g_megalo_objects_deleted_this_trigger - saved_deleted_object_count;
    if (deleted_object_count > 10)
    {
        long trigger_index = this - definition->m_triggers.get_elements();

        generate_event(_event_error, "megalogamengine: trigger index %d just deleted %d objects", trigger_index, deleted_object_count);
    }

    g_megalo_objects_deleted_this_trigger = saved_deleted_object_count;
}

c_trigger::c_trigger(void)
{
    m_execution_mode = _trigger_execution_mode_general;
    m_type = _trigger_type_normal;
    m_object_filter_index = NONE;
    first_condition = 0;
    condition_count = 0;
    first_action = 0;
    action_count = 0;
}

bool c_trigger::is_valid(s_custom_game_engine_definition const * definition) const
{
    bool valid = m_execution_mode.in_range();
    valid = valid && m_type.in_range();

    if (m_type == _trigger_type_initialization ||
        m_type == _trigger_type_local_initialization ||
        m_type == _trigger_type_host_migration ||
        m_type == _trigger_type_pregame)
    {
        valid = valid && m_execution_mode == _trigger_execution_mode_general;
    }

    if (m_execution_mode == _trigger_execution_mode_for_each_filtered_object)
    {
        valid = valid && VALID_INDEX(m_object_filter_index, definition->m_object_filters.count());
    }
    else
    {
        valid = valid && m_object_filter_index == NONE;
    }

    valid = valid && first_condition + condition_count <= definition->m_conditions.count();
    valid = valid && first_action + action_count <= definition->m_actions.count();

    return valid;
}

void c_trigger::encode(c_bitstream * packet) const
{
    packet->write_enum("execution-mode", m_execution_mode);
    packet->write_enum("trigger-type", m_type);

    if (m_execution_mode == _trigger_execution_mode_for_each_filtered_object)
    {
        packet->write_index<k_maximum_megalo_object_filters>("object-filter-index", m_object_filter_index);
    }

    packet->write_integer("first-condition", first_condition, BITSTREAM_BIT_COUNT_FOR_MAX(512));
    packet->write_integer("condition-count", condition_count, BITSTREAM_BIT_COUNT_FOR_MAX(513));
    packet->write_integer("first-action", first_action, BITSTREAM_BIT_COUNT_FOR_MAX(1024));
    packet->write_integer("action-count", action_count, BITSTREAM_BIT_COUNT_FOR_MAX(1025));
}

void c_trigger::decode(c_bitstream * packet)
{
    packet->read_enum("execution-mode", &m_execution_mode);
    packet->read_enum("trigger-type", &m_type);

    if (m_execution_mode == _trigger_execution_mode_for_each_filtered_object)
    {
        m_object_filter_index = static_cast<char>(packet->read_index<k_maximum_megalo_object_filters>("object-filter-index"));
    }
    else
    {
        m_object_filter_index = NONE;
    }

    first_condition = static_cast<unsigned short>(packet->read_integer("first-condition", BITSTREAM_BIT_COUNT_FOR_MAX(512)));
    condition_count = static_cast<unsigned short>(packet->read_integer("condition-count", BITSTREAM_BIT_COUNT_FOR_MAX(513)));
    first_action = static_cast<unsigned short>(packet->read_integer("first-action", BITSTREAM_BIT_COUNT_FOR_MAX(1024)));
    action_count = static_cast<unsigned short>(packet->read_integer("action-count", BITSTREAM_BIT_COUNT_FOR_MAX(1025)));
}

/* ---------- private code */

void c_trigger::execute(s_custom_game_engine_definition const * definition) const
{
    long condition_index = 0;

    megalogamengine_log_trigger_execution(this - definition->m_triggers.get_elements());

    if (!megalo_filter_iteration_enabled && m_execution_mode == _trigger_execution_mode_for_each_filtered_object)
    {
        if (!definition->m_object_filters[m_object_filter_index].object_matches_filter(get_custom_game_engine_globals()->current_object))
        {
            return;
        }
    }

    for (long action_index = 0; action_index < action_count; action_index++)
    {
        long current_union_group = NONE;
        bool conditions_satisfied = true;

        while (condition_index < condition_count && get_condition(condition_index, definition)->m_execute_before_action <= action_index)
        {
            c_condition const * condition = get_condition(condition_index, definition);

            if (condition->m_union_group != current_union_group)
            {
                if (!conditions_satisfied)
                {
                    return;
                }

                current_union_group = condition->m_union_group;
                conditions_satisfied = false;
            }

            if (condition->evaluate())
            {
                conditions_satisfied = true;
            }

            condition_index++;
        }

        if (!conditions_satisfied)
        {
            return;
        }

        get_action(action_index, definition)->execute();
    }
}

c_condition const * c_trigger::get_condition(long condition_index, s_custom_game_engine_definition const * definition) const
{
    assert_tag_debug_untracked_jul_11_2011(333, VALID_INDEX(condition_index, condition_count));
    return &definition->m_conditions[first_condition + condition_index];
}

c_action const * c_trigger::get_action(long action_index, s_custom_game_engine_definition const * definition) const
{
    assert_tag_debug_untracked_jul_11_2011(342, VALID_INDEX(action_index, action_count));
    return &definition->m_actions[first_action + action_index];
}
