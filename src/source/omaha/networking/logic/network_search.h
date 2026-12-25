#pragma once
#ifndef __NETWORK_SEARCH_H__
#define __NETWORK_SEARCH_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\transport\transport_qos.h"

/* ---------- constants */

enum e_session_search_category
{
    _category_system_link = 0,
    _category_dummy_sessions = 1,

    k_number_of_session_search_categories,
};

/* ---------- definitions */

class c_allocation_interface;

struct s_available_session
{
    bool session_valid;                         // 0x0000
    unsigned long last_update_timestamp;        // 0x0004
    bool connect_established;                   // 0x0008
    bool qos_successful;                        // 0x0009
    long qos_target_status;                     // 0x000C
    s_transport_qos_result qos_result;          // 0x0010 (size 0x14)
    unsigned char m_unknown_24[0x0C];           // 0x0024
    bool status_data_valid;                     // 0x0030
    unsigned char m_unknown_31[0x07];           // 0x0031
    s_network_session_status_data status_data;  // 0x0038 (size 0x1270)
};
typedef char s_available_session_size_check[sizeof(s_available_session) == 4776 ? 1 : -1];

struct s_network_search_globals
{
    e_session_search_category search_category;            // 0x00
    long reference_count;                                 // 0x04
    long maximum_sessions;                                // 0x08
    long squad_search_flags;                              // 0x0C
    c_allocation_interface * available_sessions_allocator;// 0x10
    long available_sessions_count;                        // 0x14
    s_available_session * available_sessions;             // 0x18
};
typedef char s_network_search_globals_size_check[sizeof(s_network_search_globals) == 28 ? 1 : -1];

/* ---------- prototypes */

extern bool network_search_initialize(void);
extern void network_search_dispose(void);
extern bool network_search_start(e_controller_index controller_index, e_session_search_category category, long maximum_sessions, long available_squad_search_flags, c_allocation_interface * session_allocator);
extern void network_search_stop(void);
extern bool network_search_is_complete(void);
extern void network_search_active(e_controller_index controller_index, bool active);
extern long network_search_session_count(void);
extern s_available_session * network_search_session(long session_index);
extern bool network_search_alive(void);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SEARCH_H__
