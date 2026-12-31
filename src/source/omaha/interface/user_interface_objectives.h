#pragma once
#ifndef __USER_INTERFACE_OBJECTIVES_H__
#define __USER_INTERFACE_OBJECTIVES_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\text\text_group.h"

/* ---------- constants */

enum e_objective_state
{
    _objective_state_unavailable = 0,
    _objective_state_available = 1,
    _objective_state_complete = 2,
    _objective_state_failed = 3,
    k_objective_state_count = 4,
};

enum
{
    k_maximum_objectives = 10,
};

/* ---------- definitions */

struct s_objective_state
{
    long string_id;
    c_enum<e_objective_state, char, _objective_state_unavailable, k_objective_state_count> state;
};

struct s_current_objective_state
{
    s_static_array<s_objective_state, k_maximum_objectives> primary_objective_states;
    s_static_array<s_objective_state, k_maximum_objectives> secondary_objective_states;
};

/* ---------- prototypes */

extern void __tls_set_g_objectives_allocator(void * new_address);
extern void user_interface_objectives_initialize(void);
extern void user_interface_objectives_clear(void);
extern void user_interface_primary_objectives_show_up_to(long objective_index);
extern void user_interface_primary_objectives_finish_up_to(long objective_index);
extern void user_interface_primary_objective_show(long objective_index);
extern void user_interface_primary_objective_finish(long objective_index);
extern void user_interface_primary_objective_make_unavailable(long objective_index);
extern void user_interface_secondary_objective_show(long objective_index);
extern void user_interface_secondary_objective_finish(long objective_index);
extern void user_interface_secondary_objective_make_unavailable(long objective_index);
extern void user_interface_primary_objective_set_string(long objective_index, long string_id);
extern void user_interface_secondary_objective_set_string(long objective_index, long string_id);
extern void user_interface_primary_objective_show_string(long string_id);
extern void user_interface_primary_objective_finish_string(long string_id);
extern void user_interface_primary_objective_make_unavailable_string(long string_id);
extern void user_interface_secondary_objective_show_string(long string_id);
extern void user_interface_secondary_objective_finish_string(long string_id);
extern void user_interface_secondary_objective_make_unavailable_string(long string_id);
extern void user_interface_objectives_initialize_for_new_map(void);
extern void user_interface_objectives_dispose_from_old_map(void);
extern void user_interface_objectives_dispose(void);
extern void user_interface_build_primary_objectives_text(c_static_wchar_string<1024> * out_string);
extern void user_interface_build_secondary_objectives_text(c_static_wchar_string<1024> * out_string);
extern e_objective_state user_interface_primary_objectives_get_state(long index);
extern e_objective_state user_interface_secondary_objectives_get_state(long index);
extern long primary_objectives_string_id_from_index(long index);
extern long secondary_objectives_string_id_from_index(long index);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_OBJECTIVES_H__

