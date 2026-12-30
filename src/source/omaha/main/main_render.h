#pragma once
#ifndef __MAIN_RENDER_H__
#define __MAIN_RENDER_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\math\color_math.h"
#include "omaha\math\real_math.h"
#include "omaha\cseries\location.h"
#include "omaha\visibility\visibility_collection_items.h"

/* ---------- constants */

enum e_main_pregame_frame
{
    _main_pregame_frame_none = 0,
    _main_pregame_frame_normal = 1,
    _main_pregame_frame_loading_debug = 2,
    _main_pregame_frame_cache_loading = 3,
    _main_pregame_frame_crash_progress = 4,
    _main_pregame_frame_crash_uploading = 5,
    _main_pregame_frame_crash_done = 6,
    _main_pregame_frame_upload = 7,
    _main_pregame_frame_out_of_sync = 8,
    _main_pregame_frame_loading_screen = 9,
    k_main_pregame_frame_count = 10
};

enum e_render_player_window_arrangement
{
    _render_player_window_arrangement_single = 0,
    _render_player_window_arrangement_multiple_vertical = 1,
    _render_player_window_arrangement_multiple_horizontal = 2,
    k_render_player_window_arrangement_count = 3
};

enum
{
    MAXIMUM_PLAYER_WINDOWS = 4
};

/* ---------- definitions */

struct s_observer_result;
class c_view_stack;
class c_player_view;
class c_stop_watch;

class c_player_render_camera_iterator
{
public:
    c_player_render_camera_iterator(void);
    bool next(void);
    long get_window_count(void) const;
    long get_window_arrangement(void) const;
    e_output_user_index get_output_user_index(void) const;
    s_observer_result const * get_observer_result(void) const;
    s_cluster_reference get_cluster_reference(void) const;

private:
    long m_window_count;
    long m_window_arrangement;
    long m_next_window_index;
    e_output_user_index m_current_output_user_index;
    s_observer_result const * m_current_observer_result;
};

#ifndef __RENDER_INFORMATION_H__
struct s_render_fullscreen_text_context
{
    char const * string;
    union rgb_color const * text_color;
    union rgb_color const * shadow_color;
    float font_scale;
};
#endif

struct pregame_frame_definition
{
    union rgb_color background;
    union rgb_color text;
    union rgb_color shadow;
};

/* ---------- prototypes */

extern long main_render_get_player_window_count(void);
extern void main_render_pregame(e_main_pregame_frame frame, char const * status_message);
extern void main_render_purge_pending_messages(void);
extern void main_render_assert_no_pending_messages(void);
extern void main_render_process_messages(void);
extern void main_render_start_blocking_frame(void);
extern void get_split_screen_player_window(long player_window_index, long player_window_count, bool widescreen);
extern void main_render(void);
extern void main_render_first_frame(void);
extern void main_render_status_message(wchar_t const * message);
extern void main_render_pregame_loading_screen(void);
extern void main_render_view(c_view_stack * view_stack, c_player_view * player_view, long player_window_index);
extern void main_render_update_loading_screen(void);

extern void main_render_work_stop_watch_pause(void);
extern void main_render_work_stop_watch_resume(void);
extern void render_fullscreen_text(s_render_fullscreen_text_context const * context, bool game_has_crashed);
extern void render_frame_begin(void);
extern void render_window_reset(e_output_user_index output_user_index);
extern void render_prepare_for_window(long player_window_index, e_output_user_index output_user_index);

/* ---------- globals */

extern long debug_force_player_view_count;
extern union vector4d g_player_window_constants;
extern long render_thread_frame_force_player_view_count;
extern bool debug_render_freeze;
extern bool debug_render_horizontal_splitscreen;
extern bool debug_force_all_player_views_to_default_player;
extern bool g_disable_input_adjustment;
extern bool debug_render_player_freeze;
extern c_stop_watch g_main_render_block_watch;
extern char const * const auntie_dot_override_m50;

/* ---------- public code */

#endif // __MAIN_RENDER_H__
