/* ---------- headers */

#include "omaha\networking\transport\transport_security.h"
#include "core\corelib\config\version.h"

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

#include "omaha\networking\online\files\online_file_transfer_tasks.h"
#include "omaha\networking\online\files\online_file_transfer_tasks_private.h"
#include "baselib\synchronized_value_windows.h"
#include "omaha\networking\tools\network_blf_compress.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\shell\shell_xenon.h"
#include "omaha\cseries\cseries_windows_debug.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\files\\online_file_transfer_tasks.cpp"

/* ---------- public code */

char const * c_online_file_transfer_async_base::get_error_string(e_error error)
{
    static char const * k_error_strings[] =
    {
        "failed to get file size",
        "failed to create parent directories",
        "failed to create file",
        "failed to set file position",
        "failed to open file",
        "file does not exist",
        "failed to start request",
        "failed to parse response",
        "request failed",
        "failed to start HTTP client",
        "failed to acquire LSP",
        "HTTP client failed to do work",
    };

    return error >= 0 && error < k_error_count ? k_error_strings[error] : "";
}

c_online_file_transfer_async_base::c_online_file_transfer_async_base(void) :
    m_error(_error_none)
{
}

void c_online_file_transfer_async_base::set_error(e_error error)
{
    m_error = error;
}

bool is_paused(c_synchronized_int32 * pause)
{
    return pause && pause->peek();
}

bool c_online_file_transfer_download_with_client_async::submit(c_online_file_transfer_download_with_client_async * other, s_online_file_transfer_download_parameters const & parameters, s_file_reference * file, c_synchronized_int32 * cancel, c_synchronized_int32 * pause, c_async_task<e_async_pending_bool> * out_task)
{
    assert_tag_debug_untracked_jul_11_2011(98, other);
    assert_tag_debug_untracked_jul_11_2011(99, out_task);

    if (cancel)
        cancel->set(0);
    if (pause)
        pause->set(0);

    return async_function_submit(async_function_make(other, parameters, file, cancel, pause), 2, 5, out_task);
}

char const * c_online_file_transfer_download_with_client_async::get_state_string(e_state state)
{
    static char const * k_state_strings[] = { "open file", "stage", "transfer", "close file", "close file" };
    return state >= 0 && state < k_state_count ? k_state_strings[state] : "";
}

c_online_file_transfer_download_with_client_async::c_online_file_transfer_download_with_client_async(void * buffer, unsigned int buffer_size, c_http_client * http_client) :
    m_buffer(static_cast<unsigned char *>(buffer)),
    m_buffer_size(buffer_size),
    m_http_client(http_client),
    m_state(_state_none),
    m_next_state(_state_open_file),
    m_error_state(_state_none),
    m_start_position(0),
    m_progress(0.0f),
    m_last_flush_time(system_milliseconds()),
    m_size(0),
    m_full_size(0)
{
    assert_tag_debug_untracked_jul_11_2011(135, m_buffer);
    assert_tag_debug_untracked_jul_11_2011(136, m_buffer_size);
    assert_tag_debug_untracked_jul_11_2011(137, m_http_client);
}

c_online_file_transfer_download_with_client_async::c_online_file_transfer_download_with_client_async(c_online_file_transfer_download_with_client_async const & other) :
    m_buffer(other.m_buffer),
    m_buffer_size(other.m_buffer_size),
    m_http_client(other.m_http_client),
    m_state(_state_none),
    m_next_state(_state_open_file),
    m_error_state(_state_none),
    m_start_position(0),
    m_progress(0.0f),
    m_last_flush_time(system_milliseconds()),
    m_size(0),
    m_full_size(0)
{
}

e_async_pending_bool c_online_file_transfer_download_with_client_async::operator()(s_online_file_transfer_download_parameters const & parameters, s_file_reference * file, c_synchronized_int32 * cancel, c_synchronized_int32 * pause)
{
    e_async_pending_bool result = _async_pending_bool_pending;
    if (is_paused(pause))
    {
        switch (m_state)
        {
        case _state_open_file:
            result = _async_pending_bool_true;
            break;
        case _state_stage:
        case _state_transfer:
            switch_state(_state_close_file_success);
            break;
        }
    }
    else if (is_canceled(cancel))
    {
        switch (m_state)
        {
        case _state_open_file:
            result = _async_pending_bool_false;
            break;
        case _state_stage:
        case _state_transfer:
            switch_state(_state_close_file_failed);
            break;
        }
    }

    if (m_next_state != m_state)
    {
        exit_state(m_state);
        enter_state(m_next_state);
        m_state = m_next_state;
    }

    if (result == _async_pending_bool_pending)
    {
        switch (m_state)
        {
        case _state_open_file:
            result = open_file(file);
            break;
        case _state_stage:
            stage(parameters);
            break;
        case _state_transfer:
            transfer(parameters);
            break;
        case _state_close_file_failed:
        case _state_close_file_success:
            result = close_file(file);
            break;
        }
    }
    return result;
}

