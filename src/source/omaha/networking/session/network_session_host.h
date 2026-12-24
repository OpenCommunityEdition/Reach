#pragma once
#ifndef __NETWORK_SESSION_HOST_H__
#define __NETWORK_SESSION_HOST_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\network_configuration.h"

/* ---------- constants */

enum e_network_session_find_host_peer_result_flag
{
    _network_session_find_host_peer_result_flag_disallowed_or_banned = 0,
    _network_session_find_host_peer_result_flag_undesirable_but_permitted = 1,
    _network_session_find_host_peer_result_flag_full_connectivity = 2,
    k_network_session_find_host_peer_result_flag_count = 3
};

/* ---------- definitions */

class c_network_session;
struct s_network_session_find_host_results;
enum e_network_session_find_host_flags;
enum e_network_session_find_host_log_level;
#if !defined(__STATIC_STRING_H__) && !defined(__CSERIES_STRINGS_H__)
template<long k_maximum_count>
struct c_static_string;
#endif

struct s_network_session_find_host_peer_result_flag_string_resolver
{
    static void to_string(e_network_session_find_host_peer_result_flag value, c_static_string<64> * buffer);
};

typedef c_enum_no_init<
    e_network_session_find_host_peer_result_flag,
    unsigned char,
    0,
    k_network_session_find_host_peer_result_flag_count,
    s_network_session_find_host_peer_result_flag_string_resolver> c_network_session_find_host_peer_result_flag;

struct s_network_session_find_host_per_peer_result
{
    long peer_index;
    long requirements_met_count;
    float quality;
    c_flags<
        e_network_session_find_host_peer_result_flag,
        unsigned char,
        k_network_session_find_host_peer_result_flag_count,
        s_network_session_find_host_peer_result_flag_string_resolver> result_flags;
};

struct s_host_selection_peer_working_data
{
    bool valid;
    s_static_array<float, k_host_selection_factor_count> factors;
    c_flags<e_host_selection_factor, unsigned long, k_host_selection_factor_count, s_host_selection_factor_string_resolver> met_requirements;
    float quality;
    c_flags<
        e_network_session_find_host_peer_result_flag,
        unsigned char,
        k_network_session_find_host_peer_result_flag_count,
        s_network_session_find_host_peer_result_flag_string_resolver> result_flags;
    c_flags<e_network_banhammer_ban_flags, unsigned short, k_network_banhammer_ban_flags_count> ban_flags;
};

class c_host_selector
{
public:
    c_host_selector(
        c_network_session const * session,
        e_host_selection_mode selection_mode,
        c_flags<e_network_session_find_host_flags, unsigned char, 2> flags,
        e_network_session_find_host_log_level log_level,
        long minimum_peer_count,
        c_flags<long, unsigned long, 16> allowed_peers,
        c_flags<long, unsigned long, 16> preferred_peers,
        bool use_posse);

    void select_host(s_network_session_find_host_results * results);

private:
    void postprocess_parameters(void);
    void log_initial_state(void);
    void calculate_lowest_channel_packet_loss_pct(void);
    void peer_evaluate_host_qualifications(long peer_index);
    void gather_peer_factors(long peer_index);
    void test_peer_requirements(long peer_index);
    void evaluate_peer_quality(long peer_index);
    static bool qsort_compare_peers(long a, long b, void const * context);
    static bool qsort_compare_strict_sort_elements(long a, long b, void const * context);
    void sort(void);
    void build_results(s_network_session_find_host_results * results);

    c_network_session const * m_session;
    e_host_selection_mode m_selection_mode;
    c_flags<e_network_session_find_host_flags, unsigned char, 2> m_flags;
    e_network_session_find_host_log_level m_log_level;
    long m_minimum_peer_count;
    c_flags<long, unsigned long, 16> m_allowed_peers;
    c_flags<long, unsigned long, 16> m_preferred_peers;
    bool m_use_posse;
    c_flags<long, unsigned long, 16> m_valid_peers;
    c_flags<e_host_selection_factor, unsigned long, k_host_selection_factor_count, s_host_selection_factor_string_resolver> m_active_factors;
    s_static_array<e_host_selection_factor, k_host_selection_factor_count> m_sorted_factors;
    s_static_array<long, 16> m_sorted_peer_indices;
    float m_lowest_channel_packet_loss_pct;
    s_static_array<s_host_selection_peer_working_data, 16> m_peer_data;
};

/* ---------- prototypes */

extern bool factor_correlates_with_quality(e_host_selection_factor factor);

/* ---------- globals */

extern bool net_host_selection_logging_verbose;

/* ---------- public code */

#endif // __NETWORK_SESSION_HOST_H__
