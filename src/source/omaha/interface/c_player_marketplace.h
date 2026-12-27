#ifndef __C_PLAYER_MARKETPLACE_H__
#define __C_PLAYER_MARKETPLACE_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\input\controllers.h"
#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"
#include "omaha\networking\online\online_marketplace.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_controller_interface;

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

    enum e_task_state
    {
        _task_state_none = 0,
        _task_state_pending = 1,
        _task_state_complete = 2,
        _task_state_error = 3,
        k_task_state_count
    };

    enum e_subscription_status
    {
        _subscription_status_none = 0,
        _subscription_status_never_subscribed = 1,
        _subscription_status_subscribed = 2,
        _subscription_status_subscribed_renew = 3,
        _subscription_status_expired = 4,
        k_subscription_status_count
    };

    enum e_message_type
    {
        _message_type_headquarters_button = 0,
        _message_type_headquarters_message = 1,
        _message_type_file_share_button = 2,
        _message_type_file_share_message = 3,
        _message_type_file_share_help = 4,
        _message_type_just_subscribed_message = 5,
        _message_type_currently_subscribed_message = 6,
        _message_type_over_quota_message = 7,
        k_message_type_count = 8
    };

private:
    e_marketplace_state update_states(c_controller_interface * controller, e_marketplace_state current_state);
    void transition_state(c_controller_interface * controller, e_marketplace_state previous_state, e_marketplace_state new_state);
    bool start_subscription_get_details(c_controller_interface * controller);
    e_marketplace_state update_subscription_get_details(c_controller_interface * controller, bool signed_in, e_marketplace_state current_state);
    bool start_assets_enumerate(c_controller_interface * controller);
    e_marketplace_state update_assets_enumerate(c_controller_interface * controller, bool signed_in, e_marketplace_state current_state);
    bool start_asset_consume_pre_updating_website(c_controller_interface * controller);
    e_marketplace_state update_asset_consume_pre_updating_website(c_controller_interface * controller, bool signed_in, e_marketplace_state current_state);
    bool start_asset_consume(c_controller_interface * controller);
    e_marketplace_state update_asset_consume(c_controller_interface * controller, bool signed_in, e_marketplace_state current_state);
    bool start_asset_consume_post_updating_website(c_controller_interface * controller);
    e_marketplace_state update_asset_consume_post_updating_website(c_controller_interface * controller, bool signed_in, e_marketplace_state current_state);
    void update_purchase(void);

    e_controller_index m_controller_index; // 0x0
    bool m_needs_refresh; // 0x4
    e_marketplace_state m_state; // 0x8
    long m_subscription_details_cookie; // 0xC
    e_task_state m_subscription_info_checked; // 0x10
    bool m_subscription_info_valid; // 0x14
    e_subscription_status m_subscription_status; // 0x18
    unsigned __int64 m_subscription_next_offer_id; // 0x20
    c_static_wchar_string<256> m_subscription_message[k_message_type_count]; // 0x28
    __int64 m_subscription_expiration_time; // 0x1028
    long m_subscription_hash; // 0x1030
    c_static_wchar_string<256> m_portal_button; // 0x1034
    long m_portal_offer_count; // 0x1234
    unsigned __int64 m_portal_offer_id; // 0x1238
    c_static_string<256> m_portal_execute_package_filename; // 0x1240
    c_static_string<256> m_portal_execute_image_filename; // 0x1340
    unsigned __int64 m_portal_execute_launch_data; // 0x1440
    e_task_state m_consumable_assets_checked; // 0x1448
    bool m_asset_to_consume_valid; // 0x144C
    _XMARKETPLACE_ASSET m_asset_to_consume; // 0x1450
    long m_progress_dialog_start_time; // 0x1458
    long m_reserved_145C; // 0x145C
    bool m_purchase_attempted_this_session; // 0x1460
    unsigned __int64 m_last_recommendation_timestamp; // 0x1468

    static long x_active_count;
    static c_http_stored_buffer_downloader<4096> m_downloader;
    static c_online_marketplace_enumerate_assets_task m_enumerate_assets_task;
    static c_online_marketplace_consume_asset_task m_consume_asset_task;
    static c_online_marketplace_purchase_task m_purchase_task;

public:
    c_player_marketplace(void);
    static c_player_marketplace* get(e_controller_index controller_index);
    void initialize(void);
    void dispose(void);
    void update(void);
    void refresh(void);
    void refresh_if_needed(long subscription_hash);
    bool show_purchase_ui(unsigned __int64 offer_id);
    bool show_portal_marketplace_ui(void);

    long subscription_get_cookie(void) const
    {
        return m_subscription_details_cookie;
    }

    bool subscription_get_valid(void) const
    {
        return m_subscription_info_valid;
    }

    e_subscription_status get_subscription_status(void) const
    {
        return m_subscription_status;
    }

    unsigned __int64 subscription_get_next_offer_id(void) const
    {
        return m_subscription_next_offer_id;
    }

    wchar_t const * subscription_get_message(e_message_type message_type) const;

    long get_portal_offer_count(void) const
    {
        return m_portal_offer_count;
    }

    unsigned __int64 get_last_recommendation_timestamp(void) const
    {
        return m_last_recommendation_timestamp;
    }
};

/* ---------- prototypes */

extern void online_marketplace_refresh(void);

/* ---------- globals */

/* ---------- public code */

#endif // __C_PLAYER_MARKETPLACE_H__