void c_online_file_transfer_download_with_client_async::switch_state(e_state state)
{
    m_next_state = state;
}

void c_online_file_transfer_download_with_client_async::set_error(e_error error)
{
    m_error_state = m_state;
    c_online_file_transfer_async_base::set_error(error);
}

void c_online_file_transfer_download_with_client_async::exit_state(e_state state)
{
    switch (state)
    {
    case _state_stage:
        m_stage.get()->~s_stage_state();
        break;
    case _state_transfer:
        m_transfer.get()->~s_transfer_state();
        break;
    }
}

void c_online_file_transfer_download_with_client_async::enter_state(e_state state)
{
    switch (state)
    {
    case _state_stage:
        new (m_stage.get()) s_stage_state(m_buffer, m_buffer_size);
        break;
    case _state_transfer:
        new (m_transfer.get()) s_transfer_state(m_http_client);
        break;
    }
}

e_async_pending_bool c_online_file_transfer_download_with_client_async::close_file(s_file_reference * file)
{
    file_close(file);
    if (m_state == _state_close_file_failed)
        file_delete(file);
    return static_cast<e_async_pending_bool>(m_state == _state_close_file_success);
}

void c_online_file_transfer_download_with_client_async::flush_utility_drive(bool force)
{
    unsigned long now = system_milliseconds();
    if (force || now - m_last_flush_time >= 10000)
    {
        shell_flush_utility_drive();
        m_last_flush_time = now;
    }
}

bool c_online_file_transfer_download_with_queue_async::submit(c_online_file_transfer_download_with_queue_async * other, s_online_file_transfer_download_parameters const & parameters, s_file_reference * file, c_synchronized_int32 * cancel, c_synchronized_int32 * pause, c_async_task<e_async_pending_bool> * out_task)
{
    assert_tag_debug_untracked_jul_11_2011(533, other);
    assert_tag_debug_untracked_jul_11_2011(534, out_task);

    if (cancel)
        cancel->set(0);
    if (pause)
        pause->set(0);

    return async_function_submit(async_function_make(other, parameters, file, cancel, pause), 6, 5, out_task);
}

char const * c_online_file_transfer_download_with_queue_async::get_state_string(e_state state)
{
    static char const * k_state_strings[] = { "open file", "stage", "transfer", "close file", "close file" };
    return state >= 0 && state < k_state_count ? k_state_strings[state] : "";
}

c_online_file_transfer_download_with_queue_async::c_online_file_transfer_download_with_queue_async(void * buffer, unsigned int buffer_size) :
    m_buffer(static_cast<unsigned char *>(buffer)),
    m_buffer_size(buffer_size),
    m_state(_state_none),
    m_next_state(_state_open_file),
    m_error_state(_state_none),
    m_progress(0.0f),
    m_last_flush_time(system_milliseconds()),
    m_size(0),
    m_full_size(0)
{
    assert_tag_debug_untracked_jul_11_2011(567, m_buffer);
    assert_tag_debug_untracked_jul_11_2011(568, m_buffer_size);
}

c_online_file_transfer_download_with_queue_async::c_online_file_transfer_download_with_queue_async(c_online_file_transfer_download_with_queue_async const & other) :
    m_buffer(other.m_buffer),
    m_buffer_size(other.m_buffer_size),
    m_state(_state_none),
    m_next_state(_state_open_file),
    m_error_state(_state_none),
    m_progress(0.0f),
    m_last_flush_time(system_milliseconds()),
    m_size(0),
    m_full_size(0)
{
}

