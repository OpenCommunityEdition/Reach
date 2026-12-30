/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\tools\\network_webstats.cpp"

#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ppcintrinsics.h>

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\config\version.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\memory\data_compress.h"
#include "omaha\tag_files\files.h"
#include "omaha\zlib\zip.h"
#include "omaha\physics\havok_memory.h"
#include "omaha\networking\network_memory.h"
#include "omaha\networking\online\online_lsp.h"
#include "omaha\networking\tools\http_stream.h"
#include "omaha\networking\tools\http_client.h"
#include "omaha\networking\tools\network_webstats.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\sound\game_sound.h"
#include "omaha\game\game_lsp_statistics.h"
#include "omaha\game\game_results.h"

/* ---------- constants */

/* ---------- prototypes */

extern void game_results_randomize_realistic(long seed);
extern void game_results_dispose_from_old_map(void);
extern void game_results_initialize_for_new_map(void);

void network_webstats_initialize(void);
void network_webstats_dispose(void);
void network_webstats_update(void);
bool network_webstats_submit_buffer(
    e_online_lsp_service_type service_type,
    void const * buffer,
    long buffer_length,
    char const * content_type,
    long priority,
    void (*callback)(bool));
e_webstats_submission_results network_webstats_submit_file(
    e_online_lsp_service_type service_type,
    char const * filename,
    char const * content_type,
    long timeout_seconds,
    void (*callback)(bool));
bool network_webstats_submit_buffer_allowed(void);
bool network_webstats_submit_file_allowed(void);
void network_webstats_disable(bool disable);
void network_webstats_force_reset(void);
void network_webstats_set_upstream_quota(long upstream_quota);
bool update_lsp(void);
bool is_upload_active(void);
void do_uploading_work(void);
void do_compressing_work(void);
void compression_failed(void);
void upload_success(void);
void upload_failed(bool force_reset);
void upload_complete(void);
bool upload_step_is_taking_too_long(void);
bool start_lsp_upload(void);
bool network_webstats_submit_with_stack_compression_buffer(
    e_online_lsp_service_type service_type,
    void const * buffer,
    long buffer_length,
    char const * content_type,
    long timeout_seconds,
    void (*callback)(bool));
bool network_webstats_submit_buffer_internal(
    e_online_lsp_service_type service_type,
    void const * buffer,
    long buffer_length,
    char const * content_type,
    long timeout_seconds,
    void * scratch_buffer,
    long scratch_buffer_size,
    void (*callback)(bool));
void write_upload_to_disk(
    e_online_lsp_service_type service_type,
    void const * buffer,
    long buffer_length);
void network_webstats_test_submit(char const * message);
void network_webstats_test_submit(void);
void network_webstats_test_submit_random_realistic(void);
void network_webstats_log_uploads(bool enable);

/* ---------- globals */

char const *const k_datamine_filename = "upload_temp.zip";
long g_webstats_file_zip_writes_per_frame = 10;
char const *const k_webstats_upload_url = "/UploadServer/stats.ashx";
bool g_webstats_globals_initialized = false;
s_webstats_globals g_webstats_globals;

/* ---------- public code */

void network_webstats_initialize(void)
{
    g_webstats_globals_initialized = true;
    g_webstats_globals.disabled = false;
    g_webstats_globals.upload_buffer_length = 0;
    memset(&g_webstats_globals.compressed_zip_file, 0, sizeof(g_webstats_globals.compressed_zip_file));
    g_webstats_globals.upload_state = _webstats_upload_state_none;
    g_webstats_globals.connection_token = NONE;
    g_webstats_globals.retry_count = 0;
    g_webstats_globals.timeout_seconds = 0;
    g_webstats_globals.timeout_time_ms = 0;
}

void network_webstats_dispose(void)
{
    g_webstats_globals_initialized = false;
}

void network_webstats_update(void)
{
    if (g_webstats_globals_initialized)
    {
        if (!update_lsp() && is_upload_active())
        {
            upload_failed(false);
        }
    }
}

