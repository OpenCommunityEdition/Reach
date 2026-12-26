/* ---------- headers */

#include "omaha\interface\components\file_browser_details_cache.h"

#include <limits.h>
#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\components\file_browser_file_details_data.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\file_browser_details_cache.cpp"

static e_file_browser_result const _file_browser_result_cached = _file_browser_result_success;
static e_file_browser_result const _file_browser_result_cached_refreshing = _file_browser_result_success_cached;

/* ---------- prototypes */

inline long int_min(int a, long b)
{
    return int_min<long>(a, b);
}

/* ---------- public code */

c_file_browser_details_cache::c_file_browser_details_cache(void)
{
    memset(m_tags, 0, sizeof(m_tags));
    memset(m_screenshots, 0, sizeof(m_screenshots));
    memset(m_queued_requests, 0, sizeof(m_queued_requests));
}

e_file_browser_result c_file_browser_details_cache::get_screenshot(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id, long * size, unsigned char ** data)
{
    e_file_browser_result result = _file_browser_result_failed;
    s_screenshot * screenshot = NULL;
    screenshot = get_screenshot(user_xuid, share_id, server_file_id);
    if (screenshot)
    {
        screenshot->request.requested = true;
        if (screenshot->size > 0)
        {
            *size = screenshot->size;
            *data = screenshot->data;
            result = _file_browser_result_cached;
        }
        else
        {
            result = _file_browser_result_unavailable;
        }
    }
    else
    {
        update_queued_request(user_xuid, share_id, server_file_id);
        result = _file_browser_result_in_progress;
    }
    return result;
}

e_file_browser_result c_file_browser_details_cache::get_tag_count(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id, long * count)
{
    e_file_browser_result result = _file_browser_result_failed;
    s_tag * tag = NULL;
    tag = get_tag(user_xuid, share_id, server_file_id);
    *count = 0;
    if (tag)
    {
        tag->request.requested = true;
        if (tag->available)
        {
            *count = tag->count;
            result = _file_browser_result_cached;
        }
        else
        {
            result = _file_browser_result_unavailable;
        }
    }
    else
    {
        update_queued_request(user_xuid, share_id, server_file_id);
        result = _file_browser_result_in_progress;
    }
    return result;
}

e_file_browser_result c_file_browser_details_cache::get_tag(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id, long index, s_online_file_tag const ** out_tag)
{
    e_file_browser_result result = _file_browser_result_failed;
    s_tag * tag = NULL;
    tag = get_tag(user_xuid, share_id, server_file_id);
    if (tag && (!tag->available || (index >= 0 && index < tag->count)))
    {
        tag->request.requested = true;
        if (tag->available)
        {
            *out_tag = &tag->tags[index];
            result = _file_browser_result_cached;
        }
        else
        {
            result = _file_browser_result_unavailable;
        }
    }
    else
    {
        update_queued_request(user_xuid, share_id, server_file_id);
        result = _file_browser_result_in_progress;
    }
    return result;
}

void c_file_browser_details_cache::update(c_file_browser_file_details_data * file_details, long elapsed_milliseconds)
{
    for (long i = 0; i < _countof(m_screenshots); ++i)
    {
        if (m_screenshots[i].request.valid)
        {
            if (!m_screenshots[i].request.requested)
                m_screenshots[i].request.age = static_cast<unsigned short>(int_min(SHRT_MAX, m_screenshots[i].request.age + elapsed_milliseconds));
            m_screenshots[i].request.requested = false;
        }
    }

    for (long i = 0; i < _countof(m_tags); ++i)
    {
        if (m_tags[i].request.valid)
        {
            if (!m_tags[i].request.requested)
                m_tags[i].request.age = static_cast<unsigned short>(int_min(SHRT_MAX, m_tags[i].request.age + elapsed_milliseconds));
            if (m_tags[i].dirty)
                update_queued_request(m_tags[i].request.user_xuid, m_tags[i].request.share_id, m_tags[i].request.server_file_id);
            m_tags[i].request.requested = false;
        }
    }

    s_queued_request * request = NULL;
    for (long i = 0; i < _countof(m_queued_requests); ++i)
    {
        if (m_queued_requests[i].valid)
        {
            if (m_queued_requests[i].in_progress)
            {
                request = &m_queued_requests[i];
            }
            else if (m_queued_requests[i].requested)
            {
                m_queued_requests[i].age = static_cast<unsigned short>(int_min(SHRT_MAX, m_queued_requests[i].age + elapsed_milliseconds));
                if (!request && m_queued_requests[i].age >= k_request_start_time)
                    request = &m_queued_requests[i];
            }
            else
            {
                m_queued_requests[i].valid = false;
            }
            m_queued_requests[i].requested = false;
        }
    }

    if (request)
    {
        long tag_count;
        e_file_browser_result result = _file_browser_result_failed;
        result = file_details->get_file_details_tag_count(request->user_xuid, request->share_id, request->server_file_id, &tag_count);
        switch (result)
        {
        case _file_browser_result_failed:
            file_details->request_file_details_tag(request->user_xuid, request->share_id, request->server_file_id);
            request->in_progress = true;
            break;

        case _file_browser_result_cached:
        case _file_browser_result_cached_refreshing:
        case _file_browser_result_unavailable:
            add_screenshot(request, file_details);
            add_tag(request, file_details);
            request->valid = false;
            break;
        }
    }
}

/* ---------- private code */