e_async_pending_bool c_online_file_transfer_download_with_queue_async::operator()(s_online_file_transfer_download_parameters const & parameters, s_file_reference * file, c_synchronized_int32 * cancel, c_synchronized_int32 * pause)
{
    e_async_pending_bool result = _async_pending_bool_pending;
    if (is_paused(pause))
    {
        switch (m_state)
        {
        case _state_open_file:
            result = _async_pending_bool_true;
            break;
        case _state_stage:
        case _state_transfer:
            switch_state(_state_close_file_success);
            break;
        }
    }
    else if (is_canceled(cancel))
    {
        switch (m_state)
        {
        case _state_open_file:
            result = _async_pending_bool_false;
            break;
        case _state_stage:
        case _state_transfer:
            switch_state(_state_close_file_failed);
            break;
        }
    }

    if (m_next_state != m_state)
    {
        exit_state(m_state);
        enter_state(m_next_state);
        m_state = m_next_state;
    }

    if (result == _async_pending_bool_pending)
    {
        switch (m_state)
        {
        case _state_open_file:
            result = open_file(file);
            break;
        case _state_stage:
            stage(parameters);
            break;
        case _state_transfer:
            transfer(parameters);
            break;
        case _state_close_file_failed:
        case _state_close_file_success:
            result = close_file(file);
            break;
        }
    }
    return result;
}

void c_online_file_transfer_download_with_queue_async::switch_state(e_state state)
{
    m_next_state = state;
}

void c_online_file_transfer_download_with_queue_async::set_error(e_error error)
{
    m_error_state = m_state;
    c_online_file_transfer_async_base::set_error(error);
}

void c_online_file_transfer_download_with_queue_async::exit_state(e_state state)
{
    switch (state)
    {
    case _state_stage:
        m_stage.get()->~s_stage_state();
        break;
    case _state_transfer:
        m_transfer.get()->~s_transfer_state();
        break;
    }
}

void c_online_file_transfer_download_with_queue_async::enter_state(e_state state)
{
    switch (state)
    {
    case _state_stage:
        new (m_stage.get()) s_stage_state(m_buffer, m_buffer_size);
        break;
    case _state_transfer:
        new (m_transfer.get()) s_transfer_state();
        break;
    }
}

e_async_pending_bool c_online_file_transfer_download_with_queue_async::close_file(s_file_reference * file)
{
    file_close(file);
    if (m_state == _state_close_file_failed)
        file_delete(file);
    return static_cast<e_async_pending_bool>(m_state == _state_close_file_success);
}

void c_online_file_transfer_download_with_queue_async::flush_utility_drive(bool force)
{
    unsigned long now = system_milliseconds();
    if (force || now - m_last_flush_time >= 10000)
    {
        shell_flush_utility_drive();
        m_last_flush_time = now;
    }
}

bool c_online_file_transfer_upload_async::submit(c_online_file_transfer_upload_async * other, s_online_file_transfer_upload_parameters const & parameters, s_file_reference * file, c_synchronized_int32 * cancel, c_synchronized_int32 * pause, c_async_task<e_async_pending_bool> * out_task)
{
    assert_tag_debug_untracked_jul_11_2011(883, other);
    assert_tag_debug_untracked_jul_11_2011(884, out_task);

    if (cancel)
        cancel->set(0);
    if (pause)
        pause->set(0);

    return async_function_submit(async_function_make(other, parameters, file, cancel, pause), 2, 5, out_task);
}

char const * c_online_file_transfer_upload_async::get_state_string(e_state state)
{
    static char const * k_state_strings[] = { "open file", "start", "resume", "transfer", "close file", "close file" };
    return state >= 0 && state < k_state_count ? k_state_strings[state] : "";
}

c_online_file_transfer_upload_async::c_online_file_transfer_upload_async(void * buffer, unsigned int buffer_size, c_http_client * http_client) :
    m_buffer(static_cast<unsigned char *>(buffer)),
    m_buffer_size(buffer_size),
    m_http_client(http_client),
    m_state(_state_none),
    m_next_state(_state_open_file),
    m_error_state(_state_none),
    m_file_size(0),
    m_server_file_id(0),
    m_start_position(0),
    m_progress(0.0f),
    m_http_response_code(0)
{
    assert_tag_debug_untracked_jul_11_2011(920, m_buffer);
    assert_tag_debug_untracked_jul_11_2011(921, m_buffer_size);
    assert_tag_debug_untracked_jul_11_2011(922, m_http_client);
}

