#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\files\\debug_paths.cpp"

/* ---------- headers */

#include "foundation\baselib\files\debug_paths.h"
#include "foundation\baselib\files\file_location_manager.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

extern char const * const k_crash_report_directory = "crash_report\\";

/* ---------- public code */

c_debug_path::c_debug_path(void) :
    m_location(k_file_location_invalid)
{
    m_path.clear();
    m_full_path.clear();
}

e_file_location c_debug_path::get_location(void)
{
    build_output_location_if_necessary();
    return m_location;
}

char const * c_debug_path::get_full_path(char const * filename)
{
    m_path.set_file_path(get_location(), filename);
    return m_path.get_full_path(&m_full_path);
}

void c_debug_path::get_path(char const * filename, c_file_path * out_path)
{
    assert_tag_debug_untracked_jul_11_2011(50, out_path);
    out_path->set_file_path(get_location(), filename);
}

void c_debug_path::get_directory_path(char const * directory, c_file_path * out_directory_path)
{
    assert_tag_debug_untracked_jul_11_2011(58, out_directory_path);
    out_directory_path->set_directory_path(get_location(), directory);
}

c_crash_report_path::c_crash_report_path(void) :
    m_location(k_file_location_invalid)
{
    m_directory.clear();
    m_path.clear();
    m_full_path.clear();
}

e_file_location c_crash_report_path::get_location(void)
{
    build_crash_report_location_if_necessary();
    return m_location;
}

char const * c_crash_report_path::get_full_path(char const * filename)
{
    get_path(filename, &m_path);
    return m_path.get_full_path(&m_full_path);
}

void c_crash_report_path::get_path(char const * filename, c_file_path * out_path)
{
    assert_tag_debug_untracked_jul_11_2011(100, out_path);
    out_path->set_directory_path(get_location(), m_directory.get_string());
    out_path->set_filename(filename);
}

void c_crash_report_path::get_directory_path(char const * directory, c_file_path * out_directory_path)
{
    assert_tag_debug_untracked_jul_11_2011(109, out_directory_path);
    out_directory_path->set_directory_path(get_location(), m_directory.get_string());
    out_directory_path->add_directory(directory);
}

/* ---------- private code */

void c_debug_path::build_output_location_if_necessary(void)
{
    assert_tag_debug_untracked_jul_11_2011(68, file_location_available(_file_location_development_relative, _file_location_write));
    m_location = _file_location_development_relative;
}

void c_crash_report_path::build_crash_report_location_if_necessary(void)
{
    m_location = _file_location_development_relative;
    c_debug_path debug_path;
    m_location = debug_path.get_location();
    m_directory.clear();
}
