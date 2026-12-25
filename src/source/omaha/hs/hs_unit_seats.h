#pragma once
#ifndef __HS_UNIT_SEATS_H__
#define __HS_UNIT_SEATS_H__

/* ---------- headers */

#include "omaha\hs\hs_scenario_definitions.h"
#include "omaha\units\unit_scripting.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_hs_unit_seat_count_bits = 16,
};

/* ---------- definitions */

/* ---------- prototypes */

extern long hs_get_unit_seats(long object_index, long hs_unit_seat_designator, enum e_vehicle_seat_desire seat_desire_type, enum e_unit_seat_occupancy_type occupancy_type, unit_seat_source * out_unit_seats, long maximum_seat_count);
extern bool hs_unit_in_seat(long unit_index, long hs_unit_seat_designator);
extern bool hs_match_unit_seat_internal(long unit_index, long seat_index, long hs_unit_seat_designator);
extern long hs_encode_unit_seat_mapping(long unit_seat_start_index, long unit_seat_mapping_count);
extern bool hs_get_unit_seats_from_substring(long unit_definition_index, char const * seat_substring, c_big_flags_typed_no_init<long, k_maximum_hs_unit_seats> * out_unit_seats);

/* ---------- globals */

/* ---------- public code */

#endif // __HS_UNIT_SEATS_H__

