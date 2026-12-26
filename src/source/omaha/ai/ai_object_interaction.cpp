/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_object_interaction.cpp"

#include "omaha\ai\ai_object_interaction.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\ai\actors.h"
#include "omaha\cseries\cseries.h"
#include "omaha\objects\objects.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void actor_object_interaction_update(long actor_index)
{
    assert_tag_debug_untracked_jul_11_2011(9, actor_index!=NONE);
    actor_datum * actor = static_cast<actor_datum *>(datum_get(actor_data, actor_index));
    if (actor->interaction.state != _actor_object_interaction_state_none)
    {
        switch (actor->interaction.state)
        {
        case _actor_object_interaction_state_approaching:
            {
                assert_tag_debug_untracked_jul_11_2011(18, actor->interaction.target_object_index!=NONE);
                object_datum * target_object = static_cast<object_datum *>(object_get(actor->interaction.target_object_index));
                if (!target_object->object.ai_flags.test(_object_ai_flag_reserved_bit))
                {
                    actor->interaction.state = _actor_object_interaction_state_interacting;
                    target_object->object.ai_flags.set(_object_ai_flag_reserved_bit, true);
                }
                else
                {
                    actor_set_object_interaction(actor_index, NONE);
                }
            }
            break;
        case _actor_object_interaction_state_interacting:
            assert_tag_debug_untracked_jul_11_2011(36, actor->interaction.target_object_index!=NONE);
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(41, "unreachable");
            break;
        }
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(48, actor->interaction.target_object_index==NONE);
    }
}

bool actor_set_object_interaction(long actor_index, long target_object_index)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(58, actor_index!=NONE);
    actor_datum * actor = static_cast<actor_datum *>(datum_get(actor_data, actor_index));
    if (target_object_index != NONE)
    {
        success = true;
        actor->interaction.target_object_index = target_object_index;
        actor->interaction.state = _actor_object_interaction_state_approaching;
    }
    else
    {
        if (actor->interaction.target_object_index != NONE &&
            actor->interaction.state >= _actor_object_interaction_state_interacting)
        {
            object_datum * target_object = static_cast<object_datum *>(object_get(actor->interaction.target_object_index));
            target_object->object.ai_flags.set(_object_ai_flag_reserved_bit, false);
        }
        actor->interaction.target_object_index = NONE;
        actor->interaction.state = _actor_object_interaction_state_none;
    }
    return success;
}

/* ---------- private code */
