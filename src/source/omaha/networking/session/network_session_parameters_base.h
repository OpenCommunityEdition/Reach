#pragma once
#ifndef __NETWORK_SESSION_PARAMETERS_BASE_H__
#define __NETWORK_SESSION_PARAMETERS_BASE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
class c_network_session;
enum e_network_session_parameter_type;

struct s_network_session_parameter_quality_data
{
    long m_field_00;
    float m_field_04;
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

    virtual void validate_buffer(long size, void const * buffer, void * old_buffer, void * new_buffer) {}
    virtual void notify_set_update_required(void) {}
    virtual void notify_set_change_request(void) {}
    virtual void notify_update_payload_sent_to_peer(long peer_index) {}
    virtual void notify_change_request_payload_sent(void) {}
    virtual bool can_set_peer_no_longer_requires_update(long peer_index) { return true; }
    virtual bool can_clear_change_request_desired(void) { return true; }
    virtual bool parameter_data_ready_for_consumption(void) const { return true; }
    virtual bool is_chunked(void) const { return false; }
    virtual bool change_request_incoming(void) const { return false; }
    // pure in the target; left non-pure until the derived parameter classes held by value declare their overrides
    virtual void get_update_payload(long peer_index, void * payload_out) const;
    virtual long get_update_payload_size(void) const;
    virtual bool handle_update_payload(void const * payload);
    virtual void get_change_request_payload(long peer_index, long payload_size, void * payload_out) const;
    virtual long get_change_request_payload_size(void) const;
    virtual bool handle_change_request_payload(void const * payload);
    virtual void notify_reset_peer_state(long peer_index);
    virtual void notify_clear(void);
    virtual void notify_transition_state_to_become_host(void);

    e_network_session_parameter_type m_parameter_type;
    char const * m_parameter_type_description;
    c_network_session * m_session;
    unsigned char m_pad_10[0x60];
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

class c_network_session_parameter_quality :
    public c_network_session_parameter_base
{
public:
    virtual s_network_session_parameter_quality_data const * get_value_internal(void) const { return 0; }
    virtual void vslot_20(void) {}
    virtual void set_speculative_migration(s_network_session_parameter_speculative_migration const * migration) {}
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETERS_BASE_H__
