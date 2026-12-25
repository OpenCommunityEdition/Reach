#pragma once
#ifndef __FILE_LOCATION_MANAGER_H__
#define __FILE_LOCATION_MANAGER_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\flags.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\files\file_path.h"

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

struct s_file_location
{
    s_flags<e_file_location_usage_mode, unsigned long, k_file_location_usage_mode_count> usage_flags;
    e_file_location_device device;
    s_static_string<256> root_path;
};

struct s_file_location_globals
{
    s_static_array<s_file_location, k_file_location_count> locations;
};

/* ---------- prototypes */

extern char const * file_location_get_root_absolute_path(e_file_location location);
extern bool file_location_available(e_file_location location, e_file_location_usage_mode usage_mode);
extern void file_locations_initialize(void);
extern s_file_location_globals const * file_location_globals_get(void);
extern e_file_location_device file_location_get_device_type(e_file_location location);
extern void file_locations_configure(s_file_location_globals * globals);
extern void file_location_set_read_only(s_file_location * file_location, s_file_available_location const * available_location);
extern void file_location_set_read_write(s_file_location * file_location, s_file_available_location const * available_location);

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_LOCATION_MANAGER_H__

