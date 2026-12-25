/* ---------- headers */

#include "omaha\networking\online\files\online_file_tagger.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\files\\online_file_tagger.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_online_file_tagger::start(void)
{
    assert_tag_debug_untracked_jul_11_2011(15, m_user_xuid);
    assert_tag_debug_untracked_jul_11_2011(16, m_server_file_id);

    c_url_string url;
    online_url_make_shared_files_tag(&url, m_user_xuid, m_share_id, m_server_file_id, &m_tag);

    c_network_http_request_description description(url.get_string(), _http_request_type_get);
    return m_request.start(&description, _online_lsp_service_type_mass_storage);
}

void c_online_file_tagger::update(void)
{
    if (m_request.is_busy())
    {
        long bytes_read = 0;
        e_network_http_request_result tag_result = m_request.get_status(&bytes_read, NULL, NULL);

        if (tag_result == _network_http_request_result_succeeded)
        {
            generate_event(_event_message, "online_files:file_tagger: succeeded");
        }
        else if (tag_result == _network_http_request_result_failed)
        {
            generate_event(_event_error, "online_files:file_tagger: failed");
        }
    }
}

/* ---------- private code */
