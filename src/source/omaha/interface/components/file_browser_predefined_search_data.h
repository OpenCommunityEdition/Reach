#pragma once
#ifndef __FILE_BROWSER_PREDEFINED_SEARCH_DATA_H__
#define __FILE_BROWSER_PREDEFINED_SEARCH_DATA_H__

/* ---------- headers */

#include "omaha\interface\components\file_browser_catalog_data.h"

/* ---------- constants */

/* ---------- definitions */

struct s_online_file_predefined_search_query;
struct s_online_file_summary_listing_entry;

class c_file_browser_predefined_search_data
{
public:
    e_file_browser_result get_predefined_search_summary_listing_entry(unsigned __int64 player_xuid, long predefined_search_id, s_online_file_summary_listing_entry const ** out_entry) const;
    e_file_browser_result get_predefined_search_queries_count(long * out_count) const;
    e_file_browser_result get_predefined_search_queries_entry(long predefined_search_index, s_online_file_predefined_search_query const ** out_query) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_BROWSER_PREDEFINED_SEARCH_DATA_H__

