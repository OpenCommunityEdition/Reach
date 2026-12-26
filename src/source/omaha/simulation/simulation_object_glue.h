#ifndef __SIMULATION_OBJECT_GLUE_H__
#define __SIMULATION_OBJECT_GLUE_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
struct s_data_array;

struct s_simulation_queue_object_glue_clear_data
{
    c_big_flags_typed_no_init<long, 2048> clear_flags;
};

/* ---------- prototypes */

extern void simulation_object_glue_clear_by_flags(s_simulation_queue_object_glue_clear_data const * clear_data);
extern long simulation_object_glue_create(void);
extern long simulation_object_glue_create_at_index(long simulation_object_glue_index);
extern void simulation_object_glue_delete(long simulation_object_glue_index);
extern long simulation_object_glue_get_object_index(long simulation_object_glue_index);
extern long simulation_object_glue_get_simulation_entity_index(long simulation_object_glue_index);
extern void simulation_object_glue_set_object_index(long simulation_object_glue_index, bool is_object, long object_index);
extern void simulation_object_glue_set_simulation_entity_index(long simulation_object_glue_index, long entity_index);
extern void simulation_object_glue_index_decode(c_bitstream * bitstream, long * simulation_object_glue_index);
extern void simulation_object_glue_index_encode(c_bitstream * bitstream, long simulation_object_glue_index);
extern bool simulation_object_glue_index_valid(long simulation_object_glue_index);

/* ---------- globals */

extern __declspec(thread) s_data_array * simulation_object_glue_data;

/* ---------- public code */

#endif // __SIMULATION_OBJECT_GLUE_H__
