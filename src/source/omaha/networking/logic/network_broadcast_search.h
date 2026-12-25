#pragma once
#ifndef __NETWORK_BROADCAST_SEARCH_H__
#define __NETWORK_BROADCAST_SEARCH_H__

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

struct s_available_session;
struct s_network_message_broadcast_reply;
struct transport_address;

/* ---------- prototypes */

extern bool network_broadcast_search_begin(e_controller_index controller_index, long maximum_session_count, s_available_session * session_storage);
extern void network_broadcast_search_end(void);
extern bool network_broadcast_search_active(unsigned __int64 * out_nonce);
extern void network_broadcast_search_handle_reply(transport_address const * address, s_network_message_broadcast_reply const * message);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_BROADCAST_SEARCH_H__
