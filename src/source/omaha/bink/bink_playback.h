#pragma once
#ifndef __BINK_PLAYBACK_H__
#define __BINK_PLAYBACK_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void bink_playback_prepare_for_game_state_load(long game_state_proc_flags);
extern bool bink_playback_active(void);
extern bool bink_playback_ui_rendering_inhibited(void);

/* ---------- globals */

/* ---------- public code */

#endif // __BINK_PLAYBACK_H__
