#pragma once
#ifndef __UPLOAD_DEBUG_H__
#define __UPLOAD_DEBUG_H__

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\cseries\minidump_writer.h"
#include "omaha\interface\terminal.h"
#include "omaha\main\main_block_detection.h"
#include "omaha\shell\shell.h"
#include "omaha\tag_files\files.h"

/* ---------- constants */

enum e_upload_type
{
    _upload_type_legacy = 0,
    _upload_type_bug_report = 1,
    k_upload_type_count = 2,
};

enum e_bug_now_type
{
    _bug_now_type_normal = 0,
    _bug_now_type_no_minidump = 1,
    _bug_now_type_out_of_sync = 2,
    k_bug_now_type_count = 3,
};

enum e_debug_memory_flags
{
    _debug_memory_flag_none = 0,
};

enum e_init_file_type
{
    _init_file_type_0 = 0,
};

/* ---------- definitions */

class c_file_path
{
public:
    char * get(unsigned long flags, char * buffer, long maximum_length) const;
    char * get_path(char * buffer, long maximum_length) const;
    template<long k_maximum_count>
    char * get_path(s_static_string<k_maximum_count> * out_path) const;

private:
    unsigned char m_storage[264];
};

struct s_legacy_upload_debug_datum
{
    long (*init_proc)(long maximum_file_count, s_file_reference * out_file_list);
    bool include_in_bug_report;
};

struct s_new_upload_debug_datum
{
    long (*init_proc)(long maximum_file_count, c_file_path * out_file_list);
    bool include_in_bug_report;
};

struct _g_upload_debug_globals
{
    c_synchronized_int32 archive_upload_in_progress;
    c_synchronized_int32 archive_upload_complete;
    c_synchronized_int32 archive_upload_success;
    c_synchronized_int32 current_count;
    c_synchronized_int32 total_count;
};

struct s_crash_text
{
    terminal_gets_state crash_text_state;
    short end_count;
    char buffer[1024];
    bool upload_in_progress;
    bool upload_completed;
};

struct _g_bug_creation_globals
{
    bool bug_upload_in_progress;
    bool bug_creation_pending;
    bool bug_zip_and_upload_pending;
    bool include_minidump;
    unsigned long bug_upload_warning_time;
    long bug_upload_last_was_in_progress;
    char bug_name[128];
    long auto_bug_index;
    c_static_string<128> bug_folder_path;
};

struct s_runtime_crash_file
{
    char file_name[260];
    bool registered;
};

struct s_runtime_crash_file_globals
{
    s_runtime_crash_file crash_files[512];
    long file_count;
};

class c_debug_memory_minidump_writer
{
public:
    c_debug_memory_minidump_writer(void);
    virtual void write_memory_block_to_stream(void const * address, unsigned int block_size) = 0;
};

class c_minidump_stream : public c_debug_memory_minidump_writer
{
public:
    c_minidump_stream(char const * stream_file_name);
    c_minidump_stream(char const * stream_file_name, long memory_block_count);
    ~c_minidump_stream(void);

    virtual void write_memory_block_to_stream(void const * address, unsigned int block_size);
    long get_memory_block_count(void) const;
    void * read_memory_from_stream(long * memory_block_size_out, __int64 * address_out);

private:
    bool open_stream_for_reading(void);
    bool open_stream_for_writing(void);
    bool write_stream_header(void);
    bool read_stream_header(void);

    long m_memory_block_count;
    long m_current_memory_block_index;
    void * m_current_memory_block;
    long m_current_memory_block_size;
    __int64 m_current_address;
    s_file_reference m_stream_file_reference;
    bool m_file_reference_initialized;
    bool m_reading_from_stream;
};

/* ---------- prototypes */

