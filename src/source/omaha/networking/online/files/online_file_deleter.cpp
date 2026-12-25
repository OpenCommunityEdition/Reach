#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\files\\online_file_deleter.cpp"

/* ---------- headers */

#include "omaha\networking\online\files\online_file_deleter.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\online_url.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_online_files_deleter::c_online_files_deleter(void) :
    m_user_xuid(0),
    m_share_id(0),
    m_request_cookie(0),
    m_request_result(_network_http_request_result_pending)
{
}

void c_online_files_deleter::start(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_id)
{
    assert_tag_debug_untracked_jul_11_2011(28, m_request_cookie == 0);

    m_user_xuid = user_xuid;
    m_share_id = share_id;
    m_server_id = server_id;
    m_request_result = _network_http_request_result_pending;
}

void c_online_files_deleter::stop(void)
{
    if (is_busy())
    {
        c_network_http_request_queue * request_queue = c_network_http_request_queue::get(_network_http_request_queue_type_optional);

        request_queue->cancel_request(m_request_cookie);
        m_request_cookie = 0;
        m_user_xuid = 0;
        m_share_id = 0;
        m_request_result = _network_http_request_result_reset;
    }
}

bool c_online_files_deleter::is_busy(void) const
{
    return m_request_cookie != 0;
}

bool c_online_files_deleter::succeeded(void)
{
    return m_request_result == _network_http_request_result_succeeded;
}

bool c_online_files_deleter::failed(void)
{
    return m_request_result == _network_http_request_result_failed;
}

void c_online_files_deleter::update(void)
{
    if (m_share_id != 0)
    {
        assert_tag_debug_untracked_jul_11_2011(78, m_user_xuid != 0);

        if (m_request_result == _network_http_request_result_pending)
        {
            c_network_http_request_queue * request_queue = c_network_http_request_queue::get(_network_http_request_queue_type_optional);

            if (m_request_cookie == 0)
            {
                c_url_string url;

                online_url_make_shared_files_delete(&url, m_user_xuid, m_share_id, m_server_id);

                c_network_http_request_description request_description(url.get_string(), _http_request_type_get);

                m_request_cookie = request_queue->start_request_into_buffer(
                    _online_lsp_service_type_mass_storage,
                    &request_description,
                    m_response_buffer,
                    sizeof(m_response_buffer));
            }
            else
            {
                long bytes_read;

                m_request_result = request_queue->is_fill_buffer_complete(m_request_cookie, &bytes_read, NULL, NULL);
                if (m_request_result == _network_http_request_result_succeeded)
                {
                    m_request_cookie = 0;
                    generate_event(_event_message, "ui:file_share: Deleted item from share %016I64x", m_share_id);
                }
                else if (m_request_result == _network_http_request_result_failed)
                {
                    m_request_cookie = 0;
                    generate_event(_event_warning, "ui:file_share: Could not delete item from share %016I64x", m_share_id);
                }
            }
        }
    }
}

/* ---------- private code */
