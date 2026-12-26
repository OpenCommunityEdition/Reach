#pragma once
#ifndef __AI_VEHICLES_H__
#define __AI_VEHICLES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void actor_attach_to_vehicle(long actor_index, long vehicle_index, bool detach);
extern void actor_attach_to_seat(long actor_index, long vehicle_index, short seat_index, float unknown0, bool unknown1);
extern float ai_unit_get_seat_score(long unit_index, long vehicle_index, short seat_index, float distance, bool unknown);
extern bool ai_vehicle_desirable(long actor_index, long vehicle_index, bool unknown0, bool unknown1);
extern long ai_get_root_vehicle(long vehicle_index);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_VEHICLES_H__

