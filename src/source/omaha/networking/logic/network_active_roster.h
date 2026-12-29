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

#endif // __NETWORK_ACTIVE_ROSTER_H__