c_online_file_transfer_upload_async::c_online_file_transfer_upload_async(c_online_file_transfer_upload_async const & other) :
    m_buffer(other.m_buffer),
    m_buffer_size(other.m_buffer_size),
    m_http_client(other.m_http_client),
    m_state(_state_none),
    m_next_state(_state_open_file),
    m_error_state(_state_none),
    m_file_size(0),
    m_server_file_id(0),
    m_start_position(0),
    m_progress(0.0f),
    m_http_response_code(0)
{
}

e_async_pending_bool c_online_file_transfer_upload_async::operator()(s_online_file_transfer_upload_parameters const & parameters, s_file_reference * file, c_synchronized_int32 * cancel, c_synchronized_int32 * pause)
{
    e_async_pending_bool result = _async_pending_bool_pending;
    if (is_paused(pause))
    {
        switch (m_state)
        {
        case _state_open_file:
            result = _async_pending_bool_true;
            break;
        case _state_start:
        case _state_resume:
        case _state_transfer:
            switch_state(_state_close_file_success);
            break;
        }
    }
    else if (is_canceled(cancel))
    {
        switch (m_state)
        {
        case _state_open_file:
            result = _async_pending_bool_false;
            break;
        case _state_start:
        case _state_resume:
        case _state_transfer:
            switch_state(_state_close_file_failed);
            break;
        }
    }

    if (m_next_state != m_state)
    {
        exit_state(m_state);
        enter_state(m_next_state);
        m_state = m_next_state;
    }

    if (result == _async_pending_bool_pending)
    {
        switch (m_state)
        {
        case _state_open_file:
            result = open_file(parameters, file);
            break;
        case _state_start:
            start(parameters);
            break;
        case _state_resume:
            resume(parameters);
            break;
        case _state_transfer:
            transfer(parameters, file);
            break;
        case _state_close_file_failed:
        case _state_close_file_success:
            result = close_file(file);
            break;
        }
    }
    return result;
}

void c_online_file_transfer_upload_async::switch_state(e_state state)
{
    m_next_state = state;
}

void c_online_file_transfer_upload_async::set_error(e_error error)
{
    m_error_state = m_state;
    c_online_file_transfer_async_base::set_error(error);
}

void c_online_file_transfer_upload_async::exit_state(e_state state)
{
    switch (state)
    {
    case _state_start:
        m_start.get()->~s_start_state();
        break;
    case _state_resume:
        m_resume.get()->~s_resume_state();
        break;
    case _state_transfer:
        m_transfer.get()->~s_transfer_state();
        break;
    }
}

void c_online_file_transfer_upload_async::enter_state(e_state state)
{
    switch (state)
    {
    case _state_start:
        new (m_start.get()) s_start_state(m_buffer, m_buffer_size);
        break;
    case _state_resume:
        new (m_resume.get()) s_resume_state(m_buffer, m_buffer_size);
        break;
    case _state_transfer:
        new (m_transfer.get()) s_transfer_state(m_http_client);
        break;
    }
}

e_async_pending_bool c_online_file_transfer_upload_async::close_file(s_file_reference * file)
{
    file_close(file);
    if (m_state == _state_close_file_failed)
    {
        // Preserve the original upload source so the transfer can be retried.
    }
    return m_state == _state_close_file_success ? _async_pending_bool_true : _async_pending_bool_false;
}

e_async_pending_bool c_online_file_transfer_download_with_client_async::open_file(s_file_reference * file)
{
    bool success = false;
    if (file_exists(file))
    {
        if (file_get_size(file, &m_start_position))
        {
            m_start_position &= ~4095UL;
            success = true;
        }
        else
        {
            set_error(_error_file_size);
            file_delete(file);
        }
    }
    else if (!file_create_parent_directories_if_not_present(file))
        set_error(_error_create_directories);
    else if (!file_create(file))
        set_error(_error_create_file);
    else
        success = true;

    if (success)
    {
        unsigned long error_code = 0;
        if (file_open(file, 3, &error_code))
        {
            m_writer.initialize(file);
            if (m_start_position && !m_writer.set_position(m_start_position))
            {
                set_error(_error_set_position);
                file_close(file);
                success = false;
            }
            if (success)
                switch_state(_state_stage);
        }
        else
        {
            set_error(_error_open_file);
            success = false;
        }
        if (!success)
            file_delete(file);
    }
    return success ? _async_pending_bool_pending : _async_pending_bool_false;
}

