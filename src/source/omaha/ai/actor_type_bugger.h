#pragma once
#ifndef __ACTOR_TYPE_BUGGER_H__
#define __ACTOR_TYPE_BUGGER_H__

/* ---------- headers */

#include "omaha\ai\behavior.h"

/* ---------- constants */

/* ---------- definitions */

struct s_bugger_group_uncover_state
{
    unsigned char pad_00[0x26];
    short elapsed_ticks;
};

/* ---------- prototypes */

extern short behavior_bugger_group_uncover_get_desire(long actor_index, s_behavior_input const * input, s_behavior_arguments const * arguments);
extern bool behavior_bugger_group_uncover_activate(long actor_index, c_behavior_state * state);
extern short behavior_bugger_group_uncover_next(long actor_index, c_behavior_state * state, c_behavior_state * child_state);

/* ---------- globals */

extern Primitive_behavior bugger_group_uncover_behavior;

/* ---------- public code */

#endif // __ACTOR_TYPE_BUGGER_H__

