/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\actor_moving_hints.cpp"

#include "omaha\ai\actor_moving_hints.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\ai\actor_moving_objects.h"
#include "omaha\ai\actors.h"
#include "omaha\ai\ai_sector_structures.h"
#include "omaha\ai\clump.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_time.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\motor\action_system.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private variables */

/* ---------- public code */

bool ai_hint_reserved(long actor_index, c_hint_ref hint_ref)
{
    actor_datum const * actor = DATUM_GET(actor_data, actor_datum, actor_index);
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(21, hint_ref.valid());

    if (actor->clump_index != NONE)
    {
        clump_actor_iterator iterator;
        actor_datum * other_actor;

        clump_actor_iterator_new(&iterator, DATUM_GET(clump_data, clump_datum, actor->clump_index));

        while ((other_actor = clump_actor_iterator_next(&iterator)) != NULL)
        {
            if (other_actor != actor
                && other_actor->obstacles.interaction_target.valid()
                && !other_actor->obstacles.interaction_target.m_object_interaction
                && other_actor->obstacles.interaction_target.m_hint_ref == hint_ref)
            {
                result = true;
            }
        }
    }

    return result;
}

bool actor_hint_reserve(long actor_index, c_hint_ref hint_ref, bool reserve)
{
    actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
    bool result = true;

    if (reserve)
    {
        actor->obstacles.interaction_target.set_hint(hint_ref);
    }
    else if (!actor->obstacles.interaction_target.m_object_interaction
        && actor->obstacles.interaction_target.m_hint_ref == hint_ref)
    {
        actor->obstacles.interaction_target.clear();
    }
    else
    {
        result = false;
    }

    // The retail function returns false even after a successful reservation.
    return false;
}

void ai_handle_interation_finished(long actor_index, c_interaction_target const * target)
{
    if (target->m_object_interaction)
    {
        return;
    }

    actor_hint_reserve(actor_index, target->m_hint_ref, false);
}

void ai_handle_interaction_failure(long actor_index, c_interaction_target const * target)
{
    if (target->m_object_interaction)
    {
        c_recent_obstacle * recent_obstacle = actor_find_recent_obstacle(actor_index, target->m_object_index);

        if (recent_obstacle != NULL)
        {
            float min_delay = static_cast<float>(game_seconds_to_ticks_round(5.0f));

            recent_obstacle->m_flags.set(_recent_obstacle_successful_bit, false);
            recent_obstacle->m_ticks = static_cast<short>(MAX(static_cast<float>(recent_obstacle->m_ticks), min_delay));
        }
    }
}

/* ---------- private code */
