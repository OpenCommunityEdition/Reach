#ifndef __GUI_PREGAME_SETUP_MANAGER_H__
#define __GUI_PREGAME_SETUP_MANAGER_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum e_gui_game_mode;

/* ---------- definitions */

struct s_game_state_header;

class c_gui_pregame_setup_manager
{
public:
    static c_gui_pregame_setup_manager * get(void);
    bool initialize_game_mode(e_gui_game_mode game_mode, bool new_squad);
    void update(void);
    void restore_from_last(e_gui_game_mode game_mode);
    bool restore_campaign_setup_from_game_state_header(s_game_state_header const * header);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GUI_PREGAME_SETUP_MANAGER_H__