bool network_webstats_submit_buffer(
    e_online_lsp_service_type service_type,
    void const * buffer,
    long buffer_length,
    char const * content_type,
    long priority,
    void (*callback)(bool))
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(221, buffer);
    assert_tag_debug_untracked_jul_11_2011(222, content_type);

    generate_event(_event_message, "networking:webstats: submitting buffer to webstats (type %d, content type %s, size %d)", service_type, content_type, buffer_length);

    if (g_webstats_globals_initialized)
    {
        if (g_webstats_globals.upload_state == _webstats_upload_state_none)
        {
            if (!g_webstats_globals.disabled)
            {
                long scratch_size = 0;
                void * scratch_buffer = NULL;
                c_network_webstats_allocator allocator;
                scratch_buffer = allocator.get_buffer(&scratch_size);
                if (scratch_buffer)
                {
                    generate_event(_event_message, "networking:webstats: submitting buffer to webstats using [dynamic] compression buffer");
                    result = network_webstats_submit_buffer_internal(
                        service_type,
                        buffer,
                        buffer_length,
                        content_type,
                        priority,
                        scratch_buffer,
                        scratch_size,
                        callback);
                }
                else
                {
                    generate_event(_event_error, "networking:webstats: submitting buffer to webstats using [!!STACK!!!] compression buffer");
                    result = network_webstats_submit_with_stack_compression_buffer(
                        service_type,
                        buffer,
                        buffer_length,
                        content_type,
                        priority,
                        callback);
                }
            }
            else
            {
                generate_event(_event_warning, "networking:webstats: webstats is disabled, not uploading");
            }
        }
        else
        {
            generate_event(_event_error, "networking:webstats: webstats is currently uploading, can't initiate new upload");
        }
    }
    else
    {
        generate_event(_event_error, "networking:webstats: webstats failed to initialize, can't upload");
        result = true;
    }

    return result;
}

e_webstats_submission_results network_webstats_submit_file(
    e_online_lsp_service_type service_type,
    char const * filename,
    char const * content_type,
    long timeout_seconds,
    void (*callback)(bool))
{
    e_webstats_submission_results result = _webstats_submission_result_not_initialized;

    assert_tag_debug_untracked_jul_11_2011(303, filename);
    assert_tag_debug_untracked_jul_11_2011(304, content_type);

    if (g_webstats_globals_initialized)
    {
        if (!g_webstats_globals.disabled && g_webstats_globals.upload_state == _webstats_upload_state_none)
        {
            file_reference_create_from_path(&g_webstats_globals.uncompressed_source_file, filename, false);
            strncpy(g_webstats_globals.content_type, content_type, k_webstats_content_type_length);
            g_webstats_globals.callback = callback;
            g_webstats_globals.upload_buffer_length = 0;
            g_webstats_globals.retry_count = 0;
            g_webstats_globals.timeout_seconds = timeout_seconds;
            g_webstats_globals.timeout_time_ms = (timeout_seconds == NONE) ? NONE : (system_milliseconds() + timeout_seconds * 1000);
            g_webstats_globals.service_type = service_type;
            g_webstats_globals.upload_state = _webstats_upload_state_compressing_start;
            result = _webstats_submission_result_success;
        }
        else
        {
            result = _webstats_submission_result_busy;
        }
    }
    else
    {
        result = _webstats_submission_result_not_initialized;
    }

    return result;
}

bool network_webstats_submit_buffer_allowed(void)
{
    return !(g_webstats_globals_initialized && (g_webstats_globals.disabled || g_webstats_globals.upload_state != _webstats_upload_state_none));
}

bool network_webstats_submit_file_allowed(void)
{
    return !(g_webstats_globals_initialized && (g_webstats_globals.disabled || g_webstats_globals.upload_state != _webstats_upload_state_none));
}

void network_webstats_disable(bool disable)
{
    g_webstats_globals.disabled = disable;
}

