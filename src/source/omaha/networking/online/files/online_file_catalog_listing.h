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


    void set_user_xuid(unsigned __int64 user_xuid)
    {
        m_user_xuid = user_xuid;
    }
    unsigned __int64 get_user_xuid(void) const
    {
        return m_user_xuid;
    }
    void set_share_id(unsigned __int64 share_id)
    {
        m_share_id = share_id;
    }
    unsigned __int64 get_share_id(void) const
    {
        return m_share_id;
    }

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

