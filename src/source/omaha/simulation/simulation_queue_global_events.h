#pragma once
#ifndef __SIMULATION_QUEUE_GLOBAL_EVENTS_H__
#define __SIMULATION_QUEUE_GLOBAL_EVENTS_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\game_results.h"
#include "omaha\game\game_statborg.h"
#include "omaha\game\players.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_simulation_queue_game_global_event_type
{
    _simulation_queue_game_global_event_type_none = -1,
    _simulation_queue_game_global_event_type_claim_authority_gameworld = 0,
    _simulation_queue_game_global_event_type_game_won = 1,
    _simulation_queue_game_global_event_type_revert_map = 2,
    _simulation_queue_game_global_event_type_reset_map = 3,
    _simulation_queue_game_global_event_type_save_and_exit = 4,
    _simulation_queue_game_global_event_type_reset_complete = 5,
    _simulation_queue_game_global_event_type_reset_initiate = 6,
    _simulation_queue_game_global_event_type_going_active = 7,
    k_simulation_queue_game_global_event_type_count = 8
};

enum e_simulation_queue_game_global_bookkeeping_event_type
{
    _simulation_queue_game_global_bookkeeping_event_type_distributed_server = 0,
    _simulation_queue_game_global_bookkeeping_event_type_distributed_client = 1,
    k_simulation_queue_game_global_bookkeeping_event_type_count = 2
};

enum e_simulation_queue_player_event_type
{
    _simulation_queue_player_event_type_set_activation = 0,
    _simulation_queue_player_event_type_betrayal_boot = 1,
    k_simulation_queue_player_event_type_count = 2
};

/* ---------- definitions */

enum e_simulation_queue_element_type;
class c_simulation_queue_element;
struct simulation_player_update;
class c_sandbox_action;
struct s_simulation_queue_object_glue_clear_data;

struct s_simulation_queue_claim_authority_gameworld_event_data
{
    s_game_results_game_engine_snapshot game_engine_snapshot;
    s_game_statborg_game_results_snapshot statborg_snapshot;
    bool game_won;
};

struct s_simulation_queue_player_event_data
{
    e_simulation_queue_player_event_type event_type;
    long absolute_player_index;
    union
    {
        bool active;
        long boot_target_absolute_player_index;
    };
};

struct s_simulation_queue_script_event_data
{
    c_static_string<256> file_name;
    c_static_string<256> expression;
    e_event_level event_level;
};

struct s_simulation_queue_coop_spawn_event_data
{
    long absolute_player_index;
    long respawn_target_absolute_player_index;
    real_point3d desired_respawn_position;
    vector3d desired_respawn_facing;
    bool force_respawn;
};

struct s_simulation_queue_player_loadout_event_data
{
    long absolute_player_index;
    long loadout_index;
};

struct s_simulation_queue_synchronous_migration_event_data
{
    s_machine_identifier host_machine_id;
};

/* ---------- prototypes */

extern void simulation_queue_game_global_event_insert_or_send(e_simulation_queue_game_global_event_type game_global_event_type);
extern bool simulation_queue_game_global_event_encode(e_simulation_queue_game_global_event_type game_global_event_type, unsigned char const * event_data, long event_data_bytes, unsigned char * encoded_data, long encoded_data_size, long * out_encoded_size);
extern void simulation_queue_game_global_event_insert(e_simulation_queue_game_global_event_type game_global_event_type);
extern void simulation_queue_game_global_event_insert_internal(e_simulation_queue_game_global_event_type game_global_event_type, unsigned char const * event_data, long event_data_bytes);
extern void simulation_queue_claim_authority_gameworld_insert(s_game_results_game_engine_snapshot const * game_engine_snapshot, s_game_statborg_game_results_snapshot const * statborg_snapshot, bool game_won);
extern void simulation_queue_game_global_event_apply(c_simulation_queue_element const * element);
extern bool simulation_queue_game_global_event_requires_cutoff(c_simulation_queue_element const * element);
extern bool simulation_queue_game_global_event_cannot_be_reordered(c_simulation_queue_element const * element);
extern void simulation_queue_game_global_bookkeeping_event_insert(e_simulation_queue_game_global_bookkeeping_event_type bookkeeping_event_type);
extern void simulation_queue_game_global_bookkeeping_event_apply(c_simulation_queue_element const * element);
extern void simulation_queue_player_event_insert(s_simulation_queue_player_event_data const * event_data);
extern bool encode_player_event(s_simulation_queue_player_event_data const * event_data, unsigned char * const encoded_data, long * out_encoded_size);
extern void simulation_queue_player_event_insert_or_send(s_simulation_queue_player_event_data const * event_data);
extern void simulation_queue_player_event_apply(c_simulation_queue_element const * element);
extern void simulation_queue_player_update_insert(simulation_player_update const * player_update);
extern void simulation_queue_player_update_apply(c_simulation_queue_element const * element);
extern void simulation_queue_sandbox_event_insert(c_sandbox_action const * event_data);
extern void simulation_queue_sandbox_event_apply(c_simulation_queue_element const * element);
extern void simulation_queue_object_glue_delete_insert(s_simulation_queue_object_glue_clear_data const * object_glue_clear_data);
extern void simulation_queue_object_glue_delete_apply(c_simulation_queue_element const * element);
extern void simulation_queue_script_event_insert_or_send(s_simulation_queue_script_event_data const * event_data);
extern void simulation_queue_script_event_insert(unsigned char * encoded_data, long encoded_size);
extern void simulation_queue_script_event_apply(c_simulation_queue_element const * element);
extern void simulation_queue_coop_spawn_event_insert_or_send(s_simulation_queue_coop_spawn_event_data const * event_data);
extern void simulation_queue_coop_spawn_event_apply(c_simulation_queue_element const * element);
extern void simulation_queue_player_loadout_event_insert_or_send(s_simulation_queue_player_loadout_event_data const * event_data);
extern void simulation_queue_player_loadout_event_apply(c_simulation_queue_element const * element);
extern void simulation_queue_synchronous_migration_event_insert(s_simulation_queue_synchronous_migration_event_data const * event_data);
extern void simulation_queue_synchronous_migration_event_apply(c_simulation_queue_element const * element);
extern void simulation_queue_player_event_apply_set_activation(long player_index, bool active);
extern void simulation_queue_player_event_apply_betrayal_boot(long player_index, long boot_target_player_index);
extern void simulation_queue_insert_encoded_element(e_simulation_queue_element_type element_type, unsigned char * encoded_data, long encoded_size);
extern void simulation_queue_insert_or_send_encoded_element(e_simulation_queue_element_type element_type, unsigned char * encoded_data, long encoded_size);

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_QUEUE_GLOBAL_EVENTS_H__
