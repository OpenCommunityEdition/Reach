/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\upload_debug.cpp"

#include <string.h>

#include "omaha\cseries\upload_debug.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\progress.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\tag_files\files_windows.h"
#include "omaha\zlib\zip.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

/* ---------- definitions */

#define event_legacy(level, ...) \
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

/* ---------- prototypes */

static void zip_archive_file_callback(s_file_reference * debug_file, void * user_data);
static void create_and_upload_bug_files_internal(char const * bug_name, e_bug_now_type bug_now_type);
static void upload_bug_zip_file(char const * bug_name, c_static_string<128> * bug_folder_path, e_bug_now_type bug_now_type);
static void build_bug_zip_file_name(char const * bug_name, c_static_string<128> * bug_folder_path, c_static_string<128> * bug_zip_out, e_bug_now_type bug_now_type);
static void bug_zip_file_upload_callback(bool success, void * context);
static bool create_zip_from_files_in_bug_folder(char const * bug_name, c_static_string<128> * bug_folder_path, e_bug_now_type bug_now_type);
static bool bug_add_file_to_zip(zipFile zf, s_file_reference * file);
static void create_bug_files(e_bug_now_type bug_now_type, char const * bug_name, c_static_string<128> * bug_folder_path, bool include_minidump, bool include_core);
static void create_bug_minidump(char const * bug_name, c_static_string<128> * bug_folder_path);
static void create_bug_screenshot(c_static_string<128> * bug_folder_path);
static void create_bug_core_file(char const * bug_name, c_static_string<128> * bug_folder_path);
static void create_bug_info_file(c_static_string<128> * bug_folder_path);
static void create_bug_logs(c_static_string<128> * bug_folder_path);
static void create_bug_log_file_callback(s_file_reference * file, void * user_data);
static void create_bug_camera_location(c_static_string<128> * bug_folder_path);
static void create_bug_stream_manager_core(c_static_string<128> * bug_folder_path);
static bool create_bug_folder(char const * bug_name, c_static_string<128> * bug_folder_path);
static void build_bug_folder_path_by_bug_name(char const * bug_name, c_static_string<128> * bug_path_out);
static void upload_debug_update_callback(long current_count, long total_count);
static void upload_debug_completion_callback(bool success, void * discard);
static void upload_debug_minidump_sequential_completion_callback(bool success, void * discard);
static long generate_upload_files(e_upload_type upload_type, void (* const callback_routine)(s_file_reference *, void *), void * callback_context);

/* ---------- globals */

char const * const k_root_test_folder = "test\\bugs\\";
char const * const k_crash_text_prompt = "\r\n\r\nAvoid Big Brother! Type what you were doing!(ENTER twice to submit):\r\n";
char const * const k_crash_text_submitting = "uploading report to server...  ";
char const * const k_crash_text_done = "done!";
char const * const k_crash_minidump_file_name = "minidump.sdmp";
char const * const k_crash_text_out_file = "crash_user_input.txt";
char const * const k_crash_file_archive = "crash_file_archive.zip";

s_legacy_upload_debug_datum g_legacy_upload_debug_table[10] =
{
    { upload_gamestate_allocation_file_start, false },
    { upload_minidump_start, false },
    { upload_screenshot_start, false },
    { runtime_crash_file_get_file_list, true },
    { main_get_crash_info_status_file_list, true },
    { upload_camera_start, false },
    { init_txt_get_file_list, true },
    { saved_film_manager_upload_start, true },
    { upload_game_engine_candy_monitor_dump_start, false },
    { NULL, false },
};

s_new_upload_debug_datum g_new_upload_debug_table[3] =
{
    { debug_memory_start_upload_heap_dump, false },
    { events_build_snapshot_files, true },
    { NULL, false },
};

s_crash_text g_crash_text;
bool g_suppress_upload_debug = false;
s_runtime_crash_file_globals g_runtime_crash_file_globals;
_g_upload_debug_globals g_upload_debug_globals;
_g_bug_creation_globals g_bug_creation_globals = { 0 };

/* ---------- public code */

long saved_film_manager_upload_start(long maximum_file_count, s_file_reference * out_file_list)
{
    return 0;
}

bool upload_debug_start(void)
{
    g_upload_debug_globals.archive_upload_complete = false;
    g_upload_debug_globals.archive_upload_in_progress = false;
    g_upload_debug_globals.archive_upload_success = false;
    if (!g_suppress_upload_debug)
    {
        create_session_description();
        create_and_upload_zip_archive();
    }
    return g_upload_debug_globals.archive_upload_in_progress.peek() != 0 ? true : false;
}

bool upload_debug_complete(bool * success)
{
    if (success != NULL)
    {
        *success = g_upload_debug_globals.archive_upload_complete != false
            ? g_upload_debug_globals.archive_upload_success != false
            : false;
    }

    return g_upload_debug_globals.archive_upload_in_progress == false
        && g_upload_debug_globals.archive_upload_complete == true
        && !data_mine_uploading_files();
}

bool upload_debug_get_output(char * buffer, long buffer_length)
{
    bool success = true;
    if (buffer != NULL && buffer_length != 0)
    {
        *buffer = '\0';
        if (g_upload_debug_globals.archive_upload_complete != false)
        {
            if (g_upload_debug_globals.archive_upload_success != false)
            {
                csnzappendf(buffer, buffer_length, "\r\nFile upload to server complete.  (Safe to reboot)");
            }
            else
            {
                csnzappendf(buffer, buffer_length, "\r\nFile upload to server failed.  (Get an engineer!)");
            }
        }
        else if (data_mine_uploading_files())
        {
            csnzappendf(buffer, buffer_length, "\r\nUploading data mine files, please wait...");
        }
        else
        {
            long percentage = static_cast<long>(g_upload_debug_globals.total_count == 0
                ? 0.0f
                : 100.0f * (static_cast<float>(g_upload_debug_globals.current_count) / static_cast<float>(g_upload_debug_globals.total_count)));
            csnzappendf(buffer, buffer_length, "\r\nUploading files to server, please wait... %i %%", percentage);
        }
    }
    return success;
}

