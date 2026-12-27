#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\file_browser_predefined_search_data.cpp"

/* ---------- headers */

#include "omaha\interface\components\file_browser_predefined_search_data.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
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
    k_predefined_search_delay_milliseconds = 100
};

/* ---------- public code */

c_file_browser_predefined_search_data::c_file_browser_predefined_search_data(void) :
    m_request_data()
{
    memset(&m_cached_data, 0, sizeof(m_cached_data));
    m_request_data.predefined_search_summary_listing_downloader.active = false;
    m_request_data.predefined_search_listing_downloader.active = false;
    m_request_data.predefined_search_queries_downloader.attempted = false;
    m_request_data.predefined_search_queries_downloader.valid = false;
}

c_file_browser_predefined_search_data::s_request_data::s_request_data(void) :
    predefined_search_summary_listing_downloader(),
    predefined_search_listing_downloader(),
    predefined_search_queries_downloader()
{
}

c_file_browser_predefined_search_data::s_request_data::s_predefined_search_summary_listing_downloader::s_predefined_search_summary_listing_downloader(void) :
    predefined_search_summary()
{
}

c_online_file_predefined_search_summary::c_online_file_predefined_search_summary(void) :
    c_online_file_summary_listing(m_response_buffer, k_response_buffer_size),
    m_user_xuid(0),
    m_search_id(0)
{
}

c_online_file_summary_listing::c_online_file_summary_listing(char * response_buffer, long response_buffer_size) :
    m_request(response_buffer, response_buffer_size),
    m_listing(NULL)
{
}

c_file_browser_predefined_search_data::s_request_data::s_predefined_search_listing_downloader::s_predefined_search_listing_downloader(void) :
    predefined_search_listing()
{
}

c_online_file_predefined_search_listing::c_online_file_predefined_search_listing(void) :
    c_online_file_listing(m_response_buffer, k_response_buffer_size),
    m_user_xuid(0),
    m_search_id(0),
    m_content_item_category(k_content_item_category_none),
    m_page_index(0)
{
}

c_file_browser_predefined_search_data::s_request_data::s_predefined_search_queries_downloader::s_predefined_search_queries_downloader(void) :
    predefined_search_queries()
{
}

void c_file_browser_predefined_search_data::clear_failures(void)
{
    if (!m_cached_data.listing.valid)
    {
        memset(&m_cached_data.listing, 0, sizeof(m_cached_data.listing));
    }

    for (unsigned long summary_index = 0; summary_index < k_max_summary_cache_entries; ++summary_index)
    {
        if (m_cached_data.summaries[summary_index].attempted && !m_cached_data.summaries[summary_index].valid)
        {
            memset(&m_cached_data.summaries[summary_index], 0, sizeof(m_cached_data.summaries[summary_index]));
        }
    }
}

bool c_file_browser_predefined_search_data::request_predefined_search_summary_listing_entry(unsigned __int64 player_xuid, long predefined_search_id)
{
    bool result = false;
    s_request_data::s_predefined_search_summary_listing_downloader * downloader = &m_request_data.predefined_search_summary_listing_downloader;
    if (!downloader->active && player_xuid != 0 && predefined_search_id != NONE)
    {
        downloader->active = true;
        downloader->delay_milliseconds = k_predefined_search_delay_milliseconds;
        downloader->predefined_search_summary.reset();
        downloader->predefined_search_summary.set_user_xuid(player_xuid);
        downloader->predefined_search_summary.set_search_id(predefined_search_id);
        result = true;
    }
    return result;
}

void c_online_file_summary_listing::reset(void)
{
    m_request.reset();
    m_listing = NULL;
}

void c_online_file_predefined_search_summary::set_user_xuid(unsigned __int64 user_xuid)
{
    m_user_xuid = user_xuid;
}

void c_online_file_predefined_search_summary::set_search_id(long search_id)
{
    m_search_id = search_id;
}

