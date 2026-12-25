#ifndef __ONLINE_FILE_SEARCH_SUMMARY_H__
#define __ONLINE_FILE_SEARCH_SUMMARY_H__
#pragma once

/* ---------- headers */

#include "omaha\networking\online\files\online_file_search.h"
#include "omaha\networking\online\files\online_file_summary_listing.h"

/* ---------- constants */

/* ---------- definitions */

class c_online_file_search_summary : public c_online_file_summary_listing
{
public:
    c_online_file_search_summary(void);

    bool start_download(void);
    void set_user_xuid(unsigned __int64 user_xuid);
    void set_query(s_online_file_search_query const * query);
    unsigned __int64 get_user_xuid(void) const;
    s_online_file_search_query const * get_query(void) const;

private:
    static unsigned int const k_response_buffer_size = 117;

    unsigned __int64 m_user_xuid; // 0x18
    c_online_file_search_query m_query; // 0x20
    char m_response_buffer[k_response_buffer_size]; // 0x54
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_SEARCH_SUMMARY_H__

