#pragma once
#ifndef __FILE_BROWSER_CATALOG_DATA_H__
#define __FILE_BROWSER_CATALOG_DATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_file_browser_result
{
    _file_browser_result_failed = 0,
    _file_browser_result_in_progress,
    _file_browser_result_success,
    _file_browser_result_success_cached,
    _file_browser_result_unavailable,

    k_file_browser_result_count
};

struct s_online_file_summary_listing_entry;

class c_file_browser_catalog_data
{
public:
    e_file_browser_result get_catalog_summary_listing_entry(unsigned __int64 player_xuid, unsigned __int64 share_id, s_online_file_summary_listing_entry const ** out_entry) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_BROWSER_CATALOG_DATA_H__

