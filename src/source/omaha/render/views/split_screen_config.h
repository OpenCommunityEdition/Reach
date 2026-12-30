#ifndef __SPLIT_SCREEN_CONFIG_H__
#define __SPLIT_SCREEN_CONFIG_H__
#pragma once
#include "core\corelib\cseries\cseries_asserts.h"


/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_splitscreen_res;

struct s_splitscreen_view_config
{
    float left;
    float top;
    float right;
    float bottom;
    e_splitscreen_res splitscreen_res;
};

class c_splitscreen_config
{
public:
    static s_splitscreen_view_config const * get_view_bounds(long window_index, long window_count, bool widescreen);
private:
    static s_splitscreen_view_config m_config_table[2][4][4];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */


#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\views\\split_screen_config.h"

extern long render_thread_frame_force_player_view_count;

inline s_splitscreen_view_config const * c_splitscreen_config::get_view_bounds(long player_window_index, long player_window_count, bool widescreen)
{
    vassert_tag_debug_untracked_jul_11_2011(43, player_window_index<player_window_count || player_window_index<render_thread_frame_force_player_view_count, "player_window_index<player_window_count || player_window_index<render_thread_frame_force_player_view_count");
    vassert_tag_debug_untracked_jul_11_2011(46, player_window_count >= 1, "player_window_count >= 1");
    vassert_tag_debug_untracked_jul_11_2011(47, player_window_count <= 4, "player_window_count <= MAX_SPLIT_SCREEN_VIEWS");
    return &m_config_table[widescreen ? 1 : 0][player_window_count - 1][player_window_index];
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __SPLIT_SCREEN_CONFIG_H__

