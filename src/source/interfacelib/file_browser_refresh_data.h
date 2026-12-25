#pragma once
#ifndef __FILE_BROWSER_REFRESH_DATA_H__
#define __FILE_BROWSER_REFRESH_DATA_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\networking\online\files\online_file_transfer.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_refresh_data
{
public:
    c_file_browser_refresh_data(void);

    void update(e_controller_index controller_index);
    void increment_deletion_token(void);

    unsigned int get_transfers_changed_dirty_token(void) const
    {
        return m_transfers_changed_dirty_token;
    }

    long get_subscription_details_cookie(void) const
    {
        return m_subscription_details_cookie;
    }

    long get_deletion_token(void) const
    {
        return m_deletion_token;
    }

private:
    e_controller_index m_controller_index; // 0x0
    s_online_file_transfer_id m_transfer_id; // 0x8
    bool m_transfer_id_valid; // 0x3D8
    unsigned int m_transfers_changed_dirty_token; // 0x3DC
    long m_subscription_details_cookie; // 0x3E0
    long m_deletion_token; // 0x3E4
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_BROWSER_REFRESH_DATA_H__

