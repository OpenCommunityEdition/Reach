#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\file_browser_catalog_data.cpp"

/* ---------- headers */

#include "omaha\interface\components\file_browser_catalog_data.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\files\file_path.h"
#include "interfacelib\file_browser_refresh_data.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

static e_file_browser_result const _file_browser_result_cached = _file_browser_result_success;
static e_file_browser_result const _file_browser_result_cached_refreshing = _file_browser_result_success_cached;

enum
{
    k_catalog_request_delay_milliseconds = 100,
    _string_id_catalog_delete_title = 0x200F4,
    _string_id_catalog_delete_message = 0x200F5,
    _string_id_catalog_delete_failed = 0x40048,
    _string_id_catalog_delete_succeeded = 0x40049,
    _string_id_catalog_listing_message = 0x400AB
};

/* ---------- public code */

c_file_browser_catalog_data::c_file_browser_catalog_data(void)
{
    memset(&m_cache, 0, sizeof(m_cache));
    m_requests.summary_downloader.active = false;
    m_requests.summary_downloader.share_id_count = 0;
    m_requests.listing_downloader.active = false;
    m_requests.file_deleter.active = false;
    m_cache.next_remote_summary_index = 0;
}

c_online_file_catalog_summary_listing::c_online_file_catalog_summary_listing(void) :
    c_online_file_summary_listing(m_response_buffer, sizeof(m_response_buffer)),
    m_user_xuid(0)
{
    memset(m_share_ids, 0, sizeof(m_share_ids));
}

c_online_file_catalog_listing::c_online_file_catalog_listing(void) :
    c_online_file_listing(m_response_buffer, sizeof(m_response_buffer)),
    m_user_xuid(0),
    m_share_id(0)
{
}

c_file_browser_catalog_data::~c_file_browser_catalog_data(void)
{
    if (m_requests.file_deleter.active)
    {
        m_requests.file_deleter.request.stop();
    }
}

c_online_file_catalog_summary_listing::~c_online_file_catalog_summary_listing(void)
{
}

c_online_file_catalog_listing::~c_online_file_catalog_listing(void)
{
}

void c_file_browser_catalog_data::clear_failures(void)
{
    if (!m_cache.local_summary.valid)
    {
        memset(&m_cache.local_summary, 0, sizeof(m_cache.local_summary));
    }
    if (!m_cache.listing_cache.valid)
    {
        memset(&m_cache.listing_cache, 0, sizeof(m_cache.listing_cache));
    }
    for (unsigned long remote_index = 0; remote_index < NUMBEROF(m_cache.remote_summaries); ++remote_index)
    {
        s_remote_summary_entry * entry = &m_cache.remote_summaries[remote_index];
        if (entry->active && !entry->valid)
        {
            memset(&entry, 0, sizeof(entry));
        }
    }
}

bool c_file_browser_catalog_data::request_catalog_summary_listing_entry(unsigned __int64 user_xuid, unsigned __int64 share_id)
{
    bool result = false;
    s_request_data::s_catalog_summary_listing_downloader * downloader = &m_requests.summary_downloader;
    if (!downloader->request.is_busy()
        && user_xuid != 0
        && share_id != 0
        && static_cast<unsigned long>(downloader->share_id_count) < k_max_summary_share_ids)
    {
        if (!downloader->active)
        {
            downloader->delay_milliseconds = k_catalog_request_delay_milliseconds;
        }
        downloader->active = true;
        downloader->request.reset();
        downloader->request.set_user_xuid(user_xuid);
        downloader->request.set_share_id(downloader->share_id_count, share_id);
        downloader->share_ids[downloader->share_id_count++] = share_id;
        result = true;
    }
    return result;
}

bool c_file_browser_catalog_data::request_catalog_listing_entry(unsigned __int64 user_xuid, unsigned __int64 share_id)
{
    bool result = false;
    s_request_data::s_catalog_listing_downloader * downloader = &m_requests.listing_downloader;
    if (!downloader->active && user_xuid != 0 && share_id != 0)
    {
        downloader->active = true;
        downloader->delay_milliseconds = k_catalog_request_delay_milliseconds;
        downloader->request.reset();
        downloader->request.set_user_xuid(user_xuid);
        downloader->request.set_share_id(share_id);
        result = true;
    }
    return result;
}

