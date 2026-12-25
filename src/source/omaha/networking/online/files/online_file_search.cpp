#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\files\\online_file_search.cpp"

/* ---------- headers */

#include "omaha\networking\online\files\online_file_search.h"

#include "omaha\cseries\cseries.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void online_file_search_query_set_defaults(s_online_file_search_query * query)
{
    assert_tag_debug_untracked_jul_11_2011(15, query);
    memset(query, 0, sizeof(s_online_file_search_query));
    query->file_type = k_content_item_type_none;
    query->map_id = NONE;
    query->filter_by_author = true;
}

/* ---------- private code */
