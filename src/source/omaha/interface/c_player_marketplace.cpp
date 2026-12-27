/* ---------- headers */

#include "omaha\interface\c_player_marketplace.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\language.h"
#include "omaha\data_mining\data_mining.h"
#include "omaha\input\input_abstraction.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\user_interface_controller.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\online\online_guide.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

static char const k_player_marketplace_file[] = "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\c_player_marketplace.cpp";

enum
{
    k_string_id_bnet_just_subscribed_custom_message = 0x0004000A,
    k_string_id_bnet_bought_subscription_wait_for_download = 0x000400AE,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

long c_player_marketplace::x_active_count;
s_static_array<c_player_marketplace, 4> g_player_marketplace;
c_http_stored_buffer_downloader<4096> c_player_marketplace::m_downloader;
c_online_marketplace_enumerate_assets_task c_player_marketplace::m_enumerate_assets_task;
c_online_marketplace_consume_asset_task c_player_marketplace::m_consume_asset_task;
c_online_marketplace_purchase_task c_player_marketplace::m_purchase_task;

/* ---------- public code */

void online_marketplace_refresh(void)
{
    for (long controller_index = 0; controller_index < k_number_of_controllers; controller_index++)
    {
        c_player_marketplace::get(static_cast<e_controller_index>(controller_index))->refresh();
    }
}

c_player_marketplace::c_player_marketplace(void) :
    m_controller_index(k_no_controller),
    m_needs_refresh(false),
    m_state(_marketplace_state_none),
    m_subscription_details_cookie(0),
    m_subscription_info_checked(_task_state_none),
    m_subscription_info_valid(false),
    m_subscription_status(_subscription_status_none),
    m_subscription_message(),
    m_portal_button(),
    m_portal_offer_count(0),
    m_portal_execute_package_filename(),
    m_portal_execute_image_filename(),
    m_consumable_assets_checked(_task_state_none),
    m_asset_to_consume_valid(false),
    m_progress_dialog_start_time(NONE)
{
}

c_player_marketplace * c_player_marketplace::get(e_controller_index controller_index)
{
    assert_decomp(VALID_CONTROLLER(controller_index), k_player_marketplace_file, 67);

    g_player_marketplace[controller_index].m_controller_index = controller_index;
    return &g_player_marketplace[controller_index];
}

void c_player_marketplace::initialize(void)
{
}

void c_player_marketplace::dispose(void)
{
}

void c_player_marketplace::update(void)
{
    e_marketplace_state last_state = m_state;
    c_controller_interface * controller = controller_get(m_controller_index);
    e_marketplace_state desired_state = _marketplace_state_none;
    desired_state = update_states(controller, m_state);

    if (!(last_state == m_state) && !assert_handle("only the transition function is allowed to change state", k_player_marketplace_file, 95))
    {
        do { if (assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while (0);
    }

    if (m_state != desired_state)
    {
        transition_state(controller, m_state, desired_state);
    }

    if (last_state == _marketplace_state_none && m_state != _marketplace_state_none)
    {
        x_active_count++;
    }
    else if (last_state != _marketplace_state_none && m_state == _marketplace_state_none)
    {
        x_active_count--;
    }

    update_purchase();

    if (m_needs_refresh
        && m_consumable_assets_checked == _task_state_complete
        && m_subscription_info_checked == _task_state_complete)
    {
        m_consumable_assets_checked = _task_state_none;
        m_subscription_info_checked = _task_state_none;
        m_needs_refresh = false;
    }
}

void c_player_marketplace::refresh(void)
{
    m_needs_refresh = true;
}

void c_player_marketplace::refresh_if_needed(long subscription_hash)
{
    if (subscription_hash != m_subscription_hash)
    {
        refresh();
    }
}

c_player_marketplace::e_marketplace_state c_player_marketplace::update_states(c_controller_interface * controller, e_marketplace_state current_state)
{
    e_marketplace_state desired_state = current_state;
    bool signed_in = controller->is_signed_in_to_live() && !controller->is_guest();

    switch (current_state)
    {
    case _marketplace_state_none:
        assert_decomp(m_consumable_assets_checked != _task_state_pending, k_player_marketplace_file, 153);
        assert_decomp(m_subscription_info_checked != _task_state_pending, k_player_marketplace_file, 154);

        if (signed_in)
        {
            if (x_active_count == 0)
            {
                if (m_consumable_assets_checked == _task_state_none)
                {
                    desired_state = _marketplace_state_assets_enumerate;
                }
                else if (m_subscription_info_checked == _task_state_none)
                {
                    desired_state = _marketplace_state_subscription_get_details;
                }
            }
        }
        else
        {
            m_consumable_assets_checked = _task_state_none;
            m_subscription_info_checked = _task_state_none;
        }
        break;

    case _marketplace_state_assets_enumerate:
        desired_state = update_assets_enumerate(controller, signed_in, current_state);
        break;

    case _marketplace_state_asset_consume_pre_updating_website:
        desired_state = update_asset_consume_pre_updating_website(controller, signed_in, current_state);
        break;

    case _marketplace_state_asset_consume:
        desired_state = update_asset_consume(controller, signed_in, current_state);
        break;

    case _marketplace_state_asset_consume_post_updating_website:
        desired_state = update_asset_consume_post_updating_website(controller, signed_in, current_state);
        break;

    case _marketplace_state_subscription_get_details:
        desired_state = update_subscription_get_details(controller, signed_in, current_state);
        break;
    }

    if (!signed_in)
    {
        m_subscription_info_valid = false;
        m_subscription_status = _subscription_status_none;
        m_subscription_next_offer_id = 0;
    }

    if (desired_state == _marketplace_state_none)
    {
        if (m_consumable_assets_checked == _task_state_pending)
        {
            m_consumable_assets_checked = _task_state_complete;
        }

        if (m_subscription_info_checked == _task_state_pending)
        {
            m_subscription_info_checked = _task_state_complete;
        }
    }

    return desired_state;
}

void c_player_marketplace::transition_state(c_controller_interface * controller, e_marketplace_state previous_state, e_marketplace_state new_state)
{
    bool result = false;

    char const * state_names[] =
    {
        "none",
        "assets enumerate",
        "asset consume pre-update website",
        "asset consume",
        "asset consume post-update website",
        "subscription get details",
    };

    switch (new_state)
    {
    case _marketplace_state_none:
        result = true;
        if (m_progress_dialog_start_time != NONE)
        {
            m_progress_dialog_start_time = NONE;
        }
        break;

    case _marketplace_state_assets_enumerate:
        result = start_assets_enumerate(controller);
        break;

    case _marketplace_state_asset_consume_pre_updating_website:
        result = start_asset_consume_pre_updating_website(controller);
        if (result)
        {
        }
        break;

    case _marketplace_state_asset_consume:
        result = start_asset_consume(controller);
        break;

    case _marketplace_state_asset_consume_post_updating_website:
        result = start_asset_consume_post_updating_website(controller);
        break;

    case _marketplace_state_subscription_get_details:
        result = start_subscription_get_details(controller);
        break;

    default:
        break;
    }

    if (result)
    {
        m_state = new_state;
        generate_event(_event_message, "ui:marketplace: changing state from %s -> %s", state_names[previous_state], state_names[new_state]);
    }
    else
    {
        m_state = _marketplace_state_none;
        generate_event(_event_message, "ui:marketplace: state transition failed, changing state to %s", state_names[m_state]);
    }
}

bool c_player_marketplace::start_subscription_get_details(c_controller_interface * controller)
{
    bool result = true;
    c_downloader_url url;

    m_subscription_info_valid = false;
    m_subscription_info_checked = _task_state_pending;

    online_url_make_bnet_subscription_get_details(
        &url,
        controller->get_player_xuid(),
        get_current_region(),
        get_current_language_suffix(false),
        user_interface_controller_get_extras_portal_debug(controller->get_controller_index()));

    m_downloader.reset();
    m_downloader.set_url(&url);

    return result;
}

c_player_marketplace::e_marketplace_state c_player_marketplace::update_subscription_get_details(c_controller_interface * controller, bool signed_in, e_marketplace_state current_state)
{
    e_marketplace_state desired_state = current_state;

    if (signed_in)
    {
        char const * data = NULL;
        long data_count = 0;
        e_download_status status = m_downloader.get_data(&data, &data_count);

        if (status == _http_download_status_succeeded && data != NULL)
        {
            e_subscription_status previous_subscription_status = m_subscription_status;
            bool result = true;
            c_http_game_api_parser parser(data, data_count);
            c_static_wchar_string<256> package_filename_wide;
            unsigned __int64 subscription_expiration_time_value = 0;

            if (result)
            {
                c_static_wchar_string<256> status_text;
                result = result && parser.read_string_utf8("Status: ", &status_text);
                if (result)
                {
                    if (status_text.is_equal(L"NeverSubscribed"))
                    {
                        m_subscription_status = _subscription_status_never_subscribed;
                    }
                    else if (status_text.is_equal(L"Subscribed"))
                    {
                        m_subscription_status = _subscription_status_subscribed;
                    }
                    else if (status_text.is_equal(L"SubscribedRenew"))
                    {
                        m_subscription_status = _subscription_status_subscribed_renew;
                    }
                    else if (status_text.is_equal(L"Expired"))
                    {
                        m_subscription_status = _subscription_status_expired;
                    }
                    else
                    {
                        m_subscription_status = _subscription_status_none;
                        result = false;
                    }
                }
            }

            result = result && parser.read_qword("NextOfferID: ", &m_subscription_next_offer_id);
            result = result && parser.read_string_utf8("HQButton: ", &m_subscription_message[_message_type_headquarters_button]);
            result = result && parser.read_string_utf8("HQMessage: ", &m_subscription_message[_message_type_headquarters_message]);
            result = result && parser.read_string_utf8("FileShareButton: ", &m_subscription_message[_message_type_file_share_button]);
            result = result && parser.read_string_utf8("FileShareMessage: ", &m_subscription_message[_message_type_file_share_message]);
            result = result && parser.read_string_utf8("FileShareHelp: ", &m_subscription_message[_message_type_file_share_help]);
            result = result && parser.read_string_utf8("JustSubscribedMessage: ", &m_subscription_message[_message_type_just_subscribed_message]);
            result = result && parser.read_string_utf8("CurrentlySubscribedMessage: ", &m_subscription_message[_message_type_currently_subscribed_message]);
            result = result && parser.read_string_utf8("OverQuotaMessage: ", &m_subscription_message[_message_type_over_quota_message]);
            result = result && parser.read_qword("SubscriptionSecondsPast19700101: ", &subscription_expiration_time_value);
            result = result && parser.read_long("SubscriptionHash: ", &m_subscription_hash);
            result = result && parser.read_qword("LastReccomendationSecondsPast19700101: ", &m_last_recommendation_timestamp);
            result = result && parser.read_string_utf8("PortalButton: ", &m_portal_button);
            result = result && parser.read_long("PortalOfferCount: ", &m_portal_offer_count);
            result = result && parser.read_qword("PortalOfferID: ", &m_portal_offer_id);
            result = result && parser.read_string_utf8("PortalExecutePackageFilename: ", &package_filename_wide);
            if (result)
            {
                char package_filename_ascii[256];
                truncate_wchar_string_to_ascii_string(package_filename_wide.get_string(), package_filename_ascii, sizeof(package_filename_ascii), NULL);
                m_portal_execute_package_filename.set(package_filename_ascii);
            }
            result = result && parser.read_string("PortalExecuteImageFilename: ", &m_portal_execute_image_filename);
            result = result && parser.read_qword("PortalExecuteLaunchData: ", &m_portal_execute_launch_data);

            if (result)
            {
                c_datamine datamine(0, "ui marketplace portal", 2, "ui", "marketplace");
                datamine.add_long("PortalOfferCount", m_portal_offer_count);
                datamine.add_int64("PortalOfferID", static_cast<__int64>(m_portal_offer_id));
                datamine.add_string("PortalExecutePackageFilename", m_portal_execute_package_filename.get_string());
                datamine.add_string("PortalExecuteImageFilename", m_portal_execute_image_filename.get_string());
                datamine.add_int64("PortalExecuteLaunchData", static_cast<__int64>(m_portal_execute_launch_data));
                generate_event(_event_message,
                    "ui:marketplace: downloaded portal information (PortalOfferCount: %d, PortalOfferID: %I64d, PortalExecutePackageFilename: %s, PortalExecuteImageFilename: %s, PortalExecuteLaunchData: %I64X)",
                    m_portal_offer_count,
                    m_portal_offer_id,
                    m_portal_execute_package_filename.get_string(),
                    m_portal_execute_image_filename.get_string(),
                    m_portal_execute_launch_data);
            }
            else
            {
                generate_event(_event_error, "ui:marketplace: failed to parse portal information");
            }

            m_subscription_expiration_time = static_cast<__int64>(subscription_expiration_time_value);
            m_subscription_info_valid = result;
            m_subscription_details_cookie++;
            desired_state = _marketplace_state_none;

            if ((previous_subscription_status == _subscription_status_never_subscribed
                    || previous_subscription_status == _subscription_status_expired)
                && (m_subscription_status == _subscription_status_subscribed
                    || m_subscription_status == _subscription_status_subscribed_renew)
                && m_subscription_message[_message_type_just_subscribed_message].length() > 0)
            {
                user_interface_error_manager_get()->post_error_with_custom_message(
                    k_string_id_bnet_just_subscribed_custom_message,
                    m_subscription_message[_message_type_just_subscribed_message].get_string(),
                    m_controller_index,
                    false);
            }
        }
        else if (status != _http_download_status_pending)
        {
            desired_state = _marketplace_state_none;
        }
    }
    else
    {
        m_downloader.reset();
        m_subscription_info_valid = false;
        m_subscription_status = _subscription_status_none;
        m_subscription_info_checked = _task_state_none;
        desired_state = _marketplace_state_none;
    }

    return desired_state;
}

bool c_player_marketplace::start_assets_enumerate(c_controller_interface * controller)
{
    bool result = false;

    m_asset_to_consume_valid = false;
    m_consumable_assets_checked = _task_state_pending;

    m_enumerate_assets_task.initialize(k_player_marketplace_file, 506, controller->get_controller_index());
    result = overlapped_task_start_internal(&m_enumerate_assets_task, k_player_marketplace_file, 507);

    return result;
}

c_player_marketplace::e_marketplace_state c_player_marketplace::update_assets_enumerate(c_controller_interface * controller, bool signed_in, e_marketplace_state current_state)
{
    e_marketplace_state desired_state = current_state;

    if (!signed_in)
    {
        overlapped_task_terminate(&m_enumerate_assets_task);
        m_consumable_assets_checked = _task_state_error;
    }

    if (m_enumerate_assets_task.get_task_state() == _overlapped_task_state_succeeded)
    {
        long result_count = m_enumerate_assets_task.get_result_count();
        _XMARKETPLACE_ASSET const * results = m_enumerate_assets_task.get_results();

        for (long asset_index = 0; asset_index < result_count; asset_index++)
        {
            if (results[asset_index].dwQuantity > 0)
            {
                user_interface_error_manager_get()->clear_error(
                    k_string_id_bnet_bought_subscription_wait_for_download,
                    m_purchase_task.get_controller_index());
                m_asset_to_consume_valid = true;
                m_asset_to_consume = results[asset_index];
                generate_event(_event_message,
                    "ui:marketplace: consuming asset %08x (using 1/%d)",
                    results[asset_index].dwAssetID,
                    results[asset_index].dwQuantity);
                break;
            }
        }

        desired_state = m_asset_to_consume_valid
            ? _marketplace_state_asset_consume_pre_updating_website
            : _marketplace_state_none;
    }
    else if (m_enumerate_assets_task.get_task_state() == _overlapped_task_state_failed)
    {
        if (m_consumable_assets_checked == _task_state_error)
        {
            m_consumable_assets_checked = _task_state_none;
        }
        desired_state = _marketplace_state_none;
    }

    return desired_state;
}

bool c_player_marketplace::start_asset_consume_pre_updating_website(c_controller_interface * controller)
{
    bool result = true;
    c_downloader_url url;
    unsigned long consumable_id = 0;

    assert_decomp(m_asset_to_consume_valid, k_player_marketplace_file, 569);
    consumable_id = m_asset_to_consume.dwAssetID;

    online_url_make_bnet_consume_begin(&url, controller->get_player_xuid(), consumable_id);

    m_downloader.reset();
    m_downloader.set_url(&url);

    return result;
}

c_player_marketplace::e_marketplace_state c_player_marketplace::update_asset_consume_pre_updating_website(c_controller_interface * controller, bool signed_in, e_marketplace_state current_state)
{
    e_marketplace_state desired_state = current_state;

    if (signed_in)
    {
        char const * data = NULL;
        long data_count = 0;
        e_download_status status = m_downloader.get_data(&data, &data_count);

        if (status == _http_download_status_succeeded)
        {
            desired_state = _marketplace_state_asset_consume;
        }
        else if (status != _http_download_status_pending)
        {
            desired_state = _marketplace_state_none;
        }
    }
    else
    {
        m_downloader.reset();
        m_consumable_assets_checked = _task_state_none;
        desired_state = _marketplace_state_none;
    }

    return desired_state;
}

bool c_player_marketplace::start_asset_consume(c_controller_interface * controller)
{
    bool result = false;

    assert_decomp(m_asset_to_consume_valid, k_player_marketplace_file, 620);

    m_consume_asset_task.initialize(k_player_marketplace_file, 622, controller->get_controller_index(), &m_asset_to_consume);
    result = overlapped_task_start_internal(&m_consume_asset_task, k_player_marketplace_file, 623);

    return result;
}

c_player_marketplace::e_marketplace_state c_player_marketplace::update_asset_consume(c_controller_interface * controller, bool signed_in, e_marketplace_state current_state)
{
    e_marketplace_state desired_state = current_state;

    if (!signed_in)
    {
        overlapped_task_terminate(&m_consume_asset_task);
        m_consumable_assets_checked = _task_state_error;
    }

    if (m_enumerate_assets_task.get_task_state() == _overlapped_task_state_succeeded)
    {
        desired_state = _marketplace_state_asset_consume_post_updating_website;
    }
    else if (m_enumerate_assets_task.get_task_state() == _overlapped_task_state_failed)
    {
        if (m_consumable_assets_checked == _task_state_error)
        {
            m_consumable_assets_checked = _task_state_none;
        }
        desired_state = _marketplace_state_none;
    }

    return desired_state;
}

bool c_player_marketplace::start_asset_consume_post_updating_website(c_controller_interface * controller)
{
    bool result = true;
    c_downloader_url url;
    unsigned long consumable_id = 0;

    assert_decomp(m_asset_to_consume_valid, k_player_marketplace_file, 662);
    consumable_id = m_asset_to_consume.dwAssetID;

    online_url_make_bnet_consume_complete(&url, controller->get_player_xuid(), consumable_id);

    m_downloader.reset();
    m_downloader.set_url(&url);

    return result;
}

c_player_marketplace::e_marketplace_state c_player_marketplace::update_asset_consume_post_updating_website(c_controller_interface * controller, bool signed_in, e_marketplace_state current_state)
{
    e_marketplace_state desired_state = current_state;

    if (signed_in)
    {
        char const * data = NULL;
        long data_count = 0;
        e_download_status status = m_downloader.get_data(&data, &data_count);

        if (status == _http_download_status_succeeded)
        {
            desired_state = _marketplace_state_none;
            m_asset_to_consume_valid = false;
            m_subscription_info_valid = false;
        }
        else if (status != _http_download_status_pending)
        {
            desired_state = _marketplace_state_none;
        }
    }
    else
    {
        m_downloader.reset();
        m_consumable_assets_checked = _task_state_none;
        desired_state = _marketplace_state_none;
    }

    return desired_state;
}

bool c_player_marketplace::show_purchase_ui(unsigned __int64 offer_id)
{
    bool result = false;

    if (!m_purchase_task.busy())
    {
        m_purchase_task.initialize(
            k_player_marketplace_file,
            717,
            m_controller_index,
            c_online_marketplace_purchase_task::_entry_point_paid,
            &offer_id,
            1);
        result = overlapped_task_start_internal(&m_purchase_task, k_player_marketplace_file, 719);
        m_purchase_attempted_this_session = true;
    }

    return result;
}

bool c_player_marketplace::show_portal_marketplace_ui(void)
{
    assert_decomp(m_portal_offer_count, k_player_marketplace_file, 733);
    online_guide_show_marketplace_offer(m_controller_index, m_portal_offer_id);
    return true;
}

void c_player_marketplace::update_purchase(void)
{
    if (m_purchase_task.get_task_state() == _overlapped_task_state_succeeded)
    {
        if (m_purchase_task.get_purchase_result() == 0
            && m_subscription_status != _subscription_status_subscribed
            && m_subscription_status != _subscription_status_subscribed_renew)
        {
            user_interface_error_manager_get()->post_error(
                k_string_id_bnet_bought_subscription_wait_for_download,
                m_purchase_task.get_controller_index(),
                false);
        }
    }

    if (m_purchase_task.get_task_state() == _overlapped_task_state_succeeded
        || m_purchase_task.get_task_state() == _overlapped_task_state_failed)
    {
        m_purchase_task.reset();
        refresh();
    }
}

/* ---------- private code */
