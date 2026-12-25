#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\files\\online_file_catalog_summary_listing.cpp"

/* ---------- headers */

#include "omaha\networking\online\files\online_file_catalog_summary_listing.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\networking\online\online_url.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_online_file_catalog_summary_listing::start_download(void)
{
    assert_tag_debug_untracked_jul_11_2011(15, m_user_xuid);

    long share_id_count = 0;
    c_url_string url;

    while (share_id_count <= NUMBEROF(m_share_ids) && m_share_ids[share_id_count] != 0)
    {
        share_id_count++;
    }

    assert_tag_debug_untracked_jul_11_2011(26, share_id_count);

    online_url_make_shared_files_get_catalog_summaries(&url, m_user_xuid, m_share_ids, share_id_count);

    c_network_http_request_description request_description(url.get_string(), _http_request_type_get);

    return c_online_file_summary_listing::start_download(&request_description);
}

/* ---------- private code */
