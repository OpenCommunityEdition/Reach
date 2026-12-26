#pragma once
#ifndef __DATA_MINE_USABILITY_H__
#define __DATA_MINE_USABILITY_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

enum
{
    k_maximum_campaign_players = 4,
};

/* ---------- definitions */

class c_datamine;
enum e_controller_index;

struct s_usability_globals
{
    __int64 last_sp_debug_menu_prompt_time;
    __int64 last_sp_update_time;
    __int64 last_mp_update_time;
};

struct s_persisted_usability_globals
{
    bool display_mission_segment;
    c_static_string<256> mission_segment;
    c_static_string<256> user_experience;
};
extern void data_mine_usability_add_basic_information(c_datamine * datamine);
extern char const * data_mine_get_tag_name(long tag_index);

/* ---------- prototypes */

extern void __tls_set_g_usability_globals_backup_allocator(void * new_address);
extern void data_mine_usability_initialize(void);
extern void data_mine_usability_dispose(void);
extern void data_mine_usability_update(void);
extern void data_mine_usability_restore_from_gamestate(long game_state_proc_flags);
extern void data_mine_usability_set_mission_segment(char const * mission_segment);
extern char const * data_mine_usability_get_mission_segment(void);
extern void data_mine_usability_set_user_experience_setting(char const * setting);
extern char const * data_mine_usability_get_user_experience(void);
extern void data_mine_usability_open_debug_menu(void);
extern void data_mine_usability_set_user_experience_setting_and_close_debug_menu(char const * user_experience_setting);
extern void data_mine_usability_add_all_players_status(c_datamine * datamine, long maximum_player_count);
extern void data_mine_usability_add_player_status(c_datamine * datamine, long unit_index);
extern void data_mine_usability_add_all_player_positions(c_datamine * datamine, long maximum_player_count);
extern void data_mine_usability_add_player_position(c_datamine * datamine, long unit_index);
extern void data_mine_usability_add_all_players_positions(c_datamine * datamine, long maximum_player_count);
extern void data_mine_usability_add_player_profile(c_datamine * datamine, e_controller_index controller_index);
extern void data_mine_insert_weapon_event(char const * action, long unit_index, long definition_index);
extern void data_mine_insert_player_vehicle_event(char const * action, long unit_index, long parent_index, long seat_index, bool forced, bool immediate);
extern void data_mine_insert_equipment_event(char const * action, long unit_index, long definition_index, long quantity);
extern void data_mine_set_display_mission_segment(bool display);
extern void data_mine_render_mission_segment(void);

#endif // __DATA_MINE_USABILITY_H__
