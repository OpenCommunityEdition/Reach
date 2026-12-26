#pragma once
#ifndef __GAME_ENGINE_MULTIPLAYER_SOUNDS_H__
#define __GAME_ENGINE_MULTIPLAYER_SOUNDS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_game_engine_event_response_definition;
struct s_incident_metadata;

/* ---------- prototypes */

extern void game_engine_play_multiplayer_sound(long sound_index, long delay_in_ticks, s_incident_metadata const * metadata, bool sound_is_announcer, bool interrupt_sounds, s_game_engine_event_response_definition const * response_definition);
extern void multiplayer_sound_initialize_for_saved_game(long game_state_proc_flags);
extern void game_engine_reset_multiplayer_sound(void);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_MULTIPLAYER_SOUNDS_H__

