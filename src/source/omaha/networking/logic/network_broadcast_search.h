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
class c_network_link;
class c_network_message_gateway;

struct s_network_broadcast_search_globals
{
    bool initialized;                               // 0x00
    c_network_link * link;                          // 0x04
    c_network_message_gateway * message_gateway;    // 0x08
    bool search_active;                             // 0x0C
    bool sessions_updated;                          // 0x0D
    unsigned long last_broadcast_message_sent;      // 0x10
    unsigned __int64 search_nonce;                  // 0x18
    long maximum_session_count;                     // 0x20
    s_available_session * session_storage;          // 0x24
};
typedef char s_network_broadcast_search_globals_size_check[sizeof(s_network_broadcast_search_globals) == 40 ? 1 : -1];

/* ---------- prototypes */

extern bool network_broadcast_search_initialize(c_network_link * link, c_network_message_gateway * message_gateway);
extern void network_broadcast_search_dispose(void);
extern bool network_broadcast_search_begin(e_controller_index controller_index, long maximum_session_count, s_available_session * session_storage);
extern void network_broadcast_search_end(void);
extern bool network_broadcast_search_active(unsigned __int64 * out_nonce);
extern void network_broadcast_search_update(void);
extern void network_broadcast_search_handle_reply(transport_address const * address, s_network_message_broadcast_reply const * message);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_BROADCAST_SEARCH_H__
