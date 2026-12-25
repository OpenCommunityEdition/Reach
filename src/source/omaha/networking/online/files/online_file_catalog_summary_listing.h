#ifndef __ONLINE_FILE_CATALOG_SUMMARY_LISTING_H__
#define __ONLINE_FILE_CATALOG_SUMMARY_LISTING_H__
#pragma once

/* ---------- headers */

#include "omaha\networking\online\files\online_file_summary_listing.h"

/* ---------- constants */

/* ---------- definitions */

class c_online_file_catalog_summary_listing : public c_online_file_summary_listing
{
public:
    static unsigned int const k_max_entry_count = 16;

    c_online_file_catalog_summary_listing(void);
    ~c_online_file_catalog_summary_listing(void);
    bool start_download(void);

private:
    static unsigned int const k_response_buffer_size = 657;

    unsigned __int64 m_user_xuid; // 0x18
    unsigned __int64 m_share_ids[k_max_entry_count]; // 0x20
    char m_response_buffer[k_response_buffer_size]; // 0xA0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_CATALOG_SUMMARY_LISTING_H__

