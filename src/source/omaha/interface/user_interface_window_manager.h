#pragma once
#ifndef __USER_INTERFACE_WINDOW_MANAGER_H__
#define __USER_INTERFACE_WINDOW_MANAGER_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

enum e_window_index
{
    _player_window_first = 0,
    k_number_of_player_windows = 4,
    _console_window = 4,

    k_number_of_render_windows = 6
};

/* ---------- definitions */

enum e_surface;
enum e_output_user_index;
union short_rectangle2d;
struct s_event_record;

class c_window_manager
{
public:
    void initialize(void);
    void dispose(void);
    void initialize_for_new_map(void);
    void dispose_from_old_map(void);
    void update(unsigned long current_milliseconds);
    void render(
        e_surface surface,
        e_window_index window_index,
        e_output_user_index output_user_index,
        short_rectangle2d const * viewport_bounds,
        bool is_screenshot);
    void prepare_for_tag_reload(void);
    bool get_fading(void) const;
    float get_fading_amount(void) const;
    bool get_fade_out_and_quit_campaign(void) const;

    void handle_global_controller_event(s_event_record const * event);
    bool controller_input_should_be_suppressed(e_controller_index controller_index);
};

/* ---------- prototypes */

extern long user_interface_get_local_user_window_count(void);
extern e_window_index user_interface_get_window_for_local_output_user(e_output_user_index output_user_index);

extern e_window_index user_interface_get_window_for_controller(e_controller_index controller_index);
extern c_window_manager * window_manager_get(void);

extern e_window_index operator++(e_window_index & window_index, int);

/* ---------- globals */

/* ---------- public code */

inline e_window_index & operator++(e_window_index & value)
{
    value = static_cast<e_window_index>(value + 1);
    return value;
}

#endif // __USER_INTERFACE_WINDOW_MANAGER_H__
