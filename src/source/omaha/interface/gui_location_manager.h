#pragma once
#ifndef __GUI_LOCATION_MANAGER_H__
#define __GUI_LOCATION_MANAGER_H__

/* ---------- headers */

/* ---------- constants */

enum e_gui_location
{
    _gui_location_none = -1,
    _gui_location_main_menu = 0,
    _gui_location_pregame_lobby = 1,
    _gui_location_matchmaking_searching = 2,
    _gui_location_matchmaking_configuring_match = 3,
    _gui_location_in_game = 4,
    _gui_location_postgame_lobby = 5,
};

/* ---------- definitions */

enum e_gui_game_mode;
class c_cui_screen_widget;

class c_gui_location_manager
{
public:
    enum e_location_mode
    {
        _location_mode_unset = 0,
        _location_mode_normal = 1,
        _location_mode_editor_or_game_start = 2,
    };

    c_gui_location_manager(void);
    void set_show_postgame_stats_upon_lobby_entrance(bool show);
    void update(void);
    void set_running(bool running);
    static c_cui_screen_widget * get_location_cui_screen(void);

private:
    bool m_running;
    long m_squad_state;
    bool m_show_postgame_stats_upon_lobby_entrance;
    unsigned long m_last_update_milliseconds;
    long m_frames_since_location_change;

    e_gui_location get_current_ui_location(void);
    long get_location_screen_name(e_gui_location new_location);
    static long get_pregame_lobby_name(e_gui_game_mode game_mode);
    static e_gui_game_mode get_pregame_lobby_gui_game_mode(long screen_name);
    void change_location(e_gui_location new_location, long new_screen_name);
    void update_change_location(void);
    bool can_change_location(void) const;
    static void begin_enter_location(e_gui_location old_location, e_gui_location new_location);
};

/* ---------- prototypes */

extern c_gui_location_manager * location_manager_get(void);
extern void location_manager_start(void);
extern void location_manager_stop(void);

/* ---------- globals */

/* ---------- public code */

#endif // __GUI_LOCATION_MANAGER_H__

