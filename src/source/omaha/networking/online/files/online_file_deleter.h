#pragma once
#ifndef __ONLINE_FILE_DELETER_H__
#define __ONLINE_FILE_DELETER_H__

/* ---------- headers */

#include "omaha\networking\logic\storage\network_http_request_queue.h"

/* ---------- constants */

/* ---------- definitions */

class c_online_files_deleter
{
public:
    c_online_files_deleter(void);
    void start(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_id);
    void stop(void);
    bool is_busy(void) const;
    bool succeeded(void);
    bool failed(void);
    void update(void);

private:
    unsigned __int64 m_user_xuid; // 0x0
    unsigned __int64 m_share_id; // 0x8
    unsigned __int64 m_server_id; // 0x10
    long m_request_cookie; // 0x18
    e_network_http_request_result m_request_result; // 0x1C
    char m_response_buffer[1024]; // 0x20
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_DELETER_H__

