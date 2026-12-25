#pragma once
#ifndef __EVENT_LOG_MANAGER_H__
#define __EVENT_LOG_MANAGER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\flags.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\errors\events\event_log_folder_manager.h"
#include "foundation\baselib\errors\events\event_log_interface.h"
#include "foundation\baselib\errors\events\file_output_buffer.h"
#include "foundation\baselib\files\file_path.h"
#include "foundation\baselib\files\file_synchronous_io.h"

/* ---------- constants */

/* ---------- definitions */

class c_event_log_manager
{
public:
    enum e_write_buffer_mode
    {
        _write_buffer_mode_cache = 0,
        _write_buffer_mode_flush = 1,
    };

    void initialize(c_event_log_folder_manager * folder_manager);
    void dispose(void);
    e_event_log_index create_log(char const * filename, s_flags<e_event_log_flags, unsigned long, k_event_log_flags_count> flags);
    bool log_is_valid(e_event_log_index event_log_index) const;
    void begin_writing(e_event_log_index event_log_index);
    void write_to_log(e_event_log_index event_log_index, e_write_buffer_mode buffer_mode, char const * string);
    void flush_all_open_logs(void);
    bool get_retain_open_files(void) const;
    void set_retain_open_files(bool retain_open_files)
    {
        m_retain_open_files = retain_open_files;
    }
    void touch_all_logs(void);
    void close_all_logs(void);
    void reset_all_logs_for_redirect(void);
    long get_log_paths(long maximum_path_count, c_file_path * out_log_paths);

private:
    struct s_event_log
    {
        s_static_string<256> filename;
        s_flags<e_event_log_flags, unsigned long, k_event_log_flags_count> flags;
        bool file_created;
        bool path_valid;
        bool banner_written;
        bool file_open;
        c_file_path path;
        s_file_accessor file;
        c_file_output_buffer output_buffer;
    };

    static bool can_write_to_event_log(s_event_log const * event_log, bool has_subfolder);
    bool log_file_open(e_event_log_index event_log_index);
    void log_file_write_internal(e_event_log_index event_log_index, e_write_buffer_mode buffer_mode, char const * string);
    void log_file_close(e_event_log_index event_log_index);
    e_event_log_index find_existing_event_log(char const * filename, s_flags<e_event_log_flags, unsigned long, k_event_log_flags_count> flags);

    c_event_log_folder_manager * m_folder_manager;
    bool m_retain_open_files;
    c_static_stack<s_event_log, k_maximum_event_logs> m_event_logs;
    s_static_array<unsigned char, 65536> m_trim_buffer;
};

/* ---------- prototypes */

/* ---------- globals */

extern char const * const k_banner_string;

/* ---------- public code */

#endif // __EVENT_LOG_MANAGER_H__

