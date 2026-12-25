#pragma once
#ifndef __LOGIC_QOS_REPLY_MANAGER_H__
#define __LOGIC_QOS_REPLY_MANAGER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

struct s_transport_secure_identifier;

template<long k_maximum_count>
class c_static_string;

extern bool logic_qos_reply_manager_session_data_set_for_group(s_transport_secure_identifier const * session_id);
extern void logic_qos_reply_manager_get_status(c_static_string<256> * out_status);

/* ---------- globals */

/* ---------- public code */

#endif // __LOGIC_QOS_REPLY_MANAGER_H__

