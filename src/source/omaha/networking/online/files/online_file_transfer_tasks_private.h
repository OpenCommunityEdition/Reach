#pragma once

#include "omaha\networking\online\files\online_file_transfer_tasks.h"
#include "omaha\networking\online\files\online_file_request.h"
#include "omaha\networking\online\online_lsp.h"
#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"
#include "omaha\cseries\cseries.h"


#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_lsp.h"

inline c_online_lsp_connection_handle::c_online_lsp_connection_handle(void) :
    m_token(NONE)
{
}

inline c_online_lsp_connection_handle::~c_online_lsp_connection_handle(void)
{
    if (is_valid())
        disconnect(false);
}

inline bool c_online_lsp_connection_handle::is_valid(void) const
{
    return m_token != NONE;
}

inline c_online_lsp_connection_handle::operator long c_online_lsp_connection_handle::*(void) const
{
    return is_valid() ? &c_online_lsp_connection_handle::m_token : NULL;
}

inline e_online_lsp_server_acquire_result c_online_lsp_connection_handle::acquire(e_online_lsp_service_type type, long * address, unsigned short * port, char const * description)
{
    assert_tag_debug_untracked_jul_11_2011(349, !is_valid());
    return c_online_lsp_manager::get()->acquire_server(type, &m_token, address, port, description);
}

inline void c_online_lsp_connection_handle::connected(void)
{
    assert_tag_debug_untracked_jul_11_2011(355, is_valid());
    c_online_lsp_manager::get()->server_connected(m_token);
}

