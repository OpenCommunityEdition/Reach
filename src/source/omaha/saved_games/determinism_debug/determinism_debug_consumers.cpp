#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\determinism_debug\\determinism_debug_consumers.cpp"

/* ---------- headers */

#include "omaha\saved_games\determinism_debug\determinism_debug_consumers.h"
#include "omaha\ai\actor_dynamic_firing_position.h"
#include "omaha\ai\actor_moving_hints.h"
#include "omaha\ai\ai_fire_teams.h"
#include "omaha\ai\ai_flocks.h"
#include "omaha\ai\ai_globals.h"
#include "omaha\ai\ai_player.h"
#include "omaha\ai\ai_reference_frame.h"
#include "omaha\ai\clump.h"
#include "omaha\ai\joint_behavior.h"
#include "omaha\ai\props.h"
#include "omaha\ai\squads.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\objects\object_recycling.h"
#include "omaha\physics\collision_kd_hierarchy_internal.h"
#include "omaha\physics\collision_kd_hierarchy_types_internal.h"
#include "omaha\physics\water_physics.h"
#include "omaha\saved_games\determinism_debug\determinism_debug_consumer_ai.h"
#include "omaha\saved_games\determinism_debug\determinism_debug_consumer_effects.h"
#include "omaha\saved_games\determinism_debug\determinism_debug_consumer_lights.h"
#include "omaha\saved_games\determinism_debug\determinism_debug_consumer_objects.h"
#include "omaha\saved_games\determinism_debug\determinism_debug_consumer_players.h"
#include "omaha\saved_games\determinism_debug\determinism_debug_consumer_sound.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

extern c_game_state_consumer_datum_array<s_collision_hierarchy_node_header> g_game_state_collision_hierarchy_node_header;
extern c_game_state_consumer_datum_array<s_collision_hierarchy_element_header> g_game_state_collision_hierarchy_element_header;
extern c_game_state_consumer_datum_array<s_water_physics_cache> g_game_state_water_physics_cache;
extern c_game_state_consumer_lights g_game_state_light_datum;
extern c_game_state_consumer_datum_array<squad_datum> g_game_state_consumer_squads;
extern c_game_state_consumer_datum_array<squad_group_datum> g_game_state_consumer_squad_groups;
extern c_game_state_consumer_datum_array<prop_datum> g_game_state_consumer_props;
extern c_game_state_consumer_datum_array<prop_ref_datum> g_game_state_consumer_prop_refs;
extern c_game_state_consumer_datum_array<tracking_datum> g_game_state_consumer_tracking;
extern c_game_state_consumer_datum_array<joint_state_datum> g_game_state_consumer_joint_state;
extern c_game_state_consumer_datum_array<dynamic_firing_set_datum> g_game_state_consumer_dynamic_firing_points;
extern c_game_state_consumer_datum_array<clump_datum> g_game_state_consumer_clumps;
extern c_game_state_consumer_datum_array<s_recycling_group> g_game_state_consumer_recycling_groups;
extern c_game_state_consumer_generic<ai_reference_frame, 150> g_game_state_consumer_ai_reference_frame;
extern c_game_state_consumer_generic<s_ai_global_state, 1> g_game_state_consumer_ai_globals;
extern c_game_state_consumer_generic<ai_player_state, 4> g_game_state_consumer_ai_player_state_globals;
extern c_game_state_consumer_generic<s_player_control_globals_deterministic, 1> g_game_state_consumer_player_control_globals;
extern c_game_state_consumer_generic<unsigned char[28], 1> g_game_state_consumer_game_save_globals;
extern c_game_state_consumer_generic<unsigned char[2064], 1> g_game_state_consumer_damage_globals;
extern c_game_state_consumer_generic<unsigned char[636], 1> g_game_state_consumer_object_scheduler_globals;
extern c_game_state_consumer_generic<unsigned char[8], 1> g_game_state_consumer_havok_globals;
extern c_game_state_consumer_generic<unsigned char[392], 1> g_game_state_consumer_recycling_volumes;
extern c_game_state_consumer_generic<unsigned char[64], 1> g_game_state_consumer_cinematic_globals;
extern c_game_state_consumer_generic<unsigned char[6732], 1> g_game_state_consumer_cinematic_new_globals;
extern c_game_state_consumer_generic<unsigned char[21192], 1> g_game_state_consumer_cinematic_lights_globals;
extern c_game_state_consumer_datum_array<flock_datum> g_game_state_consumer_flocks;
extern c_game_state_consumer_datum_array<s_boid_datum> g_game_state_consumer_boids;
extern c_game_state_consumer_generic<unsigned char[252], 1> g_game_state_consumer_campaign_metagame_runtime_globals;
extern c_game_state_consumer_effects g_game_state_consumer_effects;
extern c_game_state_consumer_events g_game_state_consumer_events;
extern c_game_state_consumer_effect_locations g_game_state_consumer_effect_locations;
extern c_game_state_consumer_objects g_game_state_consumer_objects;
extern c_game_state_consumer_players g_game_state_consumer_players;
extern c_game_state_consumer_actors g_game_state_consumer_actors;
extern c_game_state_consumer_command_scripts g_game_state_consumer_command_scripts;
extern c_game_state_consumer_hs_threads g_game_state_consumer_hs_threads;
extern c_game_state_consumer_vocalization_records g_game_state_consumer_vocalization_records;
extern c_game_state_consumer_game_sound_scripted_impulses g_game_state_consumer_game_sound_scripted_impulses;

