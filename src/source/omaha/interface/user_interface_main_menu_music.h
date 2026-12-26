#pragma once
#ifndef __USER_INTERFACE_MAIN_MENU_MUSIC_H__
#define __USER_INTERFACE_MAIN_MENU_MUSIC_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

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
    long m_music_state[9];
    bool m_render_debug_enabled;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_MAIN_MENU_MUSIC_H__