bool c_file_browser_predefined_search_data::request_predefined_search_listing_entry(unsigned __int64 player_xuid, long predefined_search_id, long page_index, e_content_item_category content_item_category)
{
    bool result = false;
    s_request_data::s_predefined_search_listing_downloader * downloader = &m_request_data.predefined_search_listing_downloader;
    if (!downloader->active && player_xuid != 0 && predefined_search_id != NONE && page_index != NONE)
    {
        downloader->active = true;
        downloader->delay_milliseconds = k_predefined_search_delay_milliseconds;
        downloader->predefined_search_listing.reset();
        downloader->predefined_search_listing.set_user_xuid(player_xuid);
        downloader->predefined_search_listing.set_search_id(predefined_search_id);
        downloader->predefined_search_listing.set_page_index(page_index);
        downloader->predefined_search_listing.set_content_item_category(content_item_category);
        result = true;
    }
    return result;
}

void c_online_file_predefined_search_listing::set_user_xuid(unsigned __int64 user_xuid)
{
    m_user_xuid = user_xuid;
}

void c_online_file_predefined_search_listing::set_search_id(long search_id)
{
    m_search_id = search_id;
}

void c_online_file_predefined_search_listing::set_content_item_category(e_content_item_category content_item_category)
{
    m_content_item_category = content_item_category;
}

void c_online_file_predefined_search_listing::set_page_index(long page_index)
{
    m_page_index = page_index;
}

bool c_file_browser_predefined_search_data::request_predefined_search_queries(void)
{
    m_request_data.predefined_search_queries_downloader.active = true;
    return true;
}