e_async_pending_bool c_online_file_transfer_download_with_queue_async::open_file(s_file_reference * file)
{
    bool success = false;
    if (file_exists(file))
    {
        success = true;
    }
    else if (!file_create_parent_directories_if_not_present(file))
        set_error(_error_create_directories);
    else if (!file_create(file))
        set_error(_error_create_file);
    else
        success = true;

    if (success)
    {
        unsigned long error_code = 0;
        if (file_open(file, 3, &error_code))
        {
            m_writer.initialize(file);
            switch_state(_state_stage);
        }
        else
        {
            set_error(_error_open_file);
            success = false;
        }
        if (!success)
            file_delete(file);
    }
    return success ? _async_pending_bool_pending : _async_pending_bool_false;
}

e_async_pending_bool c_online_file_transfer_upload_async::open_file(s_online_file_transfer_upload_parameters const & parameters, s_file_reference * file)
{
    bool success = false;
    if (file_exists(file))
    {
        unsigned long error_code = 0;
        if (!file_get_size(file, &m_file_size))
            set_error(_error_file_size);
        else if (!file_open(file, 1, &error_code))
            set_error(_error_open_file);
        else
        {
            switch (parameters.target)
            {
            case s_online_file_transfer_upload_parameters::_target_share:
                m_server_file_id = parameters.server_file_id;
                switch_state(m_server_file_id ? _state_resume : _state_start);
                break;
            case s_online_file_transfer_upload_parameters::_target_recent_screenshots:
            case s_online_file_transfer_upload_parameters::_target_user_image:
                switch_state(_state_transfer);
                break;
            default:
                halt_tag_debug_untracked_jul_11_2011(1077, "unreachable");
                break;
            }
            success = true;
        }

        if (!success)
            file_delete(file);
    }
    else
        set_error(_error_file_not_found);
    return success ? _async_pending_bool_pending : _async_pending_bool_false;
}

void c_online_file_transfer_download_with_client_async::stage(s_online_file_transfer_download_parameters const & parameters)
{
    s_stage_state * state = m_stage.get();
    if (!state->request.is_busy())
    {
        c_downloader_url url;
        online_url_make_shared_files_stage_for_download(&url, parameters.user_xuid, parameters.share_id, parameters.server_file_id, m_start_position, parameters.from_auto_queue ? 1 : 0, 0);
        c_network_http_request_description description(url.get_string(), _http_request_type_get);
        if (!state->request.start(&description, _online_lsp_service_type_mass_storage))
        {
            set_error(_error_start_request);
            switch_state(_state_close_file_failed);
        }
    }
    else
    {
        long bytes_received = 0;
        e_network_http_request_queue_failure_reason failure_reason = _network_http_request_queue_failure_reason_unknown;
        e_network_http_request_result status = state->request.get_status(&bytes_received, &failure_reason, NULL);
        if (status == _network_http_request_result_succeeded)
        {
            c_http_game_api_parser parser(state->request.get_response_buffer(), state->request.get_response_buffer_size());
            parser.read_dword("Size: ", &m_size);
            parser.read_dword("FullSize: ", &m_full_size);
            parser.read_string("InitialUrl: ", m_url.get_buffer(), sizeof(m_url.get_buffer()));
            if (m_size && m_full_size)
            {
                if (m_start_position)
                    online_url_make_shared_files_resume_download(&m_url);
                switch_state(_state_transfer);
            }
            else
            {
                set_error(_error_parse_response);
                switch_state(_state_close_file_failed);
            }
        }
        else if (status == _network_http_request_result_failed)
        {
            set_error(_error_request_failed);
            switch_state(_state_close_file_failed);
        }
    }
}

