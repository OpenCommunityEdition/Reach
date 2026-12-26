#pragma once
#ifndef __UNIT_SCRIPTING_H__
#define __UNIT_SCRIPTING_H__

/* ---------- headers */

/* ---------- constants */

enum e_vehicle_seat_desire
{
    _vehicle_seat_desire_any_non_driver = 0,
    _vehicle_seat_desire_gunner,
    _vehicle_seat_desire_passenger,
    _vehicle_seat_desire_driver,
    _vehicle_seat_desire_any,
    k_vehicle_seat_desire_types_count,
};

/* ---------- definitions */

/* ---------- prototypes */

extern void unit_scripting_limit_lipsync_to_mouth_only(long unit_index, bool limit);

/* ---------- globals */

/* ---------- public code */

extern bool unit_scripting_has_any_equipment(long unit_index);

#endif // __UNIT_SCRIPTING_H__

