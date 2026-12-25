#ifndef __ONLINE_FILE_SEARCH_LISTING_H__
#define __ONLINE_FILE_SEARCH_LISTING_H__
#pragma once

/* ---------- headers */

#include "omaha\networking\online\files\online_file_search.h"
#include "omaha\networking\online\files\online_file_listing.h"

/* ---------- constants */

/* ---------- definitions */

class c_online_file_search_listing : public c_online_file_listing
{
public:
    static unsigned int const k_max_entry_count = 50;

    c_online_file_search_listing(void);

    bool start_download(void);
    void set_user_xuid(unsigned __int64 user_xuid);
    void set_query(s_online_file_search_query const * query);
    void set_page_index(long page_index);
    unsigned __int64 get_user_xuid(void) const;
    s_online_file_search_query const * get_query(void) const;
    long get_page_index(void) const;

private:
    static unsigned int const k_response_buffer_size = 34029;

    unsigned __int64 m_user_xuid; // 0x18
    c_online_file_search_query m_query; // 0x20
    long m_page_index; // 0x54
    char m_response_buffer[k_response_buffer_size]; // 0x58
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_SEARCH_LISTING_H__

