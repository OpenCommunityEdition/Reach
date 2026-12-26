#pragma once
#ifndef __SYNCHRONIZATION_SPASM_H__
#define __SYNCHRONIZATION_SPASM_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\multithreading\synchronization\critical_section_windows.h"
#include "foundation\baselib\multithreading\synchronization\semaphore_windows.h"

/* ---------- constants */

enum e_critical_sections
{
    k_invalid_critical_section = -1,
    _critical_section_terminal = 3,
    _critical_section_game_engine = 29,
    _critical_section_http_request_queue = 30,
    _critical_section_lsp_manager = 31,
    _critical_section_telnet_console = 33,
    _critical_section_global_audio_region = 36,
    _critical_section_global_audio_section = 37,
    _critical_section_global_shared_region = 38,
    _critical_section_global_shared_section = 39,
    _critical_section_global_shared_mirror0 = 40,
    _critical_section_global_shared_mirror1 = 41,
    _critical_section_tag_resource_thread_access = 54,
    _critical_section_tag_resource_cache_thread_lock_rw = 55,
    _critical_section_tag_resource_cache_thread_lock_publish = 56,
    _critical_section_job_manager_0 = 79,
    _critical_section_job_manager_1 = 80,
    _critical_section_job_manager_2 = 81,
    k_critical_section_count = 84
};

enum e_synchronization_semaphore
{
    k_invalid_semaphore = -1,
    _synchronization_semaphore_tag_resource_thread_access = 4,
    _synchronization_semaphore_tag_resource_cache_thread_lock = 5,
    _synchronization_semaphore_job_manager_0 = 9,
    _synchronization_semaphore_job_manager_1 = 10,
    k_synchronization_semaphore_count = 11
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

extern struct s_critical_section g_omaha_invalid_critical_section;
extern class s_static_array<struct s_critical_section, 84> g_omaha_critical_sections;
extern class s_static_array<struct s_semaphore, 11> g_omaha_semaphores;

/* ---------- public code */

#endif // __SYNCHRONIZATION_SPASM_H__
