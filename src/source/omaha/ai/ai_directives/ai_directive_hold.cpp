/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_hold.cpp"

#include "omaha\ai\ai_directives\ai_directive_hold.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\ai\actor_dialogue.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\fire_teams.h"
#include "omaha\objects\objects.h"
#include "omaha\units\units.h"

/* ---------- globals */

s_ai_directive_program g_ai_directive_hold_position =
{
    _ai_directive_hold_position,
    NULL,
    ai_directive_hold_activate,
    ai_directive_hold_deactivate,
    NULL,
    NULL,
    NULL,
    NULL
};

/* ---------- public code */

void ai_directive_hold_activate(long ai_directive_index)
{
    assert_tag_debug_untracked_jul_11_2011(9, ai_directive_index!=NONE);

    ai_directive_datum * ai_directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_hold * directive = ai_directive_get_data<ai_directive_hold>(ai_directive);
    long leader_unit_index = fire_team_get_leader_unit_index(ai_directive->fire_team_index);
    object_get_origin(leader_unit_index, &directive->position);
    directive->radius = 5.0f;

    long actor_index = fire_team_get_closest_actor_to_leader(ai_directive->fire_team_index);
    if (actor_index != NONE)
        actor_dialogue_event(actor_index, 92, NONE, NULL);
}

void ai_directive_hold_deactivate(long ai_directive_index, e_ai_directive_types new_directive_type)
{
}
