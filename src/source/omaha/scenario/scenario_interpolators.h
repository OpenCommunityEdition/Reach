#pragma once
#ifndef __SCENARIO_INTERPOLATORS_H__
#define __SCENARIO_INTERPOLATORS_H__

/* ---------- headers */

#include "omaha\math\function_definitions.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_maximum_scenario_interpolators = 32
};

enum
{
    k_maximum_interpolators_per_scenario = 32,
    k_scenario_interpolator_first_string_id = 677,
    k_scenario_interpolator_tag = 'sirp',
};

enum e_scenario_interpolator_flag_bits
{
    _scenario_interpolator_loop_bit = 0,
    _scenario_interpolator_always_on_bit,
    k_scenario_interpolator_flag_count,
};

enum e_scenario_interpolator_reset_value_type
{
    _scenario_interpolator_reset_value_initial = 0,
    _scenario_interpolator_reset_value_final,
    _scenario_interpolator_reset_value_custom,
    k_scenario_interpolator_reset_value_type_count,
};

enum e_scenario_interpolator_start_value_type
{
    _scenario_interpolator_start_value_initial = 0,
    _scenario_interpolator_start_value_current,
    k_scenario_interpolator_start_value_type_count,
};

enum e_scenario_interpolator_stop_value_type
{
    _scenario_interpolator_stop_value_initial = 0,
    _scenario_interpolator_stop_value_current,
    _scenario_interpolator_stop_value_final,
    _scenario_interpolator_stop_value_custom,
    k_scenario_interpolator_stop_value_type_count,
};

/* ---------- definitions */

struct s_scenario_interpolator_state
{
    long start_time;
    bool active;
    float value;
};

struct s_scenario_interpolator_entry_definition
{
    short flags;
    short pad;
    long name;
    c_function_definition function;
    float duration;
    c_enum_no_init<e_scenario_interpolator_reset_value_type, long, 0, k_scenario_interpolator_reset_value_type_count, s_default_enum_string_resolver> reset_value_type;
    float reset_value;
    c_enum_no_init<e_scenario_interpolator_start_value_type, long, 0, k_scenario_interpolator_start_value_type_count, s_default_enum_string_resolver> start_value_type;
    c_enum_no_init<e_scenario_interpolator_stop_value_type, long, 0, k_scenario_interpolator_stop_value_type_count, s_default_enum_string_resolver> stop_value_type;
    float stop_value;
};

struct s_scenario_interpolator_tag_definition
{
    s_tag_block interpolators;
};

/* ---------- prototypes */

extern void __tls_set_g_scenario_interpolator_globals_allocator(void * new_address);
extern void scenario_interpolators_initialize(void);
extern void scenario_interpolators_dispose(void);
extern void scenario_interpolators_initialize_for_new_map(void);
extern void scenario_interpolators_dispose_from_old_map(void);
extern void scenario_interpolators_reset_state(long tag_index);
extern bool scenario_interpolator_is_active(long interpolator_name);
extern void hs_interpolator_start(long interpolator_name);
extern void hs_interpolator_stop(long interpolator_name);
extern void hs_interpolator_stop_all(void);
extern void hs_interpolator_dump_all(void);
extern void hs_interpolator_dump(long interpolator_name);
extern void scenario_interpolator_update(void);
extern float scenario_interpolator_evaluate(long interpolator_name, bool * active);
extern long scenario_find_interpolator_data(long interpolator_name, s_scenario_interpolator_state ** out_state, s_scenario_interpolator_entry_definition const ** out_definition);
extern bool scenario_interpolator_entry_postprocess(long tag_index, void * address, bool for_editor);
extern char * scenario_interpolator_entry_format_proc(long tag_index, __int64 field_id, s_tag_block * block, long element_index, char * formatted_buffer, long formatted_buffer_size);
extern bool scenario_interpolator_postprocess(long tag_index, bool for_editor);

/* ---------- globals */

extern __declspec(thread) s_scenario_interpolator_state * g_scenario_interpolator_states;

/* ---------- public code */

#endif // __SCENARIO_INTERPOLATORS_H__