s_game_state_consumer_registration_item g_game_state_consumer_registration_list[] =
{
    { "object", &g_game_state_consumer_objects },
    { "object schedule globals", &g_game_state_consumer_object_scheduler_globals },
    { "recycling_volumes", &g_game_state_consumer_recycling_volumes },
    { "recycling_group", &g_game_state_consumer_recycling_groups },
    { "players", &g_game_state_consumer_players },
    { "player control globals deterministic", &g_game_state_consumer_player_control_globals },
    { "actor", &g_game_state_consumer_actors },
    { "squad", &g_game_state_consumer_squads },
    { "squad group", &g_game_state_consumer_squad_groups },
    { "prop", &g_game_state_consumer_props },
    { "prop_ref", &g_game_state_consumer_prop_refs },
    { "tracking", &g_game_state_consumer_tracking },
    { "joint state", &g_game_state_consumer_joint_state },
    { "dynamic firing points", &g_game_state_consumer_dynamic_firing_points },
    { "clump", &g_game_state_consumer_clumps },
    { "vocalization records", &g_game_state_consumer_vocalization_records },
    { "command scripts", &g_game_state_consumer_command_scripts },
    { "flocks", &g_game_state_consumer_flocks },
    { "boids", &g_game_state_consumer_boids },
    { "ai_reference_frame", &g_game_state_consumer_ai_reference_frame },
    { "ai globals", &g_game_state_consumer_ai_globals },
    { "ai player state globals", &g_game_state_consumer_ai_player_state_globals },
    { "effect", &g_game_state_consumer_effects },
    { "effect event", &g_game_state_consumer_events },
    { "effect location", &g_game_state_consumer_effect_locations },
    { "det hs thread", &g_game_state_consumer_hs_threads },
    { "game sound scripted impulses", &g_game_state_consumer_game_sound_scripted_impulses },
    { "game save globals", &g_game_state_consumer_game_save_globals },
    { "damage globals", &g_game_state_consumer_damage_globals },
    { "havok gamestate", &g_game_state_consumer_havok_globals },
    { "lights", &g_game_state_light_datum },
    { "collision hierarchy node headers", &g_game_state_collision_hierarchy_node_header },
    { "collision hierarchy element headers", &g_game_state_collision_hierarchy_element_header },
    { "water physics cache", &g_game_state_water_physics_cache },
    { "cinematic globals", &g_game_state_consumer_cinematic_globals },
    { "cinematic new globals", &g_game_state_consumer_cinematic_new_globals },
    { "campaign meta-game globals", &g_game_state_consumer_campaign_metagame_runtime_globals },
    { "cinematic light globals", &g_game_state_consumer_cinematic_lights_globals },
};

