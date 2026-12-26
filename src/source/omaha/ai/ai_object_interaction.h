#pragma once
#ifndef __AI_OBJECT_INTERACTION_H__
#define __AI_OBJECT_INTERACTION_H__

/* ---------- headers */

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

/* ---------- prototypes */

extern bool actor_set_object_interaction(long actor_index, long object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_OBJECT_INTERACTION_H__

