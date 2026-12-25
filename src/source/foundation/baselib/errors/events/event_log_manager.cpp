#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\errors\\events\\event_log_manager.cpp"

/* ---------- headers */

#include "foundation\baselib\errors\events\event_log_manager.h"
#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\errors\events\event_globals.h"
#include "foundation\baselib\files\file_synchronous_utilities.h"
#include "foundation\baselib\files\file_synchronous_utilities_windows.h"

/* ---------- constants */

char const * const k_banner_string = "============================================================================================";

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_event_log_manager::initialize(c_event_log_folder_manager * folder_manager)
{
    assert_tag_debug_untracked_jul_11_2011(29, folder_manager);
    m_folder_manager = folder_manager;
    m_retain_open_files = false;
    m_event_logs.clear();
}

void c_event_log_manager::dispose(void)
{
    close_all_logs();
    m_event_logs.clear();
}

e_event_log_index c_event_log_manager::create_log(char const * filename, s_flags<e_event_log_flags, unsigned long, k_event_log_flags_count> flags)
{
    e_event_log_index event_log_index = k_event_log_invalid;

    assert_tag_debug_untracked_jul_11_2011(49, filename);
    event_log_index = find_existing_event_log(filename, flags);
    if (event_log_index == k_event_log_invalid && !m_event_logs.full())
    {
        s_event_log * event_log = NULL;
        event_log_index = static_cast<e_event_log_index>(m_event_logs.push());
        event_log = m_event_logs.get(event_log_index);
        csmemset(event_log, 0, sizeof(*event_log));
        event_log->filename.set(filename);
        event_log->flags = flags;
    }

    return event_log_index;
}

bool c_event_log_manager::log_is_valid(e_event_log_index event_log_index) const
{
    return m_event_logs.valid(event_log_index);
}

void c_event_log_manager::begin_writing(e_event_log_index event_log_index)
{
    s_event_log * event_log = m_event_logs.get(event_log_index);
    if (can_write_to_event_log(event_log, m_folder_manager->has_subfolder()))
    {
        log_file_open(event_log_index);
    }
}

void c_event_log_manager::write_to_log(e_event_log_index event_log_index, e_write_buffer_mode buffer_mode, char const * string)
{
    s_event_log * event_log = m_event_logs.get(event_log_index);
    if (!event_log->file_open)
    {
        begin_writing(event_log_index);
    }

    if (event_log->file_open)
    {
        if (!event_log->banner_written)
        {
            s_static_string<1024> banner;
            banner.print("\r\n\r\n%s\r\n%s\r\n%s\r\n\r\n\r\n", k_banner_string, version_get_full_string(), k_banner_string);
            log_file_write_internal(event_log_index, buffer_mode, banner.get_string());
            event_log->banner_written = true;
        }

        log_file_write_internal(event_log_index, buffer_mode, string);
    }
}

void c_event_log_manager::flush_all_open_logs(void)
{
    for (e_event_log_index event_log_index = _event_log_index_first; event_log_index < m_event_logs.count(); ++event_log_index)
    {
        s_event_log * event_log = m_event_logs.get(event_log_index);
        if (event_log->file_open)
        {
            event_log->output_buffer.flush();
            if (!get_retain_open_files())
            {
                log_file_close(event_log_index);
            }
        }
    }
}

bool c_event_log_manager::get_retain_open_files(void) const
{
    return m_retain_open_files;
}

void c_event_log_manager::touch_all_logs(void)
{
    for (e_event_log_index event_log_index = _event_log_index_first; event_log_index < m_event_logs.count(); ++event_log_index)
    {
        write_to_log(event_log_index, _write_buffer_mode_flush, "");
    }
}

void c_event_log_manager::close_all_logs(void)
{
    for (e_event_log_index event_log_index = _event_log_index_first; event_log_index < m_event_logs.count(); ++event_log_index)
    {
        s_event_log * event_log = m_event_logs.get(event_log_index);
        if (event_log->file_open)
        {
            log_file_close(event_log_index);
        }
    }
}

void c_event_log_manager::reset_all_logs_for_redirect(void)
{
    for (e_event_log_index event_log_index = _event_log_index_first; event_log_index < m_event_logs.count(); ++event_log_index)
    {
        s_event_log * event_log = m_event_logs.get(event_log_index);
        if (event_log->file_open)
        {
            log_file_close(event_log_index);
            event_log->file_created = false;
        }
    }
}

