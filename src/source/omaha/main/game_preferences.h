#pragma once
#ifndef __GAME_PREFERENCES_H__
#define __GAME_PREFERENCES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void global_preferences_set_qos_maximum_simultaneous_responses(long value);
extern float global_preferences_get_betrayal_penalty(void);
extern void global_preferences_set_betrayal_penalty(float penalty);
extern float global_preferences_get_eviction_penalty(void);
extern void global_preferences_set_eviction_penalty(float penalty);
extern bool global_preferences_set_matchmaking_hopper_id(unsigned short hopper_id);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_PREFERENCES_H__
