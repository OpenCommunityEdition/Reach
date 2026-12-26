#pragma once
#ifndef __MAIN_RENDER_H__
#define __MAIN_RENDER_H__

/* ---------- headers */

/* ---------- constants */

enum e_main_pregame_frame
{
    _main_pregame_frame_none = 0,
    _main_pregame_frame_crash_uploading = 5,
};

/* ---------- definitions */

/* ---------- prototypes */

extern long main_render_get_player_window_count(void);
extern void main_render_pregame(e_main_pregame_frame frame, char const * status_message);

/* ---------- globals */

extern long debug_force_player_view_count;

/* ---------- public code */

#endif // __MAIN_RENDER_H__