long c_event_log_manager::get_log_paths(long maximum_path_count, c_file_path * out_log_paths)
{
    long path_count = 0;

    assert_tag_debug_untracked_jul_11_2011(191, out_log_paths);
    for (e_event_log_index event_log_index = _event_log_index_first; event_log_index < m_event_logs.count(); ++event_log_index)
    {
        s_event_log * event_log = m_event_logs.get(event_log_index);
        if (event_log->path_valid && path_count < maximum_path_count)
        {
            out_log_paths[path_count] = event_log->path;
            path_count++;
        }
    }

    return path_count;
}

/* ---------- private code */

bool c_event_log_manager::can_write_to_event_log(s_event_log const * event_log, bool has_subfolder)
{
    return has_subfolder ? !event_log->flags.test(_event_log_requires_no_subfolder_bit) : !event_log->flags.test(_event_log_requires_subfolder_bit);
}

bool c_event_log_manager::log_file_open(e_event_log_index event_log_index)
{
    s_event_log * event_log = m_event_logs.get(event_log_index);
    if (!event_log->file_open)
    {
        if (!event_log->file_created)
        {
            e_report_file_location location = event_log->flags.test(_event_log_use_root_directory_bit) ? _report_file_location_root : _report_file_location_reports_directory;
            e_file_overwrite_mode overwrite_mode = event_log->flags.test(_event_log_append_bit) ? _file_overwrite_never : _file_overwrite_always;

            m_folder_manager->build_report_file_path(event_log->filename, location, &event_log->path);
            event_log->file_created = true;
            file_create_parent_directories(&event_log->path);
            file_create(&event_log->path, overwrite_mode);
            if (event_log->flags.test(_event_log_trim_bit))
            {
                unsigned int const trim_size = 256 * 1024;
                file_trim_fast(&event_log->path, trim_size, m_trim_buffer.get_elements(), m_trim_buffer.get_total_element_size());
            }
        }

        {
            c_flags_zero_init<e_file_open_flags, unsigned long, 8> flags;
            flags.set(_file_open_write_bit, true);
            flags.set(_file_open_write_append_bit, true);
            flags.set(_file_open_write_allow_read_bit, true);
            if (file_open(&event_log->path, flags, _file_error_normal, &event_log->file) == _file_open_succeeded)
            {
                event_log->output_buffer.attach_file(&event_log->file);
                event_log->file_open = true;
                event_log->path_valid = true;
            }
            else
            {
                s_static_string<256> full_path;
                events_internal_error("events:log_manager: failed to open log file '%s'", event_log->path.get_full_path(full_path.get_buffer()));
            }
        }
    }

    return event_log->file_open;
}

void c_event_log_manager::log_file_write_internal(e_event_log_index event_log_index, e_write_buffer_mode buffer_mode, char const * string)
{
    s_event_log * event_log = m_event_logs.get(event_log_index);
    if (event_log->file_open)
    {
        long string_length = csstrnlen(string, 2048);
        if (buffer_mode == _write_buffer_mode_cache)
        {
            event_log->output_buffer.write(string_length, string);
        }
        else
        {
            event_log->output_buffer.flush();
            file_print(&event_log->file, string);
        }
    }
}

void c_event_log_manager::log_file_close(e_event_log_index event_log_index)
{
    s_event_log * event_log = m_event_logs.get(event_log_index);
    if (event_log->file_open)
    {
        event_log->output_buffer.release_file();
        file_close(&event_log->file);
        event_log->file_open = false;
    }
}

e_event_log_index c_event_log_manager::find_existing_event_log(char const * filename, s_flags<e_event_log_flags, unsigned long, k_event_log_flags_count> flags)
{
    e_event_log_index existing_log_index = k_event_log_invalid;

    assert_tag_debug_untracked_jul_11_2011(316, filename);
    for (e_event_log_index event_log_index = _event_log_index_first; existing_log_index == k_event_log_invalid && event_log_index < m_event_logs.count(); ++event_log_index)
    {
        s_event_log * event_log = m_event_logs.get(event_log_index);
        if (event_log->filename.is_equal(filename) && event_log->flags == flags)
        {
            existing_log_index = event_log_index;
        }
    }

    return existing_log_index;
}
