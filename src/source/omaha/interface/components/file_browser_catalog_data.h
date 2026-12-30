#pragma once
#ifndef __FILE_BROWSER_CATALOG_DATA_H__
#define __FILE_BROWSER_CATALOG_DATA_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\networking\online\files\online_file_catalog_listing.h"
#include "omaha\networking\online\files\online_file_catalog_summary_listing.h"
#include "omaha\networking\online\files\online_file_deleter.h"

/* ---------- constants */

/* ---------- definitions */

enum e_file_browser_result
{
    _file_browser_result_failed = 0,
    _file_browser_result_in_progress,
    _file_browser_result_success,
    _file_browser_result_success_cached,
    _file_browser_result_unavailable,
    _file_browser_result_service_unavailable,

    k_file_browser_result_count
};

struct s_online_file_summary_listing_entry;

class c_cui_update_context;
class c_file_browser_refresh_data;

struct s_online_file_catalog_listing
{
    long entry_count;
    __declspec(align(8)) s_online_file_metadata entries[c_online_file_catalog_listing::k_max_entry_count];
};

class c_file_browser_catalog_data
{
public:
    struct s_catalog_quota_data
    {
        char gamertag[16];
        unsigned long bytes_used;
        unsigned long bytes_total;
        unsigned char slots_used;
        unsigned char slots_total;
    };

    c_file_browser_catalog_data(void);
    ~c_file_browser_catalog_data(void);
    void clear_failures(void);
    bool request_catalog_summary_listing_entry(unsigned __int64 user_xuid, unsigned __int64 share_id);
    bool request_catalog_listing_entry(unsigned __int64 user_xuid, unsigned __int64 share_id);
    bool request_catalog_file_delete(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id);
    e_file_browser_result get_catalog_summary_listing_entry(unsigned __int64 player_xuid, unsigned __int64 share_id, s_online_file_summary_listing_entry const ** out_entry) const;
    e_file_browser_result get_catalog_listing_entry(unsigned __int64 user_xuid, unsigned __int64 share_id, s_online_file_catalog_listing const ** out_entry) const;
    e_file_browser_result get_catalog_listing_quota(unsigned __int64 user_xuid, unsigned __int64 share_id, s_catalog_quota_data const ** quota_data) const;
    e_file_browser_result get_catalog_listing_gamertag(unsigned __int64 user_xuid, unsigned __int64 share_id, char const ** gamertag) const;
    bool get_catalog_file_deleting(void) const;
    void update(e_controller_index controller_index, c_cui_update_context * context, c_file_browser_refresh_data * refresh_data, long elapsed_milliseconds);

private:
    enum
    {
        k_remote_summary_cache_count = 4,
        k_max_summary_share_ids = c_online_file_catalog_summary_listing::k_max_entry_count
    };

    struct s_local_summary_entry
    {
        s_online_file_summary_listing_entry summary;
        unsigned __int64 user_xuid;
        bool valid;
        unsigned int transfers_changed_dirty_token;
        long subscription_details_cookie;
        long deletion_token;
    };

    struct s_remote_summary_entry
    {
        s_online_file_summary_listing_entry summary;
        unsigned __int64 user_xuid;
        unsigned __int64 share_id;
        bool active;
        bool valid;
    };

    struct s_catalog_listing_cache
    {
        s_online_file_catalog_listing listing;
        s_catalog_quota_data quota;
        unsigned __int64 user_xuid;
        unsigned __int64 share_id;
        bool valid;
        unsigned int transfers_changed_dirty_token;
        long subscription_details_cookie;
        long deletion_token;
    };

    struct s_cached_data
    {
        s_local_summary_entry local_summary;
        long next_remote_summary_index;
        s_remote_summary_entry remote_summaries[k_remote_summary_cache_count];
        s_catalog_listing_cache listing_cache;
    };

    struct s_request_data
    {
        struct s_catalog_summary_listing_downloader
        {
            c_online_file_catalog_summary_listing request;
            bool active;
            char share_id_count;
            short delay_milliseconds;
            unsigned __int64 share_ids[k_max_summary_share_ids];
        };

        struct s_catalog_listing_downloader
        {
            c_online_file_catalog_listing request;
            bool active;
            short delay_milliseconds;
        };

        struct s_catalog_file_deleter
        {
            c_online_files_deleter request;
            bool active;
            bool in_progress_created;
        };

        s_catalog_summary_listing_downloader summary_downloader;
        s_catalog_listing_downloader listing_downloader;
        s_catalog_file_deleter file_deleter;
    };

    s_cached_data m_cache;
    s_request_data m_requests;
    c_cui_in_progress_reference m_in_progress;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_BROWSER_CATALOG_DATA_H__