c_file_browser_details_cache::s_screenshot * c_file_browser_details_cache::get_screenshot(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id)
{
    s_screenshot * screenshot = NULL;
    for (long i = 0; i < _countof(m_screenshots); ++i)
    {
        if (m_screenshots[i].request.valid && m_screenshots[i].request.server_file_id == server_file_id)
        {
            screenshot = &m_screenshots[i];
            break;
        }
    }
    return screenshot;
}

c_file_browser_details_cache::s_tag * c_file_browser_details_cache::get_tag(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id)
{
    s_tag * tag = NULL;
    for (long i = 0; i < _countof(m_tags); ++i)
    {
        if (m_tags[i].request.valid && m_tags[i].request.server_file_id == server_file_id)
        {
            tag = &m_tags[i];
            break;
        }
    }
    return tag;
}

void c_file_browser_details_cache::dirty_tag(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id)
{
    s_tag * tag = NULL;
    tag = get_tag(user_xuid, share_id, server_file_id);
    if (tag)
        tag->dirty = true;
}

c_file_browser_details_cache::s_queued_request * c_file_browser_details_cache::get_queued_request(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id)
{
    s_queued_request * queued_request = NULL;
    for (long i = 0; i < _countof(m_queued_requests); ++i)
    {
        if (m_queued_requests[i].valid && m_queued_requests[i].server_file_id == server_file_id)
        {
            queued_request = &m_queued_requests[i];
            break;
        }
    }
    return queued_request;
}

void c_file_browser_details_cache::update_queued_request(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id)
{
    s_queued_request * request = get_queued_request(user_xuid, share_id, server_file_id);
    if (request)
        request->requested = true;
    else
        make_queued_request(user_xuid, share_id, server_file_id);
}

void c_file_browser_details_cache::make_queued_request(unsigned __int64 user_xuid, unsigned __int64 share_id, unsigned __int64 server_file_id)
{
    s_queued_request * request = NULL;
    for (long i = 0; i < _countof(m_queued_requests); ++i)
    {
        if (!m_queued_requests[i].valid)
        {
            request = &m_queued_requests[i];
            break;
        }
    }
    if (request)
    {
        memset(request, 0, sizeof(*request));
        request->user_xuid = user_xuid;
        request->share_id = share_id;
        request->server_file_id = server_file_id;
        request->age = 0;
        request->valid = true;
        request->requested = true;
        request->in_progress = false;
    }
}

void c_file_browser_details_cache::add_screenshot(s_queued_request * request, c_file_browser_file_details_data * file_details)
{
    s_screenshot * screenshot = NULL;
    unsigned short oldest_age = 0;
    for (long i = 0; i < _countof(m_screenshots); ++i)
    {
        if (m_screenshots[i].request.valid)
        {
            if (m_screenshots[i].request.age > oldest_age)
            {
                oldest_age = m_screenshots[i].request.age;
                screenshot = &m_screenshots[i];
            }
        }
        else
        {
            screenshot = &m_screenshots[i];
            break;
        }
    }

    if (screenshot)
    {
        long size;
        unsigned char const * data;
        e_file_browser_result result = _file_browser_result_failed;
        result = file_details->get_file_details_screenshot(request->user_xuid, request->share_id, request->server_file_id, &size, &data);
        screenshot->request = *request;
        screenshot->request.valid = true;
        switch (result)
        {
        case _file_browser_result_cached:
        case _file_browser_result_cached_refreshing:
            screenshot->size = size;
            if (size > 0)
                memcpy(screenshot->data, data, sizeof(screenshot->data));
            break;

        case _file_browser_result_unavailable:
            screenshot->size = 0;
            break;

        default:
            assert_tag_debug_untracked_jul_11_2011(456, false);
            screenshot->size = 0;
            break;
        }
    }
}

void c_file_browser_details_cache::add_tag(s_queued_request * request, c_file_browser_file_details_data * file_details)
{
    s_tag * tag = NULL;
    unsigned short oldest_age = 0;
    tag = get_tag(request->user_xuid, request->share_id, request->server_file_id);
    if (!tag)
    {
        for (long i = 0; i < _countof(m_tags); ++i)
        {
            if (m_tags[i].request.valid)
            {
                if (m_tags[i].request.age > oldest_age)
                {
                    oldest_age = m_tags[i].request.age;
                    tag = &m_tags[i];
                }
            }
            else
            {
                tag = &m_tags[i];
                break;
            }
        }
    }

    if (tag)
    {
        long tag_count;
        e_file_browser_result result = _file_browser_result_failed;
        result = file_details->get_file_details_tag_count(request->user_xuid, request->share_id, request->server_file_id, &tag_count);
        tag->dirty = false;
        tag->request = *request;
        tag->request.valid = true;
        switch (result)
        {
        case _file_browser_result_cached:
        case _file_browser_result_cached_refreshing:
            tag->available = true;
            tag->count = 0;
            s_online_file_tag file_tag;
            for (long i = 0; i < tag_count && i < _countof(tag->tags); ++i)
            {
                result = file_details->get_file_details_tag(request->user_xuid, request->share_id, request->server_file_id, i, &file_tag);
                assert_tag_debug_untracked_jul_11_2011(537, result==_file_browser_result_cached || result==_file_browser_result_cached_refreshing);
                tag->tags[i] = file_tag;
                ++tag->count;
            }
            break;

        case _file_browser_result_unavailable:
            tag->available = false;
            break;

        default:
            assert_tag_debug_untracked_jul_11_2011(551, false);
            tag->available = false;
            break;
        }
    }
}
