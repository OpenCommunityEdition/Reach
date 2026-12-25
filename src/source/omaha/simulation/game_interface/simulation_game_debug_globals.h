#pragma once
#ifndef __SIMULATION_GAME_DEBUG_GLOBALS_H__
#define __SIMULATION_GAME_DEBUG_GLOBALS_H__

/* ---------- headers */

#include "omaha\simulation\simulation_debug_globals.h"
#include "omaha\simulation\simulation_type_collection.h"

/* ---------- constants */

/* ---------- definitions */

struct s_simulation_debug_globals_state_data
{
    e_network_rough_quality host_framerate_quality; // 0x0
    s_simulation_player_basic_scoreboard_metrics player_basic_scoreboard_metrics[k_simulation_debug_globals_player_count]; // 0x4
    s_simulation_player_network_metrics player_network_metrics[k_simulation_debug_globals_player_count]; // 0x44
};

class c_simulation_debug_globals_entity_definition : public c_simulation_entity_definition
{
public:
    c_simulation_debug_globals_entity_definition(void)
    {
    }

    ~c_simulation_debug_globals_entity_definition(void)
    {
    }

    virtual e_simulation_entity_type entity_type(void);
    virtual char const * entity_type_name(void);
    virtual long state_data_size(void);
    virtual long creation_data_size(void);
    virtual long update_flag_count(void);
    virtual t_simulation_entity_update_mask initial_update_mask(void);
    virtual bool entity_replication_required_for_view_activation(s_simulation_entity const * entity);
    virtual bool entity_type_is_gameworld_object(void);
    virtual bool gameworld_attachment_valid(long simulation_object_glue_index);
    virtual bool entity_can_be_created(s_simulation_entity const * entity, s_simulation_view_telemetry_data const * telemetry_data);
    virtual void write_creation_description_to_string(s_simulation_entity const * entity, s_simulation_view_telemetry_data const * telemetry_data, long buffer_size, char * buffer);
    virtual void write_update_description_to_string(s_simulation_entity const * entity, s_entity_evaluate_update_inputs const * inputs, long buffer_size, char * buffer);
    virtual void prepare_creation_data_for_gameworld(long creation_data_size, void * creation_data);
    virtual void prepare_state_data_for_gameworld(t_simulation_entity_update_mask update_mask, long state_data_size, void * state_data);
    virtual void entity_creation_encode(long creation_data_size, void const * creation_data, s_simulation_view_telemetry_data const * telemetry_data, c_bitstream * packet, bool unknown_bool);
    virtual bool entity_creation_decode(long creation_data_size, void * creation_data, c_bitstream * packet, bool unknown_bool);
    virtual bool entity_update_encode(s_entity_update_encode_data * encode_data);
    virtual bool entity_update_decode(s_entity_update_decode_data * decode_data);
    virtual bool entity_state_lossy_compare(void * state_a, void * state_b, long size);
    virtual bool entity_creation_lossy_compare(void * creation_a, void * creation_b, long size);
    virtual void build_creation_data(long simulation_object_glue_index, long creation_data_size, void * creation_data);
    virtual bool build_baseline_state_data(long creation_data_size, void const * creation_data, long baseline_state_data_size, void * baseline_state_data);
    virtual bool build_updated_state_data(s_simulation_entity const * entity, t_simulation_entity_update_mask * update_mask, long update_state_data_size, void * update_state_data);
    virtual void rotate_entity_indices(s_simulation_entity const * entity);
    virtual bool create_game_entity(long simulation_object_glue_index, long creation_data_size, void const * creation_data, t_simulation_entity_update_mask initial_update_mask, long initial_state_data_size, void const * initial_state_data);
    virtual bool update_game_entity(long simulation_object_glue_index, t_simulation_entity_update_mask update_mask, long update_state_data_size, void const * update_state_data);
    virtual bool delete_game_entity(long simulation_object_glue_index);
    virtual bool promote_game_entity_to_authority(long simulation_object_glue_index);
};

/* ---------- prototypes */

extern void sanitize_player_network_metrics_for_encoding(s_simulation_player_network_metrics * network_metrics);

/* ---------- globals */

extern c_simulation_debug_globals_entity_definition g_simulation_debug_globals_entity_definition;

/* ---------- public code */

#endif // __SIMULATION_GAME_DEBUG_GLOBALS_H__
