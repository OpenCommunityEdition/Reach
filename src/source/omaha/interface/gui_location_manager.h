#pragma once
#ifndef __GUI_LOCATION_MANAGER_H__
#define __GUI_LOCATION_MANAGER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_gui_location_manager
{
public:
    c_gui_location_manager(void);
    void set_show_postgame_stats_upon_lobby_entrance(bool show);

private:
    bool m_running;
    long m_squad_state;
    bool m_show_postgame_stats_upon_lobby_entrance;
    unsigned long m_last_update_milliseconds;
    long m_frames_since_location_change;
};

/* ---------- prototypes */

extern c_gui_location_manager * location_manager_get(void);

/* ---------- globals */

/* ---------- public code */

#endif // __GUI_LOCATION_MANAGER_H__

