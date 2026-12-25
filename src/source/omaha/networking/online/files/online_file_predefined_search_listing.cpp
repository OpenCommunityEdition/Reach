#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\files\\online_file_predefined_search_listing.cpp"

/* ---------- headers */

#include "omaha\networking\online\files\online_file_predefined_search_listing.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\language.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_online_file_predefined_search_listing::start_download(void)
{
    assert_tag_debug_untracked_jul_11_2011(15, m_user_xuid);
    assert_tag_debug_untracked_jul_11_2011(16, m_page_index >= 0);

    c_url_string url;
    online_url_make_shared_files_get_predefined_search_results(&url, m_user_xuid, m_search_id, m_content_item_category, m_page_index, get_current_language_suffix(false));

    c_network_http_request_description description(url.get_string(), _http_request_type_get);
    return c_online_file_listing::start_download(&description);
}

/* ---------- private code */
