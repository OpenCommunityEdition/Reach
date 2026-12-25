#pragma once
#ifndef __ONLINE_FILE_RECOMMENDATION_SUBMIT_H__
#define __ONLINE_FILE_RECOMMENDATION_SUBMIT_H__

/* ---------- headers */

#include "omaha\networking\online\files\online_file_request.h"

/* ---------- constants */

/* ---------- definitions */

class c_online_file_recommendation_submit
{
public:
    c_online_file_recommendation_submit(void);
    ~c_online_file_recommendation_submit(void);

    void set_user_xuid(unsigned __int64 user_xuid);
    void set_share_id(unsigned __int64 share_id);
    void set_server_file_id(unsigned __int64 server_file_id);
    bool start(void);
    void update(void);
    void reset(void);

    bool succeeded(void) const;
    bool is_complete(void) const;
    bool is_busy(void) const;

private:
    static unsigned int const k_response_buffer_size = 1024;
    static unsigned int const k_post_buffer_size = 812;

    c_online_files_transient_request m_request;         // 0x000
    char m_response_buffer[k_response_buffer_size];     // 0x010
    char m_post_buffer[k_post_buffer_size];             // 0x410
    unsigned int m_post_buffer_content_size;            // 0x73C
    unsigned __int64 m_user_xuid;                       // 0x740
    unsigned __int64 m_share_id;                        // 0x748
    unsigned __int64 m_server_file_id;                  // 0x750
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_RECOMMENDATION_SUBMIT_H__

