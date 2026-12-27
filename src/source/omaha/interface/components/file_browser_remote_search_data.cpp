#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\file_browser_remote_search_data.cpp"

/* ---------- headers */

#include "omaha\interface\components\file_browser_remote_search_data.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\files\file_path.h"
#include "omaha\cseries\cseries.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

static e_file_browser_result const _file_browser_result_cached = _file_browser_result_success;
static e_file_browser_result const _file_browser_result_cached_refreshing = _file_browser_result_success_cached;

enum
{
    k_remote_search_delay_milliseconds = 100
};

/* ---------- public code */

c_file_browser_remote_search_data::c_file_browser_remote_search_data(void)
{
    memset(&m_summary_cache, 0, sizeof(m_summary_cache) + sizeof(m_listing_cache));
    m_request_data.search_summary_listing_downloader.active = false;
    m_request_data.search_listing_downloader.active = false;
    m_request_data.megalo_categories_downloader.active = false;
    m_request_data.megalo_categories_downloader.completed = false;
    m_request_data.megalo_categories_downloader.succeeded = false;
}

c_online_file_search_summary::c_online_file_search_summary(void) :
    c_online_file_summary_listing(m_response_buffer, k_response_buffer_size),
    m_user_xuid(0),
    m_query()
{
}

c_online_file_search_listing::c_online_file_search_listing(void) :
    c_online_file_listing(m_response_buffer, k_response_buffer_size),
    m_user_xuid(0),
    m_query(),
    m_page_index(0)
{
}

void c_file_browser_remote_search_data::clear_failures(void)
{
    if (!m_listing_cache.valid)
        memset(&m_listing_cache, 0, sizeof(m_listing_cache));
    if (!m_summary_cache.valid)
        memset(&m_summary_cache, 0, sizeof(m_summary_cache));
}

bool c_file_browser_remote_search_data::request_search_summary_listing_entry(unsigned __int64 player_xuid, s_online_file_search_query const * query)
{
    bool result = false;
    s_request_data::s_search_summary_listing_downloader * downloader = &m_request_data.search_summary_listing_downloader;
    if (!downloader->active && player_xuid && query)
    {
        downloader->active = true;
        downloader->delay_milliseconds = k_remote_search_delay_milliseconds;
        downloader->downloader.reset();
        downloader->downloader.set_user_xuid(player_xuid);
        downloader->downloader.set_query(query);
        result = true;
    }
    return result;
}

void c_online_file_search_summary::set_user_xuid(unsigned __int64 user_xuid)
{
    m_user_xuid = user_xuid;
}

