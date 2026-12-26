#pragma once
#ifndef __ACTOR_MOVING_HINTS_H__
#define __ACTOR_MOVING_HINTS_H__

#include "omaha\math\real_math.h"

static float const k_hint_broadly_facing_dot = k_cosine30;

/* ---------- definitions */

class c_hint_ref;
class c_interaction_target;

/* ---------- prototypes */

extern bool ai_hint_reserved(long actor_index, c_hint_ref hint_ref);
extern bool actor_hint_reserve(long actor_index, c_hint_ref hint_ref, bool reserve);
extern void ai_handle_interation_finished(long actor_index, c_interaction_target const * target);
extern void ai_handle_interaction_failure(long actor_index, c_interaction_target const * target);

#endif // __ACTOR_MOVING_HINTS_H__