void c_online_file_transfer_download_with_queue_async::stage(s_online_file_transfer_download_parameters const & parameters)
{
    s_stage_state * state = m_stage.get();
    if (!state->request.is_busy())
    {
        c_downloader_url url;
        online_url_make_shared_files_stage_for_download(&url, parameters.user_xuid, parameters.share_id, parameters.server_file_id, 0, parameters.from_auto_queue ? 1 : 0, 0);
        c_network_http_request_description description(url.get_string(), _http_request_type_get);
        if (!state->request.start(&description, _online_lsp_service_type_mass_storage))
        {
            set_error(_error_start_request);
            switch_state(_state_close_file_failed);
        }
    }
    else
    {
        long bytes_received = 0;
        e_network_http_request_queue_failure_reason failure_reason = _network_http_request_queue_failure_reason_unknown;
        e_network_http_request_result status = state->request.get_status(&bytes_received, &failure_reason, NULL);
        if (status == _network_http_request_result_succeeded)
        {
            c_http_game_api_parser parser(state->request.get_response_buffer(), state->request.get_response_buffer_size());
            parser.read_dword("Size: ", &m_size);
            parser.read_dword("FullSize: ", &m_full_size);
            parser.read_string("InitialUrl: ", m_url.get_buffer(), sizeof(m_url.get_buffer()));
            if (m_size && m_full_size)
            {
                switch_state(_state_transfer);
            }
            else
            {
                set_error(_error_parse_response);
                switch_state(_state_close_file_failed);
            }
        }
        else if (status == _network_http_request_result_failed)
        {
            set_error(_error_request_failed);
            switch_state(_state_close_file_failed);
        }
    }
}

void c_online_file_transfer_upload_async::start(s_online_file_transfer_upload_parameters const & parameters)
{
    s_start_state * state = m_start.get();
    if (!state->request.is_busy())
    {
        c_url_string url;
        online_url_make_shared_files_new_upload(&url, parameters.user_xuid, parameters.share_id, parameters.unique_id, parameters.content_type, parameters.file_size, m_file_size);
        c_network_http_request_description description(url.get_string(), _http_request_type_get);
        memset(m_buffer, 0, m_buffer_size);
        if (!state->request.start(&description, _online_lsp_service_type_mass_storage_uploads))
        {
            set_error(_error_start_request);
            switch_state(_state_close_file_failed);
        }
    }
    else
    {
        long bytes_received = 0;
        e_network_http_request_queue_failure_reason failure_reason = _network_http_request_queue_failure_reason_unknown;
        e_network_http_request_result status = state->request.get_status(&bytes_received, &failure_reason, &m_http_response_code);
        if (status == _network_http_request_result_succeeded)
        {
            char * end = NULL;
            m_server_file_id = _strtoi64(state->request.get_response_buffer(), &end, 16);
            if (end - state->request.get_response_buffer() <= bytes_received && m_server_file_id)
            {
                switch_state(_state_transfer);
            }
            else
            {
                set_error(_error_parse_response);
                switch_state(_state_close_file_failed);
            }
        }
        else if (status == _network_http_request_result_failed)
        {
            set_error(_error_request_failed);
            switch_state(_state_close_file_failed);
        }
    }
}

void c_online_file_transfer_upload_async::resume(s_online_file_transfer_upload_parameters const & parameters)
{
    s_resume_state * state = m_resume.get();
    if (!state->request.is_busy())
    {
        c_url_string url;
        online_url_make_shared_files_get_upload_progress(&url, parameters.user_xuid, parameters.share_id, parameters.server_file_id);
        c_network_http_request_description description(url.get_string(), _http_request_type_get);
        memset(m_buffer, 0, m_buffer_size);
        if (!state->request.start(&description, _online_lsp_service_type_mass_storage_uploads))
        {
            set_error(_error_start_request);
            switch_state(_state_close_file_failed);
        }
    }
    else
    {
        long bytes_received = 0;
        e_network_http_request_queue_failure_reason failure_reason = _network_http_request_queue_failure_reason_unknown;
        e_network_http_request_result status = state->request.get_status(&bytes_received, &failure_reason, &m_http_response_code);
        if (status == _network_http_request_result_succeeded)
        {
            char * end = NULL;
            m_start_position = strtoul(state->request.get_response_buffer(), &end, 10);
            if (end - state->request.get_response_buffer() <= bytes_received)
            {
                switch_state(_state_transfer);
            }
            else
            {
                set_error(_error_parse_response);
                switch_state(_state_close_file_failed);
            }
        }
        else if (status == _network_http_request_result_failed)
        {
            set_error(_error_request_failed);
            switch_state(_state_close_file_failed);
        }
    }
}