bool upload_debug_create_archive(void)
{
    bool success = false;
    zipFile zf = NULL;
    c_crash_report_output_path crash_output_path;
    s_file_reference zip_file_reference;
    char const * archive_path = crash_output_path.get_path(k_crash_file_archive);

    file_reference_create_from_path(&zip_file_reference, archive_path, false);
    if (file_exists(&zip_file_reference))
    {
        file_delete(&zip_file_reference);
    }

    zf = zipOpen(archive_path, 0);
    if (zf != NULL)
    {
        generate_upload_files(_upload_type_legacy, zip_archive_file_callback, zf);
        if (zipClose(zf, NULL) == 0)
        {
            success = true;
        }
        else
        {
            generate_event(_event_warning, "failed to close zip archive");
        }
    }
    else
    {
        generate_event(_event_warning, "failed to open zip archive for writing");
    }

    return success;
}

static void zip_archive_file_callback(s_file_reference * debug_file, void * user_data)
{
    zipFile zf = static_cast<zipFile>(user_data);
    unsigned long file_open_error = 0;

    assert_tag_debug_untracked_jul_11_2011(389, debug_file);
    assert_tag_debug_untracked_jul_11_2011(390, zf);

    char file_name[256];
    file_reference_get_fullpath(debug_file, file_name);
    if (file_open(debug_file, _permission_read_bit, &file_open_error))
    {
        unsigned char file_buffer[1024];
        long zip_error = 0;
        long const k_zip_write_buffer_size = 1024;
        unsigned long file_size = 0;
        long compression_setting = Z_BEST_SPEED;
        zip_fileinfo zfi = { 0 };

        zip_error = zipOpenNewFileInZip(zf, file_name, &zfi, NULL, 0, NULL, 0, NULL, Z_DEFLATED, compression_setting);
        if (zip_error == 0)
        {
            bool zip_write_success = true;

            file_get_size(debug_file, &file_size);
            while (zip_write_success && file_size > 0)
            {
                unsigned long bytes_read = file_size >= static_cast<unsigned long>(k_zip_write_buffer_size)
                    ? static_cast<unsigned long>(k_zip_write_buffer_size)
                    : file_size;
                if (file_read(debug_file, bytes_read, true, file_buffer))
                {
                    zip_error = zipWriteInFileInZip(zf, file_buffer, bytes_read);
                    if (zip_error == 0)
                    {
                        file_size -= bytes_read;
                    }
                    else
                    {
                        generate_event(_event_warning, "failed to write to zip file in archive, error %d", zip_error);
                        zip_write_success = false;
                    }
                }
                else
                {
                    generate_event(_event_warning, "failed to read from file");
                    zip_write_success = false;
                }
            }
            zip_error = zipCloseFileInZip(zf);
            if (zip_error != 0)
            {
                generate_event(_event_warning, "failed to close zip file in archive, error %d", zip_error);
            }
        }
        else
        {
            generate_event(_event_warning, "failed to open new zip file in archive for writing, error %d", zip_error);
        }
        file_close(debug_file);
    }
    else
    {
        generate_event(_event_warning, "failed to open file %s to write to zip", file_name);
    }
}

bool upload_debug_create_fake_archive(void)
{
    bool success = false;
    c_debug_output_path debug_output_path;
    s_file_reference archive_file_reference;

    file_reference_create_from_path(&archive_file_reference, debug_output_path.get_path(k_crash_file_archive), false);
    if (file_exists(&archive_file_reference))
    {
        file_delete(&archive_file_reference);
    }

    {
        c_file_reference file(debug_output_path.get_path(k_crash_file_archive), _permission_write_bit);
        char block[4096];
        long const block_size = 4096;
        memset(block, 0xFE, block_size);
        success = true;
        for (long block_index = 0; block_index < 2560 && success; block_index++)
        {
            success &= file_write(&file, block_size, block);
        }
    }

    return success;
}

void crash_text_buffer_upload_callback(bool success, void * discard)
{
    g_crash_text.upload_completed = true;
}

bool write_crash_text_buffer_to_disk(void)
{
    bool success = false;
    unsigned long file_open_error = 0;
    c_crash_report_output_path crash_output_path;
    c_aligned_stored_buffered_file_writer<4096> aligned_writer;
    s_file_reference file_ref;

    file_reference_create_from_path(&file_ref, crash_output_path.get_path(k_crash_text_out_file), false);
    success = file_create(&file_ref);
    if (!success)
    {
        generate_event(_event_warning, "failed to create destination file for user crash input");
    }

    success = success && file_open(&file_ref, _permission_write_bit, &file_open_error);
    if (!success)
    {
        generate_event(_event_warning, "cannot open the destination file for writing user crash input");
    }

    aligned_writer.initialize(&file_ref);
    g_crash_text.buffer[NUMBEROF(g_crash_text.buffer) - 1] = '\0';
    success = success && aligned_writer.write(g_crash_text.buffer, static_cast<long>(strlen(g_crash_text.buffer)));
    success = success && aligned_writer.flush();
    file_close(&file_ref);
    return success;
}

void upload_crash_text_buffer(void)
{
    c_crash_report_output_path crash_output_path;
    g_crash_text.upload_in_progress = true;
    netdebug_upload_file(NULL, crash_output_path.get_path(k_crash_text_out_file), NULL, crash_text_buffer_upload_callback, NULL);
}

long upload_screenshot_start(long maximum_file_count, s_file_reference * out_file_list)
{
    c_crash_report_output_path crash_output_path;

    assert_tag_debug_untracked_jul_11_2011(605, maximum_file_count>=1);

    file_reference_create_from_path(out_file_list, crash_output_path.get_path(k_screenshot_file), false);
    return 1;
}

