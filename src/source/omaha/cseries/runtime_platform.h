#pragma once
#ifndef __RUNTIME_PLATFORM_H__
#define __RUNTIME_PLATFORM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_runtime_platform_type
{
    _runtime_platform_xenon = 0,
    _runtime_platform_pc = 1,
    k_runtime_platform_count
};

/* ---------- prototypes */

extern e_runtime_platform_type set_runtime_platform_type(e_runtime_platform_type runtime_platform);
extern bool runtime_platform_needs_byteswapping(void);
extern bool runtime_platform_needs_byteswapping(e_runtime_platform_type runtime_platform);
extern void set_runtime_platform_building_for_cache_file(bool building);
extern bool runtime_platform_building_for_cache_file_cache(void);
extern void set_runtime_platform_building_for_cache_file_cache(bool building);
extern bool runtime_platform_building_cache_file_for_ship(void);
extern void set_runtime_platform_building_cache_file_for_ship(bool building);
extern bool runtime_platform_building_for_cache_file_language_specific_cache(void);
extern void set_runtime_platform_building_for_cache_file_language_specific_cache(bool building);
extern char const * describe_runtime_platform_type(e_runtime_platform_type runtime_platform);
extern bool runtime_platform_on_target_platform(void);

enum e_runtime_platform_type;

extern e_runtime_platform_type get_runtime_platform_type(void);
extern bool runtime_platform_building_for_cache_file(void);

/* ---------- globals */

/* ---------- public code */

#endif // __RUNTIME_PLATFORM_H__

