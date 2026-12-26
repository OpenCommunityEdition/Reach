/* ---------- headers */

#include "omaha\ai\ai_directive_manager.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directive_manager.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_ai_directive_program * g_ai_directive_program_defitinions[k_ai_directive_count] =
{
    &g_ai_directive_none,
    &g_ai_directive_enter_vehicle,
    &g_ai_directive_interact,
    &g_ai_directive_target,
    &g_ai_directive_hold_position,
    &g_ai_directive_objective
};

/* ---------- public code */

void ai_directive_program_evaluate(long ai_directive_index, fire_team_directive_data const * directive_data)
{
    assert_tag_debug_untracked_jul_11_2011(33, ai_directive_index!=NONE);

    ai_directive_datum * ai_directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    s_ai_directive_program const * definition = debug_ai_directive_program_definition_get(ai_directive->directive_type);

    if (definition->evaluate != NULL)
    {
        definition->evaluate(ai_directive_index, directive_data);
    }
}

void ai_directive_program_activate(long ai_directive_index)
{
    halt_tag_debug_untracked_jul_11_2011(46, "ai: fireteam directive activating! THIS HAS BEEN DEPRECATED? WTF?");
    assert_tag_debug_untracked_jul_11_2011(47, ai_directive_index!=NONE);

    ai_directive_datum * ai_directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    s_ai_directive_program const * definition = debug_ai_directive_program_definition_get(ai_directive->directive_type);

    if (definition->activate != NULL)
    {
        definition->activate(ai_directive_index);
        ai_directive_score empty_score;
        ai_directive->scores.set_all(empty_score);
    }
}

void ai_directive_program_deactivate(long ai_directive_index, long new_directive_index)
{
    assert_tag_debug_untracked_jul_11_2011(67, ai_directive_index!=NONE);

    ai_directive_datum * ai_directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    s_ai_directive_program const * definition = debug_ai_directive_program_definition_get(ai_directive->directive_type);
    ai_directive_datum * new_directive = NULL;

    if (new_directive_index != NONE)
    {
        new_directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, new_directive_index));
    }

    if (definition->deactivate != NULL)
    {
        definition->deactivate(
            ai_directive_index,
            new_directive ? new_directive->directive_type : c_enum<e_ai_directive_types, unsigned short, _ai_directive_none, k_ai_directive_count>(_ai_directive_none));
    }
}

bool ai_directive_program_directive_match(long ai_directive_index, fire_team_directive_data const * directive_data)
{
    bool result = true;

    assert_tag_debug_untracked_jul_11_2011(90, ai_directive_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(91, directive_data);

    ai_directive_datum * ai_directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    s_ai_directive_program const * definition = debug_ai_directive_program_definition_get(ai_directive->directive_type);

    if (definition->directive_match != NULL)
    {
        result = definition->directive_match(ai_directive_index, directive_data);
    }

    return result;
}

bool ai_directive_program_directive_finished(long ai_directive_index)
{
    bool finished = false;

    assert_tag_debug_untracked_jul_11_2011(108, ai_directive_index!=NONE);

    ai_directive_datum * ai_directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    s_ai_directive_program const * definition = debug_ai_directive_program_definition_get(ai_directive->directive_type);

    if (definition->directive_finished != NULL)
    {
        finished = definition->directive_finished(ai_directive_index);
    }

    return finished;
}

void ai_directive_program_handle_actor_deletion(long ai_directive_index, long actor_index)
{
    assert_tag_debug_untracked_jul_11_2011(126, ai_directive_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(127, actor_index!=NONE);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    s_ai_directive_program const * definition = debug_ai_directive_program_definition_get(directive->directive_type);

    if (definition->handle_actor_deletion != NULL)
    {
        definition->handle_actor_deletion(ai_directive_index, actor_index);
    }

    long found_index = NONE;
    long total_count = 0;

    for (long index = 0; index < 16; index++)
    {
        if (directive->scores[index].actor_index != NONE)
        {
            total_count++;
        }
        else
        {
            break;
        }

        if (found_index == NONE && directive->scores[index].actor_index == actor_index)
        {
            found_index = index;
        }
    }

    if (total_count > 0 && found_index != NONE)
    {
        ai_directive_score empty_score;

        for (long shift_index = found_index + 1; shift_index < total_count; shift_index++)
        {
            directive->scores[shift_index - 1] = directive->scores[shift_index];
        }

        directive->scores[total_count - 1] = empty_score;
    }
}

void ai_directive_program_handle_object_deletion(long ai_directive_index, long object_index)
{
    assert_tag_debug_untracked_jul_11_2011(178, ai_directive_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(179, object_index!=NONE);

    ai_directive_datum * ai_directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    s_ai_directive_program const * definition = debug_ai_directive_program_definition_get(ai_directive->directive_type);

    if (definition->handle_object_deletion != NULL)
    {
        definition->handle_object_deletion(ai_directive_index, object_index);
    }
}

s_ai_directive_program const * debug_ai_directive_program_definition_get(e_ai_directive_types directive_type)
{
    assert_tag_debug_untracked_jul_11_2011(196, (directive_type >= _ai_directive_none) && (directive_type < k_ai_directive_count));

    return g_ai_directive_program_defitinions[directive_type];
}

/* ---------- private code */
