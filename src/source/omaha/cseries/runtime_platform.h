#pragma once
#ifndef __RUNTIME_PLATFORM_H__
#define __RUNTIME_PLATFORM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

enum e_runtime_platform_type;

extern e_runtime_platform_type get_runtime_platform_type(void);
extern bool runtime_platform_building_for_cache_file(void);

/* ---------- globals */

/* ---------- public code */

#endif // __RUNTIME_PLATFORM_H__