c_minidump_stream::c_minidump_stream(char const * stream_file_name)
{
    m_memory_block_count = 0;
    m_reading_from_stream = true;
    m_current_memory_block_index = 0;
    m_current_memory_block_size = 0;
    m_current_memory_block = NULL;
    if (stream_file_name != NULL && file_reference_create_from_path(&m_stream_file_reference, stream_file_name, false))
    {
        m_file_reference_initialized = open_stream_for_reading();
        if (!m_file_reference_initialized)
        {
            m_memory_block_count = 0;
            m_current_memory_block_index = 0;
            m_current_memory_block_size = 0;
            m_current_memory_block = NULL;
        }
    }
}

c_debug_memory_minidump_writer::c_debug_memory_minidump_writer(void)
{
}

c_minidump_stream::c_minidump_stream(char const * stream_file_name, long memory_block_count)
{
    m_memory_block_count = 0;
    m_reading_from_stream = false;
    m_current_memory_block_index = 0;
    m_current_memory_block_size = 0;
    m_current_memory_block = NULL;
    if (stream_file_name != NULL && memory_block_count > 0 && file_reference_create_from_path(&m_stream_file_reference, stream_file_name, false))
    {
        m_memory_block_count = memory_block_count;
        m_file_reference_initialized = open_stream_for_writing();
        if (!m_file_reference_initialized)
        {
            m_memory_block_count = 0;
            m_current_memory_block_index = 0;
            m_current_memory_block_size = 0;
            m_current_memory_block = NULL;
        }
    }
}

c_minidump_stream::~c_minidump_stream(void)
{
    if (m_current_memory_block != NULL)
    {
        debug_free(m_current_memory_block, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 678);
        m_current_memory_block = NULL;
    }
    if (m_file_reference_initialized)
    {
        file_close(&m_stream_file_reference);
    }
}

bool c_minidump_stream::open_stream_for_reading(void)
{
    bool success = false;
    if (file_exists(&m_stream_file_reference))
    {
        unsigned long file_open_error = 0;
        success = file_open(&m_stream_file_reference, _permission_read_bit, &file_open_error) && read_stream_header();
    }
    return success;
}

bool c_minidump_stream::open_stream_for_writing(void)
{
    bool success = false;
    if (file_exists(&m_stream_file_reference))
    {
        file_delete(&m_stream_file_reference);
    }
    if (file_create(&m_stream_file_reference))
    {
        unsigned long file_open_error = 0;
        success = file_open(&m_stream_file_reference, _permission_write_bit, &file_open_error) && write_stream_header();
    }
    return success;
}

bool c_minidump_stream::write_stream_header(void)
{
    bool success = false;
    success = file_write(&m_stream_file_reference, sizeof(m_memory_block_count), &m_memory_block_count);
    return success;
}

bool c_minidump_stream::read_stream_header(void)
{
    bool success = false;
    success = file_read(&m_stream_file_reference, sizeof(m_memory_block_count), false, &m_memory_block_count);
    return success;
}

void c_minidump_stream::write_memory_block_to_stream(void const * address, unsigned int block_size)
{
    if (address != NULL && block_size > 0 && m_file_reference_initialized && m_current_memory_block_index < m_memory_block_count)
    {
        __int64 address64 = reinterpret_cast<__int64>(address);
        file_write(&m_stream_file_reference, sizeof(block_size), &block_size);
        file_write(&m_stream_file_reference, sizeof(address64), &address64);
        file_write(&m_stream_file_reference, block_size, address);
        m_current_memory_block_index++;
    }
}

long c_minidump_stream::get_memory_block_count(void) const
{
    return m_memory_block_count;
}

void * c_minidump_stream::read_memory_from_stream(long * memory_block_size_out, __int64 * address_out)
{
    if (m_current_memory_block != NULL)
    {
        debug_free(m_current_memory_block, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 782);
        m_current_memory_block = NULL;
    }
    if (m_file_reference_initialized
        && memory_block_size_out != NULL
        && address_out != NULL
        && m_current_memory_block_index < m_memory_block_count)
    {
        *memory_block_size_out = 0;
        *address_out = 0;
        m_current_memory_block_size = 0;
        m_current_address = 0;
        file_read(&m_stream_file_reference, sizeof(m_current_memory_block_size), true, &m_current_memory_block_size);
        file_read(&m_stream_file_reference, sizeof(m_current_address), true, &m_current_address);
        if (m_current_memory_block_size > 0)
        {
            m_current_memory_block = debug_malloc(m_current_memory_block_size, _debug_memory_flag_none, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 802, -1, NULL, NULL, NULL);
            if (m_current_memory_block == NULL)
            {
                m_current_memory_block = NULL;
            }
            else
            {
                file_read(&m_stream_file_reference, m_current_memory_block_size, true, m_current_memory_block);
                *memory_block_size_out = m_current_memory_block_size;
                *address_out = m_current_address;
                m_current_memory_block_index++;
            }
        }
    }
    return m_current_memory_block;
}

long crash_user_input_get_offset(long target_line, long * out_line_count, char const * buffer, long buffer_length)
{
    long offset = 0;
    if (buffer != NULL && buffer_length > 0 && out_line_count != NULL)
    {
        long line_count = 0;
        while (offset < buffer_length && buffer[offset] != '\0' && line_count < target_line)
        {
            if (buffer[offset] == '\n')
            {
                line_count++;
            }
            offset++;
        }
        *out_line_count = line_count;
    }
    return offset;
}

void create_and_upload_bug_files_auto_name(bool include_minidump)
{
    c_static_string<128> bug_name;
    char const * mission_segment = data_mine_usability_get_mission_segment();

    if (game_in_progress() && game_options_get()->map_id != NONE)
    {
        bug_name.print("%d", game_options_get()->map_id);
    }
    else
    {
        bug_name.set("NONE");
    }

    if (mission_segment != NULL)
    {
        bug_name.append_print("@%s", mission_segment);
    }
    else
    {
        bug_name.append("@NONE");
    }

    bug_name.append_print("@%d", g_bug_creation_globals.auto_bug_index);
    g_bug_creation_globals.auto_bug_index++;
    debug_menu_close();

    if (include_minidump)
    {
        create_and_upload_bug_files(bug_name.get_string());
    }
    else
    {
        create_and_upload_bug_files_no_minidump(bug_name.get_string());
    }
}

