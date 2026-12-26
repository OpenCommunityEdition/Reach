#pragma once
#ifndef __BEHAVIOR_H__
#define __BEHAVIOR_H__

/* ---------- headers */

/* ---------- constants */

enum e_behavior_type
{
    _null_behavior = 2,
    _null_discrete_behavior = 3,
    _interruptable_control_behavior = 4,
    _enter_vehicle_behavior = 101,
    _go_to_behavior = 173,
    _activity_behavior = 175,
    _posture_behavior = 176,
    _activity_default_behavior = 177,
    _cure_isolation_behavior = 181,
    _arrange_sync_action_behavior = 184,
    k_behavior_count = 185,
};

/* ---------- definitions */

struct behavior_info
{
    unsigned char pad_00[0x08];
    bool default_enabled;
    unsigned char pad_09[0x10 - 0x09];
};

class c_behavior_state
{
public:
    unsigned char m_data[0x28];
};

/* ---------- prototypes */

extern bool actor_executing(long actor_index, short behavior_index);
extern short actor_executing_layer(long actor_index, short behavior_index);
extern bool behavior_change(long actor_index, short layer_index, short behavior_index, c_behavior_state * state);

/* ---------- globals */

extern behavior_info global_behavior_info[];
extern char const * behavior_names[];

/* ---------- public code */

#endif // __BEHAVIOR_H__
