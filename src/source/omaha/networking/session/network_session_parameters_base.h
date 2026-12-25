#pragma once
#ifndef __NETWORK_SESSION_PARAMETERS_BASE_H__
#define __NETWORK_SESSION_PARAMETERS_BASE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
class c_network_session;
enum e_network_session_parameter_type;

enum e_network_session_parameter_base_flags
{
    _network_session_parameter_valid_bit = 0,
    _network_session_parameter_desires_change_request_bit = 1,
    k_network_session_parameter_base_flags_count
};

enum e_parameter_update_priority
{
    k_parameter_update_priority_none = -1,
    _parameter_update_priority_default = 0,
    _parameter_update_priority_high = 1,
    _parameter_update_priority_low = 2,
    k_parameter_update_priority_count
};

enum e_parameter_change_request_access
{
    k_parameter_change_request_access_none = -1,
    _parameter_change_request_access_default = 0,
    _parameter_change_request_access_leader = 1,
    _parameter_change_request_access_peer = 2,
    k_parameter_change_request_access_count
};

struct s_network_session_parameter_update
{
    void * payload;
};

struct s_network_session_parameter_speculative_migration
{
    long m_field_00;
    float m_required_quality_improvement;

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
};

class c_network_session_parameter_base
{
public:
    bool get_allowed(void) const;
    bool set_allowed(void) const;
    char const * get_set_denied_reason(void) const;
    bool change_request_allowed(void) const;
    char const * get_change_request_denied_reason(void) const;
    bool desires_change_request(void) const;

protected:
    c_network_session_parameter_base(void);
    char const * get_session_description(void) const;
    void set_update_required(void);
    void set_desires_change_request(void);

    virtual void validate_buffer(long size, void const * buffer, void * old_buffer, void * new_buffer);
    virtual void notify_set_update_required(void);
    virtual void notify_set_change_request(void);
    virtual void notify_update_payload_sent_to_peer(long peer_index);
    virtual void notify_change_request_payload_sent(void);
    virtual bool can_set_peer_no_longer_requires_update(long peer_index);
    virtual bool can_clear_change_request_desired(void);
    virtual bool parameter_data_ready_for_consumption(void) const;
    virtual bool is_chunked(void) const;
    virtual bool change_request_incoming(void) const;
    virtual void get_update_payload(long peer_index, void * payload_out) const = 0;
    virtual long get_update_payload_size(void) const = 0;
    virtual bool handle_update_payload(void const * payload) = 0;
    virtual void get_change_request_payload(long peer_index, long payload_size, void * payload_out) const = 0;
    virtual long get_change_request_payload_size(void) const = 0;
    virtual bool handle_change_request_payload(void const * payload) = 0;
    virtual void notify_reset_peer_state(long peer_index) = 0;
    virtual void notify_clear(void) = 0;
    virtual void notify_transition_state_to_become_host(void) = 0;
    void transition_state_to_become_host(void);
    void reset_peer_state(long peer_index);
    void notify_change_request_sent(void);
    void notify_clear_sent_to_peer(long peer_index);
    void notify_update_sent_to_peer(long peer_index);
    void clear(void);
    unsigned long get_last_peer_update_timestamp(long peer_index) const;
    e_parameter_update_priority get_update_priority(void) const;
    e_parameter_change_request_access get_change_request_access(void) const;
    bool peer_requires_clear(long peer_index) const;
    bool peer_requires_update(long peer_index) const;
    long get_change_request_size(void) const;
    bool handle_change_request(void const * change_request, long change_request_size);
    void build_change_request(long local_peer_index, long host_peer_index, void * payload, long payload_size) const;
    long get_update_size(void) const;
    bool handle_update(s_network_session_parameter_update const * update, long update_size);
    void build_update(long peer_index, s_network_session_parameter_update * update, long update_size) const;
    void set_transmission_periods(float update_transmission_period, float change_request_transmission_period);
    void initialize(e_network_session_parameter_type parameter_type, char const * parameter_type_description, e_parameter_update_priority update_priority, e_parameter_change_request_access change_request_access, c_network_session * session);

    friend class c_network_session_parameters;

    e_network_session_parameter_type m_parameter_type;
    char const * m_parameter_type_description;
    c_network_session * m_session;

private:
    void set_peer_no_longer_requires_update(long peer_index);
    void set_peer_no_longer_requires_clear(long peer_index);
    void set_change_request_no_longer_desired(void);

    e_parameter_update_priority m_update_priority; // 0x10
    e_parameter_change_request_access m_change_request_access; // 0x14
    float m_update_transmission_period; // 0x18
    float m_change_request_transmission_period; // 0x1C
    c_flags<long, unsigned long, 16> m_transmitted_peer_updates; // 0x20
    c_flags<long, unsigned long, 16> m_transmitted_peer_clears; // 0x24
    s_static_array<unsigned long, 16> m_last_peer_update_timestamps; // 0x28
    long m_last_change_request_timestamp; // 0x68
    c_flags<e_network_session_parameter_base_flags, unsigned char, k_network_session_parameter_base_flags_count> m_flags; // 0x6C
};

template<typename t_type>
class c_generic_network_session_parameter_data :
    public c_network_session_parameter_base
{
public:
    c_generic_network_session_parameter_data(void);

protected:
    virtual void notify_reset_peer_state(long peer_index);
    virtual void notify_clear(void);
    virtual void notify_transition_state_to_become_host(void);

    void validate(void)
    {
        t_type old_data;
        t_type new_data;
        validate_buffer(sizeof(t_type), &m_parameter_data, &old_data, &new_data);
    }

    void validate_request(void)
    {
        t_type old_data;
        t_type new_data;
        validate_buffer(sizeof(t_type), &m_request_data, &old_data, &new_data);
    }

    t_type m_parameter_data;
    t_type m_request_data;

private:
    virtual void get_update_payload(long peer_index, void * payload_out) const;
    virtual long get_update_payload_size(void) const;
    virtual bool handle_update_payload(void const * payload);
    virtual void get_change_request_payload(long peer_index, long payload_size, void * payload_out) const;
    virtual long get_change_request_payload_size(void) const;
    virtual bool handle_change_request_payload(void const * payload);
    void clear_internal(void);
};

template<typename t_type>
class c_generic_network_session_parameter :
    public c_generic_network_session_parameter_data<t_type>
{
public:
    virtual t_type const * get(void) const;
    virtual t_type const * get_request(void) const;
    virtual bool set(t_type const * parameter);
    virtual bool request_change(t_type const * parameter);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETERS_BASE_H__
