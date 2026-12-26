#pragma once
#ifndef __FILE_BROWSER_DETAILS_CACHE_H__
#define __FILE_BROWSER_DETAILS_CACHE_H__

/* ---------- headers */

#include "omaha\interface\components\file_browser_catalog_data.h"
#include "omaha\networking\online\files\online_file_details.h"
#include "omaha\networking\online\files\online_file_tag.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_file_details_data;

class c_file_browser_details_cache
{
public:
    c_file_browser_details_cache(void);
    e_file_browser_result get_screenshot(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id, long * size, unsigned char ** data);
    e_file_browser_result get_tag_count(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id, long * count);
    e_file_browser_result get_tag(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id, long index, s_online_file_tag const ** out_tag);
    void update(c_file_browser_file_details_data * file_details, long elapsed_milliseconds);
    void dirty_tag(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id);

private:
    static long const k_request_start_time = 500;
    static long const k_max_cached_tag_count = 8;
    static long const k_max_cached_screenshot_count = 8;
    static long const k_max_queued_requests_count = 8;

    struct s_request
    {
        unsigned __int64 user_xuid;
        unsigned __int64 share_id;
        unsigned __int64 server_file_id;
        unsigned short age;
        bool valid;
        bool requested;
    };

    struct s_queued_request : s_request
    {
        bool in_progress;
    };

    struct s_tag
    {
        s_online_file_tag tags[c_online_file_details::k_max_tag_count];
        long count;
        bool available;
        bool dirty;
        s_request request;
    };

    struct s_screenshot
    {
        unsigned char data[c_online_file_details::k_max_screenshot_size];
        long size;
        s_request request;
    };

    s_screenshot * get_screenshot(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id);
    s_tag * get_tag(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id);
    s_queued_request * get_queued_request(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id);
    void update_queued_request(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id);
    void make_queued_request(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id);
    void add_screenshot(s_queued_request * request, c_file_browser_file_details_data * file_details);
    void add_tag(s_queued_request * request, c_file_browser_file_details_data * file_details);

    s_tag m_tags[k_max_cached_tag_count];
    s_screenshot m_screenshots[k_max_cached_screenshot_count];
    s_queued_request m_queued_requests[k_max_queued_requests_count];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_BROWSER_DETAILS_CACHE_H__

