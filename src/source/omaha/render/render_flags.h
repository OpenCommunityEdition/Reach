#ifndef __RENDER_FLAGS_H__
#define __RENDER_FLAGS_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_flags.h"

/* ---------- constants */

/* ---------- definitions */

class c_render_flags
{
public:
    enum { MAXIMUM_PLAYER_WINDOWS = 4 };
    enum e_frame_bit
    {
        _frame_bit_0 = 0,
    };
    static bool test_frame_bit(e_frame_bit bit)
    {
        return (g_this_frame & (1 << bit)) != 0;
    }
    static void set_frame_bit(e_frame_bit bit, unsigned long value);


    static void prepare_for_frame(void)
    {
        g_last_frame = g_this_frame;
        g_this_frame = 0;
    }

    static void prepare_for_player_window(long player_window_index)
    {
        vassert_tag_debug_untracked_jul_11_2011(44, player_window_index >= 0 && player_window_index < MAXIMUM_PLAYER_WINDOWS, "VALID_INDEX(player_window_index, MAXIMUM_PLAYER_WINDOWS)");
        g_last_windows[g_active_player_window_index] = g_this_window;
        g_this_window = 0;
        g_active_player_window_index = player_window_index;
        g_last_window = g_last_windows[g_active_player_window_index];
    }

    static unsigned long g_this_frame;
    static unsigned long g_last_frame;
    static unsigned long g_this_window;
    static unsigned long g_last_window;
    static unsigned long g_last_windows[MAXIMUM_PLAYER_WINDOWS];
    static unsigned long g_active_player_window_index;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_FLAGS_H__

