/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\ai\actors.h"
#include "omaha\ai\actor_dialogue.h"
#include "omaha\ai\ai_directive_manager.h"
#include "omaha\ai\ai_fire_teams.h"
#include "omaha\ai\ai_vehicles.h"
#include "omaha\ai\ai_directives\ai_directive_enter_vehicle.h"
#include "omaha\game\fire_teams.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\objects.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_ai_directive_program g_ai_directive_enter_vehicle =
{
    _ai_directive_enter_vehicle,
    ai_directive_enter_vehicle_evaluate,
    ai_directive_enter_vehicle_activate,
    ai_directive_enter_vehicle_deactivate,
    ai_directive_enter_vehicle_handle_deleted_actor,
    ai_directive_enter_vehicle_handle_deleted_object,
    ai_directive_enter_vehicle_directive_match,
    ai_directive_enter_vehicle_finished,
};

/* ---------- public code */

void ai_directive_score_actors_for_seat(long ai_directive_index, short seat_index, long vehicle_index)
{
    real_point3d vehicle_position;
    assert_decomp(ai_directive_index!=NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_enter_vehicle.cpp", 15);
    ai_directive_datum * ai_directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
    assert_decomp(ai_directive->fire_team_index!=NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_enter_vehicle.cpp", 19);

    object_get_origin(vehicle_index, &vehicle_position);
    ai_directive_scoring_begin(ai_directive_index);

    long vehicle_root;
    actor_datum * current_actor = NULL;
    vehicle_root = ai_get_root_vehicle(vehicle_index);
    fire_team_actor_iterator iterator;
    fire_team_actor_iterator_new(&iterator, ai_directive->fire_team_index);
    while ((current_actor = fire_team_actor_iterator_next(&iterator)) != NULL)
    {
        float score = k_real_min;
        if (ai_vehicle_desirable(iterator.actor_index, vehicle_root, false, false))
        {
            float distance = distance3d(&current_actor->position, &vehicle_position);
            score = ai_unit_get_seat_score(current_actor->unit_index, vehicle_index, seat_index, distance, false);
        }
        ai_directive_score_actor(ai_directive_index, iterator.actor_index, score);
    }

    ai_directive_scoring_end(ai_directive_index);
}

void ai_directive_enter_vehicle_evaluate(long ai_directive_index, fire_team_directive_data const * directive_data)
{
    assert_decomp(directive_data->target_object_index!=NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_enter_vehicle.cpp", 52);
    assert_decomp(ai_directive_index!=NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_enter_vehicle.cpp", 53);

    ai_directive_datum * ai_directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
    long seat_index = directive_data->seat_index;
    if (seat_index != NONE)
    {
        if (!ai_directive_has_been_scored(ai_directive_index))
        {
            ai_directive_score_actors_for_seat(ai_directive_index, static_cast<short>(seat_index), directive_data->target_object_index);
        }

        ai_directive_vehicle * vehicle_directive = ai_directive_get_data<ai_directive_vehicle>(ai_directive);
        long actor_index = ai_directive_get_next_scored_actor(ai_directive_index);
        if (actor_index != NONE)
        {
            vehicle_directive->seat_index = static_cast<short>(seat_index);
            vehicle_directive->unit_index = directive_data->target_object_index;
            vehicle_directive->actor_index = actor_index;
        }
        else
        {
            vehicle_directive->seat_index = NONE;
            vehicle_directive->unit_index = directive_data->target_object_index;
            vehicle_directive->actor_index = NONE;
        }
    }
    else
    {
        ai_directive_vehicle * vehicle_directive = ai_directive_get_data<ai_directive_vehicle>(ai_directive);
        vehicle_directive->actor_index = NONE;
        vehicle_directive->seat_index = NONE;
        vehicle_directive->unit_index = directive_data->target_object_index;
    }
}

void ai_directive_enter_vehicle_activate(long ai_directive_index)
{
    assert_decomp(ai_directive_index!=NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_enter_vehicle.cpp", 98);
    ai_directive_datum * ai_directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
    ai_directive_vehicle * vehicle_directive = ai_directive_get_data<ai_directive_vehicle>(ai_directive);

    if (vehicle_directive->unit_index != NONE)
    {
        long root_vehicle_index = ai_get_root_vehicle(vehicle_directive->unit_index);
        if (vehicle_directive->actor_index != NONE && datum_try_and_get(actor_data, vehicle_directive->actor_index) != NULL)
        {
            assert_decomp(vehicle_directive->seat_index!=NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_enter_vehicle.cpp", 110);
            assert_decomp(vehicle_directive->unit_index!=NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_enter_vehicle.cpp", 111);
            actor_attach_to_vehicle(vehicle_directive->actor_index, root_vehicle_index, true);
            actor_attach_to_seat(vehicle_directive->actor_index, vehicle_directive->unit_index, vehicle_directive->seat_index, 0.0f, true);
            actor_dialogue_event(vehicle_directive->actor_index, 92, NONE, NULL);
        }
        else
        {
            bool any_attached = false;
            actor_datum * actor = NULL;
            fire_team_actor_iterator iterator;
            fire_team_actor_iterator_new(&iterator, ai_directive->fire_team_index);
            while ((actor = fire_team_actor_iterator_next(&iterator)) != NULL)
            {
                if (ai_vehicle_desirable(iterator.actor_index, root_vehicle_index, false, false))
                {
                    actor_attach_to_vehicle(iterator.actor_index, root_vehicle_index, true);
                    any_attached = true;
                }
            }

            long closest_actor_index = fire_team_get_closest_actor_to_leader(ai_directive->fire_team_index);
            if (closest_actor_index != NONE)
            {
                if (any_attached)
                {
                    actor_dialogue_event(closest_actor_index, 92, NONE, NULL);
                }
                else
                {
                    actor_dialogue_event(closest_actor_index, 93, NONE, NULL);
                }
            }
        }

        if (root_vehicle_index != NONE)
        {
            object_datum * vehicle = static_cast<object_datum *>(object_get_and_verify_type(root_vehicle_index, _object_type_mask_vehicle));
            vehicle->object.ai_flags.set(_object_ai_flag_reserved_bit, true);
        }
    }
}

void ai_directive_enter_vehicle_deactivate(long ai_directive_index, e_ai_directive_types next_directive_type)
{
    assert_decomp(ai_directive_index!=NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_enter_vehicle.cpp", 175);
    ai_directive_datum * ai_directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
    ai_directive_vehicle * vehicle_directive = ai_directive_get_data<ai_directive_vehicle>(ai_directive);

    if (vehicle_directive->unit_index != NONE)
    {
        long root_vehicle_index = ai_get_root_vehicle(vehicle_directive->unit_index);
        if (root_vehicle_index != NONE)
        {
            object_datum * vehicle = static_cast<object_datum *>(object_get_and_verify_type(root_vehicle_index, _object_type_mask_vehicle));
            vehicle->object.ai_flags.set(_object_ai_flag_reserved_bit, true);
        }

        bool clear_all = false;
        if (next_directive_type == _ai_directive_interact)
        {
            clear_all = true;
        }

        actor_datum * actor = NULL;
        fire_team_actor_iterator iterator;
        fire_team_actor_iterator_new(&iterator, ai_directive->fire_team_index);
        while ((actor = fire_team_actor_iterator_next(&iterator)) != NULL)
        {
            if (actor->attached_vehicle_index == NONE || clear_all)
            {
                actor_attach_to_vehicle(iterator.actor_index, NONE, true);
            }
        }
    }
}

bool ai_directive_enter_vehicle_directive_match(long ai_directive_index, fire_team_directive_data const * directive_data)
{
    bool match = true;
    assert_decomp(ai_directive_index!=NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_enter_vehicle.cpp", 219);
    ai_directive_datum * ai_directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
    ai_directive_vehicle * vehicle_directive = ai_directive_get_data<ai_directive_vehicle>(ai_directive);

    match = match && vehicle_directive->unit_index == directive_data->target_object_index;
    match = match && vehicle_directive->seat_index == directive_data->seat_index;
    return match;
}

void ai_directive_enter_vehicle_handle_deleted_object(long ai_directive_index, long object_index)
{
    assert_decomp(ai_directive_index!=NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_enter_vehicle.cpp", 235);
    ai_directive_datum * ai_directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
    ai_directive_vehicle * vehicle_directive = ai_directive_get_data<ai_directive_vehicle>(ai_directive);

    if (vehicle_directive->unit_index == object_index)
    {
        vehicle_directive->unit_index = NONE;
    }
}

void ai_directive_enter_vehicle_handle_deleted_actor(long ai_directive_index, long actor_index)
{
    assert_decomp(ai_directive_index!=NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_enter_vehicle.cpp", 251);
    ai_directive_datum * ai_directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
    ai_directive_vehicle * vehicle_directive = ai_directive_get_data<ai_directive_vehicle>(ai_directive);

    if (vehicle_directive->actor_index == actor_index)
    {
        vehicle_directive->actor_index = NONE;
        vehicle_directive->seat_index = NONE;
    }
}

bool ai_directive_enter_vehicle_finished(long ai_directive_index)
{
    bool finished = true;
    long actor_index = NONE;
    assert_decomp(ai_directive_index!=NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_enter_vehicle.cpp", 268);
    ai_directive_datum * ai_directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
    ai_directive_vehicle * vehicle_directive = ai_directive_get_data<ai_directive_vehicle>(ai_directive);

    if (vehicle_directive->unit_index != NONE)
    {
        actor_datum * actor = NULL;
        fire_team_actor_iterator iterator;
        fire_team_actor_iterator_new(&iterator, ai_directive->fire_team_index);
        while ((actor = fire_team_actor_iterator_next(&iterator)) != NULL)
        {
            bool in_vehicle = actor->attached_vehicle_index == ai_get_root_vehicle(vehicle_directive->unit_index);
            finished &= (in_vehicle || actor->m_unknown_578 == NONE);
            if (in_vehicle && actor_index == NONE)
            {
                actor_index = iterator.actor_index;
            }
        }

        if (finished)
        {
            long root_vehicle_index = ai_get_root_vehicle(vehicle_directive->unit_index);
            if (root_vehicle_index != NONE)
            {
                object_datum * vehicle = static_cast<object_datum *>(object_get_and_verify_type(root_vehicle_index, _object_type_mask_vehicle));
                bool reserve = actor_index != NONE;
                vehicle->object.ai_flags.set(_object_ai_flag_reserved_bit, reserve);
            }

            if (actor_index != NONE)
            {
                actor_dialogue_event(actor_index, 95, root_vehicle_index, NULL);
            }
            else
            {
                long closest_actor_index = fire_team_get_closest_actor_to_leader(ai_directive->fire_team_index);
                if (closest_actor_index != NONE)
                {
                    actor_dialogue_event(closest_actor_index, 94, root_vehicle_index, NULL);
                }
            }
        }
    }

    return finished;
}
