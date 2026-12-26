#pragma once
#ifndef __CSERIES_WINDOWS_DEBUG_H__
#define __CSERIES_WINDOWS_DEBUG_H__

/* ---------- headers */

#include <xtl.h>
#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

enum
{
    k_fake_exception_code = 0x0073746B,
    k_vcpp_exception_module_not_found = 0xC06D007E,
    k_vcpp_exception_proc_not_found = 0xC06D007F,
};

#ifndef VcppException
#define FacilityFromHResult(hr) (((hr) >> 16) & 0x1FFF)
#define VcppException(sev, err) ((sev) | (FACILITY_VISUALCPP << 16) | (err))
#endif

#ifndef FACILITY_VISUALCPP
#define FACILITY_VISUALCPP 0x006D
#endif

/* ---------- definitions */

struct s_exception_pointers;

struct s_delay_load_info
{
    unsigned long size;
    unsigned long reserved0;
    unsigned long reserved1;
    char const * dll_name;
};

struct s_exception_information
{
    unsigned long thread_id;
    unsigned long reserved;
    CONTEXT context;
    unsigned long ExceptionCode;
    unsigned long ExceptionFlags;
    void * ExceptionAddress;
    unsigned long NumberParameters;
    unsigned long ExceptionInformation[15];
};

class c_debug_output_path
{
public:
    c_debug_output_path(void);
    char const * get_path(char const * file_name);
    char const * get_root(void);

private:
    void build_root_if_necessary(void);

    c_static_string<32> m_root;
    c_static_string<260> m_path;
};

class c_crash_report_output_path
{
public:
    c_crash_report_output_path(void);
    char const * get_path(char const * file_name);
    char const * get_root(void);
    char const * get_crash_folder_name(void);

private:
    c_static_string<32> m_root;
    c_static_string<32> m_crash_folder_name;
    c_static_string<260> m_path;
};

/* ---------- prototypes */

extern bool has_cached_exception(void);
extern void cache_exception_information(s_exception_pointers * exception_information);
extern s_exception_information * get_cached_exception_information(void);
extern long generic_exception_filter(unsigned long not_used_exception_code, _EXCEPTION_POINTERS * input_exception_information);
extern long exceptions_update(void);
extern void build_error_report_progress_string(char * buffer, long buffer_capacity, char const * status_string);
extern void crash_uploading_render_pregame_safe(char const * progress_string, enum e_main_pregame_frame frame);
extern bool is_debugger_present_internal(void);
extern bool debug_get_binary_filename(c_static_string<260> * out_filename);
extern void crash_report_folder_create_if_not_present(void);
extern void crash_report_folder_cleanup(void);
extern void error_report_think_of_the_kittens(char * buffer, long buffer_capacity);
extern c_static_string<260> make_debug_path(char const * path);

extern void output_debug(char const * format, ...);
extern void output_debug_string(char const * string);

extern void system_build_exception_information(s_exception_pointers * source, s_exception_information * destination);
extern unsigned long system_milliseconds(void);
extern __int64 system_seconds_since_1970(void);
extern char const * get_thread_name_from_thread_id(unsigned long thread_id);
extern void events_flush(void);
extern long events_get_recent(long maximum_event_count, long buffer_length, char * out_buffer);
extern void release_locks_safe_for_crash_release(void);
extern void call_fatal_error_callbacks(void);
extern bool assert_handler_should_pass_exceptions_to_os(void);
extern void input_clear_all_rumblers(void);
extern long minidump_from_exception(long flags, char const * filename, unsigned long exception_code, s_exception_information const * exception_information, bool allow_compression);
extern bool rasterizer_dump_display_to_dds(char const * filename, bool downsample);

/* ---------- globals */

extern bool g_catch_exceptions;
extern bool g_force_upload_even_if_untracked;
extern bool g_minidump_always_force_regular_minidumps_with_ui;
extern bool g_fake_minidump_creation;
extern char const * k_crash_minidump_file_path;

/* ---------- public code */

#endif // __CSERIES_WINDOWS_DEBUG_H__
