#pragma once
#ifndef __ONLINE_FILE_RECOMMENDATIONS_FETCH_H__
#define __ONLINE_FILE_RECOMMENDATIONS_FETCH_H__

/* ---------- headers */

#include "omaha\networking\online\files\online_file_listing.h"

/* ---------- constants */

/* ---------- definitions */

class c_online_file_recommendations_fetch :
    public c_online_file_listing
{
public:
    static unsigned int const k_max_entry_count = 100;

    c_online_file_recommendations_fetch(void);
    ~c_online_file_recommendations_fetch(void);
    void set_user_xuid(unsigned __int64 user_xuid);
    void set_share_id(unsigned __int64 share_id);
    unsigned __int64 get_user_xuid(void) const;
    unsigned __int64 get_share_id(void) const;
    bool start_download(void);

private:
    static unsigned int const k_response_buffer_size = 67429;
    static unsigned int const k_max_xuid_count = 100;
    static unsigned int const k_post_buffer_size = 812;

    char m_response_buffer[k_response_buffer_size]; // 0x00014
    char m_post_buffer[k_post_buffer_size]; // 0x10779
    unsigned int m_post_buffer_content_size; // 0x10AA8
    unsigned __int64 m_user_xuid; // 0x10AB0
    unsigned __int64 m_share_id; // 0x10AB8
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_RECOMMENDATIONS_FETCH_H__

