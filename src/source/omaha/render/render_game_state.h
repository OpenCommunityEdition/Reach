#pragma once
#ifndef __RENDER_GAME_STATE_H__
#define __RENDER_GAME_STATE_H__

/* ---------- headers */

#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\render\camera_fx_settings.h"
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

    static void initialize(void);
    static void dispose(void);
    static void initialize_for_new_map(void);
    static void dispose_from_old_map(void);
};

/* ---------- prototypes */

extern void __tls_set_g_render_game_globals_allocator(void * address);
extern s_render_game_state::s_player_window * get_render_player_window_game_state(long player_window_index);

/* ---------- globals */

extern __declspec(thread) s_render_game_state * render_game_globals;
extern t_restricted_allocation_manager<3, 0, 0, &__tls_set_g_render_game_globals_allocator> g_render_game_globals_allocator;

/* ---------- public code */

#endif // __RENDER_GAME_STATE_H__

