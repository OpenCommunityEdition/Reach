#ifndef __ONLINE_FILE_REQUEST_H__
#define __ONLINE_FILE_REQUEST_H__
#pragma once

/* ---------- headers */

#include "omaha\networking\logic\storage\network_http_request_queue.h"

/* ---------- constants */

/* ---------- definitions */

class c_online_files_transient_request
{
public:
    c_online_files_transient_request(void * response_buffer, long response_buffer_size);
    ~c_online_files_transient_request(void);

    bool start(c_network_http_request_description const * description, e_online_lsp_service_type service_type);
    e_network_http_request_result get_status(long * out_bytes_read, e_network_http_request_queue_failure_reason * out_failure_reason, long * out_http_response_code);
    void reset(void);
    bool is_busy(void) const;
    bool is_complete(void) const;
    bool succeeded(void) const;
    bool failed(void) const;
    char const * get_response_buffer(void) const;
    long get_response_buffer_size(void) const;

private:
    char * m_response_buffer; // 0x0
    long m_response_buffer_size; // 0x4
    e_network_http_request_result m_status; // 0x8
    c_network_http_request_handle<_network_http_request_queue_type_optional> m_request_cookie; // 0xC
}; // 0x10

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void c_online_files_transient_request::reset(void)
{
    m_request_cookie.cancel();
    m_status = _network_http_request_result_reset;
}

inline bool c_online_files_transient_request::is_complete(void) const
{
    return succeeded() || failed();
}

inline bool c_online_files_transient_request::succeeded(void) const
{
    return m_status == _network_http_request_result_succeeded;
}

inline bool c_online_files_transient_request::failed(void) const
{
    return m_status == _network_http_request_result_failed;
}

#endif // __ONLINE_FILE_REQUEST_H__

