#pragma once
#ifndef __RENDER_GAME_STATE_H__
#define __RENDER_GAME_STATE_H__

/* ---------- headers */

#include "omaha\render\render_cameras.h"

/* ---------- constants */

/* ---------- definitions */

struct s_render_game_state
{
    struct s_player_window
    {
        s_window_game_state m_game_state;
    };

    s_player_window player_windows[4];
};

/* ---------- prototypes */

extern s_render_game_state::s_player_window * get_render_player_window_game_state(long player_window_index);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_GAME_STATE_H__

