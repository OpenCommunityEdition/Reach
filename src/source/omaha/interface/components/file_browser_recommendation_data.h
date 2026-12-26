#pragma once
#ifndef __FILE_BROWSER_RECOMMENDATION_DATA_H__
#define __FILE_BROWSER_RECOMMENDATION_DATA_H__

/* ---------- headers */

#include "omaha\interface\components\file_browser_catalog_data.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\input\controllers.h"
#include "omaha\networking\online\files\online_file_recommendations_fetch.h"
#include "omaha\networking\online\files\online_file_recommendation_submit.h"
#include "omaha\networking\online\files\online_file_summary_listing.h"

/* ---------- constants */

/* ---------- definitions */

struct __declspec(align(8)) s_online_file_recommendations_listing
{
    long first_entry_index;
    long entry_count;
    s_online_file_metadata entries[c_online_file_recommendations_fetch::k_max_entry_count];
};

class c_file_browser_recommendation_data
{
public:
    c_file_browser_recommendation_data(void);
    void clear_failures(void);
    bool request_recommendation_listing_entry(e_controller_index controller_index, unsigned __int64 user_xuid, unsigned __int64 share_id);
    bool submit_recommendation(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id);
    e_file_browser_result get_recommendation_summary_listing_entry(unsigned __int64 user_xuid, unsigned __int64 share_id, s_online_file_summary_listing_entry const ** entry) const;
    e_file_browser_result get_recommendation_listing_entry(unsigned __int64 user_xuid, unsigned __int64 share_id, s_online_file_recommendations_listing const ** entry) const;
    void update(e_controller_index controller_index, c_cui_update_context * context, long elapsed_milliseconds);

private:
    struct s_cached_data
    {
        s_online_file_summary_listing_entry summary;
        s_online_file_recommendations_listing listing;
        unsigned __int64 user_xuid;
        unsigned __int64 share_id;
        bool valid;
    };

    struct s_request_data
    {
        struct s_recommendation_listing_downloader
        {
            c_online_file_recommendations_fetch request;
            bool active;
            e_controller_index controller_index;
            short delay_milliseconds;
        };

        struct s_recommendation_uploader
        {
            c_online_file_recommendation_submit request;
            bool active;
        };

        s_recommendation_listing_downloader downloader;
        s_recommendation_uploader uploader;
    };

    s_cached_data m_cache;
    s_request_data m_requests;
    c_cui_in_progress_reference m_in_progress;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_BROWSER_RECOMMENDATION_DATA_H__

