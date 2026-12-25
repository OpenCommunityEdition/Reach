#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\errors\\events\\event_log_folder_manager.cpp"

/* ---------- headers */

#include "foundation\baselib\errors\events\event_log_folder_manager.h"
#include "foundation\baselib\files\debug_paths.h"
#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

char const * const k_reports_directory_name = "reports";

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_event_log_folder_manager::initialize(void)
{
    m_subfolder.clear();
}

void c_event_log_folder_manager::dispose(void)
{
    release_report_directory_lock();
}

void c_event_log_folder_manager::obtain_report_directory_lock(void)
{
}

void c_event_log_folder_manager::release_report_directory_lock(void)
{
}

bool c_event_log_folder_manager::has_subfolder(void) const
{
    return !m_subfolder.is_empty();
}

bool c_event_log_folder_manager::get_subfolder(long maximum_length, char * out_subfolder) const
{
    m_subfolder.copy_to(out_subfolder, maximum_length);
    return has_subfolder();
}

void c_event_log_folder_manager::set_subfolder(char const * subfolder)
{
    if (subfolder)
    {
        m_subfolder.set(subfolder);
    }
    else
    {
        m_subfolder.clear();
    }
}

void c_event_log_folder_manager::build_report_file_path(char const * filename, e_report_file_location location, c_file_path * out_path) const
{
    c_debug_path debug_path;

    assert_tag_debug_untracked_jul_11_2011(146, out_path);
    if (location == _report_file_location_reports_directory || has_subfolder())
    {
        debug_path.get_directory_path(k_reports_directory_name, out_path);
    }
    else
    {
        debug_path.get_directory_path("", out_path);
    }
    if (has_subfolder())
    {
        out_path->add_directory(m_subfolder.get_string());
    }
    out_path->set_filename(filename);
}

/* ---------- private code */
