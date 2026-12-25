#pragma once
#ifndef __GAME_SOUND_DISPATCH_H__
#define __GAME_SOUND_DISPATCH_H__

/* ---------- headers */

#include "foundation\threadlib\multithreading\datatypes\lockfree_event_queue.h"
#include "omaha\sound\sound_manager.h"

/* ---------- constants */

/* ---------- definitions */

struct s_sound_impulse_event :
    public s_synchronized_list_entry
{
    s_sound_impulse_definition definition;
    long deterministic_tracker_index;
    long definition_index;
    long sound_effect_index;
};

/* ---------- prototypes */

extern bool game_sound_dispatch_try_to_create_tracker(long definition_index, s_sound_impulse_definition const * definition, long * out_deterministic_tracker_index);
extern bool game_sound_dispatch_start_sound_combiner(long definition_index, long tracker_index, s_sound_impulse_definition * definition);
extern long game_sound_dispatch_create_impulse_internal(long definition_index, long tracker_index, s_sound_impulse_definition const * definition);
extern long game_sound_dispatch_create_impulse(s_sound_impulse_event * impulse_event);
extern void game_sound_dispatch_initialize_impulse_events(void);
extern void game_sound_dispatch_reset_impulse_events(void);
extern s_sound_impulse_event * game_sound_dispatch_allocate_impulse_event(void);
extern void game_sound_dispatch_queued_impulses(void);
extern long game_sound_dispatch_get_definition_index(long tracker_index);
extern void game_sound_dispatch_stop_impulse(long tracker_index);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_SOUND_DISPATCH_H__

