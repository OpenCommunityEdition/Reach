#pragma once
#ifndef __ONLINE_FILE_PREDEFINED_SEARCH_SUMMARY_H__
#define __ONLINE_FILE_PREDEFINED_SEARCH_SUMMARY_H__

/* ---------- headers */

#include "omaha\networking\online\files\online_file_summary_listing.h"

/* ---------- constants */

/* ---------- definitions */

class c_online_file_predefined_search_summary : public c_online_file_summary_listing
{
public:
    c_online_file_predefined_search_summary(void);
    ~c_online_file_predefined_search_summary(void);

    void set_user_xuid(unsigned __int64 user_xuid);
    void set_search_id(long search_id);
    bool start_download(void);

    unsigned __int64 get_user_xuid(void) const;
    long get_search_id(void) const;

private:
    static unsigned int const k_response_buffer_size = 117;

    unsigned __int64 m_user_xuid;                       // 0x18
    long m_search_id;                                   // 0x20
    char m_response_buffer[k_response_buffer_size];     // 0x24
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_PREDEFINED_SEARCH_SUMMARY_H__

