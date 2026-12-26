#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\file_browser_recommendation_data.cpp"

/* ---------- headers */

#include "omaha\interface\components\file_browser_recommendation_data.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\files\file_path.h"
#include "omaha\interface\c_player_marketplace.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\online\online_achievements.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

static e_file_browser_result const _file_browser_result_cached = _file_browser_result_success;
static e_file_browser_result const _file_browser_result_cached_refreshing = _file_browser_result_success_cached;
static e_achievement const _achievement_recommend_file = static_cast<e_achievement>(37);

enum
{
    k_recommendation_delay_milliseconds = 100,
    _string_id_recommendation_title = 0x200F6,
    _string_id_recommendation_message = 0x200F7,
    _string_id_recommendation_failed = 0x400CA,
    _string_id_recommendation_succeeded = 0x400CB
};

/* ---------- public code */

c_file_browser_recommendation_data::c_file_browser_recommendation_data(void)
{
    memset(&m_cache, 0, sizeof(m_cache));
    m_requests.downloader.active = false;
    m_requests.uploader.active = false;
}

c_online_file_recommendations_fetch::c_online_file_recommendations_fetch(void) :
    c_online_file_listing(m_response_buffer, sizeof(m_response_buffer)),
    m_post_buffer_content_size(0),
    m_user_xuid(0),
    m_share_id(0)
{
}

c_online_file_listing::c_online_file_listing(char * response_buffer, long response_buffer_size) :
    m_request(response_buffer, response_buffer_size),
    m_listing(NULL)
{
}

c_online_file_recommendation_submit::c_online_file_recommendation_submit(void) :
    m_request(m_response_buffer, sizeof(m_response_buffer)),
    m_post_buffer_content_size(0)
{
}

void c_file_browser_recommendation_data::clear_failures(void)
{
    if (!m_cache.valid)
        memset(&m_cache, 0, sizeof(m_cache));
}

bool c_file_browser_recommendation_data::request_recommendation_listing_entry(e_controller_index controller_index, unsigned __int64 user_xuid, unsigned __int64 share_id)
{
    bool result = false;
    s_request_data::s_recommendation_listing_downloader * downloader = &m_requests.downloader;
    if (!downloader->active && user_xuid)
    {
        downloader->active = true;
        downloader->delay_milliseconds = k_recommendation_delay_milliseconds;
        downloader->request.reset();
        downloader->request.set_user_xuid(user_xuid);
        downloader->request.set_share_id(share_id);
        downloader->controller_index = controller_index;
        result = true;
    }
    return result;
}

void c_online_file_listing::reset(void)
{
    m_request.reset();
    m_listing = NULL;
}

void c_online_file_recommendations_fetch::set_user_xuid(unsigned __int64 user_xuid)
{
    m_user_xuid = user_xuid;
}

void c_online_file_recommendations_fetch::set_share_id(unsigned __int64 share_id)
{
    m_share_id = share_id;
}

bool c_file_browser_recommendation_data::submit_recommendation(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id)
{
    bool result = false;
    s_request_data::s_recommendation_uploader * uploader = &m_requests.uploader;
    if (!uploader->active && user_xuid && share_id)
    {
        uploader->active = true;
        uploader->request.reset();
        uploader->request.set_user_xuid(user_xuid);
        uploader->request.set_share_id(share_id);
        uploader->request.set_server_file_id(server_file_id);
        result = true;
    }
    return result;
}

void c_online_file_recommendation_submit::set_user_xuid(unsigned __int64 user_xuid)
{
    m_user_xuid = user_xuid;
}

void c_online_file_recommendation_submit::set_share_id(unsigned __int64 share_id)
{
    m_share_id = share_id;
}

void c_online_file_recommendation_submit::set_server_file_id(unsigned __int64 server_file_id)
{
    m_server_file_id = server_file_id;
}

void c_online_file_recommendation_submit::reset(void)
{
    m_request.reset();
}

e_file_browser_result c_file_browser_recommendation_data::get_recommendation_summary_listing_entry(unsigned __int64 user_xuid, unsigned __int64 share_id, s_online_file_summary_listing_entry const ** entry) const
{
    e_file_browser_result result = _file_browser_result_failed;
    *entry = NULL;

    {
        s_cached_data const * cache = &m_cache;
        if (cache->user_xuid == user_xuid && cache->share_id == share_id)
        {
            if (cache->valid)
            {
                *entry = &cache->summary;
                result = _file_browser_result_cached;
            }
            else
            {
                result = _file_browser_result_unavailable;
            }
        }
    }

    {
        s_request_data::s_recommendation_listing_downloader const * downloader = &m_requests.downloader;
        if (downloader->active && downloader->request.get_user_xuid() == user_xuid && downloader->request.get_share_id() == share_id)
            result = result == _file_browser_result_cached ? _file_browser_result_cached_refreshing : _file_browser_result_in_progress;
    }

    assert_tag_debug_untracked_jul_11_2011(137, (result==_file_browser_result_cached || result==_file_browser_result_cached_refreshing) == (*entry != NULL));
    return result;
}

unsigned __int64 c_online_file_recommendations_fetch::get_user_xuid(void) const
{
    return m_user_xuid;
}

unsigned __int64 c_online_file_recommendations_fetch::get_share_id(void) const
{
    return m_share_id;
}

