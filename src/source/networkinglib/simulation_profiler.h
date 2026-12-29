#pragma once
#ifndef __SIMULATION_PROFILER_H__
#define __SIMULATION_PROFILER_H__

/* ---------- headers */

/* ---------- constants */

enum e_simulation_profiler_bandwidth_use_context
{
    _simulation_profiler_bandwidth_use_context_0 = 0,
    _simulation_profiler_bandwidth_use_context_1 = 1,
    _simulation_profiler_bandwidth_use_context_2 = 2,
};

enum e_simulation_profiler_attribute_type_value
{
    _simulation_profiler_attribute_type_value_0 = 0,
    _simulation_profiler_attribute_type_value_1 = 1,
    _simulation_profiler_attribute_type_value_2 = 2,
    _simulation_profiler_attribute_type_value_message_type = 4,
};

enum e_simulation_profiler_attribute
{
    _simulation_profiler_attribute_0 = 0,
    _simulation_profiler_attribute_message_type = 1,
    _simulation_profiler_attribute_2 = 2,
};

/* ---------- definitions */

class c_bitstream;

/* ---------- prototypes */

extern void simulation_profiler_initialize(void);
extern void simulation_profiler_dispose(void);
inline void simulation_profiler_recorder_record_start(c_bitstream * packet, e_simulation_profiler_bandwidth_use_context context, e_simulation_profiler_attribute_type_value attribute_type)
{
}
inline void simulation_profiler_recorder_record_set_attribute(e_simulation_profiler_attribute attribute, unsigned char value)
{
}
inline void simulation_profiler_recorder_record_cancel(void)
{
}
inline void simulation_profiler_recorder_record_cancel_if_necessary(void)
{
}
inline void simulation_profiler_recorder_record_stop(c_bitstream * packet)
{
}
inline void simulation_profiler_recorder_set_current_object_index(long object_index)
{
}

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_PROFILER_H__