e_file_browser_result c_file_browser_predefined_search_data::get_predefined_search_summary_listing_entry(unsigned __int64 player_xuid, long predefined_search_id, s_online_file_summary_listing_entry const ** entry) const
{
    e_file_browser_result result = _file_browser_result_failed;
    *entry = NULL;

    {
        for (unsigned long summary_index = 0; summary_index < k_max_summary_cache_entries; ++summary_index)
        {
            s_summary_cache_entry const * cache_entry = &m_cached_data.summaries[summary_index];
            if (cache_entry->attempted && cache_entry->user_xuid == player_xuid && cache_entry->search_id == predefined_search_id)
            {
                if (cache_entry->valid)
                {
                    *entry = &cache_entry->entry;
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
        s_request_data::s_predefined_search_summary_listing_downloader const * downloader = &m_request_data.predefined_search_summary_listing_downloader;
        if (downloader->active && downloader->predefined_search_summary.get_user_xuid() == player_xuid && downloader->predefined_search_summary.get_search_id() == predefined_search_id)
        {
            result = result == _file_browser_result_cached ? _file_browser_result_cached_refreshing : _file_browser_result_in_progress;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(162, (result==_file_browser_result_cached || result==_file_browser_result_cached_refreshing) == (*entry != NULL));
    return result;
}

unsigned __int64 c_online_file_predefined_search_summary::get_user_xuid(void) const
{
    return m_user_xuid;
}

long c_online_file_predefined_search_summary::get_search_id(void) const
{
    return m_search_id;
}

e_file_browser_result c_file_browser_predefined_search_data::get_predefined_search_listing_entry(unsigned __int64 player_xuid, long predefined_search_id, long page_index, e_content_item_category content_item_category, s_online_file_search_listing const ** entry) const
{
    e_file_browser_result result = _file_browser_result_failed;
    *entry = NULL;

    {
        s_listing_cache_entry const * cache_entry = &m_cached_data.listing;
        if (cache_entry->user_xuid == player_xuid && cache_entry->search_id == predefined_search_id && cache_entry->page_index == page_index && cache_entry->content_item_category == content_item_category)
        {
            if (cache_entry->valid)
            {
                *entry = &cache_entry->listing;
                result = _file_browser_result_cached;
            }
            else
            {
                result = _file_browser_result_unavailable;
            }
        }
    }

    {
        s_request_data::s_predefined_search_listing_downloader const * downloader = &m_request_data.predefined_search_listing_downloader;
        if (downloader->active && downloader->predefined_search_listing.get_user_xuid() == player_xuid && downloader->predefined_search_listing.get_search_id() == predefined_search_id && downloader->predefined_search_listing.get_page_index() == page_index && downloader->predefined_search_listing.get_content_item_category() == content_item_category)
        {
            result = result == _file_browser_result_cached ? _file_browser_result_cached_refreshing : _file_browser_result_in_progress;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(217, (result==_file_browser_result_cached || result==_file_browser_result_cached_refreshing) == (*entry != NULL));
    return result;
}

unsigned __int64 c_online_file_predefined_search_listing::get_user_xuid(void) const
{
    return m_user_xuid;
}

long c_online_file_predefined_search_listing::get_search_id(void) const
{
    return m_search_id;
}

e_content_item_category c_online_file_predefined_search_listing::get_content_item_category(void) const
{
    return m_content_item_category;
}

long c_online_file_predefined_search_listing::get_page_index(void) const
{
    return m_page_index;
}

e_file_browser_result c_file_browser_predefined_search_data::get_predefined_search_queries_count(long * out_count) const
{
    e_file_browser_result result = _file_browser_result_failed;
    *out_count = 0;

    if (m_request_data.predefined_search_queries_downloader.attempted)
    {
        if (m_request_data.predefined_search_queries_downloader.valid)
        {
            *out_count = m_request_data.predefined_search_queries_downloader.predefined_search_queries.get_count();
            result = _file_browser_result_cached;
        }
        else
        {
            result = _file_browser_result_unavailable;
        }
    }
    else if (m_request_data.predefined_search_queries_downloader.active)
    {
        result = _file_browser_result_in_progress;
    }
    return result;
}

unsigned int c_online_files_predefined_search_queries::get_count(void) const
{
    return m_queries ? m_queries->query_count : 0;
}

e_file_browser_result c_file_browser_predefined_search_data::get_predefined_search_queries_entry(long query_index, s_online_file_predefined_search_query const ** out_query) const
{
    e_file_browser_result result = _file_browser_result_failed;
    *out_query = NULL;

    if (m_request_data.predefined_search_queries_downloader.attempted)
    {
        if (m_request_data.predefined_search_queries_downloader.valid)
        {
            assert_tag_debug_untracked_jul_11_2011(261, VALID_INDEX(query_index, m_request_data.predefined_search_queries_downloader.predefined_search_queries.get_count()));
            if (VALID_INDEX(query_index, m_request_data.predefined_search_queries_downloader.predefined_search_queries.get_count()))
            {
                *out_query = m_request_data.predefined_search_queries_downloader.predefined_search_queries.get(query_index);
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
    else if (m_request_data.predefined_search_queries_downloader.active)
    {
        result = _file_browser_result_in_progress;
    }
    return result;
}

s_online_file_predefined_search_query const * c_online_files_predefined_search_queries::get(unsigned int index) const
{
    assert_decomp(VALID_INDEX(index, get_count()), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/online/files/online_file_predefined_search_queries.h", 52);
    return &m_queries->queries[index];
}

void c_file_browser_predefined_search_data::update(e_controller_index controller_index, long elapsed_milliseconds)
{
    {
        s_request_data::s_predefined_search_summary_listing_downloader * downloader = &m_request_data.predefined_search_summary_listing_downloader;
        downloader->delay_milliseconds = static_cast<short>(int_max(downloader->delay_milliseconds - elapsed_milliseconds, 0));
        if (downloader->active && downloader->delay_milliseconds <= 0)
        {
            if (!downloader->predefined_search_summary.is_complete() && !downloader->predefined_search_summary.is_busy())
            {
                downloader->predefined_search_summary.start_download();
            }

            downloader->predefined_search_summary.update();
            if (downloader->predefined_search_summary.is_complete())
            {
                s_summary_cache_entry * cache_entry = NULL;
                if (!m_request_data.predefined_search_queries_downloader.active)
                {
                    for (unsigned int query_index = 0; query_index < m_request_data.predefined_search_queries_downloader.predefined_search_queries.get_count(); ++query_index)
                    {
                        s_online_file_predefined_search_query const * query = m_request_data.predefined_search_queries_downloader.predefined_search_queries.get(query_index);
                        if (query && query->predefined_search_id == downloader->predefined_search_summary.get_search_id())
                        {
                            cache_entry = &m_cached_data.summaries[query_index];
                            break;
                        }
                    }
                }

                if (cache_entry)
                {
                    cache_entry->attempted = true;
                    cache_entry->valid = false;
                    cache_entry->user_xuid = downloader->predefined_search_summary.get_user_xuid();
                    cache_entry->search_id = downloader->predefined_search_summary.get_search_id();
                    if (downloader->predefined_search_summary.succeeded())
                    {
                        s_online_file_summary_listing_entry const * entry =
                            downloader->predefined_search_summary.get_entry_count() > 0 ? downloader->predefined_search_summary.get_entry(0) : NULL;
                        if (entry)
                        {
                            cache_entry->entry = *entry;
                            cache_entry->valid = true;
                        }
                    }
                }
                else
                {
                    generate_event(_event_error, "file_browser_predefined_search_data:predefined_search: summary for search id %d doesn't match any of our predefined searches?",
                        downloader->predefined_search_summary.get_search_id());
                }

                downloader->active = false;
            }
        }
    }

    {
        s_request_data::s_predefined_search_listing_downloader * downloader = &m_request_data.predefined_search_listing_downloader;
        downloader->delay_milliseconds = static_cast<short>(int_max(downloader->delay_milliseconds - elapsed_milliseconds, 0));
        if (downloader->active && downloader->delay_milliseconds <= 0)
        {
            if (!downloader->predefined_search_listing.is_complete() && !downloader->predefined_search_listing.is_busy())
            {
                downloader->predefined_search_listing.start_download();
            }

            downloader->predefined_search_listing.update();
            if (downloader->predefined_search_listing.is_complete())
            {
                s_listing_cache_entry * cache_entry = &m_cached_data.listing;
                cache_entry->valid = false;
                cache_entry->user_xuid = downloader->predefined_search_listing.get_user_xuid();
                cache_entry->search_id = downloader->predefined_search_listing.get_search_id();
                cache_entry->page_index = downloader->predefined_search_listing.get_page_index();
                cache_entry->content_item_category = downloader->predefined_search_listing.get_content_item_category();
                if (downloader->predefined_search_listing.succeeded())
                {
                    cache_entry->listing.first_entry_index = s_online_file_search_listing::k_max_entry_count * downloader->predefined_search_listing.get_page_index();
                    cache_entry->listing.entry_count = downloader->predefined_search_listing.get_entry_count();
                    {
                        s_online_file_metadata const * metadata;
                        for (long entry_index = 0; entry_index < cache_entry->listing.entry_count; ++entry_index)
                        {
                            metadata = downloader->predefined_search_listing.get_entry_metadata(entry_index);
                            cache_entry->listing.entries[entry_index] = *metadata;
                        }
                    }
                    cache_entry->valid = true;
                }
                downloader->active = false;
            }
        }
    }

    if (m_request_data.predefined_search_queries_downloader.active)
    {
        m_request_data.predefined_search_queries_downloader.predefined_search_queries.update();
        e_download_status status = m_request_data.predefined_search_queries_downloader.predefined_search_queries.get_download_status();
        switch (status)
        {
        case _http_download_status_succeeded:
        case _http_download_status_failed:
        case _http_download_status_failed_file_not_found:
            m_request_data.predefined_search_queries_downloader.active = false;
            m_request_data.predefined_search_queries_downloader.attempted = true;
            m_request_data.predefined_search_queries_downloader.valid = (status == _http_download_status_succeeded);
            break;
        }
    }
}

e_download_status c_online_files_predefined_search_queries::get_download_status(void)
{
    return m_downloader.get_download_status();
}

bool c_online_file_summary_listing::succeeded(void) const
{
    return m_request.succeeded();
}

bool c_online_file_summary_listing::is_complete(void) const
{
    return m_request.is_complete();
}

bool c_online_file_summary_listing::is_busy(void) const
{
    return m_request.is_busy();
}

long c_online_file_summary_listing::get_entry_count(void) const
{
    return m_listing ? m_listing->entry_count : 0;
}

s_online_file_summary_listing_entry const * c_online_file_summary_listing::get_entry(long entry_index) const
{
    assert_decomp(VALID_INDEX(entry_index, get_entry_count()), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/online/files/online_file_summary_listing.h", 71);
    return reinterpret_cast<s_online_file_summary_listing_entry const *>(m_listing + 1) + entry_index;
}
