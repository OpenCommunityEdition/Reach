/* ---------- headers */

#include "omaha\ai\ai_directives\ai_directive_object_interact.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\ai\actor_dialogue.h"
#include "omaha\ai\actors.h"
#include "omaha\ai\ai_fire_teams.h"
#include "omaha\ai\ai_object_interaction.h"
#include "omaha\ai\ai_utilities.h"
#include "omaha\ai\ai_vehicles.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\fire_teams.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\objects.h"
#include "omaha\units\units.h"

/* ---------- constants */

#define k_ai_directive_object_interact_file "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_object_interact.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_ai_directive_program g_ai_directive_interact =
{
    _ai_directive_interact,
    ai_directive_interact_evaluate,
    ai_directive_interact_activate,
    ai_directive_interact_deactivate,
    ai_directive_interact_handle_actor_deletion,
    ai_directive_interact_handle_object_deletion,
    ai_directive_interact_data_match,
    ai_directive_interact_finished,
};

/* ---------- public code */

void arbitrate_interact_directive(long ai_directive_index, long object_index)
{
    assert_decomp(ai_directive_index!=NONE, k_ai_directive_object_interact_file, 14);
    assert_decomp(object_index!=NONE, k_ai_directive_object_interact_file, 15);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_scoring_begin(ai_directive_index);

    if (TEST_BIT(FLAG(_object_type_weapon), object_get_type(object_index)))
    {
        actor_datum * actor = NULL;
        fire_team_actor_iterator iterator;
        fire_team_actor_iterator_new(&iterator, directive->fire_team_index);
        while ((actor = fire_team_actor_iterator_next(&iterator)) != NULL)
        {
            float danger_score = 1.0f - ai_get_situation_danger_score(iterator.actor_index);
            float weapon_score = ai_get_weapon_score(iterator.actor_index, object_index, 100.0f);
            float score = danger_score * weapon_score;
            ai_directive_score_actor(ai_directive_index, iterator.actor_index, score);
        }
    }
    else if (TEST_BIT(FLAG(_object_type_control), object_get_type(object_index)))
    {
        actor_datum * actor = NULL;
        fire_team_actor_iterator iterator;
        fire_team_actor_iterator_new(&iterator, directive->fire_team_index);
        while ((actor = fire_team_actor_iterator_next(&iterator)) != NULL)
        {
            float score = 0.0f;
            float danger_score = 1.0f - ai_get_situation_danger_score(iterator.actor_index);
            real_point3d origin;
            object_get_origin(object_index, &origin);
            float distance_squared = distance_squared3d(&origin, &actor->position);
            if (distance_squared < 1.0f + k_real_epsilon)
            {
                score = 1.0f;
            }
            else
            {
                score = 1.0f / distance_squared;
            }
            score *= danger_score;
            ai_directive_score_actor(ai_directive_index, iterator.actor_index, score);
        }
    }

    ai_directive_scoring_end(ai_directive_index);
}

void ai_directive_interact_evaluate(long ai_directive_index, fire_team_directive_data const * directive_data)
{
    assert_decomp(directive_data->target_object_index!=NONE, k_ai_directive_object_interact_file, 76);
    assert_decomp(ai_directive_index!=NONE, k_ai_directive_object_interact_file, 77);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_interact * data = ai_directive_get_data<ai_directive_interact>(directive);
    long actor_index = NONE;

    if (!ai_directive_has_been_scored(ai_directive_index))
    {
        arbitrate_interact_directive(ai_directive_index, directive_data->target_object_index);
    }

    actor_index = ai_directive_get_next_scored_actor(ai_directive_index);

    data->object_index = directive_data->target_object_index;
    data->interact_mode = directive_data->interact_mode;
    data->actor_index = actor_index;
}