extern long saved_film_manager_upload_start(long maximum_file_count, s_file_reference * out_file_list);
extern bool upload_debug_start(void);
extern bool upload_debug_complete(bool * success);
extern bool upload_debug_get_output(char * buffer, long buffer_length);
extern bool upload_debug_create_archive(void);
extern bool upload_debug_create_fake_archive(void);
extern void crash_text_buffer_upload_callback(bool success, void * discard);
extern bool write_crash_text_buffer_to_disk(void);
extern void upload_crash_text_buffer(void);
extern long upload_screenshot_start(long maximum_file_count, s_file_reference * out_file_list);
extern long crash_user_input_get_offset(long target_line, long * out_line_count, char const * buffer, long buffer_length);
extern void create_and_upload_bug_files_auto_name(bool include_minidump);
extern void create_and_upload_bug_files_for_out_of_sync(char const * bug_name);
extern void create_and_upload_bug_files(char const * bug_text);
extern void create_and_upload_bug_files_no_minidump(char const * bug_name);
extern void bug_notify_core_creation(char const * core_name, bool success);
extern void crash_user_input_update(char * output_buffer, long output_buffer_length, long * scroll_offset);
extern void crash_user_input_upload_now(char const * text, long text_length);
extern void upload_delayed_bug_files(void);
extern void runtime_crash_file_register(char const * file_name);
extern void runtime_crash_file_unregister(char const * file_name);
extern long runtime_crash_file_get_file_list(long maximum_file_count, s_file_reference * out_file_list);
extern long init_txt_get_file_list(long maximum_file_count, s_file_reference * out_file_list);
extern void upload_minidump_and_screenshot_sequentially(void);
extern void create_and_upload_zip_archive(void);
extern void upload_debug_update(void);

// External engine dependencies used by upload_debug.cpp
extern bool data_mine_uploading_files(void);
extern char const * data_mine_usability_get_mission_segment(void);
extern void create_session_description(void);
extern void netdebug_upload_file(char const * server, char const * file_path, void (*update_callback)(long, long), void (*completion_callback)(bool, void *), void * context);
extern e_minidump_generation network_configuration_get_minidump_generation_type(void);
extern void main_loop_pregame_disable_push(void);
extern void main_loop_pregame_disable_pop(void);
extern void main_status_dump(s_file_reference * file);
extern long main_get_crash_info_status_file_list(long maximum_file_count, s_file_reference * out_file_list);
extern void minidump_now(char const * file_name);
extern bool rasterizer_dump_display_to_dds(char const * file_name, bool unknown);
extern void debug_menu_close(void);
extern void director_save_camera_named(char const * name);
extern void stream_manager_save_core(char const * file_name);
extern bool game_in_progress(void);
extern void output_message(char const * format, ...);
extern unsigned long system_milliseconds(void);
extern void * debug_malloc(unsigned int size, e_debug_memory_flags flags, char const * file, long line, long arg5, char const * arg6, char const * arg7, char const * arg8);
extern void debug_free(void * ptr, char const * file, long line);
extern long find_files(unsigned long flags, s_file_reference const * directory, long maximum_count, s_file_reference * out_references);
extern void directory_create_or_delete_contents(char const * path);
extern long console_get_init_file_count(void);
extern char * console_get_init_file_name(e_shell_application_type application_type, e_init_file_type file_type);
extern long upload_gamestate_allocation_file_start(long maximum_file_count, s_file_reference * out_file_list);
extern long upload_minidump_start(long maximum_file_count, s_file_reference * out_file_list);
extern long upload_camera_start(long maximum_file_count, s_file_reference * out_file_list);
extern long upload_game_engine_candy_monitor_dump_start(long maximum_file_count, s_file_reference * out_file_list);
extern long debug_memory_start_upload_heap_dump(long maximum_file_count, c_file_path * out_file_list);
extern long events_build_snapshot_files(long maximum_file_count, c_file_path * out_file_list);

extern char * file_reference_get_filename(s_file_reference const * reference, char * filename, long maximum_length);
template<long k_maximum_length>
char * file_reference_get_filename(s_file_reference const * reference, char (&filename)[k_maximum_length])
{
    return file_reference_get_filename(reference, filename, k_maximum_length);
}

/* ---------- globals */

extern char const * const k_root_test_folder;
extern char const * const k_crash_text_prompt;
extern char const * const k_crash_text_submitting;
extern char const * const k_crash_text_done;
extern char const * const k_crash_minidump_file_name;
extern char const * const k_crash_text_out_file;
extern char const * const k_crash_file_archive;
extern char const * k_screenshot_file;
extern bool g_fake_minidump_creation;
extern bool g_suppress_upload_debug;
extern s_crash_text g_crash_text;
extern s_runtime_crash_file_globals g_runtime_crash_file_globals;
extern _g_upload_debug_globals g_upload_debug_globals;
extern _g_bug_creation_globals g_bug_creation_globals;

/* ---------- public code */

#endif // __UPLOAD_DEBUG_H__