void create_and_upload_bug_files_for_out_of_sync(char const * bug_name)
{
    if (g_bug_creation_globals.bug_upload_in_progress)
    {
        generate_event(_event_warning, "lifecycle: bug upload in progress, can't upload new bug");
    }
    else if (g_bug_creation_globals.bug_creation_pending)
    {
        generate_event(_event_warning, "lifecycle: bug creation pending, can't upload new bug");
    }
    else
    {
        g_bug_creation_globals.bug_creation_pending = true;
        create_and_upload_bug_files_internal(bug_name, _bug_now_type_out_of_sync);
        g_bug_creation_globals.bug_creation_pending = false;
    }
}

void create_and_upload_bug_files(char const * bug_name)
{
    c_block_detection_suspend_scope suspend_0(_block_detection_type_0);
    c_block_detection_suspend_scope suspend_1(_block_detection_type_1);

    if (!g_suppress_upload_debug)
    {
        if (g_bug_creation_globals.bug_upload_in_progress)
        {
            generate_event(_event_warning, "lifecycle: bug upload in progress, can't upload new bug");
        }
        else if (g_bug_creation_globals.bug_creation_pending)
        {
            generate_event(_event_warning, "lifecycle: bug creation pending, can't upload new bug");
        }
        else
        {
            bool create_bug = true;
            g_bug_creation_globals.bug_creation_pending = true;
            g_bug_creation_globals.include_minidump = true;
            csstrnzcpy(g_bug_creation_globals.bug_name, bug_name, sizeof(g_bug_creation_globals.bug_name));
            if (create_bug)
            {
                create_and_upload_bug_files_internal(bug_name, _bug_now_type_normal);
                g_bug_creation_globals.bug_creation_pending = false;
            }
        }
    }
}

void create_and_upload_bug_files_no_minidump(char const * bug_name)
{
    c_block_detection_suspend_scope suspend_0(_block_detection_type_0);
    c_block_detection_suspend_scope suspend_1(_block_detection_type_1);

    if (g_bug_creation_globals.bug_upload_in_progress)
    {
        generate_event(_event_warning, "lifecycle: bug upload in progress, can't upload new bug");
    }
    else if (g_bug_creation_globals.bug_creation_pending)
    {
        generate_event(_event_warning, "lifecycle: bug creation pending, can't upload new bug");
    }
    else
    {
        bool create_bug = true;
        g_bug_creation_globals.bug_creation_pending = true;
        g_bug_creation_globals.include_minidump = false;
        csstrnzcpy(g_bug_creation_globals.bug_name, bug_name, sizeof(g_bug_creation_globals.bug_name));
        if (create_bug)
        {
            create_and_upload_bug_files_internal(bug_name, _bug_now_type_no_minidump);
            g_bug_creation_globals.bug_creation_pending = false;
        }
    }
}

void bug_notify_core_creation(char const * core_name, bool success)
{
    if (g_bug_creation_globals.bug_creation_pending && strncmp(g_bug_creation_globals.bug_name, core_name, sizeof(g_bug_creation_globals.bug_name)) == 0)
    {
        assert_tag_debug_untracked_jul_11_2011(1008, !g_bug_creation_globals.bug_upload_in_progress);
        if (success)
        {
            create_and_upload_bug_files_internal(
                g_bug_creation_globals.bug_name,
                static_cast<e_bug_now_type>(g_bug_creation_globals.include_minidump == false));
        }
        else
        {
            generate_event(_event_warning, "lifecycle: core creation failed, not uploading bug files");
        }
        g_bug_creation_globals.bug_creation_pending = false;
    }
}

void crash_user_input_update(char * output_buffer, long output_buffer_length, long * scroll_offset)
{
    static bool initialized = false;
    if (!initialized)
    {
        terminal_gets_begin(&g_crash_text.crash_text_state);
        g_crash_text.crash_text_state.result[0] = '\0';
        g_crash_text.buffer[0] = '\0';
        g_crash_text.upload_in_progress = false;
        g_crash_text.upload_completed = false;
        initialized = true;
    }

    if (output_buffer != NULL && output_buffer_length > 0)
    {
        if (g_crash_text.upload_in_progress)
        {
            csstrnzcat(output_buffer, k_crash_text_prompt, output_buffer_length);
            csstrnzcat(output_buffer, g_crash_text.buffer, output_buffer_length);
            csstrnzcat(output_buffer, k_crash_text_submitting, output_buffer_length);
            if (g_crash_text.upload_completed)
            {
                csstrnzcat(output_buffer, k_crash_text_done, output_buffer_length);
            }
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(1061, VALID_COUNT(g_crash_text.crash_text_state.key_count, NUMBEROF(g_crash_text.crash_text_state.keys)));
            for (long key_index = 0; key_index < g_crash_text.crash_text_state.key_count; key_index++)
            {
                key_stroke * key = &g_crash_text.crash_text_state.keys[key_index];
                assert_tag_debug_untracked_jul_11_2011(1066, key->key_code!=NONE);
                switch (key->key_code)
                {
                case 56:
                case 102:
                    csstrnzcat(g_crash_text.buffer, g_crash_text.crash_text_state.result, sizeof(g_crash_text.buffer));
                    csstrnzcat(g_crash_text.buffer, "\r\n", sizeof(g_crash_text.buffer));
                    g_crash_text.crash_text_state.result[0] = '\0';
                    g_crash_text.end_count++;
                    break;
                case 78:
                    (*scroll_offset)++;
                    break;
                case 77:
                    (*scroll_offset)--;
                    break;
                default:
                    if (g_crash_text.end_count > 0)
                    {
                        g_crash_text.end_count--;
                    }
                    break;
                }
                if (g_crash_text.end_count >= 2)
                {
                    break;
                }
            }

            if (g_crash_text.end_count >= 2)
            {
                write_crash_text_buffer_to_disk();
                upload_crash_text_buffer();
            }
            else
            {
                csstrnzcat(output_buffer, k_crash_text_prompt, output_buffer_length);
                csstrnzcat(output_buffer, g_crash_text.buffer, output_buffer_length);
                csstrnzcat(output_buffer, g_crash_text.crash_text_state.result, output_buffer_length);
            }
        }
    }
}

