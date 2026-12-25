#pragma once
#ifndef __NETWORK_SESSION_SECURITY_H__
#define __NETWORK_SESSION_SECURITY_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

enum e_network_session_security_constants
{
    k_network_session_security_failure_cache_size = 128
};

/* ---------- definitions */

class c_network_session;
struct s_network_message_security;

class c_network_session_security
{
public:
    enum e_security_state
    {
        _security_state_idle = 0,
        _security_state_challenging = 1,
        k_security_state_count = 2
    };

    enum e_security_challenge_result
    {
        _security_challenge_result_none = 0,
        _security_challenge_result_succeeded = 1,
        _security_challenge_result_lost_connection = 2,
        _security_challenge_result_session_unstable = 3,
        _security_challenge_result_challenge_state_interrupted = 4,
        _security_challenge_result_timeout = 5,
        _security_challenge_result_failure_timeout = 6,
        _security_challenge_result_failure_checksum = 7,
        _security_challenge_result_failure_salt_mismatch = 8,
        k_security_challenge_result_count = 9
    };

    enum e_security_peer_flags
    {
        _security_peer_valid_bit = 0,
        _security_peer_host_bit = 1,
        _security_peer_challenged_bit = 2,
        k_security_peer_flag_count = 3
    };

    enum e_security_challenge_flags
    {
        _security_challenge_host_bit = 0,
        _security_challenge_hit_wire_bit = 1,
        k_security_challenge_flag_count = 2
    };

    struct s_security_peer_data
    {
        c_flags<e_security_peer_flags, unsigned char, k_security_peer_flag_count> flags;
        s_transport_unique_identifier identifier;
        unsigned long last_challenge_time;
    };

    struct s_security_challenge_data
    {
        s_security_challenge_data(void);
        void initialize(void);

        c_flags<e_security_challenge_flags, unsigned char, k_security_challenge_flag_count> flags;
        unsigned long start_time;
        long peer_index;
        s_transport_unique_identifier identifier;
        long client_connection_identifier;
        unsigned char salt[16];
    };

    struct s_security_data
    {
        s_security_data(void);

        e_security_state state;
        s_static_array<s_security_peer_data, 16> peer_data;
        s_security_challenge_data challenge_data;
    };

    c_network_session_security(void);
    void initialize(c_network_session * session);
    void update(void);
    bool handle_message(long peer_index, s_network_message_security const * message);
    void notify_connection_lost_to_peer(long peer_index);

private:
    void synchronize_peer_data_with_session_membership(void);
    void handle_challenge_failure(void);
    void handle_challenge_failure_response_report(void);
    void handle_challenge_failure_response_disconnect(void);
    void handle_challenge_failure_response_dirty_disk(void);
    void handle_challenge_failure_response_machine_file(void);
    void handle_challenge_failure_response_assert(void);
    void set_state(e_security_state state);
    void notify_host_changed(bool became_host, long peer_index);
    void notify_election_in_progress(void);
    e_security_state get_state(void) const;
    bool challenge_result_is_failure(e_security_challenge_result result) const;
    bool challenge_result_is_success(e_security_challenge_result result) const;
    bool should_trigger_response(s_security_challenge_failure_response_configuration const * configuration);
    bool should_issue_challenge_to_peer(long peer_index) const;
    bool handle_challenge(long peer_index, s_network_message_security const * message);
    bool handle_response(long peer_index, s_network_message_security const * message);
    void update_idle(void);
    void start_challenge(long peer_index);
    void update_challenge(void);
    void stop_challenge(e_security_challenge_result result);

    c_network_session * m_session;
    s_security_data m_data;
};

/* ---------- prototypes */

extern void network_session_security_set_challenge_response(char const * response_string, bool enabled, long max_failures);
extern void network_session_security_set_challenge_failure_on_timeout(bool failure_on_timeout);
extern void network_session_security_set_challenge_force_fail(bool force_fail);
extern void network_session_security_disable_challenges(bool disable);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_SECURITY_H__
