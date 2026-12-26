#pragma once
#ifndef __USER_INTERFACE_NETWORK_SEARCH_H__
#define __USER_INTERFACE_NETWORK_SEARCH_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_controller_index;
struct s_player_identifier;
struct s_network_session_status_data;
struct s_available_session;

/* ---------- prototypes */

extern bool user_interface_available_squads_initialize(e_controller_index controller_index, long squad_search_flags);
extern void user_interface_available_squads_dispose(void);
extern bool user_interface_available_squads_ready(void);
extern void user_interface_available_squads_set_active(e_controller_index controller_index, bool active);
extern bool user_interface_available_squads_is_search_complete(void);
extern long user_interface_available_squads_iterate(long available_squad_index);
extern long user_interface_available_squads_find_by_player(unsigned __int64 const * xuid, s_player_identifier const * player_identifier);
extern bool user_interface_available_squad_exists(long available_squad_index);
extern s_network_session_status_data const * user_interface_available_squad_get_status(long available_squad_index);
extern s_available_session * user_interface_available_squad_get(long available_squad_index);

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_NETWORK_SEARCH_H__