void c_online_file_search_summary::set_query(s_online_file_search_query const * query)
{
    assert_decomp(query, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/online/files/online_file_search_summary.h", 32);
    m_query = *query;
}

bool c_file_browser_remote_search_data::request_search_listing_entry(unsigned __int64 player_xuid, s_online_file_search_query const * query, long page_index, e_content_item_category category)
{
    bool result = false;
    s_request_data::s_search_listing_downloader * downloader = &m_request_data.search_listing_downloader;
    if (!downloader->active && player_xuid && query && page_index != NONE)
    {
        downloader->active = true;
        downloader->delay_milliseconds = k_remote_search_delay_milliseconds;
        downloader->downloader.reset();
        downloader->downloader.set_user_xuid(player_xuid);
        downloader->downloader.set_query(query);
        downloader->downloader.set_page_index(page_index);
        downloader->category = category;
        result = true;
    }
    return result;
}

void c_online_file_search_listing::set_user_xuid(unsigned __int64 user_xuid)
{
    m_user_xuid = user_xuid;
}

void c_online_file_search_listing::set_query(s_online_file_search_query const * query)
{
    assert_decomp(query, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/online/files/online_file_search_listing.h", 38);
    m_query = *query;
}

void c_online_file_search_listing::set_page_index(long page_index)
{
    m_page_index = page_index;
}

bool c_file_browser_remote_search_data::request_megalo_categories(void)
{
    m_request_data.megalo_categories_downloader.active = true;
    return true;
}

e_file_browser_result c_file_browser_remote_search_data::get_search_summary_listing_entry(unsigned __int64 player_xuid, s_online_file_search_query const * query, s_online_file_summary_listing_entry const ** entry) const
{
    e_file_browser_result result = _file_browser_result_failed;
    *entry = NULL;

    {
        s_cached_summary_data const * cache = &m_summary_cache;
        if (cache->player_xuid == player_xuid && cache->query == *query)
        {
            if (cache->valid)
            {
                *entry = &cache->entry;
                result = _file_browser_result_cached;
            }
            else if (cache->failed)
            {
                result = static_cast<e_file_browser_result>(5);
            }
            else
            {
                result = _file_browser_result_unavailable;
            }
        }
    }

    {
        s_request_data::s_search_summary_listing_downloader const * downloader = &m_request_data.search_summary_listing_downloader;
        if (downloader->active && downloader->downloader.get_user_xuid() == player_xuid && *downloader->downloader.get_query() == *query)
        {
            result = result == _file_browser_result_cached ? _file_browser_result_cached_refreshing : _file_browser_result_in_progress;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(161, (result==_file_browser_result_cached || result==_file_browser_result_cached_refreshing) == (*entry != NULL));
    return result;
}

unsigned __int64 c_online_file_search_summary::get_user_xuid(void) const
{
    return m_user_xuid;
}

s_online_file_search_query const * c_online_file_search_summary::get_query(void) const
{
    return &m_query;
}

e_file_browser_result c_file_browser_remote_search_data::get_search_listing_entry(unsigned __int64 player_xuid, s_online_file_search_query const * query, long page_index, e_content_item_category category, s_online_file_search_listing const ** entry) const
{
    e_file_browser_result result = _file_browser_result_failed;
    *entry = NULL;

    {
        s_cached_listing_data const * cache = &m_listing_cache;
        if (cache->player_xuid == player_xuid && cache->query == *query && cache->page_index == page_index && cache->category == category)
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
        s_request_data::s_search_listing_downloader const * downloader = &m_request_data.search_listing_downloader;
        if (downloader->active && downloader->downloader.get_user_xuid() == player_xuid && *downloader->downloader.get_query() == *query && downloader->downloader.get_page_index() == page_index && downloader->category == category)
        {
            result = result == _file_browser_result_cached ? _file_browser_result_cached_refreshing : _file_browser_result_in_progress;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(217, (result==_file_browser_result_cached || result==_file_browser_result_cached_refreshing) == (*entry != NULL));
    return result;
}

unsigned __int64 c_online_file_search_listing::get_user_xuid(void) const
{
    return m_user_xuid;
}

s_online_file_search_query const * c_online_file_search_listing::get_query(void) const
{
    return &m_query;
}

long c_online_file_search_listing::get_page_index(void) const
{
    return m_page_index;
}

e_file_browser_result c_file_browser_remote_search_data::get_megalo_categories_count(long * out_count) const
{
    e_file_browser_result result = _file_browser_result_failed;
    *out_count = 0;

    if (m_request_data.megalo_categories_downloader.completed)
    {
        if (m_request_data.megalo_categories_downloader.succeeded)
        {
            *out_count = m_request_data.megalo_categories_downloader.megalo_categories.get_count();
            result = _file_browser_result_cached;
        }
        else
        {
            result = _file_browser_result_unavailable;
        }
    }
    else if (m_request_data.megalo_categories_downloader.active)
    {
        result = _file_browser_result_in_progress;
    }

    return result;
}

unsigned int c_online_file_megalo_categories::get_count(void) const
{
    return m_categories ? m_categories->count : 0;
}

e_file_browser_result c_file_browser_remote_search_data::get_megalo_category_entry(long category_index, s_online_file_megalo_category const ** out_entry) const
{
    e_file_browser_result result = _file_browser_result_failed;
    *out_entry = NULL;

    if (m_request_data.megalo_categories_downloader.completed)
    {
        if (m_request_data.megalo_categories_downloader.succeeded)
        {
            assert_tag_debug_untracked_jul_11_2011(261, VALID_INDEX(category_index, m_request_data.megalo_categories_downloader.megalo_categories.get_count()));
            if (VALID_INDEX(category_index, m_request_data.megalo_categories_downloader.megalo_categories.get_count()))
            {
                *out_entry = m_request_data.megalo_categories_downloader.megalo_categories.get(category_index);
                result = _file_browser_result_cached;
            }
            else
            {
                result = _file_browser_result_unavailable;
            }
        }
        else
        {
            result = _file_browser_result_unavailable;
        }
    }
    else if (m_request_data.megalo_categories_downloader.active)
    {
        result = _file_browser_result_in_progress;
    }

    return result;
}

s_online_file_megalo_category const * c_online_file_megalo_categories::get(unsigned int index) const
{
    assert_decomp(VALID_INDEX(index, get_count()), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/online/files/online_file_megalo_categories.h", 51);
    return &m_categories->categories[index];
}

void c_file_browser_remote_search_data::update(e_controller_index controller_index, long elapsed_milliseconds)
{
    {
        s_request_data::s_search_summary_listing_downloader * downloader = &m_request_data.search_summary_listing_downloader;
        downloader->delay_milliseconds = static_cast<short>(int_max(downloader->delay_milliseconds - elapsed_milliseconds, 0));
        if (downloader->active && downloader->delay_milliseconds <= 0)
        {
            if (!downloader->downloader.is_complete() && !downloader->downloader.is_busy())
            {
                downloader->downloader.start_download();
            }

            downloader->downloader.update();
            if (downloader->downloader.is_complete())
            {
                s_cached_summary_data * cache = &m_summary_cache;
                cache->failed = false;
                cache->valid = false;
                cache->player_xuid = downloader->downloader.get_user_xuid();
                cache->query = *downloader->downloader.get_query();
                if (downloader->downloader.succeeded())
                {
                    s_online_file_summary_listing_entry const * entry = downloader->downloader.get_entry_count() > 0 ? downloader->downloader.get_entry(0) : NULL;
                    if (entry)
                    {
                        cache->entry = *entry;
                        cache->valid = true;
                    }
                    else
                    {
                        cache->failed = true;
                    }
                }
                downloader->active = false;
            }
        }
    }

    {
        s_request_data::s_search_listing_downloader * downloader = &m_request_data.search_listing_downloader;
        downloader->delay_milliseconds = static_cast<short>(int_max(downloader->delay_milliseconds - elapsed_milliseconds, 0));
        if (downloader->active && downloader->delay_milliseconds <= 0)
        {
            if (!downloader->downloader.is_complete() && !downloader->downloader.is_busy())
            {
                downloader->downloader.start_download();
            }

            downloader->downloader.update();
            if (downloader->downloader.is_complete())
            {
                s_cached_listing_data * cache = &m_listing_cache;
                cache->valid = false;
                cache->player_xuid = downloader->downloader.get_user_xuid();
                cache->query = *downloader->downloader.get_query();
                cache->page_index = downloader->downloader.get_page_index();
                cache->category = downloader->category;
                if (downloader->downloader.succeeded())
                {
                    cache->listing.first_entry_index = c_online_file_search_listing::k_max_entry_count * downloader->downloader.get_page_index();
                    cache->listing.entry_count = downloader->downloader.get_entry_count();
                    s_online_file_metadata const * metadata;
                    for (long entry_index = 0; entry_index < cache->listing.entry_count; ++entry_index)
                    {
                        metadata = downloader->downloader.get_entry_metadata(entry_index);
                        cache->listing.entries[entry_index] = *metadata;
                    }
                    cache->valid = true;
                }
                downloader->active = false;
            }
        }
    }

    {
        if (m_request_data.megalo_categories_downloader.active)
        {
            m_request_data.megalo_categories_downloader.megalo_categories.update();
            e_download_status status = m_request_data.megalo_categories_downloader.megalo_categories.get_download_status();
            switch (status)
            {
            case _http_download_status_succeeded:
            case _http_download_status_failed:
            case _http_download_status_failed_file_not_found:
                m_request_data.megalo_categories_downloader.active = false;
                m_request_data.megalo_categories_downloader.completed = true;
                m_request_data.megalo_categories_downloader.succeeded = (status == _http_download_status_succeeded);
                break;
            }
        }
    }
}

e_download_status c_online_file_megalo_categories::get_download_status(void)
{
    return m_downloader.get_download_status();
}
