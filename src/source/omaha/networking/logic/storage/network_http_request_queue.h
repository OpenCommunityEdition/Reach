#ifndef __NETWORK_HTTP_REQUEST_QUEUE_H__
#define __NETWORK_HTTP_REQUEST_QUEUE_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cache\security_functions.h"
#include "omaha\networking\tools\http_stream.h"

/* ---------- constants */

enum e_online_lsp_service_type;

enum e_network_http_request_queue_type
{
    _network_http_request_queue_type_required = 0,
    _network_http_request_queue_type_presence,
    _network_http_request_queue_type_optional,
    k_network_http_request_queue_type_count
};

enum e_http_request_type
{
    _http_request_type_get = 0,
    _http_request_type_post,
    k_http_request_type_count
};

enum e_network_http_request_result
{
    _network_http_request_result_pending = 0,
    _network_http_request_result_succeeded,
    _network_http_request_result_failed,
    _network_http_request_result_reset
};

enum e_network_http_request_queue_failure_reason
{
    _network_http_request_queue_failure_reason_unknown = 0,
    _network_http_request_queue_failure_reason_cancelled,
    _network_http_request_queue_failure_reason_file_not_found,
    _network_http_request_queue_failure_reason_bad_request,
    _network_http_request_queue_failure_reason_internal_server_error,
    _network_http_request_queue_failure_reason_unknown_response_code,
    _network_http_request_queue_failure_reason_unknown_during_running_request,
    _network_http_request_queue_failure_reason_failed_to_connect,
    _network_http_request_queue_failure_reason_failed_to_send_data,
    _network_http_request_queue_failure_reason_failed_to_receive_data,
    _network_http_request_queue_failure_reason_failed_to_acquire_server,
    k_network_http_request_queue_failure_reason_count
};

/* ---------- definitions */

class c_network_http_request_description
{
public:
    c_network_http_request_description(void);
    c_network_http_request_description(char const * relative_url, e_http_request_type request_type);
    c_network_http_request_description(char const * relative_url, e_http_request_type request_type, s_network_http_request_hash const * file_hash);

    c_static_string<256> const * get_url(void) const;
    e_http_request_type get_request_type(void) const;
    c_http_post_source const * get_post_source(void) const;
    char const * get_headers(void) const;
    void set_post_source(c_http_post_source const * post_source);
    void set_headers(char const * headers);

private:
    c_static_string<256> m_url; // 0x000
    e_http_request_type m_request_type; // 0x100
    bool m_has_file_hash; // 0x104
    s_network_http_request_hash m_file_hash; // 0x105
    c_static_string<1024> m_extra_headers; // 0x119
    c_http_post_source m_post_source; // 0x51C
}; // 0x654

class c_network_http_request_queue
{
public:
    static c_network_http_request_queue * get(e_network_http_request_queue_type queue_type);

    long start_request_into_buffer(e_online_lsp_service_type service_type, c_network_http_request_description const * request_description, char * buffer, long buffer_length);
    void cancel_request(long request_cookie);
    e_network_http_request_result is_fill_buffer_complete(long request_cookie, long * out_bytes_read, e_network_http_request_queue_failure_reason * out_failure_reason, long * out_http_response_code);
};

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/logic/storage/network_http_request_queue.h"

template<e_network_http_request_queue_type k_queue_type>
class c_network_http_request_handle
{
public:
    static e_network_http_request_queue_type const queue_type = k_queue_type;

    static c_network_http_request_queue * get_queue(void);

    c_network_http_request_handle(void);
    c_network_http_request_handle(long request_cookie);
    ~c_network_http_request_handle(void);

    c_network_http_request_handle<k_queue_type> & operator=(long request_cookie);
    operator long c_network_http_request_handle<k_queue_type>::*(void) const;
    bool is_busy(void) const;
    void cancel(void);
    void swap(c_network_http_request_handle<k_queue_type> & other);
    e_network_http_request_result get_status(long * out_bytes_read, e_network_http_request_queue_failure_reason * out_failure_reason, long * out_http_response_code)
    {
        assert_tag_debug_untracked_jul_11_2011(327, m_request_cookie);

        c_network_http_request_queue * queue = get_queue();
        e_network_http_request_result result = queue->is_fill_buffer_complete(m_request_cookie, out_bytes_read, out_failure_reason, out_http_response_code);
        if (result == _network_http_request_result_succeeded || result == _network_http_request_result_failed)
        {
            m_request_cookie = 0;
        }

        return result;
    }

private:
    long m_request_cookie; // 0x0
}; // 0x4

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

extern void network_http_request_queue_initialize(void);
extern void network_http_request_queue_dispose(void);
extern void network_http_request_queue_update(void);

template<long k_maximum_count>
class c_static_string;

extern void network_http_request_queue_describe(e_network_http_request_queue_type queue_type, c_static_string<256> * out_description);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_HTTP_REQUEST_QUEUE_H__

