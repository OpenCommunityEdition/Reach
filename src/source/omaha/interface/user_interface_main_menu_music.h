#pragma once
#ifndef __USER_INTERFACE_MAIN_MENU_MUSIC_H__
#define __USER_INTERFACE_MAIN_MENU_MUSIC_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_gui_location;

class c_user_interface_main_menu_music
{
public:
    c_user_interface_main_menu_music(void);
    void reset(void);
    void update(void);
    void render(void);
    static long get_fade_time(void);
    void set_render_debug_enabled(bool enabled);

private:
    enum e_state
    {
        _state_stopped = 0,
        _state_playing = 1,
        k_number_of_states,
    };

    static long get_default_music_index(void);
    long get_desired_music_index(bool * always_play_music) const;
    void start(long music_index);
    void stop(void);
    void update_state(void);
    e_state get_desired_state(bool always_play_music);

    union
    {
    long m_music_state[9];
        struct
        {
            e_gui_location m_previous_location;
            e_gui_location m_current_location;
            e_state m_current_state;
            e_state m_desired_state;
            long m_current_music_index;
            long m_desired_music_index;
            long m_looping_sound_index;
            unsigned long m_last_state_change_time;
            unsigned long m_stop_time;
        };
    };
    bool m_render_debug_enabled;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_MAIN_MENU_MUSIC_H__