void crash_user_input_upload_now(char const * text, long text_length)
{
    csstrnzcpy(g_crash_text.buffer, text, text_length);
    write_crash_text_buffer_to_disk();
    upload_crash_text_buffer();
}

void upload_delayed_bug_files(void)
{
    if (g_bug_creation_globals.bug_zip_and_upload_pending)
    {
        bool created = false;
        created = create_zip_from_files_in_bug_folder(g_bug_creation_globals.bug_name, &g_bug_creation_globals.bug_folder_path, _bug_now_type_out_of_sync);
        if (!created)
        {
            generate_event(_event_warning, "lifecycle: failed to create bug zip file for uploading");
        }
        else
        {
            upload_bug_zip_file(g_bug_creation_globals.bug_name, &g_bug_creation_globals.bug_folder_path, _bug_now_type_out_of_sync);
            g_bug_creation_globals.bug_zip_and_upload_pending = false;
        }
    }
}

static void create_and_upload_bug_files_internal(char const * bug_name, e_bug_now_type bug_now_type)
{
    assert_tag_debug_untracked_jul_11_2011(1320, bug_name);
    assert_tag_debug_untracked_jul_11_2011(1321, g_bug_creation_globals.bug_creation_pending);
    assert_tag_debug_untracked_jul_11_2011(1322, !g_bug_creation_globals.bug_upload_in_progress);

    if (!g_suppress_upload_debug)
    {
        c_static_string<128> bug_folder_path;
        main_loop_pregame_disable_push();
        if (!create_bug_folder(bug_name, &bug_folder_path))
        {
            generate_event(_event_critical, "upload_debug: failed to create bug folder, not uploading bug files.  Perhaps the bug name is too long?");
            output_message("upload_debug: failed to create bug folder, not uploading bug files.  Perhaps the bug name is too long?");
        }
        else
        {
            bool zip_created = false;
            bool include_minidump = (bug_now_type == _bug_now_type_normal);
            bool include_core = (bug_now_type != _bug_now_type_out_of_sync);
            g_bug_creation_globals.bug_zip_and_upload_pending = false;
            if (!game_in_progress())
            {
                include_core = false;
            }
            create_bug_files(bug_now_type, bug_name, &bug_folder_path, include_minidump, include_core);
            if (bug_now_type != _bug_now_type_out_of_sync)
            {
                zip_created = create_zip_from_files_in_bug_folder(bug_name, &bug_folder_path, bug_now_type);
                if (!zip_created)
                {
                    generate_event(_event_warning, "lifecycle: failed to create bug zip file for uploading");
                }
                else
                {
                    upload_bug_zip_file(bug_name, &bug_folder_path, bug_now_type);
                }
            }
            else
            {
                g_bug_creation_globals.bug_zip_and_upload_pending = true;
                g_bug_creation_globals.bug_folder_path = bug_folder_path;
                csstrnzcpy(g_bug_creation_globals.bug_name, bug_name, sizeof(g_bug_creation_globals.bug_name));
            }
        }
        main_loop_pregame_disable_pop();
    }
}

static void upload_bug_zip_file(char const * bug_name, c_static_string<128> * bug_folder_path, e_bug_now_type bug_now_type)
{
    c_static_string<128> bug_zip_file_name;
    build_bug_zip_file_name(bug_name, bug_folder_path, &bug_zip_file_name, bug_now_type);
    g_bug_creation_globals.bug_upload_in_progress = true;
    g_bug_creation_globals.bug_upload_warning_time = 0;
    netdebug_upload_file(NULL, bug_zip_file_name.get_string(), NULL, bug_zip_file_upload_callback, NULL);
}

static void build_bug_zip_file_name(char const * bug_name, c_static_string<128> * bug_folder_path, c_static_string<128> * bug_zip_out, e_bug_now_type bug_now_type)
{
    assert_tag_debug_untracked_jul_11_2011(1388, bug_name);
    assert_tag_debug_untracked_jul_11_2011(1389, bug_folder_path);
    assert_tag_debug_untracked_jul_11_2011(1390, bug_zip_out);

    switch (bug_now_type)
    {
    case _bug_now_type_normal:
        bug_zip_out->print("%s\\bug_%s.zip", bug_folder_path->get_string(), bug_name);
        break;
    case _bug_now_type_no_minidump:
        bug_zip_out->print("%s\\buglite_%s.zip", bug_folder_path->get_string(), bug_name);
        break;
    case _bug_now_type_out_of_sync:
        bug_zip_out->print("%s\\outofsync_%s.zip", bug_folder_path->get_string(), bug_name);
        break;
    }
}

static void bug_zip_file_upload_callback(bool success, void * context)
{
    g_bug_creation_globals.bug_upload_in_progress = false;
    if (success)
    {
        generate_event(_event_warning, "lifecycle: bug uploaded successfully to debug server");
    }
    else
    {
        generate_event(_event_warning, "lifecycle: bug FAILED to upload");
    }
}

