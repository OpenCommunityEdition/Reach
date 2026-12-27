#pragma once
#ifndef __BINK_PLAYBACK_H__
#define __BINK_PLAYBACK_H__

/* ---------- headers */

/* ---------- constants */

enum e_bink_playback_flags
{
    _bink_playback_button_click_stops_movie_bit = 1,
    _bink_playback_prevent_events_to_ui_bit = 2,
    _bink_playback_dont_render_ui_bit = 3,
    _bink_playback_full_screen_bit = 4,
    _bink_playback_return_to_main_menu_when_finished_bit = 5,
};

/* ---------- definitions */

/* ---------- prototypes */

extern void bink_playback_prepare_for_game_state_load(long game_state_proc_flags);

extern bool bink_playback_in_progress(void);
extern void bink_playback_render(void);
extern void bink_playback_start(char const * movie_path, long controller_index, unsigned long flags);
extern bool bink_playback_active(void);
extern bool bink_playback_ui_rendering_inhibited(void);
extern void bink_playback_stop_due_to_input_device_change(void);

/* ---------- globals */

/* ---------- public code */

#endif // __BINK_PLAYBACK_H__
