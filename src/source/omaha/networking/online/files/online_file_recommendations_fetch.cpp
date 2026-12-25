#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\files\\online_file_recommendations_fetch.cpp"

/* ---------- headers */

#include "omaha\networking\online\files\online_file_recommendations_fetch.h"

#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "networkinglib\online_file_identifier_list.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_online_file_recommendations_fetch::start_download(void)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(18, m_user_xuid);
    c_url_string url;
    c_http_post_source post_source;
    c_static_string<256> content_type;
    online_url_make_shared_files_get_recommendations(&url, m_user_xuid, m_share_id);
    c_network_http_request_description request_description(url.get_string(), _http_request_type_post);
    if (online_file_identifier_list_friends_available(m_user_xuid))
    {
        m_post_buffer_content_size = online_file_identifier_list_build(m_post_buffer, sizeof(m_post_buffer), m_user_xuid);
        assert_tag_debug_untracked_jul_11_2011(31, m_post_buffer_content_size <= sizeof(m_post_buffer));
        content_type.print("application/x-%s-idls", version_get_project_name());
        post_source.set_source_as_buffer(m_post_buffer, m_post_buffer_content_size);
        post_source.set_content_type(content_type.get_string());
        request_description.set_post_source(&post_source);
        success = c_online_file_listing::start_download(&request_description);
    }
    return success;
}

/* ---------- private code */