static bool create_zip_from_files_in_bug_folder(char const * bug_name, c_static_string<128> * bug_folder_path, e_bug_now_type bug_now_type)
{
    s_file_reference files[64];
    long file_count = 0;
    bool success = false;
    s_file_reference folder;

    assert_tag_debug_untracked_jul_11_2011(1540, bug_folder_path);
    assert_tag_debug_untracked_jul_11_2011(1541, bug_name);

    file_reference_create_from_path(&folder, bug_folder_path->get_string(), true);
    file_count = find_files(0, &folder, NUMBEROF(files), files);
    if (file_count > 0)
    {
        zipFile zf = NULL;
        long zip_error = 0;
        c_static_string<128> bug_zip_file_name;

        build_bug_zip_file_name(bug_name, bug_folder_path, &bug_zip_file_name, bug_now_type);
        zf = zipOpen(bug_zip_file_name.get_string(), 0);
        if (zf != NULL)
        {
            for (long file_index = 0; file_index < file_count; file_index++)
            {
                bug_add_file_to_zip(zf, &files[file_index]);
            }
        }
        else
        {
            generate_event(_event_critical, "upload_debug: Failed to open zip file '%s', perhaps the bug name is too long?", bug_zip_file_name.get_string());
            output_message("upload_debug: Failed to open zip file '%s', perhaps the bug name is too long?", bug_zip_file_name.get_string());
        }
        zip_error = zipClose(zf, NULL);
        if (zip_error != 0)
        {
            generate_event(_event_warning, "filed to close zip archive");
        }
        else
        {
            success = true;
        }
    }

    return success;
}

static bool bug_add_file_to_zip(zipFile zf, s_file_reference * file)
{
    bool success = false;
    unsigned char file_buffer[1024];
    long const k_zip_write_buffer_size = 1024;
    zip_fileinfo zfi = { 0 };
    unsigned long file_open_error = 0;
    unsigned long file_size = 0;
    long zip_error = 0;

    assert_tag_debug_untracked_jul_11_2011(1421, zf);
    assert_tag_debug_untracked_jul_11_2011(1422, file);

    char file_name[256];
    file_reference_get_filename(file, file_name);
    success = file_open(file, _permission_read_bit, &file_open_error);
    if (!success)
    {
        generate_event(_event_warning, "failed to open file to write to zip");
        file_close(file);
        goto exit;
    }

    zip_error = zipOpenNewFileInZip(zf, file_name, &zfi, NULL, 0, NULL, 0, NULL, Z_DEFLATED, Z_BEST_SPEED);
    if (zip_error != 0)
    {
        generate_event(_event_warning, "bug_add_file_to_zip failed to open new zip file in archive for writing, error %d", zip_error);
        file_close(file);
        goto exit;
    }

    file_get_size(file, &file_size);
    while (file_size > 0)
    {
        unsigned long bytes_read = file_size >= static_cast<unsigned long>(k_zip_write_buffer_size)
            ? static_cast<unsigned long>(k_zip_write_buffer_size)
            : file_size;
        if (!file_read(file, bytes_read, true, file_buffer))
        {
            generate_event(_event_warning, "failed to read from file");
            goto exit;
        }
        zip_error = zipWriteInFileInZip(zf, file_buffer, bytes_read);
        if (zip_error != 0)
        {
            generate_event(_event_warning, "failed to write to zip file in archive, error %d", zip_error);
            file_close(file);
            goto exit;
        }
        else
        {
            file_size -= bytes_read;
        }
    }

    zip_error = zipCloseFileInZip(zf);
    if (zip_error != 0)
    {
        generate_event(_event_warning, "failed to close zip file in archive, error %d", zip_error);
        file_close(file);
        goto exit;
    }

    file_close(file);
    success = true;
exit:
    return success;
}

static void create_bug_files(e_bug_now_type bug_now_type, char const * bug_name, c_static_string<128> * bug_folder_path, bool include_minidump, bool include_core)
{
    assert_tag_debug_untracked_jul_11_2011(1595, bug_folder_path);

    if (bug_now_type != _bug_now_type_out_of_sync)
    {
        create_bug_screenshot(bug_folder_path);
    }
    if (include_minidump)
    {
        create_bug_minidump(bug_name, bug_folder_path);
    }
    if (include_core)
    {
        create_bug_core_file(bug_name, bug_folder_path);
    }
    create_bug_info_file(bug_folder_path);
    create_bug_logs(bug_folder_path);
    create_bug_camera_location(bug_folder_path);
    create_bug_stream_manager_core(bug_folder_path);
}

static void create_bug_minidump(char const * bug_name, c_static_string<128> * bug_folder_path)
{
    c_static_string<256> dump_path;
    c_static_string<256> stream_path;

    assert_tag_debug_untracked_jul_11_2011(1170, bug_name);
    assert_tag_debug_untracked_jul_11_2011(1171, bug_folder_path);

    dump_path.print("%s\\%s_%s", bug_folder_path->get_string(), bug_name, k_crash_minidump_file_name);
    stream_path.print("%s\\%s_memory_stream.stream", bug_folder_path->get_string(), bug_name);
    minidump_now(dump_path.get_string());
}

static void create_bug_screenshot(c_static_string<128> * bug_folder_path)
{
    c_static_string<256> screenshot_path;

    assert_tag_debug_untracked_jul_11_2011(1186, bug_folder_path);

    screenshot_path.print("%s\\bug_screenshot.dds", bug_folder_path->get_string());
    rasterizer_dump_display_to_dds(screenshot_path.get_string(), false);
}

static void create_bug_core_file(char const * bug_name, c_static_string<128> * bug_folder_path)
{
}

static void create_bug_info_file(c_static_string<128> * bug_folder_path)
{
    c_static_string<256> status_path;
    unsigned long file_open_error;
    s_file_reference file;

    status_path.print("%s\\bug_info.txt", bug_folder_path->get_string());
    file_reference_create_from_path(&file, status_path.get_string(), false);
    if (file_exists(&file))
    {
        file_delete(&file);
    }
    if (file_create(&file) && file_open(&file, _permission_write_bit, &file_open_error))
    {
        main_status_dump(&file);
        file_close(&file);
    }
}

static void create_bug_logs(c_static_string<128> * bug_folder_path)
{
    assert_tag_debug_untracked_jul_11_2011(1276, bug_folder_path);

    generate_upload_files(_upload_type_bug_report, create_bug_log_file_callback, const_cast<char *>(bug_folder_path->get_string()));
}