void network_webstats_force_reset(void)
{
    if (g_webstats_globals_initialized && g_webstats_globals.upload_state != _webstats_upload_state_none)
    {
        generate_event(_event_warning, "networking:webstats: force resetting webstats upload [service type %d] in progress", g_webstats_globals.service_type);
        upload_failed(true);
    }
}

void network_webstats_set_upstream_quota(long upstream_quota)
{
    g_webstats_globals.upload_client.set_upstream_quota(upstream_quota);
}

bool update_lsp(void)
{
    bool result = false;

    if (is_upload_active())
    {
        if (g_webstats_globals.upload_state == _webstats_upload_state_uploading_buffer ||
            g_webstats_globals.upload_state == _webstats_upload_state_uploading_file)
        {
            if (upload_step_is_taking_too_long())
            {
                upload_failed(false);
            }
            else if (g_webstats_globals.connection_token == NONE)
            {
                if (!start_lsp_upload())
                {
                    upload_failed(false);
                }
            }
            else
            {
                if (g_webstats_globals.upload_client.is_connected())
                {
                    c_online_lsp_manager::get()->server_connected(g_webstats_globals.connection_token);
                }
                do_uploading_work();
            }
        }
        else if (g_webstats_globals.upload_state == _webstats_upload_state_compressing_start ||
                 g_webstats_globals.upload_state == _webstats_upload_state_compressing_in_progress)
        {
            do_compressing_work();
        }
        result = true;
    }

    return result;
}

bool is_upload_active(void)
{
    return g_webstats_globals.upload_state != _webstats_upload_state_none;
}

void do_uploading_work(void)
{
    bool completed = false;
    char response_buffer[k_webstats_response_buffer_size];
    long response_length = k_webstats_response_buffer_size;

    if (!g_webstats_globals.upload_client.do_work(&completed, response_buffer, &response_length, NULL, NULL) ||
        upload_step_is_taking_too_long())
    {
        upload_failed(false);
    }
    else if (completed)
    {
        if (response_length == 4 && strncmp(response_buffer, "DONE", response_length < 4 ? response_length : 4) == 0)
        {
            upload_success();
        }
        else
        {
            upload_failed(false);
        }
    }
}

