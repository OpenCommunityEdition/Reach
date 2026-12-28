#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\file_browser_file_details_data.cpp"

/* ---------- headers */

#include "omaha\interface\components\file_browser_file_details_data.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\files\file_path.h"
#include "omaha\interface\components\file_browser_details_cache.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_string_verification.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\text\static_wchar_string.h"

#include <string.h>

/* ---------- constants */

static e_file_browser_result const _file_browser_result_cached = _file_browser_result_success;
static e_file_browser_result const _file_browser_result_cached_refreshing = _file_browser_result_success_cached;

enum
{
    k_details_request_delay_milliseconds = 100,
    _string_id_tag_upload_title = 0x200F8,
    _string_id_tag_upload_message = 0x200F9,
    _string_id_tag_upload_failed = 0x400C8,
    _string_id_tag_upload_succeeded = 0x400C9
};

/* ---------- public code */

c_file_browser_file_details_data::c_file_browser_file_details_data(void)
{
    memset(&m_cached_data, 0, sizeof(m_cached_data));
    m_request_data.details_downloader.active = false;
    m_request_data.tag_uploader.active = false;
    m_tag_verification.token = 0;
    m_tag_verification.count = 0;
    m_tag_verification.active = false;
}

c_file_browser_file_details_data::~c_file_browser_file_details_data(void)
{
    if (m_tag_verification.task.busy())
    {
        overlapped_task_block_until_finished(&m_tag_verification.task);
    }
}

void c_file_browser_file_details_data::clear_failures(void)
{
    if (!m_cached_data.file_details_data.valid)
    {
        memset(&m_cached_data.file_details_data, 0, sizeof(m_cached_data.file_details_data));
    }
}

bool c_file_browser_file_details_data::request_file_details_tag(
    unsigned __int64 user_xuid,
    unsigned __int64 share_id,
    unsigned __int64 server_file_id)
{
    bool result = false;
    s_request_data::s_online_file_details_downloader * downloader = &m_request_data.details_downloader;
    if (!downloader->active && user_xuid && server_file_id != NONE)
    {
        downloader->active = true;
        downloader->delay_milliseconds = k_details_request_delay_milliseconds;
        downloader->request.reset();
        downloader->request.set_user_xuid(user_xuid);
        downloader->request.set_share_id(share_id);
        downloader->request.set_server_file_id(server_file_id);
        result = true;
    }
    return result;
}

bool c_file_browser_file_details_data::submit_file_details_tag(
    unsigned __int64 user_xuid,
    unsigned __int64 share_id,
    unsigned __int64 server_file_id,
    char const * tag_string)
{
    bool result = false;
    s_request_data::s_tag_uploader * uploader = &m_request_data.tag_uploader;
    if (!uploader->active && user_xuid && server_file_id != NONE && tag_string)
    {
        s_online_file_tag tag;
        strncpy_s(tag.value, tag_string, _TRUNCATE);
        uploader->active = true;
        uploader->request.reset();
        uploader->request.set_user_xuid(user_xuid);
        uploader->request.set_share_id(share_id);
        uploader->request.set_server_file_id(server_file_id);
        uploader->request.set_tag(&tag);
        result = true;
    }
    else
    {
        if (uploader->active)
        {
            generate_event(_event_warning, "UI:submit_file_details_tag: uploader is already busy");
        }
        if (!user_xuid)
        {
            generate_event(_event_warning, "UI:submit_file_details_tag: missing owner id");
        }
        if (!share_id)
        {
            generate_event(_event_warning, "UI:submit_file_details_tag: missing share id");
        }
        if (!server_file_id)
        {
            generate_event(_event_warning, "UI:submit_file_details_tag: missing server file id");
        }
        if (!tag_string)
        {
            generate_event(_event_warning, "UI:submit_file_details_tag: missing text");
        }
    }
    return result;
}

