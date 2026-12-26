#pragma once
#ifndef __GAME_ENGINE_EVENTS_H__
#define __GAME_ENGINE_EVENTS_H__

/* ---------- headers */

#include "omaha\game\incidents\incident.h"

/* ---------- constants */

#include "omaha\math\real_math.h"

static float const k_longer_than_instant_event_duration = (1.0f / 30.0f) * (1.0f + k_real_epsilon);

/* ---------- definitions */

struct s_game_engine_event
{
    long incident_name; // 0x0
    t_suppressed_incident_flags suppressed_flags; // 0x4
    s_incident_metadata metadata; // 0x8
};

/* ---------- prototypes */

extern void game_engine_event_play(long event_name, t_suppressed_incident_flags const & suppressed_flags, s_incident_metadata const & metadata);
extern bool game_engine_event_would_produce_response(long player_index, long event_name, s_incident_metadata const & metadata);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_EVENTS_H__
