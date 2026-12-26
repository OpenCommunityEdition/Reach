#pragma once
#ifndef __CACHE_FILES_WINDOWS_H__
#define __CACHE_FILES_WINDOWS_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cache\cache_files.h"
#include "omaha\main\loading.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool cache_file_map_should_open_directly(char const * map_name);
extern long cache_file_round_up_read_size(long size);
extern c_static_string<256> cache_file_get_canonical_path(char const * scenario_path);
extern long cache_file_get_maximum_size(e_scenario_type scenario_type);
extern long cache_file_get_absolute_maximum_size(void);
extern unsigned long cache_files_get_estimated_dvd_speed(void);
extern char const * cache_file_shared_get_file_name(e_cache_file_shared_file_type shared_file_type);
extern c_static_string<256> cache_file_shared_get_file_path(e_cache_file_shared_file_type shared_file_type);

/* ---------- globals */

extern char const * k_shared_file_type_names[k_number_of_shared_file_types];

/* ---------- public code */

#endif // __CACHE_FILES_WINDOWS_H__
