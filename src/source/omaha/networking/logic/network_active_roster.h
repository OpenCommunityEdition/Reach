#pragma once
#ifndef __NETWORK_ACTIVE_ROSTER_H__
#define __NETWORK_ACTIVE_ROSTER_H__

/* ---------- headers */

#include "omaha\networking\logic\network_active_roster_join_manager.h"

/* ---------- constants */

enum e_controller_index;

enum e_network_active_roster_mode
{
    _network_active_roster_mode_none = 0,
    _network_active_roster_mode_friends = 1,
    _network_active_roster_mode_xbox_live_party = 2,
    k_network_active_roster_mode_count = 3
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool network_active_roster_initialize(void);
extern void network_active_roster_dispose(void);
extern void network_active_roster_update(void);

extern long network_active_roster_live_qos_active_count(void);
extern long network_active_roster_live_session_query_count(void);
extern long network_active_roster_lsp_presence_query_count(void);
extern bool network_active_roster_get_mode(e_controller_index * controller_index, e_network_active_roster_mode * mode);
extern bool network_active_roster_set_mode(e_controller_index controller_index, e_network_active_roster_mode mode);
extern struct s_network_session_status_data const * network_active_roster_get_player_squad_status(long absolute_player_index);
extern struct s_network_session_status_data const * network_active_roster_get_player_squad_status_by_xuid(unsigned __int64 xuid);

/* ---------- globals */

/* ---------- public code */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\network_game_definitions.h"
#include "omaha\networking\transport\transport_security.h"

enum e_active_roster_player_detail_level
{
    _active_roster_player_detail_level_minimal = 0,
    _active_roster_player_detail_level_full = 1,
    k_active_roster_player_detail_level_count
};

enum e_network_active_roster_player_flags
{
    _network_active_roster_player_live_presence_valid_bit = 0,
    _network_active_roster_player_lsp_presence_valid_bit = 2,
    _network_active_roster_player_squad_status_valid_bit = 3,
    _network_active_roster_player_lsp_presence_queried_bit = 6,
    _network_active_roster_player_squad_status_queried_bit = 7,
    _network_active_roster_player_join_target_bit = 8,
    _network_active_roster_player_joinable_bit = 9,
    k_network_active_roster_player_flags_count = 10
};

enum e_network_active_roster_player_live_state_flags
{
    _network_active_roster_player_live_state_online_bit = 0,
    _network_active_roster_player_live_state_playing_bit = 1,
    _network_active_roster_player_live_state_away_bit = 9,
    _network_active_roster_player_live_state_busy_bit = 10,
    k_network_active_roster_player_live_state_flags_count = 19
};

enum e_gui_game_mode;
enum e_session_game_mode;
enum e_map_id;

struct s_network_active_roster_player_live_presence
{
    unsigned long title_id;                                 // 0x00
    s_transport_secure_identifier session_id;               // 0x04
    wchar_t presence[64];                                   // 0x0C
    unsigned char state_details[0x98 - 0x8C];               // 0x8C
};
typedef char s_network_active_roster_player_live_presence_size_check[sizeof(s_network_active_roster_player_live_presence) == 0x98 ? 1 : -1];

#pragma pack(push, 1)
struct s_lsp_presence_player_query_player_response_data
{
    unsigned char header[0x08];                             // 0x00
    unsigned __int64 xuid;                                  // 0x08
    unsigned char identity_data[0x12 - 0x10];               // 0x10
    unsigned short bungienet_user_flags;                    // 0x12
    char player_grade;                                      // 0x14
    char player_sub_grade;                                  // 0x15
    unsigned char appearance_header[0x18 - 0x16];           // 0x16
    s_static_array<unsigned char, 40> appearance_data;      // 0x18
    c_enum_no_init<e_gui_game_mode, char, -1, 7> activity;  // 0x40
    c_enum_no_init<e_session_game_mode, unsigned char, 0, 5> session_game_mode; // 0x41
    unsigned char session_flags[0x44 - 0x42];               // 0x42
    s_network_session_privacy_mode privacy_mode;            // 0x44
    bool has_teams;                                         // 0x48
    unsigned char max_player_count;                         // 0x49
    unsigned char public_player_count;                      // 0x4A
    unsigned char private_reserved_count;                   // 0x4B
    unsigned char private_player_count;                     // 0x4C
    unsigned char map_header[0xDD - 0x4D];                  // 0x4D
    e_map_id map_id;                                        // 0xDD
    unsigned char trailing[0x108 - 0xE1];                   // 0xE1
};
#pragma pack(pop)
typedef char s_lsp_presence_player_query_player_response_data_size_check[sizeof(s_lsp_presence_player_query_player_response_data) == 0x108 ? 1 : -1];

struct s_network_active_roster_player
{
    s_network_active_roster_player(void);

    long absolute_player_index;                             // 0x000
    c_flags_no_init<e_network_active_roster_player_flags, unsigned short, k_network_active_roster_player_flags_count> flags; // 0x004
    unsigned char reserved_006[2];                          // 0x006
    long detail_level;                                      // 0x008
    s_static_string<16> gamertag;                           // 0x00C
    unsigned char reserved_01C[4];                          // 0x01C
    unsigned __int64 xuid;                                  // 0x020
    unsigned char reserved_028[4];                          // 0x028
    s_network_active_roster_player_live_presence live_presence; // 0x02C..0x0C4
    unsigned char reserved_0C4[0x104 - 0x0C4];              // 0x0C4
    s_lsp_presence_player_query_player_response_data lsp_presence_data; // 0x104..0x20C
    unsigned char reserved_20C[4];                          // 0x20C
    unsigned long squad_status_timestamp;                   // 0x210
    unsigned long lsp_presence_timestamp;                   // 0x214
    unsigned long squad_status_update_time;                 // 0x218
    unsigned long lsp_presence_update_time;                 // 0x21C
};
typedef char s_network_active_roster_player_size_check[sizeof(s_network_active_roster_player) == 0x220 ? 1 : -1];

extern bool network_active_roster_get_player_count(long * out_player_count);
extern bool network_active_roster_get_player(long absolute_player_index, s_network_active_roster_player * out_player);
extern bool network_active_roster_set_player_detail_level(long absolute_player_index, e_active_roster_player_detail_level detail_level);

extern long network_active_roster_get_player_index_by_xuid(unsigned __int64 xuid);

#endif // __NETWORK_ACTIVE_ROSTER_H__