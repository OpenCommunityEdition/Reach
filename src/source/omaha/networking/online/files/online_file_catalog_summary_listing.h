#ifndef __ONLINE_FILE_CATALOG_SUMMARY_LISTING_H__
#define __ONLINE_FILE_CATALOG_SUMMARY_LISTING_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include <string.h>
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


    void set_user_xuid(unsigned __int64 user_xuid)
    {
        m_user_xuid = user_xuid;
    }
    unsigned __int64 get_user_xuid(void) const
    {
        return m_user_xuid;
    }
    unsigned __int64 get_share_id(long share_id_index) const
    {
        assert_decomp(VALID_INDEX(share_id_index, NUMBEROF(m_share_ids)), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/online/files/online_file_catalog_summary_listing.h", 56);
        return m_share_ids[share_id_index];
    }
    void set_share_id(long share_id_index, unsigned __int64 share_id)
    {
        assert_decomp(VALID_INDEX(share_id_index, NUMBEROF(m_share_ids)), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/online/files/online_file_catalog_summary_listing.h", 65);
        m_share_ids[share_id_index] = share_id;
    }
    void clear_share_ids(void)
    {
        memset(m_share_ids, 0, sizeof(m_share_ids));
    }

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