e_file_browser_result c_file_browser_file_details_data::get_file_details_screenshot(
    unsigned __int64 user_xuid,
    unsigned __int64 share_id,
    unsigned __int64 server_file_id,
    long * screenshot_size,
    unsigned char const ** screenshot_data) const
{
    e_file_browser_result result = _file_browser_result_failed;
    *screenshot_size = 0;
    if (screenshot_data)
    {
        *screenshot_data = NULL;
    }

    {
        s_file_details_data const * data = &m_cached_data.file_details_data;
        if (data->server_file_id == server_file_id)
        {
            if (data->valid)
            {
                *screenshot_size = data->screenshot_size;
                if (screenshot_data)
                {
                    *screenshot_data = data->screenshot_data;
                }
                result = _file_browser_result_cached;
            }
            else
            {
                result = _file_browser_result_unavailable;
            }
        }
    }

    {
        s_request_data::s_online_file_details_downloader const * downloader = &m_request_data.details_downloader;
        if (downloader->active && downloader->request.get_server_file_id() == server_file_id)
        {
            result = result == _file_browser_result_cached ? _file_browser_result_cached_refreshing : _file_browser_result_in_progress;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(184, (result==_file_browser_result_cached || result==_file_browser_result_cached_refreshing) == (*screenshot_data != NULL));
    return result;
}

e_file_browser_result c_file_browser_file_details_data::get_file_details_tag_count(
    unsigned __int64 user_xuid,
    unsigned __int64 share_id,
    unsigned __int64 server_file_id,
    long * tag_count) const
{
    e_file_browser_result result = _file_browser_result_failed;
    assert_tag_debug_untracked_jul_11_2011(197, tag_count);
    *tag_count = 0;

    {
        s_file_details_data const * data = &m_cached_data.file_details_data;
        if (data->server_file_id == server_file_id)
        {
            if (data->valid)
            {
                if (m_tag_verification.token == m_cached_data.tag_verification_token && !m_tag_verification.active)
                {
                    *tag_count = data->tag_count;
                    result = _file_browser_result_cached;
                }
                else
                {
                    result = _file_browser_result_in_progress;
                }
            }
            else
            {
                result = _file_browser_result_unavailable;
            }
        }
    }

    {
        s_request_data::s_online_file_details_downloader const * downloader = &m_request_data.details_downloader;
        if (downloader->active && downloader->request.get_server_file_id() == server_file_id)
        {
            result = result == _file_browser_result_cached ? _file_browser_result_cached_refreshing : _file_browser_result_in_progress;
        }
    }

    return result;
}

e_file_browser_result c_file_browser_file_details_data::get_file_details_tag(
    unsigned __int64 user_xuid,
    unsigned __int64 share_id,
    unsigned __int64 server_file_id,
    long tag_index,
    s_online_file_tag * tag_struct) const
{
    e_file_browser_result result = _file_browser_result_failed;
    assert_tag_debug_untracked_jul_11_2011(254, tag_struct);

    {
        s_file_details_data const * data = &m_cached_data.file_details_data;
        if (data->server_file_id == server_file_id && tag_index >= 0 && tag_index < data->tag_count)
        {
            if (data->valid)
            {
                if (m_tag_verification.token == m_cached_data.tag_verification_token && !m_tag_verification.active)
                {
                    *tag_struct = data->tags[tag_index];
                    result = _file_browser_result_cached;
                }
                else
                {
                    result = _file_browser_result_in_progress;
                }
            }
            else
            {
                result = _file_browser_result_unavailable;
            }
        }
    }

    {
        s_request_data::s_online_file_details_downloader const * downloader = &m_request_data.details_downloader;
        if (downloader->active && downloader->request.get_server_file_id() == server_file_id)
        {
            result = result == _file_browser_result_cached ? _file_browser_result_cached_refreshing : _file_browser_result_in_progress;
        }
    }

    return result;
}

bool c_file_browser_file_details_data::is_file_details_tag_uploader_busy(void) const
{
    return m_request_data.tag_uploader.active;
}

void c_file_browser_file_details_data::update(
    e_controller_index controller_index,
    c_cui_update_context * context,
    c_file_browser_details_cache * details_cache,
    long elapsed_milliseconds)
{
    {
        s_request_data::s_online_file_details_downloader * downloader = &m_request_data.details_downloader;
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
                s_file_details_data * data = &m_cached_data.file_details_data;
                data->tag_count = 0;
                data->valid = false;
                data->user_xuid = downloader->request.get_user_xuid();
                data->share_id = downloader->request.get_share_id();
                data->server_file_id = downloader->request.get_server_file_id();

                ++m_cached_data.tag_verification_token;
                generate_event(
                    _event_message,
                    "ui:file_browser_file_details: file details download complete; new tag verification request token: %d",
                    m_cached_data.tag_verification_token);

                if (downloader->request.succeeded())
                {
                    m_tag_verification.count = downloader->request.get_tag_count();
                    if (m_tag_verification.count > NUMBEROF(m_tag_verification.tags))
                    {
                        generate_event(
                            _event_error,
                            "file_browser_file_details_data:file_details: got %d tags but we can only store %d",
                            m_tag_verification.count,
                            NUMBEROF(m_tag_verification.tags));
                        m_tag_verification.count = NUMBEROF(m_tag_verification.tags);
                    }

                    for (long tag_index = 0; tag_index < m_tag_verification.count; ++tag_index)
                    {
                        downloader->request.get_tag(tag_index, &m_tag_verification.tags[tag_index]);
                    }

                    data->screenshot_size = downloader->request.get_screenshot_size();
                    unsigned char const * screenshot = downloader->request.get_screenshot();
                    if (VALID_INDEX(data->screenshot_size, NUMBEROF(data->screenshot_data)) && screenshot)
                    {
                        if (data->screenshot_size > 0)
                        {
                            memcpy(data->screenshot_data, screenshot, data->screenshot_size);
                        }
                    }
                    else
                    {
                        if (!VALID_INDEX(data->screenshot_size, sizeof(data->screenshot_size)))
                        {
                            generate_event(
                                _event_error,
                                "file_browser_file_details_data:file_details: can't store screenshot of size %d",
                                data->screenshot_size);
                        }
                        if (!screenshot && data->screenshot_size != 0)
                        {
                            generate_event(
                                _event_error,
                                "file_browser_file_details_data:file_details: screenshot size reported as %d but no data available",
                                data->screenshot_size);
                        }
                        data->screenshot_size = 0;
                    }

                    data->valid = true;
                }

                downloader->active = false;
            }
        }
    }

    {
        s_request_data::s_tag_uploader * uploader = &m_request_data.tag_uploader;
        if (uploader->active)
        {
            if (!uploader->request.is_complete() && !uploader->request.is_busy())
            {
                uploader->request.start();
                cui_in_progress_reference_create(&m_in_progress, context, controller_index, _string_id_tag_upload_title, _string_id_tag_upload_message);
            }

            uploader->request.update();
            if (uploader->request.is_complete())
            {
                uploader->active = false;
                m_in_progress.destroy();

                long toast_name;
                if (uploader->request.succeeded())
                {
                    toast_name = _string_id_tag_upload_succeeded;
                    generate_event(_event_warning, "cui:tag_uploader: cannot delete, not online");
                }
                else
                {
                    toast_name = _string_id_tag_upload_failed;
                    generate_event(_event_warning, "cui:tag_uploader: cannot delete, not online");
                }

                user_interface_error_manager_get()->post_error(toast_name, controller_index, false);

                {
                    s_file_details_data * data = &m_cached_data.file_details_data;
                    if (data->server_file_id == uploader->request.get_server_file_id())
                    {
                        data->server_file_id = 0;
                    }
                }
                {
                    s_request_data::s_online_file_details_downloader * downloader = &m_request_data.details_downloader;
                    if (downloader->active && downloader->request.get_server_file_id() == uploader->request.get_server_file_id())
                    {
                        downloader->request.reset();
                        downloader->active = false;
                    }
                }

                details_cache->dirty_tag(
                    uploader->request.get_user_xuid(),
                    uploader->request.get_share_id(),
                    uploader->request.get_server_file_id());
            }
        }
    }

    if (!m_tag_verification.task.busy())
    {
        assert_tag_debug_untracked_jul_11_2011(490, m_tag_verification.count <= s_tag_verification::verify_strings_task::k_max_string_count);
        if (m_tag_verification.active)
        {
            if (m_tag_verification.token == m_cached_data.tag_verification_token)
            {
                assert_tag_debug_untracked_jul_11_2011(497, !m_cached_data.file_details_data.tag_count);
                for (long tag_index = 0; tag_index < m_tag_verification.task.get_string_count(); ++tag_index)
                {
                    if (m_tag_verification.task.string_passed_verification(tag_index) ||
                        user_interface_verify_string(m_tag_verification.task.get_string(tag_index)))
                    {
                        generate_event(
                            _event_message,
                            "ui:file_browser_file_details: verified tag %d (\"%s\")",
                            tag_index,
                            m_tag_verification.tags[tag_index].value);
                        m_cached_data.file_details_data.tags[m_cached_data.file_details_data.tag_count] = m_tag_verification.tags[tag_index];
                        ++m_cached_data.file_details_data.tag_count;
                    }
                    else
                    {
                        generate_event(
                            _event_warning,
                            "ui:file_browser_file_details: tag %d (\"%s\") failed verification",
                            tag_index,
                            m_tag_verification.tags[tag_index].value);
                    }
                }
            }
            else
            {
                generate_event(
                    _event_warning,
                    "ui:file_browser_file_details: string verification task completed but task token %d does not match request token %d",
                    m_tag_verification.token,
                    m_cached_data.tag_verification_token);
            }

            m_tag_verification.active = false;
        }
        else if (m_tag_verification.token < m_cached_data.tag_verification_token)
        {
            m_tag_verification.token = m_cached_data.tag_verification_token;
            generate_event(
                _event_message,
                "ui:file_browser_file_details: starting tag verification request for token %d",
                m_cached_data.tag_verification_token);

            if (m_tag_verification.count)
            {
                c_static_wchar_string<k_online_file_tag_length> tag_strings[c_online_file_details::k_max_tag_count];
                wchar_t const * tag_string_pointers[c_online_file_details::k_max_tag_count];
                for (long tag_index = 0; tag_index < m_tag_verification.count; ++tag_index)
                {
                    ascii_string_to_wchar_string(
                        m_tag_verification.tags[tag_index].value,
                        tag_strings[tag_index].get_buffer(),
                        k_online_file_tag_length,
                        NULL);
                    tag_string_pointers[tag_index] = tag_strings[tag_index].get_string();
                    generate_event(
                        _event_message,
                        "ui:file_browser_file_details: verifying tag %d: \"%s\"",
                        tag_index,
                        m_tag_verification.tags[tag_index].value);
                }

                m_tag_verification.task.reset();
                m_tag_verification.task.initialize(get_current_language(), tag_string_pointers, m_tag_verification.count);
                overlapped_task_start_internal(&m_tag_verification.task, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 553);
                m_tag_verification.active = true;
            }
            else
            {
                generate_event(_event_message, "ui:file_browser_file_details: no tags to verify");
            }
        }
    }
}
