#pragma once
#ifndef __EFFECT_DEFINITIONS_H__
#define __EFFECT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

static float const k_instant_event_duration = 1.0f / 30.0f;
static float const k_longer_than_instant_event_duration = k_instant_event_duration * (1.0f + k_real_epsilon);

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EFFECT_DEFINITIONS_H__

