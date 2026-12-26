#ifndef __C_PLAYER_MARKETPLACE_H__
#define __C_PLAYER_MARKETPLACE_H__
#pragma once

/* ---------- headers */

#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

class c_player_marketplace
{
public:
    enum e_marketplace_state
    {
        _marketplace_state_none = 0,
        _marketplace_state_assets_enumerate,
        _marketplace_state_asset_consume_pre_updating_website,
        _marketplace_state_asset_consume,
        _marketplace_state_asset_consume_post_updating_website,
        _marketplace_state_subscription_get_details,
        k_marketplace_state_count
    };

private:
    e_controller_index m_controller_index; // 0x0
    bool m_needs_refresh; // 0x4
    e_marketplace_state m_state; // 0x8
    long m_subscription_details_cookie; // 0xC
    unsigned char pad_10[0x1468 - 0x10];
    unsigned __int64 m_last_recommendation_timestamp; // 0x1468

public:
    static c_player_marketplace* get(e_controller_index controller_index);
    void refresh(void);

    long subscription_get_cookie(void) const
    {
        return m_subscription_details_cookie;
    }

    unsigned __int64 get_last_recommendation_timestamp(void) const
    {
        return m_last_recommendation_timestamp;
    }
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __C_PLAYER_MARKETPLACE_H__

