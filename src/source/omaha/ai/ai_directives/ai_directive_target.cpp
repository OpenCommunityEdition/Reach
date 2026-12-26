/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_target.cpp"

#include "omaha\ai\ai_directives\ai_directive_target.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\ai\actor_dialogue.h"
#include "omaha\ai\actors.h"
#include "omaha\ai\ai_directive_manager.h"
#include "omaha\ai\ai_script.h"
#include "omaha\ai\props.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\fire_teams.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\objects.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_ai_directive_program g_ai_directive_target =
{
    _ai_directive_target,
    ai_directive_target_evaluate,
    ai_directive_target_activate,
    ai_directive_target_deactivate,
    ai_directive_target_handle_actor_deletion,
    NULL,
    ai_directive_target_data_match,
    NULL
};

/* ---------- public code */

void ai_directive_target_evaluate(long ai_directive_index, fire_team_directive_data const * directive_data)
{
    assert_tag_debug_untracked_jul_11_2011(15, directive_data->target_object_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(16, ai_directive_index!=NONE);

    long ai_actor_index = NONE;
    long ai_squad_index = NONE;

    ai_directive_datum * directive_datum = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_target * target = ai_directive_get_data<ai_directive_target>(directive_datum);

    if ((FLAG(object_get_type(directive_data->target_object_index)) & _object_type_mask_unit) != 0)
    {
        unit_datum * target_unit = static_cast<unit_datum *>(object_get_and_verify_type(directive_data->target_object_index, _object_type_mask_unit));
        long target_actor_index = NONE;

        if (target_unit->unit.actor_index != NONE)
        {
            target_actor_index = target_unit->unit.actor_index;
        }
        else if ((FLAG(object_get_type(directive_data->target_object_index)) & _object_type_mask_vehicle) != 0)
        {
            c_multi_unit_passenger_iterator passenger_iterator;
            passenger_iterator.begin(directive_data->target_object_index);
            while (passenger_iterator.next())
            {
                unit_datum * passenger_unit = static_cast<unit_datum *>(object_get_and_verify_type(passenger_iterator.m_passenger_unit_index, _object_type_mask_unit));
                if (passenger_unit->unit.actor_index != NONE)
                {
                    target_actor_index = passenger_unit->unit.actor_index;
                    break;
                }
            }
        }

        ai_actor_index = (target_actor_index & 0x1FFFFFFF) | (_ai_index_actor << 29);

        if (target_actor_index != NONE)
        {
            actor_datum * target_actor = static_cast<actor_datum *>(datum_get(actor_data, target_actor_index));
            ai_squad_index = (target_actor->squad_index & 0xFFFF) | (_ai_index_squad << 29);
        }
    }

    if (ai_actor_index != NONE || ai_squad_index != NONE)
    {
        target->actor_ai_index = ai_actor_index;
        target->squad_ai_index = ai_squad_index;
    }
}

void ai_directive_target_activate(long ai_directive_index)
{
    assert_tag_debug_untracked_jul_11_2011(71, ai_directive_index!=NONE);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_target * target_data = ai_directive_get_data<ai_directive_target>(directive);

    if (target_data->actor_ai_index != NONE && directive->fire_team_index != NONE)
    {
        actor_datum * actor = NULL;
        long target_unit_index = NONE;

        long target_actor_index = ai_index_actor_get_actor_index(target_data->actor_ai_index);
        if (target_actor_index != NONE)
        {
            actor_datum * target_actor = static_cast<actor_datum *>(datum_get(actor_data, target_actor_index));
            target_unit_index = target_actor->unit_index;
        }

        fire_team_actor_iterator iterator;
        fire_team_actor_iterator_new(&iterator, directive->fire_team_index);
        while ((actor = fire_team_actor_iterator_next(&iterator)) != NULL)
        {
            actor->fire_team_target_squad = target_data->squad_ai_index;

            if (target_unit_index != NONE)
            {
                prop_perceive(iterator.actor_index, target_unit_index, 0, NONE, NONE, NONE);
            }

            actor_initiate_combat(iterator.actor_index);
        }

        long leader_unit_index = fire_team_get_leader_unit_index(directive->fire_team_index);
        object_get_origin(leader_unit_index, &target_data->leader_origin);

        if (target_unit_index != NONE)
        {
            long closest_actor_index = fire_team_get_closest_actor_to_leader(directive->fire_team_index);
            if (closest_actor_index != NONE)
            {
                if ((FLAG(object_get_type(target_unit_index)) & _object_type_mask_vehicle) != 0)
                {
                    actor_dialogue_event(closest_actor_index, 0x63, NONE, NULL);
                }
                else if ((FLAG(object_get_type(target_unit_index)) & _object_type_mask_biped) != 0)
                {
                    actor_dialogue_event(closest_actor_index, 0x64, NONE, NULL);
                }
            }
        }
    }
}

void ai_directive_target_deactivate(long ai_directive_index, e_ai_directive_types next_directive)
{
    assert_tag_debug_untracked_jul_11_2011(132, ai_directive_index!=NONE);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_target * target_data = ai_directive_get_data<ai_directive_target>(directive);

    if (target_data->squad_ai_index != NONE)
    {
        actor_datum * actor = NULL;

        if (directive->fire_team_index != NONE)
        {
            fire_team_actor_iterator iterator;
            fire_team_actor_iterator_new(&iterator, directive->fire_team_index);
            while ((actor = fire_team_actor_iterator_next(&iterator)) != NULL)
            {
                if (actor->fire_team_target_squad == target_data->squad_ai_index)
                {
                    actor->fire_team_target_squad = NONE;
                }
            }
        }
    }
}

void ai_directive_target_handle_actor_deletion(long ai_directive_index, long actor_index)
{
    assert_tag_debug_untracked_jul_11_2011(160, ai_directive_index!=NONE);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_target * target_data = ai_directive_get_data<ai_directive_target>(directive);

    if (target_data->actor_ai_index == ((actor_index & 0x1FFFFFFF) | (_ai_index_actor << 29)))
    {
        target_data->actor_ai_index = NONE;
    }
}

bool ai_directive_target_data_match(long ai_directive_index, fire_team_directive_data const * directive_data)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(178, ai_directive_index!=NONE);

    ai_directive_datum * directive = static_cast<ai_directive_datum *>(datum_get(ai_directive_data, ai_directive_index));
    ai_directive_target * target_data = ai_directive_get_data<ai_directive_target>(directive);

    if (directive_data->target_object_index != NONE &&
        (FLAG(object_get_type(directive_data->target_object_index)) & _object_type_mask_unit) != 0)
    {
        unit_datum * unit = static_cast<unit_datum *>(object_get_and_verify_type(directive_data->target_object_index, _object_type_mask_unit));
        long actor_ai_index = NONE;
        long squad_ai_index = NONE;

        if (unit->unit.actor_index != NONE)
        {
            actor_ai_index = (unit->unit.actor_index & 0x1FFFFFFF) | (_ai_index_actor << 29);

            actor_datum * target_actor = static_cast<actor_datum *>(datum_get(actor_data, unit->unit.actor_index));
            if (target_actor->squad_index != NONE)
            {
                squad_ai_index = (target_actor->squad_index & 0xFFFF) | (_ai_index_squad << 29);
            }

            if (actor_ai_index == target_data->actor_ai_index && squad_ai_index == target_data->squad_ai_index)
            {
                result = true;
            }
        }
        else if (target_data->actor_ai_index == NONE)
        {
            result = false;
        }
    }

    return result;
}
