#pragma once
#ifndef __FILE_BROWSER_REMOTE_SEARCH_DATA_H__
#define __FILE_BROWSER_REMOTE_SEARCH_DATA_H__

/* ---------- headers */

#include "omaha\interface\components\file_browser_catalog_data.h"
#include "omaha\input\controllers.h"
#include "omaha\networking\online\files\online_file_megalo_categories.h"
#include "omaha\networking\online\files\online_file_search.h"
#include "omaha\networking\online\files\online_file_search_listing.h"
#include "omaha\networking\online\files\online_file_search_summary.h"
#include "omaha\networking\online\files\online_file_summary_listing.h"

/* ---------- constants */

/* ---------- definitions */

struct s_online_file_search_query;
struct s_online_file_summary_listing_entry;

struct __declspec(align(8)) s_online_file_search_listing
{
    long first_entry_index;
    long entry_count;
    s_online_file_metadata entries[c_online_file_search_listing::k_max_entry_count];
};

class c_file_browser_remote_search_data
{
public:
    c_file_browser_remote_search_data(void);
    void clear_failures(void);
    bool request_search_summary_listing_entry(unsigned __int64 player_xuid, s_online_file_search_query const * query);
    bool request_search_listing_entry(unsigned __int64 player_xuid, s_online_file_search_query const * query, long page_index, e_content_item_category category);
    bool request_megalo_categories(void);
    e_file_browser_result get_search_summary_listing_entry(unsigned __int64 player_xuid, s_online_file_search_query const * query, s_online_file_summary_listing_entry const ** out_entry) const;
    e_file_browser_result get_search_listing_entry(unsigned __int64 player_xuid, s_online_file_search_query const * query, long page_index, e_content_item_category category, s_online_file_search_listing const ** out_entry) const;
    e_file_browser_result get_megalo_categories_count(long * out_count) const;
    e_file_browser_result get_megalo_category_entry(long category_index, s_online_file_megalo_category const ** out_entry) const;
    void update(e_controller_index controller_index, long elapsed_milliseconds);

private:
    struct s_cached_summary_data
    {
        s_online_file_summary_listing_entry entry;
        unsigned __int64 player_xuid;
        s_online_file_search_query query;
        bool failed;
        bool valid;
    };

    struct s_cached_listing_data
    {
        s_online_file_search_listing listing;
        unsigned __int64 player_xuid;
        s_online_file_search_query query;
        long page_index;
        e_content_item_category category;
        bool valid;
    };

    struct s_request_data
    {
        struct s_search_summary_listing_downloader
        {
            c_online_file_search_summary downloader;
            bool active;
            short delay_milliseconds;
        };

        struct s_search_listing_downloader
        {
            c_online_file_search_listing downloader;
            bool active;
            short delay_milliseconds;
            e_content_item_category category;
        };

        struct s_megalo_categories_downloader
        {
            c_online_file_megalo_categories megalo_categories;
            bool active;
            bool completed;
            bool succeeded;
        };

        s_search_summary_listing_downloader search_summary_listing_downloader;
        s_search_listing_downloader search_listing_downloader;
        s_megalo_categories_downloader megalo_categories_downloader;
    };

    s_cached_summary_data m_summary_cache;
    s_cached_listing_data m_listing_cache;
    s_request_data m_request_data;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_BROWSER_REMOTE_SEARCH_DATA_H__

