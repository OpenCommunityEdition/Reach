#pragma once
#ifndef __USER_INTERFACE_WINDOW_MANAGER_H__
#define __USER_INTERFACE_WINDOW_MANAGER_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\user_interface_hs.h"
#include "omaha\math\integer_math.h"
#include "omaha\networking\logic\network_life_cycle.h"

/* ---------- constants */

enum e_window_index
{
    k_no_window = -1,
    _player_window_first = 0,
    k_number_of_player_windows = 4,
    _window_0 = 0,
    _window_1 = 1,
    _window_2 = 2,
    _window_3 = 3,
    _console_window = 4,
    _window_console = 4,
    _window_overlay = 5,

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
    c_window_manager(void);
    ~c_window_manager(void);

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
    void set_fade_out_and_quit_campaign(bool fade_out_and_quit);
    void run_screen_hs_script_by_index(long script_index, bool force);
    void run_screen_hs_script_by_name(long script_name, bool force);
    void set_fading(bool fading);
    void set_fading_instant(bool fading);
    bool get_fading_min(void) const;
    bool get_fading_max(void) const;
    void update_fade(unsigned long current_milliseconds);

private:
    void process_unhandled_events(unsigned long current_milliseconds);

    unsigned long m_last_milliseconds;
    short_rectangle2d m_viewport_bounds[k_number_of_render_windows];
    long m_had_ui_frames_ago[k_number_of_controllers];
    c_hs_thread_handle m_hs_thread_handle;
    float m_fade_amount;
    bool m_fade_in;
    bool m_fade_out_and_quit_campaign;
    e_life_cycle_state m_previous_life_cycle_state;
};

/* ---------- prototypes */

extern long user_interface_get_local_user_window_count(void);
extern e_window_index user_interface_get_window_for_local_output_user(e_output_user_index output_user_index);

extern e_window_index user_interface_get_window_for_controller(e_controller_index controller_index);
extern c_window_manager * window_manager_get(void);

extern e_window_index operator++(e_window_index & window_index, int);
extern void window_manager_load_screen_hs(long tag_index);
extern void cui_load_screen_hs(long tag_index);
extern void cui_load_themed_screen_hs(long tag_index, long theme);
extern void cui_load_dialog_hs(long tag_index);
extern void window_manager_reset_screens(void);
extern void window_manager_storage_devices_changed(void);

/* ---------- globals */

/* ---------- public code */

inline e_window_index & operator++(e_window_index & value)
{
    value = static_cast<e_window_index>(value + 1);
    return value;
}

#endif // __USER_INTERFACE_WINDOW_MANAGER_H__
