#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\files\\online_file_request.cpp"

/* ---------- headers */

#include "omaha\networking\online\files\online_file_request.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\networking\network_configuration.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_online_files_transient_request::start(c_network_http_request_description const * description, e_online_lsp_service_type service_type)
{
    assert_tag_debug_untracked_jul_11_2011(16, description);
    c_network_http_request_queue * queue = c_network_http_request_queue::get(_network_http_request_queue_type_optional);
    assert_tag_debug_untracked_jul_11_2011(23, service_type == _online_lsp_service_type_mass_storage_uploads || service_type == _online_lsp_service_type_mass_storage);
    m_request_cookie = queue->start_request_into_buffer(service_type, description, m_response_buffer, m_response_buffer_size);
    m_status = _network_http_request_result_pending;
    return m_request_cookie;
}

e_network_http_request_result c_online_files_transient_request::get_status(long * out_bytes_read, e_network_http_request_queue_failure_reason * out_failure_reason, long * out_http_response_code)
{
    if (m_request_cookie)
    {
        m_status = m_request_cookie.get_status(out_bytes_read, out_failure_reason, out_http_response_code);
    }
    return m_status;
}

/* ---------- private code */
