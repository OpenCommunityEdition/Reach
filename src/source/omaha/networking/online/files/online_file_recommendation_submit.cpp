#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\files\\online_file_recommendation_submit.cpp"

/* ---------- headers */

#include "omaha\networking\online\files\online_file_recommendation_submit.h"

#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "networkinglib\online_file_identifier_list.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_online_file_recommendation_submit::start(void)
{
    bool started = false;
    c_url_string url;
    c_http_post_source post_source;
    c_static_string<256> content_type;

    online_url_make_shared_files_post_recommendation(&url, m_user_xuid, m_share_id, m_server_file_id);

    c_network_http_request_description description(url.get_string(), _http_request_type_post);

    if (online_file_identifier_list_friends_available(m_user_xuid))
    {
        m_post_buffer_content_size = online_file_identifier_list_build(m_post_buffer, sizeof(m_post_buffer), m_user_xuid);
        assert_tag_debug_untracked_jul_11_2011(29, m_post_buffer_content_size <= sizeof(m_post_buffer));

        content_type.print("application/x-%s-idls", version_get_project_name());
        post_source.set_source_as_buffer(m_post_buffer, m_post_buffer_content_size);
        post_source.set_content_type(content_type.get_string());
        description.set_post_source(&post_source);
    }

    started = m_request.start(&description, _online_lsp_service_type_mass_storage);
    return started;
}

void c_online_file_recommendation_submit::update(void)
{
    long response_size = 0;
    e_network_http_request_result result = m_request.get_status(&response_size, NULL, NULL);

    if (result == _network_http_request_result_succeeded || result == _network_http_request_result_reset)
    {
        return;
    }

    if (result == _network_http_request_result_failed)
    {
        generate_event(_event_message, "online_files:online_file_recommendation_submit: successfully submitted request");
    }
    else if (result == _network_http_request_result_failed)
    {
        generate_event(_event_message, "networking:online_file_recommendation_submit: request failed");
    }
}

/* ---------- private code */
