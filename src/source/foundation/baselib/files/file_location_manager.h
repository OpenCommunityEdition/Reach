#pragma once
#ifndef __FILE_LOCATION_MANAGER_H__
#define __FILE_LOCATION_MANAGER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

/* ---------- definitions */

enum e_file_location;

enum e_file_location_usage_mode
{
    _file_location_read = 0,
    _file_location_write = 1,
    k_file_location_usage_mode_count = 2,
};

enum e_file_location_device
{
    _file_location_device_none = 0,
    _file_location_device_unknown = 1,
    _file_location_device_dvd = 2,
    _file_location_device_hard_drive = 3,
    _file_location_device_memory_unit = 4,
};

struct s_file_available_location
{
    e_file_location_device device;
    s_static_string<256> root_path;
};

/* ---------- prototypes */

extern char const * file_location_get_root_absolute_path(e_file_location location);
extern bool file_location_available(e_file_location location, e_file_location_usage_mode usage_mode);

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_LOCATION_MANAGER_H__