void do_compressing_work(void)
{
    bool ok = false;

    if (g_webstats_globals.upload_state == _webstats_upload_state_compressing_start)
    {
        c_debug_output_path output_path;
        file_reference_create_from_path(&g_webstats_globals.compressed_zip_file, output_path.get_path(k_datamine_filename), false);
        if (file_exists(&g_webstats_globals.compressed_zip_file))
        {
            file_delete(&g_webstats_globals.compressed_zip_file);
        }

        g_webstats_globals.zip_file = zipOpen(output_path.get_path(k_datamine_filename), 0);
        if (g_webstats_globals.zip_file)
        {
            assert_tag_debug_untracked_jul_11_2011(486, !g_webstats_globals.uncompressed_source_file_open);
            unsigned long error_code = 0;
            if (file_open(&g_webstats_globals.uncompressed_source_file, 1, &error_code))
            {
                g_webstats_globals.uncompressed_source_file_open = true;
                assert_tag_debug_untracked_jul_11_2011(492, !g_webstats_globals.file_in_zip_open);
                zip_fileinfo zip_file_info = { 0 };
                int zip_result = zipOpenNewFileInZip(
                    g_webstats_globals.zip_file,
                    "compressed.dat",
                    &zip_file_info,
                    NULL,
                    0,
                    NULL,
                    0,
                    NULL,
                    8,
                    3);
                g_webstats_globals.file_in_zip_open = true;
                if (zip_result == 0)
                {
                    file_get_size(&g_webstats_globals.uncompressed_source_file, &g_webstats_globals.compression_bytes_remaining_to_read);
                    g_webstats_globals.upload_state = _webstats_upload_state_compressing_in_progress;
                    ok = true;
                }
            }
        }
    }
    else if (g_webstats_globals.upload_state == _webstats_upload_state_compressing_in_progress)
    {
        ok = true;
        for (long write_index = 0; ok && write_index < g_webstats_file_zip_writes_per_frame; write_index++)
        {
            char buffer[k_webstats_file_read_buffer_size];
            {
                unsigned long bytes_to_read = g_webstats_globals.compression_bytes_remaining_to_read > k_webstats_file_read_buffer_size
                    ? k_webstats_file_read_buffer_size
                    : g_webstats_globals.compression_bytes_remaining_to_read;
                ok = false;
                if (file_read(&g_webstats_globals.uncompressed_source_file, bytes_to_read, false, buffer))
                {
                    int zip_result = zipWriteInFileInZip(g_webstats_globals.zip_file, buffer, bytes_to_read);
                    if (zip_result == 0)
                    {
                        g_webstats_globals.compression_bytes_remaining_to_read -= bytes_to_read;
                        assert_tag_debug_untracked_jul_11_2011(523, g_webstats_globals.compression_bytes_remaining_to_read >= 0);
                        if (g_webstats_globals.compression_bytes_remaining_to_read > 0)
                        {
                            ok = true;
                        }
                        else
                        {
                            assert_tag_debug_untracked_jul_11_2011(532, g_webstats_globals.file_in_zip_open);
                            zip_result = zipCloseFileInZip(g_webstats_globals.zip_file);
                            g_webstats_globals.file_in_zip_open = false;
                            if (zip_result == 0)
                            {
                                assert_tag_debug_untracked_jul_11_2011(538, g_webstats_globals.uncompressed_source_file_open);
                                file_close(&g_webstats_globals.uncompressed_source_file);
                                g_webstats_globals.uncompressed_source_file_open = false;
                                assert_tag_debug_untracked_jul_11_2011(542, g_webstats_globals.zip_file);
                                zip_result = zipClose(g_webstats_globals.zip_file, NULL);
                                g_webstats_globals.zip_file = NULL;
                                if (zip_result == 0)
                                {
                                    unsigned long error_code = 0;
                                    if (file_open(&g_webstats_globals.compressed_zip_file, 1, &error_code))
                                    {
                                        c_http_post_source post_source;
                                        c_debug_output_path output_path;
                                        post_source.set_source_as_file(&g_webstats_globals.compressed_zip_file);
                                        post_source.set_filename(output_path.get_path(k_datamine_filename));
                                        post_source.set_content_type(g_webstats_globals.content_type);
                                        g_webstats_globals.post_stream.set_source(&post_source);
                                        g_webstats_globals.upload_state = _webstats_upload_state_uploading_file;
                                        ok = true;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(574, "unreachable");
    }

    if (!ok)
    {
        compression_failed();
    }
}

void compression_failed(void)
{
    if (g_webstats_globals.file_in_zip_open)
    {
        zipCloseFileInZip(g_webstats_globals.zip_file);
        g_webstats_globals.file_in_zip_open = false;
    }

    if (g_webstats_globals.zip_file)
    {
        zipClose(g_webstats_globals.zip_file, NULL);
        g_webstats_globals.zip_file = NULL;
    }

    if (file_exists(&g_webstats_globals.compressed_zip_file))
    {
        file_delete(&g_webstats_globals.compressed_zip_file);
    }

    if (g_webstats_globals.uncompressed_source_file_open)
    {
        file_close(&g_webstats_globals.uncompressed_source_file);
        g_webstats_globals.uncompressed_source_file_open = false;
    }

    file_delete(&g_webstats_globals.uncompressed_source_file);
    g_webstats_globals.upload_state = _webstats_upload_state_none;

    generate_event(_event_warning, "webstats: file compression failed.");

    if (g_webstats_globals.callback)
    {
        g_webstats_globals.callback(false);
        g_webstats_globals.callback = NULL;
    }
}

void upload_success(void)
{
    upload_complete();

    if (g_webstats_globals.connection_token != NONE)
    {
        c_online_lsp_manager::get()->disconnect_from_server(g_webstats_globals.connection_token, c_online_lsp_manager::_connection_result_success);
        g_webstats_globals.connection_token = NONE;
    }

    generate_event(_event_message, "networking:webstats: upload successful.");

    if (g_webstats_globals.callback)
    {
        g_webstats_globals.callback(true);
        g_webstats_globals.callback = NULL;
    }
}

void upload_failed(bool force_reset)
{
    g_webstats_globals.retry_count++;
    g_webstats_globals.upload_client.stop();

    if (g_webstats_globals.connection_token != NONE)
    {
        c_online_lsp_manager::get()->disconnect_from_server(g_webstats_globals.connection_token, c_online_lsp_manager::_connection_result_failure_network);
        g_webstats_globals.connection_token = NONE;
    }

    if (upload_step_is_taking_too_long())
    {
        g_webstats_globals.timeout_time_ms = (g_webstats_globals.timeout_seconds == NONE) ? NONE : (system_milliseconds() + g_webstats_globals.timeout_seconds * 1000);
        generate_event(_event_warning, "networking:webstats: upload step is taking too long, cancelling.");
    }

    if (force_reset)
    {
        generate_event(_event_warning, "networking:webstats: force resetting");
        upload_complete();
    }
    else
    {
        generate_event(_event_message, "networking:webstats: upload %d/%d failed", g_webstats_globals.retry_count, k_webstats_max_retries);
        if (g_webstats_globals.retry_count >= k_webstats_max_retries)
        {
            upload_complete();
            generate_event(_event_message, "networking:webstats: upload failed");
            if (g_webstats_globals.callback)
            {
                g_webstats_globals.callback(false);
                g_webstats_globals.callback = NULL;
            }
        }
    }
}

void upload_complete(void)
{
    if (g_webstats_globals.upload_state == _webstats_upload_state_uploading_file)
    {
        if (!file_close(&g_webstats_globals.compressed_zip_file))
        {
            generate_event(_event_warning, "webstats: file close failed after upload complete.");
        }
        if (file_exists(&g_webstats_globals.compressed_zip_file))
        {
            file_delete(&g_webstats_globals.compressed_zip_file);
        }
    }
    if (g_webstats_globals.upload_state == _webstats_upload_state_compressing_in_progress)
    {
        if (g_webstats_globals.uncompressed_source_file_open)
        {
            if (!file_close(&g_webstats_globals.uncompressed_source_file))
            {
                generate_event(_event_warning, "webstats: file close failed after upload complete.");
            }
            if (file_exists(&g_webstats_globals.uncompressed_source_file))
            {
                file_delete(&g_webstats_globals.uncompressed_source_file);
            }
            g_webstats_globals.uncompressed_source_file_open = false;
        }
        if (g_webstats_globals.file_in_zip_open)
        {
            int zip_result = zipCloseFileInZip(g_webstats_globals.zip_file);
            if (zip_result != 0)
            {
                generate_event(_event_warning, "webstats: file in Zip close failed on reset");
            }
            g_webstats_globals.file_in_zip_open = false;
        }
        if (g_webstats_globals.zip_file)
        {
            int zip_result = zipClose(g_webstats_globals.zip_file, NULL);
            if (zip_result != 0)
            {
                generate_event(_event_warning, "webstats: Zip file close failed on reset");
            }
            g_webstats_globals.zip_file = NULL;
        }
    }

    g_webstats_globals.upload_state = _webstats_upload_state_none;

    assert_tag_debug_untracked_jul_11_2011(764, !g_webstats_globals.upload_client.is_connected());
    assert_tag_debug_untracked_jul_11_2011(765, !g_webstats_globals.upload_client.is_started());
}

bool upload_step_is_taking_too_long(void)
{
    return g_webstats_globals.timeout_time_ms != NONE && system_milliseconds() >= g_webstats_globals.timeout_time_ms;
}

bool start_lsp_upload(void)
{
    bool success = false;
    unsigned short port;
    long ip;

    assert_tag_debug_untracked_jul_11_2011(781, g_webstats_globals.connection_token == NONE);

    e_online_lsp_server_acquire_result acquire_result = c_online_lsp_manager::get()->acquire_server(
        g_webstats_globals.service_type,
        &g_webstats_globals.connection_token,
        &ip,
        &port,
        "webstats");

    if (acquire_result == _online_lsp_server_acquire_result_pending)
    {
        success = true;
    }
    else if (acquire_result == _online_lsp_server_acquire_result_success)
    {
        assert_tag_debug_untracked_jul_11_2011(793, g_webstats_globals.connection_token != NONE);
        assert_tag_debug_untracked_jul_11_2011(794, ip != 0);
        assert_tag_debug_untracked_jul_11_2011(795, port != 0);

        if (g_webstats_globals.upload_client.start(&g_webstats_globals.post_stream, ip, port, k_webstats_upload_url, false))
        {
            success = true;
        }
    }

    return success;
}

bool network_webstats_submit_with_stack_compression_buffer(
    e_online_lsp_service_type service_type,
    void const * buffer,
    long buffer_length,
    char const * content_type,
    long timeout_seconds,
    void (*callback)(bool))
{
    bool success = false;
    unsigned char compression_buffer[k_webstats_compression_scratch_size];
    success = network_webstats_submit_buffer_internal(
        service_type,
        buffer,
        buffer_length,
        content_type,
        timeout_seconds,
        compression_buffer,
        k_webstats_compression_scratch_size,
        callback);
    return success;
}

bool network_webstats_submit_buffer_internal(
    e_online_lsp_service_type service_type,
    void const * buffer,
    long buffer_length,
    char const * content_type,
    long timeout_seconds,
    void * scratch_buffer,
    long scratch_buffer_size,
    void (*callback)(bool))
{
    bool success = false;
    long const header_size = 8;

    assert_tag_debug_untracked_jul_11_2011(843, g_webstats_globals_initialized);

    if (runtime_data_compress(
            buffer,
            buffer_length,
            g_webstats_globals.upload_buffer + header_size,
            &g_webstats_globals.upload_buffer_length,
            k_webstats_upload_buffer_size - header_size,
            static_cast<e_zlib_compression_level>(3),
            scratch_buffer_size,
            scratch_buffer))
    {
        long const header_version = 1;
        c_http_post_source post_source;
        long * buffer_header = reinterpret_cast<long *>(g_webstats_globals.upload_buffer);
        buffer_header[0] = g_webstats_globals.upload_buffer_length + header_size;
        buffer_header[1] = header_version;
        g_webstats_globals.upload_buffer_length += header_size;

        post_source.set_source_as_buffer(g_webstats_globals.upload_buffer, g_webstats_globals.upload_buffer_length);
        post_source.set_content_type(content_type);
        g_webstats_globals.post_stream.set_source(&post_source);

        g_webstats_globals.callback = callback;
        g_webstats_globals.retry_count = 0;
        g_webstats_globals.timeout_seconds = timeout_seconds;
        g_webstats_globals.timeout_time_ms = (timeout_seconds == NONE) ? NONE : (system_milliseconds() + timeout_seconds * 1000);
        g_webstats_globals.service_type = service_type;
        g_webstats_globals.upload_state = _webstats_upload_state_uploading_buffer;

        if (g_webstats_globals.log_uploads)
        {
            write_upload_to_disk(service_type, buffer, buffer_length);
        }

        success = true;
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(887, "webstats compression failed! this is bad as we can lose data on the back end!");
        generate_event(_event_error, "networking:webstats: compression failed.");
        success = true;
    }

    return success;
}

c_havok_overflow_memory_borrower::c_havok_overflow_memory_borrower(void)
{
    memset(this, 0, sizeof(*this));
}

c_network_webstats_allocator::c_network_webstats_allocator(void) :
    m_havok_borrower()
{
    m_buffer = NULL;
    m_memory_source = _memory_source_none;
    if (!m_buffer)
    {
        m_buffer = allocate_havok();
    }
    if (!m_buffer)
    {
        m_buffer = allocate_networking();
    }
}

c_network_webstats_allocator::~c_network_webstats_allocator(void)
{
    switch (m_memory_source)
    {
    case _memory_source_none:
        break;
    case _memory_source_havok:
        free_havok();
        break;
    case _memory_source_networking:
        free_networking();
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(935, "unreachable");
        break;
    }

    assert_tag_debug_untracked_jul_11_2011(939, m_buffer == NULL);
    assert_tag_debug_untracked_jul_11_2011(940, m_memory_source == _memory_source_none);
}

void * c_network_webstats_allocator::get_buffer(long * out_size)
{
    if (m_memory_source != _memory_source_none)
    {
        assert_tag_debug_untracked_jul_11_2011(951, m_buffer);
    }
    if (m_buffer)
    {
        *out_size = k_webstats_compression_scratch_size;
    }
    return m_buffer;
}

void * c_network_webstats_allocator::allocate_havok(void)
{
    assert_tag_debug_untracked_jul_11_2011(965, m_memory_source == _memory_source_none);
    assert_tag_debug_untracked_jul_11_2011(966, m_buffer == NULL);

    m_havok_borrower.initialize("webstats", k_webstats_compression_scratch_size);
    m_buffer = m_havok_borrower.get_buffer();
    if (m_buffer)
    {
        m_memory_source = _memory_source_havok;
    }
    return m_buffer;
}

void c_network_webstats_allocator::free_havok(void)
{
    assert_tag_debug_untracked_jul_11_2011(982, m_memory_source == _memory_source_havok);
    assert_tag_debug_untracked_jul_11_2011(983, m_buffer);

    m_havok_borrower.dispose();
    m_buffer = NULL;
    m_memory_source = _memory_source_none;
}

void * c_network_webstats_allocator::allocate_networking(void)
{
    assert_tag_debug_untracked_jul_11_2011(996, m_memory_source == _memory_source_none);
    assert_tag_debug_untracked_jul_11_2011(997, m_buffer == NULL);

    m_buffer = network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 999, k_webstats_network_heap_type, k_webstats_compression_scratch_size);
    if (m_buffer)
    {
        m_memory_source = _memory_source_networking;
    }
    return m_buffer;
}

void c_network_webstats_allocator::free_networking(void)
{
    assert_tag_debug_untracked_jul_11_2011(1011, m_memory_source == _memory_source_networking);
    assert_tag_debug_untracked_jul_11_2011(1012, m_buffer);

    network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1014, k_webstats_network_heap_type, m_buffer);
    m_buffer = NULL;
    m_memory_source = _memory_source_none;
}

void write_upload_to_disk(
    e_online_lsp_service_type service_type,
    void const * buffer,
    long buffer_length)
{
    c_debug_output_path output_path;
    s_file_reference file_reference;
    unsigned long error_code = 0;
    c_static_string<32> filename;

    filename.print("web_%d_%d.blob", service_type, system_milliseconds());
    file_reference_create_from_path(&file_reference, output_path.get_path(filename.get_string()), false);
    if (file_exists(&file_reference))
    {
        file_delete(&file_reference);
    }
    if (file_create(&file_reference) && file_open(&file_reference, 2, &error_code))
    {
        file_write(&file_reference, buffer_length, buffer);
    }
    file_close(&file_reference);
}

void network_webstats_test_submit(char const * message)
{
    c_static_string<256> content_type;
    content_type.print("application/x-%s-test", version_get_project_name());
    network_webstats_submit_buffer(
        static_cast<e_online_lsp_service_type>(4),
        message,
        strlen(message),
        content_type.get_string(),
        NONE,
        NULL);
}

void network_webstats_test_submit(void)
{
    c_game_results results;
    memset(&results, 0, sizeof(results));
    game_lsp_submit_result(&results);
}

s_game_matchmaking_options::s_game_matchmaking_options(void)
{
}

void network_webstats_test_submit_random_realistic(void)
{
    game_results_randomize_realistic(180);
    game_lsp_submit_result(game_results_get_current_results());
    game_results_dispose_from_old_map();
    game_results_initialize_for_new_map();
}

void network_webstats_log_uploads(bool enable)
{
    g_webstats_globals.log_uploads = enable;
}