static void create_bug_log_file_callback(s_file_reference * file, void * user_data)
{
    char const * bug_folder_path = static_cast<char const *>(user_data);
    c_static_string<256> dest_path;
    s_file_reference destination_file;
    char log_name[256] = { 0 };

    assert_tag_debug_untracked_jul_11_2011(1262, bug_folder_path);

    file_reference_get_name(file, 12, log_name);
    dest_path.print("%s\\%s", bug_folder_path, log_name);
    file_reference_create_from_path(&destination_file, dest_path.get_string(), false);
    file_copy_to(file, &destination_file, true);
}

static void create_bug_camera_location(c_static_string<128> * bug_folder_path)
{
    c_static_string<128> camera_name;
    c_debug_output_path debug_output_path;
    char const * prefix = strstr(bug_folder_path->get_string(), debug_output_path.get_root());
    if (prefix != NULL)
    {
        camera_name.set(prefix + strlen(debug_output_path.get_root()));
        camera_name.append("\\bug_now_debug_camera");
        director_save_camera_named(camera_name.get_string());
    }
}

static void create_bug_stream_manager_core(c_static_string<128> * bug_folder_path)
{
    c_static_string<128> core_path;
    core_path.set(bug_folder_path->get_string());
    core_path.append("\\str_mgr_core.bin");
    stream_manager_save_core(core_path.get_string());
}

static bool create_bug_folder(char const * bug_name, c_static_string<128> * bug_folder_path)
{
    bool success = false;
    s_file_reference reference;

    assert_tag_debug_untracked_jul_11_2011(1630, bug_name);
    assert_tag_debug_untracked_jul_11_2011(1631, bug_folder_path);

    build_bug_folder_path_by_bug_name(bug_name, bug_folder_path);
    file_reference_create_from_path(&reference, bug_folder_path->get_string(), true);
    file_create_parent_directories_if_not_present(&reference);
    directory_create_or_delete_contents(bug_folder_path->get_string());
    if (file_exists(&reference))
    {
        success = true;
    }
    return success;
}

static void build_bug_folder_path_by_bug_name(char const * bug_name, c_static_string<128> * bug_path_out)
{
    c_debug_output_path debug_output_path;

    assert_tag_debug_untracked_jul_11_2011(1154, bug_name);
    assert_tag_debug_untracked_jul_11_2011(1155, bug_path_out);

    bug_path_out->print("%s%s", debug_output_path.get_path(k_root_test_folder), bug_name);
}

void runtime_crash_file_register(char const * file_name)
{
    if (file_name != NULL)
    {
        if (g_runtime_crash_file_globals.file_count >= static_cast<long>(NUMBEROF(g_runtime_crash_file_globals.crash_files)))
        {
            generate_event(_event_warning, "exceeded max count of runtime crash files, not adding %s to the list", file_name);
        }
        else
        {
            for (long file_index = 0; file_index < NUMBEROF(g_runtime_crash_file_globals.crash_files); file_index++)
            {
                s_runtime_crash_file * current_crash_file = &g_runtime_crash_file_globals.crash_files[file_index];
                if (!current_crash_file->registered)
                {
                    csstrnzcpy(current_crash_file->file_name, file_name, sizeof(current_crash_file->file_name));
                    current_crash_file->registered = true;
                    g_runtime_crash_file_globals.file_count++;
                    break;
                }
            }
        }
    }
}

void runtime_crash_file_unregister(char const * file_name)
{
    if (file_name != NULL)
    {
        for (long file_index = 0; file_index < NUMBEROF(g_runtime_crash_file_globals.crash_files); file_index++)
        {
            s_runtime_crash_file * current_crash_file = &g_runtime_crash_file_globals.crash_files[file_index];
            if (strncmp(current_crash_file->file_name, file_name, sizeof(current_crash_file->file_name)) == 0)
            {
                current_crash_file->registered = false;
                g_runtime_crash_file_globals.file_count--;
                assert_tag_debug_untracked_jul_11_2011(2413, g_runtime_crash_file_globals.file_count >= 0);
                break;
            }
        }
    }
}

long runtime_crash_file_get_file_list(long maximum_file_count, s_file_reference * out_file_list)
{
    long count = g_runtime_crash_file_globals.file_count > maximum_file_count
        ? maximum_file_count
        : g_runtime_crash_file_globals.file_count;
    long files_added = 0;
    for (long file_index = 0; file_index < NUMBEROF(g_runtime_crash_file_globals.crash_files); file_index++)
    {
        s_runtime_crash_file const * current_crash_file = &g_runtime_crash_file_globals.crash_files[file_index];
        if (current_crash_file->registered)
        {
            file_reference_create_from_path(&out_file_list[files_added], current_crash_file->file_name, false);
            files_added++;
            if (files_added >= count)
            {
                break;
            }
        }
    }
    return count;
}

long init_txt_get_file_list(long maximum_file_count, s_file_reference * out_file_list)
{
    long count = console_get_init_file_count() > maximum_file_count
        ? maximum_file_count
        : console_get_init_file_count();
    long files_added = 0;
    while (files_added < count)
    {
        char * init_file_name = console_get_init_file_name(shell_application_type(), static_cast<e_init_file_type>(files_added));
        if (init_file_name != NULL)
        {
            file_reference_create_from_path(&out_file_list[files_added], init_file_name, false);
            files_added++;
        }
    }
    return files_added;
}

void upload_minidump_and_screenshot_sequentially(void)
{
    c_crash_report_output_path crash_output_path;
    g_upload_debug_globals.archive_upload_in_progress = true;
    g_upload_debug_globals.current_count.set(0);
    g_upload_debug_globals.total_count.set(100);
    progress_new("uploading crash files");
    progress_update(0, 1);
    if (network_configuration_get_minidump_generation_type() == _minidump_generation_none)
    {
        netdebug_upload_file(NULL, crash_output_path.get_path(k_screenshot_file), upload_debug_update_callback, upload_debug_completion_callback, NULL);
    }
    else
    {
        netdebug_upload_file(NULL, crash_output_path.get_path(k_crash_minidump_file_name), upload_debug_update_callback, upload_debug_minidump_sequential_completion_callback, NULL);
    }
}

