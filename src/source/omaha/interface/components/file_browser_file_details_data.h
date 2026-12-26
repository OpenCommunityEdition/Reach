#pragma once
#ifndef __FILE_BROWSER_FILE_DETAILS_DATA_H__
#define __FILE_BROWSER_FILE_DETAILS_DATA_H__

/* ---------- headers */

#include "omaha\interface\components\file_browser_catalog_data.h"

/* ---------- constants */

/* ---------- definitions */

struct s_online_file_tag;

class c_file_browser_file_details_data
{
public:
    bool request_file_details_tag(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id);
    e_file_browser_result get_file_details_screenshot(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id, long * size, unsigned char const ** data) const;
    e_file_browser_result get_file_details_tag_count(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id, long * count) const;
    e_file_browser_result get_file_details_tag(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id, long index, s_online_file_tag * tag) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_BROWSER_FILE_DETAILS_DATA_H__

