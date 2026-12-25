#pragma once
#ifndef __ONLINE_SESSION_SEARCH_XENON_H__
#define __ONLINE_SESSION_SEARCH_XENON_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\input\controllers.h"
#include "omaha\networking\online\online_constants_xenon.h"

/* ---------- constants */

enum e_controller_index;

enum e_online_session_search_status
{
    _online_session_search_status_none = 0,
    _online_session_search_status_searching = 1,
    _online_session_search_status_succeeded = 2,
    _online_session_search_status_failed = 3,
    k_online_session_search_status_count
};

/* ---------- definitions */

struct s_online_session_search_by_id_result
{
    s_transport_secure_identifier session_id; // 0x00
    s_transport_secure_address host_address; // 0x08
    s_transport_secure_key key; // 0x2C
}; // 0x3C

struct s_online_session_search_by_id_results
{
    long result_count; // 0x000
    s_static_array<s_online_session_search_by_id_result, 16> results; // 0x004
}; // 0x3C4

struct s_online_session_search_parameters
{
    e_online_session_search_query_id query; // 0x000
    e_controller_index controller_index; // 0x004
    long context_count; // 0x008
    s_static_array<s_online_context, 6> contexts; // 0x00C
    long property_count; // 0x03C
    s_static_array<s_online_property, 23> properties; // 0x040
    long weighted_context_count; // 0x268
    s_static_array<s_online_context, 6> weighted_contexts; // 0x26C
    long weighted_property_count; // 0x29C
    s_static_array<s_online_weighted_property, 17> weighted_properties; // 0x2A0
};

struct s_online_session_search_result
{
    wchar_t session_name[32]; // 0x00
    s_transport_session_description description; // 0x40
    long open_public_slots; // 0x7C
    long open_private_slots; // 0x80
    long filled_public_slots; // 0x84
    long filled_private_slots; // 0x88
    long property_count; // 0x8C
    s_static_array<s_online_property, 4> properties; // 0x90
    long context_count; // 0xF0
    s_static_array<s_online_context, 2> contexts; // 0xF4
}; // 0x108

struct s_online_session_search_results
{
    long result_count; // 0x0
    s_static_array<s_online_session_search_result, 50> results; // 0x8
}; // 0x3398

/* ---------- prototypes */

extern bool online_session_search_by_id_initiate(long session_count, s_transport_secure_identifier const * session_ids, e_controller_index controller_index);
extern e_online_session_search_status online_session_search_by_id_get_status(void);
extern bool online_session_search_by_id_get_results(s_online_session_search_by_id_results * out_results);

extern void online_session_search_initialize(void);
extern void online_session_search_dispose(void);
extern bool online_session_search_initiate(s_online_session_search_parameters const * search_parameters);
extern e_online_session_search_status online_session_search_get_status(void);
extern bool online_session_search_get_results(s_online_session_search_results * out_results);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_SESSION_SEARCH_XENON_H__
