#pragma once
#ifndef __FILE_BROWSER_FILE_DETAILS_DATA_H__
#define __FILE_BROWSER_FILE_DETAILS_DATA_H__

/* ---------- headers */

#include "omaha\interface\components\file_browser_catalog_data.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\networking\online\files\online_file_details.h"
#include "omaha\networking\online\files\online_file_tag.h"
#include "omaha\networking\online\files\online_file_tagger.h"
#include "omaha\networking\online\online_guide.h"

/* ---------- constants */

/* ---------- definitions */

struct s_online_file_tag;
class c_file_browser_details_cache;

class c_file_browser_file_details_data
{
public:
    c_file_browser_file_details_data(void);
    ~c_file_browser_file_details_data(void);
    void clear_failures(void);
    bool request_file_details_tag(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id);
    bool submit_file_details_tag(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id, char const * tag_string);
    e_file_browser_result get_file_details_screenshot(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id, long * size, unsigned char const ** data) const;
    e_file_browser_result get_file_details_tag_count(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id, long * count) const;
    e_file_browser_result get_file_details_tag(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id, long index, s_online_file_tag * tag) const;
    bool is_file_details_tag_uploader_busy(void) const;
    void update(e_controller_index controller_index, c_cui_update_context * context, c_file_browser_details_cache * details_cache, long elapsed_milliseconds);

private:
    struct s_file_details_data
    {
        unsigned char screenshot_data[c_online_file_details::k_max_screenshot_size];
        long screenshot_size;
        s_online_file_tag tags[c_online_file_details::k_max_tag_count];
        long tag_count;
        unsigned __int64 user_xuid;
        unsigned __int64 share_id;
        unsigned __int64 server_file_id;
        bool valid;
    };

    struct s_cached_data
    {
        s_file_details_data file_details_data;
        unsigned long tag_verification_token;
    };

    struct s_request_data
    {
        struct s_online_file_details_downloader
        {
            c_online_file_details request;
            bool active;
            short delay_milliseconds;
        };

        struct s_tag_uploader
        {
            c_online_file_tagger request;
            bool active;
        };

        s_online_file_details_downloader details_downloader;
        s_tag_uploader tag_uploader;
    };

    struct s_tag_verification
    {
        typedef c_verify_strings_task<c_online_file_details::k_max_tag_count, k_online_file_tag_length> verify_strings_task;

        unsigned long token;
        long count;
        c_online_file_tag tags[c_online_file_details::k_max_tag_count];
        verify_strings_task task;
        bool active;
    };

    s_cached_data m_cached_data;
    s_request_data m_request_data;
    s_tag_verification m_tag_verification;
    c_cui_in_progress_reference m_in_progress;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_BROWSER_FILE_DETAILS_DATA_H__

