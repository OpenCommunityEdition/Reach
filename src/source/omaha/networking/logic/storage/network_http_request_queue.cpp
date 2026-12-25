#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\storage\\network_http_request_queue.cpp"

/* ---------- headers */

#include <string.h>

#include "baselib\system_time_xenon.h"
#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\networking\logic\storage\network_http_request_queue.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\online_lsp.h"
#include "omaha\networking\online\online_url.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"
#include "root\headers.h"

/* ---------- constants */

#define generate_event_direct(level, ...) \
    do { \
        static volatile long x_event_category_index = -1; \
        s_event_properties properties = { (level), 0, x_event_category_index }; \
        if (event_query(&properties)) \
        { \
            long event_id = event_process(&properties, __VA_ARGS__); \
            if (properties.category_index == -1) \
            { \
                event_store_category(event_id, &x_event_category_index); \
            } \
        } \
    } while (0)

char const * k_http_request_queue_failure_reason_descriptions[k_network_http_request_queue_failure_reason_count] =
{
    "unknown",
    "cancelled",
    "file_not_found",
    "bad_request",
    "internal_server_error",
    "unknown_response_code",
    "unknown_during_running_request",
    "failed_to_connect",
    "failed_to_send_data",
    "failed_to_receive_data",
    "failed_to_acquire_server",
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

unsigned long g_last_http_acquire_server_time;
static bool g_network_storage_run_locally;
c_static_string<256> g_storage_url_subdirectory("");
c_network_http_request_queue g_network_http_request_queue[k_network_http_request_queue_type_count] =
{
    c_network_http_request_queue(_network_http_request_queue_type_required),
    c_network_http_request_queue(_network_http_request_queue_type_presence),
    c_network_http_request_queue(_network_http_request_queue_type_optional),
};

/* ---------- public code */

void network_http_request_queue_initialize(void)
{
    if (version_is_tracked_build())
    {
        g_storage_url_subdirectory.print("tracked%c%05u", '/', version_get_build_number());
    }
    else
    {
        g_storage_url_subdirectory.print("untracked%c%s%c%s", '/', k_username_string, '/', "main");
    }
    g_last_http_acquire_server_time = 0;
}

void network_http_request_queue_dispose(void)
{
}

void network_http_request_queue_update(void)
{
    for (long queue_index = 0; queue_index < k_network_http_request_queue_type_count; queue_index++)
    {
        c_network_http_request_queue::update();
    }
}

void network_http_request_queue_describe(e_network_http_request_queue_type queue_type, c_static_string<256> * out_description)
{
    g_network_http_request_queue[queue_type].describe(out_description);
}

void network_storage_set_storage_subdirectory(char const * url)
{
    g_storage_url_subdirectory.set(url);
}

void network_storage_set_storage_user(char const * user)
{
    g_storage_url_subdirectory.print("untracked%c%s%c%s", '/', user, '/', "main");
}

void network_storage_run_locally(bool run_locally)
{
    generate_event(_event_warning, "networking:storage: storage running locally %s", run_locally ? "YES" : "NO");
    g_network_storage_run_locally = run_locally;
}

c_network_http_request_description::c_network_http_request_description(void) :
    m_request_type(_http_request_type_get),
    m_has_file_hash(false)
{
}

c_network_http_request_description::c_network_http_request_description(char const * relative_url, e_http_request_type request_type) :
    m_url(relative_url),
    m_request_type(request_type),
    m_has_file_hash(false)
{
}

c_network_http_request_description::c_network_http_request_description(char const * relative_url, e_http_request_type request_type, s_network_http_request_hash const * file_hash) :
    m_url(relative_url),
    m_request_type(request_type),
    m_has_file_hash(true),
    m_file_hash(*file_hash)
{
}

c_network_http_request_queue::c_network_http_request_queue(e_network_http_request_queue_type queue_type) :
    m_queue_type(queue_type),
    m_file_queue_count(0),
    m_lsp_connection_token(NONE)
{
}

c_network_http_request_item::c_network_http_request_item(void) :
    m_request_state(_network_http_request_state_none),
    m_queue(NULL),
    m_fill_buffer_length(0),
    m_fill_buffer_progress(0),
    m_retries_remaining(0)
{
}

c_network_http_request_queue * c_network_http_request_queue::get(e_network_http_request_queue_type queue_type)
{
    assert_tag_debug_untracked_jul_11_2011(193, VALID_INDEX(queue_type, k_network_http_request_queue_type_count));
    return &g_network_http_request_queue[queue_type];
}

void c_network_http_request_queue::update(void)
{
}

long c_network_http_request_queue::start_request(e_online_lsp_service_type service_type, c_network_http_request_description const * request_description)
{
    long result_cookie = 0;
    c_static_string<256> full_url;
    c_network_http_request_item * request_item = NULL;
    c_critical_section_scope scope_lock(g_omaha_critical_sections[_critical_section_http_request_queue]);

    make_url(request_description->get_url(), &full_url);

    if (static_cast<unsigned long>(m_file_queue_count) < NUMBEROF(m_network_http_request_items))
    {
        m_next_request_cookie++;
        if (m_next_request_cookie == 0)
        {
            m_next_request_cookie = 1;
        }
        m_network_http_request_items[m_file_queue_count] = c_network_http_request_item(m_next_request_cookie, this, service_type, request_description);
        request_item = &m_network_http_request_items[m_file_queue_count];
        request_item->set_client_usage_type(_client_usage_type_stream);
        m_file_queue_count++;
        result_cookie = m_next_request_cookie;
        generate_event_direct(_event_message, "networking:http_request_queue: url '%s' enqueued", full_url.get_string());
    }
    else
    {
        generate_event_direct(_event_error, "networking:http_request_queue: url '%s' failed to enqueue because the queue was full", full_url.get_string());
    }

    return result_cookie;
}

c_network_http_request_item::c_network_http_request_item(
    long request_cookie,
    c_network_http_request_queue * queue,
    e_online_lsp_service_type service_type,
    c_network_http_request_description const * request_description) :
    m_request_cookie(request_cookie),
    m_request_state(_network_http_request_state_none),
    m_queue(queue),
    m_request_description(*request_description),
    m_service_type(service_type),
    m_fill_buffer_length(0),
    m_fill_buffer_progress(0)
{
    m_retries_remaining = c_online_lsp_manager::get()->get_recommended_retry_count();
}

long c_network_http_request_queue::start_request_into_buffer(e_online_lsp_service_type service_type, c_network_http_request_description const * request_description, char * buffer, long buffer_length)
{
    c_network_http_request_item * request_item = NULL;
    c_critical_section_scope scope_lock(g_omaha_critical_sections[_critical_section_http_request_queue]);

    for (long index = 0; index < m_file_queue_count; index++)
    {
        if (m_network_http_request_items[index].get_client_usage_type() == _client_usage_type_fill_buffer &&
            m_network_http_request_items[index].get_fill_buffer() == buffer)
        {
            halt_tag_debug_untracked_jul_11_2011(260, "may not use the same buffer in two pending requests (multithreading complexity)");
        }
    }

    long request_cookie = start_request(service_type, request_description);
    if (request_cookie != 0)
    {
        request_item = find_http_request_item_from_cookie(request_cookie);
        if (request_item != NULL)
        {
            request_item->set_fill_buffer(buffer);
            request_item->set_fill_buffer_length(buffer_length);
            request_item->set_fill_buffer_progress(0);
            request_item->set_client_usage_type(_client_usage_type_fill_buffer);
        }
    }

    return request_cookie;
}

void c_network_http_request_queue::cancel_request(long request_cookie)
{
    c_critical_section_scope scope_lock(g_omaha_critical_sections[_critical_section_http_request_queue]);

    for (long find_index = 0; find_index < m_file_queue_count; find_index++)
    {
        if (m_network_http_request_items[find_index].get_request_cookie() == request_cookie)
        {
            if (m_network_http_request_items[find_index].get_request_state() == _network_http_request_state_running)
            {
                request_failed(&m_network_http_request_items[find_index], _network_http_request_queue_failure_reason_cancelled, false);
            }
            m_file_queue_count--;
            memmove(
                &m_network_http_request_items[find_index],
                &m_network_http_request_items[find_index + 1],
                sizeof(c_network_http_request_item) * (m_file_queue_count - find_index));
            break;
        }
    }
}

void c_network_http_request_queue::remove_first_item_from_queue(void)
{
    assert_tag_debug_untracked_jul_11_2011(314, m_file_queue_count > 0);
    m_file_queue_count--;
    memmove(
        m_network_http_request_items,
        &m_network_http_request_items[1],
        sizeof(c_network_http_request_item) * m_file_queue_count);
}

e_network_http_request_result c_network_http_request_queue::is_fill_buffer_complete(long request_cookie, long * bytes_read, e_network_http_request_queue_failure_reason * out_failure_reason, long * out_http_response_code)
{
    c_critical_section_scope scope_lock(g_omaha_critical_sections[_critical_section_http_request_queue]);
    c_network_http_request_item * request_item = find_http_request_item_from_cookie(request_cookie);

    assert_tag_debug_untracked_jul_11_2011(332, request_item);
    assert_tag_debug_untracked_jul_11_2011(333, request_item->get_client_usage_type() == _client_usage_type_fill_buffer);
    assert_tag_debug_untracked_jul_11_2011(334, bytes_read);

    e_network_http_request_result result = _network_http_request_result_failed;
    char * fill_buffer = request_item->get_fill_buffer();
    long buffer_length = request_item->get_fill_buffer_length();
    long fill_progress = request_item->get_fill_buffer_progress();
    long current_bytes_read = 0;
    c_network_http_request_description saved_description = *request_item->get_description();
    bool item_was_removed = false;

    result = read_bytes_internal(
        request_item,
        fill_buffer + fill_progress,
        buffer_length - fill_progress,
        &current_bytes_read,
        &item_was_removed,
        out_failure_reason,
        out_http_response_code);

    assert_tag_debug_untracked_jul_11_2011(348, item_was_removed || buffer_length == request_item->get_fill_buffer_length());
    assert_tag_debug_untracked_jul_11_2011(349, item_was_removed || fill_progress == request_item->get_fill_buffer_progress());
    assert_tag_debug_untracked_jul_11_2011(350, !item_was_removed || find_http_request_item_from_cookie(request_cookie) == NULL);
    assert_tag_debug_untracked_jul_11_2011(351, item_was_removed || find_http_request_item_from_cookie(request_cookie) != NULL);

    if (result == _network_http_request_result_reset)
    {
        request_item->set_fill_buffer_progress(0);
        *bytes_read = 0;
        result = _network_http_request_result_pending;
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(361, IN_RANGE_INCLUSIVE(current_bytes_read, 0, buffer_length-fill_progress));
        fill_progress += current_bytes_read;
        *bytes_read = fill_progress;
        if (result == _network_http_request_result_pending)
        {
            assert_tag_debug_untracked_jul_11_2011(367, !item_was_removed);
            request_item->set_fill_buffer_progress(fill_progress);
            if (fill_progress == buffer_length)
            {
                cancel_request(request_item->get_request_cookie());
                result = _network_http_request_result_failed;
                generate_event(_event_error, "networking:http_request_queue: fill buffer is not large enough to fit file [%s]", saved_description.get_url()->get_string());
            }
        }
    }

    assert_tag_debug_untracked_jul_11_2011(381, result != _network_http_request_result_reset);
    return result;
}

e_network_http_request_result c_network_http_request_queue::read_bytes(long request_cookie, char * buffer, long buffer_length, long * out_bytes_read, e_network_http_request_queue_failure_reason * out_failure_reason, long * out_http_response_code)
{
    c_critical_section_scope scope_lock(g_omaha_critical_sections[_critical_section_http_request_queue]);
    c_network_http_request_item * request_item = find_http_request_item_from_cookie(request_cookie);
    bool item_was_removed = false;

    assert_tag_debug_untracked_jul_11_2011(399, request_item);
    assert_tag_debug_untracked_jul_11_2011(400, request_item->get_client_usage_type() == _client_usage_type_stream);
    assert_tag_debug_untracked_jul_11_2011(401, buffer);

    return read_bytes_internal(request_item, buffer, buffer_length, out_bytes_read, &item_was_removed, out_failure_reason, out_http_response_code);
}

void c_network_http_request_queue::describe(c_static_string<256> * out_description) const
{
    out_description->print("count %d", m_file_queue_count);
    if (m_file_queue_count > 0)
    {
        c_network_http_request_item const * request_item = &m_network_http_request_items[0];
        if (request_item->get_request_state() == _network_http_request_state_running)
        {
            out_description->append_print("- %s", request_item->get_description()->get_url()->get_string());
        }
    }
}

e_network_http_request_result c_network_http_request_queue::acquire_server(c_network_http_request_item * request_item)
{
    e_network_http_request_result result = _network_http_request_result_failed;
    bool run_locally = false;
    run_locally = g_network_storage_run_locally;

    if (run_locally && request_item->get_description()->get_request_type() == _http_request_type_get)
    {
        request_item->set_request_state(_network_http_request_state_running);
        result = _network_http_request_result_pending;
    }

    if (!run_locally)
    {
        c_static_string<256> acquire_description;
        acquire_description.print("http request queue - %s", request_item->get_description()->get_url());

        assert_tag_debug_untracked_jul_11_2011(449, request_item->get_request_state() == _network_http_request_state_none);
        assert_tag_debug_untracked_jul_11_2011(450, !m_http_client.is_started());
        assert_tag_debug_untracked_jul_11_2011(451, !m_http_client.is_connected());

        e_online_lsp_server_acquire_result acquire_result = c_online_lsp_manager::get()->acquire_server(
            request_item->get_service_type(),
            &m_lsp_connection_token,
            &m_server_ip,
            &m_server_port,
            acquire_description.get_string());

        if (acquire_result == _online_lsp_server_acquire_result_success)
        {
            c_network_http_request_description const * description = request_item->get_description();
            c_static_string<256> url;
            c_http_stream * http_stream = NULL;

            if (description->get_request_type() == _http_request_type_get)
            {
                http_stream = &m_http_get_stream;
            }
            else if (description->get_request_type() == _http_request_type_post)
            {
                m_http_post_stream.set_source(description->get_post_source());
                http_stream = &m_http_post_stream;
            }

            http_stream->reset();
            http_stream->set_headers(description->get_headers());
            make_url(description->get_url(), &url);
            if (m_http_client.start(http_stream, m_server_ip, m_server_port, url.get_string(), false))
            {
                request_item->set_request_state(_network_http_request_state_running);
                result = _network_http_request_result_pending;
            }
        }
        else if (acquire_result == _online_lsp_server_acquire_result_pending)
        {
            result = _network_http_request_result_pending;
        }
    }

    g_last_http_acquire_server_time = system_milliseconds();
    return result;
}

bool c_network_http_request_queue::run_request(
    c_network_http_request_item * request_item,
    char * buffer,
    long buffer_length,
    long * out_bytes_read,
    bool * out_request_completed,
    long * out_http_response_code,
    e_run_request_failure_reason * out_failure_reason)
{
    bool result = false;
    bool run_locally = false;
    e_run_request_failure_reason failure_reason = _run_request_failure_reason_unknown;

    *out_bytes_read = 0;
    *out_request_completed = false;
    *out_http_response_code = 0;

    run_locally = g_network_storage_run_locally;
    if (run_locally)
    {
        if (buffer_length > 0)
        {
            c_debug_output_path debug_output_path;
            c_static_string<260> file_path;
            unsigned long error_code = 0;
            c_static_string<256> download_url;
            long response_code = 500;

            make_url(request_item->get_description()->get_url(), &download_url);
            file_path.set(download_url.get_string());
            file_path.replace('/', '\\');

            c_static_string<260> stripped_path;
            if (file_path.substring(1, file_path.length() - 1, &stripped_path))
            {
                file_path = stripped_path;
            }

            s_file_reference file_reference;
            file_reference_create_from_path(&file_reference, debug_output_path.get_path(file_path.get_string()), false);
            if (file_open(&file_reference, _permission_read_bit, &error_code))
            {
                unsigned long file_size = 0;
                if (file_get_size(&file_reference, &file_size) &&
                    file_size <= static_cast<unsigned long>(buffer_length) &&
                    file_read_into_buffer(&file_reference, buffer, file_size))
                {
                    *out_bytes_read = file_size;
                    *out_request_completed = true;
                    result = true;
                }
                file_close(&file_reference);
            }
            else
            {
                response_code = 404;
            }
            *out_http_response_code = response_code;
        }
        else
        {
            result = true;
        }
    }

    if (!run_locally)
    {
        if (m_http_client.is_connected())
        {
            c_online_lsp_manager::get()->server_connected(m_lsp_connection_token);
        }

        if (buffer_length > 0)
        {
            long buffer_bytes = buffer_length;
            c_http_client::e_failure_reason client_failure_reason = c_http_client::_failure_reason_none;
            if (m_http_client.do_work(out_request_completed, buffer, &buffer_bytes, out_http_response_code, &client_failure_reason))
            {
                *out_bytes_read = buffer_bytes;
                result = true;
            }
            else
            {
                switch (client_failure_reason)
                {
                case c_http_client::_failure_reason_none:
                    failure_reason = _run_request_failure_reason_unknown;
                    break;
                case c_http_client::_failure_reason_connection_failed:
                    failure_reason = _run_request_failure_reason_failed_to_connect;
                    break;
                case c_http_client::_failure_reason_write_failed:
                    failure_reason = _run_request_failure_reason_failed_to_send_data;
                    break;
                case c_http_client::_failure_reason_read_failed:
                    failure_reason = _run_request_failure_reason_failed_to_receive_data;
                    break;
                case c_http_client::_failure_reason_response_parse_failed:
                    failure_reason = _run_request_failure_reason_bad_response;
                    break;
                default:
                    halt_tag_debug_untracked_jul_11_2011(626, "unknown failure reason");
                    break;
                }
            }
        }
        else
        {
            result = true;
        }
    }

    if (!result)
    {
        *out_failure_reason = failure_reason;
    }

    return result;
}

e_network_http_request_result c_network_http_request_queue::read_bytes_internal(
    c_network_http_request_item * request_item,
    char * buffer,
    long buffer_length,
    long * out_bytes_read,
    bool * out_item_was_removed,
    e_network_http_request_queue_failure_reason * out_failure_reason,
    long * out_http_response_code)
{
    assert_tag_debug_untracked_jul_11_2011(654, request_item);
    assert_tag_debug_untracked_jul_11_2011(655, buffer);
    assert_tag_debug_untracked_jul_11_2011(656, buffer_length > 0);
    assert_tag_debug_untracked_jul_11_2011(657, out_bytes_read);

    c_critical_section_scope scope_lock(g_omaha_critical_sections[_critical_section_http_request_queue]);

    e_network_http_request_result result = _network_http_request_result_failed;
    e_network_http_request_queue_failure_reason failure_reason = _network_http_request_queue_failure_reason_unknown;
    long item_index = find_http_request_item_index(request_item);

    *out_bytes_read = 0;
    *out_item_was_removed = false;

    if (item_index == 0)
    {
        if (request_item->get_request_state() == _network_http_request_state_none)
        {
            result = acquire_server(request_item);
            if (result == _network_http_request_result_failed)
            {
                failure_reason = _network_http_request_queue_failure_reason_failed_to_acquire_server;
            }
        }
        else if (request_item->get_request_state() == _network_http_request_state_running)
        {
            bool request_completed = false;
            long http_response_code = 0;
            e_run_request_failure_reason run_request_failure_reason = _run_request_failure_reason_unknown;
            if (run_request(request_item, buffer, buffer_length, out_bytes_read, &request_completed, &http_response_code, &run_request_failure_reason))
            {
                result = request_completed ? _network_http_request_result_succeeded : _network_http_request_result_pending;
            }
            else
            {
                switch (run_request_failure_reason)
                {
                case _run_request_failure_reason_unknown:
                    failure_reason = _network_http_request_queue_failure_reason_unknown_during_running_request;
                    break;
                case _run_request_failure_reason_failed_to_connect:
                    failure_reason = _network_http_request_queue_failure_reason_failed_to_connect;
                    break;
                case _run_request_failure_reason_failed_to_send_data:
                    failure_reason = _network_http_request_queue_failure_reason_failed_to_send_data;
                    break;
                case _run_request_failure_reason_failed_to_receive_data:
                    failure_reason = _network_http_request_queue_failure_reason_failed_to_receive_data;
                    break;
                case _run_request_failure_reason_bad_response:
                    if (http_response_code == 404)
                    {
                        failure_reason = _network_http_request_queue_failure_reason_file_not_found;
                    }
                    else if (http_response_code == 400)
                    {
                        failure_reason = _network_http_request_queue_failure_reason_bad_request;
                    }
                    else if (http_response_code == 500)
                    {
                        failure_reason = _network_http_request_queue_failure_reason_internal_server_error;
                    }
                    else
                    {
                        failure_reason = _network_http_request_queue_failure_reason_unknown_response_code;
                    }
                    if (out_http_response_code != NULL)
                    {
                        *out_http_response_code = http_response_code;
                    }
                    break;
                }

                c_static_string<256> full_url;
                make_url(request_item->get_description()->get_url(), &full_url);
                generate_event(
                    _event_message,
                    "networking:http_request_queue: url '%s' run_request() returned failure [%d], http_response_code was %d.",
                    full_url.get_string(),
                    run_request_failure_reason,
                    http_response_code);
            }
        }
    }
    else
    {
        result = _network_http_request_result_pending;
    }

    if (result == _network_http_request_result_succeeded)
    {
        request_succeeded(request_item);
        remove_first_item_from_queue();
        *out_item_was_removed = true;
    }
    else if (result == _network_http_request_result_failed)
    {
        if (failure_reason == _network_http_request_queue_failure_reason_file_not_found ||
            failure_reason == _network_http_request_queue_failure_reason_bad_request ||
            failure_reason == _network_http_request_queue_failure_reason_cancelled)
        {
            request_failed(request_item, failure_reason, false);
            request_item->set_request_state(_network_http_request_state_none);
            remove_first_item_from_queue();
            *out_item_was_removed = true;
        }
        else
        {
            request_failed(request_item, failure_reason, true);
            request_item->set_request_state(_network_http_request_state_none);
            if (request_item->get_retries_remaining() > 0)
            {
                result = _network_http_request_result_reset;
            }
            else
            {
                remove_first_item_from_queue();
                *out_item_was_removed = true;
            }
        }
    }

    if (result == _network_http_request_result_pending || result == _network_http_request_result_reset)
    {
        assert_tag_debug_untracked_jul_11_2011(793, !*out_item_was_removed);
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(797, *out_item_was_removed);
    }

    if (result == _network_http_request_result_failed && out_failure_reason != NULL)
    {
        *out_failure_reason = failure_reason;
    }

    assert_tag_debug_untracked_jul_11_2011(806, IN_RANGE_INCLUSIVE(*out_bytes_read, 0, buffer_length));
    return result;
}

void c_network_http_request_queue::request_succeeded(c_network_http_request_item * request_item)
{
    c_static_string<256> full_url;
    make_url(request_item->get_description()->get_url(), &full_url);
    generate_event(_event_message, "networking:http_request_queue: request url '%s' request succeeded", full_url.get_string());

    c_online_lsp_manager::get()->disconnect_from_server(m_lsp_connection_token, c_online_lsp_manager::_connection_result_success);
    m_lsp_connection_token = NONE;

    assert_tag_debug_untracked_jul_11_2011(824, !m_http_client.is_started() && !m_http_client.is_connected());
}

void c_network_http_request_queue::request_failed(c_network_http_request_item * request_item, e_network_http_request_queue_failure_reason failure_reason, bool allow_retry)
{
    c_static_string<256> full_url;
    make_url(request_item->get_description()->get_url(), &full_url);
    generate_event(
        _event_warning,
        "networking:http_request_queue: request url '%s' failed ['%s'] - allow retrying %s",
        full_url.get_string(),
        k_http_request_queue_failure_reason_descriptions[failure_reason],
        allow_retry ? "YES" : "NO");

    if (m_lsp_connection_token != NONE)
    {
        c_online_lsp_manager::e_connection_result connection_result;
        switch (failure_reason)
        {
        case _network_http_request_queue_failure_reason_unknown:
        case _network_http_request_queue_failure_reason_cancelled:
        case _network_http_request_queue_failure_reason_file_not_found:
        case _network_http_request_queue_failure_reason_bad_request:
        case _network_http_request_queue_failure_reason_unknown_during_running_request:
            connection_result = c_online_lsp_manager::_connection_result_failure_client;
            break;
        case _network_http_request_queue_failure_reason_internal_server_error:
        case _network_http_request_queue_failure_reason_unknown_response_code:
            connection_result = c_online_lsp_manager::_connection_result_failure_server;
            break;
        case _network_http_request_queue_failure_reason_failed_to_connect:
        case _network_http_request_queue_failure_reason_failed_to_send_data:
        case _network_http_request_queue_failure_reason_failed_to_receive_data:
        case _network_http_request_queue_failure_reason_failed_to_acquire_server:
            connection_result = c_online_lsp_manager::_connection_result_failure_network;
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(868, "unexpected state");
            break;
        }
        c_online_lsp_manager::get()->disconnect_from_server(m_lsp_connection_token, connection_result);
        m_lsp_connection_token = NONE;
    }

    request_item->failed(allow_retry);
    m_http_client.stop();

    assert_tag_debug_untracked_jul_11_2011(879, !m_http_client.is_started());
    assert_tag_debug_untracked_jul_11_2011(880, !m_http_client.is_connected());
}

c_network_http_request_item * c_network_http_request_queue::find_http_request_item_from_cookie(long request_cookie)
{
    c_network_http_request_item * request_item = NULL;
    for (long find_index = 0; find_index < m_file_queue_count; find_index++)
    {
        if (m_network_http_request_items[find_index].get_request_cookie() == request_cookie)
        {
            request_item = &m_network_http_request_items[find_index];
            break;
        }
    }
    return request_item;
}

long c_network_http_request_queue::find_http_request_item_index(c_network_http_request_item const * request_item) const
{
    c_critical_section_scope scope_lock(g_omaha_critical_sections[_critical_section_http_request_queue]);
    long item_index = NONE;
    for (long find_index = 0; find_index < m_file_queue_count; find_index++)
    {
        if (request_item->get_request_cookie() == m_network_http_request_items[find_index].get_request_cookie())
        {
            item_index = find_index;
            break;
        }
    }
    return item_index;
}

void make_url(c_static_string<256> const * url, c_static_string<256> * out_url)
{
    c_url_string title_storage_url;
    c_static_string<256> url_string(url->get_string());

    assert_tag_debug_untracked_jul_11_2011(930, out_url);
    online_url_make_title_storage(&title_storage_url);

    if (url_string.starts_with(title_storage_url.get_string()))
    {
        c_static_string<256> relative_path;
        url_string.substring(
            strlen(title_storage_url.get_string()),
            url_string.length() - strlen(title_storage_url.get_string()),
            &relative_path);
        url_string.print(
            "%s%s/%s",
            title_storage_url.get_string(),
            g_storage_url_subdirectory.get_string(),
            relative_path.get_string());
    }

    out_url->set(url_string.get_string());
}

template<long k_maximum_count>
void s_static_string<k_maximum_count>::replace(char find, char replace_char)
{
    for (long index = 0; index < k_maximum_count; index++)
    {
        if (m_string[index] == find)
        {
            m_string[index] = replace_char;
        }
    }
}

/* ---------- private code */
