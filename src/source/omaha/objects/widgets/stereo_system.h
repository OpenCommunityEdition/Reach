#pragma once
#ifndef __STEREO_SYSTEM_H__
#define __STEREO_SYSTEM_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void stereo_system_initialize(void);
extern void stereo_system_dispose(void);
extern void stereo_system_initialize_for_new_map(void);
extern void stereo_system_dispose_from_old_map(void);
extern long stereo_system_new(long definition_index, long object_index);
extern void stereo_system_delete(long stereo_system_index);
extern void stereo_system_render(long stereo_system_index, long object_index);
extern void stereo_system_update(float dt);
extern bool stereo_system_can_be_controlled(e_controller_index controller_index);
extern wchar_t const * stereo_system_get_current_soundtrack_name(void);
extern wchar_t const * stereo_system_get_current_track_name(void);
extern long stereo_system_get_current_track_time_elapsed_seconds(void);
extern float stereo_system_get_volume(void);
extern void stereo_system_turn_on(void);
extern void stereo_system_toggle_power(void);
extern void stereo_system_toggle_pause(void);
extern void stereo_system_volume_up(void);
extern void stereo_system_volume_down(void);
extern void stereo_system_next_track(void);
extern void stereo_system_previous_track(void);
extern void stereo_system_next_soundtrack(void);
extern void stereo_system_previous_soundtrack(void);

/* ---------- globals */

/* ---------- public code */

#endif // __STEREO_SYSTEM_H__