void c_online_file_transfer_download_with_client_async::transfer(s_online_file_transfer_download_parameters const & parameters)
{
    s_transfer_state * state = m_transfer.get();
    c_online_lsp_connection_handle & connection = state->connection;
    c_http_get_stream & stream = state->stream;
    c_http_client * http_client = state->http_client;
    if (!connection)
    {
        long ip_address = 0;
        unsigned short port = 0;
        e_online_lsp_server_acquire_result result = connection.acquire(_online_lsp_service_type_mass_storage, &ip_address, &port, "shared file download");
        if (result == _online_lsp_server_acquire_result_success)
        {
            c_static_string<33> server_id_string;
            c_static_string<33> machine_id_string;
            c_static_string<17> user_xuid_string;
            c_static_string<17> share_id_string;
            _i64toa_s(parameters.server_file_id, server_id_string.get_buffer(), sizeof(server_id_string), 16);
            unsigned __int64 machine_id;
            transport_secure_address_get_local_secure_machine_id(&machine_id);
            _i64toa_s(machine_id, machine_id_string.get_buffer(), sizeof(machine_id_string), 16);
            user_xuid_string.print("%016I64x", parameters.user_xuid);
            share_id_string.print("%016I64x", parameters.share_id);

            stream.clear_headers();
            stream.add_header("machineId", machine_id_string.get_string());
            stream.add_header("serverId", server_id_string.get_string());
            stream.add_header("userID", user_xuid_string.get_string());
            stream.add_header("shareID", share_id_string.get_string());
            if (m_start_position)
            {
                c_static_string<48> start_position;
                start_position.print("%d", m_start_position);
                stream.add_header("startPosition", start_position.get_string());
            }

            if (!http_client->start(&stream, ip_address, port, m_url.get_string(), true))
            {
                set_error(_error_start_client);
                switch_state(_state_close_file_failed);
            }
        }
        else if (result == _online_lsp_server_acquire_result_failure)
        {
            set_error(_error_acquire_server);
            switch_state(_state_close_file_failed);
        }
    }
    else
    {
        bool complete = false;
        long bytes_received = m_buffer_size;
        long http_response_code = 0;
        c_http_client::e_failure_reason failure_reason;
        if (http_client->do_work(&complete, reinterpret_cast<char *>(m_buffer), &bytes_received, &http_response_code, &failure_reason))
        {
            bool success = true;
            if (bytes_received)
            {
                if (m_writer.write(reinterpret_cast<char const *>(m_buffer), bytes_received))
                {
                    if (complete)
                        m_writer.flush();
                    flush_utility_drive(complete);
                    m_progress = int_pin(float(m_writer.get_position()) / float(m_size), 0.0f, 1.0f);
                }
                else
                {
                    switch_state(_state_close_file_failed);
                    success = false;
                }
            }

            if (success && http_client->is_connected())
                connection.connected();
            if (success && complete)
            {
                m_progress = 1.0f;
                connection.disconnect(true);
                switch_state(_state_close_file_success);
            }
        }
        else
        {
            set_error(_error_client_failed);
            switch_state(_state_close_file_failed);
        }
    }
}

void c_online_file_transfer_download_with_queue_async::transfer(s_online_file_transfer_download_parameters const & parameters)
{
    s_transfer_state * transfer_state = m_transfer.get();
    c_network_http_request_handle<_network_http_request_queue_type_optional> & request_handle = transfer_state->request;
    if (!request_handle)
    {
        c_network_http_request_description description(m_url.get_string(), _http_request_type_get);
        request_handle = request_handle.get_queue()->start_request(_online_lsp_service_type_mass_storage, &description);
        if (!request_handle)
        {
            set_error(_error_start_request);
            switch_state(_state_close_file_failed);
        }
    }
    else
    {
        long bytes_received = 0;
        e_network_http_request_queue_failure_reason failure_reason = _network_http_request_queue_failure_reason_unknown;
        e_network_http_request_result status = request_handle.read_bytes(m_buffer, m_buffer_size, &bytes_received, &failure_reason, NULL);
        if (status == _network_http_request_result_succeeded || status == _network_http_request_result_pending)
        {
            bool complete = status == _network_http_request_result_succeeded;
            bool success = true;
            if (bytes_received)
            {
                if (m_writer.write(reinterpret_cast<char const *>(m_buffer), bytes_received))
                {
                    if (complete)
                        m_writer.flush();
                    flush_utility_drive(complete);
                    m_progress = int_pin(float(m_writer.get_position()) / float(m_size), 0.0f, 1.0f);
                }
                else
                {
                    switch_state(_state_close_file_failed);
                    success = false;
                }
            }

            if (success && complete)
            {
                m_progress = 1.0f;
                switch_state(_state_close_file_success);
            }
        }
        else
        {
            set_error(_error_request_failed);
            switch_state(_state_close_file_failed);
        }
    }
}

