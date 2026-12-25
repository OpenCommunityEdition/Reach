#pragma once
#ifndef __SIMULATION_QUALITY_H__
#define __SIMULATION_QUALITY_H__

/* ---------- headers */

#include "omaha\networking\replication\replication_scheduler.h"
#include "omaha\simulation\simulation.h"

/* ---------- constants */

enum
{
    k_simulation_quality_machine_count = 16
};

/* ---------- definitions */

struct s_simulation_current_quality
{
    bool valid[k_simulation_quality_machine_count]; // 0x0
    s_replication_scheduler_quality quality[k_simulation_quality_machine_count]; // 0x10
};

struct s_simulation_worst_case_quality
{
    bool valid; // 0x0
    float average_quality; // 0x4
    long film_tick; // 0x8
};

struct s_simulation_quality_globals
{
    s_simulation_current_quality current_quality; // 0x0
    s_simulation_worst_case_quality worst_case_quality[k_simulation_quality_machine_count]; // 0xD0
};

class c_simulation_quality_debug_update_client : public c_simulation_debug_update_client_interface
{
public:
    c_simulation_quality_debug_update_client(void)
    {
    }

    virtual void generate_blob_for_update(unsigned char ** out_blob, long * out_blob_size, bool a3);
    virtual void process_blob_from_update(unsigned char const * blob, long bytes);
    virtual void encode_blob_into_bitstream(c_bitstream * bitstream, unsigned char const * blob, long bytes);
    virtual bool decode_blob_from_bitstream(c_bitstream * bitstream, unsigned char ** out_blob, long * out_blob_size);
    virtual void free_blob(unsigned char * blob);
    virtual void handle_time_discontinuity(void);
    virtual void initialize_for_new_map(void);
};

/* ---------- prototypes */

extern void simulation_quality_initialize(void);
extern void simulation_quality_update(bool is_playback);
extern s_replication_scheduler_quality * simulation_quality_get(long machine_index);
extern void simulation_quality_write_worst_case_quality_markers_to_film(void);

/* ---------- globals */

extern long g_simulation_quality_machine_index;
extern s_simulation_quality_globals g_simulation_quality_globals;
extern c_simulation_quality_debug_update_client simulation_quality_debug_update_client_instance;

/* ---------- public code */

#endif // __SIMULATION_QUALITY_H__
