#pragma once
#ifndef __SIMULATION_GAME_ENGINE_CUSTOM_H__
#define __SIMULATION_GAME_ENGINE_CUSTOM_H__

/* ---------- headers */

#include "omaha\simulation\game_interface\simulation_game_engine_globals.h"

/* ---------- constants */

enum
{
    k_simulation_custom_engine_update_flag_count = 15
};

/* ---------- definitions */

struct s_custom_engine_state_data
{
    unsigned char m_data[0x19C];
};

class c_simulation_custom_engine_globals_definition :
    public c_simulation_game_engine_globals_definition
{
public:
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
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_ENGINE_CUSTOM_H__

