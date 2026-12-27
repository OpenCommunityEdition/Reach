#pragma once
#ifndef __FILE_BROWSER_PREDEFINED_SEARCH_DATA_H__
#define __FILE_BROWSER_PREDEFINED_SEARCH_DATA_H__

/* ---------- headers */

#include "omaha\interface\components\file_browser_catalog_data.h"
#if !defined(__NETWORKINGLIB_ONLINE_FILE_SUMMARY_LISTING_H__)
#include "omaha\input\controllers.h"
#include "omaha\networking\online\files\online_file_predefined_search_listing.h"
#include "omaha\networking\online\files\online_file_predefined_search_queries.h"
#include "omaha\networking\online\files\online_file_predefined_search_summary.h"
#include "omaha\networking\online\files\online_file_summary_listing.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#endif

/* ---------- constants */

/* ---------- definitions */

struct s_online_file_predefined_search_query;
struct s_online_file_summary_listing_entry;

#if !defined(__NETWORKINGLIB_ONLINE_FILE_SUMMARY_LISTING_H__)
struct s_online_file_search_listing
{
    static long const k_max_entry_count = 50;

    long first_entry_index; // 0x0000
    long entry_count; // 0x0004
    s_online_file_metadata entries[k_max_entry_count]; // 0x0008
}; // 0x81B8 (33208 bytes)
#endif

class c_file_browser_predefined_search_data
{
public:
#if !defined(__NETWORKINGLIB_ONLINE_FILE_SUMMARY_LISTING_H__)
    c_file_browser_predefined_search_data(void);
    void clear_failures(void);
    bool request_predefined_search_summary_listing_entry(unsigned __int64 player_xuid, long predefined_search_id);
    bool request_predefined_search_listing_entry(unsigned __int64 player_xuid, long predefined_search_id, long page_index, e_content_item_category content_item_category);
    bool request_predefined_search_queries(void);
#endif
    e_file_browser_result get_predefined_search_summary_listing_entry(unsigned __int64 player_xuid, long predefined_search_id, s_online_file_summary_listing_entry const ** out_entry) const;
#if !defined(__NETWORKINGLIB_ONLINE_FILE_SUMMARY_LISTING_H__)
    e_file_browser_result get_predefined_search_listing_entry(unsigned __int64 player_xuid, long predefined_search_id, long page_index, e_content_item_category content_item_category, s_online_file_search_listing const ** out_entry) const;
#endif
    e_file_browser_result get_predefined_search_queries_count(long * out_count) const;
    e_file_browser_result get_predefined_search_queries_entry(long predefined_search_index, s_online_file_predefined_search_query const ** out_query) const;
#if !defined(__NETWORKINGLIB_ONLINE_FILE_SUMMARY_LISTING_H__)
    void update(e_controller_index controller_index, long elapsed_milliseconds);

private:
    static long const k_max_summary_cache_entries = 10;

    struct s_summary_cache_entry
    {
        s_online_file_summary_listing_entry entry; // 0x00
        unsigned __int64 user_xuid; // 0x28
        long search_id; // 0x30
        bool valid; // 0x34
        bool attempted; // 0x35
    }; // 0x38 (56 bytes)

    struct s_listing_cache_entry
    {
        s_online_file_search_listing listing; // 0x0000
        unsigned __int64 user_xuid; // 0x81B8
        long search_id; // 0x81C0
        long page_index; // 0x81C4
        e_content_item_category content_item_category; // 0x81C8
        bool valid; // 0x81CC
    }; // 0x81D0 (33232 bytes)

    struct s_cached_data
    {
        s_summary_cache_entry summaries[k_max_summary_cache_entries]; // 0x0000
        s_listing_cache_entry listing; // 0x0230
    }; // 0x8400 (33792 bytes)

    struct s_request_data
    {
        struct s_predefined_search_summary_listing_downloader
        {
            s_predefined_search_summary_listing_downloader(void);

            c_online_file_predefined_search_summary predefined_search_summary; // 0x00
            bool active; // 0xA0
            short delay_milliseconds; // 0xA2
        }; // 0xA8 (168 bytes)

        struct s_predefined_search_listing_downloader
        {
            s_predefined_search_listing_downloader(void);

            c_online_file_predefined_search_listing predefined_search_listing; // 0x0000
            bool active; // 0x8520
            short delay_milliseconds; // 0x8522
        }; // 0x8528 (34088 bytes)

        struct s_predefined_search_queries_downloader
        {
            s_predefined_search_queries_downloader(void);

            c_online_files_predefined_search_queries predefined_search_queries; // 0x0000
            bool active; // 0x1DE0
            bool attempted; // 0x1DE1
            bool valid; // 0x1DE2
        }; // 0x1DE8 (7656 bytes)

        s_request_data(void);

        s_predefined_search_summary_listing_downloader predefined_search_summary_listing_downloader; // 0x0000
        s_predefined_search_listing_downloader predefined_search_listing_downloader; // 0x00A8
        s_predefined_search_queries_downloader predefined_search_queries_downloader; // 0x85D0
    };

    s_cached_data m_cached_data; // 0x0000
    s_request_data m_request_data; // 0x8400
#endif
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_BROWSER_PREDEFINED_SEARCH_DATA_H__

