#pragma once
#ifndef __SYNCHRONIZATION_SPASM_H__
#define __SYNCHRONIZATION_SPASM_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\multithreading\synchronization\busy_wait.h"
#include "foundation\baselib\multithreading\synchronization\critical_section_windows.h"
#include "foundation\baselib\multithreading\synchronization\mutex_windows.h"
#include "foundation\baselib\multithreading\synchronization\semaphore_windows.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_event_windows.h"
#include "foundation\baselib\multithreading\synchronization\virtual_guard_block.h"

/* ---------- constants */

enum e_critical_sections
{
    k_invalid_critical_section = -1,
    _critical_section_event_logs = 0,
    _critical_section_data_mine = 1,
    _critical_section_terminal = 3,
    _critical_section_event_rw_lock = 6,
    _critical_section_ui_memory = 22,
    _critical_section_ui_custom_bitmaps = 23,
    _critical_section_user_content = 24,
    _critical_section_levels = 25,
    _critical_section_xoverlapped = 27,
    _critical_section_xoverlapped_memory = 28,
    _critical_section_game_engine = 29,
    _critical_section_http_request_queue = 30,
    _critical_section_lsp_manager = 31,
    _critical_section_online_files = 32,
    _critical_section_telnet_console = 33,
    _critical_section_global_audio_region = 36,
    _critical_section_global_audio_section = 37,
    _critical_section_global_shared_region = 38,
    _critical_section_global_shared_section = 39,
    _critical_section_global_shared_mirror0 = 40,
    _critical_section_global_shared_mirror1 = 41,
    _critical_section_bink_prediction = 42,
    _critical_section_font_cache = 46,
    _critical_section_tag_resource_thread_access = 54,
    _critical_section_tag_resource_cache_thread_lock_rw = 55,
    _critical_section_tag_resource_cache_thread_lock_publish = 56,
    _critical_section_web_cache = 59,
    _critical_section_profiler_display = 60,
    _critical_section_profiler_register = 61,
    _critical_section_block_detection = 63,
    _critical_section_global_preferences = 65,
    _critical_section_simpro_graph_display = 67,
    _critical_section_simpro_object_display = 68,
    _critical_section_net_pollster = 70,
    _critical_section_async_freelist_0 = 71,
    _critical_section_async_worklist_0 = 72,
    _critical_section_async_freelist_1 = 73,
    _critical_section_async_worklist_1 = 74,
    _critical_section_async_freelist_2 = 75,
    _critical_section_async_worklist_2 = 76,
    _critical_section_data_mine_buffer = 77,
    _critical_section_storage_devices = 78,
    _critical_section_job_manager_0 = 79,
    _critical_section_job_manager_1 = 80,
    _critical_section_job_manager_2 = 81,
    _critical_section_levels_dlc = 82,
    _critical_section_damaged_media = 83,
    k_critical_section_count = 84
};

enum e_synchronization_mutexes
{
    k_synchronization_mutex_count = 1
};

enum e_synchronization_events
{
    _synchronization_event_main_time_update_vblank = 3,
    _synchronization_event_main_time_throttle_vblank = 4,
    _synchronization_event_block_detection = 7,
    k_synchronization_event_count = 8
};

enum e_synchronization_semaphore
{
    k_invalid_semaphore = -1,
    _synchronization_semaphore_event_rw_lock = 3,
    _synchronization_semaphore_tag_resource_thread_access = 4,
    _synchronization_semaphore_tag_resource_cache_thread_lock = 5,
    _synchronization_semaphore_job_manager_0 = 9,
    _synchronization_semaphore_job_manager_1 = 10,
    k_synchronization_semaphore_count = 11
};

enum e_synchronization_busy_waits
{
    k_synchronization_busy_wait_count = 8
};

enum e_virtual_guard_blocks
{
    k_virtual_guard_block_count = 3
};

enum
{
    k_maximum_critical_section_dependencies = 12,
    k_maximum_virtual_guard_block_dependencies = 13,
    k_event_synchronization_critical_section_count = 2,
    k_event_synchronization_semaphore_count = 2
};

/* ---------- definitions */

struct s_event_synchronization_objects
{
    s_static_array<s_critical_section, k_event_synchronization_critical_section_count> critical_sections;
    s_static_array<s_semaphore, k_event_synchronization_semaphore_count> semaphores;
    s_critical_section event_log_critical_section;
};

struct s_omaha_critical_section_definition
{
    s_critical_section_definition definition;
    bool can_log_events;
    bool can_data_mine;
    bool can_use_terminal;
    bool can_profile;
    bool can_use_async;
    bool can_use_filesystem;
    bool unused_12;
    bool unused_13;
    e_critical_sections dependencies[k_maximum_critical_section_dependencies];
    e_critical_sections reverse_dependencies[k_maximum_critical_section_dependencies];
};

struct s_omaha_virtual_guard_block_definition
{
    s_virtual_guard_block_definition definition;
    e_critical_sections child_critical_sections[k_maximum_virtual_guard_block_dependencies];
    e_critical_sections parent_critical_sections[k_maximum_virtual_guard_block_dependencies];
};

/* ---------- prototypes */

extern void initialize_synchronization_objects(void);
extern void create_synchronization_objects(void);
extern bool synchronization_objects_initialized(void);
extern bool synchronization_objects_ready_for_use(void);
extern void destroy_synchronization_objects(void);
extern void synchronization_update_stats(unsigned long timestamp);
extern void render_synchronization_stats(void);
extern void release_all_locks_owned_by_thread(void);
extern void release_locks_safe_for_crash_release(void);
extern void register_event_system_synchronization_objects(s_event_synchronization_objects const * event_objects);
extern char const * get_sync_primitive_name(long type, long index);

/* ---------- globals */

extern struct s_critical_section g_omaha_invalid_critical_section;
extern class s_static_array<struct s_virtual_guard_block, k_virtual_guard_block_count> g_omaha_virtual_guard_blocks;
extern class s_static_array<struct s_busy_wait, k_synchronization_busy_wait_count> g_omaha_busy_waits;
extern class s_static_array<struct s_mutex, k_synchronization_mutex_count> g_omaha_mutexes;
extern class s_static_array<struct s_critical_section, 84> g_omaha_critical_sections;
extern class s_static_array<struct s_semaphore, 11> g_omaha_semaphores;
extern class s_static_array<struct s_synchronization_event, k_synchronization_event_count> g_omaha_events;
extern bool g_display_synchronization_stats;

/* ---------- public code */

#endif // __SYNCHRONIZATION_SPASM_H__
