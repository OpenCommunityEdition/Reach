#pragma once
#ifndef __DEVICES_H__
#define __DEVICES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern long device_get_action_string(long device_index);

struct s_scenario_device;

extern void device_place(long device_index, s_scenario_device const * scenario_device);
extern float device_get_power(long device_index);
extern void device_set_power(long device_index, float power);
extern float device_get_position(long device_index);
extern bool device_set_desired_position(long device_index, float desired_position);
extern void device_set_actual_position(long device_index, float actual_position);
extern bool device_set_position_track(long device_index, long animation_name, float interpolation_time);
extern void device_animate_position(long device_index, float desired_position, float duration, float acceleration_time, float deceleration_time, bool instantaneous);

/* ---------- globals */

/* ---------- public code */

#endif // __DEVICES_H__

