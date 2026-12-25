#pragma once
#ifndef __NETWORK_SESSION_PARAMETERS_BASE_H__
#define __NETWORK_SESSION_PARAMETERS_BASE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
class c_network_session;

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

protected:
    char const * get_session_description(void) const;
    void set_update_required(void);
    void set_desires_change_request(void);

    virtual void validate_buffer(long size, void const * buffer, void * old_buffer, void * new_buffer) {}
    virtual void vslot_01(void) {}
    virtual void vslot_02(void) {}
    virtual void vslot_03(void) {}
    virtual void vslot_04(void) {}
    virtual void vslot_05(void) {}
    virtual void vslot_06(void) {}
    virtual void vslot_07(void) {}
    virtual void vslot_08(void) {}
    virtual void vslot_09(void) {}
    virtual void vslot_10(void) {}
    virtual void vslot_11(void) {}
    virtual void vslot_12(void) {}
    virtual void vslot_13(void) {}
    virtual void vslot_14(void) {}
    virtual void vslot_15(void) {}
    virtual void vslot_16(void) {}
    virtual void vslot_17(void) {}
    virtual void vslot_18(void) {}

    unsigned char m_pad_04[0x08];
    c_network_session * m_session;
    unsigned char m_pad_10[0x60];
};

template<typename t_type>
class c_generic_network_session_parameter_data :
    public c_network_session_parameter_base
{
protected:
    void validate(void)
    {
        t_type previous_data;
        t_type validated_data;
        validate_buffer(sizeof(t_type), &m_parameter_data, &previous_data, &validated_data);
    }

    void validate_request(void)
    {
        t_type old_data;
        t_type new_data;
        validate_buffer(sizeof(t_type), &m_request_data, &old_data, &new_data);
    }

    t_type m_parameter_data;
    t_type m_request_data;
};

template<typename t_type>
class c_generic_network_session_parameter :
    public c_generic_network_session_parameter_data<t_type>
{
public:
    virtual t_type const * get(void) const { return 0; }
    virtual t_type const * get_request(void) const { return 0; }
    virtual bool set(t_type const * value) { return false; }
    virtual bool request_change(t_type const * value) { return false; }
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
