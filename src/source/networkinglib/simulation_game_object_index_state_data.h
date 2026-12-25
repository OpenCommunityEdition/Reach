#pragma once
#ifndef __SIMULATION_GAME_OBJECT_INDEX_STATE_DATA_H__
#define __SIMULATION_GAME_OBJECT_INDEX_STATE_DATA_H__

/* ---------- headers */

#include "omaha\networking\replication\replication_entity.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
struct s_simulation_view_telemetry_data;

class c_simulation_object_index_state_data
{
public:
    void build_simulation_baseline(void);
    bool build_update(long object_index);
    bool apply_update(long * out_object_index) const;
    void prepare_state_data_for_gameworld(void);
    void rotate_entity_index(void);
    bool update_possible(s_simulation_view_telemetry_data const * telemetry_data, bool use_entity_index) const;
    void encode(c_bitstream * packet, e_replication_entity_encoding_type entity_encoding_type, bool use_entity_index) const;
    void decode(c_bitstream * packet, e_replication_entity_encoding_type entity_encoding_type, bool use_entity_index);

private:
    long m_entity_index;
    long m_simulation_object_glue_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_GAME_OBJECT_INDEX_STATE_DATA_H__