bool c_file_browser_catalog_data::request_catalog_file_delete(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id)
{
    bool result = false;
    s_request_data::s_catalog_file_deleter * deleter = &m_requests.file_deleter;
    if (!deleter->request.is_busy() && user_xuid != 0 && share_id != 0 && user_xuid == share_id)
    {
        deleter->active = true;
        deleter->in_progress_created = false;
        deleter->request.start(user_xuid, share_id, server_file_id);
        result = true;
    }
    return result;
}

e_file_browser_result c_file_browser_catalog_data::get_catalog_summary_listing_entry(
    unsigned __int64 user_xuid,
    unsigned __int64 share_id,
    s_online_file_summary_listing_entry const ** entry) const
{
    e_file_browser_result result = _file_browser_result_failed;
    *entry = NULL;

    if (user_xuid == share_id)
    {
        s_local_summary_entry const * local_entry = &m_cache.local_summary;
        if (local_entry->user_xuid == user_xuid)
        {
            if (local_entry->valid)
            {
                *entry = &local_entry->summary;
                result = _file_browser_result_cached;
            }
            else
            {
                result = _file_browser_result_unavailable;
            }
        }
    }
    else
    {
        s_remote_summary_entry const * remote_entry;
        for (unsigned long remote_index = 0; remote_index < NUMBEROF(m_cache.remote_summaries); ++remote_index)
        {
            remote_entry = &m_cache.remote_summaries[remote_index];
            if (remote_entry->active && remote_entry->user_xuid == user_xuid && remote_entry->share_id == share_id)
            {
                if (remote_entry->valid)
                {
                    *entry = &remote_entry->summary;
                    result = _file_browser_result_cached;
                }
                else
                {
                    result = _file_browser_result_unavailable;
                }
                break;
            }
        }
    }

    {
        s_request_data::s_catalog_summary_listing_downloader const * downloader = &m_requests.summary_downloader;
        if (downloader->active)
        {
            for (long share_index = 0; share_index < downloader->share_id_count; ++share_index)
            {
                if (downloader->request.get_user_xuid() == user_xuid && downloader->request.get_share_id(share_index) == share_id)
                {
                    result = result == _file_browser_result_cached ? _file_browser_result_cached_refreshing : _file_browser_result_in_progress;
                    break;
                }
            }
        }
    }

    assert_tag_debug_untracked_jul_11_2011(228, (result==_file_browser_result_cached || result==_file_browser_result_cached_refreshing) == (*entry != NULL));
    return result;
}

