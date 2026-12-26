#ifndef __SIMULATION_GAME_ENGINE_GLOBALS_H__
#define __SIMULATION_GAME_ENGINE_GLOBALS_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\game_constants.h"
#include "omaha\game\game_engine_timer.h"
#include "omaha\game\player_configuration.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\simulation\simulation_type_collection.h"

/* ---------- constants */

enum e_simulation_game_engine_update_flag
{
    _simulation_game_engine_update_team_mapping_bit = 0,
    _simulation_game_engine_update_team_shared_lives_bit = 1,
    _simulation_game_engine_update_current_state_bit = 2,
    _simulation_game_engine_update_game_finished_bit = 3,
    _simulation_game_engine_update_current_round_bit = 4,
    _simulation_game_engine_update_round_timer_bit = 5,
    _simulation_game_engine_update_sudden_death_timer_bit = 6,
    _simulation_game_engine_update_grace_period_timer_bit = 7,
    _simulation_game_engine_update_round_condition_flags_bit = 8,
    k_simulation_game_engine_update_flag_count = 9
};

enum e_simulation_game_engine_globals_update_flag
{
    _simulation_game_engine_globals_update_team_mapping_bit = 0,
    _simulation_game_engine_globals_update_team_shared_lives_bit = 1,
    _simulation_game_engine_globals_update_round_timer_bit = 5,
    _simulation_game_engine_globals_update_sudden_death_timer_bit = 6,
    _simulation_game_engine_globals_update_grace_period_timer_bit = 7,
    _simulation_game_engine_globals_update_megalo_low_priority_variables_bit = 9,
    _simulation_game_engine_globals_update_megalo_high_priority_variables_bit = 10,
    _simulation_game_engine_globals_update_megalo_first_widget_bit = 11
};

/* ---------- definitions */

struct s_game_engine_state_data
{
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> initial_teams; // 0x0
    c_flags<e_multiplayer_team_designator, unsigned short, k_multiplayer_team_designator_count> valid_team_designators; // 0x2
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> valid_teams; // 0x4
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> active_teams; // 0x6
    c_flags<e_multiplayer_team, unsigned short, k_multiplayer_team_count> ever_active_teams; // 0x8
    s_static_array<c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver>, k_multiplayer_team_count> team_index_to_team_designator; // 0xA
    char shared_team_lives[k_multiplayer_team_count]; // 0x12
    unsigned char current_state; // 0x1A
    unsigned char game_finished; // 0x1B
    short round_index; // 0x1C
    s_game_engine_timer_state_data round_timer; // 0x1E
    s_game_engine_timer_state_data sudden_death_timer; // 0x22
    s_game_engine_timer_state_data grace_period_timer; // 0x26
    unsigned char round_condition_flags; // 0x2A
};

class c_simulation_game_engine_globals_definition :
    public c_simulation_entity_definition
{
public:
    virtual long creation_data_size(void);
    virtual bool entity_replication_required_for_view_activation(s_simulation_entity const * entity);
    virtual bool entity_type_is_gameworld_object(void);
    virtual bool gameworld_attachment_valid(long object_index);
    virtual bool entity_can_be_created(s_simulation_entity const * entity, s_simulation_view_telemetry_data const * telemetry_data);
    virtual void write_creation_description_to_string(s_simulation_entity const * entity, s_simulation_view_telemetry_data const * telemetry_data, long buffer_size, char * buffer);
    virtual void entity_creation_encode(long creation_data_size, void const * creation_data, s_simulation_view_telemetry_data const * telemetry_data, c_bitstream * bitstream, bool use_entity_index);
    virtual bool entity_creation_decode(long creation_data_size, void * creation_data, c_bitstream * bitstream, bool use_entity_index);
    virtual bool entity_creation_lossy_compare(void * creation_a, void * creation_b, long size);
    virtual void build_creation_data(long simulation_object_glue_index, long creation_data_size, void * creation_data);
    virtual bool build_baseline_state_data(long creation_data_size, void const * creation_data, long state_data_size, void * state_data);
    virtual bool build_updated_state_data(s_simulation_entity const * entity, t_simulation_entity_update_mask * update_mask, long state_data_size, void * state_data);
    virtual void rotate_entity_indices(s_simulation_entity const * entity);
    virtual void prepare_creation_data_for_gameworld(long creation_data_size, void * creation_data);
    virtual void prepare_state_data_for_gameworld(t_simulation_entity_update_mask update_mask, long state_data_size, void * state_data);
    virtual bool create_game_entity(long simulation_object_glue_index, long creation_data_size, void const * creation_data, t_simulation_entity_update_mask initial_update_mask, long state_data_size, void const * state_data);
    virtual bool update_game_entity(long simulation_object_glue_index, t_simulation_entity_update_mask update_mask, long state_data_size, void const * state_data);
    virtual bool delete_game_entity(long simulation_object_glue_index);
    virtual bool promote_game_entity_to_authority(long simulation_object_glue_index);

    static void global_update_write_description_to_string(s_entity_evaluate_update_inputs const * inputs, long buffer_size, char * buffer);
    static bool global_update_encode(s_entity_update_encode_data * encode_data);
    static bool global_update_decode(s_entity_update_decode_data * decode_data);
    static bool global_state_compare(s_game_engine_state_data * state_a, s_game_engine_state_data * state_b);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_ENGINE_GLOBALS_H__

