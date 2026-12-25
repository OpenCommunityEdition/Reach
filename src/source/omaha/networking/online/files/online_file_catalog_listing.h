#pragma once
#ifndef __ONLINE_FILE_CATALOG_LISTING_H__
#define __ONLINE_FILE_CATALOG_LISTING_H__

/* ---------- headers */

#include "omaha\networking\online\files\online_file_listing.h"

/* ---------- constants */

/* ---------- definitions */

class c_online_file_catalog_listing : public c_online_file_listing
{
public:
    static unsigned int const k_max_entry_count = 24;

    c_online_file_catalog_listing(void);
    ~c_online_file_catalog_listing(void);
    bool start_download(void);

private:
    static unsigned int const k_response_buffer_size = 16661;

    unsigned __int64 m_user_xuid; // 0x18
    unsigned __int64 m_share_id; // 0x20
    char m_response_buffer[k_response_buffer_size]; // 0x28
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_CATALOG_LISTING_H__

