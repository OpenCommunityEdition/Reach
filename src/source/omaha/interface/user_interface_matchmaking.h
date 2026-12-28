#pragma once
#ifndef __USER_INTERFACE_MATCHMAKING_H__
#define __USER_INTERFACE_MATCHMAKING_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"

/* ---------- constants */

enum e_matchmaking_preference_flags
{
    _matchmaking_preference_flag_0 = 0,
    _matchmaking_preference_flag_1 = 1,
    _matchmaking_preference_flag_2 = 2,
    k_matchmaking_preference_flags_count = 3
};

enum e_network_file_load_status
{
    _network_file_load_none = 0,
    _network_file_load_in_progress = 1,
    _network_files_load_complete = 2,
    _network_files_load_error = 3,
    k_network_file_load_count
};

/* ---------- definitions */

typedef c_flags_no_init<e_matchmaking_preference_flags, unsigned char, k_matchmaking_preference_flags_count> t_matchmaking_preference_flags;

struct s_hopper_information
{
    wchar_t name[32];                    // 0x00
    unsigned short hopper_identifier;    // 0x40
    unsigned short category_identifier;  // 0x42
    long field_44;                       // 0x44
    unsigned char field_48;              // 0x48
    unsigned char field_49;              // 0x49
    unsigned char field_4A;              // 0x4A
    unsigned char field_4B;              // 0x4B
    c_enum<e_hopper_game_type, unsigned char, _hopper_game_type_none, k_hopper_game_type_count> game_type; // 0x4C
    c_enum<e_hopper_player_investment_category, unsigned char, 0, k_hopper_player_investment_category_count> player_investment_category; // 0x4D
    unsigned char m_pad_4E[2];           // 0x4E
};

struct s_life_cycle_matchmaking_progress;
struct s_replicated_life_cycle_matchmaking_progress_search_criteria;
struct s_matchmaking_single_hopper_statistics;

struct s_user_interface_matchmaking_vote :
    public c_flags<long, unsigned char, 4>
{
    s_user_interface_matchmaking_vote(void)
    {
    }
};

/* ---------- prototypes */

extern void user_interface_matchmaking_abort(void);
extern bool user_interface_matchmaking_get_hopper_description(unsigned short hopper_identifier, wchar_t * const description);
extern long user_interface_matchmaking_get_category_ids(short (&category_ids)[16]);
extern bool user_interface_matchmaking_get_category_name(short category_identifier, wchar_t * const name);
extern bool user_interface_matchmaking_get_category_description(short category_identifier, wchar_t * const description);
extern long user_interface_matchmaking_get_category_image_index(short category_identifier);
extern long user_interface_matchmaking_get_hopper_ids(short category_id, unsigned short (&hopper_ids)[32]);
extern e_network_file_load_status user_interface_matchmaking_hopper_catalog_load_status(void);
extern bool user_interface_matchmaking_get_hopper_information(unsigned short hopper_identifier, s_hopper_information * out_hopper_information);
extern bool user_interface_matchmaking_set_hopper(unsigned short hopper_identifier);
extern unsigned short user_interface_matchmaking_get_hopper(void);
extern void user_interface_matchmaking_get_matchmaking_progress(s_life_cycle_matchmaking_progress * progress_out);
extern void user_interface_matchmaking_test_get_fake_progress(void);
extern s_replicated_life_cycle_matchmaking_progress_search_criteria const * user_interface_matchmaking_get_search_criteria(s_life_cycle_matchmaking_progress const * progress);
extern bool user_interface_matchmaking_squad_set_preferences(t_matchmaking_preference_flags preferences);
extern t_matchmaking_preference_flags user_interface_matchmaking_squad_get_preferences(void);
extern bool user_interface_squad_get_hopper_statistics(unsigned short hopper_identifier, s_matchmaking_single_hopper_statistics * hopper_statistics);
extern bool user_interface_squad_get_current_hopper_statistics(s_matchmaking_single_hopper_statistics * hopper_statistics);
extern bool user_interface_squad_set_matchmaking_tip(long matchmaking_tip_index);
extern long user_interface_squad_get_matchmaking_tip(void);
extern bool user_interface_group_set_matchmaking_vote(long round_index, s_user_interface_matchmaking_vote const * vote);

/* ---------- globals */

extern long g_network_matchmaking_fake_progress_stage;

/* ---------- public code */

#endif // __USER_INTERFACE_MATCHMAKING_H__
