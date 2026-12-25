#pragma once
#ifndef __LOGIC_QOS_REPLY_MANAGER_H__
#define __LOGIC_QOS_REPLY_MANAGER_H__

/* ---------- headers */

#include "omaha\cseries\cseries_strings.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\transport\transport_qos.h"

/* ---------- constants */

enum e_live_service_qos_manager_flags
{
    _live_service_qos_manager_qos_in_progress_bit = 0,
    _live_service_qos_manager_qos_completed_bit,
    _live_service_qos_manager_qos_failed_bit,
    k_live_service_qos_manager_flags_count,
};

enum e_qos_reply_mode
{
    _qos_reply_mode_disabled = 0,
    _qos_reply_mode_enabled_with_data,
    _qos_reply_mode_enabled_no_data,
    k_qos_reply_mode_count,
};

/* ---------- definitions */

/* ---------- prototypes */

extern void logic_qos_reply_manager_initialize(void);
extern void logic_qos_reply_manager_dispose(void);
extern void logic_qos_reply_manager_update(void);

struct s_transport_secure_identifier;
typedef c_flags<e_live_service_qos_manager_flags, unsigned char, k_live_service_qos_manager_flags_count> c_live_service_qos_manager_flags;

class c_live_service_qos_manager
{
public:
    void initialize(void);
    void dispose(void);
    void update(void);
    bool original_qos_complete(void) const;
    bool get_live_service_qos(s_transport_qos_result * live_service_qos_out) const;

private:
    static bool connected_to_live(void);

    s_transport_qos_result m_live_service_qos; // 0x00
    c_live_service_qos_manager_flags m_flags; // 0x20
    long m_live_service_qos_index; // 0x24
    unsigned long m_last_attempt_time; // 0x28
};

class c_session_qos_reply_manager
{
public:
    void initialize(void);
    void dispose(void);
    void update(void);
    void get_status(c_static_string<256> * status);

protected:
    virtual bool get_session_id(s_transport_secure_identifier * session_id_out) = 0;
    virtual e_qos_reply_mode get_qos_reply_mode(void) = 0;
    virtual bool qos_data_available(void) = 0;
    virtual bool get_qos_data(s_network_session_status_data * qos_data_out) = 0;
    virtual long get_qos_reply_bandwidth_limit(void) = 0;

private:
    static long get_qos_reply_block(s_network_session_status_data const * qos_status, long max_block_size, unsigned char * block_data);

protected:
    s_network_session_status_data m_saved_qos_status; // 0x08
private:
    bool m_initialized; // 0x1278
    long m_qos_listener_update_timestamp; // 0x127C
};

class c_squad_session_qos_reply_manager :
    public c_session_qos_reply_manager
{
protected:
    virtual bool get_session_id(s_transport_secure_identifier * session_id_out);
    virtual e_qos_reply_mode get_qos_reply_mode(void);
    virtual bool qos_data_available(void);
    virtual long get_qos_reply_bandwidth_limit(void);
    virtual bool get_qos_data(s_network_session_status_data * qos_data_out);
};

class c_posse_session_qos_reply_manager :
    public c_session_qos_reply_manager
{
protected:
    virtual bool get_session_id(s_transport_secure_identifier * session_id_out);
    virtual e_qos_reply_mode get_qos_reply_mode(void);
    virtual bool qos_data_available(void);
    virtual long get_qos_reply_bandwidth_limit(void);
    virtual bool get_qos_data(s_network_session_status_data * qos_data_out);
};

class c_group_session_qos_reply_manager :
    public c_session_qos_reply_manager
{
public:
    bool qos_data_set_for_session(s_transport_secure_identifier const * session_id);

protected:
    virtual bool get_session_id(s_transport_secure_identifier * session_id_out);
    virtual e_qos_reply_mode get_qos_reply_mode(void);
    virtual bool qos_data_available(void);
    virtual long get_qos_reply_bandwidth_limit(void);
    virtual bool get_qos_data(s_network_session_status_data * qos_data_out);
};

struct s_logic_qos_reply_manager_globals
{
    bool initialized; // 0x00
    c_live_service_qos_manager live_service_qos_manager; // 0x04
    c_squad_session_qos_reply_manager squad_qos_reply_manager; // 0x30
    c_posse_session_qos_reply_manager posse_qos_reply_manager; // 0x12B0
    c_group_session_qos_reply_manager group_qos_reply_manager; // 0x2530
};

template<long k_maximum_count>
class c_static_string;

extern bool logic_qos_reply_manager_session_data_set_for_group(s_transport_secure_identifier const * session_id);
extern void logic_qos_reply_manager_get_status(c_static_string<256> * status);
extern bool network_qos_original_qos_complete(void);
extern bool network_qos_get_live_service_qos(s_transport_qos_result * live_service_qos_out);

/* ---------- globals */

/* ---------- public code */

#endif // __LOGIC_QOS_REPLY_MANAGER_H__
