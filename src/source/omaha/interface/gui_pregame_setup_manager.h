#ifndef __GUI_PREGAME_SETUP_MANAGER_H__
#define __GUI_PREGAME_SETUP_MANAGER_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum e_gui_game_mode;

/* ---------- definitions */

struct c_gui_single_game_setup_storage;
struct s_game_state_header;
struct s_owned_content_item;
enum e_controller_index;

class c_gui_pregame_setup_manager
{
public:
    static c_gui_pregame_setup_manager * get(void);
    bool initialize_game_mode(e_gui_game_mode game_mode, bool new_squad);
    void update(void);
    void restore_from_last(e_gui_game_mode game_mode);
    void restore_game_setup(c_gui_single_game_setup_storage const * setup);
    bool restore_campaign_setup_from_game_state_header(s_game_state_header const * header);
};

/* ---------- prototypes */

extern bool pregame_setup_manager_owned_content_item_matches_controller(s_owned_content_item const & owned_content_item, e_controller_index controller_index);

/* ---------- globals */

/* ---------- public code */

#endif // __GUI_PREGAME_SETUP_MANAGER_H__

