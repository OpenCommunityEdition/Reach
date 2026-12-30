#pragma once
#ifndef __SIMULATION_GAME_STATBORG_H__
#define __SIMULATION_GAME_STATBORG_H__

/* ---------- headers */

#include "omaha\simulation\simulation_type_collection.h"

/* ---------- constants */

enum
{
    k_statborg_indices_count = 24,
    k_statborg_index_bits = 5,
    k_simulation_game_statborg_stat_count = 3,
    k_simulation_game_statborg_update_final_flag = 3,
    k_simulation_game_statborg_update_flag_count = 4,
};

/* ---------- definitions */

struct s_simulation_game_statborg_creation_data
{
    long statborg_index;
};

struct s_simulation_game_statborg_state_data
{
    short stats[k_simulation_game_statborg_stat_count];
    bool final;
};

class c_simulation_game_statborg_entity_definition :
    public c_simulation_entity_definition
{
public:
    c_simulation_game_statborg_entity_definition(void) {}
    ~c_simulation_game_statborg_entity_definition(void) {}

    virtual e_simulation_entity_type entity_type(void) { return _simulation_entity_type_game_statborg; }
    virtual char const * entity_type_name(void) { return "game-engine-statborg"; }
    virtual long state_data_size(void) { return sizeof(s_simulation_game_statborg_state_data); }
    virtual long creation_data_size(void) { return sizeof(s_simulation_game_statborg_creation_data); }
    virtual long update_flag_count(void) { return k_simulation_game_statborg_update_flag_count; }
    virtual t_simulation_entity_update_mask initial_update_mask(void);
    virtual bool entity_replication_required_for_view_activation(s_simulation_entity const * entity);
    virtual bool entity_type_is_gameworld_object(void);
    virtual bool gameworld_attachment_valid(long simulation_object_glue_index);
    virtual bool entity_can_be_created(s_simulation_entity const * entity, s_simulation_view_telemetry_data const * telemetry_data);
    virtual void write_creation_description_to_string(s_simulation_entity const * entity, s_simulation_view_telemetry_data const * telemetry_data, long buffer_length, char * buffer);
    virtual void write_update_description_to_string(s_simulation_entity const * entity, s_entity_evaluate_update_inputs const * inputs, long buffer_length, char * buffer);
    virtual void entity_creation_encode(long creation_data_size, void const * creation_data, s_simulation_view_telemetry_data const * telemetry_data, c_bitstream * packet, bool encode_for_network);
    virtual bool entity_creation_decode(long creation_data_size, void * creation_data, c_bitstream * packet, bool decode_for_network);
    virtual bool entity_update_encode(s_entity_update_encode_data * encode_data);
    virtual bool entity_update_decode(s_entity_update_decode_data * decode_data);
    virtual bool entity_state_lossy_compare(void * state_data_a, void * state_data_b, long state_data_size);
    virtual bool entity_creation_lossy_compare(void * creation_data_a, void * creation_data_b, long creation_data_size);
    virtual void build_creation_data(long simulation_object_glue_index, long creation_data_size, void * creation_data);
    virtual bool build_baseline_state_data(long creation_data_size, void const * creation_data, long baseline_state_data_size, void * baseline_state_data);
    virtual bool build_updated_state_data(s_simulation_entity const * entity, t_simulation_entity_update_mask * update_mask, long update_state_data_size, void * update_state_data);
    virtual void rotate_entity_indices(s_simulation_entity const * entity);
    virtual void prepare_creation_data_for_gameworld(long creation_data_size, void * creation_data);
    virtual void prepare_state_data_for_gameworld(t_simulation_entity_update_mask update_mask, long state_data_size, void * state_data);
    virtual bool create_game_entity(long simulation_object_glue_index, long creation_data_size, void const * creation_data, t_simulation_entity_update_mask initial_update_mask, long initial_state_data_size, void const * initial_state_data);
    virtual bool update_game_entity(long simulation_object_glue_index, t_simulation_entity_update_mask update_mask, long update_state_data_size, void const * update_state_data);
    virtual bool delete_game_entity(long simulation_object_glue_index);
    virtual bool promote_game_entity_to_authority(long simulation_object_glue_index);

private:
    static long game_engine_get_statborg_index_by_simulation_object_glue_index(long simulation_object_glue_index);
};

/* ---------- prototypes */

/* ---------- globals */

extern c_simulation_game_statborg_entity_definition g_simulation_game_statborg_entity_definition;

/* ---------- public code */

#endif // __SIMULATION_GAME_STATBORG_H__

