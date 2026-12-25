#pragma once
#ifndef __LOGIC_SESSION_TRACKER_H__
#define __LOGIC_SESSION_TRACKER_H__

/* ---------- headers */

#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\transport\transport_qos.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

enum e_network_session_tracker_sort_method
{
    _network_session_tracker_sort_none = 0,
    _network_session_tracker_sort_desirability = 1,
    k_network_session_tracker_sort_method_count = 2
};

enum e_network_session_tracker_session_status
{
    _tracked_session_status_none = 0,
    _tracked_session_qos_needed = 1,
    _tracked_session_completed_probe_only_qos = 2,
    _tracked_session_completed_full_qos = 3,
    _tracked_session_unsuitable = 4,
    k_tracked_session_status_count = 5
};

enum e_network_session_tracker_session_unsuitable_reason
{
    _session_unsuitable_reason_none = 0,
    _session_unsuitable_qos_refused = 1,
    _session_unsuitable_qos_unreachable = 2,
    _session_unsuitable_qos_failed_to_get_result = 3,
    _session_unsuitable_qos_payload_empty = 4,
    _session_unsuitable_qos_payload_failed_to_decode = 5,
    _session_unsuitable_qos_payload_wrong_type = 6,
    _session_unsuitable_qos_timeout = 7,
    _session_unsuitable_qos_incompatible_version = 8,
    _session_unsuitable_qos_unknown = 9,
    _session_unsuitable_previously_marked_unsuitable = 10,
    _session_unsuitable_join_failed = 11,
    _session_unsuitable_latency = 12,
    _session_unsuitable_undesirable = 13,
    k_network_session_tracker_session_unsuitable_reason_count = 14
};

/* ---------- definitions */

class c_matchmaking_quality;

struct s_network_session_tracker_session_data
{
    char name[16]; // 0x0
    s_transport_session_description description; // 0x10
    s_transport_qos_result qos_result; // 0x4C
    unsigned char m_pad_6C[4];
    s_network_session_status_data status_data; // 0x70
    long search_query_index; // 0x12E0
    float initial_session_score; // 0x12E4
    float desirability; // 0x12E8
    unsigned char m_pad_12EC[4];
}; // 0x12F0

struct s_network_session_tracker_session_status
{
    e_network_session_tracker_session_status status; // 0x0
    long insertion_index; // 0x4
    e_network_session_tracker_session_unsuitable_reason unsuitable_reason; // 0x8
}; // 0xC

/* ---------- prototypes */

extern bool network_session_tracker_initialize(void);
extern void network_session_tracker_dispose(void);
extern void network_session_tracker_update(void);
extern bool network_session_tracker_start(
    e_network_session_tracker_sort_method sort_method,
    e_network_session_qos_status_data_type expected_qos_data_type,
    c_matchmaking_quality * matchmaking_quality);
extern void network_session_tracker_stop(void);
extern void network_session_tracker_clear(void);
extern void network_session_tracker_clear_unsuitable_session_cache(void);
extern void network_session_tracker_clear_unsuitable_session_cache_below_latency(long latency);
extern bool network_session_tracker_track_session(char const * session_name, float score, s_transport_session_description const * session_description);
extern void network_session_tracker_mark_session_unsuitable(s_transport_session_description const * session_description, e_network_session_tracker_session_unsuitable_reason reason);
extern bool network_session_tracker_try_and_mark_session_unsuitable(s_transport_session_description const * session_description, e_network_session_tracker_session_unsuitable_reason reason);
extern long network_session_tracker_get_session_count(void);
extern void network_session_tracker_get_session_status(long tracked_session_index, s_network_session_tracker_session_status * status_out);
extern bool network_session_tracker_get_session_data(long tracked_session_index, s_network_session_tracker_session_data * session_data_out);
extern void network_session_tracker_log_session(long tracked_session_index);
extern bool network_session_tracker_session_contacted(long tracked_session_index);

/* ---------- globals */

/* ---------- public code */

#endif // __LOGIC_SESSION_TRACKER_H__

