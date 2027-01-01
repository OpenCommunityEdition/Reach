#ifndef __NETWORK_HTTP_REQUEST_QUEUE_H__
#define __NETWORK_HTTP_REQUEST_QUEUE_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cache\security_functions.h"
#include "omaha\networking\tools\http_client.h"
#include "omaha\networking\tools\http_stream.h"

/* ---------- constants */

enum e_online_lsp_service_type;

enum e_network_http_request_state
{
    _network_http_request_state_none = 0,
    _network_http_request_state_running
};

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

enum e_client_usage_type
{
    _client_usage_type_stream = 0,
    _client_usage_type_fill_buffer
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

    c_static_string<256> const * get_url(void) const
    {
        return &m_url;
    }
    e_http_request_type get_request_type(void) const
    {
        return m_request_type;
    }
    c_http_post_source const * get_post_source(void) const
    {
        return &m_post_source;
    }
    char const * get_headers(void) const
    {
        return m_extra_headers.get_string();
    }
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

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\storage\\network_http_request_queue.h"

class c_network_http_request_queue;

class c_network_http_request_item
{
public:
    c_network_http_request_item(void);
    c_network_http_request_item(long request_cookie, c_network_http_request_queue * queue, e_online_lsp_service_type service_type, c_network_http_request_description const * request_description);

    long get_request_cookie(void) const
    {
        return m_request_cookie;
    }
    e_network_http_request_state get_request_state(void) const
    {
        return m_request_state;
    }
    void set_request_state(e_network_http_request_state value)
    {
        m_request_state = value;
    }
    e_online_lsp_service_type get_service_type(void) const
    {
        return m_service_type;
    }
    c_network_http_request_description const * get_description(void) const
    {
        return &m_request_description;
    }
    e_client_usage_type get_client_usage_type(void) const
    {
        return m_client_usage_type;
    }
    void set_client_usage_type(e_client_usage_type value)
    {
        m_client_usage_type = value;
    }
    long get_retries_remaining(void) const
    {
        return m_retries_remaining;
    }
    void failed(bool allow_retry)
    {
        m_retries_remaining = allow_retry ? (m_retries_remaining - 1) : 0;
    }
    char * get_fill_buffer(void) const
    {
        return m_fill_buffer;
    }
    void set_fill_buffer(char * value)
    {
        m_fill_buffer = value;
    }
    long get_fill_buffer_length(void) const
    {
        return m_fill_buffer_length;
    }
    void set_fill_buffer_length(long value)
    {
        m_fill_buffer_length = value;
    }
    long get_fill_buffer_progress(void) const
    {
        return m_fill_buffer_progress;
    }
    void set_fill_buffer_progress(long value)
    {
        assert_tag_debug_untracked_jul_11_2011(139, value <= m_fill_buffer_length);
        m_fill_buffer_progress = value;
    }

private:
    long m_request_cookie; // 0x000
    e_network_http_request_state m_request_state; // 0x004
    c_network_http_request_queue * m_queue; // 0x008
    c_network_http_request_description m_request_description; // 0x00C
    e_client_usage_type m_client_usage_type; // 0x660
    e_online_lsp_service_type m_service_type; // 0x664
    char * m_fill_buffer; // 0x668
    long m_fill_buffer_length; // 0x66C
    long m_fill_buffer_progress; // 0x670
    long m_retries_remaining; // 0x674
}; // 0x678

class c_network_http_request_queue
{
public:
    enum
    {
        k_maximum_queued_files = 32
    };

    c_network_http_request_queue(e_network_http_request_queue_type queue_type);

    static c_network_http_request_queue * get(e_network_http_request_queue_type queue_type);
    static void update(void);

    long start_request(e_online_lsp_service_type service_type, c_network_http_request_description const * request_description);
    long start_request_into_buffer(e_online_lsp_service_type service_type, c_network_http_request_description const * request_description, char * buffer, long buffer_length);
    void cancel_request(long request_cookie);
    e_network_http_request_result is_fill_buffer_complete(long request_cookie, long * bytes_read, e_network_http_request_queue_failure_reason * out_failure_reason, long * out_http_response_code);
    e_network_http_request_result read_bytes(long request_cookie, char * buffer, long buffer_length, long * out_bytes_read, e_network_http_request_queue_failure_reason * out_failure_reason, long * out_http_response_code);
    void describe(c_static_string<256> * out_description) const;

private:
    enum e_run_request_failure_reason
    {
        _run_request_failure_reason_unknown = 0,
        _run_request_failure_reason_failed_to_connect,
        _run_request_failure_reason_failed_to_send_data,
        _run_request_failure_reason_failed_to_receive_data,
        _run_request_failure_reason_bad_response
    };

    void remove_first_item_from_queue(void);
    e_network_http_request_result acquire_server(c_network_http_request_item * request_item);
    bool run_request(c_network_http_request_item * request_item, char * buffer, long buffer_length, long * out_bytes_read, bool * out_request_completed, long * out_http_response_code, e_run_request_failure_reason * out_failure_reason);
    e_network_http_request_result read_bytes_internal(c_network_http_request_item * request_item, char * buffer, long buffer_length, long * out_bytes_read, bool * out_item_was_removed, e_network_http_request_queue_failure_reason * out_failure_reason, long * out_http_response_code);
    void request_succeeded(c_network_http_request_item * request_item);
    void request_failed(c_network_http_request_item * request_item, e_network_http_request_queue_failure_reason failure_reason, bool allow_retry);
    c_network_http_request_item * find_http_request_item_from_cookie(long request_cookie);
    long find_http_request_item_index(c_network_http_request_item const * request_item) const;

    e_network_http_request_queue_type m_queue_type; // 0x0000
    long m_next_request_cookie; // 0x0004
    long m_file_queue_count; // 0x0008
    c_network_http_request_item m_network_http_request_items[k_maximum_queued_files]; // 0x000C
    long m_lsp_connection_token; // 0xCF0C
    long m_server_ip; // 0xCF10
    unsigned short m_server_port; // 0xCF14
    c_http_client m_http_client; // 0xCF18
    c_http_get_stream m_http_get_stream; // 0xDFA0
    c_http_post_stream m_http_post_stream; // 0xEAAC
}; // 0xF880

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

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
    e_network_http_request_result read_bytes(void * buffer, long length, long * bytes_read, e_network_http_request_queue_failure_reason * failure, long * response_code);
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
extern void network_storage_set_storage_subdirectory(char const * url);
extern void network_storage_set_storage_user(char const * user);
extern void network_storage_run_locally(bool run_locally);
extern void make_url(c_static_string<256> const * url, c_static_string<256> * out_url);

/* ---------- globals */

extern char const * k_http_request_queue_failure_reason_descriptions[k_network_http_request_queue_failure_reason_count];
extern unsigned long g_last_http_acquire_server_time;
extern c_static_string<256> g_storage_url_subdirectory;
extern c_network_http_request_queue g_network_http_request_queue[k_network_http_request_queue_type_count];

/* ---------- public code */

template<e_network_http_request_queue_type k_queue_type>
void c_network_http_request_handle<k_queue_type>::cancel(void)
{
    c_network_http_request_handle<k_queue_type>().swap(*this);
}

#endif // __NETWORK_HTTP_REQUEST_QUEUE_H__