void ai_directive_interact_activate(long ai_directive_index)
{
    assert_decomp(ai_directive_index!=NONE, k_ai_directive_object_interact_file, 104);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_interact * data = ai_directive_get_data<ai_directive_interact>(directive);

    if (data->actor_index != NONE)
    {
        actor_datum * actor = static_cast<actor_datum *>(datum_get(actor_data, data->actor_index));
        actor_set_object_interaction(data->actor_index, data->object_index);
        if (actor->attached_vehicle_index != NONE)
        {
            actor_attach_to_vehicle(data->actor_index, NONE, true);
        }
        if (TEST_BIT(FLAG(_object_type_weapon), object_get_type(data->object_index)))
        {
            actor_dialogue_event(data->actor_index, 98, data->object_index, NULL);
        }
        else if (TEST_BIT(FLAG(_object_type_control), object_get_type(data->object_index)))
        {
            actor_dialogue_event(data->actor_index, 101, data->object_index, NULL);
        }
    }
    else
    {
        long closest_actor_index = fire_team_get_closest_actor_to_leader(directive->fire_team_index);
        if (closest_actor_index != NONE)
        {
            actor_dialogue_event(closest_actor_index, 93, data->object_index, NULL);
        }
        generate_event(_event_verbose, "ai:design: fire team unable to interact with object");
    }
}

void ai_directive_interact_deactivate(long ai_directive_index, e_ai_directive_types new_directive)
{
    assert_decomp(ai_directive_index!=NONE, k_ai_directive_object_interact_file, 147);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_interact * data = ai_directive_get_data<ai_directive_interact>(directive);

    if (data->actor_index != NONE)
    {
        actor_set_object_interaction(data->actor_index, NONE);
    }
}

bool ai_directive_interact_data_match(long ai_directive_index, fire_team_directive_data const * directive_data)
{
    bool is_match = false;
    assert_decomp(ai_directive_index!=NONE, k_ai_directive_object_interact_file, 165);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_interact * data = ai_directive_get_data<ai_directive_interact>(directive);

    if (data->object_index == directive_data->target_object_index &&
        data->interact_mode == directive_data->interact_mode &&
        data->actor_index != NONE)
    {
        actor_datum * actor = static_cast<actor_datum *>(datum_get(actor_data, data->actor_index));
        if (actor->object_interaction_state != _actor_object_interaction_state_none)
        {
            is_match = true;
        }
    }

    return is_match;
}

bool ai_directive_interact_finished(long ai_directive_index)
{
    bool b_done = false;
    assert_decomp(ai_directive_index!=NONE, k_ai_directive_object_interact_file, 192);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_interact * data = ai_directive_get_data<ai_directive_interact>(directive);

    if (data->actor_index == NONE)
    {
        b_done = true;
    }
    else
    {
        actor_datum * actor = static_cast<actor_datum *>(datum_get(actor_data, data->actor_index));
        bool interrupted = false;

        if (TEST_BIT(FLAG(_object_type_weapon), object_get_type(data->object_index)))
        {
            object_datum * object = static_cast<object_datum *>(object_get(data->object_index));
            if (object->object.parent_object_index != NONE &&
                object->object.parent_object_index != actor->meta.unit_index &&
                TEST_BIT(_object_type_mask_unit, object_get_type(object->object.parent_object_index)))
            {
                actor_set_object_interaction(data->actor_index, NONE);
                interrupted = true;
            }
        }

        if (actor->object_interaction_state == _actor_object_interaction_state_none)
        {
            if (interrupted)
            {
                actor_dialogue_event(data->actor_index, 94, data->object_index, NULL);
            }
            else
            {
                actor_dialogue_event(data->actor_index, 95, data->object_index, NULL);
            }
            b_done = true;
        }
    }

    return b_done;
}

void ai_directive_interact_handle_actor_deletion(long ai_directive_index, long actor_index)
{
    assert_decomp(ai_directive_index!=NONE, k_ai_directive_object_interact_file, 245);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_interact * data = ai_directive_get_data<ai_directive_interact>(directive);

    if (data->actor_index == actor_index)
    {
        actor_set_object_interaction(data->actor_index, NONE);
        data->actor_index = NONE;
    }
}

void ai_directive_interact_handle_object_deletion(long ai_directive_index, long object_index)
{
    assert_decomp(ai_directive_index!=NONE, k_ai_directive_object_interact_file, 264);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_interact * data = ai_directive_get_data<ai_directive_interact>(directive);

    if (data->object_index == object_index)
    {
        data->object_index = NONE;
        if (data->actor_index != NONE)
        {
            actor_set_object_interaction(data->actor_index, NONE);
        }
    }
}

/* ---------- private code */
