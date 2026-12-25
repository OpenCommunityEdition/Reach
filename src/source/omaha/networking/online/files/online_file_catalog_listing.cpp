#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\files\\online_file_catalog_listing.cpp"

/* ---------- headers */

#include "omaha\networking\online\files\online_file_catalog_listing.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\language.h"
#include "omaha\networking\online\online_url.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_online_file_catalog_listing::start_download(void)
{
    assert_tag_debug_untracked_jul_11_2011(15, m_user_xuid);
    assert_tag_debug_untracked_jul_11_2011(16, m_share_id);

    c_url_string url;

    online_url_make_shared_files_get_catalog(&url, m_user_xuid, m_share_id, get_current_language_suffix(false));

    c_network_http_request_description request_description(url.get_string(), _http_request_type_get);

    return c_online_file_listing::start_download(&request_description);
}

/* ---------- private code */
