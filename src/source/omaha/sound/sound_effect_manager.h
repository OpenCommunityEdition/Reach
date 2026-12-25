#pragma once
#ifndef __SOUND_EFFECT_MANAGER_H__
#define __SOUND_EFFECT_MANAGER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_sound_impulse_definition;

/* ---------- prototypes */

extern long sound_effect_manager_create_from_tracker(long definition_index, long tracker_index, long playback_designator, s_sound_impulse_definition * definition);
extern void sound_effect_delete_on_dispatch_failure(long sound_effect_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_EFFECT_MANAGER_H__

