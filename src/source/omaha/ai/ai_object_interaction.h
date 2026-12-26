#pragma once
#ifndef __AI_OBJECT_INTERACTION_H__
#define __AI_OBJECT_INTERACTION_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_actor_object_interaction_state
{
    _actor_object_interaction_state_none = 0,
    _actor_object_interaction_state_pending,
    _actor_object_interaction_state_approaching,
    _actor_object_interaction_state_interacting,
    k_actor_object_interaction_state_count
};

/* ---------- definitions */

struct actor_object_interaction_data
{
    c_enum<e_actor_object_interaction_state, unsigned char, _actor_object_interaction_state_none, k_actor_object_interaction_state_count> state;
    long target_object_index;
};

/* ---------- prototypes */

extern void actor_object_interaction_update(long actor_index);
extern bool actor_set_object_interaction(long actor_index, long object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_OBJECT_INTERACTION_H__