static void upload_debug_update_callback(long current_count, long total_count)
{
    g_upload_debug_globals.current_count = current_count;
    g_upload_debug_globals.total_count = total_count;
}

static void upload_debug_completion_callback(bool success, void * discard)
{
    g_upload_debug_globals.archive_upload_in_progress = false;
    g_upload_debug_globals.archive_upload_complete = true;
    g_upload_debug_globals.archive_upload_success = success;
    progress_done();
    if (success)
    {
        event_legacy(_event_message, "automation: ### crash upload succeeded");
    }
    else
    {
        event_legacy(_event_message, "automation: ### crash upload failed");
    }
    event_legacy(_event_message, "automation: ### crash upload completed");
}

static void upload_debug_minidump_sequential_completion_callback(bool success, void * discard)
{
    if (success)
    {
        c_crash_report_output_path crash_output_path;
        g_upload_debug_globals.current_count.set(0);
        g_upload_debug_globals.total_count.set(100);
        netdebug_upload_file(NULL, crash_output_path.get_path(k_screenshot_file), upload_debug_update_callback, upload_debug_completion_callback, NULL);
    }
    else
    {
        g_upload_debug_globals.archive_upload_success = false;
        g_upload_debug_globals.archive_upload_in_progress = false;
        g_upload_debug_globals.archive_upload_complete = true;
        upload_debug_completion_callback(false, NULL);
    }
}

void create_and_upload_zip_archive(void)
{
    bool result = false;
    if (!g_fake_minidump_creation)
    {
        result = upload_debug_create_archive();
    }
    else
    {
        result = upload_debug_create_fake_archive();
    }

    if (result)
    {
        c_crash_report_output_path crash_output_path;
        unsigned long size;
        s_file_reference file;
        file_reference_create_from_path(&file, crash_output_path.get_path(k_crash_file_archive), false);
        file_get_size(&file, &size);

        assert_tag_debug_untracked_jul_11_2011(2547, size > 0);

        g_upload_debug_globals.archive_upload_in_progress = true;
        g_upload_debug_globals.current_count.set(0);
        g_upload_debug_globals.total_count.set(100);
        progress_new("uploading crash files");
        progress_update(0, 1);
        netdebug_upload_file(NULL, crash_output_path.get_path(k_crash_file_archive), upload_debug_update_callback, upload_debug_completion_callback, NULL);
    }
    else
    {
        upload_debug_completion_callback(false, NULL);
    }
}

void upload_debug_update(void)
{
    if (g_bug_creation_globals.bug_upload_in_progress)
    {
        if (system_milliseconds() > g_bug_creation_globals.bug_upload_warning_time + 500)
        {
            output_message("bug now uploading.  please wait...");
            g_bug_creation_globals.bug_upload_warning_time = system_milliseconds();
        }
        g_bug_creation_globals.bug_upload_last_was_in_progress = 1;
    }
    else if (g_bug_creation_globals.bug_upload_last_was_in_progress)
    {
        output_message("bug now uploading completed.");
        g_bug_creation_globals.bug_upload_last_was_in_progress = 0;
    }
}

static long generate_upload_files(e_upload_type upload_type, void (* const callback_routine)(s_file_reference *, void *), void * callback_context)
{
    long total_file_count = 0;

    assert_tag_debug_untracked_jul_11_2011(2597, VALID_INDEX(upload_type, k_upload_type_count));
    assert_tag_debug_untracked_jul_11_2011(2598, callback_routine);

    for (long table_index = 0; table_index < 2; table_index++)
    {
        long table_count = table_index == 0
            ? NUMBEROF(g_legacy_upload_debug_table)
            : NUMBEROF(g_new_upload_debug_table);

        for (long entry_index = 0; entry_index < table_count; entry_index++)
        {
            long file_count = 0;
            s_file_reference datum_file_list[128];

            if (table_index == 0)
            {
                s_legacy_upload_debug_datum const * datum = &g_legacy_upload_debug_table[entry_index];
                if (datum->init_proc != NULL && (upload_type != _upload_type_bug_report || datum->include_in_bug_report))
                {
                    file_count = datum->init_proc(NUMBEROF(datum_file_list), datum_file_list);
                    assert_tag_debug_untracked_jul_11_2011(2618, file_count<=NUMBEROF(datum_file_list));
                }
            }
            else
            {
                c_file_path new_file_list[128];
                s_new_upload_debug_datum const * new_datum = &g_new_upload_debug_table[entry_index];
                if (new_datum->init_proc != NULL && (upload_type != _upload_type_bug_report || new_datum->include_in_bug_report))
                {
                    file_count = new_datum->init_proc(NUMBEROF(new_file_list), new_file_list);
                    assert_tag_debug_untracked_jul_11_2011(2630, file_count<=NUMBEROF(new_file_list));
                    for (long file_index = 0; file_index < file_count; file_index++)
                    {
                        s_static_string<256> path_string;
                        file_reference_create_from_path(&datum_file_list[file_index], new_file_list[file_index].get_path(&path_string), false);
                    }
                }
            }

            for (long file_index = 0; file_index < file_count; file_index++)
            {
                if (file_exists(&datum_file_list[file_index]))
                {
                    callback_routine(&datum_file_list[file_index], callback_context);
                    total_file_count++;
                }
            }
        }
    }

    return total_file_count;
}

template<long k_maximum_count>
char * c_file_path::get_path(s_static_string<k_maximum_count> * out_path) const
{
    return get_path(out_path->get_buffer(), s_static_string<k_maximum_count>::max_length());
}

char * c_file_path::get_path(char * buffer, long maximum_length) const
{
    return get(29, buffer, maximum_length);
}