e_file_browser_result c_file_browser_recommendation_data::get_recommendation_listing_entry(unsigned __int64 user_xuid, unsigned __int64 share_id, s_online_file_recommendations_listing const ** entry) const
{
    e_file_browser_result result = _file_browser_result_failed;
    *entry = NULL;

    {
        s_cached_data const * cache = &m_cache;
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
        s_request_data::s_recommendation_listing_downloader const * downloader = &m_requests.downloader;
        if (downloader->active && downloader->request.get_user_xuid() == user_xuid && downloader->request.get_share_id() == share_id)
            result = result == _file_browser_result_cached ? _file_browser_result_cached_refreshing : _file_browser_result_in_progress;
    }

    assert_tag_debug_untracked_jul_11_2011(186, (result==_file_browser_result_cached || result==_file_browser_result_cached_refreshing) == (*entry != NULL));
    return result;
}

void c_file_browser_recommendation_data::update(e_controller_index controller_index, c_cui_update_context * context, long elapsed_milliseconds)
{
    {
        s_request_data::s_recommendation_listing_downloader * downloader = &m_requests.downloader;
        downloader->delay_milliseconds = static_cast<short>(int_max(downloader->delay_milliseconds - elapsed_milliseconds, 0));
        if (downloader->active && downloader->delay_milliseconds <= 0)
        {
            if (!downloader->request.is_complete() && !downloader->request.is_busy())
            {
                bool started = downloader->request.start_download();
                if (!started)
                {
                    s_cached_data * cache = &m_cache;
                    memset(cache, 0, sizeof(*cache));
                    cache->valid = true;
                    cache->user_xuid = downloader->request.get_user_xuid();
                    cache->share_id = downloader->request.get_share_id();
                    downloader->active = false;
                }
            }

            downloader->request.update();
            if (downloader->request.is_complete())
            {
                s_cached_data * cache = &m_cache;
                cache->valid = false;
                cache->user_xuid = downloader->request.get_user_xuid();
                cache->share_id = downloader->request.get_share_id();
                if (downloader->request.succeeded())
                {
                    cache->listing.first_entry_index = 0;
                    cache->listing.entry_count = downloader->request.get_entry_count();
                    memset(&cache->summary, 0, sizeof(cache->summary));

                    if (VALID_CONTROLLER(downloader->controller_index))
                    {
                        c_player_marketplace * marketplace = c_player_marketplace::get(downloader->controller_index);
                        if (marketplace)
                            cache->summary.timestamp = marketplace->get_last_recommendation_timestamp();
                    }

                    {
                        s_online_file_metadata const * metadata;
                        for (long entry_index = 0; entry_index < cache->listing.entry_count; ++entry_index)
                        {
                            metadata = downloader->request.get_entry_metadata(entry_index);
                            cache->listing.entries[entry_index] = *metadata;
                            switch (metadata->general.type)
                            {
                            case _content_item_type_screenshot:
                                ++cache->summary.screenshot_count;
                                break;
                            case _content_item_type_film:
                            case _content_item_type_film_clip:
                                ++cache->summary.film_count;
                                break;
                            case _content_item_type_map_variant:
                                ++cache->summary.map_variant_count;
                                break;
                            case _content_item_type_game_variant:
                                ++cache->summary.game_variant_count;
                                break;
                            }
                        }
                    }
                    cache->valid = true;
                }
                downloader->active = false;
            }
        }
    }

    {
        s_request_data::s_recommendation_uploader * uploader = &m_requests.uploader;
        if (uploader->active)
        {
            if (!uploader->request.is_complete() && !uploader->request.is_busy())
            {
                uploader->request.start();
                cui_in_progress_reference_create(&m_in_progress, context, controller_index, _string_id_recommendation_title, _string_id_recommendation_message);
            }

            uploader->request.update();
            if (uploader->request.is_complete())
            {
                uploader->active = false;
                m_in_progress.destroy();

                long error_name;
                if (uploader->request.succeeded())
                {
                    error_name = _string_id_recommendation_succeeded;
                    controller_grant_achievement(controller_index, _achievement_recommend_file);
                    generate_event(_event_warning, "cui:recommendation_uploader: cannot delete, not online");
                }
                else
                {
                    error_name = _string_id_recommendation_failed;
                    generate_event(_event_warning, "cui:recommendation_uploader: cannot delete, not online");
                }
                user_interface_error_manager_get()->post_error(error_name, controller_index, false);
            }
        }
    }
}

bool c_online_file_recommendation_submit::succeeded(void) const
{
    return m_request.succeeded();
}

bool c_online_file_recommendation_submit::is_complete(void) const
{
    return m_request.is_complete();
}

bool c_online_file_recommendation_submit::is_busy(void) const
{
    return m_request.is_busy();
}

bool c_online_file_listing::succeeded(void) const
{
    return m_request.succeeded();
}

bool c_online_file_listing::is_complete(void) const
{
    return m_request.is_complete();
}

bool c_online_file_listing::is_busy(void) const
{
    return m_request.is_busy();
}

long c_online_file_listing::get_entry_count(void) const
{
    return m_listing ? m_listing->entry_count : 0;
}

s_online_file_metadata const * c_online_file_listing::get_entry_metadata(long entry_index) const
{
    assert_decomp(VALID_INDEX(entry_index, get_entry_count()), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/online/files/online_file_listing.h", 81);
    return &m_listing->entries[entry_index].metadata;
}