e_file_browser_result c_file_browser_catalog_data::get_catalog_listing_entry(
    unsigned __int64 user_xuid,
    unsigned __int64 share_id,
    s_online_file_catalog_listing const ** entry) const
{
    e_file_browser_result result = _file_browser_result_failed;
    *entry = NULL;

    {
        s_catalog_listing_cache const * cache = &m_cache.listing_cache;
        if (cache->user_xuid == user_xuid && cache->share_id == share_id)
        {
            if (cache->valid)
            {
                *entry = &cache->listing;
                result = _file_browser_result_cached;
            }
            else
            {
                result = _file_browser_result_unavailable;
            }
        }
    }

    {
        s_request_data::s_catalog_listing_downloader const * downloader = &m_requests.listing_downloader;
        if (downloader->active && downloader->request.get_user_xuid() == user_xuid && downloader->request.get_share_id() == share_id)
        {
            result = result == _file_browser_result_cached ? _file_browser_result_cached_refreshing : _file_browser_result_in_progress;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(277, (result==_file_browser_result_cached || result==_file_browser_result_cached_refreshing) == (*entry != NULL));
    return result;
}

e_file_browser_result c_file_browser_catalog_data::get_catalog_listing_quota(
    unsigned __int64 user_xuid,
    unsigned __int64 share_id,
    s_catalog_quota_data const ** quota_data) const
{
    e_file_browser_result result = _file_browser_result_failed;
    *quota_data = NULL;

    {
        s_catalog_listing_cache const * cache = &m_cache.listing_cache;
        if (cache->user_xuid == user_xuid && cache->share_id == share_id)
        {
            if (cache->valid)
            {
                *quota_data = &cache->quota;
                result = _file_browser_result_cached;
            }
            else
            {
                result = _file_browser_result_unavailable;
            }
        }
    }

    {
        s_request_data::s_catalog_listing_downloader const * downloader = &m_requests.listing_downloader;
        if (downloader->active && downloader->request.get_user_xuid() == user_xuid && downloader->request.get_share_id() == share_id)
        {
            result = result == _file_browser_result_cached ? _file_browser_result_cached_refreshing : _file_browser_result_in_progress;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(326, (result==_file_browser_result_cached || result==_file_browser_result_cached_refreshing) == (*quota_data != NULL));
    return result;
}

e_file_browser_result c_file_browser_catalog_data::get_catalog_listing_gamertag(
    unsigned __int64 user_xuid,
    unsigned __int64 share_id,
    char const ** gamertag) const
{
    e_file_browser_result result = _file_browser_result_failed;
    *gamertag = NULL;

    {
        s_catalog_listing_cache const * cache = &m_cache.listing_cache;
        if (cache->user_xuid == user_xuid && cache->share_id == share_id)
        {
            if (cache->valid)
            {
                *gamertag = cache->quota.gamertag;
                result = _file_browser_result_cached;
            }
            else
            {
                result = _file_browser_result_unavailable;
            }
        }
    }

    {
        s_request_data::s_catalog_listing_downloader const * downloader = &m_requests.listing_downloader;
        if (downloader->active && downloader->request.get_user_xuid() == user_xuid && downloader->request.get_share_id() == share_id)
        {
            result = result == _file_browser_result_cached ? _file_browser_result_cached_refreshing : _file_browser_result_in_progress;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(375, (result==_file_browser_result_cached || result==_file_browser_result_cached_refreshing) == (*gamertag != NULL));
    return result;
}

bool c_file_browser_catalog_data::get_catalog_file_deleting(void) const
{
    bool result = false;
    s_request_data::s_catalog_file_deleter const * deleter = &m_requests.file_deleter;
    if (deleter->active)
    {
        result = true;
    }
    return result;
}

void c_file_browser_catalog_data::update(
    e_controller_index controller_index,
    c_cui_update_context * context,
    c_file_browser_refresh_data * refresh_data,
    long elapsed_milliseconds)
{
    {
        s_request_data::s_catalog_file_deleter * deleter = &m_requests.file_deleter;
        deleter->request.update();
        if (deleter->active)
        {
            if (!deleter->in_progress_created)
            {
                deleter->in_progress_created = true;
                cui_in_progress_reference_create(
                    &m_in_progress,
                    context,
                    controller_index,
                    _string_id_catalog_delete_title,
                    _string_id_catalog_delete_message);
            }

            if (!deleter->request.is_busy())
            {
                deleter->active = false;
                m_in_progress.destroy();
                refresh_data->increment_deletion_token();

                long error_name;
                if (deleter->request.succeeded())
                {
                    error_name = _string_id_catalog_delete_succeeded;
                    generate_event(_event_warning, "cui:catalog_file_deleter: cannot delete, not online");
                }
                else
                {
                    error_name = _string_id_catalog_delete_failed;
                    generate_event(_event_warning, "cui:catalog_file_deleter: cannot delete, not online");
                }
                user_interface_error_manager_get()->post_error(error_name, controller_index, false);
            }
        }
    }

    {
        s_local_summary_entry * local_summary = &m_cache.local_summary;
        if (local_summary->valid)
        {
            if (local_summary->transfers_changed_dirty_token != refresh_data->get_transfers_changed_dirty_token()
                || local_summary->subscription_details_cookie != refresh_data->get_subscription_details_cookie()
                || local_summary->deletion_token != refresh_data->get_deletion_token())
            {
                local_summary->valid = false;
            }
        }
    }

    {
        s_catalog_listing_cache * listing_cache = &m_cache.listing_cache;
        if (listing_cache->valid && listing_cache->user_xuid == listing_cache->share_id)
        {
            if (listing_cache->transfers_changed_dirty_token != refresh_data->get_transfers_changed_dirty_token()
                || listing_cache->subscription_details_cookie != refresh_data->get_subscription_details_cookie()
                || listing_cache->deletion_token != refresh_data->get_deletion_token())
            {
                listing_cache->valid = false;
            }
        }
    }

    {
        s_request_data::s_catalog_summary_listing_downloader * downloader = &m_requests.summary_downloader;
        s_online_file_summary_listing_entry empty_entry;
        downloader->delay_milliseconds = static_cast<short>(int_max(downloader->delay_milliseconds - elapsed_milliseconds, 0));
        if (downloader->active && downloader->delay_milliseconds <= 0)
        {
            if (!downloader->request.is_complete() && !downloader->request.is_busy())
            {
                downloader->request.start_download();
            }

            downloader->request.update();
            if (downloader->request.is_complete())
            {
                s_online_file_summary_listing_entry const * summary_entry;
                long downloaded_entry_count;
                summary_entry = NULL;
                downloaded_entry_count = downloader->request.get_entry_count();
                for (long share_index = 0; share_index < downloader->share_id_count; ++share_index)
                {
                    summary_entry = NULL;
                    if (downloader->request.succeeded())
                    {
                        for (long entry_index = 0; entry_index < downloaded_entry_count; ++entry_index)
                        {
                            s_online_file_summary_listing_entry const * candidate = downloader->request.get_entry(entry_index);
                            if (*reinterpret_cast<unsigned __int64 const *>(candidate->unknown0) == downloader->share_ids[share_index])
                            {
                                summary_entry = candidate;
                                break;
                            }
                        }

                        if (!summary_entry)
                        {
                            memset(&empty_entry, 0, sizeof(empty_entry));
                            *reinterpret_cast<unsigned __int64 *>(empty_entry.unknown0) = downloader->share_ids[share_index];
                            summary_entry = &empty_entry;
                        }
                    }

                    if (downloader->request.get_user_xuid() == downloader->share_ids[share_index])
                    {
                        s_local_summary_entry * local_summary = &m_cache.local_summary;
                        local_summary->valid = false;
                        local_summary->user_xuid = downloader->request.get_user_xuid();
                        local_summary->transfers_changed_dirty_token = refresh_data->get_transfers_changed_dirty_token();
                        local_summary->subscription_details_cookie = refresh_data->get_subscription_details_cookie();
                        local_summary->deletion_token = refresh_data->get_deletion_token();
                        if (summary_entry)
                        {
                            local_summary->summary = *summary_entry;
                            local_summary->valid = true;
                        }
                    }
                    else
                    {
                        s_remote_summary_entry * cache_buffer = NULL;
                        s_remote_summary_entry * match_buffer = NULL;
                        s_remote_summary_entry * available_buffer = NULL;
                        s_remote_summary_entry * replace_buffer = &m_cache.remote_summaries[m_cache.next_remote_summary_index];
                        for (unsigned long remote_index = 0; remote_index < NUMBEROF(m_cache.remote_summaries); ++remote_index)
                        {
                            cache_buffer = &m_cache.remote_summaries[remote_index];
                            if (cache_buffer->user_xuid == downloader->request.get_user_xuid()
                                && cache_buffer->share_id == downloader->share_ids[share_index])
                            {
                                match_buffer = cache_buffer;
                                break;
                            }
                            if (!available_buffer && !cache_buffer->active)
                            {
                                available_buffer = cache_buffer;
                            }
                        }

                        if (match_buffer)
                        {
                            cache_buffer = match_buffer;
                        }
                        else if (available_buffer)
                        {
                            cache_buffer = available_buffer;
                        }
                        else
                        {
                            cache_buffer = replace_buffer;
                            m_cache.next_remote_summary_index = VALID_INDEX(m_cache.next_remote_summary_index + 1, NUMBEROF(m_cache.remote_summaries))
                                ? m_cache.next_remote_summary_index + 1
                                : 0;
                        }

                        assert_tag_debug_untracked_jul_11_2011(596, cache_buffer);
                        if (cache_buffer)
                        {
                            cache_buffer->active = true;
                            cache_buffer->valid = false;
                            cache_buffer->user_xuid = downloader->request.get_user_xuid();
                            cache_buffer->share_id = downloader->share_ids[share_index];
                            if (summary_entry)
                            {
                                cache_buffer->summary = *summary_entry;
                                cache_buffer->valid = true;
                            }
                        }
                    }
                }
                downloader->request.clear_share_ids();
                downloader->share_id_count = 0;
                downloader->active = false;
            }
        }
    }

    {
        s_request_data::s_catalog_listing_downloader * downloader = &m_requests.listing_downloader;
        downloader->delay_milliseconds = static_cast<short>(int_max(downloader->delay_milliseconds - elapsed_milliseconds, 0));
        if (downloader->active && downloader->delay_milliseconds <= 0)
        {
            if (!downloader->request.is_complete() && !downloader->request.is_busy())
            {
                downloader->request.start_download();
            }

            downloader->request.update();
            if (downloader->request.is_complete())
            {
                s_catalog_listing_cache * cache = &m_cache.listing_cache;
                cache->valid = false;
                cache->user_xuid = downloader->request.get_user_xuid();
                cache->share_id = downloader->request.get_share_id();
                cache->transfers_changed_dirty_token = refresh_data->get_transfers_changed_dirty_token();
                cache->subscription_details_cookie = refresh_data->get_subscription_details_cookie();
                cache->deletion_token = refresh_data->get_deletion_token();
                strcpy_s(cache->quota.gamertag, "");
                cache->quota.bytes_used = 0;
                cache->quota.bytes_total = 0;
                cache->quota.slots_used = 0;
                cache->quota.slots_total = 0;

                if (downloader->request.succeeded())
                {
                    cache->listing.entry_count = downloader->request.get_entry_count();
                    {
                        s_online_file_metadata const * metadata;
                        for (long entry_index = 0; entry_index < cache->listing.entry_count; ++entry_index)
                        {
                            metadata = downloader->request.get_entry_metadata(entry_index);
                            cache->listing.entries[entry_index] = *metadata;
                            cache->quota.bytes_used += metadata->general.file_size;
                        }
                    }

                    char const * player_gamertag = downloader->request.get_player_gamertag();
                    if (player_gamertag)
                    {
                        csstrnzcpy(cache->quota.gamertag, player_gamertag, sizeof(cache->quota.gamertag));
                    }

                    cache->quota.bytes_total = downloader->request.get_quota_byte_count();
                    cache->quota.slots_used = static_cast<unsigned char>(downloader->request.get_entry_count());
                    cache->quota.slots_total = downloader->request.get_quota_slot_count();

                    c_static_wchar_string<256> message;
                    if (downloader->request.get_message(&message))
                    {
                        if (cache->share_id == cache->user_xuid)
                        {
                            user_interface_error_manager_get()->post_error_with_custom_message(
                                _string_id_catalog_listing_message,
                                message.get_string(),
                                controller_index,
                                false);
                        }
                    }

                    cache->valid = true;
                }
                downloader->active = false;
            }
        }
    }
}

char const * c_online_file_listing::get_player_gamertag(void) const
{
    return m_listing ? m_listing->player_gamertag : NULL;
}

unsigned long c_online_file_listing::get_quota_byte_count(void) const
{
    return m_listing ? m_listing->quota_byte_count : 0;
}

unsigned char c_online_file_listing::get_quota_slot_count(void) const
{
    return m_listing ? m_listing->quota_slot_count : 0;
}

void c_file_browser_refresh_data::increment_deletion_token(void)
{
    ++m_deletion_token;
}