void c_online_file_transfer_upload_async::transfer(s_online_file_transfer_upload_parameters const & parameters, s_file_reference * file)
{
    s_transfer_state * state = m_transfer.get();
    c_online_lsp_connection_handle & connection = state->connection;
    c_http_post_stream & stream = state->stream;
    c_http_client * http_client = state->http_client;
    if (!connection)
    {
        long ip_address = 0;
        unsigned short port = 0;
        e_online_lsp_server_acquire_result result = connection.acquire(_online_lsp_service_type_mass_storage_uploads, &ip_address, &port, "shared file upload");
        if (result == _online_lsp_server_acquire_result_success)
        {
            s_static_string<256> filename;
            s_static_string<256> post_file_name;
            c_static_string<256> content_type;
            c_http_post_source post_source;
            file_reference_get_name(file, 4, filename.get_buffer(), sizeof(filename));
            post_file_name.print("%s.blf", filename.get_string());
            content_type.print("application/x-%s-sharedfile", version_get_project_name());
            post_source.set_source_as_file(file);
            post_source.set_filename(post_file_name.get_string());
            post_source.set_content_type(content_type.get_string());
            post_source.set_start_position(m_start_position);
            stream.set_source(&post_source);

            c_static_string<33> server_id_string;
            c_static_string<33> machine_id_string;
            c_static_string<17> user_xuid_string;
            c_static_string<17> share_id_string;
            _i64toa_s(m_server_file_id, server_id_string.get_buffer(), sizeof(server_id_string), 16);
            unsigned __int64 machine_id;
            transport_secure_address_get_local_secure_machine_id(&machine_id);
            _i64toa_s(machine_id, machine_id_string.get_buffer(), sizeof(machine_id_string), 16);
            user_xuid_string.print("%016I64x", parameters.user_xuid);
            share_id_string.print("%016I64x", parameters.share_id);

            stream.clear_headers();
            stream.add_header("machineId", machine_id_string.get_string());
            stream.add_header("userID", user_xuid_string.get_string());
            if (parameters.target == s_online_file_transfer_upload_parameters::_target_share)
            {
                stream.add_header("shareID", share_id_string.get_string());
                stream.add_header("serverId", server_id_string.get_string());
            }
            if (m_start_position)
            {
                c_static_string<48> start_position;
                start_position.print("%d", m_start_position);
                stream.add_header("startPosition", start_position.get_string());
            }

            c_url_string url;
            if (parameters.target == s_online_file_transfer_upload_parameters::_target_share)
                online_url_make_shared_files_upload(&url);
            else if (parameters.target == s_online_file_transfer_upload_parameters::_target_recent_screenshots)
            {
                c_downloader_url screenshot_url;
                online_url_make_upload_saved_screenshot(&screenshot_url);
                url = *screenshot_url.get_url();
            }
            else if (parameters.target == s_online_file_transfer_upload_parameters::_target_user_image)
                online_url_make_user_update_image(&url);
            else
                halt_tag_debug_untracked_jul_11_2011(1303, "unreachable");

            if (!http_client->start(&stream, ip_address, port, url.get_string(), true))
            {
                set_error(_error_start_client);
                switch_state(_state_close_file_failed);
            }
        }
        else if (result == _online_lsp_server_acquire_result_failure)
        {
            set_error(_error_acquire_server);
            switch_state(_state_close_file_failed);
        }
    }
    else
    {
        bool complete = false;
        c_http_client::e_failure_reason failure_reason;
        if (http_client->do_work(&complete, NULL, NULL, &m_http_response_code, &failure_reason))
        {
            m_progress = int_pin(float(file_get_position(file)) / float(m_file_size), 0.0f, 1.0f);
            if (http_client->is_connected())
                connection.connected();
            if (complete)
            {
                m_progress = 1.0f;
                connection.disconnect(true);
                switch_state(_state_close_file_success);
            }
        }
        else
        {
            set_error(_error_client_failed);
            switch_state(_state_close_file_failed);
        }
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
