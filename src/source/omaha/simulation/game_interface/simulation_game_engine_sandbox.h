#pragma once
#ifndef __SIMULATION_GAME_ENGINE_SANDBOX_H__
#define __SIMULATION_GAME_ENGINE_SANDBOX_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "networkinglib\simulation_game_object_index_state_data.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\simulation\game_interface\simulation_game_engine_custom.h"

/* ---------- constants */

enum e_simulation_sandbox_engine_update_flag
{
    _simulation_sandbox_update_player_roles_bit = k_simulation_custom_engine_update_flag_count,
    _simulation_sandbox_update_edited_object_ids_bit,
    _simulation_sandbox_update_budget_bit,
    _simulation_sandbox_update_megalo_running_bit,
    k_simulation_sandbox_engine_update_flag_count
};

/* ---------- definitions */

struct s_sandbox_engine_state_data
{
    s_custom_engine_state_data custom_state; // 0x0
    long spent_budget; // 0x19C
    c_flags_no_init<long, unsigned long, 16> player_roles; // 0x1A0
    s_static_array<c_simulation_object_index_state_data, 16> edited_object_ids; // 0x1A4
    bool megalo_running; // 0x224
};

class c_simulation_sandbox_engine_globals_definition :
    public c_simulation_custom_engine_globals_definition
{
public:
    static c_simulation_sandbox_engine_globals_definition & instance(void);

    virtual e_simulation_entity_type entity_type(void);
    virtual char const * entity_type_name(void);
    virtual long state_data_size(void);
    virtual long update_flag_count(void);
    virtual t_simulation_entity_update_mask initial_update_mask(void);
    virtual void write_update_description_to_string(s_simulation_entity const * entity, s_entity_evaluate_update_inputs const * inputs, long buffer_size, char * buffer);
    virtual bool entity_update_encode(s_entity_update_encode_data * encode_data);
    virtual bool entity_update_decode(s_entity_update_decode_data * decode_data);
    virtual bool entity_state_lossy_compare(void * state_a, void * state_b, long size);
    virtual void rotate_entity_indices(s_simulation_entity const * entity);
    virtual void prepare_state_data_for_gameworld(t_simulation_entity_update_mask update_mask, long state_data_size, void * state_data);

private:
    c_simulation_sandbox_engine_globals_definition(void);
    ~c_simulation_sandbox_engine_globals_definition(void);

    static long next_available_update_bit;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_ENGINE_SANDBOX_H__