inline void c_online_lsp_connection_handle::disconnect(bool success)
{
    assert_tag_debug_untracked_jul_11_2011(364, is_valid());
    c_online_lsp_manager::e_connection_result result;
    if (success)
        result = c_online_lsp_manager::_connection_result_success;
    else
        result = c_online_lsp_manager::_connection_result_failure_network;
    c_online_lsp_manager::get()->disconnect_from_server(m_token, result);
    m_token = NONE;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/online/files/online_file_request.h"

inline c_online_files_transient_request::c_online_files_transient_request(void * response_buffer, long response_buffer_size) :
    m_response_buffer(static_cast<char *>(response_buffer)),
    m_response_buffer_size(response_buffer_size),
    m_status(_network_http_request_result_pending)
{
    assert_tag_debug_untracked_jul_11_2011(60, m_response_buffer);
    assert_tag_debug_untracked_jul_11_2011(61, m_response_buffer_size);
}

inline c_online_files_transient_request::~c_online_files_transient_request(void)
{
}

inline char const * c_online_files_transient_request::get_response_buffer(void) const
{
    return m_response_buffer;
}

inline long c_online_files_transient_request::get_response_buffer_size(void) const
{
    return m_response_buffer_size;
}

inline bool c_online_files_transient_request::is_busy(void) const
{
    return m_request_cookie.is_busy();
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/logic/storage/network_http_request_queue.h"

template<e_network_http_request_queue_type k_queue_type>
c_network_http_request_queue * c_network_http_request_handle<k_queue_type>::get_queue(void)
{
    return c_network_http_request_queue::get(k_queue_type);
}

template<e_network_http_request_queue_type k_queue_type>
c_network_http_request_handle<k_queue_type>::c_network_http_request_handle(void) :
    m_request_cookie(0)
{
}

template<e_network_http_request_queue_type k_queue_type>
c_network_http_request_handle<k_queue_type>::c_network_http_request_handle(long request_cookie) :
    m_request_cookie(request_cookie)
{
}

template<e_network_http_request_queue_type k_queue_type>
c_network_http_request_handle<k_queue_type>::~c_network_http_request_handle(void)
{
    if (m_request_cookie)
    {
        c_network_http_request_queue * queue = get_queue();
        queue->cancel_request(m_request_cookie);
    }
}

template<e_network_http_request_queue_type k_queue_type>
c_network_http_request_handle<k_queue_type> & c_network_http_request_handle<k_queue_type>::operator=(long request_cookie)
{
    c_network_http_request_handle<k_queue_type>(request_cookie).swap(*this);
    return *this;
}

template<e_network_http_request_queue_type k_queue_type>
c_network_http_request_handle<k_queue_type>::operator long c_network_http_request_handle<k_queue_type>::*(void) const
{
    return m_request_cookie ? &c_network_http_request_handle<k_queue_type>::m_request_cookie : NULL;
}

template<e_network_http_request_queue_type k_queue_type>
bool c_network_http_request_handle<k_queue_type>::is_busy(void) const
{
    return m_request_cookie != 0;
}

template<e_network_http_request_queue_type k_queue_type>
void c_network_http_request_handle<k_queue_type>::swap(c_network_http_request_handle<k_queue_type> & other)
{
    long cookie = m_request_cookie;
    m_request_cookie = other.m_request_cookie;
    other.m_request_cookie = cookie;
}

template<e_network_http_request_queue_type k_queue_type>
e_network_http_request_result c_network_http_request_handle<k_queue_type>::read_bytes(void * buffer, long length, long * bytes_read, e_network_http_request_queue_failure_reason * failure, long * response_code)
{
    assert_tag_debug_untracked_jul_11_2011(350, m_request_cookie);
    c_network_http_request_queue * queue = get_queue();
    e_network_http_request_result result = queue->read_bytes(m_request_cookie, static_cast<char *>(buffer), length, bytes_read, failure, response_code);
    if (result == _network_http_request_result_succeeded || result == _network_http_request_result_failed)
        m_request_cookie = 0;
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/online/files/online_file_transfer_tasks.h"

struct c_online_file_transfer_download_with_client_async::s_stage_state
{
    s_stage_state(unsigned char * buffer, unsigned int size) :
        request(buffer, size)
    {
    }

    c_online_files_transient_request request;
};

struct c_online_file_transfer_download_with_client_async::s_transfer_state
{
    s_transfer_state(c_http_client * client) :
        http_client(client)
    {
        assert_tag_debug_untracked_jul_11_2011(248, http_client);
    }

    ~s_transfer_state(void)
    {
        if (http_client->is_started())
            http_client->stop();
    }

    c_online_lsp_connection_handle connection;
    c_http_get_stream stream;
    c_http_client * http_client;
};

struct c_online_file_transfer_download_with_queue_async::s_stage_state
{
    s_stage_state(unsigned char * buffer, unsigned int size) :
        request(buffer, size)
    {
    }

    c_online_files_transient_request request;
};

struct c_online_file_transfer_download_with_queue_async::s_transfer_state
{
    s_transfer_state(void)
    {
    }

    c_network_http_request_handle<_network_http_request_queue_type_optional> request;
};

struct c_online_file_transfer_upload_async::s_start_state
{
    s_start_state(unsigned char * buffer, unsigned int size) :
        request(buffer, size)
    {
    }

    c_online_files_transient_request request;
};

struct c_online_file_transfer_upload_async::s_resume_state
{
    s_resume_state(unsigned char * buffer, unsigned int size) :
        request(buffer, size)
    {
    }

    c_online_files_transient_request request;
};

struct c_online_file_transfer_upload_async::s_transfer_state
{
    s_transfer_state(c_http_client * client) :
        http_client(client)
    {
        assert_tag_debug_untracked_jul_11_2011(470, http_client);
    }

    ~s_transfer_state(void)
    {
        if (http_client->is_started())
            http_client->stop();
    }

    c_online_lsp_connection_handle connection;
    c_http_post_stream stream;
    c_http_client * http_client;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#include "omaha\math\integer_math.h"
#include "omaha\math\perlin.h"

template<typename t_type, typename t_max>
inline t_type int_ceiling(t_type const & value, t_max const & maximum)
{
    return int_min<t_type>(value, maximum);
}

template<>
inline float int_pin<float, float, float>(float const & value, float const & minimum, float const & maximum)
{
    return int_ceiling(int_floor(value, minimum), maximum);
}
