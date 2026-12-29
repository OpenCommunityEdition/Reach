#pragma once
#ifndef __USER_INTERFACE_OBJECTIVES_H__
#define __USER_INTERFACE_OBJECTIVES_H__

/* ---------- headers */

#include "omaha\text\static_wchar_string.h"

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

/* ---------- prototypes */

extern void user_interface_objectives_initialize(void);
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

