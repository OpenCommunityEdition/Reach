#pragma once
#ifndef __HS_SCENARIO_DEFINITIONS_H__
#define __HS_SCENARIO_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum
{
    k_maximum_hs_unit_seats = 64,
    k_maximum_hs_unit_seat_mappings = 65536,
};

/* ---------- definitions */

struct s_hs_unit_seat_mapping
{
    long unit_definition_index; // 0x0
    c_big_flags_typed_no_init<long, k_maximum_hs_unit_seats> unit_seats; // 0x4
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HS_SCENARIO_DEFINITIONS_H__

