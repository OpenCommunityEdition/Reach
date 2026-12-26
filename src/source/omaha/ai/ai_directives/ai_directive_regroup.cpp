/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\ai_directives\\ai_directive_regroup.cpp"

#include "omaha\ai\ai_directives\ai_directive_regroup.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\ai\actor_dialogue.h"
#include "omaha\ai\actor_firing_position.h"
#include "omaha\ai\actors.h"
#include "omaha\ai\ai_directive_manager.h"
#include "omaha\ai\ai_vehicles.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\fire_teams.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\objects.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

/* ---------- constants */

enum
{
    _dialogue_event_regroup = 96,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_ai_directive_program g_ai_directive_none =
{
    _ai_directive_none,
    NULL,
    ai_directive_none_activate,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
};

/* ---------- public code */

void ai_directive_none_activate(long ai_directive_index)
{
    assert_tag_debug_untracked_jul_11_2011(12, ai_directive_index!=NONE);

    ai_directive_datum * directive = DATUM_GET(ai_directive_data, ai_directive_datum, ai_directive_index);
    long leader_index = fire_team_get_leader_unit_index(directive->fire_team_index);
    if (leader_index != NONE)
    {
        actor_datum * actor = NULL;
        real_point3d leader_point;
        object_get_origin(leader_index, &leader_point);

        fire_team_actor_iterator iterator;
        fire_team_actor_iterator_new(&iterator, directive->fire_team_index);
        while ((actor = fire_team_actor_iterator_next(&iterator)) != NULL)
        {
            if (actor->attached_vehicle_index != NONE)
            {
                bool exit_vehicle = false;
                long parent_vehicle = object_get_ultimate_parent(actor->attached_vehicle_index);
                if (vehicle_get_type(parent_vehicle) == _vehicle_type_turret)
                {
                    exit_vehicle = true;
                }
                long controlling_unit_index = unit_get_ultimate_motion_control_unit_index(parent_vehicle);
                if (controlling_unit_index == NONE)
                {
                    exit_vehicle = true;
                }
                else if (controlling_unit_index != actor->meta.unit_index)
                {
                    if (unit_get_fire_team_index(controlling_unit_index) != directive->fire_team_index)
                    {
                        exit_vehicle = true;
                    }
                }
                real_point3d vehicle_pos;
                object_get_origin(parent_vehicle, &vehicle_pos);
                if (distance_squared3d(&leader_point, &vehicle_pos) < 25.0f || exit_vehicle)
                {
                    actor_attach_to_vehicle(iterator.actor_index, NONE, true);
                }
            }
            actor_suppress_combat(iterator.actor_index);
            actor_set_current_firing_position(iterator.actor_index, FP_REF_NONE);
        }

        {
            long leader_unit_index = fire_team_get_leader_unit_index(directive->fire_team_index);
            long closest_actor_index = fire_team_get_closest_actor_to_leader(directive->fire_team_index);
            if (closest_actor_index != NONE)
            {
                actor_dialogue_event(closest_actor_index, _dialogue_event_regroup, leader_unit_index, NULL);
            }
        }
    }
}

/* ---------- private code */
