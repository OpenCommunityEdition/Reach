#pragma once
#ifndef __DEBUG_PATHS_H__
#define __DEBUG_PATHS_H__

/* ---------- headers */

#include "foundation\baselib\files\file_path.h"

/* ---------- constants */

/* ---------- definitions */

class c_debug_path
{
public:
    c_debug_path(void);
    e_file_location get_location(void);
    char const * get_full_path(char const * filename);
    void get_path(char const * filename, c_file_path * out_path);
    void get_directory_path(char const * directory, c_file_path * out_path);

private:
    void build_output_location_if_necessary(void);

    e_file_location m_location;
    c_file_path m_path;
    s_static_string<k_maximum_filename_length> m_full_path;
};

class c_crash_report_path
{
public:
    c_crash_report_path(void);
    e_file_location get_location(void);
    char const * get_full_path(char const * filename);
    void get_path(char const * filename, c_file_path * out_path);
    void get_directory_path(char const * directory, c_file_path * out_directory_path);

private:
    void build_crash_report_location_if_necessary(void);

    e_file_location m_location;
    s_static_string<k_maximum_filename_length> m_directory;
    c_file_path m_path;
    s_static_string<k_maximum_filename_length> m_full_path;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DEBUG_PATHS_H__

