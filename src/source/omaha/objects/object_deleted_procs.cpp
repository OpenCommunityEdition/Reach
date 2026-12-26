/* ---------- headers */

#include "omaha\objects\object_deleted_procs.h"

#include "omaha\ai\actor_moving_hints.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\game\cheats.h"
#include "omaha\game\fire_teams.h"
#include "omaha\game\game_engine_notifications.h"
#include "omaha\game\game_laser_designation.h"

/* ---------- prototypes */

extern void objects_handle_deleted_object(long object_index);
extern void lights_handle_deleted_object(long object_index);
extern void ai_handle_deleted_object(long object_index);
extern void players_handle_deleted_object(long object_index);
extern void first_person_weapons_handle_deleted_object(long object_index);
extern void hs_handle_deleted_object(long object_index);
extern void effects_handle_deleted_object(long object_index);
extern void object_recycling_group_remove_object(long object_index);
extern void director_handle_deleted_object(long object_index);
extern void damage_acceleration_queue_handle_deleted_object(long object_index);
extern void sync_action_handle_deleted_object(long object_index);
extern void game_allegiance_handle_deleted_object(long object_index);
extern void player_effect_handle_deleted_object(long object_index);

/* ---------- globals */

void (*object_deleted_procs[])(long) =
{
    objects_handle_deleted_object,
    lights_handle_deleted_object,
    ai_handle_deleted_object,
    players_handle_deleted_object,
    first_person_weapons_handle_deleted_object,
    game_engine_handle_deleted_object,
    hs_handle_deleted_object,
    effects_handle_deleted_object,
    object_recycling_group_remove_object,
    director_handle_deleted_object,
    damage_acceleration_queue_handle_deleted_object,
    fire_teams_handle_deleted_object,
    laser_designation_handle_deleted_object,
    sync_action_handle_deleted_object,
    game_allegiance_handle_deleted_object,
    player_effect_handle_deleted_object,
    cheats_handle_deleted_object
};

/* ---------- public code */

void object_deleted_procs_call(long object_index)
{
    for (unsigned long proc_index = 0; proc_index < sizeof(object_deleted_procs) / sizeof(object_deleted_procs[0]); ++proc_index)
    {
        object_deleted_procs[proc_index](object_index);
    }
}
