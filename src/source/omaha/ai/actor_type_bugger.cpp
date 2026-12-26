#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\actor_type_bugger.cpp"

/* ---------- headers */

#include "omaha\ai\actor_type_bugger.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\ai\actors.h"
#include "omaha\ai\clump.h"
#include "omaha\game\game_time.h"

/* ---------- constants */

static float const k_bugger_group_uncover_duration = 1.5f;
static float const k_bugger_group_uncover_threshold = 0.6f;

/* ---------- globals */

static short behavior_continue = -2;
static short behavior_complete = -3;

Primitive_behavior bugger_group_uncover_behavior(
    _bugger_group_uncover_behavior, 0xFFF007FF,
    behavior_bugger_group_uncover_get_desire,
    behavior_bugger_group_uncover_next,
    behavior_bugger_group_uncover_activate,
    NULL, NONE, NULL, NULL, NULL);

/* ---------- public code */

short behavior_bugger_group_uncover_get_desire(long actor_index, s_behavior_input const * input, s_behavior_arguments const * arguments)
{
    actor_datum const * self = static_cast<actor_datum const *>(datum_get(actor_data, actor_index));
    short desire = 0;
    if (self->clump_index != NONE)
    {
        short count = 0;
        short num_presearching = 0;
        clump_actor_iterator iterator;
        actor_datum const * actor;
        clump_actor_iterator_new(&iterator, self->clump_index);
        while ((actor = clump_actor_iterator_next(&iterator)) != NULL)
        {
            if (static_cast<unsigned long>(actor->actor_type) == static_cast<unsigned long>(self->actor_type))
            {
                ++count;
                if (actor_executing(iterator.actor_index, _presearch_behavior))
                {
                    ++num_presearching;
                }
            }
        }
        assert_tag_debug_untracked_jul_11_2011(54, num_presearching > 0);
        if (count > 0)
        {
            float fraction = static_cast<float>(num_presearching) / count;
            if (fraction > k_bugger_group_uncover_threshold)
            {
                desire = 3;
            }
        }
    }
    return desire;
}

bool behavior_bugger_group_uncover_activate(long actor_index, c_behavior_state * behavior_state)
{
    s_bugger_group_uncover_state * uncover = reinterpret_cast<s_bugger_group_uncover_state *>(behavior_state);
    actor_datum const * bugger = static_cast<actor_datum const *>(datum_get(actor_data, actor_index));
    bool success = false;
    if (bugger->clump_index != NONE)
    {
        uncover->elapsed_ticks = 0;
        clump_actor_iterator iterator;
        actor_datum const * other_actor;
        clump_actor_iterator_new(&iterator, bugger->clump_index);
        while ((other_actor = clump_actor_iterator_next(&iterator)) != NULL)
        {
            if (other_actor != bugger)
            {
                short layer = actor_executing_layer(iterator.actor_index, _bugger_group_uncover_behavior);
                if (layer >= 0 && layer <= other_actor->current_behavior_layer)
                {
                    s_bugger_group_uncover_state const * other_uncover = reinterpret_cast<s_bugger_group_uncover_state const *>(actor_behavior_state_get(other_actor, layer));
                    if (other_uncover->elapsed_ticks > uncover->elapsed_ticks)
                    {
                        uncover->elapsed_ticks = other_uncover->elapsed_ticks;
                    }
                }
            }
        }
        success = true;
    }
    return success;
}

short behavior_bugger_group_uncover_next(long actor_index, c_behavior_state * state, c_behavior_state * child_state)
{
    short result = behavior_continue;
    s_bugger_group_uncover_state * uncover = reinterpret_cast<s_bugger_group_uncover_state *>(state);
    ++uncover->elapsed_ticks;
    if (uncover->elapsed_ticks > game_seconds_to_ticks_round(k_bugger_group_uncover_duration))
    {
        result = behavior_complete;
    }
    return result;
}
