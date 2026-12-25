#pragma once
#ifndef __NETWORK_SESSION_MANAGER_H__
#define __NETWORK_SESSION_MANAGER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_network_session;
struct s_transport_secure_identifier;

class c_network_session_manager
{
public:
    bool initialize_session_manager(void);
    void destroy_session_manager(void);
    void register_session(c_network_session * session);
    void deregister_session(c_network_session const * session);
    c_network_session * get_session(s_transport_secure_identifier const * session_id) const;
    c_network_session * get_session(long session_index) const;
    c_network_session * get_session_from_managed_session_index(long managed_session_index) const;

private:
    c_network_session * m_sessions[4]; // 0x0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_MANAGER_H__
