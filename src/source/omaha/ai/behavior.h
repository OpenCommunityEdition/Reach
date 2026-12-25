#pragma once
#ifndef __BEHAVIOR_H__
#define __BEHAVIOR_H__

/* ---------- headers */

/* ---------- constants */

enum e_behavior_type
{
    _activity_behavior = 175,
    _posture_behavior = 176,
};

/* ---------- definitions */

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

/* ---------- public code */

#endif // __BEHAVIOR_H__