long k_game_state_consumer_registration_list_count = NUMBEROF(g_game_state_consumer_registration_list);

c_game_state_consumer_datum_array<s_collision_hierarchy_node_header> g_game_state_collision_hierarchy_node_header;
c_game_state_consumer_datum_array<s_collision_hierarchy_element_header> g_game_state_collision_hierarchy_element_header;
c_game_state_consumer_datum_array<s_water_physics_cache> g_game_state_water_physics_cache;
c_game_state_consumer_lights g_game_state_light_datum;
c_game_state_consumer_datum_array<squad_datum> g_game_state_consumer_squads;
c_game_state_consumer_datum_array<squad_group_datum> g_game_state_consumer_squad_groups;
c_game_state_consumer_datum_array<prop_datum> g_game_state_consumer_props;
c_game_state_consumer_datum_array<prop_ref_datum> g_game_state_consumer_prop_refs;
c_game_state_consumer_datum_array<tracking_datum> g_game_state_consumer_tracking;
c_game_state_consumer_datum_array<joint_state_datum> g_game_state_consumer_joint_state;
c_game_state_consumer_datum_array<dynamic_firing_set_datum> g_game_state_consumer_dynamic_firing_points;
c_game_state_consumer_datum_array<clump_datum> g_game_state_consumer_clumps;
c_game_state_consumer_datum_array<s_recycling_group> g_game_state_consumer_recycling_groups;
c_game_state_consumer_generic<ai_reference_frame, 150> g_game_state_consumer_ai_reference_frame;
c_game_state_consumer_generic<s_ai_global_state, 1> g_game_state_consumer_ai_globals;
c_game_state_consumer_generic<ai_player_state, 4> g_game_state_consumer_ai_player_state_globals;
c_game_state_consumer_generic<s_player_control_globals_deterministic, 1> g_game_state_consumer_player_control_globals;
c_game_state_consumer_generic<unsigned char[28], 1> g_game_state_consumer_game_save_globals;
c_game_state_consumer_generic<unsigned char[2064], 1> g_game_state_consumer_damage_globals;
c_game_state_consumer_generic<unsigned char[636], 1> g_game_state_consumer_object_scheduler_globals;
c_game_state_consumer_generic<unsigned char[8], 1> g_game_state_consumer_havok_globals;
c_game_state_consumer_generic<unsigned char[392], 1> g_game_state_consumer_recycling_volumes;
c_game_state_consumer_generic<unsigned char[64], 1> g_game_state_consumer_cinematic_globals;
c_game_state_consumer_generic<unsigned char[6732], 1> g_game_state_consumer_cinematic_new_globals;
c_game_state_consumer_generic<unsigned char[21192], 1> g_game_state_consumer_cinematic_lights_globals;
c_game_state_consumer_datum_array<flock_datum> g_game_state_consumer_flocks;
c_game_state_consumer_datum_array<s_boid_datum> g_game_state_consumer_boids;
c_game_state_consumer_generic<unsigned char[252], 1> g_game_state_consumer_campaign_metagame_runtime_globals;
c_game_state_consumer_effects g_game_state_consumer_effects;
c_game_state_consumer_events g_game_state_consumer_events;
c_game_state_consumer_effect_locations g_game_state_consumer_effect_locations;
c_game_state_consumer_objects g_game_state_consumer_objects;
c_game_state_consumer_players g_game_state_consumer_players;
c_game_state_consumer_actors g_game_state_consumer_actors;
c_game_state_consumer_command_scripts g_game_state_consumer_command_scripts;
c_game_state_consumer_hs_threads g_game_state_consumer_hs_threads;
c_game_state_consumer_vocalization_records g_game_state_consumer_vocalization_records;
c_game_state_consumer_game_sound_scripted_impulses g_game_state_consumer_game_sound_scripted_impulses;

/* ---------- public code */

/* ---------- private code */
