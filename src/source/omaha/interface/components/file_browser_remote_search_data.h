#pragma once
#ifndef __FILE_BROWSER_REMOTE_SEARCH_DATA_H__
#define __FILE_BROWSER_REMOTE_SEARCH_DATA_H__

/* ---------- headers */

#include "omaha\interface\components\file_browser_catalog_data.h"

/* ---------- constants */

/* ---------- definitions */

struct s_online_file_search_query;
struct s_online_file_summary_listing_entry;

class c_file_browser_remote_search_data
{
public:
    e_file_browser_result get_search_summary_listing_entry(unsigned __int64 player_xuid, s_online_file_search_query const * query, s_online_file_summary_listing_entry const ** out_entry) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_BROWSER_REMOTE_SEARCH_DATA_H__

