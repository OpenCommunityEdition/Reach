#pragma once
#ifndef __EVENT_LOG_FOLDER_MANAGER_H__
#define __EVENT_LOG_FOLDER_MANAGER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\files\file_path.h"

/* ---------- constants */

enum e_report_file_location
{
    _report_file_location_reports_directory = 0,
    _report_file_location_root = 1,
};

/* ---------- definitions */

class c_event_log_folder_manager
{
public:
    void initialize(void);
    void dispose(void);
    void obtain_report_directory_lock(void);
    void release_report_directory_lock(void);
    bool has_subfolder(void) const;
    bool get_subfolder(long maximum_length, char * out_subfolder) const;
    void set_subfolder(char const * subfolder);
    void build_report_file_path(char const * filename, e_report_file_location location, c_file_path * out_path) const;

private:
    static long const k_directory_lock_invalid = -1;

    s_static_string<128> m_subfolder;
};

/* ---------- prototypes */

/* ---------- globals */

extern char const * const k_reports_directory_name;

/* ---------- public code */

#endif // __EVENT_LOG_FOLDER_MANAGER_H__

